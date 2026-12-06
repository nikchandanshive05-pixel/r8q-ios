# Galaxy S20 FE 5G (`r8q` / `SM-G781B`) — Phase 1 Hardware Map

Extracted from public open-source `SM8250` / `r8q` repositories (zero risk to user device):
- `torvalds/linux`: `arch/arm64/boot/dts/qcom/sm8250.dtsi`
- `sitsirK/r8q-arch`: `dts/sm8250-samsung-r8q.dts`, `dts/sm8250-samsung-common.dtsi`, `scripts/build-uefi.sh`
- `LineageOS/android_device_samsung_r8q`: `BoardConfig.mk`

## Key Takeaways for `r8q-ios`
1. **UEFI Chainloader Ready (`Mu-Silicium`):** `Mu-Silicium` (`Platforms/Samsung/r8qPkg`) boots from the Android `boot` partition (`64 MiB`), initializes UEFI + GOP SimpleFB (`1080x2400` at `0x9C000000`), and can launch `xnuloader/loader.efi` directly.
2. **GICv3 & Timer:** `GICD = 0x17A00000`, `GICR = 0x17A60000` (compatible with XNU's `GICv3` path already verified in QEMU).
3. **Display:** Bootloader continuous splash SimpleFB at `0x9C000000` (`35 MiB`, `1080x2400`, `stride = 4320`).
4. **Storage:** Qualcomm `UFSHC` at `0x01D84000` (`SPI 265`). Safer initial boot target: read `system.apfs` from RAM or `/data/ios/system.apfs` on `userdata` (`boot` + `userdata` allowlist only).
5. **Touchscreen:** `QUPv3 SE5` (`i2c5 @ 0x00994000`, GPI-DMA) with either `zinitix,zt7650` (`0x20`) or `samsung,fts5cu56a` (`0x49`), `TLMM GPIO 15` IRQ, `TLMM GPIO 92` 3.0V LDO.

See [`hw_map.h`](./hw_map.h) for the C constants.
