/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/eventhdl.h 1.4 2006/06/02 08:12:19Z strevisany Exp $

    $Id: eventhdl.h 1.4 2006/06/02 08:12:19Z strevisany Exp $

    $Log: eventhdl.h $
    Revision 1.4  2006/06/02 08:12:19Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.3  2005/06/29 08:38:46Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:35Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:37Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:12:01Z  MPlein
    Neu von Bernd/Nils
    Revision 1.3  2005/01/24 08:56:52Z  broesicke
    state Namen geändert wegen MIPS-Preprozessor (## nicht am Anfang)
    Revision 1.2  2004/12/22 07:47:40Z  broesicke
    LAPB
    Revision 1.1  2004/11/18 09:38:49Z  broesicke
    Initial revision
    Revision 1.1  2004/11/18 08:25:28Z  broesicke
    Initial revision
    Revision 1.4  2004/11/18 07:15:01Z  broesicke
    Revision 1.3  2004/06/01 11:49:32Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.2  2004/05/27 13:30:09Z  broesicke
    Revision 1.1  2004/05/24 08:35:28Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef EVENT_HDLR_H
#define EVENT_HDLR_H

#ifdef __cplusplus
extern "C" {
#endif

/* public functions */
BOOL d2n_event_hdlr( s_d2n *p_d2n, e_event_no event_no, void *p_param );

#define INCR_MOD_127( v ) ( v = ( v < 0x7F ? ( v + 1 ) : 0 ) & 0x7f )
#define DECR_MOD_127( v ) ( v = ( v > 0 ? ( v - 1 ) : 0x7F ) & 0x7f )

#define D2L_ESTABLISH_IND( p )              TRACE_OUT_EVENT( p, E_DL_ESTABLISH_IND );   if ( p->d3_callbacks.p_dl_establish_ind ) p->d3_callbacks.p_dl_establish_ind( BUILD_D2_HANDLE( p ))
#define D2L_ESTABLISH_CNF( p )              TRACE_OUT_EVENT( p, E_DL_ESTABLISH_CNF );   if ( p->d3_callbacks.p_dl_establish_cnf ) p->d3_callbacks.p_dl_establish_cnf( BUILD_D2_HANDLE( p ))
#define D2L_RELEASE_IND( p, reason )        TRACE_OUT_EVENT( p, E_DL_RELEASE_IND );     if ( p->d3_callbacks.p_dl_release_ind ) p->d3_callbacks.p_dl_release_ind( BUILD_D2_HANDLE( p ), reason )
#define D2L_RELEASE_CNF( p )                TRACE_OUT_EVENT( p, E_DL_RELEASE_CNF );     if ( p->d3_callbacks.p_dl_release_cnf ) p->d3_callbacks.p_dl_release_cnf( BUILD_D2_HANDLE( p ))
#define D2L_DATA_IND( p, p_transfer )       TRACE_OUT_EVENT( p, E_DL_DATA_IND );        if ( p->d3_callbacks.p_dl_data_ind ) p->d3_callbacks.p_dl_data_ind( BUILD_D2_HANDLE( p ), p_transfer )
#define D2L_UI_DATA_IND( p, p_transfer )    TRACE_OUT_EVENT( p, E_DL_UI_DATA_IND );     if ( p->d3_callbacks.p_dl_ui_data_ind ) p->d3_callbacks.p_dl_ui_data_ind( BUILD_D2_HANDLE( p ), p_transfer )
#define D2L_TEI_CHANGED( p, tei )        DBG( DID_TRC, ( "D2L_TEI_CHANGED" ));      if ( p->d3_callbacks.p_dl_tei_changed ) p->d3_callbacks.p_dl_tei_changed( BUILD_D2_HANDLE( p ), tei )


#ifdef __cplusplus
}
#endif
#endif /* EVENT_HDLR_H */
