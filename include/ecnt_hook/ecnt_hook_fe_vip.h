// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _ECNT_HOOK_FE_VIP_H_
#define _ECNT_HOOK_FE_VIP_H_

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include "ecnt_hook_ifc.h"
#include "ecnt_hook_fe.h"

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */
typedef enum {
	FE_VIP_PROTO_TCP = 0,
	FE_VIP_PROTO_UDP,
} FE_VIP_PROTO;

/************************************************************************
 *                  D A T A	 T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
*                  F U N C T I O N    D E C L A R A T I O N S
#                  I N L I N E    F U N C T I O N   D E F I N I T I O N S
*************************************************************************
*/
static inline int FE_VIP_ADD_ETYPE(unsigned short ether_type)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_SET_VIP_BY_ETYPE(ether_type);
#else
	return FE_API_ADD_VIP_ETHER(ether_type);
#endif
}

static inline int FE_VIP_ADD_IPV4_PROTO(unsigned short proto)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_SET_VIP_BY_IPV4_PROTO(proto);
#else
	return FE_API_ADD_VIP_IP(proto);
#endif
}

static inline int FE_VIP_ADD_IPV6_NXTHDR(unsigned short nxthdr)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_SET_VIP_BY_IPV6_NXTHDR(nxthdr);
#else
	return FE_API_ADD_VIP_IP(nxthdr);
#endif
}

/*
parameter:
		sport/dport -- TCP/UDP port,0 means not care
		mainly for VOIP
*/
static inline int FE_VIP_ADD_PORT(FE_VIP_PROTO proto, unsigned int sport, unsigned int dport)
{
	unsigned int mode = 0;

	if (isEN7580) // only EN7580 do not have VIP
		return IFC_API_SET_VIP_BY_PORT(sport, dport);

	if (sport)
		mode |= 0x1;
	if (dport)
		mode |= 0x2;

	if (FE_VIP_PROTO_TCP == proto)
		return FE_API_ADD_VIP_TCP(sport, dport, mode);
	else if (FE_VIP_PROTO_UDP == proto)
		return FE_API_ADD_VIP_UDP(sport, dport, mode);

	return ECNT_HOOK_ERROR;
}

/*
parameter:
		sip -- format is hex,ex 192.168.1.1->0xc0a80101,0 means not care
		sport -- TCP/UDP sport,0 means not care
		mainly for TR069
*/
static inline int FE_VIP_ADD_SIP_AND_SPORT(unsigned int sip, unsigned short sport)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_SET_VIP_BY_SIP_AND_SPORT(sip, sport);
#else
	return ECNT_HOOK_ERROR;
#endif
}

static inline int FE_VIP_DEL_ETYPE(unsigned short ether_type)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_DEL_VIP_BY_ETYPE(ether_type);
#else
	return FE_API_DEL_VIP_ETHER(ether_type);
#endif
}

static inline int FE_VIP_DEL_IPV4_PROTO(unsigned short proto)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_DEL_VIP_BY_IPV4_PROTO(proto);
#else
	return FE_API_DEL_VIP_IP(proto);
#endif
}

static inline int FE_VIP_DEL_IPV6_NXTHDR(unsigned short nxthdr)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_DEL_VIP_BY_IPV6_NXTHDR(nxthdr);
#else
	return FE_API_DEL_VIP_IP(nxthdr);
#endif
}

/*
parameter:
		sport/dport -- TCP/UDP port,0 means not care
*/
static inline int FE_VIP_DEL_PORT(FE_VIP_PROTO proto, unsigned short sport, unsigned short dport)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_DEL_VIP_BY_PORT(sport, dport);
#else
	unsigned int mode = 0;
	if (sport)
		mode |= 0x1;
	if (dport)
		mode |= 0x2;

	if (FE_VIP_PROTO_TCP == proto)
		return FE_API_DEL_VIP_TCP(sport, dport, mode);
	else if (FE_VIP_PROTO_UDP == proto)
		return FE_API_DEL_VIP_UDP(sport, dport, mode);
	else
		return ECNT_HOOK_ERROR;
#endif
}

/*
parameter:
		dip -- format is hex,ex 192.168.1.1->0xc0a80101,0 means not care
		dport -- TCP/UDP dport,0 means not care
		mainly for TR069
*/
static inline int FE_VIP_DEL_SIP_AND_SPORT(unsigned int sip, unsigned short sport)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7580)
	return IFC_API_DEL_VIP_BY_SIP_AND_SPORT(sip, sport);
#else
	return ECNT_HOOK_ERROR;
#endif
}

#endif /* _ECNT_HOOK_IFC_H_ */
