// SPDX-License-Identifier: GPL-2.0+
#define pr_fmt(fmt) "avm_mbx: " fmt
#include <linux/slab.h>
#include <linux/seq_file.h>
#include <linux/debugfs.h>
#ifdef CONFIG_X86_PUMA7
#include <linux/hw_mailbox.h>
#include <linux/avalanche/puma7/puma7_npcpu_appcpu_defs.h>
#elif defined(CONFIG_ARCH_AVALANCHE)
#include <hw_mbox/hw_mbox_drv.h>
#include <puma7_npcpu_appcpu_defs.h>
#endif
#include <linux/avm_mbx.h>

#ifdef CONFIG_X86_PUMA7
#define HW_MBOX_MASTER_PEER_CPU HW_MBOX_MASTER_NP_CPU
#elif CONFIG_ARCH_AVALANCHE
#define HW_MBOX_MASTER_PEER_CPU HW_MBOX_MASTER_APP_CPU
#endif

struct avm_mbx_msg {
	__be32 id;
	__be32 len;
	__u8  data[0];
} __packed;

struct avm_mbx_reply_msg {
	__be32 retval;
} __packed;

static void avm_mbx_send_reply_code(int retval)
{
	struct avm_mbx_reply_msg reply;
	int ret;

	reply.retval = cpu_to_be32(retval);
	ret = hwMbox_sendReplyOpcode(HW_MBOX_MASTER_PEER_CPU,
			       (Uint8 *)&reply, sizeof(reply));
	if (ret)
		pr_err("Error sending reply opcode: %d\n", ret);
}

static int avm_mbx_hwmbox_status_to_errno(const hwMbox_opcodeMessage_t *hw_mbox_msg,
					  size_t msgsize)
{
	HW_MBOX_STATUS_e status;
	int default_error = -EIO;

	if (msgsize != sizeof(*hw_mbox_msg))
		return default_error;
	if (hw_mbox_msg->msgType != HW_MBOX_OPCODE_MESSAGE_TYPE_STATUS)
		return default_error;

	status = hw_mbox_msg->msgData.msgStatus.status;
	pr_debug("hw_mbox returned error code: %d\n", status);

	/* Just interpret those errors that are worth distinguishing for us */
	switch (status) {
	case HW_MBOX_STATUS_OK:
		return 0;
	case HW_MBOX_STATUS_DRIVER_NOT_INITIALIZED:
	case HW_MBOX_STATUS_PEER_NOT_INITIALIZED:
		/* hw_mbox not initialized (yet) */
		fallthrough;
	case HW_MBOX_STATUS_OPCODE_ERROR_INVALID_TAG:
		/* Peer avm_mbx not (yet) registered with hw_mbox */
		return -ENETDOWN;
	case HW_MBOX_STATUS_OPCODE_ERROR_INVALID_MESSAGE:
		return -EINVAL;
	default:
		return default_error;
	}
}

static int avm_mbx_xfer_msg(void *data, size_t size)
{
	struct avm_mbx_reply_msg *reply;
	int ret, reply_size;

	ret = hwMbox_sendOpcode(HW_MBOX_MASTER_PEER_CPU,
				NPCPU_APPCPU_HW_MBOX_TAG_AVM_MBX,
				data, size, size, &reply_size);
	if (ret == -1)
		return avm_mbx_hwmbox_status_to_errno(data, reply_size);
	if (ret)
		return ret;

	if (reply_size != sizeof(*reply)) {
		pr_err("Received invalid opcode reply\n");
		return -EBADE;
	}

	reply = data;
	return be32_to_cpu(reply->retval);
}

static DEFINE_MUTEX(avm_mbx_notifier_lock);
static LIST_HEAD(avm_mbx_notifier_head);

/**
 * avm_mbx_register_notifier - Register notifier for a reserved id.
 * @notif: Notifier to register
 *
 * Context: Process context.
 * Return: %0 on success, else a negative errno code.
 */
int avm_mbx_register_notifier(struct avm_mbx_notifier *notif)
{
	if (notif->id < 0 || notif->id >= AVM_MBX_ID_MAX)
		return -EINVAL;
	if (!notif->func)
		return -EINVAL;

	mutex_lock(&avm_mbx_notifier_lock);
	pr_debug("Registering callback %ps for event %d\n", notif->func, notif->id);
	list_add_tail(&notif->list, &avm_mbx_notifier_head);
	mutex_unlock(&avm_mbx_notifier_lock);
	return 0;
}

/**
 * avm_mbx_unregister_notifier - Unregister notifier
 * @notif: Notifier to unregister
 *
 * Context: Process context.
 */
void avm_mbx_unregister_notifier(struct avm_mbx_notifier *notif)
{
	mutex_lock(&avm_mbx_notifier_lock);
	pr_debug("Unregistering callback %ps for event %u\n", notif->func, notif->id);
	list_del(&notif->list);
	mutex_unlock(&avm_mbx_notifier_lock);
}

static int avm_mbx_dispatch_notification(int id, const void *data, size_t len)
{
	struct avm_mbx_notifier *notif;
	int ret = -ENOTCONN;

	mutex_lock(&avm_mbx_notifier_lock);
	list_for_each_entry(notif, &avm_mbx_notifier_head, list) {
		if (notif->id == id) {
			pr_debug("Dispatching event %d to callback %ps\n",
				 id, notif->func);
			notif->func(notif, data, len);

			ret = 0;
		}
	}
	mutex_unlock(&avm_mbx_notifier_lock);
	if (ret)
		pr_debug("Could not dispatch event %d: %d\n", id, ret);
	return ret;
}

static int avm_mbx_receive_notification(hw_mbox_Masters_e commander,
					Uint8 *data, Uint32 datasiz,
					Uint32 *token)
{
	struct avm_mbx_msg *msg;
	int id, reply_code;
	size_t len;

	if (datasiz < sizeof(*msg))
		goto bad_msg;

	msg = (struct avm_mbx_msg *)data;
	id  = be32_to_cpu(msg->id);
	len = be32_to_cpu(msg->len);

	if (datasiz < struct_size(msg, data, len))
		goto bad_msg;

	reply_code = avm_mbx_dispatch_notification(id, msg->data, len);
	avm_mbx_send_reply_code(reply_code);
	return 0;
bad_msg:
	pr_err("Dropping notifier call with invalid data\n");
	*token = HW_MBOX_STATUS_OPCODE_ERROR_INVALID_MESSAGE;
	return -1;
}

/**
 * avm_mbx_send_notification - Send a notification to the peer cpu.
 * @id: Reserved identifier for the notifier.
 * @data: Arbitrary payload data.
 * @len: Size of the payload data, in bytes.
 *
 * Context: Process context.
 * Return: %0 on success, else a negative errno code. In particular,
 * %-ENETDOWN if the peer avm_mbx is not reachable, and %-ENOTCONN if the
 * peer has no notifier registered for the requested id.
 */
int avm_mbx_send_notification(int id, const void *data, size_t len)
{
	struct avm_mbx_msg *msg;
	size_t msgsiz;
	int ret;

	if (id < 0 || id >= AVM_MBX_ID_MAX)
		return -EINVAL;

	msgsiz = struct_size(msg, data, len);
	msg = kmalloc(msgsiz, GFP_KERNEL);
	if (!msg) {
		ret = -ENOMEM;
		goto out;
	}

	msg->id  = cpu_to_be32(id);
	msg->len = cpu_to_be32(len);
	if (data)
		memcpy(msg->data, data, len);

	ret = avm_mbx_xfer_msg(msg, msgsiz);
	kfree(msg);
out:
	if (ret)
		pr_debug("Error sending event %d to peer: %d\n", id, ret);

	return ret;
}

static int avm_mbx_notifiers_show(struct seq_file *seq, void *data)
{
	struct avm_mbx_notifier *notif;

	mutex_lock(&avm_mbx_notifier_lock);
	seq_printf(seq, "%2s %s\n", "id", "notifier");
	list_for_each_entry(notif, &avm_mbx_notifier_head, list)
		seq_printf(seq, "%2d %ps\n", notif->id, notif->func);
	mutex_unlock(&avm_mbx_notifier_lock);
	return 0;
}
DEFINE_SHOW_ATTRIBUTE(avm_mbx_notifiers);

static int __init avm_mbx_init(void)
{
	int ret;

	debugfs_create_file("avm_mbx_notifiers", 0400, NULL, NULL,
			    &avm_mbx_notifiers_fops);

	ret = hwMbox_registerRecvOpcode(HW_MBOX_MASTER_PEER_CPU,
					avm_mbx_receive_notification,
					NPCPU_APPCPU_HW_MBOX_TAG_AVM_MBX, 0);
	if (ret)
		pr_err("Error registering mailbox opcode: %d\n", ret);
	else
		pr_devel("Registered avm_mbx receiver opcode with tag %u\n",
			 NPCPU_APPCPU_HW_MBOX_TAG_AVM_MBX);
	return ret;
}
rootfs_initcall(avm_mbx_init);
