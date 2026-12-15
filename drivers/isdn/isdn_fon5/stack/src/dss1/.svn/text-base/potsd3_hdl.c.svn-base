/*---------------------------------------------------------------------------*\
 * $Id: potsd3_hdl.c 1.27 2006/07/19 07:31:20Z strevisany Exp $

 * $Log: potsd3_hdl.c $
 * Revision 1.27  2006/07/19 07:31:20Z  strevisany
 * Revision 1.26  2006/07/18 10:29:13Z  strevisany
 * - CalledPartyNumber national/international richtig auswerten
 * Revision 1.25  2006/06/27 14:26:32Z  strevisany
 * Revision 1.24  2006/04/19 06:33:22Z  strevisany
 * Revision 1.23  2005/11/24 11:52:54Z  strevisany
 * - Spezieler Ton bei Fallback VOIP->PSTN
 * Revision 1.22  2005/11/07 12:00:39Z  strevisany
 * Revision 1.21  2005/09/16 11:24:46Z  strevisany
 * - POTS-Fix Externer FLASH killt nicht mehr die POTS-Funktion
 * Revision 1.20  2005/06/21 09:49:56Z  strevisany
 * - einige Speicherfreigabefehler in Fehlerfällen berichtigt
 * Revision 1.19  2005/05/04 15:50:32Z  strevisany
 * - POTS-Flash richtig
 * Revision 1.18  2005/05/04 05:57:59Z  strevisany
 * - Letzte '#' filtern jetzt wirklich
 * Revision 1.17  2005/04/27 13:51:07Z  strevisany
 * - POTS-Flash implementiert
 * Revision 1.16  2005/03/24 07:02:38Z  strevisany
 * - Jetzt wird auch Alert nach oben gemeldet
 * Revision 1.15  2005/03/23 09:45:13Z  strevisany
 * Revision 1.14  2005/03/23 09:42:10Z  strevisany
 * Revision 1.13  2005/03/23 09:33:56Z  strevisany
 * Revision 1.12  2005/03/16 15:20:35Z  strevisany
 * - Pots hat kein CallProceeding -> immer 40s Timer beim Waehlen
 * Revision 1.11  2005/03/07 10:02:26Z  strevisany
 * - 3*SIP vorbereitet
 * Revision 1.10  2005/03/02 14:13:57Z  MPlein
 * -MP: dss1\d3n_etsi.h nach d3_etsi.h
 * Revision 1.9  2005/03/02 13:50:03Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.8  2005/02/24 13:50:25Z  strevisany
 * - neue Codec-Schnittstelle für POTS und Ubik2
 * Revision 1.7  2005/02/23 10:11:02Z  strevisany
 * Revision 1.6  2005/02/14 13:38:43Z  MPlein
 * -MP: Messagekodierung mit Etsi-Namen
 * Revision 1.5  2005/02/10 13:41:31Z  MPlein
 * -MP:Warnings
 * Revision 1.4  2005/02/09 14:18:54Z  MPlein
 * -KL/MP: Messages und Info-Elemente nach Etsi benannt
 * Revision 1.3  2005/02/03 14:55:12Z  MPlein
 * AllocD3Info() muss noch rein
 * Revision 1.2  2005/02/03 14:47:07Z  MPlein
 * -MP: Änderungen von Sven nachgezogen
 * Revision 1.1  2005/02/02 13:03:41Z  MPlein
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "bconsts.h"
#include "messages.h"
#include "channel.h"
#include "mytimer.h"
#include "mem_sub.h"
#include "d3data.h"
#include "d3_data.h"
#include "queues.h"
#include "cip.h"
#include "_d3cause.h"
#include "d3_scan.h"
#include "d3_hndlr.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "potsd3_hdl.h"
#include "d3_etsi.h"
#include "blk.h"
#include "lower.h"

#if defined(POTS_D_CHANNEL)

#if defined(FRITZX)
#include "manufx.h"
#endif
#if defined(FRITZX) && (CONFIG_FBOX_UBIK2 != 5)
#include "capidef.h"
#include "pots.h"
#else
#define POTS_Set_Timeslot(rx, tx)
#define POTS_ReleaseReq()
#define POTS_RejectReq()
#define POTS_EstablishReq_outgoing()
#define POTS_EstablishReq_Incomming()
#define POTS_DialNumber(nr, len)
#endif

/*--- #define DEBUG ---*/
/*--- #define CA_PRINTF(args...) printk("<3>" args) ---*/
extern D3_SETUP_INFO DEFAULTCapiParam;
static PLCI UsedPOTS_PLCI = NO_PLCI;
static PLCI UsedPOTS_HOLD_PLCI = NO_PLCI;
static D3_SupplServiceSETUP_INFO *pD3_SuppServParam;

static char POTS_Flash[5] = "!2--"; /* Standart T-Com Flash 200ms */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_INFO *AllocD3Info(void) {
    D3_INFO *pD3Info;

    pD3Info = (D3_INFO *)MEM_SubAlloc( NULL, sizeof(D3_INFO) );
    if (pD3Info != 0) {
        memcpy( pD3Info, &D3_MsgDataCAPIINFO, sizeof(D3_INFO) );
        pD3Info->BChan = D3_BCh;
    }
    return pD3Info;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_INFO *AllocSIPInfo(void) {
    D3_INFO *pD3Info;
    pD3Info = (D3_INFO *)MEM_SubAlloc( NULL, sizeof(D3_INFO) );
    if (pD3Info != 0) {
    	memset (pD3Info, 0, sizeof (D3_INFO));
        pD3Info->BChan = D3_BCh;
    }
    return pD3Info;
}

/*---------------------------------------------------------------------------*\
 * Alloziiert einen neuen IC-Kanal
 * Returnwerte wie bei D3_CheckCHI:
 *              0 : ok
 *              -1: B-Kanal schon in Benutzung, ...
 *              -2: kein freier B-Kanal
\*---------------------------------------------------------------------------*/
extern unsigned int BLK_TestForFreeHWChannel(unsigned int BChan);
static int D3_ICAlloc(void) {

    int BChannel, i;

    if (D3Data.plci == NO_PLCI) return -1;
    if (D3_BCh != -1) {
		if (D3_Interface != POTS_D_CHANNEL) return 0;
		BChannel = D3_BCh; /* bevorzugt, wegen FLASH */
	} else {
		BChannel = (D3_Interface*D_MAX_CHANs);
	}
    if ((unsigned)BChannel >= D3_MAX_BCHAN) {
        return -1;
    }
	for (i = 0; i < D_MAX_CHANs; i++, BChannel++) {
		if (D3Data.BChannelUsedByPLCI[BChannel] == NO_PLCI) {
			if ((BLK_TestForFreeHWChannel(BChannel) != 0)
				|| (D3_Interface == POTS_D_CHANNEL) /* dann geht eben spaeter kein MOH bei den Telefonen */
				) {
				/*----- Kanal belegen -----*/
				D3Data.BChannelUsedByPLCI[BChannel] = D3Data.plci;
				D3_BCh = BChannel;
				D3_BKanal = BCH_ALLOCATED;
				return 0;
			}
			return -2;
		}
		if (D3_Interface == POTS_D_CHANNEL) return -2; /* wenn POTS und SIP, bekommt POTS auch nur 1 BChannel */
	}

	return -2;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int D3_BIncommingEarlyB3 (int Progress) {
    if (D3Data.plci == NO_PLCI) return -1;
    if (D3_BCh == -1) return 0;

	if ((D3_BKanal == BCH_EARLY_B3_PROGRESS) || (D3_BKanal == BCH_ALLOCATED)) {
		B1_Enqueue32(PH_EARLYB3_REQ, Progress, 0, D3_BCh);
		D3_BKanal = (Progress) ? BCH_EARLY_B3_PROGRESS : BCH_ALLOCATED;
		return 0;
	} else if (D3_BKanal == BCH_ACTIVATED) {
		B1_Enqueue32(PH_EARLYB3_REQ, Progress, 0, D3_BCh);
		return 0;
	}
    return -1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FreeCAPIParams(void) {
    MEM_SubFree(NULL, pD3_CAPIParam);
    pD3_CAPIParam = &DEFAULTCapiParam;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void D3_STOPTIMER(PLCI plci) {
    if (plci != NO_PLCI)
        D3_SetTimer(D3_ChanId, 0, 0, (BYTE) plci, 0);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void POTS_EstablishConf(unsigned Cause) {
    D3_SETUP_INFO   *pD3SetupInfo;
	PLCI plci = UsedPOTS_PLCI; 

	if (plci == NO_PLCI) {
		plci = UsedPOTS_HOLD_PLCI; 
		if (plci == NO_PLCI) {
			return;
		}
	}

    pD3SetupInfo = (D3_SETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SETUP_INFO) );
    if (pD3SetupInfo == 0) return;
    memset( pD3SetupInfo, 0, sizeof(D3_SETUP_INFO) );
    pD3SetupInfo->RejCause = Cause;

    D3_Enqueue32 (DL_ESTABLISH_IND, plci, QUEUE_Ptr2Param(pD3SetupInfo), ChM_CreateChanId(ChC_DChanId, POTS_D_CHANNEL));
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned POTS_IncomingInd(char *Rufnummer) {
    D3_SETUP_INFO   *pD3SetupInfo;

    pD3SetupInfo = (D3_SETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SETUP_INFO) );
    if (pD3SetupInfo == 0) return 1;
    memset( pD3SetupInfo, 0, sizeof(D3_SETUP_INFO) );
    if (Rufnummer != NULL) {
    	switch (Rufnummer[0]) {
    	case 0:
			pD3SetupInfo->CallingPartyNumber[2] = 0xC0; /* unavailable -> Start self detection */
    		break;
    	case 'F':
			if (UsedPOTS_PLCI != NO_PLCI) {
				D3CALL * D3Call = D3_GetTransAction (UsedPOTS_PLCI);
				if (D3Call->State == 10) {
    				D3_INFO *D3Info = AllocSIPInfo();
					if (D3Info != 0) {
#		              	if defined (DEBUG)
						/*--- CA_PRINTF("FAX detected PLCI(%u)\n", plci); ---*/
#		          		endif
						D3Info->Display[0] = 3;
						D3Info->Display[1] = 'F';
						D3Info->Display[2] = 'A';
						D3Info->Display[3] = 'X';
						CAPI_DEnqueue32(NL_INFO_IND, UsedPOTS_PLCI, QUEUE_Ptr2Param(D3Info), ChM_CreateChanId(ChC_DChanId, POTS_D_CHANNEL));
					}
				}
			}
			return 0;
    	case 'P':
			pD3SetupInfo->CallingPartyNumber[2] = 0xA0; /* restricted */
			pD3SetupInfo->SendingComplete = 1;
    		break;
		default:
			if ((Rufnummer[0] < '0') || (Rufnummer[0] > '9')) {
				pD3SetupInfo->CallingPartyNumber[2] = 0xC0; /* unavailable */
				pD3SetupInfo->SendingComplete = 1;
    			break;
			}
    	case '*':
    	case '#':
			strncpy(&(pD3SetupInfo->CallingPartyNumber[3]), Rufnummer, CAP20_ADDRESS_LEN - 3);
			pD3SetupInfo->CallingPartyNumber[2] = 0x80;
			pD3SetupInfo->SendingComplete = 1;
    		break;
		}
		pD3SetupInfo->CallingPartyNumber[1] = 0x00;
		pD3SetupInfo->CallingPartyNumber[CAP20_ADDRESS_LEN] = 0;
		pD3SetupInfo->CallingPartyNumber[0] = strlen(&(pD3SetupInfo->CallingPartyNumber[3])) + 2;
	}
    D3_Enqueue32 (DL_UNIT_DATA_IND, NO_PLCI, QUEUE_Ptr2Param(pD3SetupInfo), ChM_CreateChanId(ChC_DChanId, POTS_D_CHANNEL));
    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned POTS_IncomingCLID(int BChan, char *Rufnummer) {
    D3_SETUP_INFO   *pD3SetupInfo;

	if (UsedPOTS_PLCI == NO_PLCI) {
#       if defined (DEBUG)
		CA_PRINTF("Error POTS PLCI nicht in Benutzung!!!\n");
#       endif
		return 3;
	}
	if (D3_GetTransAction(UsedPOTS_PLCI)->BCh != (BCHAN)BChan) {
#       if defined (DEBUG)
		CA_PRINTF("Error POTS BCh(%d) != BChan(%d) nicht in benutzung!!!\n", D3_GetTransAction(UsedPOTS_PLCI)->BCh, BChan);
#       endif
		return 2;
	}
	if (D3_GetTransAction(UsedPOTS_PLCI)->InUseByAppl) {
#       if defined (DEBUG)
		CA_PRINTF("Error POTS BCh(%d) incomming schon an Appl gemeldet!!!\n", D3_GetTransAction(UsedPOTS_PLCI)->BCh);
#       endif
		return 1;
	}

    pD3SetupInfo = (D3_SETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SETUP_INFO) );
    if (pD3SetupInfo == 0) return 1;
    memset( pD3SetupInfo, 0, sizeof(D3_SETUP_INFO) );
    if (Rufnummer != NULL) {
    	switch (Rufnummer[0]) {
    	case 0:
			pD3SetupInfo->CallingPartyNumber[2] = 0xC0; /* Timeout unavailable -> Connect Ind only if Ring */
    		break;
    	case 'P':
			pD3SetupInfo->CallingPartyNumber[2] = 0xA0; /* restricted */
			pD3SetupInfo->SendingComplete = 1;
    		break;
		default:
			if ((Rufnummer[0] < '0') || (Rufnummer[0] > '9')) {
				pD3SetupInfo->CallingPartyNumber[2] = 0xC0; /* unavailable */
				pD3SetupInfo->SendingComplete = 1;
    			break;
			}
    	case '*':
    	case '#':
			strncpy(&(pD3SetupInfo->CallingPartyNumber[3]), Rufnummer, CAP20_ADDRESS_LEN - 3);
			pD3SetupInfo->CallingPartyNumber[2] = 0x80;
			pD3SetupInfo->SendingComplete = 1;
    		break;
		}
		pD3SetupInfo->CallingPartyNumber[1] = 0x00;
		pD3SetupInfo->CallingPartyNumber[CAP20_ADDRESS_LEN] = 0;
		pD3SetupInfo->CallingPartyNumber[0] = strlen(&(pD3SetupInfo->CallingPartyNumber[3])) + 2;
	}
    D3_Enqueue32 (DL_DATA_IND, UsedPOTS_PLCI, QUEUE_Ptr2Param(pD3SetupInfo), ChM_CreateChanId(ChC_DChanId, POTS_D_CHANNEL));
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void HandlePots(PLCI plci)
{
    /* Sonderbehandlung für Analoge-Telefonie (POTS) */
    D3_INFO *D3Info;
	static D3_INFO *pD3PotsSetupInfo[D3_MAXX_PLCI];

	if (D3_Msg.Msg == TIMER_IND) {
		plci = TimerGetParam(plci);
	}
	if (D3_Msg.Msg == TIMER2_IND) {
		/* D2_ON Timer wird ignoriert */
		return;
	}
	if (D3_Msg.Msg == DL_UNIT_DATA_IND) {

		if (plci != NO_PLCI) { /* ??? */
			pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
			FreeCAPIParams();
			return;
		}
		if (UsedPOTS_PLCI == NO_PLCI) {
			if (UsedPOTS_HOLD_PLCI == NO_PLCI) {
				plci = D3_CRAlloc(D3_GetNewCallReference());
				if (plci == NO_PLCI) {
					pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
					FreeCAPIParams();
					return;
				}
				D3_3PTYReqPLCI = NO_PLCI;
				D3_AuxState = 0;
				D3_State = 0; 
            	D3_FacRequestPending = FAC_NOTHING;
			} else {
#           	if defined (DEBUG)
				CA_PRINTF("DL_UNIT_DATA_IND ignored UsedPOTS_PLCI == NO_PLCI, UsedPOTS_HOLD_PLCI == (%u)\n",UsedPOTS_HOLD_PLCI);
#           	endif
				pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
				FreeCAPIParams();
				return;
                /*--- plci = UsedPOTS_HOLD_PLCI; ---*/ /* wird unten analysiert */
                /*--- UsedPOTS_HOLD_PLCI = NO_PLCI; ---*/
			}
			UsedPOTS_PLCI = plci;
		} else {
			plci = UsedPOTS_PLCI; /* wird unten analysiert */
		}
	}

    if (plci >= D3_MAX_PLCI) {
		pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
		assert (pD3_CAPIParam != NULL);
    	if (plci > D3_MAXX_PLCI) {
#       	if defined (DEBUG)
			CA_PRINTF("Unhandled Message (%x) mit POTS Kennung illegalem plci(%u)\n", D3_Msg.Msg, plci);
#       	endif
			FreeCAPIParams();
    		return;
		}
		if (D3_Msg.Msg == NL_INFO_REQ) {
#       	if defined (DEBUG)
			CA_PRINTF("POTS NL_INFO_REQ: %s\n", &D3_CAPIParam.CalledPartyNumber[2]);
#       	endif
			if ((D3_CAPIParam.CalledPartyNumber[0] == 3) && (D3_CAPIParam.CalledPartyNumber[2] == '!')) {
				if ((D3_CAPIParam.CalledPartyNumber[3] >= '0') && (D3_CAPIParam.CalledPartyNumber[3] <= '9')) {
					POTS_Flash[1] = (char)D3_CAPIParam.CalledPartyNumber[3];
				}
			}
        /*--- } else if (D3_Msg.Msg == SUPPLSERVICE_REQ) { ---*/
            /*--- D3_SetTransAction(plci); ---*/
            /*--- goto SupplementaryService; ---*/
        }
#       if defined (DEBUG)
		else {
            CA_PRINTF("Unhandled Message (%x) mit POTS Kennung plci(%u)\n", D3_Msg.Msg, plci);
		}
#       endif
		FreeCAPIParams();
		return;
	}
    D3_SetTransAction(plci);
	if (!D3_PLCIInUseByD3) {
#       if defined (DEBUG)
		CA_PRINTF("Unhandled Message (%x) mit POTS Kennung unbenutztem plci(%u)\n", D3_Msg.Msg, plci);
#       endif
		pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
		assert (pD3_CAPIParam != NULL);
		FreeCAPIParams();
		return;
	}

	pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
/*--- SupplementaryService: ---*/
	assert (pD3_CAPIParam != NULL || D3_Msg.Msg == NL_DEACTIVATE_REQ ||
			D3_Msg.Msg == NL_ESTABLISH_RESP || D3_Msg.Msg == TIMER_IND);
    switch (D3_Msg.Msg) {
    case NL_ESTABLISH_REQ: {
		int i;

#       if defined (DEBUG)
		CA_PRINTF("NL_ESTABLISH_REQ PLCI(%u)\n", plci);
#       endif
        if (Message2CIP(D3_CAPIParam.BC, D3_CAPIParam.HLC, 0x00000012, NULL) > 0) { /* SPEECH, Audio 3,1 KHz */
            /* POTS Verbindungsaufbau */

			if ((D3_CAPIParam.CalledPartyNumber[0] > 1) && (D3_CAPIParam.CalledPartyNumber[2] == '!')) { 
				if (UsedPOTS_PLCI == NO_PLCI) {
					UsedPOTS_PLCI = UsedPOTS_HOLD_PLCI; 
					UsedPOTS_HOLD_PLCI = NO_PLCI;
				} else if (UsedPOTS_HOLD_PLCI != NO_PLCI) {
					D3_LastCause = D3_NoChannelAvail;
					goto POTS_RELEASE_AT_SETUP;
				}
				if (UsedPOTS_PLCI != NO_PLCI) {
					D3_SETUP_INFO   *pD3SetupInfo;
#           		if defined (DEBUG)
		            CA_PRINTF("Setup mit POTS FLASH %.*s\n", &(D3_CAPIParam.CalledPartyNumber[2]));
#           		endif
					pD3SetupInfo = (D3_SETUP_INFO *)MEM_SubAlloc( NULL, sizeof(D3_SETUP_INFO) );
					if (pD3SetupInfo) {
						int BCh;
						memset( pD3SetupInfo, 0, sizeof(D3_SETUP_INFO) );
    					D3_SetTransAction(UsedPOTS_PLCI);
						BCh = D3_BCh;
						if (BCh != -1) {
                			D3_BClose();
                			D3_BFree();
						}
						pD3SetupInfo->RejCause = rj_NormalCallClearing;
						D3_Enqueue32 (NL_RELEASE_REQ, UsedPOTS_PLCI, QUEUE_Ptr2Param(pD3SetupInfo), D3_ChanId);
    					D3_SetTransAction(plci);
						D3_BCh = BCh;
					} else {
						D3_LastCause = D3_NoChannelAvail;
						goto POTS_RELEASE_AT_SETUP;
					}
				}
			} else if (UsedPOTS_HOLD_PLCI != NO_PLCI) {
				D3_LastCause = D3_NoChannelAvail;
				goto POTS_RELEASE_AT_SETUP;
			} else if (UsedPOTS_PLCI != NO_PLCI) {

				D3_SetTransAction(UsedPOTS_PLCI);
				if ((D3_3PTYReqPLCI != NO_PLCI) || (D3_FacRequestPending != FAC_NOTHING) ||
					(D3_AuxState != 3) || (D3_State != 10)) {
					D3_SetTransAction(plci);
					D3_LastCause = D3_NoChannelAvail;
					goto POTS_RELEASE_AT_SETUP;
				}
				D3_SetTransAction(plci);
				POTS_DialNumber(POTS_Flash, 2);
				UsedPOTS_HOLD_PLCI = UsedPOTS_PLCI; 
			}

			D3_3PTYReqPLCI = NO_PLCI;
			D3_AuxState = 0;
            D3_FacRequestPending = FAC_NOTHING;
            switch (D3_ICAlloc()) {
			case 0:
#               if defined (DEBUG)
            	CA_PRINTF("Alloc IC Channel(%u)\n", D3_BCh);
#               endif
				break;
			case - 3:   /*----- kein B-Kanal angefordert !   -----*/
			case - 2:   /*----- kein freier B-Kanal !   -----*/
				D3_LastCause = D3_NoChannelAvail;
				goto POTS_RELEASE_AT_SETUP;
			case - 1:   /*----- B-Kanal wird benutzt !? -----*/
			default:
				D3_LastCause = D3_ChannelBusy;
				goto POTS_RELEASE_AT_SETUP;
			}
            D3Info = AllocSIPInfo();
            if (D3Info == 0) {
				D3_LastCause = D3_ResourceUnavail;
				goto POTS_RELEASE_AT_SETUP;
            }
			memcpy(D3Info->CalledPartyNumber, D3_CAPIParam.CalledPartyNumber, sizeof(D3Info->CalledPartyNumber));
            memcpy(D3Info->CalledPartySubaddress, D3_CAPIParam.CalledPartySubaddress, sizeof(D3Info->CalledPartySubaddress));
            memcpy(D3Info->CallingPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3Info->CallingPartyNumber));
            memcpy(D3Info->CallingPartySubaddress, D3_CAPIParam.CallingPartySubaddress, sizeof(D3Info->CallingPartySubaddress));
            /* Additional Info */
            memcpy(D3Info->KeypadFacility, D3_CAPIParam.KeypadFacility, sizeof(D3Info->KeypadFacility));
            memcpy(D3Info->UserUserData, D3_CAPIParam.UserUserData, sizeof(D3Info->UserUserData));
            memcpy(D3Info->FacilityDataArray, D3_CAPIParam.FacilityDataArray, sizeof(D3Info->FacilityDataArray));
            /* SendingComplete nicht einheitlich !!! */
            D3Info->SendingComplete[0] = (D3_CAPIParam.SendingComplete) ? IET_SENDING_COMPLETE : 0;
            /* benutzten Channel nach oben melden */
			D3Info->MessageTyp = MT_SETUP_ACKNOWLEDGE; /* Netztyp!!! */
			D3Info->ChannelInformation[0] = 3;
			D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
			D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
			D3Info->ChannelInformation[3] = (BYTE) (0xC0 | D3_BCh);

			D3_LastCause = 0;
			D3_State = 1; 
			UsedPOTS_PLCI = plci;
			POTS_EstablishReq_outgoing();

			D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER1);
			i = D3Info->CalledPartyNumber[0];
			if (i > 1) {
				if (D3Info->CalledPartyNumber[2] != '!') { 
					if ((D3Info->CallingPartyNumber[0] > 1) && (D3Info->CallingPartyNumber[2] & 0x20)) {
						POTS_DialNumber("*31#", 4); /* CLIR */
					}
					switch (D3Info->CalledPartyNumber[1] & 0x70) {
					case 0x10:  /*----- international number, add '00' -----*/
						POTS_DialNumber("00", 2);
						break;
					case 0x20:  /*----- national number, add '0' -----*/                            
#if defined(FRITZX)        
        				if ((Troja_Country != _COUNTRY_ESPAN_) && (Troja_Country != _COUNTRY_DK_) &&
        					(Troja_Country != _COUNTRY_LET_))
#endif        	
						{
							POTS_DialNumber("0", 1);
						}
                        break;
					}
					if ((i > 2) && (D3Info->CalledPartyNumber[i] == '#')) {
						/* '#' am Ende verhindern CallProceeding O2-Problem!!! */
						i--;
					}
				} else if ((i == 5) && (D3Info->CalledPartyNumber[i] == '#')) {
					D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
				}
				POTS_DialNumber(&D3Info->CalledPartyNumber[2], (i - 1));
			} else if (D3Info->KeypadFacility[0] > 0) {
				POTS_DialNumber(&D3Info->KeypadFacility[1], D3Info->KeypadFacility[0]);
			}
			assert(pD3PotsSetupInfo[plci] == NULL);
			pD3PotsSetupInfo[plci] = D3Info;
POTS_TEST_FOR_SENDING_COMPLETE:
			i = D3Info->CalledPartyNumber[0];
			if (D3Info->SendingComplete[0]) {
				/* '#' am Ende verhindern CallProceeding O2-Problem!!! */
				if (D3Info->CalledPartyNumber[2] != '!') { 
                	if ((i > 2) &&
                		(D3Info->CalledPartyNumber[i] == '#')) POTS_DialNumber("#", 1); /* Simuliere Sending Complete */
					POTS_DialNumber(0, 0); /* Nummer komplett */
				} else {
					if (D3Info->CalledPartyNumber[i] == '#') {
						POTS_DialNumber("-", 1); /* Nummer komplett */
					} else {
						POTS_DialNumber("#-", 2); /* Nummer komplett */
					}
				}
#               if defined (DEBUG)
            	CA_PRINTF("SENDING_COMPLETE: %.*s\n",i-1,&D3Info->CalledPartyNumber[2]);
#               endif
				if (D3Info->MessageTyp != MT_SETUP_ACKNOWLEDGE) { /* erste antwortist schon da */
					D3_SetTimer(D3_ChanId, 40/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
				}
			} else if (i > 1) {
#               if defined (DEBUG)
				CA_PRINTF("Collect_SENDING: %.*s\n",i-1,&D3Info->CalledPartyNumber[2]);
#               endif
				if (D3Info->MessageTyp != MT_SETUP_ACKNOWLEDGE) { /* erste antwortist schon da */
					if ((i == 4) && (D3Info->CalledPartyNumber[2] == '!')) { 
						D3_SetTimer(D3_ChanId, 3, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
					} else {
						D3_SetTimer(D3_ChanId, 40/* eigenlich nur 10 TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
					}
				}
			}
    		if (pD3_CAPIParam != &DEFAULTCapiParam)
        	    FreeCAPIParams();
            return;

        }
#       if defined (DEBUG)
        CA_PRINTF("NL_ESTABLISH_REQ reject (wrong CIP)\n", plci);
#       endif
		D3_LastCause = D3_BCnotImplemented;
		goto POTS_RELEASE_AT_SETUP;
    }
#       if defined(HOLD)
	case HOLD_REQ:
#       if defined (DEBUG)
		CA_PRINTF("HOLD_REQ PLCI(%u)\n", plci);
#       endif
		if ((UsedPOTS_PLCI != plci) || (D3_3PTYReqPLCI != NO_PLCI) ||
			(D3_FacRequestPending != FAC_NOTHING) || (D3_AuxState != 0) || (D3_State != 10)) {
			CAPI_DEnqueue32(HOLD_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else if (POTS_Flash[1] == '9') {
			CAPI_DEnqueue32(HOLD_IND, plci, 0x3603, D3_ChanId); /*--- notAvailable ---*/
		} else {
#       	if defined (DEBUG)
			CA_PRINTF("POTS Hold PLCI(%u)\n",plci);
#       	endif
			POTS_Set_Timeslot(OFFTIMESLOT, D3_BCh);
			CAPI_DEnqueue32(HOLD_IND, plci, 0, D3_ChanId);
			D3_BClose();
			D3_BFree();
			D3_AuxState = 3;
		}
		break;
	case RETRIEVE_REQ:
#       if defined (DEBUG)
		CA_PRINTF("RETRIEVE_REQ PLCI(%u)\n", plci);
#       endif
		if (((UsedPOTS_PLCI != plci) && (UsedPOTS_HOLD_PLCI != plci)) || 
			(D3_FacRequestPending != FAC_NOTHING) || (D3_AuxState != 3) || (D3_State != 10)) {
			CAPI_DEnqueue32(RETRIEVE_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else {
            switch (D3_ICAlloc()) {
			case 0:
#               if defined (DEBUG)
            	CA_PRINTF("Alloc IC Channel(%u)\n", D3_BCh);
#               endif
				break;
			case - 3:   /*----- kein B-Kanal angefordert !   -----*/
			case - 2:   /*----- kein freier B-Kanal !   -----*/
				CAPI_DEnqueue32(RETRIEVE_IND,
					plci,
					D3_NoChannelAvail | 0x80 | D3_REASON_DISCONNECTFROMNETWORK,
					D3_ChanId);
				D3_LastCause = D3_NoChannelAvail;
				goto POTS_RELEASE;
			case - 1:   /*----- B-Kanal wird benutzt !? -----*/
			default:
				CAPI_DEnqueue32(RETRIEVE_IND,
					plci,
					D3_ChannelBusy | 0x80 | D3_REASON_DISCONNECTFROMNETWORK,
					D3_ChanId);
				D3_LastCause = D3_ChannelBusy;
				goto POTS_RELEASE;
			}
			D3_3PTYReqPLCI = NO_PLCI;
			if (UsedPOTS_HOLD_PLCI == plci) {
				if (UsedPOTS_PLCI != NO_PLCI) {
            		D3_AuxState = 4;
            		D3_FacRequestPending = FAC_RETRIEVE;
					POTS_Flash[2] = '2'; /* R2 */
					POTS_DialNumber(POTS_Flash, 4);
					UsedPOTS_HOLD_PLCI = UsedPOTS_PLCI; 
					UsedPOTS_PLCI = plci;
					D3_SetTimer(D3_ChanId, 4, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER2);
					break;
				}
				UsedPOTS_HOLD_PLCI = UsedPOTS_PLCI; 
				UsedPOTS_PLCI = plci;
				POTS_EstablishReq_Incomming(); /* zur sicherheit, falls, versehentlich aufgelegt wurde */
			} 
			POTS_Set_Timeslot(D3_BCh, D3_BCh);
#       	if defined (DEBUG)
			if (D3_BOpen(FALSE) == 0) CA_PRINTF("POTS Retrieved PLCI(%u)\n",plci);
#			else
			D3_BOpen(FALSE);
#       	endif
			D3Info = AllocSIPInfo();
			if (D3Info != 0) {
				/* benutzten Channel nach oben melden */
				D3Info->ChannelInformation[0] = 3;
				D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
				D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
				D3Info->ChannelInformation[3] = (BYTE) (0xC0 | D3_BCh);
				D3Info->MessageTyp = 0; /* kein gueltiger Netztyp!!! */
				CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
			}
			CAPI_DEnqueue32(RETRIEVE_IND, plci, 0, D3_ChanId);
			D3_AuxState = 0;
		}
		break;
#       endif
#       if defined(SUSPEND)
	case SUSPEND_REQ:
		CAPI_DEnqueue32(SUSPEND_IND, plci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
		break;
	case RESUME_REQ:
		CAPI_DEnqueue32(RESUME_IND, plci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
		break;
#       endif
#       if defined(ECT)
	case ECT_REQ:
        /*--- CAPI_DEnqueue32(ECT_IND, plci, 0x3604, D3_ChanId); ---*/ /*--- notImplemented ---*/
#       if defined (DEBUG)
		CA_PRINTF("ECT_REQ PLCI(%u)\n",plci);
#       endif
		if ((UsedPOTS_PLCI == NO_PLCI) || (UsedPOTS_HOLD_PLCI != plci) || (D3_3PTYReqPLCI != NO_PLCI) ||
			(D3_FacRequestPending != FAC_NOTHING) || (D3_AuxState != 3) || (D3_State != 10)) {
			CAPI_DEnqueue32(ECT_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else {
			D3_SetTransAction(UsedPOTS_PLCI);
			D3_FacRequestPending = FAC_ECT;
			D3_SetTransAction(plci);
			D3_FacRequestPending = FAC_ECT;
			POTS_Flash[2] = '4'; /* R4 */
			POTS_DialNumber(POTS_Flash, 4);
			D3_SetTimer(D3_ChanId, 4, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER2);
		}
		break;
#       endif
#       if defined(PTY3)
	case PTY3_BEGIN_REQ:
#       if defined (DEBUG)
		CA_PRINTF("PTY3_BEGIN_REQ PLCI(%u)\n",plci);
#       endif
		if ((UsedPOTS_PLCI != plci) || (UsedPOTS_HOLD_PLCI == NO_PLCI) ||
			(D3_FacRequestPending != FAC_NOTHING) || (D3_AuxState != 0) || (D3_State != 10)) {
			CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else {
			D3_SetTransAction(UsedPOTS_HOLD_PLCI);
			if ((D3_3PTYReqPLCI != NO_PLCI) || (D3_FacRequestPending != FAC_NOTHING) ||
				(D3_AuxState != 3) || (D3_State != 10)) {
				D3_SetTransAction(plci);
				CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
			} else {
                D3_3PTYReqPLCI = plci;
                D3_FacRequestPending = FAC_3PTY_BEGIN;
				D3_SetTimer(D3_ChanId, 4, 1/*Wiederholungen*/, (BYTE)UsedPOTS_HOLD_PLCI, D3_REASON_LAYER2);
				D3_SetTransAction(plci);
				POTS_Flash[2] = '3'; /* R3 */
				POTS_DialNumber(POTS_Flash, 4);
			}
		}
		break;
	case PTY3_END_REQ:
#       if defined (DEBUG)
		CA_PRINTF("PTY3_END_REQ PLCI(%u)\n",plci);
#       endif
		if ((UsedPOTS_PLCI != plci) || (UsedPOTS_HOLD_PLCI == NO_PLCI) ||
			(D3_FacRequestPending != FAC_NOTHING) || (D3_AuxState != 0) || (D3_State != 10)) {
			CAPI_DEnqueue32(PTY3_END_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else {
			D3_SetTransAction(UsedPOTS_HOLD_PLCI);
			if ((D3_3PTYReqPLCI != plci) || (D3_FacRequestPending != FAC_NOTHING) ||
				(D3_AuxState != 3) || (D3_State != 10)) {
				D3_SetTransAction(plci);
				CAPI_DEnqueue32(PTY3_END_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
			} else {
        		D3_FacRequestPending = FAC_3PTY_END;
				D3_SetTimer(D3_ChanId, 4, 1/*Wiederholungen*/, (BYTE)UsedPOTS_HOLD_PLCI, D3_REASON_LAYER2);
				D3_SetTransAction(plci);
				POTS_Flash[2] = '2'; /* R2 */
				POTS_DialNumber(POTS_Flash, 4);
			}
		}
		break;
#       endif
#   if defined(SUPPL_SERVICES)
	case SUPPLSERVICE_RESP:
		break;
	case SUPPLSERVICE_REQ:
		pD3_SuppServParam = (D3_SupplServiceSETUP_INFO *)(pD3_CAPIParam);
		assert (pD3_SuppServParam != NULL);
		if (pD3_SuppServParam != NULL) {
			switch (pD3_SuppServParam->SupplServiceTyp ) {
				D3_SupplServiceINFO *pSupplServInfo;
				D3_MCIDINFO          *pInfo;

			case TypMCID:
				pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
				if (pSupplServInfo != 0) {
					memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
					pSupplServInfo->SupplServiceTyp = pD3_SuppServParam->SupplServiceTyp;
					pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
					pInfo->SuppServReason = 0x3604; /*--- notImplemented ---*/
					pInfo->ApplId = pD3_SuppServParam->SupplServiceInfo.MCIDInfo.ApplId;
					pInfo->Operation = (enum _MCIDOperations)pD3_SuppServParam->SupplServiceInfo.MCIDInfo.Operation;
					CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
				}
				break;
            case TypCCBS:
            case TypCF:
            case TypMWI:
            case TypCCNR:
                break;
			}
		}
		break;
#       endif
	case NL_ALERT_REQ:
		if (((D3_State == 6) || (D3_State == 9)) &&
			(D3_CAPIParam.SendingComplete == 0)) { /*--- if SendingComplete is set, a CallProc instead of Alert will be send ---*/
#       	if defined (DEBUG)
			CA_PRINTF("NL_ALERT_REQ PLCI(%u)\n",plci);
#       	endif
			D3_State = 7;
			D3_ReleaseRepitition = (int)CA_MSEC(); 
			if (UsedPOTS_HOLD_PLCI == plci) { /* Anklopfer werden nur 30s im Alert gehalten */
				D3_SetTimer(D3_ChanId, 30/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoAnswerFromUser);
			} else {
				D3_SetTimer(D3_ChanId, 120/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoAnswerFromUser);
			}
		} else if ((D3_State == 6) && (D3_CAPIParam.SendingComplete != 0)) {
#       	if defined (DEBUG)
			CA_PRINTF("NL_CALLPROC_REQ PLCI(%u)\n",plci);
#       	endif
			D3_State = 9;
			if (UsedPOTS_HOLD_PLCI == plci) { /* Anklopfer werden nur 5s im CallProc gehalten */
				D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
			} else {
				D3_SetTimer(D3_ChanId, 40/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
			}
		}
		break;

	case NL_INFO_REQ:
#       if defined (DEBUG)
		CA_PRINTF("NL_INFO_REQ PLCI(%u)\n",plci);
#       endif
		if(pD3PotsSetupInfo[plci] != NULL) {
			int i,j,k;

			D3Info = pD3PotsSetupInfo[plci];
			/* SendingComplete nicht einheitlich !!! */
			i = D3Info->CalledPartyNumber[0];
			if ((i > 2) && (D3Info->CalledPartyNumber[i] == '#') && (D3Info->SendingComplete[0] == 0)) {
				D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
				/* '#' am Ende verhindern CallProceeding O2-Problem!!! */
                if (D3Info->CalledPartyNumber[2] != '!') POTS_DialNumber("#", 1); /* Simuliere Sending Complete */
			}
			if (D3_CAPIParam.SendingComplete) D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
			i = D3_CAPIParam.CalledPartyNumber[0];
			if (i > 1) {
				k = D3Info->CalledPartyNumber[0];
				if (k <= 1) {
					if (k == 0) {
						D3Info->CalledPartyNumber[1] = D3_CAPIParam.CalledPartyNumber[1];
						k = 1;
					}
					if (D3_CAPIParam.CalledPartyNumber[2] != '!') {
						if ((D3Info->CallingPartyNumber[0] > 1) && (D3Info->CallingPartyNumber[2] & 0x20)) {
							POTS_DialNumber("*31#", 4); /* CLIR */
						}
						switch (D3Info->CalledPartyNumber[1] & 0x70) {
						case 0x10:  /*----- international number, add '00' -----*/
							POTS_DialNumber("00", 2);
							break;
						case 0x20:  /*----- national number, add '0' -----*/                            
#if defined(FRITZX)        
	        				if ((Troja_Country != _COUNTRY_ESPAN_) && (Troja_Country != _COUNTRY_DK_) &&
	        					(Troja_Country != _COUNTRY_LET_))
#endif        	
							{
								POTS_DialNumber("0", 1);
							}
	                        break;
						}
					}
				}
				for (j = 2; i>=j; j++) {
					if (k >= CAP20_ADDRESS_LEN) {
						D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
						break;
					}
					k++;
					D3Info->CalledPartyNumber[k] = D3_CAPIParam.CalledPartyNumber[j];
				}
				D3Info->CalledPartyNumber[0] = k;
				if (D3Info->CalledPartyNumber[2] != '!') {
					if (D3Info->CalledPartyNumber[k] == '#') {
						/* '#' am Ende verhindern CallProceeding O2-Problem!!! */
						j--;
					}
				} else {
					if ((k == 5) && (D3Info->CalledPartyNumber[k] == '#')) {
						D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
					}
				}
				if (j > 2) POTS_DialNumber(&D3_CAPIParam.CalledPartyNumber[2], (j - 2));
			}
			if ((i > 1) || (D3_CAPIParam.SendingComplete)) {
				goto POTS_TEST_FOR_SENDING_COMPLETE;
			}
			i = D3_CAPIParam.KeypadFacility[0];
 			if (i > 0) {
				k = D3Info->CalledPartyNumber[0];
				if (k >= 2) {
					if (D3Info->CalledPartyNumber[2] == '!') {
						for (j = 1; i>=j; j++) {
							if (k >= CAP20_ADDRESS_LEN) {
								D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
								POTS_DialNumber(&D3_CAPIParam.KeypadFacility[1], i);
								goto POTS_TEST_FOR_SENDING_COMPLETE;
							}
							k++;
							D3Info->CalledPartyNumber[k] = D3_CAPIParam.KeypadFacility[j];
						}
						D3Info->CalledPartyNumber[0] = k;
						if (k == 4) {
							D3_SetTimer(D3_ChanId, 3, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
							POTS_DialNumber(&D3_CAPIParam.KeypadFacility[1], i);
							break;
						}
					}
				}
				D3_SetTimer(D3_ChanId, 40/* eigenlich nur 10 TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
				POTS_DialNumber(&D3_CAPIParam.KeypadFacility[1], i);
			}
         } else if (D3_CAPIParam.KeypadFacility[0] > 0) {
            /*--- im connected Zustand gehen KeypadFacility als DTMF's auch inband ---*/
			if (UsedPOTS_PLCI == plci) {
				POTS_DialNumber(&D3_CAPIParam.KeypadFacility[1], D3_CAPIParam.KeypadFacility[0]);
			}
		}
		break;

	case NL_ESTABLISH_RESP:
#       if defined (DEBUG)
		CA_PRINTF("NL_ESTABLISH_RESP PLCI(%u)\n",plci);
#       endif
		pD3_CAPIParam = &DEFAULTCapiParam; /* NL_ESTABLISH_RESP hat kein CapiParam -> also auch nicht freigeben */
		break;

	case NL_ACTIVATE_RESP:
#       if defined (DEBUG)
		CA_PRINTF("NL_ACTIVATE_RESP PLCI(%u)\n",plci);
#       endif
		if ((D3_State >= 6) && (D3_State <= 9)) {
            if (D3_BCh == -1) switch (D3_ICAlloc()) {
			case 0:
#               if defined (DEBUG)
            	CA_PRINTF("Alloc IC Channel(%u)\n", D3_BCh);
#               endif
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					/* benutzten Channel nach oben melden */
					D3Info->ChannelInformation[0] = 3;
					D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
					D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
					D3Info->ChannelInformation[3] = (BYTE) (0xC0 | D3_BCh);
					D3Info->MessageTyp = 0; /* kein gueltiger Netztyp!!! */
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				}
				break;
			case - 3:   /*----- kein B-Kanal angefordert !   -----*/
			case - 2:   /*----- kein freier B-Kanal !   -----*/
				D3_LastCause = D3_NoChannelAvail;
				goto POTS_RELEASE;
			case - 1:   /*----- B-Kanal wird benutzt !? -----*/
			default:
				D3_LastCause = D3_ChannelBusy;
				goto POTS_RELEASE;
			}
			if (UsedPOTS_HOLD_PLCI == plci) {
				if (UsedPOTS_PLCI != NO_PLCI) {
					D3_SetTransAction(UsedPOTS_PLCI);
					if ((D3_FacRequestPending != FAC_NOTHING) || (D3_AuxState != 3) || (D3_State != 10)) {
						D3_FacRequestPending = FAC_NOTHING;
						D3_SetTransAction(plci);
						D3_LastCause = D3_ResourceUnavail;
						goto POTS_RELEASE;
					}
					D3_SetTransAction(plci);
					POTS_Flash[2] = '2'; /* R2 */
					POTS_DialNumber(POTS_Flash, 4);
				} else {
					POTS_EstablishReq_Incomming();
				}
				UsedPOTS_HOLD_PLCI = UsedPOTS_PLCI; 
				UsedPOTS_PLCI = plci;
			} else if (UsedPOTS_PLCI == plci) {
				POTS_EstablishReq_Incomming();
			}
			D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER2);
		}
		break;

	case DL_DATA_IND:
#       if defined (DEBUG)
		CA_PRINTF("DL_DATA_IND PLCI(%u)\n", plci);
#       endif

		if (D3_PLCIInUseByAppl == FALSE) {
			if ((D3_CAPIParam.SendingComplete != 0) || (D3_State == 6))
			 	goto CLID_Ready;
			D3_State = 19;
			POTS_ReleaseReq(); /* schaltet ggf. Klingelerkennung wieder an */
		}
#       if defined (DEBUG)
		CA_PRINTF("DL_DATA_IND ignored(%u)\n", D3_BCh);
#       endif
		break;

	case DL_UNIT_DATA_IND:
#       if defined (DEBUG)
		CA_PRINTF("DL_UNIT_DATA_IND PLCI(%u)\n", plci);
#       endif
		/*--- incomming ---*/
		if (D3_PLCIInUseByAppl == FALSE) {
			if ((D3_BCh != -1) || (D3_ICAlloc() == 0)) {
#               if defined (DEBUG)
				CA_PRINTF("Alloc IC Channel(%u)\n", D3_BCh);
#               endif
				D3_LastCause = 0;

				if (D3_CAPIParam.CallingPartyNumber[0] != 0) {
					if (D3_CAPIParam.SendingComplete == 0) {
						if (D3_State == 0) {
							D3_State = 6;
							goto TestforCLID;
						}
					}
CLID_Ready:
#               	if defined (DEBUG)
					if (D3_CAPIParam.CallingPartyNumber[0] > 2) CA_PRINTF("Caller_ID(%s)\n", &(D3_CAPIParam.CallingPartyNumber[3]));
#              		endif
					D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP));
					D3Info = AllocSIPInfo();
					if (D3Info == 0) goto POTS_RELEASE;
					CIP2Message(CIPVALUE_3_1_KHZ, D3Info->BC, D3Info->HLC);
					if (D3_BCh != -1) {
						POTS_Set_Timeslot(D3_BCh, D3_BCh);
						D3Info->ChannelInformation[0] = 3;
						D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
						D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
						D3Info->ChannelInformation[3] = (BYTE) (0xC0 | D3_BCh);
					} else {
						D3Info->ChannelUsage = cu_UseNoChannel;
					}
					memcpy(D3Info->CallingPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3Info->CallingPartyNumber));
					D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
					D3_PLCIInUseByAppl = TRUE;
					D3_State = 6; 
					CAPI_DEnqueue32(NL_ACTIVATE_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
					D3_SetTimer(D3_ChanId, 4/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
				} else {
TestforCLID:
                    POTS_Set_Timeslot(OFFTIMESLOT, D3_BCh); /* POTS bekommt nix zu hören, sonst kollision mit unseren CLIP detector */
					D3_BIncommingEarlyB3((BLK_PROTO_CLIP_DETECT - BLK_PROTO_TRANSP));
					D3_SetTimer(D3_ChanId, 6/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_MandatoryMissing);
				}
			} else {
#           	if defined (DEBUG)
				CA_PRINTF("DL_UNIT_DATA_IND ignored (no BChan)\n");
#           	endif
			}
		} else if ((D3_State >= 6) && (D3_State <= 9)) {
#           if defined (DEBUG)
			CA_PRINTF("Second DL_UNIT_DATA_IND ignored BChan(%u) PLCI(%u) in state %d\n", D3_BCh, plci,D3_State);
#           endif
		} else if ((D3_State == 10) && (UsedPOTS_PLCI == plci) && (POTS_Flash[1] != '9')) {
			if (UsedPOTS_HOLD_PLCI != NO_PLCI) {
				plci = UsedPOTS_HOLD_PLCI; 
				UsedPOTS_HOLD_PLCI = NO_PLCI; 
				D3_SetTransAction(plci);
				if (D3_LastCause) {
					D3Info = AllocSIPInfo();
					if (D3Info != 0) {
						D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
						D3Info->ReleaseCause = 0x80 | D3_NormalCallClearung;
					}
				} else {
					D3Info = 0;
				}
				D3_STOPTIMER(plci);
				CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				if (pD3PotsSetupInfo[plci] != NULL) {
					MEM_SubFree(NULL, pD3PotsSetupInfo[plci]);
					pD3PotsSetupInfo[plci] = NULL;
				}
				D3_State = 0;
				D3_CRFree();
#       		if defined (DEBUG)
				CA_PRINTF("POTS PLCI(%u) released\n",plci);
#       		endif
			}

			plci = D3_CRAlloc(D3_GetNewCallReference());
			if (plci != NO_PLCI) {
				UsedPOTS_HOLD_PLCI = plci;
				D3_3PTYReqPLCI = NO_PLCI;
				D3_AuxState = 0;
				D3_State = 0; 
				D3_LastCause = 0;
				D3_FacRequestPending = FAC_NOTHING;
				D3_SetTransAction(plci);
				
				D3Info = AllocSIPInfo();
				if (D3Info == 0) {
					D3_CRFree();
				} else {
#	              	if defined (DEBUG)
					if (D3_CAPIParam.CallingPartyNumber[0] > 2) CA_PRINTF("SecondCall PLCI(%u) Caller_ID(%s)\n", plci, &(D3_CAPIParam.CallingPartyNumber[3]));
#	          		endif
					CIP2Message(CIPVALUE_3_1_KHZ, D3Info->BC, D3Info->HLC);
					D3Info->ChannelUsage = cu_UseNoChannel;
					memcpy(D3Info->CallingPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3Info->CallingPartyNumber));
					D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
					D3_PLCIInUseByAppl = TRUE;
					D3_State = 6; 
					CAPI_DEnqueue32(NL_ACTIVATE_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
					D3_SetTimer(D3_ChanId, 4/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
				}
			}
		} else {
#           if defined (DEBUG)
			CA_PRINTF("Second DL_UNIT_DATA_IND ignored BChan(%u) PLCI(%u) in state %d\n", D3_BCh, plci,D3_State);
#           endif
		}
		break;

	case DL_EARLYB3_CONF: /*--- kommt nur wenn DL_EARLYB3_REQ nicht geht, weil Appl kein EarlyB3 will ---*/
#       if defined (DEBUG)
		CA_PRINTF("DL_EARLYB3_CONF PLCI(%u)\n", plci);
#       endif
		if ((UsedPOTS_PLCI == plci) &&
			(D3_CAPIParam.RejCause == 0)) { /*--- NL_ESTABLISH_IND senden, da sonst evt. Sprache verloren geht ---*/
			if (pD3PotsSetupInfo[plci] == NULL) /* Alert/Progress schon gesendet */
				goto POTS_SEND_ESTABLISH_IND;
			if (pD3PotsSetupInfo[plci]->MessageTyp == MT_ALERTING) /* Netztyp!!! */
				pD3PotsSetupInfo[plci]->MessageTyp = MT_CONNECT;
		}
        break;

	case DL_ESTABLISH_IND:
#       if defined (DEBUG)
		CA_PRINTF("DL_ESTABLISH_IND PLCI(%u) Cause(0x%x)\n", plci, D3_CAPIParam.RejCause);
#       endif
		switch (D3_CAPIParam.RejCause) {
		case rj_AcceptCall:
			break;
		case rj_IgnoreCall:
			if(pD3PotsSetupInfo[plci] != NULL) {
				if (pD3PotsSetupInfo[plci]->MessageTyp == MT_SETUP_ACKNOWLEDGE) { /* erste antwort */
#       if defined (DEBUG)
					CA_PRINTF("POTS Setup Ack nach oben\n");
#       endif
	                D3Info = AllocSIPInfo();
	                if (D3Info == 0) {
						D3_LastCause = D3_ResourceUnavail;
						goto POTS_RELEASE_REQ;
	                }
                    POTS_Set_Timeslot(OFFTIMESLOT, D3_BCh); /* POTS bekommt nix zu hören, sonst kollision mit unseren DTMF's */
        			D3_BOpen(TRUE); /* early B3 */
					D3Info->Progress[0] = 2;
					D3Info->Progress[1] = 0x81; /* Private Network */
					D3Info->Progress[2] = 0x88; /* Inband Avail */
					/* benutzten Channel nach oben melden */
					memcpy(D3Info->ChannelInformation, pD3PotsSetupInfo[plci]->ChannelInformation, sizeof(D3Info->ChannelInformation));
					D3Info->MessageTyp = pD3PotsSetupInfo[plci]->MessageTyp;
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
					D3Info = pD3PotsSetupInfo[plci];

					D3Info->MessageTyp = MT_ALERTING; /* Netztyp!!! */
					D3_State = 2; 
					if (D3Info->CalledPartyNumber[0] <= 1) {
						D3_SetTimer(D3_ChanId, 30/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER3);
					} else if (D3Info->SendingComplete[0]) {
						D3_SetTimer(D3_ChanId, 40/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
					} else if ((D3Info->CalledPartyNumber[0] == 4) && (D3Info->CalledPartyNumber[2] != '!')) { 
						D3_SetTimer(D3_ChanId, 3, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
					} else {
						D3_SetTimer(D3_ChanId, 40/* eigenlich nur 10 TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
					}
				} else if (pD3PotsSetupInfo[plci]->MessageTyp == MT_CONNECT) { /* EarlyB3 ging nicht */
					break;
				} else {
#       			if defined (DEBUG)
					CA_PRINTF("POTS Alert/Progress nach oben!\n");
#       			endif
					POTS_Set_Timeslot(D3_BCh, D3_BCh);
        			D3_BOpen(TRUE); /* early B3 */

					pD3PotsSetupInfo[plci]->Progress[0] = 2;
					pD3PotsSetupInfo[plci]->Progress[1] = 0x81; /* Private Network */
					pD3PotsSetupInfo[plci]->Progress[2] = 0x88; /* Inband Avail */
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(pD3PotsSetupInfo[plci]), D3_ChanId);
					D3_SetTimer(D3_ChanId, 120/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoAnswerFromUser);
					pD3PotsSetupInfo[plci] = NULL;
					D3_State = 4; 
				}
            } else if ((D3_State >= 6) && (D3_State <= 9)) {
            	break; /* passiert z.B. nach Beenden der Aktiven Verb. waehrend anklopfender Verb. */
			} else {
#       		if defined (DEBUG)
				CA_PRINTF("POTS ignored DL_ESTABLISH_IND!?\n");
#       		endif
			}
			FreeCAPIParams();
			return;
		case rj_NormalCallClearing:
			if (D3_LastCause == 0)
				D3_LastCause = D3_NormalCallClearung;
			goto POTS_RELEASE;
		case rj_UserBusy:
		case 0x349f: /* D3_NormalUnspecified */
			if (D3_LastCause == 0) {
				D3Info = pD3PotsSetupInfo[plci];
				if (D3Info == NULL) { /* Alert/Progress schon weg */
					D3Info = AllocSIPInfo();
				} else {
					pD3PotsSetupInfo[plci] = NULL;
				}
				if (D3Info != 0) {
					D3_LastCause = (D3_CAPIParam.RejCause == rj_UserBusy) ? D3_ChannelBusy : (D3_CAPIParam.RejCause & 0x7f);
					D3Info->MessageTyp = MT_DISCONNECT;
					D3Info->Progress[0] = 2;
					D3Info->Progress[1] = 0x81; /* Private Network */
					D3Info->Progress[2] = 0x88; /* Inband Avail */
					D3Info->Cause[0] = 2;
					D3Info->Cause[1] = 0x81; /* Private Network */
					D3Info->Cause[2] = (BYTE)0x80 | D3_LastCause;
#       			if defined (DEBUG)
					CA_PRINTF("POTS Disc Cause %d nach oben!\n", D3_LastCause);
#       			endif
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
                    D3_SetTimer(D3_ChanId, 30/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_LastCause );
					D3Info = AllocD3Info();
					if (D3Info == 0) {
						goto POTS_RELEASE_REQ;
					}
					if (D3_LastCause > 0xff) {
						D3Info->ReleaseReason = D3_LastCause;
					} else {
						D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
						D3Info->ReleaseCause = 0x80 | D3_LastCause;
					}
					D3Info->EarlyB3 = 1; /* wenn Appl/cap_d schikt NL_RELEASE_REQ */
					D3_State = 12; 
            		CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
					FreeCAPIParams();
					return;
				}
			}
			D3_LastCause = D3_ChannelBusy;
			goto POTS_RELEASE;
		case rj_ChannelNotAvailable:
			D3_LastCause = D3_NoChannelAvail;
			goto POTS_RELEASE;
		case rj_FacilityRejected:
			D3_LastCause = D3_FacilityRejected;
			goto POTS_RELEASE;
		case rj_ChannelUnacceptable:
			D3_LastCause = D3_ChannelUnacceptable;
			goto POTS_RELEASE;
		case rj_IncompatibleDestination:
			D3_LastCause = D3_IncompatibleDestination;
			goto POTS_RELEASE;
		case rj_DestinationOutOfOrder:
			D3_LastCause = D3_DestinationOutOfOrder;
			goto POTS_RELEASE;
		case rj_CallControlSupervision:
			D3_LastCause = D3_NormalCallClearung;
			goto POTS_RELEASE;
		case D3_REASON_LAYER1:
			D3_LastCause = D3_REASON_LAYER1;
			goto POTS_RELEASE;
		default:
			/* 0x34xx causes */
			D3_LastCause = (D3_CAPIParam.RejCause & 0x7f);
			goto POTS_RELEASE;
		}
POTS_SEND_ESTABLISH_IND:
		D3_LastCause = 0;
		D3_STOPTIMER(plci);

        switch (D3_FacRequestPending) {
#       if defined(HOLD)
        /*--- case FAC_HOLD: ---*/
            /*--- CAPI_DEnqueue32(HOLD_IND, plci, 0x3303, D3_ChanId); ---*/
            /*--- D3_AuxState = 0; ---*/
            /*--- D3_FacRequestPending = FAC_NOTHING; ---*/
            /*--- break; ---*/
        case FAC_RETRIEVE:
			POTS_Set_Timeslot(D3_BCh, D3_BCh);
#       	if defined (DEBUG)
			if (D3_BOpen(FALSE) == 0) CA_PRINTF("POTS Retrieved PLCI(%u)\n",plci);
#			else
			D3_BOpen(FALSE);
#       	endif
			D3Info = AllocSIPInfo();
			if (D3Info != 0) {
				/* benutzten Channel nach oben melden */
				D3Info->ChannelInformation[0] = 3;
				D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
				D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
				D3Info->ChannelInformation[3] = (BYTE) (0xC0 | D3_BCh);
				D3Info->MessageTyp = 0; /* kein gueltiger Netztyp!!! */
				CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
			}
			CAPI_DEnqueue32(RETRIEVE_IND, plci, 0, D3_ChanId);
			D3_AuxState = 0;
            D3_FacRequestPending = FAC_NOTHING;
            break;
#       endif
#       if defined(ECT)
        case FAC_ECT:
            if (UsedPOTS_HOLD_PLCI != NO_PLCI) {
				D3_SetTransAction(UsedPOTS_HOLD_PLCI);
            	CAPI_DEnqueue32(ECT_IND, UsedPOTS_HOLD_PLCI, 0, D3_ChanId);
				D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)UsedPOTS_HOLD_PLCI, 0);
            	D3_AuxState = 0;
            	D3_FacRequestPending = FAC_NOTHING;
				D3_SetTransAction(plci);
			}
            D3_FacRequestPending = FAC_NOTHING;
			D3_LastCause = D3_NormalCallClearung;
			goto POTS_RELEASE_REQ;
            break;
#       endif
#  		if defined(PTY3)
   		case FAC_3PTY_BEGIN:
			CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_3PTYReqPLCI, 0x360a, D3_ChanId); /*--- supplementaryServiceInteractionNotAllowed ---*/
			D3_3PTYReqPLCI = NO_PLCI;
			D3_FacRequestPending = FAC_NOTHING;
			break;
		case FAC_3PTY_END:
			CAPI_DEnqueue32(PTY3_END_IND, D3_3PTYReqPLCI, 0x360a, D3_ChanId); /*--- supplementaryServiceInteractionNotAllowed ---*/
			D3_3PTYReqPLCI = NO_PLCI;
			D3_FacRequestPending = FAC_NOTHING;
			break;
#      	endif
        case FAC_NOTHING:
			if (D3_State == 11) {
				D3_LastCause = D3_NormalCallClearung;
				goto POTS_RELEASE;
			}
			if (UsedPOTS_HOLD_PLCI != NO_PLCI) {
				D3_SetTransAction(UsedPOTS_HOLD_PLCI);
				if (D3_State == 11) {
					D3_LastCause = D3_NormalCallClearung;
					plci = UsedPOTS_HOLD_PLCI;
					goto POTS_RELEASE;
				}
        		switch (D3_FacRequestPending) {
#       		if defined(PTY3)
        		case FAC_3PTY_BEGIN:
					D3_STOPTIMER(UsedPOTS_HOLD_PLCI);
        		    CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_3PTYReqPLCI, 0, D3_ChanId);
        		    D3_FacRequestPending = FAC_NOTHING;
        		    break;
        		case FAC_3PTY_END:
					D3_STOPTIMER(UsedPOTS_HOLD_PLCI);
        		    CAPI_DEnqueue32(PTY3_END_IND, D3_3PTYReqPLCI, 0, D3_ChanId);
					D3_3PTYReqPLCI = NO_PLCI;
        		    D3_FacRequestPending = FAC_NOTHING;
        		    break;
#       		endif
				default:
					D3_FacRequestPending = FAC_NOTHING;
					break;
        		}
				D3_SetTransAction(plci);
			}
			if (D3_State < 10) {
				POTS_Set_Timeslot(D3_BCh, D3_BCh);
#       		if defined (DEBUG)
				if (D3_BOpen(FALSE) == 0) CA_PRINTF("POTS Connect_Active nach oben!\n");
#				else
				D3_BOpen(FALSE);
#       		endif
				if(pD3PotsSetupInfo[plci] != NULL) {
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(pD3PotsSetupInfo[plci]), D3_ChanId);
					pD3PotsSetupInfo[plci] = NULL;
				}
				CAPI_DEnqueue32(NL_ESTABLISH_IND, plci, 0, D3_ChanId);
				D3_State = 10;
			}
            break;
        default:
			D3_State = 10; 
            D3_FacRequestPending = FAC_NOTHING;
            break;
        }
		break;

	case TIMER_IND:
#       if defined (DEBUG)
		CA_PRINTF("TIMER_IND PLCI(%u) D3_Param2(%u)\n",plci,D3_Param2);
#       endif
		pD3_CAPIParam = &DEFAULTCapiParam; /* timer hat kein CapiParam -> also auch nicht freigeben */
        switch (D3_FacRequestPending) {
#       if defined(HOLD)
        /*--- case FAC_HOLD: ---*/
            /*--- CAPI_DEnqueue32(HOLD_IND, plci, 0x3303, D3_ChanId); ---*/
            /*--- D3_AuxState = 0; ---*/
            /*--- D3_FacRequestPending = FAC_NOTHING; ---*/
            /*--- break; ---*/
        case FAC_RETRIEVE:
            CAPI_DEnqueue32(RETRIEVE_IND, plci, 0x3303, D3_ChanId);
            D3_AuxState = 3;
            D3_FacRequestPending = FAC_NOTHING;
            break;
#       endif
#       if defined(ECT)
        case FAC_ECT:
            CAPI_DEnqueue32(ECT_IND, plci, 0x3303, D3_ChanId);
            if (UsedPOTS_PLCI != NO_PLCI) {
				D3_SetTransAction(UsedPOTS_PLCI);
            	D3_FacRequestPending = FAC_NOTHING;
				D3_SetTransAction(plci);
			}
            D3_FacRequestPending = FAC_NOTHING;
            break;
#       endif
#       if defined(PTY3)
        case FAC_3PTY_BEGIN:
            CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3303, D3_ChanId);
			D3_3PTYReqPLCI = NO_PLCI;
            D3_FacRequestPending = FAC_NOTHING;
            break;
        case FAC_3PTY_END:
            CAPI_DEnqueue32(PTY3_END_IND, plci, 0x3303, D3_ChanId);
			D3_3PTYReqPLCI = NO_PLCI;
            D3_FacRequestPending = FAC_NOTHING;
            break;
#       endif
        case FAC_NOTHING:
			D3Info = pD3PotsSetupInfo[plci];
			if ((D3Info != NULL) /*&& (D3Info->CalledPartyNumber[0] >= (2 + 1))*/) { /* midestens 2 Stellen */
				if(D3_Param2 == D3_AddressIncomplete) {
					D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
					goto POTS_TEST_FOR_SENDING_COMPLETE;
				}
			}
			if (D3_Param2 == D3_REASON_LAYER2) {
				goto POTS_RELEASE;
			}
			if (D3_Param2 == D3_MandatoryMissing) { /* incomming Call und CLID wurde nicht ermittelt */
				goto POTS_RELEASE;
			}
			D3_LastCause = D3_Param2;
			goto POTS_RELEASE_REQ;
        default:
            D3_FacRequestPending = FAC_NOTHING;
            break;
        }
		goto POTS_RELEASE;

    case NL_DEACTIVATE_REQ: /* Anwendung Released */
#       if defined (DEBUG)
		CA_PRINTF("NL_DEACTIVATE_REQ PLCI(%u)\n",plci);
#       endif
		pD3_CAPIParam = &DEFAULTCapiParam; /* NL_DEACTIVATE_REQ hat kein CapiParam -> also auch nicht freigeben */
		goto POTS_RELEASE;

	case NL_RELEASE_REQ:
#       if defined (DEBUG)
		CA_PRINTF("NL_RELEASE_REQ PLCI(%u) Cause(0x%x)\n",plci, D3_CAPIParam.RejCause);
#       endif
		if ((UsedPOTS_PLCI == plci) &&
			((D3_CAPIParam.RejCause == (D3_CallReject     | 0x80)) ||
			 (D3_CAPIParam.RejCause == (D3_ChannelBusy    | 0x80)) ||
			 (D3_CAPIParam.RejCause == (D3_NoChannelAvail | 0x80)) ||
			 (D3_CAPIParam.RejCause == 3 /*--- D3_ChannelBusy    ---*/) ||
			 (D3_CAPIParam.RejCause == 4 /*--- D3_NoChannelAvail ---*/))
			) { /* Call Rejected */
			D3_LastCause = D3_CallReject;
		}
POTS_RELEASE_REQ:
		if (UsedPOTS_PLCI == plci) {
			if (UsedPOTS_HOLD_PLCI == NO_PLCI) {
				D3_FacRequestPending = FAC_NOTHING;
				D3_State = 19;
				if (D3_LastCause == D3_CallReject) { /* Call Rejected */
					POTS_RejectReq();
				} else {
	   	     		POTS_ReleaseReq();
				}
			} else {
                char tmpPOTS_Flash[8] = "\0";
				UsedPOTS_PLCI = UsedPOTS_HOLD_PLCI; 
				UsedPOTS_HOLD_PLCI = plci;
				D3_SetTransAction(UsedPOTS_PLCI);
                if (D3_3PTYReqPLCI != NO_PLCI) {
                    tmpPOTS_Flash[0] = '!';
                    tmpPOTS_Flash[1] = POTS_Flash[1]; /* Flash-dauer */
                    tmpPOTS_Flash[2] = '2'; /* R2 */ /* Konferenz auflösen */
                    tmpPOTS_Flash[3] = '!';
                    tmpPOTS_Flash[4] = POTS_Flash[1]; /* Flash-dauer */
                    tmpPOTS_Flash[5] = '1'; /* R1 */
                    tmpPOTS_Flash[6] = '-';
                    tmpPOTS_Flash[7] = 0;
				    D3_3PTYReqPLCI = NO_PLCI;
                }
				D3_FacRequestPending = FAC_NOTHING;
				D3_SetTransAction(plci);
                #if 0 /* aktive Verbindung kann eigenlich kein 3PTY haben */
                if (D3_3PTYReqPLCI != NO_PLCI) {
                    tmpPOTS_Flash[0] = '!';
                    tmpPOTS_Flash[1] = POTS_Flash[1]; /* Flash-dauer */
                    tmpPOTS_Flash[2] = '2'; /* R2 */ /* Konferenz auflösen */
                    tmpPOTS_Flash[3] = '!';
                    tmpPOTS_Flash[4] = POTS_Flash[1]; /* Flash-dauer */
                    tmpPOTS_Flash[5] = '1'; /* R1 */
                    tmpPOTS_Flash[6] = '-';
                    tmpPOTS_Flash[7] = 0;
                    D3_3PTYReqPLCI = NO_PLCI;
                }
                #endif
				D3_3PTYReqPLCI = NO_PLCI;
	            D3_FacRequestPending = FAC_NOTHING;

				if (D3_State < 4) {
					/* Wenn noch nicht alert oder Connected kurz auflegen */
					D3_State = 11;
   		            POTS_DialNumber("!5-", 3);
				} else {
					D3_State = 11;
                    if (tmpPOTS_Flash[0] == 0) {
					    POTS_Flash[2] = '1'; /* R1 */
					    POTS_DialNumber(POTS_Flash, 4);
                    } else {
                        POTS_DialNumber(tmpPOTS_Flash, 7);
                    }
				}
			}
			D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER2);
			break;
		} else {
POTS_RELEASE:
			if (UsedPOTS_PLCI == plci) {
				UsedPOTS_PLCI = UsedPOTS_HOLD_PLCI; 
				UsedPOTS_HOLD_PLCI = NO_PLCI;
				D3_State = 19;
				POTS_ReleaseReq();
			} else if (UsedPOTS_HOLD_PLCI == plci) {
				if (UsedPOTS_PLCI == NO_PLCI) {
					D3_State = 19;
        			POTS_ReleaseReq();
				} else if ((D3_State != 11) &&
						   ((D3_State != 7) ||
						    (((int)CA_MSEC() - D3_ReleaseRepitition) < 25000) /* nach 30s ist evt. Autoreject der Telefonappl */)) {
					D3_SetTransAction(UsedPOTS_PLCI);
					D3_3PTYReqPLCI = NO_PLCI;
					D3_FacRequestPending = FAC_NOTHING;
					D3_SetTransAction(plci);
					D3_3PTYReqPLCI = NO_PLCI;
		            D3_FacRequestPending = FAC_NOTHING;
					D3_State = 11;
					POTS_Flash[2] = '0'; /* R0 */
					POTS_DialNumber(POTS_Flash, 4);
					D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER2);
					break;
				}
				UsedPOTS_HOLD_PLCI = NO_PLCI;
			}
		}
POTS_RELEASE_AT_SETUP:
		if (D3_LastCause) {
			D3Info = AllocSIPInfo();
			if (D3Info != 0) {
				if (D3_LastCause > 0xff) {
					D3Info->ReleaseReason = D3_LastCause;
				} else {
					D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
					D3Info->ReleaseCause = 0x80 | D3_LastCause;
				}
			}
		} else {
			D3Info = 0;
		}
		D3_STOPTIMER(plci);
		CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
		if (pD3PotsSetupInfo[plci] != NULL) {
			MEM_SubFree(NULL, pD3PotsSetupInfo[plci]);
			pD3PotsSetupInfo[plci] = NULL;
		}
		D3_SetTransAction(plci);
		D3_State = 0;
		D3_CRFree();

#       if defined (DEBUG)
		CA_PRINTF("POTS PLCI(%u) released\n",plci);
#       endif
		break;

	default:
#       if defined (DEBUG)
		CA_PRINTF("HandlePots: nicht behandelte Nachricht auf POTS Controller !\n");
#       endif
		/* auch nix freigeben, wir kennen ja nix! */
		pD3_CAPIParam = &DEFAULTCapiParam;
		return;
	}
	/* Alle anderen Nachrichten ignorieren und verwerfen */

	if (pD3_CAPIParam != &DEFAULTCapiParam)
		FreeCAPIParams();
	return;
}

#endif /* #if defined(POTS_D_CHANNEL) */
