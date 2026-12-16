// SPDX-License-Identifier: GPL-2.0+
/* Copyright (C) 2022 AVM GmbH <fritzbox_info@avm.de> */

#define pr_fmt(fmt) "mrpc reboot_status server: " fmt
#include <linux/mrpc.h>
#include <asm/byteorder.h>
#include <avm/enh/reboot_status.h>
#include "avm_reboot_status.h"

static struct mrpc_server *server;

static int mrpc_avm_set_reboot_status(void *arg, ssize_t arglen,
				      void *reply, ssize_t replen)
{
	enum _avm_reset_status status;
	__be32 *status_be = arg;

	BUG_ON(arglen != sizeof(__be32));
	status = be32_to_cpu(*status_be);

	pr_notice("Reboot status signalled from remote: %d\n", status);
	avm_set_reset_status(status);

	return 0;
}

static struct mrpc_procinfo avm_reboot_status_server_procs[] = {
	MRPC_PROCINFO_ENTRY(MRPC_AVM_SET_REBOOT_STATUS,
			    mrpc_avm_set_reboot_status,
			    sizeof(__be32), 0),
};

static int __init avm_reboot_status_server_init(void)
{
	server = mrpc_server_register(
		MRPC_RESERVED_ID_AVM_REBOOT_STATUS,
		"AVM reboot_status server",
		avm_reboot_status_server_procs,
		ARRAY_SIZE(avm_reboot_status_server_procs));
	if (!server)
		return -ENODEV;

	return 0;
}
module_init(avm_reboot_status_server_init);
