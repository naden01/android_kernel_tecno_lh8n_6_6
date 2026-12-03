#!/bin/bash
# Rebuild only the external modules using the already-built kernel in out/KERNEL_OBJ.
# Use after fixing a driver error so the one-hour kernel build is not repeated.
set -u
R=/home/naze/kernel/work/lh8n-6.6
CLANG=$R/prebuilts/clang/host/linux-x86/clang-r510928
KBT=$R/prebuilts/kernel-build-tools/linux-x86
OUT=$R/out
JOBS=${JOBS:-2}
K=$R/kernel-6.6
KO=$OUT/KERNEL_OBJ
DM=kernel_device_modules-6.6
HQ=vendor/huaqin/kernel_modules/gold
VM=vendor/mediatek/kernel_modules
export PATH=/home/naze/kernel/tools/usr/bin:$CLANG/bin:$PATH
export LD_LIBRARY_PATH=/home/naze/kernel/tools/usr/usr/lib/x86_64-linux-gnu:$KBT/lib64
export BISON_PKGDATADIR=/home/naze/kernel/tools/usr/usr/share/bison
export C_INCLUDE_PATH=/home/naze/kernel/tools/usr/usr/include${C_INCLUDE_PATH:+:$C_INCLUDE_PATH}
export LIBRARY_PATH=/home/naze/kernel/tools/usr/usr/lib/x86_64-linux-gnu${LIBRARY_PATH:+:$LIBRARY_PATH}

mkdir -p "$OUT/logs"
FAIL=0
log() { echo "$(date +%T) $*" | tee -a "$OUT/logs/build.txt"; }
SCM=g4d05d8779bfd
REL=6.6.118-android15-8-$SCM-4k
FL=(ARCH=arm64 CLANG_TRIPLE=aarch64-linux-gnu- CC=clang LD=ld.lld LLVM=1 LLVM_IAS=1
  KERNELRELEASE=$REL KCONFIG_EXT_PREFIX=../$DM/ DEVICE_MODULES_REL_DIR=../$DM
  DEVICE_MODULES_PATH=$K/../$DM DEVCIE_MODULES_INCLUDE=-I$K/../$DM/include
  MTK_KERNEL_MODULES_PATH=$K/../$VM MTK_KERNEL_MODULES_OUT=$OUT/$VM
  PAHOLE=$KBT/bin/pahole)

SYM=$OUT/external.symvers
: > "$SYM"
merge_symvers() {
  python3 - "$@" <<'PY'
import sys
out, files = sys.argv[1], sys.argv[2:]
seen = {}
for f in files:
    try: fh = open(f)
    except OSError: continue
    for line in fh:
        p = line.rstrip('\n').split('\t')
        if len(p) < 2 or not p[0].startswith('0x'): continue
        mod = p[2] if len(p) > 2 else ''
        # The kernel's own symvers (including vmlinux) is read by modpost
        # automatically; passing it again makes modpost report "exported twice".
        if mod in ('', '<none>', 'vmlinux'): continue
        while len(p) < 5: p.append('')  # 6.6 modpost needs CRC,name,mod,export,namespace
        seen[p[1]] = '\t'.join(p[:5])
    fh.close()
with open(out, 'w') as fh:
    for name in sorted(seen): fh.write(seen[name] + '\n')
PY
}

ext() {
  local m=$1; shift
  # Each vendor Makefile includes device-modules/Makefile.include, which adds
  # the device modules' symbols on its own. Passing our accumulated dump here
  # duplicates those symbols (and vmlinux) and modpost rejects them.
  make -j$JOBS -k "${FL[@]}" CONFIG_DEBUG_INFO_BTF_MODULES= CONFIG_MODULE_SCMVERSION= \
    KCFLAGS=-D__ANDROID_COMMON_KERNEL__ "$@" \
    -C "$R/$m" M=${EXTM:-../$m} KERNEL_SRC=$K OUT_DIR=$KO O=$KO \
    > "$OUT/logs/$(echo "$m" | tr / _).log" 2>&1
  local rc=$?; [ $rc -eq 0 ] || FAIL=1
  log "$m: rc $rc"
  for sv in "$R/$m/Module.symvers" "$OUT/$m/Module.symvers" "$OUT/$(dirname "$m")/Module.symvers"; do
    [ -f "$sv" ] && { merge_symvers "$SYM" "$SYM" "$sv"; break; }
  done
}

ext "$DM"
ext "$HQ"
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
find "$OUT" -name '*.ko' -not -path "$OUT/modules/*" -print0 | while IFS= read -r -d '' k; do
  llvm-strip --strip-debug -o "$OUT/modules/$(basename "$k")" "$k"
done
log "modules: $(ls "$OUT/modules" | wc -l)"
[ $FAIL -eq 0 ] || { log "FAILED: see $OUT/logs"; exit 1; }
log "BUILD OK"
