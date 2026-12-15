/*
 *	Ioctl handler
 *	Linux ethernet bridge
 *
 *	Authors:
 *	Lennert Buytenhek		<buytenh@gnu.org>
 *
 *	This program is free software; you can redistribute it and/or
 *	modify it under the terms of the GNU General Public License
 *	as published by the Free Software Foundation; either version
 *	2 of the License, or (at your option) any later version.
 */

#include <linux/capability.h>
#include <linux/kernel.h>
#include <linux/if_bridge.h>
#include <linux/netdevice.h>
#include <linux/slab.h>
#include <linux/times.h>
#include <net/net_namespace.h>
#include <asm/uaccess.h>
#include "br_private.h"

// { Appended yb L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13
static void DeleteAllowMacList( struct net_bridge_port *p,  unsigned char * a_macaddr)
{
	struct MacList * crtMacList = p->allowMacList;
	struct MacList * bfrMacList = p->allowMacList;
	while( crtMacList != NULL ){
		if( 0 == memcmp(crtMacList->MacAddr, a_macaddr, ETH_ALEN) ){
			if( crtMacList == p->allowMacList){
				//先頭
				p->allowMacList = crtMacList->next;
			}else{
				bfrMacList->next = crtMacList->next;
			}
			kfree(crtMacList);
			break;
		}
		bfrMacList = crtMacList;
		crtMacList = crtMacList->next;
	}
	return;
}

static int AppendAllowMacList( struct net_bridge_port *p,  unsigned char * a_macaddr)
{
	int iRet = 0;
	int iAddFlg = 1 ;
	int iCnt=0;

	struct MacList * newMacList ;
	struct MacList * TopMacList = p->allowMacList;


	if( TopMacList == NULL ){
		// 先頭
		newMacList = kmalloc(sizeof(struct MacList), GFP_KERNEL);
		if( newMacList != NULL ){
			p->allowMacList = newMacList;
			memcpy(newMacList->MacAddr, a_macaddr, ETH_ALEN);
			newMacList->next = NULL;
			/* printk("#append:");
			int j;
			for( j=0; j<ETH_ALEN ; j++ ){
				printk( "%02x ", newMacList->MacAddr[j] );
			}
			printk("\n"); */
			iRet = 1;
		}else{
			printk("* AllowMacList kmalloc failed.\n");
		}
	} else {
		struct MacList * crtMacList = TopMacList;
		struct MacList * bfrMacList = TopMacList;
		while( crtMacList != NULL ){
			iCnt++;
			// 重複登録はしないでね
			if( 0 == memcmp(crtMacList->MacAddr, a_macaddr, ETH_ALEN)){
				printk("already insert.\n");
				iAddFlg=0;
				iRet = 1;
				break;
			}
			if( iCnt > MAX_PORTSEP_MACADDR ){
				printk("No More Space.\n");
				iAddFlg=0;
				iRet = 1;
				break;
			}
			bfrMacList = crtMacList;
			crtMacList = crtMacList->next;
		}
		if( iAddFlg ){
			newMacList = kmalloc(sizeof(struct MacList), GFP_KERNEL);
			if( newMacList != NULL ){
				bfrMacList->next = newMacList;
				memcpy(newMacList->MacAddr, a_macaddr, ETH_ALEN);
				newMacList->next = NULL;
				iRet = 1;
			}else{
				printk("* AllowMacList kmalloc failed.\n");
			}
		}
	}
	return iRet;
}
// } Appended yb L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13

/* called with RTNL */
static int get_bridge_ifindices(struct net *net, int *indices, int num)
{
	struct net_device *dev;
	int i = 0;

	for_each_netdev(net, dev) {
		if (i >= num)
			break;
		if (dev->priv_flags & IFF_EBRIDGE)
			indices[i++] = dev->ifindex;
	}

	return i;
}

/* called with RTNL */
static void get_port_ifindices(struct net_bridge *br, int *ifindices, int num)
{
	struct net_bridge_port *p;

	list_for_each_entry(p, &br->port_list, list) {
		if (p->port_no < num)
			ifindices[p->port_no] = p->dev->ifindex;
	}
}

/*
 * Format up to a page worth of forwarding table entries
 * userbuf -- where to copy result
 * maxnum  -- maximum number of entries desired
 *            (limited to a page for sanity)
 * offset  -- number of records to skip
 */
static int get_fdb_entries(struct net_bridge *br, void __user *userbuf,
			   unsigned long maxnum, unsigned long offset)
{
	int num;
	void *buf;
	size_t size;

	/* Clamp size to PAGE_SIZE, test maxnum to avoid overflow */
	if (maxnum > PAGE_SIZE/sizeof(struct __fdb_entry))
		maxnum = PAGE_SIZE/sizeof(struct __fdb_entry);

	size = maxnum * sizeof(struct __fdb_entry);

	buf = kmalloc(size, GFP_USER);
	if (!buf)
		return -ENOMEM;

	num = br_fdb_fillbuf(br, buf, maxnum, offset);
	if (num > 0) {
		if (copy_to_user(userbuf, buf, num*sizeof(struct __fdb_entry)))
			num = -EFAULT;
	}
	kfree(buf);

	return num;
}

/* called with RTNL */
#ifdef CONFIG_BUFFALO /* for IPv6/PPPoE Path throw */
static int add_del_if(struct net_bridge *br, int ifindex, int isadd, unsigned long rule)
#else
static int add_del_if(struct net_bridge *br, int ifindex, int isadd)
#endif
{
	struct net_device *dev;
	int ret;

	if (!capable(CAP_NET_ADMIN))
		return -EPERM;

	dev = __dev_get_by_index(dev_net(br->dev), ifindex);
	if (dev == NULL)
		return -EINVAL;

	if (isadd)
#ifdef CONFIG_BUFFALO /* for IPv6/PPPoE Path throw */
// Merged by shatakeyama @ NTT-DATA-ITEC (2008/06/26)
// modified BUFFALO 080709 
//		ret = br_add_if(br, dev, 0 /* BRCTL_RULE_FORWARD_ALL */);
{
printk("add_if %08X ***************************\n", rule);
		ret = br_add_if(br, dev, rule);
}
#else
		ret = br_add_if(br, dev);
#endif
	else
		ret = br_del_if(br, dev);

	return ret;
}

/*
 * Legacy ioctl's through SIOCDEVPRIVATE
 * This interface is deprecated because it was too difficult to
 * to do the translation for 32/64bit ioctl compatability.
 */
static int old_dev_ioctl(struct net_device *dev, struct ifreq *rq, int cmd)
{
	struct net_bridge *br = netdev_priv(dev);
	unsigned long args[4];

	if (copy_from_user(args, rq->ifr_data, sizeof(args)))
		return -EFAULT;

	switch (args[0]) {
	case BRCTL_ADD_IF:
	case BRCTL_DEL_IF:
// { modified BUFFALO 080623 for IPv6/PPPoE Path throw
		printk("debug : Enter [BRCTL_ADD_IF] \n");
#ifdef CONFIG_BUFFALO /* for IPv6/PPPoE Path throw */
		return add_del_if(br, args[1], args[0] == BRCTL_ADD_IF, BRCTL_RULE_FORWARD_ALL);
#else
		return add_del_if(br, args[1], args[0] == BRCTL_ADD_IF);
#endif
// } modified BUFFALO 080623 for IPv6/PPPoE Path throw

// { add BUFFALO 080623 for IPv6/PPPoE Path throw
#ifdef CONFIG_BUFFALO
	case BRCTL_ADD_RULE_IF:
		printk("debug : Enter [BRCTL_ADD_RULE_IF] \n");
		return add_del_if(br, args[1], 1 /* ADD_IF */, args[2]);
#endif
// } add BUFFALO 080623 for IPv6/PPPoE Path throw

	case BRCTL_GET_BRIDGE_INFO:
	{
		struct __bridge_info b;

		memset(&b, 0, sizeof(struct __bridge_info));
		rcu_read_lock();
		memcpy(&b.designated_root, &br->designated_root, 8);
		memcpy(&b.bridge_id, &br->bridge_id, 8);
		b.root_path_cost = br->root_path_cost;
		b.max_age = jiffies_to_clock_t(br->max_age);
		b.hello_time = jiffies_to_clock_t(br->hello_time);
		b.forward_delay = br->forward_delay;
		b.bridge_max_age = br->bridge_max_age;
		b.bridge_hello_time = br->bridge_hello_time;
		b.bridge_forward_delay = jiffies_to_clock_t(br->bridge_forward_delay);
		b.topology_change = br->topology_change;
		b.topology_change_detected = br->topology_change_detected;
		b.root_port = br->root_port;

		b.stp_enabled = (br->stp_enabled != BR_NO_STP);
		b.ageing_time = jiffies_to_clock_t(br->ageing_time);
		b.hello_timer_value = br_timer_value(&br->hello_timer);
		b.tcn_timer_value = br_timer_value(&br->tcn_timer);
		b.topology_change_timer_value = br_timer_value(&br->topology_change_timer);
		b.gc_timer_value = br_timer_value(&br->gc_timer);
		rcu_read_unlock();

		if (copy_to_user((void __user *)args[1], &b, sizeof(b)))
			return -EFAULT;

		return 0;
	}

	case BRCTL_GET_PORT_LIST:
	{
		int num, *indices;

		num = args[2];
		if (num < 0)
			return -EINVAL;
		if (num == 0)
			num = 256;
		if (num > BR_MAX_PORTS)
			num = BR_MAX_PORTS;

		indices = kcalloc(num, sizeof(int), GFP_KERNEL);
		if (indices == NULL)
			return -ENOMEM;

		get_port_ifindices(br, indices, num);
		if (copy_to_user((void __user *)args[1], indices, num*sizeof(int)))
			num =  -EFAULT;
		kfree(indices);
		return num;
	}

	case BRCTL_SET_BRIDGE_FORWARD_DELAY:
		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		spin_lock_bh(&br->lock);
		br->bridge_forward_delay = clock_t_to_jiffies(args[1]);
		if (br_is_root_bridge(br))
			br->forward_delay = br->bridge_forward_delay;
		spin_unlock_bh(&br->lock);
		return 0;

	case BRCTL_SET_BRIDGE_HELLO_TIME:
	{
		unsigned long t = clock_t_to_jiffies(args[1]);
		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		if (t < HZ)
			return -EINVAL;

		spin_lock_bh(&br->lock);
		br->bridge_hello_time = t;
		if (br_is_root_bridge(br))
			br->hello_time = br->bridge_hello_time;
		spin_unlock_bh(&br->lock);
		return 0;
	}

	case BRCTL_SET_BRIDGE_MAX_AGE:
		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		spin_lock_bh(&br->lock);
		br->bridge_max_age = clock_t_to_jiffies(args[1]);
		if (br_is_root_bridge(br))
			br->max_age = br->bridge_max_age;
		spin_unlock_bh(&br->lock);
		return 0;

	case BRCTL_SET_AGEING_TIME:
		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		br->ageing_time = clock_t_to_jiffies(args[1]);
		return 0;

	case BRCTL_GET_PORT_INFO:
	{
		struct __port_info p;
		struct net_bridge_port *pt;

		rcu_read_lock();
		if ((pt = br_get_port(br, args[2])) == NULL) {
			rcu_read_unlock();
			return -EINVAL;
		}

		memset(&p, 0, sizeof(struct __port_info));
		memcpy(&p.designated_root, &pt->designated_root, 8);
		memcpy(&p.designated_bridge, &pt->designated_bridge, 8);
		p.port_id = pt->port_id;
		p.designated_port = pt->designated_port;
		p.path_cost = pt->path_cost;
		p.designated_cost = pt->designated_cost;
		p.state = pt->state;
		p.top_change_ack = pt->topology_change_ack;
		p.config_pending = pt->config_pending;
		p.message_age_timer_value = br_timer_value(&pt->message_age_timer);
		p.forward_delay_timer_value = br_timer_value(&pt->forward_delay_timer);
		p.hold_timer_value = br_timer_value(&pt->hold_timer);

		rcu_read_unlock();

		if (copy_to_user((void __user *)args[1], &p, sizeof(p)))
			return -EFAULT;

		return 0;
	}

	case BRCTL_SET_BRIDGE_STP_STATE:
		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		br_stp_set_enabled(br, args[1]);
		return 0;

	case BRCTL_SET_BRIDGE_PRIORITY:
		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		spin_lock_bh(&br->lock);
		br_stp_set_bridge_priority(br, args[1]);
		spin_unlock_bh(&br->lock);
		return 0;

	case BRCTL_SET_PORT_PRIORITY:
	{
		struct net_bridge_port *p;
		int ret = 0;

		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		if (args[2] >= (1<<(16-BR_PORT_BITS)))
			return -ERANGE;

		spin_lock_bh(&br->lock);
		if ((p = br_get_port(br, args[1])) == NULL)
			ret = -EINVAL;
		else
			br_stp_set_port_priority(p, args[2]);
		spin_unlock_bh(&br->lock);
		return ret;
	}

	case BRCTL_SET_PATH_COST:
	{
		struct net_bridge_port *p;
		int ret = 0;

		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		if ((p = br_get_port(br, args[1])) == NULL)
			ret = -EINVAL;
		else
			br_stp_set_path_cost(p, args[2]);

		return ret;
	}

	case BRCTL_GET_FDB_ENTRIES:
		return get_fdb_entries(br, (void __user *)args[1],
				       args[2], args[3]);

#ifdef CONFIG_BUFFALO
// { Appended by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13 
// { Appendec by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/27
	case BRCTL_SET_PORT_SEPARATE_IPV6:
	{
		struct net_bridge_port *p;
		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		if( args[2] ){
			p->chkExtend |= BRCTL_PORTSEP_IPV6 ;
		}else{
			p->chkExtend &= ~BRCTL_PORTSEP_IPV6 ;
		}
		return 0;
	}

	case BRCTL_SET_PORT_SEPARATE_PPPOE:
	{
		struct net_bridge_port *p;
		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		if( args[2] ){
			p->chkExtend |= BRCTL_PORTSEP_PPPOE ;
		}else{
			p->chkExtend &= ~BRCTL_PORTSEP_PPPOE ;
		}
		return 0;
	}
// } Appendec by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/27

	case BRCTL_SET_PORT_SEPARATE_ARP:
	{
		struct net_bridge_port *p;
		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		if( args[2] ){
			p->chkExtend |= BRCTL_PORTSEP_ARP ;
		}else{
			p->chkExtend &= ~BRCTL_PORTSEP_ARP ;
		}
		return 0;
	}

	case BRCTL_SET_PORT_SEPARATE_DHCP:
	{
		struct net_bridge_port *p;
		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		if( args[2] ){
			p->chkExtend |= BRCTL_PORTSEP_DHCP ;
		}else{
			p->chkExtend &= ~BRCTL_PORTSEP_DHCP ;
		}
		return 0;
	}

	case BRCTL_SET_PORT_SEPARATE_MAC:
	{
		struct net_bridge_port *p;
		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		if( args[2] ){
			p->chkExtend |= BRCTL_PORTSEP_MAC ;
		}else{
			p->chkExtend &= ~BRCTL_PORTSEP_MAC ;
		}
		return 0;
	}

	case BRCTL_ADD_PORT_SEPARATE_MACADDR:
	{
		struct net_bridge_port *p;
		unsigned char MacAddr[ETH_ALEN];

		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		copy_from_user(MacAddr, args[2], ETH_ALEN);
		AppendAllowMacList( p, MacAddr );

		return 0;
	}

	case BRCTL_DEL_PORT_SEPARATE_MACADDR:
	{
		struct net_bridge_port *p;
		unsigned char MacAddr[ETH_ALEN];

		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		copy_from_user(MacAddr, args[2], ETH_ALEN);

		DeleteAllowMacList( p, MacAddr );
		return 0;
	}

	case BRCTL_FLUSH_PORT_SEPARATE_MACADDR:
	{
		struct net_bridge_port *p;

		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		br_stp_flushMacList(p);

	}

	case BRCTL_GET_PORT_SEPARATE_EXTENTION:
	{
	//arg0   : port-number,
	//return : BitFlg / Maclist
		int ExtendFlg;
		struct net_bridge_port *p;
		struct MacList * crtMacList;
		struct ifPortSepMacAddr IfMacaddr;

		if ((p = br_get_port(br, args[2])) == NULL)
			return -EINVAL;

		ExtendFlg = p->chkExtend;
		crtMacList = p->allowMacList;

		memset(&IfMacaddr, 0, sizeof(struct ifPortSepMacAddr));
		
		while( crtMacList != NULL ){
			memcpy(IfMacaddr.MacAddr[IfMacaddr.iListNum], crtMacList->MacAddr, ETH_ALEN);
			IfMacaddr.iListNum++;
			crtMacList = crtMacList->next;
			if( IfMacaddr.iListNum >= MAX_PORTSEP_MACADDR ){
				//Safe Code.
				printk("Toomany Macaddress.\n");
				break;
			}
		}

		if (copy_to_user((void *)args[1], &ExtendFlg, sizeof(int)))
			return -EFAULT;

		if (copy_to_user((void *)args[3], &IfMacaddr, sizeof(struct ifPortSepMacAddr)))
			return -EFAULT;

		return 0;
	}
// } Appended by L.Mizoguchi @ NTT-DATA-ITEC 2009/11/13 
// Merged by shatakeyama @ NTT-DATA-ITEC (2008/06/26)
	case BRCTL_SET_PORT_SEPARATE:
	{
	//arg0 : port-number,
	//arg1 : 1=separate enable, 0=separate disable(default)
	//return : 0:success, -EINVAL

		struct net_bridge_port *p;

		if ((p = br_get_port(br, args[1])) == NULL)
			return -EINVAL;

		p->separete = args[2];
		return 0;
	}
	case BRCTL_GET_PORT_SEPARATE:
	{
	//arg0   : port-number,
	//return : 1=separate enable, 0=separate disable(default)
		struct net_bridge_port *p;
		int separete_state = 0;
		
		if ((p = br_get_port(br, args[2])) == NULL)
			return -EINVAL;

		separete_state = p->separete;
		
		if (copy_to_user((void *)args[1], &separete_state, sizeof(int)))
			return -EFAULT;

		return 0;
	}
#endif
// { add BUFFALO 070827 for mcast snoop
#ifdef CONFIG_BUFFALO
	default:
		if(br_ioctl_device_hook)
			return br_ioctl_device_hook(br, args[0], args[1], args[2], args[3]);
#endif
// } add BUFFALO 070827 for mcast snoop
	}

	return -EOPNOTSUPP;
}

static int old_deviceless(struct net *net, void __user *uarg)
{
	unsigned long args[3];

	if (copy_from_user(args, uarg, sizeof(args)))
		return -EFAULT;

	switch (args[0]) {
	case BRCTL_GET_VERSION:
		return BRCTL_VERSION;

	case BRCTL_GET_BRIDGES:
	{
		int *indices;
		int ret = 0;

		if (args[2] >= 2048)
			return -ENOMEM;
		indices = kcalloc(args[2], sizeof(int), GFP_KERNEL);
		if (indices == NULL)
			return -ENOMEM;

		args[2] = get_bridge_ifindices(net, indices, args[2]);

		ret = copy_to_user((void __user *)args[1], indices, args[2]*sizeof(int))
			? -EFAULT : args[2];

		kfree(indices);
		return ret;
	}

	case BRCTL_ADD_BRIDGE:
	case BRCTL_DEL_BRIDGE:
	{
		char buf[IFNAMSIZ];

		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		if (copy_from_user(buf, (void __user *)args[1], IFNAMSIZ))
			return -EFAULT;

		buf[IFNAMSIZ-1] = 0;

		if (args[0] == BRCTL_ADD_BRIDGE)
			return br_add_bridge(net, buf);

		return br_del_bridge(net, buf);
	}
	}

	return -EOPNOTSUPP;
}

int br_ioctl_deviceless_stub(struct net *net, unsigned int cmd, void __user *uarg)
{
	switch (cmd) {
	case SIOCGIFBR:
	case SIOCSIFBR:
		return old_deviceless(net, uarg);

	case SIOCBRADDBR:
	case SIOCBRDELBR:
	{
		char buf[IFNAMSIZ];

		if (!capable(CAP_NET_ADMIN))
			return -EPERM;

		if (copy_from_user(buf, uarg, IFNAMSIZ))
			return -EFAULT;

		buf[IFNAMSIZ-1] = 0;
		if (cmd == SIOCBRADDBR)
			return br_add_bridge(net, buf);

		return br_del_bridge(net, buf);
	}
	}
	return -EOPNOTSUPP;
}

int br_dev_ioctl(struct net_device *dev, struct ifreq *rq, int cmd)
{
	struct net_bridge *br = netdev_priv(dev);

	switch(cmd) {
	case SIOCDEVPRIVATE:
		return old_dev_ioctl(dev, rq, cmd);

	case SIOCBRADDIF:
	case SIOCBRDELIF:
// { modified BUFFALO 080623 for IPv6/PPPoE Path throw
#ifdef CONFIG_BUFFALO
		return add_del_if(br, rq->ifr_ifindex, cmd == SIOCBRADDIF, BRCTL_RULE_FORWARD_ALL);
#else
		return add_del_if(br, rq->ifr_ifindex, cmd == SIOCBRADDIF);
#endif
// } modified BUFFALO 080623 for IPv6/PPPoE Path throw
	}

	br_debug(br, "Bridge does not support ioctl 0x%x\n", cmd);
	return -EOPNOTSUPP;
}
