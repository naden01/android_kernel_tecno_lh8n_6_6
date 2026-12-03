#!/usr/bin/env python3
"""Compare LH8n built 6.6 modules against the stock 5.10 module set and gap matrix.

Run after a clean build:  python3 work/compare_modules.py [out/modules]
"""
import json
import sys
from pathlib import Path

ROOT = Path('/home/naze/kernel')
MODDIR = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / 'work/lh8n-6.6/out/modules'

stock = json.load(open(ROOT / 'work/stock_modules.json'))
gap = {e['name']: e['status'] for e in json.load(open(ROOT / 'work/gap_matrix.json'))}
built = {p.name for p in MODDIR.glob('*.ko')}

stock_names = set(stock)
matched = stock_names & built
missing = stock_names - built
extra = built - stock_names

print(f"stock={len(stock_names)} built={len(built)} matched={len(matched)} "
      f"missing={len(missing)} extra={len(extra)}")

print("\n== Built but NOT in stock (Gold/Xiaomi extras to prune) ==")
for n in sorted(extra):
    print("  ", n)

print("\n== Stock modules NOT built, by gap status ==")
by_status = {}
for n in sorted(missing):
    by_status.setdefault(gap.get(n, 'unknown'), []).append(n)
for status in ('missing', 'old419', 'gki', 'ref612', 'gold', 'unknown'):
    items = by_status.get(status, [])
    if items:
        print(f"\n  [{status}] ({len(items)})")
        for n in items:
            print("   ", n)

# Ported modules that were classified as missing but are now built from 6.12
print("\n== Recovered 'missing' modules now built (ported from 6.12) ==")
for n in sorted(missing & set(gap)):
    if gap[n] == 'missing' and any(
        k in n for k in ('ft8726', 'ili7807s', 'tran_touch', 'panel-ft8726', 'panel-ili7807s')
    ):
        print("  ", n)
