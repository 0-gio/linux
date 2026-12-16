/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 2002-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2002-2003 Telogy Networks.	    						   */
/*                                                                             */
/*   NOTE: THIS VERSION OF CODE IS MAINTAINED BY TELOGY NETWORKS AND NOT TI!   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef _IP_H_
#define _IP_H_

#include "_stdio.h"

/* **************************** MACRO Definitions *************************** */

#define in_GetHdrlen(ip)        ((wfix((ip)->vht) >> 8) & 0xf)
#define in_GetHdrlenBytes(ip)   ((wfix((ip)->vht) >> 6) & 0x3c)

#define in_GetProtocol(ip)      (wfix((ip)->ttlProtocol) & 0xff)

#ifdef BIG_ENDIAN   
#define wfix(a)    (a)
#define old_fix
#define lfix(a)    (a)
#else
#define wfix(a)    ((((a)>>8)&0x0ff)|(((a)<<8)&0x0ff00))
#ifdef old_fix
#define lfix(a)    ((((a)>>24)&0x0ff)|(((a)>>8)&0x0ff00)|(((a)<<8)&0x0ff0000)|(((a)<<24)&0xff000000))
#else /*--- #ifdef old_fix ---*/
unsigned int lfix(unsigned int a);
#endif /*--- #ifdef old_fix ---*/
#endif

#define INADDR_ANY			((unsigned long)0x00000000)
#define INADDR_BROADCAST	((unsigned long)0xFFFFFFFF)
#define INADDR_NONE			((unsigned long)0x00000000)
#define IP_HEADER_LENGTH    sizeof (ip_Header)
#define ETH_HEADER_LENGTH   (sizeof (eth_Header) - sizeof (vlan_tag))

/*--- ethernet packet types ---*/
#define ETH_TYPE_IP     0x0800
#define ETH_TYPE_VLAN   0x8100
#define ETH_TYPE_ARP    0x0806

/*--- These are IP protocol numbers. ---*/
#define ICMP_PROTO      0x01
#define TCP_PROTO       0x06
#define UDP_PROTO       0x11

/* ***************************** Data Variables **************************** */

/* protocol address definitions */
typedef longword in_HwAddress;
typedef unsigned char eth_HwAddress[6];
typedef unsigned char  vlan_tag[4];

/* ***************************** Data Structures **************************** */

/* The Ethernet header */
typedef union __attribute__ ((packed)) {
    struct __attribute__ ((packed)) {
        eth_HwAddress   destination;
        eth_HwAddress   source;
        word          	type;
    } eth;
    struct __attribute__ ((packed)) {
        eth_HwAddress   destination;
        eth_HwAddress   source;
        vlan_tag        vlan;
        word            type;
    } vlan;
} eth_Header;

/* The IP Header */
typedef struct __attribute__ ((packed)) {
/* offset: 14 */    word          	vht;            /*--- version, hdrlen, tos ---*/
/* offset: 16 */    word   			length;
/* offset: 18 */    word          	identification;
/* offset: 20 */    word          	frag;
/* offset: 22 */    word          	ttlProtocol;    /*--- ttl, protocol - UDP / TCP ---*/
/* offset: 24 */    word          	checksum;
/* offset: 26 */    in_HwAddress    source;
/* offset: 32 */    in_HwAddress    destination;
/* next: 38 */
} ip_Header;

/* *************************** Function Prototypes ************************** */
unsigned short checksum(void *dp, int length, void *tcp_pshdr);
int get_mac_address(char *env_name, eth_HwAddress *MacAddr);

int init_ip(void);
int ip_Poll(void);

unsigned char *Get_Buffer(Item **buffer, unsigned short len); 
int eth_Send_Packet(Item *buffer, eth_HwAddress *eth_Dest, unsigned short type);
unsigned int ip_Send_Packet(Item *buffer, unsigned int ip_dst, unsigned short Protokoll, unsigned int len); 

int ip_send(void); 

#endif /* _IP_H_ */
