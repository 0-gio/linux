#ifndef RTL865X_ARP_H
#define RTL865X_ARP_H

#define DBG_8676ARP
#ifdef DBG_8676ARP
#define DBG_8676ARP_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_ARP,"[ARP]",93,40,comment,##arg)
#define DBG_8198Cv6Neigh_PRK( comment ,arg...) DBG_PRK(RTL_DEBUG_LEVEL_ARP,"[V6NEIGH]",94,40,comment,##arg)
#else
#define DBG_8676ARP_PRK(format, args...)
#endif

#include <net/rtl/rtl865x_arp_api.h>
#include <linux/list.h>
/*for driver initialization*/

typedef struct rtl865x_swARP
{
	rtl865x_arpMapping_entry_t	mapping;
	int							need_in_asic;
	int							associate_to_macaddr;

	struct list_head entry;
}rtl865x_swARP_t;

int32 rtl865x_arp_init(void);
int32 rtl865x_arp_reinit(void);

/*for routing module usage*/
int32 rtl865x_arp_tbl_alloc(rtl865x_route_t *route);
int32 rtl865x_arp_tbl_free(rtl865x_route_t *route);

void rtl865x_dumpAll_swArp(void);

#if defined(CONFIG_RTL_HWNAT_IPv6_SUPPORT)
typedef struct rtl8198C_swv6Neigh
{
	rtl8198C_v6NeighMapping_entry_t	mapping;
	int							need_in_asic;
	int							associate_to_macaddr;

	struct list_head entry;
}rtl8198C_swv6Neigh_t;

int32 rtl8198C_v6Neigh_tbl_free(rtl8198C_v6route_t *route);
#endif

#endif
