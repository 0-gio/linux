/*-------------------------------------------------------------------------------------*\uch

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/Firmware/FRITZ!X/ISDNAB/rcs/ab_debug.c 1.38 2006/07/27 06:10:21Z strevisany Exp $

    $Id: ab_debug.c 1.38 2006/07/27 06:10:21Z strevisany Exp $

    $Log: ab_debug.c $
    Revision 1.38  2006/07/27 06:10:21Z  strevisany
    Revision 1.37  2006/06/27 14:22:29Z  strevisany
    Revision 1.36  2006/05/31 10:04:27Z  strevisany
    Revision 1.35  2005/12/13 15:17:21Z  strevisany
    Revision 1.34  2005/11/18 13:12:21Z  strevisany
    Revision 1.33  2005/11/09 10:28:10Z  strevisany
    Revision 1.32  2005/10/05 14:08:03Z  strevisany
    Revision 1.31  2005/09/27 14:44:31Z  strevisany
    Revision 1.30  2005/09/01 11:47:21Z  strevisany
    Revision 1.29  2005/08/25 07:46:54Z  strevisany
    Revision 1.28  2005/08/23 15:18:32Z  strevisany
    Revision 1.27  2005/08/17 09:13:23Z  strevisany
    Revision 1.26  2005/07/22 07:10:38Z  strevisany
    Revision 1.25  2005/07/21 10:58:57Z  strevisany
    Revision 1.24  2005/07/13 16:02:44Z  strevisany
    Revision 1.23  2005/07/11 12:01:46Z  strevisany
    Revision 1.22  2005/07/06 10:53:18Z  strevisany
    Revision 1.21  2005/07/01 09:41:51Z  strevisany
    Revision 1.20  2005/06/27 13:34:11Z  strevisany
    Revision 1.19  2005/05/31 11:14:29Z  broesicke
    Revision 1.18  2005/05/30 13:33:20Z  strevisany
    Revision 1.17  2005/05/25 08:42:08Z  strevisany
    Revision 1.16  2005/03/14 12:49:24Z  strevisany
    Revision 1.15  2004/10/19 07:27:46Z  broesicke
    Revision 1.14  2004/10/18 14:55:34Z  broesicke
    Revision 1.13  2004/10/04 14:19:43Z  strevisany
    Revision 1.12  2004/10/01 11:36:26Z  broesicke
    Revision 1.11  2004/09/24 11:30:36Z  broesicke
    Revision 1.10  2004/09/10 12:33:19Z  broesicke
    Revision 1.9  2004/09/06 09:14:08Z  broesicke
    Revision 1.8  2004/08/30 12:20:24Z  broesicke
    Revision 1.7  2004/08/09 13:02:06Z  broesicke
    Revision 1.6  2004/08/04 11:48:41Z  ugillieron
    Revision 1.5  2004/08/04 11:45:53Z  broesicke
    Revision 1.4  2004/08/04 10:13:32Z  broesicke
    Revision 1.3  2004/08/04 09:19:08Z  broesicke
    Revision 1.2  2004/07/29 10:29:02Z  broesicke
    Revision 1.1  2004/07/29 08:03:37Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#if 0
#if !defined(NDEBUG) || defined( DBG_FORCE ) 

#include "ab_cpu.h"
#include "ab_timer.h"

#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
#include "capidef.h"
#include "analogab.h"
#include "debug.h"
#include "ab_debug.h"
#if !defined(_USE_FPGA_)
#include "ssi_io.h"
#include "ab_ubik2.h"
#elif defined(_USE_DELIC_)
#include "ab_delic.h"
#else
#include "ab_fpga.h"
#include <linux/ubik2_ul.h>
#endif


#define DBG_ENTRY( val ) { CODEC_##val, #val }
t_deb_table g_debug_ab_states[] = 
{
    DBG_ENTRY( POWERDOWN ), 
    DBG_ENTRY( POWERUP   ), 
    DBG_ENTRY( RING      ), 
    DBG_ENTRY( CLIP      ), 
    DBG_ENTRY( POLREV    ), 
    DBG_ENTRY( TG1ON     ), 
    DBG_ENTRY( TG2ON     ), 
    DBG_ENTRY( V23       ), 
    DBG_ENTRY( LEDON     ), 
    DBG_ENTRY( PCMLOOP   ), 
    DBG_ENTRY( TGLOOP    ), 
    DBG_ENTRY( RXOFF     ), 
    DBG_ENTRY( CHARGE    ), 
    DBG_ENTRY( LMR       ), 
    { -1, "INVALID" }
};   
#undef DBG_ENTRY

/*-------------------------------------------------------------------------------------*\
 * returns pointer to first non whitespace char in p_src_str from left
\*-------------------------------------------------------------------------------------*/
char *trim_left( char *p_src_str, const char *p_whitespaces )
{
	unsigned i, j;

	ASSERT( p_src_str != NULL );
	ASSERT( p_whitespaces != NULL );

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

	ASSERT( p_src_str != NULL );
	ASSERT( p_whitespaces != NULL );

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

	ASSERT( p_src_str != NULL );
	ASSERT( p_whitespaces != NULL );
	
	p_tmp = trim_left( p_src_str, p_whitespaces );
	strcpy( p_src_str, p_tmp );

	p_tmp = trim_right( p_src_str, p_whitespaces );
	*p_tmp = '\0';

	return;
}

#if !defined(_USE_FPGA_) && !defined(_USE_DELIC_)

#define DBG_ENTRY( val ) { val, #val }

t_deb_table dbg_dtmf_res[] = 
{
    DBG_ENTRY( DTMF_NO_CROSSPOINT ),
    DBG_ENTRY( DTMF_NO_MIN_PWR ),
    DBG_ENTRY( DTMF_BAD_TWIST ),
    DBG_ENTRY( DTMF_BAD_SNR ),
    DBG_ENTRY( DTMF_BAD_HARMONIC ),
    DBG_ENTRY( DTMF_TONE_VALID ),
    DBG_ENTRY( DTMF_BAD_PWR_DEV ),
    { -1, "INVALID" }
};
t_deb_table dbg_dtmf_states[] = 
{
    DBG_ENTRY( DTMF_NO_STATE ),
    DBG_ENTRY( DTMF_WAIT_FOR_TONE ),
    DBG_ENTRY( DTMF_TONE_FOUND ),
    DBG_ENTRY( DTMF_WAIT_FOR_PAUSE ),
    DBG_ENTRY( DTMF_PAUSE_FOUND ),
    DBG_ENTRY( DTMF_PAUSE_COMPLETE ),
    { -1, "INVALID" }
};
/* name of rx slot */
t_deb_table g_debug_rx_slot[] = 
{
    DBG_ENTRY( RX_B1 ),
    DBG_ENTRY( RX_B2 ), 
    /*--- DBG_ENTRY( RX_E ), ---*/
    /*--- DBG_ENTRY( RX_D ), ---*/
    DBG_ENTRY( RX_M4D ),
    DBG_ENTRY( RX_M1 ),
    DBG_ENTRY( RX_M2 ),
    DBG_ENTRY( RX_M3 ),
    DBG_ENTRY( RX_CO1 ),
    DBG_ENTRY( RX_CO2 ),
    DBG_ENTRY( RX_CO3 ),
    DBG_ENTRY( RX_CO4 ),
    DBG_ENTRY( RX_EX1 ),
    DBG_ENTRY( RX_EX2 ),
    DBG_ENTRY( RX_EX3 ),
    DBG_ENTRY( RX_EX4 ),
    DBG_ENTRY( RX_P1A ),
    DBG_ENTRY( RX_P1B ),
    DBG_ENTRY( RX_P2A ),
    DBG_ENTRY( RX_P2B ),
    DBG_ENTRY( RX_P3A ),
    DBG_ENTRY( RX_P3B ),
    DBG_ENTRY( RX_P4A ),
    DBG_ENTRY( RX_P4B ),
    DBG_ENTRY( RX_P5A ),
    DBG_ENTRY( RX_P5B ), 
    DBG_ENTRY( RX_P6A ),
    DBG_ENTRY( RX_P6B ),
    DBG_ENTRY( RX_DTMF1 ),
    DBG_ENTRY( RX_DTMF2 ),
    DBG_ENTRY( RX_DTMF3 ),
    DBG_ENTRY( RX_DTMF4 ),
    { -1, "INVALID" }
};
/* name of tx slot */
t_deb_table g_debug_tx_slot[] = 
{
    DBG_ENTRY( S0B1 ),
    DBG_ENTRY( S0B2 ),
    DBG_ENTRY( S0E ),
    DBG_ENTRY( S0D ),
    DBG_ENTRY( CO1 ), 
    DBG_ENTRY( CO2 ), 
    DBG_ENTRY( CO3 ), 
    DBG_ENTRY( CO4 ), 
    DBG_ENTRY( EX1 ), 
    DBG_ENTRY( EX2 ), 
    DBG_ENTRY( EX3 ), 
    DBG_ENTRY( EX4 ), 
    DBG_ENTRY( M1 ),
    DBG_ENTRY( M1_16Mode ), 
    DBG_ENTRY( M2 ), 
    DBG_ENTRY( M2_16Mode ), 
    DBG_ENTRY( M3 ), 
    DBG_ENTRY( M3_16Mode ), 
    DBG_ENTRY( M4_D ), 
    DBG_ENTRY( RESERVED ), 
    DBG_ENTRY( PTY1 ),
    DBG_ENTRY( PTY2 ), 
    DBG_ENTRY( _PTY3_ ), 
    DBG_ENTRY( PTY4 ), 
    DBG_ENTRY( PTY5 ), 
    DBG_ENTRY( PTY6 ), 
    DBG_ENTRY( FIX_SILENCE ), 
    DBG_ENTRY( FIX_DEFAULT_TONE ), 
    DBG_ENTRY( FIX_SPECIAL_TONE ), 
    DBG_ENTRY( FIX_V23CLIP ), 
    DBG_ENTRY( FIXVAL5 ), 
    { -1, "INVALID" }
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_print_ab_state( unsigned level, char *comment,  unsigned state ) 
{
    char dest[0xff]; 
    
    if ( comment == NULL )
        comment = "AB_STATE";
    
    DBG( level, ("%s %s"_LF_, comment, dbg_ab_state( state, dest, sizeof( dest ))));     
}

#endif

#if defined(_USE_FPGA_)
t_deb_table g_debug_ul_chans[] = 
{
    { logic_chan_controlchan,         "controlchan"     },
    { logic_chan_Messages,            "Messages"        },
	{ logic_chan_D_Kanal_TE,          "D_Kanal_TE"      },
	{ logic_chan_D_Kanal_NT,          "D_Kanal_NT"      },
	{ logic_chan_Manhattan0_Data,     "Manhattan0_Data" },
	{ logic_chan_Manhattan1_Data,     "Manhattan1_Data" },
	{ logic_chan_Manhattan2_Data,     "Manhattan2_Data" },
	{ logic_chan_Transparent,         "Transparent"     },
	{ logic_chan_AnalogAB,            "AnalogAB"        },     
	{ logic_chan_AnalogPOTS,          "AnalogPOTS"      },   
	{ logic_chan_B1_Kanal_TE,         "B1_Kanal_TE"     },  
	{ logic_chan_B2_Kanal_TE,         "B2_Kanal_TE"     },  
	{ logic_chan_B1_Kanal_NT,         "B1_Kanal_NT"     },  
	{ logic_chan_B2_Kanal_NT,         "B2_Kanal_NT"     },  
    { -1, "INVALID" }
};

#define  DBG_ENTRY( val ) { REG_##val, #val }

t_deb_table dbg_fpga_reg[] = 
{
#if (CONFIG_FBOX_UBIK2 == 3)
    DBG_ENTRY( TE_REV ), 
    DBG_ENTRY( TE_FRM_SAMPLE_CTRL), 
    DBG_ENTRY( TE_TRANSMIT_CTRL), 
    DBG_ENTRY( TE_CMD_STATUS), 
    DBG_ENTRY( NT_REV), 
    DBG_ENTRY( NT_FRM_SAMPLE_CTRL), 
    DBG_ENTRY( NT_TRANSMIT_CTRL), 
    DBG_ENTRY( NT_CMD_STATUS), 
    DBG_ENTRY( PCM_CTRL_TE), 
    DBG_ENTRY( PCM_CTRL_NT), 
#endif
    DBG_ENTRY( DIR ),
    DBG_ENTRY( IN ),
    DBG_ENTRY( OUT ),
    DBG_ENTRY( EDGE_CTRL ),
    DBG_ENTRY( EDGE_DETECT ),
    DBG_ENTRY( CODEC_SLIC1 ),
#if (CONFIG_FBOX_UBIK2 == 3)
    DBG_ENTRY( CODEC_SLIC2 ),
    DBG_ENTRY( CODEC_SLIC3 ),
#endif/*--- #if (CONFIG_FBOX_UBIK2 == 3) ---*/
    DBG_ENTRY( CODEC_POTS ),
    DBG_ENTRY( CODEC_COMMON ),
    { EOT, NULL }
};
#undef   DBG_ENTRY
#define  DBG_ENTRY( val ) { val, #val }
t_deb_table dbg_fpga_pots_state[] = 
{
    DBG_ENTRY( ONHOOK_ ),
    DBG_ENTRY( ONHOOK_CLIP ),
    DBG_ENTRY( OFFHOOK_REQ ),
    DBG_ENTRY( OFFHOOK_OUT ),
    DBG_ENTRY( OFFHOOK_OUT_RX_OFF ),
    DBG_ENTRY( OFFHOOK_OUT_RX_ON ),
    DBG_ENTRY( OFFHOOK_IN ),
    DBG_ENTRY( CONNECTED ),
    { EOT, "???" }
};
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_fpga_dump_regs( const char *comment )
{ 
    unsigned int i = 0;
    unsigned char regval;
    DBG( DID_ERR, ( "[FPGA] register (%s) "_LF_, comment ));
    while ( dbg_fpga_reg[i].p_string != NULL )
    {
        regval = fpga_read( dbg_fpga_reg[i].value ); 
        DBG( DID_ERR, ( "[FPGA] %s %p: %X"_LF_, 
                    dbg_value( dbg_fpga_reg, i ), 
                    ( void * ) dbg_fpga_reg[i].value, 
                      regval ));
        i++;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_dump_routing_table( int chan, const char *func, unsigned int line )
{
    int idx, i, len;
    char tmpstr[10] = "", src_chans[10*FILV_MODULE_N]="";
    unsigned int chan_types = 
        CHAN_T_TONE | 
        CHAN_T_ANALOG |
        CHAN_T_VOIP |
#if defined(_USE_3PTY_)        
        CHAN_T_3PTY |
#endif
#if (CONFIG_FBOX_UBIK2 == 3 )
        CHAN_T_ISDN |
#endif
        0;

    if ( -1 == ( idx = chan_get_idx( chan )) || 
        ( 0 == ( chan_types & chan_get_type( chan ))))
    {
        DBG( DID_ERR, ( "[routing_table] (%s:%d) 0x%02x ignored ..."_LF_ , 
                    func, line, chan ));
        return ;
    }
    
    for ( i=0; i<FILV_MODULE_N; i++ )
    {
        snprintf( tmpstr, sizeof( tmpstr ), "%X/", ( unsigned short ) routing_table[idx].filv_src_chan[i] );
        strcat( src_chans, tmpstr );
    }
    if ( 0 != ( len = strlen( src_chans )))
        src_chans[len-1] = '\0'; /* remove trailing / */ 

    DBG( DID_ERR, ( "[routing_table] (%s:%d) 0x%02X (%s) 0x%X"_LF_,
                func, line, 
                ( unsigned short ) routing_table[idx].chan,
                src_chans,
                ( unsigned short ) routing_table[idx].src_chan ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_dump_slot_chans( int slot )
{
    DBG( DID_ERR, ( "[g_slot_chans](%d) 0x%X/0x%X"_LF_, 
                slot,
                ( unsigned char ) g_slot_chans[slot][0],
                ( unsigned char ) g_slot_chans[slot][1] ));
}
#endif  /* _USE_FPGA_ */ 

#if !defined(_USE_DELIC_)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *dbg_ab_state( unsigned state, char *p_dest, unsigned max_len )
{
	unsigned i = 0;

    strcpy( p_dest, "" );
	while( g_debug_ab_states[i].value != ( unsigned ) -1 )
	{
        if ( g_debug_ab_states[i].value & state )
        {
            if ( max_len <= strlen( p_dest ) + strlen( g_debug_ab_states[i].p_string ) + 2 )
            {    
                strcpy( &p_dest[max_len - 5], "..." ); 
                return p_dest;
            }    
            strcat( p_dest, g_debug_ab_states[i].p_string );
            strcat( p_dest, " " );
        }
        i++;
    }    
    return p_dest;
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *dbg_value( t_deb_table *p_deb_table, unsigned int value )
{
	unsigned i = 0;

	while (( p_deb_table[i].p_string != NULL ) && ( p_deb_table[i].value != EOT ))
	{
		if ( p_deb_table[i].value == value )
			break;
		i++;
	}
    if ( NULL == p_deb_table[i].p_string )
        return "???";
	return p_deb_table[i].p_string;
}

#if defined(USE_STATISTIC)

statistic_t g_blk_stat[N_LOCATIONS][N_STATISTIC_CHANS][2];

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ab_statistic_reset( stat_locations_t loc, int chan, int dir )
{
    int idx, i;

    if (( -1 >= ( int ) loc ) || ( loc >= N_LOCATIONS ))
    {
        DBG( DID_ERR, ( "ERROR: loc = %d"_LF_, loc ));
        ASSERT( 0 );
        return ;
    }
    
    if ( -1 >= chan || chan == 0xff )
        return ;
        
    idx = chan_get_idx( chan );
    if ( -1 >= idx || N_STATISTIC_CHANS <= idx )
    {
        ASSERT( 0 );
        return ;
    }
    g_blk_stat[loc][idx][dir].n_cochans = 0;     /* Anzahl verschiedener cochans */ 
    for ( i=0; i<10; i++ )
    {
        g_blk_stat[loc][idx][dir].cochans[i].chan = CHAN_NO;
        g_blk_stat[loc][idx][dir].cochans[i].n = 0;
        g_blk_stat[loc][idx][dir].cochans[i].power = 0;
    }
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ab_statistic_add_call( stat_locations_t loc, int chan, int dir, int cochan, short *p_data )
{
    int idx, i, n;

    idx = chan_get_idx( chan );
    if ( -1 >= idx || N_STATISTIC_CHANS <= idx )
    {
        /* ASSERT( 0 ); */
        return ;
    }
    if ( CHAN_NO == cochan )
    {
        /* ASSERT( 0 ); */
        return ;
    }
    /* ist der cochan noch nicht eingetragen -> eintragen */ 
    for ( i=0; i<g_blk_stat[loc][idx][dir].n_cochans; i++ )
    {
        if ( g_blk_stat[loc][idx][dir].cochans[i].chan == cochan )
            break;
    }
    if ( i == g_blk_stat[loc][idx][dir].n_cochans )
    {  /* not found */ 
        if ( 10 <= g_blk_stat[loc][idx][dir].n_cochans )
        {
            ASSERT( 0 );
            return ;
        }
        g_blk_stat[loc][idx][dir].cochans[g_blk_stat[loc][idx][dir].n_cochans].chan = cochan;
        i = g_blk_stat[loc][idx][dir].n_cochans;
        g_blk_stat[loc][idx][dir].n_cochans++;
    }
    g_blk_stat[loc][idx][dir].cochans[i].n++;
#if defined(STAT_POWER)
    if ( NULL != p_data )
    {
        n = 0;
        for ( i=0; i<UL_VOIP_TRANSFERSIZE/2; i+=POWER_STEP )
        {
            g_blk_stat[loc][idx][dir].cochans[i].power += *p_data * *p_data;
            p_data++;
            n++;
        }
        g_blk_stat[loc][idx][dir].cochans[i].power /= ( UL_VOIP_TRANSFERSIZE/2 /  n ) + 1; 
    }
    else 
        g_blk_stat[loc][idx][dir].cochans[i].power = 0;
#endif
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ab_statistic_print( unsigned chan_types )
{
    int idx = 0, dir, loc, i;
    char dbg_str[0x3ff], tmp[0x1ff];
    int f_found;

    while ( routing_table[idx].chan != -2 )
    {
        if ( 0 == ( chan_types & routing_table[idx].type ))
        {
            idx++;
            continue;
        }
        f_found = 0;
        for ( dir=0; dir<2; dir++ ) /* RX/TX */ 
        {
            for ( loc=0; loc<N_LOCATIONS; loc++ ) 
            {
                if ( 0 != g_blk_stat[loc][idx][dir].n_cochans )
                {
                    f_found = 1;
                    break;
                }
            }
        }
        if ( ! f_found )
        {
            idx++;
            continue ;
        }
        dbg_str[0] = '\x0';
        for ( dir=0; dir<2; dir++ ) /* RX/TX */ 
        {
            sprintf( tmp, "[%s: ", dir == _TX_ ? "TX" : "RX" );
            strcat( dbg_str, tmp );
            for ( loc=0; loc<N_LOCATIONS; loc++ ) 
            {
                if ( 0 == g_blk_stat[loc][idx][dir].n_cochans )
                    continue;
                sprintf( tmp, "(%s ", loc == L_BLK ? "BLK" : loc == L_UL ? "ULY" : "???" );
                strcat( dbg_str, tmp );
                for ( i=0; i<g_blk_stat[loc][idx][dir].n_cochans; i++ )
                {
                    sprintf( tmp, "0x%02X/%d", ( unsigned char ) g_blk_stat[loc][idx][dir].cochans[i].chan, g_blk_stat[loc][idx][dir].cochans[i].n );
                    strcat( dbg_str, tmp );
#if defined(STAT_POWER)
                    sprintf( tmp, "/(%10lu) ", g_blk_stat[loc][idx][dir].cochans[i].power );
                    strcat( dbg_str, tmp );
#endif
                    strcat( dbg_str, " " );
                }
                trim_right( dbg_str, " " );
                strcat( dbg_str, ") " );
                ab_statistic_reset( loc, routing_table[idx].chan, dir );
            }
            trim_right( dbg_str, " " );
            strcat( dbg_str, "] " );
        }
        trim_right( dbg_str, " " );
        DBG( DID_TRC, ( "[STAT] %#02X %s" _LF_,  
                    routing_table[idx].chan,
                    dbg_str ));
        idx++;
    }
}
#endif
#endif
#endif
