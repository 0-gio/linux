/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _TINY_ARP_H_
#define _TINY_ARP_H_

/* ARP definitions */
#define arp_TypeEther  1        /* ARP type of Ethernet address */

/* header arp op codes */
#define ARP_REQUEST 1
#define ARP_REPLY   2

/* Arp header */
typedef struct __attribute__ ((packed)) {
    word          	hwType;
    word          	protType;
    word          	hwProtAddrLen;  /* hw and prot addr len */
    word          	opcode;
    eth_HwAddress   srcEthAddr;
    in_HwAddress    srcIPAddr;
    eth_HwAddress   dstEthAddr;
    in_HwAddress    dstIPAddr;
} arp_Header;

typedef struct _arpEntry {
	int 	valid;
	eth_HwAddress	ethAddr;
	in_HwAddress	ipAddr;		
} arpEntry;

void Arp_Init(void);

int arp_CheckPacket(arp_Header *ap);
int arp_MapIn2Eth(longword ina, eth_HwAddress *ethap);

int arp_addEntry(in_HwAddress ip, eth_HwAddress	eth);
int arp_DeleteEntry(in_HwAddress ip);
int arp_FindEntry(in_HwAddress ip, eth_HwAddress *eth);
void arp_SendPacket(eth_HwAddress *eth_dst, in_HwAddress ip_dst, unsigned short type);

unsigned int arp_Poll(void); 

#endif
