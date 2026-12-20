<p align="center">
  <img src="https://raw.githubusercontent.com/rahmajulianto/android_device_samsung_universal8895-common/nad-10/banner.png" alt="android_device_samsung_universal8895-common" width="100%" />
</p>

# Common Device Tree — Samsung Exynos 8895 (`universal8895-common`)

Shared HALs, shims, SELinux policies, ramdisk init scripts, and audio/camera/RIL configurations for Samsung Exynos 8895 devices.

- **Maintainer**: `@admsoloraya` ([Telegram](https://t.me/admsoloraya) · [GitHub](https://github.com/rahmajulianto))
- **Branches**: `nad-10`, `arrow-13.1`

## Highlights
- **`arrow-13.1`**: Native Camera `FenceShim.cpp`, `ISP_CV` init fix, and `secril_config_svc.te` SELinux policy.
- **`nad-10`**: Sleep/wake touchscreen fix (`sec_ts 5-0048`), SHANNON355 Dual SIM LTE configuration, and `hall_detect` SELinux cleanup.

## Changelog
See [CHANGELOG.md](./CHANGELOG.md) for detailed changes per branch.

## Related ROM Release Hubs
- [ArrowOS 13.1 Extended (`arrow-13.1`)](https://github.com/rahmajulianto/arrow13-ext-dreamlte)
- [Nusantara 10 LTS (`nad-10`)](https://github.com/rahmajulianto/nusantara10-dreamlte)

## Upstream Sources & Attribution
This repository is derived from and credits the following upstream projects:
- [8890q/android_device_samsung_universal8895-common (`lineage-20.0`)](https://github.com/8890q/android_device_samsung_universal8895-common/tree/lineage-20.0)
- [exynos8895/android_device_samsung_universal8895-common (`lineage-17.1`)](https://github.com/exynos8895/android_device_samsung_universal8895-common/tree/lineage-17.1)
- [LineageOS/android_hardware_samsung](https://github.com/LineageOS/android_hardware_samsung)
- [LineageOS/android_device_samsung_slsi_sepolicy](https://github.com/LineageOS/android_device_samsung_slsi_sepolicy)
