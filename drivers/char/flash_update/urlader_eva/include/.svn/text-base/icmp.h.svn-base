/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _ICMP_AR7_H_
#define _ICMP_AR7_H_

typedef struct icmp_unused 
{
    UINT8       type;
    UINT8       code;
    word      	checksum;
    longword    unused;
    ip_Header   ip;
    UINT8       spares[8];
} icmp_unused;

typedef struct icmp_pointer 
{
    UINT8       type;
    UINT8       code;
    word      	checksum;
    UINT8       pointer;
    UINT8       unused[3];
    ip_Header   ip;
} icmp_pointer;

typedef struct icmp_ip 
{
    UINT8       type;
    UINT8       code;
    word      	checksum;
    longword    ipaddr;
    ip_Header   ip;
} icmp_ip ;

typedef struct icmp_echo 
{
    UINT8       type;
    UINT8       code;
    word      	checksum;
    word      	identifier;
    word      	sequence;
} icmp_echo;

typedef struct icmp_timestamp 
{
    UINT8       type;
    UINT8       code;
    word      	checksum;
    word      	identifier;
    word      	sequence;
    longword    original;       /* original timestamp */
    longword    receive;        /* receive timestamp */
    longword    transmit;       /* transmit timestamp */
} icmp_timestamp;

typedef struct icmp_info 
{
    UINT8       type;
    UINT8       code;
    word      	checksum;
    word      	identifier;
    word      	sequence;
} icmp_info;

typedef union  
{
	struct icmp_unused      unused;
	struct icmp_pointer     pointer;
	struct icmp_ip          ip;
	struct icmp_echo        echo;
	struct icmp_timestamp   timestamp;
	struct icmp_info        info;
} icmp_pkt;


typedef struct _pkt 
{
    ip_Header   in;
    icmp_pkt    icmp;
    byte   		data[BUFFER_DATA_SIZE];
} _pkt;

#define ICMPTYPE_ECHOREPLY       0
#define ICMPTYPE_UNREACHABLE     3
#define ICMPTYPE_TIMEEXCEEDED    11

typedef enum ICMP_UnreachableCodes
{
   ICMP_UNREACH_NET = 0,
   ICMP_UNREACH_HOST = 1,
   ICMP_UNREACH_PROTO = 2,
   ICMP_UNREACH_PORT = 3,
   ICMP_UNREACH_FRAGNEEDED = 4,
   ICMP_UNREACH_SRCROUTEFAILED = 5
} ICMP_UnreachableCodes;

typedef enum ICMP_TimeExceededCodes
{
   ICMP_EXCEEDED_TTL = 0,
   ICMP_EXCEEDED_FRAGREASM = 1
} ICMP_TimeExceededCodes;


/* constants */
#define ICMP_TIMEOUT		2
#define PING_DELAY			1


/*--- Definition der Funktionen ---*/
void Icmp_Init(void);
unsigned int icmp_Poll(void);

#endif      /*--- #ifndef _ICMP_AR7_H_ ---*/
