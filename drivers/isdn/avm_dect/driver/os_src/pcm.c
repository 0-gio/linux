/*-------------------------------------------------------------------------------------*\
 *
 * incomming mails are stored in queue
\*-------------------------------------------------------------------------------------*/

#include <linux/time.h>
#include <linux/string.h>
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/ierror.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/portdef.h"
#include "driver/os_src/interrup.h"
#include <linux/zugriff.h>

// Kernel
#include "driver/os_src/kernel.h"
#ifdef  RTX_EAI_SUPPORT
  #include "driver/os_src/irtxeai.h"
#endif
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/ipcm.h"

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h> 
#include <apiintf.h>
#endif
#include "driver/os_src/dect_debug.h"
#ifdef USE_DECT_MONITOR
#include <linux_avm_dect_api.h> 
#include <dect_monitor.h>
#endif

uint16 g_idle_pattern;
QueueRecord g_pcmdrv_tx_queue;
QueueRecord g_pcmdrv_rx_queue;
uint8 g_mail_rx_buf[MAIL_RX_MAX_SIZE];

#ifdef CONFIG_AVM_POWERMETER
uint8 bDectOn = TRUE;
#endif

#if defined(USE_PCM_STATUS)
pcm_local_stat_t g_pcm_local_stat;
pcm_status_t g_pcm_stub_status;
#endif

startup_info_t g_stub_startup_info;
avm_dect_status_t g_avm_dect_status;

// #define TRACE_PCM_MAILS /* mails over PCM-link are traced */

#if !defined(NDEBUG)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_dump_mail( char *p_text, uint8 *p_mail, uint16 len )
{
    char dbuf[0x7f];

	ASSERT( p_mail != NULL );
    print_hex_buf( dbuf, sizeof( dbuf ), p_mail, len );
    DEB_ERR( "%s %s\n", p_text != NULL ? p_text : "[PCM] ", dbuf );
}
#endif

#ifdef TRACE_PCM_MAILS
static void printMail(uint8 *p_mail_body, char *comment)
{
    uint8 buf[0x17f] = "";

#if !defined(NDEBUG)
    sprintf(buf, "(%s) ", get_primitive_name(*((uint16 *)(p_mail_body + 4))));
#else
    sprintf(buf, "(0x%x) ", *((uint16 *)(p_mail_body + 4)));    
#endif
    sprintf(&buf[strlen(buf)], "%s->%s ", get_task_name(p_mail_body[2]), get_task_name(p_mail_body[3]));
    sprintf(&buf[strlen(buf)], "[");
    print_hex_buf(&buf[strlen(buf)], sizeof(buf) - strlen(buf), p_mail_body + 6, *(uint16*)p_mail_body - CS_SIZE);
    sprintf(&buf[strlen(buf)], "]");
    DEB_TRC("%s %s\n", buf, comment ? comment : "???");
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcmdrv_set_tx_idle_pattern( uint16 pattern )
{
    g_idle_pattern = pattern;
}

static void ConvertToLeWord(uint8* pucData)
{
    uint16 usTmp;   
    usTmp = *(uint16*)pucData;
    set_le_unaligned_word(pucData, usTmp);
}

static void ConvertToLeDWord(uint8* pucData )
{
    uint32 ulTmp;   
    ulTmp = *(uint32*)pucData;
    set_le_unaligned_dword(pucData, ulTmp);
}

static void ConvertFromLeWord(uint8* pucData)
{
    uint16 usTmp = extract_le_unaligned_word(pucData);
    *(uint16*)pucData = usTmp;
}

static void ConvertFromLeDWord(uint8* pucData )
{
    uint32 ulTmp = extract_le_unaligned_dword(pucData);  
    *(uint32*)pucData = ulTmp;
}
/*-------------------------------------------------------------------------------------*\
 * mail: | MailQueueType | mail body
\*-------------------------------------------------------------------------------------*/
void pcmdrv_enqueue_tx( uint8 *p_data, uint16 len )
{
    unsigned long irq_flags __attribute__((unused));
#ifdef USE_PCM_TRANSFER_COUNT
    static uint16 tx_cnt;
#endif
#if defined(USE_PCM_CHECKSUM)
    uint8 *p_data_tx;
    uint16 i, cs = 0;
    uint8 *pucData;

#endif
    if ( len > ( PCM_BUF_SIZE - 2 ) * 2 )
    {
        DEB_ERR( "[DECTDRV] {%s:%d} invalid mail length %d\n", __func__, __LINE__, len );
        return ;
    }
#ifdef TRACE_PCM_MAILS
    printMail(p_data, "[PCM:DRV->STUB]");
#endif
    
    // Convert mails which directed to STUB to litle endian, if necessary
    pucData = (uint8 *)p_data + sizeof(MailQueueType);
    switch(((pcm_mail_t *)pucData)->primitive){
/*
        case FP_MAC_CONNECT_AUDIO_ADPCM_REQ:
            ConvertToLeWord(&pucData[4]);
            //DEB_TRC("Correct TX Mail: FP_MAC_CONNECT_AUDIO_ADPCM_REQ\n");
            break;
*/
        case FP_MAC_HIGHSPEED_DATA_REQ:
            ConvertToLeWord(&pucData[3]);
            ConvertToLeDWord(&pucData[5]);
            //DEB_TRC("Correct TX Mail: FP_MAC_HIGHSPEED_DATA_REQ\n");
            break;
        case MONITOR_DRV_STUB_TESTMODE_REQ:
            ConvertToLeWord(&pucData[5]);
            break;
        case PCM_TEST:
            switch(pucData[2]){
                case PCM_CMD_STUB_DUMP_REQ:
                    //DEB_TRC("Correct TX Mail: PCM_CMD_STUB_DUMP_REQT\n");
                    ConvertToLeDWord(&pucData[3]);
                    ConvertToLeWord(&pucData[7]);
                    break;
                case PCM_CMD_STUB_LOOP_REQ:
                    //DEB_TRC("Correct TX Mail: PCM_CMD_STUB_LOOP_REQ\n");
                    ConvertToLeDWord(&pucData[3]);
                    break;
            }
            break;
    }
    // also correct the primitive value
    ConvertToLeWord((uint8 *)&((pcm_mail_t *)pucData)->primitive);

    DisableMailInterrupt(irq_flags);
    p_data_tx = Queue_EnQueue( &g_pcmdrv_tx_queue, 2 + len + CS_SIZE + COUNT_SIZE, NULL );
    if ( NULL == p_data_tx )
    {
        EnableMailInterrupt(irq_flags);
        DEB_ERR( "[DECTDRV] {%s:%d} mem error\n", __func__, __LINE__ );
        return ;
    }
    // add (word) mail length
    *(( uint16 * ) p_data_tx ) = ( len + CS_SIZE + COUNT_SIZE + 1 ) / 2;
    ConvertToLeWord(p_data_tx);
    // fill queue body with mail
    memcpy( p_data_tx + 2 + COUNT_SIZE, p_data, len );
    // correct the (byte) mail lenght
    ConvertToLeWord(p_data_tx + 2 + COUNT_SIZE);
#ifdef USE_PCM_TRANSFER_COUNT
    // add ongoing message number
    set_le_unaligned_word(p_data_tx + 2, tx_cnt++);                // add ongoing message number
#endif
#if defined(USE_PCM_CHECKSUM)
    // add checksum
    cs = 0;
    for ( i=0; i<len; i++ )
        cs += *( p_data + i );
    set_le_unaligned_word(p_data_tx + 2 + COUNT_SIZE + len, cs);
#endif
    EnableMailInterrupt(irq_flags);
#if defined(USE_PCM_STATUS)
    g_pcm_local_stat.tx_n_mails++;
    if ( g_pcm_local_stat.tx_max_len < len )
        g_pcm_local_stat.tx_max_len = len;
#endif
    /* DUMP_MAIL( "TX: ", ( uint8 * ) p_data_tx, 2 + len + CS_SIZE ); */
}
#if defined(USE_PCM_CHECKSUM)
/*-------------------------------------------------------------------------------------*\
 * p_data: pointer to mail:
 * uint16 len
 * uint8  Org
 * uint8  Dst
 * uint8  data[len]
 * uint16  cs
\*-------------------------------------------------------------------------------------*/
int pcmdrv_checksum_valid( uint8 *p_data )
{
    uint16 i, len, cs = 0;
    ASSERT( p_data );
    len = *(( uint16 * ) p_data ) + sizeof( MailQueueType );
    for ( i=0; i<len; i++ )
        cs += *p_data++;
    if ( *(( uint16 * ) p_data ) == cs )
    {
        return TRUE;
    }
    else
    { 
        DEB_ERR( "checksum error: calculated: 0x%04x != 0x%04x (received)\n", cs, *(( uint16 * ) p_data ));
        return FALSE;
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
 * check rx queue -> make mail to os
\*-------------------------------------------------------------------------------------*/
void pcmdrv_check_rx_mails( void )
{
    uint8 *pucData;
    uint16 len;
    MailQueueType *p_mail_queue;

    p_mail_queue = Queue_GetElement( &g_pcmdrv_rx_queue, &len, 0 );
    if ( NULL == p_mail_queue || len == 0 )
    {  /* none */
        return ;
    }
#if defined(USE_PCM_STATUS)
    g_pcm_local_stat.rx_n_mails++;
    if ( g_pcm_local_stat.rx_max_len < len )
        g_pcm_local_stat.rx_max_len = len;
#endif

    // Convert (litle endian) mails from STUB to machine endian    
    pucData = (uint8 *)p_mail_queue + sizeof(MailQueueType);
    // correct the primitive value
    ConvertFromLeWord((uint8 *)&((pcm_mail_t *)pucData)->primitive);
    // correct the payload
    switch(((pcm_mail_t *)pucData)->primitive){
        case FP_MAC_CONNECT_AUDIO_ADPCM_IND:
            if(len >= 6 + CS_SIZE + 4) // 6 = lenght(uint16) + Org(uint8) + Dest(uint8) + Primitive(uint16)
            {
                ConvertFromLeWord(&pucData[4]);
                //DEB_TRC("Correct RX Mail: FP_MAC_CONNECT_AUDIO_ADPCM_IND pcm slot mask: [%02X %02X %02X %02X ]\n", pucData[2], pucData[3], pucData[4], pucData[5]);
            }
            break;
        case MONITOR_DRV_STUB_CONN_STATUS_CFM:
            if(len >= sizeof (MailQueueType) + CS_SIZE + 46)
            {
                ConvertFromLeWord(&pucData[18]);
                ConvertFromLeWord(&pucData[20]);
                ConvertFromLeWord(&pucData[22]);
                ConvertFromLeWord(&pucData[24]);
                ConvertFromLeWord(&pucData[26]);
                ConvertFromLeWord(&pucData[28]);
                ConvertFromLeWord(&pucData[30]);
                ConvertFromLeWord(&pucData[32]);
                ConvertFromLeWord(&pucData[34]);
                ConvertFromLeWord(&pucData[36]);
                ConvertFromLeDWord(&pucData[38]);
                ConvertFromLeDWord(&pucData[42]);
                //DEB_TRC("Correct RX Mail: MONITOR_DRV_STUB_CONN_STATUS_CFM\n");
            }
            break;
        case PCM_TEST:
            switch(pucData[2]){
                case PCM_CMD_REMOTE_STATUS_IND:
                    if(len >= 16)
                    {
                        ConvertFromLeWord(&pucData[3]);         /* gesendete Mails */
                        ConvertFromLeWord(&pucData[5]);         /* empfangene Mails */
                        ConvertFromLeWord(&pucData[7]);         /* Rx-Checksummen-Fehler  */
                        ConvertFromLeWord(&pucData[9]);         /* Fehler im L�ngen-Wort */
                        ConvertFromLeWord(&pucData[11]);        /* zu lange RX-Mails */
                        ConvertFromLeWord(&pucData[13]);        /* es war kein RX-Buffer frei */
                        ConvertFromLeWord(&pucData[15]);        /* Anzahl der Phasensp�nge im PHASE_INFO_REG */
                        ConvertFromLeWord(&pucData[17]);        /* fehlerhaft DSP-Ints. */
                        ConvertFromLeWord(&pucData[19]);        /* DSP_OVERFLOW_INT */
                        ConvertFromLeWord(&pucData[21]);        /* write_buf konnte nicht geschrieben werden, da voll, ! d.h. nicht, dass Mails verloren gegangne sind -> suspendiert */
                        ConvertFromLeWord(&pucData[23]);        /* PHASE_INFO_REG */
                        ConvertFromLeWord(&pucData[25]);        /* PHASE_INFO_REG */
                        //DEB_TRC("Correct RX Mail: PCM_CMD_REMOTE_STATUS_IND\n");
                    }
                    break;
                case PCM_CMD_CONT_TX:
                    //DEB_TRC("Correct RX Mail: PCM_CMD_CONT_TX\n");
                    break;
                case PCM_CMD_STUB_DUMP_CFM:
                    if(len >= 12)
                    {
                        ConvertFromLeDWord(&pucData[3]);
                        ConvertFromLeWord(&pucData[7]);
                        //DEB_TRC("Correct RX Mail: PCM_CMD_STUB_DUMP_CFM\n");
                    }
                    break;
                case PCM_CMD_STUB_OS_STATUS_IND:
                    if(len >= 16)
                    {
                        ConvertFromLeWord(&pucData[3]);
                        ConvertFromLeWord(&pucData[5]);
                        ConvertFromLeWord(&pucData[7]);
                        ConvertFromLeWord(&pucData[9]);
                        ConvertFromLeWord(&pucData[11]);
                        ConvertFromLeDWord(&pucData[13]);
                        //DEB_TRC("Correct RX Mail: PCM_CMD_STUB_OS_STATUS_IND\n");
                    }
                    break;
            }
           break; 
    }

    SendMailRaw(( uint8 * ) p_mail_queue );
#ifdef TRACE_PCM_MAILS
    printMail(p_mail_queue, "[PCM:STUB->DRV]");
#endif

    Queue_DeQueue(( QueueRecord * ) &g_pcmdrv_rx_queue );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_TaskInit(void)
{
#ifdef TRACE_PCM_MAILS
    DEB_TRC( "pcm_TaskInit: TRACE_PCM_MAILS\n" );
#else
    DEB_TRC( "pcm_TaskInit\n" );
#endif
    
    g_idle_pattern = TX_IDLE_PATTERN;

    Queue_QueueInit( &g_pcmdrv_tx_queue );
    Queue_QueueInit( &g_pcmdrv_rx_queue );

    reset_pcm_ctrl_tx( );
    /* rx init */ 
    ctrl_rx_init( );

#if defined(USE_PCM_STATUS)
    memset(( uint8 * ) &g_pcm_local_stat, 0x00, sizeof( g_pcm_local_stat ));
    memset(( uint8 * ) &g_pcm_stub_status, 0x00, sizeof( g_pcm_stub_status ));
    StartTimer( PCM_STATUS_TIMER, PCM_STATUS_TIMEOUT_TICKS );
#endif
    memset(( void * ) &g_stub_startup_info, 0, sizeof( startup_info_t ));
    strcpy( g_stub_startup_info.version, "error: not set ..." );
    g_avm_dect_status.stub_alive = 0;

}
#if defined(USE_PCM_TEST)
uint16 pcm_mail_PCM_CMD_REMOTE_PCM_TEST_CFM[] = { 6, PCM_TASK | ( PCM_TASK_REMOTE << 8 ), PCM_TEST, PCM_CMD_REMOTE_PCM_TEST_CFM, 0 };
/* uint16 pcm_mail_PCM_CMD_REMOTE_STATUS_CFM[] = { 6, PCM_TASK | ( PCM_TASK_REMOTE << 8 ), PCM_TEST, PCM_CMD_REMOTE_STATUS_CFM, 0 }; */
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void send_stub_dump_req( uint32 addr, uint16 n_bytes )
{
    MailQueueType *p_mail_queue;
    mail_stub_dump_req_t *p_mail;

    p_mail = ( mail_stub_dump_req_t * ) AllocateMailPacket( PCM_TASK_REMOTE, sizeof( mail_stub_dump_req_t ));
    p_mail_queue = ( MailQueueType * ) (((unsigned char*) p_mail ) - sizeof( MailQueueType ));
    p_mail_queue->eOrgTask = PCM_TASK;                      // The sender of the mail
    p_mail->primitive = PCM_TEST;
    p_mail->test_cmd = PCM_CMD_STUB_DUMP_REQ;
    p_mail->addr = addr;
    p_mail->n = n_bytes;
    DeliverMail( (uint8*) p_mail );
}
/*-------------------------------------------------------------------------------------*\
 * chn: alle aus
\*-------------------------------------------------------------------------------------*/
void send_stub_loop_cmd( uint32 chn )
{
    MailQueueType *p_mail_queue;
    mail_stub_loop_req_t *p_mail;

    DEB_ERR( "[DECTDRV] loop of channel %lu\n", chn );

    p_mail = ( mail_stub_loop_req_t * ) AllocateMailPacket( PCM_TASK_REMOTE, sizeof( mail_stub_loop_req_t ));
    p_mail_queue = ( MailQueueType * ) (((unsigned char*) p_mail ) - sizeof( MailQueueType ));
    p_mail_queue->eOrgTask = PCM_TASK;                      // The sender of the mail
    p_mail->primitive = PCM_TEST;
    p_mail->test_cmd = PCM_CMD_STUB_LOOP_REQ;
    p_mail->chn = chn;
    DeliverMail( (uint8*) p_mail );
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void send_stub_connect_cmd( uint8 dst, uint8 src )
{
    MailQueueType *p_mail_queue;
    mail_stub_connect_req_t *p_mail;

    DEB_ERR( "[DECTDRV] %d <- %d\n", dst, src );

    p_mail = ( mail_stub_connect_req_t * ) AllocateMailPacket( PCM_TASK_REMOTE, sizeof( mail_stub_connect_req_t ));
    p_mail_queue = ( MailQueueType * ) (((unsigned char*) p_mail ) - sizeof( MailQueueType ));
    p_mail_queue->eOrgTask = PCM_TASK;                      // The sender of the mail
    p_mail->primitive = PCM_TEST;
    p_mail->test_cmd = PCM_CMD_STUB_CONNECT_REQ;
    p_mail->dst = dst;
    p_mail->src = src;
    DeliverMail( (uint8*) p_mail );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void print_stub_dump_cfm( uint8 *mail )
{
    mail_stub_dump_cfm_t *p_mail = ( mail_stub_dump_cfm_t * ) mail;
    char dbuf[0x7f];

    print_hex_buf( dbuf, sizeof( dbuf ), p_mail->data, p_mail->n );
    DEB_ERR( "[DECTDRV] dect_dump: 0x%06lx: %s\n", p_mail->addr, dbuf );
}
/*-------------------------------------------------------------------------------------*\
 *  uint16 len                 // number of bytes including len, eOrgTask, eDestTask
 *  uint8  eOrgTask
 *  uint8  eDstTask
 *  PrimitiveType primitive  <- MailPtr  !!! correct it
 *  uint8  data[len]
\*-------------------------------------------------------------------------------------*/
void pcm_Task( MailType *MailPtr)
{
    uint16 len;
    MailQueueType *p_mail_queue;
    pcm_mail_t *p_pcm_mail;
    ErrorLogRuntimeErrorType *p_error_mail;

    p_mail_queue = ( MailQueueType * ) (((unsigned char*) MailPtr) - sizeof( MailQueueType ));

    len = p_mail_queue->w16MailLength + sizeof( MailQueueType );
    p_pcm_mail = ( pcm_mail_t * ) (( uint8 * ) MailPtr );

    if ( p_mail_queue->eOrgTask == TIMER_INTERRUPT_TASK && 
         p_mail_queue->eDestTask != PCM_TASK &&
         p_mail_queue->eDestTask != FP_CCF_TASK)
    {
        DEB_TRC( "mail from TIMER_INTERRUPT_TASK discarded\n" );
        return ;
    }
    /* filter unused mails */ 
    switch ( p_mail_queue->eDestTask )
    {
        case SPKPH_TASK :
        case LINEMAPTASK :
             DEB_TRC( "mail to task 0x%02x discarded\n", p_mail_queue->eDestTask );
             return;
    }
    if ( p_mail_queue->eDestTask != PCM_TASK ) 
    { /* mails not for PCM_TASK are transferd to STUB */ 
        /* DEB_TRC( "route to stub: %s\n", get_primitive_name( p_pcm_mail->primitive )); */

#ifdef CONFIG_AVM_POWERMETER
        if(((FpMacGeneralDataType*)MailPtr)->PrimitiveIdentifier == FP_MAC_START_STOP_REQ)
        {
            bDectOn = ((FpMacGeneralDataType*)MailPtr)->bData[0];
            //DEB_INFO("FP_MAC_START_STOP_REQ: DECT %s\n", bDectOn ? "ON":"OFF");
        }
        // drop mails to stub if DECT off or mail is PCM_TEST
        if(bDectOn || (((FpMacGeneralDataType*)MailPtr)->PrimitiveIdentifier != PCM_TEST))
        {
            pcmlink_ul_activity(PCMLINK_ACTIVITY_DECT, TRUE); // switch pcmlink driver on for sending the message
            //DEB_INFO("DELIVER MAIL: %d\n", ((FpMacGeneralDataType*)MailPtr)->PrimitiveIdentifier);
            pcmdrv_enqueue_tx(( uint8 * ) p_mail_queue, len );
        }
//        else
//        {
//            DEB_INFO("DROP MAIL: %d\n", ((FpMacGeneralDataType*)MailPtr)->PrimitiveIdentifier);
//        }
        return ;
#else
        pcmdrv_enqueue_tx(( uint8 * ) p_mail_queue, len );
        return;
#endif
    }
    /* from here: mails for pcm handling */ 

    switch( p_pcm_mail->primitive )
    {
#if defined(USE_PCM_STATUS)
      case PCM_STATUS_TIMEOUT:
      {
          DEB_ERR( "no STATUS from STUB received, probably dead ... \n" );
          StartTimer( PCM_STATUS_TIMER, PCM_STATUS_TIMEOUT_TICKS );
          g_avm_dect_status.stub_alive = 0;
          TransmitError(MissingStatusMail);
      }
      break;
#endif
      case PCM_STARTUP:
      {
          startup_mail_t *p_startup_mail; 
          unsigned int len; 

          p_startup_mail = ( startup_mail_t * ) p_mail_queue;
          len = p_startup_mail->header.w16MailLength;
          len = len >= sizeof( g_stub_startup_info.version ) ? sizeof( g_stub_startup_info.version ) - 1 : len ;
          memcpy( g_stub_startup_info.version, p_startup_mail->versionstr, len );
          g_stub_startup_info.version[len] = '\0';
          g_avm_dect_status.stub_alive = 1;
      }
      break;
#if defined(USE_PCM_TEST)
      case PCM_TEST:
          {
              uint8 *pPayload = p_pcm_mail->data;
              switch ( p_pcm_mail->data[0] )
              {
                  case PCM_CMD_REMOTE_STATUS_IND:
                  {
                      pcm_mail_t mail; 

                      g_avm_dect_status.stub_alive = 1;
                      memcpy( &g_pcm_stub_status, (pcm_status_t*)(pPayload + 1), sizeof( pcm_status_t ));
                      StartTimer( PCM_STATUS_TIMER, PCM_STATUS_TIMEOUT_TICKS );
                      /* send status confirmation back to STUB */ 
                      mail.primitive = PCM_TEST;
                      mail.data[0] = PCM_CMD_REMOTE_STATUS_CFM;
                      SendMail( PCM_TASK_REMOTE, sizeof( mail ), ( uint8 * )&mail );
                      /* pcmdrv_enqueue_tx(( uint8 * ) pcm_mail_PCM_CMD_REMOTE_STATUS_CFM, sizeof( pcm_mail_PCM_CMD_REMOTE_STATUS_CFM )); */
                  }
                  break;
                  case PCM_CMD_CONT_TX:
                    pcmdrv_set_tx_idle_pattern(*(( uint16 * ) &p_pcm_mail->data[1] ));
                    break;
                  case PCM_CMD_STUB_DUMP_CFM:
                    print_stub_dump_cfm( MailPtr );
                    break;

#if defined(PCM_LOAD_TEST)
                  case PCM_CMD_STUB_PCM_LINK_TEST_IND: {
                        static unsigned long ind_cnt = 0;                
                        pcm_link_test_mail_t *p_pcm_link_test_mail = ( pcm_link_test_mail_t * ) MailPtr;
                        if (( ++ind_cnt & 0xff ) == 0x00 )
                            DEB_TRC( "{PCM_LOAD_TEST} received %lu messages\n", ind_cnt );
                    }
                    break;
#endif
#if defined(USE_STUB_OS_STATUS)
                  case PCM_CMD_STUB_OS_STATUS_IND:
                    /* DEB_TRC( "{PCM_CMD_STUB_OS_STATUS_IND} \n" ); */
                    memcpy( &g_avm_dect_status.stub_os, ( stub_os_status_t * )( pPayload + 1 ), sizeof( stub_os_status_t ));
                    break;
#endif
                  default:
                     break;
              }
          }
          break;
#endif
      case LOG_RUNTIME_ERROR:
          p_error_mail = (ErrorLogRuntimeErrorType * ) (( uint8 * ) p_pcm_mail);
          DEB_ERR( "RUNTIME_ERROR Task: %x File: %.*s Line/Prim: %d/%x Info: %.*s\n", p_mail_queue->eOrgTask,
                  ERROR_MAX_FILE_LENGTH, p_error_mail->File, (unsigned int)(p_error_mail->Line), (unsigned int)(p_error_mail->Line),
                  ERROR_MAX_INFO_LENGTH, p_error_mail->Info);
          break;
      default:
          DUMP_MAIL( "PCM_TASK: mail not handled ", ( uint8 * ) p_mail_queue, len );
          break;
    }
}
