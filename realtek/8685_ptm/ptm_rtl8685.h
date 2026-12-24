#ifndef _PTM_RTL8685_
#define _PTM_RTL8685_

#define PTM_MAX_INTF	8
#define PTM_PRI_NUM		8

/* WAN interface table */
typedef struct rtl8685_WANtbl_s {
	u8 MAC[6];
	u16 CVlanID;
	u16 SVlanID;
	u8 Valid;
	u8 ifname[16];
	u32 tx_pkt_cnt;
	u32 rx_pkt_cnt;
	u32 tx_pkt_byte;
	u32 rx_pkt_byte;
} rtl8685_WANtbl_t;

int rtl8685_getWanTable(u32 idx, rtl8685_WANtbl_t *WANp);
int rtl8685_setWanTable(u32 idx, rtl8685_WANtbl_t *WANp);
int rtl8685_set_QMap(u32 idx, u8 pri, u8 value);

#endif
