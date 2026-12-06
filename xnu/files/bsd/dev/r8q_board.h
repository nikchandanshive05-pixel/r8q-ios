#ifndef BSD_DEV_R8Q_BOARD_H
#define BSD_DEV_R8Q_BOARD_H

/*
 * Samsung Galaxy S20 FE 5G (r8q / SM-G781B) - SM8250 Board & Touch/Display Constants
 * Used by XNU SM8250/r8q bring-up drivers (display SimpleFB, UFSHC, QUPv3 I2C5 touch, MAX77705).
 */

#define R8Q_SOC_NAME            "SM8250"
#define R8Q_DEVICE_NAME         "r8q"

/* GICv3 */
#define R8Q_GICD_PHYS           0x17A00000ULL
#define R8Q_GICR_PHYS           0x17A60000ULL

/* Bootloader SimpleFB (1080x2400, scaled from 1125x2436 by MiniIOMobileFramebuffer) */
#define R8Q_SIMPLEFB_PHYS       0x9C000000ULL
#define R8Q_SIMPLEFB_SIZE       0x02300000ULL
#define R8Q_PANEL_WIDTH         1080U
#define R8Q_PANEL_HEIGHT        2400U
#define R8Q_PANEL_STRIDE        (1080U * 4U)

/* Qualcomm UFS Host Controller (matches redwood_ufshc.c UFSHC_PHYS_QCOM) */
#define R8Q_UFSHC_PHYS          0x01D84000ULL
#define R8Q_UFSHC_IRQ_SPI       265U

/* TLMM Pinctrl */
#define R8Q_TLMM_WEST_PHYS      0x0F100000ULL
#define R8Q_TLMM_SOUTH_PHYS     0x0F500000ULL
#define R8Q_TLMM_NORTH_PHYS     0x0F900000ULL

/* QUPv3 GENI I2C5 (Touchscreen) */
#define R8Q_QUP_I2C5_PHYS       0x00994000ULL
#define R8Q_QUP_I2C5_SPI        606U
#define R8Q_TSP_ADDR_ZINITIX    0x20U   /* zinitix,zt7650 (1080x2400) */
#define R8Q_TSP_ADDR_STM        0x49U   /* samsung,fts5cu56a (0..4095) */
#define R8Q_TSP_IRQ_TLMM_GPIO   15U     /* LEVEL_LOW */
#define R8Q_TSP_LDO_TLMM_GPIO   92U     /* 3.0V discrete LDO enable */

/* QUPv3 GENI I2C0 (MAX77705 PMIC / Charger / Fuel Gauge) */
#define R8Q_QUP_I2C0_PHYS       0x00980000ULL
#define R8Q_QUP_I2C0_SPI        601U
#define R8Q_MAX77705_FG_ADDR    0x36U
#define R8Q_MAX77705_CHG_ADDR   0x69U

#endif /* BSD_DEV_R8Q_BOARD_H */
