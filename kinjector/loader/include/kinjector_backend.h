/* Copyright (c) 2025 ThePedroo. All rights reserved.
 *
 * This source code is licensed under the GNU AGPLv3 License found in the
 * LICENSE file in the root directory of this source tree.
 */

/*
 * KInjector cross-process backend for CSOLoader.
 *
 * Wraps /dev/kinjector ioctls behind a csoloader_mem_ops vtable so a
 * controller process can load shared libraries into a different PID's
 * address space.
 *
 * Usage:
 *   struct kinjector_backend ab;
 *   if (kinjector_backend_init(&ab, target_pid) != 0) ...;
 *   struct csoloader lib = { .mem_ops = &ab.ops };
 *   csoloader_load(&lib, "/path/to/lib.so");
 *   ...
 *   csoloader_unload(&lib);
 *   kinjector_backend_deinit(&ab);
 */
#ifndef KINJECTOR_BACKEND_H
#define KINJECTOR_BACKEND_H

#include <sys/types.h>

#include "csoloader_mem_ops.h"

#ifdef __cplusplus
extern "C" {
#endif

struct kinjector_backend {
	struct csoloader_mem_ops ops;     /* install in csoloader.mem_ops */
	pid_t target_pid;
	int   kinjector_fd;
};

int  kinjector_backend_init  (struct kinjector_backend *be, pid_t target_pid);
void kinjector_backend_deinit(struct kinjector_backend *be);

#ifdef __cplusplus
}
#endif

#endif
