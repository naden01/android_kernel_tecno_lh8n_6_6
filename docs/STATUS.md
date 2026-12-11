# Build and port status

## December 11, 2026 — boot completed on `_b` (HWC 0x3c ABI fix, `1e10a65ed`)

`1e10a65ed` (CI run `48773425869`, build OK: 565 modules, 0 errors) was flashed
to `_b` as a KSU-patched `boot.img` plus the CI `vendor_boot.img`. Result:
**`sys.boot_completed=1`** for the first time on 6.6, `bootanim=stopped`,
SurfaceFlinger and `composer@2.3-service` stable, no composer tombstones,
thermal HAL running, KSU `su` = uid 0 `u:r:ksu:s0`, battery capacity 46%.

Why it works: the stock 5.10 HWC allocates `drm_mtk_layer_config` at **0x3c**
per layer (no `buffer_alloc_id`) and prefills `ovl_id = (uint32_t)-1`; this
kernel's struct is **0x48**. The 0x48-stride copy-back wrote HWC layer 1's
`ovl_id` as `0xffffffff`, so `HWCDisplay::beforePresent()` aborted with
`invalid index for client target`. The kernel now translates layer configs
both ways for the legacy ioctl ABI (compat keeps 6.6).

Evidence: `/home/naze/lh8n-debug/lh8n-6.6-logs-1e10a65ed.zip` (after/before
logs, dmesg, logcat, boot6.6.log, bat6.6.log, tombstones, pstore, screen.png).

### Open after boot: fingerprint HAL never registers

`hwservicemanager` aborts in `tryStartService()`/`getService()` for
`android.hardware.biometrics.fingerprint@2.1::IBiometricsFingerprint/default`:
`init.svc.vendor.fps_hal` is `running` but the interface is never registered,
`/dev/goodix_fp` does not exist, and each retry spawns threads until
hwservicemanager aborts (~9.5k threads observed), then it restarts.
`gf_spi_tee.ko` is loaded but never probes: the DT node is
`fingerprint { compatible = "mediatek,goodix-fp"; }` while `gf_of_match`
lists `tran_fp` and `goodix,goodix-fp`, and the only fingerprint SPI device is
`spi0.0` (`spi:tran_fp`). Camera `seninf_clk_open` oops remains suppressed by
`chmod 000 /dev/seninf`, not fixed.

## HWC layering-rule fix — December 9, 2026

The live `_b` `dmesg` (audit of `lh8n-logs-20261208-225054`) showed every
frame ended in `[HRT] gles invalid, disp:3, head:0, tail:0` →
`check_disp_info fail` → `layering_rule_start error:-14`. Vendor HWC
zero-fills the unused display slots, so `gtail >= layer_num` (`0 >= 0`)
rejected the whole frame. Three follow-on fixes ship with it:

- `check_disp_info()` only validates the GLES range when the slot has layers
  (`d6d68ad96`).
- `_copy_layer_info_from_disp()` skips `mml_cfg[][]` when the 5.10 HWC sends
  a NULL pointer (it does not know the field) and frees both per-display
  buffers on every error path; `set_disp_info()` normalizes empty slots
  (NULL input pointers, gles -1) so `rollback_to_GPU()` cannot hit
  `invalid gles_head:0` (`98d21216b`).
- `nq.c` reads `queue_size` once before the bounds check and modulo.

## Touch, thermal and gauge findings — December 9, 2026

- **FTS touch** (`096469b3a`): the FT8720 reports ROM id `0x8720`, but
  `fts_get_ic_information()` kept `rom_idl = 0x25`. `fts_fwupg_init()`
  selected the 0x8725 setting and `fts_check_bootid()` rejected the real
  chip, so fw recovery never downloaded and the IC stayed in boot mode.
  chip-id reads returned `0xef` and ESD reset the panel every 2.5 s
  (61 resets in the audit log). The detected id is now stored in
  `chip_idl`/`rom_idl`.
- **Thermal** (`f6b64766b`): `thermal_monitor.ko` is built and staged, but
  `thermal_interface.ko` was never enabled and the mt6833 overlay disables
  the device-modules thermal pass, so the vendor thermal HAL aborts with
  "ThermalHAL could not be initialized properly." The LH8n config now
  builds `thermal_interface.ko` and the MD `mtk-cl-scg-off` cooler.
- **Charger/gauge**: `xm ... enable charger ret = -95` logs the PE5+ algo
  state (`ALG_NOT_READY`), not the enable result; `charger_dev_enable()`
  still runs. `soc:0`/`coulomb service stop` happen because the kernel is
  in FG-daemon mode (`gm->algo.active == false`) until the vendor battery
  daemon sends FG daemon cmd 805, which needs a completed boot. Both are
  symptoms of the boot loop, not regressions.

## Live GPU/gralloc check on `_b` — December 7, 2026

The phone was reachable over adb on slot `_b`, kernel
`6.6.118-android15-8-g4d05d8779bfd-4k #8` (built `2026-12-07 13:43:03 UTC`).
It shows a static image and `sys.boot_completed` is unset; SurfaceFlinger
restarts continuously.

- The GPU kernel stack is loaded: `mali_kbase_mt6833_r49`, `mali_mgm`,
  `mali_prot_alloc`, `ged`, `mtk_gpu_qos`, `mtk_gpufreq_mt6833` and
  `mtk_gpu_hal`. `/dev/mali0` exists.
- EGL reports `Mali-G57 MC2`, `OpenGL ES 3.2 v1.r38p1`; the Vulkan RenderEngine
  also initializes (`GaneshVkRenderEngine::create` succeeds). The GPU is not
  failing to initialize.
- SurfaceFlinger aborts with `output buffer not gpu writeable` after
  `GraphicBufferAllocator` fails:
  `(1080 x 2460) format 1 usage 1a00: 5` and
  `(384 x 384) format 1 usage 300: 5`. Error 5 is the allocator HAL's
  `UNSUPPORTED` result; the allocator maps any `mali_gralloc_buffer_allocate`
  failure to it.
- A local aarch64 test opened all four `/dev/dma_heap` nodes (`system`,
  `system-uncached`, `mtk_mm`, `mtk_mm-uncached`) and allocated both sizes,
  including `O_RDWR`-created dmabuf fds. The kernel dma-heap allocation path
  therefore works.
- The allocator HAL's real errno is hidden by
  `persist.log.tag.gralloc4=S`. The HAL cannot be restarted without root, and
  `su` is not present on this build.
- The working 5.10 kernel's own embedded config has `# CONFIG_ION is not set`,
  and its Mali kernel module is `r32p1` while the vendor userspace is
  `r38p1`. Neither `/dev/ion` nor an exact Mali kernel/userspace version match
  is therefore a 6.6-only regression.

Next useful evidence: a root-enabled debug vendor_boot (for the allocator
errno and dmesg), or booting the same Axion userspace on the 5.10 kernel to
separate a ROM/vendor mismatch from a 6.6 kernel regression.

## GPUFreq/GCE/clock review — December 7, 2026

HEAD `c5f5d77d4` before this documentation update. No adb device was connected
(`adb devices` was empty), so nothing was boot-tested and no boot-success claim
is made.

Committed:

- `2c2f2b96b` gpufreq `clk_fhctl` now points at apmixedsys
  `CLK_APMIXED_MFGPLL` (clock index 9).
- `68137843c`, `40b4e4f02` boot-contract coverage, now asserting that the sixth
  gpufreq clock is the apmixedsys MFGPLL specifier.
- `f1876b06e` boot module load list de-duplicated by resolved `.ko`.
- `c5f5d77d4` `mml_disp_done_event` mapped to GCE software token 699.

Evidence: pstore `console-ramoops-0`, SHA256
`9273e6bc54a3950afa086b447fba6fd634c5d1d0ad0552c9545adbb8ddf09abf`, ends in
`[ABORT]: fail to get clk_fhctl (-2)` and
`kernel BUG at .../gpufreq/v2_legacy/include/gpufreq_common_legacy.h:221` from
`__gpufreq_abort`/`__gpufreq_pdrv_probe`.

GCE events: `mt6833-gce.h` (also the public MT6833 5.10 OSS headers) defines no
hardware event for `disp_mutex0_sof2`, `disp_aal2_eof`, `disp_ufbc_wdma1/3_eof`,
`disp_ovlsys_ufbc_wdma0_eof` or MML. Those driver slots are generic/optional on
this SoC. `mml_disp_done_event` is the one event the 6.6 trigger loop always
sets and clears, so it is the only one mapped; 699 is the software token used
by MT6899/MT6991 and is unused in `mt6833-gce.h`.

Clock indices: the merged-DT test checks every MT6833 clock specifier against
its provider's `*_NR_CLK` and passes. The 21 runtime
`of_clk_src_onecell_get: invalid clock index` messages therefore come from
clock lookups that are not plain DT `clocks` properties; the provider-name
diagnostic is still required on-device.

Peripheral DT comparison: the `extcon_usb`, charger, MMC, thermal-sensor,
gauge and SPMI nodes match the working 5.10 vendor DT extracted from the
Lineage OTA `vendor_boot.img` (SPMI's `-m` compatible is the 6.6 driver's match
string). The remaining thermal-HAL, gauge-IRQ, extcon and MMC items are not DT
regressions and still need a live device.

## Live bugreport on the guard build — December 6, 2026

A `_b` bugreport on kernel `#8` (`13:46:52 UTC`) shows Trustonic 500 working
(`8.3`, `500a`, `nq_start` success, Keymaster TA 401) and the LCD backlight PWM
probe succeeding. It still contains the NULL DSC write at
`mtk_crtc_attach_ddp_comp+0xf4` (`x9 = 0`, write fault). The guard module’s
disassembly has a `cbz` before that store, so the loaded `mediatek-drm.ko`
likely predates the guard. Reflash `boot`, `vendor_boot` and `dtbo` from one CI
run before treating this as a guard failure.

The GPU group is now staged in vendor_boot (`5aff2f182`), because the 5.10
vendor modules on the device rejected the 6.6 `mali`/`mtk_gpu_hal` modules with
a `struct module` size mismatch. CI run `47668144659` passed with the GPU group
in `vendor_boot`’s `modules.load`. Boot verification is pending.

## 6.6 `_b` boot captured — December 6, 2026

A root adb window on slot `_b` produced the first real log from the 6.6 kernel
(`6.6.118-android15-8-g4d05d8779bfd-4k #7`, built `05:16:59 UTC`). MT6359P/UFS
is now working: the Samsung UFS LUNs enumerate and `init` second stage starts at
`4.697 s`. Android then enters recovery at `7.214 s` with
`--reason=init_user0_failed`, so the kernel boots but userdata initialization
fails.

The leading kernel-side failure is Trustonic:

```text
Trustonic TEE: ERROR -22 __smc: fc_vm_create failed (1)
Trustonic TEE: ERROR -22 mobicore_start: NQ start failed
[rpmb] rpmb_gp_open_session, mc_open_device failed: 16
```

The working 5.10 boot uses `mcDrvModule` 8.3 with
`t-base-MTK-A64-Android-500a-V003` and starts NQ successfully. The 6.6 driver is
`Kinibi-FFA-A-610a-V006`, so its FF-A `fc_vm_create` path is incompatible with
the device's older 500a TEE firmware. The 500 driver is now ported and selected
(`bda4d941d`, `9ba26276d`, `e6934b709`); CI run `47636720309` succeeded with
`CONFIG_TRUSTONIC_TEE_VERSION="500"`, and the built module carries the
`t-base-MTK-A64-Android-500a-V003` tag. The 610 workaround was reverted
(`313e10824`). Boot verification is still pending. The panel VDD phandle was
also removed (`1c3713f7c`), `rt-pd-manager` got its `nr-port` (`f5bbbba68`),
MMQoS got `#interconnect-cells` (`90a656d53`), and Focaltech accepts `0x8720`
(`7444e5cd9`). The Trustonic notification queue UBSAN trap is fixed
(`78e043117`), and display PWM now uses the driver-matched
`mediatek,mt6853-disp-pwm` compatible (`995bdb40b`); CI run `47648518265`
passed. The CRTC DSC attach path now guards the absent standalone DSC components
(`b61d055f9`); CI run `47655801671` passed. No userdata wipe was performed.

## On-device boot result — December 6, 2026 (build #7 retest, 03:22 UTC)

The kernel now reaches 14 s. UFS still defers on `vcc` (`-517`) and first-stage
`init` exits 127 because it cannot find `boot_b`, `metadata`, `super`, `tranfs`
and the `vbmeta*` partitions. Root cause: the MT6359P regulator children kept
5.10 names, so phandle lookups never resolved. Fixed in `91e4f4ee6`. This pass
also supplied the MMQoS common VCORE regulator (`f8c391453`) and wired DSI
PHY0 into the DRM power domains (`9e4093695`).

The log also repeats Trustonic `fc_vm_create`, Focaltech `0x8720`, DSI panel
deferral, fuel-gauge IRQ, clock-buffer `of_node`, MMDVFS debug and SPMI noise.
Those need working-device evidence or a retest after the regulator fix. A fresh
on-device boot is still required; the 14 s log predates these fixes.

## Earlier on-device boot result (build #7, 02:19 UTC)

`console-ramoops-0` now reaches 2.96 s. The panel-bias I2C conflict is gone
(`mtk_drm_gateic_init ret:0`) and all 13 LARBs bind. The fatal chain moved to
EMI MPU: the v2 driver reads `ctrl-intf`/`clear-md`, but the board only had the
5.10 underscore names, so probe returned `-ENXIO` and `emi_mpu_test` aborted
first-stage init. Fixed in `475599920`; `049bdfe00` makes the debug-only
`emi_mpu_test` init non-fatal and NULL-guards its exit.

The same pass fixed the duplicate UFS `ufs_device_wlun` registration
(`de14b2c61`), disabled the non-ACKing HL7138 slave at `0x54`, and added MT6360
`pwr-off-seq` (`520c22b92`). The clock audit found no out-of-range DT clock
index; all 21 runtime `invalid clock index N` values equal a provider's
registered count. Remaining: Trustonic, Focaltech, DSI deferral, fuel-gauge IRQ,
clock-buffer MFD `of_node`, SPMI noise, and optional MMDVFS debug supplies.

## Earlier on-device boot result (build #6, 00:58 UTC)

The latest ramoops console (`console-ramoops-0`) reaches 2.79 s. HL7138 now
probes successfully, confirming the `83e97eb82` charger drvdata fix. The panic
is caused by first-stage `init` exiting 127 after `mediatek_drm_gateic` cannot
register its I2C driver: `tran_drm_panel_i2c` already owns the name
`I2C_LCD_BIAS` (`-16`). Commit `0e0f3b04a` gives the Transsion driver a unique
name. The same pass fixed the `pd_adapter` port count, MT6360 bootmode, MMDVFS
VCORE supply, invalid NFC I2C children and the unconfigured EMI ISU node, and
verified that no board clock index exceeds its provider's clock count. See
[Console triage](PHASE2_BRINGUP.md#console-console-ramoops-0-triage--december-6-2026).
A fresh boot test is still required; Trustonic `fc_vm_create` and Focaltech
`0x8720` remain unresolved pending working-device evidence.

## Earlier console result (`console-ramoops-0-1`)

The earlier ramoops console (build `#6`, built `2026-12-05 23:41:04 UTC`)
reaches 2.70 s and panics in the HL7138 probe. That image predates the
`83e97eb82` charger drvdata fix. It also showed the IOMMU
`mediatek,smi-supply`, CMDQ `default-tokens`, MT6360/MTK-CTD, `extcon_usb`
VBUS and duplicate `pd_adapter` binding problems, which are now corrected.

## Earlier on-device boot result — December 5, 2026

The supplied ramoops console from the December 4 build records first-stage
`init` exiting with status 127 and a kernel panic at about 0.65 seconds. This
confirms an early reboot loop. The SCPSYS duplicate provider, missing PMIC-wrapper
resource, and legacy log-store header mismatch are covered in
[Phase 2 bootloop triage](PHASE2_BRINGUP.md). The corrections passed CI run
`47494288930`; a fresh on-device boot test is still required. The green build
below is not proof of successful boot.

## Latest verified source build — December 5, 2026

- Source commit: `dfbcabfd4458ced7239be793d0989bc7baa588f2`.
- CI: [`47494288930`](https://github.com/naden01/android_kernel_tecno_lh8n_6_6/actions/runs/47494288930),
  **success**; completed at `2026-12-05 08:01:02 UTC`.
- **568 modules, 0 build errors, 0 modpost warnings**. All external-module
  steps returned `0`; `logs/build.txt` ends with `BUILD OK`.
- The complete build-log artifact was checked, including the compile and link
  entries for `gf_spi_tee.ko`, `snd-soc-fs1599.ko`, and
  `flashlights-aw36515.ko`.
- Kernel/module artifacts and flashable `boot.img`, `vendor_boot.img`, and
  `dtbo.img` were packaged and uploaded successfully.
- Local validation: `bash scripts/apply_lh8n_ports.sh`, zero drift across 80
  staged source files, and the Kbuild, legacy/64-bit log-header ABI, and
  merged-DT regression checks all passed.
- Downloaded artifacts confirm `CONFIG_MTK_LOG_STORE_LEGACY=y`, both wrapper
  register ranges, the real SCPSYS modules, and the absence of the dummy module.
  `mtk-scpsys-mt6833.ko` declares its dependency on `mtk-scpsys`.
- `dfbcabfd4` contains the boot-triage corrections. The previous peripheral
  baseline, `48dcaf738` / CI run `47297961588`, built 569 modules; removing the
  conflicting dummy SCPSYS module accounts for the new count of 568.
- The `ddf6a9a51` P1 fixes and `48dcaf738` HL7138 ADC-state fix remain present.
  See [port details](PORT_DETAILS.md#peripheral-audit-fixes-december-4-2026) for
  their earlier DT and FS1599/AW36515 fault-injection checks.
- The [P0 and integration fix record](PORT_DETAILS.md#boot-safety-dt-and-ci-audit-fixes-december-4-2026)
  covers the preserved changes from `5577f2f7b`, `d2f4f9413`, `37dbaa9af`, and
  `f80c4f770`, including touch, charging, panel, DT, source-sync, and CI fixes.

These results verify the build and the listed local checks. They do not establish
on-device functionality or daily-driver readiness. Older build counts and device
observations below are retained with their historical context.

## Green

- 6.6 GKI `Image` and `Image.gz` built; use the verified CI run's artifact summary
  for build-specific sizes and SHA256 hashes.
- External module build: **568 modules**, all steps `rc 0` (CI run `47494288930`).
- Required ported modules are present:
  - `tran_touch.ko`, `focaltech_noflash_common.ko`, `ilitek_common.ko`
  - `panel-ft8726-fhdp-dsi-vdo-tm-lh8n.ko`
  - `panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.ko`
  - `tran_drm_panel_i2c.ko`
  - `tran_common_class.ko`, `hl7138.ko`
  - `gf_spi_tee.ko`, `mcDrvModule.ko`
  - `snd-soc-fs1599.ko`, `flashlights-aw36515.ko`
- Trustonic FF-A exit fix applied in
  `device-modules/drivers/tee/gud/610/MobiCoreDriver/main.c`.
- Board DT & DTBO:
  - `lh8n.dts` updated for 6.6 MT6833 bindings (`mediatek,mt6360`, `mediatek,mt6360-{chg,adc,led}`, `regulator { compatible = "mediatek,mt6360-regulator"; }`, `mediatek,mt6360_typec`, `mediatek,mt6833-spmi-m`, `mediatek,mt6833-clkbuf` controller and `mediatek,mt6359p-clkbuf` PMIC, `mediatek,mt6853-cqdma`, `mediatek,scp-dvfs`, `mediatek,usb-boost`, `mediatek,dmaheap-mtk-sec-region`, `mediatek,battery manager`, `mmdvfs-dvfsrc-vcore-supply`).
  - `scripts/build_lh8n_ports.sh` compiles `lh8n_overlay.dts` into `dtbo.img`
    (82 fragments: 81 stock fragments plus `fragment@81` for stereo codec routing).
- Release/vermagic controlled:
  `6.6.118-android15-8-g4d05d8779bfd-4k`, SCM `g4d05d8779bfd`.
- Staged package produced with depmod metadata (`modules.dep`,
  `modules.alias`, `modules.softdep`) and pruned load lists.
- PMIC wrapper supplies both `pwrap` and `spi_mst`; LH8n uses the legacy
  32-bit bootloader log-store header. Only the functional SCPSYS core is built.

## Known limitations

- The original inventory identified 39 stock modules without published source
  (`GAP_MATRIX.md`, `RE_DEEP_DIVE.md`). Reconstructed ports are buildable, but
  their runtime coverage varies; source availability and successful compilation
  are not proof of full stock behavior.
- Packaging reports **12 stock load-list entries without a matching built `.ko`**:
  `mkp.ko`, `dbgtop-drm.ko`, `mtk_mm_heap.ko`, `mtk-mml-legacy.ko`,
  `et5904.ko`, `meta.ko`, `regmap-spmi.ko`, `mtk-mmc-autok.ko`, `pidmap.ko`,
  `isee.ko`, `rt-regmap.ko`, and `rt4831a_drv.ko`. This is the
  stock-list-to-build comparison, not a report of 12 failed builds or 12 built
  modules missing from the package. CI run `47831287344` reports the same list.
  `et5904.ko` remains a real functional gap: it supplies `ET5904LDO16` to
  `panel1@0` and the camera LDOs and still needs a 6.6 driver port.
- Fingerprint TA communication, both stereo speakers, independent flashlight
  channels/timeouts, and charging error recovery still need on-device checks
  with the new 6.6 images.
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

1. Use the flashable images from the verified source build above and check the
   recorded artifact sizes and hashes before testing.
2. Keep vendor ramdisk below LK's 64 MiB window (`--strip-recovery` variant).
3. Decide the intended LK version for the inactive slot and verify by hash;
   unsigned test images are safest with the older B LK's full AVB bypass set.
4. Flash inactive slot only, with a verified 5.10 fallback.
5. Validate the peripheral fixes on the test build: fingerprint probe/TEE,
   left and right speaker playback, flashlight channel isolation and timeout,
   then charging and the remaining camera/haptic/LED gaps.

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

This comparison used the earlier 595-module build; it is not the module count or
load-list coverage of CI run `47297961588`.

- **Live `lsmod`:** `308 / 327` loaded modules match the `595` built 6.6 `.ko` modules (plus `fmradio_drv_mt6631` → `fmradio_drv_mt6631_6635.ko`, and built-in `=y` equivalents `CONFIG_REGMAP_SPMI=y`, `CONFIG_MTK_GPUFREQ_V2=y`, `CONFIG_MTK_LPM_DBG_COMMON=y`).
- **Live `/vendor/lib/modules/modules.load`:** `144 / 153` entries match built 6.6 `.ko` modules. The 9 remaining entries are `adaptive-ts.ko` (superseded by `tran_touch.ko` + `focaltech_noflash_common.ko` + `ilitek_common.ko`), `defrag_gc_ko.ko` / `dev_gc.ko` / `read_ahead.ko` (4.19 storage helpers), `mtk_gpufreq_wrapper.ko` (`CONFIG_MTK_GPUFREQ_V2=y`), `atf_logger.ko`, `gpueb.ko`, `mtk_mdpm.ko` (`CONFIG_MTK_MDPM_LEGACY=m`), and `thermal_interface.ko`.
- **Live DT hardware check:** `et5904@28` (`compatible = "tran,et5904"`) is present in `lh8n.dts` / `lh8n_overlay.dts` and loaded on 5.10 (`et5904.ko`); it supplies `ET5904LDO16` for `panel1@0` (`vdd-supply`) as well as camera LDOs, and still needs a 6.6 driver port.
- **Repack & packaging alignment:** `scripts/build_flashable_images.py` resolves transitive 6.6 `depmod` dependencies, orders touch modules before panels (`EARLY`), stages 2nd-stage `/vendor/lib/modules/` (`vendor_modules/`), and checks `vendor_boot.img` partition limits. `scripts/repack_images_lineage.py` preserves v4 `bootconfig`, fixes `--live-only`, and aligns `ALIASES`/`PRESERVE` with `scripts/package_lh8n.py`.

## Post-audit fixes applied

- **Boot & DT:** Compiled `lh8n_overlay.dts` into `dtbo.img`; migrated `lh8n.dts` MT6360, SPMI, CLKBUF, CQDMA, SCP-DVFS, USB-boost, sec-heap, battery-manager, and MMDVFS bindings to 6.6; added `vendor_modules/` staging and transitive `depmod` resolution.
- **Panics & symbol collisions:** Fixed `aw862xx_haptic.c` `container_of` panic, UAF, and `/sys/class/leds/vibrator` name collision; fixed `panel-ili7807s` weak-symbol NULL jump, `reset_gpio` use-after-put, `bias` GPIO probe, `1080x2460` resolution, and `lcm_shutdown`; fixed `panel-ft8725` `lcm_prepare`/`lcm_shutdown` and `get_mode_by_id()` NULL check; fixed `tran_touch` cross-thread mutex & async init; fixed `tran_drm_panel_i2c` `.remove()` & `"mediatek,I2C_LCD_BIAS"` match; renamed `opsMediator` `ops_mediator_call_tp_cmd_handle`; removed colliding/obsolete stubs (`camera_rsc_isp60`, `mtk-mmc-autok`, `mtk_mm_heap`) and 22 orphan files in `device-modules/drivers/misc/`.
- **Safety & peripherals:** Fixed `hl7138.c` `TDIE`/`VTS` ADC formulas, `CHARGER_DEV_NOTIFY_*` enums, fault IRQ unmasks, `force_adc_en`, and `.kick_wdt`; implemented real I2C init/startup/shutdown in `snd-soc-fs1599.c`; wired `flashlights-aw36515.c` `platform_driver` (`pinctrl`) + `i2c_driver` (`"mediatek,strobe_main"`) + `flashlight_dev_register_by_device_id`; aligned `gf_spi_tee.c` with `"tran_fp"` DT/pinctrl; updated `ccci_rtc.c` to read `external-32k` nvmem cell; fixed `leds-aw22xxx.c` error handling and locking.

### December 4 peripheral audit follow-up

- `ddf6a9a51` fixes the remaining Goodix binding, FS1599 stereo/ASoC wiring,
  and AW36515 sequencing/channel bugs. `37dbaa9af` had synchronized the earlier
  source versions; it did not contain these follow-up fixes.
- `48dcaf738` sets `hl7138.force_adc_en` only after the ADC-enable write succeeds,
  while retaining the existing `adc_lock` protection.
- XO-EXT stays at `6`: `clkbuf-pmic.c` indexes the `dcxo-6359p.c` table directly,
  and `[6]` is `EXTBUF7`/`XO_EXT_VOTE`; there is no `[7]`. The `<7>` in
  `mt6359p.dtsi` does not justify changing the board's correct zero-based index.
- The P0 fixes from `5577f2f7b`, `d2f4f9413`, `37dbaa9af`, and `f80c4f770`
  remain intact, including touch work ordering, HL7138 fault safety, panel bias
  guards, 6.6 base-DT bindings, stale-module cleanup, and the tools-cache `-v2` key.
