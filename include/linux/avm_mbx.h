/* SPDX-License-Identifier: GPL-2.0+ */
#ifndef AVM_MBX_H
#define AVM_MBX_H
#include <linux/types.h>
#include <linux/list.h>

enum {
	AVM_MBX_ID_EVENT_TRIGGER,
	AVM_MBX_ID_EVENT_QUEUEADDR,
	AVM_MBX_ID_SHMEMADDR,
	AVM_MBX_ID_MAX,
};

struct avm_mbx_notifier;
typedef void (*avm_mbx_notifier_fn_t)(struct avm_mbx_notifier *notif,
				      const void *data, size_t len);

struct avm_mbx_notifier {
	int id;
	avm_mbx_notifier_fn_t func;
	struct list_head list;
};

int avm_mbx_register_notifier(struct avm_mbx_notifier *notif);
void avm_mbx_unregister_notifier(struct avm_mbx_notifier *notif);
int avm_mbx_send_notification(int id, const void *data, size_t len);

#endif
