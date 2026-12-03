#!/usr/bin/env python3
"""Build a stock-LH8n-module -> source-availability gap matrix.

Classifies each of the 346 stock modules as:
  gold        : source file/module target exists in the 6.6 MT6833 Gold donor
  ref612      : source exists in the MT6789 6.12 Transsion reference (needs 6.6 adaptation)
  gki         : generic Linux/GKI module expected from the common kernel
  old419      : prebuilt module built against 4.19 (treat separately)
  missing     : no source found -> must be RE'd, replaced, or dropped

Usage: gap_matrix.py > work/GAP_MATRIX.md
"""
import json
import os
import re
from collections import defaultdict
from pathlib import Path

ROOT = Path('/home/naze/kernel')
STOCK = ROOT / 'work/stock_modules.json'
GOLD = ROOT / 'donors/gold-6.6'
REF612 = ROOT / 'donors/modules-6.12'
TREE612 = ROOT / 'work/mt6789_tree.json'

# Generic modules supplied by the GKI/common kernel (or obvious mainline drivers).
GKI = set('''cfg80211 mac80211 zram zsmalloc kfifo_buf arm_dsu_pmu reboot-mode
syscon-reboot-mode regmap-spmi phy-generic rt-regmap et5904 asix ax88179_178a
cqhci sdio-uart usbnet rndis_host cdc_ether cdc_acm ath9k ath10k mt76 mt7915e
mt76x02u mt76x02e bluetooth btintel btrtl btusb btmtk uinput evdev
snd-soc-acpi snd-soc-dummy snd-usb-audio snd-usb-audio-sa
ufshcd-core ufs-mediatek sdhci-of-arasan mmc-block nvme loop
fuse overlay cryptoloop dm-crypt xt_conntrack nf_conntrack
ip_tables ip6_tables nft_chain_nat nf_nat nf_tables
vfat exfat fuse isofs cifs nls_utf8
pwm-leds leds-gpio gpio-keys fixed-regulator
of_mdio mdio-i2c i2c-dev spi-dev
sch_fq_codel sch_fq nf_defrag_ipv6 nf_defrag_ipv4'''.split())

# Modules known to come from the 4.19 GPU prebuilt blob (already detected by vermagic).
OLD419_HINT = {'defrag_gc_ko', 'dev_gc', 'read_ahead'}

SKIP_DIRS = {'.git', '.repo'}


def index_tree(root, use_git_tree=False):
    """Return (source basenames, build targets, directory names, build-file blob)."""
    by_base = defaultdict(list)
    targets = set()
    dirs = set()
    blob_parts = []
    if use_git_tree and TREE612.exists():
        d = json.loads(TREE612.read_text())
        paths = [e['path'] for e in d.get('tree', [])]
        for p in paths:
            dirs.add(p)
            if p.endswith(('.c', '.h', '.S')):
                by_base[Path(p).stem].append(p)
    else:
        for dirpath, dirnames, filenames in os.walk(root):
            dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
            rel = Path(dirpath).relative_to(root)
            dirs.add(str(rel))
            for f in filenames:
                p = Path(f)
                if p.suffix in ('.c', '.h', '.S') and p.stem:
                    by_base[p.stem].append(str(rel / f))
    if root.exists():
        for dirpath, dirnames, filenames in os.walk(root):
            dirnames[:] = [d for d in dirnames if d not in SKIP_DIRS]
            for f in filenames:
                p = Path(f)
                if f in ('Makefile', 'Kbuild', 'BUILD.bazel') or p.suffix in ('.bzl', '.mk'):
                    try:
                        txt = (Path(dirpath) / f).read_text(errors='ignore')
                    except Exception:
                        continue
                    blob_parts.append(txt)
                    for m in re.finditer(r'([A-Za-z0-9_+.@-]+)\.o\b|([A-Za-z0-9_+.@-]+)-objs\b', txt):
                        tok = m.group(1) or m.group(2)
                        targets.add(tok.rsplit('/', 1)[-1])
    return by_base, targets, dirs, '\n'.join(blob_parts)


def variants(base):
    """Alternative source/module names for a stock module basename."""
    v = {base, base.replace('-', '_'), base.replace('_', '-')}
    for suffix in ('_mt6833', '_mt6789', '_mt6853', '-v1', '_common'):
        if base.endswith(suffix):
            v.add(base[:-len(suffix)])
    for prefix in ('mtk_', 'mtk-', 'snd-soc-', 'leds-', 'flashlights-'):
        if base.startswith(prefix):
            v.add(base[len(prefix):])
    return v


def main():
    stock = json.loads(STOCK.read_text())
    gs, gt, gd, gblob = index_tree(GOLD)
    rs, rt, rd, rblob = index_tree(REF612, use_git_tree=True)
    rows = []
    counts = defaultdict(int)
    for name, m in sorted(stock.items()):
        base = name[:-3] if name.endswith('.ko') else name
        vermagic = m.get('vermagic', '')
        evidence = []
        vs = variants(base)

        def hits(sources, targets, dirs, blob, label):
            found = []
            for v in sorted(vs):
                if v in targets:
                    found.append(f'{label}:target:{v}')
                if v in sources:
                    found += [f'{label}:{p}' for p in sources[v][:2]]
                for d in dirs:
                    if d.rsplit('/', 1)[-1] == v and ('drivers' in d or 'sound' in d):
                        found.append(f'{label}:dir:{d}')
                        break
                if v in blob:
                    found.append(f'{label}:text:{v}')
                if found:
                    break
            return found[:4]

        ghits = hits(gs, gt, gd, gblob, 'gold')
        rhits = hits(rs, rt, rd, rblob, '6.12')
        if '4.19.191' in vermagic or base in OLD419_HINT:
            status = 'old419'
            evidence.append('vermagic=4.19.191')
        elif ghits:
            status = 'gold'
            evidence = ghits
        elif rhits:
            status = 'ref612'
            evidence = rhits
        elif base in GKI:
            status = 'gki'
            evidence.append('generic-linux-module')
        else:
            status = 'missing'
        counts[status] += 1
        rows.append((name, status, m.get('partition', ''), len(m.get('undefined', [])),
                     ','.join(m.get('depends', []))[:70], '; '.join(evidence)[:150]))

    out = []
    out.append('# LH8n stock module -> source gap matrix\n')
    out.append(f'Total stock modules: **{len(rows)}**\n')
    out.append('| Status | Count | Meaning |\n| --- | ---: | --- |')
    meanings = {
        'gold': 'source available in 6.6 MT6833 Gold donor',
        'ref612': 'source available in 6.12 MT6789 Transsion reference, adapt to 6.6',
        'gki': 'generic/common-kernel module',
        'old419': '4.19 prebuilt, exclude from 6.6 build',
        'missing': 'NO SOURCE: RE / replace / drop',
    }
    for k in ('gold', 'ref612', 'gki', 'old419', 'missing'):
        out.append(f'| {k} | {counts[k]} | {meanings[k]} |')
    out.append('')
    for status in ('missing', 'old419', 'gki', 'ref612'):
        subset = [r for r in rows if r[1] == status]
        out.append(f'\n## {status} ({len(subset)})\n')
        out.append('| Module | Partition | Undef | Depends | Evidence |\n| --- | --- | ---: | --- | --- |')
        for r in subset:
            out.append('| ' + ' | '.join(str(x).replace('|', '/') for x in r) + ' |')
    out.append('\n## gold (full list)\n')
    out.append('| Module | Partition | Evidence |\n| --- | --- | --- |')
    for r in rows:
        if r[1] == 'gold':
            out.append(f'| {r[0]} | {r[2]} | {r[5]} |')

    Path(ROOT / 'work/gap_matrix.json').write_text(json.dumps(
        [dict(name=r[0], status=r[1], partition=r[2], n_undefined=r[3], depends=r[4], evidence=r[5])
         for r in rows], indent=1))
    print('\n'.join(out))


if __name__ == '__main__':
    main()
