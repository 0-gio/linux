/****************************************************************************
 * control of PCM channel via GenDSP
 * N_PCM_CHANNELS: 0..3 number of used pcm channels, all other will be power down
 * 
 * pcm data is copied via SCP program (HwRegCtrl) from/to 
 * DspParamRam.HwRegCtrl.RegIn[i] -> addr of data which is copied every frame __to__ PCMx_REG  
 * DspParamRam.HwRegCtrl.RegOut[i] -> data which is copied every frame __from__ PCMx_REG  
 * 
 * DspHwRegCfgTbl[i] contains registers which are actually copied
 *
\****************************************************************************/

/*=============================================================================*/
/*  Include files                                                              */
/*=============================================================================*/
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/ierror.h"
#include "driver/os_src/kernel.h"

/* #include <modules\port\434\map_434.h> */
#include "driver/os_src/projcfg.h"
// #include "driver/os_src/interrup.h"
/* #include <stdio.h> */
#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
/* #include <dsp\dspcfg.h> */
#include <linux/string.h>
#include <linux/semaphore.h>
#include <linux/avm_debug.h>
#include "driver/os_src/dect_debug.h"
#include "driver/os_src/main.h"
#include <linux/zugriff.h>

/*=============================================================================*/
/*  Local declarations : macro's and descriptors                               */
/*=============================================================================*/
#ifdef __BIG_ENDIAN
// dont use each pcm slot for TX -> skip next TX_WAIT_LOOP slots
#define USE_PCM_TX_DELAY 
#endif
/*=============================================================================*/
/*  Local Function Prototypes                                                  */
/*=============================================================================*/

/*=============================================================================*/
/*  Local declarations : variables                                             */
/*=============================================================================*/

/*=============================================================================*/
/*  Function declarations                                                      */
/*=============================================================================*/

static volatile ctrl_t ctrl;
#ifdef USE_PCM_TX_DELAY
// skip next PCM slot -> 0: no skipping
#define TX_WAIT_LOOP   0
static uint8 ucTxRun = TX_WAIT_LOOP;
#endif

/*-------------------------------------------------------------------------------------*\
 * neue Mail wird erwartet 
\*-------------------------------------------------------------------------------------*/
static void ctrl_rx_restart_mail( void )
{
    ctrl.rx.frm_byte_cnt = 0;
    ctrl.rx.frm_len = 0;
    ctrl.rx.p_mail_buf = g_mail_rx_buf;
    ctrl.rx.state = RX_STATE_WAIT;
#if !defined(NDEBUG)
    ctrl.rx.start_idx = 0xff;
#endif
    if ( 0 == ctrl.rx.rep_cnt ) 
    {
        ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS;
        ctrl.rx.rep_cnt_success = 0;
    }
}

#ifdef __BIG_ENDIAN
static uint8 *SwapBytesInPcmStream(uint8 *dataout, uint8 *datain, uint8 length)
{
    uint8 tmp, i;
    for(i = 1; i < length; i+=2)
    {
        tmp = datain[i-1];
        dataout[i-1] = datain[i];
        dataout[i] = tmp;
    }
    return dataout;
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ctrl_rx_init( void )
{
    ctrl.rx.frm_byte_cnt = 0;
    ctrl.rx.frm_len = 0;
    ctrl.rx.p_mail_buf = g_mail_rx_buf;
    ctrl.rx.state = RX_STATE_WAIT;
    memset( g_mail_rx_buf, 0xff, sizeof( g_mail_rx_buf ));
#if !defined(NDEBUG)
    ctrl.rx.start_idx = 0xff;
#endif
    ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS;
    ctrl.rx.rep_cnt_success = 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void reset_pcm_ctrl_tx( void )
{
    ctrl.tx.p_data = NULL;
    ctrl.tx.n = 0;
    ctrl.tx.n_0 = 0;
}
#if !defined(NDEBUG)

static unsigned int call_cnt = 0;
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void dbg_trace_dmabuf( unsigned char *p_buf, int len, bool bDirection )
{
    int i;
    static char dbuf[1024];
    dbuf[0] = '\0';

    for ( i=0; i<len; i++ )
    {
        if (( i & 0xf ) == 0x0 )
            sprintf( &dbuf[strlen(dbuf)], "\n[%03u] ", i );
        sprintf( &dbuf[strlen(dbuf)], "%02X ", p_buf[i] );
    }
    DEB_TRC( "%s (%u) %s\n", bDirection ? "RX":"TX", call_cnt, dbuf );
}

#define TRACE_DMABUF( p_buf, len, direction ) dbg_trace_dmabuf( p_buf, len, direction )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void dbg_trace_ctrl( char *msg, rx_ctrl_t *p_ctrl )
{
    if ( NULL == p_ctrl )
        return ;
    DEB_ERR( "[DECTDRV] RX (%u) %s, [0x%02x:0x%02x:0x%02x] start_idx: %u, frm_byte_cnt: %u, frm_len: %u, offset: %u, state: %u\n", 
        call_cnt, 
        msg ? msg : "???",    
        p_ctrl->mail_cnt_expected, p_ctrl->rep_cnt, p_ctrl->rep_cnt_success,    
        p_ctrl->start_idx,
        p_ctrl->frm_byte_cnt,
        p_ctrl->frm_len,
        p_ctrl->p_mail_buf - g_mail_rx_buf, 
        p_ctrl->state );
}

#else

#define TRACE_DMABUF( p_rx, len, direction )

#endif

#if !defined(NDEBUG)
typedef struct 
{
    char *p_err_msg; 
    rx_ctrl_t ctrl;
} err_log_t;

static err_log_t err_logs[10];
static  uint16 err_cnt = 0;

void error_log_write( char *p_msg, volatile rx_ctrl_t *p_ctrl )
{
    if ( err_cnt >= 10 )
        return ;
    err_logs[err_cnt].p_err_msg = p_msg;
    err_logs[err_cnt].ctrl = *p_ctrl;
    err_cnt++;
}
void error_log_print( unsigned char *p_buf, int len )
{
    int i; 
    for ( i=0; i<err_cnt; i++ )
        dbg_trace_ctrl( err_logs[i].p_err_msg, &err_logs[i].ctrl );
    if ( err_cnt )
    {
        TRACE_DMABUF( p_buf, len, TRUE );
        memset( err_logs, 0, sizeof( err_logs ));
    }
    else 
        return ;
    err_cnt = 0;
#if defined(USE_PCM_STATUS)
    print_pcm_status( );
#endif
}
#endif
/*-------------------------------------------------------------------------------------*\
 * scanning pcm stream for incomming remote mails 
 * writing mails to pcm stream
 * 
 * mail stream format
 * ==================
 *  uint16 overall_length of complete message (exclusive length)
 *      uint16 len                 // number of bytes excluding len, eOrgTask, eDestTask
 *      uint8  eOrgTask
 *      uint8  eDstTask
 *      uint8  data[len]
 *
 * len: number of bytes per block / per channel
 *
 * Attention! p_rx is readonly!!!
\*-------------------------------------------------------------------------------------*/

#include "driver/dect_src/prot_int_fp.h"

void pcm_rx_tx_handler( int len, unsigned char *p_rx, unsigned char *p_tx )
{
#ifdef __BIG_ENDIAN
    unsigned char swap_p_rx[128];
#endif/*--- #ifdef __BIG_ENDIAN ---*/
    uint8 *p_data_rx, *p_data_tx, b;
    int _len;
    TaskIdentifier oldCurrentTask;
    uint16 end_of_frame = 0;
#if !defined(NDEBUG) && 0
    unsigned int i = 0;
#endif
#if defined(TRACE_TX_BUFFER)
    unsigned int i = 0;
#endif
    static uint16 rx_resync = 1;
    uint16 usRemainingBytes = 0;
    static bool bFragmented = FALSE;      ///< only a fragment was send from last mail
#if defined(PCM_LOAD_TEST)
    static uint16 rx_load_avg = 0;
#endif
#if !defined(NDEBUG)
   unsigned char dbg_buf[128*3+1] = { 0 };
   int f_found_disturbed = 0;

    call_cnt++;
    if ( len != 128 )
        DEB_ERR( "[DECTDRV] ERROR: invalid length\n" );
#endif

    oldCurrentTask = CurrentTask;
    CurrentTask = PCM_TASK;

#if !defined(NDEBUG) && 0
    for ( i=0; i<len; i++ )
    {
        if ( p_rx[i] != 0xff )
        {
            TRACE_DMABUF( p_data_rx, len, TRUE );
            break;
        }
    }
#endif
#ifdef __BIG_ENDIAN
    p_rx = SwapBytesInPcmStream(swap_p_rx, p_rx, len);
#endif
    /* RX ... */ 
    p_data_rx = &p_rx[0];
    _len = len;

    while ( _len )
    {  /* RX: PCM --> pcm_Task */ 
        _len--;
        switch ( ctrl.rx.state )
        {
            case RX_STATE_WAIT:
               b = *p_data_rx++;
               if ( 0 == ctrl.rx.frm_byte_cnt )
               {
                   if ( b != (SYNC_WORD & 0xff ))
                   {
#if !defined(NDEBUG)
                       if ( b != 0xff && b != 0 )  /* 0 -> kann vorkommen bei dynamischem Laden des STUB */ 
                       {
                           snprintf( &dbg_buf[strlen(dbg_buf)], sizeof( dbg_buf ) - strlen( dbg_buf ), "%02x ", len - _len - 1 );
                           f_found_disturbed = 1;
                       }
#endif
                       continue;
                   }
#if !defined(NDEBUG)
                   ctrl.rx.start_idx = len - _len - 1;
#endif
                   ctrl.rx.rep_cnt--;
               }
               else if ( 1 == ctrl.rx.frm_byte_cnt )
               {
                   ctrl.rx.state = RX_STATE_PACKET_START;
                   if ( ctrl.rx.mail_cnt_expected != b )
                   {   /* mail_cnt error: mails werden nicht verworfen, aber als Fehler angezeigt */ 
                       if ( 0 == rx_resync )
                       {
#if defined(USE_PCM_STATUS)
                           if(g_pcm_local_stat.rx_n_mail_cnt_errors) {
                               /*--- den ersten ignorieren  ---*/
                               avm_DebugSignal(0);      /*--- "pushmail 2" -> ctlmgr ---*/
                           }
                           g_pcm_local_stat.rx_n_mail_cnt_errors++;
                            TransmitError(TranferDisturbed);
#endif
#if !defined(NDEBUG)
                           error_log_write( "invalid mail cnt", &ctrl.rx );
#endif
#if defined(USE_PCM_STATUS)
                           if ( 0 == ctrl.rx.rep_cnt_success )
                               g_pcm_local_stat.rx_n_lost_mails++;
#endif
                       }
                       else 
                           rx_resync = 0;

                       ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS - 1;  /* 1. Empfang der neuen Mail */ 
                       ctrl.rx.rep_cnt_success = 0;
                   }
                   ctrl.rx.mail_cnt_expected = ctrl.rx.rep_cnt ? b : b + 1;
               }
               else
               {
                   DEB_ERR( "[DECTDRV] logic error: %s:%u\n", __FILE__, __LINE__ );
                   rx_resync = 1;
                   ctrl_rx_restart_mail( );
                   ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS;
                   ctrl.rx.rep_cnt_success = 0;
                   continue;
               }
               ctrl.rx.frm_byte_cnt++;
               break;
               /* if yet bytes available -> continue */ 
            case RX_STATE_PACKET_START:    /* get 2 byte of length */ 
               b = *p_data_rx++;
               if ( ctrl.rx.frm_byte_cnt == 2 )    
               {
                   ctrl.rx.frm_len = b;
                   ctrl.rx.frm_byte_cnt++;
               }
               else if ( ctrl.rx.frm_byte_cnt == 3 )
               {
                   ctrl.rx.frm_len |= b << 8;
                   if ( ctrl.rx.frm_len > ( sizeof( g_mail_rx_buf) - sizeof( MailQueueType ))) 
                   {
#if !defined(NDEBUG)
                        error_log_write( "invalid frm_len", &ctrl.rx );
#endif
#if defined(USE_PCM_STATUS)
                        g_pcm_local_stat.rx_n_len_errors++;
                        TransmitError(TranferDisturbed);
#endif
                        ctrl_rx_restart_mail( );
                        continue;
                   }
                   /* ab hier gültige Länge */ 
                   memset( g_mail_rx_buf, 0xff, sizeof( g_mail_rx_buf ));
                   ctrl.rx.p_mail_buf = g_mail_rx_buf;
                   memcpy( ctrl.rx.p_mail_buf, ( uint8 * ) &ctrl.rx.frm_len, 2 );
                   ctrl.rx.p_mail_buf += 2;
                   ctrl.rx.state = RX_STATE_PACKET; 
                   ctrl.rx.frm_byte_cnt++;
               }
               else
               {
                   DEB_ERR( "[DECTDRV] logic error: %s:%u\n", __FILE__, __LINE__ );
                   rx_resync = 1;
                   ctrl_rx_restart_mail( );
                   ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS;
               }
               break;
            case RX_STATE_PACKET:
            {  /* ( frm_byte_cnt - 2 ) bytes of mail packet already copied, ( _len + 1 ) == remaining bytes in p_rx */ 
               /*  at this point at least 4 four bytes received */ 
               uint16 n;
               /* n == frame länge über alles,  MAGIC | CNT + MailQueueType + data + checksum */
               n = 2 + 4 + ctrl.rx.frm_len + CS_SIZE - ctrl.rx.frm_byte_cnt;
               if ( n > ( _len + 1 ))
               {  /* komplette Message ist nicht in diesem Frame enthalten */ 
                   n = _len + 1;
                   end_of_frame = 1;
               }
               memcpy( ctrl.rx.p_mail_buf, p_data_rx, n );
               ctrl.rx.p_mail_buf += n;
               ctrl.rx.frm_byte_cnt += n;
               p_data_rx += n;
               _len -= n - 1;
               if ( end_of_frame )
               {   /* mail not complete but end of frame */ 
                   break;
               }
               if ( ctrl.rx.frm_byte_cnt >= ( 2 + 4 + ctrl.rx.frm_len + CS_SIZE ))
               {    /* mail complete */ 
#if defined(USE_PCM_CHECKSUM)

                   // correct checksum from STUB cause it is litle endian 
                   uint16 *pCrc = (uint16*)(g_mail_rx_buf + MIN(MAIL_RX_MAX_SIZE, (4 + ctrl.rx.frm_len)));
                   *pCrc = extract_le_unaligned_word(pCrc);
                   if ( FALSE == pcmdrv_checksum_valid( g_mail_rx_buf ))
                   {
#if defined(USE_PCM_STATUS)
                      g_pcm_local_stat.rx_n_cs_errors++;
                      TransmitError(TranferDisturbed);
#endif
#if !defined(NDEBUG)
                      error_log_write( "invalid checksum", &ctrl.rx );
#endif
                      ctrl_rx_restart_mail( );
                      if ( 0 == ctrl.rx.rep_cnt )
                      {
#if defined(USE_PCM_STATUS)
                          if ( 0 == ctrl.rx.rep_cnt_success )
                              g_pcm_local_stat.rx_n_lost_mails++;
#endif
                          ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS;
                          ctrl.rx.rep_cnt_success = 0;
                      }
                      continue;
                   }
#endif
                   /* success */ 
                   if ( 0 == ctrl.rx.rep_cnt_success )  /* nur die 1. erfolgreich empfangene Mail nach Oben */ 
                   {
                       Queue_EnQueue( &g_pcmdrv_rx_queue, ctrl.rx.frm_byte_cnt - 2, g_mail_rx_buf );
                       avm_dect_trigger_thread (AVM_DECT_SIGNAL_SRC_PCMDRV);
                   }
                   ctrl.rx.rep_cnt_success++;
                   ctrl_rx_restart_mail( );
                   if ( 0 == ctrl.rx.rep_cnt )
                   {
                     ctrl.rx.rep_cnt = N_STUB_MAIL_REPETITIONS;
                     ctrl.rx.rep_cnt_success = 0;
                   }
               }
               break;
            }
        }  /* switch ( ctrl.rx.state ) */ 
    }  /* while */ 
#if !defined(NDEBUG)
    error_log_print( &p_rx[0], len );
#endif

#ifdef USE_PCM_TX_DELAY
    if(ucTxRun > 0)
    {
        ucTxRun--;
        memset(p_tx, 0xFF, len);
    }
    else
    {
        ucTxRun = TX_WAIT_LOOP;
#endif

    /* TX
     * data in Queue contains: | overall length word | mail | checksum |
     */
    p_data_tx = &p_tx[0];
    memset(p_tx, 0xFF, len);
    usRemainingBytes = len;
    // Use pcm-frame until no byte remains, i.e.:
    // If mail not fits to remainig pcm-frame fill only the part from mail to pc-frame who matchs. All the rest will be copied during next interrupt.
    while(usRemainingBytes > 0)
    {
        if(!bFragmented)                                                // During last interrupt whole mail was send
        {
            ctrl.tx.p_data = Queue_GetElement(&g_pcmdrv_tx_queue, (uint16 *) & ctrl.tx.n, 0);  // get mail from queue
        }
        if(ctrl.tx.p_data != NULL && ctrl.tx.n > 0)
        {
            if(ctrl.tx.n <= usRemainingBytes)                            // complete mail fits in pcm-frame
            {
                memcpy(p_data_tx, ctrl.tx.p_data, ctrl.tx.n);           // copy mail to pcm-buffer
                usRemainingBytes -= (ctrl.tx.n + (ctrl.tx.n % 2 ? 3:2));   // decrease remaining bytes about 2 or 3, depends on word alignment
                p_data_tx += (ctrl.tx.n + (ctrl.tx.n % 2 ? 3:2));       // increse the pointer in tx buffer about 2 or 3, depends on word alignment
                Queue_DeQueue(&g_pcmdrv_tx_queue);                      // free current mail in queue
                bFragmented = FALSE;
            }
            else
            {
                memcpy(p_data_tx, ctrl.tx.p_data, usRemainingBytes);     // copy mail to pcm-buffer
                ctrl.tx.p_data += usRemainingBytes;                      // increse the mail data pointer about remainig bytes
                ctrl.tx.n -= usRemainingBytes;                           // update the mail lenght to remaining bytes
                usRemainingBytes -= usRemainingBytes;                    // decrease remaining bytes to zero
                bFragmented = TRUE;                                      // these mail will be partially send
            }
        }
        else
        {
            bFragmented = FALSE;                                         // no mail in queue. so leave the loop
            break;
        }
    }
#if !defined(NDEBUG) && 0
   // show tx buffer if previosly at least one mail copied to mail buffer
   if(usRemainingBytes < len)
   {
       TRACE_DMABUF( p_tx, len, FALSE);
   }
   else
   {
       for ( i=0; i<len; i++ )
       {
           if ( p_tx[i] != 0xff )
           {
               DEB_ERR("ERROR: found unexpected byte in PCM frame 0x%02X\n", p_tx[i]);
               break;
           }
       }
   }
#endif

#if defined(TRACE_TX_BUFFER)
    for ( i=0; i<len; i++ )
    {
        if ( p_tx[i] != 0xff && p_tx[i] != 0 )
        {
            int j = 0;
            int i_0 = i;
            s = 0;
            while ( j < 5 )
            {
                sprintf( &dbuf[s], "%02X ", p_tx[i] );
                s+=3;
                if ( s > (0xff - 6 ))
                    break;
                /* PRINTF_PCMDRV("TX %3u %02x\n", i, p_tx[i]);  */
                if ( p_tx[i] == 0xff )  /* output next x bytes with ff */ 
                    j++;
                else 
                    j = 0;
                if ( ++i >= len )
                    break;
            }
            s -= j * 3;
            dbuf[s] = 0;
            PRINTF_PCMDRV( "TX (%d) %s\n", i_0, dbuf ); 
        }
    }
#endif

#ifdef USE_PCM_TX_DELAY
    }
#endif

#ifdef __BIG_ENDIAN
    SwapBytesInPcmStream(p_tx, p_tx, len);
#endif
    CurrentTask = oldCurrentTask;
}
