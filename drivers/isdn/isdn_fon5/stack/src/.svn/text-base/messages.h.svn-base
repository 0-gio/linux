/*---------------------------------------------------------------------------*\

 * $Id: messages.h 1.30 2004/08/06 13:42:58Z strevisany Exp $

 * $Log: messages.h $
 * Revision 1.30  2004/08/06 13:42:58Z  strevisany
 * Revision 1.29  2004/07/14 16:37:17Z  strevisany
 * - Progresstoene jetzt bei SIP von Blockebene generiert
 * - NL_Establish_Ind an Caufbauende Seite bei SIP erst nach NL_Establish_Resp von anderer seite
 * Revision 1.28  2001/01/23 09:21:00Z  HJOrtmann
 * - MP/HJO: manu.c benˆtigt keine Sched-Semaphore mehr
 * Revision 1.27  2000/08/11 10:51:06Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.26  2000/03/20 13:51:00Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.25  1999/08/04 15:41:54Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.24  1999/06/01 12:43:08Z  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.23  1999/05/31 12:36:36  HJOrtmann
 * - HJO/KL: SUPPLSERVICE_ messages
 * Revision 1.22  1998/12/09 15:33:18  HJOrtmann
 * - HJO/MP: oW (ohne Worte)
 * Revision 1.21  1998/02/23 14:13:48  HJOrtmann
 * Revision 1.20  1998/02/13 10:29:06  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.19  1998/01/16 15:25:39  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.18  1997/12/02 10:05:34  HJOrtmann
 * - HJO: Resume Messages definiert
 * Revision 1.17  1997/10/01 16:37:54  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.16  1997/08/22 13:37:17  HJOrtmann
 * - HJO/MaPom: ƒnderungen f¸r S10 (demn‰chst auch S3/4)
 * Revision 1.15  1997/05/07 13:44:38  HJORTMANN
 * - HJO: Unterstuertung von remote Hold/Retrieve Indications
 * Revision 1.14  1997/05/06 16:13:42  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.13  1997/03/07 09:07:51  HJORTMANN
 * - HJO/MP: neue Nachrichten fÅr MOBILE
 * Revision 1.12  1997/03/04 22:43:05  HJORTMANN
 * - HJO: B2/3 Trace ermîglichen
 * Revision 1.11  1996/12/10 12:17:32  DFRIEDEL
 * - Diego: #endif nach dem __cplusplus #endif
 * Revision 1.10  1996/10/29 18:11:05  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.9  1996/10/18 14:31:52  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.8  1996/10/10 18:22:10  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.7  1996/10/04 10:57:05  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.6  1996/09/30 10:14:52  HJORTMANN
 * - HJO: INVAL_DATA_CONFs bis zum CAPI, aber nicht zur Anwendung!
 * Revision 1.5  1996/09/09 15:09:33  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.4  1996/09/09 10:48:46  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.3  1996/07/29 10:05:31  HJORTMANN
 * - HJO: DTMF Erkennung
 * Revision 1.2  1996/06/10 10:27:38  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Aufnahme Message PH_RELEASE_REQ
 * Revision 1.1  1996/03/08 16:22:02  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _MESSAGES_H
#define _MESSAGES_H

#include "basetype.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    unsigned reserved1      : 5;
    unsigned Type           : 2;              /*----- REQ, IND, CONF, RESP -----*/
    unsigned Layer          : 2;              /*----- 1, 2, 3 und 4 -----*/
    unsigned FunctionID     : 6;              /*----- eigentliche Message -----*/
    unsigned reserved2      : 1;
} MSG_BitFeld;

typedef union  {
        MSG_BitFeld Bits;
        USHORT      Msg;
} MSG;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MSG_TYPE(x)                 ((USHORT)(x) << 5)
#define MSG_TYPE_REQ                0
#define MSG_TYPE_IND                1
#define MSG_TYPE_CONF               2
#define MSG_TYPE_RESP               3
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MSG_LAYER(x)                ((USHORT)(x) << 7)
#define MSG_LAYER_PH                0
#define MSG_LAYER_DL                1
#define MSG_LAYER_NL                2
#define MSG_LAYER_CAPI              3
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MSG_FKT(x)                  ((USHORT)(x) << 9)
#define MSG_FKT_NOP                 0       /* don't use this !!! */
#define MSG_FKT_ESTABLISH           1
#define MSG_FKT_RELEASE             2
#define MSG_FKT_DATA                3
#define MSG_FKT_UNITDATA            4
#define MSG_FKT_AKTIVATE            5
#define MSG_FKT_DEAKTIVATE          6
#define MSG_FKT_INVAL_DATA          7
#define MSG_FKT_RESET               8
#define MSG_FKT_INFO                14
#define MSG_FKT_GSM                 18
#define MSG_FKT_ALERT               19
#define MSG_FKT_T90_SWITCH          20
#define MSG_FKT_SET_TIMER           21
#define MSG_FKT_CHECK_TEI           22
#define MSG_FKT_DTMF                23
#define MSG_FKT_CR_FREE             24
#define MSG_FKT_TEI_DENIED          25
#define MSG_FKT_TEI_REMOVE          26
#define MSG_FKT_TEI_ASSIGN          27
#define MSG_FKT_EARLYB3             28
#if defined(T1)
#define MSG_T1_TRACE_IND            29
#endif /* defined(T1) */

#define MSG_FKT_HOLD                0x20
#define MSG_FKT_RETRIEVE            0x21
#define MSG_FKT_NOTIFY              0x22
#define MSG_FKT_SUSPEND             0x23
#define MSG_FKT_RESUME              0x24
#define MSG_FKT_ECT                 0x25
#define MSG_FKT_3PTY                0x26
#define MSG_FKT_3PTY_BEGIN          0x27
#define MSG_FKT_3PTY_END            0x28
#define MSG_FKT_SUPPLSERVICE        0x29

#define MSG_FKT_TRACE               0x3B
#define MSG_FKT_READY               0x3C
#define MSG_FKT_TIMER               0x3D
#define MSG_FKT_TIMER2              0x3E
#define MSG_FKT_SBC                 0x3F
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define PH_INVAL_DATA_IND           (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_INVAL_DATA) )
#define PH_DATA_IND                 (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_DATA) )
#define PH_DATA_REQ                 (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_DATA) )
#define PH_DATA_CONF                (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_CONF)| MSG_FKT(MSG_FKT_DATA) )
#define PH_EARLYB3_REQ              (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_EARLYB3) )
#define PH_AKT_REQ                  (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define PH_AKT_IND                  (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define PH_DEAKT_IND                (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_DEAKTIVATE) )
#define PH_DEAKT_REQ                (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_DEAKTIVATE) )
#define PH_SBC_IND                  (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_SBC) )
#define PH_RELEASE_REQ              (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RELEASE) )
#define PH_CR_FREE_REQ              (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_CR_FREE) )
#define PH_CR_FREE_IND              (MSG_LAYER(MSG_LAYER_PH) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_CR_FREE) )

#define DL_DATA_IND                 (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_DATA) )
#define DL_DATA_REQ                 (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_DATA) )
#define DL_DATA_CONF                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_DATA) )
#define DL_INVAL_DATA_IND           (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_INVAL_DATA) )
#define DL_INVAL_DATA_CONF          (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_INVAL_DATA) )
#define DL_UNIT_DATA_IND            (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_UNITDATA) )
#define DL_UNIT_DATA_REQ            (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_UNITDATA) )
#define DL_RELEASE_IND              (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_RELEASE) )
#define DL_RELEASE_REQ              (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RELEASE) )
#define DL_ESTABLISH_IND            (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_ESTABLISH) )
#define DL_ESTABLISH_CONF           (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_ESTABLISH) )
#define DL_ESTABLISH_REQ            (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_ESTABLISH) )
#define DL_EARLYB3_REQ              (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_EARLYB3) )
#define DL_EARLYB3_CONF             (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_EARLYB3) )
#define DL_AKT_REQ                  (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define DL_AKT_CONF                 (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define DL_AKT_IND                  (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define DL_DEAKT_REQ                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_DEAKTIVATE) )
#define DL_DEAKT_IND                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_DEAKTIVATE) )
#define DL_RESET_REQ                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RESET) )
#define DL_RESET_IND                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_RESET) )
#define DL_RESET_RESP               (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_RESP)| MSG_FKT(MSG_FKT_RESET) )
#define DL_READY_REQ                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_READY) )
#define DL_SET_TIMER_REQ            (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_SET_TIMER) )
#define DL_CHECK_TEI_REQ            (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_CHECK_TEI) )
#define DL_TEI_DENIED_REQ           (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_TEI_DENIED) )
#define DL_TEI_REMOVE_REQ           (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_TEI_REMOVE) )
#define DL_TEI_ASSIGN_REQ           (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_TEI_ASSIGN) )
#define DL_CR_FREE_REQ              (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_CR_FREE) )
#define DL_CR_FREE_IND              (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_CR_FREE) )
#define DL_ALERT_IND                (MSG_LAYER(MSG_LAYER_DL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_ALERT) )

#define NL_T90SWITCH_IND            (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_T90_SWITCH) )
#define NL_RELEASE_REQ              (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RELEASE) )
#define NL_RELEASE_IND              (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_RELEASE) )
#define NL_ESTABLISH_IND            (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_ESTABLISH) )
#define NL_ESTABLISH_REQ            (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_ESTABLISH) )
#define NL_ESTABLISH_RESP           (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_RESP)| MSG_FKT(MSG_FKT_ESTABLISH) )
#define NL_DATA_REQ                 (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_DATA) )
#define NL_ACTIVATE_IND             (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define NL_ACTIVATE_RESP            (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_RESP) | MSG_FKT(MSG_FKT_AKTIVATE) )
#define NL_DEACTIVATE_REQ           (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_DEAKTIVATE) )
#define NL_INFO_REQ                 (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_INFO) )
#define NL_INFO_IND                 (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_INFO) )
#define NL_DATA_IND                 (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_DATA) )
#define NL_DATA_CONF                (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_DATA) )
#define NL_INVAL_DATA_CONF          (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_CONF) | MSG_FKT(MSG_FKT_INVAL_DATA) )
#define NL_INVAL_DATA_IND           (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_INVAL_DATA) )
#define NL_READY_IND                (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_READY) )
#define NL_READY_REQ                (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_READY) )
#define NL_RESET_REQ                (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RESET) )
#define NL_RESET_IND                (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_RESET) )
#define NL_ALERT_REQ                (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_ALERT) )
#define NL_CR_FREE_REQ              (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_CR_FREE) )
#define NL_CR_FREE_IND              (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_CR_FREE) )
#if defined(T1)
#define NL_T1_TRACE_IND             (MSG_LAYER(MSG_LAYER_NL) | MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_T1_TRACE_IND) )
#endif /* defined(T1) */

#define TRACE_IND                   (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_TRACE) )
#define DTMF_IND                    (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_DTMF) )
#define GSM_IND                     (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_GSM) )
#define TIMER_IND                   (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_TIMER) )
#define TIMER2_IND                  (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_TIMER2) )

#define HOLD_REQ                    (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_HOLD) )
#define HOLD_IND                    (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_HOLD) )
#define RETRIEVE_REQ                (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RETRIEVE) )
#define RETRIEVE_IND                (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_RETRIEVE) )
#define NOTIFY_IND                  (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_NOTIFY) )
#define SUSPEND_REQ                 (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_SUSPEND) )
#define SUSPEND_IND                 (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_SUSPEND) )
#define RESUME_REQ                  (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_RESUME) )
#define RESUME_IND                  (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_RESUME) )
#define ECT_REQ                     (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_ECT) )
#define ECT_IND                     (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_ECT) )
#define PTY3_BEGIN_REQ              (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_3PTY_BEGIN) )
#define PTY3_BEGIN_IND              (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_3PTY_BEGIN) )
#define PTY3_END_REQ                (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_3PTY_END) )
#define PTY3_END_IND                (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_3PTY_END) )
#define SUPPLSERVICE_REQ            (MSG_TYPE(MSG_TYPE_REQ) | MSG_FKT(MSG_FKT_SUPPLSERVICE) )
#define SUPPLSERVICE_IND            (MSG_TYPE(MSG_TYPE_IND) | MSG_FKT(MSG_FKT_SUPPLSERVICE) )
#define SUPPLSERVICE_RESP           (MSG_TYPE(MSG_TYPE_RESP)| MSG_FKT(MSG_FKT_SUPPLSERVICE) )

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif          /* _MESSAGES_H */
