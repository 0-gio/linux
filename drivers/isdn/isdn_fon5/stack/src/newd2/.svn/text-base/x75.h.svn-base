/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/x75.h 1.5 2006/10/16 11:25:25Z broesicke Exp $

    $Id: x75.h 1.5 2006/10/16 11:25:25Z broesicke Exp $

    $Log: x75.h $
    Revision 1.5  2006/10/16 11:25:25Z  broesicke
    Revision 1.4  2005/06/29 08:36:41Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:37Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/04/19 07:48:12Z  broesicke
    NT: D1_Close nach Abbau der letzten D2-Verbindung 
    Revision 1.1  2005/03/17 09:50:30Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:12:04Z  MPlein
    Neu von Bernd/Nils
    Revision 1.8  2004/12/22 07:47:41Z  broesicke
    LAPB
    Revision 1.7  2004/12/10 11:45:34Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.6  2004/11/18 14:14:10Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.5  2004/11/09 13:50:05Z  NPansch
    - NP: D2L_NT mit großem "L"
    Revision 1.4  2004/11/08 13:07:22Z  broesicke
    CMD/RSP geändert (LOCAL_.../REMOTE_...)
    Revision 1.3  2004/10/29 09:26:26Z  broesicke
    network side, TEI verify
    Revision 1.2  2004/08/26 08:21:24Z  broesicke
    Revision 1.1  2004/05/24 08:35:31Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _X75_H
#define _X75_H

#ifdef __cplusplus
extern "C" {
#endif

/* coding of CR flag in addr. field of x75 frame */
#if defined(D2L_NT)

/* D2L_NT == DCE for LAPB */
#if defined(LAPB)  
enum _addr 
{
    LOCAL_ADDR =  0,  /* DCE */ 
    REMOTE_ADDR = 1  /* DTE */ 
};
#endif

typedef enum _cr_bit_value
{
	LOCAL_CMD = 1,
	LOCAL_RSP = 0,
	REMOTE_CMD = 0,
	REMOTE_RSP = 1
} e_cr_bit_value;

#else /* D2L_NT */ 

#if defined(LAPB)  
enum _addr 
{
    LOCAL_ADDR =  1,  /* DTE */ 
    REMOTE_ADDR = 0  /* DCE */ 
};
#endif
   
typedef enum _cr_bit_value
{
	LOCAL_CMD = 0,
	LOCAL_RSP = 1,
	REMOTE_CMD = 1,
	REMOTE_RSP = 0
} e_cr_bit_value;

#endif /*D2L_NT*/

#if defined(LAPB)
#define MIN_FRM_LEN 2
#else
#define MIN_FRM_LEN 3
#endif

typedef enum { S_SAPI = 0, P_SAPI = 16, M_SAPI = 63 } e_sapi;  /* P_SAPI: X.25 over D-Channel */ 

#if defined(LAPB)

typedef enum _d2_param
{
	T200 = 3000,        /* ms, == T1, acknowledge supervision */
	/* T2: max. time the receiver of a frame may delay the answer to a frame, not implemented, assumption: immediatly response */ 
 	T203 = 10000,       /* ms, == T3, idle timer, maximum time allowed without frames being exchanged. */

	N200 = 10,/* MPlein: 3 */ /*--- Maximum number of retransmissions ---*/
	N201 = 260,         /* Maximum number of octets in an information field  */
	NK	 = 7            /* Maximum number of outstanding I frames */
} e_d2_param;

#else

/* List of system parameters, see ETS 300 125 page 79 */
typedef enum _d2_param
{
	T200 = 1000,      /* ms, time after that transmission of a frame may be initiated */
#if defined(D2L_NT) 
	T201 = 900,	  /* SVENT: 900ms, da sonst kollision mit T202 von Endgeraeten, minimum time between retransmission of the TEI identity check messages */
#endif
	T202 = 2000,	  /* ms, minimum time between the transmission of TEI identity request messages */
 	T203 = 10000,     /* ms, maximum time allowed without frames being exchanged. */

	N200 = 3,		/* Maximum number of retransmissions  */
	N201 = 260,		/* Maximum number of octets in an information field  */
	N202 = 3,		/* Maximum number of transmission of the TEI identity request message */
	NK	 = 1		/* Maximum number of outstanding I frames */
} e_d2_param;

#endif

typedef struct _dbuf
{
	DWORD len;
	BYTE *p_buf;
} s_dbuf;

typedef enum _event_class
{
    E_CLASS_MDL         = 0x0100,
    E_CLASS_FRM         = 0x0200,
    E_CLASS_DL          = 0x0400,
    E_CLASS_PH          = 0x0800,
    E_CLASS_TIMER       = 0x1000,
    E_CLASS_FRM_ERROR   = 0x2000,
    E_CLASS_INTERNAL    = 0x4000,
    E_CLASS_MISC        = 0x8000
} e_event_class;

typedef enum _frm_class
{
    FRM_CLASS_I     = 0x10,
    FRM_CLASS_S     = 0x20,
    FRM_CLASS_U     = 0x40
} e_frm_class;

typedef enum _event_no
{
    E_NO_EVENT = 0, 

    /* remote LM - TEI handling msg */
/*  E_LM_REMOTE_TEI_REMOVE, */

    E_PERSISTENT_DEACTIVATION,

    /* from LM */
    E_MDL_START = E_CLASS_MDL,
    E_MDL_REMOTE_TEI_CHECK_REQUEST,
#if ISIMPL(TEI_VERIFY)    
    E_TEI_VERIFY,                               /* localy triggerd in order to ask the NT to init a verification proc. for the non-auto. set TEIs */
#endif    
    E_MDL_ASSIGN_REQ_FIX,                       /* assign fix TEI 0...63 */
    E_MDL_ASSIGN_REQ,                           /* locally generated on activation of layrer 1 */
    E_MDL_ASSIGN_IND,                           /* tei msg identity assigned received */
    E_MDL_ERROR_RSP,                            /* tei denied */
    E_MDL_REMOVE_REQ,                           /* tei remove from remote instance  */

    /* x75 msg from peer entity */
    E_FRM_START = E_CLASS_FRM, 
    E_FRM_I = E_FRM_START | FRM_CLASS_I, 
    E_FRM_RR = E_FRM_START | FRM_CLASS_S,
    E_FRM_RNR, 
    E_FRM_REJ, 
    E_FRM_SABME = E_FRM_START | FRM_CLASS_U, 
    E_FRM_DM, 
    E_FRM_UI, 
    E_FRM_DISC, 
    E_FRM_UA,
    E_FRM_FRMR,
    E_FRM_XID,

    /* D3  */
    E_DL_START = E_CLASS_DL,
    E_DL_ESTABLISH_REQ,
    E_DL_ESTABLISH_CNF,
    E_DL_ESTABLISH_IND,
    E_DL_RELEASE_REQ,
    E_DL_RELEASE_CNF,
    E_DL_RELEASE_IND,
    E_DL_DATA_REQ,
    E_DL_DATA_IND,
    E_DL_UI_DATA_REQ,
    E_DL_UI_DATA_IND,

    /* D3  */
    E_PH_START = E_CLASS_PH,
    E_PH_ACTIVATE_REQ,
    E_PH_ACTIVATE_IND,
    E_PH_DEACTIVATE_IND,
    E_PH_DATA_REQ,
    E_PH_DATA_IND,

    /* timer events */
    E_TIMER_START = E_CLASS_TIMER,
    E_T200,
#if defined(D2L_NT) && !defined(LAPB)    
    E_T201,
	E_T_D1_CLOSE,
#endif    
#if !defined(LAPB)
    E_T202,
#endif    
    E_T203,
    /* frame rejection condition, see 5.8.5 */
    E_FRM_ERROR_START = E_CLASS_MISC,
    E_FRM_REJ_COND,

    E_INTERNAL_START = E_CLASS_INTERNAL,
#if ISIMPL(OWN_REC_BUSY)    
    E_CLR_OWN_REC_BUSY,
    E_SET_OWN_REC_BUSY,
#endif    

    E_INVALID = ( long ) -1 
} e_event_no;

#ifdef __cplusplus
}
#endif
#endif
