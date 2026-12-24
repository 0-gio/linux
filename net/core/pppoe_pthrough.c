/*
 * PPPoE passthrough 
 * This module is used to pass through the PPPoE packets
 * 
 * Peter Wu 20050804
 */

#include <linux/netdevice.h>
#include <linux/proc_fs.h>

extern struct net_device *dev_get_by_name(struct net *net, const char *name);
extern int dev_set_promiscuity(struct net_device *dev, int inc);
extern int dev_queue_xmit(struct sk_buff *skb);

int pppoe_pt_enable = 0;

char pppoe_pt_landev[IFNAMSIZ];
char pppoe_pt_wandev[IFNAMSIZ];
#define ETH_TYPE_PPPOE_DISCOVERY	0x8863
#define ETH_TYPE_PPPOE_SESSION		0x8864

#define PTABLE_SIZE 	16
static int pthrough_idx = 0;
static unsigned char pthrough_table[PTABLE_SIZE][ETH_ALEN];

//20111113-START, I++
#define PPPOE_PROCFS_MAX_SIZE 	1024		//kernel usually allocates a page of memory (usually 4KB) for the data but we only allocte 1024 for thie proc
char pppoe_buffer[PPPOE_PROCFS_MAX_SIZE]; 	//The buffer used to store character for this proc
static unsigned long pppoe_buffer_size = 0;	//The size of the buffer
//20111113-END, I++

/* return 1, if we want to handle this packet, or
 * return 0, let other ones do this	 */
int pppoe_pthrough(struct sk_buff *skb)
{
	unsigned short proto;
	unsigned char *smac;
	unsigned char *dmac;
	struct net_device *dev;
	struct ethhdr *ethhdr;
	int i;

	/* check if pppoe pass through enabled or not
	 * if not set yet, just return and do nothing */
//	if (!pppoe_pt_enable) return 0;
	
	// check and forward packets
	ethhdr = (struct ethhdr *)skb_mac_header(skb);
	proto = ntohs(ethhdr->h_proto);
	dmac = ethhdr->h_dest;
	smac = ethhdr->h_source;

	if ((proto == ETH_TYPE_PPPOE_SESSION) || (proto == ETH_TYPE_PPPOE_DISCOVERY)) {
		if (strcmp(skb->dev->name, pppoe_pt_landev) == 0) {
//			if (!(skb->dev->flags & IFF_PROMISC)) {
//				skb->dev->flags |= IFF_PROMISC;
//			}
			//printk("%s[%d]: PPPoE OutGoing packet (%s), from [%02x:%02x:%02x:%02x:%02x:%02x]\n",
			//	__FUNCTION__, __LINE__, skb->dev->name, smac[0], smac[1], smac[2], smac[3], smac[4], smac[5]);
			for (i=0; i<pthrough_idx; i++) {
				if (!memcmp(pthrough_table[i], smac, ETH_ALEN)) {
					break;
				}
			}
			if (i == pthrough_idx) {
				memcpy(pthrough_table[i], smac, ETH_ALEN);
				pthrough_idx++;
				if (pthrough_idx >= PTABLE_SIZE) {
					//printk("%s[%d]: pthrough_table full!! (%d)\n", __FUNCTION__, __LINE__, pthrough_idx);
					pthrough_idx--;
				}
			}
			//printk("%s[%d]: skb->dev (%s -> %s), pthrough_table[%d] = [%02x:%02x:%02x:%02x:%02x:%02x]\n",
			//	__FUNCTION__, __LINE__, pppoe_pt_landev, pppoe_pt_wandev, i,
			//	pthrough_table[i][0], pthrough_table[i][1], pthrough_table[i][2],
			//	pthrough_table[i][3], pthrough_table[i][4], pthrough_table[i][5]);
			dev = dev_get_by_name(&init_net, pppoe_pt_wandev);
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
		if (strcmp(skb->dev->name, pppoe_pt_wandev) == 0) {
			//printk("%s[%d]: PPPoE Incoming packet (%s), to [%02x:%02x:%02x:%02x:%02x:%02x]\n",
			//	__FUNCTION__, __LINE__, skb->dev->name, dmac[0], dmac[1],dmac[2],dmac[3],dmac[4],dmac[5]);
			for (i=0; i<pthrough_idx; i++) {
				if (!memcmp(pthrough_table[i], dmac, ETH_ALEN)) {
					//printk("%s[%d]: table[%d] = [%02x:%02x:%02x:%02x:%02x:%02x]\n",
					//	__FUNCTION__, __LINE__, i,
					//	pthrough_table[i][0], pthrough_table[i][1], pthrough_table[i][2],
					//	pthrough_table[i][3], pthrough_table[i][4], pthrough_table[i][5]);
					dev = dev_get_by_name(&init_net, pppoe_pt_landev);
					if (!dev)
						return 0;
					else {
						skb->dev = dev;
						dev_put(skb->dev);
					}
					skb_push(skb, ETH_HLEN);
					dev_queue_xmit(skb);
					return 1;
				}
			}
		}
	}

	return 0;
}

int proc_pppoe_read(char *page, char **start, off_t off, int count, int *eof, void *data)
{
	int ret=0;
	if (pppoe_pt_enable) {
		ret = sprintf(page, "%s,%s\n", pppoe_pt_landev, pppoe_pt_wandev);
	} else {
		ret = sprintf(page, "null,null\n");
	}

	return ret;
}

#define isCHAR(x) ((x >= 'a') && (x <= 'z')) ? 1:((x >= '0') && (x <= '9')) ? 1:((x >= 'A') && (x <= 'Z')) ? 1:(x == '.') ? 1:0
int proc_pppoe_write(struct file *file, const char * buffer, unsigned long count, void *data)
{
	char *pt;
	struct net_device *dev;

// 20111113-START, I++, old-style, not safe and lvalue compile error.
	int i = 0;
	/* get buffer size */
	pppoe_buffer_size = count;
		if (pppoe_buffer_size > PPPOE_PROCFS_MAX_SIZE ) {
			pppoe_buffer_size = PPPOE_PROCFS_MAX_SIZE;
	}

    /* copy data to the pppoe_buffer */
    if ( copy_from_user(pppoe_buffer, buffer, pppoe_buffer_size) ) {
		pppoe_pt_enable = 0;
		memset(pppoe_pt_landev, 0x0, sizeof (pppoe_pt_landev));
		memset(pppoe_pt_wandev, 0x0, sizeof (pppoe_pt_wandev));
        return -EFAULT;
    }
// 20111113-END, I++, old-style, not safe and lvalue compile error.

	if (pppoe_pt_enable) {
		pppoe_pt_enable = 0;
		if ((dev = dev_get_by_name(&init_net, pppoe_pt_landev))) {
			dev_set_promiscuity(dev, -1);
			dev_put(dev);
		}
		if ((dev = dev_get_by_name(&init_net, pppoe_pt_wandev))) {
			dev_set_promiscuity(dev, -1);
			dev_put(dev);
		}
	}

	/* we expect that pppoe_buffer contain format of "landev_name,wandev_name" */
	memset(pppoe_pt_landev, 0x0, sizeof (pppoe_pt_landev));
	for (pt=pppoe_pt_landev; pppoe_buffer[i] && (pppoe_buffer[i] != ','); i++) {
		if ((pppoe_buffer[i] != ' ') && isCHAR(pppoe_buffer[i])) {
			*pt = pppoe_buffer[i];
			pt++;
		}
	}
	
	if (!(pppoe_buffer[i])) {
		//printk("pppoe_buffer[i] is NULL.\n");
		goto ppw_failed;
	}
	
	memset(pppoe_pt_wandev, 0x0, sizeof (pppoe_pt_wandev));
	for (pt=pppoe_pt_wandev, i++; pppoe_buffer[i]; i++) {
		if ((pppoe_buffer[i] != ' ') && isCHAR(pppoe_buffer[i])) {
			*pt = pppoe_buffer[i];
			pt++;
		}
	}
	
	if (!(dev = dev_get_by_name(&init_net, pppoe_pt_landev))) {
		//printk("fail to dev_get_by_name (%s)\n",pppoe_pt_landev);
		goto ppw_failed;
	}
	else {
		dev_set_promiscuity(dev, 1);
		dev_put(dev);
	}
	if (!(dev = dev_get_by_name(&init_net, pppoe_pt_wandev))) {
		//printk("fail to dev_get_by_name (%s)\n",pppoe_pt_wandev);
		goto ppw_failed;
	}
	else {
		dev_set_promiscuity(dev, 1);
		dev_put(dev);
	}
	
	pppoe_pt_enable = 1;
	printk("pppoe pass through (%s<->%s)\n",pppoe_pt_landev, pppoe_pt_wandev);
	return count;
	
ppw_failed:
	pppoe_pt_enable = 0;
	memset(pppoe_pt_landev, 0x0, sizeof (pppoe_pt_landev));
	memset(pppoe_pt_wandev, 0x0, sizeof (pppoe_pt_wandev));
	printk("failed\n");

	return count;
}

