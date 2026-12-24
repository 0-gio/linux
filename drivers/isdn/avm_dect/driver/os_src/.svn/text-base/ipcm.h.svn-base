#ifndef _PCM_H_
#define _PCM_H_

#include "pcmlink.h"

#define MAIL_RX_MAX_SIZE 0xff
#define PCM_STATUS_TIMEOUT_TICKS  ( T1_SEC * 31 )  /* wenn keine Status - Msg vom Stub empfangen */ 

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint32 addr;
    uint16 n;
} ___linux_packed___ mail_stub_dump_req_t;

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint32 addr;
    uint16 n;
    uint8  data[0]; 
} ___linux_packed___ mail_stub_dump_cfm_t;

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint32 chn;
} ___linux_packed___ mail_stub_loop_req_t;

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint8 dst;
    uint8 src;
} ___linux_packed___ mail_stub_connect_req_t;

void send_stub_dump_req( uint32 addr, uint16 n );
void send_stub_loop_cmd( uint32 chn );
void send_stub_connect_cmd( uint8 dst, uint8 src );

#if defined(USE_PCM_STATUS)
typedef struct 
{
    uint16 tx_n_mails;   
    uint16 rx_n_mails;   
    uint16 rx_n_cs_errors;          /* Rx-Checksummen-Fehler  */ 
    uint16 rx_n_len_errors;
    uint16 rx_n_mail_cnt_errors;    /* ungülige Nummer im Mail-Sequenz-Zähler */ 
    uint16 rx_n_lost_mails;         /* verlorene Mails */ 
    uint16 tx_max_len;              /* ohne Längenwort und cs */ 
    uint16 rx_max_len;              /* max. Länge ohne Synwort und cs */ 
} ___linux_packed___ pcm_local_stat_t;
extern pcm_local_stat_t g_pcm_local_stat;
#endif

typedef struct 
{
    stub_os_status_t stub_os;
    uint8            stub_alive;
} avm_dect_status_t;
extern avm_dect_status_t g_avm_dect_status;

#define MAX_VERSION_LEN 0x30
typedef struct 
{
    MailQueueType header;
    uint16 primitive;
    char versionstr[MAX_VERSION_LEN];
} ___linux_packed___ startup_mail_t;

typedef struct 
{
    char version[MAX_VERSION_LEN];
} startup_info_t;

extern startup_info_t g_stub_startup_info;
extern uint16 g_idle_pattern;
extern QueueRecord g_pcmdrv_tx_queue;
extern QueueRecord g_pcmdrv_rx_queue;
extern uint8 g_mail_rx_buf[MAIL_RX_MAX_SIZE];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void reset_pcm_ctrl_rx( void );
void reset_pcm_ctrl_tx( void );
extern void pcmdrv_set_tx_idle_pattern( uint16 pattern );
extern void pcmdrv_enqueue_tx( uint8 *p_data, uint16 len );
#if defined(USE_PCM_CHECKSUM)
extern int pcmdrv_checksum_valid( uint8 *p_data );
#endif
#if !defined(NDEBUG)
void dbg_dump_mail( char *p_text, uint8 *p_mail, uint16 len );
#define DUMP_MAIL( a, b, c ) dbg_dump_mail( a, b, c )
#else
#define DUMP_MAIL( a, b, c )
#endif
void pcmdrv_check_rx_mails( void );

#if defined(USE_PCM_STATUS)
extern pcm_local_stat_t g_pcm_local_stat;
extern pcm_status_t g_pcm_stub_status;
#endif


#endif
