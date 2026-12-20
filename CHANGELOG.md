# Changelog — android_device_samsung_universal8895-common

## Branch `arrow-13.1` (Android 13 · 2026-12-19)
- Based on `8890q/android_device_samsung_universal8895-common` (`lineage-20.0`)
- Fixed Exynos 8895 Android 9 vs Android 13 `android::Fence` ABI heap overflow via native `shims/libexynoscamera/FenceShim.cpp` (`TARGET_LD_SHIM_LIBS`)
- Added `/data/vendor/camera` `ISP_CV` init directory setup
- Added `sepolicy/vendor/secril_config_svc.te` for SELinux Enforcing RIL support

## Branch `nad-10` (Android 10 · 2026-12-17)
- Based on `exynos8895/android_device_samsung_universal8895-common` (`lineage-17.1`)
- Fixed touchscreen dead after sleep/wake (`sec_ts 5-0048` SELinux context + Exynos PowerHAL)
- Configured DSDS manifest, `ds_detect`, and `default_network=9,9` for Dual SIM 4G LTE on SHANNON355
- Silenced `hall_detect` SELinux denial spam in Enforcing mode
