# Audit prompt — LH8n (MT6833) Android 15 GKI 6.6 port

Give this file (and the repository) to an independent audit/review agent.
It is self-contained: it states what was done, the evidence, what is still
open, and what the auditor must decide. Do not assume any claim below is
correct; verify it against the source, the logs, and the device binary.

---

## 0. Your task

You are auditing a from-scratch 6.6 GKI port to a phone whose stock kernel is
5.10 and whose vendor userspace cannot be rebuilt. Find every remaining bug,
ABI mismatch, regression risk, and missing driver, then tell the maintainer
the exact fixes needed, in severity order, with file/line or log evidence.

Constraints for your recommendations:

- The target is **slot `_b`**, kernel `6.6.118-android15-8-g4d05d8779bfd-4k`.
  Slot `_a` is the stock 5.10 fallback; it is not evidence for 6.6.
- The vendor userspace (HWC, HALs, and the stock 5.10 `.ko` files in
  `/vendor/lib/modules`) is fixed. Only kernel-side changes are possible.
- Every proposed fix must be testable by flashing `boot_b`/`vendor_boot_b`
  and must not break the verified-working list in §2.
- Quote evidence. Do not call something fixed without a boot result,
  `sys.boot_completed=1`, or a cited log.

---

## 1. Environment

| Item | Value |
| --- | --- |
| Device | TECNO Pova 5 Pro, codename LH8n, SoC MT6833 |
| Android | 15, GKI 2.0 (android15-6.6), arm64 |
| Test slot | `_b` (6.6); `_a` is the 5.10 fallback |
| Kernel | `6.6.118-android15-8-g4d05d8779bfd-4k` |
| Build | CI on push to `main`; artifacts `boot.img`, `vendor_boot.img`, `dtbo.img`, modules |
| Root | KSU (kowsu fork); shell `su` gives uid 0 `u:r:ksu:s0` |
| Repo layout | `kernel/` = MT6833 GKI 6.6; `device-modules/` = kernel modules; `ports/` = donor/port deltas copied over `device-modules/` by CI |
| Stock artifacts | `/home/naze/oss/lh8n/` (headers/modules/prebuilt only; no kernel source) |

The stock 5.10 kernel source was never published. Drivers were reconstructed
from: the MT6833 6.6 "Gold" donor, the MT6789 6.12 Transsion reference
(`mt6789-transsion/android_kernel_devices_modules-6.12`,
`android_vendor_mediatek_kernel_modules-6.12`), decompilation, and live
tracing. Treat reconstructed code as analyst inference, not original source.

---

## 2. Verified working on `_b` 6.6 (do not regress)

- UFS + vold/FBE decryption.
- MT6359P PMIC, MT6360, HL7138 charger.
- EMI MPU, IOMMU/MMQoS.
- Trustonic TEE, Keymaster, Gatekeeper, Fingerprint HAL.
- Mali GLES (`Mali-G57 MC2`), Vulkan.
- Panel output via vendor HWC at `1080x2460`.
- `tran_touch` + FT8720 touch.
- ADB.
- KSU root from shell (`adb shell su`, uid 0, `u:r:ksu:s0`).
- Battery capacity non-zero and stable (§4.1).
- Thermal HAL `running` with `mtktswmt-*` zones (§4.2).

---

## 3. Timeline and evidence

### 3.1 Display/HWC work (commits `9ffa474a1`, `252229c02`, `b366e9573`, `1e10a65ed`)

`9ffa474a1` restored legacy DRM properties the stock HWC sets
(`SKIP_CONFIG`, `PLANE_PROP_PLANE_ALPHA`, `PLANE_PROP_ALPHA_CON`).
`252229c02` normalized the layering reply `disp_idx` and changed `mtkts_bts`
to thermistor channel 2. `b366e9573` added the 4-CRTC `drm_mtk_layering_info_v3`
outer ABI (`_Static_assert(sizeof == 0xa8)`) and translated fields one by one
because the stock HWC sends 0xa8 bytes while the 6.6 struct is larger.

That left a second, nested ABI mismatch. `1e10a65ed` is the candidate fix
described in §3.2.

### 3.2 Root cause of the `composer@2.3-service` SIGABRT loop

Symptom:

```
E hwcomposer: [HWCDisplay] setupGlesLayers() gles[1,1] fbt_hw_layer_idx:4294967295
E hwcomposer: [HWCDisplay] try to fill HWLayer with invalid index for client target: 0xffffffff(0xf)
F libc    : Fatal signal 6 (SIGABRT) ... composer@2.3-se
```

Tombstone:

```
#00 pc 00000000000f4a1c  .../libc.so (abort+156)
#01 pc 00000000000ce3c8  /vendor/lib64/hw/hwcomposer.mtk_common.so
    (HWCDisplay::beforePresent(unsigned int)+3540)
```

`HWCMediator::displayPresent()` → `HWCDisplay::beforePresent()` → `abort()`.
The abort string in the binary is
`"[%s] try to fill HWLayer with invalid index for client target: 0x%x(0x%x)"`.
`beforePresent` loads the FBT index from display `+0x12c` and bounds-checks it
before indexing the layer array; it is `0xffffffff`.

Why: the device HWC is an older build than the open-source 2.0.0 tree. From
`hwcomposer.mtk_common.so`:

- `DrmHrt::fillLayerConfigList` allocates `calloc(layers, 0x3c)` and walks the
  layer array with stride `0x3c` (`0xf92f0: mov w1,#0x3c`, `0xf935c: add
  x26,x26,#0x3c`). It also allocates `calloc(layers, 0x120)` for `mml_frame_info`.
- It prefills every layer with `ovl_id = (uint32_t)-1` and `ext_sel_layer = -1`.
- This kernel's `struct drm_mtk_layer_config` is **0x48** because it added
  `__u64 buffer_alloc_id` at offset `0x38` (see
  `include/uapi/drm/mediatek_drm.h`).

Consequence with the old 0x48-stride code:

1. Input copy at 0x48 stride: kernel layer 0's `buffer_alloc_id` (offset 0x38)
   reads HWC layer 0 `compress/secure` plus **HWC layer 1's `ovl_id`**, which
   is `0xffffffff`.
2. Write-back at 0x48 stride: HWC layer 1's `ovl_id` (offset 0x3c) reads
   kernel layer 0's `buffer_alloc_id` high dword, i.e. `0xffffffff`.
3. `fbt_hw_layer_idx = hrt_config_list[gles_head].ovl_id` is `0xffffffff`;
   `beforePresent()` aborts. HWC respawns and repeats every ~13 s, so
   SurfaceFlinger never completes a frame and `sys.boot_completed` stays unset.

Fix in `1e10a65ed`
(`device-modules/drivers/gpu/drm/mediatek/mediatek_v2/mtk_layering_rule_base.c`):

- Add `struct drm_mtk_layer_config_v3` (0x3c, no `buffer_alloc_id`) and
  `layer_config_from_v3()` / `layer_config_to_v3()`.
- Translate **both** directions per layer when `legacy_abi` is true:
  `_copy_layer_info_from_disp()` (input) and `_copy_layer_info_by_disp()`
  (write-back), at `i * 0x3c`.
- Leave `mml_cfg` zeroed (the 5.10 `mml_frame_info` is 0x120 and MT6833 has no
  MML).
- The 64-bit ioctl passes `legacy_abi=true`; the compat ioctl keeps the 6.6
  layout (`false`).

**Verification status: VERIFIED on `_b` (`1e10a65ed`, CI run `48773425869`).**
`sys.boot_completed=1`, bootanim stopped, composer stable, no composer
tombstones, KSU `su` uid 0, thermal HAL running. Log bundle:
`/home/naze/lh8n-debug/lh8n-6.6-logs-1e10a65ed.zip`.

Questions for the auditor:

- Is the 0x3c translation complete, or does the stock HWC also read/write any
  field outside `drm_mtk_layer_config` that the 6.6 kernel now misplaces?
- The outer struct has no `disp_caps[]`/`frame_idx[]` in the 5.10 ABI. Does
  the stock HWC depend on any reply flag that is now silently dropped? (It
  cannot, if the stock 5.10 kernel never sent it — verify.)
- Are there other 5.10 vs 6.6 `drm_mtk_layer_config` users in the HWC binary
  with the same 0x48 assumption (e.g. a second ioctl path)?
- Is `ovl_id` semantics for the GLES `gles_head` layer correct on MT6833
  (`plane_idx` assignment in `_dispatch_lye_blob_idx`)?

### 3.3 Battery/gauge (commit `a7a41a2c0`, verified)

Before: the kernel gauge was inert in FG-daemon mode (`gm->algo.active ==
false`), capacity read `0`, and userspace shut down with
`sys.boot.reason=shutdown,battery` after ~2 minutes (no new pstore; the death
was userspace, not a kernel panic).

Fix: in `drivers/power/supply/mtk_battery.c` `battery_init()`, seed the gauge
from the LK OCV in daemon mode (`gm->algo.active = true;
battery_algo_init(gm)`), letting vendor `fuelgauged` override later with
`FG_DAEMON_CMD_SET_KERNEL_SOC`.

Verified on `_b`: capacity 49 (non-zero, stable), no `shutdown,battery`, ADB up
~28 s, thermal HAL running, `camerahalserver` alive.

Open question: if the stock 5.10 `fuelgauged` does not speak the 6.6 netlink
protocol, the kernel-seeded SOC is static and never tracks charge. Verify the
netlink command set in the 6.6 battery driver against the 5.10 daemon.

### 3.4 Thermal (commits `98a2b85b9`, `e48353bd5`, `4fd0574b5`, verified)

`thermal_monitor.ko` is shipped via the vendor_boot ramdisk `modules.load`
appended after the stock list (`EXTRA`, not `EARLY`). The MT6833 build uses
the v5 thermal monitor, so `wmt_tm_init()`/`wmt_tm_deinit()` were re-enabled in
`thermal/v5/mtk_thermal_monitor.c`.

Verified: `mtktswmt-*` zones exist, `/proc/wmt_tm` exists, vendor thermal HAL
is `running` with the stock config.

Open question: does the v5/v6 selection cover every MT6833 SKU, and is the
`thermal_interface.ko`/cooler set complete for the vendor HAL's expected node
list?

### 3.5 Fingerprint HAL / hwservicemanager abort loop (open, after boot)

After the first successful boot, `hwservicemanager` aborts in
`tryStartService()`/`getService()` for
`android.hardware.biometrics.fingerprint@2.1::IBiometricsFingerprint/default`.
`init.svc.vendor.fps_hal` is `running`, but the HIDL interface is never
registered, `/dev/goodix_fp` and `/sys/class/goodix_fp` do not exist, and each
retry spawns a thread until hwservicemanager aborts (~9558 threads observed),
then it restarts and repeats. `gf_spi_tee.ko` is loaded but never probes:
the DT node is `fingerprint { compatible = "mediatek,goodix-fp"; }`
(`lh8n.dts:2568`) while `gf_of_match` lists `tran_fp` and
`goodix,goodix-fp`, and the only fingerprint SPI device is `spi0.0`
(`spi:tran_fp`). Evidence:
`logs-1e10a65ed/after/hwservicemanager-thread-leak.txt` in the log bundle.

### 3.6 Camera (open, suppressed)

`seninf_clk_open()` → `clk_core_prepare()` oopses when `camerahalserver`
opens the sensor; the crash was the boot blocker until it was suppressed with
`chmod 000 /dev/seninf` from a KSU `service.d` script (late_start). This is a
workaround: the camera does not work.

Open question: the exact clk that has no 6.6 provider (or a `clk_prepare`
contract change) and the minimal provider/flag fix. `pstore` still contains the
older `seninf_clk_open` panic; it is stale for later deaths.

### 3.7 Module gap

`docs/GAP_MATRIX.md` lists 346 stock modules; 39 have no published source and
are reconstructed/RW/dropped. The boot-relevant set includes `wmt_drv`,
`fpsgo`, `connfem`, touch/panel glue, charger algorithms, and
`thermal_monitor`. The 6.6 build stages 223 modules in `vendor_boot`; the
5.10 `/vendor/lib/modules` is unused. Verify that every module the vendor
init/HALs `insmod` or depend on is either staged under a matching name or
handled by a 6.6 equivalent.

---

## 4. Current state to audit

`docs/STATUS.md` is the authoritative status log. Read it after this file.
For the `1e10a65ed` result, look for the section
"December 11, 2026 — HWC 0x3c ABI fix".

Known open items:

1. Fingerprint HAL never registers → hwservicemanager abort loop (evidence in
   §3.5). This is the highest-priority post-boot defect.
2. Camera `seninf_clk_open` oops (workaround only).
3. Static SOC if the 5.10 `fuelgauged` netlink protocol differs.
4. Any module still missing from the 6.6 ramdisk.
5. HWC behaviour under full boot: partial-GLES composition, secure layers,
   MML/`disp_caps` paths.
6. Regression risk of the ABI translators on the compat and debug paths.

---

## 5. Evidence inventory

- Latest boot logs: `/home/naze/lh8n-debug/test-a7a41a2c0/`
  (`dmesg-*.txt`, `logcat-*.txt`, `tombstones/tombstone_24`, `state.txt`).
- Battery/gauge samples: `/home/naze/lh8n-debug/cap/`.
- On-device instrumentation (KSU `service.d`): `00-logcat.sh`,
  `01-seninf-off.sh`, `02-battery-snap.sh`; logs at
  `/data/local/tmp/boot6.6.log`, `/data/local/tmp/bat6.6.log`.
- HWC binary: `/home/naze/lh8n-debug/hwc/hwcomposer.mtk_common.so`;
  disassembly `/tmp/hwc.asm` (regenerate with
  `llvm-objdump -d --no-show-raw-insn`).
- Reference 6.12 port: `/home/naze/ref/ref-6.12/`; HWC 2.0.0 source:
  `/home/naze/ref/hwcsrc/`.
- CI artifacts: `/home/naze/lh8n-debug/ci-<sha>/`.
- Stale pstore: `/home/naze/lh8n-debug/pstore/prev-console.txt`.

---

## 6. Required output

Severity-ordered findings, one per row:

```
ID | severity (blocker/major/minor) | file:line or log line | what is wrong |
exact fix | regression risk | test that proves it
```

Then:

1. The two or three fixes that are most likely to unblock daily use next.
2. Anything in §2 that the current diff could break.
3. A short list of checks the maintainer should run before the next flash.

No praise, no restatement. Cite evidence.
