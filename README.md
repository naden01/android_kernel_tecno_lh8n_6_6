# LH8n 6.6 GKI kernel port

Work-in-progress 5.10 → 6.6 GKI kernel port for the **TECNO Pova 5 Pro 5G
(`LH8n`, MT6833 / Dimensity 6080)**.

This repository contains the source snapshot used for the successful 6.6 build,
the LH8n-specific driver ports, build/repack scripts, final kernel config, and
the complete reverse-engineering/boot-analysis documentation. It does **not**
contain toolchains, build outputs, firmware dumps, flashable images, or device
backups.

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
| Built 6.6 modules | 559 across 13 successful external-module steps |
| `Image` / `Image.gz` | `30,575,104` B / `12,873,866` B |
| DTB / DTBO | kept byte-exact from live LH8n (`192,153` B / `192,217` B) |
| Source-less modules | 39 documented; 31 live `modules.load` entries remain without a 6.6 module |
| Phone state | slot `_a` boots Android 16/Lineage with `5.10.272-GrayRavens-Zenithed-Stable-KWS` |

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

- Keep LH8n DTB/DTBO byte-exact; do not substitute Gold donor DT files.
- Rebuild every module against the 6.6 `Module.symvers`; never reuse 5.10 `.ko` files.
- Use the live Lineage boot/vendor ramdisks, not stock Android 12 ramdisks.
- Keep the vendor ramdisk under LK's ~64 MiB window.
- Disable `CONFIG_DEBUG_INFO_BTF`/`CONFIG_DEBUG_INFO_BTF_MODULES` because the
  bundled libbpf/libelf build fails with the available toolchain.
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
