#!/usr/bin/env python3
"""Generate compact static-RE dossiers for source-less LH8n modules.

Uses nm/strings/modinfo (no decompiler needed) to recover:
  - named functions left in the stripped module
  - exported/data symbols (the module's KMI contribution)
  - DT compatibles, /proc + /sys nodes, firmware files, vendor log prefixes
  - undefined kernel APIs grouped by subsystem (what the module actually uses)

Usage: deep_re.py <modules.json> <out.md>
"""
import json
import re
import subprocess
import sys
from collections import Counter
from pathlib import Path


def sh(args, timeout=60):
    try:
        return subprocess.run(args, capture_output=True, text=True, timeout=timeout).stdout
    except Exception:
        return ''


SUBSYSTEMS = {
    'spi': r'^spi_', 'i2c': r'^i2c_|^of_i2c', 'gpio': r'^devm?_gpio|^gpiod_',
    'irq': r'irq|interrupt', 'input': r'^input_', 'of/dt': r'^of_|^devm_of',
    'sysfs': r'^sysfs_|^device_create|^class_create', 'proc': r'^proc_',
    'clk': r'^clk_|^devm_clk', 'regulator': r'^regulator_|^devm_regulator',
    'power_supply': r'^power_supply_|^charger_', 'thermal': r'^thermal_',
    'net': r'^(netdev|netif|skb|register_net|alloc_net|dev_alloc)',
    'work/timer': r'^schedule_|^queue_|^mod_timer|^setup_timer|^timer_|^work_',
    'memory': r'^k(malloc|zalloc|free|memdup)|^vmalloc|^dma_',
    'drm/panel': r'^drm_|^mipi_dsi|^panel_', 'regmap': r'^regmap_',
    'fs': r'^filp_open|^kernel_read|^vfs_|^fsnotify', 'misc': r'^misc_register',
    'probe': r'^platform_driver_register|^i2c_register_driver|^spi_register_driver',
}


def groups(undef):
    out = {}
    for name, pat in SUBSYSTEMS.items():
        hits = [s for s in undef if re.search(pat, s)]
        if hits:
            out[name] = hits[:10]
    return out


def dossier(name, m):
    p = Path(m['file'])
    defined = sh(['nm', '--defined-only', str(p)]).splitlines()
    funcs = []
    data = []
    for line in defined:
        parts = line.split()
        if len(parts) < 3:
            continue
        sym = parts[-1]
        if sym.startswith(('$', '__cfi', '.L')) or '.cfi_jt' in sym:
            continue
        if parts[1] in ('T', 't'):
            funcs.append(sym)
        elif parts[1] in ('D', 'd', 'R', 'r', 'B', 'b'):
            data.append(sym)
    strings = sh(['strings', '-a', '-n', '4', str(p)]).splitlines()
    def filt(pat, limit=12):
        out = []
        for s in strings:
            s = s.strip()
            if re.search(pat, s, re.I) and s not in out:
                out.append(s[:140])
            if len(out) >= limit:
                break
        return out
    nodes = filt(r'/proc/|/sys/|sysfs_|proc_create|device_create|class_create', 12)
    compat = filt(r'\b(?:mediatek|transsion|tran|focaltech|ilitek|chipone|goodix|egis|awinic|aw\d+|fs1599|hl7138|mali|mt6833)\b', 12)
    logs = filt(r'\[Tran|\[TRAN|Failed|error|warning', 10)
    fw = filt(r'\.(bin|fw|img|dat|cfg|json|xml|ts)\b', 8)
    return {
        'name': name, 'partition': m['partition'], 'size': m['size'],
        'vermagic': m['vermagic'], 'depends': m['depends'],
        'aliases': m['aliases'][:10],
        'n_functions': len(funcs), 'functions': funcs[:18],
        'n_data': len(data), 'data': data[:12],
        'undefined_groups': groups(m['undefined']),
        'nodes': nodes, 'compat_vendor': compat, 'logs': logs, 'firmware': fw,
    }


def main():
    stock = json.loads(Path(sys.argv[1]).read_text())
    gaps = json.loads(Path('/home/naze/kernel/work/gap_matrix.json').read_text())
    names = [g['name'] for g in gaps if g['status'] == 'missing']
    dossiers = []
    lines = ['# LH8n source-less modules: static RE dossiers', '',
             f'{len(names)} modules with no matching source in Gold 6.6 or the 6.12 reference.',
             'All facts below are recovered from the stripped stock `.ko` files with `nm`, `strings`, `modinfo`.', '']
    for name in names:
        if name not in stock:
            continue
        d = dossier(name, stock[name])
        dossiers.append(d)
        lines += [f'## {name}', '',
                  f"- partition: `{d['partition']}` | size: {d['size']} | vermagic: `{d['vermagic']}`",
                  f"- depends: `{', '.join(d['depends']) or '-'}`",
                  f"- aliases: `{', '.join(d['aliases'][:4]) or '-'}`",
                  f"- named functions: **{d['n_functions']}** (showing {len(d['functions'])})",
                  '']
        if d['functions']:
            lines.append('```text')
            lines += ['  ' + f for f in d['functions']]
            lines.append('```')
        lines.append('')
        if d['undefined_groups']:
            lines.append('- kernel API use: ' + '; '.join(
                f"{k} ({len(v)})" for k, v in d['undefined_groups'].items()))
        for label, key in (('proc/sys nodes', 'nodes'), ('vendor/DT strings', 'compat_vendor'),
                           ('log strings', 'logs'), ('firmware', 'firmware')):
            if d[key]:
                lines.append(f"- {label}: " + '; '.join(f'`{x}`' for x in d[key][:6]))
        lines.append('')
    Path(sys.argv[2]).write_text('\n'.join(lines))
    Path('/home/naze/kernel/work/deep_re_dossiers.json').write_text(json.dumps(dossiers, indent=1))
    print(f'wrote {len(dossiers)} dossiers to {sys.argv[2]}')


if __name__ == '__main__':
    main()
