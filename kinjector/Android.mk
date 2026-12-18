INJECTOR_ROOT := $(call my-dir)
BLOBS_DIR := $(INJECTOR_ROOT)/empty_blobs

include $(INJECTOR_ROOT)/controller/Android.mk
include $(INJECTOR_ROOT)/runtime/Android.mk
