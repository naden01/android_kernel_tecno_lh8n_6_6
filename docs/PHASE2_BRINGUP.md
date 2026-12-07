# Phase 2 hardware bringup

## Live GPU/gralloc check on `_b` — December 7, 2026

Kernel `6.6.118-android15-8-g4d05d8779bfd-4k #8` is running on `_b` with adb
alive, but SurfaceFlinger restarts continuously and the screen stays static.
The GPU modules are loaded and both the GL (`Mali-G57 MC2`, `r38p1`) and
Vulkan RenderEngine initialize. The abort is `output buffer not gpu writeable`
after gralloc rejects `1080x2460 usage 1a00` and `384x384 usage 300` with HIDL
error 5 (`UNSUPPORTED`).

Direct dma-heap allocation of both sizes succeeds from all four heaps, so the
kernel heap itself is not the failure. The allocator HAL's errno is suppressed
by `persist.log.tag.gralloc4=S`, and the HAL cannot be restarted without root.
The 5.10 working kernel also has `CONFIG_ION` disabled and used Mali `r32p1`
with `r38p1` userspace, so neither missing `/dev/ion` nor the Mali version gap
is proven causal. Collect the allocator errno and dmesg with a root-enabled
debug vendor_boot, or boot the same userspace on 5.10, before changing the GPU
stack.

## GPUFreq abort and GCE event review — December 7, 2026

The latest pstore (`console-ramoops-0`, SHA256
`9273e6bc54a3950afa086b447fba6fd634c5d1d0ad0552c9545adbb8ddf09abf`) shows
`mtk_gpufreq_mt6833` aborting in probe with
`fail to get clk_fhctl (-2)` followed by a BUG at
`gpufreq_common_legacy.h:221`. `2c2f2b96b` adds the sixth gpufreq clock
(`apmixedsys` `CLK_APMIXED_MFGPLL`, index 9) and `40b4e4f02` asserts that
specifier. The pstore predates these commits; a fresh boot is required.

The same review found that MT6833's GCE event table has no UFBC-WDMA, AAL2,
`MUTEX0_SOF2` or MML hardware events. `c5f5d77d4` therefore maps only
`mml_disp_done_event`, which the 6.6 trigger loop always sets and clears, to
software token 699. The other missing-event log lines are optional generic
slots and are not given invented numbers.

The merged-DT clock check still passes for every MT6833 clock specifier, so
the remaining `invalid clock index` messages need the planned
provider-name/index diagnostic on a live boot. No device was connected during
this review, so none of these changes is boot-verified.

## Guard-build bugreport check — December 6, 2026

A live bugreport from `_b` on kernel `#8`, built `2026-12-06 13:46:52 UTC`,
confirms:

- Trustonic 500 starts successfully: `mcDrvModuleApi version is 8.3`,
  `t-base-MTK-A64-Android-500a`, `nq_start` succeeds, and the Keymaster TA 401
  loads.
- The LCD backlight PWM probe completes and registers one LED, so the endless
  `-517` retries are gone.
- The kernel log still records a NULL write at
  `mtk_crtc_attach_ddp_comp+0xf4` with `x9 = 0` and `WnR = 1`. Disassembly of the
  CI guard module shows a `cbz` before that DSC store. The loaded
  `mediatek-drm.ko` therefore appears to predate the guard, despite the new
  kernel. Reflash `boot`, `vendor_boot` and `dtbo` from the same CI run before
  concluding that the guard itself failed.

The GPU group was also missing at runtime: the 6.6 modules were staged for
`/vendor/lib/modules`, but the device still had the 5.10 set there, producing
`.gnu.linkonce.this_module section size must match ...` for `mtk_gpu_hal` and
`mali`. `5aff2f182` moves the GPU group into the vendor_boot staging. CI run
`47668144659` passed; its vendor_boot has 218 modules and its load list
contains the mali/GPU group. Boot verification is still pending.

## First real 6.6 `_b` boot log — December 6, 2026

A temporary debug vendor ramdisk (adb key plus `service.adb.root=1`) was used on
slot `_b` only. The captured dmesg is from
`6.6.118-android15-8-g4d05d8779bfd-4k #7`, built `2026-12-06 05:16:59 UTC`.

- MT6359P/UFS is fixed: the Samsung UFS device enumerates as a 256 GB disk and
  `init: init second stage started!` appears at `4.697 s`.
- At `7.214 s`, Android enters recovery:
  `--prompt_and_wipe_data, --reason=init_user0_failed`.
- Trustonic fails first:
  `fc_vm_create failed (1)` → `NQ start failed` → `mc_open_device` error, and
  RPMB session open fails with `16`.
- The working 5.10 dmesg shows `mcDrvModule` 8.3,
  `t-base-MTK-A64-Android-500a-V003`, a successful `nq_start` at SSIQ `0x46`,
  and later Keymaster TA traffic. The 6.6 driver is
  `Kinibi-FFA-A-610a-V006`, so the FF-A fastcall path does not match the older
  500a TEE firmware on this device.
- Non-fatal in the same log: Focaltech still rejects `0x8720`, `mtk-dsi`
  still defers for the panel, and the fuel-gauge IRQ request fails.

The evidence identifies a driver/firmware generation mismatch. `bda4d941d`
ports `gud/500` to 6.6 and selects `CONFIG_TRUSTONIC_TEE_VERSION="500"`;
`9ba26276d` and `e6934b709` fix the 6.6 API changes, and `313e10824` reverts the
now-unused 610 VM-create workaround. CI run `47636720309` built it successfully,
the config contains version `500`, and `mcDrvModule.ko` contains
`t-base-MTK-A64-Android-500a-V003-...`. It is not boot-tested yet.

Also in this pass: `1c3713f7c` drops the bogus panel `vdd-supply`,
`f5bbbba68` adds `nr-port` to `rt-pd-manager`, `90a656d53` adds MMQoS
`#interconnect-cells`, and `7444e5cd9` accepts the Focaltech `0x8720` id.
`78e043117` makes the Trustonic notification array flexible and bounds-checks
the queue size, fixing the UBSAN trap in `nq_session_notify()`. `995bdb40b`
changes display PWM to `mediatek,mt6853-disp-pwm`, which the 6.6 driver matches;
the old `mt6833-disp-pwm` name caused the endless backlight `-517` retries.
CI run `47648518265` passed. `b61d055f9` guards the missing standalone
DSC0/DSC1 DDP components in the CRTC attach path; MT6833's DSI driver handles
DSC internally. CI run `47655801671` passed. No userdata wipe was performed.
A temporary clock-provider diagnostic is still pending a boot capture.

## UFS/regulator bootloop triage (build #7 retest) — December 6, 2026

Input: `/home/naze/console-ramoops-0`, 2638 lines, built
`2026-12-06 03:22:32 UTC`. It reaches 14 s, then first-stage `init` exits 127
because the UFS-backed partitions are missing.

| Finding | Root cause | Change |
| --- | --- | --- |
| UFS `vcc get failed -517`, repeated probe defer | MT6359P regulator descriptors match DT child node names. The board kept `ldo_vemc`, `buck_vcore`, etc., so the regulators never got OF nodes and every supply lookup deferred. | `91e4f4ee6` renames all 42 children to the 6.6 names and updates `__symbols__`. |
| `get common(0) reg fail` | MMQoS common SMI node lacked `mmdvfs-dvfsrc-vcore-supply`. | `f8c391453` supplies the DVFSRC VCORE regulator. |
| `can't match dsi_phy0 device node` | DRM PD lookup uses `pd-names`/`pd-others`; the display node had neither. MT6833 only has MIPI TX0, so only `dsi_phy0` can be described. | `9e4093695` adds `pd-names = "dsi_phy0"` and `pd-others = <&mipi_tx_config0>`. |

`dsi_phy1` and `mminfra_in_dpc` have no MT6833 device nodes; the driver logs
and continues when they are absent. The panel still defers because the UFS boot
never reaches second-stage modules; re-check after the regulator fix.

The clock range regression was extended to `assigned-clocks` and
`assigned-clock-parents` (`cba1cfa46`). A temporary runtime diagnostic was not
added because no on-device rebuild/capture is available here.

## Console `console-ramoops-0` triage — December 6, 2026

Input: `/home/naze/console-ramoops-0`, 1577 lines. Kernel build `#6`, built
`2026-12-06 00:58:14 UTC`. It reaches 2.79 s, then first-stage `init` exits 127
and the kernel panics.

### Build #7 (02:19 UTC)

Input: same path, 1725 lines, build `#7`, built `2026-12-06 02:19:38 UTC`. It
reaches 2.96 s. The panel-bias I2C conflict and IOMMU probe errors are gone:
`mtk_drm_gateic_init ret:0` and all 13 LARBs bind.

| Finding | Root cause | Change |
| --- | --- | --- |
| Panic after `emi_mpu_test` | The v2 EMI MPU driver reads `ctrl-intf`/`clear-md`; the board had only `ctrl_intf`/`clear_md`. Probe returned `-ENXIO`, the test module could not find the driver, and init exited 127. | `475599920` adds the 6.6 names beside the old ones. `049bdfe00` makes the debug-only test init log and return 0, with a NULL-guarded exit. |
| `Driver 'ufs_device_wlun' is already registered` | The Xiaomi UFS copy registered the same driver name as the 6.6 GKI UFS core. | `de14b2c61` treats `-EBUSY` as already registered and stops printing a misleading pass line. |
| HL7138 slave `0x54` I2C ACK error | The `0x54` part does not respond; `0x55` master and `0x66` slave probe successfully. | `520c22b92` disables the unpopulated `0x54` node. |
| MT6360 regulator `Failed to parse pwr-off-seq` | The driver reads `pwr-off-seq`; the node lacked it. | `520c22b92` adds `[00 00 00 00]`, matching the MT6833 reference. `sdcard-hlact` is left at its documented default. |

The clock audit was repeated against the build #7 log. Every clock specifier is
still below its provider's registered count, and the 21 reported indices are
exactly the providers' counts (one-past-the-end probes). A diagnostic rebuild
was not possible without an on-device capture.

Still unresolved from this log: Trustonic `fc_vm_create`, Focaltech `0x8720`,
DSI panel deferral, fuel-gauge IRQ request, clock-buffer MFD `of_node`, SPMI
noise, and optional MMDVFS debug supplies.

### Build #6 fixes

| Finding | Root cause | Change |
| --- | --- | --- |
| Panic after `mediatek_drm_gateic` init | `tran_drm_panel_i2c` registered the I2C driver name `I2C_LCD_BIAS` first, so gateic's registration returned `-EBUSY` and init exited 127. | `0e0f3b04a`: rename the Transsion driver to `I2C_LCD_BIAS_TRAN`. DT matching still uses the compatible table. |
| HL7138 NULL dereference | Fixed earlier by setting `charger_device::driver_data`. | Confirmed in this log: `hl7138_i2c_probe successfully` for `6-0055` and `6-0066`. The `6-0054` slave still fails device-info detection. |
| `pd_adapter ... read nr-port property fail(-22)` | The node had `boot_mode`/`adapter-name` but no `nr-port`. | Added `nr-port = <1>`. |
| MT6360 boot mode lookup | `mt6360_get_boot_mode()` reads `bootmode` from the charger node. | Added `bootmode = <0x56>` (`/chosen`). |
| `irq_nfc` rejected by i2c core; `nfc@08` returned `-16` | `irq_nfc` had no `reg` but was an I2C child; `nfc@08` collided with `st21nfc@08`. | Removed the unused `irq_nfc` node/symbol/fixup and disabled the duplicate `nfc@08`. |
| `emiisu_drv: No ctrl_intf`, probe `-22` | The 6.6 EMI ISU driver requires `buf_size`, `buf_addr`, `ver_addr`, `con_addr`; the board node has only `ctrl_intf`. The same-tree MT6833 node is also incomplete. | Disabled the debug-only node rather than invent addresses. |
| MMDVFS `supply _vcore not found` | The driver requests `_vcore` in addition to `dvfsrc-vcore`; the board only described the latter. | Added `_vcore-supply = <&buck_vcore>` (`0x66`), matching MT6761/MT6765. |

### Clock indices

Every `clocks = <phandle index>` specifier in the merged board DT was mapped to
its provider and compared with that provider's `NR_CLK` from
`dt-bindings/clock/mt6833-clk.h`. **No referenced index is out of range**
(old index → new macro: none), and all 92 clock-name entries match the
provider and index used by the same-tree `mt6833.dts`. The repeated
`of_clk_src_onecell_get: invalid clock index N` messages each report `N` equal
to a provider's `NR_CLK`, i.e. a one-past-the-end probe, not a DT reference.
A regression now asserts the range invariant.

### Still open

- `mtk-dsi ... Waiting for bridge or panel driver`: deferred probes until the
  panic. A complete log is needed before changing panel/DSI code.
- Trustonic `fc_vm_create` returned `MC_FC_RET_ERR_INVALID`; no working 5.10
  TEE log is available.
- Focaltech reads `0x8720` and rejects it. The stock module advertises both
  FT8720 and FT8726, but the working device's actual chip id is not captured.
- MMDVFS `fmeter-id`/`clk-offsets` are optional debug properties and are also
  absent from the MT6761/MT6765 reference nodes.

All 14 boot-contract tests pass on this host.

## Console `console-ramoops-0-1` triage — December 6, 2026

Input: `/home/naze/console-ramoops-0-1`, 1721 lines. Kernel
`6.6.118-android15-8-g4d05d8779bfd-4k` build `#6`, built
`2026-12-05 23:41:04 UTC`. The log ends in an mrdump panic at 2.70 s.

### Fixed in this pass

| Finding | Root cause | Change |
| --- | --- | --- |
| HL7138 NULL dereference in `__hl7138_i2c_read_block` from `hl7138_rfc_reset` | `charger_device_register()` stored the chip pointer only in `dev` drvdata, while `charger_dev_get_drvdata()` reads `charger_device::driver_data`. | Already fixed at HEAD by `83e97eb82` (`chg_dev->driver_data = devdata`). The log predates that commit by ~27 minutes, so the same oops is expected from this image. Verified in source; not yet boot-tested. |
| `mtk_iommu: can't find smicomm_node phase1`, probe `-22` | The decompiled 5.10 LARB/common nodes only had `mediatek,smi`. `mtk_iommu.c` and `mtk-smi.c` read `mediatek,smi-supply` with one cell per phandle. | Added `mediatek,smi-supply` beside every existing `mediatek,smi`, preserving each phandle and adding the required `0` power-domain argument. The old property stays for `mtk-pm-domains.c`/SCPSYS. |
| `[cmdq][err] no default tokens:-22` | The 5.10 node used `default_tokens` with big-endian raw byte pairs. The 6.6 mailbox driver reads `default-tokens` as a `u16` array. | Replaced it with `/bits/ 16 <0x02bc 0x02bd 0x02be 0x02bf 0x02c0 0x02c6 0x02c7>`. |
| `mt6360_pmu_chg_probe: can't parse phandle bc12-ref` / `can't parse bc12_sel` | 5.10 property names `bc12_ref` and `bc12_sel`. | Renamed the charger phandle to `bc12-ref`; the referenced `mtk_ctd` node now supplies `nr-port`, `chg-name-port0`, `bc12-sel-port0`, `bc12-psy-port0`. |
| `mtk_ctd: Failed to read bc12-sel-port0` / `Failed to get bc12-psy-port0` | Same stale `mtk_ctd` binding. | Same `mtk_ctd` change; `bc12-psy-port0` points at the MT6360 charger (`0x58`). |
| `mtk-extcon-usb: failed to init vbus` | `extcon_usb` lacked `vbus-supply`, so `extcon-mtk-usb.c` returned `-EINVAL` before GPIO init. | Added `vbus-supply = <0x173>` (the MT6360 `usb-otg-vbus` regulator), `vbus-voltage = <5000000>`, `vbus-current = <1800000>` matching `mt6833.dts`. |
| Duplicate `/class/Charging_Adapter/pd_adapter` and `adapter-name` `-22` | Two `pd_adapter` nodes (base DT and overlay `fragment@42`) both registered the fallback name; the property was `adapter_name`. | Renamed the property to `adapter-name` in both nodes and disabled the redundant overlay instance. |

### Investigated, not changed

- **Trustonic TEE `-22`:** `fc_vm_create` reached the TEE but `fc.out.ret` was
  `1` (`MC_FC_RET_ERR_INVALID`), so `NQ start` failed. The log gives no 5.10
  comparison, and changing the fastcall without knowing what the working 5.10
  TEE accepted would be a guess. Needs a working-device TEE log or a 6.6
  Trustonic reference before code changes.
- **Focaltech `chip id = 0x8720`, probe `-5`:** `fts_get_ic_information()`
  whitelists only `0x8725`/`0x87A5`, so it returns `-EIO`. The stock 5.10 module
  inventory advertises both `FT8720` and `FT8726` compatibles, so the 6.6 port's
  whitelist may be too narrow, but the working device's actual chip id has not
  been captured. No code change.
- **CMDQ `channel request fail:-2 idx:1`:** this is the optional hardware-trace
  client. The GCE node has a single `mboxes` entry (the same shape as the 6.6
  `mt6833.dts` reference), so index 1 cannot be requested; the driver handles
  the NULL and continues. The `default-tokens` error above is the functional
  CMDQ issue and is fixed.
- **SPMI IRQ/resource noise:** the 6.6 SPMI driver attempts optional PMIF-M2,
  PMIF-P and RCS resources/IRQs that the LH8n 5.10 node does not describe. The
  same-tree `mt6833.dts` node also has only `pmif`/`pmifmpu`/`spmimst` and one
  `pmif_irq`, and the PMIC probe later succeeds (`chip id=0x15`), so this is not
  a confirmed LH8n-specific regression.
- **`mtk-dsi: Waiting for bridge or panel driver`:** repeated deferred probes
  while the panel module loads. The panic at 2.70 s cuts the log off before the
  panel can bind; not enough evidence to change panel/DSI code.

### Verification

`bash scripts/apply_lh8n_ports.sh`, `git diff --check`, and all 13 boot-contract
tests pass on this host after installing `clang`, `dtc`, `fdtoverlay`, `fdtget`
and `llvm-nm`. The host uses system clang 18, not AOSP `clang-r510928`, and this
is local static/DT validation only. Nothing in this section is an on-device boot
confirmation.

## New console: MMQoS NULL dereference — December 5, 2026

The new `console-ramoops-0` (SHA256
`29f7a0d0cbc6f15676cabbadc055781b8fc34e5a1a55eeee1a16a4710781be22`)
records kernel build `#6`, timestamp `December 5, 2026 11:57:34 UTC`.
At 0.710391 seconds MMQoS prints `get common(0) dev fail`, followed by a
NULL dereference at address `0xa0`. The faulting PC is
`list_add_tail+0x4/0x54 [mmqos_common]`, called from
`mtk_mmqos_probe+0x6b4/0xc50` while init loads `mmqos_mt6833`.
This is a different failure from the earlier init-exit panic below.

The LH8n `/interconnect` node retained the 5.10 property names
`mediatek,commons` and `mediatek,larbs`; the 6.6 MMQoS driver reads
`mediatek,commons-supply` and `mediatek,larbs-supply`, as supplied by the
same-tree `mt6833.dts`. With no common phandle, the driver's `break` exits
the common-node switch case without setting `node->data`. The next common
port uses that NULL pointer as the head of its port list, causing the fault.

Corrections rename these two board properties without changing their phandles,
and make the common-node lookup unwind with `-ENODEV` for a missing/disabled
node or `-EPROBE_DEFER` for an unpopulated platform device. The lookup releases
its DT-node reference on both successful and failed paths. Regression coverage
compiles the actual lookup block for all four lookup outcomes and checks the
common and all twelve larb phandles after compiling/applying the board overlay.
Both regressions failed against the original source, then passed after the fix.
The full nine-test boot-contract suite and `git diff --check` passed locally.

The existing overlay `fragment@16` already supplies the platform `/touch`
supplier table through the `touch` symbol fixup. The pre-change eight-test
boot-contract suite passed locally, including both `/touch` and SPI touch
supplier assertions. No touch, LPM, DRAMC, log-store, PMIC-wrapper, or SCPSYS
changes are part of this MMQoS correction. A fresh complete build and on-device
boot test are required; local regression checks do not establish boot success.

### Packaged-module audit of CI run 47519651587

The MMQoS correction at `a6f32d0a524f73a8e734d58f314b03d117620adf`
built successfully in run `47519651587` on December 5, 2026. Downloaded
artifacts contain 563 modules, the corrected DTB inside `vendor_boot.img`,
and matching image/archive hashes. Full logs contain no build errors or
modpost warnings, but do contain compiler warnings in vendor sources.

These flashable images are **not an accepted boot-test baseline**. Checking
their actual 206-entry first-stage load list found 25 duplicate exports:
Trustonic FF-A/non-FF-A, MT6379/MT6359P battery, MT6765/common DEVAPC, and
dummy/helper MDP providers. The existing build gate checked 157 stock-listed
modules before packaging; dependency expansion and `PRESERVE` added the
conflicting alternatives later. Across both automatically loaded partitions,
the original 563 modules have 58 duplicate exported symbols.

Packaging now shares an explicit LH8n selection policy before dependency
resolution and in both boot stages. It excludes 17 alternative modules while
retaining MT6833 DEVAPC/MDP, MT6359P battery, non-FF-A Trustonic, normal UFS,
the current GT9896S implementation, the MT6833 MMDEBUG stub, and normal CCU.
The raw build archive is unchanged. The existing duplicate-export checker
also validates the complete selected module set before flashable packaging;
the original stock-list build gate remains intact. Legacy packaging/repacking
and its symbol-provider resolver use the same selection policy.

Checking the downloaded build with that policy yields 546 deployable modules,
zero duplicate exports, and no newly unresolved exports in the retained
modules. A local repack of those real modules produces 202 first-stage and
344 second-stage modules; checking their combined exports also finds zero
duplicates. All ten boot-contract tests pass, including rejection of a new
unlisted conflicting provider. A replacement CI build and a fresh device boot
are still required.

## Bootloop triage — December 5, 2026

The supplied `console-ramoops-0` records an early kernel panic, before Android
userspace bringup. This is a reboot loop, not a completed first boot or a
confirmed display-only failure.

- Input: `/storage/emulated/0/Download/Telegram/console-ramoops-0`.
- SHA256: `fdf5e98847bf7970ddc7ec53f2549ed1ed698efc14c96c724b22319f45227d46`.
- Recorded kernel: `6.6.118-android15-8-g4d05d8779bfd-4k`, build `#4`,
  `December 4, 2026 08:41:17 UTC`, matching the kernel build timestamp from
  CI run `47297961588` at source `48dcaf738`.
- `init first stage started!` appears at 0.432869 seconds. The kernel panics
  at 0.645363 seconds with `Attempted to kill init! exitcode=0x00007f00`.
  The encoded normal exit status is 127.

The last module diagnostic before the panic is:

```text
scpsys_dummy: exports duplicate symbol init_scp (owned by mtk_scpsys)
```

The duplicate provider is a confirmed module-load failure. Its position before
the panic is consistent with fatal first-stage module loading, but this console
does not contain init's own final fatal message. A new boot log must establish
whether removing that failure is sufficient to let init continue.

### Corrections for the next boot test

| Failure observed | Source finding | Applied correction |
| --- | --- | --- |
| `scpsys_dummy` duplicates `init_scp` | Kbuild builds `mtk-scpsys.o` and the dummy replacement together. Both export the core interfaces that SoC power-domain drivers use. | Stop building `scpsys-dummy.ko` alongside the functional core, so dependency generation has one SCPSYS provider. The real MT6833 power-domain driver remains enabled. |
| PMIC wrapper reports `invalid resource (null)` and probe error `-22` | The MT6833 wrapper has `PWRAP_CAP_ARB_V3` and maps both `pwrap` and `spi_mst`; LH8n supplied only `pwrap`. | Add the `spi_mst` range `0x10028000`/`0x1000` and its resource name, matching the same-SoC `mt6833.dts` reference. |
| `log_store` tries to map `0x400007ffbf000`, size `0x20`, then warns in `vmap` | A legacy address `0x7ffbf000` followed by size `0x40000` is being read as a single 64-bit address. The newer layout also shifts the PL/LK and reserved fields. | Add `CONFIG_MTK_LOG_STORE_LEGACY=y` for LH8n, selecting the 40-byte DRAM descriptor and the corresponding 256-byte SRAM header. Retain the newer 64-bit layout as the default for other bootloaders. Validate PFNs before mapping and handle a failed SRAM mapping. |

The legacy field layout agrees with the published 5.10-era
[`log_store_kernel.h` from OnePlus's MT6893 kernel](https://github.com/OnePlusOSS/android_kernel_oneplus_mt6893/blob/e3f5271c79b553b66b83139aacafde82597037af/drivers/misc/mediatek/log_store/log_store_kernel.h)
and with the address/size values in this crash log. The PMIC resource comes from
the repository's `device-modules/arch/arm64/boot/dts/mediatek/mt6833.dts`.

These changes retain the audited overlay, `fragment@81`, XO-EXT index `6`, secure
heaps, peripheral fixes, BTF configuration, Xiaomi cleanup, cache key, and stale
module purge. The base-DT change is limited to the missing PMIC-wrapper resource.

### Verification

Run:

```sh
bash scripts/apply_lh8n_ports.sh
python3 scripts/tests/test_boot_contracts.py
git diff --check
```

The regression checks evaluate Kbuild's module list, compile and execute tests
for both log-header ABIs, decode a legacy header containing the crash values,
and compile/apply the DT overlay. The merged-DT checks cover the new wrapper
resource and the preserved XO-EXT and stereo bindings. The local 80-file
canonical-source comparison also passed with zero drift.

The full kernel/module CI result is recorded below. A fresh on-device boot is
still required before calling the reboot loop resolved. Neither the previous
green build nor this one establishes that this phone completed boot.

### CI and artifact verification (December 5, 2026)

- Source: `dfbcabfd4458ced7239be793d0989bc7baa588f2`.
- [CI run `47494288930`](https://github.com/naden01/android_kernel_tecno_lh8n_6_6/actions/runs/47494288930)
  completed successfully at `2026-12-05 08:01:02 UTC`.
- Checked all 17 complete build-log files: **568 modules, 0 build errors,
  0 modpost warnings**. All build steps returned `0`; image packaging and
  all artifact uploads succeeded. The 13 unmatched stock load-list entries
  are unchanged from the previous build.
- The downloaded `modules.tar.zst` contains exactly 568 modules and no
  `scpsys-dummy.ko`. It includes both real SCPSYS modules, `log_store.ko`, and
  the previously fixed fingerprint, FS1599, and flashlight modules.
- The downloaded config contains `CONFIG_MTK_LOG_STORE_LEGACY=y` and retains
  `CONFIG_DEBUG_INFO_BTF=y` with module BTF disabled. The downloaded DTB has
  `reg-names = "pwrap", "spi_mst"` with ranges `0x10026000`/`0x1000` and
  `0x10028000`/`0x1000`.
- Sizes and SHA256 hashes for the downloaded `Image`, `Image.gz`, DTB, DTBO,
  and module archive all match the CI artifact summary.

Static inspection of the built module metadata confirmed that
`mtk-scpsys-mt6833.ko` declares `depends=mtk-scpsys` (REA evidence
`ev_1ca920e76a126ab498cf540c3872ee0dca68a4163a1a723436127d7a15e3fe4d`).
The real core and log-store module were inspected as
`ev_5942ef531401f720c95aaf630ffed95c565d0dcdaca2006f6de8976b98c75278`
and `ev_19e178cf8b64f0a1526910c5def9871e3b99b7e5dcd597d9adaf7e08726373a5`.
This is file/metadata verification; these modules were not loaded on the phone.

The local CI watcher exited on an API connection timeout while the GitHub job
continued. The final GitHub conclusion and downloaded logs establish success;
the watcher's nonzero exit was not a build failure.

### Remaining observations in this console

- Touch matching reads a one-byte invalid panel name and reports
  `no supplier match!!`. A read-only check of the running 5.10 device's
  `/chosen/atag,videolfb` places the actual name
  `ft8726_fhdp_dsi_vdo_tm_tm_lh8n` at byte offset 24; the current touch parser
  expects byte offset 20. Touch platform probing and supplier initialization
  order also need checking once the earlier first-stage failure is removed.
  The existing work initialization and suspend-lock fixes must be preserved.
- The log includes unresolved firmware dependency/phandle messages and a
  watchdog IRQ diagnostic. They are not sufficient to establish the reset
  cause; revisit any that persist in the next complete boot log.
- The recorded haptic calibration argument is `aw8622x_lk_f0_cali=0x38`, not
  `0x5`. A full haptic port must parse the value supplied by the bootloader
  rather than hardcode either example.

## Hardware work after early boot

The boot test above is the first gate. Camera, back-LED, and haptic operation
remain unverified; no completed-port claim is made for the following work.

| Workstream | Required implementation and checks | Status |
| --- | --- | --- |
| Camera power | Port both `tran,et5904` instances at address `0x28`, preserve their regulator names/phandles, and check camera and `panel1@0` consumers. | Pending |
| Main camera | Add the LH8n `s5kjn1_mipi_raw` variant, sensor ID `0x38e1`, 4-lane MIPI and PDAF VC configuration, with its power sequence and matching sensor tables. | Pending |
| Front camera | Add the LH8n `hi1634q_mipi_raw` variant, sensor ID `0x1634`, 4-lane MIPI, its power sequence and sensor tables. Enable both reviewed drivers in `CONFIG_CUSTOM_KERNEL_IMGSENSOR`. | Pending |
| Back LED | Replace the partial AW22xxx implementation with reset/IRQ handling, chip identification, MCU firmware loading, and the RGB/effect ABI used by the installed HAL and LEDSync-ROM. Verify DT property names against the overlay. | Pending |
| Haptic | Implement AW8622x reset/IRQ, chip identification, initialization/calibration, RAM/RTP playback, and DT/cmdline parsing. Verify the installed Vibrator HAL's expected sysfs path before changing the panic-safe LED registration. | Pending |

Edit staged drivers in `ports/`, synchronize with
`bash scripts/apply_lh8n_ports.sh`, and commit the generated `device-modules/`
copies together on every change. Preserve the existing P0/P1/P2 fixes throughout
this work.
