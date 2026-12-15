/*---------------------------------------------------------------------------*\
 * $Id: d3n_capi.c 1.42 2006/10/16 17:09:41Z strevisany Exp $
 * $Log: d3n_capi.c $
 * Revision 1.42  2006/10/16 17:09:41Z  strevisany
 * Revision 1.41  2006/03/29 13:04:57Z  strevisany
 * - Notify-IE's hoch reichen
 * Revision 1.40  2006/02/16 18:00:34Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.39  2006/01/17 16:22:07Z  strevisany
 * Revision 1.38  2006/01/16 13:21:40Z  strevisany
 * Revision 1.37  2005/12/14 12:21:35Z  strevisany
 * Revision 1.36  2005/12/14 11:45:10Z  strevisany
 * Revision 1.35  2005/12/13 15:36:05Z  strevisany
 * Revision 1.34  2005/11/01 14:37:13Z  strevisany
 * - MWI-Typen richtig
 * Revision 1.33  2005/09/23 14:19:11Z  strevisany
 * Revision 1.32  2005/09/01 10:02:21Z  strevisany
 * - Bei Setups an NT-Geräte kann der B-Kanal mehrfach genutzt werden
 *   Erkennung an 1. CallingSubaddressbyte < 0x40
 * - D2-Handle wird jetzt in 1. Subaddressbyte eingeodert -> Subadressuebermittlung weiter moeglich
 * Revision 1.31  2005/08/26 10:15:24Z  strevisany
 * Revision 1.30  2005/08/25 08:43:25Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.29  2005/08/19 07:32:54Z  strevisany
 * Revision 1.28  2005/08/05 15:12:12Z  strevisany
 * Revision 1.27  2005/08/03 20:16:04Z  strevisany
 * Revision 1.26  2005/08/03 18:12:56Z  strevisany
 * Revision 1.25  2005/07/28 09:34:30Z  strevisany
 * Revision 1.24  2005/07/28 08:09:18Z  strevisany
 * Revision 1.23  2005/07/11 12:01:06Z  strevisany
 * Revision 1.22  2005/07/04 09:44:58Z  strevisany
 * Revision 1.17  2005/04/28 16:53:51Z  strevisany
 * Revision 1.16  2005/04/25 07:14:42Z  strevisany
 * Revision 1.13  2005/03/18 14:40:12Z  strevisany
 * Revision 1.12  2005/03/18 08:10:20Z  strevisany
 * Revision 1.11  2005/03/17 12:56:20Z  strevisany
 * Revision 1.10  2005/03/08 16:55:13Z  strevisany
 * Revision 1.9  2005/03/07 12:49:32Z  strevisany
 * - Virtuelle BChannelnummer an Anwendung
 * Revision 1.8  2005/03/04 13:51:11Z  klinde
 * nach SETUP immer sofort SETUP_ACKNOWLEDGE schicken
 * Revision 1.7  2005/03/03 10:56:42Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.6  2005/02/22 09:13:17Z  MPlein
 * -HJO/MP: NT-MODE
 * Revision 1.5  2005/02/14 09:43:44Z  MPlein
 * -MP: Linkkomfliklte mit NT-MODE beseitigt
 * Revision 1.4  2005/02/10 13:42:22Z  MPlein
 * -MP:Warnings
 * Revision 1.3  2005/02/10 13:02:12Z  MPlein
 * -MP: NT_MODE
 * Revision 1.2  2005/02/09 13:04:54Z  MPlein
 * -KL/HJO/MP: d3_cr.* und d3n_cr.* parallel (NT_MODE)
 * Revision 1.1  2005/02/09 11:04:22Z  MPlein
 * Initial revision
 * Revision 1.2  2005/02/09 10:14:42Z  MPlein
 * -KL/MP: NT-MODE
\*---------------------------------------------------------------------------*/

#include "d3n_capiinterface.h"
#include "d3n_interface.h"
#include "d3n_scan.h"
#include "d3n_send.h"
#include "d3n_const.h"
#include "d3n_handler.h"

#include "basetype.h"
#include "d3data.h"
#include "queues.h"
#include "mem_sub.h"
#include "messages.h"
#include "d3n_cr.h"
#include "d3n_debug.h"
#include "d3n_ressource.h"
#include "d3n_cause.h"

#include "channel.h"
#include "trace.h"

#if defined(SUPPL_SERVICES_NT)
#include "d3n_facility.h"

#if defined(MWI_NT)
#include "d3n_fac_mwi.h"
#endif
#if defined(PTY3_NT)
#include "d3n_fac_3pty.h"
#endif
#if defined(ECT_NT)
#include "d3n_fac_ect.h"
#endif
#if defined(CF_NT)
#include "d3n_fac_cf.h"
#endif
#if defined(CCBS_NT)
#include "d3n_fac_ccbs.h"
#endif

#endif

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_CAPI, a, b)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_SetCIPMask(unsigned long l __attribute__((unused)), int i __attribute__((unused))) {}

#if !defined(NDEBUG) && 0
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char *DumpMem(const BYTE *Source, unsigned len)
{
    unsigned u;
    static char buf[1024];
    char *p;

    assert(len * 3 < sizeof(buf));
    p = buf;
    for (u = 0; u < len; u++) {
        sprintf(p, "%02x ", Source[u]);
        p += 3;
    }
    *(p-1) = 0;
    return buf;
}
#endif

#if defined(TRACE)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_EnqueueTraceData(BCHAN BChan, unsigned layer, const BYTE *buf, USHORT len)
{
    BYTE *pData;
    unsigned controller;

    //TRC(DL_TRC, ("D3N_EnqueueTraceData: BChan(0x%02x) layer(0x%04x) buf(0x%p) len(%u) mem(%s)\n",
    //                    BChan, layer, buf, len, DumpMem(buf, len)) );
    controller = ChM_GetChannelInterface(BChan);

    if (layer & 0x0300) {
        if ( (TraceLayer[controller] & (layer & 0x0300)) == 0 ) return;
    } else if (ChM_IsBChan(BChan) && ((TraceLayer[controller] & 0x3F)==0)) return;
    else if (ChM_IsDChan(BChan) && ((TraceLayer[controller] & 0x80)==0)) return;
#   if defined(X31)
    else if (ChM_IsMixChan(BChan) && ((TraceLayer[controller] & 0x40)==0)) return;
#   endif

    //if (!ChM_IsDChan(BChan) && (l > 32)) l = 32;
    if (len > 0xff) len = 0xff; /* mehr geht nicht, da das Hi-Byte für den Layer verwendet wird */

    pData = MEM_SubAlloc(NULL, len);
    if (!pData) return;
    memcpy (pData, buf, len);
    //TRC(DL_TRC, ("CAPI_DEnqueue32: TRACE_IND(%u) param1(0x%p) param2(0x%04x) BChan(0x%02x)\n",
    //                TRACE_IND, QUEUE_Ptr2Param(pData), len | (layer & 0xFF00), BChan) );
    CAPI_DEnqueue32(TRACE_IND, QUEUE_Ptr2Param(pData), len | (layer & 0xFF00), BChan);
}
#endif /* #if defined(TRACE) */

/*---------------------------------------------------------------------------*\
  Umwandeln D3N ChannelUsage -> alter Stack ChannelUsage
\*---------------------------------------------------------------------------*/
D3USAGE ConvertChannelUsageToCapi(D3N_ChannelUsage_t ChannelUsage)
{
    switch(ChannelUsage) {
    case D3N_UseNoChannel: 
        return cu_UseNoChannel;
    case D3N_UseBChannel:  
    case D3N_UseAnyChannel:
        return cu_UseBChannel;
    case D3N_UseDChannel:
        return cu_UseDChannel;
    default:
        return cu_UseNoChannel;
    }
}
/*---------------------------------------------------------------------------*\
  Umwandeln CAPI ChannelUsage -> D3N ChannelUsage
\*---------------------------------------------------------------------------*/
D3N_ChannelUsage_t ConvertChannelUsageFromCapi(D3USAGE ChannelUsage)
{
    switch(ChannelUsage) {
    case cu_UseNoChannel: 
        return D3N_UseNoChannel;
    case cu_UseBChannel:  
        return D3N_UseBChannel;
    case cu_UseDChannel:
        return D3N_UseDChannel;
    default:
        return D3N_UseDChannel;
    }
}
/*---------------------------------------------------------------------------*\
  D3N_MSGDATA --> D3_INFO für CAPI
\*---------------------------------------------------------------------------*/
void Convert_MsgdataToD3info(D3N_MSGDATA *d3msgdata, D3_INFO *D3Info, unsigned Controller)
{
    assert(D3Info != 0);

    memset(D3Info, 0, sizeof(D3_INFO));
    if (d3msgdata == 0) return;
    D3Info->MessageTyp = d3msgdata->MessageType;
    if (d3msgdata->BC[0] != 0)
	    memcpy(D3Info->BC, &d3msgdata->BC[1], min(d3msgdata->BC[1] + 1, (int)sizeof(D3Info->BC)));
    if (d3msgdata->CALLED[0] != 0)
	    memcpy(D3Info->CalledPartyNumber, &d3msgdata->CALLED[1], min(d3msgdata->CALLED[1] + 1, (int)sizeof(D3Info->CalledPartyNumber)));
    if (d3msgdata->CALLED_SUB[0] != 0)
		memcpy(D3Info->CalledPartySubaddress, &d3msgdata->CALLED_SUB[1], min(d3msgdata->CALLED_SUB[1] + 1, (int)sizeof(D3Info->CalledPartySubaddress)));
    if (d3msgdata->CALLING[0] != 0)
        memcpy(D3Info->CallingPartyNumber, &d3msgdata->CALLING[1], min(d3msgdata->CALLING[1] + 1, (int)sizeof(D3Info->CallingPartyNumber)));
    if (d3msgdata->CALLING_SUB[0] != 0)
        memcpy(D3Info->CallingPartySubaddress, &d3msgdata->CALLING_SUB[1], min(d3msgdata->CALLING_SUB[1] + 1, (int)sizeof(D3Info->CallingPartySubaddress)));
    if (d3msgdata->CALLING2[0] != 0)
        memcpy(D3Info->SecondCallingPartyNumber, &d3msgdata->CALLING2[1], min(d3msgdata->CALLING2[1] + 1, (int)sizeof(D3Info->SecondCallingPartyNumber)));
    if (d3msgdata->CHI[0] != 0) {
		if ((ExtractChannelUsage(d3msgdata->CHI) == D3N_UseBChannel) && ((d3msgdata->CHI[2] & 0x60) == 0)) { /* ST: Applikation braucht den virtuellen BChan passend zu den BChans von SIP und POTS */
			D3Info->ChannelInformation[0] = 3;
			D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
			D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
			D3Info->ChannelInformation[3] = (BYTE) ((d3msgdata->CHI[2] & 0x03) - 1 + 0x80 + 
			            ((D3N_GlobalData.FirstNtControllerOffset + Controller) * D3N_MAX_BCHAN));
		} else {
    	    memcpy(D3Info->ChannelInformation, &d3msgdata->CHI[1], min(d3msgdata->CHI[1] + 1, (int)sizeof(D3Info->ChannelInformation)));
		}
	}
    if (d3msgdata->CONN[0] != 0)
        memcpy(D3Info->ConnectedPartyNumber, &d3msgdata->CONN[1], min(d3msgdata->CONN[1] + 1, (int)sizeof(D3Info->ConnectedPartyNumber)));
    if (d3msgdata->CONN_SUB[0] != 0)
        memcpy(D3Info->ConnectedPartySubaddress, &d3msgdata->CONN_SUB[1], min(d3msgdata->CONN_SUB[1] + 1, (int)sizeof(D3Info->ConnectedPartySubaddress)));
    if (d3msgdata->CAUSE[0] != 0) {
        memcpy(D3Info->Cause, &d3msgdata->CAUSE[1], min(d3msgdata->CAUSE[1] + 1, (int)sizeof(D3Info->Cause)));
        D3Info->ReleaseReason = 0x3400; /* D3_REASON_DISCONNECTFROMNETWORK */
		D3Info->ReleaseCause = 0x80 | ExtractCauseValue(d3msgdata->CAUSE);
    }
    if (d3msgdata->DATE[0] != 0)
        memcpy(D3Info->Date, &d3msgdata->DATE[1], min(d3msgdata->DATE[1] + 1, (int)sizeof(D3Info->Date)));
    if (d3msgdata->DISP[0] != 0)
        memcpy(D3Info->Display, &d3msgdata->DISP[1], min(d3msgdata->DISP[1] + 1, (int)sizeof(D3Info->Display)));
    if (d3msgdata->FAC[0] != 0)
        memcpy(D3Info->FacilityDataArray, &d3msgdata->FAC[0], min(d3msgdata->FAC[1] + 2, (int)sizeof(D3Info->FacilityDataArray)));
    if (d3msgdata->LLC[0] != 0)
        memcpy(D3Info->LLC, &d3msgdata->LLC[1], min(d3msgdata->LLC[1] + 1, (int)sizeof(D3Info->LLC)));
    if (d3msgdata->HLC[0] != 0)
        memcpy(D3Info->HLC, &d3msgdata->HLC[1], min(d3msgdata->HLC[1] + 1, (int)sizeof(D3Info->HLC)));
    if (d3msgdata->KEYPAD[0] != 0)
        memcpy(D3Info->KeypadFacility, &d3msgdata->KEYPAD[1], min(d3msgdata->KEYPAD[1] + 1, (int)sizeof(D3Info->KeypadFacility)));
    if (d3msgdata->PRO[0] != 0)
        memcpy(D3Info->Progress, &d3msgdata->PRO[1], min(d3msgdata->PRO[1] + 1, (int)sizeof(D3Info->Progress)));
    if (d3msgdata->REDIRECTING[0] != 0)
        memcpy(D3Info->Redirecting, &d3msgdata->REDIRECTING[1], min(d3msgdata->REDIRECTING[1] + 1, (int)sizeof(D3Info->Redirecting)));
    if (d3msgdata->REDIRECTION[0] != 0)
        memcpy(D3Info->Redirection, &d3msgdata->REDIRECTION[1], min(d3msgdata->REDIRECTION[1] + 1, (int)sizeof(D3Info->Redirection)));
    if (d3msgdata->UU[0] != 0)
        memcpy(D3Info->UserUserData, &d3msgdata->UU[1], min(d3msgdata->UU[1] + 1, (int)sizeof(D3Info->UserUserData)));

    D3Info->SendingComplete[0] = d3msgdata->SEND_COMP[0]; /* single octet info element */
    D3Info->ChannelUsage = ConvertChannelUsageToCapi(ExtractChannelUsage(d3msgdata->CHI));

#if 0
    D3Info->ChargingAvailable;
    D3Info->ChargingUnits;
    D3Info->ChargingCurrency;
    D3Info->ExtendedCharges;
    D3Info->ExtendedMultiplier;
	memcpy(D3Info->ExtendedCurrencySign[CAP20_AOC_CURRENCY_SIGN_LEN + 1]);
/*--- Private parameter d3_hndlr --> capi */
	D3Info->BChan;			/* ConnectInd */
    D3Info->ReleaseReason;		/* DisconnectInd */
    D3Info->ReleaseCause;		/* DisconnectInd */
	D3Info->EarlyB3;
#endif
}

#define NUMBER_OF_REJECT_CAUSES     11
unsigned CapiRejectCauseTable [NUMBER_OF_REJECT_CAUSES] = {
        0, /* Accept all */
        0, /* Ignore call */
        0x3480 | D3_NormalCallClearing,
        0x3480 | D3_UserBusy,
        0x3480 | D3_RequestedChannelNotAvailable,
        0x3480 | D3_FacilityRejected,
        0x3480 | D3_ChannelUnacceptable,
        0x3480 | D3_IncompatibleDestination,
        0x3480 | D3_DestinationOutOfOrder,
        0x3480 | D3_CallRejected,
        0x3480 | D3_NormalCallClearing
};

/*---------------------------------------------------------------------------*\
  D3_INFO --> D3N_MSGDATA für D-Kanal Handler
\*---------------------------------------------------------------------------*/
void Convert_D3setupinfoToMsgdata(D3_SETUP_INFO *D3SetupInfo, D3N_MSGDATA *d3msgdata)
{
    unsigned len;
    D3USAGE ChannelUsage;

    assert(d3msgdata != 0);

    /* TODO: Structlängenerweiterung */
    memset(d3msgdata, 0, sizeof(D3N_MSGDATA));
    if (D3SetupInfo == 0) return;

    if (D3SetupInfo->RejCause < NUMBER_OF_REJECT_CAUSES) {
        /* einer der in CAPI definierten Rejectwerte -> auf Netzwerkcause umsetzen */
        TRC(DL_TRC, ("**** RejCause(%u) D3Cause(%u)\n", D3SetupInfo->RejCause, CapiRejectCauseTable[D3SetupInfo->RejCause]) );
        D3SetupInfo->RejCause = CapiRejectCauseTable[D3SetupInfo->RejCause];
    }
    if (D3SetupInfo->RejCause != 0) {
        GenerateCAUSE(d3msgdata->CAUSE, D3SetupInfo->RejCause & 0x7F);
        TRC(DL_TRC, ("**** Cause(0x%02x, %d) vorhanden\n", D3SetupInfo->RejCause & 0x7F, D3SetupInfo->RejCause & 0x7F) );
    }
    if (D3SetupInfo->CalledPartyNumber[0] != 0) { memcpy(&d3msgdata->CALLED[1], &D3SetupInfo->CalledPartyNumber[0], (((D3SetupInfo->CalledPartyNumber[0] + 1) < ((int)sizeof(d3msgdata->CALLED) - 1)) ? (D3SetupInfo->CalledPartyNumber[0] + 1) : ((int)sizeof(d3msgdata->CALLED) - 1))); d3msgdata->CALLED[0] = IET_CALLED_PARTY_NUMBER; };
    if (D3SetupInfo->CalledPartySubaddress[0] != 0) { memcpy(&d3msgdata->CALLED_SUB[1], &D3SetupInfo->CalledPartySubaddress[0], (((D3SetupInfo->CalledPartySubaddress[0] + 1) < ((int)sizeof(d3msgdata->CALLED_SUB) - 1)) ? (D3SetupInfo->CalledPartySubaddress[0] + 1) : ((int)sizeof(d3msgdata->CALLED_SUB) - 1))); d3msgdata->CALLED_SUB[0] = IET_CALLED_PARTY_SUBADDRESS; };
    if (D3SetupInfo->CallingPartyNumber[0] != 0) { memcpy(&d3msgdata->CALLING[1], &D3SetupInfo->CallingPartyNumber[0], (((D3SetupInfo->CallingPartyNumber[0] + 1) < ((int)sizeof(d3msgdata->CALLING) - 1)) ? (D3SetupInfo->CallingPartyNumber[0] + 1) : ((int)sizeof(d3msgdata->CALLING) - 1))); d3msgdata->CALLING[0] = IET_CALLING_PARTY_NUMBER; };
    if (D3SetupInfo->CallingPartySubaddress[0] != 0) { memcpy(&d3msgdata->CALLING_SUB[1], &D3SetupInfo->CallingPartySubaddress[0], (((D3SetupInfo->CallingPartySubaddress[0] + 1) < ((int)sizeof(d3msgdata->CALLING_SUB) - 1)) ? (D3SetupInfo->CallingPartySubaddress[0] + 1) : ((int)sizeof(d3msgdata->CALLING_SUB) - 1))); d3msgdata->CALLING_SUB[0] = IET_CALLING_PARTY_SUBADDRESS; };
    if (D3SetupInfo->ConnectedPartyNumber[0] != 0) { memcpy(&d3msgdata->CONN[1], &D3SetupInfo->ConnectedPartyNumber[0], (((D3SetupInfo->ConnectedPartyNumber[0] + 1) < ((int)sizeof(d3msgdata->CONN) - 1)) ? (D3SetupInfo->ConnectedPartyNumber[0] + 1) : ((int)sizeof(d3msgdata->CONN) - 1))); d3msgdata->CONN[0] = IET_CONNECTED_NUMBER; };
    if (D3SetupInfo->ConnectedPartySubaddress[0] != 0) { memcpy(&d3msgdata->CONN_SUB[1], &D3SetupInfo->ConnectedPartySubaddress[0], (((D3SetupInfo->ConnectedPartySubaddress[0] + 1) < ((int)sizeof(d3msgdata->CONN_SUB) - 1)) ? (D3SetupInfo->ConnectedPartySubaddress[0] + 1) : ((int)sizeof(d3msgdata->CONN_SUB) - 1))); d3msgdata->CONN_SUB[0] = IET_CONNECTED_SUBADDRESS; };
    if (D3SetupInfo->BC[0] != 0) { memcpy(&d3msgdata->BC[1], &D3SetupInfo->BC[0], (((D3SetupInfo->BC[0] + 1) < ((int)sizeof(d3msgdata->BC) - 1)) ? (D3SetupInfo->BC[0] + 1) : ((int)sizeof(d3msgdata->BC) - 1))); d3msgdata->BC[0] = IET_BEARER_CAPABILITY; };
    if (D3SetupInfo->LLC[0] != 0) { memcpy(&d3msgdata->LLC[1], &D3SetupInfo->LLC[0], (((D3SetupInfo->LLC[0] + 1) < ((int)sizeof(d3msgdata->LLC) - 1)) ? (D3SetupInfo->LLC[0] + 1) : ((int)sizeof(d3msgdata->LLC) - 1))); d3msgdata->LLC[0] = IET_LOW_LAYER_COMPATIBILITY; };
    if (D3SetupInfo->HLC[0] != 0) { memcpy(&d3msgdata->HLC[1], &D3SetupInfo->HLC[0], (((D3SetupInfo->HLC[0] + 1) < ((int)sizeof(d3msgdata->HLC) - 1)) ? (D3SetupInfo->HLC[0] + 1) : ((int)sizeof(d3msgdata->HLC) - 1))); d3msgdata->HLC[0] = IET_HIGH_LAYER_COMPATIBILITY; };
    if (D3SetupInfo->KeypadFacility[0] != 0) { memcpy(&d3msgdata->KEYPAD[1], &D3SetupInfo->KeypadFacility[0], (((D3SetupInfo->KeypadFacility[0] + 1) < ((int)sizeof(d3msgdata->KEYPAD) - 1)) ? (D3SetupInfo->KeypadFacility[0] + 1) : ((int)sizeof(d3msgdata->KEYPAD) - 1))); d3msgdata->KEYPAD[0] = IET_KEYPAD_FACILITY; };
    if (D3SetupInfo->UserUserData[0] != 0) { memcpy(&d3msgdata->UU[1], &D3SetupInfo->UserUserData[0], (((D3SetupInfo->UserUserData[0] + 1) < ((int)sizeof(d3msgdata->UU) - 1)) ? (D3SetupInfo->UserUserData[0] + 1) : ((int)sizeof(d3msgdata->UU) - 1))); d3msgdata->UU[0] = IET_USER_USER; };
    if (D3SetupInfo->FacilityDataArray[0] != 0) {
        len = min( D3SetupInfo->FacilityDataArray[0] + 1, (int)sizeof(d3msgdata->FAC) );
        memcpy(d3msgdata->FAC, D3SetupInfo->FacilityDataArray, len);
        d3msgdata->FAC[0] = (unsigned char)len - 1;
    }
    if (D3SetupInfo->CallIdentity[0] != 0) { memcpy(&d3msgdata->CALL_ID[1], &D3SetupInfo->CallIdentity[0], (((D3SetupInfo->CallIdentity[0] + 1) < ((int)sizeof(d3msgdata->CALL_ID) - 1)) ? (D3SetupInfo->CallIdentity[0] + 1) : ((int)sizeof(d3msgdata->CALL_ID) - 1))); d3msgdata->CALL_ID[0] = IET_CALL_IDENTITY; };

    if (D3SetupInfo->ChannelInformation[0] != 0) { memcpy(&d3msgdata->CHI[1], &D3SetupInfo->ChannelInformation[0], (((D3SetupInfo->ConnectedPartySubaddress[0] + 1) < ((int)sizeof(d3msgdata->CHI) - 1)) ? (D3SetupInfo->ChannelInformation[0] + 1) : ((int)sizeof(d3msgdata->CHI) - 1))); d3msgdata->CHI[0] = IET_CHANNEL_IDENTIFICATION; }
    else {
        ChannelUsage = ConvertChannelUsageFromCapi(D3SetupInfo->ChannelUsage);
        if ((ChannelUsage == D3N_UseDChannel) || (ChannelUsage == D3N_UseNoChannel)) {
            GenerateCHI(d3msgdata->CHI, ChannelUsage, NULL /* BChanData */, 1 /* exclusive */);
        }
    }
	if (D3SetupInfo->SendingComplete) {
        d3msgdata->SEND_COMP[0] = IET_SENDING_COMPLETE;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static D3_INFO *AllocD3Info(void) {
    D3_INFO *D3Info;

    D3Info = (D3_INFO *)MEM_SubAlloc( NULL, sizeof(D3_INFO) );
    if (D3Info != 0) {
        memset( D3Info, 0, sizeof(D3_INFO) );
        D3Info->ChannelUsage = cu_UseNoChannel;
    }
    return D3Info;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FreeD3Info(D3_INFO *d3info) {
    assert(d3info != 0);
    MEM_SubFree(NULL, d3info);
}
/*---------------------------------------------------------------------------*\
 PRO darf NULL enthalten
\*---------------------------------------------------------------------------*/
void SendProgressInfo(unsigned CallHandle, MessageType_t MessageType, unsigned char *PRO, unsigned char *CAUSE, unsigned char *UU, unsigned char *FAC)
{                     
    D3_INFO *D3Info = 0;
    PLCI plci;

    TRC(DL_TRC, ("SendProgressInfo: CallHandle(%d) MessageType(%s) PRO(%p) CAUSE(%p) UU(%p)\n", CallHandle, 
                        Name_MessageType_t_(MessageType), PRO, CAUSE, UU) );
	plci = D3N_FindPlciByCallHandle(CallHandle);
    if (plci == NO_PLCI) {

        TRC(DL_ERR, ("SendProgressInfo: CallHandle(%u) nicht gefunden\n", CallHandle) );
        return;
    }
    D3Info = AllocD3Info();
    if (D3Info == 0) {
        TRC(DL_ERR, ("SendProgressInfo: AllocD3Info() fehlgeschlagen\n") );
        return;
    }
    D3Info->MessageTyp = MessageType;
    if ((PRO != 0) && (PRO[0] != 0))
        memcpy(D3Info->Progress, &PRO[1], PRO[1] + 1);
    if ((CAUSE != 0) && (CAUSE[0] != 0))
        memcpy(D3Info->Cause, &CAUSE[1], CAUSE[1] + 1);
    if ((UU != 0) && (UU[0] != 0))
        memcpy(D3Info->UserUserData, &UU[1], UU[1] + 1);
    if ((FAC != 0) && (FAC[0] != 0))
        memcpy(D3Info->FacilityDataArray, &FAC[1], FAC[1] + 1);
    CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SendBChannelInfo(unsigned CallHandle, BChannelData_t *BChanData, D3N_ChannelUsage_t ChannelUsage)
{
    D3_INFO *D3Info = 0;
    BYTE CHI[8];
    PLCI plci;
    unsigned BChan;

    if (BChanData == NULL) {
        TRC(DL_TRC, ("SendBChannelInfo: CallHandle(%u) BChan(NULL) ChannelUsage(%s)\n", 
                    CallHandle, Name_D3N_ChannelUsage_t_(ChannelUsage)) );
        BChan = D3N_NO_BCHAN;
    }
    else {
        TRC(DL_TRC, ("SendBChannelInfo: CallHandle(%u) BChan(%u) ChannelUsage(%s)\n", 
                    CallHandle, BChanData->BChan, Name_D3N_ChannelUsage_t_(ChannelUsage)) );
        BChan = BChanData->BChan;
    }
    plci = D3N_FindPlciByCallHandle(CallHandle);
    if (plci == NO_PLCI) {
        TRC(DL_ERR, ("SendBChannelInfo: CallHandle(%u) nicht gefunden\n", CallHandle) );
        return;
    }
    D3Info = AllocD3Info();
    if (D3Info == 0) {
        TRC(DL_ERR, ("SendBChannelInfo: AllocD3Info() fehlgeschlagen\n") );
        return;
    }
    GenerateCHI(CHI, ChannelUsage, BChanData, 1/* Exclusive */);

    if (ChannelUsage == D3N_UseBChannel) { /* ST: Applikation braucht den virtuellen BChan passend zu den BChans von SIP und POTS */
		D3Info->ChannelInformation[0] = 3;
		D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
		D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
		D3Info->ChannelInformation[3] = (BYTE) (BChan + 0x80 + 
		        ((D3N_GlobalData.FirstNtControllerOffset + ExtractControllerFromCallhandle(CallHandle)) * D3N_MAX_BCHAN));
	} else {
    	memcpy(D3Info->ChannelInformation, &CHI[1], CHI[1] + 1);
	}
		
    D3Info->ChannelUsage = ConvertChannelUsageToCapi(ChannelUsage);
    CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SendDlAktReq(D3N_CallData_t *Call)
{
    PLCI plci;

    assert(Call != 0);    
    TRC(DL_TRC, ("SendDlAktReq: CallHandle(%u) BChanData(%p)\n", Call->CallHandle, Call->BChanData) );
    if ((Call->ChannelUsage == D3N_UseBChannel) && 
        (Call->BChanData != NULL) &&
        Call->BChanData->IsConnected &&
        (Call->state == CSN_10_active)) {
        plci = D3N_FindPlciByCallHandle(Call->CallHandle);
        if (plci != NO_PLCI) {
		    CAPI_DEnqueue32 (DL_AKT_REQ, plci, Call->BChanData->BChan + 
		        ((D3N_GlobalData.FirstNtControllerOffset + Call->ControllerData->ControllerNumber) * D3N_MAX_BCHAN), 
		        D3N_ChanId + Call->ControllerData->ControllerNumber);
		} else {
		    TRC(DL_ERR, ("ConnectBChannel: keinen plci für CallHandle(%u) gefunden\n", Call->CallHandle) );
        }
    }
}    
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SendDlDeaktReq(BChannelData_t *BChanData)
{                                                         
    PLCI plci;
    
    assert(BChanData != NULL);
    TRC(DL_TRC, ("SendDlDeaktReq: BChanData(%p)\n", BChanData) );
    assert(BChanData->IsConnected);
    plci = D3N_FindPlciByCallHandle(BChanData->CallHandle);
    if (plci != NO_PLCI) {
	    CAPI_DEnqueue32 (DL_DEAKT_REQ, plci, BChanData->BChan + 
	        ((D3N_GlobalData.FirstNtControllerOffset + ExtractControllerFromCallhandle(BChanData->CallHandle)) * D3N_MAX_BCHAN), 
	        D3N_ChanId + ExtractControllerFromCallhandle(BChanData->CallHandle));
	} else {
	    TRC(DL_ERR, ("SendDlDeaktReq: keinen plci für CallHandle(%u) gefunden\n", BChanData->CallHandle) );
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CapiSendEstablishInd(PLCI plci, unsigned CallHandle, D3_INFO *D3Info)
{
    D3N_CallData_t *Call;
    
    Call = FindCallByCallHandle(CallHandle);
    if (Call == 0) {
        TRC(DL_ERR, ("D3N_CapiSendEstablishInd: CallHandle(%u) ungültig\n", CallHandle) );
        return;
    }
    if (D3Info == 0) {
        D3Info = AllocD3Info();
        if (D3Info == 0) {
            TRC(DL_ERR, ("D3N_CapiSendEstablishInd: AllocD3Info() fehlgeschlagen\n") );
            return;
        }
    }
    if (D3Info->ConnectedPartySubaddress[0] < 1) {
    	D3Info->ConnectedPartySubaddress[0] = 1; /* Länge */
    	D3Info->ConnectedPartySubaddress[1] = 0x00; /* ungueltig */
    } else {
    	D3Info->ConnectedPartySubaddress[1] &= 0xA8; /* unbenutzte Bits loeschen */
    }
	D3Info->ConnectedPartySubaddress[1] |= ((Call->d2handle & 0x07) | ((Call->d2handle & 0x08) << 1) | ((Call->d2handle & 0x10) << 2));
    CAPI_DEnqueue32(NL_ESTABLISH_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
}    
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void HandleCallControlEvents(D3N_Events_t Event, unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3_INFO *D3Info = 0;
    PLCI plci = NO_PLCI;

    TRC(DL_TRC, ("HandleCallControlEvents: Event(%s) CallHandle(%u) d3msgdata(0x%08lx)\n",
                    Name_D3N_Events_t(Event), CallHandle, d3msgdata) );
    switch (Event) {
    case D3E_NL_NOTIFY_IND:
        D3Info = (D3_INFO *)MEM_SubAlloc(NULL, 3); /* D3Info wird mißbraucht um den Notification Indicator unterzubringen */
        if (D3Info == 0) {
            TRC(DL_ERR, ("HandleCallControlEvents: AllocD3Info() fehlgeschlagen\n") );
            return;
        }
        memcpy (D3Info, d3msgdata->NOT, 3);
        goto FIND_PLCI;

    case D3E_NL_SETUP_IND:
    case D3E_NL_INFO_IND:
    case D3E_NL_RELEASE_CONF:
    case D3E_NL_RELEASE_IND:
    case D3E_NL_SETUP_CONF:
    case D3E_NL_CONNECT_IND:
    case D3E_NL_RESUME_IND:
    case D3E_NL_USER_INFORMATION_IND:
        D3Info = AllocD3Info();
        if (D3Info == 0) {
            TRC(DL_ERR, ("HandleCallControlEvents: AllocD3Info() fehlgeschlagen\n") );
            return;
        }
        Convert_MsgdataToD3info(d3msgdata, D3Info, ExtractControllerFromCallhandle(CallHandle));
        if (Event == D3E_NL_SETUP_IND) {
            plci = D3N_CRAlloc(CallHandle);
            if (plci == NO_PLCI) {
                TRC(DL_ERR, ("HandleCallControlEvents: D3N_CRAlloc() fehlgeschlagen\n") );
                FreeD3Info(D3Info);
                return;
            }
            break;
        }
        if ((Event == D3E_NL_INFO_IND) && ((CallHandle & CALLHANDLE_MASK) == 0)) {
			D3Info->ReleaseReason = (int)d3msgdata->CallReference; /* TeiNachObenTunneln */
    		plci = D3_MAX_PLCI + D3N_GlobalData.FirstNtControllerOffset + ExtractControllerFromCallhandle(CallHandle);
            break;
		}
        /* kein break */
    case D3E_NL_DISCONNECT_IND:
    /* ein PLCI muss immer gefunden werden, auch wenn die Msg nicht weiterverarbeitet wird */
    case D3E_NL_MORE_INFO_IND:
    case D3E_NL_PROGRESS_IND:
    case D3E_NL_PROCEEDING_IND:
    case D3E_NL_ALERTING_IND:
    case D3E_NL_STATUS_IND:
    case D3E_NL_SUSPEND_IND:
    case D3E_NL_TIMEOUT_IND:
    case D3E_NL_REJECT_IND:

FIND_PLCI:
        plci = D3N_FindPlciByCallHandle(CallHandle);
        if (plci == NO_PLCI) {
            TRC(DL_ERR, ("HandleCallControlEvents: D3N_FindPlciByCallHandle() fehlgeschlagen\n") );
            if (D3Info != 0)
                FreeD3Info(D3Info);
            return;
        }
        break;
    default:
        break;
    }
    /*---------------------------------------------------------------------------------*/
    switch (Event) {
    case D3E_NL_SETUP_IND: {
        D3N_CallData_t *Call;

        assert(plci != NO_PLCI);
        if ((Call = FindCallByCallHandle(CallHandle)) != 0) {
			if (D3Info->CallingPartySubaddress[0] < 1) {
		    	D3Info->CallingPartySubaddress[0] = 1; /* Länge */
		    	D3Info->CallingPartySubaddress[1] = 0x00; /* ungueltig */
		    } else {
		    	D3Info->CallingPartySubaddress[1] &= 0xA8; /* unbenutzte Bits loeschen */
		    }
			D3Info->CallingPartySubaddress[1] |= ((Call->d2handle & 0x07) | ((Call->d2handle & 0x08) << 1) | ((Call->d2handle & 0x10) << 2));
			if ((Call->ChannelUsage == D3N_UseBChannel) && 
				(Call->BChanData != NULL)) {
				D3Info->BChan = Call->BChanData->BChan + 
					((D3N_GlobalData.FirstNtControllerOffset + ExtractControllerFromCallhandle(CallHandle)) * D3N_MAX_BCHAN);  
			} else {
				D3Info->BChan = UNDEF_BCHAN;
			}
		} else {
			D3Info->BChan = UNDEF_BCHAN;
        }
        CAPI_DEnqueue32(NL_ACTIVATE_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
		if (D3Info->SendingComplete[0] != 0) {
			D3N_NL_PROCEEDING_REQ(CallHandle, NULL);
		} else {
        	D3N_NL_MORE_INFO_REQ(CallHandle, NULL);
		}
        break;
    }        
    case D3E_NL_USER_INFORMATION_IND:
    case D3E_NL_INFO_IND:
        assert(plci != NO_PLCI);
        CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
        break;
        
    case D3E_NL_RELEASE_CONF:
    case D3E_NL_RELEASE_IND:
        assert(plci != NO_PLCI);
		{
    		D3_INFO *D3Info1;
        	D3Info1 = AllocD3Info();
        	if (D3Info1 == 0) {
        	    TRC(DL_ERR, ("HandleCallControlEvents: 2. AllocD3Info() fehlgeschlagen\n") );
        	} else {
        		Convert_MsgdataToD3info(d3msgdata, D3Info1, ExtractControllerFromCallhandle(CallHandle));
        		CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info1), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
			}
		}
        CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
        D3N_CRFree(plci);
        break;

    case D3E_NL_NOTIFY_IND:
        assert(plci != NO_PLCI);
        CAPI_DEnqueue32(NOTIFY_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
        break;

    case D3E_NL_SETUP_CONF:
    case D3E_NL_CONNECT_IND:
        assert(plci != NO_PLCI);
        D3N_NL_SETUP_COMPLETE_REQ(CallHandle, NULL);
		{
    		D3_INFO *D3Info1;
        	D3Info1 = AllocD3Info();
        	if (D3Info1 == 0) {
        	    TRC(DL_ERR, ("HandleCallControlEvents: 2. AllocD3Info() fehlgeschlagen\n") );
        	} else {
        		Convert_MsgdataToD3info(d3msgdata, D3Info1, ExtractControllerFromCallhandle(CallHandle));
        		CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info1), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
			}
		}
        D3N_CapiSendEstablishInd(plci, CallHandle, D3Info);
        break;

    case D3E_NL_DISCONNECT_IND:
        assert(plci != NO_PLCI);
        assert(D3Info == 0);
		{
        	D3Info = AllocD3Info();
        	if (D3Info == 0) {
        	    TRC(DL_ERR, ("HandleCallControlEvents: AllocD3Info() fehlgeschlagen\n") );
        		D3N_NL_RELEASE_REQ(CallHandle, NULL);
        	} else {
				D3Info->EarlyB3 = TRUE;
        		CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(D3Info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
			}
		}
        break;

    case D3E_NL_SUSPEND_IND:
        assert(D3Info == 0);
        D3N_NL_SUSPEND_RESP(CallHandle, NULL);
        break;

    case D3E_NL_RESUME_IND:
        assert(plci != NO_PLCI);
        D3N_NL_RESUME_RESP(CallHandle, NULL);
        D3N_CapiSendEstablishInd(plci, CallHandle, D3Info);
        break;

    case D3E_NL_MORE_INFO_IND:
    case D3E_NL_PROGRESS_IND:
    case D3E_NL_PROCEEDING_IND:
    case D3E_NL_ALERTING_IND:
    case D3E_NL_STATUS_IND:
    case D3E_NL_TIMEOUT_IND:
    case D3E_NL_REJECT_IND:
        assert(D3Info == 0);
        break;

    default:
        TRC(DL_ERR, ("HandleCallControlEvents: unbekannter Event\n") );
        assert(D3Info == 0);
        break;
    }

}
/*---------------------------------------------------------------------------*\
  Messages D3N --> Call Control 
\*---------------------------------------------------------------------------*/
/* abgehender Ruf */
void CC_NL_SETUP_IND     (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_SETUP_IND, CallHandle, d3msgdata);}
/* ankommender Ruf */
void CC_NL_MORE_INFO_IND (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_MORE_INFO_IND, CallHandle, d3msgdata);}
void CC_NL_PROGRESS_IND  (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_PROGRESS_IND, CallHandle, d3msgdata);}
void CC_NL_PROCEEDING_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_PROCEEDING_IND, CallHandle, d3msgdata);}
void CC_NL_ALERTING_IND  (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_ALERTING_IND, CallHandle, d3msgdata);}
void CC_NL_SETUP_CONF    (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_SETUP_CONF, CallHandle, d3msgdata);}
void CC_NL_CONNECT_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_CONNECT_IND, CallHandle, d3msgdata);}
/* Info Ind kann in vielen States kommen */
void CC_NL_INFO_IND      (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_INFO_IND, CallHandle, d3msgdata);}
/* Verbindung steht */
void CC_NL_NOTIFY_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_NOTIFY_IND, CallHandle, d3msgdata);}
/* Netzwerk baut ab */
void CC_NL_RELEASE_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_RELEASE_IND, CallHandle, d3msgdata);}
/* Endgerät baut ab */
void CC_NL_DISCONNECT_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_DISCONNECT_IND, CallHandle, d3msgdata);}
void CC_NL_RELEASE_CONF  (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_RELEASE_CONF, CallHandle, d3msgdata);}
/* Supplementary services */
void CC_NL_SUSPEND_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_SUSPEND_IND, CallHandle, d3msgdata);}
void CC_NL_RESUME_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_RESUME_IND, CallHandle, d3msgdata);}
/* Fehler */
void CC_NL_STATUS_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_STATUS_IND, CallHandle, d3msgdata);}
void CC_NL_USER_INFORMATION_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_USER_INFORMATION_IND, CallHandle, d3msgdata);}
void CC_NL_REJECT_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata) {HandleCallControlEvents(D3E_NL_REJECT_IND, CallHandle, d3msgdata);}
void CC_NL_TIMEOUT_IND   (unsigned CallHandle __attribute__((unused)), D3N_TIMER_t Timer __attribute__((unused))) {}


#if 0
/*---------------------------------------------------------------------------*\
  Messages Call Control --> CAPI 
CAPI_DEnqueue32(NL_ACTIVATE_IND,    D3Data.plci,    QUEUE_Ptr2Param(pD3Info),       D3N_ChanId);
CAPI_DEnqueue32(NL_ESTABLISH_IND,   D3Data.plci,    QUEUE_Ptr2Param(pD3Info),       D3N_ChanId);
CAPI_DEnqueue32(NL_INFO_IND,        D3Data.plci,    QUEUE_Ptr2Param(pD3Info),       D3N_ChanId);
CAPI_DEnqueue32(NL_RELEASE_IND,     D3Data.plci,    QUEUE_Ptr2Param(pD3Info),       D3N_ChanId);
    case DL_EARLYB3_REQ:
    case DL_AKT_REQ:
    case DL_DEAKT_REQ:
    case DL_CR_FREE_IND:
// Suppl Services erst mal nicht
CAPI_DEnqueue32(HOLD_IND,           D3Data.plci,    0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(RETRIEVE_IND,       D3Data.plci,    0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(SUSPEND_IND,        D3Data.plci,    0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(RESUME_IND,         D3Data.plci,    0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(ECT_IND,            D3Data.plci,    0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(PTY3_BEGIN_IND,     D3_3PTYReqPLCI, 0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(PTY3_END_IND,       D3Data.plci,    0x3303,                         D3N_ChanId);
CAPI_DEnqueue32(SUPPLSERVICE_IND,   D3Data.plci,    QUEUE_Ptr2Param(pSupplServInfo), D3N_ChanId);
CAPI_DEnqueue32(NOTIFY_IND,         D3Data.plci,    QUEUE_Ptr2Param(p),             D3N_ChanId);
\*---------------------------------------------------------------------------*/
#endif /* #if 0 */



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void FreeCAPIParams(D3_SETUP_INFO *d3setupinfo) {
    MEM_SubFree(NULL, d3setupinfo);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_FacContainsInfoElement(unsigned char *FAC, InfoElementType_t InfoElement)
{
    unsigned char *p = FAC;
    unsigned len;

    if ((FAC == 0) || (*FAC == 0)) return 0;
    len = *FAC;
    p++;
    while (p <= (FAC + len)) {
        if (*p == InfoElement) return 1;
        p += InfoElementSize(p);
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CapiInterfaceHandler(USHORT Msg, int32 P1, int32 P2, BCHAN BChan)
{
    PLCI                plci;
    D3_SETUP_INFO       *d3setupinfo = 0;
    D3_SupplServiceSETUP_INFO *d3supplservicesetupinfo = 0;
    static D3N_MSGDATA  d3msgdata;
    unsigned            CallHandle = 0;
    unsigned            Controller;

    plci = (PLCI)P1;

    if ((Msg == SUPPLSERVICE_REQ) || (Msg == SUPPLSERVICE_RESP)) {
        d3supplservicesetupinfo = (D3_SupplServiceSETUP_INFO *)QUEUE_Param2Ptr(P2);
        assert (d3supplservicesetupinfo != NULL);
    }
    else {
        d3setupinfo = QUEUE_Param2Ptr(P2);
        assert ((d3setupinfo != NULL) || (Msg == NL_ESTABLISH_RESP) || (Msg == NL_DEACTIVATE_REQ));
        Convert_D3setupinfoToMsgdata(d3setupinfo, &d3msgdata);
    }
    assert(ChM_GetChannelNr(BChan) >= D3N_GlobalData.FirstNtControllerOffset);
    Controller = ChM_GetChannelNr(BChan) - D3N_GlobalData.FirstNtControllerOffset;
    CallHandle = D3N_FindCallHandleByPlci(plci);
    
#if !defined (NDEBUG)    
    if (CallHandle != 0) {
        TRC(DL_TRC, ("D3N_CapiInterfacePoll: Chan(%d, %02x) Event(%s) CallHandle(%u) state(%s) plci(%u) d3setupinfo(0x%08lx)\n",
                    ChM_GetChannelNr(BChan), ChM_GetChannelTyp(BChan),
                    MSGTYPE(Msg), CallHandle, Name_CallState_Network_t_(D3N_GetState(CallHandle)), plci, d3setupinfo) );
    } else {
        TRC(DL_TRC, ("D3N_CapiInterfacePoll: Chan(%d, %02x) Event(%s) CallHandle(--) state(--) plci(%u) d3setupinfo(0x%08lx)\n",
                    ChM_GetChannelNr(BChan), ChM_GetChannelTyp(BChan), MSGTYPE(Msg), plci, d3setupinfo) );
    }         
#endif
    
    switch (Msg) {
    case NL_ESTABLISH_REQ:
        D3N_NL_SETUP_REQ(CallHandle, &d3msgdata);
        break;

    case NL_ACTIVATE_RESP:
        if (D3N_GetState(CallHandle) == 1)
            D3N_NL_MORE_INFO_REQ(CallHandle, &d3msgdata);

        D3N_NL_SETUP_RESP(CallHandle, &d3msgdata);
        D3N_CapiSendEstablishInd(plci, CallHandle, 0);
        break;

    case NL_ESTABLISH_RESP:
        break;

    case NL_INFO_REQ:
        if (D3N_FacContainsInfoElement(d3msgdata.FAC, IET_FACILITY)) {
            D3N_CallData_t *Call;

            Call = FindCallByCallHandle(CallHandle);
            if (Call != 0)
                Send_D3N_MSG_FACILITY (Call->cr, Call->d2handle, &d3msgdata);
			else if (d3setupinfo->SendingComplete & 0x8000) { /* TeiNachUntenTunneln */
                /*--- ((Call->d2handle & 0x07) | ((Call->d2handle & 0x08) << 1) | ((Call->d2handle & 0x10) << 2)); ---*/
                Send_D3N_MSG_FACILITY (D3N_DUMMY_CALL_REFERENCE, EncodeFacilityD2handle((d3setupinfo->SendingComplete & 0x7fff), Controller), &d3msgdata);
			} else
                Send_D3N_MSG_FACILITY (D3N_DUMMY_CALL_REFERENCE, EncodeBroadcastD2handle(Controller), &d3msgdata);
        }
        else if (D3N_FacContainsInfoElement(d3msgdata.FAC, IET_PROGRESS_INDICATOR)) {
            D3N_NL_PROGRESS_REQ(CallHandle, &d3msgdata);
        }
        else  if (D3N_FacContainsInfoElement(d3msgdata.FAC, IET_NOTIFICATION_INDICATOR)) {
            D3N_NL_NOTIFY_REQ(CallHandle, &d3msgdata);
        }
        else if (d3msgdata.UU[0] != 0) {
            D3N_NL_USER_INFORMATION_REQ(CallHandle, &d3msgdata);
        } 
        else {
            D3N_NL_INFO_REQ(CallHandle, &d3msgdata);
        }
        break;

    case NL_ALERT_REQ:
        if (d3setupinfo->SendingComplete) {
            TRC(DL_TRC, ("NL_ALERT_REQ mit SendingComplete (ProceedingReq)\n") );
            D3N_NL_PROCEEDING_REQ(CallHandle, &d3msgdata);
        }
        else {
            TRC(DL_TRC, ("NL_ALERT_REQ ohne SendingComplete\n") );
            D3N_NL_ALERTING_REQ(CallHandle, &d3msgdata);
        }
        break;

    case NL_RELEASE_REQ:
        D3N_NL_DISCONNECT_REQ(CallHandle, &d3msgdata);
        break;

#   if defined(HOLD)
	case HOLD_REQ:
		CAPI_DEnqueue32(HOLD_IND, plci, 0x3604, D3N_ChanId + Controller); /*--- notImplemented ---*/
		break;
	case RETRIEVE_REQ:
		CAPI_DEnqueue32(RETRIEVE_IND, plci, 0x3604, D3N_ChanId + Controller); /*--- notImplemented ---*/
		break;
#   endif
#   if defined(SUSPEND)
	case SUSPEND_REQ:
		CAPI_DEnqueue32(SUSPEND_IND, plci, 0x3604, D3N_ChanId + Controller); /*--- notImplemented ---*/
		break;
	case RESUME_REQ:
		CAPI_DEnqueue32(RESUME_IND, plci, 0x3604, D3N_ChanId + Controller); /*--- notImplemented ---*/
		break;
#   endif
	case ECT_REQ: {
#   if defined(ECT_NT)
        /* diese Nachricht gilt als positive Antwort auf ECT_AskForPermission(EctExecute) */
        unsigned HeldCallHandle;

        HeldCallHandle = D3N_FindCallHandleByPlci(d3setupinfo->HeldPlci);
        TRC(DL_TRC, ("EctExecute: plci(%u) CallHandle(%u)  HeldPlci(%u) HeldCallHandle(%u)\n",
                                plci, CallHandle, d3setupinfo->HeldPlci, HeldCallHandle) );
        if ((HeldCallHandle != 0) &&
        	(D3N_ECT_Permission_Resp(Controller, ECT_OP_EctExecute, HeldCallHandle, CallHandle) == 0)) {
			CAPI_DEnqueue32(ECT_IND, plci, 0, D3N_ChanId + Controller);
			break;
		}
		CAPI_DEnqueue32(ECT_IND, plci, 0x3600 | D3N_FAC_invalidCallState, D3N_ChanId + Controller);
#   else
		CAPI_DEnqueue32(ECT_IND, plci, 0x3604, D3N_ChanId + Controller); /*--- notImplemented ---*/
#   endif
		break;
    }
	case PTY3_BEGIN_REQ: {
#   if defined(PTY3_NT)
        /* diese Nachricht gilt als positive Antwort auf PTY3_AskForPermission(3PTY_Begin) */
        unsigned HeldCallHandle;

        HeldCallHandle = D3N_FindCallHandleByPlci(d3setupinfo->HeldPlci);
        TRC(DL_TRC, ("PTY3_BEGIN_REQ: plci(%u) CallHandle(%u)  HeldPlci(%u) HeldCallHandle(%u)\n",
                                plci, CallHandle, d3setupinfo->HeldPlci, HeldCallHandle) );
        if ((HeldCallHandle != 0) &&
        	(D3N_PTY3_Permission_Resp(Controller, PTY3_OP_Begin, HeldCallHandle, CallHandle) == 0)) {
			CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0, D3N_ChanId + Controller);
			break;
		}
		CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3600 | D3N_FAC_invalidCallState, D3N_ChanId + Controller);
#   else
		CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3604, D3N_ChanId + Controller); /*--- notImplemented ---*/
#   endif
		break;
    }
    case PTY3_END_REQ: {
#   if defined(PTY3_NT)
        unsigned HeldCallHandle;

        HeldCallHandle = D3N_FindCallHandleByPlci(d3setupinfo->HeldPlci);
        TRC(DL_TRC, ("PTY3_END_REQ: plci(%u) CallHandle(%u)  HeldPlci(%u) HeldCallHandle(%u)\n",
                                plci, CallHandle, d3setupinfo->HeldPlci, HeldCallHandle) );
        /* Das Ende der Dreierkonferenz wird lokal bestätigt und CAPI nur benachrichtigt, diese Antwort ist überflüssig */
        //D3N_PTY3_Permission_Resp(PTY3_OP_End, HeldCallHandle, CallHandle);
#   endif
		CAPI_DEnqueue32(PTY3_END_IND, plci, 0x3600 | D3N_FAC_notImplemented, D3N_ChanId + Controller);
		break;
    }
#   if defined(SUPPL_SERVICES_NT)
    case SUPPLSERVICE_REQ:
        switch (d3supplservicesetupinfo->SupplServiceTyp ) {

#       if defined(MWI_NT)
        case TypMWI: {
            D3_MWISETUPINFO *MWIInfo = &d3supplservicesetupinfo->SupplServiceInfo.MWIInfo;

            switch (MWIInfo->Operation) {
            case MWI_OP_Activate:
                /* MWI Activate wird mißbraucht um ohne viel Aufwand zum NT-Stack ein MWI Indicate zu senden */
                Send_MWI_Indicate_Inv(Controller,
                                MWIInfo->ReceivingUserNumber,
                                MWIInfo->ControllingUserNumber,
                                MWIInfo->BasicService,
                                MWIInfo->NumberOfMessages,
                                MWIInfo->ControllingUserProvidedNumber,
                                MWIInfo->GeneralizedTime,
                                MWIInfo->MessageReference,
                                MWIInfo->MessageStatus);
                break;
            default:
                break;
            }
            break;
        }
#       endif /* #if defined(MWI_NT) */

#       if defined(CF_NT)
        case TypCF:
            D3N_CF_Req(Controller, &((D3_SupplServiceINFO *)QUEUE_Param2Ptr(P2))->SupplServiceInfo.CFInfo, CallHandle);
            break;
#       endif /* #if defined(CF_NT) */

#       if defined(CCBS_NT)
        case TypCCBS:
            D3N_CCBS_Req(Controller, &((D3_SupplServiceINFO *)QUEUE_Param2Ptr(P2))->SupplServiceInfo.CCBSInfo, CallHandle);
            break;

#       endif /* #if defined(CCBS_NT) */

#       if defined(CCNR_NT)
        case TypCCNR:
            D3N_CCNR_Req(Controller, &((D3_SupplServiceINFO *)QUEUE_Param2Ptr(P2))->SupplServiceInfo.CCNRInfo, CallHandle);
            break;

#       endif /* #if defined(CCNR_NT) */

        default:
            break;
        }
		break;
	case SUPPLSERVICE_RESP:
        break;
#   endif /* #if defined(SUPPL_SERVICES_NT) */

    default:
        break;
    }
    if (d3supplservicesetupinfo != 0) {
        MEM_SubFree(NULL, d3supplservicesetupinfo);
        d3supplservicesetupinfo = 0;
    }
    if (d3setupinfo != 0) {
        FreeCAPIParams(d3setupinfo);
        d3setupinfo = 0;
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CapiInterfaceStateChange(unsigned CallHandle, CallState_Network_t State, D2_HANDLE d2handle __attribute__((unused)))
{
    PLCI plci;
    D3_INFO *d3info;

    plci = D3N_FindPlciByCallHandle(CallHandle);
    if (plci == NO_PLCI) {
        //TRC(DL_TRC, ("D3N_CapiInterfaceStateChange: CallHandle nicht gefunden -> ignore\n") );
        return;
    }
    switch (State) {
    case CSN_00_null_state:
        d3info = AllocD3Info();
        if (d3info == 0) {
            TRC(DL_ERR, ("D3N_CapiInterfaceStateChange: AllocD3Info() fehlgeschlagen\n") );
            return;
        }
        CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(d3info), D3N_ChanId + ExtractControllerFromCallhandle(CallHandle));
        break;

    case CSN_10_active:
        break;
    default:
        break;
    }
}

#if 0
/*---------------------------------------------------------------------------*\
  Messages CAPI --> Call Control
D3_Enqueue32 (NL_ESTABLISH_REQ,     plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (NL_ACTIVATE_RESP,     plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (NL_ESTABLISH_RESP,    plci, 0,                                CAP_PLCIDChan(plci));
D3_Enqueue32 (NL_INFO_REQ,          plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (NL_ALERT_REQ,         plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (NL_RELEASE_REQ,       plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (DL_EARLYB3_CONF,      plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
// Suppl Services erst mal nicht 
D3_Enqueue32 (HOLD_REQ,             plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (RETRIEVE_REQ,         plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (SUSPEND_REQ,          plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (RESUME_REQ,           plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (ECT_REQ,              plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (PTY3_BEGIN_REQ,       plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (PTY3_END_REQ,         plci, QUEUE_Ptr2Param(pD3SetupInfo),    CAP_PLCIDChan(plci));
D3_Enqueue32 (SUPPLSERVICE_REQ,     plci, QUEUE_Ptr2Param(pMCIDInfo),       CAP_PLCIDChan(plci));
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
  Messages Call Control --> D3N
\*---------------------------------------------------------------------------*/
/* ankommender Ruf */
D3N_Error D3N_NL_SETUP_REQ          (unsigned SetupHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_SETUP_COMPLETE_REQ (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* abgehender Ruf */
D3N_Error D3N_NL_MORE_INFO_REQ      (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_PROGRESS_REQ       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_PROCEEDING_REQ     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_ALERTING_REQ       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_SETUP_RESP         (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* abgehenden Ruf ablehnen */
D3N_Error D3N_NL_REJECT_REQ         (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* InfoReq kann in vielen States gesendet werden */
D3N_Error D3N_NL_INFO_REQ           (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* Verbindung steht */
D3N_Error D3N_NL_NOTIFY_REQ         (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_USER_INFORMATION_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* Netzwerk baut ab */
D3N_Error D3N_NL_DISCONNECT_REQ     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* Endgerät baut ab */
D3N_Error D3N_NL_RELEASE_REQ        (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* Statusabfrage (für Fehlerfall ?!?!) */
D3N_Error D3N_NL_STATUS_ENQUIRY_REQ (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* Supplementary Services */
D3N_Error D3N_NL_SUSPEND_REJECT_REQ (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_SUSPEND_RESP       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_RESUME_REJECT_REQ  (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_RESUME_RESP        (unsigned CallHandle, D3N_MSGDATA *d3msgdata);

#endif /* #if 0 */


#endif /* #if !defined(KILL_NT_MODE) */
