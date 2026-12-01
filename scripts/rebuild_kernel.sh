#!/bin/bash
# Rebuild vmlinux/Image and in-tree modules in the existing KERNEL_OBJ after a
# config fragment change. Avoids the full clean rebuild in build_lh8n_ports.sh.
set -u
R=/home/naze/kernel/work/lh8n-6.6
K=$R/kernel-6.6
KO=$R/out/KERNEL_OBJ
DM=kernel_device_modules-6.6
CLANG=$R/prebuilts/clang/host/linux-x86/clang-r510928
KBT=$R/prebuilts/kernel-build-tools/linux-x86
JOBS=${JOBS:-2}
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
mkdir -p "$R/out/logs"
make -j$JOBS "${FL[@]}" -C "$K" O=$KO Image modules module_scmversion=$SCM \
  > "$R/out/logs/kernel-rebuild.log" 2>&1
rc=$?
echo "$(date +%T) kernel rebuild rc $rc; see $R/out/logs/kernel-rebuild.log"
exit $rc
