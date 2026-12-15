// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/*
 *	Serial driver for TC3162 SoC
 */
#include <linux/clk.h>
#include <linux/device.h>
#include <linux/io.h>
#include <linux/module.h>
#include <linux/serial_8250.h>
#include <linux/serial_reg.h>
#include <linux/tty_flip.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/of_gpio.h>
#include <linux/of_irq.h>
#include <linux/delay.h>
#include <linux/pm_runtime.h>
#include <linux/console.h>
#include <linux/pm_qos.h>
#include <linux/pm_wakeirq.h>
#include <linux/dma-mapping.h>
#include <linux/of_address.h>

#include "8250.h"
#include <asm/tc3162/tc3162.h>

/**
 * m.bahr@avm.de: no fine solution: but compile it warning-free:
 */
#undef UART_LCR
#undef UART_FCR
#undef UART_MCR
#undef UART_IER
#undef UART_CFLAG_DEBUG

#include <modules/serial/ecnt_uart1.h>
#include <modules/scu/ecnt_scu.h>

#define UART_BAUDRATE_MIN 110
#define UART_BAUDRATE 9600

int UART_IOMUX[4] = { 3, 5, 7, 8 };
#define GPIO_UART(s) UART_IOMUX[s - 1] | 0x00030000
#define GPIO_CTSRTS(s) (UART_IOMUX[s - 1] + 1) | 0x00030000

struct arht8250_serial_info {
	struct clk *clk;
	int line;
	int hs; // high speed
};

static unsigned long arht_get_uclk(unsigned int baud, int is_hs)
{
	unsigned long uclk_20M = 0;
	int uart_br = (UART_BRDH_20M << 8 | UART_BRDL_20M);

	uclk_20M = (baud * UART_XYD_Y * uart_br * 16) / (UART_CRYSTAL_CLK_20M / UART_CRYSTAL_CLK_DIV);

#if IS_ENABLED(CONFIG_TCSUPPORT_HIGH_SPEED_UART)
	if (is_hs) {
		int XYD_Y = baud <= 115200 ? UART_XYD_Y : UART_XYD_Y_HIGH_SPEED;

		uclk_20M = (baud / 100 * XYD_Y * uart_br * 8 / (UART_CRYSTAL_CLK_20M / UART_CRYSTAL_CLK_DIV_HIGH_SPEED) * 100);
	}
#endif

	return uclk_20M;
}

static void arht8250_set_termios(struct uart_port *port, struct ktermios *termios, struct ktermios *old)
{
	unsigned int baud = 0, baud_max = 115200;
	unsigned long div_x = 0, div_y = 0, word = 0;
	struct arht8250_serial_info *info = port->private_data;

	serial8250_do_set_termios(port, termios, old);

#if IS_ENABLED(CONFIG_TCSUPPORT_HIGH_SPEED_UART)
	if (info->hs == 1)
		baud_max = 921600;
#endif
	baud = uart_get_baud_rate(port, termios, old, UART_BAUDRATE_MIN, baud_max);
	div_y = UART_XYD_Y;
	div_x = arht_get_uclk(baud, 0);

#if IS_ENABLED(CONFIG_TCSUPPORT_HIGH_SPEED_UART)
	if (info->hs) {
		if (baud > 115200)
			div_y = UART_XYD_Y_HIGH_SPEED;
		div_x = arht_get_uclk(baud, 1);
	}
#endif

	word = (div_x << 16) | div_y;
	termios->c_cflag |= CREAD;
	serial_port_out(port, CR_UART2_XYD, word);
}

static int arht8250_serial_setup(struct platform_device *pdev,
				 struct uart_port *port,
				 struct arht8250_serial_info *info)
{
	struct resource resource;
	struct device_node *np = pdev->dev.of_node;
	int ret, prop, irq, clk;

	pm_runtime_enable(&pdev->dev);
	pm_runtime_get_sync(&pdev->dev);

	if (of_property_read_u32(np, "high-speed", &prop) == 0)
		info->hs = prop;

	if (of_property_read_u32(np, "clock-frequency", &clk)) {
		/* Get clk rate through clk driver if present */
		info->clk = devm_clk_get(&pdev->dev, NULL);
		if (IS_ERR(info->clk)) {
			ret = PTR_ERR(info->clk);
			if (ret != -EPROBE_DEFER)
				dev_warn(&pdev->dev,
					 "failed to get clock: %d\n", ret);
			goto err_pmruntime;
		}
		ret = clk_prepare_enable(info->clk);
		if (ret < 0)
			goto err_pmruntime;
		clk = clk_get_rate(info->clk);
	}

	ret = of_address_to_resource(np, 0, &resource);
	if (ret) {
		dev_warn(&pdev->dev, "invalid address\n");
		goto err_unprepare;
	}

	port->flags = UPF_SHARE_IRQ | UPF_BOOT_AUTOCONF | UPF_FIXED_PORT | UPF_FIXED_TYPE;

	port->mapbase = resource.start;
	port->mapsize = resource_size(&resource);

	port->iotype = UPIO_MEM32;
	port->flags |= UPF_IOREMAP;

	port->fifosize = 1;

#if IS_ENABLED(CONFIG_TCSUPPORT_HIGH_SPEED_UART)
	if (info->hs == 1) {
		port->fifosize = 128;
	}
#endif

	/* Check for registers offset within the devices address range */
	if (of_property_read_u32(np, "reg-shift", &prop) == 0)
		port->regshift = prop;

	ret = of_alias_get_id(np, "serial");
	if (ret >= 0)
		port->line = ret;

	irq = of_irq_get(np, 0);
	if (irq < 0) {
		if (irq == -EPROBE_DEFER) {
			ret = -EPROBE_DEFER;
			goto err_unprepare;
		}
		irq = 0;
	}
	port->irq = irq;
	port->type = PORT_8250;
	port->uartclk = clk;

	return 0;

err_unprepare:
	clk_disable_unprepare(info->clk);
err_pmruntime:
	pm_runtime_put_sync(&pdev->dev);
	pm_runtime_disable(&pdev->dev);
	return ret;
}

static int arht8250_probe(struct platform_device *pdev)
{
	struct uart_8250_port uart;
	struct arht8250_serial_info *info;
	int ret;

	info = kzalloc(sizeof(*info), GFP_KERNEL);
	if (info == NULL)
		return -ENOMEM;

	memset(&uart, 0, sizeof(uart));
	memset(info, 0, sizeof(*info));
	ret = arht8250_serial_setup(pdev, &uart.port, info);
	if (ret)
		goto err_free;

	uart.port.set_termios = arht8250_set_termios;
	uart.port.private_data = info;

	ret = serial8250_register_8250_port(&uart);
	if (ret < 0)
		goto err_dispose;

	info->line = ret;
	/* avm: setting function-mode for uart-pins (required by the piglet-driver)
	 * the param info->line -> 'serial' in device-tree decide what uart should be muxed
	 */
	SET_IOMUX_CTRL_BIT(GPIO_UART(info->line), 1);
	platform_set_drvdata(pdev, info);

	return 0;

err_dispose:
	irq_dispose_mapping(uart.port.irq);
	pm_runtime_put_sync(&pdev->dev);
	pm_runtime_disable(&pdev->dev);

err_free:
	kfree(info);

	return ret;
}

static int arht8250_remove(struct platform_device *pdev)
{
	struct arht8250_serial_info *info = platform_get_drvdata(pdev);

	serial8250_unregister_port(info->line);

	return 0;
}

static const struct of_device_id arht8250_of_match[] = {
	{ .compatible = "airoha,arht-uart2" },
	{ /* Sentinel */ }
};
MODULE_DEVICE_TABLE(of, arht8250_of_match);

static struct platform_driver arht_uart_driver = {
	.probe = arht8250_probe,
	.remove = arht8250_remove,
	.driver = {
		.name = "arht-uart2",
		.of_match_table = arht8250_of_match,
	},
};
module_platform_driver(arht_uart_driver);
MODULE_DESCRIPTION("ARHT UART Driver");
