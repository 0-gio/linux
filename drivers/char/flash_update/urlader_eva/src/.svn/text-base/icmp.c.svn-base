/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "hw.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "arp.h"
#include "icmp.h"
#include "memory.h"
#include "errors.h"

#ifndef NDEBUG
#define DEBUG_ICMP
#define DEBUG_ICMP_QUEUE
#endif

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;

extern in_HwAddress  net_IpAddr;
extern in_HwAddress  net_Gateway;
extern in_HwAddress  net_IpMask;

Queue        icmp_Queue;

extern Queue free_Queue;
unsigned char *ip_eth_packet(Item **buffer, unsigned char *dest_addr, unsigned short type); 
int ether_send(void); 


/*------------------------------------------------------------------------------------------*\
 * Handler for incoming icmp packets
\*------------------------------------------------------------------------------------------*/
void icmp_Handler(ip_Header *ip) {

	icmp_pkt         *icmp, *newicmp;
    struct icmp_echo *newicmp_echo;
	struct _pkt      *incoming;
    in_HwAddress     ip_srcAddr, ip_dstAddr;
	int              icmp_len;
    Item             *buffer;

#ifdef DEBUG_ICMP
    DebugPrintf("\n[icmp_Handler] ");
#endif
    
    incoming = (_pkt *)ip;

    icmp = &incoming->icmp;
    icmp_len = wfix(incoming->in.length) - in_GetHdrlenBytes(ip);    /*--- länge der Nutzdaten ---*/
	if (checksum(icmp, icmp_len, 0) != 0 ) {
#ifdef DEBUG_ICMP
        DebugPrintf("<checksum not correct!>\n");
#endif
		return;
	}

	switch (icmp->unused.type) 
	{
#if 0
		case 0 : 
        /*--- die Box kann kein Ping absetzen ---*/
			break;
#endif
		case 8  : 
#ifdef DEBUG_ICMP
            DebugPrintf("echo request ");
#endif
			/* icmp echo request */
	        /* don't reply if the request was made by ourselves */
            ip_srcAddr = incoming->in.source;
            ip_dstAddr = incoming->in.destination;

            if (ip_srcAddr == net_IpAddr)
            	return;

#ifdef DEBUG_ICMP
            DebugPrintf("from %d.%d.%d.%d ", 
                    (ip_srcAddr & 0xff), 
                    ((ip_srcAddr>>8) & 0xff), 
                    ((ip_srcAddr>>16) & 0xff), 
                    ((ip_srcAddr>>24) & 0xff));
#endif

			if (ip_dstAddr != net_IpAddr)
				return;

#ifdef DEBUG_ICMP
            DebugPrintf("to %d.%d.%d.%d ", 
                    (ip_dstAddr & 0xff), 
                    ((ip_dstAddr>>8) & 0xff), 
                    ((ip_dstAddr>>16) & 0xff), 
                    ((ip_dstAddr>>24) & 0xff));
#endif

            newicmp = (icmp_pkt *)Get_Buffer(&buffer, ETH_HEADER_LENGTH + IP_HEADER_LENGTH);
            if (newicmp) {
                memcpy(newicmp, icmp, icmp_len);
			
                newicmp->echo.type = 0;
                newicmp->echo.code = icmp->unused.code;

                /* finish the icmp checksum portion */
                newicmp_echo = &(newicmp->echo);
                newicmp_echo->checksum = 0;
                newicmp_echo->checksum = checksum(newicmp, icmp_len, 0);

#ifdef DEBUG_ICMP
                DebugPrintf("[icmp] queue packet\n");
#endif
                buffer->type = TYPE_ICMP;
                ip_Send_Packet(buffer, ip_srcAddr, ICMP_PROTO, icmp_len);
            }
			break;

#if 0			
		case 3 : 
			/* destination unreachable message */
		case 4  : 
			/* source quench */
		case 5  : 
			/* redirect */
			break;			
		case 11 :
		   	/* time exceeded message */
		case 12 : 
			/* parameter problem message */
		case 13 : 
			/* timestamp message */
			/* send reply */
		case 14 : 
			/* timestamp reply */
			/* should store */
		case 15 : 
			/* info request */
			/* send reply */
		case 16 : 
			/* info reply */
			break;
#endif
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Icmp_Init(void) {

    icmp_Queue.head = icmp_Queue.tail = NULL;
    icmp_Queue.size = 0;
#ifdef DEBUG_ICMP_QUEUE
    icmp_Queue.name = "icmp_Queue";
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int icmp_Poll(void) {

    Item       *buffer;
    ip_Header   *ip;
    
    if (icmp_Queue.size) {
        buffer = Dequeue_Buffer(&icmp_Queue);
        ip = (ip_Header *)buffer->pData;
        icmp_Handler(ip);
        Enqueue_Buffer(&free_Queue, buffer);
    }
    return icmp_Queue.size;
}

