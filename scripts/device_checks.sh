#!/bin/bash
# Host-side collector for everything that cannot be determined from the local
# firmware dump. Usage:
#   bash work/device_checks.sh stock    # before flashing (stock ROM)
#   bash work/device_checks.sh boot1    # first boot with the 6.6 build
#   bash work/device_checks.sh post     # after touch/charging interaction
#
# Needs adb. Some commands need root; on a user/release-keys build use Magisk,
# TWRP terminal, or `adb bugreport` as a fallback for the kernel log.
set -u
PHASE=${1:-stock}
OUT=/home/naze/kernel/work/device-checks/$PHASE
mkdir -p "$OUT"
run() {
    local name=$1; shift
    echo "== $name =="
    adb shell "$*" > "$OUT/$name.txt" 2>&1 || echo "(command failed: $*)" >> "$OUT/$name.txt"
}
adb wait-for-device
echo "collecting '$PHASE' into $OUT"

run getprop             getprop
run cmdline             'cat /proc/cmdline'
run version             'cat /proc/version'
run partitions          'df -h /boot /vendor /vendor_boot /system 2>/dev/null; ls -l /dev/block/by-name/ 2>/dev/null | grep -E "boot|vendor|dtbo|persist"'
run modules_loaded      'cat /proc/modules 2>/dev/null; lsmod 2>/dev/null'
run devicetree          'ls /proc/device-tree/ 2>/dev/null; cat /proc/device-tree/compatible 2>/dev/null | tr "\0" "\n"'
run kmsg                'dmesg 2>/dev/null || cat /proc/kmsg 2>/dev/null'
run kmsg_filtered       'dmesg 2>/dev/null | grep -iE "modprobe|module|vermagic|disagrees|symbol|probe|failed|error|lcm|panel|dsi|ft8726|ili7807|touch|tpd|tran_|charg|aw862|aw365|aw22|fs1599|fingerprint"'
run power_supply        'for f in /sys/class/power_supply/*/uevent; do echo "--- $f"; cat "$f"; done'
run input               'cat /proc/bus/input/devices 2>/dev/null; getevent -il 2>/dev/null'
run drm                 'for f in /sys/class/drm/*/status; do echo "--- $f"; cat "$f"; done; for f in /sys/class/backlight/*/brightness; do echo "--- $f"; cat "$f"; done'
run leds_vibrator       'ls -l /sys/class/leds/ /sys/class/vibrator/ 2>/dev/null'
run battery             'dumpsys battery 2>/dev/null'
run module_load_files   'for f in /lib/modules/modules.load* /vendor/lib/modules/modules.load*; do echo "--- $f"; cat "$f" 2>/dev/null; done'
run init_modprobe       'logcat -b system -d -v threadtime 2>/dev/null | grep -iE "modprobe|module|init:.*load" | tail -200'

# Fastboot-level facts (run separately if the device is in bootloader)
echo "== fastboot ==" > "$OUT/fastboot.txt"
fastboot getvar all 2>&1 | grep -iE 'unlocked|slot|partition-size|verified|product|variant|secure' >> "$OUT/fastboot.txt" || true

echo "done. See $OUT"
