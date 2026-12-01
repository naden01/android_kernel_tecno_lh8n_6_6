# LH8n 5.10 → 6.6 GKI port: execution plan

Status: RE phase complete (see `RE_REPORT.md`, `RE_DEEP_DIVE.md`, `DT_RE.md`, `GAP_MATRIX.md`).
No kernel sources have been edited or built yet.

## Phase A — reverse engineering (done)

- 346 stock modules inventoried; 39 have no matching source.
- Stock DT + DTBO decompiled; all 81 DTBO fragments catalogued.
- Ghidra 12.2 + PyGhidra installed rootlessly; decompilation of priority modules in progress.
- Verified that the authoritative GitLab firmware dump's 173 vendor modules match the GitHub prebuilt set.

## Phase B — build workspace (in progress)

Workspace: `work/lh8n-6.6/` (make-based flow from Gold's `verify/build.sh`; Kleaf is optional later).

| Path | Source | Purpose |
| --- | --- | --- |
| `kernel-6.6` | AOSP `kernel/common` @ `e56cf6b09cca` (`android15-6.6-2026-01_r34`) | GKI kernel the modules compile against |
| `prebuilts/clang/host/linux-x86/clang-r510928` | AOSP @ `62dc5630` | exact compiler stock/Gold used |
| `prebuilts/kernel-build-tools` | AOSP @ `b46264b7` | pahole, mkdtboimg, etc. |
| `kernel_device_modules-6.6` | copy of Gold donor | MT6833 MediaTek/Huaqin module sources |
| `vendor/mediatek/kernel_modules` | copy of Gold donor | connectivity, GPU, camera modules |
| `vendor/huaqin/kernel_modules` | copy of Gold donor | Huaqin drivers |
| `kernel/configs/lh8n.config` | new | LH8n config fragment |
| `arch/arm64/boot/dts/mediatek/lh8n.dts` + `lh8n.dtso`, `lh8n/cust.dtsi` | new, from `work/dt/*.dts` | LH8n DTB/DTBO |

## Phase C — source porting

1. **Seed** the LH8n device-module tree from Gold `lineage-24.0`. Keep all 295 modules classified `gold`; their sources are already 6.6-ready.
2. **Import from `donors/modules-6.12`** (sparse clone, needs 6.12 → 6.6 API adaptation):
   | Module | 6.12 source | Notes |
   | --- | --- | --- |
   | `tran_drm_panel_i2c` | `drivers/gpu/drm/panel/tran_drm_panel_i2c.c/.h` | I2C helper used by both panels |
   | `focaltech_noflash_common` | `drivers/input/touchscreen/focaltech_noflash_common/` | TM touch variant |
   | `ilitek_common` | `drivers/input/touchscreen/ilitek_common/` | TXD touch variant |
   | `hl7138` | `drivers/power/supply/hl7138.c` | charge pump |
   | `rt5509` | `sound/soc/codecs/rt5509*.c` | audio amp (Gold has a target; compare) |
   | `tran_common_class` | `drivers/power/supply/tran_common_class.c/.h` | charging helper class |
3. **Adapt the two LH8n panels** from the 6.12 panel drivers, changing compatible strings to the values found in the stock DTBO:
   - `ft8726,fhdp,dsi,vdo,tm,tm,lh8n` ← `panel-ft8725-fhdp-dsi-vdo-txd.c`
   - `ili7807s,fhdp,dsi,vdo,txd,boe,lh8n` ← `dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.c`
   - Keep the `supplier-num`/`supplier-*` properties from DTBO fragment@16 for runtime panel selection.
4. **Drop for first boot** (no source, non-essential): `transsion_tranlog`, `transsion_resmonitor`, `look_around`, `shrink_slabd`, `tkv`, `tkv_recovery`, `tnek`, `trans_sched`, `pnpmgr`, `tran_fre`, `tran_perf_util`, `tran_auto_test`, `tran_battery_aging`, `sd_tray`, `trancam_driver_elapsedtime`, `v4l2-flash-led-class`, `mtk_mm_heap`, `mtk-mmc-autok`, `ccci_md_clk`, `ccci_rtc`, plus the three 4.19 blobs.
5. **Deferred / replace**: `tran_fp` (multi-vendor fingerprint), `aw862xx_haptic`, `flashlights-aw36515`, `leds-aw22xxx`, `snd-soc-fs1599`, `tran_chg`, `mtk_tran_hvdcp20`, `mtk_tran_tc30`, `rfc_ta`, `pca_rfc_ta`, `prop_ta_class`, `tran_otg`, `tran_water_detect`, `usb_switch`, `opsMediator`, `adaptive-ts`. Decide from the Ghidra output whether to restore, replace with an upstream driver, or leave disabled.
6. **Config**: start from `mgk_64_k66_defconfig` + `mt6833_overlay.config` + `gold.config`; write `lh8n.config` removing Gold-only devices and adding only the drivers above. The stock 5.10 `ikconfig` is a GKI config (all `=y`) and is useful only as a cross-check of GKI-side options.
7. **DT**: base `lh8n.dts` on Gold's `mt6833.dts`, then reapply the LH8n-specific fragments from `notes/DT_RE.md` (panel supplier table, touch, fingerprint, charging, haptic/LED/flash, HL7138, USB switch, MT6360 IRQs).

## Phase D — build and verify

1. Adapt Gold `verify/build.sh`: compile kernel with GKI defconfig + LH8n fragments, then device modules with `__ANDROID_COMMON_KERNEL__`, the stock release string (`6.6.118-android15-8-g4d05d8779bfd-4k`) and CRCs from `stock.symvers`.
2. Build `lh8n.dtb` and `dtbo.img` with the kernel's dtc + `mkdtboimg`.
3. Use `work/verify-tools/fcmp.py`, `dcmp.py`, `bytes.py` to check rebuilt Gold modules against stock LH8n modules where they correspond; mismatches reveal device-specific changes that still need porting.
4. Only after the build succeeds, wire `out/modules`, `Image`, `dtb`, `dtbo` into `firmware/lh8n-device-tree/BoardConfig.mk` for a LineageOS build.

## Phase E — bring-up order

boot → display (panel + `tran_drm_panel_i2c`) → touch → charging → camera → audio → fingerprint → haptic/LED.

## Decision gates

- Do not reuse any 5.10 `.ko` in the 6.6 kernel: KMI and CRCs differ.
- Do not enable a module whose source was not reviewed in Phase C.
- Every dropped module is documented in `notes/RE_REPORT.md` with its functional consequence.
