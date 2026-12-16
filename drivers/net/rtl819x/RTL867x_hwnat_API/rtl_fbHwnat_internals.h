#ifndef RTL_FBHWNAT_INTERNALS_H
#define RTL_FBHWNAT_INTERNALS_H

#include <linux/if_ether.h>
#include <net/rtl/rtl_types.h>
#include <net/rtl/rtl865x_netif.h>

#define CONFIG_RTL_FLOW_BASE_HWNAT_L2UNICAST 	1
#define CONFIG_RTL_FLOW_BASE_HWNAT_L34UNICAST 	1
#define CONFIG_RTL_FLOW_BASE_HWNAT_MULTICAST	1
#define CONFIG_RTL_FLOW_BASE_HWNAT_IPQOS		1
#define CONFIG_RTL_FLOW_BASE_HWNAT_V6UNICAST 	1

#define RTL865X_HWNAT_TYPE_L2_LAN_TO_WAN	0
#define RTL865X_HWNAT_TYPE_L2_WAN_TO_LAN	1
#define RTL865X_HWNAT_TYPE_L2_LAN_TO_LAN	2
#define RTL865X_HWNAT_TYPE_L34_LAN_TO_WAN	3
#define RTL865X_HWNAT_TYPE_L34_WAN_TO_LAN	4

#define RTL865X_ACLCONVERT_ACTION_PERMIT 	0x01
#define RTL865X_ACLCONVERT_ACTION_TRAP		0x02
#define RTL865X_ACLCONVERT_ACTION_REDIRECT	0x03
#define RTL865X_ACLCONVERT_ACTION_PRIORITY	0x04
#define RTL865X_ACLCONVERT_ACTION_CHANGEVID	0x05

#define RTL865X_HWNAT_OUTPUTQOS_TYPE_BYINGRESSVLAN	0x1
#define RTL865X_HWNAT_OUTPUTQOS_TYPE_BYEGRESSVLAN	0x2

#define RTL865X_HWNAT_DEFAULT_ACTION_TRAP		0x0
#define RTL865X_HWNAT_DEFAULT_ACTION_FORWARD		0x1
#define RTL865X_HWNAT_DEFAULT_ACTION_DROP		0x2

#if defined(CONFIG_RTL_8685_8PRIQUE)
#define RTL865X_HWNAT_OUTPUTQOS_DEFAULT_SWQID	7
#else
#define RTL865X_HWNAT_OUTPUTQOS_DEFAULT_SWQID	5
#endif

#define RTL865x_ACLCONVERT_ACTION_NEED_EXTRA_DATA(input) \
	( (input==RTL865X_ACLCONVERT_ACTION_REDIRECT)  \
	|| (input==RTL865X_ACLCONVERT_ACTION_PRIORITY) \
	|| (input==RTL865X_ACLCONVERT_ACTION_CHANGEVID) \
	)

typedef enum netifList_vlanmbr_type {
	VLANMBR_DONT_CARE,			/* mbr = WAN + LAN (default) 	*/
	VLANMBR_EXCLUDE_WANPORT,	/* mbr = LAN  			*/
	VLANMBR_EXCLUDE_LANPORT		/* mbr = WAN  				*/
}vlanmbr_type_t;

#define VLAN_MBR(vlanmbr_type) \
	((vlanmbr_type==VLANMBR_DONT_CARE)?(RTL_LANPORT_MASK|RTL_WANPORT_MASK):((vlanmbr_type==VLANMBR_EXCLUDE_WANPORT)?RTL_LANPORT_MASK:RTL_WANPORT_MASK))

#define VLANMBR_TYPE_STR(vlanmbr_type) \
	((vlanmbr_type==VLANMBR_DONT_CARE)?"(do not care)":((vlanmbr_type==VLANMBR_EXCLUDE_WANPORT)?"Exclude wanport":"Exclude lanport"))

#define RTL865x_NXTHOP_TYPE_ETHER	0x01
#define RTL865x_NXTHOP_TYPE_PPPOE	0x02

#define RTL865x_NXTHOP_TYPE_ATTR_L3	0x01
#define RTL865x_NXTHOP_TYPE_ATTR_ACL	0x02

#ifndef NIPQUAD
#define NIPQUAD(addr) \
	((unsigned char *)&addr)[0], \
	((unsigned char *)&addr)[1], \
	((unsigned char *)&addr)[2], \
	((unsigned char *)&addr)[3]
#define NIPQUAD_FMT "%u.%u.%u.%u"
#endif

typedef struct rtl865x_hwnat_pvid_entry
{
	unsigned int pvid;
	int 			ref_count;
}rtl865x_hwnat_pvid_entry_t;

typedef struct rtl865x_hwnat_netifList_entry
{
	int 					vlanid;
	char 					gmac[ETHER_ADDR_LEN];
	int 					ref_count_vid;
	int 					ref_count_gmac;
	int 					ref_count_vlanmbr; /* 0: do not care , >0 : exclude wan , <0 : exclude lan*/
	int						type;
	rtl865x_netif_t*		netif;

	/* linked list */
	struct list_head GmacEntryList;
}rtl865x_hwnat_netifList_entry_t;

typedef struct rtl865x_hwnat_lanip_entry
{
	unsigned int lan_ip;
	int 			ref_count;

	/* linked list */
	struct list_head LanIPEntryList;
}rtl865x_hwnat_lanip_entry_t;

typedef struct rtl865x_hwnat_v6ip_entry
{
	struct in6_addr ip;
	int				prefixLen;
	int 			ref_count;

	/* linked list */
	struct list_head v6IPEntryList;
}rtl865x_hwnat_v6ip_entry_t;

typedef struct rtl865x_hwnat_packet_format
{	
	struct {		
		unsigned char	_portmask;
	} PHY;

	struct {
		unsigned char	_dstMac[ETH_ALEN];
		unsigned char	_dstMacMask[ETH_ALEN];
		unsigned char	_srcMac[ETH_ALEN];
		unsigned char	_srcMacMask[ETH_ALEN];			
		unsigned short 	_ethType;
		unsigned short	_ethTypeMask;
		unsigned short	_vlanid;
		unsigned short	_vlanidMask;
		unsigned char	_8021p;
		unsigned char	_8021pMask;
	} L2;		

	struct {				
		union
		{
			struct
			{
				unsigned int	_sip;
				unsigned int	_sipMask;
				unsigned int	_dip;
				unsigned int	_dipMask;
			} mask;

			struct
			{
				unsigned int	_sip_start;
				unsigned int	_sip_end;
				unsigned int	_dip_start;
				unsigned int	_dip_end;
			} range;
		}ip;
		unsigned char	_type_is_range; /* 0: mask  1:range */		
		unsigned char	_tos;
		unsigned char	_tosMask;
		unsigned char	_ipProto;
		unsigned char	_ipProtoMask;
	} L3;	


	struct {
		unsigned short 	_sport_start;
		unsigned short	_sport_end;
		unsigned short 	_dport_start;
		unsigned short	_dport_end;	
	}L4;	
}rtl865x_hwnat_packet_format_t;


/* 
	Note 1. Assume that _portmask = 0x3 (port 0, port 1)		
		If _accpet_other_port = 1 , we promise that the packets from port 0, port 1 MUST hit this rule
								, However, the packet from other port MAYBE hit the rule too. 
		If _accpet_other_port = 0 , we promise that the packets ONLY from port 0, port 1 hit this rule	

	Note 2. if  _vlanidMask=0 , it meens that "untag" here,  NOT 'tag' or 'untag'.
*/
typedef struct rtl865x_aclconvert_match_data{ 			
	rtl865x_hwnat_packet_format_t	match_field;
	int accept_other_port;
}rtl865x_aclconvert_match_data_t;


typedef union rtl865x_aclconvert_action{ 
	uint32	nexthop_entry_index; /* For RTL865x_ACLCONVERT_ACTION_REDIRECT*/
	uint32	acl_prioority; 		/* For RTL865x_ACLCONVERT_ACTION_PRIORITY*/
	uint32	change_vid; 		/* For RTL865x_ACLCONVERT_ACTION_CHANGEVID*/
}rtl865x_aclconvert_action_t;

typedef struct rtl865x_aclconvert_entry{ 	
	/* data before convert */
	unsigned int 						action_type;
	rtl865x_aclconvert_match_data_t* 	match_data; 
	rtl865x_aclconvert_action_t* 		action_data;
	int 								aclchain_priority;

	/* data after  convert */
	rtl865x_AclRule_t*					after_acl_rule;

	/* private usage */
	rtl865x_AclRule_t*					__temp_acl_rule__;

	/* linked list*/
	struct list_head AclConvertList;
}rtl865x_aclconvert_entry_t;


typedef struct rtl865x_aclconvert_target_netif_entry{ 	
	/* data */	
	int 		target_netif_name_vid;	
	
	/* linked list*/
	struct list_head AclConvertTargetNetifList;
}rtl865x_aclconvert_target_netif_entry_t;

typedef struct rtl865x_hwnat_L2Unicast_hwacc_entry_userdata
{
	/* user's data - match  */
	unsigned char	match_src_mac[ETH_ALEN];
	unsigned char	match_dst_mac[ETH_ALEN];
	unsigned int		match_in_phyport;
	int 				match_vid;
	int 				type;

	/* user's data - output  */
	int 				output_vid;
}rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t;

typedef struct rtl865x_hwnat_L2Unicast_hwacc_entry
{
	rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t user_data;

	/* ref info -  pvid  */
	#if 0
	int				ref_port; /* -1 if none */
	int				ref_pvid; /* -1 if none */
	#endif

	/* ref info -  WAN  */
	int				ref_vid_wan; /* -1 if none */
	vlanmbr_type_t	ref_vid_wan_vlanmbr_type; 

	/* ref info -  LAN  */
	int				ref_vid_lan; /* -1 if none */
	vlanmbr_type_t	ref_vid_lan_vlanmbr_type; 

	/* linked list */
	struct list_head L2UnicastEntryList;
}rtl865x_hwnat_L2Unicast_hwacc_entry_t;

typedef struct rtl865x_hwnat_Multicast_hwacc_entry_userdata
{
	/* user's data - match  */
	unsigned int		match_in_phyport;
	unsigned char		match_dst_mac[ETH_ALEN];
	int 				match_vid;
	int 				match_pppoe_id;
	unsigned int		match_src_ip;
	unsigned int		match_grp_ip;	
	
	
}rtl865x_hwnat_Multicast_hwacc_entry_userdata_t;

typedef struct rtl865x_hwnat_Multicast_hwacc_entry
{
	rtl865x_hwnat_Multicast_hwacc_entry_userdata_t user_data;	

	/* ref info -  tagged wan vid (if pppwan , need its GMAC) */
	int				ref_wan_vid; 	/* -1 if none */	
	unsigned char	ref_wan_gmac[ETHER_ADDR_LEN];
	vlanmbr_type_t	ref_wan_vlanmbr_type; 
	
	/* ref info -  ppp index  */
	unsigned int		ref_ppp_idx; 	/* -1 if none */	

	/* ref info -  multicast  */		
	unsigned int		ref_gip; 		/* 0xFFFFFFFF if none */	
	unsigned int		ref_sip; 		/* 0xFFFFFFFF if none */

	/* linked list */
	struct list_head MulticastEntryList;
}rtl865x_hwnat_Multicast_hwacc_entry_t;

typedef struct rtl865x_hwnat_L34Unicast_hwacc_entry_userdata
{
	/* user's data - match  */
	unsigned char	match_dst_mac[ETH_ALEN];
	int 				match_vid;
	int 				match_pppoe_id;
	unsigned int		match_src_ip;
	unsigned int 		match_src_port;
	unsigned int 		match_dst_ip;
	unsigned int 		match_dst_port;
	unsigned int 		match_l4proto;
	int 				type;

	/* user's data - output  */
	unsigned char	output_src_mac[ETH_ALEN];
	unsigned char	output_dst_mac[ETH_ALEN];	
	int 				output_vid;
	int 				output_pppoe_id;	
	unsigned int		output_src_ip;
	unsigned int 		output_src_port;
	unsigned int 		output_dst_ip;
	unsigned int 		output_dst_port;
}rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t;

typedef struct rtl865x_hwnat_L34Unicast_hwacc_entry
{
	rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t user_data;

	/* ref info -  gmac  */
	int				ref_gmac_1_vid; 				/* -1 if none */
	unsigned char	ref_gmac_1_gmac[ETHER_ADDR_LEN];
	int				ref_gmac_2_vid; 				/* -1 if none */
	unsigned char	ref_gmac_2_gmac[ETHER_ADDR_LEN];

	/* ref info -  napt table  */
	int				ref_napt_idx; 			/* -1 if none */

	/* ref info -  nexthop table  */
	int				ref_nexthop_idx; 		/* -1 if none */
	int				ref_neigh_idx;

	/* ref info -  ppp index  */
	unsigned int		ref_ppp_idx; 				/* -1 if none */

	/* ref info -  lanip  */
	unsigned int		ref_lanip; 				/* 0xFFFFFFFF if none */	

	/* linked list */
	struct list_head L34UnicastEntryList;
}rtl865x_hwnat_L34Unicast_hwacc_entry_t;

typedef struct rtl865x_hwnat_v6Unicast_hwacc_entry_userdata
{
	/* user's data - match  */
	unsigned char		match_dst_mac[ETH_ALEN];
	int 				match_vid;
	int 				match_pppoe_id;
	struct in6_addr		match_src_ip;
	unsigned int 		match_src_port;
	struct in6_addr 	match_dst_ip;
	unsigned int 		match_dst_port;
	int 				type;

	/* user's data - output  */
	unsigned char		output_src_mac[ETH_ALEN];
	unsigned char		output_dst_mac[ETH_ALEN];	
	int 				output_vid;
	int 				output_pppoe_id;	
	struct in6_addr		output_src_ip;
	unsigned int 		output_src_port;
	struct in6_addr		output_dst_ip;
	unsigned int 		output_dst_port;
}rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t;

typedef struct rtl865x_hwnat_v6Unicast_hwacc_entry
{
	rtl865x_hwnat_v6Unicast_hwacc_entry_userdata_t user_data;

	/* ref info -  gmac  */
	int				ref_gmac_1_vid; 				/* -1 if none */
	unsigned char	ref_gmac_1_gmac[ETHER_ADDR_LEN];
	int				ref_gmac_2_vid; 				/* -1 if none */
	unsigned char	ref_gmac_2_gmac[ETHER_ADDR_LEN];

	/* ref info -  nexthop table  */
	int				ref_nexthop_idx; 		/* -1 if none */
	int				ref_neigh_idx;

	/* ref info -  ppp index  */
	unsigned int		ref_ppp_idx; 				/* -1 if none */

	/* ref info -  lanip  */
	unsigned int		ref_lanip; 				/* 0xFFFFFFFF if none */	

	/* linked list */
	struct list_head v6UnicastEntryList;
}rtl865x_hwnat_v6Unicast_hwacc_entry_t;

typedef struct rtl865x_hwnat_outputQoS_hwacc_s
{
	unsigned int			type;
	unsigned int			vid;
	unsigned int			intPri;
	unsigned char			swQid;
	unsigned char			dot1pRmk;
	unsigned short			dscpRmk;
	unsigned int			valid;
}rtl865x_hwnat_outputQoS_hwacc_t;

int rtl865x_hwnat_vlan_init(void);
int rtl865x_aclconvert_add(unsigned int action_type, rtl865x_aclconvert_match_data_t* match_data, rtl865x_aclconvert_action_t* action_data
									,int aclchain_priority);
int rtl865x_aclconvert_del(unsigned int action_type, rtl865x_aclconvert_match_data_t* match_data, rtl865x_aclconvert_action_t* action_data
									,int aclchain_priority);
int rtl865x_aclconvert_change_pvid(unsigned int* pvid_array);
int rtl865x_aclconvert_init(void);
int rtl865x_hwnat_pvidarray_init(void);
int rtl865x_hwnat_netif_force_action(int action);
int rtl865x_hwnat_netifList_init(void);
int rtl865x_hwnat_netifList_ref(int vid, char* gmac, enum netifList_vlanmbr_type vlanmbr_type);
int rtl865x_hwnat_lanip_init(void);
int rtl865x_hwnat_lanip_ref(unsigned int ip);
int rtl865x_hwnat_netifList_deref(int vid, char* gmac, enum netifList_vlanmbr_type vlanmbr_type);
int rtl865x_initFBRouteTable(void);
int rtl865x_delNaptConnectionByIndex(int del_index);
int rtl865x_NxtHop_ref(uint32 attr, uint32 type, char* nxthop_mac, int nxthop_mac_fid ,int pppoe_id ,int extip ,int dst_vid, int* output_index);
int rtl865x_NxtHop_deref_byIndex(int del_index);
int rtl865x_ppp_ref(uint32 sessionId,int* output_index);
int rtl865x_ppp_deref_byIndex(int deref_index);
int rtl865x_hwnat_lanip_deref(unsigned int ip);

int rtl865x_hwnat_v6ip_init(void);

int rtl865x_hwnat_L2Unicast_hwacc_add(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data);
int rtl865x_hwnat_L2Unicast_hwacc_query(unsigned char* query_mac);
int rtl865x_hwnat_L2Unicast_hwacc_del(rtl865x_hwnat_L2Unicast_hwacc_entry_userdata_t* input_data);
int rtl865x_hwnat_L34Unicast_hwacc_add(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data);
int rtl865x_hwnat_L34Unicast_hwacc_query(unsigned int src_ip,unsigned int src_port,unsigned int dst_ip,unsigned int dst_port
	,unsigned int naptIp ,unsigned int naptPort,unsigned int protocol,int isUpstream);
int rtl865x_hwnat_L34Unicast_hwacc_del(rtl865x_hwnat_L34Unicast_hwacc_entry_userdata_t* input_data);

int rtl865x_hwnat_Multicast_hwacc_add(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data, unsigned int forward_member);
int rtl865x_hwnat_Multicast_hwacc_change_mbr(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data, unsigned int forward_member);
int rtl865x_hwnat_Multicast_hwacc_del(rtl865x_hwnat_Multicast_hwacc_entry_userdata_t* input_data);

int rtl865x_hwnat_OutputQoS_hwacc_add(int type,int egressVid,int swQid, int dot1pRmk, int dscpRmk);
int rtl865x_hwnat_OutputQoS_hwacc_del(int vid);
int rtl865x_hwnat_OutputQoS_hwacc_get(int egressVid,int *type,int *swQid, int *dot1pRmk, int *dscpRmk, int *pri);

int rtl865x_hwnat_init(void);

#endif

