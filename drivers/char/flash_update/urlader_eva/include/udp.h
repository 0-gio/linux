/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _UDP_AR7_H_
#define _UDP_AR7_H_

#define udp_MaxBufSize 	2048	                    /* maximum UINT8s to buffer on input */
#define MTU 	1024
#define UDP_HEADER_LENGTH ( sizeof( udp_Header ))

/*--- UDP Header ---*/
typedef struct {
    word  		srcPort;
    word      	dstPort;
    word      	length;
    word      	checksum;
} udp_Header;

/*--- UDP socket definition ---*/
typedef struct _udp_socket 
{
    eth_HwAddress   his_MAC_addr;       /* peer's ethernet address */
    in_HwAddress   	his_IP_addr;        /* peer's internet address */
    word          	myport, hisport;    /* peer's UDP port */
    int             datalen;            /* datalen to transmit */
    char            *data;
} udp_Socket;

/*--- autodetect Handler ---*/
enum
{
	TYPE_REQUEST  = 0x01 << ENDIAN_SHIFT,
	TYPE_RESPONSE = 0x02 << ENDIAN_SHIFT
};

typedef struct _autodetectPacket
{
	/*--- ((MonitorMajorRev & 0xFF) << 16) + ((MonitorMinorRev & 0xFF) << 8) + (TelogyMonitorRev & 0xFF) ---*/ 
	/*--- (2nd Byte, 1st Byte and 0th Byte) ---*/
	UINT32 version; 
	int type; /* REQUEST = 1, RESPONSE = 2 */
	UINT32 data;
	UINT32 reserved;
} autodetectPacket;

unsigned int autodetect_Handler(Item *buffer); 
/*--- int udp_send_autodetect(in_HwAddress ip, unsigned char *data, unsigned int len); ---*/ 
/*--- void udp_Handler(ip_Header *ip); ---*/
/*--- int udp_open(word srcport, word dstport); ---*/
/*--- void udp_dataHandler (udp_Socket *s, byte *dp, int len, void *ph, void *up); ---*/
/*--- int udp_send(unsigned int ipaddr, int len, void * data); ---*/
/*--- int udp_write(udp_Socket *s); ---*/

#endif      /*--- #ifndef _UDP_AR7_H_ ---*/
