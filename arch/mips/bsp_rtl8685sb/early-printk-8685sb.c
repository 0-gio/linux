/*
 * Copyright 2006, Realtek Semiconductor Corp.
 *
 * arch/rlx/rlxocp/serial.c
 *     RLXOCP serial port initialization
 *
 * Tony Wu (tonywu@realtek.com.tw)
 * Nov. 07, 2006
 */

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/serial.h>
#include <linux/serial_core.h>
#include <linux/serial_8250.h>
#include <linux/string.h>
#include <asm/serial.h>
#include "bspchip.h"

int prom_putchar(char c)
{
   unsigned int busy_cnt = 0;
      
	#ifdef CONFIG_RTL867X_NETLOG
	netlog_emit_char(c);
	#endif

   do
   {
      /* Prevent Hanging */
      if (busy_cnt++ >= 30000)
      {
         /* Reset Tx FIFO */
         REG8(_UART_FCR) = BSP_TXRST | BSP_CHAR_TRIGGER_14;
         return 0;
      }
   } while ((REG8(_UART_LSR) & BSP_LSR_THRE) == BSP_TxCHAR_AVAIL);

   /* Send Character */
   REG8(_UART_THR) = c;

   return 1;
}


void  __init prom_console_init(void)
{
    /* pin mux contrl register n.21& n.20 for enabling GPIO_SELUART1&GPIO_SELUART1_CTRL*/
#ifdef CONFIG_USE_UART1
    REG32(BSP_MISC_CR_BASE) |= BSP_UART1_SEL;
#endif    

#if defined(CONFIG_USE_UART0) && defined(CONFIG_UART_NEW_ARCH)
    REG32(BSP_MISC_CR_BASE) &= ~(BSP_UART0_SEL | BSP_UART0_RTSCTS); 
    REG32(BSP_MISC_CR_BASE) |= (BSP_UART2_SEL | BSP_UART2_RTSCTS);
#endif

   /* 8 bits, 1 stop bit, no parity. */
   REG8(_UART_LCR) = BSP_CHAR_LEN_8 | BSP_ONE_STOP | BSP_PARITY_DISABLE;

   /* Reset/Enable the FIFO */
   REG8(_UART_FCR) = BSP_FCR_EN | BSP_RXRST | BSP_TXRST | BSP_CHAR_TRIGGER_14;

   /* Disable All Interrupts */
   REG8(_UART_IER) = 0x00000000;

   /* Enable Divisor Latch */
   REG8(_UART_LCR) |= BSP_DLAB;

   /* Set Divisor */
   REG8(_UART_DLL) = (BSP_SYSCLK / (BSP_BAUDRATE * 16) - 1) & 0x00FF;
   REG8(_UART_DLM) = ((BSP_SYSCLK / (BSP_BAUDRATE * 16) - 1) & 0xFF00) >> 8;

   /* Disable Divisor Latch */
   REG8(_UART_LCR) &= (~BSP_DLAB);
}

