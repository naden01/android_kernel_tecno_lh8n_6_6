#!/system/bin/sh
# Runs on the connected device (as root) to collect hardware facts that are
# valid regardless of which ROM is installed.
OUT=/data/local/tmp/lh8n-check.txt
: > "$OUT"

echo "===== identity =====" >> "$OUT"
id >> "$OUT" 2>&1
getprop ro.product.model >> "$OUT" 2>&1
getprop ro.product.board >> "$OUT" 2>&1
getprop ro.build.display.id >> "$OUT" 2>&1
getprop ro.build.version.release >> "$OUT" 2>&1
getprop ro.build.fingerprint >> "$OUT" 2>&1
cat /proc/version >> "$OUT" 2>&1
uname -a >> "$OUT" 2>&1
cat /proc/cmdline >> "$OUT" 2>&1

echo "===== relevant props =====" >> "$OUT"
getprop | grep -iE 'lcm|panel|touch|fingerprint|display|charg|vivib|vibr|goodix|fpc|awinic|boot\.' >> "$OUT" 2>&1

echo "===== device tree =====" >> "$OUT"
tr '\0' '\n' < /proc/device-tree/compatible >> "$OUT" 2>&1
ls /proc/device-tree/ >> "$OUT" 2>&1
for n in /proc/device-tree/*compatible; do
  echo "--- $n" >> "$OUT"
  tr '\0' ' ' < "$n" >> "$OUT" 2>&1
  echo >> "$OUT"
done

echo "===== power supply =====" >> "$OUT"
for f in /sys/class/power_supply/*/uevent; do
  echo "--- $f" >> "$OUT"
  cat "$f" >> "$OUT" 2>&1
done

echo "===== input devices =====" >> "$OUT"
cat /proc/bus/input/devices >> "$OUT" 2>&1

echo "===== drm / backlight =====" >> "$OUT"
for f in /sys/class/drm/*/status; do echo "--- $f" >> "$OUT"; cat "$f" >> "$OUT" 2>&1; done
for f in /sys/class/backlight/*/brightness; do echo "--- $f" >> "$OUT"; cat "$f" >> "$OUT" 2>&1; done

echo "===== leds / vibrator =====" >> "$OUT"
ls -l /sys/class/leds/ >> "$OUT" 2>&1
ls -l /sys/class/vibrator/ >> "$OUT" 2>&1
ls -l /sys/class/timed_output/ >> "$OUT" 2>&1

echo "===== modules =====" >> "$OUT"
cat /proc/modules >> "$OUT" 2>&1
for f in /lib/modules/modules.load* /vendor/lib/modules/modules.load*; do
  echo "--- $f" >> "$OUT"
  cat "$f" >> "$OUT" 2>&1
done

echo "===== partitions =====" >> "$OUT"
df -h /boot /vendor /system /data >> "$OUT" 2>&1
ls -l /dev/block/by-name/ 2>/dev/null | grep -iE 'boot|vendor|dtbo|persist|metadata' >> "$OUT" 2>&1
mount >> "$OUT" 2>&1

echo "===== kernel log (filtered) =====" >> "$OUT"
dmesg 2>/dev/null | grep -iE 'lcm|panel|dsi|ft8726|ili7807|touch|tpd|tran_|charg|aw862|aw365|aw22|fs1599|fingerprint|modprobe|module|vermagic|disagrees|probe|failed' | tail -400 >> "$OUT" 2>&1

echo "DONE" >> "$OUT"
