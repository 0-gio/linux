#ifndef _PCMLINK_H_
#define _PCMLINK_H_

#define PCM_BUF_SIZE            128   /* Anzahl der Worte in RX/TX-Stub-Buffer-Algorithmus */ 
#define N_STUB_MAIL_REPETITIONS   1   /* wie oft eine Mail wiederholt gesendet werden soll */ 

typedef enum 
{
    PCM_CMD_CONT_TX = 1,
    PCM_CMD_REMOTE_PCM_TEST_REQ = 2,  /* must be same value as BASEBAND */ 
    PCM_CMD_REMOTE_PCM_TEST_CFM = 3,
    PCM_CMD_REMOTE_STATUS_IND,
    PCM_CMD_REMOTE_STATUS_CFM,
    PCM_CMD_STUB_STARTUP,
    PCM_CMD_STUB_DUMP_REQ,
    PCM_CMD_STUB_DUMP_CFM,
    PCM_CMD_STUB_LOOP_REQ,
    PCM_CMD_STUB_CONNECT_REQ,
    PCM_CMD_STUB_PCM_LINK_TEST_IND,
    PCM_CMD_STUB_OS_STATUS_IND
} ENUM8(pcm_cmd_t);

typedef struct 
{
    uint16 n_tx;                    /* gesendete Mails */ 
    uint16 n_rx;                    /* empfangene Mails */ 
    uint16 n_rx_cs_errors;          /* Rx-Checksummen-Fehler  */ 
    uint16 n_rx_len_errors;         /* Fehler im Längen-Wort */ 
    uint16 n_rx_overflows;          /* zu lange RX-Mails */ 
    uint16 n_rx_buffer_overruns;    /* es war kein RX-Buffer frei */ 
    uint16 n_phase_info_errors;     /* Anzahl der Phasenspünge im PHASE_INFO_REG */ 
    uint16 n_dsp_int_errors;        /* fehlerhaft DSP-Ints. */ 
    uint16 n_dsp_overflows;         /* DSP_OVERFLOW_INT */ 
    uint16 n_tx_buffer_full;        /* write_buf konnte nicht geschrieben werden, da voll, ! d.h. nicht, dass Mails verloren gegangne sind -> suspendiert */ 
    uint16 phase_info;              /* PHASE_INFO_REG */
    uint16 n_lost_messages;         /* number of lost messages */

} ___linux_packed___ pcm_status_t;

typedef struct 
{
    PrimitiveType primitive;
    uint8 data[1];
} ___linux_packed___ pcm_mail_t;

typedef uint8 testcmd_t;

#if defined(PCM_LOAD_TEST)
/* #define PCM_LOAD_TEST  [+ send messages on pcm link for load test   +]  */
#define TEST_DATA_LEN 64


typedef struct 
{
    uint16 primitive;
    testcmd_t test_cmd;
    uint8 data[TEST_DATA_LEN];
} ___linux_packed___ pcm_link_test_mail_t;
#endif
#if defined(USE_STUB_OS_STATUS)
typedef struct 
{
    uint16 code;
    uint16 src_line;
    uint16 task_id;
} ___linux_packed___ runtime_err_t;

typedef struct 
{
    uint16 mail_buffer_usage;         /* max. verwendete Groesse des Mail-Buffers */ 
    uint16 heap_usage; 
    runtime_err_t runtime_error;             /* der jeweils 1. Runtimeerror */ 
} ___linux_packed___ stub_os_status_t;

#ifdef AVM_STUB 
typedef struct 
{
    stub_os_status_t data;
    int changed;
} stub_status_ctrl_t;
extern stub_status_ctrl_t g_stub_status_ctrl;
#endif
#endif

#endif /* _PCMLINK_H_ */ 

