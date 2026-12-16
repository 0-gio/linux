/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "urlader_config.h"
#include "queue.h"
#include "ip.h"
#include "arp.h"
#include "icmp.h"
#include "tcp.h"
#include "ftp.h"
#include "udp.h"
#include "shell.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "target.h"

#ifndef NDEBUG
/*--- #define DEBUG_IP ---*/
#define DBG_IP(args...)     /*--- DebugPrintf(args) ---*/
#else
#define DBG_IP(args...)     /*--- DebugPrintf(args) ---*/
#endif

static char *Default_IP  = "192.168.178.1";
static char *Default_MAC = "0x00, 0x04, 0x0E, 0xFF, 0xFF, 0x01";

eth_HwAddress sed_ethMacAddr;
eth_HwAddress sed_ethBcastAddr;

in_HwAddress  net_IpAddr;
in_HwAddress  net_Gateway;
in_HwAddress  net_IpMask;

unsigned short  ip_id = 0;

Queue  ip_Queue;
Queue  eth_Tx_Queue;
extern Queue    free_Queue;
extern Queue    arp_Queue;
extern Queue    tcp_Queue;
#ifdef PING_SUPPORT
extern Queue    icmp_Queue;
#endif

/*------------------------------------------------------------------------------------------*\
 * Do a one's complement checksum
 * um die gleiche Funktion auch für tcp nutzen zu können kann die Summe des tcp_pseudoheaders
 * übergeben werden
\*------------------------------------------------------------------------------------------*/
unsigned short checksum(void *pData, int length, void *tcp_pshdr) {
    int len, i;
    unsigned int sum = 0;
    word *dp = pData;
    unsigned short *pshdr = tcp_pshdr;

    len = length >> 1;

    if (tcp_pshdr) {        /*--- include the tcp-pseudoheader ---*/
        for (i=0;i<6;i++) {
            sum += *pshdr++;
        }
    }

    while ( len-- > 0 ) {
        sum += *dp++;
    }
#if defined(BIG_ENDIAN)
    if ( length & 1 ) 
        sum += *dp & 0xFF00;
#elif defined(LITTLE_ENDIAN)
    if ( length & 1 ) 
        sum += *dp & 0x00FF;
#else
#error "NO ENDIAN DEFINED"
#endif /*--- #if defined(LITTLE_ENDIAN) ---*/


    /*--- sum  = wfix(sum); ---*/
    sum  = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    return ~(sum & 0xFFFF);
}
 
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int get_mac_address(char *env_name, eth_HwAddress *MacAddr) {

    unsigned int tmp;
    char *p;
    int i;

    if (!(p=sys_getenv(env_name)))
        return FALSE;

	for (i = 0; i < sizeof(eth_HwAddress); i++) {
        if (atox(p, &tmp, 16)) {
            p += 3;
            (*MacAddr)[i] = (char )tmp;
        } else 
            return FALSE;   /*--- keine gültige MAC- Adresse ---*/
	}
    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int convert_IP(char *str, unsigned int *IP_Address) {

    char    tmp[32];
    short   len = strlen(str);
    int     argc, i;
    unsigned int tmp_value;
    char    *argv[32];

    if (len && (len < 32)) {
        tmp[0] = 0;
        strcat(tmp, str);
        MakeCommandLine(tmp, &argc, argv, 1);   /*--- aus IP-Adresse einen argv bauen ohne '.' und ',' ---*/
        if (argc == 4) {
            for (i=0;i<argc;i++) {
                if (myatox(argv[i], &tmp_value) && (tmp_value < 255)) {
                    *IP_Address = (*IP_Address << 8) | (tmp_value & 0xFF); 
                } else
                    return FALSE;
            }
            return TRUE;
        }
    }
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef old_fix
unsigned int lfix(unsigned int a) {
#ifdef BIG_ENDIAN
    return a;
#else
    return (((a)>>24)&0x0ff)|(((a)>>8)&0x0ff00)|(((a)<<8)&0x0ff0000)|(((a)<<24)&0xff000000);
#endif

}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int init_ip(void) {

	unsigned int my_ipval;
	char *cp;
    int  no_IP = FALSE;
	
	net_IpAddr = 0;
	net_IpMask = 0;
  	net_Gateway = 0;

    memset(sed_ethBcastAddr, 0xff, sizeof(sed_ethBcastAddr));

    ip_Queue.head = ip_Queue.tail = NULL;
    ip_Queue.size = 0;
    eth_Tx_Queue.head = eth_Tx_Queue.tail = NULL;
    eth_Tx_Queue.size = 0;
#ifdef QUEUE_NAME
    ip_Queue.name = "ip_Queue";
    eth_Tx_Queue.name = "eth_Tx_Queue";
#endif

    /*--- wenn das TFFS falsch ist, gibts keine MAC-Adressen und die Box stellt sich tot ---*/
    if (!get_mac_address("maca", &sed_ethMacAddr))
        memcpy(sed_ethMacAddr, Default_MAC, sizeof(sed_ethMacAddr));

    cp = sys_getenv("my_ipaddress");
    while (!convert_IP(cp, &my_ipval)) {
        no_IP = 1;
        cp = Default_IP;
        sys_setenv("my_ipaddress", Default_IP);
    }

    net_IpAddr = lfix(my_ipval);        /*--- unsere Ip-Adresse in Netzwerkorder setzen ---*/ 
#if !defined(ARM946e) 
    Cpmac_Init();                       /*--- initialize ethernet interface ---*/
#endif
    ip_id = Rnd(); 
    Arp_Init();
#ifdef PING_SUPPORT
    Icmp_Init();
#endif
    Tcp_Init();
    Ftp_Init();

    return no_IP;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned char *Get_Buffer(Item **descriptor, unsigned short len) {
    
    *descriptor = Dequeue_Buffer(&free_Queue);
    
    /*--- DBG_IP("[Get_Buffer] "); ---*/
    if (*descriptor) {
        memset((*descriptor)->Data, 0, ETH_HEADER_LENGTH + IP_HEADER_LENGTH + TCP_HEADER_LENGTH);
        (*descriptor)->pUserData = (*descriptor)->pData = (*descriptor)->Data + len;
        (*descriptor)->Buffer.Dword = len;
        /*--- DBG_IP("len %d\n",len); ---*/
        return (*descriptor)->pData;
    }
    else { 
        /*--- DBG_IP("<no descriptor>\n"); ---*/
        return NULL;
    }
}
    
/*------------------------------------------------------------------------------------------*\
 * baut ein Ethernetpacket zusammen ACHTUNG alle Parameter werden in Network- Order angegeben
\*------------------------------------------------------------------------------------------*/
int eth_Send_Packet(Item *descriptor, eth_HwAddress *eth_Dest, unsigned short type) {
    
    unsigned char *p;

    if (descriptor) {
        p = descriptor->Data;
        if (eth_Dest)   /*--- Normalzustand ---*/
            memcpy(p, eth_Dest, 6);
        else            /*--- Broadcast ---*/
            memset(p, 0xFF, 6);
        memcpy(p+6, sed_ethMacAddr, 6);
        *((short *)(p+12)) = type; 

        if (descriptor->Buffer.Dword < 60)
            descriptor->Buffer.Dword = 60;

#if !defined(CONFIG_MIPS_AR9) && !defined(CONFIG_MIPS_VR9)
        descriptor->Packet.Dword = descriptor->Buffer.Dword; /*--- setzen der Packet-len ---*/
#endif

        Enqueue_Buffer(&eth_Tx_Queue, descriptor);
        return IP_SUCCESS;
    }
    return IP_NO_SENT;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ip_Send_Packet(Item *descriptor, unsigned int ip_dst, unsigned short Protokoll, unsigned int len) {

    ip_Header       *ip_pkt;
    eth_HwAddress   eth_Dest;

    ip_pkt = (ip_Header *)(descriptor->Data + ETH_HEADER_LENGTH);
    ip_pkt->vht = wfix(0x4500); /* Version 4, hdrlen = 5 tos 0 */
    ip_pkt->length = wfix(IP_HEADER_LENGTH + len);
    ip_pkt->identification = wfix(ip_id);
    ip_id++;
    ip_pkt->ttlProtocol = wfix((250<<8) + Protokoll);
    ip_pkt->checksum = 0;
    ip_pkt->source = net_IpAddr;
    ip_pkt->destination = ip_dst;
    ip_pkt->checksum = checksum(ip_pkt, IP_HEADER_LENGTH, 0);

#ifdef DEBUG_IP
    /*--- DebugPrintf("[ip_packet] return Packet len %d\n", descriptor->Control.Bits.DataLen); ---*/
#endif

    descriptor->Buffer.Dword += len;

    /*--- bevor wir senden suchen wir die MAC-Adresse des Ziels ---*/
    if ( arp_MapIn2Eth(ip_dst, &eth_Dest) != ARP_SUCCESS ) {
        DebugPrintf("<ARP_RESOLUTION failed>\n");
        arp_SendPacket(0, ip_dst, wfix(ARP_REQUEST));   /*--- arp-Request senden ---*/
        descriptor->retrans_cnt++;                          /*--- dieser Retransmit zählt noch nicht ---*/
        Enqueue_Buffer(descriptor->dest_Queue, descriptor);     /*--- Packet muss evtl. retransmitted werden ---*/
        return IP_NO_ARP_RES; 
    }

    return eth_Send_Packet(descriptor, &eth_Dest, wfix(TYPE_IP));
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ip_Poll(void) {

    Item *descriptor;
    eth_Header *eth;
	ip_Header *ip;
	int protocol;

    while (ip_Queue.size) {
        descriptor = Dequeue_Buffer(&ip_Queue);
        eth = (eth_Header *)descriptor->pData;
        descriptor->pData += ETH_HEADER_LENGTH;
        descriptor->type = eth->eth.type;
        if (eth->eth.type == wfix(TYPE_VLAN)) {
            descriptor->pData += sizeof(vlan_tag);
            descriptor->type = eth->vlan.type;
        }
        descriptor->dest_Queue = &free_Queue;

        switch (descriptor->type) {
            case wfix(TYPE_ARP):
                DBG_IP("[ip] arp\n");
                descriptor->dest_Queue = &arp_Queue;
                break;
            case wfix(TYPE_IP):
                /* do IP */
                /* 1. Verify checksum
                 * 2. Verify if the packet is meant for us 
                 * 3. Verify if the packet is broadcast 
                 * 4. Verify if the packet is meant to us through DHCP. 
                 */
                ip = (ip_Header *)descriptor->pData;
                if ((ip->destination == net_IpAddr)||(ip->destination == INADDR_BROADCAST)) {
                    if(checksum(ip, in_GetHdrlenBytes(ip), 0) == 0) {
                        
                        /*--- wir merken uns hier die MAC- Adresse, das spart später den ARP- Request ---*/
                        arp_addEntry(ip->source, eth->eth.source);

                        protocol = in_GetProtocol(ip);
                        descriptor->type = protocol;
                        
                        switch(protocol) {
                            /*--- #if defined(FTP_SERVER_SUPPORT) ---*/
                            case TCP_PROTO:
                                DBG_IP("[ip] tcp\n");
                                descriptor->dest_Queue = &tcp_Queue;
                                break;
                            case UDP_PROTO:
                                DBG_IP("[ip] udp\n");
                                /*--- Autodetecthandler aufrufen ---*/
                                autodetect_Handler(descriptor);
                                break;
                        #ifdef PING_SUPPORT
                            case ICMP_PROTO:
                                DBG_IP("[ip] icmp\n");
                                descriptor->dest_Queue = &icmp_Queue;
                                break;
                        #endif
                            default:
                                DBG_IP("[ip_Handler] no Protokoll index %d\n", descriptor->index);
                        }
                    } else {
                        DBG_IP("[ip_Handler] das Packet verworfen index %d\n",descriptor->index);
                        DebugPrintf("ip checksum error\n");
                    }
                    break;
                } else {
                    DBG_IP("[ip_Handler] das Packet verworfen index %d\n",descriptor->index);
                    /*--- das Packet ist nicht für uns bzw. hat einen falsche Checksumme ---*/
                    break;
                }
        }
        Enqueue_Buffer(descriptor->dest_Queue, descriptor);
    }
    return IP_SUCCESS;
}

