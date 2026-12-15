/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 * Info:
 * IPSec redesign 
 * No of SPA Task queue entries
 */

#ifndef __SECAP_CEN_H__
#define __SECAP_CEN_H__

#include <sysconf.h>
#include <defines.h>
#include <netpro/cen.h>
#include <netpro/apdefs.h>
#include <netpro/apexternal.h>
#include <netpro/vx185/apprehdr_vx185.h>
#include <netpro/vx185/aptxinfo.h>
#include <netpro/hostconfig.h>
#include <netpro/hostap.h>
#include <netpro/buftrans.h>
#include <netpro/l2tp.h>

#define IPSEC_NAT_T_SUPPORT
#define TOTAL_STATISTICS  0
#define CRYPTO_STATISTICS 0

/*________________________________MACROS_______________________________________*/

//No of SPA Task queue entries
#define MAX_SPA_TASKQ_ENTRIES		3
#define NUM_CRYPTO_BLOCKS		3


#define ESP_HDR_PARAM_SPI_SIZE  	4
#define ESP_HDR_PARAM_SN_SIZE   	4
//#define ESP_FIXED_HDR_SIZE      	(ESP_HDR_PARAM_SPI_SIZE + ESP_HDR_PARAM_SN_SIZE) 
#define NO_OF_BYTES_IP_ADDR_ONLY	(4+4) //IPSrcAddr + IPDstAddr, IP options and padding 
					//data are not considered
#define MAX_ESP_PAD_BUFF_SIZE		18 // 8 or 16 bytes pad data + pad length + Next Hdr
#define	MAX_ESP_TDES_IV_SIZE		8
#define	MAX_ESP_AES_IV_SIZE		16


/* IPV4 RELATED */
#define IPV4_HDR_LEN			20
#define IPV4_ADDR_OFFSET         	12
#define IPV4_VER_HDRLEN          	0x45
#define IPV4_PROTO_FIELD_OFFSET     	9
#define IPV4_TOTAL_PKT_LEN_OFFSET	2
#define IPV4_HDR_CHKSUM_OFFSET		10

/* IPV6 RELATED */
#define IPV6_ADDR_OFFSET          	8
#define IPV6_NEXTHDR_OFFSET       	6
#define ESP_FIXED_HDR_IPV6HDR    	48
#define IPV6_ADDITIONAL          	24
#define IPV6_PAYLOAD_LEN_OFFSET    	4
#define IPV6_HDR_LEN             	40
#define IPV6_PROTO_FIELD_OFFSET   	6
#define IPV6_SABIT                	9

#define   IP_VER_V4                   0x40      /* IPv4 */
#define   IP_VER_V6                   0x60      /* IPv6 */

/*__________________________ PROTOCOL NUMBERS __________________________________*/

#define	IANA_IPV4_PROTO_NUM		4	//IPv4
#define IANA_IPV6_PROTO_NUM		41
#define IANA_ESP_PROTO_NUM		50
#define IANA_AH_PROTO_NUM		51
#define IANA_L2TP_PROTO_NUM		115
#define	IANA_TCP_PROTO_NUM		6
#define IANA_UDP_PROTO_NUM		17


#define ESP_PADLEN_PROTO_FLDS_SIZE    	2


#define IPV4_TOS_OFFSET			2

#define SECURITY_BASE_MSB ((AHB_SECURITY_BASE >> 16) & 0xffff)

#define IPV6_SABIT                	9      // If bit is set it's IPv6 packet processing
#define SECAP_FAST_PATH_BIT       	0      // If bit is set it's fast path processing
#define SECAP_NAT_T_MODE_BIT            1      // If bit is set , NAT-T mode is enabled
#define SECAP_L2TP_MODE_BIT             2      // If bit is set, L2TP mode
#define SECAP_PPPOE_CHK_BIT             3      // This bit is set for PPPoE case
#define SECAP_ESP_MODE_BIT              4      // Bit is set for ESP mode

#define NAT_T_ENCAP_LEN             	8





/*_______________________________STRUCTURE DEFINITIONS_________________________*/

typedef enum
{
	CRYPTO_CURRENT_BLOCK = 0,
	CRYPTO_COMPLETED_BLOCK,
	CRYPTO_FREE_BLOCK,
}cryptBlkStates_e;

typedef enum
{
	SPA_TSKQ_ENTRY_FREE = 0,
	SPA_TSKQ_PRE_PROC_DONE,
	SPA_TSKQ_CEN_PROC_DONE,	
}spaTaskQstates_e;



typedef struct ipv4TunHdr_s
{
	unsigned int srcIP;
	unsigned int dstIP;
}ipv4TunHdr_t;

#ifdef IPSEC_IPV6_SUPPORT
#define IPV6_IP_ADDR_LEN		16  //128 bits
typedef struct ipv6TunHdr_s
{
	unsigned char srcIP[IPV6_IP_ADDR_LEN];
	unsigned char dstIP[IPV6_IP_ADDR_LEN];
}ipv6TunHdr_t;
#endif

typedef struct udpEncap_s
{
	unsigned short srcPort;
	unsigned short dstPort;
}udpEncap_t;

/* sequence should not be disturbed in this structure */
typedef struct espTunnelHdr_s
{
	union
	{
		ipv4TunHdr_t ipv4TunHdr;
#ifdef IPSEC_IPV6_SUPPORT
		ipv6TunHdr_t ipv6TunHdr;
#endif
	}ipHdr;

	udpEncap_t udpEncap;

	unsigned int spi;
	unsigned int seqNum;
}espTunnelHdr_t;


typedef struct l2tpTunnelAddr_s
{
    ipv4TunHdr_t        ipv4TunnelAddr;
    udpEncap_t          udpTunnelAddr;
    l2tpTunnelParams_t  l2tpTunnelParams;
    pppTunnelAddr_t     pppTunnelAddr;
}l2tpTunnelAddr_t;


/* SA structure definition */
typedef struct apSaNew_s
{
	unsigned short		sftCtrl_1; //Info describing flow encap/decap/crypto/IPv4/IPv6 modes
	unsigned char       	ucaddDmaLen; // First block additional DMA Length (0 for ESP out, Tunnel Hdr length for ESP in)
	unsigned char       	uctunHdrLen; //IP Hrd Len(20 or 40) + ESP Hdr(16 or 24) + NAT_T Hdr Len(8)
	unsigned char		ucsubDmaLen;  //First Bloack subtract DMA length which is used only for L2TP over IPSec
	unsigned char		ucBufAlignLen;  //Used only in L2TP Over IPSec
	cryptoOperation_t  	cryptoOperation;
	espTunnelHdr_t     	tunnelHdr;
    l2tpTunnelAddr_t        l2tpTunnelAddr;
}apSa_t;

/* ESP Pad structure definition */
typedef struct espPad_s
{
	unsigned char	espPadBuff[MAX_ESP_PAD_BUFF_SIZE];
	unsigned char	padlen;
        unsigned char   espNxtProtocol;
}espPad_t;


//RV-WB
// Important for CACHE WRITE BACK MODE
// Below definitions are created to have all entries on different cache lines
// In this case a situation when Host and AP are updating elements of different structures
// on the SAME cache line and Host is doing cache flush will be resolved properly
// WITHOUT AP portion data loss.

#ifdef AP_ASSEMBLER
    #define SA_PADDING_TILL_CLINE   (CACHE_LINE_SIZE - (sizeof typedef apSa_t & (CACHE_LINE_SIZE - 1)))
#else
    #define SA_PADDING_TILL_CLINE   (CACHE_LINE_SIZE - (sizeof(apSa_t) & (CACHE_LINE_SIZE - 1)))
#endif

typedef struct apSa_s_chaligned
{
    apSa_t  apSaMain;
    unsigned char   reserved[SA_PADDING_TILL_CLINE];
} apSa_t_chaligned;

#ifdef AP_ASSEMBLER
assert (sizeof typedef apSa_t_chaligned & (CACHE_LINE_SIZE - 1)), 0
#else
// will do it later
//assert (0 == (sizeof(apSa_t_chaligned) & (CACHE_LINE_SIZE - 1)));
#endif

typedef struct apsecstatst
{
#if TOTAL_STATISTICS
    unsigned int    totRcvd;
    unsigned int    totTxd;
#endif
    unsigned int    totDropped;

    unsigned int    espOutRcvd;
    unsigned int    espOutTxd;

    unsigned int    espInRcvd;
    unsigned int    espInTxd;

    unsigned int    totInpQDropped;

#if CRYPTO_STATISTICS
    unsigned int    cryptoRcvd;
    unsigned int    cryptoTxd;
#endif
    unsigned int    sendToHost;
}apSecStats_t;

/*
 *  
 *
 *
 */ 

#endif //__SECAP_CEN_H__
