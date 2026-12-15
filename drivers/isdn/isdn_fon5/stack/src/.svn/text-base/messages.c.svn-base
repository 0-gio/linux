/*---------------------------------------------------------------------------*\

 * $Id: messages.c 1.28 2005/02/10 13:41:37Z MPlein Exp $

 * $Log: messages.c $
 * Revision 1.28  2005/02/10 13:41:37Z  MPlein
 * -MP:Warnings
 * Revision 1.27  2004/08/06 13:42:58Z  strevisany
 * Revision 1.26  2001/01/23 09:21:00Z  HJOrtmann
 * - MP/HJO: manu.c benˆtigt keine Sched-Semaphore mehr
 * Revision 1.25  2000/08/11 10:51:05Z  HJOrtmann
 * - HJO/MP: DL_DEAKT_IND eingef¸hrt
 * Revision 1.24  2000/03/20 13:51:00Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.23  1999/08/04 15:41:53Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.22  1999/06/07 16:34:11Z  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.21  1999/06/01 12:43:08  HJOrtmann
 * - HJO/MaPom: AT_C Unterst¸zung
 * Revision 1.20  1999/05/31 12:36:36  HJOrtmann
 * - HJO/KL: SUPPLSERVICE_ messages
 * Revision 1.19  1998/12/09 15:33:17  HJOrtmann
 * - HJO/MP: oW (ohne Worte)
 * Revision 1.18  1998/02/23 14:13:47  HJOrtmann
 * Revision 1.17  1998/02/13 10:29:06  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.16  1998/01/16 15:25:38  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.15  1997/12/02 10:05:28  HJOrtmann
 * - HJO: Resume Messages definiert
 * Revision 1.14  1997/10/01 16:37:51  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.13  1997/08/25 08:59:34  HJOrtmann
 * - HJO: keine Warnungen
 * Revision 1.12  1997/05/07 13:44:37  HJORTMANN
 * - HJO: Unterstuertung von remote Hold/Retrieve Indications
 * Revision 1.11  1997/05/06 16:13:41  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.10  1997/03/14 14:48:52  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.9  1997/03/07 09:08:16  HJORTMANN
 * - HJO/MP: neue Nachrichten fÅr MOBILE
 * Revision 1.8  1997/03/04 22:43:04  HJORTMANN
 * - HJO: B2/3 Trace ermîglichen
 * Revision 1.7  1996/10/18 14:31:51  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.6  1996/10/10 18:22:10  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.5  1996/10/04 10:57:05  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.4  1996/09/30 10:14:52  HJORTMANN
 * - HJO: INVAL_DATA_CONFs bis zum CAPI, aber nicht zur Anwendung!
 * Revision 1.3  1996/09/19 11:50:27  HJORTMANN
 * - HJO: ifdef X25 hinzugefÅgt
 * Revision 1.2  1996/06/10 10:27:22  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Aufnahme Message PH_RELEASE_REQ
 * Revision 1.1  1996/03/08 16:22:01  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "debug.h"
#include "messages.h"
#include "capi20.h"

#if !defined(NDEBUG)

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
char *MSGTYPE(int Typ) {
    switch (Typ) {
        case MSG_FKT_NOP                         : return ("MSG_FKT_NOP");
        case MSG_FKT_ESTABLISH                   : return ("MSG_FKT_ESTABLISH");
        case MSG_FKT_RELEASE                     : return ("MSG_FKT_RELEASE");
        case MSG_FKT_DATA                        : return ("MSG_FKT_DATA");
        case MSG_FKT_UNITDATA                    : return ("MSG_FKT_UNITDATA");
        case MSG_FKT_AKTIVATE                    : return ("MSG_FKT_AKTIVATE");
        case MSG_FKT_DEAKTIVATE                  : return ("MSG_FKT_DEAKTIVATE");
        case MSG_FKT_INVAL_DATA                  : return ("MSG_FKT_INVAL_DATA");
        case MSG_FKT_RESET                       : return ("MSG_FKT_RESET");
        case MSG_FKT_INFO                        : return ("MSG_FKT_INFO");
        case MSG_FKT_READY                       : return ("MSG_FKT_READY");
        case MSG_FKT_TIMER                       : return ("MSG_FKT_TIMER");
        case MSG_FKT_SBC                         : return ("MSG_FKT_SBC");

        case PH_INVAL_DATA_IND                   : return ("PH_INVAL_DATA_IND");
        case PH_DATA_IND                         : return ("PH_DATA_IND");
        case PH_DATA_REQ                         : return ("PH_DATA_REQ");
        case PH_DATA_CONF                        : return ("PH_DATA_CONF");
        case PH_EARLYB3_REQ                      : return ("PH_EARLYB3_REQ");
        case PH_AKT_REQ                          : return ("PH_AKT_REQ");
        case PH_AKT_IND                          : return ("PH_AKT_IND");
        case PH_DEAKT_IND                        : return ("PH_DEAKT_IND");
        case PH_DEAKT_REQ                        : return ("PH_DEAKT_REQ");
        case PH_SBC_IND                          : return ("PH_SBC_IND");
        case PH_RELEASE_REQ                      : return ("PH_RELEASE_REQ");
        case PH_CR_FREE_REQ                      : return ("PH_CR_FREE_REQ");
        case PH_CR_FREE_IND                      : return ("PH_CR_FREE_IND");

        case DL_INVAL_DATA_IND                   : return ("DL_INVAL_DATA_IND");
        case DL_DATA_IND                         : return ("DL_DATA_IND");
        case DL_DATA_REQ                         : return ("DL_DATA_REQ");
        case DL_DATA_CONF                        : return ("DL_DATA_CONF");
        case DL_INVAL_DATA_CONF                  : return ("DL_INVAL_DATA_CONF");
        case DL_UNIT_DATA_IND                    : return ("DL_UNIT_DATA_IND");
        case DL_UNIT_DATA_REQ                    : return ("DL_UNIT_DATA_REQ");
        case DL_RELEASE_IND                      : return ("DL_RELEASE_IND");
        case DL_RELEASE_REQ                      : return ("DL_RELEASE_REQ");
        case DL_ESTABLISH_IND                    : return ("DL_ESTABLISH_IND");
        case DL_ESTABLISH_REQ                    : return ("DL_ESTABLISH_REQ");
        case DL_ESTABLISH_CONF                   : return ("DL_ESTABLISH_CONF");
        case DL_EARLYB3_REQ                      : return ("DL_EARLYB3_REQ");
        case DL_EARLYB3_CONF                     : return ("DL_EARLYB3_CONF");
        case DL_AKT_REQ                          : return ("DL_AKT_REQ");
        case DL_AKT_CONF                         : return ("DL_AKT_CONF");
        case DL_AKT_IND                          : return ("DL_AKT_IND");
        case DL_DEAKT_REQ                        : return ("DL_DEAKT_REQ");
        case DL_DEAKT_IND                        : return ("DL_DEAKT_IND");
        case DL_RESET_IND                        : return ("DL_RESET_IND");
        case DL_RESET_REQ                        : return ("DL_RESET_REQ");
        case DL_RESET_RESP                       : return ("DL_RESET_RESP");
        case DL_READY_REQ                        : return ("DL_READY_REQ");
        case DL_SET_TIMER_REQ                    : return ("DL_SET_TIMER_REQ");
        case DL_CHECK_TEI_REQ                    : return ("DL_CHECK_TEI_REQ");
        case DL_TEI_DENIED_REQ                   : return ("DL_TEI_DENIED_REQ");
        case DL_TEI_REMOVE_REQ                   : return ("DL_TEI_REMOVE_REQ");
        case DL_TEI_ASSIGN_REQ                   : return ("DL_TEI_ASSIGN_REQ");
        case DL_CR_FREE_REQ                      : return ("DL_CR_FREE_REQ");
        case DL_CR_FREE_IND                      : return ("DL_CR_FREE_IND");
        case DL_ALERT_IND                        : return ("DL_ALERT_IND");

        case NL_RELEASE_REQ                      : return ("NL_RELEASE_REQ");
        case NL_RELEASE_IND                      : return ("NL_RELEASE_IND");
        case NL_ESTABLISH_IND                    : return ("NL_ESTABLISH_IND");
        case NL_ESTABLISH_REQ                    : return ("NL_ESTABLISH_REQ");
        case NL_ESTABLISH_RESP                   : return ("NL_ESTABLISH_RESP");
        case NL_RESET_REQ                        : return ("NL_RESET_REQ");
        case NL_RESET_IND                        : return ("NL_RESET_IND");
        case NL_DATA_REQ                         : return ("NL_DATA_REQ");
        case NL_ACTIVATE_IND                     : return ("NL_ACTIVATE_IND");
        case NL_ACTIVATE_RESP                    : return ("NL_ACTIVATE_RESP");
        case NL_DEACTIVATE_REQ                   : return ("NL_DEACTIVATE_REQ");
        case NL_INFO_REQ                         : return ("NL_INFO_REQ");
        case NL_INFO_IND                         : return ("NL_INFO_IND");
        case NL_INVAL_DATA_IND                   : return ("NL_INVAL_DATA_IND");
        case NL_DATA_IND                         : return ("NL_DATA_IND");
        case NL_DATA_CONF                        : return ("NL_DATA_CONF");
        case NL_INVAL_DATA_CONF                  : return ("NL_INVAL_DATA_CONF");
        case NL_READY_REQ                        : return ("NL_READY_REQ");
        case NL_READY_IND                        : return ("NL_READY_IND");
        case NL_ALERT_REQ                        : return ("NL_ALERT_REQ");
        case NL_T90SWITCH_IND                    : return ("NL_T90SWITCH_IND");
        case NL_CR_FREE_REQ                      : return ("NL_CR_FREE_REQ");
        case NL_CR_FREE_IND                      : return ("NL_CR_FREE_IND");
#       if defined(T1)
        case NL_T1_TRACE_IND                     : return ("NL_T1_TRACE_IND");
#       endif /* defined(T1) */
        case TRACE_IND                           : return ("TRACE_IND");
        case GSM_IND                             : return ("GSM_IND");
        case TIMER_IND                           : return ("TIMER_IND");
        case TIMER2_IND                          : return ("TIMER2_IND");
        case DTMF_IND                            : return ("DTMF_IND");
        case HOLD_REQ                            : return ("HOLD_REQ");
        case HOLD_IND                            : return ("HOLD_IND");
        case NOTIFY_IND                          : return ("NOTIFY_IND");
        case SUSPEND_REQ                         : return ("SUSPEND_REQ");
        case SUSPEND_IND                         : return ("SUSPEND_IND");
        case RESUME_REQ                          : return ("RESUME_REQ");
        case RESUME_IND                          : return ("RESUME_IND");
        case ECT_REQ                             : return ("ECT_REQ");
        case ECT_IND                             : return ("ECT_IND");
        case PTY3_BEGIN_REQ                      : return ("3PTY_BEGIN_REQ");
        case PTY3_BEGIN_IND                      : return ("3PTY_BEGIN_IND");
        case PTY3_END_REQ                        : return ("3PTY_END_REQ");
        case PTY3_END_IND                        : return ("3PTY_END_IND");
        case SUPPLSERVICE_REQ                    : return ("SUPPLSERVICE_REQ");
        case SUPPLSERVICE_IND                    : return ("SUPPLSERVICE_IND");
        case SUPPLSERVICE_RESP                   : return ("SUPPLSERVICE_RESP");
    }
    return ("unkown MSG");
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *CAPIMSGTYPE(int Typ) {
    switch (Typ) {
        case CAPI_ALERT:                     return ("CAPI_ALERT");
        case CAPI_CONNECT:                   return ("CAPI_CONNECT");
        case CAPI_CONNECT_ACTIVE:            return ("CAPI_CONNECT_ACTIVE");
        case CAPI_CONNECT_B3_ACTIVE:         return ("CAPI_CONNECT_B3_ACTIVE");
        case CAPI_CONNECT_B3:                return ("CAPI_CONNECT_B3");
        case CAPI_CONNECT_B3_T90_ACTIVE:     return ("CAPI_CONNECT_B3_T90_ACTIVE");
        case CAPI_DATA_B3:                   return ("CAPI_DATA_B3");
        case CAPI_DISCONNECT_B3:             return ("CAPI_DISCONNECT_B3");
        case CAPI_DISCONNECT:                return ("CAPI_DISCONNECT");
        case CAPI_FACILITY:                  return ("CAPI_FACILITY");
        case CAPI_INFO:                      return ("CAPI_INFO");
        case CAPI_LISTEN:                    return ("CAPI_LISTEN");
        case CAPI_MANUFACTURER:              return ("CAPI_MANUFACTURER");
        case CAPI_RESET_B3:                  return ("CAPI_RESET_B3");
        case CAPI_SELECT_B_PROTOCOL:         return ("CAPI_SELECT_B_PROTOCOL");
    }
    return ("UNKNOWN CAPI-MSG ");
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *CAPIMSGREQTYPE(int Typ) {
    switch (Typ) {
        case CAPI_REQ:      return ("_REQ");
        case CAPI_CONF:     return ("_CONF");
        case CAPI_IND:      return ("_IND");
        case CAPI_RESP:     return ("_RESP");
    }
    return ("_???");
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *CAPI11MSGTYPE(int Typ) {
    switch (Typ) {
        case 0x02                         :  return ("CAPI11_CONNECT");
        case 0x09                         :  return ("CAPI11_CONNECT_INFO");
        case 0x06                         :  return ("CAPI11_GET_PARAMS");
        case 0x85                         :  return ("CAPI11_GET_B3_PARAMS");
        case 0x87                         :  return ("CAPI11_HANDSET");
        case 0x03                         :  return ("CAPI11_CONNECT_ACTIVE");
        case 0x83                         :  return ("CAPI11_CONNECT_B3_ACTIVE");
        case 0x82                         :  return ("CAPI11_CONNECT_B3");
        case 0x08                         :  return ("CAPI11_DATA");
        case 0x86                         :  return ("CAPI11_DATA_B3");
        case 0x84                         :  return ("CAPI11_DISCONNECT_B3");
        case 0x04                         :  return ("CAPI11_DISCONNECT");
        case 0x07                         :  return ("CAPI11_INFO");
        case 0x05                         :  return ("CAPI11_LISTEN");
        case 0x81                         :  return ("CAPI11_LISTEN_B3");
        case 0xff                         :  return ("CAPI11_MANUFACTURER");
        case 0x01                         :  return ("CAPI11_RESET_B3");
        case 0x40                         :  return ("CAPI11_SELECT_B2_PROTOCOL");
        case 0x80                         :  return ("CAPI11_SELECT_B3_PROTOCOL");
    }
    return ("UNKNOWN CAPI11-MSG ");
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *CAPI11MSGREQTYPE(int Typ) {
    switch (Typ) {
        case 0:             return ("_REQ");
        case 1:             return ("_CONF");
        case 2:             return ("_IND");
        case 3:             return ("_RESP");
    }
    return ("_???");
}

#endif
