#!/bin/bash
# Integrate the staged LH8n panel/touch sources into the 6.6 device-module tree.
# Idempotent: safe to re-run. Does not touch the GKI kernel or Gold sources.
set -euo pipefail
# Stable glob/sort order so regenerated Makefiles are byte-identical.
export LC_ALL=C
REPO_ROOT=$(cd "$(dirname "$0")/.." && pwd)
if [ -d "$REPO_ROOT/device-modules" ] && [ -d "$REPO_ROOT/ports" ]; then
  R=${R:-$REPO_ROOT}
  DM=${DM:-$R/device-modules}
  S=${S:-$R/ports}
else
  # Original-workspace layout: override R/DM/S instead of baking in a user path.
  R=${R:-$REPO_ROOT}
  DM=${DM:-$R/device-modules}
  S=${S:-$R/ports}
fi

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
    ('"ft8725_fhdp_dsi_vdo_txd_inx_120hz_x6837"',
     '"ft8726_fhdp_dsi_vdo_tm_tm_lh8n"'),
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
for d in tran_touch focaltech_noflash_common ilitek_common opsMediator; do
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
grep -q 'obj-m += opsMediator/' "$TSM" || echo 'obj-m += opsMediator/' >> "$TSM"

# --- peripherals -----------------------------------------------------------
mkdir -p "$DM/drivers/misc/lh8n"
rm -rf "$DM/drivers/misc/lh8n/aw862xx_haptic.c" "$DM/drivers/misc/lh8n/aw862xx_haptic"
cp -a "$S/peripherals/aw862xx_haptic" "$DM/drivers/misc/lh8n/aw862xx_haptic"
cat > "$DM/drivers/misc/lh8n/aw862xx_haptic/Makefile" <<'EOF'
obj-m += aw862xx_haptic.o
aw862xx_haptic-objs := haptic_nv.o aw862xx.o aw8624.o aw8623x.o
EOF
cp "$S/peripherals/tran_fp.c" "$DM/drivers/misc/lh8n/"
cp "$S/peripherals/leds-aw22xxx.c" "$DM/drivers/leds/"
cp "$S/peripherals/flashlights-aw36515.c" "$DM/drivers/misc/mediatek/flashlight/"
rm -rf "$DM/sound/soc/codecs/snd-soc-fs1599.c" "$DM/sound/soc/codecs/fs1599"
cp -a "$S/peripherals/fs1599" "$DM/sound/soc/codecs/fs1599"
cat > "$DM/sound/soc/codecs/fs1599/Makefile" <<'EOF'
obj-m += snd-soc-fs1599.o
snd-soc-fs1599-objs := fsm_i2c.o fsm_misc.o fsm_codec.o fsm_firmware.o fsm_core.o fs1599.o
EOF

grep -q 'leds-aw22xxx.o' "$DM/drivers/leds/Makefile" || echo 'obj-m += leds-aw22xxx.o' >> "$DM/drivers/leds/Makefile"
grep -q 'flashlights-aw36515.o' "$DM/drivers/misc/mediatek/flashlight/Makefile" || echo 'obj-m += flashlights-aw36515.o' >> "$DM/drivers/misc/mediatek/flashlight/Makefile"
sed -i '/snd-soc-fs1599\.o/d' "$DM/sound/soc/codecs/Makefile"
grep -q 'obj-m += fs1599/' "$DM/sound/soc/codecs/Makefile" || echo 'obj-m += fs1599/' >> "$DM/sound/soc/codecs/Makefile"

# --- mtk & transsion misc modules ------------------------------------------
# device-modules/Kbuild lists drivers/misc/* subdirectories explicitly rather
# than drivers/misc/ itself, so stage these 21 modules in drivers/misc/lh8n/.
cp "$S"/mtk/*.c "$DM/drivers/misc/lh8n/"
cp "$S"/transsion/*.c "$S"/transsion/*.h "$DM/drivers/misc/lh8n/"
{
    echo "# SPDX-License-Identifier: GPL-2.0"
    # Sort by object name so the Makefile is stable across hosts/locales.
    printf '%s\n' "$S/peripherals/tran_fp.c" \
        "$S"/mtk/*.c "$S"/transsion/*.c |
        while IFS= read -r f; do basename "${f%.c}.o"; done | sort |
        while IFS= read -r o; do echo "obj-m += $o"; done
    echo "obj-m += aw862xx_haptic/"
} > "$DM/drivers/misc/lh8n/Makefile"
grep -q 'drivers/misc/lh8n/' "$DM/Kbuild" || echo 'obj-y += drivers/misc/lh8n/' >> "$DM/Kbuild"
if [ -f "$DM/Makefile.ext" ] && ! grep -q 'drivers/misc/lh8n/' "$DM/Makefile.ext"; then
    sed -i 's|^endif$|obj-y += ../$(DEVICE_MODULES_REL_DIR)/drivers/misc/lh8n/\n\nendif|' "$DM/Makefile.ext"
fi

# --- charging helpers ------------------------------------------------------
cp "$S/power/tran_common_class.c" "$S/power/tran_common_class.h" \
   "$DM/drivers/power/supply/"
# The 6.12 reference needs API fixes for the 6.6 charger_class; the source in
# work/lh8n-ports is already patched by work/patch_hl7138.py.
cp "$S/power/hl7138.c" "$DM/drivers/power/supply/"
cp "$S/power/prop_ta_class.c" "$S/power/prop_ta_class.h" \
   "$S/power/rfc_ta.c" "$S/power/pca_rfc_ta.c" \
   "$S/power/mtk_tran_hvdcp20.c" "$S/power/mtk_tran_tc30.c" \
   "$S/power/tran_auto_test.c" "$S/power/tran_chg.c" \
   "$S/power/tran_water_detect.c" "$S/power/tran_battery_aging.c" \
   "$S/power/tran_otg.c" "$S/power/usb_switch.c" \
   "$DM/drivers/power/supply/"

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
for mod in prop_ta_class rfc_ta pca_rfc_ta mtk_tran_hvdcp20 mtk_tran_tc30 \
           tran_auto_test tran_chg tran_water_detect tran_battery_aging \
           tran_otg usb_switch; do
    grep -q "${mod}.o" "$PSM" || echo "obj-m += ${mod}.o" >> "$PSM"
done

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
