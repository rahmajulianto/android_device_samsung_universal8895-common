/*
 * kinjector -- traceless external dynamic linker for Android.
 *
 *   kinjector --pid PID --so PATH [-v]
 *
 * Loads any .so into a target via /dev/kinjector: relocations resolve against the
 * target's own libc/libm/libdl, .init_array fires inside the target, and the
 * .so persists past the injector's exit. The .so needs no awareness of kinjector.
 */
#define _GNU_SOURCE
#include "args.h"
#include "inject.h"
#include "log.h"
#include "module_load.h"

int kinjector_log_verbose = 0;
extern int g_csoloader_verbose;   /* defined by CSOLoader; we set it from args */

int main(int argc, char **argv)
{
	struct kinjector_args args;
	int rc = kinjector_args_parse(argc, argv, &args);
	if (rc == 1) return 0;     /* --help */
	if (rc != 0) return rc;    /* bad args */

	kinjector_log_verbose = args.verbose;
	g_csoloader_verbose = args.verbose;

	/* Loads the embedded kinjector.ko if /dev/kinjector isn't present; idempotent. */
	if (kinjector_module_ensure_loaded() != 0)
		return 1;

	return kinjector_inject(&args);
}
