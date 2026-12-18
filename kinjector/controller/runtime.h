#ifndef KINJECTOR_CTRL_RUNTIME_H
#define KINJECTOR_CTRL_RUNTIME_H

#include <stdint.h>
#include "kinjector_backend.h"

#define RUNTIME_LIB_PATH  "/data/local/tmp/libkinjector-runtime.so"
#define KINJECTOR_RT_NAME_LEN 256

/* Mirror of struct kinjector_rt_payload; written into g_kinjector_rt_payloads. */
struct kinjector_rt_payload_entry {
	uint64_t base;
	uint64_t size;
	uint64_t phdr;
	uint16_t phnum;
	uint16_t _pad0;
	uint32_t _pad1;
};

/* Addresses resolved from the runtime library; 0 = symbol not present. */
struct kinjector_runtime_info {
	uint64_t base;
	uint64_t hook_dl_iterate_phdr;
	uint64_t hook_dladdr;
	uint64_t hook_dlopen;
	uint64_t hook_dlsym;
	uint64_t hook_dlclose;
	uint64_t hook_dlerror;
	uint64_t payloads_addr;
	uint64_t names_addr;
	uint64_t count_addr;
	uint64_t call_counts_addr;
	uint64_t linker_register_fn;
	uint64_t linker_state_addr;
};

/* Load libkinjector-runtime.so into the target and resolve its symbols. */
int kinjector_runtime_load(struct kinjector_backend *backend,
                       struct kinjector_runtime_info *out);

#endif /* KINJECTOR_CTRL_RUNTIME_H */
