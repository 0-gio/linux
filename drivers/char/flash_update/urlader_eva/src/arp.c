/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "arp.h"
#include "memory.h"
#include "errors.h"

#ifdef ARP_DEBUG
#define DEBUG_ARP
#define DEBUG_ARP_QUEUE
#endif

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;
extern in_HwAddress  net_IpAddr;
extern in_HwAddress  net_Gateway;
extern in_HwAddress  net_IpMask;

static arpEntry arpTable[MAX_ARP_ENTRIES]; 

extern Queue   free_Queue;
Queue arp_Queue;

unsigned short arp_index;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void Arp_Init(void) {

	memset(&arpTable[0], 0, (MAX_ARP_ENTRIES*sizeof(arpEntry)));
    /*--- init arp_Queue ---*/
    arp_Queue.head = arp_Queue.tail = NULL;
    arp_Queue.size = 0;
#ifdef DEBUG_ARP_QUEUE
    arp_Queue.name = "arp_Queue";
#endif

}
	
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int arp_makeEntry(in_HwAddress ip, eth_HwAddress eth) {

	int i;

	for (i = 0; i < MAX_ARP_ENTRIES; i++) {
		if ((arpTable[i].valid == FALSE) || ((arpTable[i].valid == TRUE) && (arpTable[i].ipAddr == ip))) {
#ifdef DEBUG_ARP
            DebugPrintf("make new Entry index %d\n",i);
#endif
			arpTable[i].valid = TRUE;
			arpTable[i].ipAddr = ip;
			memcpy(arpTable[i].ethAddr, eth, sizeof(eth_HwAddress));
			return ARP_SUCCESS;
		}
	}
	return ARP_NO_ENTRY;
}

/*------------------------------------------------------------------------------------------*\
 * der erste Eintrag wird gelöscht, wenn kein anderer Vorhanden ist
\*------------------------------------------------------------------------------------------*/
int arp_addEntry(in_HwAddress ip, eth_HwAddress	eth) {

#ifdef DEBUG_ARP
    DebugPrintf("[arp_addEntry] IP: 0x%x MAC: %02x:%02x:%02x:%02x:%02x:%02x ", lfix(ip),
            eth[0], eth[1], eth[2], eth[3], eth[4], eth[5]);  
#endif

    if (arp_makeEntry(ip, eth) != ARP_SUCCESS) {
        arpTable[arp_index % MAX_ARP_ENTRIES].valid = FALSE;      /*--- immer einen anderen Eintrag wählen ---*/
        return arp_makeEntry(ip, eth);
    }
    return ARP_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int arp_FindEntry(in_HwAddress ip, eth_HwAddress *eth) {
	int i;
	
#ifdef DEBUG_ARP
    DebugPrintf("[arp_FindEntry] IP: %x ", lfix(ip));
#endif
	for (i = 0; i < MAX_ARP_ENTRIES; i++) {
		if (arpTable[i].ipAddr == ip) {
			memcpy(eth, arpTable[i].ethAddr, sizeof(eth_HwAddress));
			return ARP_SUCCESS;
		}
	}		
	return ARP_NO_ENTRY;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void arp_SendPacket(eth_HwAddress *eth_dst, in_HwAddress ip_dst, unsigned short type) {

    Item *buffer;
    arp_Header  *arp_pkt;

#ifdef DEBUG_ARP
    DebugPrintf("[arp_SendPacket] %s\n", (type == wfix(ARP_REPLY)) ? "ARP_REPLY": "ARP_REQUEST");
#endif
    arp_pkt = (arp_Header *)Get_Buffer(&buffer, ETH_HEADER_LENGTH);
    arp_pkt->hwType = wfix(arp_TypeEther);
    arp_pkt->protType = wfix(0x800);
    arp_pkt->hwProtAddrLen = wfix((sizeof(eth_HwAddress) << 8) + sizeof(in_HwAddress));
    arp_pkt->opcode = type;
    arp_pkt->srcIPAddr = net_IpAddr;
    arp_pkt->dstIPAddr = ip_dst;
    memcpy(arp_pkt->srcEthAddr, sed_ethMacAddr, sizeof(eth_HwAddress));
    if (type == wfix(ARP_REPLY))
        memcpy(arp_pkt->dstEthAddr, eth_dst, sizeof(eth_HwAddress));
    else  /*--- ARP_REQUEST ---*/
        memset(arp_pkt->dstEthAddr, 0, sizeof(eth_HwAddress));
    
    /*--- nun noch senden ---*/
    buffer->Buffer.Dword += sizeof(arp_Header);
    eth_Send_Packet(buffer, eth_dst, wfix(TYPE_ARP));
    
    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int arp_CheckPacket(arp_Header *req) {

    /*--- ein ARP-Packet für uns ---*/
#ifdef DEBUG_ARP
    DebugPrintf("[arp_CheckPacket] ");
#endif
    arp_index++;        /*--- immer erhöhen, um einen "zufälligen" Eintrag der arpTable zu löschen ---*/
    if ((req->dstIPAddr == net_IpAddr) || (req->srcIPAddr == net_IpAddr)) {
        arp_addEntry(req->srcIPAddr, req->srcEthAddr);
        switch (wfix(req->opcode)) {
            case ARP_REPLY:
#ifdef DEBUG_ARP
                DebugPrintf("REPLAY\n");
#endif
                break;
            case ARP_REQUEST:
#ifdef DEBUG_ARP
                DebugPrintf("REQ\n");
#endif
                if (req->srcIPAddr != net_IpAddr) {
                    arp_SendPacket(&req->srcEthAddr, req->srcIPAddr, wfix(ARP_REPLY));
                } 
                break;
            default:
#ifdef DEBUG_ARP
                DebugPrintf("DEFAULT\n");
#endif
                return ARP_IGNORE;
        }
        return ARP_SUCCESS;
    }
    return ARP_IGNORE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int arp_MapIn2Eth(longword ina, eth_HwAddress *ethap) {

    if (arp_FindEntry(ina, ethap) == ARP_SUCCESS) {
#ifdef DEBUG_ARP
        DebugPrintf(" found entry\n");
#endif
        return ARP_SUCCESS;
    }
    return ARP_NO_ENTRY;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int arp_Poll(void) {

    Item        *buffer;
    arp_Header  *arp_pkt;

    while (arp_Queue.size) {
        buffer = Dequeue_Buffer(&arp_Queue);
        arp_pkt = (arp_Header *)buffer->pData;
        if ((arp_pkt->hwType == wfix(arp_TypeEther)) && (arp_pkt->protType == wfix(0x800))) {
            arp_CheckPacket(arp_pkt);
        }
        Enqueue_Buffer(&free_Queue, buffer);
    }
    return arp_Queue.size;
}
    
