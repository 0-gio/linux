#include "driver/os_src/linux_debug.h"
#include <linux/version.h>

// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"

#if defined(USE_DECT_MONITOR)

#include "driver/os_src/eedef.h"
#include "driver/os_src/kernel.h"

#include "driver/os_src/osdef.h"
// #include "driver/os_src/interrup.h"
#include "driver/os_src/portdef.h"
// #include "driver/os_src/ierror.h"
#include "driver/os_src/eeprom.h"
#include "driver/dect_src/prot_int_fp.h"

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 28)
#include <linux/env.h>
#include <asm/prom.h>
#else/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#include <asm/mips-boards/prom.h>
#endif/*--- #else ---*//*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#include <linux/avm_debug.h>
#include <linux/ctype.h>
#include <linux/jiffies.h>

#ifdef CONFIG_AVM_POWERMETER
#include <linux/avm_power.h> 
#endif

#include <linux/string.h>
#include <linux/slab.h>
#include <stdarg.h>

#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/dect_debug.h"
#include <linux_avm_dect_api.h>
#include <dect_monitor.h>

#include "driver/dect_src/api_fp.h"
#include "driver/dect_src/ccfp.h"

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_mon_print( void )
{
#ifdef OLDMON
    monitor_data_pp_radio_t *p_rdata;
    uint16 i;

    DEB_TRC( "temperature curr:       %d\n", g_dect_mon.temp.curr );                
    DEB_TRC( "temperature min:        %d\n", g_dect_mon.temp.min );                
    DEB_TRC( "temperature max:        %d\n", g_dect_mon.temp.max );

    p_rdata = &g_dect_mon.pps_radio_data[0];
    for ( i=0; i<6; i++ )
    {
        DEB_TRC( "pp %d: slot=%d carrier=%d rx_rssi=%d, crc_errors=%d\n", p_rdata->pp_id, p_rdata->slot, p_rdata->carrier, p_rdata->rssi_avg_rx, p_rdata->crc_errors_avg );
        p_rdata++;
    }
#endif
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_mon_conn_status_req( monitor_conn_status_req_t *p_data)
{
    monitor_drv_stub_conn_status_req_t *p_mail;

    p_mail = ( monitor_drv_stub_conn_status_req_t * ) AllocateMailPacket( FP_CCF_TASK, sizeof( monitor_drv_stub_conn_status_req_t ));
    if ( ASSERT( NULL != p_mail ))
       return ;
    p_mail->primitive = MONITOR_DRV_STUB_CONN_STATUS_REQ;
    p_mail->data.pp_id = FpCcMapLinkNoToLowerStack (p_data->pp_id);
    p_mail->data.mode = p_data->mode;
    /* PRINTF( "{dect_mon_conn_status_req} (%d)\n", pp_id ); */
    DeliverMail(( uint8 * ) p_mail );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void api_monitor_conn_status_cfm( monitor_conn_status_cfm_t *p_data )
{
    monitor_api_msg_t *p_host_mail;
    uint16 mail_length = 0;
    uint8 pp_id;

    if ( ASSERT( NULL != p_data ))
       return ;
    /* PRINTF( "{dect_mon_conn_status_cfm} (%d)\n", p_data->pp_id ); */

#ifdef ULE_FEATURE
    // 40 Byte mehr für DECT_METER
    mail_length = sizeof( monitor_api_msg_t ) + sizeof( monitor_conn_status_cfm_t ) + 40;
#else
    mail_length = sizeof( monitor_api_msg_t ) + sizeof( monitor_conn_status_cfm_t );
#endif
    p_host_mail = ( monitor_api_msg_t * ) Alloc( mail_length );
    if ( ASSERT( NULL != p_host_mail ))
       return ;
    p_host_mail->primitive = API_MONITOR_CONN_STATUS_CFM;
    *(( monitor_conn_status_cfm_t * ) &p_host_mail->data[0] ) = *p_data;
#ifdef ULE_FEATURE
    // 40 Byte mehr für DECT_METER
    memcpy(&p_host_mail->data[sizeof(monitor_conn_status_cfm_t)], (void*)&p_data[1], 40);
#endif
    pp_id = FpCcMapLinkNoToUpperStack ((( monitor_conn_status_cfm_t * ) &p_host_mail->data[0] )->pp_id);
    ((monitor_conn_status_cfm_t *) &p_host_mail->data[0])->pp_id = pp_id;
    DspSendMailToHost(( uint8 * ) p_host_mail, mail_length ); 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_mon_dect_status_req( void )
{
    monitor_drv_stub_dect_status_req_t *p_mail;
    /* PRINTF( "{dect_mon_dect_status_req}\n" ); */
    p_mail = ( monitor_drv_stub_dect_status_req_t * ) AllocateMailPacket( FP_CCF_TASK, sizeof( monitor_drv_stub_dect_status_req_t ));
    if ( ASSERT( NULL != p_mail ))
       return ;
    p_mail->primitive = MONITOR_DRV_STUB_DECT_STATUS_REQ;
    DeliverMail(( uint8 * ) p_mail );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_mon_dect_status_cfm( monitor_dect_status_cfm_t *p_data )
{
    monitor_api_msg_t *p_host_mail;
    uint16 mail_length = 0;

    if ( ASSERT( NULL != p_data ))
       return ;
    mail_length = sizeof( monitor_api_msg_t ) + sizeof( monitor_dect_status_cfm_t );
    p_host_mail = ( monitor_api_msg_t * ) Alloc( mail_length );
    if ( ASSERT( NULL != p_host_mail ))
       return ;
    p_host_mail->primitive = API_MONITOR_DECT_STATUS_CFM;
    memcpy( p_host_mail->data, p_data, sizeof( monitor_dect_status_cfm_t ));
    DspSendMailToHost(( uint8 * ) p_host_mail, mail_length ); 
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dect_mon_testmode_req( monitor_testmode_req_t *p_data)
{
    monitor_drv_stub_testmode_req_t *p_mail;

    p_mail = ( monitor_drv_stub_testmode_req_t * ) AllocateMailPacket( FP_CCF_TASK, sizeof( monitor_drv_stub_testmode_req_t ));
    if ( ASSERT( NULL != p_mail ))
       return ;
    p_mail->primitive = MONITOR_DRV_STUB_TESTMODE_REQ;
    p_mail->data.pp_id = FpCcMapLinkNoToLowerStack (p_data->pp_id);
    p_mail->data.mode = p_data->mode;
    p_mail->data.pcm_slot = p_data->pcm_slot;
    p_mail->data.pattern = p_data->pattern;
    /* PRINTF( "{dect_mon_testmode_req} (%d)\n", pp_id ); */
    DeliverMail(( uint8 * ) p_mail );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void api_monitor_testmode_cfm( monitor_testmode_cfm_t *p_data )
{
    monitor_api_msg_t *p_host_mail;
    uint16 mail_length = 0;
    uint8 pp_id;

    if ( ASSERT( NULL != p_data ))
       return ;
    /* PRINTF( "{dect_mon_conn_status_cfm} (%d)\n", p_data->pp_id ); */

    mail_length = sizeof( monitor_api_msg_t ) + sizeof( monitor_testmode_cfm_t );
    p_host_mail = ( monitor_api_msg_t * ) Alloc( mail_length );
    if ( ASSERT( NULL != p_host_mail ))
       return ;
    p_host_mail->primitive = API_MONITOR_TESTMODE_CFM;
    *(( monitor_testmode_cfm_t * ) &p_host_mail->data[0] ) = *p_data;
    pp_id = FpCcMapLinkNoToUpperStack ((( monitor_testmode_cfm_t * ) &p_host_mail->data[0] )->pp_id);
    ((monitor_testmode_cfm_t *) &p_host_mail->data[0])->pp_id = pp_id;
    DspSendMailToHost(( uint8 * ) p_host_mail, mail_length ); 
}
#endif /* USE_DECT_MONITOR */ 
