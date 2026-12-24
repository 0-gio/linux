/*------------------------------------------------------------------------------------------*\
 *
 *   Copyright (C) 2013 AVM GmbH <fritzbox_info@avm.de>
 *
 *   This program is free software; you can redistribute it and/or modify
 *   it under the terms of the GNU General Public License as published by
 *   the Free Software Foundation; either version 2 of the License, or
 *   (at your option) any later version.
 *
 *   This program is distributed in the hope that it will be useful,
 *   but WITHOUT ANY WARRANTY; without even the implied warranty of
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *   GNU General Public License for more details.
 *
 *   You should have received a copy of the GNU General Public License
 *   along with this program; if not, write to the Free Software
 *   Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*------------------------------------------------------------------------------------------*/
/*
 * avm_event_node_puma6.c
 *
 *  Created on: 06.08.2013
 *      Author: tklaassen
 */

#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/semaphore.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/poll.h>
#include <linux/vmalloc.h>
#include <linux/workqueue.h>
#include <linux/dma-mapping.h>
#include <linux/jiffies.h>
#include <asm/cacheflush.h>
#include <linux/kthread.h>

#if defined(CONFIG_ARCH_GEN3)
#include <linux/ce_mailbox.h>
#else
#include <arch-avalanche/puma6/arm_atom_mbx.h>
#endif

/*--- #include <linux/avm_event.h> ---*/
#define AVM_EVENT_INTERNAL
//#undef DEBUG_SAMMEL
/*--- #define AVM_EVENT_DEBUG ---*/
#include <linux/avm_event.h>
#include <asm/atomic.h>
#include "avm_sammel.h"
#include "avm_event.h"
#include "avm_dist_event/avm_dist_event_endian.h"
#include "avm_dist_event/avm_dist_event_gen_types.h"

#define EVENT_MSG_SIZE      512
#define EVENT_QUEUE_LEN     16

#if 0
#define EVENT_TYPE_PING             0x01
#define EVENT_TYPE_SRC_REGISTER     0x02
#define EVENT_TYPE_SRC_UNREGISTER   0x03
#define EVENT_TYPE_SRC_TRIGGER      0x04
#define EVENT_TYPE_SNK_REGISTER     0x05
#define EVENT_TYPE_SNK_UNREGISTER   0x06
#define EVENT_TYPE_SNK_TRIGGER      0x07
#define EVENT_TYPE_MASK             0xFFFF
#define EVENT_TYPE(x)               ((x) & EVENT_TYPE_MASK)
#endif

#define EVENT_REPLY_NONE            0x00
#define EVENT_REPLY_SUCCESS         0x01
#define EVENT_REPLY_FAIL            0x02
#define EVENT_REPLY_ERROR           0x03

#define TIMEOUT (5 * HZ)
#define ARM_MEM_OFFSET              0x40000000

#if 0
struct event_msg_buff {
    __be32 type;
    __be32 nonce;
    __be32 result;
    __be64 id_mask;
    __be32 data_len;
    uint8_t data[EVENT_MSG_SIZE];
} __attribute__((packed));
#endif

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct event_queue {
    volatile __be32 queue_len;
    volatile __be32 write_curr;
    volatile __be32 read_curr;
    volatile struct avm_dist_event_message buff[EVENT_QUEUE_LEN];
} __attribute__((packed));

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct node_queue_data {
    unsigned int queue_len;
    struct resource *io_region;
    dma_addr_t phys_base;
    spinlock_t lock;
    volatile struct event_queue *queue;
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct sync_result {
    struct list_head list;
    unsigned int nonce;
    struct avm_dist_event_message *msg;
    volatile int result;
    volatile int completed;
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum node_state {
    NODE_ERROR = 0,
    NODE_INIT,
    NODE_ADDR_SENT,
    NODE_ADDR_RCVD,
    NODE_PING_SENT,
    NODE_PING_RCVD,
    NODE_RUNNING,
    NODE_STALLED,
    NODE_SHUTDOWN,
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct node_data {
    struct _avm_event_node ops;
    enum node_state state;
    atomic_t nonce;
    struct list_head wait_list;
    wait_queue_head_t sync_queue;
    spinlock_t list_lock;
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct _event_node_ctrl {
    struct node_data node;
    struct node_queue_data send_queue, recv_queue;
    struct task_struct *thread_pid;
    wait_queue_head_t wait_queue;
    volatile unsigned int trigger;
} event_node_ctrl;

static void event_node_trigger(struct _event_node_ctrl *pctrl);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int setup_sendqueue(struct node_queue_data *psend_queue) {
    psend_queue->queue = dma_alloc_coherent(NULL,
                                  sizeof(struct event_queue),
                                  &(psend_queue->phys_base),
                                  GFP_KERNEL);


    if(psend_queue->queue == NULL){
        DEB_ERR("[%s] Unable to allocate send queue.\n", __func__);

        return -ENOMEM;
    }

    DEB_TRACE("[%s] virt: %p phys: %08x\n", __func__, psend_queue->queue, psend_queue->phys_base);
    DEB_TRACE("[%s] queue: %p queue.buff[0]: %p\n", __func__, psend_queue->queue, &(psend_queue->queue->buff[0]));

    spin_lock_init(&psend_queue->lock);
    psend_queue->queue->queue_len = cpu_to_be32(EVENT_QUEUE_LEN);
    psend_queue->queue->write_curr = 0;
    psend_queue->queue->read_curr = 0;
    mb();

#if 0
    DEB_ERR("[%s] sizeof(struct avm_dist_event_message): 0x%x\n", __func__, sizeof(struct avm_dist_event_message));
    DEB_ERR("[%s] sizeof(foo): 0x%x\n", __func__, sizeof(foo));
    DEB_ERR("[%s] offset(foo.type): 0x%x\n", __func__, __builtin_offsetof(struct avm_dist_event_message, type));
    DEB_ERR("[%s] sizeof(foo.type): 0x%x\n", __func__, sizeof(foo.type));
    DEB_ERR("[%s] offset(foo.message): 0x%x\n", __func__, __builtin_offsetof(struct avm_dist_event_message, message));
    DEB_ERR("[%s] sizeof(foo.message): 0x%x\n", __func__, sizeof(foo.message));
    DEB_ERR("[%s] offset(foo.message.sink_trigger.data): 0x%x\n", __func__, __builtin_offsetof(struct avm_dist_event_sink_trigger, data));
    DEB_ERR("[%s] offset(foo.message.sink_trigger.data.data): 0x%x\n", __func__, __builtin_offsetof(struct avm_dist_event_data, data));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.pm_info_stat): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.pm_info_stat));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.cpmac): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.cpmac));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.cpu_idle): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.cpu_idle));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.led_info): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.led_info));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.led_status): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.led_status));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.pm_info_stat): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.pm_info_stat));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.powermanagement_status): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.powermanagment_status));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.push_button): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.push_button));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.telefonprofile): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.telefonprofile));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.temperature): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.temperature));
    DEB_ERR("[%s] sizeof(foo.message.sink_trigger.data.data.unserialised): 0x%x\n", __func__, sizeof(foo.message.sink_trigger.data.data.unserialised));

    DEB_ERR("[%s] dma_get_cache_alignment(): 0x%x\n", __func__, dma_get_cache_alignment());
#endif

    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void free_sendqueue(struct node_queue_data *psend_queue) {
    if(psend_queue->queue != NULL){
        dma_free_coherent(NULL, sizeof(struct event_queue), (void *) psend_queue->queue , psend_queue->phys_base);
        psend_queue->queue = NULL;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int setup_recvqueue(uint32_t queue_addr, struct node_queue_data *precv_queue) {
    resource_size_t size;

    size = sizeof(struct event_queue);// + EVENT_QUEUE_LEN * sizeof(struct avm_dist_event_message);

    precv_queue->io_region = request_mem_region((resource_size_t) queue_addr, size, "EventNodeQueue");
    if(precv_queue->io_region == NULL){
        DEB_ERR("[%s] Unable to request_mem_region\n", __func__);
        return -EFAULT;
    }
    precv_queue->phys_base = (dma_addr_t) queue_addr;
    precv_queue->queue = (struct event_queue *) ioremap_nocache(queue_addr, size);

    DEB_TRACE("[%s] virt: %p phys: %08x\n", __func__, precv_queue->queue, queue_addr);
    DEB_TRACE("[%s] queue: %p queue.buff[0]: %p\n", __func__, precv_queue->queue, &(precv_queue->queue->buff[0]));

    if(precv_queue->queue == NULL){
        DEB_ERR("[%s] Unable to set up receive queue.\n", __func__);
        return -EINVAL;
    }

    if(EVENT_QUEUE_LEN != be32_to_cpu(precv_queue->queue->queue_len)){
        DEB_ERR("[%s] Queue size mismatch. Expected: 0x%x, found: 0x%x\n", __func__, EVENT_QUEUE_LEN, be32_to_cpu(precv_queue->queue->queue_len));
        return -EINVAL;
    }
    spin_lock_init(&precv_queue->lock);
    precv_queue->queue_len = EVENT_QUEUE_LEN;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void free_recvqueue(struct node_queue_data *precv_queue) {
    if(precv_queue->queue != NULL){
        iounmap(precv_queue->io_region);
        release_mem_region((unsigned long) precv_queue->phys_base, sizeof(struct event_queue));
        precv_queue->queue = NULL;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void dump_msg(struct avm_dist_event_message *msg) {
    DEB_ERR("[%s] Message Dump:\n", __func__);
    DEB_ERR("[%s] magic:    0x%08x\n", __func__, msg->magic);
    DEB_ERR("[%s] nonce:    0x%08x\n", __func__, msg->nonce);
    DEB_ERR("[%s] flags:    0x%08x\n", __func__, msg->flags);
    DEB_ERR("[%s] result:   0x%08x\n", __func__, msg->result);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int send_data(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    uint32_t write_curr, read_curr, queue_len;
    unsigned long flags;
    struct node_queue_data *psend_queue = &pctrl->send_queue;
    struct node_queue_data *precv_queue = &pctrl->recv_queue;

    if(pctrl->node.state < NODE_ADDR_RCVD){
        return -ENODEV;
    }
    if(msg == NULL){
       return -EINVAL;
    }

#if 0
    dump_msg(msg);
#endif

    spin_lock_irqsave(&psend_queue->lock, flags);
    mb();

#if 0
    DEB_TRACE("[%s] pre:\n", __func__);
    DEB_TRACE("[%s] sendq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(psend_queue->queue->read_curr), be32_to_cpu(psend_queue->queue->write_curr));
    DEB_TRACE("[%s] recvq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(precv_queue->queue->read_curr), be32_to_cpu(precv_queue->queue->write_curr));
#endif

#if defined(CONFIG_ARCH_GEN3)
    clflush_cache_range((void *) psend_queue->queue, sizeof(struct event_queue));
    clflush_cache_range((void *) precv_queue->queue, sizeof(struct event_queue));
#else
    consistent_sync((void *) psend_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
    consistent_sync((void *) precv_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
#endif

    read_curr = be32_to_cpu(precv_queue->queue->read_curr);
    write_curr = be32_to_cpu(psend_queue->queue->write_curr);
    queue_len = be32_to_cpu(psend_queue->queue->queue_len);

    if(read_curr != ((write_curr + 1) % queue_len)){
        ++write_curr;
        write_curr %= queue_len;

        memcpy_toio(&(psend_queue->queue->buff[write_curr]), msg, sizeof(struct avm_dist_event_message));
        mb();
        psend_queue->queue->write_curr = cpu_to_be32(write_curr);

#if defined(CONFIG_ARCH_GEN3)
        clflush_cache_range((void *) psend_queue->queue, sizeof(struct event_queue));
        clflush_cache_range((void *) precv_queue->queue, sizeof(struct event_queue));
#else
        consistent_sync((void *) psend_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
        consistent_sync((void *) precv_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
#endif

        mb();
    }
#if defined(CONFIG_ARCH_GEN3)
    npcpu_appcpu_mbx_trigger_avm_event(); /*---  trigger ARM-MBOX-IRQ ---*/
#else/*--- #if defined(CONFIG_ARCH_GEN3) ---*/
    arm_atom_mbx_trigger_avm_event(); /*---  trigger ATOM-MBOX-IRQ ---*/
#endif/*--- #else ---*//*--- #if defined(CONFIG_ARCH_GEN3) ---*/
    spin_unlock_irqrestore(&psend_queue->lock, flags);

#if 0
    DEB_TRACE("[%s] slot 0x%x, nonce 0x%x flags: 0x%08x\n", __func__, write_curr, be32_to_cpu(msg->nonce), be32_to_cpu(msg->flags));

    DEB_TRACE("[%s] post:\n", __func__);
    DEB_TRACE("[%s] sendq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(psend_queue->queue->read_curr), be32_to_cpu(psend_queue->queue->write_curr));
    DEB_TRACE("[%s] recvq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(precv_queue->queue->read_curr), be32_to_cpu(precv_queue->queue->write_curr));
#endif

    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int receive_data(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    uint32_t write_curr, read_curr, queue_len;
    unsigned long flags;
    int result;
    struct node_queue_data *psend_queue = &pctrl->send_queue;
    struct node_queue_data *precv_queue = &pctrl->recv_queue;

//    DEB_TRACE("[%s] called.\n", __func__);

    if(pctrl->node.state < NODE_ADDR_RCVD){
        return -ENODEV;
    }

    if(msg == NULL){
        return -EINVAL;
    }

    mb();

#if 0
    DEB_TRACE("[%s] pre:\n", __func__);
    DEB_TRACE("[%s] sendq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(psend_queue->queue->read_curr), be32_to_cpu(psend_queue->queue->write_curr));
    DEB_TRACE("[%s] recvq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(precv_queue->queue->read_curr), be32_to_cpu(precv_queue->queue->write_curr));
#endif

    spin_lock_irqsave(&psend_queue->lock, flags);

#if defined(CONFIG_ARCH_GEN3)
        clflush_cache_range((void *) psend_queue->queue, sizeof(struct event_queue));
        clflush_cache_range((void *) precv_queue->queue, sizeof(struct event_queue));
#else
        consistent_sync((void *) psend_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
        consistent_sync((void *) precv_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
#endif

    read_curr = be32_to_cpu(psend_queue->queue->read_curr);
    write_curr = be32_to_cpu(precv_queue->queue->write_curr);
    queue_len = be32_to_cpu(precv_queue->queue->queue_len);

    if(read_curr != write_curr){
        ++read_curr;
        read_curr %= queue_len;

        memcpy_fromio(msg, &(precv_queue->queue->buff[read_curr]), sizeof(struct avm_dist_event_message));
        mb();

        psend_queue->queue->read_curr = cpu_to_be32(read_curr);

#if defined(CONFIG_ARCH_GEN3)
        clflush_cache_range((void *) psend_queue->queue, sizeof(struct event_queue));
#else
        consistent_sync((void *) psend_queue->queue, sizeof(struct event_queue), DMA_BIDIRECTIONAL);
#endif
        mb();

        result = 0;
    } else {
        result = -EAGAIN;
    }

    spin_unlock_irqrestore(&psend_queue->lock, flags);

#if 0
    if(result == 0){
        DEB_TRACE("[%s] slot 0x%x, nonce 0x%x flags: 0x%08x\n", __func__, read_curr, be32_to_cpu(msg->nonce), be32_to_cpu(msg->flags));
    }

    DEB_TRACE("[%s] post:\n", __func__);
    DEB_TRACE("[%s] sendq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(psend_queue->queue->read_curr), be32_to_cpu(psend_queue->queue->write_curr));
    DEB_TRACE("[%s] recvq: read: 0x%x write: 0x%x\n", __func__, be32_to_cpu(precv_queue->queue->read_curr), be32_to_cpu(precv_queue->queue->write_curr));
#endif

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int send_msg(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    struct avm_dist_event_message tmp_buff;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);

    msg->magic = 42;
    convert_fromMachine_toBigEndian(sizeof(struct avm_dist_event_message),
                                             convert_message_struct_avm_dist_event_message,
                                             (unsigned char *) msg,
                                             (unsigned char *) &tmp_buff,
                                             0);

    result = send_data(&tmp_buff, pctrl);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int send_msg_sync(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    struct sync_result *sync_data;
    int result;
    unsigned long flags;
    struct node_data *pnode = &pctrl->node;
    DEB_TRACE("[%s] called.\n", __func__);

    might_sleep();

    sync_data = (struct sync_result *) kzalloc(sizeof(struct sync_result), GFP_KERNEL);
    if(sync_data == NULL){
        return -ENOMEM;
    }

    result = send_msg(msg, pctrl);
    if(result != 0){
        kfree(sync_data);
        return result;
    }

    INIT_LIST_HEAD(&(sync_data->list));
    sync_data->nonce = msg->nonce;
    sync_data->msg = msg;

    spin_lock_irqsave(&pnode->list_lock, flags);
    list_add(&(sync_data->list), &pnode->wait_list);
    spin_unlock_irqrestore(&pnode->list_lock, flags);

    wmb();

    result = wait_event_interruptible_timeout(pnode->sync_queue, sync_data->completed, TIMEOUT);
    if(result <= 0){
        // interrupted by signal or timeout
        DEB_TRACE("[%s] Sync call interrupted or timed out\n", __func__);
        result = -EINTR;
    } else {
        DEB_TRACE("[%s] Sync call returned\n", __func__);
        result = sync_data->result;
    }

    spin_lock_irqsave(&pnode->list_lock, flags);
    list_del(&(sync_data->list));
    spin_unlock_irqrestore(&pnode->list_lock, flags);
    kfree(sync_data);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct avm_dist_event_message *recv_msg(struct _event_node_ctrl *pctrl) {
    struct avm_dist_event_message *new_buff, tmp_buff;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);

    new_buff = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(new_buff == NULL){
        return NULL;
    }

    result = receive_data(&tmp_buff, pctrl);
    if(result != 0){
        kfree(new_buff);
        return NULL;
    }

    if(tmp_buff.magic != 42 && tmp_buff.magic != be32_to_cpu(42)){
        printk(KERN_ERR "[%s] invalid message struct received. magic: 0x%x\n", __func__, tmp_buff.magic);
        dump_msg(&tmp_buff);
        kfree(new_buff);
        return NULL;
    }

    result = convert_fromBigEndian_toMachine(sizeof(struct avm_dist_event_message),
                                             convert_message_struct_avm_dist_event_message,
                                             (unsigned char *) &tmp_buff,
                                             (unsigned char *) new_buff,
                                             0);

#if 0
    // any way to check if conversion was successful?
    if(result != sizeof(struct avm_dist_event_message)){
        kfree(new_buff);
        new_buff =  NULL;
    }
#endif

    return new_buff;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_reply(struct avm_dist_event_message *msg, struct node_data *pnode) {
    unsigned long flags;
    struct sync_result *sync_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(msg->flags == EVENT_REPLY_NONE){
        DEB_WARN("[%s] Message is not a reply!\n", __func__);
        dump_msg(msg);
        return -EIO;
    }

    spin_lock_irqsave(&pnode->list_lock, flags);
    list_for_each_entry(sync_data, &(pnode->wait_list), list){
        if(sync_data->nonce == msg->nonce){
            break;
        }
    }
    spin_unlock_irqrestore(&pnode->list_lock, flags);

    if(&(sync_data->list) == &(pnode->wait_list)){
        // no message waiting for this reply, just drop it
        return 0;
    }

    DEB_TRACE("[%s] Got reply for nonce 0x%x\n", __func__, msg->nonce);

    if(msg->type != sync_data->msg->type){
        DEB_ERR("[%s] Type of request and reply do not match.\n", __func__);
        dump_msg(msg);
        msg->flags = EVENT_REPLY_ERROR;
    }

    if(msg->flags == EVENT_REPLY_ERROR){
        sync_data->result = -EIO;
    } else {
        sync_data->result = (int32_t) msg->result;
    }
    sync_data->completed = 1;

    wmb();
    wake_up(&pnode->sync_queue);

    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_source_register(struct _avm_event_node *this, char *name, uint64_t id_mask) {
    struct _event_node_ctrl *pctrl = this ? (struct _event_node_ctrl *)this->ctx : NULL;
    struct avm_dist_event_message *msg;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);
    DEB_TRACE("[%s] name: %s id_mask: 0x%08llx\n", __func__, name, id_mask);
    msg = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(msg == NULL){
        return -ENOMEM;
    }

    msg->nonce = atomic_inc_return(&pctrl->node.nonce);
    msg->type = avm_dist_event_source_register_type;
    msg->message.source_register.id_mask = id_mask;
    strncpy(msg->message.source_register.name, name, sizeof(msg->message.source_register.name) - 1);

    result = send_msg_sync(msg, pctrl);
    kfree(msg);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_source_unregister(struct _avm_event_node *this, uint64_t id_mask) {
    struct _event_node_ctrl *pctrl = this ? (struct _event_node_ctrl *)this->ctx : NULL;
    struct avm_dist_event_message *msg;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);
    DEB_TRACE("[%s] id_mask: 0x%08llx\n", __func__, id_mask);
    msg = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(msg == NULL){
        return -ENOMEM;
    }

    msg->nonce = atomic_inc_return(&pctrl->node.nonce);
    msg->type = avm_dist_event_source_unregister_type;
    msg->message.source_unregister.id_mask = id_mask;
    msg->message.source_unregister.name[0] = '\0';

    result = send_msg_sync(msg, pctrl);
    kfree(msg);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_source_trigger(struct _avm_event_node *this, enum _avm_event_id event_id) {
    struct _event_node_ctrl *pctrl = this ? (struct _event_node_ctrl *)this->ctx : NULL;
    struct avm_dist_event_message *msg;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);
    DEB_TRACE("[%s] event_id: 0x%x\n", __func__, event_id);
    msg = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(msg == NULL){
        return -ENOMEM;
    }

    msg->nonce = atomic_inc_return(&pctrl->node.nonce);
    msg->type = avm_dist_event_source_trigger_type;
    msg->message.source_trigger.id = event_id;

    result = send_msg(msg, pctrl);
    kfree(msg);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_register(struct _avm_event_node *this, enum _avm_event_id event_id) {
    struct _event_node_ctrl *pctrl = this ? (struct _event_node_ctrl *)this->ctx : NULL;
    struct avm_dist_event_message *msg;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);
    DEB_TRACE("[%s] event_id: 0x%x\n", __func__, event_id);
    msg = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(msg == NULL){
        return -ENOMEM;
    }

    msg->nonce = atomic_inc_return(&pctrl->node.nonce);
    msg->type = avm_dist_event_sink_register_type;
    msg->message.sink_register.id_mask = event_id;

    result = send_msg(msg, pctrl);
    kfree(msg);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_unregister(struct _avm_event_node *this, enum _avm_event_id event_id) {
    struct _event_node_ctrl *pctrl = this ? (struct _event_node_ctrl *)this->ctx : NULL;
    struct avm_dist_event_message *msg;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);
    DEB_TRACE("[%s] event_id: 0x%x\n", __func__, event_id);
    msg = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(msg == NULL){
        return -ENOMEM;
    }

    msg->nonce = atomic_inc_return(&pctrl->node.nonce);
    msg->type = avm_dist_event_sink_unregister_type;
    msg->message.sink_unregister.id_mask = event_id;

    result = send_msg(msg, pctrl);
    kfree(msg);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_push_button(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_push_button *pb_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_push_button)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    pb_data = (struct _avm_event_push_button *) data;

    msg_data->type = avm_dist_event_push_button_type;
    msg_data->data.push_button.key = (enum avm_dist_event_push_button_key) pb_data->key;
    msg_data->data.push_button.pressed = pb_data->pressed;
    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_led_status(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_led_status *led_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_led_status)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    led_data = (struct _avm_event_led_status *) data;

    if(led_data->param_len > AVM_LED_STATUS_MAX_PARAMLEN){
        DEB_ERR("[%s] param_len too big for local param array.\n", __func__);
        return -EINVAL;
    }

    if(data_len < sizeof(struct _avm_event_led_status) + led_data->param_len){
        DEB_ERR("[%s] data_len bigger than received data.\n", __func__);
        return -EINVAL;
    }

    msg_data->type = avm_dist_event_led_status_type;
    msg_data->data.led_status.state = led_data->state;
    msg_data->data.led_status.param_len = led_data->param_len;
    memcpy(&(msg_data->data.led_status.params[0]), &(led_data->params[0]), led_data->param_len);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_led_info(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_led_info *led_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_led_info)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    led_data = (struct _avm_event_led_info *) data;


    msg_data->type = avm_dist_event_led_info_type;
    msg_data->data.led_info.gpio = led_data->gpio;
    msg_data->data.led_info.gpio_driver_type = led_data->gpio_driver_type;
    msg_data->data.led_info.mode = led_data->mode;
    msg_data->data.led_info.param1 = led_data->param1;
    msg_data->data.led_info.param2 = led_data->param2;
    msg_data->data.led_info.pos = led_data->pos;
    strncpy(&(msg_data->data.led_info.name[0]), &(led_data->Name[0]), MAX_EVENT_SOURCE_NAME_LEN - 1);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_telefonprofile(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_telefonprofile *tp_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_telefonprofile)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    tp_data = (struct _avm_event_telefonprofile *) data;

    msg_data->type = avm_dist_event_telefonprofile_type;
    msg_data->data.telefonprofile.on = tp_data->on;

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_temperature(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_temperature *temp_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_temperature)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    temp_data = (struct _avm_event_temperature *) data;

    msg_data->type = avm_dist_event_temperature_type;
    msg_data->data.temperature.temperature = temp_data->temperature;

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_cpu_idle(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_cpu_idle *cpu_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_cpu_idle)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    cpu_data = (struct _avm_event_cpu_idle *) data;

    msg_data->type = avm_dist_event_cpu_idle_type;
    msg_data->data.cpu_idle.cpu_idle = cpu_data->cpu_idle;
    msg_data->data.cpu_idle.dsl_dsp_idle = cpu_data->dsl_dsp_idle;
    msg_data->data.cpu_idle.mem_cacheused = cpu_data->mem_cacheused;
    msg_data->data.cpu_idle.mem_physfree = cpu_data->mem_physfree;
    msg_data->data.cpu_idle.mem_strictlyused = cpu_data->mem_strictlyused;
    msg_data->data.cpu_idle.voice_dsp_idle = cpu_data->voice_dsp_idle;

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_pm_info_stat(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_pm_info_stat *pm_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_pm_info_stat)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    pm_data = (struct _avm_event_pm_info_stat *) data;

    msg_data->type = avm_dist_event_pm_info_stat_type;
    msg_data->data.pm_info_stat.reserved1 = pm_data->reserved1;
    msg_data->data.pm_info_stat.rate_sumact = pm_data->rate_sumact;
    msg_data->data.pm_info_stat.rate_sumcum = pm_data->rate_sumcum;
    msg_data->data.pm_info_stat.rate_systemact = pm_data->rate_systemact;
    msg_data->data.pm_info_stat.rate_systemcum = pm_data->rate_systemcum;
    msg_data->data.pm_info_stat.system_status = pm_data->system_status;
    msg_data->data.pm_info_stat.rate_dspact = pm_data->rate_dspact;
    msg_data->data.pm_info_stat.rate_dspcum = pm_data->rate_dspcum;
    msg_data->data.pm_info_stat.rate_wlanact = pm_data->rate_wlanact;
    msg_data->data.pm_info_stat.rate_wlancum = pm_data->rate_wlancum;
    msg_data->data.pm_info_stat.wlan_devices = pm_data->wlan_devices;
    msg_data->data.pm_info_stat.wlan_status = pm_data->wlan_status;
    msg_data->data.pm_info_stat.rate_ethact = pm_data->rate_ethact;
    msg_data->data.pm_info_stat.rate_ethcum = pm_data->rate_ethcum;
    msg_data->data.pm_info_stat.eth_status = pm_data->eth_status;
    msg_data->data.pm_info_stat.rate_abact = pm_data->rate_abact;
    msg_data->data.pm_info_stat.rate_abcum = pm_data->rate_abcum;
    msg_data->data.pm_info_stat.isdn_status = pm_data->isdn_status;
    msg_data->data.pm_info_stat.rate_dectact = pm_data->rate_dectact;
    msg_data->data.pm_info_stat.rate_dectcum = pm_data->rate_dectcum;
    msg_data->data.pm_info_stat.rate_battchargeact = pm_data->rate_battchargeact;
    msg_data->data.pm_info_stat.rate_battchargecum = pm_data->rate_battchargecum;
    msg_data->data.pm_info_stat.dect_status = pm_data->dect_status;
    msg_data->data.pm_info_stat.rate_usbhostact = pm_data->rate_usbhostact;
    msg_data->data.pm_info_stat.rate_usbhostcum = pm_data->rate_usbhostcum;
    msg_data->data.pm_info_stat.usb_status = pm_data->usb_status;
    msg_data->data.pm_info_stat.act_temperature = pm_data->act_temperature;
    msg_data->data.pm_info_stat.min_temperature = pm_data->min_temperature;
    msg_data->data.pm_info_stat.max_temperature = pm_data->max_temperature;
    msg_data->data.pm_info_stat.avg_temperature = pm_data->avg_temperature;
    msg_data->data.pm_info_stat.rate_lteact = pm_data->rate_lteact;
    msg_data->data.pm_info_stat.rate_ltecum = pm_data->rate_ltecum;


    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_powermanagment_status(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    int result = 0;
    struct _avm_event_powermanagment_status *pm_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct _avm_event_powermanagment_status)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    pm_data = (struct _avm_event_powermanagment_status *) data;

    msg_data->type = avm_dist_event_powermanagment_status_type;
    switch(pm_data->substatus){
    case dsl_status:
        msg_data->data.powermanagment_status.type = _powermanagment_status_type_dsl;
        msg_data->data.powermanagment_status.param.dsl_status = pm_data->param.dsl_status;
        break;
    default:
        DEB_ERR("[%s] Unknown substatus: 0x%x\n", __func__, pm_data->substatus);
        result = -EINVAL;
        break;
    }

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger_ethernet_connect_status(struct avm_dist_event_data *msg_data, unsigned int data_len, void *data) {
    unsigned int i;
    int result = 0;
    struct cpmac_event_struct *eth_data;

    DEB_TRACE("[%s] called.\n", __func__);

    if(data_len < sizeof(struct cpmac_event_struct)){
        DEB_ERR("[%s] Supplied data too small.\n", __func__);
        return -EINVAL;
    }

    eth_data = (struct cpmac_event_struct *) data;

    msg_data->type = avm_dist_event_cpmac_type;
    msg_data->data.cpmac.ports = eth_data->ports;
    for(i = 0; i < AVM_EVENT_ETH_MAXPORTS; ++i){
        msg_data->data.cpmac.port[i].cable = eth_data->port[i].cable;
        msg_data->data.cpmac.port[i].link = eth_data->port[i].link;
        msg_data->data.cpmac.port[i].fullduplex = eth_data->port[i].fullduplex;
        msg_data->data.cpmac.port[i].speed100 = eth_data->port[i].speed100;
        msg_data->data.cpmac.port[i].speed = eth_data->port[i].speed;
        msg_data->data.cpmac.port[i].maxspeed = eth_data->port[i].maxspeed;
    }

    return result;
}
/*--------------------------------------------------------------------------------*\
 * sende Event zur anderen CPU
\*--------------------------------------------------------------------------------*/
static int node_sink_trigger(struct _avm_event_node *this, enum _avm_event_id event_id, unsigned int data_len, void *data) {
    struct _event_node_ctrl *pctrl = this ? (struct _event_node_ctrl *)this->ctx : NULL;
    struct avm_dist_event_message *msg;
    struct _avm_event_header *hdr;
    int result;

    DEB_TRACE("[%s] called.\n", __func__);
    msg = (struct avm_dist_event_message *) kzalloc(sizeof(struct avm_dist_event_message), GFP_KERNEL);
    if(msg == NULL){
        return -ENOMEM;
    }
    hdr                          = (struct _avm_event_header *) data;
    msg->nonce                   = atomic_inc_return(&pctrl->node.nonce);
    msg->type                    = avm_dist_event_sink_trigger_type;
    msg->message.sink_trigger.id = event_id;

    switch(hdr->id){
    case avm_event_id_push_button:
        result = node_sink_trigger_push_button(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_led_status:
        result = node_sink_trigger_led_status(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_led_info:
        result = node_sink_trigger_led_info(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_telefonprofile:
        result = node_sink_trigger_telefonprofile(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_temperature:
        result = node_sink_trigger_temperature(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_cpu_idle:
        result = node_sink_trigger_cpu_idle(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_powermanagment_status:
        result = node_sink_trigger_powermanagment_status(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_ethernet_connect_status:
        result = node_sink_trigger_ethernet_connect_status(&(msg->message.sink_trigger.data), data_len, data);
        break;
    case avm_event_id_pm_ressourceinfo_status:
        result = node_sink_trigger_pm_info_stat(&(msg->message.sink_trigger.data), data_len, data);
        break;
    default:
        DEB_ERR("[%s] Can not serialise event_id %d\n", __func__, hdr->id);
        result = -EINVAL;
        break;
    }

    if(result == 0){
        result = send_msg(msg, pctrl);
    }

    kfree(msg);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void handle_source_register(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    int result;

    DEB_TRACE("[%s] called\n", __func__);
    DEB_TRACE("[%s] name: %s id_mask: 0x%08llx\n", __func__, msg->message.source_register.name, msg->message.source_register.id_mask);

    result = avm_event_remote_source_register(&pctrl->node.ops, msg->message.source_register.name, msg->message.source_register.id_mask);

    msg->result = result;
    if(result == 0){
        msg->flags |= EVENT_REPLY_SUCCESS;
    } else {
        msg->flags |= EVENT_REPLY_FAIL;
    }

    result = send_msg(msg, pctrl);

    if(result != 0){
        DEB_WARN("[%s] Error sending reply message\n", __func__);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void handle_source_unregister(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    int result;

    DEB_TRACE("[%s] called\n", __func__);
    DEB_TRACE("[%s] id_mask: 0x%08llx\n", __func__, msg->message.source_register.id_mask);

    result = avm_event_remote_source_release(&pctrl->node.ops, msg->message.source_unregister.id_mask);

    msg->result = result;
    if(result == 0){
        msg->flags |= EVENT_REPLY_SUCCESS;
    } else {
        msg->flags |= EVENT_REPLY_FAIL;
    }

    result = send_msg(msg, pctrl);

    if(result != 0){
        DEB_WARN("[%s] Error sending reply message\n", __func__);
    }

    kfree(msg);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_push_button(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_push_button *pb_data;

    pb_data = (struct _avm_event_push_button*) kzalloc(sizeof(struct _avm_event_push_button), GFP_KERNEL);
    if(pb_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_push_button);
    *data     = (uint8_t *)pb_data;

    pb_data->id      = avm_event_id_push_button;
    pb_data->key     = msg_data->data.push_button.key;
    pb_data->pressed = msg_data->data.push_button.pressed;

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_led_status(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data)
{
    int result = 0;
    struct _avm_event_led_status *led_data;

    led_data = (struct _avm_event_led_status *) kzalloc(sizeof(struct _avm_event_led_status), GFP_KERNEL);
    if(led_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_led_status) + msg_data->data.led_status.param_len;
    *data     = (uint8_t *)led_data;

    led_data->header.id = avm_event_id_led_status;
    led_data->state     = msg_data->data.led_status.state;
    led_data->param_len = msg_data->data.led_status.param_len;
    memcpy(&(led_data->params[0]), &(msg_data->data.led_status.params[0]), msg_data->data.led_status.param_len);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_led_info(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_led_info *led_data;

    led_data = (struct _avm_event_led_info *) kzalloc(sizeof(struct _avm_event_led_info), GFP_KERNEL);
    if(led_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_led_info);
    *data = (uint8_t *)led_data;

    led_data->event_header.id = avm_event_id_led_info;
    led_data->gpio = msg_data->data.led_info.gpio;
    led_data->gpio_driver_type = msg_data->data.led_info.gpio_driver_type;
    led_data->mode = msg_data->data.led_info.mode;
    led_data->param1 = msg_data->data.led_info.param1;
    led_data->param2 = msg_data->data.led_info.param2;
    led_data->pos = msg_data->data.led_info.pos;
    strncpy(&(led_data->Name[0]), &(msg_data->data.led_info.name[0]), sizeof(led_data->Name) - 1);

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_telefonprofile(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_telefonprofile *tp_data;

    tp_data = (struct _avm_event_telefonprofile *) kzalloc(sizeof(struct _avm_event_telefonprofile), GFP_KERNEL);
    if(tp_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_telefonprofile);
    *data = (uint8_t *)tp_data;


    tp_data->event_header.id = avm_event_id_telefonprofile;
    tp_data->on = msg_data->data.telefonprofile.on;
    DEB_TRACE("%s: on=%d\n", __func__, tp_data->on);
    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_temperature(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_temperature *temp_data;

    temp_data = (struct _avm_event_temperature *) kzalloc(sizeof(struct _avm_event_temperature), GFP_KERNEL);
    if(temp_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_temperature);
    *data = (uint8_t *)temp_data;

    temp_data->event_header.id = avm_event_id_temperature;
    temp_data->temperature = msg_data->data.temperature.temperature;
    DEB_TRACE("%s: temperature=%d\n", __func__, temp_data->temperature);
    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_cpu_idle(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_cpu_idle *cpu_data;

    cpu_data = (struct _avm_event_cpu_idle *) kzalloc(sizeof(struct _avm_event_cpu_idle), GFP_KERNEL);
    if(cpu_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_cpu_idle);
    *data = (uint8_t *)cpu_data;

    cpu_data->event_header.id = avm_event_id_cpu_idle;
    cpu_data->cpu_idle = msg_data->data.cpu_idle.cpu_idle;
    cpu_data->dsl_dsp_idle = msg_data->data.cpu_idle.dsl_dsp_idle;
    cpu_data->mem_cacheused = msg_data->data.cpu_idle.mem_cacheused;
    cpu_data->mem_physfree = msg_data->data.cpu_idle.mem_physfree;
    cpu_data->mem_strictlyused = msg_data->data.cpu_idle.mem_strictlyused;
    cpu_data->voice_dsp_idle = msg_data->data.cpu_idle.voice_dsp_idle;
    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_pm_info_stat(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_pm_info_stat *pm_data;

    pm_data = (struct _avm_event_pm_info_stat *) kzalloc(sizeof(struct _avm_event_pm_info_stat), GFP_KERNEL);
    if(pm_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_pm_info_stat);
    *data = (uint8_t *)pm_data;

    pm_data->header.id = avm_event_id_powermanagment_status;
    pm_data->reserved1 = msg_data->data.pm_info_stat.reserved1;
    pm_data->rate_sumact = msg_data->data.pm_info_stat.rate_sumact;
    pm_data->rate_sumcum = msg_data->data.pm_info_stat.rate_sumcum;
    pm_data->rate_systemact = msg_data->data.pm_info_stat.rate_systemact;
    pm_data->rate_systemcum = msg_data->data.pm_info_stat.rate_systemcum;
    pm_data->system_status = msg_data->data.pm_info_stat.system_status;
    pm_data->rate_dspact = msg_data->data.pm_info_stat.rate_dspact;
    pm_data->rate_dspcum = msg_data->data.pm_info_stat.rate_dspcum;
    pm_data->rate_wlanact = msg_data->data.pm_info_stat.rate_wlanact;
    pm_data->rate_wlancum = msg_data->data.pm_info_stat.rate_wlancum;
    pm_data->wlan_devices = msg_data->data.pm_info_stat.wlan_devices;
    pm_data->wlan_status = msg_data->data.pm_info_stat.wlan_status;
    pm_data->rate_ethact = msg_data->data.pm_info_stat.rate_ethact;
    pm_data->rate_ethcum = msg_data->data.pm_info_stat.rate_ethcum;
    pm_data->eth_status = msg_data->data.pm_info_stat.eth_status;
    pm_data->rate_abact = msg_data->data.pm_info_stat.rate_abact;
    pm_data->rate_abcum = msg_data->data.pm_info_stat.rate_abcum;
    pm_data->isdn_status = msg_data->data.pm_info_stat.isdn_status;
    pm_data->rate_dectact = msg_data->data.pm_info_stat.rate_dectact;
    pm_data->rate_dectcum = msg_data->data.pm_info_stat.rate_dectcum;
    pm_data->rate_battchargeact = msg_data->data.pm_info_stat.rate_battchargeact;
    pm_data->rate_battchargecum = msg_data->data.pm_info_stat.rate_battchargecum;
    pm_data->dect_status = msg_data->data.pm_info_stat.dect_status;
    pm_data->rate_usbhostact = msg_data->data.pm_info_stat.rate_usbhostact;
    pm_data->rate_usbhostcum = msg_data->data.pm_info_stat.rate_usbhostcum;
    pm_data->usb_status = msg_data->data.pm_info_stat.usb_status;
    pm_data->act_temperature = msg_data->data.pm_info_stat.act_temperature;
    pm_data->min_temperature = msg_data->data.pm_info_stat.min_temperature;
    pm_data->max_temperature = msg_data->data.pm_info_stat.max_temperature;
    pm_data->avg_temperature = msg_data->data.pm_info_stat.avg_temperature;
    pm_data->rate_lteact = msg_data->data.pm_info_stat.rate_lteact;
    pm_data->rate_ltecum = msg_data->data.pm_info_stat.rate_ltecum;
    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_powermanagment_status(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    int result = 0;
    struct _avm_event_powermanagment_status *pm_data;

    pm_data = (struct _avm_event_powermanagment_status *) kzalloc(sizeof(struct _avm_event_powermanagment_status), GFP_KERNEL);
    if(pm_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct _avm_event_powermanagment_status);
    *data = (uint8_t *)pm_data;

    pm_data->event_header.id = avm_event_id_powermanagment_status;

    switch(msg_data->data.powermanagment_status.type){
    case _powermanagment_status_type_dsl:
        pm_data->substatus = dsl_status;
        pm_data->param.dsl_status = msg_data->data.powermanagment_status.param.dsl_status;
        break;
    default:
        DEB_ERR("[%s] Unknown substatus: 0x%x\n", __func__, msg_data->data.powermanagment_status.type);
        result = -EINVAL;
        break;
    }
    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int handle_sink_trigger_ethernet_connect_status(struct avm_dist_event_data *msg_data, unsigned int *data_len, uint8_t **data) {
    unsigned int i;
    int result = 0;
    struct cpmac_event_struct *eth_data;

    eth_data = (struct cpmac_event_struct *) kzalloc(sizeof(struct cpmac_event_struct), GFP_KERNEL);
    if(eth_data == NULL){
        return -ENOMEM;
    }

    *data_len = sizeof(struct cpmac_event_struct);
    *data = (uint8_t *)eth_data;

    eth_data->event_header.id = avm_event_id_ethernet_connect_status;
    eth_data->ports = msg_data->data.cpmac.ports;
    for(i = 0; i < AVM_EVENT_ETH_MAXPORTS; ++i){
        eth_data->port[i].cable = msg_data->data.cpmac.port[i].cable;
        eth_data->port[i].link = msg_data->data.cpmac.port[i].link;
        eth_data->port[i].fullduplex = msg_data->data.cpmac.port[i].fullduplex;
        eth_data->port[i].speed100 = msg_data->data.cpmac.port[i].speed100;
        eth_data->port[i].speed = msg_data->data.cpmac.port[i].speed;
        eth_data->port[i].maxspeed = msg_data->data.cpmac.port[i].maxspeed;
    }
    return result;
}
/*--------------------------------------------------------------------------------*\
 * Event von der anderen CPU empfangen
\*--------------------------------------------------------------------------------*/
static void handle_sink_trigger(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    int result = 0;
    uint8_t *evnt_data;
    unsigned int data_len;

    DEB_TRACE("[%s] called\n", __func__);

    switch(msg->message.sink_trigger.id){
        case avm_event_id_push_button:
            result = handle_sink_trigger_push_button(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_led_status:
            result = handle_sink_trigger_led_status(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_led_info:
            result = handle_sink_trigger_led_info(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_telefonprofile:
            result = handle_sink_trigger_telefonprofile(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_temperature:
            result = handle_sink_trigger_temperature(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_cpu_idle:
            result = handle_sink_trigger_cpu_idle(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_powermanagment_status:
            result = handle_sink_trigger_powermanagment_status(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_ethernet_connect_status:
            result = handle_sink_trigger_ethernet_connect_status(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        case avm_event_id_pm_ressourceinfo_status:
            result = handle_sink_trigger_pm_info_stat(&(msg->message.sink_trigger.data), &data_len, &evnt_data);
            break;
        default:
            DEB_ERR("[%s] Unknown Source-ID: 0x%x\n", __func__, msg->message.sink_trigger.id);
            result = -EINVAL;
    }

    if(result == 0){
        result = avm_event_remote_source_trigger(&pctrl->node.ops, msg->message.sink_trigger.id, data_len, evnt_data);
    }

    msg->result = result;
    msg->flags &= ~(EVENT_REPLY_SUCCESS | EVENT_REPLY_FAIL);
    if(result == 0){
        msg->flags |= EVENT_REPLY_SUCCESS;
    } else {
        msg->flags |= EVENT_REPLY_FAIL;
    }

    result = send_msg(msg, pctrl);

    if(result != 0){
        DEB_WARN("[%s] Error sending reply message\n", __func__);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void handle_ping(struct avm_dist_event_message *msg, struct _event_node_ctrl *pctrl) {
    int result = 0;

    DEB_TRACE("[%s] called\n", __func__);

    if(pctrl->node.state == NODE_PING_SENT){
        pctrl->node.state = NODE_PING_RCVD;
    }

    msg->result = 0;
    msg->flags &= ~(EVENT_REPLY_SUCCESS | EVENT_REPLY_FAIL);
    msg->flags |= EVENT_REPLY_SUCCESS;

    result = send_msg(msg, pctrl);

    if(result != 0){
        DEB_WARN("[%s] Error sending reply message\n", __func__);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int send_ping(uint32_t seq, struct _event_node_ctrl *pctrl) {
    int result = 0;
    struct avm_dist_event_message msg;

    DEB_TRACE("[%s] called\n", __func__);

    memset(&msg, 0, sizeof(struct avm_dist_event_message));

    msg.nonce = atomic_inc_return(&pctrl->node.nonce);
    msg.type = avm_dist_event_ping_type;
    msg.message.ping.seq = seq;

    result = send_msg(&msg, pctrl);

    if(result != 0){
        DEB_ERR("[%s] Error sending ping message\n", __func__);
    }

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int register_node(struct node_data *pnode) {
    DEB_TRACE("[%s] called.\n", __func__);

#if defined(CONFIG_ARCH_GEN3)
    // other node is parent
    return avm_event_node_register(&pnode->ops, 1);
#else
    // other node is child
    return avm_event_node_register(&pnode->ops, 0);
#endif
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int msg_poll(struct _event_node_ctrl *pctrl) {
    struct avm_dist_event_message *msg;
    int result = 0;
    unsigned int quota = EVENT_QUEUE_LEN;
    static uint32_t last_nonce = 0;

//    DEB_TRACE("[%s] called.\n", __func__);

    while(quota--){
        msg = recv_msg(pctrl);
        if(msg == NULL){
            break;
        }

        if(msg->flags == EVENT_REPLY_NONE){
            if(msg->nonce <= last_nonce){
                DEB_ERR("[%s] last nonce: 0x%x new nonce: 0x%x\n", __func__, last_nonce, msg->nonce);
            } else {
                last_nonce = msg->nonce;
            }
            switch(msg->type){
            case avm_dist_event_ping_type:
                handle_ping(msg, pctrl);
                break;
            case avm_dist_event_source_register_type:
                handle_source_register(msg, pctrl);
                break;
            case avm_dist_event_source_unregister_type:
                handle_source_unregister(msg, pctrl);
                break;
            case avm_dist_event_source_trigger_type:
                break;
            case avm_dist_event_sink_register_type:
                break;
            case avm_dist_event_sink_unregister_type:
                break;
            case avm_dist_event_sink_trigger_type:
                handle_sink_trigger(msg, pctrl);
                break;
            default:
                DEB_ERR("[%s] Received unknown event type 0x%x.\n", __func__, msg->type);
                dump_msg(msg);
                //result = -EIO;
                break;
            }
        } else {
            result = handle_reply(msg, &pctrl->node);
        }

        kfree(msg);

        if(result != 0){
            break;
        }
    }

    return result;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline char *state_to_str(enum node_state state) {
    return state == NODE_ERROR ? "ERROR" :
           state == NODE_INIT ? "INIT" :
           state == NODE_ADDR_SENT ? "ADDR_SENT" :
           state == NODE_ADDR_RCVD ? "ADDR_RCVD" :
           state == NODE_PING_SENT ? "PING_SENT" :
           state == NODE_PING_RCVD ? "PING_RCVD" :
           state == NODE_RUNNING ? "RUNNING" :
           state == NODE_STALLED ? "STALLED" :
           "UNKNOWN";
}

void change_state(struct node_data *my_node, enum node_state state)
{
    DEB_NOTE("[%s] %s -> %s\n", __func__, state_to_str(my_node->state), state_to_str(state));
    my_node->state = state;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum node_state node_action(struct _event_node_ctrl *pctrl) {
    int result;
    uint32_t addr;
    
    switch(pctrl->node.state){
        case NODE_INIT:
            addr = cpu_to_be32(pctrl->send_queue.phys_base);
#if defined(CONFIG_ARCH_GEN3)
            result = npcpu_appcpu_mbx_send_notification(APPCPU_EVENT_AVMEVENT, &addr);
#else
            result = arm_atom_mbx_send_notification(ARM11_EVENT_AVMEVENT, &addr);
#endif
            if(result){
                change_state(&pctrl->node, NODE_ERROR);
                break;
            }
            change_state(&pctrl->node, NODE_ADDR_SENT);
            event_node_trigger(pctrl);
            break;
        case NODE_ADDR_SENT:
#if defined(CONFIG_ARCH_GEN3)
            result = npcpu_appcpu_mbx_check_event_notification(NPCPU_EVENT_AVMEVENT, &addr);
            addr -= ARM_MEM_OFFSET;
#else
            result = arm_atom_mbx_receive_event_notification_noblock(ATOM_EVENT_AVMEVENT, &addr);
            addr += ARM_MEM_OFFSET;
#endif
            if(result){
                DEB_ERR("[%s] error: unable to recv notification (%d) -> retry!\n", __func__, result);
                change_state(&pctrl->node, NODE_INIT);
                schedule_timeout_interruptible(HZ);
                event_node_trigger(pctrl);
                break;
            }
            result = setup_recvqueue((resource_size_t) addr, &pctrl->recv_queue);
            if(result == 0){
                change_state(&pctrl->node, NODE_ADDR_RCVD);
                event_node_trigger(pctrl);
                break;
            }
            DEB_ERR("[%s] error: unable to use receive queue! result=%d\n", __func__, result);
            change_state(&pctrl->node, NODE_ERROR);
            break;
        case NODE_ADDR_RCVD:
            result = send_ping(atomic_read(&pctrl->node.nonce), pctrl);
            if(result){
                change_state(&pctrl->node, NODE_ERROR);
                break;
            }
            change_state(&pctrl->node, NODE_PING_SENT);
            break;
        case NODE_PING_RCVD:
            result = register_node(&pctrl->node);
            if(result){
                change_state(&pctrl->node, NODE_ERROR);
                break;
            }
            change_state(&pctrl->node, NODE_RUNNING);
            /*--- kein break ---*/
        case NODE_PING_SENT:
        case NODE_RUNNING:
            result = msg_poll(pctrl);
            if(result != 0){
                change_state(&pctrl->node, NODE_ERROR);
            }
#if 0
            result = send_ping(atomic_read(&pctrl->node.nonce), pctrl);
            if(result != 0){
                change_state(&pctrl->node, NODE_ERROR);
            }
#endif
            break;
        default:
            DEB_ERR("[%s] Invalid node state: 0x%x\n", __func__, pctrl->node.state);
            change_state(&pctrl->node, NODE_ERROR);
    }
    return pctrl->node.state;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int event_node_thread(void *data) {
    struct _event_node_ctrl *pctrl = (struct _event_node_ctrl *)data;
    enum node_state state;
    int timeout;

    allow_signal(SIGTERM); 

	while (!kthread_should_stop()) {
        /*--- printk(KERN_ERR"%s state %s\n", __func__, state_to_str(pctrl->node.state)); ---*/
        state = node_action(pctrl);
        if(state == NODE_ERROR){
            printk(KERN_ERR"%s: Entered error state, event_node_thread stopped.\n", __func__);
            break;
        }
        timeout = wait_event_interruptible(pctrl->wait_queue, pctrl->trigger);
        if(timeout == -ERESTARTSYS) {
            /* interrupted by signal -> exit */ 
            break;
        }
        pctrl->trigger = 0;
    }
    printk(KERN_INFO"%s done\n", __func__);
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void event_node_trigger(struct _event_node_ctrl *pctrl) {
    /*--- printk(KERN_ERR"%s state %s %p\n", __func__, state_to_str(pctrl->node.state), pctrl->thread_pid); ---*/
    if(pctrl->thread_pid) {
        pctrl->trigger = 1;
        wake_up_interruptible(&pctrl->wait_queue);
    }
}
/*--------------------------------------------------------------------------------*\
 * remote-cpu queued event -> wakeup with event_node_thread
\*--------------------------------------------------------------------------------*/
void avm_event_node_trigger(void) {
    struct _event_node_ctrl *pctrl = (struct _event_node_ctrl *)&event_node_ctrl;
    event_node_trigger(pctrl);
}
EXPORT_SYMBOL(avm_event_node_trigger);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void __exit event_node_thread_exit(struct _event_node_ctrl *pctrl) {
	if(pctrl->thread_pid) {
        return kthread_stop(pctrl->thread_pid);
		pctrl->thread_pid = NULL;
	}
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void __init event_node_thread_init(struct _event_node_ctrl *pctrl) {
    init_waitqueue_head(&pctrl->wait_queue);
	kernel_thread(event_node_thread, pctrl, CLONE_KERNEL);
    pctrl->thread_pid = kthread_run(event_node_thread, pctrl, "avm_event_node"); 
	BUG_ON((pctrl->thread_pid == NULL) || IS_ERR(pctrl->thread_pid));
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void event_node_init( struct _event_node_ctrl *pctrl) {
    struct node_data *pnode = &pctrl->node;
    init_waitqueue_head(&pnode->sync_queue);
    INIT_LIST_HEAD(&pnode->wait_list);
    atomic_set(&pnode->nonce, 0);

#if defined(CONFIG_ARCH_GEN3)
    // debugging, make it easier to distinguish nodes
    atomic_set(&pnode->nonce, 42);
#endif
    pnode->ops.ctx               = pctrl;
    pnode->ops.source_register   = node_source_register;
    pnode->ops.source_unregister = node_source_unregister;
    pnode->ops.source_trigger    = node_source_trigger;
    pnode->ops.sink_register     = node_sink_register;
    pnode->ops.sink_unregister   = node_sink_unregister;
    pnode->ops.sink_trigger      = node_sink_trigger;
    pnode->ops.client_events     = 0;
    pnode->ops.source_events     = 0;
    strncpy(pnode->ops.name, "Puma6RemoteNode", sizeof(pnode->ops.name));
    pnode->ops.name[sizeof(pnode->ops.name) - 1] = '\0';
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void __exit event_node_exit(struct node_data *pnode) {

    if(pnode->state == NODE_RUNNING){
        avm_event_node_release(&(pnode->ops));
    }
    pnode->state = NODE_SHUTDOWN;
}
/*--------------------------------------------------------------------------------*\
 * remove module
\*--------------------------------------------------------------------------------*/
static void __exit node_exit(void) {
    struct _event_node_ctrl*pctrl = &event_node_ctrl;
    /*--- printk(KERN_ERR"%s state %s\n", __func__, state_to_str(pctrl->node.state)); ---*/
    event_node_thread_exit(pctrl);

    event_node_exit(&pctrl->node);
    free_sendqueue(&pctrl->send_queue);
    free_recvqueue(&pctrl->recv_queue);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int __init node_init(void) {
    struct _event_node_ctrl *pctrl = &event_node_ctrl;
    int result;

    change_state(&pctrl->node, NODE_INIT);
    /*--- printk(KERN_ERR"%s state %s\n", __func__, state_to_str(pctrl->node.state)); ---*/
    result = setup_sendqueue(&pctrl->send_queue);
    if(result){
        return result;
    }
    event_node_init(pctrl);
    event_node_thread_init(pctrl);
    return 0;
}
module_init(node_init);
module_exit(node_exit);
