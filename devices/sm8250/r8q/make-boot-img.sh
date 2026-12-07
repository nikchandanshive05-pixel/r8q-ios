#!/usr/bin/env bash
# Prepare the r8q ESP directory layout and verify Mu-r8q.img / boot_ios.img partition limits.
# Safety: never flashes any device; enforces 64 MiB boot partition limit (R8Q_PART_BOOT_SIZE).
set -euo pipefail

PKG_DIR="${1:-out/r8q-package}"
ESP_OUT="${2:-out/r8q-esp}"
MAX_BOOT_BYTES=67108864

python3 ci/check_r8q_safety.py

mkdir -p "$ESP_OUT/EFI/BOOT"
cp "$PKG_DIR/loader.efi" "$ESP_OUT/EFI/BOOT/BOOTAA64.EFI"
cp "$PKG_DIR/payload.bin" "$ESP_OUT/payload.bin"
cp "$PKG_DIR/mach.development.bcm2837" "$ESP_OUT/mach.development.bcm2837"
cp "$PKG_DIR/root.apfs" "$ESP_OUT/root.apfs"

if [ -n "${MU_R8Q_IMG:-}" ] && [ -f "$MU_R8Q_IMG" ]; then
  sz=$(stat -c %s "$MU_R8Q_IMG" 2>/dev/null || stat -f %z "$MU_R8Q_IMG")
  if [ "$sz" -gt "$MAX_BOOT_BYTES" ]; then
    echo "ERROR: Mu-r8q.img ($sz bytes) exceeds 64 MiB boot partition ($MAX_BOOT_BYTES)" >&2
    exit 1
  fi
  cp "$MU_R8Q_IMG" "$ESP_OUT/boot_ios.img"
  echo "[+] Verified boot_ios.img size: $sz / $MAX_BOOT_BYTES bytes"
fi

echo "[+] Prepared r8q ESP layout in $ESP_OUT (place system.apfs at /data/ios/system.apfs on a separate test device only)"
