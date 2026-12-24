/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d1_intf.c 1.13 2006/10/16 11:25:18Z broesicke Exp $

    $Id: d1_intf.c 1.13 2006/10/16 11:25:18Z broesicke Exp $

    $Log: d1_intf.c $
    Revision 1.13  2006/10/16 11:25:18Z  broesicke
    Abgleich newd2, SVN vom 16.10.2006
    Revision 1.12  2006/06/07 11:14:27Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.11  2006/06/02 11:50:33Z  broesicke
    Revision 1.10  2006/06/02 08:44:40Z  strevisany
    Revision 1.9  2006/06/02 08:12:15Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.8  2006/02/20 15:46:49Z  broesicke
    Transfer_Unlink wieder kompatibel mit dem "richtigen"
    Revision 1.7  2006/02/16 18:00:32Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.6  2005/07/11 12:01:02Z  strevisany
    Revision 1.5  2005/06/29 08:38:42Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/04/25 06:43:31Z  strevisany
    - CR/LF abgeglichen
    Revision 1.3  2005/04/19 07:48:12Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.2  2005/03/18 11:33:24Z  broesicke
    TEI-REMOVE initial und bei invalid TEI
    Revision 1.1  2005/03/17 09:49:22Z  broesicke
    Initial revision
    Revision 1.5  2005/03/16 06:47:01Z  broesicke
    dtrace neu
    Revision 1.4  2005/03/04 15:15:27Z  MPlein
    -BR/MP: Debugs entfernt
    Revision 1.3  2005/02/22 11:39:52Z  MPlein
    -HJO/MP: D2/D3-Trace
    Revision 1.2  2005/02/10 10:11:50Z  MPlein
    Neu von Bernd/Nils
    Revision 1.25  2004/12/22 07:47:42Z  broesicke
    LAPB
    Revision 1.24  2004/12/22 07:33:28Z  broesicke
    Revision 1.23  2004/12/10 11:45:35Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.22  2004/11/26 09:40:30Z  broesicke
    Revision 1.21  2004/11/18 14:14:10Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.20  2004/11/18 07:15:02Z  broesicke
    Revision 1.19  2004/11/05 10:29:30Z  broesicke
    Revision 1.18  2004/10/29 16:58:04Z  strevisany
    Revision 1.17  2004/10/29 09:26:26Z  broesicke
    network side, TEI verify
    Revision 1.16  2004/10/01 11:36:25Z  broesicke
    Revision 1.15  2004/09/15 09:25:13Z  broesicke
    Revision 1.14  2004/09/01 08:27:19Z  broesicke
    Revision 1.13  2004/07/23 08:56:27Z  broesicke
    Revision 1.12  2004/06/15 17:24:02Z  mbahr
    Revision 1.11  2004/06/14 13:27:11Z  ugillieron
    Revision 1.10  2004/06/07 11:32:50Z  broesicke
    Revision 1.9  2004/06/03 10:49:16Z  broesicke
    angpasst an struct _kanal_transfer *
    Revision 1.8  2004/06/02 07:44:15Z  broesicke
    Revision 1.7  2004/06/01 12:22:37Z  broesicke
    Revision 1.6  2004/06/01 11:49:32Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.5  2004/05/28 12:30:49Z  broesicke
    Revision 1.4  2004/05/27 13:29:56Z  broesicke
    Revision 1.3  2004/05/27 12:52:14Z  broesicke
    Revision 1.2  2004/05/25 11:49:25Z  broesicke
    Revision 1.1  2004/05/24 08:35:57Z  broesicke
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
#if !defined(LAPB)
#include "lme_tei.h"
#endif
#include "d2l.h"
#include "d2_error.h"
#include "d2l_sysi.h"

#include "lower.h"
#include "d2_debug.h"
#include "trace.h"
#include "e1.h"

#include "d1_intf.h"

#if defined(TRACE)
#include "manu.h"
#include "channel.h"
#endif

e_event_no get_frm_event( e_frm_types frm_type );
BOOL tei_discard( ctrlr_mgmt_t *p_ctrlr, BYTE tei );

/*-------------------------------------------------------------------------------------*\
 * extern aus block_tx.c
\*-------------------------------------------------------------------------------------*/
#if !defined(C_PASSIV)
int D1_TxData( struct _kanal_transfer *p_transfer );
#else
int D1_TxData( BCHAN BChan, struct _kanal_transfer *p_transfer );
#endif
void D1_Close(BCHAN BChan);
unsigned int D1_Open(BCHAN BChan);

/*-------------------------------------------------------------------------------------*\
 * code msg -> send msg
\*-------------------------------------------------------------------------------------*/
BOOL send_frm_data( ctrlr_mgmt_t *p_ctrlr, s_frm_data *p_frm_data )
{
#if !defined(C_PASSIV)
    DWORD  clock_v;
#endif
    DWORD  len;

    ASSERT( p_frm_data != NULL );
    ASSERT( p_frm_data->p_transfer != NULL );

    len = frm_coder( p_frm_data->p_transfer->Data, p_frm_data );
#if !defined(NDEBUG)
    if ( p_frm_data->ctrl.frm_type == FRM_I )
    {
        ASSERT( len == 4 );
        if ( len != 4 )
            return FALSE;
    }
#if !defined(LAPB)
    else if ( p_frm_data->ctrl.frm_type == FRM_UI )
    {
        ASSERT( len == 3 );
        if ( len != 3 )
            return FALSE;
    }
#endif
#endif

    TRACE_X75_FRM( "OUT", p_frm_data, p_frm_data->p_transfer->Data, p_frm_data->p_transfer->Header.DataLength );

    D1_Open( p_ctrlr->BChan );
#if !defined(C_PASSIV)
    /*--- wait until D1 is active, after 5 s -> Timeout ---*/
    clock_v = CA_MSEC();
    while ( ! p_ctrlr->d1_activated )
    {
        SCHED_WAIT( 1 );
        if ( CA_MSEC() - clock_v > 5000 )
        {
            D1_Close( p_ctrlr->BChan );
            D2L_SYSTEM_ERROR( ERR_PH_LAYER_RESOURCE, 0, 0 ); /* release_ind und d2n-reset */
            if ( p_frm_data->p_transfer != NULL )
            {
                Transfer_Unlink( p_frm_data->p_transfer );
                p_frm_data->p_transfer = NULL;
            }
            return FALSE;
        }
    };
    assert(p_frm_data);
    assert(p_frm_data->p_transfer );
#endif
#if !defined(C_PASSIV)
#if defined(DO_DTRACE)
	{
    	E1_TXDATA IrqTxInfo;
    	/* Trace mit alter Schnittstelle - Anfang */
    	memset(&IrqTxInfo, 0, sizeof(IrqTxInfo));
    	IrqTxInfo[0].Bufferlen = p_frm_data->p_transfer->Header.DataLength;
    	IrqTxInfo[0].pBuffer = p_frm_data->p_transfer->Data;
    	TraceTxIRQ( p_ctrlr->BChan, IrqTxInfo);
    }
#endif
    /* Trace fertig. - Ende */
    return D1_TxData( p_frm_data->p_transfer );
#else
    /*--- trace erfolgt in E1_wrap ---*/
    return D1_TxData( p_ctrlr->BChan, p_frm_data->p_transfer );
#endif
}
/*-------------------------------------------------------------------------------------*\
 * received LAPD frame is parsed and distributed to D2Ln and LM
\*-------------------------------------------------------------------------------------*/
void lapd_hdlr( struct _kanal_transfer  *p_transfer )
{
	s_d2n *p_d2n;
	s_frm_data frm_data;
	DWORD frm_error;
	DWORD h_d2n;
    ctrlr_mgmt_t *p_ctrlr;
    
    if ( NULL == p_transfer )
    {
        ASSERT( 0 );
        return ;
    }
    if ( p_transfer->Header.DataLength == 0 )
    {
        DBG( DID_INF, ("received empty transfer buffer"));
        return;
    }
    p_ctrlr = lm_get_bchan_ctrlr( p_transfer->Header.Kanal );
    if ( NULL == p_ctrlr )
    {
        ASSERT( 0 );
        return ;
    }
	/* parsing of d2 frame */
	frm_error = frm_parser( p_transfer, &frm_data );
    if ( frm_data.frm_error != FRM_ERR_VALID )
    {
        TRACE_FRM_ERROR( &frm_data );
    }
    /* invalid frame? ( 300 125, 2.9 ) */
    if ( IS_FRM_ERROR( frm_data.frm_error, FRM_ERR_ADDR_LEN ) ||
         IS_FRM_ERROR( frm_data.frm_error, FRM_ERR_SAPI ))
    {
        TRACE_LAPD_EXCEPT(("frame invalid -> ignored"));
        return;
    }
#if !defined(LAPB)
    if (  frm_data.ctrl.frm_type == FRM_UI  )
    {
        if ( IS_FRM_ERROR( frm_data.frm_error, FRM_ERR_MISSING_INFO ) ||
             IS_FRM_ERROR( frm_data.frm_error, FRM_ERR_CR ))
        {
            TRACE_LAPD_EXCEPT(("UI frame invalid -> ignored"));
            return;
        }
    }
    if ( frm_data.sapi == M_SAPI )
	{ /* for management entity, TEI management */
		lme_frm_hdlr( p_ctrlr, &frm_data );
	}
	else
#endif
/* X31 SABME zu Testzwecken mit UA beantworten */ 
/* #define _ECHO_X31_ */
#if defined(_ECHO_X31_)
    if ( frm_data.sapi == P_SAPI )
	{
        s_frm_data frm_data_tx;
        s_tei_msg_data tei_msg_data;
        struct _kanal_transfer *p_transfer_tx = NULL;

        printk( "<3> X31 frame: %*B\n", p_transfer->Header.DataLength, &p_transfer->Data[0] );

        if ( frm_data.ctrl.frm_type == FRM_SABME )
        {
            printk( "<3> X31 SABME\n" );
            p_transfer_tx = alloc_transfer_buf( );
            if ( p_transfer_tx == NULL )
            {
                panic( "**** alloc_transfer_buf\n" );
                return ;
            }
            p_transfer_tx->Header.DataLength = 3;
            frm_data_tx.p_transfer = p_transfer_tx;
            frm_data_tx.tei = frm_data.tei;
            frm_data_tx.sapi = frm_data.sapi;
            frm_data_tx.cr = !frm_data.cr;
            frm_data_tx.ctrl.frm_type = FRM_UA;
            frm_data_tx.frm_error = FRM_ERR_VALID;

            send_frm_data( p_ctrlr, &frm_data_tx );
            return ;
        }
    }
#endif
    if ( frm_data.sapi == S_SAPI ) /* für LAPB immer pseudo S_SAPI */
	{
        e_event_no event_no;
        /* see 5.8.4 frame reject condition */
        if ( ERR_NO_IND == is_frm_rej_cond( &frm_data ))
            event_no = get_frm_event( frm_data.ctrl.frm_type );
        else
            event_no = E_FRM_REJ_COND;

        ASSERT( event_no != E_INVALID );

#if !defined(LAPB)
		if ( frm_data.tei == TEI_BROADCAST )
		{	/* only UI frames for S_SAPI broadcast */
			if ( frm_data.ctrl.frm_type == FRM_UI )
            {
				for ( h_d2n=0; h_d2n<p_ctrlr->d2n_cnt; h_d2n++ )
				{	/* broadcast is handled for every d2 instance */
					ASSERT( p_ctrlr->d2n[h_d2n] != NULL );
                    d2n_event_hdlr( p_ctrlr->d2n[h_d2n], event_no, &frm_data );
				}
			}
			else
			{
				TRACE_LAPD_EXCEPT(("SAPI=0, TEI=127, frame type not UI, not handled" ));
			}
		}
		else
#endif
		{
			/* for d2 instance, wenn hier noch nicht zugewiesene FIXTEI im frame -> wird erstes nicht belegtes d2n zurückgeliefert */
        	p_d2n = lme_get_d2n_by_tei( p_ctrlr, frm_data.tei );
			if ( p_d2n == NULL )
			{
#if defined(LAPB)
                STOP( "tei is expected to be assigned always" );
#else
				DBG( DID_ERR, ( "TEI %d not assigned -> frame ignored", frm_data.tei ));
#endif
				return;
			}
#if defined(D2L_NT) && ISIMPL( FIX_TEI )
            /* FIX-TEI kann hier (und nur hier) an die FIX-TEI-Instanzen neu vergeben werden, 
             * wenn die FIXTEI noch nicht eingetragen ist -> zeigt p_d2n auf eine mit FIX_TEI_UNASSIGNED  */ 
            if ( IS_FIX_TEI( frm_data.tei ) && ( frm_data.ctrl.frm_type == FRM_SABME ) && ( p_d2n->tei == FIX_TEI_UNASSIGNED ))
            { 
                if ( p_d2n->state != STATE_TEI_ASSIGNED )
                {
                    ASSERT( 0 );
                    return;
                }
                if ( FALSE == d2n_event_hdlr( p_d2n, E_MDL_ASSIGN_REQ_FIX, &frm_data.tei ))
                {
                    STOP( "FIX-TEI reassign failed" );
                    return;
                }
            }
#endif
            d2n_event_hdlr( p_d2n, event_no, &frm_data );
		}
	}
	else
	{	/* only SAPI = 0, = 63 allowed */
		TRACE_LAPD_EXCEPT(( "Invalid SAPI" ));
		return ;
	}
	return ;
}

