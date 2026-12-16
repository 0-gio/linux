#ifndef RTL_FBHWNAT_API_H
#define RRT_FBHWNAT_API_H

#include <linux/list.h>
#include <linux/skbuff.h>
#include <net/netfilter/nf_conntrack.h>
#include <linux/netfilter/nf_conntrack_tuple_common.h>
#include <net/rtl/rtl_types.h>
#include "rtl_fbHwnat_internals.h"

#define RTL_FBHWNAT_TYPE_L2_LAN_TO_WAN	RTL865X_HWNAT_TYPE_L2_LAN_TO_WAN
#define RTL_FBHWNAT_TYPE_L2_WAN_TO_LAN	RTL865X_HWNAT_TYPE_L2_WAN_TO_LAN
#define RTL_FBHWNAT_TYPE_L2_LAN_TO_LAN	RTL865X_HWNAT_TYPE_L2_LAN_TO_LAN
#define RTL_FBHWNAT_TYPE_L34_LAN_TO_WAN	RTL865X_HWNAT_TYPE_L34_LAN_TO_WAN
#define RTL_FBHWNAT_TYPE_L34_WAN_TO_LAN	RTL865X_HWNAT_TYPE_L34_WAN_TO_LAN

#define RTL_FBHWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN	RTL865X_HWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN
#define RTL_FBHWNAT_OUTPUTQOS_TYPE_BYEGRESSVLAN	RTL865X_HWNAT_OUTPUTQOS_TYPE_BYEGRESSVLAN

#define RTL_FBHWNAT_RECORD_TYPE_MULTICAST	0x1
#define RTL_FBHWNAT_RECORD_TYPE_L2UNICAST	0x1

typedef struct rtl_fbHwnat_API_L2Unicast_entry
{
	rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t hwnat_data;

	/* linked list */
	struct list_head L2EntryList;
}rtl_fbHwnat_API_L2Unicast_entry_t;

typedef struct rtl_fbHwnat_API_L34Unicast_entry
{

	rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t hwnat_data;
	struct nf_conn *record_ct;

	/* linked list */
	struct list_head L34EntryList;
}rtl_fbHwnat_API_L34Unicast_entry_t;

typedef struct rtl_fbHwnat_API_Multicast_entry
{

	rtl865x_hwnat_Multicast_hwacc_entry_userdata_t hwnat_data;
	unsigned int fwd_member_portmask;

	/* linked list */
	struct list_head MulEntryList;
}rtl_fbHwnat_API_Multicast_entry_t;

typedef struct rtl_fbHwnat_API_v6Unicast_entry
{

	rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t hwnat_data;
	struct nf_conn *record_ct;

	/* linked list */
	struct list_head v6EntryList;
}rtl_fbHwnat_API_v6Unicast_entry_t;

int rtl_fbHwnat_API_hwacc_record(int type,void *param1, void*	param2);

int rtl_fbHwnat_API_L2Unicast_hwacc_add(unsigned char* src_mac, unsigned char* dst_mac, struct net_device *in_dev, struct net_device *out_dev);
int rtl_fbHwnat_API_L2Unicast_hwacc_query(unsigned char* query_mac);
int rtl_fbHwnat_API_L2Unicast_hwacc_del(unsigned char* del_mac);

int rtl_fbHwnat_API_L34Unicast_hwacc_add(unsigned int scr_ip,unsigned int scr_port,unsigned int dst_ip,unsigned int dst_port,unsigned int naptIp ,unsigned int naptPort, int protocol
	,int isUpstream, int lan_vlan_id, struct net_device* lan_dev, struct net_device* wan_dev,struct dst_entry* out_dst,unsigned int pri_valid,unsigned int pri_value,unsigned int dscpRmk_valid,unsigned int dscpRmk_value,struct nf_conn *ct);
int rtl_fbHwnat_API_L34Unicast_hwacc_query(struct nf_conn *ct);
int rtl_fbHwnat_API_L34Unicast_hwacc_del(struct nf_conn *ct);

int rtl_fbHwnat_API_Multicast_hwacc_add(struct sk_buff *skb, unsigned int brFwdPortMask,unsigned int srcPort);
int rtl_fbHwnat_API_Multicast_hwacc_change_mbr(unsigned int sip,unsigned int gip,unsigned int brFwdPortMask);
int rtl_fbHwnat_API_Multicast_hwacc_del(unsigned int sip,unsigned int gip);

int rtl_fbHwnat_API_v6Unicast_hwacc_add(struct in6_addr *src_ip,unsigned int src_port,struct in6_addr *dst_ip,unsigned int dst_port,struct in6_addr *naptIp ,unsigned int naptPort, int protocol,
	int isUpstream, int lan_vlan_id, struct net_device* lan_dev, struct net_device* wan_dev,struct dst_entry* out_dst);

int rtl_fbHwnat_API_OutputQoS_hwacc_add(int type,int egressVid,int swQid, int dot1pRmk, int dscpRmk);
int rtl_fbHwnat_API_OutputQoS_hwacc_get(int vid,int *type, int *swQid, int *dot1pRmk, int *dscpRmk, int *pri);
int rtl_fbHwnat_API_OutputQoS_del(int egressVid);

#endif

