/**
 * Copyright (C) 2007-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation. 
 *
 *                                                                                      *
 * File name    : ap_ops.h                                                           	*
 * Author       : Ikanos Communications  [ jpattar@ikanos.com ]                         *
 * Version      :                                                                       *
 * Date         : 16th Nov 2010                                                         *
 * Info			: This file contains the operation table related structures. 			*
 *																						*
 *			OPERATION TABLE:															*
 *		    ---------------------------------------------------------					*
 *			|       TYPE       |      LENGTH    |      Data       	|					*
 *			---------------------------------------------------------					*
 *			| MESH_GRETAP_ENCAP|	   38	    | Eth_hdr+IP+GRETAP |					*
 *			---------------------------------------------------------					*
 *			|		   |		    |			|										*
 *			---------------------------------------------------------					*
 *                                                                                      *
 */

/*_____________________________________Header Gaurd_____________________________________*/

#ifndef _APOPS_H_
#define _APOPS_H_

/*_______________________________________Includes_______________________________________*/


/*________________________________________MACROS________________________________________*/
#define	OPTBL_BASE_ADDR			LMEM_OPERATIONTABLE_ADDR
#define	OPTBL_MAX_ENTRIES		10

#define	OPTBL_MAX_OPERATIONS		2

// Following macros define the ops table index
#define OPTBL_MESH_NETWORK_OPN		0
#define OPTBL_IPV6_IPV4_TUNNELING_TRANSLATION_OPN	1


//Following macros holds different types of apOps_t.type field.
#define	OPTBL_NONE			0
#define	OPTBL_MESH_GRETAP_ENCAP		11
#define	OPTBL_MESH_GRETAP_DECAP		12
#define	OPTBL_MESH_GRETAP_FORWARD	13
#define	OPTBL_MESH_GRETAP_BRIDGING	14

#define	OPTBL_IPV6_TO_IPV4_TUNNEL		21
#define	OPTBL_IPV6_TO_IPV4_TRANSLATION	22
#define	OPTBL_IPV4_TO_IPV6_TUNNEL		23
#define	OPTBL_IPV4_TO_IPV6_TRANSLATION	24


#define MESH_OPS_INDEX_INSIDE_FLOW_ID 16
#define MESH_OPS_INDEX_PEGRESS_0  16
#define MESH_OPS_INDEX_PEGRESS_1  20
#define MESH_OPS_INDEX_PEGRESS_2  24
#define MESH_OPS_INDEX_PEGRESS_3  28

/*______________________________________STRUCTURES______________________________________*/

typedef	struct ipv4TunnelAddr_s
{
	unsigned int    srcIP;
	unsigned int    dstIP;
} ipv4TunnelAddr_t;

#ifndef AP_IPV6_IP_ADDR_LEN
#define AP_IPV6_IP_ADDR_LEN     16
#endif

typedef	struct ipv6TunnelAddr_s
{
    unsigned char       srcIP[AP_IPV6_IP_ADDR_LEN];
    unsigned char       dstIP[AP_IPV6_IP_ADDR_LEN];
} ipv6TunnelAddr_t;

/*
 * apOps_s: This structure is the main structure of ap operation table.
 */
typedef struct apOps_s
{
	unsigned char type;	//Type of operation	
	unsigned char length;	//Length of operation structure (meshTap/meshVlanTap)
	unsigned short refcount;	// maintains the reference count
	union opHdr_s
	{
		ipv4TunnelAddr_t	ipv4TunnelAddr;
		ipv6TunnelAddr_t	ipv6TunnelAddr;
		unsigned char	buf[44];
	}opHdr_t;
}apOps_t;




/*_____________________________________Header Gaurd_____________________________________*/

#endif
