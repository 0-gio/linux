/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l_d3.h 1.5 2006/06/02 08:12:16Z strevisany Exp $

    $Id: d2l_d3.h 1.5 2006/06/02 08:12:16Z strevisany Exp $

    $Log: d2l_d3.h $
    Revision 1.5  2006/06/02 08:12:16Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.4  2005/06/29 08:38:45Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:32Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/18 11:33:25Z  broesicke
    TEI-REMOVE initial und bei invalid TEI
    Revision 1.1  2005/03/17 09:50:34Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:11:52Z  MPlein
    Neu von Bernd/Nils
    Revision 1.2  2005/01/28 14:35:55Z  broesicke
    d2n handle für D3
    Revision 1.1  2004/12/10 11:59:15Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef D2L_D3_H
#define D2L_D3_H

#include "ext.h"
/* #include "impl_def.h" */
/* #include "x75.h" */
#include "d2l_sysi.h"
#include "d2l.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct 
{
    int CALLBACK ( *p_dl_establish_ind ) ( D2_HANDLE h_d2n );
    int CALLBACK ( *p_dl_establish_cnf ) ( D2_HANDLE h_d2n );
    int CALLBACK ( *p_dl_release_ind )   ( D2_HANDLE h_d2n, DWORD reason );
    int CALLBACK ( *p_dl_release_cnf )   ( D2_HANDLE h_d2n );
    int CALLBACK ( *p_dl_ph_akt_ind )    ( D2_HANDLE h_d2n );
    int CALLBACK ( *p_dl_data_ind )      ( D2_HANDLE h_d2n, struct _kanal_transfer *p_transfer );
    int CALLBACK ( *p_dl_ui_data_ind )   ( D2_HANDLE h_d2n, struct _kanal_transfer *p_transfer );
    int CALLBACK ( *p_dl_tei_changed )   ( D2_HANDLE h_d2n, DWORD used_tei );
    int CALLBACK ( *p_dl_error_ind )     ( D2_HANDLE h_d2n, DWORD cause, DWORD add_info );
} s_d3_callbacks;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2l_init( s_d3_callbacks *p_d3_callbacks, unsigned int n_ctrlrs, unsigned char *p_ctrlr_ids, int n_d2n );

#if defined(C_PASSIV)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_exit( void ); 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_activate( void );
#endif
    
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_establish_req ( D2_HANDLE h_d2n );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_release_req( D2_HANDLE h_d2n );
    
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D2_HANDLE d2l_dl_get_only_one_fix_TEI_handle( D2_HANDLE h_d2n);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D2_HANDLE d2l_dl_set_fix_TEI( D2_HANDLE h_d2n, DWORD fix_tei);

/*-------------------------------------------------------------------------------------*\
 * Aufrufer muss danach Transfer_Unlink aufrufen
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_data_req( D2_HANDLE h_d2n, struct _kanal_transfer *p_transf );

/*-------------------------------------------------------------------------------------*\
 * sending unnumbered data via broadcast ( h_d2n == BROADCAST_D2N_HANDLE ) or TEI
 * Aufrufer muss danach Transfer_Unlink aufrufen
\*-------------------------------------------------------------------------------------*/
BOOL d2l_dl_ui_data_req( D2_HANDLE h_d2n, struct _kanal_transfer *p_transf );

/*-------------------------------------------------------------------------------------*\
 * returns TRUE if D2N is in MULTIPLE FRAME ESTABLISHED state 
\*-------------------------------------------------------------------------------------*/
BOOL d2l_get_state( D2_HANDLE h_d2n );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_scan_timer( void );

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void D2L_NT_TEI_Remove( unsigned int DChan );

#ifdef __cplusplus
}
#endif
#endif 
