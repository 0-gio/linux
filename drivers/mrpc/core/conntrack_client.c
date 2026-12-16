/*
 *
 * conntrack_client.c
 * Description:
 * Connection Tracking MRPC (RPC over HW Mailbox) module.
 *
 *
 * GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2016 Intel Corporation.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of version 2 of the GNU General Public License as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful, but
 *  WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 *  The full GNU General Public License is included in this distribution
 *  in the file called LICENSE.GPL.
 *
 *  Contact Information:
 *  Intel Corporation
 *  2200 Mission College Blvd.
 *  Santa Clara, CA  97052
 */

#define pr_fmt(fmt) KBUILD_MODNAME ":%s:%d " fmt "\n", __func__, __LINE__

/************************************************/
/**                    Includes                 */
/************************************************/
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/byteorder/generic.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/mutex.h>
#include <linux/workqueue.h>
#include <linux/random.h>
#include <linux/err.h>
#include <linux/notifier.h>
#include <linux/mrpc.h>
#include <linux/ti_hil.h>
#include <linux/platform_device.h>
#include <linux/circ_buf.h>
#include <net/netfilter/nf_conntrack.h>
#include <net/netfilter/nf_conntrack_l3proto.h>
#include <net/netfilter/nf_conntrack_l4proto.h>
#include <net/netfilter/nf_conntrack_expect.h>
#include <net/netfilter/nf_conntrack_helper.h>
#include <net/netfilter/nf_conntrack_seqadj.h>
#include <net/netfilter/nf_conntrack_core.h>
#include <net/netfilter/nf_conntrack_extend.h>
#include <net/netfilter/nf_conntrack_acct.h>
#include <net/netfilter/nf_conntrack_ecache.h>
#include <net/netfilter/nf_conntrack_zones.h>
#include <net/netfilter/nf_conntrack_tuple.h>
#include <net/netfilter/nf_conntrack_timestamp.h>
#include <net/netfilter/nf_conntrack_timeout.h>
#include <net/netfilter/nf_conntrack_labels.h>
#include <net/netfilter/nf_conntrack_synproxy.h>
#include <net/netfilter/nf_nat.h>
#include <net/netfilter/nf_nat_core.h>
#include <net/netfilter/nf_nat_helper.h>

#ifdef DEBUG
#define DBG(fmt, ...) pr_err(fmt, ##__VA_ARGS__)
#else
#define DBG(fmt, ...) pr_debug(fmt, ##__VA_ARGS__)
#endif

/* HACK - redefine IP_CT_DIR_ORIGINAL from 0 to 1 just in minimize the changes.
LAN to WAN UDP NAT'd traffic related connection tracking entry on ATOM was not match
with the Packet Processor Session in ARM due to conflicts in learning the connection
tracking entry at ARM and ATOM. (mainly due to Puma7 slow path packet flow).
By choosing CT reply tuple information, we could match all the possible packet flow
scenarios. LAN to LAN, LAN to WAN, bridge mode.*/
/*NOTE: This module will be disabled once we get the PP on ATOM working!*/
#define IP_CT_DIR_ORIGINAL 1
#define IP_CT_DIR_REPLY 1
#define CT_MRPC_FALIURE -1
#define IN_PROGRESS 1
#define COMPLETE 0
/*Circular buffer size - allocated during boot up 
  CB_MAX should be power-of-2 while we use linux 
  provided macros to handle circular buffer data*/
#define CB_MAX 1024

static struct platform_device *ct_client_device;
/* connection tracking entry and event type - per connection */
struct ct_worker_info {
    struct nf_conn *ct;
    unsigned long event;
};

struct ct_client_private {
    struct platform_device *pdev;
    struct mrpc_client *mrpc;
    struct notifier_block ct_event_notifier;
    struct workqueue_struct *workQ;
    struct work_struct worker;
    struct circ_buf ct_data; /* connection tracking data buffer*/
    unsigned int call_success_count;/* number of successful MRPC calls made */
    unsigned int call_failure_count;/* number of failure  MRPC calls made */
    unsigned int cb_alloc_failure_count; /* number of workqueue log failures */

};

static struct ct_client_private *this;

/* tuple information of the timed out connection */
struct mrpc_conntrack_tuple_info{
	u32     atomTag;
	struct nf_conntrack_tuple tuple;
};

/*reply message from ct server. This will be used to extend the CT timer */
struct mrpc_conntrack_arm_reply{
	int  extend_timeout;
};

enum {
	TI_CT_DEATH_BY_TIMEOUT_PROC = 0,
        TI_NPCPU_CONNTRACK_FLUSH_PROC = 1,
};

static int ct_tuple_info_worker(struct notifier_block *self, unsigned long event, void *ptr);

static struct notifier_block ct_info_notifier_block = {
      .notifier_call = ct_tuple_info_worker,
};

ATOMIC_NOTIFIER_HEAD(ct_chain);

static inline int ct_mrpc_call(__u8 procid, struct mrpc_conntrack_tuple_info *ct_tuple_info, struct mrpc_conntrack_arm_reply *reply)
{
   struct ct_client_private *priv = this;
   int ret, errcode;
   if(!priv)
   {
     pr_info("ERROR: Conntrack MRPC client not initialized");
     return CT_MRPC_FALIURE;
   }

   ret = mrpc_call(priv->mrpc, procid, ct_tuple_info, sizeof(*ct_tuple_info),
                   reply, sizeof(*reply),2000, &errcode);

   if (ret || errcode) {
      pr_err("CONNTRACK_MRPC_CLIENT: ERROR: ret=%d, errcode=%d",ret, errcode);
      priv->call_failure_count++;
      return -1;
   }

   DBG("CONNTRACK_MRPC_CLIENT: SUCCESS: reply : %d",ntohl(reply->extend_timeout));
   priv->call_success_count++;
   return 0;
}

int copy_conntrack_tuple_info(struct mrpc_conntrack_tuple_info *ct_tuple_info,
						const struct nf_conn *ctrack)
{
   int i=0,ip_mode = ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.l3num;
   int protoNum;
   static int atomTag = 1;
   ct_tuple_info->atomTag = htonl(atomTag);
   atomTag++;

   /*copy IP_CT_DIR_ORIGINAL tuple from ct to mrpc_ct.
    *to re-generate the jhash value, ct_server needs the below information.
    *we don't need to pass the reply dir as its just the inverse of orig dir.
    */
   memset(&ct_tuple_info->tuple,0, sizeof(struct nf_conntrack_tuple));
   if (ip_mode == AF_INET)
   {
     memcpy(ct_tuple_info->tuple.src.u3.all,
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u3.all,
	    sizeof(struct in_addr));
     memcpy(ct_tuple_info->tuple.dst.u3.all,
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u3.all,
	    sizeof(struct in_addr));
   }
   else
   {
     memcpy(ct_tuple_info->tuple.src.u3.all,
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u3.all,
	    sizeof(struct in6_addr));
     memcpy(ct_tuple_info->tuple.dst.u3.all,
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u3.all,
	    sizeof(struct in6_addr));
   }

   protoNum = ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.protonum;

   switch(protoNum) {
   case IPPROTO_TCP:
	ct_tuple_info->tuple.src.u.tcp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u.tcp.port;
	ct_tuple_info->tuple.dst.u.tcp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u.tcp.port;
	break;
   case IPPROTO_UDP:
	ct_tuple_info->tuple.src.u.udp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u.udp.port;
	ct_tuple_info->tuple.dst.u.udp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u.udp.port;
	break;
/*
   case IPPROTO_ICMP:
	ct_tuple_info->tuple.src.u.icmp.id =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u.icmp.id;
	ct_tuple_info->tuple.dst.u.icmp.id =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u.icmp.id;
	break;
*/
   case IPPROTO_DCCP:
	ct_tuple_info->tuple.src.u.dccp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u.dccp.port;
	ct_tuple_info->tuple.dst.u.dccp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u.dccp.port;
	break;
   case IPPROTO_SCTP:
	ct_tuple_info->tuple.src.u.sctp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u.sctp.port;
	ct_tuple_info->tuple.dst.u.sctp.port =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u.sctp.port;
	break;
   case IPPROTO_GRE:
	ct_tuple_info->tuple.src.u.gre.key =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.u.gre.key;
	ct_tuple_info->tuple.dst.u.gre.key =
	    ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.u.gre.key;
	break;
   default:
	DBG("Protocol %d not supported by mrpc_conntrack_client.\n",protoNum);
   }

   ct_tuple_info->tuple.src.l3num = htons(ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.src.l3num);

   ct_tuple_info->tuple.dst.protonum = ctrack->tuplehash[IP_CT_DIR_ORIGINAL].tuple.dst.protonum;
}

/* Name: ct_tuple_info_fetcher
 * Desc: worker function extract the CT tuple information and invoke mrpc_call to ARM.
 * Input: work_struct
 */
static void ct_tuple_info_fetcher(struct work_struct *work_arg)
{
   struct ct_client_private *priv = this;
   struct circ_buf *cb = &priv->ct_data;
   unsigned long extend_ct_time;
   struct mrpc_conntrack_tuple_info conntrack_tuple_info;
   struct mrpc_conntrack_arm_reply mrpc_reply;
   int extend_timeout = 0;
   unsigned long event;
   struct nf_conn *ct;

   while(CIRC_CNT(cb->head, cb->tail, CB_MAX) >= 1)
   {
     struct ct_worker_info *ct_work_info;
     ct_work_info = &((struct ct_worker_info *)cb->buf)[cb->tail];
     ct = ct_work_info->ct;
     event = ct_work_info->event;
     smp_read_barrier_depends();
     switch(event)
     {
        case TI_CT_ENTRY_CREATED:
	  /*Do nothing. When there is a connection tracking entry getting created,the ARM side
	   *init_conntrack generates this event to PP HIL layer.The HIL profile sets the
	   *ti_pp_status_flag to TI_PP_BYPASS if this connection is associated to an ALG.
	   *Later, for any new connection nf_conntrack_in at ARM will check for this flag and
	   *sets the SKB PP_INFO flag to TI_HIL_PACKET_FLAG_PP_SESSION_BYPASS to prevent
	   *HIL layer from creating the session for this ALG connection.
	   *We don't need to sync the TI_CT_ENTRY_CREATED event with ARM as the SKB PP_INFO
	   *flag set/reset is handled locally by ARM.
	   */
        break;
        case TI_CT_DEATH_BY_TIMEOUT:
	   /*memset(&conntrack_tuple_info,0,sizeof(struct mrpc_conntrack_tuple_info));*/

	   /*Copy required tuple information from timeout ct to conntrack_tuple_info.
	    *This will be MRPC'd to ARM conntrack server module to regenerate the HASH
	    *and fetch the ARM side CT record for this timeout connection */
	   copy_conntrack_tuple_info(&conntrack_tuple_info,ct);
	   DBG("CT Tag %d :proto %d zone %d TUPLE INFO: %pI4:%u->%pI4:%u/%u \n",
			 ntohl(conntrack_tuple_info.atomTag),
			 ntohs(conntrack_tuple_info.tuple.src.l3num),
			 nf_ct_zone(ct),
			 &conntrack_tuple_info.tuple.src.u3.ip,
			 conntrack_tuple_info.tuple.src.u.all,
			 &conntrack_tuple_info.tuple.dst.u3.ip,
			 conntrack_tuple_info.tuple.dst.u.all,
			 conntrack_tuple_info.tuple.dst.protonum);
	   /*Make mrpc_call to ARM to lookup connection tracking tuple*/
	   ct_mrpc_call(TI_CT_DEATH_BY_TIMEOUT_PROC, &conntrack_tuple_info, &mrpc_reply);
	   extend_timeout = ntohl(mrpc_reply.extend_timeout);
	   if(extend_timeout==1)
	   {
	    /* The flows are still being accelerated; so keep the connection tracking timer alive */
	     DBG("ARM replyed to extend timeout. set timer by 60 seconds.\n");
	    /*reset arm sync wait flag here. So that the nf_ct_delete will handle the 60 sec
	     *timeout properly.*/
	    ct->ct_tuple_arm_sync_wait=0;

	     extend_ct_time = (60 * HZ) + jiffies;

	     /*This CT timeout is extended by 60 seconds as the PP session exists in ARM.
	      * hope this CT record is still alive!.*/
	     mod_timer(&ct->timeout,extend_ct_time);
	   }
	   else
	   {
	     /* Connection tracking record not found at ARM. Session not getting acclerated.
	      * go-ahead and delete this CT at ATOM*/
	     DBG("ARM replyed to KILL conntrack record. delete record.\n");
	     ct->ti_pp_status_flag |= TI_PP_KILL_CONNTRACK;
	   }
        break;
        case TI_NPCPU_CONNTRACK_FLUSH:
           printk(KERN_DEBUG "CT FLUSH event generated.MRPC NPCPU to flush the sessions\n");
           ct_mrpc_call(TI_NPCPU_CONNTRACK_FLUSH_PROC, &conntrack_tuple_info, &mrpc_reply);
        break;
        default:
	   DBG("Connection tracking event not supported.");
     } //switch
     smp_mb();
     cb->tail = (cb->tail + 1) & (CB_MAX - 1);
   } //while
   return;
}

/*Name: ct_tuple_info_worker
 *Desc: CT event work queue handler. Submit CT event and CT record to the dedicated workqueue
 *      for further processing.
 *Input: notifier chain, CT event and Ptr to the timeout CT record.
 *Return: NOTIFY_DONE
 */
static int ct_tuple_info_worker(struct notifier_block *self, unsigned long event, void *ptr)
{
   struct ct_client_private *priv = this;
   struct ct_worker_info *ct_work_info;
   struct circ_buf *cb = &priv->ct_data;

   if(!CIRC_SPACE(cb->head, cb->tail, CB_MAX))
   {
     pr_err("Error: MRPC Buffer FULL:Success: %d Failure: %d CB Failure: %d\n",            
            priv->call_success_count,priv->call_failure_count,++priv->cb_alloc_failure_count);
     return notifier_from_errno(-ENOSPC);
   }
   /*get the CB location to store the connection tracking ptr and event information */
   ct_work_info = &((struct ct_worker_info *)cb->buf)[cb->head];
    
   if(event == TI_NPCPU_CONNTRACK_FLUSH) 
   {
      ct_work_info->ct = NULL;
   }
   else
   {
      ct_work_info->ct = (struct nf_conn *)ptr;
   }
   ct_work_info->event = event;
   smp_wmb();
   cb->head = (cb->head + 1) & (CB_MAX - 1);
   queue_work(priv->workQ, &priv->worker);
   return NOTIFY_DONE;
}

/*Name: create_data_buffer
 *Desc: creates and init the circular data buffer to handle connection tracking entry 
 *      and event info.
 *Input:NONE.
 *Return: 0 SUCCESS, -ENOMEM FAILURE
 */

static int create_data_buffer(struct ct_client_private *priv)
{
  struct ct_worker_info *ct_info;
  void *data_buff;

  priv->ct_data.head = 0;
  priv->ct_data.tail = 0;
  data_buff = kzalloc(sizeof(*ct_info) * CB_MAX, GFP_KERNEL);
  if(!data_buff)
  {
    return -ENOMEM;
  }
  priv->ct_data.buf = data_buff;
  return 0;
}
/*Name: nf_conn_info_event
 *Desc: Event notify function used by nf_conntrack module to post CT events to this module.
 *      conntrack_client_module.
 *Input:CT event and a ptr to the timeout CT record.
 */
nf_conn_info_event(unsigned long event, void *ptr)
{
   return atomic_notifier_call_chain(&ct_chain, event, ptr);
}
EXPORT_SYMBOL(nf_conn_info_event);

static ssize_t status_show(struct device *dev,
			   struct device_attribute *attr, char *buf)
{
   struct ct_client_private *priv = dev_get_drvdata(dev);

   if(!priv)
     return -EINVAL;

   return scnprintf(buf, PAGE_SIZE, "status ok.\nMRPC Success : %d\nMRPC Failure : %d\n" \
                                    "CB Failure : %d\n", \
                                     priv->call_success_count,\
                                     priv->call_failure_count,\
                                     priv->cb_alloc_failure_count);

}

static DEVICE_ATTR(status, S_IRUGO, status_show, NULL);

static struct attribute *ct_client_attrs[] = {
    &dev_attr_status.attr,
    NULL
};

static struct attribute_group ct_client_attrs_group = {
    .attrs = ct_client_attrs,
};

/* Name: ct_client_driver_probe
 * Desc: CT driver probe module
 * Input: platform device.
 */
static int ct_client_driver_probe(struct platform_device *pdev)
{
  struct ct_client_private *priv;
  int ret;

  priv = devm_kzalloc(&pdev->dev, sizeof(*priv), GFP_KERNEL);
  if(!priv) {
     pr_err("Memory Allocation Failed at ct_client_driver_probe");
     return -ENOMEM;
  }

  dev_set_drvdata(&pdev->dev,priv);
  priv->pdev = pdev;

  ret = sysfs_create_group(&priv->pdev->dev.kobj, &ct_client_attrs_group);
  if(ret) {
      pr_err("sysfs_create_group failed (ret=%d)", ret);
      return ret;
  }
  /*Create circular buffer to handle conntrack timeout MRPC request */
  ret = create_data_buffer(priv);
  if(ret) {
      pr_err("Conntrack MRPC circular data buffer creation and init failed.");
      goto out_remove_group;
  }

  priv->workQ = create_workqueue("Connection tracking MRPC worker");
  if(!priv->workQ) {
      pr_err("connection tracking MRPC workerqueue creation failed.");
      ret = -ENOMEM;
      goto out_remove_group;
  }
  /*Init workqueue*/ 
  INIT_WORK(&priv->worker, ct_tuple_info_fetcher);  

  priv->mrpc = mrpc_client_register(MRPC_RESERVED_ID_CONNTRACK,
				    "Connection Tracking Client");
  if(!priv->mrpc)
  {
    pr_err("Failed to register connection tracking MRPC client");
    ret = -ENODEV;
    goto out_destroy_workqueue;
  }

  /* register notifier here */
  atomic_notifier_chain_register(&ct_chain, &ct_info_notifier_block);
  priv->call_success_count = 0;
  priv->call_failure_count = 0;
  priv->cb_alloc_failure_count = 0;
  this = priv;
  return 0;

out_destroy_workqueue:
  flush_workqueue(priv->workQ);
  destroy_workqueue(priv->workQ);
out_remove_group:
  sysfs_remove_group(&priv->pdev->dev.kobj, &ct_client_attrs_group);
  return 0;
}

/* Name: ct_client_driver_remove
 * Desc: CT driver remove module.
 * Input: platform device.
 */
static int ct_client_driver_remove(struct platform_device *pdev)
{
  struct ct_client_private *priv = platform_get_drvdata(pdev);

  flush_workqueue(priv->workQ);
  destroy_workqueue(priv->workQ);
  mrpc_client_unregister(priv->mrpc);
  sysfs_remove_group(&priv->pdev->dev.kobj, &ct_client_attrs_group);
  dev_set_drvdata(&pdev->dev,NULL);
  this = NULL;
  return 0;
}

static struct platform_driver ct_client_driver = {
     .driver = {
	 .name = "ct_client_driver",
     },
     .probe = ct_client_driver_probe,
     .remove = ct_client_driver_remove
};

static struct platform_device *ct_client_device;

/**
 * Function Name: conntrack_client_init
 * Desc: Initialize the conntrack client MRPC driver
 * return : 0 for success, error code otherwise
 */
static int __init ct_client_driver_init(void)
{
  int ret;

  ret = platform_driver_register(&ct_client_driver);
  if(ret < 0) {
      pr_err("Failed to register ct_client_driver: %d\n",ret);
      return ret;
  }

  ct_client_device = platform_device_register_simple("ct_client_driver", -1, NULL, 0);
  if(IS_ERR(ct_client_device)) {
      pr_err("Failed to register ct_client_device\n");
      platform_driver_unregister(&ct_client_driver);
      return PTR_ERR(ct_client_device);
  }

  return 0;

}

/**
 * Function name: conntrack_client_exit
 * Desc: Remove the conntrack client module.
 * return: 0 for success, error code otherwise
 */
static void __exit ct_client_driver_exit(void)
{
    platform_device_unregister(ct_client_device);
    platform_driver_unregister(&ct_client_driver);
}

/******************************************************/
/**    Module Declarations                           **/
/******************************************************/
module_init(ct_client_driver_init);
module_exit(ct_client_driver_exit);
MODULE_AUTHOR("Intel Corporation");
MODULE_AUTHOR("Arunkumar Velayutham arunkumar.velayutham@intel.com");
MODULE_DESCRIPTION("Conntrack RPC over Mailbox");
MODULE_LICENSE("GPL");
MODULE_VERSION("1.0");
