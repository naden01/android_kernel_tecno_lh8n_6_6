# LH8n 6.6 GKI kernel port

Work-in-progress 5.10 → 6.6 GKI kernel port for the **TECNO Pova 5 Pro 5G
(`LH8n`, MT6833 / Dimensity 6080)**.

This repository contains the source snapshot used for the 6.6 build,
the LH8n-specific driver ports, build/repack scripts, final kernel config,
base ramdisk prebuilts (`prebuilt/ramdisk/`), and the complete
reverse-engineering/boot-analysis documentation. It does **not** contain
toolchains, build outputs, firmware dumps, or device backups.

> **Do not flash the 6.6 build to your only working slot.** The phone is
> currently stable on slot `_a` with the known-good 5.10 Lineage kernel. The 6.6
> package is a bringup build, not a daily-driver release. Several source-less
> 5.10 modules still have no 6.6 replacement.

## Current state

| Item | Result |
| --- | --- |
| Kernel | AOSP `kernel/common` 6.6.118, release `6.6.118-android15-8-g4d05d8779bfd-4k` |
| GKI base | `e56cf6b09cca2151bcee244b3d334fb68685ff57` |
| Same-SoC donor | `Star-caorui/android_kernel_xiaomi_gold` (MT6833, 6.6) |
| Stock modules inventoried | 346 |
| Verified source build | `dfbcabfd4`, CI run [`47494288930`](https://github.com/naden01/android_kernel_tecno_lh8n_6_6/actions/runs/47494288930), December 5, 2026 |
| Built 6.6 modules | **568**, **0 build errors**, **0 modpost warnings**; all external-module steps returned `0` |
| Build artifacts | `Image`, `Image.gz`, modules archive, DTB/DTBO, and flashable images uploaded by the verified CI run |
| DTB / DTBO | `lh8n.dts` (6.6 board bindings) + `lh8n_overlay.dts` (82 fragments, including the stereo-codec routing fix) → `dtbo.img` |
| Source-less modules | 39 documented; 36 ported/reconstructed in `ports/` (3 colliding/obsolete stubs removed) |
| Phone state | slot `_a` boots Android 16/Lineage with `5.10.272-GrayRavens-Zenithed-Stable-KWS` |

The first supplied 6.6 boot log records an early init panic. The December 5
build corrects the duplicate SCPSYS provider, missing PMIC-wrapper resource,
and bootloader log-header mismatch; a fresh on-device boot test is pending.
See the [Phase 2 bringup record](docs/PHASE2_BRINGUP.md) for evidence and checks.
The count dropped from 569 to 568 because the conflicting dummy SCPSYS module
is no longer built.

The December 4 peripheral fixes cover the Goodix SPI DT/pinctrl/regulator
binding, both FS1599 codec instances and their ASoC routes, AW36515 HWEN and
per-channel state, and the HL7138 ADC-enable error path. Local checks confirmed
zero drift across 80 staged source files and successful DT overlay application.
XO-EXT remains `xo-id = <0x06>` because that is the driver's `EXTBUF7` array
index. See [`docs/PORT_DETAILS.md`](docs/PORT_DETAILS.md#peripheral-audit-fixes-december-4-2026)
for the changes and [`docs/STATUS.md`](docs/STATUS.md) for validation limits.
The [P0 and integration fix record](docs/PORT_DETAILS.md#boot-safety-dt-and-ci-audit-fixes-december-4-2026)
also covers the earlier touch, charging, panel, DT, source-sync, and CI fixes.
On-device fingerprint, stereo playback, and flashlight operation with this
6.6 build still need testing.

## Repository layout

| Path | Purpose |
| --- | --- |
| `kernel/` | AOSP 6.6 GKI kernel source |
| `device-modules/` | MT6833 Gold device-module tree, including the LH8n ports and config fragments |
| `vendor/` | MediaTek/Huaqin vendor module sources used by the make-based build |
| `ports/` | staged LH8n panel/touch/charging sources copied into `device-modules/` |
| `scripts/` | build, port, RE, packaging, and ramdisk-repack scripts from the analysis workspace |
| `configs/lh8n-6.6.config` | final merged kernel config used for the build |
| `docs/` | full port, RE, flashing, bootability, and LK slot documentation |
| `analysis/` | gap matrix, module inventory, RE dossiers, and Ghidra pseudocode |

## Key decisions

- Patch `lh8n.dts` only where 6.6 MT6833 drivers changed bindings (MT6360 MFD/regulator/Type-C, SPMI `mt6833-spmi-m`, CLKBUF, CQDMA, SCP DVFS, USB boost, sec heap, battery manager, MMDVFS) and compile `lh8n_overlay.dts` into `dtbo.img`.
- Rebuild every module against the 6.6 `Module.symvers`; never reuse 5.10 `.ko` files.
- Stage both `vendor_boot.img` (with transitive `depmod` resolution) and 2nd-stage `vendor_modules/` (`/vendor/lib/modules/`).
- Use the live Lineage boot/vendor ramdisks, not stock Android 12 ramdisks.
- Keep the vendor ramdisk under LK's ~64 MiB window.
- Enable `CONFIG_DEBUG_INFO_BTF=y` and `CONFIG_MODULE_ALLOW_BTF_MISMATCH=y` for `vmlinux` (with `CONFIG_DEBUG_INFO_BTF_MODULES` disabled for out-of-tree modules).
- Enable `CONFIG_TEE=y`, `CONFIG_TRUSTONIC_TEE_SUPPORT=m`,
  `CONFIG_GOODIX_FINGERPRINT=m`; port FF-A exit fix for Trustonic on 6.6.
- Port `hl7138` by dropping six unsupported `charger_ops` callbacks, not by
  dropping the driver.
- Build touch modules inside the device-modules pass so modpost sees the
  cross-module symbols in one pass.

## Documentation

Start with [`docs/INDEX.md`](docs/INDEX.md). The most important files are:

- [`docs/KERNEL_BOOTABILITY_ANALYSIS.md`](docs/KERNEL_BOOTABILITY_ANALYSIS.md) — what can make a slot unbootable
- [`docs/LK_SLOT_ANALYSIS.md`](docs/LK_SLOT_ANALYSIS.md) — why `lk_a` and `lk_b` differ
- [`docs/FLASH_TEST.md`](docs/FLASH_TEST.md) — flashing/repair history and image hashes
- [`docs/GAP_MATRIX.md`](docs/GAP_MATRIX.md) — stock module → 6.6 source status
- [`docs/PORT_DETAILS.md`](docs/PORT_DETAILS.md) — LH8n driver ports
- [`docs/BUILD.md`](docs/BUILD.md) — build flow and path mapping
- [`docs/STATUS.md`](docs/STATUS.md) — what is green and what remains

## License / provenance

Kernel and donor trees keep their upstream licenses (`COPYING`, `LICENSES/`,
`MAINTAINERS`). New documentation and scripts are provided for this port.
Reverse-engineered pseudocode in `analysis/decompiled/` is analyst inference
from stripped 5.10 modules, not original vendor source.
