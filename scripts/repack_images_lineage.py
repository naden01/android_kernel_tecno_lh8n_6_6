#!/usr/bin/env python3
"""Rebuild boot/vendor_boot from the live Lineage backups, not stock Android 12.

The first test images were built from firmware/TECNO-LH8n, which is stock
Android 12. The phone runs LineageOS 24 / Android 17. Its generic boot ramdisk
and vendor_boot ramdisk/fstab/init are different, so the first images failed
before userspace could mark the slot successful.

This script keeps the live Lineage ramdisks and replaces only the kernel and
the vendor modules. Module names in modules.load are resolved against the 6.6
build with the same alias map used by package_lh8n.py.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import struct
import subprocess
import tempfile

from build_flashable_images import available_modules, validate_module_exports

REPO_ROOT = Path(__file__).resolve().parent.parent
ROOT = Path(os.environ.get('LH8N_ROOT', str(REPO_ROOT if (REPO_ROOT / 'out').exists() else Path('/home/naze/kernel'))))
BACKUP = Path(os.environ.get('LH8N_BACKUP', str(ROOT / 'work/device-backups/20261128-172647')))
PKG = Path(os.environ.get('LH8N_PKG', str(ROOT / 'lh8n-6.6-package' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6-package')))
BUILT = Path(os.environ.get('LH8N_BUILT', str(ROOT / 'out/modules' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6/out/modules')))
KOBJ = Path(os.environ.get('LH8N_KOBJ', str(ROOT / 'out/KERNEL_OBJ' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6/out/KERNEL_OBJ')))
OUT = Path(os.environ.get('LH8N_FLASHABLE_OUT', str(ROOT / 'lh8n-6.6-flashable-lineage' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6-flashable-lineage')))
_default_lz4 = ROOT / 'tools/usr/bin/lz4'
LZ4 = Path(os.environ.get('LH8N_LZ4', str(_default_lz4 if _default_lz4.exists() else (shutil.which('lz4') or 'lz4'))))

PAGE = 4096
BOOT_MAGIC = b'ANDROID!'
VB_MAGIC = b'VNDRBOOT'

ALIASES = {
    'mtk-lpm.ko': 'mtk-lpm-legacy.ko',
    'mtk-lpm-dbg-common-v1.ko': 'mtk-lpm-dbg-common-v1-legacy.ko',
    'mtk-lpm-plat-v1.ko': 'mtk-lpm-plat-v1-legacy.ko',
    'mtk-lpm-dbg-mt6833.ko': 'mtk-lpm-dbg-mt6833-legacy.ko',
    'ft8726_fhdp_dsi_vdo_tm_tm_lh8n.ko': 'panel-ft8726-fhdp-dsi-vdo-tm-lh8n.ko',
    'ili7807s_fhdp_dsi_vdo_txd_boe_lh8n.ko': 'panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.ko',
    'mali_kbase_mt6833.ko': 'mali_kbase_mt6833_r49.ko',
    'mali_mgm_mt6833.ko': 'mali_mgm_mt6833_r49.ko',
    'mali_prot_alloc_mt6833.ko': 'mali_prot_alloc_mt6833_r49.ko',
    'wlan_drv_gen4m.ko': 'wlan_drv_gen4m_6833.ko',
    'fmradio_drv_mt6631.ko': 'fmradio_drv_mt6631_6635.ko',
}

# Modules the LH8n 6.6 port deliberately added even though they were not in the
# Lineage 5.10 / stock Android 12 load list. Keep them so display, touch, TEE,
# charging, peripherals, and Transsion platform helpers are not lost.
PRESERVE = [
    'tran_drm_panel_i2c.ko',
    # GPU group: must load before SurfaceFlinger starts.
    'mtk_gpu_hal.ko',
    'mtk_gpufreq_wrapper_legacy.ko',
    'mtk_gpu_qos.ko',
    'ged.ko',
    'mali_dmabuf_test_mt6833_r49.ko',
    'mali_kbase_mt6833_r49.ko',
    'mali_mgm_mt6833_r49.ko',
    'mali_prot_alloc_mt6833_r49.ko',
    'met_gpu_adv_api.ko',
    'met_gpu_api.ko',
    'met_gpueb_api.ko',
    'mtk_gpufreq_mt6833.ko',
    'tran_touch.ko',
    'opsMediator.ko',
    'focaltech_noflash_common.ko',
    'ilitek_common.ko',
    'gf_spi_tee.ko',
    'mcDrvModule.ko',
    'tran_common_class.ko',
    'hl7138.ko',
    'prop_ta_class.ko',
    'rfc_ta.ko',
    'pca_rfc_ta.ko',
    'mtk_tran_hvdcp20.ko',
    'mtk_tran_tc30.ko',
    'tran_auto_test.ko',
    'tran_battery_aging.ko',
    'tran_chg.ko',
    'tran_otg.ko',
    'tran_water_detect.ko',
    'usb_switch.ko',
    'aw862xx_haptic.ko',
    'flashlights-aw36515.ko',
    'leds-aw22xxx.ko',
    'snd-soc-fs1599.ko',
    'tran_fp.ko',
    'ccci_md_clk.ko',
    'ccci_rtc.ko',
    'look_around.ko',
    'pnpmgr.ko',
    'sd_tray.ko',
    'shrink_slabd.ko',
    'tkv.ko',
    'tkv_recovery.ko',
    'tnek.ko',
    'tran_fre.ko',
    'tran_perf_util.ko',
    'tran_rhi.ko',
    'trancam_driver_elapsedtime.ko',
    'trans_sched.ko',
    'transsion_resmonitor.ko',
    'transsion_tranlog.ko',
]
ADD_OLD = True
STRIP_RECOVERY = False


def align(n, a=PAGE):
    return (n + a - 1) // a * a


def sha256(p):
    return hashlib.sha256(Path(p).read_bytes()).hexdigest()


def build_boot():
    src = (BACKUP / 'boot_b.img').read_bytes()
    assert src[:8] == BOOT_MAGIC, 'live boot magic mismatch'
    kernel_size, ramdisk_size = struct.unpack_from('<II', src, 8)
    ramdisk_off = PAGE + align(kernel_size)
    ramdisk = src[ramdisk_off:ramdisk_off + ramdisk_size]
    assert ramdisk[:4] == bytes.fromhex('02214c18'), 'live boot ramdisk is not legacy LZ4'

    kernel = (PKG / 'Image.gz').read_bytes()
    hdr = bytearray(src[:PAGE])
    struct.pack_into('<I', hdr, 8, len(kernel))

    img = bytearray(hdr)
    img += kernel
    img += b'\0' * (align(len(img)) - len(img))
    img += ramdisk
    img += b'\0' * (align(len(img)) - len(img))
    assert len(img) <= len(src), f'boot.img grew past partition: {len(img)} > {len(src)}'
    img += b'\0' * (len(src) - len(img))
    (OUT / 'boot.img').write_bytes(img)
    print(f'boot.img      kernel={len(kernel)} ramdisk={len(ramdisk)} total={len(img)}')
    return {'kernel': len(kernel), 'ramdisk': len(ramdisk), 'total': len(img)}


def gen_depmod(moddir):
    release = (KOBJ / 'include/config/kernel.release').read_text().strip()
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        mdir = td / 'lib/modules' / release
        mdir.mkdir(parents=True)
        for ko in moddir.glob('*.ko'):
            os.symlink(ko.resolve(), mdir / ko.name)
        for name in ('System.map', 'modules.builtin', 'modules.builtin.modinfo', 'modules.order'):
            src = KOBJ / name
            if src.exists():
                shutil.copy2(src, mdir / name)
        subprocess.run(['depmod', '-b', str(td), release], check=True, capture_output=True)

        prefix = '/lib/modules/'

        def prefix_all(s):
            return ' '.join(prefix + x for x in s.split() if x)

        lines = []
        for line in (mdir / 'modules.dep').read_text().splitlines():
            if not line.strip():
                continue
            target, _, deps = line.partition(':')
            lines.append((prefix_all(target) + ': ' + prefix_all(deps)).rstrip())
        (moddir / 'modules.dep').write_text('\n'.join(lines) + '\n')
        for name in ('modules.alias', 'modules.softdep'):
            shutil.copy2(mdir / name, moddir / name)
    return release


def build_vendor_boot(extract_root, strip_recovery=False):
    src = (BACKUP / 'vendor_boot_b.img').read_bytes()
    assert src[:8] == VB_MAGIC, 'live vendor_boot magic mismatch'
    vendor_ramdisk_size = struct.unpack_from('<I', src, 24)[0]
    dtb_size = struct.unpack_from('<I', src, 2100)[0]
    vrt_size, vrt_num, vrt_entsize = struct.unpack_from('<III', src, 2112)
    bootconfig_size = struct.unpack_from('<I', src, 2124)[0]
    assert vrt_num == 1 and vrt_entsize == vrt_size

    ramdisk_lz4 = src[PAGE:PAGE + vendor_ramdisk_size]
    assert ramdisk_lz4[:4] == bytes.fromhex('02214c18'), 'live vendor ramdisk is not legacy LZ4'
    dtb_off = PAGE + align(vendor_ramdisk_size)
    table_off = dtb_off + align(dtb_size)
    bootcfg_off = table_off + align(vrt_size)
    dtb = src[dtb_off:dtb_off + dtb_size]
    vrt = bytearray(src[table_off:table_off + vrt_size])
    bootcfg = src[bootcfg_off:bootcfg_off + bootconfig_size] if bootconfig_size else b''

    if strip_recovery:
        # The live vendor ramdisk is already close to LK's 64 MiB ramdisk
        # window. TWRP/recovery-only trees are not needed for a normal boot.
        for name in ('twres', 'sbin'):
            p = extract_root / name
            if p.exists():
                shutil.rmtree(p)
        for pattern in ('init.recovery.*', '*recovery.fstab'):
            for p in extract_root.glob(pattern):
                if p.is_file():
                    p.unlink()

    validate_module_exports(BUILT, KOBJ)
    built = available_modules(BUILT)

    def resolve(name):
        if name in built:
            return name
        if name in ALIASES and ALIASES[name] in built:
            return ALIASES[name]
        return None

    live_load = (extract_root / 'lib/modules/modules.load').read_text().split()
    old_load = (PKG / 'modules/modules.load.vendor_boot').read_text().split() if ADD_OLD else []

    staged = {}
    used_built = set()
    load = []
    missing = []

    def add(name):
        real = resolve(name)
        if not real:
            if name.endswith('.ko'):
                missing.append(name)
            return
        if real in used_built:
            return
        staged[name] = built[real]
        used_built.add(real)
        load.append(name)

    for name in live_load:
        add(name)
    extra_names = (old_load if ADD_OLD else []) + PRESERVE
    for name in extra_names:
        if name not in staged:
            add(name)

    moddir = extract_root / 'lib/modules'
    for old in moddir.glob('*.ko'):
        old.unlink()
    for old in moddir.glob('modules.*'):
        old.unlink()
    for name, srcmod in staged.items():
        shutil.copy2(srcmod, moddir / name)
    (moddir / 'modules.load').write_text('\n'.join(load) + '\n')
    (moddir / 'modules.load.recovery').write_text('\n'.join(load) + '\n')
    release = gen_depmod(moddir)

    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        cpio = td / 'new.cpio'
        files = sorted((str(p.relative_to(extract_root)) for p in extract_root.rglob('*')))
        with open(cpio, 'wb') as dst:
            subprocess.run(['cpio', '-o', '-H', 'newc', '-0', '--quiet'], cwd=extract_root,
                           stdout=dst, input='\0'.join(files).encode() + b'\0', check=True)
        lz4 = td / 'new.lz4'
        subprocess.run([str(LZ4), '-l', '-12', '-f', '-z', str(cpio), str(lz4)], check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        ramdisk_new = lz4.read_bytes()
    assert ramdisk_new[:4] == bytes.fromhex('02214c18')

    hdr = bytearray(src[:PAGE])
    struct.pack_into('<I', hdr, 24, len(ramdisk_new))
    struct.pack_into('<I', vrt, 0, len(ramdisk_new))

    img = bytearray(hdr)
    img += ramdisk_new
    img += b'\0' * (align(len(img)) - len(img))
    img += dtb
    img += b'\0' * (align(len(img)) - len(img))
    img += vrt
    img += b'\0' * (align(len(img)) - len(img))
    if bootcfg:
        img += bootcfg
        img += b'\0' * (align(len(img)) - len(img))
    assert len(img) <= len(src), f'vendor_boot.img grew past partition: {len(img)} > {len(src)}'
    img += b'\0' * (len(src) - len(img))
    (OUT / 'vendor_boot.img').write_bytes(img)
    print(f'vendor_boot.img ramdisk={len(ramdisk_new)} ({len(staged)} modules) '
          f'dtb={len(dtb)} total={len(img)}')
    print(f'depmod release: {release}')
    if missing:
        print(f'live load entries with no 6.6 module ({len(missing)}):')
        for name in missing:
            print(f'  {name}')
    return {'ramdisk': len(ramdisk_new), 'modules': len(staged), 'dtb': len(dtb),
            'total': len(img), 'missing': missing, 'release': release}


def build_dtbo():
    payload = (PKG / 'prebuilt/dtbo.img').read_bytes()
    target = (BACKUP / 'dtbo_b.img').stat().st_size
    out = bytearray(payload)
    assert len(out) <= target
    out += b'\0' * (target - len(out))
    (OUT / 'dtbo.img').write_bytes(out)
    print(f'dtbo.img      payload={len(payload)} total={len(out)}')
    return {'payload': len(payload), 'total': len(out)}


def main():
    global OUT, PRESERVE, ADD_OLD, STRIP_RECOVERY
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=str(OUT))
    ap.add_argument('--no-preserve', action='store_true',
                    help='drop the extra touch/TEE/charger modules not in the live load list')
    ap.add_argument('--live-only', action='store_true',
                    help='use only modules resolved from the live Lineage load list')
    ap.add_argument('--strip-recovery', action='store_true',
                    help='remove TWRP/recovery-only files to shrink the vendor ramdisk')
    args = ap.parse_args()
    OUT = Path(args.out)
    if args.no_preserve:
        PRESERVE = []
    if args.live_only:
        ADD_OLD = False
    STRIP_RECOVERY = args.strip_recovery
    OUT.mkdir(parents=True, exist_ok=True)
    result = {
        'source_backup': str(BACKUP),
        'boot': build_boot(),
    }
    with tempfile.TemporaryDirectory() as td:
        td = Path(td)
        raw = td / 'vendor.lz4'
        raw.write_bytes((BACKUP / 'vendor_boot_b.img').read_bytes()[PAGE:PAGE + struct.unpack_from('<I', (BACKUP / 'vendor_boot_b.img').read_bytes(), 24)[0]])
        cpio = td / 'vendor.cpio'
        subprocess.run([str(LZ4), '-d', '-l', '-f', str(raw), str(cpio)], check=True,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        root = td / 'root'
        root.mkdir()
        with open(cpio, 'rb') as src:
            subprocess.run(['cpio', '-idm', '--quiet', '--no-absolute-filenames'],
                           cwd=root, stdin=src, check=True)
        result['vendor_boot'] = build_vendor_boot(root, STRIP_RECOVERY)
    result['dtbo'] = build_dtbo()
    result['sha256'] = {p.name: sha256(p) for p in sorted(OUT.glob('*.img'))}
    (OUT / 'manifest.json').write_text(json.dumps(result, indent=2) + '\n')
    print(f'output: {OUT}')


if __name__ == '__main__':
    main()
