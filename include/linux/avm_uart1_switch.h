/* SPDX-License-Identifier: GPL-2.0 */

#ifndef _AVM_UART_SWITCH_H
#define _AVM_UART_SWITCH_H

#include <linux/errno.h>

#define AVM_UART1_MODE_GPIO "gpio"
#define AVM_UART1_MODE_UART "uart"
#define AVM_UART1_MODE_PON1 "pon1"
#define AVM_UART1_MODE_VCODEC "vcodec"
#define AVM_UART1_MODE_TEP "tep"
#define AVM_UART1_MODE_QOS "qos"
#define AVM_UART1_MODE_PON0 "pon0"
#define AVM_UART1_MODE_GPHY "gphy"

#ifdef CONFIG_AVM_UART1_SWITCH
/**
 * avm_uart1_claim - claim and set the UART1 pin mode
 * @mode: one of the the defined modes
 *
 * This function blocks if another kernel user has currently claimed the UART1.
 *
 * Return: 0 on success, negative error otherwise.
 */
int avm_uart1_claim(const char *mode);

/**
 * avm_uart1_try_claim - try to claim and set the UART1 pin mode
 * @mode: one of the the defined modes
 *
 * Compared to avm_uart1_claim() this function doesn't block and return -EBUSY
 * if the UART1 is claimed by another kernel user.
 *
 * Return: 0 on success, negative error otherwise.
 */
int avm_uart1_try_claim(const char *mode);

/**
 * avm_uart1_release - release the UART1 claim
 */
void avm_uart1_release(void);
#else
static inline int avm_uart1_claim(const char *mode)
{
	return -ENOTSUP;
}
static int avm_uart1_try_claim(const char *mode)
{
	return -ENOTSUP;
}
static inline void avm_uart1_release(void) { }
#endif

#endif
