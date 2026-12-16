/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/lm.h 1.12 2006/10/17 16:17:36Z broesicke Exp $

    $Id: lm.h 1.12 2006/10/17 16:17:36Z broesicke Exp $

    $Log: lm.h $
    Revision 1.12  2006/10/17 16:17:36Z  broesicke
    diverses
    Revision 1.11  2006/10/16 11:25:24Z  broesicke
    Revision 1.10  2006/06/07 11:14:28Z  broesicke
    Anpassung D2L fuer Multicontroller unter ALADIN4
    Revision 1.9  2006/06/02 11:50:34Z  broesicke
    Revision 1.8  2006/06/02 08:12:20Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.7  2005/07/19 11:27:30Z  strevisany
    Revision 1.6  2005/07/11 12:01:05Z  strevisany
    Revision 1.5  2005/06/29 08:38:47Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/04/25 06:43:36Z  strevisany
    - CR/LF abgeglichen
    Revision 1.3  2005/04/19 07:48:11Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.2  2005/03/21 15:10:25Z  broesicke
    SVN Abgleich
    Revision 1.1  2005/03/17 09:50:39Z  broesicke
    Initial revision
    Revision 1.4  2005/03/16 09:26:08Z  broesicke
    gesäubert
    Revision 1.3  2005/03/12 19:37:11Z  strevisany
    Revision 1.2  2005/02/10 10:12:02Z  MPlein
    Neu von Bernd/Nils
    Revision 1.6  2005/01/28 14:35:55Z  broesicke
    d2n handle für D3
    Revision 1.5  2004/12/22 07:47:41Z  broesicke
    LAPB
    Revision 1.4  2004/12/10 11:45:34Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.3  2004/11/18 14:14:09Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.2  2004/10/29 09:26:25Z  broesicke
    network side, TEI verify
    Revision 1.1  2004/05/24 08:35:30Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef LM_H
#define LM_H

#ifdef __cplusplus
extern "C" {
#endif

#if defined(LAPB)
#if defined(D2L_NT)
#define MAX_D2N 1
#else
#define MAX_D2N 1
#endif /*D2L_NT*/
#else
#if defined(D2L_NT)
#if ISIMPL( FIX_TEI )
#define N_FIX_TEIS 3                      /* number of fix teis ( 0..63 ) which can be handled */ 
#define MAX_D2N ( 127  + N_FIX_TEIS )
#else
#define MAX_D2N 127
#endif
#else
#define MAX_D2N 1
#endif /*D2L_NT*/
#endif

struct _d2_version_info
{
    DWORD implementation;
    char *p_version;
};

typedef struct
{
    BOOL                        d1_activated;
	DWORD                       d2n_cnt;            /* number of handled TEIs */ 
	s_d2n                       **d2n;
#if defined(D2L_NT) 
    BOOL                        tei_reassign_blocked;  /* block new TEI assignment after TEI-REMOVE  (passthrough mode) */ 
    s_d2_timer                  tei_reassign_blocked_timer;
#if defined(D1_CLOSE_ON_INACTIVITY)
    s_d2_timer                  d1_close_timer;
#endif
#endif
    unsigned char               d3_ctrlr;          /* number of controller as delivered by D3 */
    BCHAN                       BChan;             /* reference used for E1 */ 
} ctrlr_mgmt_t;

typedef struct 
{
    DWORD n_ctrlrs;              /* number of handled controllers */ 
    ctrlr_mgmt_t **ctrlrs;      /* pointers to controller managment structures array */ 
    BOOL is_initialized;
    struct  _d2_version_info    version_info;
} d2l_mgmt_t;

extern d2l_mgmt_t g_d2l_mgmt;
#if !defined(C_PASSIV)
extern ctrlr_mgmt_t *gp_ctrlr;
#endif

#define N_CTRLRS g_d2l_mgmt.n_ctrlrs


ctrlr_mgmt_t *lm_get_d3n_ctrlr( unsigned char d3_ctrlr );
ctrlr_mgmt_t *lm_get_bchan_ctrlr( BCHAN BChan );
BOOL lm_init( s_d3_callbacks *p_d3_callbacks, unsigned int n_ctrlrs, unsigned char *p_dchns, int n_d2n );
s_d2n *lme_get_d2n_by_handle( ctrlr_mgmt_t *p_ctrlr, unsigned int h_d2n );
#if defined(C_PASSIV)
void lm_exit( void );
#endif
void lm_reset( DWORD reason );
void lm_reset_d2n( ctrlr_mgmt_t *p_ctrlr, DWORD reason );
s_d2n *lme_get_d2n_by_tei( ctrlr_mgmt_t *p_ctrlr, DWORD tei );
s_d2n *lme_get_d2n_by_state( e_d2n_state state );
#if !defined(LAPB)
void lme_frm_hdlr( ctrlr_mgmt_t *p_ctrlr, s_frm_data *p_frm_data );
#endif
void mdl_assign_ind( s_d2n *p_d2n );
void d2_scan_timer( void );
#if defined(D1_CLOSE_ON_INACTIVITY) 
int d1_close_check( ctrlr_mgmt_t *p_ctrlr, DWORD timeout );
void d1_terminate_close_check( ctrlr_mgmt_t *p_ctrlr );
#endif
#if ISIMPL( FIX_TEI )
/* #define FIX_TEI_D2N_IDX( p_ctrlr ) (p_ctrlr->d2n_cnt-1) */
#define FIRST_FIX_TEI_IDX( p_ctrlr ) (p_ctrlr->d2n_cnt-N_FIX_TEIS)
#endif

#ifdef __cplusplus
}
#endif
#endif /* LM_H */

