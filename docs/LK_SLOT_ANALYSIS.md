# LK slot analysis: why `lk_a` and `lk_b` differ

User note: “I flashed LK from `b` to `a` for a specific reason — check that too.”

## Current dumps

| Image | SHA256 | Kaeru version | Notes |
| --- | --- | --- | --- |
| `work/recovery-rescue/lk_a_current.img` | `20efbf81758b778349cf9dcbeb2744d6e344052e9833c59bb7c4b1897e5f2a64` | `2.0.0-gad2ed61-dirty` | 2 MiB; current slot A dump; newer build |
| `work/recovery-rescue/lk_b_current.img` | `30e9bfc6d0fe58745562534287c73cffdcc9598c3f5a0da9f4b8259f0937a44e` | `2.0.0-gd5be92f-dirty` | 2 MiB; current slot B dump; same as both old `work/lk-check/lh8n-lk-check/lk_*.img` and `penumbra/lka.img` |
| `work/axion-ota-images/lk.img` | `b6e6721cdc9d2f1a91d6027a380717cdeabf3b9d4946cd974798eb99cb9ebf9b` | unknown | OTA LK, 1,482,752 B; not either current slot |

Important: the final dumps are **not** a byte-for-byte `b -> a` copy. If LK was ever
copied from B to A, that write was later replaced on A by the newer `gad2ed61`
build. The B image is unchanged from the earlier backup.

## Functional difference

The two Kaeru builds are not just different hashes; they have different command
and patch sets.

### Slot B / older `gd5be92f`

`oem patches` strings include the broader AVB bypass set:

- `get_vfy_policy`
- `get_dl_policy`
- `avb_heap_remaining`
- `avb_heap_mblock`
- `avb_safe_memcmp`
- `avb_hash_branch`
- `avb_hash_return`
- `avb_hash_old`
- `avb_key_check`
- `ccci_ld_md_sec_ptr_hdr_verify`
- `orange_state_warning`
- `green_state`
- `vbmeta_lock`

### Slot A / newer `gad2ed61`

The advertised patch list is shorter:

- `ccci_ld_md_sec_ptr_hdr_verify`
- `orange_state_warning`
- `green_state`
- `vbmeta_lock`

The AVB policy/hash/key-check bypass strings are absent from the patch list. The
newer A build adds `oem verify <partition>` and `oem copy`, Bad Apple framebuffer
test commands, and more detailed boot/verify messages. It also contains the
warning `Failed to patch mt_init_boot() pointer / kaeru won't be able to run its
late init!`, so its late-init patching is version-dependent.

## Why flashing LK B → A could matter

1. **Verification behavior:** moving the older B LK to A would give A the broader
   AVB bypass set. That is useful when testing unsigned `boot`, `vendor_boot`,
   `dtbo`, or stripped vbmeta images. Our flashable images are unsigned, so a
   bootloader without those patches is a real early-boot blocker.
2. **Consistency between slots:** both slots then use the same bootloader code,
   avoiding different `oem` commands / patch sets depending on the active slot.
3. **Repair/workaround:** if the newer A LK broke a fastboot/DA path used for
   repair, restoring the known-good B LK to A is a reasonable recovery step.

The final state says that this copy did not remain in place: A now has the newer
`gad2ed61` LK. Since slot A currently boots Android 5.10 successfully, the newer
LK is not fatal by itself — the successful images match what that LK expects.
It can still reject our unsigned 6.6 images more easily than the older B LK.

## Relationship to the failed slot-A boots

LK is an additional variable, not the only cause. The chronology supports this:

- `fastboot set_active a` was accepted but did not change `current-slot`; both
  Kaeru builds can report a slot from `misc` while DA/preloader has another
  authoritative view.
- Patch only the Android-side `misc` copy was insufficient; DA still reported A
  active and Penumbra `antumbra set-active-slot b` was needed.
- Once all partitions were cloned B → A, A booted with its current newer LK.
  Therefore the hardware, LK A, and ROM are mutually compatible; earlier
  failures came from the image package and/or boot-control metadata.

## Practical rule for future 6.6 flashing

- Back up `lk_a`, `lk_b`, `misc`, `boot_*`, `vendor_boot_*`, and `dtbo_*` first.
- Decide deliberately whether the inactive slot should use the older AVB-bypass
  B LK or the newer A LK; do not assume both slots behave the same.
- With unsigned 6.6 images, prefer the slot whose LK advertises the full AVB
  bypass patch set, or keep vbmeta/boot signatures valid for that LK.
- Verify the flashed LK by hash after writing it; the user’s B→A flash is a good
  example of why hash verification matters.
- Do not use `fastboot set_active` alone on this device; verify with DA/Penumbra
  and `misc` before relying on the slot state.
