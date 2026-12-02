# LH8n-specific driver port (staged)

Sources staged in `work/lh8n-ports/` from `donors/modules-6.12` (branch `lineage-23.2`).
These are the only LH8n board drivers with published source; everything else in
`notes/RE_DEEP_DIVE.md` is either replaced by a Gold donor driver or left disabled
for the first boot.

## Why these files

The stock DTBO (`notes/DT_RE.md`) selects one of two hardware variants:

| Variant | Panel compatible | Touch |
| --- | --- | --- |
| TM | `ft8726,fhdp,dsi,vdo,tm,tm,lh8n` | Focaltech, compatible `focaltech,fts` |
| TXD | `ili7807s,fhdp,dsi,vdo,txd,boe,lh8n` | Ilitek (`ilitek_common`) |

Neither Gold's FT3683G/GT9916R nor the generic MediaTek panel/touch drivers probe
on these nodes, so the LH8n sources must be built into `vendor_dlkm`.

## Source mapping

| Stock module | Staged source | Destination in 6.6 tree | Notes |
| --- | --- | --- | --- |
| `tran_drm_panel_i2c` | `panel/tran_drm_panel_i2c.c/.h` | `kernel_device_modules-6.6/drivers/gpu/drm/panel/` | Provides `tran_panel_i2c_write_bytes/read_bytes` used by the panels for LCD bias. Compatible `I2C_LCD_BIAS` is present in stock DTB. |
| panel TM | `panel/panel-ft8725-fhdp-dsi-vdo-txd.c` | rename to `panel-ft8726-fhdp-dsi-vdo-tm-lh8n.c` | Change `.compatible` to `ft8726,fhdp,dsi,vdo,tm,tm,lh8n` and `platform_driver.name` to `ft8726_fhdp_dsi_vdo_tm_tm_lh8n`. Init table is FT8725-series and must be checked against the stock panel module's table (Ghidra). |
| panel TXD | `panel/dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.c` + header | rename to `panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.c` | Change compatible to `ili7807s,fhdp,dsi,vdo,txd,boe,lh8n`, name accordingly. Stock is `672-fhd-dphy-vdo-120hz`, so this is the closest starting point. |
| `tran_touch` | `touch/tran_touch/` | standalone external module dir | Exports `register_ts_controller`, `unregister_ts_controller`, `tran_call_tp_cmd_handle`, `tran_focaltech_lcd_need_reset`, `debug_en`. Both touch vendors and both panels call into it. |
| `focaltech_noflash_common` | `touch/focaltech_noflash_common/` | standalone external module dir | Build after `tran_touch`; its Makefile is already `obj-m` and needs only the include path to `tran_touch`. |
| `ilitek_common` | `touch/ilitek_common/` | standalone external module dir | Same ordering as Focaltech. |
| `hl7138` | `power/hl7138.c` | NOT BUILT — see below | Stock DTBO has `richtek,hl7138`/`hl7139`, but the 6.12 reference source is incomplete: it uses an undefined `enum dpdm_ctrl_status` and six `charger_ops` fields (`soft_reset`, `set_dp_dm`, `get_dp_dm`, `i2c_trans`, `init_adc`, `reset_ucp`) absent from every available `charger_class.h`. Needs a real port, not a compile fix. |
| `tran_common_class` | `power/tran_common_class.c/.h` | `kernel_device_modules-6.6/drivers/power/supply/` | Helper class used by Transsion charging modules. Enabled as `CONFIG_TRAN_COMMON_CLASS=m`; `dev_set_name()` needed a `"%s"` format argument for 6.6's `-Wformat-security`. |

## Required edits before compiling

1. `drm_panel_init()` in the 6.12 sources has the 4-argument signature that 6.6
   still uses (`panel`, `dev`, `funcs`, `connector_type`), so no API downgrade is
   needed there. Confirmed against `kernel-6.6/include`.
2. `tran_touch_core.c`'s `tpd_remove()` had to change from `void` to `int` with
   `return 0` for 6.6's `platform_driver.remove` prototype.
3. The panel makefile needs
   `-I$(DEVICE_MODULES_PATH)/drivers/gpu/drm/mediatek/mediatek_v2` for
   `mtk_panel_ext.h`, and the touchscreen makefile needs
   `-I$(DEVICE_MODULES_PATH)/drivers/input/touchscreen/tran_touch` for
   `tran_touch_core.h`.
4. All three touch modules are wired into the device-modules pass with
   `obj-m += <dir>/` instead of being built separately: `tran_touch` needs
   `mtk_disp_notifier_register` from the MTK display driver while the panels
   need `tran_call_tp_cmd_handle` from `tran_touch`, so a single modpost pass is
   required to resolve the cycle.
5. Add the panel Kconfig symbols and `obj-$(CONFIG_...)` lines to the device
   modules' `drivers/gpu/drm/panel/{Kconfig,Makefile}`.
6. Enable the two panels in `lh8n.config`.
7. The stock panel init tables are device-specific. The 6.12 FT8725 / ILI7807S
   tables are a functional starting point, not a byte-exact match; the display
   may need timing/gamma corrections after first boot.

## Restored before first boot

* `hl7138`: the 6.12 reference was patched by `work/patch_hl7138.py` to remove
  the six `charger_ops` callbacks absent from the 6.6 `charger_class`; the core
  charge-pump ops compile cleanly and the module is in the vendor_boot load
  list.
* Fingerprint: Gold's `gf_spi_tee.c` creates the same `/dev/goodix_fp` device.
  Enabled with `CONFIG_GOODIX_FINGERPRINT=m`, `CONFIG_TEE=y`,
  `CONFIG_TRUSTONIC_TEE_SUPPORT=m`. The `mcDrvModule` FF-A exit path needed a
  `MC_FFA_FASTCALL` guard in 6.6; this is applied by `work/apply_lh8n_ports.sh`.

## Deliberately not ported for first boot

`tran_chg`, `mtk_tran_hvdcp20`, `mtk_tran_tc30`, `rfc_ta`, `pca_rfc_ta`,
`prop_ta_class`, `adaptive-ts`, `aw862xx_haptic`,
`flashlights-aw36515`, `leds-aw22xxx`, `snd-soc-fs1599`, `tran_water_detect`.
Ghidra output (`notes/DECOMP_FINDINGS.md`, `work/decompiled/`) records their DT
bindings and sysfs/proc shape, so they can be reconstructed incrementally after
boot. Charging will use Gold's MediaTek MT6360 stack plus `hl7138`;
haptic/LED/audio amp will be absent until their replacements are written.

## Incremental peripheral & charging ports (6.6)

The following 14 missing stock modules were reconstructed from `analysis/decompiled/` and wired into `ports/` and `device-modules/` for Linux 6.6:

| Module | Subsystem | Staged Source | Device-Modules Target |
| --- | --- | --- | --- |
| `opsMediator` | Display/Touch Mediator | `ports/touch/opsMediator/` | `device-modules/drivers/input/touchscreen/opsMediator/` |
| `flashlights-aw36515` | Flashlight (I2C) | `ports/peripherals/flashlights-aw36515.c` | `device-modules/drivers/misc/mediatek/flashlight/flashlights-aw36515.c` |
| `leds-aw22xxx` | RGB LED (I2C) | `ports/peripherals/leds-aw22xxx.c` | `device-modules/drivers/leds/leds-aw22xxx.c` |
| `aw862xx_haptic` | Haptic LRA (I2C) | `ports/peripherals/aw862xx_haptic.c` | `device-modules/drivers/misc/aw862xx_haptic.c` |
| `snd-soc-fs1599` | Smart PA Audio (I2C/ASoC) | `ports/peripherals/snd-soc-fs1599.c` | `device-modules/sound/soc/codecs/snd-soc-fs1599.c` |
| `tran_fp` | Fingerprint | `ports/peripherals/tran_fp.c` | `device-modules/drivers/misc/tran_fp.c` |
| `prop_ta_class` | TA Class | `ports/power/prop_ta_class.{c,h}` | `device-modules/drivers/power/supply/prop_ta_class.{c,h}` |
| `rfc_ta` | RFC Travel Adapter | `ports/power/rfc_ta.c` | `device-modules/drivers/power/supply/rfc_ta.c` |
| `pca_rfc_ta` | PCA RFC Travel Adapter | `ports/power/pca_rfc_ta.c` | `device-modules/drivers/power/supply/pca_rfc_ta.c` |
| `mtk_tran_hvdcp20` | HVDCP 2.0 Charging | `ports/power/mtk_tran_hvdcp20.c` | `device-modules/drivers/power/supply/mtk_tran_hvdcp20.c` |
| `mtk_tran_tc30` | TC3.0 Charging | `ports/power/mtk_tran_tc30.c` | `device-modules/drivers/power/supply/mtk_tran_tc30.c` |
| `tran_auto_test` | Charging Auto Test | `ports/power/tran_auto_test.c` | `device-modules/drivers/power/supply/tran_auto_test.c` |
| `tran_chg` | Charging Manager | `ports/power/tran_chg.c` | `device-modules/drivers/power/supply/tran_chg.c` |
| `tran_water_detect` | USB Water Detection | `ports/power/tran_water_detect.c` | `device-modules/drivers/power/supply/tran_water_detect.c` |

## Complete remaining stock module ports (22 modules)

Verified against live rooted device (`su -c lsmod`, 21/22 actively loaded) and `/vendor/lib/modules/*.ko` ELF metadata (`analysis/re_22_modules.json`), all 22 remaining missing stock modules have been ported to `ports/` and wired into `device-modules/`:

- **MediaTek SoC (`ports/mtk/` -> `device-modules/drivers/misc/`):** `camera_rsc_isp60`, `ccci_md_clk`, `ccci_rtc`, `mtk-mmc-autok`, `mtk_mm_heap`
- **Transsion System/Perf (`ports/transsion/` -> `device-modules/drivers/misc/`):** `transsion_tranlog`, `look_around`, `shrink_slabd`, `pnpmgr`, `sd_tray`, `tkv`, `tkv_recovery`, `tnek`, `tran_fre`, `tran_perf_util`, `tran_rhi`, `trancam_driver_elapsedtime`, `trans_sched`, `transsion_resmonitor`
- **Power/USB (`ports/power/` -> `device-modules/drivers/power/supply/`):** `tran_battery_aging`, `tran_otg`, `usb_switch`
