#!/usr/bin/env python3
"""Build ready-to-flash boot.img, vendor_boot.img, dtbo.img, and vendor_modules.

Uses prebuilt/ramdisk/ (generic boot ramdisk, stripped vendor_boot ramdisk
cpio, base modules.load, and v4 header metadata) plus the 6.6 Image.gz,
lh8n.dtb, dtbo.img, and built .ko modules, resolving transitive 6.6 module
dependencies via depmod and assembling the v4 images with AOSP mkbootimg.py.
"""
from pathlib import Path
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import tempfile

from check_module_exports import check_modules

REPO_ROOT = Path(__file__).resolve().parent.parent
RAMDISK_DIR = REPO_ROOT / 'prebuilt/ramdisk'

# Keep one provider per export across both boot stages, before depmod chooses
# dependencies. These alternatives are built by the multi-SoC donor config.
EXCLUDED_MODULES = {
    'device-apc-common-legacy.ko', 'device-apc-mt6765.ko',  # MT6833 uses common + mt6833.
    'mcDrvModule-ffa.ko',  # LH8n uses the non-FF-A Trustonic transport.
    'mt6379-battery.ko',  # LH8n has the MT6359P gauge.
    'ufs-mediatek-mod-ise.ko',
    'legacy_gt9896s.ko',
    'mtk-mmdebug-vcp.ko',  # MT6833 uses the VCP stub.
    'mtk_ccu_mssv.ko',
    'mdp_drv_dummy.ko', 'mdp_drv_mt6761.ko', 'mdp_drv_mt6765.ko',
    'mdp_drv_mt6768.ko', 'mdp_drv_mt6781.ko', 'mdp_drv_mt6853.ko',
    'mdp_drv_mt6877.ko', 'mdp_drv_mt6893.ko', 'mdp_drv_mt6991.ko',
}


def available_modules(directory: Path) -> dict[str, Path]:
    return {p.name: p for p in directory.glob('*.ko') if p.name not in EXCLUDED_MODULES}


def validate_module_exports(directory: Path, kobj: Path):
    with tempfile.TemporaryDirectory() as td:
        selected = Path(td)
        for name, module in available_modules(directory).items():
            os.symlink(module.resolve(), selected / name)
        result = check_modules(selected, 'llvm-nm', kobj / 'Module.symvers')
    if result['duplicates']:
        raise RuntimeError('Packaged modules have duplicate exports: ' + json.dumps(result['duplicates']))
    print(f'Packaged module exports: {result["modules"]} modules, 0 duplicate symbols')


ALIASES = {
    'mtk-lpm.ko': 'mtk-lpm-legacy.ko',
    'mtk-lpm-dbg-common-v1.ko': 'mtk-lpm-dbg-common-v1-legacy.ko',
    'mtk-lpm-plat-v1.ko': 'mtk-lpm-plat-v1-legacy.ko',
    'mtk-lpm-dbg-mt6833.ko': 'mtk-lpm-dbg-mt6833-legacy.ko',
    'ft8726_fhdp_dsi_vdo_tm_tm_lh8n.ko': 'panel-ft8726-fhdp-dsi-vdo-tm-lh8n.ko',
    'ili7807s_fhdp_dsi_vdo_txd_boe_lh8n.ko': 'panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.ko',
    'wlan_drv_gen4m.ko': 'wlan_drv_gen4m_6833.ko',
    'fmradio_drv_mt6631.ko': 'fmradio_drv_mt6631_6635.ko',
}

# Touch stack must load before panels (panels call tran_call_tp_cmd_handle).
EARLY = [
    'tran_touch.ko',
    'focaltech_noflash_common.ko',
    'ilitek_common.ko',
]

# Appended after the stock list.  thermal_monitor itself is not in the stock
# vendor_boot list, so without it the vendor thermal HAL aborts and
# system_server blocks in HardwarePropertiesManagerService until the watchdog
# kills it.  depmod pulls its providers (connadp, imgsensor_isp6s, ...) in
# ahead of it, after the clock/GPU providers it needs.
EXTRA = ['CPU_DVFS.ko', 'cpufreq_sugov_ext.ko', 'thermal_monitor.ko']

# Ported LH8n 6.6 modules required in vendor_boot even if absent from the base load list.
PRESERVE = [
    'tran_drm_panel_i2c.ko',
    # GPU group: must load before SurfaceFlinger starts.
    'mtk_gpu_hal.ko',
    'mtk_gpufreq_wrapper_legacy.ko',
    'mtk_gpu_qos.ko',
    'ged.ko',
    'mali_kbase_mt6833.ko',
    'mali_mgm_mt6833.ko',
    'mali_prot_alloc_mt6833.ko',
    'met_gpu_adv_api.ko',
    'met_gpu_api.ko',
    'met_gpueb_api.ko',
    'fhctl.ko',
    'mtk_gpufreq_mt6833.ko',
    'opsMediator.ko',
    'gf_spi_tee.ko',
    'mcDrvModule.ko',
    'mtk_battery_manager.ko',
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


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open('rb') as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


def make_newc_entry(name: str, data: bytes, mode: int = 0o100644, ino: int = 1) -> bytes:
    """Serialize one SVR4 newc cpio entry."""
    name_bytes = name.encode('utf-8') + b'\0'
    hdr = (
        f'070701'
        f'{ino:08x}'
        f'{mode:08x}'
        f'{0:08x}'
        f'{0:08x}'
        f'{1:08x}'
        f'{0:08x}'
        f'{len(data):08x}'
        f'{0:08x}'
        f'{0:08x}'
        f'{0:08x}'
        f'{0:08x}'
        f'{len(name_bytes):08x}'
        f'{0:08x}'
    ).encode('ascii')
    rec = bytearray(hdr + name_bytes)
    rec += b'\0' * ((-len(rec)) & 3)
    rec += data
    rec += b'\0' * ((-len(rec)) & 3)
    return bytes(rec)


def strip_cpio_trailer(cpio_bytes: bytes) -> bytes:
    """Return cpio_bytes up to (excluding) the TRAILER!!! record."""
    pos = 0
    while pos < len(cpio_bytes):
        if cpio_bytes[pos:pos + 6] != b'070701':
            raise ValueError(f'Invalid cpio newc magic at offset {pos}')
        namesize = int(cpio_bytes[pos + 94:pos + 102], 16)
        filesize = int(cpio_bytes[pos + 54:pos + 62], 16)
        name_end = pos + 110 + namesize
        name = cpio_bytes[pos + 110:name_end - 1].decode('utf-8', errors='replace')
        data_start = (name_end + 3) & ~3
        rec_end = (data_start + filesize + 3) & ~3
        if name == 'TRAILER!!!':
            return cpio_bytes[:pos]
        pos = rec_end
    raise ValueError('TRAILER!!! not found in base cpio')


def run_depmod(moddir: Path, kobj: Path, prefix: str = '/lib/modules/') -> tuple[str, dict[str, list[str]]]:
    """Run depmod on moddir, rewrite modules.dep paths, and return (release, dep_map)."""
    release = (kobj / 'include/config/kernel.release').read_text().strip()
    dep_map: dict[str, list[str]] = {}
    with tempfile.TemporaryDirectory() as td:
        td_path = Path(td)
        mdir = td_path / 'lib/modules' / release
        mdir.mkdir(parents=True)
        for ko in moddir.glob('*.ko'):
            os.symlink(ko.resolve(), mdir / ko.name)
        for name in ('System.map', 'modules.builtin', 'modules.builtin.modinfo', 'modules.order'):
            src = kobj / name
            if src.exists():
                shutil.copy2(src, mdir / name)
        res = subprocess.run(['depmod', '-b', str(td_path), release], capture_output=True, text=True)
        if res.returncode != 0:
            raise RuntimeError(f'depmod failed ({res.returncode}): {res.stderr}')
        if res.stderr.strip():
            print(f'depmod warnings:\n{res.stderr.strip()}')

        def prefix_all(s: str) -> str:
            return ' '.join(prefix + x for x in s.split() if x)

        lines = []
        for line in (mdir / 'modules.dep').read_text().splitlines():
            if not line.strip():
                continue
            target, _, deps = line.partition(':')
            t_name = Path(target.strip()).name
            d_names = [Path(x).name for x in deps.split() if x]
            dep_map[t_name] = d_names
            lines.append((prefix_all(target) + ': ' + prefix_all(deps)).rstrip())
        (moddir / 'modules.dep').write_text('\n'.join(lines) + '\n')
        for name in ('modules.alias', 'modules.softdep'):
            shutil.copy2(mdir / name, moddir / name)
    return release, dep_map


def build_vendor_ramdisk(
    base_cpio_zst: Path,
    base_load: list[str],
    modules_dir: Path,
    kobj: Path,
    out_lz4: Path,
    lz4_bin: str,
) -> tuple[dict, set[str]]:
    validate_module_exports(modules_dir, kobj)
    built = available_modules(modules_dir)

    # Compute full 6.6 dependency graph across all built modules first.
    with tempfile.TemporaryDirectory() as full_td:
        full_moddir = Path(full_td)
        for name, src in built.items():
            os.symlink(src.resolve(), full_moddir / name)
        _, full_deps = run_depmod(full_moddir, kobj)

    def resolve(name: str):
        if name in built:
            return name
        if name in ALIASES and ALIASES[name] in built:
            return ALIASES[name]
        return None

    staged = {}
    used_built = set()
    load = []
    missing = []
    visiting = set()

    def add_real(real: str, load_name: str | None = None):
        if real in used_built or real in visiting:
            return
        visiting.add(real)
        for dep in full_deps.get(real, ()):
            if dep in built and dep not in used_built:
                add_real(dep, dep)
        visiting.remove(real)
        staged_name = load_name or real
        staged[staged_name] = built[real]
        used_built.add(real)
        load.append(staged_name)

    def add(name: str):
        real = resolve(name)
        if not real:
            if name.endswith('.ko'):
                missing.append(name)
            return
        add_real(real, name)

    for name in EARLY:
        add(name)
    for name in base_load:
        add(name)
    for name in EXTRA:
        add(name)
    for name in PRESERVE:
        add(name)

    with tempfile.TemporaryDirectory() as td:
        td_path = Path(td)
        moddir = td_path / 'modules'
        moddir.mkdir()
        for name, srcmod in staged.items():
            shutil.copy2(srcmod, moddir / name)
        (moddir / 'modules.load').write_text('\n'.join(load) + '\n')
        (moddir / 'modules.load.recovery').write_text('\n'.join(load) + '\n')
        release, _ = run_depmod(moddir, kobj, prefix='/lib/modules/')

        base_cpio_path = td_path / 'base.cpio'
        subprocess.run(['zstd', '-d', '-f', str(base_cpio_zst), '-o', str(base_cpio_path)],
                       check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        prefix = strip_cpio_trailer(base_cpio_path.read_bytes())

        extra = bytearray()
        ino = 900000
        for p in sorted(moddir.iterdir()):
            extra += make_newc_entry(f'lib/modules/{p.name}', p.read_bytes(), mode=0o100644, ino=ino)
            ino += 1
        extra += make_newc_entry('TRAILER!!!', b'', mode=0, ino=0)

        full_cpio = prefix + bytes(extra)
        rem = len(full_cpio) % 512
        if rem:
            full_cpio += b'\0' * (512 - rem)

        cpio_path = td_path / 'vendor_ramdisk.cpio'
        cpio_path.write_bytes(full_cpio)
        subprocess.run([lz4_bin, '-l', '-12', '-f', '-z', str(cpio_path), str(out_lz4)],
                       check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    return {
        'ramdisk_bytes': out_lz4.stat().st_size,
        'modules': len(staged),
        'missing': missing,
        'release': release,
    }, used_built


def stage_vendor_modules(
    modules_dir: Path,
    kobj: Path,
    used_vb: set[str],
    out_dir: Path,
    stage2_load: list[str] | None = None,
) -> int:
    """Stage remaining 6.6 modules for /vendor/lib/modules (2nd-stage userspace)."""
    vmod_dir = out_dir / 'vendor_modules'
    if vmod_dir.exists():
        shutil.rmtree(vmod_dir)
    vmod_dir.mkdir(parents=True)

    raw_ko = sorted(available_modules(modules_dir).keys() - used_vb)
    for name in raw_ko:
        shutil.copy2(modules_dir / name, vmod_dir / name)
    _, dep_map = run_depmod(vmod_dir, kobj, prefix='/vendor/lib/modules/')

    load = []
    visiting = set()
    staged_set = set(raw_ko)
    added = set()

    def visit(n: str):
        real = n if n in staged_set else ALIASES.get(n)
        if not real or real in added or real in visiting or real not in staged_set:
            return
        visiting.add(real)
        for dep in dep_map.get(real, ()):
            visit(dep)
        visiting.remove(real)
        added.add(real)
        load.append(real)

    seed = stage2_load if stage2_load else raw_ko
    for name in seed:
        visit(name)
    (vmod_dir / 'modules.load').write_text('\n'.join(load) + '\n')

    # Create alias symlinks expected by vendor/build.prop and init.*.rc.
    for alias, target in ALIASES.items():
        if target in staged_set and not (vmod_dir / alias).exists():
            os.symlink(target, vmod_dir / alias)
    return len(load)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--image-gz', default=str(REPO_ROOT / 'out/dist/Image.gz'))
    ap.add_argument('--dtb', default=str(REPO_ROOT / 'out/dtb/lh8n.dtb'))
    ap.add_argument('--dtbo', default=str(REPO_ROOT / 'out/dtb/dtbo.img'))
    ap.add_argument('--modules-dir', default=str(REPO_ROOT / 'out/modules'))
    ap.add_argument('--kobj', default=str(REPO_ROOT / 'out/KERNEL_OBJ'))
    ap.add_argument('--ramdisk-dir', default=str(RAMDISK_DIR))
    ap.add_argument('--mkbootimg', default=os.environ.get('MKBOOTIMG', 'mkbootimg.py'))
    ap.add_argument('--lz4', default=shutil.which('lz4') or 'lz4')
    ap.add_argument('--out', default=str(REPO_ROOT / 'out/flashable'))
    args = ap.parse_args()

    out_dir = Path(args.out)
    out_dir.mkdir(parents=True, exist_ok=True)
    ramdisk_dir = Path(args.ramdisk_dir)
    meta = json.loads((ramdisk_dir / 'boot-meta.json').read_text())

    boot_img = out_dir / 'boot.img'
    vboot_img = out_dir / 'vendor_boot.img'
    dtbo_img = out_dir / 'dtbo.img'

    # 1. Build boot.img (v4)
    bmeta = meta['boot']
    boot_cmd = [
        'python3', args.mkbootimg,
        '--header_version', str(bmeta['header_version']),
        '--pagesize', str(bmeta['pagesize']),
        '--os_version', bmeta['os_version'],
        '--os_patch_level', bmeta['os_patch_level'],
        '--kernel', args.image_gz,
        '--ramdisk', str(ramdisk_dir / 'boot-ramdisk.lz4'),
        '--output', str(boot_img),
    ]
    if bmeta.get('cmdline'):
        boot_cmd += ['--cmdline', bmeta['cmdline']]
    subprocess.run(boot_cmd, check=True)
    assert boot_img.stat().st_size <= bmeta['partition_size'], (
        f'boot.img ({boot_img.stat().st_size}) exceeds partition ({bmeta["partition_size"]})'
    )

    # 2. Build vendor_boot.img (v4)
    vmeta = meta['vendor_boot']
    base_load = (ramdisk_dir / 'vendor-modules.load').read_text().split()
    with tempfile.TemporaryDirectory() as td:
        vramdisk_lz4 = Path(td) / 'vendor_ramdisk.lz4'
        vb_info, used_vb = build_vendor_ramdisk(
            ramdisk_dir / 'vendor-ramdisk-base.cpio.zst',
            base_load,
            Path(args.modules_dir),
            Path(args.kobj),
            vramdisk_lz4,
            args.lz4,
        )
        assert vb_info['ramdisk_bytes'] <= vmeta['partition_size'], (
            f'vendor_ramdisk ({vb_info["ramdisk_bytes"]}) exceeds LK window ({vmeta["partition_size"]})'
        )
        vboot_cmd = [
            'python3', args.mkbootimg,
            '--header_version', str(vmeta['header_version']),
            '--pagesize', str(vmeta['pagesize']),
            '--base', vmeta['base'],
            '--kernel_offset', vmeta['kernel_offset'],
            '--ramdisk_offset', vmeta['ramdisk_offset'],
            '--tags_offset', vmeta['tags_offset'],
            '--dtb_offset', vmeta['dtb_offset'],
            '--dtb', args.dtb,
            '--vendor_cmdline', vmeta['cmdline'],
            '--vendor_ramdisk', str(vramdisk_lz4),
            '--vendor_boot', str(vboot_img),
        ]
        if vmeta.get('board'):
            vboot_cmd += ['--board', vmeta['board']]
        subprocess.run(vboot_cmd, check=True)
    assert vboot_img.stat().st_size <= vmeta['partition_size'], (
        f'vendor_boot.img ({vboot_img.stat().st_size}) exceeds partition ({vmeta["partition_size"]})'
    )

    # 3. Stage dtbo.img & 2nd-stage /vendor/lib/modules
    shutil.copy2(args.dtbo, dtbo_img)
    stage2_path = ramdisk_dir / 'vendor-stage2-modules.load'
    stage2_load = stage2_path.read_text().split() if stage2_path.exists() else None
    vmod_count = stage_vendor_modules(Path(args.modules_dir), Path(args.kobj), used_vb, out_dir, stage2_load)

    manifest = {
        'boot': {'size': boot_img.stat().st_size, 'sha256': sha256_file(boot_img)},
        'vendor_boot': {
            'size': vboot_img.stat().st_size,
            'sha256': sha256_file(vboot_img),
            **vb_info,
        },
        'dtbo': {'size': dtbo_img.stat().st_size, 'sha256': sha256_file(dtbo_img)},
        'vendor_modules_count': vmod_count,
    }
    (out_dir / 'manifest.json').write_text(json.dumps(manifest, indent=2) + '\n')

    print(f'boot.img        {manifest["boot"]["size"]} B')
    print(f'vendor_boot.img {manifest["vendor_boot"]["size"]} B ({vb_info["modules"]} modules, ramdisk {vb_info["ramdisk_bytes"]} B)')
    print(f'dtbo.img        {manifest["dtbo"]["size"]} B')
    print(f'vendor_modules/ {vmod_count} modules')
    if vb_info['missing']:
        print(f'missing load entries ({len(vb_info["missing"])}): {", ".join(vb_info["missing"])}')


if __name__ == '__main__':
    main()
