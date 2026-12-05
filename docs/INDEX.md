# Documentation index

## Start here

The [Phase 2 bringup record](PHASE2_BRINGUP.md) tracks the December 5 early
bootloop, its source corrections, and the camera/LED/haptic work that follows.

1. [`STATUS.md`](STATUS.md) — verified December 4 build (`48dcaf738`, 569 modules,
   0 errors/modpost warnings), current fixes, and remaining runtime checks.
2. [`KERNEL_BOOTABILITY_ANALYSIS.md`](KERNEL_BOOTABILITY_ANALYSIS.md) — answer to “can the 6.6 kernel make a slot unbootable?”
3. [`LK_SLOT_ANALYSIS.md`](LK_SLOT_ANALYSIS.md) — analysis of the user’s `lk_b → lk_a` flash and the current slot-specific LK difference.
4. [`FLASH_TEST.md`](FLASH_TEST.md) — AVB decision tree, image hashes, first-boot failures, and repair history.

## Port documentation

- [`PORT_PLAN.md`](PORT_PLAN.md) — original execution plan and workspace layout.
- [`PORT_DETAILS.md`](PORT_DETAILS.md) — LH8n source mapping and the full December 4
  audit fix record: P0 safety/DT/CI, source synchronization, fingerprint, stereo
  audio, flashlight, HL7138 ADC state, and the XO-EXT finding.
- [`DEVICE_FINDINGS.md`](DEVICE_FINDINGS.md) — live-device facts from the rooted phone.
- [`BUILD.md`](BUILD.md) — make-based build flow, config fragments, and path mapping.

## Reverse engineering

- [`RE_REPORT.md`](RE_REPORT.md) — phase 0/1 report, source collection, and methodology.
- [`RE_DEEP_DIVE.md`](RE_DEEP_DIVE.md) — dossiers for all 39 source-less modules.
- [`DECOMP_FINDINGS.md`](DECOMP_FINDINGS.md) — Ghidra decompilation findings.
- [`DT_RE.md`](DT_RE.md) — the original 81 stock DTBO fragments plus the documented
  6.6 port delta (`fragment@81`, for 82 current fragments).
- [`GAP_MATRIX.md`](GAP_MATRIX.md) — historical stock module → source-discovery inventory.
- [`../analysis/`](../analysis/) — JSON inventories, RE dossiers, and pseudocode.

## Historical note

`PORT_PLAN.md` and parts of `DEVICE_FINDINGS.md` describe the state at the start
of the port. Later decisions and results supersede them where they disagree:
the phone now boots slot `_a` with a 5.10 kernel, the 6.6 build is green at the
module level, and two 6.6 boot attempts failed for ramdisk/boot-control reasons
rather than kernel compile errors.
