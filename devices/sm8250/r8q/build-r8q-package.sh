#!/usr/bin/env bash
# Assemble the non-proprietary r8q boot bundle (kernel + loader.efi + payload.bin + root.apfs + hw_map).
# Never flashes any device and never includes Apple's system.apfs in redistributable artifacts.
set -euo pipefail

OUT="${1:-out/r8q-package}"
KERNEL="${KERNEL:-out/kernel/mach.development.bcm2837}"
LOADER="${LOADER:-xnuloader/loader.efi}"
ROOT_APFS="${ROOT_APFS:-userland/root.apfs}"

[ -f "$KERNEL" ] || { echo "Missing kernel: $KERNEL" >&2; exit 1; }
[ -f "$LOADER" ] || { echo "Missing loader: $LOADER" >&2; exit 1; }
[ -f "$ROOT_APFS" ] || { echo "Missing root.apfs: $ROOT_APFS" >&2; exit 1; }

mkdir -p "$OUT"
cp "$KERNEL" "$OUT/mach.development.bcm2837"
cp "$LOADER" "$OUT/loader.efi"
cp "$ROOT_APFS" "$OUT/root.apfs"
cp devices/sm8250/r8q/hw_map.h "$OUT/hw_map.h"
cp devices/sm8250/r8q/device.json "$OUT/device.json"

python3 xnuloader/mkpayload.py -o "$OUT/payload.bin" \
  kernel="$OUT/mach.development.bcm2837" \
  ramdisk="$OUT/root.apfs" \
  --cmdline "cpus=8 fb_irq=0 bootui=0 serial=0 apfs_ubc_read=0"

ls -lh "$OUT"
echo "[+] r8q boot bundle ready in $OUT (installer_validated=false: do not flash to daily-driver SM-G781B)"
