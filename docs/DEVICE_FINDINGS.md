# Device-side findings (live TECNO-LH8n, 2026-11-28)

Collected from the connected device via `adb shell su -c` (KSU root). The
device was **not** running our build: it had LineageOS 24 / Android 17 with a
custom 5.10.269-GrayRavens kernel. Raw captures are in
`work/device-checks/live17/`.

## Confirmed hardware / boot facts

| Item | Value | Impact on the 6.6 port |
|---|---|---|
| Panel / touch variant | `atag,videolfb-lcmname` and `touch,lcm_name` = **`ft8726_fhdp_dsi_vdo_tm_tm_lh8n`**; touch log tag `FTS_TS` | **TM variant**: FT8726 panel + Focaltech touch. Our aliased `ft8726_...ko` and `focaltech_noflash_common.ko` are the right ones. |
| DTBO index | `ro.boot.dtbo_idx=0`, `ro.boot.dtb_idx=0` | Stock overlay 0 is in use; our byte-exact `dtbo.img` preserves it. |
| Bootloader | `ro.boot.flash.locked=1`, `ro.boot.vbmeta.device_state=locked`, `verifiedbootstate=green`, slot `_b` | Flashing our build needs the same unlock/bypass method already used for this Lineage install. Do **not** assume fastboot flash works on a locked BL. |
| Partitions | `boot_a/b`, `init_boot_a/b`, `vendor_boot_a/b`, `dtbo_a/b`, `persist`, no separate `vendor_dlkm` | Device tree layout (vendor_boot modules + dtbo.img) matches. |
| Battery / charging | `mtk-master-charger`, `charger`, `battery`; dmesg shows `mt6360_pmu_chg`, PD charger events; **`hl7138` is loaded** and is a `charger_class` consumer | MT6360 stack should work, but the charge pump is really present. Dropping `hl7138` was wrong — it needs a proper port. |
| Fingerprint | DT `mediatek,goodix-fp`, `/dev/goodix_fp`, dmesg `[Tran_FP]` + `gf_milan` TA, `mcDrvModule` (Trustonic) loaded | Gold tree already has `gf_spi_tee.c` (same `GF_IOC_*`, creates `/dev/goodix_fp`) and MobiCoreDriver sources. Enable `CONFIG_GOODIX_FINGERPRINT=m` + `CONFIG_TRUSTONIC_TEE_SUPPORT=m`. |
| Haptic | `haptic_nv` on i2c-6 @ 0x58, cmdline `aw8622x_lk_f0_cali=0x39`, module `aw862xx_haptic` | AW8622x; must port from decompiled source. |
| Notification LED | `aw22xxx_led` on i2c-2 @ 0x6a, module `leds_aw22xxx` | Port from decompiled source. |
| Flashlight | module `flashlights_aw36515` + `flashlight` | Port from decompiled source. |
| Audio amp | module `snd_soc_fs1599` | Port from decompiled source. |
| Touch extras | `adaptive_ts`, `opsMediator`, `ilitek_common`, `focaltech_noflash_common`, `tran_drm_panel_i2c` all loaded | Our build has the panel/touch core but not `adaptive_ts`/`opsMediator`; gestures/proximity may need them later. |

## Conclusion

The dump-only RE was sound, but the live device showed that **all** the
"source-less" modules are actively loaded on this hardware — notably
`hl7138`, `tran_chg`, `tran_fp`, `aw862xx_haptic`, `leds_aw22xxx`,
`flashlights_aw36515` and `snd_soc_fs1599`. They are not optional extras.

Two gaps can be closed from existing Gold source without RE work:
1. Goodix fingerprint (`gf_spi_tee` + Trustonic `mcDrvModule`) — config flags
   only, since the DT node and device node already match.
2. MT6360 charging is covered by the existing build; `hl7138` still needs a
   real port (backport the missing `charger_ops` fields and `dpdm_ctrl_status`
   enum, or reconstruct from the stock 5.10 `.ko`).

The first-boot bring-up order is unchanged: boot → display → touch → charging
→ (then) fingerprint / haptic / LED / audio.
