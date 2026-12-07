/*
 * Samsung Galaxy S20 FE 5G (r8q / SM8250) QUPv3 GENI I2C + TLMM Touch & PMIC Probe
 *
 * Read/poll-only bring-up driver for:
 *  - QUPv3 SE5 (i2c5 @ 0x00994000): STM fts5cu56a (@ 0x49) & Zinitix zt7650 (@ 0x20)
 *  - QUPv3 SE0 (i2c0 @ 0x00980000): MAX77705 Fuel Gauge (@ 0x36, read-only VCell/SOC)
 *  - TLMM GPIO 92 (tsp_ldo_en 3.0V) & GPIO 15 (TSP IRQ, active-low)
 *
 * Gated by boot-arg `r8q_touch=1` (poll) or `r8q_touch=2` (probe only) so QEMU/Exynos are untouched.
 */

#include <kern/clock.h>
#include <kern/thread.h>
#include <libkern/libkern.h>
#include <mach/mach_types.h>
#include <pexpert/pexpert.h>
#include <sys/redwood_input.h>
#include <sys/systm.h>

#include "r8q_board.h"

extern vm_offset_t ml_io_map(vm_offset_t phys_addr, vm_size_t size);
void r8q_touch_init(void);

/* QUPv3 GENI SE I2C FIFO registers (SM8250) */
#define GENI_M_CMD0             0x600U
#define GENI_M_IRQ_STATUS       0x610U
#define GENI_M_IRQ_CLEAR        0x618U
#define GENI_TX_FIFO0           0x700U
#define GENI_RX_FIFO0           0x780U
#define SE_GENI_STATUS          0x040U
#define SE_I2C_TX_TRANS_LEN     0x26CU
#define SE_I2C_RX_TRANS_LEN     0x270U
#define GENI_M_CMD_DONE         (1U << 0)
#define GENI_M_IRQ_MASK_ERR     ((1U << 2) | (1U << 3) | (1U << 4) | (1U << 5))
#define I2C_OP_WRITE            0x01U
#define I2C_OP_READ             0x02U

/* TLMM GPIO registers (0x1000 stride per pin on SM8250) */
#define TLMM_GPIO_CFG           0x00U
#define TLMM_GPIO_IN_OUT        0x04U
#define TLMM_OE_BIT             (1U << 9)
#define TLMM_OUT_BIT            (1U << 1)
#define TLMM_IN_BIT             (1U << 0)

static vm_offset_t i2c5_va = 0;
static vm_offset_t i2c0_va = 0;

static inline uint32_t
r32(vm_offset_t base, uint32_t off)
{
	return *(volatile uint32_t *)(base + off);
}

static inline void
w32(vm_offset_t base, uint32_t off, uint32_t v)
{
	*(volatile uint32_t *)(base + off) = v;
}

static int
geni_i2c_wait(vm_offset_t base)
{
	for (unsigned i = 0; i < 20000; i++) {
		uint32_t irq = r32(base, GENI_M_IRQ_STATUS);
		if (irq & GENI_M_IRQ_MASK_ERR) {
			w32(base, GENI_M_IRQ_CLEAR, irq);
			return -1;
		}
		if (irq & GENI_M_CMD_DONE) {
			w32(base, GENI_M_IRQ_CLEAR, irq);
			return 0;
		}
		delay(5);
	}
	return -1;
}

static int
r8q_i2c_xfer(vm_offset_t base, uint8_t addr7, const uint8_t *tx, uint32_t txlen, uint8_t *rx, uint32_t rxlen)
{
	uint32_t params = ((uint32_t)addr7 << 9);

	if (base == 0) {
		return -1;
	}
	if (txlen > 0 && tx != NULL) {
		w32(base, SE_I2C_TX_TRANS_LEN, txlen);
		w32(base, GENI_M_IRQ_CLEAR, 0xFFFFFFFFU);
		w32(base, GENI_M_CMD0, (I2C_OP_WRITE << 27) | params | (rxlen > 0 ? (1U << 2) : 0));
		for (uint32_t i = 0; i < txlen; i += 4) {
			uint32_t word = 0;
			for (uint32_t b = 0; b < 4 && (i + b) < txlen; b++) {
				word |= ((uint32_t)tx[i + b]) << (8U * b);
			}
			w32(base, GENI_TX_FIFO0, word);
		}
		if (geni_i2c_wait(base) != 0) {
			return -1;
		}
	}
	if (rxlen > 0 && rx != NULL) {
		w32(base, SE_I2C_RX_TRANS_LEN, rxlen);
		w32(base, GENI_M_IRQ_CLEAR, 0xFFFFFFFFU);
		w32(base, GENI_M_CMD0, (I2C_OP_READ << 27) | params);
		if (geni_i2c_wait(base) != 0) {
			return -1;
		}
		for (uint32_t i = 0; i < rxlen; i += 4) {
			uint32_t word = r32(base, GENI_RX_FIFO0);
			for (uint32_t b = 0; b < 4 && (i + b) < rxlen; b++) {
				rx[i + b] = (uint8_t)(word >> (8U * b));
			}
		}
	}
	return 0;
}

static void
r8q_tlmm_set_out(vm_offset_t bank_va, uint32_t offset_gpio, int high)
{
	if (bank_va == 0) {
		return;
	}
	vm_offset_t pin = bank_va + (vm_offset_t)offset_gpio * 0x1000U;
	uint32_t cfg = r32(pin, TLMM_GPIO_CFG);
	w32(pin, TLMM_GPIO_CFG, cfg | TLMM_OE_BIT);
	w32(pin, TLMM_GPIO_IN_OUT, high ? TLMM_OUT_BIT : 0U);
}

static void
r8q_touch_poll_thread(__unused void *param, __unused wait_result_t wr)
{
	for (;;) {
		uint8_t cmd = 0x86; /* STM fts5cu56a FIFO read */
		uint8_t ev[8] = {0};
		if (r8q_i2c_xfer(i2c5_va, R8Q_TSP_ADDR_STM, &cmd, 1, ev, sizeof(ev)) == 0) {
			uint8_t eid = ev[0] & 0x0F;
			if (eid == 0x03 || eid == 0x05) {
				uint32_t x = ((uint32_t)ev[2] << 4) | (ev[4] >> 4);
				uint32_t y = ((uint32_t)ev[3] << 4) | (ev[4] & 0x0F);
				uint32_t nx = (x * 65535U) / 4095U;
				uint32_t ny = (y * 65535U) / 4095U;
				uint32_t type = (eid == 0x03) ? 1U : 2U;
				redwood_touch_post(type, ev[1] & 0x0F, nx, ny);
			}
		}
		delay(8000);
	}
}

void
r8q_touch_init(void)
{
	uint32_t mode = 0;

	if (!PE_parse_boot_argn("r8q_touch", &mode, sizeof(mode)) || mode == 0) {
		return;
	}
	i2c5_va = ml_io_map(R8Q_QUP_I2C5_PHYS, 0x4000);
	i2c0_va = ml_io_map(R8Q_QUP_I2C0_PHYS, 0x4000);

	/* Enable 3.0V discrete TSP LDO on TLMM south bank (GPIO 92) */
	vm_offset_t tlmm_south = ml_io_map(R8Q_TLMM_SOUTH_PHYS, 0x100000);
	r8q_tlmm_set_out(tlmm_south, R8Q_TSP_LDO_TLMM_GPIO, 1);
	delay(15000);

	uint8_t probe_cmd = 0x00, id[2] = {0};
	int stm_ok = (r8q_i2c_xfer(i2c5_va, R8Q_TSP_ADDR_STM, &probe_cmd, 1, id, 2) == 0);
	int zin_ok = (r8q_i2c_xfer(i2c5_va, R8Q_TSP_ADDR_ZINITIX, &probe_cmd, 1, id, 2) == 0);

	uint8_t fg_reg = 0x06, soc[2] = {0};
	int fg_ok = (r8q_i2c_xfer(i2c0_va, R8Q_MAX77705_FG_ADDR, &fg_reg, 1, soc, 2) == 0);

	printf("r8q: touch probe stm=%d zinitix=%d max77705_fg=%d (soc=%u%%)\n",
	    stm_ok, zin_ok, fg_ok, fg_ok ? soc[1] : 0U);

	if (mode == 1 && (stm_ok || zin_ok)) {
		thread_t th = THREAD_NULL;
		kernel_thread_start(r8q_touch_poll_thread, NULL, &th);
		if (th != THREAD_NULL) {
			thread_deallocate(th);
		}
	}
}
