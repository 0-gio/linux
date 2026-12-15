/*---------------------------------------------------------------------------*\

 * $Id: d3_hndlr.c 1.11 2000/07/10 14:23:06Z HJOrtmann Exp $

 * $Log: d3_hndlr.c $
 * Revision 1.11  2000/07/10 14:23:06Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.10  1999/08/18 14:07:28Z  HJOrtmann
 * - HJO: D3_Interface fix setzen
 * Revision 1.9  1999/03/02 13:02:18Z  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.8  1998/11/18 12:08:14  HJOrtmann
 * - HJO/MaPom: void D3_hndlr(), extern E1
 * Revision 1.7  1998/11/18 10:06:00  DFriedel
 * - Diego/HJO: e1_gsm.h raus
 * Revision 1.6  1998/11/02 14:14:46  HJOrtmann
 * - KL: Ressourcen CAPI<-->D3 dynamisch
 * Revision 1.5  1997/11/28 15:56:15  HJOrtmann
 * - HJO/MP: Causewert korrigieren nach CAPI2.0
 * Revision 1.4  1997/08/27 09:15:55  HJOrtmann
 * - HJO/MP: S10 für M1/2 vorbereitet
 * Revision 1.3  1997/08/22 13:37:18  HJOrtmann
 * - HJO/MaPom: Änderungen für S10 (demnächst auch S3/4)
 * Revision 1.1  1997/03/06 11:47:57  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include <stdio.h>

#include "queues.h"
#include "d3data.h"
#include "d3_data.h"
#include "d3_scan.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "dss1\_d3cause.h"
#include "channel.h"
#include "utils/lower.h"
#include "mytimer.h"
#include "cip.h"
#include "gsm.h"
#include "d3_hndlr.h"
#include "mem_sub.h"

extern char *MSGTYPE(int);

#if defined(MOBILE) 

extern unsigned int AnalyseSetupMessage(D3_INFO *pInfo, unsigned char *msg, unsigned int msg_len);
extern unsigned char *GetNewGSMBCElement(void);

/*-------------------------------------------------------------------------------------*\
    in der Ebene 1 (gsm) definiert
\*-------------------------------------------------------------------------------------*/
extern unsigned int _e1DoDisconnect(void);
extern unsigned int _e1DoConnect(char *TelefonNumber);
extern unsigned int _e1AnswerCall(unsigned int reason, unsigned char *BC);

static struct _gsm_d3 {
    PLCI plci;
    char CalledPartyNumber[CAP20_ADDRESS_LEN + 1];
    unsigned int Connected;
    unsigned int Betriebsart;
} D;

/*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
static D3_SETUP_INFO MUST_NOT_BE_USED;
void    *pD3_CAPIParam = &MUST_NOT_BE_USED;
#else
void    *pD3_CAPIParam;
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_INFO *AllocD3Info(void) {
    D3_INFO *pD3Info;

    pD3Info = MEM_SubAlloc( NULL, sizeof(D3_INFO) );
    if (pD3Info != 0)
        memset( pD3Info, 0, sizeof(D3_INFO) );
    return pD3Info;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FreeCAPIParams(void) {
    MEM_SubFree(NULL, pD3_CAPIParam);
#   if !defined(NDEBUG)
    pD3_CAPIParam = &MUST_NOT_BE_USED;
#   endif
}

/*---------------------------------------------------------------------------*\
    Setzen eines Ebene 3 Timers pro plci und Ebene
    ACHTUNG: der Z„hler fr Wiederholungen  wird miábraucht, um den
         entsprechenden PLCI zu erkennen !!!
\*---------------------------------------------------------------------------*/
void D3_SETTIMER(int State) {
/*     D3_SetTimer((BYTE) D3Data.plci, D3_Timer(State), (BYTE) (State + 1)); */
#if !defined(NDEBUG)
       CA_PRINTF("D3_SETTIMER=%x ignored\n", State);
#endif /*--- #if !defined(NDEBUG) ---*/
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_SetErrorLayer(int Reason) {
    if (! D3_ReleaseReason) {
        D3_ReleaseReason = Reason & 0xFF00;
        D3_ReleaseCause  = Reason & 0x00FF;
	if ((D3_ReleaseCause & 0x80) == 0x80) {
        	D3_ReleaseCause  = 0x00FF;
	}
	else {
        	D3_ReleaseCause  |= 0x0080;
	}
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_ProtocolInit(void) {
    memset(&D, 0, sizeof(D));
    D3Data.plci = NO_PLCI;
    D.plci    = NO_PLCI;
#if !defined(NDEBUG)
    CA_PUTS("D3_ProtocolInit() done\n");
#endif /*--- #if !defined(NDEBUG) ---*/
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_Handler(void) {
    unsigned int msg, param, param2, Bchan;
    unsigned int ret;
    unsigned long CIPmask;
    static D3_INFO tmp_Info;
    PLCI tmp_plci;
    struct _charging_info_increment *charging_info_increment;
    struct _charging_info_change    *charging_info_change;

    msg = D3_Dequeue32(&param, &param2, &Bchan);

#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   else
    D3_ChanId = (int) 0x80;
    D3_Interface = (int) ChM_GetChannelNr(D3_ChanId);
#   endif

#if !defined(NDEBUG)
    CA_PRINTF("D3_Dequeue32(%s, 0x%x) (D.plci=%d)\n", MSGTYPE(msg), param, D.plci);
#endif /*--- #if !defined(NDEBUG) ---*/

    switch(msg) {
/*---        case DL_RELEASE_CONF: ----*/
        case DL_RELEASE_IND:   /*----- cmd = 'x' || 'n' || 'b' -----*/
               if(D.plci != NO_PLCI) {
                D3_SetTransAction(D.plci);
                   D3_SetErrorLayer(param);
                if(D.Connected)
                    CAPI_DEnqueue32(DL_DEAKT_REQ, D3Data.plci, 0, ChC_IsDChan0);
                CAPI_DEnqueue32(NL_RELEASE_IND, D3Data.plci, 0, ChC_IsDChan0);
                D3_CRFree();
                D.plci = NO_PLCI;
                D.Connected = FALSE;
#if !defined(NDEBUG)
            } else {
                CA_PRINTF("D3:DL_RELEASE_IND: no plci\n");
#endif /*--- #if !defined(NDEBUG) ---*/
               } 
            break;

        case DL_ESTABLISH_CONF: {
            D3_INFO *pD3Info;
            /*----- outgoing or answer on incomming call -----*/
            if(D.plci != NO_PLCI) {
                D3_SetTransAction(D.plci);
                if(!D3_BAlloc(1, TRUE)) {
                    CAPI_DEnqueue32(DL_AKT_REQ, D.plci, D3_BCh, ChC_IsDChan0);
                    pD3Info = AllocD3Info();
                    CAPI_DEnqueue32(NL_ESTABLISH_IND, D.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
                    D.Connected = TRUE;
                } else {
#if !defined(NDEBUG)
                    CA_PRINTF("D3:DL_ESTABLISH_CONF: no plci --> disconnect \n");
#endif /*--- #if !defined(NDEBUG) ---*/
                    _e1DoDisconnect();
                }
            }
            break;
        }
        case DL_ESTABLISH_IND:    /*----- incomming call, ring -----*/

            if(D.plci != NO_PLCI) {
#if !defined(NDEBUG)
                CA_PUTS("D3_Dequeue32: DL_ESTABLISH_IND: double ESTABLISH_IND, ignore\n");
#endif /*--- #if !defined(NDEBUG) ---*/
                return;
            }

            memset (&tmp_Info, 0, sizeof(D3_INFO));
            ret = AnalyseSetupMessage(&tmp_Info, (unsigned char *)param, param2);
            if(ret) {
                if(ret == 2) /*--- ignore incomming call ---*/
                    return;
                /*--- reject incomming call ---*/
                _e1AnswerCall(0x3412, GetNewGSMBCElement()); /*--- no user responding ---*/
                return;
            }

            if (Message2CIP(tmp_Info.BC, tmp_Info.HLC, D3_CIPmask, &CIPmask) < 0) {
#if !defined(NDEBUG)
                CA_PUTS("D3_Dequeue32: DL_ESTABLISH_IND: Message2CIP: ignore frame\n");
#endif /*--- #if !defined(NDEBUG) ---*/
                _e1AnswerCall(0x3412, GetNewGSMBCElement()); /*--- no user responding ---*/
                return;
            }

            tmp_plci = D3_CRAlloc(-1);
            if(tmp_plci == NO_PLCI) {
#if !defined(NDEBUG)
                CA_PRINTF("D3:DL_ESTABLISH_IND: no plci --> ignored (second incomming call, old plci=%d)\n", D.plci);
#endif /*--- #if !defined(NDEBUG) ---*/
                _e1AnswerCall(0x3411, GetNewGSMBCElement()); /*--- user busy ---*/
                return;
            }

            D.plci = D3Data.plci = tmp_plci;
            _e1AnswerCall(0, GetNewGSMBCElement());
            break;

        case DL_ALERT_IND: {
            D3_INFO     *pD3Info;

            if(D.plci != NO_PLCI && D3_PLCIInUseByAppl == FALSE) {
                D3_SetTransAction(D.plci);
                pD3Info = AllocD3Info();
                memcpy(pD3Info, &tmp_Info, sizeof(tmp_Info));
                D3_PLCIInUseByAppl = TRUE;
                CAPI_DEnqueue32(NL_ACTIVATE_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
#if !defined(NDEBUG)
            } else {
                CA_PRINTF("D3:DL_ALERT_IND:%s%s ignored\n",
                    D.plci == NO_PLCI ? " no plci" : "",
                    D3_PLCIInUseByAppl == TRUE ? " PLCI in use by Appl" : ""
                );
#endif /*--- #if !defined(NDEBUG) ---*/
            }
            break;
        }
/*--------------------------------------------------------------------------*/
        case NL_ACTIVATE_RESP: /*----- incomming call annehmen -----*/
            assert (pD3_CAPIParam == &MUST_NOT_BE_USED);
            pD3_CAPIParam = QUEUE_Param2Ptr(param2);
            assert (pD3_CAPIParam != NULL);
            /*----- D.plci = param; -----*/
            _e1AnswerCall(0, NULL);
            FreeCAPIParams();
            break;

        case NL_ESTABLISH_REQ:
            assert (pD3_CAPIParam == &MUST_NOT_BE_USED);
            pD3_CAPIParam = QUEUE_Param2Ptr(param2);
            assert (pD3_CAPIParam != NULL);
            if(param == NO_PLCI) {
#if !defined(NDEBUG)
                CA_PUTS("NL_ESTABLISH_REQ: with no PLCI\n");
#endif
                FreeCAPIParams();
                return;
            }

            /*--- keine calls zulassen wenn ein call activ ist ---*/
            if(D.Connected == TRUE) {
                D3_SetTransAction(param);
                   D3_SetErrorLayer(0x342C); /*--- requested channel not avail ---*/
                if(D.Connected)
                    CAPI_DEnqueue32(DL_DEAKT_REQ, param, 0, ChC_IsDChan0);
                CAPI_DEnqueue32(NL_RELEASE_IND, D3Data.plci, 0, ChC_IsDChan0);
                D3_CRFree();
                FreeCAPIParams();
                return;
            }

            D3_SetTransAction(param);
            D.plci = D3Data.plci = param;
            memcpy(D.CalledPartyNumber, D3_CAPIParam.CalledPartyNumber + 2, D3_CAPIParam.CalledPartyNumber[0] - 1);
            D.CalledPartyNumber[D3_CAPIParam.CalledPartyNumber[0] - 1] = '\0';
#if !defined(NDEBUG)
            CA_PRINTF("D3_Dequeue: Connect to '%s'\n", D.CalledPartyNumber);
#endif
            _e1DoConnect(D.CalledPartyNumber);
            FreeCAPIParams();
            break;

        case NL_RELEASE_REQ:
            assert (pD3_CAPIParam == &MUST_NOT_BE_USED);
            pD3_CAPIParam = QUEUE_Param2Ptr(param2);
            assert (pD3_CAPIParam != NULL);
            _e1DoDisconnect();
            FreeCAPIParams();
            break;

        case NL_INFO_REQ:
            assert (pD3_CAPIParam == &MUST_NOT_BE_USED);
            pD3_CAPIParam = QUEUE_Param2Ptr(param2);
            assert (pD3_CAPIParam != NULL);

            FreeCAPIParams();
            break;

/*--------------------------------------------------------------------------*/
        case DL_DATA_IND: 
            switch(param) {
                case GSM_FACI_CHARGING_INFO: /*--- charging info, tarifwechsel ---*/
                    charging_info_change = (struct _charging_info_change *)param2;
#if !defined(NDEBUG)
                    CA_PRINTF("%s: %d %s: %d %s: %d %s: %d %s: %d %s: %d %s: %d\n",
                        "UnitsPerInterval",
                        charging_info_change->u.GSM224.UnitsPerInterval,
                        "SecondsPerInterval",
                        charging_info_change->u.GSM224.SecondsPerInterval,
                        "ScalingFactor",
                        charging_info_change->u.GSM224.ScalingFactor,
                        "UnitIncrement",
                        charging_info_change->u.GSM224.UnitIncrement,
                        "UnitsPerDataInterval",
                        charging_info_change->u.GSM224.UnitsPerDataInterval,
                        "SegmentsDataPerInterval",
                        charging_info_change->u.GSM224.SegmentsDataPerInterval,
                        "InitialSecondsInterval",
                        charging_info_change->u.GSM224.InitialSecondsInterval
                    );
#endif
                    break;
                case GSM_FACI_CHARGING_CHARGE: {/*--- charging info, increment ---*/
                    D3_INFO *pD3Info;
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_CHARGING_CHARGE");
#endif /*--- #if !defined(NDEBUG) ---*/
                    charging_info_increment = (struct _charging_info_increment *)param2;
                    pD3Info = AllocD3Info();
                    pD3Info->ChargingAvailable = TRUE;
                    pD3Info->ChargingCurrency  = charging_info_increment->ccm1;
                    CAPI_DEnqueue32(NL_INFO_IND, D3Data.plci, QUEUE_Ptr2Param(pD3Info), ChC_IsDChan0);
                    break;
                }
                case GSM_FACI_RX_LEVEL:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_RX_LEVEL");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_BATTERIE_LEVEL:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_BATTERIE_LEVEL");
#endif /*--- #if !defined(NDEBUG) ---*/
                case GSM_FACI_HANDY_SERIAL_NUMBER:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_HANDY_SERIAL_NUMBER");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_HANDY_VERSION:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_HANDY_VERSION");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_HANDY_MODEL:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_HANDY_MODEL");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_HANDY_MANUFACTURER:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_HANDY_MANUFACTURER");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_HANDY_NETZ_STATUS:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_HANDY_NETZ_STATUS");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_RECEIVE_SMS:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_RECEIVE_SMS");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_SEND_SMS:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_SEND_SMS");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;

                case GSM_FACI_LIST_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_LIST_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_OPEN_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_OPEN_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_CLOSE_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_CLOSE_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_READ_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_READ_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_WRITE_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_WRITE_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_CLEAR_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_CLEAR_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
                case GSM_FACI_DAIL_PHONE_BOOK:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_DAIL_PHONE_BOOK");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;

                case GSM_FACI_PIN:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_PIN");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;

                case GSM_FACI_AT_COMMAND:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_AT_COMMAND");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;

                case GSM_FACI_SIEMENS_READ:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_SIEMENS_READ");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;

#if defined(SAPI_1_INFO)
                case GSM_FACI_SAPI_0x01:
#if !defined(NDEBUG)
                    CA_PRINTF("GSM_FACI_SAPI_0x01");
#endif /*--- #if !defined(NDEBUG) ---*/
                    goto GsmIndAbsenden;
#endif /*--- #if defined(SAPI_1_INFO) ---*/

GsmIndAbsenden:
                    if(param2 == 0) {
                        static struct _GSMError GSMError;
                        GSMError.Function = param;
                        GSMError.Cause    = GSM_ERROR_NO_MEMORY;
                        GSMError.explain  = (unsigned char *)"discovered by gsm d3";
#if !defined(NDEBUG)
                        CA_PRINTF("param2=<null>\n");
#endif /*--- #if !defined(NDEBUG) ---*/
                        CAPI_DEnqueue32(GSM_IND, GSM_FACI_ERROR, (unsigned int)&GSMError, ChC_IsDChan0);
                    } else {
#if !defined(NDEBUG)
                        CA_PRINTF("param2=%X\n", param2);
#endif /*--- #if !defined(NDEBUG) ---*/
                        CAPI_DEnqueue32(GSM_IND, param, param2, ChC_IsDChan0);
                    }
                    break;


            }
            break;

        case TIMER_IND:
            if(D.plci == (PLCI)param) {
                if(_e1DoConnect(D.CalledPartyNumber)) {
                    D3_Enqueue32(DL_RELEASE_IND, D3_ChannelBusy | 0x3400, 0, ChC_IsDChan0);
#if !defined(NDEBUG)
                    CA_PRINTF("DL_TIMER_IND: second change connect failed\n");
#endif
                }
#if !defined(NDEBUG)
            } else {
                CA_PRINTF("DL_TIMER_IND: plci %X != param %X (ignored)\n");
#endif
            }
            break;


        case NL_DEACTIVATE_REQ:
            _e1DoDisconnect();
            break;

#if !defined(NDEBUG)
        default:
            CA_PRINTF("D3_Dequeue32: Msg %s (ignored)\n", MSGTYPE(msg));
#endif /*--- #if !defined(NDEBUG) ---*/
    }
    return;
}


#endif
