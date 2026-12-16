/****************************************************************************
*  Program/file: acceedrv.c
\****************************************************************************/

#ifndef _PCMDRV_H_
#define _PCMDRV_H_

#if !defined(NDEBUG)
/* #define DEBUG_PCMDRV  */
/* #define PCM_TEST_INCR_VALUE */
#define PCM_TEST_CONSTANT_VALUE
#endif

#define N_PCM_CHANNELS      4
#define N_PCM_CTRL_CHNS     1              /* number of pcm channels used concatenated as control channel */ 

#define TX_IDLE_PATTERN  ((uint16)(0x7ffe))
#define RX_IDLE_PATTERN  ((uint16)(0))
#define SYNC_WORD ((uint16)(0x55AA))

#if defined(USE_PCM_CHECKSUM)
#define CS_SIZE 2
#else
#define CS_SIZE 0
#endif

#ifdef USE_PCM_TRANSFER_COUNT
#define COUNT_SIZE 2          ///< number of bytes used for counting messages to stub
#else
#define COUNT_SIZE 0          ///< number of bytes used for counting messages to stub
#endif

typedef enum 
{
    MAIL_ERROR_CS,
    MAIL_ERROR_CNT,
    MAIL_ERROR_SW 
} ENUM8( mail_error_t );

typedef enum
{
    RX_STATE_WAIT = 0,
    RX_STATE_PACKET_START,
    RX_STATE_PACKET,
} rx_state_t;

typedef struct
{
    uint16 frm_byte_cnt;  /* count the byte number in currently pending frame */
    uint16 frm_len;
    uint8 *p_mail_buf;
    rx_state_t state;
#if !defined(NDEBUG)
    uint8  start_idx;
#endif
    uint16 rep_cnt;
    uint8 mail_cnt_expected;
    uint8 rep_cnt_success;    

} ___linux_packed___ rx_ctrl_t;

typedef struct
{
    uint8 *p_data;
    uint16 n;
    uint16 n_0;
} ___linux_packed___ tx_ctrl_t;

typedef struct
{
    rx_ctrl_t rx;
    tx_ctrl_t tx;
} ___linux_packed___ ctrl_t;

extern void pcm_rx_tx_handler( int len, unsigned char *p_rx, unsigned char *p_tx );
void ctrl_rx_init( void );

#define DSP_PCM_INT_HANDLER pcmdrv_int_handler

#endif /* _PCMDRV_H_ */ 
