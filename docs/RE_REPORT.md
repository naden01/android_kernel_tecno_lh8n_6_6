# LH8n 5.10 → 6.6 kernel upstream: RE report (phase 0/1)

Date: 2026-11-28
Target: TECNO Pova 5 Pro 5G (`LH8n`), MT6833 / Dimensity 6080, Android 14, stock kernel `5.10.226-android12-9` (modules in the public LH8n repo are `5.10.198-android12-9+`).
Goal: boot a **6.6 GKI** kernel using rebuilt MT6833 vendor modules, with LH8n device-specific drivers recovered by reverse engineering.

## 1. Sources collected (in `/home/naze/kernel`)

| Path | Role |
| --- | --- |
| `firmware/lh8n-kernel-prebuilt/` | **Stock LH8n GKI artifacts**: `Image.gz`, `kernel-headers/`, `modules/vendor_boot/` (205 `.ko`), `modules/vendor/` (141 `.ko`), `modules.load*`, `prebuilt/dtb.img`, `prebuilt/dtbo.img`. This is the primary RE input. |
| `firmware/lh8n-device-tree/` | LineageOS 24 device tree for LH8n (`lineage-24.0`): load lists, fstab, configs, BoardConfig.mk. |
| `firmware/TECNO-LH8n/` | Full GitLab firmware dump (clone complete); authoritative for build `LH8n-H333MNOP-U-GL-250606V834`. Contains `bootRE/ikconfig` (the **5.10.226 GKI kernel config**, 1860 `=y`, no `=m`) and `vendor/lib/modules/` (173 `.ko`, byte-for-byte the same set as the GitHub prebuilt repo's `modules/vendor/`). |
| `donors/gold-6.6/` | **6.6 same-SoC donor** (`Star-caorui/android_kernel_xiaomi_gold`, lineage-24.0): MT6833 `kernel_device_modules-6.6`, MediaTek/Huaqin modules, `gold.config`, `mt6833.dts`, `gold.dts`, Kleaf build files. |
| `donors/gold-manifest/` | Manifest for GKI `android15-6.6-2026-10_r3` + Kleaf toolchain. |
| `work/verify-tools/` | Gold author's `verify/` scripts: `fcmp.py`, `paths.py`, `dcmp.py`, `elf.py`, `stock.symvers`, etc. Proven methodology for comparing rebuilt vs stock modules and recovering DT from stock `dtbo`. |
| `donors/modules-6.12/` | Sparse local clone of the 6.12 MT6789 reference (`mt6789-transsion/android_kernel_devices_modules-6.12`) — methodology + Transsion driver sources (panel/touch/power/sound/fpsgo). |
| `work/mt6789_tree.json` | Full tree index of the 6.12 reference (13448 paths). |
| `work/stock_modules.json` | **RE inventory of all 346 stock modules** (vermagic, depends, aliases, undefined symbols, `__versions` CRCs, strings, compatibles, firmware names). |
| `work/gap_matrix.json`, `work/GAP_MATRIX.md` | **Definitive stock→source gap matrix** (build-target + filename + directory matching across both donor trees). |
| `notes/RE_DEEP_DIVE.md`, `work/deep_re_dossiers.json` | Static RE dossiers for all 39 source-less modules (named functions, exports, kernel API use, proc/sys nodes, vendor strings). |
| `work/re_inventory.py`, `work/split_dts.py`, `work/gap_matrix.py`, `work/deep_re.py` | RE tooling written for this project. |
| `tools/usr/lib/llvm-21/bin/llvm-objdump`, `tools/usr/bin/dtc` | Rootless AArch64-capable objdump + device tree compiler. |

## 2. Key facts established

* The phone is **MT6833**, not MT6789. The Gold donor is also MT6833 (Redmi Note 13 5G, `gold`) → correct same-chipset donor.
* The 6.12 MT6789 repo is a **methodology reference**, not a source donor; it demonstrates taking a vendor kernel from a donor device, dropping its board files, importing the target's drivers/DTS and building with Kleaf.
* Stock modules carry `__versions` sections, so we can extract exact CRCs for symbols the modules import. This lets us verify whether a rebuilt module's KMI surface matches, and is the basis of Gold's `stock.symvers` technique.
* Stock vendor modules are **stripped**: no `__FILE__` source paths. Source recovery must use symbol names, DT compatibles, aliases, firmware file names and disassembly — not `paths.py`.
* 3 modules (`defrag_gc_ko`, `dev_gc`, `read_ahead`) have `4.19.191` vermagic — they are prebuilt GKI modules from an older kernel; treat separately.

## 3. Module RE results

* 346 unique modules: 205 for `vendor_boot`, 141 for `vendor` (some in both); 378 `.ko` files on disk. The authoritative firmware dump contains the 173 `vendor` modules; the remaining 205 `vendor_boot` modules only exist in the GitHub prebuilt repo.
* Definitive gap matrix (`work/GAP_MATRIX.md`), after matching source filenames, Makefile/`BUILD.bazel` targets, directory names and name variants against both donor trees:

  | Status | Count | Meaning |
  | --- | ---: | --- |
  | `gold` | 295 | source exists in the 6.6 MT6833 Gold donor |
  | `ref612` | 4 | source only in the 6.12 reference, needs API adaptation |
  | `gki` | 5 | generic/common-kernel module |
  | `old419` | 3 | 4.19 prebuilt, excluded |
  | `missing` | 39 | no source: RE / replace / drop |

* The 4 `ref612` matches are `hl7138`, `tran_common_class`, `tran_drm_panel_i2c` and one other; `focaltech_noflash_common` and `ilitek_common` have matching driver directories/Makefiles in 6.12 and are treated as portable with adaptation. The two `lh8n` panel modules map to the 6.12 `ft8725` / `ili7807s` panel drivers with different filenames, so they need manual porting rather than a filename match.
* The 39 source-less modules are documented one-by-one in `notes/RE_DEEP_DIVE.md`. Representative findings:
  * `tran_fp` — 255 named functions; a multi-vendor fingerprint stack (CDFinger, Egis, Focaltech, Goodix, Silfp, Chipone) with `/proc` and `/sys/kernel/tran_fp` nodes. Full source recovery is unrealistic: **drop or replace** candidate.
  * `aw862xx_haptic` — 220 functions, `awinic,haptic_nv` I2C compatible, supports AW8624/86214/86223/86224/86225. An upstream Awinic driver is the practical replacement.
  * `adaptive-ts` — 78 functions, `tran-tpd` compatible, touch report-rate/gesture/mistouch nodes; companion to `focaltech_noflash_common` and `ilitek_common`.
  * `tran_chg`, `mtk_tran_hvdcp20`, `mtk_tran_tc30`, `rfc_ta`, `pca_rfc_ta`, `tran_auto_test`, `tran_water_detect` — Transsion charging stack built on the Gold-provided `mtk_charger_*`/`charger_class`/`adapter_class` APIs. These can be incrementally restored because their dependencies have Gold sources.
  * `transsion_tranlog`, `transsion_resmonitor`, `look_around`, `shrink_slabd`, `tkv`, `tnek`, `trans_sched`, `pnpmgr`, `tran_fre`, `tran_perf_util` — logging/monitoring/performance hooks; non-essential for first boot, safe to drop initially.
* Device-specific hardware identified from module aliases/compatibles:
  * Panels: `ft8726,fhdp,dsi,vdo,tm,tm,lh8n`, `ili7807s,fhdp,dsi,vdo,txd,boe,lh8n`, with `tran_drm_panel_i2c`.
  * Touch: `focaltech,fts` (`focaltech_noflash_common`), `ilitek_common`, both depending on `adaptive-ts`.
  * Fingerprint: `tran_fp` (SPI, depends `mcDrvModule`, `mtk_disp_notify`; supports Chipone/Focaltech sensors).
  * Charging: `tran_chg`, `mtk_tran_hvdcp20`, `mtk_tran_tc30`, `hl7138`, `mt6360_pmu_chg`, `rfc_ta`/`pca_rfc_ta`, `tran_water_detect`.
  * Audio/haptic/flash: `snd-soc-fs1599`, `snd-soc-rt5509`, `aw862xx_haptic`, `flashlights-aw36515`, `leds-aw22xxx`.

## 4. Device tree findings

* `prebuilt/dtb.img` is an Android DT table (big-endian header) containing one 192 KB DTB, compatible `mediatek,MT6833`, decompiled to `work/dt/lh8n_000_*.dts` (7.6k lines).
* `prebuilt/dtbo.img` is a single ~64 KB overlay blob (32 KB? actually one 0xfe6a-byte entry) with fragments; decompiled to `work/dt/lh8n_overlay_000_*.dts` (2.8k lines).
* Overlay fragment 0 reveals `atag,videolfb-lcmname = "nt35595_fhd_dsi_cmd_truly_nt50358_drv"` — likely a stale/default panel name; the actual LH8n panels are the `lh8n` ones above. Verify against the GitLab dump before porting.
* Other overlay fragments: MT6360 IRQ/PD GPIOs, `hvdcp20_dp_gpio`, `tc30_dm_gpio`, LCD bias GPIOs, etc. These are exactly the board-level customizations that must be carried into the new `lh8n.dts` / `lh8n.dtsi`.
* A fragment-by-fragment summary of all 81 overlay fragments is in `notes/DT_RE.md` (generated by `work/dt_summary.py`). It identifies the exact board nodes:
  * fragment@16: supplier table (`TM` → `ft8726_fhdp_dsi_vdo_tm_tm_lh8n` / Focaltech / `ft8726`; `TXD` → `ili7807s_fhdp_dsi_vdo_txd_boe_lh8n` / Ilitek / `ili7807s`) — one DT supports both hardware variants.
  * fragment@17: `focaltech,fts` + `tchip,ilitek` touch node (SPI, IRQ GPIO 14, reset GPIO 19, 1080×2400 coords).
  * fragment@22/23: `tran_fp` fingerprint nodes (SPI, IRQ/reset GPIOs, `vmch-supply`).
  * fragment@25/27/28: `awinic,haptic_nv`, audio LED and `awinic,aw22xxx_led`.
  * fragment@41/52/53: `richtek,hl7138`, `tran,usb_switch`, `richtek,pca_rfc_ta`.
  * fragment@42: `tran,chg_fun`, `tran,chg_aging`, `transsion, water_detect`, `tran,otg_fun`, `tran,auto_test`.

## 5. Strategy

**Base:** 6.6 GKI (`android15-6.6-2026-10_r3`) + Gold MT6833 vendor module sources + LH8n-specific drivers from the 6.12 reference + RE/recovered Transsion drivers.

1. **Keep (with 6.6 rebuild):** all MT6833 VideoTek/media/clk/pinctrl/PMIC/display/camera/module sources in `donors/gold-6.6`. Verify by rebuilding and comparing with `fcmp.py` where stock equivalents exist.
2. **Port from 6.12 reference:** `tran_drm_panel_i2c`, `tran_common_class`, ilitek/focaltech touch, ili7807s/ft8725 panels, `hl7138`, `rt5509`, `fpsgo_v3`. Adapt APIs 6.12→6.6.
3. **RE/replace:** work from `notes/RE_DEEP_DIVE.md`. First boot drops non-essential logging/monitor/performance modules (39 source-less entries), then restores the charging stack and panel/touch support. REA providers are not configured in this session, so Ghidra 12.2 + PyGhidra was installed rootlessly in `tools/ghidra`; 14 priority source-less modules (923 functions) were decompiled headlessly into `work/decompiled/` and their DT bindings/proc/sys surfaces collected in `notes/DECOMP_FINDINGS.md`. The pseudocode is used only to recover bindings and driver shape, never copied verbatim.
4. **DT/DTBO:** DTS sources are a byte-exact reconstruction: compiling `work/dt/lh8n_000_*.dts` and `work/dt/lh8n_overlay_000_*.dts` with `dtc -@ -b 0` reproduces stock's `dtb.img` and `dtbo.img` bit-for-bit. They are staged as `lh8n.dts` / `lh8n_overlay.dts` in the device modules' `arch/arm64/boot/dts/mediatek/`. No manual reconstruction of 10k lines is needed.
5. **Config:** `kernel/configs/lh8n.config` is merged last after `mgk_64_k66.config`, `mt6833_overlay.config` and `gold.config`. It drops Xiaomi/Huaqin-only features that have no LH8n hardware.
6. **Build:** the proven make-based flow from Gold's `verify/build.sh` is used, not Kleaf: AOSP GKI `kernel/common` at `e56cf6b09cca` (6.6.118), clang-r510928, kernel-build-tools. `work/build_lh8n.sh` builds the kernel, the DTB/DTBO, then external module directories with cross-module symbol versions accumulated from each build (the 5.10 CRCs in LH8n's stock modules cannot be reused). Rootless `flex`, `bison`, `m4` were extracted into `tools/usr/bin` for kconfig. Iterate on missing symbols/API changes.
7. **Test:** flash boot/vendor_boot/dtbo, inspect `dmesg`, bring up display → touch → charging → camera → audio → fingerprint.

## 6. Risks / open questions

* Stock dump version mismatch (`5.10.198` module vermagic vs `5.10.226` firmware `ikconfig`) — the dump's 173 vendor modules are byte-identical to the GitHub prebuilt set, so the RE inputs are consistent; the module blobs simply come from an earlier build than the config.
* The authoritative dump only carries the `vendor` partition modules; the 205 `vendor_boot` modules come from the GitHub prebuilt repo and should be treated as the RE baseline for early-boot drivers.
* GKI 6.6 KMI differs from 5.10: every rebuilt module must be compiled against the 6.6 kernel's `Module.symvers`; stock `.ko` files cannot be reused.
* Signature/AVB: unlocked bootloader ignores MediaTek's DTBO signature; user must keep AVB in mind for boot image flashing.
* Some Transsion drivers may be impossible to recover fully; plan to drop non-critical ones and document functional gaps (e.g., fingerprint, water detection).

## 7. Build status (2026-11-28)

* GKI kernel (`6.6.118-android15-8-g4d05d8779bfd-4k`), `work/lh8n-6.6/out/KERNEL_OBJ/Image`, and the byte-exact `lh8n.dtb` / `dtbo.img` **build successfully**.
* Rootless build dependencies: `flex`, `bison`, `m4`, `libelf-dev` extracted into `tools/usr`; the hardcoded `/usr/bin/m4` paths in the flex/bison binaries were patched to `/tmp/m4`. `CONFIG_DEBUG_INFO_BTF` is disabled because the bundled libbpf does not compile with the newer libelf headers.
* External modules are built in two passes: the device modules (with the ported LH8n touch/panel sources wired in) and then Huaqin/MediaTek module directories. No stock 5.10 CRCs are used; each vendor Makefile already pulls in the device modules' symbols through `device-modules/Makefile.include`, so the cross-module accumulator must NOT be passed via `KBUILD_EXTRA_SYMBOLS` (modpost then reports symbols exported twice). 6.6 modpost also requires the 5th namespace field in every `Module.symvers` line.
* **Final build: 559 modules, all 13 build steps rc 0** (`work/build_lh8n_ports.sh` full build, `work/rebuild_kernel.sh` + `work/resume_ext.sh` for incremental rebuilds, `work/regen_config.sh` after config edits). Ported modules built: both LH8n panels, `tran_touch`, `focaltech_noflash_common`, `ilitek_common`, `tran_drm_panel_i2c`, `tran_common_class`, `hl7138`, `gf_spi_tee`, `mcDrvModule`. `hl7138` was restored by dropping the six 6.12-only `charger_ops` callbacks (`work/patch_hl7138.py`). Fingerprint is restored through Gold's `gf_spi_tee` with `CONFIG_TEE=y` / `CONFIG_TRUSTONIC_TEE_SUPPORT=m`; a 6.6 FF-A declaration mismatch in `MobiCoreDriver/main.c` was patched in `work/apply_lh8n_ports.sh`.
* Module comparison (`work/compare_modules.py`): 282 stock names built exactly, 277 Gold/Xiaomi extras, 64 stock names absent (39 no-source, 3 prebuilt-4.19, 2 GKI, 2 recovered under other names, 18 mostly version-suffixed equivalents).
* `work/package_lh8n.py` stages `work/lh8n-6.6-package/` in the layout the LineageOS device tree expects: `Image.gz`, byte-exact `dtb.img`/`prebuilt/dtbo.img`, `modules/vendor_boot/` + `modules/vendor/`, and pruned `modules.load.*` files. `work/fix_vendor_boot.py` expands the vendor_boot list to a transitive dependency closure (146 → 171 modules) because several drivers that were built-in in stock 5.10 (e.g. `CONFIG_RFKILL=y`) are modules in 6.6. `work/check_deps.py` confirms no vendor_boot module depends on a vendor-only module (the 3 remaining unresolved symbols are `__weak` declarations). `package_lh8n.py` also generates `modules.dep`, `modules.alias` and `modules.softdep` for both partitions with `depmod`.
* `work/repack_images.py` produces flashable, **unsigned** test images in `work/lh8n-6.6-flashable/`: `boot.img` (our `Image.gz` + unchanged generic ramdisk), `vendor_boot.img` (all 171 module blobs and metadata replaced in the legacy-LZ4 vendor ramdisk), and padded `dtbo.img`. AVB vbmeta/footer are intentionally dropped; bootloader must be unlocked. Verified headers, gzip/LZ4 magic, DTBO payload, module sets and vermagic all match the 6.6 build.
* **Not done:** no flashing or device testing. Functional gaps remain for the source-less modules (Transsion charging stack beyond `hl7138`, haptic, LED, audio amp, water detection, logging/monitoring). Display/touch bring-up may need panel init-table/timing corrections because the ported init tables come from the closest 6.12 reference, not from the stock modules.
