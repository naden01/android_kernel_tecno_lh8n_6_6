#!/bin/bash
# Build the LH8n 6.6 GKI kernel, its device modules, and the LH8n DTB/DTBO.
# Adapted from the proven Gold stock-reproduction flow (work/verify-tools/build.sh).
#
#   CLANG/KBT/OUT/JOBS may be overridden in the environment.
# All sources live under work/lh8n-6.6 (see work/PORT_PLAN.md).
set -uo pipefail
SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
REPO_ROOT=$(cd "$SCRIPT_DIR/.." && pwd)
if [ -d "$REPO_ROOT/kernel" ] && [ -d "$REPO_ROOT/device-modules" ]; then
  R=${R:-$REPO_ROOT}
  K=${K:-$R/kernel}
  DM=${DM:-device-modules}
else
  R=${R:-$(cd "$SCRIPT_DIR/lh8n-6.6" && pwd)}
  K=${K:-$R/kernel-6.6}
  DM=${DM:-kernel_device_modules-6.6}
fi
CLANG=${CLANG:-$R/prebuilts/clang/host/linux-x86/clang-r510928}
KBT=${KBT:-$R/prebuilts/kernel-build-tools/linux-x86}
OUT=${OUT:-$R/out}
JOBS=${JOBS:-$(nproc 2>/dev/null || echo 2)}
KO=$OUT/KERNEL_OBJ
HQ=vendor/huaqin/kernel_modules/gold
VM=vendor/mediatek/kernel_modules
if [ -d /home/naze/kernel/tools/usr/bin ]; then
  export PATH=/home/naze/kernel/tools/usr/bin:$PATH
  export BISON_PKGDATADIR=/home/naze/kernel/tools/usr/usr/share/bison
  export C_INCLUDE_PATH=/home/naze/kernel/tools/usr/usr/include${C_INCLUDE_PATH:+:$C_INCLUDE_PATH}
  export LIBRARY_PATH=/home/naze/kernel/tools/usr/usr/lib/x86_64-linux-gnu${LIBRARY_PATH:+:$LIBRARY_PATH}
  export LD_LIBRARY_PATH=/home/naze/kernel/tools/usr/usr/lib/x86_64-linux-gnu${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}
fi
export PATH=$CLANG/bin:$PATH
export LD_LIBRARY_PATH=$KBT/lib64${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}

mkdir -p "$OUT"
bash "$SCRIPT_DIR/apply_lh8n_ports.sh" > "$OUT/ports.log" 2>&1 || {
  echo "apply_lh8n_ports.sh failed; see $OUT/ports.log" >&2
  exit 1
}
CFG=$R/$DM/kernel/configs/lh8n.config
grep -q 'CONFIG_DRM_PANEL_LH8N_FT8726=' "$CFG" || cat >> "$CFG" <<'EOF'

# LH8n panels ported from the 6.12 reference (see notes/PORT_DETAILS.md)
CONFIG_DRM_PANEL_LH8N_FT8726=m
CONFIG_DRM_PANEL_LH8N_ILI7807S=m
EOF

rm -rf $OUT/$DM $OUT/vendor $OUT/modules $OUT/logs $OUT/dtb
# The CI cache restores out/KERNEL_OBJ (and restore-keys can pull an older
# snapshot), so drop every stale *.ko under $OUT before building. Otherwise a
# removed or renamed module from a previous run leaks into $OUT/modules via the
# find below. Object files stay cached, so incremental rebuilds stay fast.
find "$OUT" -name '*.ko' -delete 2>/dev/null || true
mkdir -p "$KO" "$OUT/logs" "$OUT/dtb"
FAIL=0
log() { echo "$(date +%T) $*" | tee -a "$OUT/logs/build.txt"; }

# The public AOSP GKI kernel at this commit is 6.6.118. Kernel and modules must
# carry the same release string; the build id is taken from Gold's verified
# flow so that KMI-related tooling sees a well-formed android15-8 release.
SCM=g4d05d8779bfd
REL=6.6.118-android15-8-$SCM-4k
FL=(ARCH=arm64 CLANG_TRIPLE=aarch64-linux-gnu- CC=clang LD=ld.lld LLVM=1 LLVM_IAS=1
  KERNELRELEASE=$REL KCONFIG_EXT_PREFIX=../$DM/ DEVICE_MODULES_REL_DIR=../$DM
  DEVICE_MODULES_PATH=$K/../$DM DEVCIE_MODULES_INCLUDE=-I$K/../$DM/include
  MTK_KERNEL_MODULES_PATH=$K/../$VM MTK_KERNEL_MODULES_OUT=$OUT/$VM
  PAHOLE=$KBT/bin/pahole)
mk() { make -j$JOBS "${FL[@]}" -C "$K" O=$KO "$@"; }

log "config: start"
cp "$K/arch/arm64/configs/gki_defconfig" "$KO/.config"
mk olddefconfig > "$OUT/logs/config.log" 2>&1 || { echo "olddefconfig failed" >&2; exit 1; }
for c in mgk_64_k66.config mt6833_overlay.config gold.config lh8n.config; do
  (cd "$KO" && "$K/scripts/kconfig/merge_config.sh" -m -O "$KO" "$KO/.config" "$R/$DM/kernel/configs/$c") \
    >> "$OUT/logs/config.log" 2>&1 || { echo "merge_config $c failed" >&2; exit 1; }
  mk olddefconfig >> "$OUT/logs/config.log" 2>&1 || { echo "olddefconfig after $c failed" >&2; exit 1; }
done
mk prepare >> "$OUT/logs/config.log" 2>&1 || { echo "prepare failed" >&2; exit 1; }
log "config: $(grep -c '=' "$KO/.config") options, release $(cat "$KO/include/config/kernel.release")"

log "kernel: building Image and in-tree modules"
mk Image modules module_scmversion=$SCM > "$OUT/logs/kernel.log" 2>&1
rc=$?; [ $rc -eq 0 ] || FAIL=1
log "kernel: rc $rc"

# Board device tree and overlay. Compile base DTB from lh8n.dts and DTBO
# from lh8n_overlay.dts (not lh8n.dtb).
D="$R/$DM/arch/arm64/boot/dts/mediatek"
DI="$K/scripts/dtc/include-prefixes $R/$DM/include $R/$DM/arch/arm64/boot/dts $D"
compile_dt() {
  clang -E -nostdinc $(printf -- '-I%s ' $DI) -undef -D__DTS__ -x assembler-with-cpp \
    -o "$OUT/dtb/$1.tmp" "$D/$1" >> "$OUT/logs/dtb.log" 2>&1 &&
  "$KO/scripts/dtc/dtc" -q -O dtb -o "$OUT/dtb/$2" -b 0 $(printf -- '-i%s ' $D $DI) -@ "$OUT/dtb/$1.tmp" \
    >> "$OUT/logs/dtb.log" 2>&1
  rc=$?; [ $rc -eq 0 ] || FAIL=1
  log "$2: rc $rc"
}
compile_dt lh8n.dts lh8n.dtb
compile_dt lh8n_overlay.dts lh8n_overlay.dtbo
"$KBT/bin/mkdtboimg" create "$OUT/dtb/dtbo.img" --page_size=2048 "$OUT/dtb/lh8n_overlay.dtbo" \
  >> "$OUT/logs/dtb.log" 2>&1
rc=$?; [ $rc -eq 0 ] || FAIL=1
log "dtbo.img: rc $rc"

# External modules. Cross-module symbol versions are accumulated from each
# successful build instead of using another device's stock.symvers: the 5.10
# CRCs on LH8n cannot be used with a 6.6 kernel.
SYM=$OUT/external.symvers
: > "$SYM"
merge_symvers() {
  python3 - "$@" <<'PY'
import sys
out, files = sys.argv[1], sys.argv[2:]
seen = {}
for f in files:
    try:
        fh = open(f)
    except OSError:
        continue
    for line in fh:
        p = line.rstrip('\n').split('\t')
        if len(p) < 2 or not p[0].startswith('0x'):
            continue
        mod = p[2] if len(p) > 2 else ''
        if mod in ('', '<none>', 'vmlinux'):
            continue          # kernel exports are already in Module.symvers
        while len(p) < 5: p.append('')  # 6.6 modpost needs CRC,name,mod,export,namespace
        seen[p[1]] = '\t'.join(p[:5])
    fh.close()
with open(out, 'w') as fh:
    for name in sorted(seen):
        fh.write(seen[name] + '\n')
PY
}

ext() {
  local m=$1; shift
  make -j$JOBS -k "${FL[@]}" CONFIG_DEBUG_INFO_BTF_MODULES= CONFIG_MODULE_SCMVERSION= \
    KCFLAGS=-D__ANDROID_COMMON_KERNEL__ "$@" \
    -C "$R/$m" M=${EXTM:-../$m} KERNEL_SRC=$K OUT_DIR=$KO O=$KO \
    > "$OUT/logs/$(echo "$m" | tr / _).log" 2>&1
  local rc=$?; [ $rc -eq 0 ] || FAIL=1
  log "$m: rc $rc"
  local sv
  for sv in "$R/$m/Module.symvers" "$OUT/$m/Module.symvers" "$OUT/$(dirname "$m")/Module.symvers"; do
    [ -f "$sv" ] && { merge_symvers "$SYM" "$SYM" "$sv"; break; }
  done
}

# The ported touch modules are wired into the device-modules Makefile so
# modpost sees all of their cross-symbols in a single pass.
# Skip Xiaomi gold vendor/huaqin modules (FT3683G collides with LH8n focaltech,fts).
ext "$DM"
for m in connectivity/common connectivity/wlan/adaptor/build/connac1x \
    connectivity/wlan/core/gen4m/build/connac1x/6833 \
    connectivity/bt/mt66xx/wmt connectivity/gps/gps_stp connectivity/fmradio \
    gpu fpsgo_cus met_drv_v3 met_drv_v3/met_api sched_cus; do
  case $m in
    connectivity/wlan/core/gen4m/*) ext "$VM/$m" DRIVER_BUILD_DATE=20260811140018 ;;
    *) ext "$VM/$m" ;;
  esac
done

rm -rf "$OUT/modules"; mkdir -p "$OUT/modules"
while IFS= read -r -d '' k; do
  llvm-strip --strip-debug -o "$OUT/modules/$(basename "$k")" "$k" || FAIL=1
done < <(find "$OUT" -name '*.ko' -not -path "$OUT/modules/*" -print0)
log "modules: $(ls "$OUT/modules" | wc -l); errors: $(grep -ch ' error:\|ERROR:' "$OUT"/logs/*.log | paste -sd+ | bc 2>/dev/null || echo 0)"

# Reject duplicate exports among modules that Android will actually load.
# Alternatives may be built, but conflicting load-listed providers panic init.
if [ $FAIL -eq 0 ]; then
  LOAD_LIST="$R/prebuilt/ramdisk/vendor-modules.load"
  if [ -f "$LOAD_LIST" ]; then
    python3 "$SCRIPT_DIR/check_module_exports.py" "$OUT/modules" \
      --kernel-symvers "$KO/Module.symvers" --load-list "$LOAD_LIST" \
      --alias mtk-lpm.ko=mtk-lpm-legacy.ko \
      --alias mtk-lpm-dbg-common-v1.ko=mtk-lpm-dbg-common-v1-legacy.ko \
      --alias mtk-lpm-plat-v1.ko=mtk-lpm-plat-v1-legacy.ko \
      --alias mtk-lpm-dbg-mt6833.ko=mtk-lpm-dbg-mt6833-legacy.ko \
      >> "$OUT/logs/module-exports.log" 2>&1
    rc=$?; [ $rc -eq 0 ] || FAIL=1
    log "module-exports: rc $rc (see $OUT/logs/module-exports.log)"
  fi
fi

if [ $FAIL -eq 0 ]; then
  log "BUILD OK: $OUT/modules, $OUT/dtb/lh8n.dtb, $OUT/dtb/dtbo.img"
else
  log "FAILED: a build step returned non-zero; see $OUT/logs"
  exit 1
fi
