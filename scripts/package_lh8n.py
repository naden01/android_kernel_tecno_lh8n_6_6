#!/usr/bin/env python3
"""Stage the 6.6 build into the prebuilt-kernel layout used by LH8n's device tree.

Output: work/lh8n-6.6-package/
  Image.gz                         (gzip -9 of the built Image)
  dtb.img                          (byte-exact stock DTB reconstruction)
  prebuilt/dtbo.img                (byte-exact stock DTBO reconstruction)
  modules/vendor_boot/*.ko         (modules in modules.load.vendor_boot)
  modules/vendor/*.ko              (all other built modules)
  modules/modules.load.vendor_boot / .vendor / .recovery  (pruned)

Stock load lists are filtered to modules we actually built. A small curated
alias map covers the few drivers whose 6.6 filenames differ from stock's.
"""
from pathlib import Path
import gzip
import json
import os
import shutil
import subprocess
import tempfile

from build_flashable_images import available_modules, validate_module_exports

SCRIPT_DIR = Path(__file__).resolve().parent
REPO_ROOT = SCRIPT_DIR.parent
ROOT = Path(os.environ.get('LH8N_ROOT', str(REPO_ROOT if (REPO_ROOT / 'out').exists() else Path('/home/naze/kernel'))))
OUT = Path(os.environ.get('LH8N_OUT', str(ROOT / 'out' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6/out')))
PKG = Path(os.environ.get('LH8N_PKG', str(ROOT / 'lh8n-6.6-package' if (ROOT / 'out').exists() else ROOT / 'work/lh8n-6.6-package')))
DTMOD = Path(os.environ.get('LH8N_DTMOD', str(ROOT / 'firmware/lh8n-device-tree/modules')))
MODDIR = OUT / 'modules'

# Stock name -> built name. Only mappings we are confident about.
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

validate_module_exports(MODDIR, OUT / 'KERNEL_OBJ')
built = set(available_modules(MODDIR))
stock_names = {n for f in DTMOD.glob('modules.load.*') for n in f.read_text().split() if n.endswith('.ko')}

def resolve(name):
    if name in built:
        return name
    if name in ALIASES and ALIASES[name] in built:
        return ALIASES[name]
    return None

# Fresh package
if PKG.exists():
    shutil.rmtree(PKG)
(PKG / 'modules/vendor_boot').mkdir(parents=True)
(PKG / 'modules/vendor').mkdir(parents=True)
(PKG / 'prebuilt').mkdir()

# Kernel image (device tree expects Image.gz)
with open(OUT / 'KERNEL_OBJ/arch/arm64/boot/Image', 'rb') as src, \
     gzip.open(PKG / 'Image.gz', 'wb', compresslevel=9) as dst:
    shutil.copyfileobj(src, dst)
shutil.copy2(OUT / 'dtb/lh8n.dtb', PKG / 'dtb.img')
shutil.copy2(OUT / 'dtb/dtbo.img', PKG / 'prebuilt/dtbo.img')

# The ported panels (loaded from vendor_boot) call tran_call_tp_cmd_handle()
# from tran_touch. The touch stack must therefore be in vendor_boot too, and
# loaded before the panels.
EARLY = [
    'tran_touch.ko', 'focaltech_noflash_common.ko', 'ilitek_common.ko',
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
    # thermal_monitor resolves symbols from these two; they must be in the
    # vendor_boot ramdisk before it or the thermal HAL never starts and
    # system_server blocks waiting for it.
    'connadp.ko',
    'imgsensor_isp6s.ko',
]
# Fingerprint needs the Trustonic TEE module (mcDrvModule, already in the stock
# vendor_boot list at line 113) to be loaded first, so it goes last.
LATE = ['gf_spi_tee.ko']

# Load lists: keep stock order, drop entries with no built module
used = set()
for src in DTMOD.glob('modules.load.*'):
    keep = []
    for name in src.read_text().split():
        if not name.endswith('.ko'):
            continue
        real = resolve(name)
        if real:
            keep.append(name)   # load list keeps stock name; alias file exists
            used.add(real)
    if 'vendor_boot' in src.name or 'recovery' in src.name:
        list_used = set(keep)
        early = [n for n in EARLY if n in built and n not in list_used]
        late = [n for n in LATE if n in built and n not in list_used]
        keep = early + keep + late
        used.update(early + late)
        # A stock alias and an EARLY native name can resolve to the same .ko.
        # Keep the first entry so init does not insmod the same module twice.
        seen, deduped = set(), []
        for name in keep:
            real = resolve(name) or name
            if real in seen:
                continue
            seen.add(real)
            deduped.append(name)
        keep = deduped
    (PKG / 'modules' / src.name).write_text('\n'.join(keep) + '\n')

# Stage modules into the right partition
gap_path = REPO_ROOT / 'analysis/gap_matrix.json'
if not gap_path.exists():
    gap_path = ROOT / 'work/gap_matrix.json'
gap = {e['name']: e['status'] for e in json.load(open(gap_path))}
vb_names = set((PKG / 'modules/modules.load.vendor_boot').read_text().split())
for stock_name, real in ((n, resolve(n)) for n in stock_names):
    if not real:
        continue
    part = 'vendor_boot' if stock_name in vb_names else 'vendor'
    shutil.copy2(MODDIR / real, PKG / 'modules' / part / stock_name)

# Ported modules absent from the stock load lists but needed by vendor_boot
for name in EARLY + LATE:
    if name in built and not (PKG / 'modules/vendor_boot' / name).exists():
        shutil.copy2(MODDIR / name, PKG / 'modules/vendor_boot' / name)

# Any built module not referenced by a stock load list goes to vendor with
# its native name, and is appended to modules.load.vendor.
extra = sorted(built - used)
vendor_list = PKG / 'modules/modules.load.vendor'
with open(vendor_list, 'a') as f:
    for name in extra:
        shutil.copy2(MODDIR / name, PKG / 'modules/vendor' / name)
        f.write(name + '\n')

# Stock had several GKI drivers built-in (e.g. CONFIG_RFKILL=y); in 6.6 they
# are modules. Expand vendor_boot to a transitive dependency closure.
subprocess.run(['python3', str(SCRIPT_DIR / 'fix_vendor_boot.py')], check=True)

# Android's libmodules needs modules.dep / modules.alias / modules.softdep in
# each partition, just like the stock ramdisk and vendor/lib/modules have.
REL = (OUT / 'KERNEL_OBJ/include/config/kernel.release').read_text().strip()
def gen_depmod(part, prefix):
    md = PKG / 'modules' / part
    with tempfile.TemporaryDirectory() as td:
        moddir = Path(td) / 'lib/modules' / REL
        moddir.mkdir(parents=True)
        for ko in md.glob('*.ko'):
            os.symlink(ko, moddir / ko.name)
        for f in ('System.map', 'modules.builtin', 'modules.builtin.modinfo',
                  'modules.order'):
            src = OUT / 'KERNEL_OBJ' / f
            if src.exists():
                shutil.copy2(src, moddir / f)
        subprocess.run(['depmod', '-b', str(td), REL], check=True,
                       capture_output=True)
        dep = moddir / 'modules.dep'
        lines = []
        for line in dep.read_text().splitlines():
            if not line.strip():
                continue
            target, _, deps = line.partition(':')
            def prefix_all(s):
                return ' '.join(prefix + x for x in s.split() if x)
            lines.append((prefix_all(target) + ': ' + prefix_all(deps)).rstrip())
        (md / 'modules.dep').write_text('\n'.join(lines) + '\n')
        for name in ('modules.alias', 'modules.softdep'):
            src = moddir / name
            if src.exists():
                shutil.copy2(src, md / name)

gen_depmod('vendor_boot', '/lib/modules/')
gen_depmod('vendor', '/vendor/lib/modules/')

print(f"packaged {len(built)} modules -> {PKG}")
for f in sorted((PKG / 'modules').glob('modules.load.*')):
    print(f"  {f.name}: {len(f.read_text().split())} entries")
print(f"  Image.gz: {(PKG / 'Image.gz').stat().st_size} bytes")
print(f"  dtb.img: {(PKG / 'dtb.img').stat().st_size} bytes")
print(f"  dtbo.img: {(PKG / 'prebuilt/dtbo.img').stat().st_size} bytes")
