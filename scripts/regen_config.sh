#!/bin/bash
# Regenerate the merged 6.6 config after editing a config fragment, then
# prepare the kernel object tree. Does not rebuild Image/vmlinux.
set -euo pipefail
R=/home/naze/kernel/work/lh8n-6.6
K=$R/kernel-6.6
KO=$R/out/KERNEL_OBJ
DM=kernel_device_modules-6.6
CLANG=$R/prebuilts/clang/host/linux-x86/clang-r510928
KBT=$R/prebuilts/kernel-build-tools/linux-x86
export PATH=/home/naze/kernel/tools/usr/bin:$CLANG/bin:$PATH
export LD_LIBRARY_PATH=/home/naze/kernel/tools/usr/usr/lib/x86_64-linux-gnu:$KBT/lib64
export BISON_PKGDATADIR=/home/naze/kernel/tools/usr/usr/share/bison
export C_INCLUDE_PATH=/home/naze/kernel/tools/usr/usr/include${C_INCLUDE_PATH:+:$C_INCLUDE_PATH}
export LIBRARY_PATH=/home/naze/kernel/tools/usr/usr/lib/x86_64-linux-gnu${LIBRARY_PATH:+:$LIBRARY_PATH}
SCM=g4d05d8779bfd
REL=6.6.118-android15-8-$SCM-4k
FL=(ARCH=arm64 CLANG_TRIPLE=aarch64-linux-gnu- CC=clang LD=ld.lld LLVM=1 LLVM_IAS=1
  KERNELRELEASE=$REL KCONFIG_EXT_PREFIX=../$DM/ DEVICE_MODULES_REL_DIR=../$DM
  DEVICE_MODULES_PATH=$K/../$DM DEVCIE_MODULES_INCLUDE=-I$K/../$DM/include
  MTK_KERNEL_MODULES_PATH=$K/../vendor/mediatek/kernel_modules
  MTK_KERNEL_MODULES_OUT=$R/out/vendor/mediatek/kernel_modules
  PAHOLE=$KBT/bin/pahole)
mk() { make -j2 "${FL[@]}" -C "$K" O=$KO "$@"; }

cp "$K/arch/arm64/configs/gki_defconfig" "$KO/.config"
mk olddefconfig > "$R/out/logs/config.log" 2>&1
for c in mgk_64_k66.config mt6833_overlay.config gold.config lh8n.config; do
  (cd "$KO" && "$K/scripts/kconfig/merge_config.sh" -m -O "$KO" "$KO/.config" "$R/$DM/kernel/configs/$c") \
    >> "$R/out/logs/config.log" 2>&1
  mk olddefconfig >> "$R/out/logs/config.log" 2>&1
done
mk prepare >> "$R/out/logs/config.log" 2>&1
echo "config: $(grep -c '=' "$KO/.config") options, release $(cat "$KO/include/config/kernel.release")"
grep -E '^CONFIG_(CHARGER_HL7138|TRAN_COMMON_CLASS|DRM_PANEL_LH8N_)' "$KO/.config"
