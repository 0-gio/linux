/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/lme_tei.h 1.7 2006/06/02 08:12:21Z strevisany Exp $

    $Id: lme_tei.h 1.7 2006/06/02 08:12:21Z strevisany Exp $

    $Log: lme_tei.h $
    Revision 1.7  2006/06/02 08:12:21Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.6  2005/07/11 12:01:06Z  strevisany
    Revision 1.5  2005/06/29 08:38:48Z  broesicke
    SVN-Abgleich
    Revision 1.4  2005/04/25 06:43:36Z  strevisany
    - CR/LF abgeglichen
    Revision 1.3  2005/03/21 15:10:25Z  broesicke
    SVN Abgleich
    Revision 1.2  2005/03/18 11:33:26Z  broesicke
    TEI-REMOVE initial und bei invalid TEI
    Revision 1.1  2005/03/17 09:50:40Z  broesicke
    Initial revision
    Revision 1.3  2005/03/16 06:55:39Z  broesicke
    tei check
    Revision 1.2  2005/02/10 10:12:03Z  MPlein
    Neu von Bernd/Nils
    Revision 1.7  2004/12/22 07:47:41Z  broesicke
    LAPB
    Revision 1.6  2004/11/18 14:14:09Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.5  2004/10/29 09:26:25Z  broesicke
    network side, TEI verify
    Revision 1.4  2004/09/01 08:27:12Z  broesicke
    Revision 1.3  2004/06/03 10:49:45Z  broesicke
    angepasst an struct _kanal_transfer *
    Revision 1.2  2004/06/02 07:44:31Z  broesicke
    Revision 1.1  2004/05/24 08:35:30Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _LME_TEI_H
#define _LME_TEI_H

#ifdef __cplusplus
extern "C" {
#endif

#define TEI_INVALID         (( DWORD ) -1 )
#define TEI_UNASSIGNED      (( DWORD ) -1 )
#define FIX_TEI_UNASSIGNED  (( DWORD ) -2 )
#define TEI_BROADCAST       (( BYTE ) 127U )
#define IS_FIX_TEI( tei )   (( unsigned int )( tei ) <= 63U )
#define IS_AUTO_TEI( tei )  ((( unsigned int )( tei ) > 63 ) && (( unsigned )( tei ) < TEI_BROADCAST ))
    
/* message type for TEI administration */
typedef enum _e_tei_msg 
{ 
	TEI_MSG_INVALID = 0,
	TEI_MSG_REQUEST = 1,		/* (user to network) */
	TEI_MSG_ASSIGNED,			/* (network to user) Ai = 64 - 126 Assigned TEI value*/
	TEI_MSG_DENIED,				/* (network to user) Ai = 64 - 126 Denied TEI value, Ai = 127 No TEI value available */
	TEI_MSG_CHECK_REQUEST,		/* (network to user) Ai = 127: Check all TEI values, Ai = 0 - 126: TEI value to be checked */
	TEI_MSG_CHECK_RESPONSE,		/* (user to network) A = 0 - 126: TEI value in use */
	TEI_MSG_REMOVE,				/* (network to user) Ai = 127: Request for removal of all TEI values, Ai = 0 - 126: TEI value to be removed*/
	TEI_MSG_VERIFY				/* (user to network) A = 0 - 126: TEI value to be checked */
} e_tei_msg_id;

typedef enum _tei_msg
{
	MGMT_ID_NOT_INITIALIZED = 0,
	MGMT_ID = 0x0F,
	MGMT_ID_INVALID = 0xFF
} s_mgmt_id;

typedef struct _tei_action_id
{
    BYTE            id;       
    BOOL            is_ext;
} s_tei_action_id; 

typedef struct _tei_msg_data
{
	BYTE			mgmt_id;       
	DWORD			ref_no;
	e_tei_msg_id	msg_id;
	s_tei_action_id action_ids[MAX_D2N];
} s_tei_msg_data;

#if defined(D2L_NT) && defined(C_PASSIV)

typedef enum _tei_mgmt_state
{
	TEI_MGMT_STATE_USED  = 1,
	TEI_MGMT_STATE_CHECK
} e_tei_mgmt_state;

typedef struct _tei_management
{
    e_tei_mgmt_state state;
} s_tei_management;

typedef struct _ri_node 
{
    DWORD            ri;
    struct _ri_node* next;
} s_ri_node;
#endif /* defined(D2L_NT) */

BOOL tei_msg_handler( ctrlr_mgmt_t *p_ctrlr, s_frm_data *p_frm_data );
s_d2n *tei_find_d2n_ref_no( ctrlr_mgmt_t *p_ctrlr, DWORD ref_no );
void set_tei_frm_data( s_frm_data *p_frm_data );
DWORD get_random_word( void );
BOOL tei_send_msg( ctrlr_mgmt_t *p_ctrlr, e_tei_msg_id tei_msg_id, DWORD ref_no, s_tei_action_id *p_action_ids );
#if defined(D2L_NT) && !defined(LAPB)
void lme_tei_check_start( ctrlr_mgmt_t *p_ctrlr, int tei );
void tei_check_idle_start( ctrlr_mgmt_t *p_ctrlr );

#if defined(D2L_NT)
void lme_tei_check_timeout( s_d2n *p_d2n );
#elif ISIMPL(TEI_VERIFY)
void lme_tei_check_timeout( s_d2n *p_d2n );
#endif
void tei_send_remove( ctrlr_mgmt_t *p_ctrlr, BYTE tei );
void tei_check_cancel( s_d2n *p_d2n );
BOOL tei_discard( ctrlr_mgmt_t *p_ctrlr, BYTE tei );
#endif

#if ISIMPL(TEI_VERIFY)
void tei_verify_cancel( s_d2n *p_d2n );
#endif

#ifdef __cplusplus
}
#endif
#endif /* _LME_TEI_H */
