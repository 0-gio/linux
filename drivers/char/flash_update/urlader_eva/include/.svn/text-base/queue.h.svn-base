/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifndef _QUEUE_H_
#define _QUEUE_H_

/*--- types of buffer ---*/
/*--- Protokolle ---*/
#define TYPE_IP             ETH_TYPE_IP             /*--- 0x0800 ---*/
#define TYPE_ARP            ETH_TYPE_ARP            /*--- 0x0806 ---*/
#define TYPE_VLAN           ETH_TYPE_VLAN           /*--- 0x8100 ---*/
#define TYPE_TCP            TCP_PROTO               /*--- 0x06 ---*/
#define TYPE_ICMP           ICMP_PROTO              /*--- 0x01 ---*/
#define TYPE_UDP            UDP_PROTO               /*--- 0x11 ---*/

/*--- Anwendungen ---*/
#define APPL_OPEN           0x1001
#define APPL_DATA           0x1002
#define APPL_CLOSE          0x1003

/*--- spez. Ereignisse ---*/
#define SERASE              0x2001
#define SERASE_SUCCESS      0x2002
#define CRC_CHECK           0x2003
#define STOR_SDRAM          0x2004
#define RETR_MEMORY         0x2005
#define RETR_SUCCESS        0x2006
#define RETR_ENV            0x2007
#define RETR_CODEC0         0x2008
#define RETR_CODEC1         0x2009
#define RETR_COUNT          0x2010
#define RETR_WAIT           0x2011
#define UPDATE_URLADER      0x2012
#define CONFIG_URLADER      0x2013

#define SERASE_FAILED           0x2101
#define RETR_MEMORY_FAILED      0x2105
#define UPDATE_URLADER_FAILED   0x2111
#define CONIFG_URLADER_FAILED   0x2112

/*--- Timer ---*/
#define TIMER_TCP_RETRANS   0x3001
#define TIMER_TCP_TIMEWT    0x3002
#define TIMER_START         0x3003
#define TIMER_REBOOT        0x3004
#define TIMER_LED_TOGGLE    0x3005
#define TIMER_LED_ERROR     0x3006
#define TIMER_RUN_PROGRAM   0x3007
#define TIMER_NO_LINK       0x3008
#define TIMER_LED_OFF       0x3009

/*--- CPMAC Buffers ---*/
typedef union BUFFER {
    volatile unsigned int Dword;
    volatile struct _BUFF_PARAM {
#if defined(BIG_ENDIAN)
        volatile unsigned int offset :16;
        volatile unsigned int length :16;
#elif defined(LITTLE_ENDIAN)
        volatile unsigned int length :16;
        volatile unsigned int offset :16;
#else
#error "no Endian defined"
#endif
    } Bits;
} BUFFER;

typedef union PACKET {
    volatile unsigned int Dword;
#if defined(CONFIG_MIPS_UR8)
    volatile struct _PACKET_CTRL {
        volatile unsigned int  buffer_length :16;
        volatile unsigned int  protocol_spec :4;
        volatile unsigned int  region_offset :3;
        volatile unsigned int  packet_error  :1;
        volatile unsigned int  add_buff_cnt  :3;
        volatile unsigned int  descr_type    :1;
        volatile unsigned int  packet_type   :4;
    } Bits;
#else
    volatile struct _PACKET_CTRL {
        volatile unsigned int  DataLen       :16;
        volatile unsigned int  no_match      :1;
        volatile unsigned int  crc_err       :1;
        volatile unsigned int  align_err     :1;
        volatile unsigned int  code_err      :1;
        volatile unsigned int  overrun       :1;
        volatile unsigned int  control       :1;
        volatile unsigned int  underrun      :1;
        volatile unsigned int  fragment      :1;
        volatile unsigned int  oversize      :1;
        volatile unsigned int  jabber        :1;
        volatile unsigned int  passed_crc    :1;
        volatile unsigned int  teardown      :1;
        volatile unsigned int  eoq           :1;
        volatile unsigned int  ownership     :1;
        volatile unsigned int  eop           :1;
        volatile unsigned int  sop           :1;
    } Bits;
#endif
} PACKET;

typedef union PACKET_TAGS {
    volatile unsigned int Dword;
    volatile struct _BUFF_TAGS {
        volatile unsigned int dest        :16;
        volatile unsigned int sub_channel :4;
        volatile unsigned int channel     :6;
        volatile unsigned int port        :6;
    } Bits;
} PACKET_TAGS;

/*--- wir benutzen den HOST-MODE d.h. wir haben einen kombinierten Packet-Buffer-Descriptor ---*/ 
/*--- das vereinfacht die Verwaltung der Buffer im Urlader ungemein ---*/
#if 0
typedef struct PACKET_DESCR {
    PACKET_DESCR            *next_in_queue;
    PACKET_TAGS             Tags;
    PACKET                  Packet;
    struct _queue_buffer_   *pbuffer;
    PACKET_DESCR            *next;
    volatile unsigned int   spec_info;
} PACKET_DESCR;
#endif

/*--- Queue Element ist gleichzeitig der Buffer-descriptor, er muss 64 Byte aligned sein !!! ---*/
/*--- sizeof(Item) wird über BUFFER_DATA_SIZE in "urlader_config.h" eingestellt ---*/
/*--- ACHTUNG: type dient dazu Data auf ein 4 Byte align einzustellen, ---*/
/*--- beim Ethernetprotokoll ist 14 Byte lang, um auf das IP- Protokoll und hier auf die IP- Adressen usw. ---*/
/*--- direkt (int) zu zugreifen, muss type davor sein (short) (4 Byte align des IP-Protokolls) ---*/
typedef struct _queue_buffer_ {
#if defined(CONFIG_MIPS_UR8)
    /*--- CPGMAC_F Bufferdiscriptor ---*/
    struct _queue_buffer_   *next;
    PACKET_TAGS             Tags;
    PACKET                  Packet;
    unsigned char           *pData;
	BUFFER                  Buffer;
    struct _queue_buffer_   *next_descr;
    unsigned int            spec_info;
    unsigned int            reserved;
    /*--- Ende CPMAC Bufferdiscriptor ---*/
#elif defined(CONFIG_MIPS_AR9)
    struct _queue_buffer_   *next;
    unsigned char           *pData;
	BUFFER                  Buffer;
#elif defined(CONFIG_MIPS_VR9)
    struct _queue_buffer_   *next;
    unsigned char           *pData;
	BUFFER                  Buffer;
#else
    /*--- CPMAC Bufferdiscriptor ---*//*--- hier ist Packet und Bufferdescriptor zusammengefasst ---*/
    struct _queue_buffer_   *next;
    unsigned char           *pData;
	BUFFER                  Buffer;
    PACKET                  Packet;
    /*--- Ende CPMAC Bufferdiscriptor ---*/
#endif
    unsigned short          type;                   /*--- IP, FTP, Timer ... ---*/
    unsigned char           Data[BUFFER_DATA_SIZE]; /*--- Datenspeicher ---*/
    unsigned char           *pUserData;             /*--- Pointer auf user-Daten - nächste Protokollebene ---*/
    unsigned short          UserDataLen;            /*--- Datenlänge der Userdaten ---*/
    unsigned short          tcpExtraLen;            /*--- extra Datenlänge für TCP- SYN- Packet ---*/
    unsigned int            timeout;        
    unsigned int            retrans_cnt;            /*--- Anzahl der Retransmit- Versuche ---*/
    unsigned int            acknum;                 /*--- ackknowlegenumber des TCP ---*/
    unsigned int            dup_ack_cnt;
    unsigned int            socket_id;              /*--- eindeutige Nummer zum Identifizieren des tcp- Sockets ---*/
    struct _queue_          *DataHandler;           /*--- Quelle des Buffers ---*/
    struct _queue_          *dest_Queue;            /*--- nach dem Senden kommt der Buffer in diese Queue ---*/ 
    unsigned short          index;                  /*--- für Debugzwecke um die Buffer verfolgen zu können ---*/
    /*--- Zum wiederaufsetzen eines zuvor empfangenen Frames ---*/
    unsigned char           *org_pData;
    unsigned int            org_receive_size;
} Item;

#define HEAD_LEN (sizeof(struct _queue_buffer_ *)+sizeof(unsigned char *)+sizeof(union  BUFF_PARAM)+sizeof(union  BUFF_CTRL))

typedef struct _queue_ {
    Item    *head;
    Item    *tail;
    short   size;
#ifdef QUEUE_NAME
    char *name;
#endif
} Queue;

/*--- Queue Funktionen ---*/
unsigned int init_queue(void);
void Free_Queue(Queue *queue);

#if defined(DEBUG_QUEUE)
Item *_Dequeue_Buffer(Queue *queue, unsigned int Line, unsigned char *File);
void _Enqueue_Buffer(Queue *queue, Item *buffer, unsigned int Line, unsigned char *File);
#define  Enqueue_Buffer(a, b)  _Enqueue_Buffer(a, b, __LINE__, __FILE__) 
#define  Dequeue_Buffer(a)     _Dequeue_Buffer(a, __LINE__, __FILE__) 
#else/*--- #if defined(DEBUG_QUEUE) ---*/
void Enqueue_Buffer(Queue *queue, Item *buffer); 
Item *Dequeue_Buffer(Queue *queue);
#endif/*--- #else ---*//*--- #if defined(DEBUG_QUEUE) ---*/

Item *Dequeue_Buffer_Tail(Queue *queue);
void Enqueue_Message(Queue *queue, Queue *DataHandler, unsigned short type, unsigned char *data, int len);

#endif
