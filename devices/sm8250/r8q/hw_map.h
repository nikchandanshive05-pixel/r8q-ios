#ifndef R8Q_HW_MAP_H
#define R8Q_HW_MAP_H

/*
 * Samsung Galaxy S20 FE 5G (r8q / SM-G781B) - Qualcomm SM8250 (Kona) Hardware Map
 *
 * Sources (verified from public open-source trees):
 *  - torvalds/linux: arch/arm64/boot/dts/qcom/sm8250.dtsi
 *  - sitsirK/r8q-arch: dts/sm8250-samsung-r8q.dts, dts/sm8250-samsung-common.dtsi
 *  - LineageOS/android_device_samsung_r8q: BoardConfig.mk
 */

/* --- Interrupt Controller (ARM GICv3) --- */
#define R8Q_GICD_BASE           0x17A00000ULL
#define R8Q_GICD_SIZE           0x00010000ULL
#define R8Q_GICR_BASE           0x17A60000ULL
#define R8Q_GICR_SIZE           0x00100000ULL  /* 8 redistributors */
#define R8Q_GIC_MAINT_PPI       9U

/* --- ARMv8 Generic Timer PPIs --- */
#define R8Q_TIMER_SEC_PHYS_PPI  13U
#define R8Q_TIMER_PHYS_PPI      14U
#define R8Q_TIMER_VIRT_PPI      11U
#define R8Q_TIMER_HYP_PPI       10U

/* --- Bootloader SimpleFB / Continuous Splash --- */
#define R8Q_FB_BASE             0x9C000000ULL
#define R8Q_FB_SIZE             0x02300000ULL  /* 35 MiB */
#define R8Q_FB_WIDTH            1080U
#define R8Q_FB_HEIGHT           2400U
#define R8Q_FB_STRIDE           (R8Q_FB_WIDTH * 4U)

/* --- Reserved / Carveout Regions (Must NOT be overwritten) --- */
#define R8Q_UEFI_CLAIM_END      0x89200000ULL  /* Mu-Silicium EFI top */
#define R8Q_SLPI_MEM_BASE       0x88C00000ULL
#define R8Q_SLPI_MEM_SIZE       0x00600000ULL  /* 6 MiB */
#define R8Q_ADSP_MEM_BASE       0x89200000ULL
#define R8Q_ADSP_MEM_SIZE       0x02C00000ULL  /* 44 MiB */
#define R8Q_RAMOOPS_BASE        0x9FA00000ULL
#define R8Q_RAMOOPS_SIZE        0x00100000ULL  /* 1 MiB */

/* --- UFS Storage Host Controller (JEDEC UFS 2.0 / 3.0) --- */
#define R8Q_UFSHC_BASE          0x01D84000ULL
#define R8Q_UFSHC_SIZE          0x00003000ULL
#define R8Q_UFSHC_SPI           265U
#define R8Q_UFSHC_LANES         2U

/* --- TLMM Pin Controller --- */
#define R8Q_TLMM_WEST_BASE      0x0F100000ULL
#define R8Q_TLMM_SOUTH_BASE     0x0F500000ULL
#define R8Q_TLMM_NORTH_BASE     0x0F900000ULL
#define R8Q_TLMM_BANK_SIZE      0x00300000ULL
#define R8Q_TLMM_SPI            208U

/* --- QUPv3 GENI I2C / UART --- */
#define R8Q_I2C0_BASE           0x00980000ULL  /* MAX77705 PMIC/Charger/FG */
#define R8Q_I2C0_SPI            601U
#define R8Q_I2C5_BASE           0x00994000ULL  /* Touchscreen (GPI-DMA only) */
#define R8Q_I2C5_SPI            606U
#define R8Q_UART2_BASE          0x00988000ULL
#define R8Q_UART2_SPI           603U
#define R8Q_UART12_BASE         0x00A90000ULL
#define R8Q_UART12_SPI          357U

/* --- Touchscreen Variants (on QUPv3 SE5 / i2c5) --- */
#define R8Q_TSP_ZINITIX_ADDR    0x20U          /* zinitix,zt7650 (1080x2400) */
#define R8Q_TSP_STM_ADDR        0x49U          /* samsung,fts5cu56a (0..4095) */
#define R8Q_TSP_IRQ_GPIO        15U            /* TLMM GPIO 15, LEVEL_LOW */
#define R8Q_TSP_LDO_GPIO        92U            /* TLMM GPIO 92, 3.0V enable */

/* --- Companion PMIC MAX77705 (on QUPv3 SE0 / i2c0) --- */
#define R8Q_MAX77705_PMIC_ADDR  0x66U
#define R8Q_MAX77705_CHG_ADDR   0x69U
#define R8Q_MAX77705_USBC_ADDR  0x25U
#define R8Q_MAX77705_FG_ADDR    0x36U

/* --- Partition Sizes (SM-G781B) --- */
#define R8Q_PART_BOOT_SIZE      67108864ULL    /* 64 MiB */
#define R8Q_PART_DTBO_SIZE      8388608ULL     /* 8 MiB */
#define R8Q_PART_RECOVERY_SIZE  82694144ULL    /* ~78.86 MiB */
#define R8Q_PART_CACHE_SIZE     629145600ULL   /* 600 MiB */

#endif /* R8Q_HW_MAP_H */
