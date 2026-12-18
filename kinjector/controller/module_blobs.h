#ifndef KINJECTOR_CTRL_MODULE_BLOBS_H
#define KINJECTOR_CTRL_MODULE_BLOBS_H

/* One entry per embedded kinjector.ko build; the table is generated at
 * injector-build time by scripts/build-injector.sh. */
struct kinjector_ko_blob {
	const char          *label;          /* e.g. "android12-5.10" */
	int                  android;
	int                  kernel_major;
	int                  kernel_minor;
	const unsigned char *start;
	const unsigned char *end;
};

extern const struct kinjector_ko_blob kinjector_ko_blobs[];
extern const unsigned kinjector_ko_blob_count;

#endif /* KINJECTOR_CTRL_MODULE_BLOBS_H */
