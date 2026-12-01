#!/usr/bin/env python3
"""Build flashable boot/vendor_boot/dtbo images for the LH8n 6.6 test kernel.

Strategy
--------
* boot.img       : keep the ROM's generic ramdisk, replace only Image.gz.
* vendor_boot.img: keep the ROM's ramdisk contents, but replace every
                   lib/modules/*.ko and all module metadata with our 6.6
                   build, then recompress with the same legacy LZ4 format.
* dtbo.img       : our byte-exact MediaTek DTBO reconstruction.

The stock images are AVB-signed. We intentionally drop the vbmeta/AVB footer
rather than ship a stale signature: this is a test kernel for an unlocked
bootloader. Keep a backup of the current images before flashing.
"""
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile

ROOT = Path('/home/naze/kernel')
FW = ROOT / 'firmware/TECNO-LH8n'
PKG = ROOT / 'work/lh8n-6.6-package'
OUT = ROOT / 'work/lh8n-6.6-flashable'
LZ4 = ROOT / 'tools/usr/bin/lz4'

PAGE = 4096
BOOT_HEADER = b'ANDROID!'
VB_HEADER = b'VNDRBOOT'


def align(n, a=PAGE):
    return (n + a - 1) // a * a


def run(cmd, **kw):
    subprocess.run(cmd, check=True, **kw)


def build_boot():
    stock = (FW / 'boot.img').read_bytes()
    assert stock[:8] == BOOT_HEADER, 'unexpected boot magic'
    kernel_size, ramdisk_size = struct.unpack_from('<II', stock, 8)
    hdr_ver = struct.unpack_from('<I', stock, 40)[0]
    assert hdr_ver == 4, f'boot header v{hdr_ver}, expected 4'

    ramdisk_off = PAGE + align(kernel_size)
    ramdisk = stock[ramdisk_off:ramdisk_off + ramdisk_size]
    assert ramdisk[:4] == bytes.fromhex('02214c18'), 'ramdisk is not legacy LZ4'

    kernel = (PKG / 'Image.gz').read_bytes()
    hdr = bytearray(stock[:PAGE])
    struct.pack_into('<I', hdr, 8, len(kernel))  # kernel_size
    # signature_size is already zero in this ROM; leave it that way.

    img = bytearray(hdr)
    img += kernel
    img += b'\0' * (align(len(img)) - len(img))
    img += ramdisk
    img += b'\0' * (align(len(img)) - len(img))
    img += b'\0' * (len(stock) - len(img))
    (OUT / 'boot.img').write_bytes(img)
    print(f'boot.img      kernel={len(kernel)} ramdisk={len(ramdisk)} total={len(img)}')


def build_vendor_boot():
    stock = (FW / 'vendor_boot.img').read_bytes()
    assert stock[:8] == VB_HEADER, 'unexpected vendor_boot magic'
    hdr_ver, page_size = struct.unpack_from('<II', stock, 8)
    assert hdr_ver == 4 and page_size == PAGE, (hdr_ver, page_size)
    vrs, dtb_size = struct.unpack_from('<II', stock, 24)[0], struct.unpack_from('<I', stock, 2100)[0]
    vrt_size, vrt_num, vrt_entsize = struct.unpack_from('<III', stock, 2112)

    ramdisk_lz4 = stock[PAGE:PAGE + vrs]
    assert ramdisk_lz4[:4] == bytes.fromhex('02214c18'), 'vendor ramdisk is not legacy LZ4'
    dtb_off = PAGE + align(vrs)
    table_off = dtb_off + align(dtb_size)
    vrt = bytearray(stock[table_off:table_off + vrt_size])
    assert vrt_num == 1 and vrt_entsize == vrt_size

    modsrc = PKG / 'modules/vendor_boot'
    our_mods = sorted(p.name for p in modsrc.glob('*.ko'))
    assert our_mods, 'no modules staged; run package_lh8n.py first'

    with tempfile.TemporaryDirectory(dir='/tmp/opencode') as td:
        td = Path(td)
        raw = td / 'ramdisk.lz4'
        raw.write_bytes(ramdisk_lz4)
        decomp = td / 'ramdisk.img'
        run([str(LZ4), '-d', '-l', '-f', str(raw), str(decomp)],
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        root = td / 'root'
        root.mkdir()
        with open(decomp, 'rb') as src:
            run(['cpio', '-idm', '--quiet', '--no-absolute-filenames'], cwd=root, stdin=src)

        # Replace the module set. Stale 5.10 .ko files must not survive.
        moddir = root / 'lib/modules'
        for old in moddir.glob('*.ko'):
            old.unlink()
        for name in our_mods:
            shutil.copy2(modsrc / name, moddir / name)
        for meta in ('modules.dep', 'modules.alias', 'modules.softdep'):
            shutil.copy2(modsrc / meta, moddir / meta)
        # Android's vendor ramdisk reads plain "modules.load"; the device tree
        # calls that file modules.load.vendor_boot at build time.
        lists = PKG / 'modules'
        shutil.copy2(lists / 'modules.load.vendor_boot', moddir / 'modules.load')
        if (lists / 'modules.load.recovery').exists():
            shutil.copy2(lists / 'modules.load.recovery', moddir / 'modules.load.recovery')

        new_cpio = td / 'new.img'
        with open(new_cpio, 'wb') as dst:
            files = sorted((str(p.relative_to(root)) for p in root.rglob('*')), key=lambda s: s)
            run(['cpio', '-o', '-H', 'newc', '-0', '--quiet'], cwd=root, stdout=dst,
                input='\0'.join(files).encode() + b'\0')

        new_lz4 = td / 'new.lz4'
        run([str(LZ4), '-l', '-12', '-f', '-z', str(new_cpio), str(new_lz4)])
        ramdisk_new = new_lz4.read_bytes()
        assert ramdisk_new[:4] == bytes.fromhex('02214c18')

    dtbo = (PKG / 'prebuilt/dtbo.img').read_bytes()

    hdr = bytearray(stock[:PAGE])
    struct.pack_into('<I', hdr, 24, len(ramdisk_new))    # vendor_ramdisk_size
    struct.pack_into('<I', hdr, 2100, len(dtbo))        # dtb_size
    struct.pack_into('<I', vrt, 0, len(ramdisk_new))    # table ramdisk_size

    img = bytearray(hdr)
    img += ramdisk_new
    img += b'\0' * (align(len(img)) - len(img))
    img += dtbo
    img += b'\0' * (align(len(img)) - len(img))
    img += vrt
    img += b'\0' * (align(len(img)) - len(img))
    img += b'\0' * (len(stock) - len(img))
    (OUT / 'vendor_boot.img').write_bytes(img)
    print(f'vendor_boot.img ramdisk={len(ramdisk_new)} ({len(our_mods)} modules) '
          f'dtb={len(dtbo)} total={len(img)}')


def build_dtbo():
    dtbo = (PKG / 'prebuilt/dtbo.img').read_bytes()
    stock_size = (FW / 'dtbo.img').stat().st_size
    out = bytearray(dtbo)
    out += b'\0' * (stock_size - len(out))
    (OUT / 'dtbo.img').write_bytes(out)
    print(f'dtbo.img      payload={len(dtbo)} total={len(out)}')


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    build_boot()
    build_vendor_boot()
    build_dtbo()
    print(f'output: {OUT}')


if __name__ == '__main__':
    main()
