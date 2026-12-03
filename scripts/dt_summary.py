#!/usr/bin/env python3
"""Summarize a decompiled Android DTBO overlay fragment-by-fragment."""
import re
import sys
from pathlib import Path

src = Path(sys.argv[1])
txt = src.read_text(errors='replace')
parts = re.split(r'\n\tfragment@(\d+)\s*\{', txt)
lines = [f'# DT overlay RE summary: {src.name}', '',
         f'{len(parts)//2} fragments decompiled from the stock `dtbo.img`.', '']
for i in range(1, len(parts), 2):
    idx, body = parts[i], parts[i + 1]
    compats = re.findall(r'compatible = "([^"]+)"', body)
    nodes = re.findall(r'^\s{4,}([A-Za-z0-9_,@.-]+)\s*\{', body, re.M)
    props = set(re.findall(r'^\s{4,}([A-Za-z0-9_,-]+)\s*=', body, re.M))
    interesting = [p for p in sorted(props) if re.search(
        r'gpio|irq|interrupt|clock|supply|voltage|current|frequency|vendor|supplier|status|name|reg|phandle',
        p, re.I)]
    lines.append(f'## fragment@{int(idx)}')
    lines.append('')
    if compats:
        lines.append('- compatibles: ' + ', '.join(f'`{c}`' for c in dict.fromkeys(compats)))
    if nodes:
        lines.append('- nodes: ' + ', '.join(f'`{n}`' for n in dict.fromkeys(nodes))[:400])
    if interesting:
        lines.append('- key properties: ' + ', '.join(f'`{p}`' for p in interesting[:18]))
    lines.append('')
Path(sys.argv[2]).write_text('\n'.join(lines))
print(f'wrote {len(parts)//2} fragments to {sys.argv[2]}')
