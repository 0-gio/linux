#if defined(__KERNEL__)
#include "driver/os_src/linux_debug.h"
#include <linux/version.h>
#endif

// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/eedef.h"

// Kernel
#include "driver/os_src/kernel.h"

// Product includes
#include "driver/os_src/osdef.h"
// #include "driver/os_src/interrup.h"
#include "driver/os_src/portdef.h"
#include <primitiv.h>
// #include "driver/os_src/ierror.h"
#include "driver/os_src/eeprom.h"
#include "driver/dect_src/prot_int_fp.h"

#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 28)
#include <linux/env.h>
#include <asm/prom.h>
#else/*--- #if defined(CONFIG_ARCH_PUMA5) ---*/
#include <asm/mips-boards/prom.h>
#endif/*--- #else ---*//*--- #if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 28) ---*/
#include <linux/avm_debug.h>
#include <linux/ctype.h>

#ifdef MODULE_TEST
  #include <modules/interfaces/modtest/imodtest.h>
#endif

// Standard library
#include <linux/string.h>

#include "driver/os_src/ipcm.h"
#include "driver/dect_src/ipcmdrv.h"
#include "driver/os_src/dect_debug.h"
#include <linux_avm_dect_api.h>
#ifdef USE_DECT_MONITOR
#include <linux_avm_dect_api.h>
#include <dect_monitor.h>
#endif

/* aus  */ 
#define EE_ID_RFPI              1
#define EE_ID_FREQ              2
#define EE_ID_BMC_MODULATION    3
#define EE_ID_BANDGAP           4
#define EE_ID_INITIAL_TESTMODE  5

#if defined (DEBUG)
#define MAX_DEBUG_LEVLE         0x400
#else
#define MAX_DEBUG_LEVLE         0x3
#endif


uint32 g_debug_level = 0x1; // at default all DEB_ERR are enabled
int g_mail_log_active = 0;

static void *dbghandle;
#if defined(USE_SUPPORT_DATA)
static void *gp_support_handle;
#endif

extern uint8 *emu_eeprom_data;
#if defined(USE_MAIL_LOG)
void mail_log_config( char *p_cmd );
extern const ActiveTaskType TaskDefinitionTable[];
void mail_log_usage( void );
#endif

typedef enum
{   /* Reihenfolge nicht verändern! */ 
    CHN_ADPCM_0,
    CHN_ADPCM_1,
    CHN_ADPCM_2,
    CHN_ADPCM_3,
    /* CHN_PCM_0 ist reserviert fuer Signalisierung */ 
    CHN_PCM_1,
    CHN_PCM_2,
    CHN_PCM_3,

#if defined(CATIQ)
    CHN_WIDEBAND_0,
    CHN_WIDEBAND_1,
    CHN_WIDEBAND_2,
#endif

    CHN_TRASH, /* alle channel bis hier können empfangen, die folgenden nur senden */ 

    CHN_DTMF_GEN,
    CHN_ZERO,
    CHN_PLUS_ONE,
    CHN_MINUS_ONE,
    CHN_TEST_TONE,
    CHN_TEST_TONE_WDB,
    N_RECEIVABLE_CHNS = CHN_TRASH + 1,  /* Anzahl der Channel auf die geroutet werden kann */ 
    NO_CHN 
} router_chn_t;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void print_dect_config( unsigned char *p_config, unsigned int len )
{
    unsigned int i = 0;

    PRINTF( "dect_config: " );
    for ( i=0; i<len; i++ )
    {
        PRINTF( "0x%02X ", p_config[i] );
    }
    PRINTF( "\n" );
    i = 0;
    do 
    {
        switch ( p_config[i] )
        {
        case EE_ID_RFPI:           
            ASSERT( p_config[i+1] == 5 );
            i+=2;
            PRINTF( "RFPI:           0x%02X 0x%02X 0x%02X 0x%02X 0x%02X\n", p_config[i], p_config[i+1], p_config[i+2], p_config[i+3], p_config[i+4] );
            i+=5;
            break;
        case EE_ID_FREQ:           
            ASSERT( p_config[i+1] == 1 );
            i+=2;
            PRINTF( "FREQ:           0x%02X \n", p_config[i] );
            i++;
            break;
        case EE_ID_BMC_MODULATION: 
            ASSERT( p_config[i+1] == 1 );
            i+=2;
            PRINTF( "BMC_MODULATION: 0x%02X \n", p_config[i] );
            i++;
            break;
        case EE_ID_BANDGAP:        
            ASSERT( p_config[i+1] == 1 );
            i+=2;
            PRINTF( "BANDGAP:        0x%02X \n", p_config[i] );
            i++;
            break;
        case EE_ID_INITIAL_TESTMODE:
            ASSERT( p_config[i+1] == 1 );
            i+=2;
            PRINTF( "TESTMODE:       0x%02X \n", p_config[i] );
            i++;
            break;
        default:
            i++;
            break;
        }
    }
    while ( i < len );
}

#if defined(USE_PCM_STATUS)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void print_pcm_status( void )
{
    PRINTF( "STUB side status of pcm link ...\n" );

    PRINTF( "n_tx:                    %u\n", g_pcm_stub_status.n_tx ); 
    PRINTF( "n_rx:                    %u\n", g_pcm_stub_status.n_rx );                
    PRINTF( "n_rx_cs_errors:          %u\n", g_pcm_stub_status.n_rx_cs_errors );      
    PRINTF( "n_rx_len_errors:         %u\n", g_pcm_stub_status.n_rx_len_errors );     
    PRINTF( "n_rx_overflows:          %u\n", g_pcm_stub_status.n_rx_overflows );      
    PRINTF( "n_rx_buffer_overruns:    %u\n", g_pcm_stub_status.n_rx_buffer_overruns );
    PRINTF( "n_phase_info_errors:     %u\n", g_pcm_stub_status.n_phase_info_errors ); 
    PRINTF( "n_dsp_int_errors:        %u\n", g_pcm_stub_status.n_dsp_int_errors );    
    PRINTF( "n_dsp_overflows:         %u\n", g_pcm_stub_status.n_dsp_overflows );    
    PRINTF( "n_tx_buffer_full:        %u\n", g_pcm_stub_status.n_tx_buffer_full );    
    PRINTF( "phase_info:              %u\n", g_pcm_stub_status.phase_info );
    PRINTF( "n_lost_messages:         %u\n", g_pcm_stub_status.n_lost_messages );
    PRINTF( "\n" );    

    PRINTF( "DRIVER side status of pcm link ...\n" );
    PRINTF( "tx_n_mails:              %u\n", g_pcm_local_stat.tx_n_mails );         
    PRINTF( "rx_n_mails:              %u\n", g_pcm_local_stat.rx_n_mails );
    PRINTF( "rx_n_cs_errors:          %u\n", g_pcm_local_stat.rx_n_cs_errors );      /* Rx-Checksummen-Fehler  */ 
    PRINTF( "rx_n_len_errors:         %u\n", g_pcm_local_stat.rx_n_len_errors );     /* Anzahl der Längenfehler */ 
    PRINTF( "rx_n_mail_cnt_errors:    %u\n", g_pcm_local_stat.rx_n_mail_cnt_errors );/* ungülige Nummer im Mail-Sequenz-Zähler */ 
    PRINTF( "rx_n_lost_mails:         %u\n", g_pcm_local_stat.rx_n_lost_mails );     /* nicht empfangene Mails */ 
    PRINTF( "tx_max_len:              %u\n", g_pcm_local_stat.tx_max_len );          /* ohne Längenwort und cs */ 
    PRINTF( "rx_max_len:              %u\n", g_pcm_local_stat.rx_max_len );          /* max. Länge ohne Synwort und cs */ 

}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void print_startup_info( void )
{
    PRINTF( "STUB version: %s\n", g_stub_startup_info.version );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void print_eeprom( void )
{
    uint16 i, len;
    char buf[16*6+1];

    PRINTF( "dump of eeprom ... \n" );
    PRINTF( "EEPROM_IPUI_1: 0x%04x\n", EEPROM_IPUI_1 );

    if ( emu_eeprom_data)
    {
        i = 0;
        do 
        {
            len = ( EMUEPROM_SIZE - i ) >= 16 ? 16 : ( EMUEPROM_SIZE - i );
            print_hex_buf( buf, sizeof( buf ), &emu_eeprom_data[i], len );
            PRINTF( "0x%04x: %s\n", i, buf );
            i += len;
        }
        while ( i < EMUEPROM_SIZE );
    }       
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void get_dump_cmd( char *p_cmd )
{
    uint32 addr, n = 0;
    char *p_str, *p_tmp = "";

    p_str = p_cmd + ( char ) strlen( "dump" ); 
    p_str = trim_left( p_str, " " );

    if(p_str == NULL)
    {
        DEB_ERR("wrong command\n");
        return;
    }

    addr = simple_strtoul ( p_str, &p_tmp, 16 );
    if ( addr > 0xffffff )
    {
        PRINTF( "{%s} invalid number %lx\n", __func__, addr );
        return ;
    }
    p_str = trim_left( p_tmp, " " );
    n = simple_strtoul ( p_str, &p_tmp, 10 );
    if ( n < 1 || n > 32 )
    {
        PRINTF( "{%s} n set to 32\n", __func__ );
        n = 32;
    }
    /* PRINTF( "{dect_dump} %s 0x%04x 0x%04x\n", p_str, ( uint16  ) addr, ( uint16 ) n ); */

    send_stub_dump_req( addr, n );

    /* cfm is printed in pcm.c */ 
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void send_stub_cmd (char *p_cmd)
{
    uint8 param1 = 0, param2 = 0;
    char *p_str, *p_tmp = "";

    p_str = p_cmd + (char) strlen ("stub"); 
    p_str = trim_left (p_str, " ");
    param1 = simple_strtoul ( p_str, &p_tmp, 0 );
    p_str = trim_left (p_tmp, " ");
    param2 = simple_strtoul (p_str, &p_tmp, 0);

    SendMailP2 (FP_CCF_TASK, FP_MAC_DIP_DEBUG_CMD, param1, param2);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void send_loop_cmd( char *p_cmd )
{
    uint32 chn;
    char *p_str, *p_tmp = "";

    p_str = p_cmd + ( char ) strlen( "loop" ); 
    p_str = trim_left( p_str, " " );

    chn = simple_strtoul ( p_str, &p_tmp, 10 );
    if ( chn > 3 )
    {
        PRINTF( "{%s} invalid channel %lx\n", __func__, chn );
        return ;
    }
    send_stub_loop_cmd( chn );
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined (DEBUG)
void enable_debug_output( char *p_cmd )
{
    uint32 debug_level;
    char *p_str, *p_tmp = "";

    p_str = p_cmd + ( char ) strlen( "enable_debug" ); 
    p_str = trim_left( p_str, " " );

    debug_level = simple_strtoul ( p_str, &p_tmp, 10 );
    //valid values: Bit 0 till Bit 8
    if ( debug_level >= MAX_DEBUG_LEVLE )
    {
        PRINTF( "{%s} invalid debug_level %lx\n", __func__, debug_level );
        return ;
    }
    PRINTF("Debug level enabled for: \n");
    if (debug_level & 0x1) PRINTF( "\tDEB_ERR \n");
    if (debug_level & 0x2) PRINTF( "\tDEB_WARN \n");
    if (debug_level & 0x4) PRINTF( "\tDEB_INFO \n");
    if (debug_level & 0x8) PRINTF( "\tDEB_TRC \n");
    if (debug_level & 0x10) PRINTF( "\tDEB_INFOELE \n");
    if (debug_level & 0x20) PRINTF( "\tDEB_PROTRACE \n");
    if (debug_level & 0x40) PRINTF( "\tDEB_KSOCK_TCP \n");
    if (debug_level & 0x80) PRINTF( "\tDEB_DLC\n");
    if (debug_level & 0x100) PRINTF( "\tDEB_CATIQ\n");
    if (debug_level & 0x200) PRINTF( "\tDEB_PCM\n");

    g_debug_level = debug_level;
}   
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void enable_mail_debug( char *p_cmd )
{
    uint32 state;
    char *p_str, *p_tmp = "";

    p_str = p_cmd + ( char ) strlen( "enable_mail_debug" ); 
    p_str = trim_left( p_str, " " );

    if(p_str == NULL)
    {
        DEB_ERR("wrong command\n");
        return;
    }

    state = simple_strtoul ( p_str, &p_tmp, 10 );
    if(state > 0)
    {
        g_mail_log_active = 1;
        PRINTF("Mail debug enabled \n");
    }
    else
    {
        g_mail_log_active = 0;
        PRINTF("Mail debug disabled \n");
    }
}   
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void send_connect_cmd( char *p_cmd )
{   
    char *p_str, *p_tmp = "";
    uint32 dst, src;

    PRINTF( "{%s} %s\n", __func__, p_cmd );

    p_str = p_cmd + ( char ) strlen( "connect" ); 
    p_str = trim_left( p_str, " " );

    dst = simple_strtoul ( p_str, &p_tmp, 10 );
    if ( dst > CHN_TRASH )
    {
        PRINTF( "{%s} invalid destination %ld\n", __func__, dst );
        PRINTF( "chn_dst ADPCM 0..3, PCM: 4..6, TRASH: 7, WIDEBAND: 7..9\n" );
        return ;
    }
    p_str = trim_left( p_tmp, " " );
    src = simple_strtoul ( p_str, &p_tmp, 10 );
    send_stub_connect_cmd( dst, src );
}
#if defined(USE_SUPPORT_DATA)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void print_stub_os_status( void )
{
    PRINTF( "STUB OS status ...\n" );
    PRINTF( "stub alive:          %s\n", g_avm_dect_status.stub_alive == 1 ? "yes" : "no" );
#ifdef USE_STUB_OS_STATUS
    PRINTF( "mail_buffer_usage:   0x%x\n", g_avm_dect_status.stub_os.mail_buffer_usage );
    PRINTF( "heap_usage:          0x%x\n", g_avm_dect_status.stub_os.heap_usage );
    PRINTF( "runtime_error:       code=0x%x, line=%u, task=%u\n", 
            g_avm_dect_status.stub_os.runtime_error.code,
            g_avm_dect_status.stub_os.runtime_error.src_line,
            g_avm_dect_status.stub_os.runtime_error.task_id );
#endif
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void support_parser( char *cmdline, void *dummy ) 
{
    UNUSED_PARAM(dummy);
    if ( strstr( cmdline, "phone_hw")) 
    {
        print_pcm_status( );
#ifdef USE_STUB_OS_STATUS
        print_stub_os_status( );
#endif
#if defined(USE_DECT_MONITOR)
        dect_mon_print( );
#endif
    }
    else
    {
        PRINTF( ": invalid support cmd: %s\n", cmdline );
        PRINTF( "support_phone_hw         prints statistic and status info about dect stub/driver\n", cmdline );
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void avm_support_register( void )
{
    gp_support_handle = avm_DebugCallRegister("support_", support_parser, NULL );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void avm_support_exit( void )
{
    if ( gp_support_handle ) 
    {
         avm_DebugCallUnRegister(gp_support_handle);
         gp_support_handle = NULL;
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *dummy ) 
{
    unsigned int val;
    struct wlan_dect_config *p_dect_config;
    unsigned char buf[128 + sizeof(struct wlan_dect_config)];
    char *p_str = NULL;

    UNUSED_PARAM(dummy);
    
    if( strstr(cmdline, "config") ) 
    {
        val = get_wlan_dect_config( DECT, buf, sizeof(buf) );
        if ( val )
        {
            PRINTF( "error reading dect_config\n" );
            return ;
        }
        p_dect_config =  (struct wlan_dect_config *) buf;
        print_dect_config( &buf[sizeof( struct wlan_dect_config )], p_dect_config->Len );
    }
#if defined(USE_PCM_STATUS)
    else if ( strstr(cmdline, "pcm_status" ))
    {
        print_pcm_status( );
    }
#endif
    else if ( strstr(cmdline, "version" ))
    {
        print_startup_info( );
    }
    else if ( strstr(cmdline, "eeprom" ))
    {
        print_eeprom( );
    }
#if defined(USE_MAIL_LOG)
    else if ( strstr( cmdline, "mail_log" ))
    {
        mail_log_config( &cmdline[strlen("mail_log")]);
    }
#endif
    else if (( p_str = strstr(cmdline, "dump" )))
    {
        get_dump_cmd( p_str );
    }
    else if (( p_str = strstr(cmdline, "loop" )))
    {
        send_loop_cmd( p_str );
    }
    else if (( p_str = strstr(cmdline, "connect" )))
    {
        send_connect_cmd( p_str );
    }
#if defined (DEBUG)
    else if (( p_str = strstr(cmdline, "enable_debug" )))
    {
        enable_debug_output(p_str);
    }
#endif
    else if ((p_str = strstr(cmdline, "enable_mail_debug")))
    {
        enable_mail_debug(p_str);
    }
    else if ((p_str = strstr (cmdline, "stub")))
    {
        send_stub_cmd (p_str);
    }
#ifdef USE_DECT_MONITOR
    else if ( strstr( cmdline, "monitor" ))
    {
        dect_mon_print( );
    }
#endif
    else
    {
        if ( ! strstr( cmdline, "help" ))
            PRINTF( "error: invalid command: %s\n", cmdline );
        PRINTF( "dect_config:                      print dect configuration file\n" );
        PRINTF( "dect_pcm_status:                  print status of PCM link\n" );
        PRINTF( "dect_version:                     print STUB version info\n" );
        PRINTF( "dect_eeprom:                      dump eeprom content\n" );
        PRINTF( "dect_dump <addr> [<bytes>]        dump stub mem content, addr - hex (without 0x), bytes - decimal\n" );
        PRINTF( "dect_loop <chn>                   loop of chn [1..3] == ON, 0 == OFF  PCM -> PCM and DECT -> DECT\n" );
        PRINTF( "dect_connect <chn_dst> <chn_src>  connect chn_dst with chn_src within GenDSP\n" );
        PRINTF( "     chn_dst    ADPCM 0..3, PCM: 4..6, WIDEBAND: 7..9\n" );
        PRINTF( "     chn_src    ADPCM 0..3, PCM: 4..6, WIDEBAND: 7..9, Ruhe: 12, Testton: 15\n" );
        PRINTF( "dect_stub param1 [param2]         exec debug cmd in stub (param: u8)\n" );
#if defined(DEBUG)
        PRINTF( "dect_enable_debug: <bitfield>      enable debug output for selected level in bitfield:\n");
        PRINTF( "     Bit 0: DEB_ERR            \n");
        PRINTF( "     Bit 1: DEB_WARN           \n");
        PRINTF( "     Bit 2: DEB_INFO           \n");
        PRINTF( "     Bit 3: DEB_TRC            \n");
        PRINTF( "     Bit 4: DEB_INFOELE        \n");
        PRINTF( "     Bit 5: DEB_PROTRACE       \n");
        PRINTF( "     Bit 6: DEB_KSOCK_TCP      \n");
        PRINTF( "     Bit 7: DEB_DLC            \n");
        PRINTF( "     Bit 8: DEB_CATIQ          \n");
        PRINTF( "     Bit 9: DEB_PCM            \n");
#endif
#ifdef USE_DECT_MONITOR
        PRINTF( "dect_monitor:                     general DECT status info\n" );
#endif
#if defined(USE_MAIL_LOG)
        mail_log_usage(  );
#endif
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void avm_dect_debug_register( void )
{
    dbghandle = avm_DebugCallRegister("dect_", cmdlineparse, NULL );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void avm_dect_debug_exit( void )
{
    if(dbghandle) 
    {
         avm_DebugCallUnRegister(dbghandle);
         dbghandle = NULL;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
dbg_table_t g_task_id_table[] = 
{
  DBG_ENTRY( TB_HANDLE_TASK  ),
  DBG_ENTRY( AUTH_TASK       ),      
  DBG_ENTRY( FP_CCF_TASK     ),    
  DBG_ENTRY( FP_DLC_LCE_TASK ),
  DBG_ENTRY( FP_CC_TASK     ), 
  DBG_ENTRY( FP_MM_TASK     ), 
  DBG_ENTRY( BASECTRL_TASK  ), 
  DBG_ENTRY( CHARGER_TASK   ),    
  DBG_ENTRY( ERROR_TASK    ),  
  DBG_ENTRY( LINETASK       ),        
  DBG_ENTRY( KEYBOARD_TASK  ),   
  DBG_ENTRY( ERROR_TASK     ), 
  DBG_ENTRY( CLIPTASK       ),
  DBG_ENTRY( SIGDETECTASK   ), 
  DBG_ENTRY( BSMMI_TASK     ), 
  DBG_ENTRY( LED_TASK       ), 
  DBG_ENTRY( LINEMAPTASK    ), 
  DBG_ENTRY( PROTOCOLMAPTASK  ),
  DBG_ENTRY( MOD_TEST_TASK    ),
  DBG_ENTRY( FP_CHARGER_TASK ),
  DBG_ENTRY( OPERATOR_TASK    ),
  DBG_ENTRY( UI_TASK          ),
  DBG_ENTRY( PROD_TEST_TASK   ),
  DBG_ENTRY( SPKPH_TASK ),
  DBG_ENTRY( FP_AUDIO_TASK    ),
  DBG_ENTRY( SMS_CTRL_TASK    ),
  DBG_ENTRY( FSK_DRV_TASK     ),
  DBG_ENTRY( SMS_TL_TASK      ),
  DBG_ENTRY( SMS_DLL_TASK     ),
  DBG_ENTRY( SMS_TL2_TASK      ),
  DBG_ENTRY( SMS_DLL2_TASK     ),
  DBG_ENTRY( SMSSTORAGETASK    ),
  DBG_ENTRY( SMSPP2FPTASK      ),
  DBG_ENTRY( PCCON_TASK ),
  DBG_ENTRY( PAGE_TASK ),
  DBG_ENTRY( PCM_TASK),
  DBG_ENTRY( PCM_TASK_REMOTE),
  DBG_ENTRY( NUMBER_OF_TASKS ),
  DBG_ENTRY( TIMER_INTERRUPT_TASK ),
  DBG_ENTRY( MAC_INTERRUPT_TASK ),
  DBG_ENTRY( TESTBUS_INTERRUPT_TASK ),
  DBG_ENTRY( DSP_INTERRUPT_TASK ),
  DBG_ENTRY( NULL_TASK ),
  {  0xffff, NULL  },
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *get_task_name( uint16 task_id )
{
    int i=0;
    while ( NULL != g_task_id_table[i].p_name )
    {
        if ( task_id == g_task_id_table[i].id )
            return g_task_id_table[i].p_name;
        i++;
    }
    return "INVALID";
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
uint16 get_task_id( char *name )
{
    int i=0;
    while ( NULL != g_task_id_table[i].p_name )
    {
        if (  0 == strcmp( name, g_task_id_table[i].p_name ))
            return g_task_id_table[i].id;
        i++;
    }
    /* DEB_ERR( "error: task not found %s\n", name ); */
    return NO_TASK;
}
/*-------------------------------------------------------------------------------------*\
 * Ausgabe von len Bytes in p_src als HEX "FF " nach p_dest
 * Anfügen von "..." falls unvollständig wegen dest_len < len * 3
 * return: Anzahl von geschriebenen Zeichen ohne '\0'
\*-------------------------------------------------------------------------------------*/
int print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len )
{
	char hex_chars[] = "0123456789ABCDEF";
	unsigned i, _len;
	int j;

	if ( ASSERT( p_dest != NULL && dest_len > 0 ))
        return 0;
    *p_dest = '\0'; 
	if ( ASSERT( p_src != NULL ))
        return 0;
	if ( ASSERT( dest_len > 3 ))
        return 0 ;
    if ( len == 0 )
        return 0;

	_len = ( dest_len - 1 ) / 3;
	_len = min( len, _len - 1 );   /* - 1 wegen Anfügen von "..." */

	for ( i=0; i<_len; i++ )
	{
		*p_dest++ = hex_chars[( *p_src & 0xf0 ) >> 4 ];
		*p_dest++ = hex_chars[*p_src & 0xf];
		*p_dest++ = ' ';
		p_src++;
	}
	j=0;
	if ( _len < len )
	{ /* unvollständig */
		for ( ; j<3; j++ )
			*p_dest++ = '.';
	}
	else
	{
		p_dest--;
		j--;
	}
	*p_dest = '\0';
	return i * 3 + j;
}
/*-------------------------------------------------------------------------------------*\
 * returns pointer to first non whitespace char in p_src_str from left
\*-------------------------------------------------------------------------------------*/
char *trim_left( char *p_src_str, const char *p_whitespaces )
{
	unsigned i, j;

	if ( p_src_str == NULL )
        return NULL;
    if ( p_whitespaces == NULL )
        return NULL;

	i = 0;
	while ( p_src_str[i] != '\0' )
	{
		j = 0;
		while ( p_whitespaces[j] != '\0' )
		{
			if ( p_src_str[i] == p_whitespaces[j] )
				break;
			j++;
		}
		if ( p_whitespaces[j] == '\0' )
			break;
		i++;
	}
	return &p_src_str[i];
}
/*-------------------------------------------------------------------------------------*\
 * removes trailing whitespaces (set given in p_whitespaces)  in src_str by writing a
 *  terminating '\0' to the end of the significant string
 * returns pointer to last whitespace char in p_src_str from right
\*-------------------------------------------------------------------------------------*/
char *trim_right( char *p_src_str, const char *p_whitespaces )
{
	int i, j;

	if ( p_src_str == NULL )
        return NULL;
	if ( p_whitespaces == NULL )
        return NULL;

	i = strlen( p_src_str );
	if ( i == 0 )
		return p_src_str;
	i--;
	while ( i >= 0 )
	{
		j = 0;
		while ( p_whitespaces[j] != '\0' )
		{
			if ( p_src_str[i] == p_whitespaces[j] )
				break;
			j++;
		}
		if ( p_whitespaces[j] == '\0' )
			break;
		i--;
	}
	p_src_str[i+1] = '\0';
	return &p_src_str[i+1];
}
/*-------------------------------------------------------------------------------------*\
 * removes all trailing and leading whitespaces in p_src_str
\*-------------------------------------------------------------------------------------*/
void trim_str( char *p_src_str, const char *p_whitespaces )
{
	char *p_tmp;

	if ( p_src_str == NULL )
        return ;
	if ( p_whitespaces == NULL )
        return ;
	
	p_tmp = trim_left( p_src_str, p_whitespaces );
	strcpy( p_src_str, p_tmp );

	p_tmp = trim_right( p_src_str, p_whitespaces );
	*p_tmp = '\0';

	return;
}
/*-------------------------------------------------------------------------------------*\
 * hex dump of buffer content
\*-------------------------------------------------------------------------------------*/
void dbg_dump_buf( const char *header, uint8 *p_buf, uint16 len )
{
    uint8 buf[0xff];
    
    if ( p_buf == NULL || 0 == len )
    {
        PRINTF( "%s (%s)\n", header == NULL ? "" : header, p_buf == NULL ? "NULL" : "buffer length == 0" );
        return ;
    }
    print_hex_buf( buf, sizeof( buf ), p_buf, len );
    PRINTF( "%s %s\n", header == NULL ? "" : header, buf );
}

#define N_HANDLED_PRIMITIVES 0xff

#define MASK_LOG_ON          0x01
#define MASK_PRIMITIVE_NAME  0x02
#define MASK_TASK_NAME       0x04
#define MASK_DATA_DUMP       0x08

/*-------------------------------------------------------------------------------------*\
 * MAIL logging
\*-------------------------------------------------------------------------------------*/
typedef union 
{
    unsigned char flags;
    struct  
    {
        unsigned char trace:1;
        unsigned char primitive:1;
        unsigned char task_ids:1;
        unsigned char data:1;
    };
} mail_log_def_t;

typedef uint16 ( * pf_msg_parser_t )( uint8 *p_msg, uint8 *p_dst, uint16 len );

typedef struct 
{
    PrimitiveType p;
    mail_log_def_t  def;
    pf_msg_parser_t pf_msg_parser;
} prim_def_t;


/* for every task options can be set  */ 
mail_log_def_t g_mail_log_table[NUMBER_OF_TASKS_X]; 
prim_def_t g_primitives[N_HANDLED_PRIMITIVES];
const char *p_all_tasks_name = "ALL_TASKS";

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
const char *get_primitive_name( PrimitiveType primitive ) {
    unsigned short i = 0;
    while ( g_primitive_names[i].id != NUMBER_OF_PRIMITIVES ) {
        if ( g_primitive_names[i].id == primitive )
            return g_primitive_names[i].p_name;
        i++;
    }
    return "???";
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static uint16 get_primitive( char *name )
{
    unsigned short i = 0;
    while ( g_primitive_names[i].id != NUMBER_OF_PRIMITIVES ) {
        if ( 0 == strcmp( g_primitive_names[i].p_name, name ))
            return g_primitive_names[i].id;
        i++;
    }
    return (uint16) -1; 
}
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(USE_MAIL_LOG)
static mail_log_def_t *get_prim( PrimitiveType primitive )
{
    unsigned int i = 0;
    while ( g_primitives[i].p != 0 )
    {
        if (  g_primitives[i].p == primitive )
            return &g_primitives[i].def;
        i++;
    }
    return NULL;
}
#endif

#if 0
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void remove_prim( PrimitiveType primitive )
{
    unsigned int i = 0;
    int f = 0;

    for ( i=0; i<N_HANDLED_PRIMITIVES; i++ )
    {
        if ( f )
        {
            g_primitives[i-1] = g_primitives[i];
            if ( g_primitives[i].p == 0 )
                return ;
        }
        else if ( g_primitives[i].p == primitive )
        {
            g_primitives[i].p = 0;
            memset(( void * ) &g_primitives[i].def, 0, sizeof( mail_log_def_t  ));
            f = 1;
        }
    }
    if ( f )
    {
        g_primitives[i-1].p = 0;
        memset(( void * ) &g_primitives[i-1].def, 0, sizeof( mail_log_def_t  ));
    }
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void mail_log_set_prim( PrimitiveType primitive, uint8 flags )
{
    unsigned int i = 0;

    /* if ( flags == 0 ) */
    /* { */
    /*     remove_prim( primitive ); */
    /*     return ; */
    /* } */
    for ( i=0; i<N_HANDLED_PRIMITIVES; i++ )
    {
        if ( g_primitives[i].p == primitive )
        {
            g_primitives[i].def.flags = flags;
            return ;
        }
    }
    /* not yet set */ 
    for ( i=0; i<N_HANDLED_PRIMITIVES; i++ )
    {
        if ( g_primitives[i].p == 0x00 )
        {
            g_primitives[i].p = primitive;
            g_primitives[i].def.flags = flags;
            return ;
        }
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void mail_log_set_task( uint8 task_id, uint8 flags )
{
    if ( task_id >= NUMBER_OF_TASKS_X )
    {
        DEB_ERR("error: task not found %u\n", task_id );
        return ;
    }
    g_mail_log_table[task_id].flags = flags; 
}

/*-------------------------------------------------------------------------------------*\
 * decode messages
\*-------------------------------------------------------------------------------------*/
pf_msg_parser_t get_prim_parser( PrimitiveType p )
{
    unsigned int i = 0;

    /* has primitive parser? */ 
    while ( g_primitives[i].p != 0 )
    {
        if (  g_primitives[i].p == p )
        {
            if ( g_primitives[i].pf_msg_parser != NULL )
                return g_primitives[i].pf_msg_parser;
        }
        i++;
    }
    return NULL;
}


dbg_table_t g_dbg_mm_msg_table[] = 
{
   DBG_ENTRY( CC_ALERTING                      ),
   DBG_ENTRY( CC_CALL_PROC                     ),
   DBG_ENTRY( CC_SETUP                         ),
   DBG_ENTRY( CC_CONNECT                       ),
   DBG_ENTRY( CC_SETUP_ACK                     ),
   DBG_ENTRY( CC_CONNECT_ACK                   ),
   DBG_ENTRY( CC_SERVICE_CHANGE                ),
   DBG_ENTRY( CC_SERVICE_ACCEPT                ),
   DBG_ENTRY( CC_SERVICE_REJECT                ),
   DBG_ENTRY( CC_RELEASE                       ),
   DBG_ENTRY( CC_RELEASE_COM                   ),
   DBG_ENTRY( CC_IWU_INFO                      ),
   DBG_ENTRY( CC_NOTIFY                        ),
   DBG_ENTRY( CC_INFO                          ),
   DBG_ENTRY( CISS_RELEASE_COM                 ),
   DBG_ENTRY( CISS_FACILITY                    ),
   DBG_ENTRY( CISS_REGISTER                    ),
   DBG_ENTRY( CC_HOLD                          ),
   DBG_ENTRY( CC_HOLD_ACK                      ),
   DBG_ENTRY( CC_HOLD_REJ                      ),
   DBG_ENTRY( CC_RETRIEVE                      ),
   DBG_ENTRY( CC_RETRIEVE_ACK                  ),
   DBG_ENTRY( CC_RETRIEVE_REJ                  ),
   DBG_ENTRY( CC_FACILITY                      ),
   DBG_ENTRY( COMS_SETUP                       ),
   DBG_ENTRY( COMS_CONNECT                     ),
   DBG_ENTRY( COMS_NOTIFY                      ),
   DBG_ENTRY( COMS_RELEASE                     ),
   DBG_ENTRY( COMS_RELEASE_COM                 ),
   DBG_ENTRY( COMS_INFO                        ),
   DBG_ENTRY( COMS_ACK                         ),
   DBG_ENTRY( CLMS_VARIABLE                    ),
   DBG_ENTRY( PR_SETUP                         ),
   DBG_ENTRY( PR_CONNECT                       ),
   DBG_ENTRY( PR_RELEASE                       ),
   DBG_ENTRY( PR_RELEASE_COM                   ),
   DBG_ENTRY( PR_INFO                          ),
   DBG_ENTRY( MM_AUTHENTICATION_REQ            ),
   DBG_ENTRY( MM_AUTHENTICATION_REP            ),
   DBG_ENTRY( MM_KEY_ALLOCATE                  ),
   DBG_ENTRY( MM_AUTHENTICATION_REJ            ),
   DBG_ENTRY( MM_ACCESS_RIGHTS_REQ             ),  /* CATIQ */ 
   DBG_ENTRY( MM_ACCESS_RIGHTS_ACC             ),
   DBG_ENTRY( MM_ACCESS_RIGHTS_REJ             ),
   DBG_ENTRY( MM_ACC_RIGHTS_TERMINATE_REQ      ),
   DBG_ENTRY( MM_ACC_RIGHTS_TERMINATE_ACC      ),
   DBG_ENTRY( MM_ACC_RIGHTS_TERMINATE_REJ      ),
   DBG_ENTRY( MM_CIPHER_REQ                    ),
   DBG_ENTRY( MM_CIPHER_SUG                    ),
   DBG_ENTRY( MM_CIPHER_REJ                    ),
   DBG_ENTRY( MM_INFO_REQ                      ),
   DBG_ENTRY( MM_INFO_ACC                      ),
   DBG_ENTRY( MM_INFO_SUG                      ),
   DBG_ENTRY( MM_INFO_REJ                      ),
   DBG_ENTRY( MM_LOC_REQ                       ),
   DBG_ENTRY( MM_LOC_ACC                       ),
   DBG_ENTRY( MM_DETACH_REQ                    ),
   DBG_ENTRY( MM_LOC_REJ                       ),
   DBG_ENTRY( MM_IDENTITY_REQ                  ),
   DBG_ENTRY( MM_IDENTITY_REP                  ),
   DBG_ENTRY( MM_TEMPORARY_IDENTITY_ASSIGN     ),
   DBG_ENTRY( MM_TEMPORARY_IDENTITY_ASSIGN_ACK ),
   DBG_ENTRY( MM_TEMPORARY_IDENTITY_ASSIGN_REJ ),
   DBG_ENTRY( LCE_PAGE_RESPONSE                ),
   DBG_ENTRY( LCE_PAGE_REJECT                  ),
   {  0xffff, NULL  },
};

dbg_table_t g_dbg_ie[] = 
{
   DBG_ENTRY( IE_ALPHA_NUM      ),
   DBG_ENTRY( IE_AUTH           ),
   DBG_ENTRY( IE_ALLOC          ),
   DBG_ENTRY( IE_BASIC_SER      ),
   DBG_ENTRY( IE_CALL_ID        ),
   DBG_ENTRY( IE_CALL_ATTRIB    ),
   DBG_ENTRY( IE_CALLED_PAR_NO  ),
   DBG_ENTRY( IE_CALLED_SUBADDR ),
   DBG_ENTRY( IE_CALLING_PAR_NO ),
   DBG_ENTRY( IE_CIPH_INFO      ),
   DBG_ENTRY( IE_CONN_ATTRIB    ),
   DBG_ENTRY( IE_CONNECTION_ID  ),
   DBG_ENTRY( IE_DATA           ),
   DBG_ENTRY( IE_DECT_DUR_ELEM  ),
   DBG_ENTRY( IE_DELIMIT_REQ    ),
   DBG_ENTRY( IE_DURATION       ),
   DBG_ENTRY( IE_END_TO_END     ),
   DBG_ENTRY( IE_ESCAPE         ),
   DBG_ENTRY( IE_ESC_TO_PROP    ),
   DBG_ENTRY( IE_ESC_FOR_EXTENT ),
   DBG_ENTRY( IE_FACILITY       ),
   DBG_ENTRY( IE_FEAT_ACT       ),
   DBG_ENTRY( IE_FEAT_IND       ),
   DBG_ENTRY( IE_FIXED_ID       ),
   DBG_ENTRY( IE_IDENTITY_TYPE  ),
   DBG_ENTRY( IE_INFO_TYPE      ),
   DBG_ENTRY( IE_IWU_ATTRIB     ),
   DBG_ENTRY( IE_IWU_PACKET     ),
   DBG_ENTRY( IE_IWU_TO_IWU     ),
   DBG_ENTRY( IE_KEY_INFO       ),
   DBG_ENTRY( IE_LOC_AREA       ),
   DBG_ENTRY( IE_MMS_GEN_HEADER ),
   DBG_ENTRY( IE_MMS_OBJ_HEADER ),
   DBG_ENTRY( IE_MMS_EXT_HEADER ),
   DBG_ENTRY( IE_MODEL_ID		),
   DBG_ENTRY( IE_MULTI_DISP     ),
   DBG_ENTRY( IE_MULTI_KEYPAD   ),
   DBG_ENTRY( IE_NETW_ASSIGN_ID ),
   DBG_ENTRY( IE_NETW_PARAM     ),
   DBG_ENTRY( IE_PORT_ID        ),
   DBG_ENTRY( IE_PROGRESS_IND   ),
   DBG_ENTRY( IE_RAND           ),
   DBG_ENTRY( IE_RATE_PARM      ),
   DBG_ENTRY( IE_RES            ),
   DBG_ENTRY( IE_REJ_REASON     ),
   DBG_ENTRY( IE_REL_REASON     ),
   DBG_ENTRY( IE_REPEAT_IND     ),
   DBG_ENTRY( IE_RS             ),
   DBG_ENTRY( IE_SEGM_INFO      ),
   DBG_ENTRY( IE_SENDING_COMP   ),
   DBG_ENTRY( IE_SERVICE_CHANGE_INFO ),
   DBG_ENTRY( IE_SER_CLASS      ),
   DBG_ENTRY( IE_SETUP_CAP      ),
   DBG_ENTRY( IE_SHIFT          ),
   DBG_ENTRY( IE_SIGNAL         ),
   DBG_ENTRY( IE_SEGMENT_INFO   ),
   DBG_ENTRY( IE_SINGLE_DISP    ),
   DBG_ENTRY( IE_SINGLE_KEYPAD  ),
   DBG_ENTRY( IE_TERM_CAP       ),
   DBG_ENTRY( IE_TEST_HOOK_CTRL ),
   DBG_ENTRY( IE_TIMER_DATE     ),
   DBG_ENTRY( IE_TIMER_RESTART  ),
   DBG_ENTRY( IE_TRANSIT_DELAY  ),
   DBG_ENTRY( IE_WINDOW_SIZE    ),
   DBG_ENTRY( IE_ZAP            ),
   DBG_ENTRY( IE_CODEC_LIST     ), 
   {  0xffff, NULL  },
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *dbg_get_id_name( dbg_table_t *p_table, uint8 id )
{
    unsigned int i = 0;

    if ( p_table == NULL )
        return NULL;

    while ( p_table[i].p_name != NULL )
    {
        if (  p_table[i].id == id )
                return p_table[i].p_name;
        i++;
    }
    return NULL;
    
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
const char *get_nw_msg_name( uint8 MessageType )
{
    unsigned int i = 0;

    while ( g_dbg_mm_msg_table[i].p_name != NULL )
    {
        if (  g_dbg_mm_msg_table[i].id == MessageType )
                return g_dbg_mm_msg_table[i].p_name;
        i++;
    }
    return NULL;
    
}
/*-------------------------------------------------------------------------------------*\
 * p_msg: pointer to MM message starting
 * p_dst: buffer for string
 * len:   length of p_dst
 * return: number of p_msg bytes consumed
\*-------------------------------------------------------------------------------------*/
uint16 msg_parser_MM_DATA_IND( uint8 *p_msg, uint8 *p_dst, uint16 len )
{
    FpLceNwlDataType *p_nw_msg; 

    if ( NULL == p_msg || NULL == p_dst || len == 0 )
        return 1;

    p_nw_msg = ( FpLceNwlDataType * ) p_msg;

    snprintf( p_dst, len, "%03u %03u 0x%02x (%s) ", 
            p_nw_msg->bInstance, 
            p_nw_msg->bLength, 
            p_nw_msg->bTI_PD, 
            get_nw_msg_name( p_nw_msg->bMessageType ));

    return ( uint16 )((uint32)((&((( FpLceNwlDataType * ) NULL )->InformationElements ))));
}
/*-------------------------------------------------------------------------------------*\
 * p_msg: pointer to MM message starting
 * p_dst: buffer for string
 * len:   length of p_dst
 * return: number of p_msg bytes consumed
\*-------------------------------------------------------------------------------------*/
uint16 msg_parser_FP_MNCC_SETUP_IND( uint8 *p_msg, uint8 *p_dst, uint16 len )
{
    UNUSED_PARAM(p_dst);
    UNUSED_PARAM(p_msg);
    UNUSED_PARAM(len);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void mail_log_init( void )
{
    memset(( void * ) g_mail_log_table, 0x00, sizeof( g_mail_log_table ));
    /* configure tracing for tasks */ 
#if defined(CATIQ) && 0
    mail_log_set_task( FP_MM_TASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME | MASK_DATA_DUMP );
    mail_log_set_task( FP_CC_TASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME | MASK_DATA_DUMP );
    mail_log_set_task( FP_DLC_LCE_TASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME | MASK_DATA_DUMP );
    mail_log_set_task( BASECTRL_TASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME | MASK_DATA_DUMP );
    mail_log_set_task( UI_TASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME | MASK_DATA_DUMP );
#endif
    mail_log_set_task( FP_CCF_TASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME );
    mail_log_set_task( PROTOCOLMAPTASK, MASK_LOG_ON | MASK_PRIMITIVE_NAME | MASK_TASK_NAME | MASK_DATA_DUMP  );

    memset(( void * ) g_primitives, 0, sizeof( g_primitives ));

    /* primitives with special handler */ 
    g_primitives[0].p = FP_MM_DATA_IND; 
    g_primitives[0].pf_msg_parser = &msg_parser_MM_DATA_IND; 
    g_primitives[1].p = FP_MM_DATA_REQ; 
    g_primitives[1].pf_msg_parser = &msg_parser_MM_DATA_IND; 
    g_primitives[2].p = FP_CC_DATA_IND; 
    g_primitives[2].pf_msg_parser = &msg_parser_MM_DATA_IND; 
    g_primitives[3].p = FP_CC_DATA_REQ; 
    g_primitives[3].pf_msg_parser = &msg_parser_MM_DATA_IND; 

    /* configure logging for distinct pimitives */ 
    mail_log_set_prim( PCM_TEST, 0 ); 
    mail_log_set_prim( FP_MAC_CONNECT_AUDIO_ADPCM_IND, 0x7 );   /* testing!!! */
#if defined(USE_DECT_MONITOR) && 0
    mail_log_set_prim( MONITOR_DRV_STUB_PP_STATUS_REQ, 0xf );
    mail_log_set_prim( MONITOR_DRV_STUB_PP_STATUS_CFM, 0xf );
    mail_log_set_prim( MONITOR_DRV_STUB_DECT_STATUS_REQ, 0xf );
    mail_log_set_prim( MONITOR_DRV_STUB_DECT_STATUS_CFM, 0xf );
    mail_log_set_prim( API_MONITOR_DECT_STATUS_REQ,  0xf ); 
    mail_log_set_prim( API_MONITOR_DECT_STATUS_CFM,  0xf ); 
    mail_log_set_prim( API_MONITOR_PP_STATUS_REQ,  0xf ); 
    mail_log_set_prim( API_MONITOR_PP_STATUS_CFM,  0xf ); 
#endif
#if defined(CATIQ) || 1
    mail_log_set_prim( FP_MM_DATA_IND, 0x7 );
    mail_log_set_prim( FP_MM_DATA_REQ, 0x7 );
    mail_log_set_prim( FP_CC_DATA_IND, 0x7 );
    mail_log_set_prim( FP_CC_DATA_REQ, 0x7 );
    mail_log_set_prim( FP_MNCC_SETUP_REQ, 0x7 );
    mail_log_set_prim( FP_MNCC_SETUP_IND, 0x7 );
    mail_log_set_prim( FP_MNCC_CONNECT_IND, 0x7 );
    /* blocking primitives */ 
    mail_log_set_prim( FP_MAC_CO_DATA_REQ, 0x0 );
    mail_log_set_prim( FP_MAC_CO_DTR_IND, 0x0 );
    mail_log_set_prim( FP_MAC_CO_DATA_IND, 0x0 );
    mail_log_set_prim( FP_MAC_TX_MULTIPLE_SEGMENT_DATA_REQ, 0x0 );
    mail_log_set_prim( FP_MAC_FRAME_TRACE_DATA_IND, 0x0 );
#endif
    mail_log_set_prim( FP_MAC_HIGHSPEED_DATA_REQ, 0x0 );
    mail_log_set_prim( FP_MNCL_UNITDATA_REQ, 0x0 );
    mail_log_set_prim( FP_SW_UNITDATA_ind, 0x0 );

}

/*-------------------------------------------------------------------------------------*\
 * p_mail points to mail including Primitive
\*-------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
int mail_log_ie( uint8 *p_mail, uint16 len, uint8 ie )
{
    uint16 i = 0;
    uint8 *p_msg = p_mail + sizeof( PrimitiveType );
    const char *p_name;

    while ( i < len )
    {
        if ( *p_msg++ == ie )
        {
            p_name = dbg_get_id_name( g_dbg_ie, ie );
            PRINTF( "%s in %s at position: %u\n", p_name == NULL ? "invalid" : p_name, get_primitive_name(*(( PrimitiveType * ) p_mail )), i ); 
            return i;
        }
        i++;
    }
    return -1;
}
#endif
/*-------------------------------------------------------------------------------------*\
 * p_mail points to mail including Primitive
\*-------------------------------------------------------------------------------------*/
int mail_log_iwu_to_iwu( uint8 *p_mail, uint16 len )
{
    uint16 i = 0;
    uint8 *p_msg = p_mail + sizeof( PrimitiveType );
    char buf[0x20] = { 0 };

    while ( i < len )
    {
        if ( *p_msg == IE_IWU_TO_IWU )
        {
            if (*( p_msg + 3 ) == IE_CODEC_LIST )
            {
                /* hexdump of message */ 
                sprintf( &buf[strlen( buf )], "[" );
                print_hex_buf( &buf[strlen( buf )], sizeof(buf)-strlen(buf), 
                        p_msg + 3, *( p_msg + 4 ));
                sprintf( &buf[strlen( buf )], "]" );
                PRINTF( "IE_IWU_TO_IWU contains IE_CODEC_LIST %s\n", buf );
                return i;
            }
        }
        p_msg++; i++;
    }
    return -1;
}
/*-------------------------------------------------------------------------------------*\
 * p_mail_body: zeigt auf Primitive
 * len:         Länge ab incl. Primitive
\*-------------------------------------------------------------------------------------*/
#if defined(USE_MAIL_LOG)
void mail_log( uint8 sender, uint8 receiver, uint8 *p_mail_body, uint16 len, char *comment )
{
    uint8 buf[0x17f] = "";
    mail_log_def_t *p_mail_log_def = NULL;
    uint16 msg_offs = 0;

    if ( g_mail_log_active )
    {
        if ( NULL == ( p_mail_log_def = get_prim(*(( PrimitiveType *)( p_mail_body )))))
        {  /* no rule for primitive -> use task rules */ 
            if ( g_mail_log_table[sender].trace )
                p_mail_log_def = &g_mail_log_table[sender];
            else if ( g_mail_log_table[receiver].trace )
                p_mail_log_def = &g_mail_log_table[receiver];
            else
                return ;
        } 
        if (( 0 == p_mail_log_def->trace ))
            return ;
        if ( p_mail_log_def->primitive ) 
        {
            sprintf( buf, "(%s) ", get_primitive_name(*(( uint16 * )( p_mail_body ))));
            msg_offs = sizeof( PrimitiveType );
        }
        else 
            sprintf( buf, "(0x%04x) ", *(( uint16 * )( p_mail_body )));
        if ( p_mail_log_def->task_ids ) 
            sprintf( &buf[strlen( buf )], "%s->%s ", get_task_name( sender ), get_task_name( receiver ));
        if ( p_mail_log_def->data )
        {
            pf_msg_parser_t f_msg_parser = get_prim_parser( *(( PrimitiveType * )( p_mail_body )));
            if ( f_msg_parser )    
                msg_offs = ( *f_msg_parser )( p_mail_body,  &buf[strlen( buf )], sizeof(buf)-strlen(buf));
                /* returns number of consumed bytes of p_mail_body */ 

            /* hexdump of message */ 
            sprintf( &buf[strlen( buf )], "[" );
#if !defined(MAIL_LOG_DUMP_COMPLETE)
            print_hex_buf( &buf[strlen( buf )], sizeof(buf)-strlen(buf), p_mail_body + msg_offs, len - msg_offs );
#else
            print_hex_buf( &buf[strlen( buf )], sizeof(buf)-strlen(buf), p_mail_body, len );
#endif
            sprintf( &buf[strlen( buf )], "]" );
        }
        PRINTF( "%s %s\n", buf, comment != NULL ? comment : "" ); 
        /* mail_log_iwu_to_iwu( p_mail_body, len ); */
        /* mail_log_ie( p_mail_body, len, IE_CODEC_LIST ); */
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void mail_log_usage( void )
{
        PRINTF( "dect_enable_mail_debug: <flag>     switches the DECT mail log system\n" );
        PRINTF( "                                   Set flag to 1 for enable or 0 for disable\n" );
        PRINTF( "configure DECT mail log\n" );
        PRINTF( "configure DECT mail log\n" );
        PRINTF( "SYNTAX: dect_mail_log <task>|<primitive> [<parameter string>]\n" );
        PRINTF( "   <task>             name of task, use ALL_TASKS to switch all tasks\n" );
        PRINTF( "   <primitive>        name of primitive\n" );
        PRINTF( "   <parameter string> any combination of 'p','t','d' in any order without spaces\n" );
        PRINTF( "   p - log primitive name\n" );
        PRINTF( "   t - log source and destination task\n" );
        PRINTF( "   d - log hex dump of mail body (except primitive)\n" );
        PRINTF( "   NOTE: no parameters -> all off\n\n" );
        PRINTF( "EXAMPLES: \n" );
        PRINTF( "\"# echo dect_mail_log FP_MM_TASK pt > /dev/debug\" \n" );
        PRINTF( "-> primitive names and tasks name of mails to/from FP_MM_TASK are traced\n" );
        PRINTF( "\"# echo dect_mail_log FP_MAC_CO_DTR_IND > /dev/debug\" \n" );
        PRINTF( "-> primitive FP_MAC_CO_DTR_IND is excluded from tracing\n" );
}                     
/*-------------------------------------------------------------------------------------*\
 * configure mail logging 
\*-------------------------------------------------------------------------------------*/
void mail_log_config( char *p_cmd )
{
    char *p_str;
    char *tokens[0x10];
    unsigned int i, j, n_params;
	char cbuf[0xff];
    mail_log_def_t mail_log_def;
    uint8 last_task_id = NO_TASK, first_task_id = NO_TASK;
    PrimitiveType primitive = 0;

    if ( p_cmd == NULL )
        return ;

    g_mail_log_active = 1;

    last_task_id = sizeof( g_mail_log_table ) / sizeof( mail_log_def_t ) - 1;
    first_task_id = 0;
    /* DEB_ERR( "%s \n", p_cmd ); */
	strcpy( cbuf, p_cmd );
    n_params = 0; p_str = &cbuf[0];
    while ( p_str )
    {
        tokens[n_params] = trim_left( p_str, " " );
        if ( 0 == strlen( tokens[n_params] ) )
            break;
        if ( NULL != ( p_str = strchr( tokens[n_params], ' ' )))
            *p_str++ = '\x0';
        /* DEB_ERR( "token[%d] %s \n", n_params, tokens[n_params] ); */
        n_params++;
    }
    /* DEB_ERR( "found: %u tokens\n", n_params ); */
    if ( n_params )
    {
        if ( strstr( tokens[0], p_all_tasks_name ))
        {/* all tasks */ 
            ;
        }
        else if ( NO_TASK == ( last_task_id = first_task_id = get_task_id( tokens[0] )))
        {  /* not a task name check if hex value */ 
            
            primitive = get_primitive( tokens[0] );
            if ( primitive == 0 )
            {
                DEB_ERR( "Task or primitive not found: %s\n", tokens[0] );
                mail_log_usage( );
                return ;
            }
        }
        mail_log_def.flags = 0;
        if ( n_params > 1 ) 
        {
            p_str = tokens[1];
            while ( *p_str != '\0' )
            {
                switch ( *p_str )
                {
                    case 'p':
                    case 'P':    
                        mail_log_def.primitive = 1;
                        break;
                    case 'd':
                    case 'D':    
                        mail_log_def.data = 1;
                        break;
                    case 't':
                    case 'T':    
                        mail_log_def.task_ids = 1;
                        break;
                    default:
                        DEB_ERR( "error: invalid option: %s\n", p_str );
                }
                /* DEB_ERR( "%s\n", p_str ); */
                p_str++;
            }
        }
        if ( mail_log_def.flags )
            mail_log_def.trace = 1;

        if ( primitive )
        {
#if 1
            mail_log_set_prim( primitive, mail_log_def.flags );
            PRINTF( "set primitive %s to 0x%02x\n", tokens[0], mail_log_def );
#else
            if ( mail_log_def.flags == 0 )
            {
                remove_prim( primitive );
                PRINTF( "removed primitive %s from list\n", tokens[0], mail_log_def );
            }
            else
            {
                mail_log_set_prim( primitive, mail_log_def.flags );
                PRINTF( "set primitive %s to 0x%02x\n", tokens[0], mail_log_def );
            }
#endif
        }
        else
        {
            for ( j=first_task_id; j<=last_task_id; j++ )
            {
                g_mail_log_table[j].flags = mail_log_def.flags;
                PRINTF( "set task %s to 0x%02x\n", get_task_name( j ), g_mail_log_table[j].flags );
            }
        }
    }
    else
    {
        mail_log_usage(  );
        /* dump table */ 
        i = 0;
        if ( g_primitives[i].p != 0 )
            PRINTF( "PRIMITIVES ...\n" );
        while ( g_primitives[i].p != 0 )
        {
            PRINTF( "%s (0x%04x) 0x%02x\n", get_primitive_name( g_primitives[i].p ), g_primitives[i].p, g_primitives[i].def );
            i++;
        }
        PRINTF( "TASKS ...\n" );
        for ( j=0; j<=last_task_id; j++ )
        {
            PRINTF( "%s (0x%02x) 0x%02x\n", get_task_name( j ), j, g_mail_log_table[j].flags );
        }
    }
}
#endif // defined(USE_MAIL_LOG)

#if defined(USE_TRACE_MAIL)
/*-------------------------------------------------------------------------------------*\
 * dump der mail nach PrimitiveId
\*-------------------------------------------------------------------------------------*/
void dbg_trace_mail( uint8 *p_mail, char *p_txt )
{
    uint16          mail_len;
    TaskIdentifier  src_task, dst_task;
    uint8 buf[0xff];

    os_GetMailInfo( p_mail, &mail_len, &src_task, &dst_task );
    print_hex_buf( buf, sizeof( buf ), p_mail, mail_len );
    PRINTF(  "%s 0x%04x (%u): %s->%s [%s]\n", 
           p_txt, 
           *(( PrimitiveType *)( p_mail )),
           mail_len,
           get_task_name( src_task ), 
           get_task_name( dst_task ), 
           buf );
}

#endif

