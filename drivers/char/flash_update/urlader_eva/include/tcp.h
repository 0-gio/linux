/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _TCP_AR7_H_
#define _TCP_AR7_H_


/*--- TCP Flags ---*/
#define FIN         0x0001
#define SYN         0x0002
#define RST         0x0004
#define PUSH        0x0008
#define ACK         0x0010
#define URG         0x0020
#define DO          0xF000
#define NACK_MASK   0x27      /*--- alle TCP- Flags ausser ACK & PUSH ---*/

#define CLEAR       0x0000

#define tcp_GetDataOffset(tp) (wfix((tp)->flags) >> 12)         /*--- tcp- Flags ---*/ 
#define tcp_GetFlags(tp)      (((tp)->flags & 0xFF) >> 2)       /*--- tcp- Flags (Networkorder) ---*/

/*--- TCP states ---*/
#define CLOSED          0   /*--- no connection state ---*/
#define LISTEN          1   /*--- wait for connection request from a remote host ---*/
#define SYNSENT         2   /*--- connection request was sent, wait for response ---*/
#define SYNRCV          3   /*--- wait for confirming a connection request ack ---*/
#define ESTAB           4   /*--- open connection ---*/
#define FINWT1          5   /*--- sent FIN ---*/
#define FINWT2          6   /*--- sent FIN, received FINACK ---*/
#define CLOSING         7   /*--- sent FIN, received FIN (waiting for FINACK) ---*/
#define LASTACK         8   /*--- fin received, finack+fin sent ---*/
#define TIMEWT          9   /*--- dally after sending final FINACK ---*/

#define TIMEWT_CLOSE    10  /*--- zur Vereinfachung, wenn wir von CLOSING in TIMEWT haben wir kein FIN erhalten ---*/

/* miscellaneous defines */
#define MAC_BCAST_ADDR      (unsigned char *) "\xff\xff\xff\xff\xff\xff"
#define OPT_CODE    0
#define OPT_LEN     1
#define OPT_DATA    2

#define TYPE_MASK   0x0F

#define OPTION_REQ  0x10 /* have the client request this option */
#define OPTION_LIST 0x20 /* There can be a list of 1 or more of these */

/*------------------------------------------------------------------------------------------*\
 * TCP 
\*------------------------------------------------------------------------------------------*/

/* TCP Header */
typedef struct __attribute__ ((packed)) {
    unsigned short 	srcPort;
    unsigned short	dstPort;
    unsigned int    seqnum;
    unsigned int    acknum;
    unsigned short	flags;
    unsigned short	window;
    unsigned short  checksum;
    unsigned short 	urgentPointer;
} tcp_Header;

/* The TCP/UDP Pseudo Header */
typedef struct __attribute__ ((packed)) {
    in_HwAddress    src __attribute__ ((packed));
    in_HwAddress    dst __attribute__ ((packed));
    char            mbz;
    char            protocol;
    unsigned short 	length;
} pseudo_Header;

typedef struct  _TCP_WINDOW_ {
    unsigned int    nxt;                /*--- next sequencenumber ---*/
    unsigned int    ack;                /*--- last acked sequencenumber ---*/
    unsigned int    size;               /*--- actual windowsize ---*/
    unsigned int    window;             /*--- windowsize ---*/
    unsigned int    contain;            /*--- bytes in bufferqueue ---*/
    unsigned short  port;
    in_HwAddress    ipAddr;
    Queue           Queue;              /*--- bufferqueue ---*/
} TCP_WINDOW;

/* TCP Socket definition */
typedef struct _tcp_socket_ {
    unsigned short      state;          /*--- Verbindungsstatus ---*/
    unsigned short      flags;          /*--- flags ---*/
    unsigned short      push;           /*--- zeigt gesetztes PSH- Flag ---*/
    unsigned int        socket_id;      /*--- eindeutige Nummer zum Identifizieren des tcp- Sockets ---*/
    unsigned int        rtt;            /*--- round trip time ---*/
    unsigned int        segmentsize;    
    TCP_WINDOW          rcv;            /*--- incomming datastream ---*/
    TCP_WINDOW          snd;            /*--- outgoing datastream ---*/
    Queue               *DataHandler;   /*--- diese Queue bearbeitet eintreffende Daten ---*/
    struct _tcp_socket_ *next;          /*--- next struct ---*/              
    Queue               History;
} tcp_Socket;


#define TCP_HEADER_LENGTH   sizeof (tcp_Header)

/*------------------------------------------------------------------------------------------*\
    function definitions
\*------------------------------------------------------------------------------------------*/
int     Tcp_Init(void);
unsigned int tcp_Poll(void); 

unsigned int tcp_Listen(tcp_Socket *s, unsigned short port, Queue *datahandler); 
unsigned int tcp_Open(tcp_Socket *s, in_HwAddress ip, unsigned short port, Queue *datahandler); 

unsigned int tcp_Close(tcp_Socket *s);
unsigned int tcp_Abort(tcp_Socket *s);

int tcp_Write(tcp_Socket *s, unsigned char *dp, int len);
int tcp_Read(tcp_Socket *s, unsigned char *dp, int len); 

unsigned int tcp_flush(tcp_Socket *s); 

int tcp_Check_Connections(void); 
void tcp_Set_Ip(unsigned int ip_Address); 

void tcp_update_windowsize(tcp_Socket *s);

#endif  /*--- #ifndef _TCP_AR7_H_ ---*/
