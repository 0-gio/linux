// SPDX-License-Identifier: GPL-2.0-only
// Copyright (c) 2021-2023 Airoha Inc.
/*
 * GPIO implementation based on Airoha SDK
 *
 * Author: Aman Srivastava <aman.srivastava@airoha.com>
 *
 */

#include <linux/types.h>
#include <linux/io.h>
#include <linux/bits.h>
#include <linux/gpio/driver.h>
#include <linux/mod_devicetable.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/property.h>
#include <linux/gpio.h>
#include <linux/interrupt.h>
#include <linux/gpio/consumer.h>
#include <linux/of_gpio.h>
#include <linux/seq_file.h>
#include <modules/scu/ecnt_scu.h>

#define AIROHA_GPIO_MAX 32

/**
 * airoha_gpio_ctrl - Airoha GPIO driver data
 * @gc: Associated gpio_chip instance.
 * @data: The data register.
 * @dir0: The direction register for the lower 16 pins.
 * @dir1: The direction register for the higher 16 pins.
 * @output: The output enable register.
 */
struct airoha_gpio_ctrl {
	struct gpio_chip gc;
	void __iomem *data;
	void __iomem *dir[2];
	void __iomem *output;
#if IS_ENABLED(CONFIG_TCSUPPORT_VOIP_GPIO_INT)
	void __iomem *status;
	void __iomem *edge;
#endif
};

#if IS_ENABLED(CONFIG_TCSUPPORT_VOIP_GPIO_INT)
struct airoha_gpio_ctrl *g_airoha_ctrl[2] = { 0 }; /* suppport 64 gpio , gpio_base/32 */
u32 voip_int_pin = -1; // voip interrupt pin number

static int airoha_dir_set1(unsigned int gpio, int out)
{
	struct airoha_gpio_ctrl *ctrl;
	u32 output, dir, mask;
	u8 index = gpio / AIROHA_GPIO_MAX;
	u32 offset = gpio % AIROHA_GPIO_MAX;

	ctrl = g_airoha_ctrl[index];
	dir = ioread32(ctrl->dir[offset >> 4]);
	output = ioread32(ctrl->output);
	mask = BIT((offset & 0xf) << 1);

	if (out) {
		dir |= mask;
		output |= BIT(offset);
	} else {
		dir &= ~mask;
		output &= ~BIT(offset);
	}

	iowrite32(dir, ctrl->dir[offset >> 4]);
	iowrite32(output, ctrl->output);

	return 0;
}

static int airoha_edge_set(unsigned int gpio, int edge)
{
	u8 index = gpio / AIROHA_GPIO_MAX;
	u32 offset = gpio % AIROHA_GPIO_MAX;
	struct airoha_gpio_ctrl *ctrl;
	u32 val, mask;

	ctrl = g_airoha_ctrl[index];
	val = ioread32(ctrl->edge);
	mask = GENMASK(2 * offset + 1, 2 * offset);

	val &= ~mask;
	val |= edge << (2 * offset);

	iowrite32(val, ctrl->edge);

	return 0;
}

static int airoha_get_status(unsigned int gpio)
{
	struct airoha_gpio_ctrl *ctrl;
	u8 index = gpio / AIROHA_GPIO_MAX;
	u32 offset = gpio % AIROHA_GPIO_MAX;
	u32 value, mask;

	ctrl = g_airoha_ctrl[index];
	value = ioread32(ctrl->status);
	mask = BIT(offset);

	return (value & mask) ? 1 : 0;
}

static int airoha_status_clear(unsigned int gpio)
{
	struct airoha_gpio_ctrl *ctrl;
	u8 index = gpio / AIROHA_GPIO_MAX;
	u32 offset = gpio % AIROHA_GPIO_MAX;
	u32 value;

	ctrl = g_airoha_ctrl[index];
	value = ioread32(ctrl->status);
	value |= BIT(offset);
	iowrite32(value, ctrl->status);

	return 0;
}
#endif

static struct airoha_gpio_ctrl *gc_to_ctrl(struct gpio_chip *gc)
{
	return container_of(gc, struct airoha_gpio_ctrl, gc);
}


struct _airoha_pin_muxing {
	unsigned int gpio;
	unsigned int iomux;
	const char *name_set;
	/* high-16bit: from iomux IOMUX_CTRL_1(1) ... IOMUX_CTRL_7, low-16bit: bitnumber */
	void (*iomux_set_ctrl_bit)(u32 iomux, u32 val);
	u32 (*iomux_get_ctrl)(void);
	unsigned int function_mode;
};

#if defined(CONFIG_TCSUPPORT_CPU_AN7583)
#define UART2_RX_GPIO 33
#define UART2_TX_GPIO 32

#define HSUART_RX_GPIO 29
#define HSUART_TX_GPIO 28

#define TDM_FS_GPIO   8
#define TDM_CLK_GPIO  9
#define TDM_RX_GPIO  11
#define TDM_TX_GPIO  10

#elif defined(CONFIG_TCSUPPORT_CPU_EN7581)
#define UART2_RX_GPIO 42
#define UART2_TX_GPIO 35

#define HSUART_RX_GPIO 16
#define HSUART_TX_GPIO 15

#define TDM_FS_GPIO   9
#define TDM_CLK_GPIO 10
#define TDM_RX_GPIO  11
#define TDM_TX_GPIO  12
#else
# error "Missing SoC support. Please add support for your SoC to drivers/gpio/gpio-airoha.c."
#endif

/**
 * not completed!
 */
static const struct _airoha_pin_muxing airoha_pin_muxing[] = {
	{ .gpio = UART2_RX_GPIO, .iomux = (3 << 16) | 3, .name_set = "UART2 mode", .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_3, .function_mode = 1 },
	{ .gpio = UART2_TX_GPIO, .iomux = (3 << 16) | 3, .name_set = "UART2 mode", .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_3, .function_mode = 1 },

	{ .gpio = HSUART_RX_GPIO, .iomux = (3 << 16) | 5, .name_set = "HSUART mode", .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_3, .function_mode = 1 },
	{ .gpio = HSUART_TX_GPIO, .iomux = (3 << 16) | 5, .name_set = "HSUART mode", .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_3, .function_mode = 1 },

	{ .gpio = TDM_FS_GPIO,  .iomux = (2 << 16) | 12, .name_set = "TDM-FS Master mode",  .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 1 },
	{ .gpio = TDM_CLK_GPIO, .iomux = (2 << 16) | 12, .name_set = "TDM-CLK Master mode", .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 1 },
	{ .gpio = TDM_RX_GPIO,  .iomux = (2 << 16) | 12, .name_set = "TDM-Rx Master mode",  .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 1 },
	{ .gpio = TDM_TX_GPIO,  .iomux = (2 << 16) | 12, .name_set = "TDM-Tx Master mode",  .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 1 },

	{ .gpio = TDM_FS_GPIO,  .iomux = (2 << 16) | 13, .name_set = "TDM-FS Slave mode",  .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 2 },
	{ .gpio = TDM_CLK_GPIO, .iomux = (2 << 16) | 13, .name_set = "TDM-CLK Slave mode", .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 2 },
	{ .gpio = TDM_RX_GPIO,  .iomux = (2 << 16) | 13, .name_set = "TDM-Rx Slave mode",  .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 2 },
	{ .gpio = TDM_TX_GPIO,  .iomux = (2 << 16) | 13, .name_set = "TDM-Tx Slave mode",  .iomux_set_ctrl_bit = SET_IOMUX_CTRL_BIT, .iomux_get_ctrl = GET_IOMUX_CTRL_2, .function_mode = 2 },
};

/**
 * ret: -EINVAL not found/supported
 *      0 not muxed
 *      > 0 muxed (return function_mode)
 */
static int get_pin_muxing(unsigned int gpio, const struct _airoha_pin_muxing **pinmux_entry_out)
{
	const struct _airoha_pin_muxing *pinmux_entry = NULL;
	unsigned int i;
	int ret = -EINVAL;

	for (i = 0; i < ARRAY_SIZE(airoha_pin_muxing); i++) {
		u32 val;

		pinmux_entry = &airoha_pin_muxing[i];
		if (pinmux_entry->gpio != gpio)
			continue;

		if (pinmux_entry_out)
			*pinmux_entry_out = pinmux_entry;

		val   = pinmux_entry->iomux_get_ctrl();
		val >>= pinmux_entry->iomux & 0x1F;
		val &= 1;

		if (val == 0) {
			ret = val;
			continue;
		}
		ret = pinmux_entry->function_mode;
		break;
	}
	return ret;
}

/**
 * ret: -EINVAL not found/supported
 *      > 0 count of register-sets
 */
static int set_pin_muxing(unsigned int gpio, unsigned int function)
{
	const struct _airoha_pin_muxing *pinmux_entry = NULL;
	unsigned int i, enable;
	int ret = 0;

	for (i = 0; i < ARRAY_SIZE(airoha_pin_muxing); i++) {

		pinmux_entry = &airoha_pin_muxing[i];
		if (pinmux_entry->gpio != gpio)
			continue;

		if (function != pinmux_entry->function_mode)
			enable = 0;
		else
			enable = 1;

		pr_debug("%s: [%u]gpio%u:enable=%u\n", __func__, i, gpio, enable);
		pinmux_entry->iomux_set_ctrl_bit(pinmux_entry->iomux, enable);
		ret++;
	}
	return ret ? : -EINVAL;
}

#if IS_ENABLED(CONFIG_GPIOLIB_AVM_EXTENSION)
/**
 */
static int airoha_get_func(struct gpio_chip *chip __attribute__((unused)), unsigned int gpio_offset)
{
	int ret;

	ret = get_pin_muxing(gpio_offset + chip->base, NULL);
	pr_debug("%s: gpio%u get=%u\n", __func__, gpio_offset + chip->base, ret);
	return ret;
}

/**
 */
static int airoha_set_func(struct gpio_chip *chip, unsigned int gpio_offset, unsigned int function)
{
	int ret;
	unsigned int gpio = chip->base + gpio_offset;

	ret = set_pin_muxing(gpio, function);
	if (ret < 0)
		return ret;
	pr_debug("%s: gpio%u -> function=%u\n", __func__, gpio, function);
	return 0;
}
#endif

static int airoha_dir_set(struct gpio_chip *gc, unsigned int gpio,
			  int val, int out)
{
	unsigned long flags;
	struct airoha_gpio_ctrl *ctrl = gc_to_ctrl(gc);
	u32 dir, output, mask;

	mask   = BIT((gpio & 0xf) << 1); // (gpio & 0xf) << 1  is equivalent to (gpio % 16) * 2 and is more computationally efficient
					 //
	spin_lock_irqsave(&gc->bgpio_lock, flags);
	dir    = ioread32(ctrl->dir[gpio >> 4]); // gpio >> 4 is equivalent to gpio / 16 and is more computationally efficient
	output = ioread32(ctrl->output);

	if (out) {
		dir |= mask;
		output |= BIT(gpio);
	} else {
		dir &= ~mask;
		output &= ~BIT(gpio);
	}

	iowrite32(dir, ctrl->dir[gpio >> 4]); // gpio >> 4 is equivalent to gpio / 16 and is more computationally efficient
	iowrite32(output, ctrl->output);
	spin_unlock_irqrestore(&gc->bgpio_lock, flags);

	if (out)
		gc->set(gc, gpio, val);
	return 0;
}

static int airoha_dir_out(struct gpio_chip *gc, unsigned int gpio,
			  int val)
{
	return airoha_dir_set(gc, gpio, val, 1);
}

static int airoha_dir_in(struct gpio_chip *gc, unsigned int gpio)
{
	return airoha_dir_set(gc, gpio, 0, 0);
}

static int airoha_get_dir(struct gpio_chip *gc, unsigned int gpio)
{
	struct airoha_gpio_ctrl *ctrl = gc_to_ctrl(gc);
	u32 dir = ioread32(ctrl->dir[gpio >> 4]); // gpio >> 4 is equivalent to gpio / 16 and is more computationally efficient
	u32 mask = BIT((gpio & 0xf) << 1); // (gpio & 0xf) << 1  is equivalent to (gpio % 16) * 2 and is more computationally efficient

	return (dir & mask) ? 0 : 1;
}
#if IS_ENABLED(CONFIG_DEBUG_FS)

static void airoha_gpio_dbg_show_one(struct seq_file *s,
				     struct gpio_chip *gc,
				     unsigned int gpio_offset, unsigned int gpiobase)
{
	char pinmuxtxt[64];
	const struct _airoha_pin_muxing *pinmux_entry = NULL;
	int mux;
	struct airoha_gpio_ctrl *ctrl = gc_to_ctrl(gc);

	u32 dir = ioread32(ctrl->dir[gpio_offset >> 4]);
	u32 output = ioread32(ctrl->output);
	u32 data = ioread32(ctrl->data);
	unsigned int gpio_shift = (gpio_offset & 0xF) << 1;

	dir = (dir >> gpio_shift) & 0x3;

	pinmuxtxt[0] = 0;
	mux = get_pin_muxing(gpiobase + gpio_offset, &pinmux_entry);
	if (mux > 0) {
		snprintf(pinmuxtxt, sizeof(pinmuxtxt), " %-20s",
			 pinmux_entry->name_set ? : "");
	}
	seq_printf(s, "gpio%u%s: %-3s (%d) %-4s %-4s%s\n",
		   gpiobase + gpio_offset,
		   gpiobase + gpio_offset < 10 ? " " : "",
		   dir == 0 ? "in" :
		   dir == 1 ? "out" :
		   "res", dir,
		   data & (1 << gpio_offset)   ? "high" : "low",
		   output & (1 << gpio_offset) ? "OE" : "HI-Z",
		   pinmuxtxt);
}

static const struct _scu_registers {
	const char *name;
	unsigned int reg_offset;
} scu_reg_resgistertab[] = {
	{ .name = "RG_GPIO_L_PU",         .reg_offset = 0x4C },
	{ .name = "RG_GPIO_L_PD",         .reg_offset = 0x50 },
	{ .name = "RG_GPIO_H_PD",         .reg_offset = 0x58 },
	{ .name = "RG_GPIO_H_PU",         .reg_offset = 0x54 },
	{ .name = "RG_CLK_PCM_FND_EN",    .reg_offset = 0x1D0 },
	{ .name = "RG_GPIO_PON_MODE",     .reg_offset = 0x21C },
	{ .name = "RG_GPIO_SPI_CS1_MODE", .reg_offset = 0x218 },
	{ .name = "RG_FORCE_GPIO0_EN",    .reg_offset = 0x228 },
	{ .name = "RG_FORCE_GPIO32_EN",   .reg_offset = 0x22C },
};

static void airoha_scu_dump(struct seq_file *s)
{
	unsigned int i;

	seq_puts(s, "Part of SCU-Registers:\n");
	for (i = 0; i < ARRAY_SIZE(scu_reg_resgistertab); i++) {
		const struct _scu_registers *pr  = &scu_reg_resgistertab[i];

		seq_printf(s, "\t%-20s %04x: %08x\n", pr->name, pr->reg_offset, get_chip_scu_data(pr->reg_offset));
	}
}

static void airoha_gpio_dbg_show(struct seq_file *s, struct gpio_chip *chip)
{
	unsigned int i;

	if (chip->base == 0)
		airoha_scu_dump(s);

	for (i = 0; i < chip->ngpio; i++)
		airoha_gpio_dbg_show_one(s, chip, i, chip->base);
}
#endif/* CONFIG_DEBUG_FS */

#if IS_ENABLED(CONFIG_TCSUPPORT_VOIP_GPIO_INT)

int (*airoha_voip_callback)(void);
EXPORT_SYMBOL(airoha_voip_callback);

static irqreturn_t airoha_gpio_irq_handler(int irq, void *dev_id)
{
	int gpio_pin = *(int *)dev_id;

	if (airoha_get_status(gpio_pin)) {
		if (airoha_voip_callback) {
			airoha_voip_callback();
		}
		airoha_status_clear(gpio_pin);
	}
	return IRQ_HANDLED;
}

static int airoha_voip_interrupt_process(struct platform_device *pdev)
{
	int irq_num;
	int err;

	irq_num = platform_get_irq(pdev, 0);
	if (voip_int_pin > 0 && irq_num > 0) {
		airoha_dir_set1(voip_int_pin, 0); // input mode
		airoha_edge_set(voip_int_pin, 2); // Falling edge
		err = devm_request_irq(&pdev->dev, irq_num, airoha_gpio_irq_handler, IRQF_SHARED, "GPIO_IRQ", &voip_int_pin);
		if (err) {
			dev_err(&pdev->dev, "Unable to request IRQ, %d\n", err);
		}
	}
	return 0;
}

#endif

static int airoha_gpio_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct airoha_gpio_ctrl *ctrl;
	int err;
	int gpio_base = -1;

	ctrl = devm_kzalloc(dev, sizeof(*ctrl), GFP_KERNEL);
	if (!ctrl)
		return -ENOMEM;

	ctrl->data = devm_platform_ioremap_resource(pdev, 0);
	if (IS_ERR(ctrl->data))
		return PTR_ERR(ctrl->data);

	ctrl->dir[0] = devm_platform_ioremap_resource(pdev, 1);
	if (IS_ERR(ctrl->dir[0]))
		return PTR_ERR(ctrl->dir[0]);

	ctrl->dir[1] = devm_platform_ioremap_resource(pdev, 2);
	if (IS_ERR(ctrl->dir[1]))
		return PTR_ERR(ctrl->dir[1]);

	ctrl->output = devm_platform_ioremap_resource(pdev, 3);
	if (IS_ERR(ctrl->output))
		return PTR_ERR(ctrl->output);

	err = bgpio_init(&ctrl->gc, dev, 4, ctrl->data, NULL,
			 NULL, NULL, NULL, 0);
	if (err) {
		dev_err(dev, "unable to init generic GPIO");
		return err;
	}

	if (device_property_read_u32(dev, "gpio_base", &gpio_base)) {
		pr_err("gpio_arioha probe - gpio_base could not be read from dts.");
	} else {
		ctrl->gc.base = gpio_base;
	}

#if IS_ENABLED(CONFIG_TCSUPPORT_VOIP_GPIO_INT)
	ctrl->status = devm_platform_ioremap_resource(pdev, 4);
	ctrl->edge = devm_platform_ioremap_resource(pdev, 5);
	device_property_read_u32(dev, "voip-int", &voip_int_pin);
	g_airoha_ctrl[gpio_base / AIROHA_GPIO_MAX] = ctrl;

	airoha_voip_interrupt_process(pdev);
#endif
	ctrl->gc.ngpio = AIROHA_GPIO_MAX;
	ctrl->gc.owner = THIS_MODULE;
	ctrl->gc.direction_output = airoha_dir_out;
	ctrl->gc.direction_input = airoha_dir_in;
	ctrl->gc.get_direction = airoha_get_dir;
#if IS_ENABLED(CONFIG_DEBUG_FS)
	ctrl->gc.dbg_show = airoha_gpio_dbg_show;
#endif
#if IS_ENABLED(CONFIG_GPIOLIB_AVM_EXTENSION)
	ctrl->gc.get_function = airoha_get_func;
	ctrl->gc.set_function = airoha_set_func;
#endif
	return devm_gpiochip_add_data(dev, &ctrl->gc, ctrl);
}

static const struct of_device_id airoha_gpio_of_match[] = {
	{ .compatible = "airoha,airoha-gpio" },
	{}
};
MODULE_DEVICE_TABLE(of, airoha_gpio_of_match);

static struct platform_driver airoha_gpio_driver = {
	.driver = {
		.name = "airoha-gpio",
		.of_match_table = airoha_gpio_of_match,
	},
	.probe = airoha_gpio_probe,
};
module_platform_driver(airoha_gpio_driver);

MODULE_DESCRIPTION("Airoha GPIO support");
MODULE_AUTHOR("John Crispin <john@phrozen.org>");
MODULE_LICENSE("GPL v2");
