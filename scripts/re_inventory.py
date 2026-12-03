#!/usr/bin/env python3
"""Inventory AArch64 vendor kernel modules for the LH8n 5.10 -> 6.6 port.

For every .ko in the given directories collect:
  modinfo fields (vermagic, depends, aliases, license, srcversion, ...)
  undefined symbols and __versions CRCs (the KMI surface the module needs)
  source paths embedded by __FILE__, DT compatibles, firmware file names,
  and Transsion/vendor-specific string markers.

Usage: re_inventory.py <modules root> <out json> [more roots...]
"""
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path


def sh(args, timeout=30):
    try:
        return subprocess.run(args, capture_output=True, text=True, timeout=timeout, check=False).stdout
    except Exception:
        return ""


def elf_sections(path):
    """Minimal ELF64 section table -> list of (name, bytes)."""
    try:
        d = Path(path).read_bytes()
        shoff, = struct.unpack_from('<Q', d, 0x28)
        shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x3a)
        secs = []
        for i in range(shnum):
            name, typ, flags, addr, off, size, link, info, align, entsize = struct.unpack_from(
                '<IIQQQQIIQQ', d, shoff + i * shentsize)
            secs.append(dict(name=name, off=off, size=size))
        st = secs[shstrndx]
        for s in secs:
            end = d.find(b'\0', st['off'] + s['name'])
            s['name'] = d[st['off'] + s['name']:end].decode('latin1')
        return [(s['name'], d[s['off']:s['off'] + s['size']]) for s in secs]
    except Exception:
        return []


def modversions(path):
    """Return {symbol: crc} from the __versions section."""
    out = {}
    for name, blob in elf_sections(path):
        if name != '__versions' or len(blob) % 4:
            continue
        i = 0
        while i + 4 <= len(blob):
            crc, = struct.unpack_from('<I', blob, i)
            j = blob.find(b'\0', i + 4)
            if j < 0:
                break
            sym = blob[i + 4:j].decode('latin1', 'replace')
            if sym:
                out[sym] = f'{crc:08x}'
            i = (j + 4) & ~3
    return out


SRC = re.compile(rb'(?<![A-Za-z0-9_./-])\.\./([A-Za-z0-9_+./-]+?\.[chS])(?![A-Za-z0-9_])')
COMPAT = re.compile(rb'(?i)\b((?:mediatek|mtk|transsion|tran|vendor|focaltech|ilitek|goodix|gt|chipone|ili|ft|aw|rt|st|hl|td|boe|tm|dsi|-panel|leds|linux,|android,)[A-Za-z0-9,._+-]{2,80})')
FW = re.compile(rb'(?i)\b([A-Za-z0-9_./+-]+\.(?:bin|fw|img|dat|cfg|json|xml|ts|bin\.xz|bin\.lz4))')
MARKERS = ('transsion', 'tran_', 'TRAN', 'Transsion', 'lh8n', 'LH8n', 'pova', 'POVA', 'k6833', 'mt6833')


def strings_of(path):
    return sh(['strings', '-a', '-n', '5', path], timeout=60).encode('latin1', 'replace')


def info_module(path):
    name = os.path.basename(path)
    mod = {}
    for f in ('name', 'vermagic', 'depends', 'license', 'version', 'srcversion', 'intree', 'author', 'description'):
        mod[f] = sh(['modinfo', '-F', f, path]).strip()
    aliases = [a.strip() for a in sh(['modinfo', '-F', 'alias', path]).splitlines() if a.strip()]
    parms = [p.strip() for p in sh(['modinfo', '-F', 'parm', path]).splitlines() if p.strip()]
    undef = [l.split()[-1] for l in sh(['nm', '-u', path]).splitlines() if l.strip()]
    blob = strings_of(path)
    src = sorted({m.decode('latin1') for m in SRC.findall(blob)})
    compat = sorted({m.decode('latin1') for m in COMPAT.findall(blob)})
    fw = sorted({m.decode('latin1') for m in FW.findall(blob)})
    marks = sorted({m for m in MARKERS if m.encode() in blob})
    return {
        'file': path,
        'name': mod['name'] or name[:-3],
        'size': os.path.getsize(path),
        'vermagic': mod['vermagic'],
        'depends': [d for d in mod['depends'].split(',') if d],
        'license': mod['license'],
        'version': mod['version'],
        'srcversion': mod['srcversion'],
        'intree': mod['intree'],
        'author': mod['author'],
        'description': mod['description'],
        'aliases': aliases,
        'parms': parms,
        'undefined': undef,
        'n_undefined': len(undef),
        'crcs': modversions(path),
        'src_paths': src,
        'compatibles': compat,
        'firmware': fw,
        'markers': marks,
        'vendor_specific': bool(marks or any('tran' in x.lower() or 'lh8n' in x.lower() for x in src + compat)),
    }


def main():
    roots = sys.argv[1:-1]
    out = Path(sys.argv[-1])
    mods = {}
    for root in roots:
        for p in sorted(Path(root).rglob('*.ko')):
            rel = str(p.relative_to(root))
            part = rel.split('/')[0] if '/' in rel else root.rsplit('/', 1)[-1]
            k = p.name
            if k in mods:
                mods[k]['also_in'].append(rel)
                continue
            m = info_module(str(p))
            m['partition'] = part
            m['also_in'] = []
            mods[k] = m
            print(f'{k:52s} {m["n_undefined"]:4d} undef {len(m["crcs"]):4d} crcs {len(m["src_paths"]):3d} src {len(m["compatibles"]):3d} compat', flush=True)
    out.write_text(json.dumps(mods, indent=1, sort_keys=True))
    print(f'\nWrote {len(mods)} modules to {out}')


if __name__ == '__main__':
    main()
