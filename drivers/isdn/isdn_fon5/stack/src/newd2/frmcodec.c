/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/frmcodec.c 1.6 2006/06/02 08:12:20Z strevisany Exp $

    $Id: frmcodec.c 1.6 2006/06/02 08:12:20Z strevisany Exp $

    $Log: frmcodec.c $
    Revision 1.6  2006/06/02 08:12:20Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.5  2005/07/11 12:01:04Z  strevisany
    Revision 1.4  2005/06/29 08:38:47Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:35Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/17 10:07:21Z  broesicke
    kein printk
    Revision 1.1  2005/03/17 09:49:29Z  broesicke
    Initial revision
    Revision 1.3  2005/03/17 09:09:32Z  broesicke
    Revision 1.2  2005/02/10 10:12:01Z  MPlein
    Neu von Bernd/Nils
    Revision 1.5  2004/12/22 07:47:45Z  broesicke
    LAPB
    Revision 1.4  2004/12/10 11:45:57Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.3  2004/11/26 09:40:31Z  broesicke
    Revision 1.2  2004/11/18 14:14:13Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.1  2004/11/18 08:21:47Z  broesicke
    Initial revision
    Revision 1.4  2004/11/08 13:06:40Z  broesicke
    CMD/RSP geändert (LOCAL_.../REMOTE_...)
    Revision 1.3  2004/06/03 10:49:17Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.2  2004/06/01 11:49:34Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.1  2004/05/24 08:36:03Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "frmcodec.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "d1_intf.h"
#if ISIMPL( UI_DATA_REQ )
#include "lme_tei.h"
#endif
#include "d2_error.h"
#include "d2_debug.h"

/*-------------------------------------------------------------------------------------*\
 * parsing of control field of incomming frame
 * returns length of ctrl field
\*-------------------------------------------------------------------------------------*/
DWORD ctrl_parser( BYTE *p_ctrl_field, DWORD len, s_frm_data *p_frm_data )
{
	DWORD type_id;	
    s_ctrl_data  *p_ctrl;

    p_ctrl = &p_frm_data->ctrl;

	p_ctrl->frm_type = FRM_TYPE_INVALID;
	p_ctrl->nr = INVALID;
	p_ctrl->ns = INVALID;
	p_ctrl->pf = INVALID;

    if ( len == 0 ) 
    {
        SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN );
        return 0;
    }    

    /* I frame */
    if (!( *p_ctrl_field & FRM_I_MASK ))
    {
        p_ctrl->frm_type = FRM_I;
        if ( len < 2 ) 
        {
            SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN );
            return 0;
        }
        p_ctrl->pf = ( DWORD ) ( *( p_ctrl_field + 1 )) & 0x01 ;
        p_ctrl->ns =  ( DWORD ) *p_ctrl_field  >> 1 & 0x7f; 
        p_ctrl->nr = ( DWORD )*( p_ctrl_field + 1 ) >> 1 & 0x7f;
        return 2;
    }

    /* S frame ? */
    type_id = ( DWORD ) *p_ctrl_field & FRM_S_MASK;
    switch ( type_id )
    {
    case FRM_RR:
    case FRM_RNR:
    case FRM_REJ:
        p_ctrl->frm_type = ( e_frm_types ) type_id;
        p_ctrl->pf = ( DWORD ) *( p_ctrl_field + 1 ) & 0x01;
        p_ctrl->nr = ( DWORD ) *( p_ctrl_field + 1 ) >> 1 & 0x7f;
        return 2;
    }

    /* U frame ? */
    type_id = ( DWORD ) *p_ctrl_field & FRM_U_MASK;
    switch ( type_id )
    {
    case FRM_SABME:
    case FRM_DM:
#if !defined(LAPB)
    case FRM_UI:
#endif
    case FRM_DISC:
    case FRM_UA:
#if ISIMPL( FRM_FRMR_RSP_RX )
    case FRM_FRMR:
#endif    
#if ISIMPL( FRM_XID )
    case FRM_XID:	 
#endif    
        p_ctrl->frm_type = ( e_frm_types ) type_id;
        p_ctrl->pf =  ( *p_ctrl_field & ( DWORD )~FRM_U_MASK ) >> 4;
        return 1;
    }
	return 0;
}
/*-------------------------------------------------------------------------------------*\
 * LAPD frame byte stream -> s_frm_data, s_frmr_info_data is prepared to handle FRMR
\*-------------------------------------------------------------------------------------*/
DWORD frm_parser( struct _kanal_transfer *p_transfer, s_frm_data *p_frm_data )
{
	BYTE *p_frm_offs;
    DWORD len;
	long ilen;
#if ISIMPL(FRM_FRMR_RSP_RX) 
	s_frmr_info_data *p_frmr_info_data;
#endif

	ASSERT( p_transfer && p_frm_data );

	/* init data to INVALID*/
	MEMSET( p_frm_data, 0xff, sizeof( s_frm_data ));
	p_frm_data->frm_error = FRM_ERR_VALID;
    p_frm_data->p_transfer = NULL;
#if ISIMPL(FRM_FRMR_RSP_RX) 
	MEMSET( &p_frm_data->frmr_info_data, 0, sizeof( s_frmr_info_data ));
#endif
    p_frm_offs = &p_transfer->Data[0];
    len = p_transfer->Header.DataLength;
#if ISIMPL(FRM_FRMR_RSP_RX)
    p_frmr_info_data = &p_frm_data->frmr_info_data;
#endif

	if ( len < MIN_FRM_LEN )
	{
		TRACE_LAPD_EXCEPT(( "frame too short" ));
		SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN )
	    return p_frm_data->frm_error;
    }
	/* LAPB: 1 byte addr., LAPD: 2 bytes of address SAPI/TEI */
#if defined(LAPB)
	if ( ! ( *p_frm_offs & 0x01 ))
#else    
	if (( *p_frm_offs & 0x01 ) || (( *( p_frm_offs + 1 ) & 0x01 ) == 0 ))
#endif        
	{
		TRACE_LAPD_EXCEPT(( "Error in address field" ));
		SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_ADDR_LEN );
	}
#if !defined(LAPB)
	p_frm_data->sapi = (( DWORD ) *p_frm_offs ) >> 2 & 0x3fUL;
	p_frm_data->cr = ( *p_frm_offs++ & 0x02 ) ? 1 : 0;			/* C/R flag */
#else
	p_frm_data->sapi = S_SAPI; 
	p_frm_data->cr = 0;
#endif    

	p_frm_data->tei = (( DWORD ) *p_frm_offs++ ) >> 1 & 0x7fUL;

	if ( p_frm_data->sapi != M_SAPI && p_frm_data->sapi != S_SAPI && p_frm_data->sapi != P_SAPI )
	{
		TRACE_LAPD_EXCEPT(( "Invalid SAPI" ));
		SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_SAPI );
	}

    /* control field */ 
	ilen = ctrl_parser( p_frm_offs, len - ADDR_FIELD_LEN, p_frm_data );

    if ( p_frm_data->ctrl.frm_type == FRM_TYPE_INVALID )
    {
        TRACE_LAPD_EXCEPT(( "Error in control field" ));
        SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_TYPE_INVALID )
    }
    if ( IS_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN ))
    {
        TRACE_LAPD_EXCEPT(( "Error in control field length" ));
        return p_frm_data->frm_error;
    }
	p_frm_offs += ilen;
    ilen = len - ADDR_FIELD_LEN - ilen; 

    /* check remaining length of frame */
    if (( p_frm_data->ctrl.frm_type != FRM_I ) 
#if !defined(LAPB)
        && ( p_frm_data->ctrl.frm_type != FRM_UI )  
#endif
#if ISIMPL( FRM_FRMR_RSP_RX )
        && ( p_frm_data->ctrl.frm_type != FRM_FRMR )  
#endif    
#if ISIMPL( FRM_XID )
        && ( p_frm_data->ctrl.frm_type != FRM_XID )  
#endif    
        && ( p_frm_data->ctrl.frm_type != FRM_TYPE_INVALID ))
    {
        if ( ilen > 0 )
        {
            SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN );
            return p_frm_data->frm_error;
        }
    }
    
    TRACE_X75_FRM( "IN", p_frm_data, p_transfer->Data, p_transfer->Header.DataLength );

    /* keep pointer to transfer buffer in order to transfer data to and release buffer in D3 */
    if (( p_frm_data->ctrl.frm_type == FRM_I )
#if !defined(LAPB)
            || ( p_frm_data->ctrl.frm_type == FRM_UI )  
#endif
       )
    { 
        p_frm_data->p_transfer = p_transfer;
        /* remove frame header from transfer struct -> only DATA remains */
        if ( ilen > 0 )
        {
            p_frm_data->p_transfer->Header.DataLength = ( unsigned short ) ilen;
            memcpy( p_frm_data->p_transfer->Data, 
                    &p_frm_data->p_transfer->Data[len - ilen],
                    ( unsigned short ) ilen );
        }
        else
        {
            p_frm_data->p_transfer->Header.DataLength = 0;
        }

    }            

#if ISIMPL( FRM_FRMR_RSP_RX )
	/* store control field of frame for later FRMR  */
	p_frm_offs = p_transfer->Data + ADDR_FIELD_LEN;

	p_frmr_info_data->ctrl[0] = *p_frm_offs++;
	/* if U frame only one byte ctrl */
	if ( p_frm_data->ctrl.frm_type >= FRM_SABME && p_frm_data->ctrl.frm_type < FRM_TYPE_INVALID )
		p_frmr_info_data->ctrl[1] = 0;
	else
		p_frmr_info_data->ctrl[1] = *p_frm_offs++;
	
	p_frmr_info_data->cr = p_frm_data->cr;

	/* invalid control field */
	if ( p_frm_data->ctrl.frm_type >= FRM_TYPE_INVALID )
		p_frmr_info_data->w = 1;
#endif

	/* check length of frame */
	switch ( p_frm_data->ctrl.frm_type )
	{
	case FRM_I:
#if !defined(LAPB)
	case FRM_UI:
#endif
        ASSERT( p_frm_data->p_transfer != NULL );
		if ( p_frm_data->p_transfer->Header.DataLength > N201 )
		{
			SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_N201 )
#if ISIMPL( FRM_FRMR_RSP_RX )
			p_frmr_info_data->y = 1;
#endif            
		}
		if ( p_frm_data->p_transfer->Header.DataLength == 0 )
        {
            SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_MISSING_INFO )
#if ISIMPL( FRM_FRMR_RSP_RX )
            p_frmr_info_data->y = 1;
#endif            
        }
        break;
	case FRM_RR:
	case FRM_RNR:
	case FRM_REJ:
    case FRM_SABME:
    case FRM_DM:
    case FRM_DISC:
    case FRM_UA:
		/* info not allowed */
		if ( p_frm_data->p_transfer != NULL )
		{
			SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_ILLEGAL_INFO )
#if ISIMPL( FRM_FRMR_RSP_RX )
			p_frmr_info_data->w = 1;
			p_frmr_info_data->x = 1;
#endif            
		}
		break;
#if ISIMPL( FRM_FRMR_RSP_RX )
	case FRM_FRMR:
		if ( p_frm_data->p_transfer->Header.DataLength != 5 )
		{
			SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN )
			p_frmr_info_data->w = 1;
			p_frmr_info_data->x = 1;
		}
		break;
#endif            
	default:
		break;
	}
    /* check C/R bit */
    switch ( p_frm_data->ctrl.frm_type )
    {
    case FRM_I:
#if !defined(LAPB)
    case FRM_UI:
#endif
    case FRM_SABME:
    case FRM_DISC:
#if !defined(LAPB)
        if ( p_frm_data->cr != REMOTE_CMD )
        {
           TRACE_LAPD_EXCEPT(( "invalid C/R"  ));
           SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_CR );
        }   
#else
        if ( p_frm_data->tei != LOCAL_ADDR )
        {
           TRACE_LAPD_EXCEPT(( "invalid C/R"  ));
           SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_CR );
        }   
        p_frm_data->cr = REMOTE_CMD; 
#endif
        break;
    case FRM_UA:
    case FRM_DM:
#if !defined(LAPB)
        if ( p_frm_data->cr != REMOTE_RSP ) 
        {
           TRACE_LAPD_EXCEPT(( "invalid C/R"  ));
           SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_CR );
        }   
#else
        if ( p_frm_data->tei != REMOTE_ADDR )
        {
           TRACE_LAPD_EXCEPT(( "invalid C/R"  ));
           SET_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_CR );
        }   
        p_frm_data->cr = REMOTE_RSP; 
#endif
        break;
   default:
        /* frames could be commands or responses */ 
#if defined(LAPB)
        if ( p_frm_data->tei == LOCAL_ADDR )
            p_frm_data->cr = REMOTE_CMD; 
        else
            p_frm_data->cr = REMOTE_RSP; 
#endif        
        break;
    }
    return p_frm_data->frm_error;
}

/*-------------------------------------------------------------------------------------*\
 * coding of control element of X75 frame from frame data struct
 * returns length of buffer, including flags	
\*-------------------------------------------------------------------------------------*/
INLINE DWORD ctrl_coder( BYTE *p_ctrl, s_ctrl_data *p_ctrl_data )
{
	BYTE *p_buf_ptr;
	BYTE octett;
	DWORD len = 0;

	p_buf_ptr = p_ctrl;
	switch ( p_ctrl_data->frm_type )
	{
	case FRM_I:
			ASSERT( p_ctrl_data->ns != INVALID );
			octett = ( BYTE ) p_ctrl_data->ns;
			octett <<= 1;
			octett &= ~FRM_I_MASK;
			*p_buf_ptr++ = octett;
			ASSERT( p_ctrl_data->nr != INVALID );
			octett = ( BYTE ) p_ctrl_data->nr;
			octett <<= 1;
			octett &= ~FRM_I_MASK;
			ASSERT( p_ctrl_data->pf != INVALID );
			octett |= ( BYTE ) p_ctrl_data->pf;
			*p_buf_ptr = octett;
			len = 2;
		break;
	case FRM_RR:
	case FRM_RNR:
	case FRM_REJ:
		*p_buf_ptr++ = ( BYTE ) p_ctrl_data->frm_type;
		octett = 0;
		ASSERT( p_ctrl_data->nr != INVALID );
		octett |= ( BYTE ) ( p_ctrl_data->nr << 1 ) & 0xff ;
		octett |= ( BYTE ) p_ctrl_data->pf;
		*p_buf_ptr = octett;
		len = 2;
		break;
	case FRM_SABME:
	case FRM_DM:
#if !defined(LAPB)
	case FRM_UI:
#endif
	case FRM_DISC:
	case FRM_UA:
#if defined(LAPB)
#if ISIMPL( FRM_FRMR_RSP_TX )
	case FRM_FRMR:
#endif    
#endif
#if ISIMPL( FRM_XID )
	case FRM_XID:
#endif    
		octett = 0;
		octett |= p_ctrl_data->frm_type;
		ASSERT( p_ctrl_data->pf != INVALID );
		octett |= ( BYTE )  ( p_ctrl_data->pf << 4 ) & 0xff;
		*p_buf_ptr++ = octett;
		len = 1;
		break;
	default:
		ASSERT( FALSE );
		break;
	}
	return len;
}
/*-------------------------------------------------------------------------------------*\
 * description: creates frame stream from frame data struct
 * parameter:   
 * return:		lenght of frame
\*-------------------------------------------------------------------------------------*/
DWORD frm_coder( BYTE *p_buf, s_frm_data *p_frm_data )
{
	BYTE *p_buf_ptr;
	DWORD len = 0, frm_len = 0;
	BYTE octett;

	ASSERT( p_frm_data != NULL );

    p_buf_ptr = p_buf;

	/* 2 bytes address */
#if !defined(LAPB)    
	octett = 0;
	octett |= ( BYTE )(( p_frm_data->sapi << 2 ) & 0xff );
	octett &= ~0x03;
	octett |= p_frm_data->cr << 1;
	*p_buf_ptr++ = octett;
#endif    
	octett = 0;
#if defined(LAPB)
    if ( p_frm_data->cr == LOCAL_CMD )
    	octett |= ( BYTE )(( REMOTE_ADDR << 1 ) & 0xff );
    else
    	octett |= ( BYTE )(( LOCAL_ADDR << 1 ) & 0xff );
#else    
	octett |= ( BYTE )(( p_frm_data->tei << 1 ) & 0xff );
#endif    
	octett |= 0x01;
	*p_buf_ptr++ = octett;

	/* 1-2 bytes of control field */
	len = ctrl_coder( p_buf_ptr, &p_frm_data->ctrl );
	ASSERT( len == 1  || len == 2 );
	p_buf_ptr += len;
	frm_len = 2 + len;

	return frm_len;
}
#if defined(LAPB)
#if ISIMPL( FRM_FRMR_RSP_TX )
/*-------------------------------------------------------------------------------------*\
 * description: coding of FRMR info field
 * parameter:   
 * return:		len of info field
\*-------------------------------------------------------------------------------------*/
DWORD frmr_info_coder( BYTE *p_buf, s_frmr_info_data *p_frmr_info_data )
{
	BYTE *p_buf_ptr;
	BYTE octett = 0;

	ASSERT( p_buf != NULL );
	ASSERT( p_frmr_info_data != NULL );

	p_buf_ptr = p_buf;

	*p_buf_ptr++ = p_frmr_info_data->ctrl[0];   /* first octett of ctrl field */
	*p_buf_ptr++ = p_frmr_info_data->ctrl[1];

	*p_buf_ptr++ = ( BYTE ) ( p_frmr_info_data->vs << 1 & ~0xff01 );
	*p_buf_ptr	 = ( BYTE ) ( p_frmr_info_data->vr << 1 & ~0xff01 );
	*p_buf_ptr++ |=  ( BYTE ) p_frmr_info_data->cr;

	octett = ( BYTE )  ( p_frmr_info_data->w & 0x0001 );
	octett |= ( BYTE ) p_frmr_info_data->x << 1;
	octett |= ( BYTE ) p_frmr_info_data->y << 2;
	octett |= ( BYTE ) p_frmr_info_data->z << 3;
	*p_buf_ptr = octett;

	return 5;
}
#endif
#endif
#if ISIMPL( UI_DATA_REQ )
/*-------------------------------------------------------------------------------------*\
 * independend of any d2n
\*-------------------------------------------------------------------------------------*/
void broadcast_UI( ctrlr_mgmt_t *p_ctrlr, struct _kanal_transfer *p_transf )
{
	s_frm_data frm_data;

    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return (void) 0;
    }
    ASSERT( p_transf != NULL );

	frm_data.sapi = S_SAPI;
	frm_data.tei = TEI_BROADCAST;
	frm_data.cr = LOCAL_CMD;
	frm_data.ctrl.frm_type = FRM_UI;
	frm_data.ctrl.nr = INVALID;
	frm_data.ctrl.ns = INVALID;
	frm_data.ctrl.pf = 0;
    frm_data.p_transfer = p_transf;
	frm_data.frm_error = FRM_ERR_VALID;

	send_frm_data( p_ctrlr, &frm_data );
}
#endif
