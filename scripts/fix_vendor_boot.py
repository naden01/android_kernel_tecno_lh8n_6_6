#!/usr/bin/env python3
"""Expand the vendor_boot load list to a transitive dependency closure.

Stock's 5.10 kernel had several GKI drivers built-in (e.g. CONFIG_RFKILL=y).
In 6.6 they are modules, so modules.load.vendor_boot must include them before
their consumers. This script resolves undefined symbols to provider modules
and topologically orders the result.
"""
from pathlib import Path
import os
import shutil
import subprocess
import sys

from build_flashable_images import available_modules

REPO_ROOT = Path(__file__).resolve().parent.parent
ROOT = Path(os.environ.get('LH8N_ROOT', str(REPO_ROOT if (REPO_ROOT / 'out').exists() else Path('/home/naze/kernel'))))
OUT = Path(os.environ.get('LH8N_OUT', str(ROOT / 'out' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6/out')))
PKG = Path(os.environ.get('LH8N_PKG', str(ROOT / 'lh8n-6.6-package' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6-package')))
_default_nm = ROOT / 'work/lh8n-6.6/prebuilts/clang/host/linux-x86/clang-r510928/bin/llvm-nm'
NM = Path(os.environ.get('LH8N_NM', str(_default_nm if _default_nm.exists() else (shutil.which('llvm-nm') or 'llvm-nm'))))
MODS = OUT / 'modules'
LB = PKG / 'modules/modules.load.vendor_boot'

def symbols(ko, defined):
    args = [str(NM), '--defined-only' if defined else '-u', str(ko)]
    r = subprocess.run(args, capture_output=True, text=True, check=True)
    out = set()
    for line in r.stdout.splitlines():
        p = line.split()
        if not p:
            continue
        if defined:
            if len(p) >= 3 and p[1].upper() in ('T','D','B','R','W'):
                out.add(p[2])
        else:
            out.add(p[-1])
    return out

provider = {}
for ko in sorted(available_modules(MODS).values()):
    for s in symbols(ko, True):
        provider.setdefault(s, ko.name)

kernel = set()
for line in (OUT / 'KERNEL_OBJ/vmlinux.symvers').read_text(errors='replace').splitlines():
    p = line.split('\t')
    if len(p) >= 2:
        kernel.add(p[1])

initial = [n for n in LB.read_text().split() if n.endswith('.ko')]
initial_names = set()
for n in initial:
    # load list uses stock names; map back to the file we staged
    f = PKG / 'modules/vendor_boot' / n
    initial_names.add(f.name)

needed = set(initial_names)
changed = True
while changed:
    changed = False
    for name in list(needed):
        ko = PKG / 'modules/vendor_boot' / name
        if not ko.exists():
            ko = PKG / 'modules/vendor' / name
        if not ko.exists():
            continue
        for s in symbols(ko, False):
            if s in kernel:
                continue
            p = provider.get(s)
            if p and p not in needed:
                needed.add(p)
                changed = True

# Topological order: a provider comes before its consumers.
edges = {n: set() for n in needed}  # n -> modules n depends on (within needed)
for name in needed:
    ko = PKG / 'modules/vendor_boot' / name
    if not ko.exists():
        ko = PKG / 'modules/vendor' / name
    if not ko.exists():
        continue
    for s in symbols(ko, False):
        p = provider.get(s)
        if p and p in needed and p != name:
            edges[name].add(p)

ordered = []
visiting = set()
def visit(n):
    if n in ordered or n in visiting:
        return
    visiting.add(n)
    for d in sorted(edges[n]):
        visit(d)
    visiting.discard(n)
    ordered.append(n)
for n in initial:
    f = PKG / 'modules/vendor_boot' / n
    visit(f.name)
for n in sorted(needed):
    visit(n)

# Keep stock names for entries that came from the stock load list; use the
# built filename for newly added providers.
stock_to_file = {}
for n in initial:
    f = PKG / 'modules/vendor_boot' / n
    if f.exists():
        stock_to_file[n] = f.name
file_to_stock = {v: k for k, v in stock_to_file.items()}

lines = [file_to_stock.get(n, n) for n in ordered]
LB.write_text('\n'.join(lines) + '\n')

# Copy newly needed providers into vendor_boot
for name in needed:
    src_vb = PKG / 'modules/vendor_boot' / name
    if src_vb.exists():
        continue
    src = PKG / 'modules/vendor' / name
    if src.exists():
        # Keep the vendor copy too: the same module may also appear in
        # modules.load.vendor, which is loaded from /vendor/lib/modules.
        shutil.copy2(src, PKG / 'modules/vendor_boot' / name)

print(f'vendor_boot: {len(initial)} -> {len(lines)} modules '
      f'(+{len(lines)-len(initial)} dependency providers)')
