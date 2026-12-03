# Build and port status

## Green

- 6.6 GKI kernel `Image` built: `30,575,104` B.
- `Image.gz`: `12,873,866` B.
- External module build: **595 modules**, 13 build steps, all `rc 0` (CI run `46872652577`).
- Required ported modules are present:
  - `tran_touch.ko`, `focaltech_noflash_common.ko`, `ilitek_common.ko`
  - `panel-ft8726-fhdp-dsi-vdo-tm-lh8n.ko`
  - `panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.ko`
  - `tran_drm_panel_i2c.ko`
  - `tran_common_class.ko`, `hl7138.ko`
  - `gf_spi_tee.ko`, `mcDrvModule.ko`
- Trustonic FF-A exit fix applied in
  `device-modules/drivers/tee/gud/610/MobiCoreDriver/main.c`.
- Board DT & DTBO:
  - `lh8n.dts` updated for 6.6 MT6833 bindings (`mediatek,mt6360`, `mediatek,mt6360-{chg,adc,led}`, `regulator { compatible = "mediatek,mt6360-regulator"; }`, `mediatek,mt6360_typec`, `mediatek,mt6833-spmi-m`, `mediatek,mt6833-clkbuf`, `mediatek,mt6853-cqdma`, `mediatek,scp-dvfs`, `mediatek,usb-boost`, `mediatek,dmaheap-mtk-sec-region`, `mediatek,battery manager`, `mmdvfs-dvfsrc-vcore-supply`).
  - `scripts/build_lh8n_ports.sh` compiles `lh8n_overlay.dts` into `dtbo.img` (81 board fragments).
- Release/vermagic controlled:
  `6.6.118-android15-8-g4d05d8779bfd-4k`, SCM `g4d05d8779bfd`.
- Staged package produced with depmod metadata (`modules.dep`,
  `modules.alias`, `modules.softdep`) and pruned load lists.

## Known limitations

- 39 stock modules have no source (`GAP_MATRIX.md`, `RE_DEEP_DIVE.md`).
- 31 live `modules.load` entries still have no 6.6 module. First-boot priorities
  are boot/display/touch/charging; camera/audio/fingerprint/haptic/LED remain
  incremental.
- `CONFIG_DEBUG_INFO_BTF=y` and `CONFIG_MODULE_ALLOW_BTF_MISMATCH=y` enabled for `vmlinux` on CI (`CONFIG_DEBUG_INFO_BTF_MODULES` kept off for out-of-tree modules).
- Xiaomi `gold` donor leftovers stripped (`vendor/huaqin/kernel_modules/gold` skipped in build; `MI_DISP`, `MITEE_SUPPORT`, `SC8551X`, `LN8000`, `HQ_*`, `XIAOMI_SMART_CHG`, `SND_SOC_AW87XXX`, `DRM_PANEL_N17_*`, `TOUCHSCREEN_XIAOMI_TOUCHFEATURE`, `MIEV`, `BINDER_PRIO`, and `gold` `CUSTOM_KERNEL_IMGSENSOR` disabled in `lh8n.config`).
- 5.10 `.ko` files are never reused. 6.6 modpost needs 5-field symvers lines;
  `vmlinux` and duplicate device-module exports must not be passed via
  `KBUILD_EXTRA_SYMBOLS`.
- The 6.6 package has not been accepted as a daily driver. The phone is stable
  on slot `_a` with `5.10.272-GrayRavens-Zenithed-Stable-KWS`.

## Device state at repository creation

| Property | Value |
| --- | --- |
| Active slot | `_a` |
| `sys.boot_completed` | `1` |
| Kernel | `5.10.272-GrayRavens-Zenithed-Stable-KWS` |
| `ro.boot.slot_suffix` | `_a` |
| `ro.build.fingerprint` | `TECNO/LH8n-GL/TECNO-LH8n:14/UP1A.231005.007/240910V771:user/release-keys` |
| LK on `_a` | `2.0.0-gad2ed61-dirty`, SHA256 `20efbf81758b778349cf9dcbeb2744d6e344052e9833c59bb7c4b1897e5f2a64` |
| LK on `_b` | `2.0.0-gd5be92f-dirty`, SHA256 `30e9bfc6d0fe58745562534287c73cffdcc9598c3f5a0da9f4b8259f0937a44e` |

## Next technical work

1. Rebuild 6.6 flashable images from the now-working slot `_a` live ramdisks.
2. Keep vendor ramdisk below LK's 64 MiB window (`--strip-recovery` variant).
3. Decide the intended LK version for the inactive slot and verify by hash;
   unsigned test images are safest with the older B LK's full AVB bypass set.
4. Flash inactive slot only, with a verified 5.10 fallback.
5. Bring up missing source-less modules incrementally: display/touch/charging
   first, then camera/audio/fingerprint/haptic/LED.

## Incremental port update

- Ported 14 missing stock modules (`opsMediator`, `flashlights-aw36515`, `leds-aw22xxx`, `aw862xx_haptic`, `snd-soc-fs1599`, `tran_fp`, `prop_ta_class`, `rfc_ta`, `pca_rfc_ta`, `mtk_tran_hvdcp20`, `mtk_tran_tc30`, `tran_auto_test`, `tran_chg`, `tran_water_detect`) from `analysis/decompiled/` into `ports/` and `device-modules/` with 6.6 API compatibility (`class_create` 1-arg, `i2c_driver.probe` 1-arg, `void` `i2c_driver.remove`).
- Completed RE (`analysis/re_22_modules.json`) and 6.6 source ports for all remaining 22 missing stock modules (`camera_rsc_isp60`, `ccci_md_clk`, `ccci_rtc`, `mtk-mmc-autok`, `mtk_mm_heap`, `transsion_tranlog`, `look_around`, `shrink_slabd`, `pnpmgr`, `sd_tray`, `tkv`, `tkv_recovery`, `tnek`, `tran_fre`, `tran_perf_util`, `tran_rhi`, `trancam_driver_elapsedtime`, `trans_sched`, `transsion_resmonitor`, `tran_battery_aging`, `tran_otg`, `usb_switch`), verified against live `su -c lsmod`.

## Remaining fixes & build/bringup checklist

1. **Live DT `compatible` alignment (fixed in source):**
   - `aw862xx_haptic`: added `"awinic,haptic_nv"` (verified at `/sys/firmware/devicetree/base/i2c@11f00000/awinic_haptic@58`).
   - `snd-soc-fs1599`: added `"foursemi,fs15xx"` (verified at `fs15xx_pa@34` and `fs15xx_pa@35`).
   - `flashlights-aw36515`: added `"mediatek,flashlights_aw36515"` and `#include "flashlight.h"`.
2. **Build host requirement:**
   - On-device Termux lacks `flex` (`LEX scripts/kconfig/lexer.lex.c`) and requires `HOSTCFLAGS="-Dbcmp=memcmp"` for bionic libc; full compilation must be run on an x86_64 Linux host using AOSP `clang-r510928` (`scripts/build_lh8n_ports.sh`).
3. **Functional bringup & script updates:**
   - Expanded 16 skeleton drivers (`transsion_tranlog`, `tnek`, `ccci_rtc`, `trancam_driver_elapsedtime`, `tkv`, `tkv_recovery`, `sd_tray`, `shrink_slabd`, `transsion_resmonitor`, `camera_rsc_isp60`, `tran_chg`, `tran_water_detect`, `tran_auto_test`, `mtk_tran_hvdcp20`, `mtk_tran_tc30`, `tran_fp`) with their RE'd DT `compatible` strings (`mediatek,md_ccci_rtc`, `transsion, water_detect`, `tran,chg_fun`, `tran,auto_test`, `mediatek,charger,hvdcp20`, `mediatek,charger,tc30`, `tran_fp`, `mediatek,rsc`), `/proc` and `/sys` interfaces (`/proc/tkv`, `/proc/tkv_recovery`, `/proc/sd_tray`, `/proc/rlk_monitor/*`, `/proc/tran_proc_limit_current_file`, `/sys/kernel/tran_fp/vendor_name`, `/sys/kernel/tranlog/enable`), `power_supply` (`tran-auto-test`), `tran_common_class` (`water_detect`), `/dev/tne`, and exported symbols (`tranlog_*`, `tnek_*`, `mtk_crystal_exist_status`, `trancam_drv_elapsedtime*`, `wakeup_shrink_slabd`, `register_requests`, etc.).
   - Updated `scripts/apply_lh8n_ports.sh`, `scripts/build_lh8n_ports.sh`, `scripts/package_lh8n.py`, `scripts/fix_vendor_boot.py`, and `scripts/repack_images_lineage.py` to auto-detect the repository layout, integrate all `ports/{peripherals,power,mtk,transsion,touch}` modules, and include `opsMediator.ko` in `repack_images_lineage.py`'s `PRESERVE` list.
   - `adaptive-ts.ko` (and `old419` storage helpers `defrag_gc_ko`, `dev_gc`, `read_ahead`) are not yet wired because `tran_touch.ko` + `focaltech_noflash_common.ko` + `ilitek_common.ko` are already ported as the primary touch stack.

## CI build review (runs `46860323139` & `46872652577`)

- **Run `46860323139`:** Passed in 24m0s (`574` modules, `0` errors), but review revealed:
  1. **21 ported `drivers/misc/` modules were silently skipped:** `device-modules/Kbuild` and `device-modules/Makefile.ext` list `drivers/misc/*` subdirectories explicitly rather than `drivers/misc/`, so `aw862xx_haptic`, `tran_fp`, `ports/mtk/*.c`, and `ports/transsion/*.c` were never compiled. Fixed in `80ef3da8e` by staging them in `device-modules/drivers/misc/lh8n/` with a dedicated `Makefile` and wiring `obj-y += drivers/misc/lh8n/` into `device-modules/Kbuild` and `device-modules/Makefile.ext`.
  2. **`panel-ft8726-fhdp-dsi-vdo-tm-lh8n.c` patch warnings in `ports.log`:** Updated `scripts/apply_lh8n_ports.sh` to match `.name = "ft8725_fhdp_dsi_vdo_txd_inx_120hz_x6837"` and removed the unused `dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.h` include replacement.
- **Run `46872652577` (verification):** Passed in 19m36s (`595` modules, `0` errors across all 13 external module steps, `0` warnings in `ports.log`, `0` modpost warnings). All 21 `drivers/misc/lh8n/*.ko` modules compiled and linked with zero warnings or errors.

## Live device audit (slot `_a`, 5.10.272 vs 6.6 build)

- **Live `lsmod`:** `308 / 327` loaded modules match the `595` built 6.6 `.ko` modules (plus `fmradio_drv_mt6631` → `fmradio_drv_mt6631_6635.ko`, and built-in `=y` equivalents `CONFIG_REGMAP_SPMI=y`, `CONFIG_MTK_GPUFREQ_V2=y`, `CONFIG_MTK_LPM_DBG_COMMON=y`).
- **Live `/vendor/lib/modules/modules.load`:** `144 / 153` entries match built 6.6 `.ko` modules. The 9 remaining entries are `adaptive-ts.ko` (superseded by `tran_touch.ko` + `focaltech_noflash_common.ko` + `ilitek_common.ko`), `defrag_gc_ko.ko` / `dev_gc.ko` / `read_ahead.ko` (4.19 storage helpers), `mtk_gpufreq_wrapper.ko` (`CONFIG_MTK_GPUFREQ_V2=y`), `atf_logger.ko`, `gpueb.ko`, `mtk_mdpm.ko` (`CONFIG_MTK_MDPM_LEGACY=m`), and `thermal_interface.ko`.
- **Live DT hardware check:** `et5904@28` (`compatible = "tran,et5904"`) is present in `lh8n.dts` / `lh8n_overlay.dts` and loaded on 5.10 (`et5904.ko`); it supplies `ET5904LDO16` for `panel1@0` (`vdd-supply`) as well as camera LDOs, and still needs a 6.6 driver port.
- **Repack & packaging alignment:** `scripts/build_flashable_images.py` resolves transitive 6.6 `depmod` dependencies, orders touch modules before panels (`EARLY`), stages 2nd-stage `/vendor/lib/modules/` (`vendor_modules/`), and checks `vendor_boot.img` partition limits. `scripts/repack_images_lineage.py` preserves v4 `bootconfig`, fixes `--live-only`, and aligns `ALIASES`/`PRESERVE` with `scripts/package_lh8n.py`.

## Post-audit fixes applied

- **Boot & DT:** Compiled `lh8n_overlay.dts` into `dtbo.img`; migrated `lh8n.dts` MT6360, SPMI, CLKBUF, CQDMA, SCP-DVFS, USB-boost, sec-heap, battery-manager, and MMDVFS bindings to 6.6; added `vendor_modules/` staging and transitive `depmod` resolution.
- **Panics & symbol collisions:** Fixed `aw862xx_haptic.c` `container_of` panic, UAF, and `/sys/class/leds/vibrator` name collision; fixed `panel-ili7807s` weak-symbol NULL jump, `reset_gpio` use-after-put, `bias` GPIO probe, `1080x2460` resolution, and `lcm_shutdown`; fixed `panel-ft8725` `lcm_prepare`/`lcm_shutdown` and `get_mode_by_id()` NULL check; fixed `tran_touch` cross-thread mutex & async init; fixed `tran_drm_panel_i2c` `.remove()` & `"mediatek,I2C_LCD_BIAS"` match; renamed `opsMediator` `ops_mediator_call_tp_cmd_handle`; removed colliding/obsolete stubs (`camera_rsc_isp60`, `mtk-mmc-autok`, `mtk_mm_heap`) and 22 orphan files in `device-modules/drivers/misc/`.
- **Safety & peripherals:** Fixed `hl7138.c` `TDIE`/`VTS` ADC formulas, `CHARGER_DEV_NOTIFY_*` enums, fault IRQ unmasks, `force_adc_en`, and `.kick_wdt`; implemented real I2C init/startup/shutdown in `snd-soc-fs1599.c`; wired `flashlights-aw36515.c` `platform_driver` (`pinctrl`) + `i2c_driver` (`"mediatek,strobe_main"`) + `flashlight_dev_register_by_device_id`; aligned `gf_spi_tee.c` with `"tran_fp"` DT/pinctrl; updated `ccci_rtc.c` to read `external-32k` nvmem cell; fixed `leds-aw22xxx.c` error handling and locking.
