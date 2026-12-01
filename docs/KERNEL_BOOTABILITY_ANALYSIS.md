# Can the 6.6 LH8n kernel make a slot unbootable?

Short answer: **yes**. The kernel/ramdisk/modules package is the most common reason a
flashed slot never reaches Android, but it was **not the only reason** slot `_a`
stayed unbootable in our session. Boot-control metadata and a custom LK also played
a role. Current state proves the hardware and ROM are fine: slot `_a` now boots
normally with kernel `5.10.272-GrayRavens-Zenithed-Stable-KWS` after cloning all
partitions from `_b` to `_a`.

## Evidence from this port

| Attempt | What was flashed to `_a` | Result | Cause |
| --- | --- | --- | --- |
| First 6.6 test | 6.6 `Image.gz` + stock Android 12 boot/vendor ramdisks | never booted, no ADB | Android 12 `init`/fstab/modules cannot bring up the Android 17 Lineage userspace |
| Corrected Lineage | 6.6 kernel + live `_b` Lineage ramdisks | still no boot | live vendor ramdisk was 62,391,717 B, above the ~64 MiB LK vendor-ramdisk window |
| Trimmed variant | same, vendor ramdisk reduced to ~54.27 MiB | still no `_a` boot | slot metadata: `_a` remained unbootable, `fastboot set_active a` was a no-op on Kaeru LK, and the authoritative boot control lived in preloader/`misc`, not the Android copy we patched |
| Axion OTA on `_b` | full OTA images + rebuilt `super` | blank screen | boot control was still A-active in DA; after fixing it, the ROM/kernel pair needed the full slot-B image set |
| Final recovery | all partitions cloned `_b` -> `_a` | `_a` boots Android 5.10 | confirms the slot and hardware are healthy |

## Kernel/port failure modes

### 1. Ramdisk and userspace generation mismatch (proven, highest impact)

The boot ramdisk must match the Android generation of the system image. Our first
images used `firmware/TECNO-LH8n/boot.img` and `vendor_boot.img` from stock Android
12 (`SP1A.210812.016`), while the phone runs LineageOS 24 / Android 17
(`CP2A.260605.016`). Live boot ramdisk is 2,714,537 B vs 1,380,091 B stock; live
vendor ramdisk is 62,391,717 B vs 29,040,432 B stock. The old `init`, fstab and
module list cannot mount or start the newer userspace. This alone makes a slot
unbootable even when the kernel boots.

**Rule:** always rebuild flashable images from the **current live slot's** boot and
vendor_boot ramdisks, not from a firmware zip of a different Android version.

### 2. Vendor-ramdisk size limit in LK (proven)

LK reserves a 64 MiB window for the vendor ramdisk. The unmodified live Lineage
vendor ramdisk is 62,391,717 B compressed, which leaves too little headroom for
LK-generated buffers. `work/repack_images_lineage.py --strip-recovery` produced
`work/lh8n-6.6-flashable-lineage-trim/` with a ~54.27 MiB vendor ramdisk.

**Rule:** keep the vendor ramdisk below the LK window; strip recovery-only content
when packaging a bootable Android image.

### 3. DTB/DTBO mismatch (critical)

The stock DTBO is 192,217 B and the stock DTB is 192,153 B. We kept both
byte-exact (`vendor_boot` DTB byte-identical to the live Lineage DTB). Using the
MT6833 Gold donor DTBO, or rebuilding DTB/DTBO from a different source, changes
panel/touch/charging nodes and can prevent display or early init.

**Rule:** never replace LH8n DTB/DTBO with donor files; reuse the live ones.

### 4. Missing vendor modules (partial boot / peripheral loss)

Stock has 346 modules. The 6.6 donor covers 295, plus 4 from the 6.12 reference,
5 generic GKI modules, and 3 obsolete 4.19 modules. **39 modules have no source**
(`work/GAP_MATRIX.md`, `notes/RE_DEEP_DIVE.md`). The external module build produced
559 modules, of which 173 were carried in vendor_boot with depmod metadata. 31
live `modules.load` entries still have no 6.6 equivalent, including panel, touch,
charging, LED, haptic, audio and logging drivers.

Missing first-stage modules can stop boot; missing peripheral modules usually let
Android start but leave display/touch/charging/fingerprint broken. Ported with
care: `tran_drm_panel_i2c`, two LH8n panels, `tran_touch`, Focaltech/Ilitek touch,
`tran_common_class`, Gold `gf_spi_tee`, and `hl7138` (with six unsupported
`charger_ops` callbacks dropped, not the whole driver).

### 5. Kernel module ABI / vermagic (proven build rule)

No 5.10 `.ko` can be reused. Every module was rebuilt against the 6.6
`Module.symvers`. 6.6 modpost requires 5-field symvers lines; `vmlinux` and
duplicate device-module exports must not appear in `KBUILD_EXTRA_SYMBOLS`. Wrong
symvers produce modules that fail to load or trigger `modprobe` failures during
boot.

### 6. Kernel configuration and source fixes (build/runtime blockers)

* `CONFIG_DEBUG_INFO_BTF`/`CONFIG_DEBUG_INFO_BTF_MODULES` disabled: bundled
  libbpf/libelf fails to build with this toolchain. This is a build blocker, not a
  runtime feature needed for first boot.
* `CONFIG_TEE=y`, `CONFIG_TRUSTONIC_TEE_SUPPORT=m`,
  `CONFIG_GOODIX_FINGERPRINT=m`: needed for fingerprint. Without the 6.6 FF-A fix
  in `drivers/tee/gud/610/MobiCoreDriver/main.c`, `mcDrvModule` fails on 6.6.
* `CONFIG_MODULES=y`, `CONFIG_BLK_DEV_INITRD=y`: required for the vendor ramdisk
  module load path. We kept `CMDLINE_EXTEND` so LK still supplies
  `androidboot.slot_suffix`.
* Release string `6.6.118-android15-8-g4d05d8779bfd-4k`, SCM `g4d05d8779bfd`.
  Keep `LOCALVERSION` under control; a mismatched vermagic breaks module loading.

### 7. Packaging / AVB (conditional)

Images are unsigned with AVB footers stripped; `fastboot getvar unlocked` is `yes`,
so flashing vbmeta was unnecessary. On a locked device, or with a vbmeta whose
descriptors do not match the flashed images, verification would stop boot before
Android. Our 4 KB empty vbmeta images are only safe in the unlocked state.

### 8. Boot control is not the kernel (important distinction)

The 6.6 kernel cannot mark a slot successful or change LK's active slot. The
unbootable `_a` state came from boot-control metadata:

* Kaeru LK `v2.0.0-gd5be92f-dirty` accepts `fastboot set_active a` but does not
  change `current-slot`.
* OrangeFox `set_active a` also reported an error changing the bootloader slot.
* The `misc` `BCAB` record at offset `0x800` could be rewritten, but LK still
  reported the old state; Penumbra/DA showed the authoritative active slot as A.
* `init_boot_*` is zeroed on this device and unused; it is not a failure cause.

Final repair used Penumbra/DA `set-active-slot b`, restoration of the known-good
`misc` record (`b` successful, `a` unbootable), then a full `_b` -> `_a` clone.

### 9. LK is slot-specific (important for unsigned test images)

The two slots do not have identical LK images:

* `_a`: `2.0.0-gad2ed61-dirty`, SHA256
  `20efbf81758b778349cf9dcbeb2744d6e344052e9833c59bb7c4b1897e5f2a64`
* `_b`: `2.0.0-gd5be92f-dirty`, SHA256
  `30e9bfc6d0fe58745562534287c73cffdcc9598c3f5a0da9f4b8259f0937a44e`

The older `_b` LK advertises a full AVB bypass patch set (`get_vfy_policy`,
`avb_heap_*`, `avb_safe_memcmp`, `avb_hash_*`, `avb_key_check`, ...). The newer
`_a` LK adds `oem verify`/`oem copy` but drops those AVB bypass patches from its
advertised list. The user reported flashing LK from `_b` to `_a` for a specific
reason; the final dumps prove that write did not remain, because `_a` now has the
newer build. Since `_a` currently boots the valid 5.10 Lineage image set, the
newer LK is compatible with correctly signed/verified images but is a stricter
environment for our unsigned 6.6 test images. See `LK_SLOT_ANALYSIS.md`.

## Can our 6.6 kernel boot this phone?

Potentially yes, but only as a complete, slot-consistent package:

1. Use the current live Android 17 boot/vendor ramdisks (from the now-working slot).
2. Keep DTB/DTBO byte-exact from the live slot.
3. Keep the vendor ramdisk under LK's 64 MiB window.
4. Rebuild all 346 stock-equivalent modules against 6.6 `Module.symvers`; do not
   reuse 5.10 `.ko` files.
5. Include depmod metadata and a complete `modules.load` mapping, accepting that
   31 source-less entries remain unavailable for first boot.
6. Flash to the inactive slot only, with a verified 5.10 fallback.
7. Set the active slot through DA/preloader if the custom LK ignores fastboot
   `set_active`.

Until items 1–5 are satisfied, a 6.6 flash can absolutely make a slot fail to
boot even though the kernel source itself is valid.
