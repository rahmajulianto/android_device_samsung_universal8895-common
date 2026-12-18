#ifndef KINJECTOR_CTRL_ARGS_H
#define KINJECTOR_CTRL_ARGS_H

#include <sys/types.h>

struct kinjector_args {
	pid_t       target_pid;
	const char *so_path;
	int         hide_from_memory;
	int         register_to_solist;
	int         verbose;
};

void kinjector_args_usage(void);

/* Returns 0 on success, 1 on --help (caller returns 0), 2 on bad args. */
int kinjector_args_parse(int argc, char **argv, struct kinjector_args *out);

#endif /* KINJECTOR_CTRL_ARGS_H */
