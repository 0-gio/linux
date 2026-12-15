/*-------------------------------------------------------------------------------------*\
 * debug for delic device
\*-------------------------------------------------------------------------------------*/

#include <linux/kernel.h>
#include "blk_priv.h"
#include "blk.h"

#include "delic.h"

#if !defined(NDEBUG) || defined(PROCFS_PRINT_IOM_2000_STAT)
#include "delic_queue.h"
#include "delic_vip.h"
#include "delic_hdlc.h"
#include "blk_gen.h"

#include "delic_debug.h"

#define SNPRINTF(s,n,f,l...)	snprintf (s, n, f, ##l)

#define DBG_ENTRY( val ) { val, #val }
dbg_table_t g_dbg_table_cmds[] = 
{
    DBG_ENTRY( NO_CMD_IND ),
    DBG_ENTRY( CMD_START_BOOT ),
    DBG_ENTRY( CMD_WRITE_PROGRAM_MEMORY ),
    DBG_ENTRY( CMD_WRITE_DATA_MEMORY ),
    DBG_ENTRY( CMD_FINISH_BOOT ),
    DBG_ENTRY( CMD_WRITE_REGISTER ),
    DBG_ENTRY( CMD_READ_REGISTER ),
    DBG_ENTRY( CMD_IOM_2000_REFERENCE_CHANNEL_SELECT ),
    DBG_ENTRY( CMD_IOM_2000_DELAY_MEASUREMENT ),
    DBG_ENTRY( CMD_IOM_2000_VIP_CHANNEL_CONFIGURATION ),
    DBG_ENTRY( CMD_FINISH_INITIALIZATION ),
    DBG_ENTRY( CMD_IOM2_WRITE_CI_VALUE ),
    DBG_ENTRY( CMD_IOM2_SEARCH_ON ),
    DBG_ENTRY( CMD_IOM2_SEARCH_RESET ),
    DBG_ENTRY( CMD_IOM2_MONITOR_RESET ),
    DBG_ENTRY( CMD_IOM2_TRANSMIT_CONTINUOUS ),
    DBG_ENTRY( CMD_IOM2_TRANSMIT ),
    DBG_ENTRY( CMD_IOM2_TRANSMIT_RECEIVE_RECEIVE_ONLY ),
    DBG_ENTRY( CMD_IOM2000_WRITE_CI_VALUE ),
    DBG_ENTRY( CMD_HDLC_RESET ),
    DBG_ENTRY( CMD_HDLC_TRANSMIT ),
    DBG_ENTRY( CMD_HDLC_TRANSMIT_CONTINUOUS ),
    DBG_ENTRY( CMD_HDLC_ACTIVATION_DEACTIVATION ),
    DBG_ENTRY( CMD_GHDLC_TRANSMIT ),
    DBG_ENTRY( CMD_GHDLC_TRANSMIT_CONTINUOUS ),
    DBG_ENTRY( CMD_GHDLC_ADDRESS_SELECTION ),
    DBG_ENTRY( CMD_GHDLC_MODE_SELECTION ),
    DBG_ENTRY( CMD_MULTIPOINT_SETUP ),
    DBG_ENTRY( CMD_MULTIPOINT_SUBSCRIBER_CONNECT ),
    DBG_ENTRY( CMD_MULTIPOINT_ID_CHANGE ),
    DBG_ENTRY( CMD_MULTI_SWITCH_CONNECT ),
    DBG_ENTRY( CMD_MULTI_SWITCH_DISCONNECT ),
    DBG_ENTRY( CMD_CONNECT ),
    DBG_ENTRY( CMD_DISCONNECT ),
    DBG_ENTRY( CMD_CONNECT_WITH_ATTENUATION ),
    DBG_ENTRY( CMD_DISCONNECT_WITH_ATTENUATION ),
    DBG_ENTRY( CMD_LAW_SETTING_SWITCH_WITH_ATTENUATION ),
    DBG_ENTRY( CMD_PB_TONE_GENERATION ),
    DBG_ENTRY( CMD_PB_START_TONE_DETECTION ),
    DBG_ENTRY( CMD_PB_RESET_TONE_DETECTION ),
    DBG_ENTRY( CMD_PB_DTMF_GENERATION ),
    DBG_ENTRY( CMD_PB_DTMF_DETECTION ),
    DBG_ENTRY( CMD_PB_MUSIC_ON_HOLD ),
    DBG_ENTRY( CMD_CONF_SETUP ),
    DBG_ENTRY( CMD_CONF_SUBSCRIBER_CONNECT ),
    DBG_ENTRY( CMD_CONF_ID_CHANGE ),
    DBG_ENTRY( CMD_CONF_SETTING ),
    DBG_ENTRY( EOT )
};

dbg_table_t g_dbg_table_inds[] = 
{
    DBG_ENTRY( NO_CMD_IND ),
    DBG_ENTRY( IND_START_LOADING_PROGRAM_RAM ),
    DBG_ENTRY( IND_START_LOADING_DATA_RAM ),
    DBG_ENTRY( IND_ERROR ),
    DBG_ENTRY( IND_FIRMWARE_VERSION ),
    DBG_ENTRY( IND_READ_REGISTER ),
    DBG_ENTRY( IND_QUEUE_OVERFLOW ),
    DBG_ENTRY( IND_COMMAND_ERROR ),
    DBG_ENTRY( IND_IOM_2000_DELAY ),
    DBG_ENTRY( IND_FINISH_VIP_CHANNEL_CONFIGURATION ),
    DBG_ENTRY( IND_IOM2_CHANGE_DETECTED ),
    DBG_ENTRY( IND_IOM2_TRANSFER_READY ),
    DBG_ENTRY( IND_IOM2_RECEIVE_CONTINUOUS ),
    DBG_ENTRY( IND_IOM2_RECEIVE ),
    DBG_ENTRY( IND_IOM2_TRANSMIT_ABORT ),
    DBG_ENTRY( IND_IOM2_MONITOR_ACTIVE ),
    DBG_ENTRY( IND_IOM2000_CHANGE_DETECTED ),
    DBG_ENTRY( IND_HDLC_ERROR ),
    DBG_ENTRY( IND_HDLC_TRANSMIT_READY ),
    DBG_ENTRY( IND_HDLC_RECEIVE ),
    DBG_ENTRY( IND_HDLC_RECEIVE_CONTINUOUS ),
    DBG_ENTRY( IND_GHDLC_RECEIVE ),
    DBG_ENTRY( IND_GHDLC_RECEIVE_CONTINUOUS ),
    DBG_ENTRY( IND_GHDLC_TRANSMIT_READY ),
    DBG_ENTRY( IND_GHDLC_ERROR ),
    DBG_ENTRY( IND_GHDLC_FATAL_ERROR ),
    DBG_ENTRY( IND_PB_TONE_DETECT ),
    DBG_ENTRY( IND_PB_DTMF_TONE_START_DETECT ),
    DBG_ENTRY( IND_PB_DTMF_TONE_END_DETECT ),
    DBG_ENTRY( IND_PB_NO_DELIC_PB_CHIP_DETECT ),
    DBG_ENTRY( IND_CONF_OVERFLOW_INDICATION ),
    DBG_ENTRY( EOT )
};

dbg_table_t g_dbg_table_error_ind[] = 
{
    DBG_ENTRY( WRONG_COMMAND_ERROR ),
    DBG_ENTRY( DATA_VERIFICATION_FAILURE ), 
    DBG_ENTRY( INCORRECT_AMOUNT_OF_DATA ),   
    { EOT, "???" } 
};

dbg_table_t g_dbg_table_fw_version[] = 
{
    DBG_ENTRY( DELIC_VERSION_2_x ),
    DBG_ENTRY( DELIC_VERSION_2_3 ),
    DBG_ENTRY( DELIC_VERSION_3_1 ),
    { EOT, "???" }
}; 
#undef DBG_ENTRY
dbg_table_t g_dbg_vchn_event[] = 
{
    { CI_INVALID, "CI_INVALID" },

#define DBG_ENTRY( val ) { CI_LT_S_##val, #val }

    DBG_ENTRY( CMD_DR     ),
    DBG_ENTRY( CMD_RES    ),
    DBG_ENTRY( CMD_TM1    ),
    DBG_ENTRY( CMD_TM2    ),
    DBG_ENTRY( CMD_AR     ),
    DBG_ENTRY( CMD_DC     ),
    DBG_ENTRY( IND_TIM    ),
    DBG_ENTRY( IND_RSY    ),
    DBG_ENTRY( IND_AR     ),
    DBG_ENTRY( IND_CVR    ),
    DBG_ENTRY( IND_AI     ),	
    DBG_ENTRY( IND_DI     ),	
    
#undef DBG_ENTRY
#define DBG_ENTRY( val ) { CI_LT_T_##val, #val }
    
    DBG_ENTRY( CMD_TIM    ), 
    DBG_ENTRY( CMD_RES    ), 
    DBG_ENTRY( CMD_TM1    ), 
    DBG_ENTRY( CMD_TM2    ), 
    DBG_ENTRY( CMD_AR8    ), 
    DBG_ENTRY( CMD_AR10   ),
    DBG_ENTRY( CMD_ARL    ), 
    DBG_ENTRY( CMD_DI     ),	
    DBG_ENTRY( IND_DR 	  ),
    DBG_ENTRY( IND_RES    ),
    DBG_ENTRY( IND_TM1    ),
    DBG_ENTRY( IND_SLIP   ),
    DBG_ENTRY( IND_RSY    ),
    DBG_ENTRY( IND_PU 	  ),
    DBG_ENTRY( IND_AR 	  ),
    DBG_ENTRY( IND_ARL    ),
    DBG_ENTRY( IND_CVR    ),
    DBG_ENTRY( IND_AIL    ),
    DBG_ENTRY( IND_AI8    ),
    DBG_ENTRY( IND_AI10   ),
    DBG_ENTRY( IND_DC 	  ),

#undef DBG_ENTRY
#define DBG_ENTRY( val ) { val, #val }
                                  
    DBG_ENTRY( E_SEND_VCHN_CONFIG ),
    DBG_ENTRY( E_FINISH_VCHN_CONFIG ),
    DBG_ENTRY( E_DEACT_REQ  ),
    DBG_ENTRY( E_ACT_REQ ),
    DBG_ENTRY( E_NONE ),
    DBG_ENTRY( E_SEND_DST_CMD ),
    DBG_ENTRY( E_VIP_EXT_LOOP ),
    DBG_ENTRY( E_RESET ),
    DBG_ENTRY( E_TM_1 ), 
    DBG_ENTRY( E_TM_2 ), 
#undef DBG_ENTRY
    { EOT, "???" }
};

dbg_table_t g_dbg_vchn_states[] = 
{
    { VCHN_S_INVALID, "INVALID" },

#define DBG_ENTRY( val ) { VCHN_S_LT_S_##val, #val }
                                  
    DBG_ENTRY( INITIAL ),
    DBG_ENTRY( CONFIGURED               ),
    DBG_ENTRY( RESET                    ),
    DBG_ENTRY( DEACTIVATED              ),
    DBG_ENTRY( ACTIVATED                ),
    DBG_ENTRY( LOST_FRAMING             ),
    DBG_ENTRY( PENDING_ACTIVATION       ),
    DBG_ENTRY( PENDING_DEACTIVATION     ),
    DBG_ENTRY( WAIT_FOR_NOT_DR          ),
    DBG_ENTRY( TEST_MODE_1              ),
    DBG_ENTRY( TEST_MODE_2              ),

#undef DBG_ENTRY
#define DBG_ENTRY( val ) { VCHN_S_LT_T_##val, #val }
                                  
    DBG_ENTRY( INITIAL                 ),       /* goes to VCHN_S_LT_T_RESET after finish channel configuration */ 
    DBG_ENTRY( RESET                   ),
    DBG_ENTRY( CONFIGURED              ),
    DBG_ENTRY( POWER_DOWN              ),
    DBG_ENTRY( POWER_UP                ),
    DBG_ENTRY( PENDING_ACTIVATION      ),
    DBG_ENTRY( PENDING_DEACTIVATION    ),
    DBG_ENTRY( UNSYNCHRONIZED          ),
    DBG_ENTRY( SYNCHRONIZED            ),
    DBG_ENTRY( ACTIVATED               ),
    DBG_ENTRY( LOST_FRAMING            ),
    DBG_ENTRY( TEST_MODE_1             ),
    DBG_ENTRY( TEST_MODE_2             ),
#undef DBG_ENTRY
    { EOT, "???" }                     
};

dbg_table_t g_dbg_substates[] = 
{
#define DBG_ENTRY( val ) { VCHN_SUBS_##val, #val }
    DBG_ENTRY( NO                     ),
    DBG_ENTRY( TIM                    ),
    DBG_ENTRY( AR                     ),
    DBG_ENTRY( RESET                  ),
    DBG_ENTRY( TEST_MODE_1            ),
    DBG_ENTRY( TEST_MODE_2            ),
    DBG_ENTRY( PENDING_DEACTIVATION   ),
#undef DBG_ENTRY
    { EOT, "???" },
};

dbg_table_t g_dbg_chn_modes[] = 
{
#define DBG_ENTRY( val ) { CTRLR_MODE_##val, #val }
    DBG_ENTRY( UNUSED  ),
    DBG_ENTRY( UPN     ),
    DBG_ENTRY( LT_T    ),
    DBG_ENTRY( LT_S_PP ),
    DBG_ENTRY( LT_S_SP ),
    DBG_ENTRY( PCM     ),  
#undef DBG_ENTRY
    { EOT, "???" }                     
};

dbg_table_t g_dbg_blk_states[] = 
{
#define DBG_ENTRY( val ) { BLK_CHN_S_##val, #val }
    DBG_ENTRY( INIT ),
    DBG_ENTRY( ACT_PEND ),
    DBG_ENTRY( ACTIVATED ),
    DBG_ENTRY( DEACT_PEND ),
    DBG_ENTRY( DEACTIVATED ),
#undef DBG_ENTRY
    { EOT, "???" }                     
};

dbg_table_t g_dbg_dtmf_chns[] = 
{
#define DBG_ENTRY( val ) { TEL_TONE_##val, #val }
    DBG_ENTRY( 425 ),
    DBG_ENTRY( 400 ),
    DBG_ENTRY( SPECIAL ),
    /* DBG_ENTRY( SILENCE ), */
    DBG_ENTRY( INVALID ),
#undef DBG_ENTRY
    { EOT, "???" }                     
};

dbg_table_t g_dbg_tccr_mode[] = 
{
#define DBG_ENTRY( val ) { TCCR_MODE_##val, #val }
    DBG_ENTRY( LT_S ),
    DBG_ENTRY( LT_T ),
    DBG_ENTRY( UPN ),
    DBG_ENTRY( DISABLED ),
#undef DBG_ENTRY
    { EOT, "???" }                     
} ;

dbg_table_t g_dbg_proto[] = 
{
#define DBG_ENTRY( val ) { BLK_PROTO_##val, #val }
    DBG_ENTRY( HDLC                  ),
    DBG_ENTRY( TRANSP_LINEAR         ),
    DBG_ENTRY( TRANSP_LINEAR16KHZ    ),
    DBG_ENTRY( TRANSP                ),
    DBG_ENTRY( TRANSP_PACKET         ),
    DBG_ENTRY( DIALTONE              ),
    DBG_ENTRY( ALERT_TONE            ),
    DBG_ENTRY( BUSY_TONE             ),
    DBG_ENTRY( FALLBACK_BUSY_TONE    ),
    DBG_ENTRY( CLIP_DETECT			 ),
    DBG_ENTRY( HOLDTONE              ),
    DBG_ENTRY( HOLD_ALERT_TONE       ),
    DBG_ENTRY( HOLDTONE_LINEAR       ),
    DBG_ENTRY( HOLD_ALERT_TONE_LINEAR),
#undef DBG_ENTRY
    { EOT, "???" }                     
} ;

/*-------------------------------------------------------------------------------------*\
 * returns pointer to first non whitespace char in p_src_str from left
\*-------------------------------------------------------------------------------------*/
char *trim_left( char *p_src_str, const char *p_whitespaces )
{
	unsigned i, j;

	if ( _ASSERT( p_src_str != NULL ))
        return NULL;
    if ( _ASSERT( p_whitespaces != NULL ))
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

	if ( _ASSERT( p_src_str != NULL ))
        return NULL;
	if ( _ASSERT( p_whitespaces != NULL ))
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

	if ( _ASSERT( p_src_str != NULL ))
        return ;
	if ( _ASSERT( p_whitespaces != NULL ))
        return ;
	
	p_tmp = trim_left( p_src_str, p_whitespaces );
	strcpy( p_src_str, p_tmp );

	p_tmp = trim_right( p_src_str, p_whitespaces );
	*p_tmp = '\0';

	return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *dbg_get_str( dbg_table_t *p_dbg_table, int val )
{
    int i = 0;

    if ( _ASSERT( NULL != p_dbg_table ))
        return "invalid table ...";
    
    while( EOT != p_dbg_table[i].val )
    {
        if ( val == p_dbg_table[i].val )
            return p_dbg_table[i].p_str;
        i++;
    }
    return "???";
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *get_mode_str( vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return "";

    if ( p_vchn->ticcmr.MOSEL == 0 )
    {
        if ( p_vchn->ticcmr.MODE == 1 )
            return "LT-T   " ;
        else if ( p_vchn->ticcmr.MODE == 3 )
            return "LT-S-PP" ;
        else if ( p_vchn->ticcmr.MODE == 7 )
            return "LT-S-SP" ;
        else 
            return "LT-T/S ???";
    }
    else if ( p_vchn->ticcmr.MOSEL == 1 )
        return "UPN        " ;
    else
        return "???" ;
}
#endif /* !defined(NDEBUG) || defined(PROCFS_PRINT_IOM_2000_STAT) */ 
#if !defined(NDEBUG)
#define N_MAX_MB_TRACE  0xff
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_dump_mb( char *text, mailbox_t *p_mb, int level )
{
    int i = 0;
    char dest[N_MAX_MB_TRACE];
    char wordstr[10], tmp[N_MB_DT_WORDS*7];
    dbg_table_t *p_dbg_table;

    if ( _ASSERT( NULL != p_mb ))
        return;
    if ( IS_CMD( p_mb->cmd ))
        p_dbg_table = g_dbg_table_cmds;
    else if ( IS_IND( p_mb->cmd ))
        p_dbg_table = g_dbg_table_inds;
    else
    {
        DBG( ERR, ( HEAD_F" invalid mailbox type in: %#x"_LF_, HEAD, p_mb->cmd ));
        return;
    }
#if 1
    tmp[0] = '\0';
    for ( i=0; i<p_mb->data.n; i++ )
    {
        sprintf( wordstr, "%04x ", p_mb->data.data[i] );
        strcat( tmp, wordstr );
    }
    tmp[strlen(tmp)] = '\0';

    SNPRINTF( dest, N_MAX_MB_TRACE-1, "%s (%#x) %#x (%s)", 
            dbg_get_str( p_dbg_table, p_mb->cmd ),
            ( unsigned char )( p_mb->cmd & 0xff ),
            ( unsigned short ) p_mb->gen_data,
            tmp );
#else
    SNPRINTF( dest, N_MAX_MB_TRACE-1, "%s (%#x), gen: %#x, n: %d", 
            dbg_get_str( p_dbg_table, p_mb->cmd ), 
            p_mb->cmd,
            p_mb->gen_data,
            p_mb->data.n );
#endif

    DBG( level, ( "{BLK} %s %s"_LF_, text == NULL ? "" : text, dest ));

    return;
}
/*-------------------------------------------------------------------------------------*\
 * traces the mailbox registers of DELIC: type == F_IND -> from OAK 
\*-------------------------------------------------------------------------------------*/
void dbg_dump_mailb( int type )
{
    volatile unsigned char *p_byte;
    const unsigned int *p_offs;
    char byte_string[0x10], string[0xff];
    
    const unsigned int offs_list_mp[] =  { 0x40, 0x41, 0x42, 0x43, 0x00, 0x01, 0x02, 0x03, 0 };
    const unsigned int offs_list_oak[] = { 0x60, 0x61, 0x62, 0x63, 0x20, 0x21, 0x22, 0x23, 0 };

    if ( type == F_IND )
        p_offs = offs_list_oak;
    else
        p_offs = offs_list_mp;

    string[0] = '\0';
    while ( *p_offs != 0 )
    {
        p_byte = (( volatile BYTE * ) ( g_isdn_base + *p_offs ));
        sprintf( byte_string, "%#x: 0x%02x | ", ( unsigned char ) ((( unsigned int ) p_byte ) & 0xff ), *p_byte );
        strcat( string, byte_string );
        p_offs++;
    }
    DBG( TRC, ( "{BLK} [%s] %s" _LF_, type == F_IND ? "FROM_OAK" : "FROM_MP", string ));
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_dump_vchn( int level, char *text, vchn_ctrl_t *p_vchn )
{
    if ( _ASSERT( NULL != p_vchn ))
        return;

    DBG( level, ( "{BLK %s} chn: %d mode: %s [%s|%s, dest: %s]"_LF_, \
                text == NULL ? "" : text,
                p_vchn->addr.chn,   \
                get_mode_str( p_vchn ), \
                dbg_get_str( g_dbg_vchn_states, p_vchn->state ),\
                dbg_get_str( g_dbg_substates, p_vchn->substate ),\
                dbg_get_str( g_dbg_vchn_states, p_vchn->dst_state )));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_dump_hchn( int level, hchn_ctrl_t *p_hchn )
{
    if ( _ASSERT( NULL != p_hchn ))
        return;

    DBG( level, ( "{BLK} [HDLC] chn: %d, state: %s, RX: %d, TX: %d"_LF_, \
        p_hchn->chn, \
        p_hchn->state == HDLC_INITIAL ? "INITIAL" : \
        p_hchn->state == HDLC_DEACTIVATED ? "DEACTIVATED" : \
        p_hchn->state == HDLC_ACTIVATED ? "ACTIVATED" : "XXX", \
        hbuf_is_free( &p_hchn->rx_buf ) ? 0 : hbuf_get_avail( &p_hchn->rx_buf ),
        hbuf_is_free( &p_hchn->tx_buf ) ? 0 : hbuf_get_avail( &p_hchn->tx_buf )));
}

/*-------------------------------------------------------------------------------------*\
 * Ausgabe von len Bytes in p_src als HEX "FF " nach p_dest
 * Anfügen von "..." falls unvollständig wegen dest_len < len * 3
 * return: Anzahl von geschriebenen Zeichen ohne '\0'
\*-------------------------------------------------------------------------------------*/
int dbg_print_hex_buf( char *p_dest, unsigned dest_len, const unsigned char *p_src, unsigned len )
{
	char hex_chars[] = "0123456789ABCDEF";
	unsigned i, _len;
	int j;

	if ( _ASSERT( p_dest != NULL && dest_len > 0 ))
        return 0;
    *p_dest = '\0'; 
	if ( _ASSERT( p_src != NULL ))
        return 0;
	if ( _ASSERT( dest_len > 3 ))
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
\*-------------------------------------------------------------------------------------*/
void dbg_dump_hdlc_buf( int level, char *text, hchn_ctrl_t *p_hchn, int dir )
{
    char dbg_line[160] = "";
    hdlc_buf_t *p_buf;
    unsigned n;

    if ( _ASSERT( NULL != p_hchn ))
        return ;

    if ( dir == _RX_ )
    {
        p_buf = &p_hchn->rx_buf;
        n = p_hchn->rx_buf.n_rx_tx;
    }
    else if ( dir == _TX_ )
    {
        p_buf = &p_hchn->tx_buf;
        n = p_hchn->tx_buf.n;
    }
    else
    {
        _ASSERT( 0 );
        return ;
    }
    
    dbg_print_hex_buf( dbg_line, 
            sizeof( dbg_line ) - 1, 
            p_buf->p_buf, 
            n );

    DBG( level, ( "{BLK: %s} " HDLC_HF "%s, %s" _LF_, 
                text == NULL ? "???" : text, 
                HDLC_H( p_hchn ), 
                dir == _RX_ ? "RX" : "TX", 
                dbg_line ));
}
/*-------------------------------------------------------------------------------------*\
 * conference 
\*-------------------------------------------------------------------------------------*/
void dbg_dump_conf( const char *str, int level, int ct_idx )
{
    int idx, i, n = 0; 
    char dbg_line[160] = "", *p_line = &dbg_line[0];
    int ct_available = 0, st_available = 0;

    if ( _ASSERT( ct_idx >= 0 && ct_idx < N_CONF ))
        return ;

    if ( NULL == str )
        str = "";

    idx = g_ct_mirror[ct_idx].first_st_idx;
    while ( idx != IDX_INVALID )
    {
        sprintf( p_line, "%d(%#x), ", idx, g_st_mirror[idx].chan ); 
        p_line += strlen( p_line );
        idx = g_st_mirror[idx].next_st_idx;
        n++;
    }
    /* remove last comma */ 
    if ( n )
        p_line[-2] = '\x0';

    i = 0;
    while ( i < N_CONF )
    {
        if ( IDX_INVALID == g_ct_mirror[i].first_st_idx )
            ct_available++;
        i++;
    }
    i = 0;
    while ( i < N_CONF_SUBSCR )
    {
        if ( NO_CHAN == g_st_mirror[i].chan )
            st_available++;
        i++;
    }

    DBG( level, ( "{BLK: %s} ( conf: %d, avail.: %d, subscr. avail.: %d), n: %d, subscr: %s" _LF_, 
                str, 
                ct_idx, ct_available, st_available,
                n, dbg_line ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void dbg_init( unsigned int level )
{
    BT_DebugLevel[DEBUG_ID_BLK][DEBUG_SUBID_BLK_MAIN] = level;
    DBG( ERR, ( "{BLK: %s} level set to %s" _LF_, __func__, level == TRC ? "TRC" : 
                                                            level == INF ? "INF" :
                                                            level == WRN ? "WRN" :
                                                            level == ERR ? "ERR" : "OFF" ));
}
#endif /* !defined(NDEBUG) */ 

