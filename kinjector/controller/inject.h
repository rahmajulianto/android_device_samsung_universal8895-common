#ifndef KINJECTOR_CTRL_INJECT_H
#define KINJECTOR_CTRL_INJECT_H

#include "args.h"

/* End-to-end injection (module must already be loaded). Returns 0 / 1. */
int kinjector_inject(const struct kinjector_args *args);

#endif /* KINJECTOR_CTRL_INJECT_H */
