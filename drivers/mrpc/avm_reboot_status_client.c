// SPDX-License-Identifier: GPL-2.0+
/* Copyright (C) 2024 AVM GmbH <fritzbox_info@avm.de> */

#define pr_fmt(fmt) "mrpc reboot_status client: " fmt
#include <linux/mrpc/mrpc.h>
#include <avm/enh/reboot_status.h>
#include <asm/byteorder.h>
#include <linux/workqueue.h>
#include <linux/slab.h>
#include "avm_reboot_status.h"


static struct mrpc_client *client;

static int mrpc_avm_set_reboot_status(enum _avm_reset_status status)
{
	__be32 status_be;
	int ret, errcode;

	status_be = cpu_to_be32(status);
	errcode = 0;
	ret = mrpc_call(client, MRPC_AVM_SET_REBOOT_STATUS,
			&status_be, sizeof(status_be), NULL, 0, 0, &errcode);
	if (ret) {
		pr_err("mrpc call failed: %d (errcode=%d)\n", ret, errcode);

		/* Don't pass on mrpc internal error codes */
		if (ret > 0)
			ret = -EIO;
	}
	return ret;
}

static int __init mrpc_avm_reboot_status_init(void)
{
	client = mrpc_client_register(MRPC_RESERVED_ID_AVM_REBOOT_STATUS,
				      "AVM reboot_status client");
	if (!client)
		return -ENODEV;

	return 0;
}
late_initcall(mrpc_avm_reboot_status_init);

struct avm_reboot_status_work {
	struct work_struct work;
	enum _avm_reset_status status;
};

static void mrpc_avm_set_reboot_status_workfunc(struct work_struct *work)
{
	struct avm_reboot_status_work *rswork =
		container_of(work, struct avm_reboot_status_work, work);

	mrpc_avm_set_reboot_status(rswork->status);
	kfree(rswork);
}

void avm_pltfm_reboot_status_notify(enum _avm_reset_status status)
{
	struct avm_reboot_status_work *rswork;

	/*
	 * If a panic is pending, we can't do anything.  At least, the atomp7
	 * will learn about the panic when the panic log is written.
	 * If we're in nmi context on armp7 here, a panic *should* be pending,
	 * but since queue_work is not nmi-safe, we better be safe than sorry...
	 */
	if (oops_in_progress || in_nmi())
		return;

	/*
	 * Provisional states are not worth forwarding, and calls could
	 * race with a later call about a final state.  We confine to the
	 * latter, so we don't have to care about being reentrant.
	 */
	if (avm_reset_status_is_provisional(status))
		return;

	rswork = kmalloc(sizeof(*rswork), GFP_ATOMIC);
	if (!rswork)
		return;

	INIT_WORK(&rswork->work, mrpc_avm_set_reboot_status_workfunc);
	rswork->status = status;
	queue_work(system_highpri_wq, &rswork->work);
}
