#!/usr/bin/env python3
"""Check that every undefined symbol of a vendor_boot module is satisfied by
the kernel or by another module in vendor_boot (not a vendor-only module)."""
from pathlib import Path
import subprocess
import sys

ROOT = Path('/home/naze/kernel')
OUT = ROOT / 'work/lh8n-6.6/out'
PKG = ROOT / 'work/lh8n-6.6-package'
NM = ROOT / 'work/lh8n-6.6/prebuilts/clang/host/linux-x86/clang-r510928/bin/llvm-nm'

def exports(path):
    out = set()
    if not path.exists():
        return out
    for line in path.read_text(errors='replace').splitlines():
        p = line.split('\t')
        if len(p) >= 2:
            out.add(p[1])
    return out

kernel = exports(OUT / 'KERNEL_OBJ/vmlinux.symvers')
print(f'kernel exports: {len(kernel)}')

vb = PKG / 'modules/vendor_boot'
vend = PKG / 'modules/vendor'
vb_exports = set()
for ko in vb.glob('*.ko'):
    r = subprocess.run([str(NM), '--defined-only', str(ko)], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1].upper() in ('T', 'D', 'B', 'R'):
            vb_exports.add(p[2])

available = kernel | vb_exports
problems = []
for ko in sorted(vb.glob('*.ko')):
    r = subprocess.run([str(NM), '-u', str(ko)], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        p = line.split()
        if len(p) < 2:
            continue
        sym = p[-1]
        if sym.startswith('__') and sym not in ('__const_udelay', '__stack_chk_fail'):
            pass
        if sym not in available:
            problems.append((ko.name, sym))

print(f'vendor_boot: {len(list(vb.glob("*.ko")))} modules, {len(vb_exports)} exports')
print(f'unresolved against kernel+vendor_boot: {len(problems)}')
# Some are satisfied at runtime by GKI symbols not in vmlinux.symvers; report
# only those that also exist in a vendor-only module (a real partition bug).
vend_exports = set()
for ko in vend.glob('*.ko'):
    r = subprocess.run([str(NM), '--defined-only', str(ko)], capture_output=True, text=True)
    for line in r.stdout.splitlines():
        p = line.split()
        if len(p) >= 3 and p[1].upper() in ('T', 'D', 'B', 'R'):
            vend_exports.add(p[2])
bad = [(m, s) for m, s in problems if s in vend_exports]
print(f'of those, satisfied ONLY by a vendor module: {len(bad)}')
for m, s in bad[:40]:
    print(f'  {m}: {s}')
