# LH8n-specific driver port (staged)

Canonical staged sources live in `ports/`; `bash scripts/apply_lh8n_ports.sh`
copies them into `device-modules/`. Panel/touch/charging sources began with the
6.12 Transsion reference (branch `lineage-23.2`); the peripheral ports also use
the stock-module analysis in `analysis/decompiled/`. The Goodix driver and MTK
audio glue are maintained directly in `device-modules/`.

The first-boot plan and original workspace paths below are historical where
marked. The [P0 and integration fixes](#boot-safety-dt-and-ci-audit-fixes-december-4-2026)
and [peripheral fixes](#peripheral-audit-fixes-december-4-2026) record the
December 4 audit work, including its validation limits.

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
| `hl7138` | `power/hl7138.c` | `device-modules/drivers/power/supply/hl7138.c` | Ported from 6.12 reference by `patch_hl7138.py` and patched for real `TDIE`/`VTS` ADC formulas, `CHARGER_DEV_NOTIFY_*` enum alignment, unmasked fault IRQs, `force_adc_en`, and `.kick_wdt`. |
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

## Original first-boot exclusions (historical)

The initial plan excluded the following modules. Most now have reconstructed
sources, as listed in the later sections; this list is not the current build
status.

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
| `aw862xx_haptic` | Haptic LRA (I2C) | `ports/peripherals/aw862xx_haptic.c` | `device-modules/drivers/misc/lh8n/aw862xx_haptic.c` |
| `snd-soc-fs1599` | Smart PA Audio (I2C/ASoC) | `ports/peripherals/snd-soc-fs1599.c` | `device-modules/sound/soc/codecs/snd-soc-fs1599.c` |
| `tran_fp` | Fingerprint | `ports/peripherals/tran_fp.c` | `device-modules/drivers/misc/lh8n/tran_fp.c` |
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

- **MediaTek SoC (`ports/mtk/` -> `device-modules/drivers/misc/lh8n/`):** `ccci_md_clk`, `ccci_rtc` (`camera_rsc_isp60`, `mtk-mmc-autok`, `mtk_mm_heap` removed due to symbol collisions / 6.6 obsolescence)
- **Transsion System/Perf (`ports/transsion/` -> `device-modules/drivers/misc/lh8n/`):** `transsion_tranlog`, `look_around`, `shrink_slabd`, `pnpmgr`, `sd_tray`, `tkv`, `tkv_recovery`, `tnek`, `tran_fre`, `tran_perf_util`, `tran_rhi`, `trancam_driver_elapsedtime`, `trans_sched`, `transsion_resmonitor`
- **Power/USB (`ports/power/` -> `device-modules/drivers/power/supply/`):** `tran_battery_aging`, `tran_otg`, `usb_switch`

## Boot safety, DT, and CI audit fixes (December 4, 2026)

The audit baseline was `f80c4f770`, verified by CI run `47240265975`. The
following fixes were already present at that baseline and remain in the
peripheral follow-up build `48dcaf738`:

| Commit | Area | Applied fix |
| --- | --- | --- |
| `5577f2f7b` | Touch suspend deadlock | `tran_touch_mtk.c` calls `cancel_work_sync(&g_tran_ts.dsp_work)` before taking `dsp_lock`, which the worker also needs. |
| `5577f2f7b` | Touch initialization race | `tran_touch_core.c` initializes `match_work` in `tpd_device_init()` before controller probes can queue it, rather than waiting for `tpd_probe()`. |
| `5577f2f7b` | Charging IRQ masks | `hl7138.c` parses numeric DT flag values before falling back to bare booleans, preserving `<0>` as unmasked instead of treating property presence as true. |
| `5577f2f7b` | Charging ADC locking | `hl7138.c` protects `force_adc_en` updates and ADC enable/disable operations with `adc_lock`, including charger enable, disable, and unplug paths. The later `48dcaf738` fix handles a failed ADC-enable write. |
| `5577f2f7b` | Charging fault response | FET/Cfly short, watchdog expiry, and thermal-shutdown handlers call `hl7138_fault_stop_charging()`, clear the charge-enable bit, and notify the charger framework through `CHARGER_DEV_NOTIFY_SAFETY_TIMEOUT`. |
| `5577f2f7b` | FT8726 panel shutdown | Bias GPIO error pointers are logged and skipped; GPIO writes and releases happen only after a successful lookup. The canonical FT8725-named source is synchronized into the LH8n FT8726 destination. |
| `d2f4f9413` | Clock-buffer v2 DT schema | `lh8n.dts` separates the `mediatek,mt6359p-clkbuf` PMIC node from the `mediatek,mt6833-clkbuf` controller, adds the `pmic` link and XO child IDs, uses `srclken-rc`, and supplies per-subsystem `xo-buf`/`sub-id` children. |
| `d2f4f9413` | Secure DMA heaps | The protected, SVP, and WFD region nodes supply `heap-name`, `trusted-mem-type`, `region-heap-align-name`, and `iommus`, matching the 6.6 region-heap driver. |
| `37dbaa9af` | Staged-source integration | Synchronizes the earlier panel, touch, LED, haptic, RTC, audio, and flashlight corrections from `ports/` into the files actually built under `device-modules/`; details are listed below. |
| `f80c4f770` | Stale module cleanup | `build_lh8n_ports.sh` purges every stale `*.ko` under the output directory after restoring cached output, while preserving reusable object files. |
| `f80c4f770` | CI tools cache | The workflow tools-cache key ends in `-v2`, invalidating the older cached tool bundle. |

The `37dbaa9af` source synchronization includes:

- **ILI7807S panel:** replaces missing weak OCP2138 calls with the LH8n
  `bias` GPIO/panel-I2C path, holds the reset GPIO until reset sequencing is
  complete, queries the touch gesture state before removing bias, sets panel
  height to 2460 in the header and DSC parameters, uses `MTK_LEGACY_LCM_DRV`,
  and unprepares the panel during shutdown.
- **Panel-I2C provider:** returns `-ENODEV` when the client is unavailable,
  removes recursive device unregistration from `.remove()`, and adds the
  case-sensitive `mediatek,I2C_LCD_BIAS` match and module table.
- **Touch integration:** adds `ft8726` to the Focaltech support list and renames
  the mediator export to `ops_mediator_call_tp_cmd_handle`, avoiding collision
  with the primary touch stack's `tran_call_tp_cmd_handle`.
- **AW862xx haptic:** obtains the enclosing driver object from the LED class
  device correctly in sysfs callbacks, uses `awinic_vibrator` to avoid the
  existing vibrator class-name collision, and unregisters the LED interface
  before draining the timer and work on removal.
- **AW22xxx LED:** checks prerequisite I2C operations before using register
  values, snapshots brightness with `READ_ONCE`/`WRITE_ONCE`, and unregisters
  the LED interface before cancelling its work.
- **CCCI RTC:** reads the `external-32k` nvmem cell, propagates deferred probing,
  retains the legacy DT fallback, and removes the duplicate `ccci_debug_enable`
  export.
- **Audio and flashlight baseline:** synchronizes the reconstructed FS1599
  register sequences and the AW36515 platform-pinctrl/I2C/flashlight-core
  integration. The remaining stereo routing, binding, and channel-state fixes
  are in `ddf6a9a51`, described below; synchronization alone did not fix them.

Both copies of staged drivers must stay synchronized. No P0 source or CI
behavior was reverted by the peripheral follow-up; XO-EXT was verified and
intentionally left at index `6`.

## Peripheral audit fixes (December 4, 2026)

Implemented in `ddf6a9a51` and `48dcaf738`, following the audit of `f80c4f770`.
Verified source build: [`CI run 47297961588`](https://github.com/naden01/android_kernel_tecno_lh8n_6_6/actions/runs/47297961588)
at `48dcaf738` — **569 modules, 0 build errors, 0 modpost warnings**.

### Goodix fingerprint binding

`device-modules/drivers/input/fingerprint/goodix/gf_spi_tee.c` uses the bound
SPI device's `of_node` for IRQ lookup and calls
`devm_pinctrl_get(&gf_dev->spi->dev)` directly. This avoids obtaining the
separate `/odm/fingerprint` node's pinctrl. Compatible-node searches remain
fallbacks when the bound device has no node.

The legacy primary pinctrl names are retained, with the LH8n `pinctrl-names`
as fallbacks: `tran_fp_pin_irq`, `tran_fp_reset_high`, `tran_fp_reset_low`, and
`tran_fp_spi_default`. The regulator lookup tries `vmch` to match the SPI
node's `vmch-supply`, then `fp_vdd_vreg`; deferred probing is propagated.
The first lookup is optional so a dummy supply cannot hide the legacy fallback.
Missing nodes and invalid required pinctrl states return errors, SPI-mode
selection failures are propagated, and the IRQ node reference is released.
`gf_probe()` checks the binding result and frees its SPI buffer on failure.
`gf_get_sensor_dts_info()` also accepts `tran_fp`. These changes do not establish
that the 6.6 driver can communicate with the installed fingerprint TA.

### FS1599 stereo and ASoC routing

`ports/peripherals/snd-soc-fs1599.c` gives `i2c3/fs15xx_pa@34` and
`i2c8/fs15xx_pa@35` distinct component-driver, DAI, stream, and DAPM output names
using `dev_name()`. Each output has a route from its playback stream. Playback
supports the machine driver's S32_LE backend format, and capture/reference mute
events do not change playback power. The playback mute callback drives the
amplifier startup/shutdown sequences through the linked codec DAIs.

Initialization now returns `-ETIMEDOUT` for an unmatched status, or the I2C
errno on transfer failure. Power transitions preserve individual errnos instead
of ORing negative values; `powered` changes only after a successful sequence.
Initialization failure remains nonfatal during I2C probe so the component can
register; playback retries initialization and propagates failures. The simplified
register sequence is still a reconstruction, not the complete stock FSM setup.

The routing changes are:

- `lh8n_overlay.dts` marks the source as `/plugin/`, labels both codec nodes,
  and gives each `#sound-dai-cells = <0>`.
- New `fragment@81` targets the base `sound` node's existing phandle `0x1e4`
  and sets its `mediatek,speaker-codec/sound-dai` to both codec labels. Generated
  local fixups relocate those references when the overlay is applied.
- `mtk-sp-spk-amp.c` detects available `foursemi,fs15xx` DT nodes and selects
  `MTK_SPK_FOURSEMI_FS16XX`, allowing the existing MTK speaker-link update path.
- The two codec-parse error branches in `mt6833-mt6359p.c` propagate
  `-EPROBE_DEFER`, allowing the card to retry when the codec components register.

Local DTB/DTBO compilation and `fdtoverlay` application confirmed that the merged
`sound-dai` references resolve to the two FS1599 nodes. Acoustic output, channel
assignment, and stock tuning remain on-device validation work.

### AW36515 flashlight state

`ports/peripherals/flashlights-aw36515.c` caches duty per channel and tracks the
enabled channels under its mutex. It asserts HWEN, waits 500–1000 microseconds,
then writes timing and cached torch/flash brightness before enabling output.
Duty updates while a channel is disabled do not issue I2C writes. Disabling one
channel preserves the other; HWEN goes low after the last channel is disabled.

Brightness tables are taken from the LH8n stock module: channel 0 has two levels
(maximum torch duty 0), and channel 1 has 30 levels (maximum torch duty 6).
`GET_DUTY_NUMBER`, `GET_MAX_TORCH_DUTY`, and `SET_TIME_OUT_TIME_MS` are implemented;
unknown ioctls return `-ENOTTY`. Per-channel delayed work applies timeouts and is
cancelled on removal; each channel defaults to a 100 ms timeout. Channel indices
and negative timeout/duration values are validated, and I2C failures are returned
to callers. `strobe_store()` temporarily disables the channel timeout, produces
a timed pulse, disables output, and restores the timeout, including when
`arg.level == 0`.

### HL7138 ADC state and XO-EXT verification

`ports/power/hl7138.c` sets `force_adc_en = true` only if the ADC-enable register
write succeeds. The existing `adc_lock` and P0 fault-stop behavior are preserved.

No XO-EXT edit was needed. `clkbuf-pmic.c` uses `xo-id` as an array index;
`dcxo-6359p.c` defines `[6]` as `EXTBUF7` with `XO_EXT_VOTE` and has no `[7]`.
Although `mt6359p.dtsi` contains `<7>`, the board's `xo-id = <0x06>` is the correct
index for this driver.

### Validation and source ownership

- Ran `bash scripts/apply_lh8n_ports.sh`; `diff -q`/recursive comparisons found
  zero drift across 80 staged source files, allowing the script's documented
  panel-name substitutions.
- Local fault-injection checks covered AW36515 HWEN ordering, channel isolation,
  duty queries, timeouts, level-zero pulses, and I2C failures; FS1599 checks
  covered status timeout, errnos, power flags, reference mute, nonfatal probe,
  and distinct stereo DAPM routes.
- CI compiled and linked all three peripheral modules, built the DTB/DTBO, and
  packaged the flashable images successfully. The complete logs contained no
  build errors or modpost warnings.

Future staged-driver fixes must be made in `ports/`, then synchronized and
committed with their `device-modules/` copies. Build and local-check success do
not replace on-device testing of the three peripherals.
