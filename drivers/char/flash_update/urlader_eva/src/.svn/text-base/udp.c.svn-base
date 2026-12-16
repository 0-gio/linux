/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "memory.h"
#include "errors.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "arp.h"
#include "tcp.h"
#include "udp.h"
#include "hw.h"
#include "xmac.h"
#include "revision.h"
#include "version.h"
#include "env.h"
#include "timer.h"

extern Queue         free_Queue;
extern in_HwAddress  net_IpAddr;

int autodetect_done = 0;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int udp_send_autodetect(in_HwAddress ip, unsigned char *data, unsigned int len) {

    Item        *buffer;
    udp_Header  *udp_pkt;
    pseudo_Header ph;
    unsigned int  udp_data_len;
    int         ret = 1;

    if (len && data) {
        
        if(Get_Buffer(&buffer, ETH_HEADER_LENGTH + IP_HEADER_LENGTH)) {
            udp_pkt = (udp_Header *)buffer->pData;
            buffer->pUserData = buffer->pData + UDP_HEADER_LENGTH;
            memcpy(buffer->pUserData, data, len);
            buffer->UserDataLen = len;
            udp_data_len = buffer->UserDataLen + UDP_HEADER_LENGTH;

            /*--- udp header ---*/
            udp_pkt->srcPort = wfix(UDP_BOOT_PORT);
            udp_pkt->dstPort = wfix(UDP_BOOT_PORT);
            udp_pkt->checksum = 0;
            udp_pkt->length = wfix(udp_data_len);

            /*--- Checksumme berechnen ---*/
            ph.src = net_IpAddr;
            ph.dst = ip;
            ph.mbz = 0;
            ph.protocol = UDP_PROTO;
            ph.length = udp_pkt->length;

            udp_pkt->checksum = checksum(udp_pkt, udp_data_len, &ph);
            
            buffer->dest_Queue = &free_Queue;
            ret = ip_Send_Packet(buffer, ip, UDP_PROTO, udp_data_len);
        }
    }
    return ret;
}

/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
unsigned int autodetect_Handler(Item *buffer) {
    
    ip_Header           *ip_pkt;
    udp_Header          *udp_pkt;
    unsigned int        ip_len, udp_len;
    autodetectPacket    txpacket, *rxpacket;
    unsigned int        bootloaderVersion;
    char                *errorstring = "no";
    pseudo_Header       ph;
    char                cp[64];
    int                 ret = 1;

    ip_pkt = (ip_Header *)buffer->pData;

    ip_len = in_GetHdrlenBytes(ip_pkt);
    buffer->pData += ip_len;                           /*--- skip ip_Header ---*/
    udp_pkt = (udp_Header *)buffer->pData;
    udp_len = wfix(ip_pkt->length) - ip_len;

    ph.src = ip_pkt->source;
    ph.dst = ip_pkt->destination;
    ph.mbz = 0;
    ph.protocol = UDP_PROTO;
    ph.length = wfix(udp_len);

    if (checksum(udp_pkt, udp_len, &ph) == 0) {
        if (udp_pkt->dstPort == wfix(UDP_BOOT_PORT)) {
            rxpacket = (autodetectPacket *)(buffer->pData + UDP_HEADER_LENGTH);
            bootloaderVersion = rxpacket->version;

#if defined(BIG_ENDIAN)
#if 0
            DebugPrintf("bootloaderVersion >> 0 0x%02x", ((bootloaderVersion >>  0) & 0xFF));
            DebugPrintf(" bootloaderVersion >> 8 0x%02x", ((bootloaderVersion >>  8) & 0xFF));
            DebugPrintf(" bootloaderVersion >> 16 0x%02x", ((bootloaderVersion >>  16) & 0xFF));
            DebugPrintf(" bootloaderVersion >> 24 0x%02x", ((bootloaderVersion >>  24) & 0xFF));
            DebugPrintf("\nMonitorMajorRev 0x%x MonitorMinorRev 0x%x TelogyMonitorRev 0x%x\n",
                    MonitorMajorRev, MonitorMinorRev, TelogyMonitorRev);
#endif
            if ((((bootloaderVersion >> 16) & 0xFF) == MonitorMajorRev) &&
                (((bootloaderVersion >>  8) & 0xFF) == MonitorMinorRev) &&
                (((bootloaderVersion >>  0) & 0xFF) == TelogyMonitorRev)) 
#elif defined(LITTLE_ENDIAN)
            if ((((bootloaderVersion >>  8) & 0xFF) == MonitorMajorRev) &&
                (((bootloaderVersion >> 16) & 0xFF) == MonitorMinorRev) &&
                (((bootloaderVersion >> 24) & 0xFF) == TelogyMonitorRev))
#else
#error "no Endian defined"
#endif /*--- #if defined(BIG_ENDIAN) ---*/
            {
                if (rxpacket->type == TYPE_REQUEST) {
                    /*--- wenn wir einen solchen REQUEST erhalten haben starten wir den ---*/
                    /*--- REBOOT- Timer -1- mal neu---*/
                    if (!autodetect_done) {
                        timer_clear(TIMER_START);    /*--- zuerst timer löschen, dann neu auf 10s setzen ---*/
                        Enqueue_Timer(&free_Queue, TIMER_START, timer_getvalue() + 10000);
                        autodetect_done = 1;
                    }
                    memset(&txpacket, 0, sizeof(autodetectPacket));
                    txpacket.version = rxpacket->version ;
                    txpacket.type = TYPE_RESPONSE;
                    if (rxpacket->data && (rxpacket->data != net_IpAddr)) {
                        if (tcp_Check_Connections() == TCP_SUCCESS) {   /*--- es sind keine Verbindungen aktiv ---*/
                            net_IpAddr = rxpacket->data;                /*--- wir setzen unsere IP_Addresse neu ---*/     
                            tcp_Set_Ip(net_IpAddr);
                            memset(cp, 0, sizeof(cp));
#if defined(BIG_ENDIAN)
                            sprintf(cp, "%d.%d.%d.%d", 
                                    (net_IpAddr >> 24) & 0xFF,
                                    (net_IpAddr >> 16) & 0xFF, 
                                    (net_IpAddr >> 8) & 0xFF,
                                    (net_IpAddr & 0xFF)
                                    );
#elif defined(LITTLE_ENDIAN)
                            sprintf(cp, "%d.%d.%d.%d", (net_IpAddr & 0xFF) , (net_IpAddr >> 8) & 0xFF,
                                                       (net_IpAddr >> 16) & 0xFF, (net_IpAddr >> 24) & 0xFF);
#else
#error "no Endian defined"
#endif /*--- #if defined(LITTLE_ENDIAN) ---*/
                            DebugPrintf("<set IP-Address to %s>\n", cp);
                            sys_setenv("my_ipaddress", cp);
                        }
                    }
                    /*--- die ip-addresse muss mit in umgekehrter Byteorder zurückgesand werden ---*/
#if defined(BIG_ENDIAN)
                    txpacket.data = 
                                    (((net_IpAddr >> 24) & 0xFF) <<  0) | 
                                    (((net_IpAddr >> 16) & 0xFF) <<  8) | 
                                    (((net_IpAddr >>  8) & 0xFF) << 16) | 
                                    (((net_IpAddr >>  0) & 0xFF) << 24);
#elif defined(LITTLE_ENDIAN)
                    txpacket.data = net_IpAddr;
#else
#error "no Endian defined"
#endif /*--- #if defined(LITTLE_ENDIAN) ---*/
                    ret = udp_send_autodetect(ip_pkt->source,(unsigned char*)&txpacket, sizeof(autodetectPacket));
                }
            } else
                errorstring = "urlader Version error";
        } else {
            ret++;
            /*--- sprintf(cp, "unsupported port %d", udp_pkt->dstPort); ---*/
            /*--- errorstring = cp; ---*/
        }
    } else
        errorstring = "checksum error";

    /*--- Enqueue_Buffer(&free_Queue, buffer); ---*/

    if (ret == 1)
        DebugPrintf("[autodetect_Handler] %s\n", errorstring);

    return ret;
}

