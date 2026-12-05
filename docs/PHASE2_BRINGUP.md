# Phase 2 hardware bringup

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
