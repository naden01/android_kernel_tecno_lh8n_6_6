#!/usr/bin/env python3
"""Map stock module names (from LH8n modules.load) to built 6.6 module files.

Prints three sections: exact matches, fuzzy rename candidates, and no match.
"""
from pathlib import Path
import difflib
import json

DT = Path('/home/naze/kernel/firmware/lh8n-device-tree/modules')
OUT = Path('/home/naze/kernel/work/lh8n-6.6/out/modules')
stock = set()
for f in DT.glob('modules.load.*'):
    for line in f.read_text().splitlines():
        n = line.strip()
        if n.endswith('.ko'):
            stock.add(n)
built = {p.name for p in OUT.glob('*.ko')}

exact = sorted(stock & built)
fuzzy = []
missing = []
for n in sorted(stock - built):
    matches = difflib.get_close_matches(n, built, n=1, cutoff=0.55)
    if matches:
        fuzzy.append((n, matches[0]))
    else:
        missing.append(n)

print(f"stock_load={len(stock)} built={len(built)} exact={len(exact)} "
      f"fuzzy={len(fuzzy)} no_match={len(missing)}")

print("\n== Rename candidates (stock -> built) ==")
for a, b in fuzzy:
    print(f"  {a:45s} -> {b}")

print("\n== No built module (stock load entries) ==")
gap = {e['name']: e['status'] for e in json.load(open('/home/naze/kernel/work/gap_matrix.json'))}
for n in missing:
    print(f"  {n:45s} [{gap.get(n, 'unknown')}]")
