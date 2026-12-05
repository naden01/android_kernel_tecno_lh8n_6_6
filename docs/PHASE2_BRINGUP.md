# Phase 2 hardware bringup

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

Full kernel/module CI and a fresh on-device boot are required before calling
the reboot loop resolved. The earlier green CI run verifies compilation of the
previous source tree; it did not establish that this phone completed boot.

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
