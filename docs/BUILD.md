# Build flow

This repository is a **source snapshot**, not a complete self-contained build
workspace. The original workspace used AOSP toolchains and rootless helper
binaries that are intentionally not included here.

## Source mapping

The scripts in `scripts/` were copied from the original workspace and still
contain absolute paths such as `/home/naze/kernel/work/lh8n-6.6`. To rebuild,
either recreate that layout or edit the path variables at the top of each
script. The repository layout maps as follows:

| Original workspace | Repository |
| --- | --- |
| `work/lh8n-6.6/kernel-6.6` | `kernel/` |
| `work/lh8n-6.6/kernel_device_modules-6.6` | `device-modules/` |
| `work/lh8n-6.6/vendor` | `vendor/` |
| `work/lh8n-ports` | `ports/` |
| `work/lh8n-6.6/out/KERNEL_OBJ/.config` | `configs/lh8n-6.6.config` |
| `work/*.sh`, `work/*.py` | `scripts/` |
| `notes/*.md` | `docs/` |

## Required tools outside this repo

| Tool | Role |
| --- | --- |
| AOSP Clang `r510928` | kernel and module compiler |
| AOSP `kernel-build-tools/linux-x86` | `pahole`, `mkdtboimg`, etc. |
| Rootless `flex`, `bison`, `m4`, `libelf`, `dtc`, `llvm-objdump` copies | build/RE helpers used on the host |
| `depmod` from kmod | generates `modules.dep`/alias/softdep metadata |

The original paths were:

```text
prebuilts/clang/host/linux-x86/clang-r510928
prebuilts/kernel-build-tools/linux-x86
/home/naze/kernel/tools/usr/bin
/home/naze/kernel/tools/usr/usr/{include,lib/x86_64-linux-gnu,share/bison}
```

## Config fragments

The final config is merged in this order (see `scripts/build_lh8n_ports.sh`):

```text
arch/arm64/configs/gki_defconfig
device-modules/kernel/configs/mgk_64_k66.config
device-modules/kernel/configs/mt6833_overlay.config
device-modules/kernel/configs/gold.config
device-modules/kernel/configs/lh8n.config
```

Important LH8n-specific settings in `device-modules/kernel/configs/lh8n.config`:

```text
# CONFIG_DEBUG_INFO_BTF is not set
# CONFIG_DEBUG_INFO_BTF_MODULES is not set
CONFIG_DRM_PANEL_LH8N_FT8726=m
CONFIG_DRM_PANEL_LH8N_ILI7807S=m
CONFIG_TRAN_COMMON_CLASS=m
CONFIG_CHARGER_HL7138=m
CONFIG_GOODIX_FINGERPRINT=m
CONFIG_TEE=y
CONFIG_TRUSTONIC_TEE_SUPPORT=m
```

`scripts/regen_config.sh` regenerates the merged `.config` in an existing
`KERNEL_OBJ`. `scripts/rebuild_kernel.sh` rebuilds only `Image` and in-tree
modules. `scripts/resume_ext.sh` rebuilds only external modules.

## Build commands

After restoring the toolchain paths and adjusting script paths:

```sh
# Apply LH8n panel/touch/charging sources into device-modules/
./scripts/apply_lh8n_ports.sh

# Full build: kernel + DTB/DTBO + all external modules
./scripts/build_lh8n_ports.sh

# Faster incremental path after a config-only change
./scripts/regen_config.sh
./scripts/rebuild_kernel.sh
./scripts/resume_ext.sh
```

The build uses:

```text
ARCH=arm64
CLANG_TRIPLE=aarch64-linux-gnu-
CC=clang LD=ld.lld LLVM=1 LLVM_IAS=1
KERNELRELEASE=6.6.118-android15-8-g4d05d8779bfd-4k
module_scmversion=g4d05d8779bfd
```

## Known build rules

1. **No BTF:** bundled libbpf/libelf fails; keep both BTF config options off.
2. **No 5.10 modules:** every `.ko` must be rebuilt against 6.6 `Module.symvers`.
3. **5-field symvers:** 6.6 modpost requires
   `CRC<TAB>name<TAB>module<TAB>export<TAB>namespace`.
4. **Do not pass `vmlinux` via `KBUILD_EXTRA_SYMBOLS`:** kernel exports are
   already in the kernel's `Module.symvers`; duplicates cause modpost errors.
5. **Do not duplicate device-module exports:** vendor Makefiles already include
   the device-modules symbol file.
6. **Build touch inside device-modules:** the panels need
   `tran_call_tp_cmd_handle()` from `tran_touch`, so the Makefile additions in
   `apply_lh8n_ports.sh` are required.
7. **Trustonic FF-A:** keep the `#ifdef MC_FFA_FASTCALL` guard around
   `ffa_unregister_module()` in
   `device-modules/drivers/tee/gud/610/MobiCoreDriver/main.c`.

## Packaging

`scripts/package_lh8n.py` stages:

```text
Image.gz
dtb.img
prebuilt/dtbo.img
modules/vendor_boot/*.ko
modules/vendor/*.ko
modules/modules.load.*
modules.dep / modules.alias / modules.softdep per partition
```

Stock load lists are pruned to modules that actually built. A small alias map
handles renamed 6.6 modules. `fix_vendor_boot.py` expands vendor_boot to the
transitive dependency closure.

`scripts/repack_images_lineage.py --strip-recovery` builds the reduced vendor
ramdisk variant discussed in `FLASH_TEST.md` and
`KERNEL_BOOTABILITY_ANALYSIS.md`.

## GitHub Actions CI build

For headless builds without a local x86_64 Linux machine, use
[`.github/workflows/build-lh8n-6.6.yml`](../.github/workflows/build-lh8n-6.6.yml):

- **Triggers:** Pushes to `main` (ignoring `docs/**`, `analysis/**`, and `*.md`)
  or manual `workflow_dispatch` (with an optional `clean_build` boolean to skip
  the `out/KERNEL_OBJ` cache).
- **Caching & Speed:**
  - Shallow checkout (`fetch-depth: 1`) and `concurrency.cancel-in-progress: true`.
  - Caches AOSP `clang-r510928` and `kernel-build-tools/linux-x86` (`actions/cache@v4`),
    downloading both in parallel on cache miss.
  - Caches `out/KERNEL_OBJ` keyed on the kernel config fragments and top-level
    `kernel/Makefile` for fast incremental builds.
  - Compresses all built `.ko` modules into `modules.tar.zst` (`zstd -T0 -19`)
    and generates `Image.gz` via `pigz -9`.
- **Artifacts:**
  - `lh8n-6.6-artifacts`: `Image`, `Image.gz`, `lh8n.dtb`, `dtbo.img`,
    `lh8n-6.6.config`, `Module.symvers`, and `modules.tar.zst`.
  - `lh8n-6.6-build-logs`: always uploaded (`out/ports.log` and `out/logs/`) for
    troubleshooting failed builds.
