/* SPDX-License-Identifier: GPL-2.0-or-later */

#ifndef AVM_NEW_REBOOT_STATUS_PLATFORM_IPQ_H
#define AVM_NEW_REBOOT_STATUS_PLATFORM_IPQ_H

#include "arch_arm.h"

#define MAILBOX_STRING_YEAR "2015"

#include <linux/version.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 5, 0) || !defined(CONFIG_ARCH_IPQ40XX)
#include "config_device_tree.h"
#else /* LINUX_VERSION_CODE < KERNEL_VERSION(4, 5, 0) && defined(CONFIG_ARCH_IPQ40xx) */
#include <linux/of.h>
#include <linux/of_reserved_mem.h>

#define AVM_REBOOT_STRING_LOCATION  0xa0001000
#define AVM_REBOOT_STRING_SIZE      512

/**
 */
static inline char *arch_get_mailbox(void)
{
	struct reserved_mem *rmem;
	struct device_node *np __maybe_unused;
	static char *mailbox;

	if (mailbox)
		return mailbox;

	//try to find the reserved entry for 'avm_reboot_string'
	np = of_find_node_by_name(NULL, "avm_reboot_string");
	rmem = of_reserved_mem_lookup(np);
	if (rmem) {
		mailbox = (char *)phys_to_virt(rmem->base);
		/*--- mailbox = rmem->base; ---*/
		/*--- pr_info("Found avm_reboot_string, setting mailbox to 0x%08x\n",(uint32_t) mailbox); ---*/
		return mailbox;
	}
	mailbox = (char *)AVM_REBOOT_STRING_LOCATION;
	pr_err("No reserved memory for avm_reboot_string found. Setting mailbox to fallback 0x%px\n",
	       mailbox);
	return mailbox;
}
#endif /* #if LINUX_VERSION_CODE >= KERNEL_VERSION(4, 5, 0) || !defined(CONFIG_ARCH_IPQ40XX) */
#endif
