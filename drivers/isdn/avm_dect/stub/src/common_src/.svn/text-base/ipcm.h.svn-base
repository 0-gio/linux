#ifndef _PCM_H_
#define _PCM_H_

#include "pcmlink.h"

#if defined(USE_PCM_STATUS)
/* #define PCM_STATUS_TIMEOUT_TICKS  ( T1_SEC * 15 ) */
#define PCM_STATUS_TIMEOUT_TICKS  ( T1_SEC * 5 )

extern pcm_status_t g_pcm_status;
extern int g_pcmdrv_up;

#endif

#if defined(CHECK_PHASE_INFO_REG)
extern uint16 check_phase_info_reg_active;
extern uint16 phase_info_reg_0;
#endif

#define MAX_VERSION_LEN 0x30
typedef struct 
{
    uint16 primitive;
    char versionstr[MAX_VERSION_LEN];
} startup_mail_t;

typedef enum 
{
    MAIL_ERROR_CS,
    MAIL_ERROR_CNT,
    MAIL_ERROR_SW, 
    MAIL_ERROR_DUMP 
} ENUM8( mail_error_t );

#pragma pack(push)
#pragma pack(1)
typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint32 addr;
    uint16 n;
} mail_stub_dump_req_t;

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint32 addr;
    uint16 n;
    uint8  data[0]; 
} mail_stub_dump_cfm_t;

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint32 chn;
} mail_stub_loop_req_t;

typedef struct 
{
    uint16 primitive;
    uint8 test_cmd;
    uint8 dst;
    uint8 src;
} mail_stub_connect_req_t;

#pragma pack(pop)

/*=============================================================================*/
/*  Function declarations                                                      */
/*=============================================================================*/

void pcm_send_startup( void );
void reset_pcm_ctrl_rx( void );
#if defined(USE_STUB_OS_STATUS)
void pcm_send_os_status( void );
#endif

#endif
