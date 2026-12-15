#ifndef RTL865X_ARP_API_H
#define RTL865X_ARP_API_H


#define RTL8651_ARPTBL_Block_SIZE		(RT_MAX_ARP_SIZE>>3)

typedef struct rtl865x_arpMapping_entry_s
{
        ipaddr_t ip;
        ether_addr_t mac;
}rtl865x_arpMapping_entry_t;

struct rtl865x_arp_table {
        uint8                           allocBitmap[RTL8651_ARPTBL_Block_SIZE];       
};

#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
#define RTL8198C_V6NEIGHTBL_Block_SIZE		256
typedef struct rtl8198C_v6NeighMapping_entry_s
{
        struct in6_addr ip;
        ether_addr_t mac;
		uint8	subnetIdx;
}rtl8198C_v6NeighMapping_entry_t;

struct rtl8198C_v6Neigh_table {
		uint8 subnetIdx;
        uint8 allocBitmap[RTL8198C_V6NEIGHTBL_Block_SIZE];       
};
#endif

/*for linux protocol stack sync*/
int32 rtl865x_addArp(ipaddr_t ip, ether_addr_t * mac);
int32 rtl865x_delArp(ipaddr_t ip);
uint32 rtl865x_arpSync( ipaddr_t ip, uint32 refresh );
int32 rtl865x_getArpMapping(ipaddr_t ip, rtl865x_arpMapping_entry_t * arp_mapping);
struct rtl865x_arp_table* rtl865x_getswARPTable(void);
#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
int32 rtl8198C_addv6Neigh(struct in6_addr ip, ether_addr_t * mac);
int32 rtl8198C_delv6Neigh(struct in6_addr ip);
int32 rtl8198C_getv6NeighMapping(struct in6_addr ip, rtl8198C_v6NeighMapping_entry_t * arp_mapping);
#endif
#endif
