// SPDX-License-Identifier: GPL-2.0
// Copyright (c) 2021-2023 Airoha Inc.

/*
 * PWM implementation based on Airoha SDK
 *
 * Author: Dishant Dhillon <dishant.dhillon@airoha.com>
 *
 */

#include <linux/device.h>
#include <linux/err.h> /* ENOMEM */
#include <linux/gpio/consumer.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/io.h>
#include <linux/of.h>
#include <linux/pwm.h> /* pwm_chip */
#include <linux/slab.h> /* kzalloc */
#include <linux/of_platform.h>
#include <linux/proc_fs.h>

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */
#define MAX_GPOUP_MEMBER 5
#define MAX_GEN_WAVE_NUM 8
#define REG_SECTIONS 3
#define MAX_GPIO_PINS 52
#define SGPIO_BASE 100
#define MAX_SGPIO_PINS 17
#define MAX_PERIOD 1000000000
#define MIN_PERIOD 4000000
#define GPIO_PIN_NOT_SUPPORTED1 33
#define GPIO_PIN_NOT_SUPPORTED2 34
#define BANK_SIZE 32
#define PWM_PIN_GROUPS 16

enum reg_addr_section {
	SECTION1,
	SECTION2,
	SECTION3
};

struct pwm_airoha_chip {
	struct pwm_chip chip;
	void __iomem *base_addr[REG_SECTIONS];
	uint8_t num;
	uint8_t pin_mode;
	uint8_t work_mode;
	uint8_t duration_mode;
	uint8_t waveGenNum;
	uint8_t frequency_div;
	uint8_t pwm_mode;
	uint16_t time_interval;
	uint8_t variation;
	uint16_t manual_duty;
	struct gpio_descs *claimed_gpios;
};

static inline struct pwm_airoha_chip *
to_pwm_airoha_chip(struct pwm_chip *chip)
{
	return container_of(chip, struct pwm_airoha_chip, chip);
}

/************************************************************************
 *            R E G I S T E R      A d d r e s s e s
 *************************************************************************
 */
#define SGPIO_FLASH_MODE_ENABLE_BIT 1
#define SGPIO_RSP_MODE_ENABLE_BIT 2
/*SEC1*/
#define SGPIO_CFG -0x04 /*0x1fbf0230*/
#define GPIO_FLASH_MODE_CFG 0x00 /*0x1fbf0234*/
#define GPIO_RSP_MODE_CFG 0x04 /*0x1fbf0238*/
#define GPIO_FLASH_PRD_SET0 0x08 /*0x1fbf023C*/
#define GPIO_FLASH_PRD_SET1 0x0C /*0x1fbf0240*/
#define GPIO_FLASH_PRD_SET2 0x10 /*0x1fbf0244*/
#define GPIO_FLASH_PRD_SET3 0x14 /*0x1fbf0248*/
#define GPIO_FLASH_MAP_CFG0 0x18 /*0x1fbf024C*/
#define GPIO_FLASH_MAP_CFG1 0x1C /*0x1fbf0250*/
#define SGPIO_FLASH_MAP_CFG0 0x20 /*0x1fbf0254*/
#define SGPIO_FLASH_MAP_CFG1 0x24 /*0x1fbf0258*/
#define SGPIO_FLASH_MAP_CFG2 0x28 /*0x1fbf025c*/
/*SEC2*/
#define GPIO_FLASH_MODE_CFG_EXT 0x00 /*0x1fbf0268*/
/*SEC3*/
#define CYCLE_CFG_VALUE0 0x00 /*0x1fbf0298*/
#define CYCLE_CFG_VALUE1 0x04 /*0x1fbf029C*/
#define AUTO_FLASH_STEP1_0 0x08 /*0x1fbf02A0*/
#define AUTO_FLASH_STEP3_2 0x0C /*0x1fbf02A4*/
#define AUTO_FLASH_STEP5_4 0x10 /*0x1fbf02A8*/
#define AUTO_FLASH_STEP7_6 0x14 /*0x1fbf02AC*/
#define AUTO_FLASH_AMP3_0 0x18 /*0x1fbf02B0*/
#define AUTO_FLASH_AMP7_4 0x1C /*0x1fbf02B4*/
#define AUTO_FLASH_EN 0x20 /*0x1fbf02B8*/

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
/* PWM use constants */
static int map_group_member[PWM_PIN_GROUPS][MAX_GPOUP_MEMBER] = {
	{ 0, -1, -1, -1, -1 },
	{ 1, -1, -1, -1, -1 },
	{ 2, -1, -1, -1, -1 },
	{ 3, -1, -1, -1, -1 },
	{ 4, -1, -1, -1, -1 },
	{ 5, -1, -1, -1, -1 },
	{ 6, -1, -1, -1, -1 },
	{ 7, -1, -1, -1, -1 },
	{ 8, 16, 24, 36, 44 },
	{ 9, 17, 25, 37, 45 },
	{ 10, 18, 26, 38, 46 },
	{ 11, 19, 27, 39, 47 },
	{ 12, 20, 28, 40, 48 },
	{ 13, 21, 29, 41, 49 },
	{ 14, 22, 30, 42, 50 },
	{ 15, 23, 31, 43, 51 }
};

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */
/* don't EXPORT this function. Create API for your purpose instead. */
static u32 get_pwm_data(void __iomem *reg)
{
	return readl(reg);
}

/* don't EXPORT this function. Create API for your purpose instead. */
static void set_pwm_data(void __iomem *reg, u32 val)
{
	writel(val, reg);
}

static inline bool is_sgpio_pin(u8 gpio_pin)
{
	return (gpio_pin >= SGPIO_BASE) && (gpio_pin < SGPIO_BASE + MAX_SGPIO_PINS);
}

/* gpio_map_pwmgpio only for RSP_mode, flash_enable, mapping_gen_wave
 * you might get in trouble if you use for other function
 */

static int8_t gpio_map_pwmgpio(u8 gpio_pin)
{
	int8_t ret;
	switch (gpio_pin) {
	case 0 ... 15:
		ret = gpio_pin;
		break;
	case 16 ... 23:
		ret = (gpio_pin & 15) + 8;
		break;
	case 24 ... 31:
		ret = (gpio_pin & 15);
		break;
	case 36 ... 43:
		ret = gpio_pin - 28;
		break;
	case 44 ... 51:
		ret = gpio_pin - 36;
		break;
	default:
		printk("[pwm]WARNING : this gpio %u cannot map\n", gpio_pin);
		ret = -1;
		break;
	}
	return ret;
}

/* Below functions are used to get current value of different registers
 * and set their value according to data given in parameter
 */

static u32 gpiopwm_get_gpio_flash_mode_cfg(u8 gpioPinNum, struct pwm_airoha_chip *pc)
{
	return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG);
}

__attribute__((unused)) static void gpiopwm_set_gpio_flash_mode_cfg(u8 gpioPinNum, u32 data, struct pwm_airoha_chip *pc)
{
	set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG, data);
}

static u32 gpiopwm_get_gpio_rsp_mode_cfg(u8 gpioPinNum, struct pwm_airoha_chip *pc)
{
	return get_pwm_data(pc->base_addr[SECTION1] + GPIO_RSP_MODE_CFG);
}

__attribute__((unused)) static void gpiopwm_set_gpio_rsp_mode_cfg(u8 gpioPinNum, u32 data, struct pwm_airoha_chip *pc)
{
	set_pwm_data(pc->base_addr[SECTION1] + GPIO_RSP_MODE_CFG, data);
}

static u32 gpiopwm_get_gpio_flash_map_cfg(u8 mapped_gpio, struct pwm_airoha_chip *pc)
{
	switch (mapped_gpio) {
	case 0 ... 7:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0);
	case 8 ... 15:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1);
	}
	printk("[pwm]Warning:unknow gpioPinNum:%d\n", mapped_gpio);
	return 0;
}

static void gpiopwm_set_gpio_flash_map_cfg(u8 mapped_gpio, u32 data, struct pwm_airoha_chip *pc)
{
	switch (mapped_gpio) {
	case 0 ... 7:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0, data);
		break;
	case 8 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1, data);
		break;
	}
}

static u32 gpiopwm_get_sgpio_flash_map_cfg(u8 sgpio_pin, struct pwm_airoha_chip *pc)
{
	switch (sgpio_pin) {
	case 0 ... 7:
		return get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0);
	case 8 ... 15:
		return get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1);
	case 16:
		return get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2);
	}
	printk("[pwm]Warning:unknow sgpioPinNum:%d\n", sgpio_pin);
	return 0;
}

static void gpiopwm_set_sgpio_flash_map_cfg(u8 sgpio_pin, u32 data, struct pwm_airoha_chip *pc)
{
	switch (sgpio_pin) {
	case 0 ... 7:
		set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0, data);
		break;
	case 8 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1, data);
		break;
	case 16:
		set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2, data);
		break;
	}
}

static u32 gpiopwm_get_cycle_cfg_value(u8 waveGenNum, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 3:
		return get_pwm_data(pc->base_addr[SECTION3] + CYCLE_CFG_VALUE0);
	case 4 ... 7:
		return get_pwm_data(pc->base_addr[SECTION3] + CYCLE_CFG_VALUE1);
	}
	printk("[pwm]Warning:unknow waveGenNum:%d\n", waveGenNum);
	return 0;
}

static void gpiopwm_set_cycle_cfg_value(u8 waveGenNum, u32 data, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 3:
		set_pwm_data(pc->base_addr[SECTION3] + CYCLE_CFG_VALUE0, data);
		break;
	case 4 ... 7:
		set_pwm_data(pc->base_addr[SECTION3] + CYCLE_CFG_VALUE1, data);
		break;
	}
}

__attribute__((unused)) static u32 gpiopwm_get_auto_flash_step(u8 waveGenNum, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 1:
		return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP1_0);
	case 2 ... 3:
		return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP3_2);
	case 4 ... 5:
		return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP5_4);
	case 6 ... 7:
		return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP7_6);
	}
	printk("[pwm]Warning:unknow waveGenNum:%d\n", waveGenNum);
	return 0;
}

__attribute__((unused)) static void gpiopwm_set_auto_flash_step(u8 waveGenNum, u32 data, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 1:
		set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP1_0, data);
		break;
	case 2 ... 3:
		set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP3_2, data);
		break;
	case 4 ... 5:
		set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP5_4, data);
		break;
	case 6 ... 7:
		set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_STEP7_6, data);
		break;
	}
}

__attribute__((unused)) static u32 gpiopwm_get_auto_flash_amp(u8 waveGenNum, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 3:
		return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_AMP3_0);
	case 4 ... 7:
		return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_AMP7_4);
	}
	printk("[pwm]Warning:unknow waveGenNum:%d\n", waveGenNum);
	return 0;
}

__attribute__((unused)) static void gpiopwm_set_auto_flash_amp(u8 waveGenNum, u32 data, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 3:
		set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_AMP3_0, data);
		break;
	case 4 ... 7:
		set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_AMP7_4, data);
		break;
	}
}

/* get the value of AUTO_FLASH register */

__attribute__((unused)) static u32 gpiopwm_get_auto_flash_en(struct pwm_airoha_chip *pc)
{
	return get_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_EN);
}

/* set AUTO_FLASH register */

__attribute__((unused)) static void gpiopwm_set_auto_flash_en(u8 waveGenNum, u32 data, struct pwm_airoha_chip *pc)
{
	set_pwm_data(pc->base_addr[SECTION3] + AUTO_FLASH_EN, data);
}

/* get the current state of FLASH_PRD registers */

static u32 gpiopwm_get_hiloprd(u8 waveGenNum, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 1:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET0);
	case 2 ... 3:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET1);
	case 4 ... 5:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET2);
	case 6 ... 7:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET3);
	}
	printk("[pwm]Warning:unknown waveGenNum:%d\n", waveGenNum);
	return 0;
}

/* set FLASH_PRD registers */

static void gpiopwm_set_hiloprd(u8 waveGenNum, u32 data, struct pwm_airoha_chip *pc)
{
	switch (waveGenNum) {
	case 0 ... 1:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET0, data);
		break;
	case 2 ... 3:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET1, data);
		break;
	case 4 ... 5:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET2, data);
		break;
	case 6 ... 7:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_PRD_SET3, data);
		break;
	default:
		printk("[pwm]Warning:unknown waveGenNum:%d\n", waveGenNum);
		break;
	}
}

static void gpio_reg_config(struct pwm_airoha_chip *pc,
			    u32 (*get_func_p)(u8, struct pwm_airoha_chip *),
			    void (*set_func_p)(u8, u32, struct pwm_airoha_chip *),
			    u16 data, u8 num_per_reg)
{
	uint32_t value_tmp = 0;
	uint16_t bitMask = 0;
	uint8_t idx = 0;

	if (get_func_p == &gpiopwm_get_gpio_flash_map_cfg || get_func_p == &gpiopwm_get_gpio_rsp_mode_cfg || get_func_p == &gpiopwm_get_gpio_flash_mode_cfg || get_func_p == &gpiopwm_get_sgpio_flash_map_cfg) {
		if (is_sgpio_pin(pc->num)) {
			idx = pc->num - SGPIO_BASE;
		} else {
			idx = gpio_map_pwmgpio(pc->num);
		}
	} else {
		idx = pc->waveGenNum;
	}

	switch (num_per_reg) {
	case 2:
		bitMask = 0xffff;
		break;
	case 4:
		bitMask = 0xff;
		break;
	case 8:
		bitMask = 0xf;
		break;
	case 32:
		bitMask = 0x1;
		break;
	default:
		printk("[pwm]Warning:no action for num_per_reg %d\n", num_per_reg);
		break;
	}
	if (get_func_p == &gpiopwm_get_gpio_flash_map_cfg || get_func_p == &gpiopwm_get_sgpio_flash_map_cfg)
		bitMask = 7;
	value_tmp = (*get_func_p)(idx, pc);
	value_tmp = (value_tmp & (~(bitMask << ((BANK_SIZE / num_per_reg) * (idx % num_per_reg)))));
	(*set_func_p)(idx, value_tmp | (data << ((BANK_SIZE / num_per_reg) * (idx % num_per_reg))), pc);
}

/* Enable the FLASH_MODE registers */

static void pwm_flash_mode_enable(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	switch (gpio_pin) {
	case 0 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG,
			     get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG) |
				     (1 << gpio_pin));
		break;
	case 16 ... 31:
		set_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT,
			     get_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT) | (1 << (gpio_pin & 15)));
		break;
	case 36 ... 51:
		set_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT,
			     get_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT) | (1 << (gpio_pin - 20)));
		break;
	default:
		break;
	}
}

/* Disable the FLASH_MODE registers */

static void pwm_flash_mode_disable(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	switch (gpio_pin) {
	case 0 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG,
			     get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG) &
				     (~(1 << gpio_pin)));
		break;
	case 16 ... 31:
		set_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT,
			     get_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT) & (~(1 << (gpio_pin & 15))));
		break;
	case 36 ... 51:
		set_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT,
			     get_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT) & (~(1 << (gpio_pin - 20))));
		break;
	default:
		break;
	}
}

/* Enable the FLASH_MODE registers for sgpio */

static void pwm_sgpio_flash_mode_enable(u8 sgpio_pin, struct pwm_airoha_chip *pc)
{
	void __iomem *sgpio_cfg;
	/* Map the SGPIO config register relative to the first section base */
	sgpio_cfg = pc->base_addr[SECTION1] + SGPIO_CFG;
	// Set bit 1 for all SGPIOs
	set_pwm_data(sgpio_cfg,
		     get_pwm_data(sgpio_cfg) | (1 << SGPIO_FLASH_MODE_ENABLE_BIT));
}

/* Disable the FLASH_MODE for sgpio */

__attribute__((unused)) static void pwm_sgpio_flash_mode_disable(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	void __iomem *sgpio_cfg;
	/* Map the SGPIO config register relative to the first section base */
	sgpio_cfg = pc->base_addr[SECTION1] + SGPIO_CFG;
	set_pwm_data(sgpio_cfg,
		     get_pwm_data(sgpio_cfg) & ~(1 << SGPIO_FLASH_MODE_ENABLE_BIT));
}

/* Enable the FLASH_MAP registers */

static void pwm_flash_map_enable(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	int8_t mapped_gpio = gpio_map_pwmgpio(gpio_pin);
	switch (mapped_gpio) {
	case 0 ... 7:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0,
			     get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0) | ((uint8_t)8 << (mapped_gpio << 2)));
		break;
	case 8 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1,
			     get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1) | (8 << (((uint8_t)mapped_gpio - 8)
												  << 2)));
		break;
	default:
		break;
	}
}

/* Enable the FLASH_MAP registers for sgpio */

static void pwm_sgpio_flash_map_enable(u8 sgpio_pin, struct pwm_airoha_chip *pc)
{
	switch (sgpio_pin) {
	case 0 ... 7:
		set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0,
			     get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0) | (8 << ((sgpio_pin) << 2)));
		break;
	case 8 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1,
			     get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1) | (8 << ((sgpio_pin - 8) << 2)));
		break;
	case 16:
		set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2,
			     get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2) | (8 << 0));
		break;
	default:
		return;
	}
}

/* get the current state of FLASH_MODE register */

static int8_t pwm_flash_mode_state(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	switch (gpio_pin) {
	case 0 ... 15:
		return (get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MODE_CFG) >> gpio_pin) & 1;
	case 16 ... 31:
		return (get_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT) >> (gpio_pin - 16)) & 1;
	case 36 ... 51:
		return (get_pwm_data(pc->base_addr[SECTION2] + GPIO_FLASH_MODE_CFG_EXT) >> (gpio_pin - 20)) & 1;
	default:
		break;
	}
	return -1;
}

/* Unset the value of FLASH_MAP registers */

static void pwm_flash_map_disable(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	int8_t mapped_gpio = gpio_map_pwmgpio(gpio_pin);
	switch (mapped_gpio) {
	case 0 ... 7:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0,
			     get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0) & ~(8 << ((uint8_t)mapped_gpio
												   << 2)));
		break;
	case 8 ... 15:
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1,
			     get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1) & ~(8 << (((uint8_t)mapped_gpio - 8)
												   << 2)));
		break;
	default:
		break;
	}
}

#if 0
static void pwm_sgpio_flash_map_disable(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	if (!is_sgpio_pin(gpio_pin))
		return;
	u8 sgpio_pin = gpio_pin - SGPIO_BASE;
	switch (sgpio_pin) {
		case 0 ... 7:
			set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0,
				get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0)
				& ~(8 << ((sgpio_pin	) << 2)));
			break;
		case 8 ... 15:
			set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1,
				get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1)
				& ~(8 << ((sgpio_pin - 8) << 2)));
			break;
		case 16:
			set_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2,
				get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2)
				& ~(8 << 0));
			break;
		default :
			return;
		}
}
#endif

/* get the current value of FLASH_MAP registers */

static int8_t pwm_get_flash_map_cfg(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	int8_t mapped_gpio = gpio_map_pwmgpio(gpio_pin);
	switch (mapped_gpio) {
	case 0 ... 7:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG0) >> ((uint8_t)mapped_gpio << 2) & 7;
	case 8 ... 15:
		return get_pwm_data(pc->base_addr[SECTION1] + GPIO_FLASH_MAP_CFG1) >> (((uint8_t)mapped_gpio & 7) << 2) & 7;
	default:
		break;
	}
	return -1;
}

__attribute__((unused)) static int8_t pwm_get_sgpio_flash_map_cfg(u8 sgpio_pin, struct pwm_airoha_chip *pc)
{
	switch (sgpio_pin) {
	case 0 ... 7:
		return get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG0) >> ((sgpio_pin) << 2) & 7;
	case 8 ... 15:
		return get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG1) >> ((sgpio_pin & 7) << 2) & 7;
	case 16:
		return get_pwm_data(pc->base_addr[SECTION1] + SGPIO_FLASH_MAP_CFG2) >> 0 & 7;
	default:
		break;
	}
	return -1;
}
/* set rsp_mode register to 1 */

static void pwm_set_rsp_mode(u8 gpio_pin, struct pwm_airoha_chip *pc)
{
	int8_t mapped_gpio = gpio_map_pwmgpio(gpio_pin);
	if (mapped_gpio >= 0) {
		set_pwm_data(pc->base_addr[SECTION1] + GPIO_RSP_MODE_CFG, get_pwm_data(pc->base_addr[SECTION1] + GPIO_RSP_MODE_CFG) |
										  (1 << (uint8_t)mapped_gpio));
	}
}

/* set rsp_mode register to 1 for sgpio*/
static void pwm_sgpio_set_rsp_mode(u8 sgpio_pin, struct pwm_airoha_chip *pc)
{
	set_pwm_data(pc->base_addr[SECTION1] + SGPIO_CFG, get_pwm_data(pc->base_addr[SECTION1] + SGPIO_CFG) | (1 << SGPIO_RSP_MODE_ENABLE_BIT));
}

/**
 * count_flash_mode_pins_in_group - Counts how many pins inside of a group
 * are in flash mode state.
 *
 * @pin_group: Pin group to count pins in flash mode for
 * @pc: The airoha PWM chip
 * @return int Number of pins in flash mode for the given group
 */
static int count_flash_mode_pins_in_group(u8 pin_group, struct pwm_airoha_chip *pc)
{
	int i;
	int res = 0;

	if (pin_group >= PWM_PIN_GROUPS)
		return 0;

	for (i = 0; i < MAX_GPOUP_MEMBER; i++) {
		if ((map_group_member[pin_group][i] != -1) &&
		    (pwm_flash_mode_state(map_group_member[pin_group][i], pc)))
			res++;
	}

	return res;
}

/* compare period and duty_cycle with input gen_num's
 * if compared return true
 * else return false
 * */
static bool same_pwm_config(int wave_num, uint32_t period, uint8_t low, struct pwm_airoha_chip *pc)
{
	uint8_t tmp_low;
	uint32_t tmp_period;
	tmp_period = gpiopwm_get_cycle_cfg_value(wave_num, pc);
	tmp_period = (tmp_period >> ((wave_num % 4) << 3)) & 0xff;
	tmp_low = ((gpiopwm_get_hiloprd(wave_num, pc) >>
		    ((wave_num % 2) << 4))) >>
		  8;
	if ((tmp_period == period) && (tmp_low == low)) {
		return true;
	}
	return false;
}

/**
 * get_gen_wave - Get the wave generator of the specified pin group.
 *
 * @pc: The PWM chip
 * @pin_group: Pin group to find the wave generator for
 * @return int Selected wave generator
 */
static int get_gen_wave(struct pwm_airoha_chip *pc, u32 pin_group)
{
	u32 wave_gen_bitmask = GENMASK(2, 0);
	u32 pin_group_per_bank = 8;
	int offset = (pin_group % pin_group_per_bank) * (BANK_SIZE / pin_group_per_bank);
	u32 flash_cfg = gpiopwm_get_gpio_flash_map_cfg(pin_group, pc);

	return (flash_cfg >> offset) & wave_gen_bitmask;
}

/* select available gen_wave for pwm_airoha_config in pwm-airoha.c
 * if do not find return -1
 * */
static int8_t select_gen_wave(struct pwm_airoha_chip *pc, u8 gpio_pin, uint32_t period, uint8_t low)
{
	int i;
	int gen_wave;
	int pin_group_wave_gen;
	int pin_group_wave_gen_users;
	int pin_group_active_cnt;
	int pin_active;
	int pin_group;
	unsigned long used_waves_mask;

	pin_group = gpio_map_pwmgpio(gpio_pin);
	if (pin_group < 0)
		return -1;

	pin_group_wave_gen = get_gen_wave(pc, pin_group);
	pin_group_active_cnt = count_flash_mode_pins_in_group(pin_group, pc);
	pin_active = pwm_flash_mode_state(gpio_pin, pc);

	if (!IS_ENABLED(CONFIG_PWM_AIROHA_QUIRK_NO_PIN_GROUP_VALIDATION)) {
		/* do not change config when another pin is active within the same group */
		if (pin_group_active_cnt > pin_active &&
		    !same_pwm_config(pin_group_wave_gen, period, low, pc)) {
			dev_err(pc->chip.dev, "Wave generator configs differ. Cannot share for pin group.\n");
			return -1;
		}
	}

	/* check if there is any wave generator with the desired config */
	for (i = 0; i < MAX_GEN_WAVE_NUM; i++) {
		if (same_pwm_config(i, period, low, pc))
			return i;
	}

	/* check who uses which wave generator */
	pin_group_wave_gen_users = 0;
	used_waves_mask = 0;
	for (i = 0; i < PWM_PIN_GROUPS; i++) {
		gen_wave = get_gen_wave(pc, i);
		if (!count_flash_mode_pins_in_group(i, pc))
			continue;

		used_waves_mask |= BIT(gen_wave);
		if (gen_wave == pin_group_wave_gen)
			pin_group_wave_gen_users++;
	}

	/* we are the only pin group that uses this wave generator */
	if (pin_active && pin_group_wave_gen_users == 1)
		return pin_group_wave_gen;

	gen_wave = find_first_zero_bit(&used_waves_mask, MAX_GEN_WAVE_NUM);
	if (gen_wave < MAX_GEN_WAVE_NUM)
		return gen_wave;

	return -1;
}

static void pwm_airoha_manual_config(struct pwm_airoha_chip *pc)
{
	if (is_sgpio_pin(pc->num)) {
		gpio_reg_config(pc,
				&gpiopwm_get_sgpio_flash_map_cfg,
				&gpiopwm_set_sgpio_flash_map_cfg,
				pc->waveGenNum,
				8);
	} else {
		gpio_reg_config(pc,
				&gpiopwm_get_gpio_flash_map_cfg,
				&gpiopwm_set_gpio_flash_map_cfg,
				pc->waveGenNum,
				8);
	}
	gpio_reg_config(pc,
			&gpiopwm_get_cycle_cfg_value,
			&gpiopwm_set_cycle_cfg_value,
			pc->frequency_div,
			4);
	gpio_reg_config(pc,
			&gpiopwm_get_hiloprd,
			&gpiopwm_set_hiloprd,
			pc->manual_duty,
			2);
}

static void airoha_gpio_config_pwm(struct pwm_airoha_chip *pc, uint8_t num, uint8_t waveGenNum,
				   uint8_t frequency_div, uint16_t manual_duty)
{
	pc->num = num;
	pc->waveGenNum = waveGenNum;
	pc->frequency_div = frequency_div;
	pc->manual_duty = manual_duty;
	pwm_airoha_manual_config(pc);
}

/*  Configure the frquency and duty cycle and selects generation wave number for them */

static int pwm_airoha_config(int gpio_pin, struct pwm_airoha_chip *pc, u64 duty_ns, u64 cycle_ns)
{
	int wave_num = -1;
	int8_t ret;
	uint8_t high, low;
	uint64_t period;

	/* frequency_div */
	if (cycle_ns > MAX_PERIOD || cycle_ns < MIN_PERIOD) {
		printk("[pwm]ERROR, WE ONLY SUPPORT PERIOD BETWEEN 4000000 AND 1000000000ns\n");
		return -1;
	}

	if (duty_ns == 0)
		cycle_ns = MIN_PERIOD;

	period = cycle_ns * 250; /* frequency range is 1Hz to 250Hz */
	period = DIV_ROUND_CLOSEST_ULL(period, 1000000000);

	/* manual_duty */
	high = (unsigned char)((255 * duty_ns) / cycle_ns);
	low = 255 - high;

	/* waveGenNum */
	ret = select_gen_wave(pc, gpio_pin, period, low);
	if (ret == -1) {
		return -1;
	} else {
		wave_num = ret;
	}

	airoha_gpio_config_pwm(pc, gpio_pin, wave_num, period, low << 8 | high);

	return 0;
}

/* Enable a Particular gpio pin according to its period and duty cycle */

static void pwm_airoha_enable(int gpio_pin, struct pwm_airoha_chip *pc)
{
	u8 sgpio_pin;

	if (is_sgpio_pin(gpio_pin)) {
		sgpio_pin = gpio_pin - SGPIO_BASE;
		pwm_sgpio_flash_mode_enable(sgpio_pin, pc);
		pwm_sgpio_flash_map_enable(sgpio_pin, pc);
		pwm_sgpio_set_rsp_mode(sgpio_pin, pc);
	} else {
		pwm_flash_mode_enable(gpio_pin, pc);
		pwm_flash_map_enable(gpio_pin, pc);
		pwm_set_rsp_mode(gpio_pin, pc);
	}
}

/* Disable a particular gpio pin */

static void pwm_airoha_disable(int gpio_pin, struct pwm_airoha_chip *pc)
{
	int pin_group;

	if (is_sgpio_pin(gpio_pin))
		return;

	pin_group = gpio_map_pwmgpio(gpio_pin);
	pwm_flash_mode_disable(gpio_pin, pc);
	if (count_flash_mode_pins_in_group(pin_group, pc))
		return;
	pwm_flash_map_disable(gpio_pin, pc);
}

/**
 * pwm_airoha_request - Request the concrete PWM device.
 *
 * @chip: The PWM chip
 * @pwm: The requested PWM device
 * @return int -err on errors and 0 on success
 */
static int pwm_airoha_request(struct pwm_chip *chip, struct pwm_device *pwm)
{
	struct pwm_airoha_chip *pc = to_pwm_airoha_chip(chip);

	if (WARN_ON(pwm->hwpwm >= pc->claimed_gpios->ndescs))
		return -ENODEV;

	return pwm_set_chip_data(pwm, pc->claimed_gpios->desc[pwm->hwpwm]);
}

void set_all_disabled_sgpio(struct pwm_chip *chip, int pin)
{
	struct pwm_airoha_chip *pc = to_pwm_airoha_chip(chip);
	struct gpio_desc *descriptor;
	uint32_t enable = 0;
	int offset;

	for (offset = 0; offset < MAX_SGPIO_PINS; offset++) {
		int sgpio_pin = SGPIO_BASE + offset;

		if (pin == sgpio_pin)
			continue;

		descriptor = gpio_to_desc(sgpio_pin);
		enable = gpiopwm_get_sgpio_flash_map_cfg(sgpio_pin, pc);
		enable = 0x1 & (enable >> (((BANK_SIZE / 8) * (sgpio_pin % 8)) + 3));

		if (!enable) {
			if (pwm_airoha_config(sgpio_pin, pc, 0, (MIN_PERIOD)) == 0) { /* For polarity inverted*/
				pwm_sgpio_flash_map_enable(sgpio_pin, pc); /* Set flash bit */
			}
		}
	}
	/* Enable flash */
	pwm_sgpio_flash_mode_enable(-1, pc);
	pwm_sgpio_set_rsp_mode(-1, pc);
}

/* pwm_airoha_apply : This function is used to change the period
 * , duty cycle and enable and disable the gpio pin
 */

static int pwm_airoha_apply(struct pwm_chip *chip, struct pwm_device *pwm,
			    const struct pwm_state *state)
{
	struct pwm_airoha_chip *pc = to_pwm_airoha_chip(chip);
	struct gpio_desc *desc = pwm_get_chip_data(pwm);
	int ret = -1;
	unsigned int duty_cycle;
	int gpio_pin;
	bool disable_pwm;

	if (state->polarity != PWM_POLARITY_NORMAL)
		return -ENOTSUPP;

	/* output intensity is inverted when gpio is active-low */
	if (gpiod_is_active_low(desc))
		duty_cycle = state->period - state->duty_cycle;
	else
		duty_cycle = state->duty_cycle;

	/* quirk: when wavegens are shared, then we need to disable the
	 * PWM on the respective duty-cycles to limit effects on other
	 * active pins in the same pin group. Think of two LEDs using
	 * the same wave generator trying to blink independently.
	 */
	disable_pwm = !state->enabled;
	if (IS_ENABLED(CONFIG_PWM_AIROHA_QUIRK_NO_PIN_GROUP_VALIDATION))
		disable_pwm |= state->duty_cycle == 0;

	/** <Warning: Hack!>
	 * We need the actual GPIO number w.r.t. the Airoha GPIO
	 * controller to set/clear the correct bits in the pwm registers.
	 * The notion of using GPIO numbers is not really present in the
	 * GPIO descriptor api. Therefore we resort to using this legacy
	 * method until a pincontroller is available.
	 *
	 * This is hacky because Linux GPIO numbers are global. Therefore,
	 * we assume that the Airoha GPIO controller is the only GPIO
	 * controller in the system, and GPIO number always equals pin
	 * number.
	 */
	gpio_pin = desc_to_gpio(desc);
	if (disable_pwm) {
		if (is_sgpio_pin(gpio_pin)) {
			set_all_disabled_sgpio(chip, gpio_pin);
			duty_cycle = 0;
		} else {
			pwm_airoha_disable(gpio_pin, pc);
		}
		return 0;
	}

	ret = pwm_airoha_config(gpio_pin, pc, duty_cycle, state->period);
	if (ret == 0) {
		pwm_airoha_enable(gpio_pin, pc);
	}
	return ret;
}
static const struct pwm_ops pwm_airoha_ops = {
	.apply = pwm_airoha_apply,
	.request = pwm_airoha_request,
	.owner = THIS_MODULE,
};

/* when the driver is attached to kernel by default
 * this function will be called
 */

static int pwm_airoha_probe(struct platform_device *pdev)
{
	int ret = 0, i = 0;
	u32 init_array_len, offset;
	u32 *init_array;
	struct pwm_state init_state;
	struct pwm_device dummy_device;
	struct pwm_airoha_chip *pc;
	struct device_node *np = pdev->dev.of_node;

	pc = devm_kzalloc(&pdev->dev, sizeof(*pc), GFP_KERNEL);
	if (!pc) {
		return -ENOMEM;
	}

	for (i = 0; i < REG_SECTIONS; i++) {
		pc->base_addr[i] = devm_platform_ioremap_resource(pdev, i);
		if (IS_ERR(pc->base_addr[i]))
			return PTR_ERR(pc->base_addr[i]);
	}

	pc->chip.dev = &pdev->dev;
	pc->chip.ops = &pwm_airoha_ops;

	/* consume GPIOs */
	pc->claimed_gpios = devm_gpiod_get_array(&pdev->dev, "channel", 0);
	if (IS_ERR(pc->claimed_gpios)) {
		dev_err(&pdev->dev, "Missing/Invalid `channel-gpios` device-tree property.\n");
		return PTR_ERR(pc->claimed_gpios);
	}

	/* check if GPIOs are valid */
	for (i = 0; i < pc->claimed_gpios->ndescs; i++) {
		/* <Warning: Hack!> */
		int gpio_pin = desc_to_gpio(pc->claimed_gpios->desc[i]);

		if (gpio_pin >= MAX_GPIO_PINS ||
		    gpio_pin == GPIO_PIN_NOT_SUPPORTED1 ||
		    gpio_pin == GPIO_PIN_NOT_SUPPORTED2) {
			dev_err(&pdev->dev, "The GPIO %d is not supported for PWM usage.\n", gpio_pin);
			return -ENOTSUPP;
		}
	}
	pc->chip.npwm = pc->claimed_gpios->ndescs;

	/**
	 * The Chip uses the GPIO value when the PWM is disabled. We set the
	 * GPIO value to low, such that a disabled PWM yields the defined
	 * state: GPIO low.
	 */
	for (i = 0; i < pc->claimed_gpios->ndescs; i++)
		gpiod_direction_output(pc->claimed_gpios->desc[i], 0);

	ret = pwmchip_add(&pc->chip);
	if (ret < 0) {
		printk("[pwm]pwmchip_add failed");
		return ret;
	}
	printk(KERN_INFO "[pwm]chip added \n");

	/* Set initial gpio (LED) values to signal functionality.
	 * These will be overwritten by the users.
	 */
	init_array_len = of_property_count_u32_elems(np, "avm,led-init-values");
	if ((init_array_len / 2) != pc->claimed_gpios->ndescs) {
		dev_warn(&pdev->dev, "Missing LED init values in device tree.\n");
		return ret;
	}

	init_array = kcalloc(init_array_len, sizeof(u32), GFP_KERNEL);
	if (!init_array)
		return -ENOMEM;

	if (of_property_read_u32_array(np, "avm,led-init-values",
				       init_array, init_array_len)) {
		dev_warn(&pdev->dev, "Missing LED init values in device tree.\n");
		kfree(init_array);
		return ret;
	}

	for (i = 0; i < pc->claimed_gpios->ndescs; i++) {
		offset = i * 2;
		init_state.duty_cycle = init_array[offset];
		init_state.period = init_array[offset + 1];
		init_state.polarity = PWM_POLARITY_NORMAL;
		init_state.enabled = true;
		pwm_set_chip_data(&dummy_device, pc->claimed_gpios->desc[i]);
		pwm_airoha_apply(&pc->chip, &dummy_device, &init_state);
	}

	kfree(init_array);
	return ret;
}

static const struct of_device_id pwm_airoha_of_match[] = {
	{ .compatible = "airoha,airoha-pwm" },
	{},
};
MODULE_DEVICE_TABLE(of, pwm_airoha_of_match);

static struct platform_driver pwm_airoha_driver = {
	.driver = {
		.name = "airoha-pwm",
		.of_match_table = pwm_airoha_of_match,
	},
	.probe = pwm_airoha_probe,
};
module_platform_driver(pwm_airoha_driver);

MODULE_LICENSE("GPL v2");
