#!/usr/bin/env python3
"""Safety and lint checks for r8q-ios (SM8250 / SM-G781B/DS)."""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RESERVED = {"CON", "PRN", "AUX", "NUL", "COM1", "COM2", "COM3", "COM4", "LPT1", "LPT2", "LPT3"}
ALLOWED_WRITABLE = {"boot", "userdata"}


def check_windows_filenames():
    bad = []
    for dirpath, _, filenames in os.walk(ROOT):
        if ".git" in dirpath.split(os.sep):
            continue
        for name in filenames:
            stem = name.split(".")[0].upper()
            if stem in RESERVED:
                bad.append(os.path.join(dirpath, name))
    if bad:
        raise SystemExit(f"Windows-reserved filenames found: {bad}")
    print("OK: zero Windows-reserved filenames")


def check_r8q_allowlist():
    dev_json = os.path.join(ROOT, "devices", "sm8250", "r8q", "device.json")
    with open(dev_json, "r", encoding="utf-8") as f:
        data = json.load(f)

    allowlist = set(data.get("writable_partitions_allowlist", []))
    if not allowlist or not allowlist.issubset(ALLOWED_WRITABLE):
        raise SystemExit(f"Unsafe writable_partitions_allowlist: {allowlist}")
    if data.get("installer_validated") is not False:
        raise SystemExit("installer_validated must be false in Phase 0")

    plat_conf = os.path.join(ROOT, "devices", "sm8250", "platform.conf")
    with open(plat_conf, "r", encoding="utf-8") as f:
        conf_text = f.read()
    if 'PLATFORM_WRITABLE_PARTITIONS="boot userdata"' not in conf_text:
        raise SystemExit("platform.conf missing strict PLATFORM_WRITABLE_PARTITIONS allowlist")

    print("OK: r8q allowlist safety and installer_validated=false verified")


if __name__ == "__main__":
    check_windows_filenames()
    check_r8q_allowlist()
