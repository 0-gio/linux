/*
 * Realtek Semiconductor Corp.
 *
 * bsp/serial.c
 *     BSP serial port initialization
 *
 * Copyright 2006-2012 Tony Wu (tonywu@realtek.com)
 */

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/version.h>
#include <linux/serial.h>
#include <linux/serial_core.h>
#include <linux/serial_8250.h>
#include <linux/serial_reg.h>
#include <linux/tty.h>
#include <linux/irq.h>
#include <asm/io.h>
#include <asm/serial.h>
#include "bspchip.h"
#include <linux/serial_8250.h>
#include <linux/serial_core.h>

int __init plat_serial_init(void)
{
#ifdef CONFIG_SERIAL_8250
		struct uart_port s;
	
		memset(&s, 0, sizeof(s));
		
		s.type = PORT_16550A;

 		s.mapbase = BSP_UART_BASE;
 		s.membase = ioremap_nocache(s.mapbase, BSP_UART_PSIZE);

		s.irq = BSP_EXT_UART_IRQ;
		s.uartclk = SYSCLK - BAUDRATE * 24;
		s.flags = UPF_SKIP_TEST | UPF_LOW_LATENCY | UPF_SPD_CUST;
		s.iotype = UPIO_MEM;
		s.regshift = 2;
		s.fifosize = 1;
		s.custom_divisor = SYSCLK / (BAUDRATE * 16) - 1;
		
		/* Call early_serial_setup() here, to set up 8250 console driver */
		if (early_serial_setup(&s) != 0) {
		  panic("plat_serial_init: serial initialization failed!");
		}
#endif
	return 0;
}
device_initcall(plat_serial_init);
