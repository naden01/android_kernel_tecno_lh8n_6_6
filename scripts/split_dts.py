#!/usr/bin/env python3
"""Split an Android dtb/dtbo image into individual DTBs and decompile them with dtc.

Usage: split_dts.py <android-dt-image> <outdir> [prefix]
"""
import os
import struct
import subprocess
import sys
from pathlib import Path

DTC = os.environ.get('DTC', '/home/naze/kernel/tools/usr/bin/dtc')


def main():
    src = Path(sys.argv[1])
    out = Path(sys.argv[2])
    prefix = sys.argv[3] if len(sys.argv) > 3 else src.stem
    out.mkdir(parents=True, exist_ok=True)
    d = src.read_bytes()
    endian = '<' if d[0:4] == b'\x1e\xab\xb7\xd7' else '>' if d[0:4] == b'\xd7\xb7\xab\x1e' else None
    if endian is None:
        sys.exit(f'not an Android DT image: {d[0:4].hex()}')
    magic, total, hsize, esize, count, entries_off, page, version = struct.unpack_from(endian + '8I', d, 0)
    if magic != 0xd7b7ab1e:
        sys.exit(f'bad Android DT magic: {magic:#x}')
    print(f'endian={"little" if endian == "<" else "big"}')
    print(f'{src}: total={total:#x} entries={count} entry_size={esize:#x} offset={entries_off:#x} page={page:#x} version={version}')
    for i in range(count):
        off = entries_off + i * esize
        dt_size, dt_off, dt_id = struct.unpack_from(endian + 'IIQ', d, off)
        blob = d[dt_off:dt_off + dt_size]
        dtb = out / f'{prefix}_{i:03d}_{dt_id:016x}.dtb'
        dtb.write_bytes(blob)
        dts = dtb.with_suffix('.dts')
        r = subprocess.run([DTC, '-I', 'dtb', '-O', 'dts', '-o', str(dts), str(dtb)],
                           capture_output=True, text=True)
        if r.returncode:
            (out / f'{prefix}_{i:03d}.error').write_text(r.stderr)
            print(f'  [{i:3d}] id={dt_id:#018x} size={dt_size:#x} DTC FAILED: {r.stderr.strip()[:100]}')
        else:
            compat = ''
            txt = dts.read_text(errors='replace')
            c = txt.split('compatible = ')[1].split(';')[0] if 'compatible = ' in txt else ''
            print(f'  [{i:3d}] id={dt_id:#018x} size={dt_size:#x} -> {dts.name} compat={c[:70]}')


if __name__ == '__main__':
    main()
