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
#include "timer.h"
#include "hw.h"
#include "target.h"

#ifndef NDEBUG
#define DEBUG_TCP
#define DBG_TCP(args...)        /*--- DebugPrintf(args) ---*/
#else
#define DBG_TCP(args...)
#endif

extern eth_HwAddress sed_ethMacAddr;
extern eth_HwAddress sed_ethBcastAddr;

extern in_HwAddress  net_IpAddr;
extern in_HwAddress  net_Gateway;
extern in_HwAddress  net_IpMask;

tcp_Socket      *tcp_allsocs;
tcp_Socket      rst_socket;

Queue           tcp_Queue;
extern Queue    free_Queue;
extern Queue    timer_Queue;

extern unsigned short ip_id; 

/*------------------------------------------------------------------------------------------*\
 * die wichtigsten Daten eines Packetes ausgeben
\*------------------------------------------------------------------------------------------*/
#ifdef DEBUG_TCP
#define IP  1
#define TCP 0
#define OUT 1
#define IN  0
void Dump_Packet(Item *buffer, unsigned short out, unsigned short type) {

    tcp_Header  *tcp;
    eth_Header  *eth;

    DBG_TCP("\n[Dump_%s_Packet] %d %s 0x%x ", out ? "OUT":"IN", buffer->index, (type == IP) ? "IP" : "TCP", buffer);
    
    eth = (eth_Header *)buffer->Data;
    
    if (type == TCP) {
        if (eth->eth.type == wfix(TYPE_VLAN))
            tcp = (tcp_Header *)(buffer->Data + ETH_HEADER_LENGTH + IP_HEADER_LENGTH + sizeof(vlan_tag));
        else
            tcp = (tcp_Header *)(buffer->Data + ETH_HEADER_LENGTH + IP_HEADER_LENGTH);
        DBG_TCP("tcp Source %d tcp Dest %d ", wfix(tcp->srcPort), wfix(tcp->dstPort));
        DBG_TCP("acknum %u seqnum %u ", lfix(tcp->acknum), lfix(tcp->seqnum));
        DBG_TCP("flags %x len %x window %d\n", wfix(tcp->flags) & 0xFF, wfix(tcp->flags) >> 8, wfix(tcp->window));

        /*--- DBG_TCP("&tcp->srcPort=0x%x sizeof(%d) = 0x%x\n", &(tcp->srcPort), sizeof(tcp->srcPort), tcp->srcPort); ---*/
        /*--- DBG_TCP("&tcp->dstPort=0x%x sizeof(%d) = 0x%x\n", &(tcp->dstPort), sizeof(tcp->dstPort), tcp->dstPort); ---*/
        /*--- DBG_TCP("&tcp->acknum=0x%x sizeof(%d) = 0x%x\n", &(tcp->acknum), sizeof(tcp->acknum), tcp->acknum); ---*/
        /*--- DBG_TCP("&tcp->seqnum=0x%x sizeof(%d) = 0x%x\n", &(tcp->seqnum), sizeof(tcp->seqnum), tcp->seqnum); ---*/
    }
}
#endif

/*------------------------------------------------------------------------------------------*\
 * Initialisieren der tcp- Queues & des tcp- Socketpointer
\*------------------------------------------------------------------------------------------*/
int Tcp_Init() {

    tcp_Queue.head = tcp_Queue.tail = NULL;
    tcp_Queue.size = 0;
#ifdef QUEUE_NAME
    tcp_Queue.name = "tcp_Queue";
#endif

    tcp_allsocs = 0;

    return TCP_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * Achtung die IP-Adresse und der Port werden in Netzwerkorder (Big-Endian) gespeichert
\*------------------------------------------------------------------------------------------*/
void tcp_init_Socket(tcp_Socket *s) {

    memset(s, 0, sizeof(tcp_Socket));

    s->rcv.ipAddr = net_IpAddr;         /*--- setzen unserer IP-Adresse in Netzwerkorder ---*/
    s->socket_id = ip_id++;             /*--- ip_id ist Eindeutig ---*/

    if (s != &rst_socket) {             /*--- beim rst_socket wird nur die Ip- Adresse gesetzt ---*/
        s->rcv.size = (WINDOW_PACKETS * MAX_SEG_SIZE);
        s->segmentsize = MAX_SEG_SIZE;  /*--- defaultvalue falls die Gegenstelle keinen Wert sendet ---*/
        s->snd.nxt = s->snd.ack = Rnd();
        s->rtt = RETRANSMIT_TIMEOUT<<2;
    }

#ifdef QUEUE_NAME
    s->snd.Queue.name = "snd_Queue";
    s->rcv.Queue.name = "rcv_Queue";
#endif

    return;

}

/*------------------------------------------------------------------------------------------*\
 * sendet ein tcp-Datenpacket
 *
\*------------------------------------------------------------------------------------------*/
int tcp_send(tcp_Socket *s) {

    Item        *buffer;
    tcp_Header  *tcp_pkt;
    pseudo_Header ph;
    unsigned int tcp_data_len;
    unsigned int maxsegopt;
#ifdef DEBUG_TCP
    unsigned int timer = timer_getvalue();
#endif

    DBG_TCP("<tcp_send>: Port %d timer %d ", wfix(s->snd.port), timer);

    if ((buffer = Dequeue_Buffer(&s->snd.Queue)) != NULL) {
        tcp_pkt = (tcp_Header *)buffer->pData;
        tcp_pkt->srcPort = s->rcv.port;
        tcp_pkt->dstPort = s->snd.port;

        DBG_TCP("seq %u ack %u ", s->snd.nxt, s->rcv.nxt);
        tcp_pkt->seqnum = lfix(s->snd.nxt);
        tcp_pkt->acknum = lfix(s->rcv.nxt);
        tcp_pkt->window = wfix(s->rcv.size);         /*--- send our windowsize ---*/
        tcp_pkt->urgentPointer = 0;
        tcp_pkt->checksum = 0;

        s->snd.nxt += buffer->UserDataLen;           /*--- unsere Sequenznummer erhöhen ---*/
        tcp_data_len = buffer->UserDataLen + TCP_HEADER_LENGTH;

        /*--- das erste von uns gesendete Packet muss unsere Max SegmentSize enthalten ---*/
        /*--- zum Glück sind nie Daten in diesem Packet, so können wir die 4 Bytes einfach einfügen ---*/
        if ( s->flags & SYN ) {
            tcp_pkt->flags = wfix(s->flags | 0x6000);
            maxsegopt = lfix(0x02040000 + MAX_SEG_SIZE);    /*--- insert tcp-options (M)aximum(S)egement(S)ize ---*/
            memcpy(buffer->pUserData, &maxsegopt, sizeof(maxsegopt));
            buffer->tcpExtraLen = 4;                        /*--- wird für ein eventuelles Retransmit gebraucht ---*/
            tcp_data_len += 4;
        } else {
            tcp_pkt->flags = wfix(s->flags | 0x5000);
            buffer->tcpExtraLen = 0;
        }

        /*--- nun noch die Checksumme für TCP berechnen ---*/
        ph.src = s->rcv.ipAddr;
        ph.dst = s->snd.ipAddr;
        ph.mbz = 0;
        ph.protocol = TCP_PROTO;
        ph.length = wfix(tcp_data_len);
        /*--- DebugPrintf("tx: tcp_data_len %d\n", tcp_data_len); ---*/

        tcp_pkt->checksum = checksum(tcp_pkt, tcp_data_len, &ph);
               
#ifdef DEBUG_TCP
        DBG_TCP("-> %d", tcp_data_len);
        Dump_Packet(buffer, OUT, TCP);      /*--- dump outgoing packet ---*/
#endif

        /*--- den Buffer für ein retransmit aufheben, wenn Daten oder Flags gesendet wurden ---*/
        /*--- ein einfaches ACK benötigt keinen Retransmit ---*/
        if ((s->flags & NACK_MASK) || buffer->UserDataLen) {
            buffer->retrans_cnt = MAX_RETRANSMIT_COUNT;
            buffer->type = TIMER_TCP_RETRANS;
            buffer->DataHandler = s->DataHandler;
            buffer->timeout = timer_getvalue() + s->rtt;        /*--- das Timeout setzen ---*/
            buffer->acknum = s->snd.nxt;            /*--- anhand dieser Nummer kann der Timer gelöscht werden ---*/
            buffer->dup_ack_cnt = 0;
            buffer->dest_Queue = &timer_Queue;
        } 

        /*--- das Packet weiter verarbeiten und senden ---*/
        ip_Send_Packet(buffer, s->snd.ipAddr, TCP_PROTO, tcp_data_len);

        /*--- SYN & FIN erhöhen unsere Sequenznummer ---*/
        if ( (s->flags & SYN) || (s->flags & FIN) ) {     
            s->snd.nxt++;
        }
  
        s->flags = 0;
        
        return TCP_SUCCESS; 
    }
    return TCP_NO_BUFFER;
}

/*------------------------------------------------------------------------------------------*\
 * prüft ob noch ein Packet in der SendeQueue des Sockets ist, gibt dieses zurück, oder
 * erstellt einen neuen TCP_Buffer
\*------------------------------------------------------------------------------------------*/
unsigned char *Get_TCP_Buffer(tcp_Socket *s, Item **buffer) {

    unsigned char *ret = NULL;

    /*--- wenn der letzte Buffer in der Queue voll ist, ist timeout == 0 ---*/
    /*--- wir holen dann einen aus der free_Queue ---*/
    if (s->snd.Queue.tail && (s->snd.Queue.tail->timeout)) {
        *buffer = Dequeue_Buffer_Tail(&s->snd.Queue);
        ret = (*buffer)->pUserData;
    } else if (Get_Buffer(buffer, ETH_HEADER_LENGTH + IP_HEADER_LENGTH)) {
        /*--- kein Buffer gefunden, wir haben einen neuen geholt ---*/
        (*buffer)->pUserData += TCP_HEADER_LENGTH;
        if (s->push)
            (*buffer)->timeout = 0;
        else 
            (*buffer)->timeout = timer_getvalue() + SEND_TIMER;
        (*buffer)->socket_id = s->socket_id;
        ret = (*buffer)->pUserData;
    }
    return ret;
}

/*------------------------------------------------------------------------------------------*\
 * senden eines Packetes mit dem angegebenen Flag
\*------------------------------------------------------------------------------------------*/
unsigned int tcp_send_flag(tcp_Socket *s) {
    
    Item *buffer;

    DBG_TCP("[tcp_send_flag] 0x%x ", s->flags);

    /*--- wenn kein Buffer in der send-Queue dann muss ein neuer her ---*/
    if (!s->snd.Queue.head) {
        if (Get_TCP_Buffer(s, &buffer)) {
            Enqueue_Buffer(&s->snd.Queue, buffer);
        } else
            return TCP_NO_BUFFER;
    }
    return tcp_send(s);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void tcp_update_windowsize(tcp_Socket *s) {

    s->flags = ACK;
    tcp_send_flag(s);

}

/*------------------------------------------------------------------------------------------*\
 * Send pending data
\*------------------------------------------------------------------------------------------*/
unsigned int tcp_flush(tcp_Socket *s) {

    unsigned int ret = TCP_IGNORE;

    DBG_TCP("<tcp_flush> Port %d", wfix(s->snd.port));

    if ((s->state == LISTEN) || (s->state == CLOSED))
        return ret;

    DBG_TCP(" snd.Queue.size %d snd.contain %d\n", s->snd.Queue.size, s->snd.contain);
    while (s->snd.Queue.size && s->snd.contain) {
        s->flags = PUSH+ACK;
        tcp_send(s);
        ret = TCP_SUCCESS;
    }
    return ret;
}

/*------------------------------------------------------------------------------------------*\
 * retransmit a packet
 * wir senden das Packet einfach noch mal, ip_Send_Packet stellt ein neues ip-Packet zusammen
 * ACHTUNG: buffer->Packet.Bits.DataLen muss vorher berichtigt werden
\*------------------------------------------------------------------------------------------*/
void tcp_retransmit(tcp_Socket *s, Item *buffer) {

    int len;

    buffer->dest_Queue = &timer_Queue;
    len = buffer->UserDataLen + buffer->tcpExtraLen + TCP_HEADER_LENGTH;
    buffer->Buffer.Dword -= len;
    s->rtt <<= 1;
    buffer->timeout = timer_getvalue() + s->rtt;     /*--- das Timeout verlängern ---*/
    ip_Send_Packet(buffer, s->snd.ipAddr, TCP_PROTO, len);
    return;
}

/*------------------------------------------------------------------------------------------*\
 * löscht bestätigte Buffer aus der Timer-Queue
 * sendet durch ACK angeforderte Buffer erneut
 * todo: die Differenz aus timer_value und timeout zurückgeben. hieraus kann ein Retransmittimeout berechnet werden
\*------------------------------------------------------------------------------------------*/
#define FREE_BUFFER 0
#define RETRANS_BUFFER 1
unsigned int tcp_remove_timer(tcp_Socket *s, unsigned int acknum, unsigned short mode) {

    Item    *buffer;
    unsigned int i = timer_Queue.size;
    unsigned int removed_buffer = 0;
    /*--- int rtt, diff; ---*/

    DBG_TCP("[tcp_remove_timer] timer_Queue.size %d\n", i);
    while (i--) {
        buffer = Dequeue_Buffer(&timer_Queue);
        if (buffer && (buffer->type == TIMER_TCP_RETRANS)) {
            /*--- unterscheiden zwischen free_Queue & retransmit ---*/
            /*--- wir senden Buffer aus der timer_Queue noch einmal, wenn sie per ACK angefordert werden ---*/
            DBG_TCP("idx %d DataHandler 0x%x s->DataHandler 0x%x acknum %d\n",buffer->index, buffer->DataHandler, s->DataHandler, buffer->acknum);
            if (buffer->DataHandler == s->DataHandler) {
                if (mode == FREE_BUFFER) {
                    if (buffer->acknum <= acknum) {
                        DBG_TCP("[tcp_remove_timer] free %d acknum %u UserDataLen %d\n", 
                                buffer->index, buffer->acknum, buffer->UserDataLen);
                        s->snd.contain -= buffer->UserDataLen;
                        buffer->dest_Queue = &free_Queue;       /*--- buffer soll in die free_Queue ---*/
                        removed_buffer++;
                        /*--- die RTT berechnen ---*/
                        /*--- rtt = timer_getvalue() - (buffer->timeout - RETRANSMIT_TIMEOUT); ---*/
                        /*--- diff = rtt - s->rtt; ---*/
                        /*--- DebugPrintf("[tcp_remove_timer] rtt %d diff %d ", rtt, diff); ---*/
                        /*--- rtt = s->rtt + diff; ---*/
                        /*--- if (rtt < 200) ---*/
                            /*--- s->rtt = 200; ---*/
                        /*--- else ---*/
                            /*--- s->rtt = rtt; ---*/
                        /*--- DebugPrintf("timeout %d\n", s->rtt); ---*/
                    }
                } else {    /*--- mode == RETRANS_BUFFER ---*/
                    /*--- den buffer der auf das ack passt noch einmal senden ---*/
                    if (buffer->acknum == (acknum + buffer->UserDataLen)) {
                        if (buffer->dup_ack_cnt++ > DUP_ACK_CNT) {  
                            DBG_TCP("[tcp_remove_timer retransmit] %d acknum %u UserDataLen %d\n", 
                                buffer->index, buffer->acknum, buffer->UserDataLen);
                            buffer->dup_ack_cnt = 0;
                            /*--- s->rtt = s->rtt << 1; ---*/   /*--- jedes Retransmit verdoppelt das Timeout ---*/
                            tcp_retransmit(s,buffer);
                            return 0;                           /*--- der Buffer darf nicht in die Queue zurück ---*/
                        }
                    }
                }
            }
        } 
        Enqueue_Buffer(buffer->dest_Queue, buffer);
    }
    return removed_buffer;
}

/*------------------------------------------------------------------------------------------*\
 * überprüft welche Elemente aus der Retransmitqueue durch ACK bestätigt wurden, diese werden
 * gelöscht.
 * gibt zurück, wieviele Daten noch unbestätigt sind
\*------------------------------------------------------------------------------------------*/
int tcp_check_ack(tcp_Socket *s, unsigned short flags, unsigned int acknum) {

    if ( flags & ACK ) {
        if ( acknum > s->snd.nxt ) {
            /*--- hier stimmt etwas nicht, es werden mehr Daten bestätigt als jemals gesendet wurden ---*/
            DebugPrintf("[tcp_check_ack] <wrong ack> %u\n", acknum);
            return TCP_INVAL_SEG;
        } else if ( acknum >= s->snd.ack ) {
            /*--- unsere Daten werden bestätigt ---*/
            s->snd.ack = acknum;                    /*--- update acked data ---*/
            if (tcp_remove_timer(s, acknum, FREE_BUFFER) == 0) {
                if (timer_Queue.size > 2) {
                    /*--- es sind womöglich Daten verloren gegangen, wenn in der Timerqueue Elemente sind ---*/
                    DBG_TCP("[tcp] <Retransmit>\n");
                    tcp_remove_timer(s, acknum, RETRANS_BUFFER);
                }
            }
        }
    } 
    DBG_TCP("[tcp_check_ack] return %d\n", s->snd.nxt - s->snd.ack);
    return (s->snd.nxt - s->snd.ack);     /*--- snd->next wird beim senden gesetzt ---*/
}

/*------------------------------------------------------------------------------------------*\
 * die angekommenen Daten werden geprüft, die Eingangskontrolle überstehen nur Packete deren
 * Daten im rcv-Window liegen.
\*------------------------------------------------------------------------------------------*/
int tcp_handle_data(tcp_Socket *s, unsigned short flags, unsigned int seqnum, Item *buffer) {

    int     diff = 0;
    Item    *tmp;
    static unsigned int last_seqnum = 0;

    DBG_TCP("[tcp_handle_data] len %d seqnum %u next %u ",buffer->UserDataLen, seqnum, s->rcv.nxt);

    if (!buffer->UserDataLen) {
        DBG_TCP("[%s] UserDataLen = 0\n", __FUNCTION__);
        s->flags = ACK;
        tcp_send_flag(s);
        return TCP_SUCCESS;
    }

    if (seqnum > s->rcv.nxt) {
        /*--- DebugPrintf("[tcp_handle_data] len %d seqnum %x (last %x) next %x ",buffer->UserDataLen, seqnum, last_seqnum, s->rcv.nxt); ---*/
        /*--- hier ist ein Packet verloren gegangen ---*/
        DebugPrintf("<REJECTED 0x%x>\n", seqnum);
        /*--- wir senden unseren aktuellen Stand, um ein Retransmit zu beschleunigen ---*/
        s->flags = ACK;
        tcp_send_flag(s);
        /*--- DebugPrintf("[save %x->%x]", buffer, seqnum); ---*/
        buffer->dest_Queue = &(s->History);
        return TCP_IGNORE;
    }

    if (seqnum < s->rcv.nxt) {
        /*--- ein Retransmitt - einen Teil der Daten haben wir also schon ---*/
        diff = s->rcv.nxt - seqnum;
        DBG_TCP("<diff %d > ", diff);
        buffer->pUserData += diff;
        buffer->UserDataLen -= diff;
        seqnum = s->rcv.nxt;
    }
    if (buffer->UserDataLen && (seqnum == s->rcv.nxt)) {
        DBG_TCP("datalen %d\n", buffer->UserDataLen);
        /*--- DebugPrintf("datalen %d\n", buffer->UserDataLen); ---*/
        s->rcv.nxt += buffer->UserDataLen;
        s->rcv.size -= buffer->UserDataLen;         /*--- unsere Windowsize aktualisiern ---*/

        buffer->type = APPL_DATA;
        buffer->dest_Queue = s->DataHandler;        /*--- der Buffer enthält Daten, wir lenken ihn um ---*/
        if (Get_TCP_Buffer(s, &tmp))                /*--- einen Buffer für ein ACK einqueuen, ---*/
            Enqueue_Buffer(&s->snd.Queue, tmp);     /*--- der wird später gesendet ---*/

        last_seqnum = seqnum;
    } 
    return TCP_SUCCESS;
} 

/*------------------------------------------------------------------------------------------*\
 * Handler for incoming packets.
\*------------------------------------------------------------------------------------------*/
unsigned int handle_tcp(tcp_Socket *s, tcp_Header *tcp_pkt, Item *buffer, in_HwAddress srcIp) {

    unsigned int    seqnum, acknum;
    unsigned short  flags;
    unsigned int    len = buffer->UserDataLen;
    int             check_ack;
   
    flags  = wfix(tcp_pkt->flags);
    seqnum = lfix(tcp_pkt->seqnum);
    acknum = lfix(tcp_pkt->acknum);

    DBG_TCP("\n(handle_tcp) port %d flags 0x%x len %d seq %u ack %u\n", wfix(s->snd.port), (unsigned int)flags & 0xFF, len, seqnum, acknum);
   
    /*--- vorweg ein paar kurze Tests auf Gültigkeit ---*/
    if ( s->state > SYNSENT ) {
        if ( len ) {
            /*--- wenn wir Daten erhalten, müssen diese im rcv-Window liegen, das Receivewindow muss > 0 sein ---*/
            if ( !s->rcv.size || 
                 !(((seqnum >= s->rcv.nxt) && (seqnum < (s->rcv.nxt + s->rcv.size))) ||
                  (((seqnum + len) >= s->rcv.nxt) && (seqnum + len < (s->rcv.nxt + s->rcv.size)))) ) {
                /*--- das Segment ist nicht gültig ---*/
                DBG_TCP("[handle_tcp] <Segment ungueltig: rcv.next %u rcv.size %d>\n", s->rcv.nxt, s->rcv.size);
                return ACK;     /*--- ACK senden ---*/
            }
        }
    } 
    
    if ( (s->state > LISTEN) && (flags & RST) ) {
        /*--- RST ist ein aktiver Abbruch der Verbindung ---*/
        DBG_TCP("[handle_tcp] state %d <RST received Port %d Reset connection>\n", s->state, wfix(s->snd.port));
        return CLEAR;       /*--- Socket aufräumen ---*/
    }

    if ((s->state > SYNSENT) && (flags & SYN)) {
        /*--- hier darf kein SYN ankommen RST senden ---*/
        DBG_TCP("[handle_tcp] state %d <SYN received Port %d>\n",s->state, wfix(s->snd.port));
        return RST;         /*--- RST senden ---*/
    }

    s->push = (flags & PUSH);
    s->snd.size = wfix(tcp_pkt->window);
    /*--- im jetzigen Zustand können nur 4 Buffer per DMA gesendet werden, der 5. geht verloren ---*/
    if (s->snd.size > (MAX_SEG_SIZE << 2))  /*--- für den Fall einer sehr kleinen Windowsize ---*/
        s->snd.size = MAX_SEG_SIZE << 2;

    check_ack = tcp_check_ack(s, flags, acknum);    

    switch ( s->state ) {
        case LISTEN:
            DBG_TCP("<Listen:>");
            /*--- Verbindungsparameter der Gegenstelle aufnehmen ---*/
            s->rcv.nxt = seqnum + 1;                            /*--- set forein seq-number ---*/
            s->snd.port = tcp_pkt->srcPort;                     /*--- set forein port & ip ---*/
            s->snd.ipAddr = srcIp;
            if ( flags & ACK )
                return RST;
            else if ( flags & SYN )
                return SYN;
            break;

        case SYNSENT:
            DBG_TCP("<SYNSENT:>");
            if ( flags & ACK ) {
                if ( acknum != s->snd.nxt ) {
                    return RST;     /*--- hier ist was schief gelaufen RST senden---*/
                }
            }
            if ( flags & SYN ) {
                s->rcv.nxt = seqnum + 1;
                if ( flags & ACK ) {
                    s->snd.ack = acknum;
                    s->state = ESTAB;
                    Enqueue_Message(s->DataHandler, s->DataHandler, APPL_OPEN, 0, 0);
                } else {
                    return SYN;
                }
                return ACK;
            }
            break;

        case SYNRCV:
            DBG_TCP("<SYNRCV:>");
            if ( flags & ACK ) {
                if (acknum != s->snd.nxt) {
                    return RST;     /*--- hier ist was schief gelaufen, RST senden ---*/
                } else {
                    DBG_TCP(" going to <ESTAB>\n");
                    s->snd.ack = acknum;
                    s->state = ESTAB;
                    Enqueue_Message(s->DataHandler, s->DataHandler, APPL_OPEN, 0, 0);
                }
                break;
            }
            if ( flags & FIN ) {
                return FIN;     /*--- die Gegenstelle hat die Verbindung abgebaut ---*/
            }
            break;
            
        case ESTAB:
            DBG_TCP("<ESTAB:>");
            /*--- sind neue Daten angekommen, die müssen durch ACK bestätigt werden ---*/
            if (tcp_handle_data(s, flags, seqnum, buffer) == TCP_SUCCESS) {
                if ( flags & FIN ) {
                    return FIN;     /*--- die Gegenstelle hat die Verbindung abgebaut ---*/
                }
            }
            if ( flags & PUSH ) {
                return PUSH;
            }
            break;

        case FINWT1:
            DBG_TCP("<FINWT1:>");
            /*--- sind neue Daten angekommen, die müssen durch ACK bestätigt werden ---*/
            if (tcp_handle_data(s, flags, seqnum, buffer) == TCP_SUCCESS) { 
                /*--- wenn alle Daten bestätigt wurden, dann ist unser FIN angekommen ---*/
                if (check_ack == 0) {
                    s->state = FINWT2;
                    if ( flags & FIN ) {
                        return TIMEWT;
                    }
                } else {
                    /*--- unsere Daten sind noch nicht alle bestätigt ---*/
                    if ( flags & FIN ) {
                        s->rcv.nxt++;           /*--- das FIN müssen wir berücksichtigen ---*/
                        s->state = CLOSING;
                        return ACK;
                    }
                }
            }
            break;

        case FINWT2:
            DBG_TCP("<FINWT2:>");
            /*--- für uns ist die Sache beendet wir warten noch auf das FIN ---*/
            /*--- wir haben noch kein FIN erhalten, es können noch daten kommen ---*/
            if (tcp_handle_data(s, flags, seqnum, buffer) == TCP_SUCCESS) {
                if ( flags & FIN ) {
                    return TIMEWT;
                }
            }
            break;

        case CLOSING:
            DBG_TCP("<CLOSING:>");
            if (check_ack == 0) {
                return TIMEWT_CLOSE;    /*--- wir gehen in den state == TIMEWT aber ohne das FIN zu bestätigen ---*/
            }
            break;

        case LASTACK:
            DBG_TCP("<LASTACK:>");
            if (check_ack == 0) {
                /*--- das letzte, was hier ankommen darf ist das ACK für unser FIN ---*/
                return CLEAR;
            }
            break;

        case TIMEWT:
            DBG_TCP("<TIMEWT:>");
            if ( flags & FIN) {
                return ACK;     /*--- requeue timer 2xMSL ---*/
            } 
            break;
    }
    return TCP_IGNORE;
}

/*------------------------------------------------------------------------------------------*\
 * Unthread a socket from the socket list, if it's there 
\*------------------------------------------------------------------------------------------*/
void tcp_Unthread(tcp_Socket *ds) {

    tcp_Socket *s, *prev = NULL;

    ds->state = CLOSED;
    if (ds->DataHandler) {
        Enqueue_Message(ds->DataHandler, ds->DataHandler, APPL_CLOSE, 0, 0);
        tcp_remove_timer(ds, -1, FREE_BUFFER);
    }

    for (s = tcp_allsocs; s; s = s->next) {
        if (s == ds) {
            Free_Queue(&s->snd.Queue);
            if (s == tcp_allsocs)
                tcp_allsocs = s->next;
            else if (prev)
                prev->next = s->next;
            else {
                DBG_TCP("<tcp_Unthread> no prev\n");
#ifdef DEBUG_TCP
                while (1);
#endif
            }
            DBG_TCP("<connection cleared>\n");
            return;
        }
        prev = s;
    }
}

/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
unsigned int tcp_Poll(void) {

    Item            *buffer;
    tcp_Header      *tcp_pkt;
    ip_Header       *ip_pkt;
    tcp_Socket      *s;
    unsigned int    ip_len, tcp_len, tcp_header_len;
    pseudo_Header   ph;
    unsigned int    timer = timer_getvalue(); 

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    void handle_one_packet(void) {
        if (buffer->type != TYPE_TCP) {
            for ( s = tcp_allsocs; s; s = s->next ) {
                if (s->DataHandler == buffer->DataHandler) {
                    if (buffer->type == TIMER_TCP_TIMEWT)
                        break;
                    if (s->socket_id == buffer->socket_id)
                        break;
                }
            }
            if (!s) {
                DBG_TCP("[tcp_Poll]<no Socket found> type %x\n", buffer->type);
                buffer->type = 0;
            }
        }
        buffer->dest_Queue = &free_Queue;

        switch (buffer->type) {
            case APPL_DATA:
                DBG_TCP("[tcp_Poll] <ApplData>\n");
                s->rcv.size += buffer->UserDataLen;     /*--- unsere Windowsize updaten ---*/
                break;
            case TIMER_TCP_TIMEWT:
                DBG_TCP("[tcp_Poll] <TimeWAIT>\n"); 
                tcp_Unthread(s);
                break;
            case TIMER_TCP_RETRANS:                                 /*--- retransmit Timer ---*/
                DBG_TCP("[tcp_Poll] <TcpRetrans>\n");
                if (buffer->retrans_cnt < MAX_RETRANSMIT_COUNT)     /*--- Retransmit infolge ARP ---*/
                    DebugPrintf("[timeout] <Retransmit> %d %d\n", buffer->index, buffer->retrans_cnt);
                if (buffer->retrans_cnt > 0) {                      /*--- wir senden nur 4 mal ---*/
                    tcp_retransmit(s, buffer);
                    buffer->retrans_cnt--;
                    /*--- wir müssen hier zurückkehren, da der Buffer in der Sende_Queue ist und ---*/ 
                    /*--- nicht mehr angefasst werden darf ---*/
                    return; 
                } 
                /*--- wir bekommen keine Antwort und geben auf ---*/
                /*--- der Buffer kommt in die free_Queue ---*/
                tcp_Abort(s);   
                break;
            case TYPE_TCP:
                DBG_TCP("[tcp_Poll] <Tcp>\n");
                ip_pkt = (ip_Header *)buffer->pData;
                ip_len = in_GetHdrlenBytes(ip_pkt);
/*--- DebugPrintf("ip_len=%d\n", ip_len); ---*/
                buffer->pData += ip_len;                /*--- skip ip_Header ---*/
                tcp_pkt = (tcp_Header *)buffer->pData;
                tcp_len = wfix(ip_pkt->length) - ip_len;
/*--- DebugPrintf("tcp_len=%d\n", tcp_len); ---*/
                tcp_header_len = ((wfix(tcp_pkt->flags) >> 12) << 2);
/*--- DebugPrintf("tcp_header_len=%d\n", tcp_header_len); ---*/

                buffer->pUserData = buffer->pData + tcp_header_len;
                buffer->UserDataLen = tcp_len - tcp_header_len;
/*--- DebugPrintf("UserDataLen=%d\n", buffer->UserDataLen); ---*/

                ph.src = ip_pkt->source;                /*--- test checksum ---*/
                ph.dst = ip_pkt->destination;
                ph.mbz = 0;
                ph.protocol = TCP_PROTO;
                ph.length = wfix(tcp_len);

                if ( checksum(tcp_pkt, tcp_len, &ph) == 0 ) {
                    for ( s = tcp_allsocs; s; s = s->next ) { /*--- einen passenden Socket suchen ---*/
                        if ( (s->rcv.port == tcp_pkt->dstPort) ) {
                            if ( s->snd.port == 0 ) {       /*--- wir sind im Listen- State ---*/
                                DBG_TCP(" listen state, break\n");
                                break;
                            } else if ((s->snd.port == tcp_pkt->srcPort) && (s->snd.ipAddr == ip_pkt->source)) {
                                DBG_TCP("s->snd.port(%d) == tcp_pkt->srcPort(%d) && s->snd.ipAddr(%d) == ip_pkt->source(%d) \n",
                                        s->snd.port, tcp_pkt->srcPort, s->snd.ipAddr, ip_pkt->source);
                                break;
                            }
                        }
                    }

#ifdef DEBUG_TCP
                    Dump_Packet(buffer, IN, TCP);      /*--- dump incoming packet ---*/
#endif
                    if (!s) {
                        DBG_TCP("<no Handle for Port %d!!!>\n", wfix(tcp_pkt->dstPort));
                        
                        if (wfix(tcp_pkt->flags) & RST) { /*--- RST- Packet, kann ignoriert werden ---*/
                            break;
                        }
                        
                        /*--- wir wollen ein RST senden, da wir keinen gültigen Port haben erzeugen wir einen ---*/
                        /*--- mit tcp_Listen() und lassen ihn von handle_tcp() ausfüllen ---*/
                        /*--- hinterher ändern wir den Status und senden damit ein RST ---*/
                        s = &rst_socket;
                        tcp_Listen(s, 0, &free_Queue);
                        s->rcv.port = tcp_pkt->dstPort;
                    }

                    buffer->DataHandler = s->DataHandler; /*--- wir haben einen passenden Port gefunden ---*/
                    buffer->socket_id = s->socket_id;

                    /*--- tcp- Options ---*/ 
                    if (tcp_header_len != sizeof(tcp_Header)) { /*--- es gibt Optionen ---*/
                        unsigned char *p = (unsigned char *)tcp_pkt + sizeof(tcp_Header);
                        DBG_TCP("[Option] len %d %x %x %x %x\n", tcp_header_len, p[0], p[1], p[2], p[3]);
                        while (p < ((unsigned char *)tcp_pkt + tcp_header_len)) {
                            switch(*p) {
                                case 2:                         /*--- unsere max. Segmentsize ---*/
                                    s->segmentsize = (p[2] << 8) + p[3];
                                    p += p[1];
                                    break;
                                case 1:
                                    p++;
                                    break;
                                case 0:
                                    p = (unsigned char *)tcp_pkt + tcp_header_len;   /*--- ende der Option_list ---*/
                                    break;
                                default:
                                    p += p[1];
                            }
                        }
                    }

                    s->flags = handle_tcp(s, tcp_pkt, buffer, ip_pkt->source);

                    if (s == &rst_socket) /*--- nun den Status für ein RST ändern ---*/
                        s->flags = RST;

                    /*--- DBG_TCP("[tcp_Poll] - s->flags 0x%x ", s->flags); ---*/
                    /*--- alles was hier aufgeführt ist muss *sofort* ein ACK verschicken ---*/
                    switch (s->flags) {
                        case RST:
                            /*--- wir senden ein RST- Packet und räumen auf ---*/
                            if (!(wfix(tcp_pkt->flags) & ACK)) {
                                /*--- es ist kein ACK gesetzt, wir müssen unsere seqnum anpassen ---*/
                                /*--- s->snd.nxt += buffer->UserDataLen; ---*/
                                s->rcv.nxt += buffer->UserDataLen;
                                s->flags += ACK;
                            } else {
                                s->snd.nxt = lfix(tcp_pkt->acknum);
                            }
                            tcp_send_flag(s);
                        case CLEAR:                 /*--- wir bereinigen den Socket ---*/
                            tcp_Unthread(s);
                            s->flags = TCP_IGNORE;
                            break;
                        case SYN:                   /*--- wir senden ein SYN- Packet ---*/
                            DBG_TCP("<going SYNRCV>\n");
                            s->state = SYNRCV;
                            break;
                        case FIN:
                            /*--- die Gegenstelle hat die Verbindung geschlossen ---*/
                            /*--- wir flushen den Socket und senden ein FIN- Packet ---*/
                            if (TCP_SUCCESS == tcp_flush(s)) /*--- wenn tcp_flush() Daten sendet, ---*/
                                s->flags = FIN;              /*--- muss das flag neu gesetzt werden ---*/
                            s->rcv.nxt++;           /*--- wir müssen auch das FIN bestätigen ---*/
                            s->state = LASTACK;
                            break;
                       case TIMEWT_CLOSE:
                            s->state = TIMEWT;
                            Enqueue_Timer(s->DataHandler, TIMER_TCP_TIMEWT, timer + 10);
                            s->flags = TCP_IGNORE;  /*--- wir müssen nichts mehr senden ---*/
                            break;
                       case TIMEWT:
                            s->rcv.nxt++;       /*--- wir müssen das FIN mit bestätigen ---*/
                            s->state = TIMEWT;
                            Enqueue_Timer(s->DataHandler, TIMER_TCP_TIMEWT, timer + 10);
                            /*--- wir müssen noch ein letztes ACK senden ---*/
                        case ACK:               /*--- wir bestätigen mit den Daten unseren Stand ---*/
                            s->flags = 0;
                            break;
                    }
                    
                    /*--- wenn was wichtiges passiert ist, dann senden wir ein ACK ---*/
                    if (s->flags != TCP_IGNORE) {
                        s->flags += ACK;
                        tcp_send_flag(s);
                    } 
                
                } else {
                    DebugPrintf("tcp_Packet <Checksum not correct!>\n");
                }
                break;  /*--- TCP_DATA_IN ---*/
            default:
                DBG_TCP("[tcp_Poll] <type=0x%x>\n", buffer->type);     
                break;  /*--- TCP_DATA_IN ---*/
        }   /*--- switch ---*/
        Enqueue_Buffer(buffer->dest_Queue, buffer);     /*--- den Buffer seiner Bestimmung zuführen ---*/
    }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    /*--- zuerst sehen wir nach, ob es etwas zu senden gibt ---*/
    for ( s = tcp_allsocs; s; s = s->next ) {
        while (s->snd.Queue.head && (s->snd.Queue.head->timeout < timer)) {
            DBG_TCP("[tcp_Poll] send Port %d flags 0x%x s->snd.contain %d buffertimer %u\n", wfix(s->snd.port), s->flags, s->snd.contain, s->snd.Queue.head->timeout);
            s->flags = ACK;
            if (s->push)
                s->flags += PUSH;
            tcp_send_flag(s);
        }
    }

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    /*--- wurde etwas empfangen, mit dem wir was anfangen können ---*/
    if (tcp_Queue.size) {
        buffer = Dequeue_Buffer(&tcp_Queue);
        buffer->org_pData = buffer->pData;

        handle_one_packet();
    }   /*--- buffer dequeue ---*/

    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    for ( s = tcp_allsocs; s; s = s->next ) {
        int i;
        for(i = 0 ; i < (volatile unsigned int)s->History.size ; i++) {
            int old_seqnum;
            buffer = Dequeue_Buffer(&(s->History));
            tcp_Header *tcp_pkt = (tcp_Header *)buffer->pData;
            old_seqnum = lfix(tcp_pkt->seqnum);
            /*--- DebugPrintf("[check %x->%x next 0x%x]", buffer, old_seqnum, s->rcv.nxt); ---*/

            if (old_seqnum == s->rcv.nxt) {
                buffer->pData = buffer->org_pData;
                buffer->dest_Queue = &free_Queue;
                /*--- DebugPrintf("[use %x->%x]", buffer, old_seqnum); ---*/
                handle_one_packet();
                continue;
            }
            if (old_seqnum < s->rcv.nxt) {
                Enqueue_Buffer(&free_Queue, buffer);
                continue;
            }
            Enqueue_Buffer(&(s->History), buffer);
        }
    }
    return TCP_IGNORE;
}

/*------------------------------------------------------------------------------------------*\
 * Passive open: listen for a connection on a particular port
 * Achtung die IP-Adresse und der Port werden in Netzwerkorder (Big-Endian) gespeichert
\*------------------------------------------------------------------------------------------*/
unsigned int tcp_Listen(tcp_Socket *s, unsigned short port, Queue *DataHandler) {

    tcp_init_Socket(s);

    s->DataHandler = DataHandler;
    s->state = LISTEN;

    /*--- set port parameter ---*/
    s->rcv.port = wfix(port);               /*--- setzen unseres des Ports in Netzwerkorder ---*/
    s->next = tcp_allsocs;                  /*--- enqueue socket ---*/
    tcp_allsocs = s;
    return TCP_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * Send a FIN on a particular port -- only works if it is open
\*------------------------------------------------------------------------------------------*/
unsigned int tcp_Close(tcp_Socket *s) {

    DBG_TCP("[tcp_Close] Port %d\n", wfix(s->snd.port));

    switch (s->state) {
        case LISTEN:
        case SYNSENT:
            tcp_Unthread(s);
            break;
        case SYNRCV:
        case ESTAB:
            tcp_flush(s);               /*--- nun connection beenden ---*/
            s->flags = ACK | FIN;
            s->state = FINWT1;
            tcp_send_flag(s); 
            break;
        default:
            return TCP_IGNORE;
    }
    return TCP_SUCCESS;

}

/*------------------------------------------------------------------------------------------*\
 * Abort a tcp connection, wir wollen keine Daten mehr senden
\*------------------------------------------------------------------------------------------*/
unsigned int tcp_Abort(tcp_Socket *s) {

    DBG_TCP("[tcp_Abort] %d\n", wfix(s->snd.port));

    Free_Queue(&s->snd.Queue);              /*--- alle Queues löschen ---*/
    s->snd.contain = 0;

    if ((s->state != LISTEN) && (s->state != CLOSED)) {
        s->flags = RST | ACK;
        tcp_send_flag(s); 
    }

    tcp_Unthread(s);
    return TCP_SUCCESS;
}

/*------------------------------------------------------------------------------------------*\
 * Write data to a connection.
 * Returns number of bytes written, -1 if connection is not in established state.
\*------------------------------------------------------------------------------------------*/
int tcp_Write(tcp_Socket *s, unsigned char *dp, int len) {

    Item          *buffer;
    unsigned int  sent = 0, datalen;

    DBG_TCP("[tcp_Write] port %d len %d\n",wfix(s->snd.port), len);
    
    if (s->state != ESTAB) { /*--- there is no connection to write ---*/
        DBG_TCP("[tcp_Write] <no connection>\n");
        return -1;
    }
    
    /*--- wir senden alle Packete bis die halbe Windowsize der Gegenstelle erschöpft ist ---*/
    while ((len > 0) && (s->snd.size > s->snd.contain)) {
        /*--- wenn die Daten groesser sind als ein Packet, müssen die Daten aufgeteilt werden ---*/
        if (Get_TCP_Buffer(s, &buffer)) {
           if ((buffer->UserDataLen + len) > s->segmentsize) { /*--- passen die Daten noch in den Puffer ---*/
               datalen = s->segmentsize - buffer->UserDataLen;
               buffer->timeout = 0;                     /*--- das Packet ist voll, wird sofort gesendet ---*/
           } else
               datalen = len;
           if (datalen > s->snd.size)                   /*--- sprengen wir die Windowsize der Gegenstelle ---*/
               datalen = s->snd.size;
           DBG_TCP("[tcp_Write] copy %d\n", datalen);
           /*--- DebugPrintf("[tcp_Write] copy %d snd.size %d segmentsize %d\n", datalen, s->snd.size, s->segmentsize); ---*/
           memcpy(buffer->pUserData, dp+sent, datalen);
           buffer->pUserData += datalen;
           buffer->UserDataLen += datalen;
           len -= datalen;
           sent += datalen;
           s->snd.size -= datalen;
           s->snd.contain += datalen;
           Enqueue_Buffer(&s->snd.Queue, buffer);
           if (s->push) 
               tcp_flush(s);                            /*--- buffer sofort senden ---*/
        } else
            break;
    }

    /*--- DBG_TCP("[tcp_Write] %d bytes queued\n", sent); ---*/

    return sent;
}

/*------------------------------------------------------------------------------------------*\
 * überprüft den Verbindungsstatus alle Sockets
 * return TCP_SUCCESS  wenn keine Verbinung aktiv
\*------------------------------------------------------------------------------------------*/
int tcp_Check_Connections(void) {

    tcp_Socket  *s;
    int         ret = TCP_SUCCESS;

    for (s = tcp_allsocs; s; s = s->next) {
        if (s->state > LISTEN)
            ret = TCP_IGNORE;
    }
    
    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void tcp_Set_Ip(unsigned int ip_Address) {

    tcp_Socket  *s;

    for (s = tcp_allsocs; s; s = s->next) {
        s->rcv.ipAddr = ip_Address;         /*--- setzen unserer IP-Adresse in Netzwerkorder ---*/
    }
}
 
