#ifndef KINJECTOR_CTRL_MODULE_LOAD_H
#define KINJECTOR_CTRL_MODULE_LOAD_H

/* Ensure /dev/kinjector exists, loading the embedded kinjector.ko via memfd +
 * finit_module if needed (requires CAP_SYS_MODULE). Returns 0 / -1. */
int kinjector_module_ensure_loaded(void);

#endif /* KINJECTOR_CTRL_MODULE_LOAD_H */
