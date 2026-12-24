/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/Firmware/FRITZ!X/ISDNAB/rcs/ab_monitor.c 1.24 2005/07/13 16:02:47Z strevisany Exp $

    $Id: ab_monitor.c 1.24 2005/07/13 16:02:47Z strevisany Exp $

    $Log: ab_monitor.c $
    Revision 1.24  2005/07/13 16:02:47Z  strevisany
    Revision 1.23  2005/03/19 18:21:05Z  strevisany
    Revision 1.22  2005/03/14 12:49:25Z  strevisany
    Revision 1.21  2005/02/16 14:39:51Z  broesicke
    D2L repariert für ALADIN4
    Revision 1.20  2004/11/18 07:15:09Z  broesicke
    Revision 1.19  2004/10/25 10:23:02Z  strevisany
    Revision 1.18  2004/10/20 13:43:41Z  strevisany
    Revision 1.17  2004/10/19 07:27:47Z  broesicke
    Revision 1.16  2004/10/13 15:24:42Z  strevisany
    Revision 1.15  2004/10/12 15:02:17Z  broesicke
    Revision 1.14  2004/10/08 12:39:40Z  broesicke
    Revision 1.13  2004/10/05 09:27:03Z  broesicke
    Revision 1.11  2004/10/01 11:36:26Z  broesicke
    Revision 1.10  2004/09/29 13:26:17Z  broesicke
    Revision 1.9  2004/09/24 11:30:36Z  broesicke
    Revision 1.8  2004/09/20 07:53:31Z  broesicke
    Revision 1.7  2004/09/16 13:42:26Z  broesicke
    Revision 1.6  2004/09/10 12:33:20Z  broesicke
    Revision 1.5  2004/09/08 08:52:28Z  broesicke
    Revision 1.4  2004/09/07 14:08:10Z  broesicke
    Revision 1.3  2004/09/06 08:56:43Z  broesicke
    Revision 1.2  2004/08/30 12:20:25Z  broesicke
    Revision 1.1  2004/08/19 14:31:52Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef AB_MONITOR_C
#define AB_MONITOR_C

#include "ab_cpu.h"
#include "clock.h"
#include "ab_timer.h"
#include "led.h"

#include <string.h>  
#include <ASSERT.h>
#include "system.h" 
#include "capidef.h"
#include "analogab.h"
#include "ubik2.h"
#include "ab_ubik2.h"
#include "ssi_io.h"
#include "ab_debug.h"

#include "monitor_arm.h"

/*--- #define LIVE_CTR ---*/

BOOL codecs_reset( unsigned codec_mask );

typedef enum 
{
            CMD_RESET,
            CMD_DTMF,
            CMD_HOOK,
            CMD_STATE,
            CMD_RING,
            CMD_RING_MODE,
/* 6 */     CMD_GET_LMR,
            CMD_SET_LMR,
/* 8 */     CMD_TIMESLOT,
            CMD_SET_LED,
            CMD_AB_STATE,
            CMD_450,
            CMD_450_425,
/* d */     CMD_MONITOR_MODE,        /* normal / monitor handling of AB */ 
            CMD_CODEC_TEST,
            CMD_CODEC_LOOP,
/* 0x10 */  CMD_TEST
} t_ab_mon_cmds;


#define RING_TIME 20

enum _RING_MODE { MODE_25 = 0, MODE_50 };

UINT32 g_monitor_cmd[4] = { 0, 0, 0, 0 };
unsigned g_ring_slot[4];
unsigned g_ring_mode[4] = { MODE_25, MODE_50 };
enum _MONITOR_MODE gf_ab_mode[4] = { MM_BOTH, MM_BOTH, MM_BOTH, MM_BOTH }; 

unsigned gf_log_manhattan = 0;

/*-------------------------------------------------------------------------------------*\
 * sets receiver rx_slot to sender tx_slot
\*-------------------------------------------------------------------------------------*/
void Monitor_SetPCMRoute(  unsigned rx_idx, unsigned tx_slot )
{
    pcm_set_rx( rx_idx, tx_slot );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Monitor_ReadPCMRoute(void)
{
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Monitor_ab_init(void)
{
    unsigned i;

    for ( i=0; i<MAX_AB_SLOTS; i++ )
    {
        DBG( DID_TRC, ( "(%d) %s", i,
                    gf_ab_mode[i] == MM_NORMAL_ONLY ? "NORMAL" :
                    gf_ab_mode[i] == MM_MONITOR_ONLY ? "MONITOR" :
                    gf_ab_mode[i] == MM_BOTH ? "BOTH" : "???" )); 
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void handle_monitor( unsigned slot, unsigned dtmf_int )
{
    ULONG c;
    static char _hstr[0xff];
#if defined(LIVE_CTR)
    static unsigned live_ctr[4] = { 0, 0, 0, 0 };
#endif

    ASSERT( slot < 4 );

    if ( gf_ab_mode[slot] == MM_NORMAL_ONLY )
        return;
#if defined(LIVE_CTR)
    if ( gf_ab_mode[slot] == MM_MONITOR_ONLY )
    {
        if ( ++live_ctr[slot] >= 100 )
        {
            Monitor_Printf( "(%d) [%ld]\n", slot, clock( ));
            live_ctr[slot] = 0;
        }
    }
#endif    
    switch ( g_monitor_cmd[slot] )
    {
        case CMD_DTMF:
            if ( slic_get_hook_state( slot ) == _ONHOOK )
            {
                return;
            }
            c = dtmf_handle_int( slot ); 
            if ( DTMF_Value[slot] & DTMF_NOT_CONSUMED )
            {
                DTMF_Value[slot] &= ~DTMF_NOT_CONSUMED;
            }
            break;
        case CMD_RING:
        {  
            static unsigned ringtoggle;
            if ( g_ring_mode[slot] == MODE_25 )
            {
                if ( ++ringtoggle & 1 )
                    break;
            }   
            else if  ( g_ring_mode[slot] == MODE_50 )
            {
                ; 
            }
            else
            {
                ASSERT( 0 ); 
            }
           if ( g_ring_slot[slot] )
            {
                slic_toggle_ring( slot );
            }
        }
        break;    
     case CMD_GET_LMR:
     case CMD_SET_LMR:
        GetLMR_UBIK2_AB( slot, -1 ); 
#if 0            
        lmr_read( );
        if ( dtmf_int )
        {
            dtmf_handle_int( slot );
            GetDTMF_UBIK2_AB( slot ); 
        }
        if ( g_lmr_res.counts[slot] ) 
        {
            DBG( DID_WARN, ( "LMR (%u): level %u times exceeded. ", slot, g_lmr_res.counts[slot] )); 
            g_lmr_res.counts[slot] = 0;
        }
#endif            
        break;
    case CMD_AB_STATE:
        DBG( DID_TRC, ( "STATE (%u) %s, hook: %s, ringab: %u|%u", 
                    slot, 
                    dbg_ab_state( UBIK2_AB_State[slot], &_hstr[0], sizeof( _hstr )), 
                    slic_get_hook_state( slot ) ? "OFF" : "ON",
                    GPIO_REG->OUT.r[0] & RING_A_MASK( slot ) ? 1 : 0,
                    GPIO_REG->OUT.r[0] & RING_B_MASK( slot ) ? 1 : 0 ));
        break;
    default:
    break;    
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Monitor_codecs_power_up( unsigned slot )
{
    CODEC_REG[slot].CODPTSEL.r = 0;
    CODEC_REG[slot].CODPWRMGMT = 0;
    CODEC_REG[slot].CODPTSEL.r = 0xdc;
    CODEC_REG[slot].CODPWRMGMT = 1;
    WAIT_PWR_SET;
    CODEC_REG[slot].CODPWRMGMT = 0x4;

    DBG( DID_INFO, ( "POWER UP done " ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Monitor_codecs_reset( unsigned slot )
{
    unsigned i;

    /* switch codecs to silence */ 
    for ( i=0; i<N_CODECS; i++ )
        pcm_set_rx(( ULONG ) CO1 + i, FIX_SILENCE );

    DBG( DID_TRC, ( "<1>" ));
    RESET_CFG->b.CODECS = 0xF;
    Sleep( 5 );
    DBG( DID_TRC, ( "<2>" ));
    RESET_CFG->b.CODECS &= ~( 1 << slot );
    Sleep( 4 );
    DBG( DID_TRC, ( "<3>" ));
    
    if ( 0 == ( CODEC_REG[slot].CODSTAT & 1 ))
    {
        DBG( DID_ERR, ( "(error codecs_reset) slot (%u)", i ));
        ASSERT( 0 );
    };

    CODEC_REG[slot].CODMISCCTRL.r = 0;

    CODEC_REG[slot].CODPTSEL.r = 0;
    CODEC_REG[slot].CODPWRMGMT = 0;

    CODEC_REG[slot].CODTMCTRL.r = 0;               /* all test modes disabled */

    CODEC_REG[slot].CODMICVOLCTR.b.TGN = 0xE;    /* input ampl. 0 dB  */
    CODEC_REG[slot].CODMICVOLCTR.b.T20DB = 0;    /* add. 20 db MIC amplifier */
    CODEC_REG[slot].CODSPKVOLCTR = 0x09;
    CODEC_REG[slot].CODSTVOLCTRL = 0;

    Monitor_codecs_power_up( slot );

    pcm_set_rx(( ULONG ) CO1 + slot, FIX_DEFAULT_TONE );
    Sleep( 1000 );
    pcm_set_rx(( ULONG ) CO1 + slot, FIX_SILENCE );
    Sleep( 1000 );

    CODEC_REG[slot].CODMISCCTRL.r = 2;
    Sleep( 1000 );

    DBG( DID_INFO, ( "(codecs_reset) done " ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Monitor_ab_set_debug( unsigned int slot, unsigned int f, unsigned int p  )
{
    unsigned i;
    char hstr[0xff];

    if ( slot >= MAX_AB_SLOTS)
    {    
        Monitor_Printf( "[AB] slot %u invalid. ", slot );
        return;
    }    
    Monitor_Printf( "[AB] (slot %u) ", slot );

    Monitor_Printf( "%s \n", 
            f == CMD_RESET ? "CMD_RESET" :
            f == CMD_DTMF ? "CMD_DTMF" :
            f == CMD_HOOK ? "CMD_HOOK" :
            f == CMD_STATE ? "CMD_STATE" :
            f == CMD_RING ? "CMD_RING" :
            f == CMD_RING_MODE ? "CMD_RING_MODE" :
            f == CMD_GET_LMR ? "CMD_GET_LMR" :
            f == CMD_TIMESLOT ? "CMD_TIMESLOT" :
            f == CMD_SET_LED ? "CMD_SET_LED" :
            f == CMD_AB_STATE ? "CMD_AB_STATE" :
            f == CMD_MONITOR_MODE ? "CMD_MONITOR_MODE" : 
            f == CMD_CODEC_TEST ? "CMD_CODEC_TEST" : 
            f == CMD_CODEC_LOOP ? "CMD_CODEC_LOOP" : 
            f == CMD_TEST ? "CMD_TEST" : "???" ); 
   
    switch ( f )
    {
    case CMD_DTMF:
        if ( p )
        {
            /* set SNR */
            for ( i=0; i< 16; i++ )
            {
                /*--- g_ab_cfg.dtmf.p_dtmf_param_table[i].snr = p; ---*/  // funktioniert nicht mehr wegen const 
            }
            Monitor_Printf( "min SNR set to %u \n", p );
        }
        codecs_power_mgmt( slot, 1 );
        dtmf_init_slot( slot );
        break;
    case CMD_HOOK:
        Monitor_Printf( "HOOK: %s\n", slic_get_hook_state(slot) == _OFFHOOK ? "OFFHOOK" : "ONHOOK" );
        break;
    case CMD_STATE:
        {
            char ss[0xff];
#if !defined(NDEBUG)
            Monitor_Printf( "STATE: %s\n", dbg_ab_state( UBIK2_AB_State[slot], ss, sizeof( ss )));
#else /*--- #if !defined(NDEBUG) ---*/
            Monitor_Printf( "STATE: %04x\n", UBIK2_AB_State[slot]);
#endif /*--- #else ---*/ /*--- #if !defined(NDEBUG) ---*/

        }
        break;
    case CMD_RING_MODE:
        /* MODE_25 = 0, MODE_50 */ 
        if ( p == 0 )
        {
            Monitor_Printf( "slot: %d, RING 25 Hz", slot );
            g_ring_mode[slot] = MODE_25;
        }
        else if ( p == 1 )
        {
            Monitor_Printf( "slot: %d, RING 50 Hz", slot );
            g_ring_mode[slot] = MODE_50;
        }
        else
        {
            Monitor_Printf( "invalid command ..." );
            break; 
        }
        f = CMD_RING;
        g_ring_slot[slot] = 1;
        break;
    case CMD_RING:
        if ( p )
        {
            codecs_power_mgmt( slot, 1 );
            slic_enable_ring( slot, 1 );
            g_ring_slot[slot] = 1;
            Monitor_Printf( "( %u ) ringing ...\n", slot );
        }
        else
        {
            slic_enable_ring( slot, 0 );
            g_ring_slot[slot] = 0;
            Monitor_Printf( "( %u ) ringing stoped \n", slot );
        }
        break;
    case CMD_TEST:    
        break;
    case CMD_GET_LMR:
        codecs_power_mgmt( slot, CODEC_POWERUP );
        dtmf_init_slot( slot );
        lmr_set_level( slot, p );
        break;
     case CMD_SET_LMR:
        codecs_power_mgmt( slot, CODEC_POWERUP );
        GetLMR_UBIK2_AB( slot, p ); 
        break;
    case CMD_TIMESLOT:
        switch ( p )
        {
            case 1:
            Set_Timeslot_UBIK2_AB( slot, 0, 0, -1, -1 );
            break;
            case 2:
            Set_Timeslot_UBIK2_AB( slot, 0, 0, ( char ) 0x81, ( char ) 0x81 );
            break;
            case 3:
            Set_Timeslot_UBIK2_AB( slot, (char)0x81, (char)0x81, -1, -1 );
            break;
        }
        break;
    case CMD_SET_LED:
        break;
    case CMD_AB_STATE:
        switch ( p )
        {
            case 1:
                GPIO_REG->CLR.r[0] |=  RING_A_MASK( slot );
                GPIO_REG->CLR.r[0] |=  RING_B_MASK( slot );
                break;
            case 2:
                GPIO_REG->SET.r[0] |=  RING_A_MASK( slot );
                GPIO_REG->SET.r[0] |=  RING_B_MASK( slot );
                break;
            case 3:
                GPIO_REG->CLR.r[0] |=  RING_A_MASK( slot );
                GPIO_REG->SET.r[0] |=  RING_B_MASK( slot );
                break;
            case 4:
                GPIO_REG->SET.r[0] |=  RING_A_MASK( slot );
                GPIO_REG->CLR.r[0] |=  RING_B_MASK( slot );
                break;
        }
        break;
        DBG( DID_TRC, ( "STATE (%u) %s, hook: %s, ringab: %u|%u", 
                    slot, 
                    dbg_ab_state( UBIK2_AB_State[slot], hstr, sizeof( hstr )), 
                    slic_get_hook_state( slot ) == _OFFHOOK ? "OFFHOOK" : "ONHOOK",
                    GPIO_REG->OUT.r[0] & RING_A_MASK( slot ) ? 1 : 0,
                    GPIO_REG->OUT.r[0] & RING_B_MASK( slot ) ? 1 : 0 ));
        break;
    case CMD_450:
        codecs_power_mgmt( slot, 1 );
        pcm_set_rx( CO1 + ( ULONG ) slot, 26L + p );
        FIXVAL_REG->b.SILENCE =      PCM_SILENCE;
        FIXVAL_REG->b.DEFAULT_TONE = PCM_SILENCE;
        FIXVAL_REG->b.SPECIAL_TONE = PCM_SILENCE;
        FIXVAL_REG->b.V23 =          PCM_SILENCE;
        FIXVAL_REG->b._DTMF_ =         PCM_SILENCE;
        /* enable fast irq for 8 kHz */ 
        Enable_Hardware_FastInterrupt( UBIK2_IRQSTAT_ISDNSOF );
        break;
    case CMD_450_425:
        codecs_power_mgmt( slot, 1 );
        pcm_3pty_set_adder( 0, FIX_DEFAULT_TONE, FIX_SPECIAL_TONE, CO1 + ( ULONG ) slot );
        break;
    case CMD_CODEC_TEST:    
        switch ( p )
        {
        case 1:  /* POR */ 
            Monitor_codecs_reset( slot );
            break;
        case 2:  /* PWR UP */ 
            Monitor_codecs_power_up( slot );
            break;
        }
        break;
    case CMD_CODEC_LOOP:
        pcm_set_rx( CO1, FIX_DEFAULT_TONE );
        CODEC_REG->CODTMCTRL.r = 0x0; /* digital loop */ 
        pcm_set_rx( M1, CO1 );
        NU_Sleep( 1 );
        gf_log_manhattan = 1;
        break;
    case CMD_MONITOR_MODE:    
        gf_ab_mode[slot] = (enum _MONITOR_MODE)p;
        Monitor_Printf( "MONITOR_MODE: (%d) %s\n", slot,
                p == MM_BOTH ? "MM_BOTH" : 
                p == MM_NORMAL_ONLY ? "MM_NORMAL_ONLY" :
                p == MM_MONITOR_ONLY ? "MM_MONITOR_ONLY" : "invalid" );    
        break;
    default:
        DBG( DID_TRC, ( "invalid command: %d", f ));
        f = CMD_RESET;
    case CMD_RESET:
        Reset_UBIK2_AB( );
        Monitor_Printf( "ab monitor reset\n" );    
        break;
    }
    g_monitor_cmd[slot] = f;
}
#if 0
NU_TIMER RingTimer;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
VOID RingTimerHandler( UNSIGNED x )
{
    DBG( DID_TRC, ( "." ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Ring_StartTimer(void) 
{
    /*--- NU_Reset_Timer (&RingTimer, RingTimerHandler, 0, 0, NU_ENABLE_TIMER); ---*/
    NU_Control_Timer ( &RingTimer, NU_ENABLE_TIMER );
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Ring_StopTimer(void) 
{
    NU_Control_Timer (&RingTimer, NU_DISABLE_TIMER);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Ring_InitTimer (void)
{
    STATUS status;
    
    status = NU_Create_Timer ( &RingTimer, "RING_TIMER", RingTimerHandler, 0,
        2, 2, NU_DISABLE_TIMER);
    if ( status != NU_SUCCESS )
        return;
}
#endif
#endif /*--- AB_MONITOR_C ---*/


