#!/usr/bin/env bash
# Read-only hardware evidence collector for Samsung Galaxy S20 FE 5G (SM-G781B/DS, r8q).
# Makes ZERO writes to the device. Run over ADB (Android or TWRP) when ready for M1.0.
set -euo pipefail

OUT_DIR="${1:-out/r8q-evidence}"
mkdir -p "$OUT_DIR"

echo "[1/5] Checking ADB device..."
adb wait-for-device
adb shell getprop ro.product.model | tee "$OUT_DIR/model.txt"
adb shell getprop ro.bootloader | tee "$OUT_DIR/bootloader.txt"
adb shell getprop ro.boot.vbmeta.device_state | tee "$OUT_DIR/vbmeta_state.txt" || true

echo "[2/5] Reading /dev/block/by-name partition sizes (read-only)..."
adb shell 'ls -la /dev/block/by-name/' > "$OUT_DIR/by-name.txt" || true
adb shell 'cat /proc/partitions' > "$OUT_DIR/proc_partitions.txt" || true

echo "[3/5] Reading memory map & CPU granule (ID_AA64MMFR0_EL1)..."
adb shell 'cat /proc/iomem' > "$OUT_DIR/iomem.txt" 2>/dev/null || true
adb shell 'cat /proc/cpuinfo' > "$OUT_DIR/cpuinfo.txt" || true

echo "[4/5] Capturing display & touch IC dmesg hints..."
adb shell 'dmesg | grep -iE "panel|dsi|sec_ts|stm_fts|touch|ufs|smmu|tgran"' > "$OUT_DIR/dmesg_hw.txt" 2>/dev/null || true

echo "[5/5] Done. Evidence saved to $OUT_DIR (no device partitions were modified)."
