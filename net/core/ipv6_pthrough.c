/*
 * IPv6 passthrough 
 * This module is used to pass through the IPv6 packets
 * 
 * Peter Wu 20050804
 */

#include <linux/netdevice.h>
#include <linux/proc_fs.h>

extern struct net_device *dev_get_by_name(struct net *net, const char *name);
extern int dev_set_promiscuity(struct net_device *dev, int inc);
extern int dev_queue_xmit(struct sk_buff *skb);

int ipv6_pt_enable = 0;

char ipv6_pt_landev[IFNAMSIZ];
char ipv6_pt_wandev[IFNAMSIZ];
#define ETH_TYPE_IPV6	0x86dd

//#define PTABLE_SIZE 	16
//static int pthrough_idx = 0;
//static unsigned char pthrough_table[PTABLE_SIZE][ETH_ALEN];

//20111113-START, I++
#define IPV6_PROCFS_MAX_SIZE 	1024		//kernel usually allocates a page of memory (usually 4KB) for the data but we only allocte 1024 for thie proc
char ipv6_buffer[IPV6_PROCFS_MAX_SIZE]; 	//The buffer used to store character for this proc
static unsigned long ipv6_buffer_size = 0;	//The size of the buffer
//20111113-END, I++

/* return 1, if we want to handle this packet, or
 * return 0, let other ones do this	 */
int ipv6_pthrough(struct sk_buff *skb)
{
	unsigned short proto;
	unsigned char *smac;
	unsigned char *dmac;
	struct net_device *dev;

	/* check if ipv6 pass through enabled or not
	 * if not set yet, just return and do nothing */
	if (!ipv6_pt_enable) return 0;
	
	// check and forward packets
	// 20111111 Titan Liu -- Looks like the definition of sk_buff is different with sample code. Thus I change to ours.
	//proto = 0x100*(skb->mac.raw[12]) + skb->mac.raw[13];
	//dmac = skb->mac.raw;
	proto = 0x100*(skb->mac_header[12]) + skb->mac_header[13];
	dmac = skb->data;
	smac = dmac + 6;
//	proto = skb->mac.ethernet->h_proto;
//	smac = skb->mac.ethernet->h_source;
//	dmac = skb->mac.ethernet->h_dest;

	if (proto == ETH_TYPE_IPV6) {
		if (strcmp(skb->dev->name, ipv6_pt_landev) == 0) {
			//printk("PeTeR: OutGoing packet (%s)\n", skb->dev->name);
			//printk("PeTeR: skb->dev (%s->%s)\n", landev_name, wandev_name);
			dev = dev_get_by_name(&init_net, ipv6_pt_wandev);
			if (!dev)
				return 0;
			else {
				skb->dev=dev;
				dev_put(skb->dev);
			}
			skb_push(skb, ETH_HLEN);
			dev_queue_xmit(skb);
			return 1;
		}
		if (strcmp(skb->dev->name, ipv6_pt_wandev) == 0) {
			//printk("PeTeR: PPPoE Incoming packet (%s)\n", skb->dev->name);
			dev = dev_get_by_name(&init_net, ipv6_pt_landev);
			if (!dev)
				return 0;
			else {
				skb->dev=dev;
				dev_put(skb->dev);
			}
			skb_push(skb, ETH_HLEN);
			dev_queue_xmit(skb);
			return 1;
		}
	}

	return 0;
}

int proc_ipv6_read(char *page, char **start, off_t off, int count, int *eof, void *data)
{
	int ret=0;
	if (ipv6_pt_enable) {
		ret = sprintf(page, "%s,%s\n", ipv6_pt_landev, ipv6_pt_wandev);
	} else {
		ret = sprintf(page, "null,null\n");
	}

	return ret;
}

#define isCHAR(x) ((x >= 'a') && (x <= 'z')) ? 1:((x >= '0') && (x <= '9')) ? 1:((x >= 'A') && (x <= 'Z')) ? 1:(x == '.') ? 1:0
int proc_ipv6_write(struct file *file, const char * buffer, unsigned long count, void *data)
{
	char *pt;
	struct net_device *dev;

// 20111113-START, I++, old-style, not safe and lvalue compile error.
	int i = 0;
	/* get buffer size */
	ipv6_buffer_size = count;
		if (ipv6_buffer_size > IPV6_PROCFS_MAX_SIZE ) {
			ipv6_buffer_size = IPV6_PROCFS_MAX_SIZE;
	}

    /* copy data to the ipv6_buffer */
    if ( copy_from_user(ipv6_buffer, buffer, ipv6_buffer_size) ) {
		ipv6_pt_enable = 0;
		memset(ipv6_pt_landev, 0x0, sizeof (ipv6_pt_landev));
		memset(ipv6_pt_wandev, 0x0, sizeof (ipv6_pt_wandev));
        return -EFAULT;
    }
// 20111113-END, I++, old-style, not safe and lvalue compile error.

	if (ipv6_pt_enable) {
		ipv6_pt_enable = 0;
		if ((dev = dev_get_by_name(&init_net, ipv6_pt_landev))) {
			dev_set_promiscuity(dev, -1);
			dev_put(dev);
		}
		if ((dev = dev_get_by_name(&init_net, ipv6_pt_wandev))) {
			dev_set_promiscuity(dev, -1);
			dev_put(dev);
		}
	}

	/* we expect that ipv6_buffer contain format of "landev_name,wandev_name" */
	memset(ipv6_pt_landev, 0x0, sizeof (ipv6_pt_landev));
	for (pt=ipv6_pt_landev; ipv6_buffer[i] && (ipv6_buffer[i] != ','); i++) {
		if ((ipv6_buffer[i] != ' ') && isCHAR(ipv6_buffer[i])) {
			*pt = ipv6_buffer[i];
			pt++;
		}
	}

	if (!(ipv6_buffer[i])) {
		//printk("ipv6_buffer[i] is NULL.\n");
		goto ppw_failed;
	}

	memset(ipv6_pt_wandev, 0x0, sizeof (ipv6_pt_wandev));
	for (pt=ipv6_pt_wandev, i++; ipv6_buffer[i]; i++) {
		if ((ipv6_buffer[i] != ' ') && isCHAR(ipv6_buffer[i])) {
			*pt = ipv6_buffer[i];
			pt++;
		}
	}

	if (!(dev = dev_get_by_name(&init_net, ipv6_pt_landev))) {
		//printk("fail to dev_get_by_name (%s)\n",ipv6_pt_landev);
		goto ppw_failed;
	}
	else {
		dev_set_promiscuity(dev, 1);
		dev_put(dev);
	}
	if (!(dev = dev_get_by_name(&init_net, ipv6_pt_wandev))) {
		//printk("fail to dev_get_by_name (%s)\n",ipv6_pt_wandev);
		goto ppw_failed;
	}
	else {
		dev_set_promiscuity(dev, 1);
		dev_put(dev);
	}
	
	ipv6_pt_enable = 1;
	printk("ipv6 pass through (%s<->%s)\n",ipv6_pt_landev, ipv6_pt_wandev);
	return count;
	
ppw_failed:
	ipv6_pt_enable = 0;
	memset(ipv6_pt_landev, 0x0, sizeof (ipv6_pt_landev));
	memset(ipv6_pt_wandev, 0x0, sizeof (ipv6_pt_wandev));
	printk("failed\n");

	return count;
}
