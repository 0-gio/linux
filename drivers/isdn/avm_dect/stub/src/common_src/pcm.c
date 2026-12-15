/*-------------------------------------------------------------------------------------*\
 * 
 * incomming mails are stored in queue
\*-------------------------------------------------------------------------------------*/
#if defined ( SC14488)
    #define STUB_DEBUG_PCM
#endif

#include <string.h>
#include <stdio.h>
#include <rtxdef.h>
#include <iError.h>
#include <projcfg.h>
#include <portdef.h>
#include <serial.h>

// Kernel
#include <kernel.h>
#include <osdef.h>
#include <iRtxEai.h>
#include <ipcmdrv.h>
#include <dspdrv.h>
#if defined(USE_PCM_TEST)
#include <ipcm.h>
#endif
#include <GenDsp43x.h>
#include <Dsp_dat.h>
#if defined(USE_DTMF_GEN)
#include <dtmf.h>
#endif
#include <serial.h>

#if defined(USE_PCM_STATUS)
pcm_status_t g_pcm_status;
#endif

void pcm_send_startup( void );

#if defined(CATIQ)
#if defined(AVM_STUB)
extern uint16 DspIntCntType[DSP_INT_CNT_SIZE];
#endif
#endif
int g_pcmdrv_up = 0;
uint16 g_idle_pattern;

void monitor_drv_stub_dect_temperature_ind( void );

#if defined(PCM_LOAD_TEST)
static uint16 n_rx;
int pcmdrv_enqueue_tx( uint8 *p_data, uint16 len );

struct _link_test
{
    MailQueueType        head;
    pcm_link_test_mail_t mail;
}  link_test_mail = {{ sizeof( pcm_link_test_mail_t ), PCM_TASK, PCM_TASK_REMOTE }, { 0 }};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_link_test( void )
{
    if ( link_test_mail.mail.primitive == 0 )
        return ;
    if (n_rx == g_pcm_status.n_rx) return;
    n_rx = g_pcm_status.n_rx;
    pcmdrv_enqueue_tx(( uint8 * ) &link_test_mail, sizeof( MailQueueType ) + sizeof( pcm_link_test_mail_t ));  
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int pcmdrv_enqueue_tx( uint8 *p_data, uint16 len )
{
    static uint8 cnt_tx = 0;
#if defined(USE_PCM_CHECKSUM)
    uint16 i, cs = 0;
#endif
    uint16 header;
    uint8 idle_buf[] = { 0xff, 0xff, 0xff, 0xff };
    uint8 *p_buf;

    if ( gp_pcm_tx_buf->Buffer.WritePtr != 0 )   /* buffer in use */ 
        return 1 ;
    if ((( len + sizeof( header) + sizeof( cs )) * N_STUB_MAIL_REPETITIONS + sizeof( idle_buf )) > PCM_BUF_SIZE )
    {
        /* PRINTF( "ERROR <1>\n" ); */
        return 1; 
    }
    header = 0xAA | ((( uint16 ) cnt_tx ) << 8 );
#if defined(USE_PCM_CHECKSUM)
    for ( i=0; i<len; i++ )
        cs += *(p_data+i);
#endif
    p_buf = ( uint8 * ) &gp_pcm_tx_buf->data[0];
    for ( i=0; i<N_STUB_MAIL_REPETITIONS; i++ )     /* normally 1, >1, um fehler ausgleichen zu können */ 
    {
        memcpy( p_buf, &header, 2 );
        p_buf += 2;
        memcpy( p_buf, p_data, len );
        p_buf += len;
#if defined(USE_PCM_CHECKSUM)
        memcpy( p_buf, &cs, 2 );
        p_buf += 2;
#endif
    }
    memcpy( p_buf, idle_buf, sizeof( idle_buf ));
    p_buf += sizeof( idle_buf );
    gp_pcm_tx_buf->Buffer.WritePtr = (( p_buf - ( uint8 * ) &gp_pcm_tx_buf->data[0] ) >> 1 ) - 1; 
    gp_pcm_tx_buf->Buffer.ReadPtr = 0; 
    cnt_tx++;
#if defined(USE_PCM_STATUS)
    g_pcm_status.n_tx++;
#endif
    return 0;
}

#if defined(USE_PCM_STATUS)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_send_status( void )
{
    pcm_mail_t *p_mail;

    p_mail = ( pcm_mail_t * ) AllocateMailPacket( PCM_TASK_REMOTE, sizeof( PrimitiveType ) + 
            sizeof( testcmd_t ) + 
            sizeof( pcm_status_t ));
    if ( NULL == p_mail ) 
        return ;
    p_mail->primitive = PCM_TEST;
    p_mail->data[0] = PCM_CMD_REMOTE_STATUS_IND;
    memcpy(( uint8 * ) &p_mail->data[1], &g_pcm_status, sizeof( pcm_status_t ));
    DeliverMail(( uint8 * ) p_mail );
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_send_startup( void )
{
    uint16 len;
    startup_mail_t startup_ind = { PCM_STARTUP, { 0 }};

#if defined(AVM_STUB_FLASH)
    strcpy( startup_ind.versionstr, "FLASH: " );
#else
    strcpy( startup_ind.versionstr, "RAM: " );
#endif
    strcat( startup_ind.versionstr, g_build_info.date );
    strcat( startup_ind.versionstr, ", " );
    strcat( startup_ind.versionstr, g_build_info.time );
    len = sizeof( PrimitiveType ) + strlen( startup_ind.versionstr );
    SendMail( PCM_TASK_REMOTE, len, ( uint8 * ) &startup_ind );
}
#if defined(USE_STUB_OS_STATUS)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_send_os_status( void )
{
    pcm_mail_t *p_mail;

    p_mail = ( pcm_mail_t * ) AllocateMailPacket( PCM_TASK_REMOTE, sizeof( PrimitiveType ) + 
            sizeof( testcmd_t ) + 
            sizeof( stub_os_status_t ));
    if ( NULL == p_mail ) 
        return ;
    p_mail->primitive = PCM_TEST;
    p_mail->data[0] = PCM_CMD_STUB_OS_STATUS_IND;
    memcpy(( uint8 * ) &p_mail->data[1], &g_stub_status_ctrl.data, sizeof( stub_os_status_t ));
    DeliverMail(( uint8 * ) p_mail );

    g_stub_status_ctrl.changed = 0;
    g_stub_status_ctrl.data.runtime_error.code = ERROR_NO_ERROR;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void pcm_TaskInit(void) @ "LOWLEVELINIT_2"
{
#if defined(PCM_LOAD_TEST)
    uint16 i;
#endif
    /* PRINTF( "pcm_TaskInit\n" ); */
#if defined(USE_PCM_STATUS)
    memset(( uint8 * ) &g_pcm_status, 0x0, sizeof( g_pcm_status ));
#if defined (SC14434)
    g_pcm_status.phase_info = PHASE_INFO_REG; 
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
    g_pcm_status.phase_info = DspRegBank1->DSP_PHASE_INFO_REG;
#else
    #error SiTel Chip not handled
#endif
#endif
    pcmdrv_init( );
#if defined(PCM_LOAD_TEST)
    link_test_mail.mail.primitive = PCM_TEST;
    link_test_mail.mail.test_cmd = PCM_CMD_STUB_PCM_LINK_TEST_IND;
    for ( i=0; i<TEST_DATA_LEN; i++ ) {
        link_test_mail.mail.data[i] = ( uint8 )( i );
    }
#endif
 
#if defined(USE_PCM_STATUS) || defined(CONFIG_AVM_POWERMETER)
    StartTimer( PCM_STATUS_TIMER, PCM_STATUS_TIMEOUT_TICKS );
#endif
}

void dsp_dtmf_switch_off( void );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void send_stub_dump_cfm( uint32 addr, uint16 n )
{
    MailQueueType *p_mail_queue;
    mail_stub_dump_cfm_t *p_mail;

    if ( n >  32 )
        n = 32;

    p_mail = ( mail_stub_dump_cfm_t * ) AllocateMailPacket( PCM_TASK_REMOTE, sizeof( mail_stub_dump_cfm_t ) + n );
    p_mail_queue = ( MailQueueType * ) (((unsigned char*) p_mail ) - sizeof( MailQueueType ));
    p_mail_queue->eOrgTask = PCM_TASK;                      // The sender of the mail
    p_mail->primitive = PCM_TEST;
    p_mail->test_cmd = PCM_CMD_STUB_DUMP_CFM;
    p_mail->addr = addr;
    p_mail->n = n;
    memcpy( p_mail->data, ( uint8 * ) addr, n );
    DeliverMail( (uint8*) p_mail );
}
/*-------------------------------------------------------------------------------------*\
 * incomming messages are routed to peer pcmdrv or discarded
\*-------------------------------------------------------------------------------------*/
void pcm_Task( uint8 *MailPtr, uint16 MailLength)
{
    uint16 len;
    MailQueueType *p_mail_queue;
    pcm_mail_t *p_pcm_mail;

    p_mail_queue = ( MailQueueType * ) ((uint8 *) MailPtr - sizeof( MailQueueType ));
    len = p_mail_queue->w16MailLength + sizeof( MailQueueType );
    p_pcm_mail = ( pcm_mail_t * ) (( uint8 * ) MailPtr ); 

    if ( p_mail_queue->eDestTask != PCM_TASK )
    { /* mails not for PCM_TASK are transferd to DRV */ 
#if !defined(NDEBUG)
#ifdef STUB_DEBUG_PCM
        if ( p_mail_queue->eDestTask >= NUMBER_OF_TASKS )
        {
            PRINTF( "invalid destination: mail discarded [0x%x]\n", p_mail_queue->eDestTask );
            return ;
        }
#endif // ifdef STUB_DEBUG_PCM
#endif
        if ( pcmdrv_enqueue_tx(( uint8 * ) p_mail_queue, len ))  
        {/* tx-queue full --> try again later */ 
#if defined(USE_PCM_STATUS)
            g_pcm_status.n_tx_buffer_full++;
#endif
            /* SendMail( p_mail_queue->eDestTask, p_mail_queue->w16MailLength, MailPtr );  */
            if ( p_mail_queue->eOrgTask == NO_TASK )
            {
#ifdef STUB_DEBUG_PCM
                PRINTF( "invalid mail originator [0x%x]\n", p_mail_queue->eOrgTask );
#endif // ifdef STUB_DEBUG_PCM
                p_mail_queue->eOrgTask = PCM_TASK;
            }
            return ;
        }
        p_mail_queue->eOrgTask = NO_TASK; /* mail sent */
        return ;
    }
    /* nur dann werden Mails an den PCM-Task freigegeben */ 
    p_mail_queue->eOrgTask = NO_TASK; /* mail sent */

    switch( p_pcm_mail->primitive )
    {
#if defined(USE_DTMF_GEN) 
        case  DTMF_MESSAGE:
          dsp_dtmf_gen_enqueue_key( p_pcm_mail->data[0], p_pcm_mail->data[1] );
          break;
      case PCM_DTMF_TIMEOUT:
          dsp_dtmf_switch_off( );
          break;
#endif
#if defined(USE_LEC)
      case  PCM_SWITCH_LEC:
          dsp_line_ec_onoff( p_pcm_mail->data[0], p_pcm_mail->data[1] );
          break;
#endif
      case PCM_STATUS_TIMEOUT:
#if defined(USE_PCM_STATUS)
          pcm_send_status( );
#endif
#ifdef CONFIG_AVM_POWERMETER
          monitor_drv_stub_dect_temperature_ind( );
#endif
#if defined(USE_PCM_STATUS) || defined(CONFIG_AVM_POWERMETER)
          StartTimer( PCM_STATUS_TIMER, PCM_STATUS_TIMEOUT_TICKS );
#endif
          break;
#if defined(USE_PCM_TEST)
      case PCM_TEST:
          {
              switch ( p_pcm_mail->data[0] )
              {
                  case PCM_CMD_REMOTE_STATUS_CFM:
                    break;
                  case PCM_CMD_STUB_DUMP_REQ:
                    send_stub_dump_cfm((( mail_stub_dump_req_t * ) MailPtr )->addr, (( mail_stub_dump_req_t * ) MailPtr )->n );
                    break;
                  case PCM_CMD_STUB_LOOP_REQ:
                    dsp_wdb_loop(( uint16 )(( mail_stub_loop_req_t * ) MailPtr )->chn );
                    break;
                  case PCM_CMD_STUB_CONNECT_REQ:
                    dsp_router_connect(
                            (( mail_stub_connect_req_t * ) MailPtr )->dst,
                            (( mail_stub_connect_req_t * ) MailPtr )->src );
                    break;
#ifdef STUB_DEBUG_PCM
                  default: 
                     PRINTF("PCM_TEST invalid param\n" );
                     break;
#endif // ifdef STUB_DEBUG_PCM
              }
          }
          break;
#endif
#ifdef STUB_DEBUG_PCM
      default:
          PRINTF( "PCM_TASK: invalid message: %*B\n", 7, p_mail_queue );
          break;
#endif // ifdef STUB_DEBUG_PCM
    }
}
