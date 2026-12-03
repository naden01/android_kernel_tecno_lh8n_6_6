#!/usr/bin/env python3
"""Summarize Ghidra decompilation output: DT properties, proc/sys nodes, chip IDs."""
import json
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path('/home/naze/kernel/work/decompiled')
OUT = Path('/home/naze/kernel/notes/DECOMP_FINDINGS.md')

DT_PROP = re.compile(r'of_(?:property_read_[a-z0-9_]+|find_property)\s*\(\s*[^,]+,\s*"([^"]+)"')
PROC = re.compile(r'(?:proc_create|proc_mkdir)\s*\(\s*"([^"]+)"')
SYS = re.compile(r'device_create_file\s*\([^,]+,\s*&dev_attr_([A-Za-z0-9_]+)')
COMPAT = re.compile(r'"([A-Za-z0-9_.,+-]*(?:awinic|focaltech|ilitek|tran|transsion|richtek|fs1599|goodix|chipone|egis|silfp)[A-Za-z0-9_.,+-]*)"', re.I)

mods = {}
for d in sorted(ROOT.iterdir()):
    if not d.is_dir():
        continue
    files = list(d.glob('*.c'))
    if not files:
        continue
    dt, proc, sysattrs, compat = set(), set(), set(), set()
    for f in files:
        t = f.read_text(errors='ignore')
        dt.update(DT_PROP.findall(t))
        proc.update(PROC.findall(t))
        sysattrs.update(SYS.findall(t))
        compat.update(COMPAT.findall(t))
    mods[d.name] = dict(functions=len(files), dt=sorted(dt), proc=sorted(proc),
                        sysfs=sorted(sysattrs), compat=sorted(compat))

lines = ['# Ghidra decompilation findings', '',
         f'{len(mods)} source-less modules decompiled into `work/decompiled/`.',
         'Ghidra pseudocode is analyst inference, not original source; it is used here only to recover',
         'device-tree bindings and the shape of each driver, not to reproduce code verbatim.', '']
for name, m in mods.items():
    lines.append(f'## {name} ({m["functions"]} functions)')
    lines.append('')
    if m['dt']:
        lines.append('- DT properties: ' + ', '.join(f'`{p}`' for p in m['dt'][:40]))
    if m['proc']:
        lines.append('- /proc nodes: ' + ', '.join(f'`{p}`' for p in m['proc'][:20]))
    if m['sysfs']:
        lines.append('- sysfs attributes: ' + ', '.join(f'`{p}`' for p in m['sysfs'][:30]))
    if m['compat']:
        lines.append('- vendor strings: ' + ', '.join(f'`{c}`' for c in m['compat'][:12]))
    lines.append('')
OUT.write_text('\n'.join(lines))
Path('/home/naze/kernel/work/decomp_summary.json').write_text(json.dumps(mods, indent=1))
print(f'wrote {len(mods)} module summaries to {OUT}')
