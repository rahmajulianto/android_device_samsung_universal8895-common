/*
 * Copyright (C) 2026 The ArrowOS Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#define LOG_TAG "ExynosCameraFenceShim"

#include <dlfcn.h>
#include <errno.h>
#include <link.h>
#include <stdint.h>
#include <string.h>

#include <atomic>
#include <mutex>

#include <log/log.h>
#include <sync/sync.h>

namespace {

struct AddrRange {
    uintptr_t start;
    uintptr_t end;
};

constexpr size_t kMaxExynosRanges = 16;
constexpr size_t kMaxOtherRanges = 128;

AddrRange gExynosRanges[kMaxExynosRanges];
std::atomic<size_t> gExynosRangeCount{0};

AddrRange gOtherRanges[kMaxOtherRanges];
std::atomic<size_t> gOtherRangeCount{0};

std::mutex gRangeMutex;

bool endsWith(const char* str, const char* suffix) {
    if (!str || !suffix) return false;
    size_t slen = strlen(str);
    size_t suflen = strlen(suffix);
    return slen >= suflen && strcmp(str + slen - suflen, suffix) == 0;
}

bool containsAddr(const AddrRange* ranges, size_t count, uintptr_t addr) {
    for (size_t i = 0; i < count; ++i) {
        if (addr >= ranges[i].start && addr < ranges[i].end) {
            return true;
        }
    }
    return false;
}

void addUniqueRange(AddrRange* ranges, std::atomic<size_t>& countAtomic, size_t maxCount,
                    uintptr_t start, uintptr_t end) {
    size_t count = countAtomic.load(std::memory_order_relaxed);
    for (size_t i = 0; i < count; ++i) {
        if (ranges[i].start == start && ranges[i].end == end) {
            return;
        }
    }
    if (count < maxCount) {
        ranges[count] = {start, end};
        countAtomic.store(count + 1, std::memory_order_release);
    }
}

bool classifyAndCacheCaller(uintptr_t addr) {
    std::lock_guard<std::mutex> lock(gRangeMutex);

    if (containsAddr(gExynosRanges, gExynosRangeCount.load(std::memory_order_relaxed), addr)) {
        return true;
    }
    if (containsAddr(gOtherRanges, gOtherRangeCount.load(std::memory_order_relaxed), addr)) {
        return false;
    }

    struct ScanCtx {
        uintptr_t target;
        bool matchedExynos;
        size_t exynosAdded;
    } ctx{addr, false, 0};

    dl_iterate_phdr([](struct dl_phdr_info* info, size_t, void* data) -> int {
        auto* c = static_cast<ScanCtx*>(data);
        const char* name = info->dlpi_name;
        const bool isExynos =
                endsWith(name, "libexynoscamera3.so") || endsWith(name, "libexynoscamera.so");

        for (int i = 0; i < info->dlpi_phnum; ++i) {
            const auto& ph = info->dlpi_phdr[i];
            if (ph.p_type != PT_LOAD || (ph.p_flags & PF_X) == 0) {
                continue;
            }
            uintptr_t start = static_cast<uintptr_t>(info->dlpi_addr + ph.p_vaddr);
            uintptr_t end = start + static_cast<uintptr_t>(ph.p_memsz);
            if (isExynos) {
                size_t before = gExynosRangeCount.load(std::memory_order_relaxed);
                addUniqueRange(gExynosRanges, gExynosRangeCount, kMaxExynosRanges, start, end);
                if (gExynosRangeCount.load(std::memory_order_relaxed) > before) {
                    ++c->exynosAdded;
                }
                if (c->target >= start && c->target < end) {
                    c->matchedExynos = true;
                }
            } else if (c->target >= start && c->target < end) {
                addUniqueRange(gOtherRanges, gOtherRangeCount, kMaxOtherRanges, start, end);
            }
        }
        return 0;
    }, &ctx);

    if (ctx.exynosAdded > 0) {
        ALOGI("Mapped %zu executable range(s) for prebuilt Exynos camera blobs",
              gExynosRangeCount.load(std::memory_order_relaxed));
    }
    return ctx.matchedExynos;
}

bool isCallerExynosCamera(void* retAddr) {
    uintptr_t addr = reinterpret_cast<uintptr_t>(retAddr);
#if defined(__arm__)
    addr &= ~static_cast<uintptr_t>(1);
#endif
    if (containsAddr(gExynosRanges, gExynosRangeCount.load(std::memory_order_acquire), addr)) {
        return true;
    }
    if (containsAddr(gOtherRanges, gOtherRangeCount.load(std::memory_order_acquire), addr)) {
        return false;
    }
    return classifyAndCacheCaller(addr);
}

void* resolveRealUiSym(const char* sym) {
    void* libui = dlopen("libui.so", RTLD_LAZY | RTLD_NOLOAD);
    if (!libui) {
        libui = dlopen("libui.so", RTLD_LAZY);
    }
    if (!libui) {
        return nullptr;
    }
    return dlsym(libui, sym);
}

} // namespace

namespace android {

// Prebuilt Android 9 libexynoscamera3.so and libexynoscamera.so allocate 8 bytes
// for android::Fence (non-virtual LightRefBase mCount + int mFenceFd). Android 13
// libui.so added virtual methods (12 bytes on ARM32, 16 bytes on ARM64), causing a
// heap overflow into adjacent jemalloc 8-byte slots such as GrallocWrapper::Mapper.
class Fence {
public:
    explicit Fence(int fenceFd);
    int32_t wait(int timeout);

private:
    int32_t mCount;
    int mFenceFd;
};

static_assert(sizeof(Fence) == 8, "Android 9 Fence layout must be 8 bytes");

Fence::Fence(int fenceFd) {
    if (isCallerExynosCamera(__builtin_return_address(0))) {
        mCount = 0;
        mFenceFd = fenceFd;
        return;
    }
    using CtorFn = void (*)(void*, int);
    static CtorFn realCtor =
            reinterpret_cast<CtorFn>(resolveRealUiSym("_ZN7android5FenceC1Ei"));
    if (realCtor) {
        realCtor(this, fenceFd);
    }
}

int32_t Fence::wait(int timeout) {
    if (isCallerExynosCamera(__builtin_return_address(0))) {
        if (mFenceFd < 0) {
            return 0;
        }
        int err = sync_wait(mFenceFd, timeout);
        return err < 0 ? -errno : 0;
    }
    using WaitFn = int32_t (*)(void*, int);
    static WaitFn realWait =
            reinterpret_cast<WaitFn>(resolveRealUiSym("_ZN7android5Fence4waitEi"));
    return realWait ? realWait(this, timeout) : 0;
}

} // namespace android
