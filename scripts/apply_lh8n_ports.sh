#!/bin/bash
# Integrate the staged LH8n panel/touch sources into the 6.6 device-module tree.
# Idempotent: safe to re-run. Does not touch the GKI kernel or Gold sources.
set -euo pipefail
R=/home/naze/kernel/work/lh8n-6.6
DM=$R/kernel_device_modules-6.6
S=/home/naze/kernel/work/lh8n-ports

# --- panel helper + panels -------------------------------------------------
cp "$S/panel/tran_drm_panel_i2c.c" "$S/panel/tran_drm_panel_i2c.h" \
   "$DM/drivers/gpu/drm/panel/"
cp "$S/panel/panel-ft8725-fhdp-dsi-vdo-txd.c" \
   "$DM/drivers/gpu/drm/panel/panel-ft8726-fhdp-dsi-vdo-tm-lh8n.c"
cp "$S/panel/dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.c" \
   "$DM/drivers/gpu/drm/panel/panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.c"
cp "$S/panel/dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.h" \
   "$DM/drivers/gpu/drm/panel/include/dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.h"

python3 - "$DM/drivers/gpu/drm/panel" <<'PY'
import sys, pathlib
d = pathlib.Path(sys.argv[1])

def patch(name, subs):
    p = d / name
    t = p.read_text()
    for old, new in subs:
        if old not in t:
            print(f'WARN {name}: pattern not found: {old[:60]}')
        t = t.replace(old, new)
    p.write_text(t)

patch('panel-ft8726-fhdp-dsi-vdo-tm-lh8n.c', [
    ('"ft8725,fhdp,dsi,vdo,txd,inx,120hz,x6837"',
     '"ft8726,fhdp,dsi,vdo,tm,tm,lh8n"'),
    ('"ft8725_fhdp_dsi_vdo_txd_inx_120hz"',
     '"ft8726_fhdp_dsi_vdo_tm_tm_lh8n"'),
    ('#include "dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.h"',
     '#include "include/dsi-panel-mot-txd-ili7807s-672-fhd-dphy-vdo-120hz.h"'),
])
patch('panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.c', [
    ('"txd_ili7807s_vid_672_1080"', '"ili7807s_fhdp_dsi_vdo_txd_boe_lh8n"'),
    ('"txd,ili7807s,672,vdo,120hz"', '"ili7807s,fhdp,dsi,vdo,txd,boe,lh8n"'),
])

k = d / 'Kconfig'
t = k.read_text()
if 'DRM_PANEL_LH8N_FT8726' not in t:
    t += '''
config DRM_PANEL_LH8N_FT8726
	tristate "LH8n FT8726 FHD+ video mode panel (TM)"
	depends on OF && DRM_MIPI_DSI && BACKLIGHT_CLASS_DEVICE
	help
	  Panel used by TECNO LH8n TM hardware.

config DRM_PANEL_LH8N_ILI7807S
	tristate "LH8n ILI7807S FHD+ 120Hz video mode panel (TXD)"
	depends on OF && DRM_MIPI_DSI && BACKLIGHT_CLASS_DEVICE
	help
	  Panel used by TECNO LH8n TXD hardware.
'''
k.write_text(t)

m = d / 'Makefile'
t = m.read_text()
if 'DRM_PANEL_LH8N_FT8726' not in t:
    t += '''
obj-$(CONFIG_DRM_PANEL_LH8N_FT8726) += panel-ft8726-fhdp-dsi-vdo-tm-lh8n.o
obj-$(CONFIG_DRM_PANEL_LH8N_ILI7807S) += panel-ili7807s-fhdp-dsi-vdo-txd-boe-lh8n.o
ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/input/touchscreen/tran_touch
ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/gpu/drm/mediatek/mediatek_v2

obj-m += tran_drm_panel_i2c.o
'''
m.write_text(t)
PY

# --- standalone touch modules ---------------------------------------------
mkdir -p "$DM/drivers/input/touchscreen"
for d in tran_touch focaltech_noflash_common ilitek_common; do
    rm -rf "$DM/drivers/input/touchscreen/$d"
    cp -a "$S/touch/$d" "$DM/drivers/input/touchscreen/$d"
done

# Build the standalone Transsion touch modules inside the device-modules pass
# so modpost sees their exports together with the panels and MTK display
# notifier they depend on.
TSM=$DM/drivers/input/touchscreen/Makefile
if ! grep -q 'obj-m += tran_touch/' "$TSM"; then
    cat >> "$TSM" <<'EOF'

# LH8n Transsion touch stack (notes/PORT_DETAILS.md)
subdir-ccflags-y += -I$(DEVICE_MODULES_PATH)/drivers/input/touchscreen/tran_touch
obj-m += tran_touch/
obj-m += focaltech_noflash_common/
obj-m += ilitek_common/
EOF
fi

# --- charging helpers ------------------------------------------------------
cp "$S/power/tran_common_class.c" "$S/power/tran_common_class.h" \
   "$DM/drivers/power/supply/"
# The 6.12 reference needs API fixes for the 6.6 charger_class; the source in
# work/lh8n-ports is already patched by work/patch_hl7138.py.
cp "$S/power/hl7138.c" "$DM/drivers/power/supply/"

PSM=$DM/drivers/power/supply/Makefile
if ! grep -q 'CONFIG_TRAN_COMMON_CLASS' "$PSM"; then
    cat >> "$PSM" <<'EOF'

# LH8n Transsion charging helper (ported from the 6.12 reference)
obj-$(CONFIG_TRAN_COMMON_CLASS) += tran_common_class.o
EOF
fi
if ! grep -q 'CONFIG_CHARGER_HL7138' "$PSM"; then
    cat >> "$PSM" <<'EOF'

# LH8n Richtek HL7138 charge pump (ported from the 6.12 reference)
obj-$(CONFIG_CHARGER_HL7138) += hl7138.o
EOF
fi

PSK=$DM/drivers/power/supply/Kconfig
if ! grep -q 'config TRAN_COMMON_CLASS' "$PSK"; then
    cat >> "$PSK" <<'EOF'

config TRAN_COMMON_CLASS
	tristate "Transsion common device class"
	default n
	help
	  Class/notifier helper used by Transsion charging modules on LH8n.
EOF
fi
if ! grep -q 'config CHARGER_HL7138' "$PSK"; then
    cat >> "$PSK" <<'EOF'

config CHARGER_HL7138
	tristate "Richtek HL7138 charge pump"
	depends on I2C
	default n
	help
	  Charge-pump driver used by LH8n (richtek,hl7138 in the DT).
EOF
fi

# --- Trustonic TEE 6.6 fixup ------------------------------------------------
# ffa.h only declares ffa_unregister_module() under MC_FFA_FASTCALL, but the
# MTK-adapted exit path calls it unconditionally. ffa_dummy.o provides a stub,
# so guard the call with the same macro as the declaration.
python3 - "$DM" <<'PY'
import sys
from pathlib import Path
p = Path(sys.argv[1]) / 'drivers/tee/gud/610/MobiCoreDriver/main.c'
if not p.exists():
    raise SystemExit(0)
t = p.read_text()
old = '''#ifdef MTK_ADAPTED
\tif (g_ctx.real_drv)
\t\tffa_unregister_module();
#else
'''
new = '''#ifdef MTK_ADAPTED
#ifdef MC_FFA_FASTCALL
\tif (g_ctx.real_drv)
\t\tffa_unregister_module();
#endif
#else
'''
if old in t:
    p.write_text(t.replace(old, new))
    print(f'patched TEE FF-A exit path in {p}')
PY

echo "ports integrated into $DM"
