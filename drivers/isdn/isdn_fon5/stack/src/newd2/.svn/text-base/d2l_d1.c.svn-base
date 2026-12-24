/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l_d1.c 1.12 2006/10/16 11:25:23Z broesicke Exp $

    $Id: d2l_d1.c 1.12 2006/10/16 11:25:23Z broesicke Exp $

    $Log: d2l_d1.c $
    Revision 1.12  2006/10/16 11:25:23Z  broesicke
    Revision 1.11  2006/07/25 13:39:06Z  strevisany
    Revision 1.10  2006/06/07 11:14:27Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.9  2006/06/02 11:50:33Z  broesicke
    Revision 1.8  2006/06/02 08:12:16Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.7  2006/02/20 15:46:49Z  broesicke
    Transfer_Unlink wieder kompatibel mit dem "richtigen"
    Revision 1.6  2006/02/16 18:00:32Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.5  2005/06/29 08:38:44Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/06/21 13:53:44Z  strevisany
    Revision 1.3  2005/04/25 06:43:32Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/17 12:53:25Z  strevisany
    Revision 1.1  2005/03/17 09:49:25Z  broesicke
    Initial revision
    Revision 1.8  2005/03/17 09:09:32Z  broesicke
    Revision 1.7  2005/03/16 06:51:04Z  broesicke
    dtrace
    Revision 1.6  2005/03/12 19:37:10Z  strevisany
    Revision 1.5  2005/03/10 17:06:21Z  strevisany
    Revision 1.4  2005/03/08 16:55:10Z  strevisany
    Revision 1.3  2005/02/22 11:39:53Z  MPlein
    -HJO/MP: D2/D3-Trace
    Revision 1.2  2005/02/10 10:11:51Z  MPlein
    Neu von Bernd/Nils
    Revision 1.2  2004/12/22 07:47:42Z  broesicke
    LAPB
    Revision 1.1  2004/12/10 13:23:51Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "d2l_sysi.h"
#include "frmcodec.h"
#include "d2l.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "lme_tei.h"
#include "d2_error.h"

#include "lower.h"
#include "d2_debug.h"
#include "trace.h"
#include "e1.h"

#include "d1_intf.h"
#include "d2l_d1.h"
/*--- #include "d1_d2l.h" ---*/

#if defined(TRACE)
#include "manu.h"
#include "channel.h"
#endif

#if defined(ALADIN4)
#include "usb_prot.h"
#include "zugriff.h"
#include "transparent.h"
#endif

e_event_no get_frm_event( e_frm_types frm_type );

#if !defined(C_PASSIV)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CALLBACK d2l_ph_activate_ind( void )
{
    if ( NULL == gp_ctrlr )
        return ;
	gp_ctrlr->d1_activated = TRUE;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CALLBACK d2l_ph_deactivate_ind( void )
{
    if ( NULL == gp_ctrlr )
        return ;
	gp_ctrlr->d1_activated = FALSE;
    lm_reset_d2n( gp_ctrlr, REASON_D1_PROTO_ERR ); 
}
#endif  /* C_PASSIV */

#if defined(C_PASSIV)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_error_handler( BCHAN chan, unsigned int error __attribute__((unused)) )
{
    ASSERT( ChM_IsDChan( chan ));
    if ( ! ChM_IsDChan( chan ))
    {
        return;
    }
    DBG( DID_ERR, ( "ErrorHandler called by BLK: %d", error ));
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CALLBACK d2l_ph_data_ind( BCHAN BChan, unsigned char * Buffer, unsigned int Len)
{
#if defined(D2L_NT)
    struct _kanal_transfer *p_transfer = NULL;
    unsigned int Cnt = 0;

    if ( 0 > BChan )
    {
        ASSERT( 0 );
        return ;
    }
    ASSERT( ChM_IsDChan( BChan ));

#if defined(DO_DTRACE)
    TraceRxIRQ( BChan, Buffer, Len );
#endif    
    p_transfer = alloc_transfer_buf( );
    ASSERT( p_transfer != NULL );
    if ( p_transfer == NULL )
    {
        DBG( DID_ERR, ( "Transfer_Alloc failed!" ));
        D2L_SYSTEM_ERROR( ERR_MEMORY_ALLOCATION, 0, 0 );
        return;
    }
    p_transfer->Header.DataLength = Len;
    Cnt = 0;
    for (Cnt = 0; Cnt < Len; Cnt++)
    {
        p_transfer->Data[Cnt] = Buffer[Cnt];
    }
    p_transfer->Header.Kanal = BChan;
    lapd_hdlr( p_transfer );
    Transfer_Unlink( p_transfer );
#else
    ASSERT( 0 );
#endif
}

#else  /* C_PASSIV */

#if !defined(ALADIN4)
/*-------------------------------------------------------------------------------------*\
 * Ersatz für E1_ErrorHandler
\*-------------------------------------------------------------------------------------*/
void d2l_error_handler( unsigned int chan, unsigned int error )
{
    ASSERT( ChM_IsDChan( chan ));
    if ( ! ChM_IsDChan( chan ))
    {
        return;
    }
    DBG( DID_ERROR, ( "ErrorHandler called by BLK: %d", error ));
}

/*-------------------------------------------------------------------------------------*\
 * Ersatz für E1_RxData
\*-------------------------------------------------------------------------------------*/
void CALLBACK d2l_ph_data_ind( struct _kanal_transfer  *p_transfer )
{
    ASSERT( p_transfer != NULL );

    lapd_hdlr( p_transfer );
}
#else  /* !defined(ALADIN4) */

/*-------------------------------------------------------------------------------------*\
 * Ersatz für E1_RxData
\*-------------------------------------------------------------------------------------*/
void d2l_ph_data_ind( unsigned char *p_buf )
{
    unsigned short kennbyte;
    DWORD i;
    static struct _kanal_transfer *p_transfer = NULL;

    /* erste beiden Bytes sind ein 16 Bit Kennbyte (intel little endian) */
    /* ggf. drittes Byte ist Länge ab da folgen D-Kanal Ebene 2 Daten */
    /* to do: kennbyte auswerten (auf END/START/ERROR/ZERO_LENGTH) pruefen, */
    /* ggf. transfer buffer alloziieren oder Paket gleich verwerfen, */
    /* ggf. Paket zusammensammeln, Paket weiterverarbeiten */
    ASSERT( p_buf != NULL );

    TRACE_BUF( "d2l_ph_data_ind",DID_INF,p_buf,(unsigned int)(((unsigned int)*(p_buf+2)) + 3) );

    kennbyte = EXTRACT_WORD( p_buf );
    p_buf += 2;

    ASSERT(( kennbyte & KENNBYTE_TRANSPARENT ) == KENNBYTE_DKANAL );
    if(( kennbyte & KENNBYTE_TRANSPARENT ) != KENNBYTE_DKANAL )
    {
        DBG( DID_ERR, ( "d2l_data_ind: invalid kennbyte " ));
        return ;
    }

    if ( kennbyte & KENNBYTE_ERROR )
    {
        DBG( DID_ERR, ( "D1 data: ERROR" ));
        if ( p_transfer != NULL )
        {
            Transfer_Unlink( p_transfer );
            ASSERT( p_transfer->Header.Link == 0 );
            p_transfer = NULL;
        }
        return;
    }
    if ( kennbyte & KENNBYTE_START )
    {
        ASSERT( p_transfer == NULL );
        p_transfer = Transfer_Alloc( &DKanalTransferPool, NU_SUSPEND );
        ASSERT( p_transfer != NULL );
        if ( p_transfer == NULL )
        {
            DBG( DID_ERR, ( "Transfer_Alloc failed!" ));
            return;
        }
        p_transfer->Header.DataLength = 0;
    }
    else
    {
        ASSERT( p_transfer != NULL );
        if ( p_transfer == NULL )
        {
            DBG( DID_ERR, ( "invalid Transfer buffer" ));
            return;
        }
    }
    if ( ! ( kennbyte & KENNBYTE_ZERO_LENGTH ))
    {
        ASSERT( p_transfer != NULL );
        i = p_transfer->Header.DataLength;
        p_transfer->Header.DataLength += *p_buf++;
        while ( i < p_transfer->Header.DataLength )
        {
            p_transfer->Data[i++] = *p_buf++;
        }
    }
    if ( kennbyte & KENNBYTE_END )
    {
        ASSERT( p_transfer != NULL );
        ASSERT( gp_ctrlr != NULL );
        ASSERT( gp_ctrlr->BChan == 0x80 );
        p_transfer->Header.Kanal = gp_ctrlr->BChan;
        lapd_hdlr( p_transfer );
        Transfer_Unlink( p_transfer );
        ASSERT( p_transfer->Header.Link == 0 );
        p_transfer = NULL;
    }
    return;
}
#endif  /* !defined(ALADIN4) */
#endif  /* C_PASSIV */
