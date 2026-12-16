/*---------------------------------------------------------------------------*\
 * $Id: sipd3_hdl.c 1.36 2006/10/16 17:09:37Z strevisany Exp $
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
#include "d3_send.h"
#include "d3_hndlr.h"
#include "d3_cr.h"
#include "d3_bch.h"
#include "sipd3_hdl.h"
#include "lower.h"
#include "d3_etsi.h"
#include "facility.h"
#include "fac_3pty.h"
#include "fac_ect.h"
#include "fac_mwi.h"
#include "fac_mcid.h"
#include "fac_cf.h"
#include "fac_ccbs.h"
#include "blk.h"
#if defined(FRITZX)
#include "manufx.h"
#include "capidef.h"
#endif

#include "asn1.h"
#include "fac_aoc.h"

static unsigned SIPD3_HandleFacility(BYTE *Facility, D3_INFO *pD3Info);

#if defined(SIP)
/*--- #define DEBUG ---*/
/*--- #define CA_PRINTF(args...) printk("<3>" args) ---*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define maxSIPAccounts 100
static BYTE SIPRules[maxSIPAccounts+1][CAP20_USERUSERDATA_LEN+1];
static BYTE SIP_MSN[maxSIPAccounts+1][CAP20_ADDRESS_LEN+1];
static long SIP_MWI[maxSIPAccounts];
static long SIP_CF[maxSIPAccounts];
extern D3_SETUP_INFO DEFAULTCapiParam;
#if defined(SUPPL_SERVICES)
static D3_SupplServiceSETUP_INFO *pD3_SuppServParam;

#if defined(TRACE)
static unsigned char        TxBuffer[256];
#endif
#endif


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
    if (D3_BCh != -1) return 0;

	BChannel = (D3_Interface*D_MAX_CHANs);
    if ((unsigned)BChannel >= D3_MAX_BCHAN) {
        return -1;
    }
	for (i = 0; i < (D_MAX_CHANs + ADD_SIP_BCHANNEL); i++, BChannel++) {
		if (D3Data.BChannelUsedByPLCI[BChannel] == NO_PLCI) {
			if (BLK_TestForFreeHWChannel(BChannel) != 0)
				{
				/*----- Kanal belegen -----*/
				D3Data.BChannelUsedByPLCI[BChannel] = D3Data.plci;
				D3_BCh = BChannel;
				D3_BKanal = BCH_ALLOCATED;
				return 0;
			}
			return -2;
		}
	}
	/* wenn POTS und SIP, bekommt POTS auch nur 1 BChannel */
#if (ADD_SIP_BCHANNEL == 0) && (defined (NT_D_CHANNEL) || (VIRTUAL_SIP_BCHANNEL == (2 * D_MAX_CHANs))) && defined(POTS_D_CHANNEL)/* 3*SIP */
	if (D3_Interface == SIP_D_CHANNEL) {
		BChannel = (POTS_D_CHANNEL * D_MAX_CHANs) + 1;
		if (D3Data.BChannelUsedByPLCI[BChannel] == NO_PLCI) {
			if (BLK_TestForFreeHWChannel(BChannel) != 0) {
				/*----- Kanal belegen -----*/
				D3Data.BChannelUsedByPLCI[BChannel] = D3Data.plci;
				D3_BCh = BChannel;
				D3_BKanal = BCH_ALLOCATED;
				return 0;
			}
		}
	}
#endif
	return -2;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int D3_BIncommingEarlyB3 (int Progress) {

    if (D3Data.plci == NO_PLCI) return -1;
    if (D3_SIP_UnrestrictedData != FALSE) return -1;
    if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) return -1; /* nur NT Seite hat echten Bkanal allociert */

	if ((D3_BKanal == BCH_EARLY_B3_PROGRESS) || (D3_BKanal == BCH_ALLOCATED)) {
		B1_Enqueue32(PH_EARLYB3_REQ, Progress, 0, D3_BCh);
		D3_BKanal = (Progress) ? BCH_EARLY_B3_PROGRESS : BCH_ALLOCATED;
		return 0;
	} else if ((D3_BKanal == BCH_ACTIVATED) || (D3_BKanal == BCH_EARLY_B3)) {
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
static unsigned int Make_SIP2ISDN_Number(BYTE *Number, unsigned int len, unsigned int maxlen,
									unsigned int sipindex) {
	static BYTE tmpnum[CAP20_ADDRESS_LEN];
	BYTE *Rule;
	BYTE *Match;
	unsigned int rule_len;
	int i;
	int j = 0;
	int MatchedLen = 0;
	for (i=0; i<(int)len; i++) {
		if ((Number[i] != '*') && (Number[i] != '#') && ((Number[i] < '0') || (Number[i] > '9'))) {
			len = i;
			break;
		}
	}
	if (sipindex >= (maxSIPAccounts+1)) return len;

	Rule = SIPRules[sipindex];
	Match = Rule;
	rule_len = *Rule;
	if (rule_len == 0)  return len;

	Rule++;
	if (maxlen > CAP20_ADDRESS_LEN) maxlen = CAP20_ADDRESS_LEN;
	while (rule_len) {
		rule_len--;
		switch (*Rule) {
		case '*':
			if (j >= 0) {
				i = 0;
				for (;;) {
					if (rule_len == 0) goto ruleend;
					rule_len--;
					Rule++;
					if ((*Rule == '#') || (*Rule == ';') || (*Rule == 0)) {
ruleend:
						MatchedLen = j;
						while (j) {
							j--;
							tmpnum[j] = Match[j];
						}
						while ((i < (int)len) && (MatchedLen<(int)maxlen)) {
							tmpnum[MatchedLen++] = Number[i++];
						}
                        /*--- j ist jetzt 0 ---*/
						break;
					}

					if ((i >= (int)len) || (Number[i] != *Rule)) {
						j = -1; /*--- bis nächste '#' alles ignorieren ---*/
						break;
					} else {
						i++;
					}
				}
			}
			break;
		case '#':
		case ';':
			j = 0;
			break;
		default:
			if (j == 0) {
				Match = Rule;
				j = 1;
			} else if (j > 0) {
				j++;
			}
			break;
		}
		Rule++;
	}
	if (MatchedLen > 0) {
		if ((Number[0] == '0') && (tmpnum[0] == '0') && (tmpnum[1] == '0') && 
			(strstr(SIPRules[sipindex], "00*#0*49#*49") != NULL)) {
			/* nix machen, denn eigentlich International, aber leider kommt Nummer mit führender '0' rein */
		} else {
			len = MatchedLen;
			i = 0;
			while (MatchedLen--) {
				Number[i] = tmpnum[i];
				i++;
			}
		}
	}
	return len;
}
/*---------------------------------------------------------------------------*\
  InfoElement ans FacilityDataArray anhängen und die Länge vorne richtig erweitern
\*---------------------------------------------------------------------------*/
void AddInfoElement(BYTE *FacilityDataArray, BYTE *Info, InfoElementType_t InfoType)
{
	BYTE *p;

	if (FacilityDataArray == NULL) return;
	if ((Info != NULL) && Info[0] != 0) {
		p = FacilityDataArray + FacilityDataArray[0] + 1;
		*(p++) = InfoType;
		memcpy(p, Info, Info[0] + 1);
		FacilityDataArray[0] += Info[0] + 2;
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned int Make_ISDN2SIP_Number(BYTE *Number, unsigned int len, unsigned int maxlen,
									unsigned int sipindex, unsigned int clir __attribute__((unused))) {
	static BYTE tmpnum[CAP20_ADDRESS_LEN];
	BYTE *Rule;
	BYTE *Suffix;
	unsigned int rule_len;
	int i = 0;
	int j = 0;

	if (sipindex >= (maxSIPAccounts+1)) return len;

	Rule = SIPRules[sipindex];
	rule_len = *Rule;
	if (rule_len == 0)  return len;
	if ((*Number == '*') || (*Number == '#')) return len;

	Rule++;
	Suffix = Rule;
	if (maxlen > CAP20_ADDRESS_LEN) maxlen = CAP20_ADDRESS_LEN;
	while (rule_len) {
		rule_len--;
		switch (*Rule) {
		case '*':
			if (j == 0) {
				while (rule_len) {
					rule_len--;
					Rule++;
					if ((*Rule == '#') || (*Rule == ';') || (*Rule == 0)) break;
					if (j<(int)maxlen) {
						tmpnum[j++] = *Rule;
					}
				}
				while ((i < (int)len) && (j<(int)maxlen)){
					tmpnum[j++] = Number[i++];
				}
				len = j;
				i = 0;
				while (j--) {
					Number[i] = tmpnum[i];
					i++;
				}
			}
			Suffix = Rule;
			break;
		case '#':
		case ';':
			if (j == 1) j = 0;
			Suffix = Rule;
			break;
		default:
			if (j == 0) {
				if ((i >= (int)len) || (Number[i] != *Rule)) {
					j = 1;
					i = 0;
				} else {
					i++;
				}
			}
			break;
		}
		Rule++;
	}

	if ((*Suffix == '#') || (*Suffix == ';')) {
#if 0 /* macht jetzt der voipd */
		if (clir) {
			if (((Suffix - 4) > SIPRules[sipindex]) && (memcmp((Suffix - 4), "#aol", 4) == 0)) {
				j = 0;
				i = 0;
				while (i < len) {
					tmpnum[i] = Number[i];
					i++;
				}
				Number[j++] = '*';
				Number[j++] = '3';
				Number[j++] = '1';
				Number[j++] = '#';
				i = 0;
				while ((i < len) && (j<maxlen)){
					Number[j++] = tmpnum[i++];
				}
				len = j;
			}
		}
#endif
		while((++Suffix) < Rule) {
			if (len >= maxlen) break;
			Number[len++] = *Suffix;
		}
	}
	return len;
}

static BYTE *CheckFacilityForCallingPartyNumber(BYTE *FacilityDataArray) {
    int maxlen;
    maxlen = (int)((unsigned int)FacilityDataArray[0]);
    FacilityDataArray++;
    while (maxlen >= 4) { 
        if (FacilityDataArray[0] == IET_CALLING_PARTY_NUMBER) {
#           if defined (DEBUG)
            CA_PRINTF("FacilityDataArray Calling PN: %x %x %x %x %x %x\n",FacilityDataArray[0],
            FacilityDataArray[1],FacilityDataArray[2],FacilityDataArray[3],
            FacilityDataArray[4],FacilityDataArray[5]);
#           endif
            return FacilityDataArray+1;
        }
        if (FacilityDataArray[0] & 0x80) {
            maxlen -= 1; /* single octed IE-Type */
            FacilityDataArray++;
        } else {
            maxlen -= 2; /* IE-Type & len */
            maxlen -= (int)((unsigned int)FacilityDataArray[1]);
            FacilityDataArray += (((unsigned int)FacilityDataArray[1]) + 2);
        }
    }
    return NULL;
}

static int CheckFacilityForCause(BYTE *FacilityDataArray) {

    int RemoteReleaseCause = D3_NormalCallClearung;
    int maxlen;
	maxlen = (int)((unsigned int)FacilityDataArray[0]);
	FacilityDataArray++;
	while (maxlen >= 4) { 
# 		if defined (DEBUG)
		CA_PRINTF("FacilityDataArray: %x %x %x %x %x %x\n",FacilityDataArray[0],
		FacilityDataArray[1],FacilityDataArray[2],FacilityDataArray[3],
		FacilityDataArray[4],FacilityDataArray[5]);
#		endif
		if (FacilityDataArray[0] == 0x08) {
			if ((FacilityDataArray[1] >= 2) && ((FacilityDataArray[2] & 0xE0) != 0xE0)) {
				if (FacilityDataArray[2] & 0x80) RemoteReleaseCause = (FacilityDataArray[3] & 0x7F);
				else if (FacilityDataArray[1] >= 3) RemoteReleaseCause = (FacilityDataArray[4] & 0x7F);
			} else if ((FacilityDataArray[1] >= 3) && ((FacilityDataArray[2] & 0xE0) == 0xE0)) {
				unsigned int i;
				i = (((unsigned int)FacilityDataArray[4]) << 8) | FacilityDataArray[3];
				switch(i) {
				case 400: /*--- Bad Request ---*/
					RemoteReleaseCause = D3_InvalidMessageUnspec;
					break;
				case 401: /*--- Unauthorized ---*/
					RemoteReleaseCause = D3_AccessInformationDiscard;
					break;
				case 402: /*--- Payment Required ---*/
					RemoteReleaseCause = D3_AccessInformationDiscard;
					break;
				case 403: /*--- Forbidden ---*/
					RemoteReleaseCause = D3_SwitchingEquipment;
					break;
				case 404: /*--- Not Found ---*/
					RemoteReleaseCause = D3_UnallocatedNumber;
					break;
				case 405: /*--- Method Not Allowed ---*/
					RemoteReleaseCause = D3_ServiceNotImplemented;
					break;
				case 406: /*--- Not Acceptable ---*/
					RemoteReleaseCause = D3_IncompatibleDestination;
					break;
				case 407: /*--- Proxy Authentication Required ---*/
					RemoteReleaseCause = D3_AccessInformationDiscard;
					break;
				case 408: /*--- Request Timeout ---*/
					RemoteReleaseCause = D3_NoUserResponding;
					break;
				case 410: /*--- Gone ---*/
					RemoteReleaseCause = D3_UnallocatedNumber;
					break;
				case 413: /*--- Request Entity Too Large ---*/
					RemoteReleaseCause = D3_ElementCoding;
					break;
				case 414: /*--- Request-URI Too Long ---*/
					RemoteReleaseCause = D3_ElementCoding;
					break;
				case 415: /*--- Unsupported Media Type ---*/
					RemoteReleaseCause = D3_ServiceNotImplemented;
					break;
				case 416: /*--- Unsupported URI Scheme ---*/
					RemoteReleaseCause = D3_WElementError;
					break;
				case 420: /*--- Bad Extension ---*/
					RemoteReleaseCause = D3_WElementError;
					break;
				case 421: /*--- Extension Required ---*/
					RemoteReleaseCause = D3_MandatoryMissing;
					break;
				case 423: /*--- Interval Too Brief ---*/
					RemoteReleaseCause = D3_SwitchingEquipment;
					break;
				case 480: /*--- Temporarily Unavailable ---*/
					RemoteReleaseCause = D3_TemporaryFailure;
					break;
				case 481: /*--- Call/Transaction Does Not Exist ---*/
					RemoteReleaseCause = D3_InvalidCR;
					break;
				case 482: /*--- Loop Detected ---*/
					RemoteReleaseCause = D3_NoRouteToDestination;
					break;
				case 483: /*--- Too Many Hops ---*/
					RemoteReleaseCause = D3_NoRouteToDestination;
					break;
				case 484: /*--- Address Incomplete ---*/
					RemoteReleaseCause = D3_AddressIncomplete;
					break;
				case 485: /*--- Ambiguous ---*/
					RemoteReleaseCause = D3_AddressIncomplete;
					break;
				case 486: /*--- Busy Here ---*/
					RemoteReleaseCause = D3_ChannelBusy;
					break;
				case 487: /*--- Request Terminated ---*/
					RemoteReleaseCause = D3_NormalCallClearung;
					break;
				case 488: /*--- Not Acceptable Here ---*/
					RemoteReleaseCause = D3_IncompatibleDestination;
					break;
				case 491: /*--- Request Pending ---*/
					RemoteReleaseCause = D3_ChannelBusy;
					break;
				case 493: /*--- Undecipherable ---*/
					RemoteReleaseCause = D3_InvalidMessageUnspec;
					break;
				case 500: /*--- Server Internal Error ---*/
					RemoteReleaseCause = D3_InterworkingUnspecified;
					break;
				case 501: /*--- Not Implemented ---*/
				case 505: /*--- Version Not Supported ---*/
					RemoteReleaseCause = D3_ServiceNotImplemented;
					break;
				case 502: /*--- Bad Gateway ---*/
					RemoteReleaseCause = D3_NoRouteToSpecNetwork;
					break;
				case 503: /*--- Service Unavailable ---*/
					RemoteReleaseCause = D3_NetworkOutOfOrder;
					break;
				case 504: /*--- Server Time-out ---*/
					RemoteReleaseCause = D3_NetworkOutOfOrder;
					break;
				case 513: /*--- Message Too Large ---*/
					RemoteReleaseCause = D3_ElementCoding;
					break;
				case 600: /*--- Busy Everywhere ---*/
					RemoteReleaseCause = D3_NoChannelAvail;
					break;
				case 603: /*--- Decline ---*/
					RemoteReleaseCause = D3_CallReject;
					break;
				case 604: /*--- Does Not Exist Anywhere ---*/
					RemoteReleaseCause = D3_UnallocatedNumber;
					break;
				case 606: /*--- Not Acceptable ---*/
					RemoteReleaseCause = D3_IncompatibleDestination;
					break;
				default:
					if (i >= 300 && i < 400) { /*--- Redirection ---*/
						RemoteReleaseCause = D3_NumberChanged;
					} else if (i >= 400 && i < 500) { /*--- Request Failure ---*/
						RemoteReleaseCause = D3_InvalidMessageUnspec;
					} else if (i >= 500 && i < 600) { /*--- Server Failure ---*/
						RemoteReleaseCause = D3_SwitchingEquipment;
					} else if (i >= 600 && i < 700) { /*--- Global Failures ---*/
						RemoteReleaseCause = D3_NormalUnspecified;
					} else
						RemoteReleaseCause = D3_NormalCallClearung;
					break;
				}
			}
			break;
		}
		if (FacilityDataArray[0] & 0x80) {
			maxlen -= 1; /* single octed IE-Type */
			FacilityDataArray++;
		} else {
			maxlen -= 2; /* IE-Type & len */
			maxlen -= (int)((unsigned int)FacilityDataArray[1]);
			FacilityDataArray += (((unsigned int)FacilityDataArray[1]) + 2);
		}
	}
	return RemoteReleaseCause;
}

/*---------------------------------------------------------------------------*\
 return: TRUE = war SIP; FALSE = war kein SIP, muß normal bearbeitet werden
\*---------------------------------------------------------------------------*/
#define SVEN_Fast_CPN 100
BOOL CheckForSip(PLCI plci)
{
    /* Sonderbehandlung für IP-Telefonie (SIP) */
    D3_INFO *D3Info;
	static D3_INFO *pD3SIPSetupInfo[D3_MAXX_PLCI];
	static int Fallback[D3_MAXX_PLCI];
	static BYTE Fast_CPN[D3_MAXX_PLCI][(CAP20_ADDRESS_LEN+1)];
	static BYTE Last_UsedCPN[SVEN_Fast_CPN][(CAP20_ADDRESS_LEN+1)];
	static int Last_UsedCPN_Found[D3_MAXX_PLCI];
	static int Last_UsedCPN_Count;
    int LocalReleaseCause = 0;
    int RemoteReleaseCause = 0;

    if (D3_Interface != SIP_D_CHANNEL) return FALSE;
	if (D3_Msg.Msg == TIMER_IND) {
		plci = TimerGetParam(plci);
	}
	if (D3_Msg.Msg == TIMER2_IND) {
		/* D2_ON Timer wird ignoriert */
		return TRUE;
	}
    if (plci >= D3_MAX_PLCI) {
		pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
		assert (pD3_CAPIParam != NULL);
    	if (plci > D3_MAXX_PLCI) {
#       	if defined (DEBUG)
			CA_PRINTF("Unhandled Message (%x) mit SIP Kennung illegalem plci(%u)\n", D3_Msg.Msg, plci);
#       	endif
			FreeCAPIParams();
    		return TRUE;
		}
		if (pD3_CAPIParam == NULL) {
#       	if defined (DEBUG)
			CA_PRINTF("Unhandled Message (%x) mit SIP Kennung plci(%u) illegalem CAPIParam\n", D3_Msg.Msg, plci);
#       	endif
    		return TRUE;
		}
		if (D3_Msg.Msg == NL_INFO_REQ) {
			if (D3_CAPIParam.CalledPartyNumber[0] >= 2) {
				unsigned int sipindex;
				sipindex = (unsigned int)(D3_CAPIParam.CalledPartyNumber[2] - '0');
				if (sipindex == 10) { /* kompatibilitaet mit alter Enumrule */
					sipindex = maxSIPAccounts;
				} else {
					if ((D3_CAPIParam.CalledPartyNumber[0] > 2) &&
						(D3_CAPIParam.CalledPartyNumber[3] >= '0') && (D3_CAPIParam.CalledPartyNumber[3] <= '9')) {
						sipindex = (unsigned int)((sipindex * 10) + (D3_CAPIParam.CalledPartyNumber[3] - '0'));
					}
					if (sipindex == 100) { /* neue Enumrule */
						sipindex = maxSIPAccounts;
					}
				}
				if (sipindex < (maxSIPAccounts + 1)) {
					unsigned int j;
					unsigned int i = D3_CAPIParam.CalledPartyNumber[0];
					j = i;
					if (i > 3) {
						for (j = 3; j<i; j++) {
							if (D3_CAPIParam.CalledPartyNumber[j] == '#') break;
						}
					}
					if (j<i) {
						i -= j;
						SIP_MSN[sipindex][0] = i;
						memcpy(&(SIP_MSN[sipindex][1]), &(D3_CAPIParam.CalledPartyNumber[j+1]), i);
					} else {
						memset(SIP_MSN[sipindex], 0, sizeof(SIP_MSN[0]));
					}
					if (sipindex < maxSIPAccounts) {
						SIP_MWI[sipindex] = 0;
                        SIP_CF[sipindex] = 0;
					}
					memcpy(SIPRules[sipindex], D3_CAPIParam.UserUserData, sizeof(SIPRules[0]));
#if defined(TRACE)
    				D3_SetTransAction(plci);
					D3_Send_Info(); 
#endif
#       			if defined (DEBUG)
					CA_PRINTF("SIP%d MSN: %.*s Rule: '%.*s'\n", sipindex,SIP_MSN[sipindex][0],&(SIP_MSN[sipindex][1]), D3_CAPIParam.UserUserData[0],&D3_CAPIParam.UserUserData[1]);
#       			endif
				}
			} else if (D3_CAPIParam.UserUserData[0] > 0) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
#if defined(TRACE)
    				D3_SetTransAction(plci);
					D3_Send_UserInformation();
#endif
					memcpy(D3Info->UserUserData, D3_CAPIParam.UserUserData, sizeof(D3Info->UserUserData));
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				}
			}
		} else if (D3_Msg.Msg == SUPPLSERVICE_REQ) {
    		D3_SetTransAction(plci);
			goto SupplementaryService;
		}
#       if defined (DEBUG)
		else {
            CA_PRINTF("Unhandled Message (%x) mit SIP Kennung plci(%u)\n", D3_Msg.Msg, plci);
		}
#       endif
		FreeCAPIParams();
		return TRUE;
	}
    D3_SetTransAction(plci);
	if (!D3_PLCIInUseByD3) {
#       if defined (DEBUG)
		CA_PRINTF("Unhandled Message (%x) mit SIP Kennung unbenutztem plci(%u)\n", D3_Msg.Msg, plci);
#       endif
		pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
		assert (pD3_CAPIParam != NULL);
		FreeCAPIParams();
		return TRUE;
	}
	pD3_CAPIParam = QUEUE_Param2Ptr(D3_Param2);
SupplementaryService:
	assert (pD3_CAPIParam != NULL || D3_Msg.Msg == NL_DEACTIVATE_REQ ||
			D3_Msg.Msg == NL_ESTABLISH_RESP || D3_Msg.Msg == TIMER_IND);

	if ((pD3_CAPIParam == NULL) && (D3_Msg.Msg != NL_DEACTIVATE_REQ) &&
		(D3_Msg.Msg != NL_ESTABLISH_RESP) && (D3_Msg.Msg != TIMER_IND)) {
#      	if defined (DEBUG)
		CA_PRINTF("Unhandled Message (%x) mit SIP Kennung plci(%u) illegalem CAPIParam\n", D3_Msg.Msg, plci);
#      	endif
   		return TRUE;
	}
    if (D3_Msg.Msg == NL_ESTABLISH_REQ) {
        int CIP;
		int i;
		int FastCPNfound;

        CIP = Message2CIP(D3_CAPIParam.BC, D3_CAPIParam.HLC, 0x00001C16, NULL); /* nur BC == (NT) SPEECH, (NT) Audio 3,1 KHz, (NT) Unrestricted Data */
        if (CIP > 0) {
            /* einen SIP Verbindungsaufbau gefunden */
			int BCh;
            PLCI    plci_neu;
			BYTE	HLC[CAP20_HLC_LEN+1];

#           if defined (DEBUG)
            CA_PRINTF("Setup mit SIP Kennung plci(%u)\n", plci);
#           endif
			/*--- #define ChM_CreateChanId(ChanTyp, ChanNr) ((ChanNr) | (ChanTyp)) ---*/
            /*--- if (CAP_PLCIDChan(plci) == (D_MAXCHANNEL - 1)) ---*/

			plci_neu = D3_CRAlloc((D3_CallReference & ~D3_DIRECTION));
            if (plci_neu == NO_PLCI) {
				LocalReleaseCause= D3_TemporaryFailure;
#if defined(TRACE)
				if ((CIP != CIPVALUE_SIP_NT_SPEECH) &&
                    (CIP != CIPVALUE_SIP_NT_3_1_KHZ) &&
                    (CIP != CIPVALUE_SIP_NT_UNRESTRICTED)) {
					D3_BCh = 0;
				}
				D3_Send_Status(LocalReleaseCause);
				D3_BCh = UNDEF_BCHAN;
#endif
				goto SIP_RELEASE_AT_SETUP;
            }
#           if defined (DEBUG)
            CA_PRINTF("neuer plci(%u)\n", plci_neu);
#           endif
            /* D3_CRAllocFromCapi scheint gleich auf den neuen PLCI umzuschalten */

            if (CIP == CIPVALUE_SIP_NT_SPEECH) { /* Wenn NT aufbaut, dann auch IC-Kanal am NT holen */
            	D3_SetTransAction(plci);
                /*--- CIP2Message(CIPVALUE_SPEECH, D3_CAPIParam.BC, HLC); ---*/ /* HLC unveraendert lassen */
				CIP2Message(CIPVALUE_TELEPHONY, D3_CAPIParam.BC, D3_CAPIParam.HLC); /* HLC mit Anpassen */
				D3_CAPIParam.SendingComplete = TRUE;
				Fallback[plci] = FALSE;
				Fallback[plci_neu] = FALSE;
            } else if (CIP == CIPVALUE_SIP_NT_3_1_KHZ) { /* Wenn NT aufbaut, dann auch IC-Kanal am NT holen */
            	D3_SetTransAction(plci);
				CIP2Message(CIPVALUE_3_1_KHZ, D3_CAPIParam.BC, HLC); /* HLC unveraendert lassen */
				D3_CAPIParam.SendingComplete = TRUE;
				Fallback[plci] = FALSE;
				Fallback[plci_neu] = FALSE;
            } else if (CIP == CIPVALUE_SIP_NT_UNRESTRICTED) { /* Wenn NT aufbaut, dann auch IC-Kanal am NT holen */
                D3_SIP_UnrestrictedData = TRUE; 
                D3_SetTransAction(plci);
                D3_SIP_UnrestrictedData = TRUE; 
                CIP2Message(CIPVALUE_UNRESTRICTED, D3_CAPIParam.BC, HLC); /* HLC unveraendert lassen */
                D3_CAPIParam.SendingComplete = TRUE;
                Fallback[plci] = FALSE;
                Fallback[plci_neu] = FALSE;
            } else if (CIP == CIPVALUE_UNRESTRICTED) { /* Appl baut auf */
                D3_SIP_UnrestrictedData = TRUE; 
                D3_SetTransAction(plci);
                D3_SIP_UnrestrictedData = TRUE; 
                D3_SetTransAction(plci_neu);
                CIP2Message(CIPVALUE_SIP_NT_UNRESTRICTED, D3_CAPIParam.BC, HLC); /* HLC unveraendert lassen */
                Fallback[plci] = FALSE;
                Fallback[plci_neu] = FALSE;
            } else { /* Appl baut auf */
            	if (CIP == CIPVALUE_SPEECH) {
					CIP2Message(CIPVALUE_SIP_NT_SPEECH, D3_CAPIParam.BC, HLC); /* HLC unveraendert lassen */
            	} else {
					CIP2Message(CIPVALUE_SIP_NT_3_1_KHZ, D3_CAPIParam.BC, HLC); /* HLC unveraendert lassen */
				}
				Fallback[plci] = FALSE;
				if ((D3_CAPIParam.LLC[0] < 2) || ((D3_CAPIParam.LLC[1] & 0xFE) != 0x80)) {
					Fallback[plci_neu] = TRUE;
				} else {
					/*--- kein Fallback wenn 1. Byte(Länge) >= 0x02 2. Byte 0x80 oder 0x81 ---*/
					Fallback[plci_neu] = FALSE;
				}
            }
			switch (D3_ICAlloc()) {
			case 0:
#               if defined (DEBUG)
            	CA_PRINTF("Alloc IC Channel(%u)\n", D3_BCh);
#               endif
            	BCh = D3_BCh; /* D3_SetTransAction ändert D3_BCh!!! */
                D3_SetTransAction(plci);
				if ((CIP == CIPVALUE_SIP_NT_SPEECH) || (CIP == CIPVALUE_SIP_NT_3_1_KHZ) || (CIP == CIPVALUE_SIP_NT_UNRESTRICTED)) {
                    i = D3_CAPIParam.CalledPartyNumber[0];
                    if ((i >= 3) &&
                        (D3_CAPIParam.CalledPartyNumber[2] == '*')/* && (D3_CAPIParam.CalledPartyNumber[3] == '*')*/)
                    {
						/* CallingPartySubaddress wird im Endeffekt SecondCallingPartyNumber */
						memcpy(D3_CAPIParam.ConnectedPartySubaddress, D3_CAPIParam.CallingPartySubaddress, sizeof(D3Info->ConnectedPartySubaddress));
						/* intern Voipd -> Telefon */
					} else {
						unsigned int sipindex = (unsigned int)(maxSIPAccounts); /* wenn Sipaccount unbekannt ENUM-Rule benutzen */
						i = D3_CAPIParam.CalledPartyNumber[0];
						if (i > 1) {
							if ((D3_CAPIParam.CalledPartyNumber[2] >= '0') && (D3_CAPIParam.CalledPartyNumber[2] <= '9')) {
								sipindex = (unsigned int)(D3_CAPIParam.CalledPartyNumber[2] - '0');
								if (i > 2) {
									if ((D3_CAPIParam.CalledPartyNumber[3] >= '0') && (D3_CAPIParam.CalledPartyNumber[3] <= '9')) {
										sipindex = (unsigned int)((sipindex * 10) + (D3_CAPIParam.CalledPartyNumber[3] - '0'));
										if ((sipindex < maxSIPAccounts) && (i == 3)) {
											D3_CAPIParam.CalledPartySubaddress[0] = (i <= CAP20_SUBADDRESS_LEN) ? i : CAP20_SUBADDRESS_LEN;
            								memcpy(&(D3_CAPIParam.CalledPartySubaddress[1]), &(D3_CAPIParam.CalledPartyNumber[1]), D3_CAPIParam.CalledPartySubaddress[0]); 
											D3_CAPIParam.CalledPartyNumber[4] = '#';
											memcpy(&(D3_CAPIParam.CalledPartyNumber[5]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
											D3_CAPIParam.CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
										} else if (i > (3/* 00# */ + 6/*(00) 4930123 als kuerzeste internationale Nummer */)) {
											D3_CAPIParam.CalledPartySubaddress[0] = (i <= CAP20_SUBADDRESS_LEN) ? i : CAP20_SUBADDRESS_LEN;
            								memcpy(&(D3_CAPIParam.CalledPartySubaddress[1]), &(D3_CAPIParam.CalledPartyNumber[1]), D3_CAPIParam.CalledPartySubaddress[0]); 
											i = (BYTE)(Make_SIP2ISDN_Number(&(D3_CAPIParam.CalledPartyNumber[5]), i-4, (CAP20_ADDRESS_LEN-4), maxSIPAccounts) + 4);
											D3_CAPIParam.CalledPartyNumber[0] = i;
											if (memcmp(D3_CAPIParam.CalledPartySubaddress, D3_CAPIParam.CalledPartyNumber, (D3_CAPIParam.CalledPartySubaddress[0]+1)) == 0) {
												D3_CAPIParam.CalledPartySubaddress[0] = 0;
											}
										}
									} else if ((D3_CAPIParam.CalledPartyNumber[3] == '#') && 
											   (i > (2/* 0# */ + 6/*(00) 4930123 als kuerzeste internationale Nummer */))) {
										D3_CAPIParam.CalledPartySubaddress[0] = (i <= CAP20_SUBADDRESS_LEN) ? i : CAP20_SUBADDRESS_LEN;
										memcpy(&(D3_CAPIParam.CalledPartySubaddress[1]), &(D3_CAPIParam.CalledPartyNumber[1]), D3_CAPIParam.CalledPartySubaddress[0]); 
										i = (BYTE)(Make_SIP2ISDN_Number(&(D3_CAPIParam.CalledPartyNumber[4]), i-3, (CAP20_ADDRESS_LEN-3), maxSIPAccounts) + 3);
										D3_CAPIParam.CalledPartyNumber[0] = i;
										if (memcmp(D3_CAPIParam.CalledPartySubaddress, D3_CAPIParam.CalledPartyNumber, (D3_CAPIParam.CalledPartySubaddress[0]+1)) == 0) {
											D3_CAPIParam.CalledPartySubaddress[0] = 0;
										}
									}
								} else if (sipindex < maxSIPAccounts) {
									D3_CAPIParam.CalledPartySubaddress[0] = (i <= CAP20_SUBADDRESS_LEN) ? i : CAP20_SUBADDRESS_LEN;
									memcpy(&(D3_CAPIParam.CalledPartySubaddress[1]), &(D3_CAPIParam.CalledPartyNumber[1]), D3_CAPIParam.CalledPartySubaddress[0]); 
									D3_CAPIParam.CalledPartyNumber[3] = '#';
									memcpy(&(D3_CAPIParam.CalledPartyNumber[4]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
									D3_CAPIParam.CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
								}
							}
							if ((D3_CAPIParam.CalledPartyNumber[1] & 0x70) == 0) {
								D3_CAPIParam.CalledPartyNumber[1] = 0xB0; /* network specific type of Number, Unknown numbering plan */
							}
						}
						i = D3_CAPIParam.CallingPartyNumber[0];
						if (i > 2) {
							memcpy(D3_CAPIParam.ConnectedPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3_CAPIParam.ConnectedPartyNumber));
							i = (BYTE)(Make_SIP2ISDN_Number(&(D3_CAPIParam.CallingPartyNumber[3]), i-2, (CAP20_ADDRESS_LEN-2),
																sipindex) + 2);
							D3_CAPIParam.CallingPartyNumber[0] = i;
							if (memcmp(D3_CAPIParam.ConnectedPartyNumber, D3_CAPIParam.CallingPartyNumber, (i+1)) == 0) {
								D3_CAPIParam.ConnectedPartyNumber[0] = 0;
							} else {
								D3_CAPIParam.CallingPartyNumber[1] = 0; /* Nummer wurde geaendert -> daher Type auf unknown */
							}
	
                    		if ((D3_CAPIParam.CallingPartyNumber[1] & 0x70) == 0) {
                    			D3_CAPIParam.CallingPartyNumber[1] = 0x01; /* unknown type of Number, ISDN numbering plan */
                    			D3_CAPIParam.ConnectedPartyNumber[1] = 0x30; /* 0xB0/0x30 network specific type of Number, Unknown numbering plan */
							}
						}
						i = D3_CAPIParam.CallingPartySubaddress[0];
						if ((i > 2) && ((D3_CAPIParam.CallingPartySubaddress[1] & 0x80) == 0)) {
							/* CallingPartySubaddress wird im Endeffekt SecondCallingPartyNumber */
							i = (BYTE)(Make_SIP2ISDN_Number(&(D3_CAPIParam.CallingPartySubaddress[3]), i-2, (CAP20_SUBADDRESS_LEN-2),
																sipindex) + 2);
							D3_CAPIParam.CallingPartySubaddress[0] = i;
							D3_CAPIParam.CallingPartySubaddress[1] = 0x01; /* unknown type of Number, ISDN numbering plan */
							memcpy(D3_CAPIParam.ConnectedPartySubaddress, D3_CAPIParam.CallingPartySubaddress, sizeof(D3Info->ConnectedPartySubaddress));
						}
					}
            		D3_SetTransAction(plci_neu); /* NT hat aufgebaut also zum neuen PLCI switchen */
                } else if ((D3_CAPIParam.CallingPartyNumber[0] >= 4) &&
                           (D3_CAPIParam.CallingPartyNumber[3] == '*') && (D3_CAPIParam.CallingPartyNumber[4] == '*')) {
                    /* intern Telefon -> Voipd */
                    /*--- kein Fallback ---*/
					/* CallingPartySubaddress wird im Endeffekt SecondCallingPartyNumber */
					memcpy(D3_CAPIParam.ConnectedPartySubaddress, D3_CAPIParam.CallingPartySubaddress, sizeof(D3Info->ConnectedPartySubaddress));
                    Fallback[plci_neu] = FALSE;
				} else {
					unsigned int len, len1;
					int j;
					unsigned int foundlen = 0;
					unsigned int sipindex = (unsigned int)(maxSIPAccounts + 1); 
					char *compare_num;
					char *MSN;
					len = D3_CAPIParam.CallingPartyNumber[0];
					len1 = len;
					if (len > 2) {
						while (len > 2) {
							if (D3_CAPIParam.CallingPartyNumber[len] == '#') break;
							len--;
						}
						if ((len == 2) && (len1 > 4)) { /* keine '#' gefunden, aber mehr als 2 Ziffern */
							len = len1 - 2;
							MSN = &(D3_CAPIParam.CallingPartyNumber[3]);
							for (j=0;j<maxSIPAccounts;j++) {
								compare_num = &(SIP_MSN[j][1]);
								len1 = SIP_MSN[j][0];
								if (len1 > 0) {
									if (len >= len1) {
										if (!strcmp(&(MSN[len - len1]), compare_num)) {
											if (len == len1) {sipindex = j; break;};
											if (foundlen < len1) {
												foundlen = len1;
												sipindex = j;
											}
										}
									} else {
										if (!strcmp(&(MSN[0]), &(compare_num[len1 - len]))) {
											if (foundlen < len) {
												foundlen = len;
												sipindex = j;
											}
										}
									}
								}
							}
AppendMSN:
							memcpy(D3_CAPIParam.ConnectedPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3_CAPIParam.ConnectedPartyNumber));
							if (sipindex < maxSIPAccounts) {
								if ((D3_CAPIParam.CallingPartyNumber[1] & 0x70) != 0x30)  {/* 0xB0/0x30 network specific type of Number, Unknown numbering plan */
									if (sipindex < 10) {
										D3_CAPIParam.CallingPartyNumber[1] = 0;
										/* Presentation unangetastet lassen */
										D3_CAPIParam.CallingPartyNumber[3] = '0' + sipindex ;
										D3_CAPIParam.CallingPartyNumber[4] = '#';
										i = SIP_MSN[sipindex][0];
										memcpy(&(D3_CAPIParam.CallingPartyNumber[5]), &(SIP_MSN[sipindex][1]), i); 
            							memcpy(&(D3_CAPIParam.CallingPartySubaddress[3]), &(SIP_MSN[sipindex][1]), i); 
CorrecktMSN1:
										D3_CAPIParam.CallingPartySubaddress[0] = 2 + i;
										i = Make_ISDN2SIP_Number(&(D3_CAPIParam.CallingPartyNumber[5]), i, (CAP20_ADDRESS_LEN-1), sipindex, 0);
										D3_CAPIParam.CallingPartyNumber[0] = 4 + i;
										D3_CAPIParam.CallingPartyNumber[1] = 0x30; /* 0xB0/0x30 network specific type of Number, Unknown numbering plan */
									} else {
										D3_CAPIParam.CallingPartyNumber[1] = 0;
										/* Presentation unangetastet lassen */
										D3_CAPIParam.CallingPartyNumber[3] = '0' + (sipindex/10) ;
										D3_CAPIParam.CallingPartyNumber[4] = '0' + (sipindex%10) ;
										D3_CAPIParam.CallingPartyNumber[5] = '#';
										i = SIP_MSN[sipindex][0];
										memcpy(&(D3_CAPIParam.CallingPartyNumber[6]), &(SIP_MSN[sipindex][1]), i); 
            							memcpy(&(D3_CAPIParam.CallingPartySubaddress[3]), &(SIP_MSN[sipindex][1]), i); 
CorrecktMSN2:
										D3_CAPIParam.CallingPartySubaddress[0] = 2 + i;
										i = Make_ISDN2SIP_Number(&(D3_CAPIParam.CallingPartyNumber[6]), i, (CAP20_ADDRESS_LEN-1), sipindex, 0);
										D3_CAPIParam.CallingPartyNumber[0] = 5 + i;
										D3_CAPIParam.CallingPartyNumber[1] = 0x30; /* 0xB0/0x30 network specific type of Number, Unknown numbering plan */
									}
#              						if defined (DEBUG)
									CA_PRINTF("SIP%d MSN %.*s changed to %.*s\n",sipindex, D3_CAPIParam.ConnectedPartyNumber[0]-2,&D3_CAPIParam.ConnectedPartyNumber[3],
																				D3_CAPIParam.CallingPartyNumber[0]-2,&D3_CAPIParam.CallingPartyNumber[3]);
#				               		endif
									i =	D3_CAPIParam.CallingPartySubaddress[0];
									if ((SIPRules[maxSIPAccounts][0] > 0) && (i > 2)) {
										i = Make_ISDN2SIP_Number(&(D3_CAPIParam.CallingPartySubaddress[3]), i-2, (CAP20_ADDRESS_LEN-1), maxSIPAccounts, 0);
										D3_CAPIParam.CallingPartySubaddress[0] = 2 + i;
                    					D3_CAPIParam.CallingPartySubaddress[1] = 0x11; /* International number, ISDN E.164 numbering plan */
										D3_CAPIParam.CallingPartySubaddress[2] = 0x80;

									} else {
										D3_CAPIParam.CallingPartySubaddress[0] = 0;
									}
								}
							} else {
								D3_CAPIParam.CallingPartyNumber[0] = 2; /* keine nummer weitereichen */
							}
						} else { /* '#' gefunden oder nur max 2 Ziffern */
							if ((D3_CAPIParam.CallingPartyNumber[3] >= '0') && (D3_CAPIParam.CallingPartyNumber[3] <= '9')) {
								sipindex = (unsigned int)(D3_CAPIParam.CallingPartyNumber[3] - '0');
								if ((len1 > 3) &&
									(D3_CAPIParam.CallingPartyNumber[4] >= '0') && (D3_CAPIParam.CallingPartyNumber[4] <= '9')) {
									sipindex = (unsigned int)((sipindex * 10) + (D3_CAPIParam.CallingPartyNumber[4] - '0'));
								}
								i = D3_CAPIParam.CallingPartySubaddress[0];
								if ((i > 2) && ((D3_CAPIParam.CallingPartySubaddress[1] & 0x80) == 0)) {
									/* CallingPartySubaddress wird im Endeffekt SecondCallingPartyNumber */
									memcpy(D3_CAPIParam.ConnectedPartySubaddress, D3_CAPIParam.CallingPartySubaddress, sizeof(D3Info->ConnectedPartySubaddress));
								}
								if (len1 <= 4) goto AppendMSN;
								if ((D3_CAPIParam.CallingPartyNumber[1] & 0x70) != 0x30)  {/* 0xB0/0x30 network specific type of Number, Unknown numbering plan */
									if (D3_CAPIParam.CallingPartyNumber[4] == '#') {
										memcpy(D3_CAPIParam.ConnectedPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3_CAPIParam.ConnectedPartyNumber));
            							memcpy(&(D3_CAPIParam.CallingPartySubaddress[3]), &(D3_CAPIParam.CallingPartyNumber[5]), sizeof(D3_CAPIParam.CallingPartySubaddress)-3);
										i = len1 - 4;
										goto CorrecktMSN1;
									} else if ((sipindex >= 10) && (D3_CAPIParam.CallingPartyNumber[5] == '#')) {
										memcpy(D3_CAPIParam.ConnectedPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3_CAPIParam.ConnectedPartyNumber));
            							memcpy(&(D3_CAPIParam.CallingPartySubaddress[3]), &(D3_CAPIParam.CallingPartyNumber[6]), sizeof(D3_CAPIParam.CallingPartySubaddress)-3);
										i = len1 - 5;
										goto CorrecktMSN2;
									}
								}
							}
						}
					}
				}
				/* BCh wird unten noch gebraucht */
				if (D3Data.BChannelUsedByPLCI[(BCh + VIRTUAL_SIP_BCHANNEL)] == NO_PLCI) {
					/*----- Virtuellen Kanal belegen -----*/
					D3Data.BChannelUsedByPLCI[(BCh + VIRTUAL_SIP_BCHANNEL)] = D3Data.plci;
            		D3_BCh = (BCh + VIRTUAL_SIP_BCHANNEL);
					D3_BKanal = BCH_ALLOCATED;
#               	if defined (DEBUG)
	            	CA_PRINTF("Alloc IC Virtual Channel(%u)\n", D3_BCh);
#               	endif
				}
            	D3_SetTransAction(plci);
#if defined(TRACE)
				D3_Send_Setup(); 
#endif
                D3_State = 1; 
            	D3_SetTransAction(plci_neu);
				break;
			case - 3:   /*----- kein B-Kanal angefordert !   -----*/
			case - 2:   /*----- kein freier B-Kanal !   -----*/
				LocalReleaseCause = D3_NoChannelAvail;
            	D3_SetTransAction(plci_neu);
				D3_CRFree();
#if defined(TRACE)
                if ((CIP != CIPVALUE_SIP_NT_SPEECH) &&
                    (CIP != CIPVALUE_SIP_NT_3_1_KHZ) &&
                    (CIP != CIPVALUE_SIP_NT_UNRESTRICTED)) {
					D3_BCh = 0;
				}
				D3_Send_Status(LocalReleaseCause);
				D3_BCh = UNDEF_BCHAN;
#endif
				goto SIP_RELEASE_AT_SETUP;
			case - 1:   /*----- B-Kanal wird benutzt !? -----*/
			default:
				LocalReleaseCause = D3_ChannelBusy;
            	D3_SetTransAction(plci_neu);
				D3_CRFree();
#if defined(TRACE)
                if ((CIP != CIPVALUE_SIP_NT_SPEECH) &&
                    (CIP != CIPVALUE_SIP_NT_3_1_KHZ) &&
                    (CIP != CIPVALUE_SIP_NT_UNRESTRICTED)) {
					D3_BCh = 0;
				}
				D3_Send_Status(LocalReleaseCause);
				D3_BCh = UNDEF_BCHAN;
#endif
				goto SIP_RELEASE_AT_SETUP;
			}
            
            D3Info = AllocSIPInfo();
            if (D3Info == 0) {
				LocalReleaseCause = D3_TemporaryFailure;
#if defined(TRACE)
				D3_Send_Status(LocalReleaseCause);
#endif
                D3_State = 0; 
				D3_CRFree();
				goto SIP_RELEASE_AT_SETUP;
            }
            /* D3_CRAllocFromCapi scheint gleich auf den neuen PLCI umzuschalten, deshalb hier der Zugriff über D3_GetTransAction */
            (D3_GetTransAction(plci))->SIP_ConnectedPlci = plci_neu;
            /* in der Struktur des neu erzeugten PLCI den aktuellen PLCI eintragen */
            D3_SIP_ConnectedPlci = plci;

            /* Info Elemente umkopieren */
            D3Info->MessageTyp = MT_SETUP;
            memcpy(D3Info->BC,  D3_CAPIParam.BC,  sizeof(D3Info->BC));
            memcpy(D3Info->LLC, D3_CAPIParam.LLC, sizeof(D3Info->LLC));
            memcpy(D3Info->HLC, D3_CAPIParam.HLC, sizeof(D3Info->HLC));
            /* Partynumbers */
			memcpy(D3Info->CalledPartyNumber, D3_CAPIParam.CalledPartyNumber, sizeof(D3Info->CalledPartyNumber));
            memcpy(D3Info->CalledPartySubaddress, D3_CAPIParam.CalledPartySubaddress, sizeof(D3Info->CalledPartySubaddress));
            memcpy(D3Info->CallingPartyNumber, D3_CAPIParam.CallingPartyNumber, sizeof(D3Info->CallingPartyNumber));
			memcpy(D3Info->SecondCallingPartyNumber, D3_CAPIParam.ConnectedPartySubaddress, sizeof(D3_CAPIParam.ConnectedPartySubaddress));
            memcpy(D3Info->CallingPartySubaddress, D3_CAPIParam.CallingPartySubaddress, sizeof(D3Info->CallingPartySubaddress));
            /* Additional Info */
            memcpy(D3Info->KeypadFacility, D3_CAPIParam.KeypadFacility, sizeof(D3Info->KeypadFacility));
            memcpy(D3Info->UserUserData, D3_CAPIParam.UserUserData, sizeof(D3Info->UserUserData));
            memcpy(D3Info->FacilityDataArray, D3_CAPIParam.FacilityDataArray, sizeof(D3Info->FacilityDataArray));
            /* SendingComplete nicht einheitlich !!! */
            D3Info->SendingComplete[0] = (D3_CAPIParam.SendingComplete) ? IET_SENDING_COMPLETE : 0;
            /* benutzten Channel nach oben melden */
			D3Info->ChannelInformation[0] = 3;
			D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
			D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
			D3Info->ChannelInformation[3] = (BYTE) (((CIP == CIPVALUE_SIP_NT_SPEECH) ||
													 (CIP == CIPVALUE_SIP_NT_3_1_KHZ) ||
                                                     (CIP == CIPVALUE_SIP_NT_UNRESTRICTED)) ? (BCh | 0x80) : (BCh | 0xC0));
			Last_UsedCPN_Found[plci] = -1;
			Last_UsedCPN_Found[D3Data.plci] = -1;
			Fast_CPN[plci][0] = 0;
			Fast_CPN[D3Data.plci][0] = 0;
			if (CIP == 0) { /*--- dummyabfrage, damit CIP beim Collect sending nicht unitialisiert ist ---*/
SIP_TEST_FOR_SENDING_COMPLETE:
				CIP = 0;
			}
			FastCPNfound = FALSE;
			i = D3Info->CalledPartyNumber[0];
			if ((i >= (3 + 1)) && 
				(memcmp(&(D3Info->CalledPartyNumber[2]), "99*", 3) == 0) &&
				((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL))) { /* nur NT Seite hat echten Bkanal allociert */
				memset(Last_UsedCPN, 0, sizeof(Last_UsedCPN));
				Last_UsedCPN_Count = 0;
				Fast_CPN[D3Data.plci][0] = 0;
				RemoteReleaseCause = D3_NormalCallClearung;
                if (pD3_CAPIParam != &DEFAULTCapiParam)
                    FreeCAPIParams();
                pD3_CAPIParam = &DEFAULTCapiParam;
				goto SIP_RELEASE;
			}
		    if ((i > 1) && (D3Info->CalledPartyNumber[i] == '#') &&
		    	(D3Info->CalledPartyNumber[2] != '#') && (D3Info->CalledPartyNumber[2] != '*')
		    	) {
				D3Info->CalledPartyNumber[i] = 0;
		    	i--;
				D3Info->CalledPartyNumber[0] = i;
				if (D3Info->CalledPartyNumber[0] >= (3 + 1)) {
					int j;
					for (j=0;j!=SVEN_Fast_CPN;j++) {
						if ((Last_UsedCPN[j][0] == i) &&
							(memcmp(&(Last_UsedCPN[j][1]), &(D3Info->CalledPartyNumber[1]), i) == 0)) {
							break;
						}
					}
					if (j==SVEN_Fast_CPN) {
						memcpy(Fast_CPN[D3Data.plci], D3Info->CalledPartyNumber, (CAP20_ADDRESS_LEN+1));
					}
				}
            	D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
		    } else if ((i >= (3+1)) && (D3Info->SendingComplete[0] == 0)) {
		    	int j;

				if (Last_UsedCPN_Found[D3Data.plci] == -1) for (j=Last_UsedCPN_Count;;) {
		    		if (j <= 0) j = (SVEN_Fast_CPN-1);
		    		else j--;
					if ((Last_UsedCPN[j][0] == i) &&
						(memcmp(&(Last_UsedCPN[j][1]), &(D3Info->CalledPartyNumber[1]), i) == 0) &&
						(Last_UsedCPN[j][0] <= D3Info->CalledPartyNumber[0])) {
                        /*--- D3Info->SendingComplete[0] = IET_SENDING_COMPLETE; ---*/
/*--- printk("found %d len %d (%s)\n", j, i, &(Last_UsedCPN[j][2])); ---*/
						Last_UsedCPN_Found[D3Data.plci] = j;
						FastCPNfound = TRUE;
						break;
					}
					if (j==Last_UsedCPN_Count) break;
				}
				memcpy(Fast_CPN[D3Data.plci], D3Info->CalledPartyNumber, (CAP20_ADDRESS_LEN+1));
			}
            assert(pD3SIPSetupInfo[D3Data.plci] == NULL);
            if (pD3SIPSetupInfo[D3Data.plci] != NULL) {
                MEM_SubFree(NULL, pD3SIPSetupInfo[D3Data.plci]);
                pD3SIPSetupInfo[D3Data.plci] = NULL;
            }
			if (D3Info->SendingComplete[0]) {
				unsigned int sipindex = 0;
				if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
					i = D3Info->CallingPartyNumber[0];
					if ((D3Info->CalledPartyNumber[0] >= 3) &&
 						(D3Info->CalledPartyNumber[2] == '*') /*&& (D3Info->CalledPartyNumber[3] == '*')*/) {
						/* intern Voipd -> Telefon */
						sipindex = (unsigned int)(maxSIPAccounts + 1); 
#              			if defined (DEBUG)
						if (i < 2) i = 2;
						if (D3Info->CalledPartyNumber[0] > 1)
							CA_PRINTF("SIP internal INCOMMING: CPN %.*s USER %.*s\n",D3Info->CalledPartyNumber[0]-1,&D3Info->CalledPartyNumber[2],i-2,&D3Info->CallingPartyNumber[3]);
						else
							CA_PRINTF("SIP internal INCOMMING: NO_CPN USER %.*s\n",i-2,&D3Info->CallingPartyNumber[3]);
#              			endif
					} else {
						if ((D3Info->CalledPartyNumber[0] > 1) &&
							(D3Info->CalledPartyNumber[2] >= '0') && (D3Info->CalledPartyNumber[2] <= '9')) {
							sipindex = (unsigned int)(D3Info->CalledPartyNumber[2] - '0');
							if (D3Info->CalledPartyNumber[0] > 2) {
								if ((D3Info->CalledPartyNumber[3] >= '0') && (D3Info->CalledPartyNumber[3] <= '9')) {
									sipindex = (unsigned int)((sipindex * 10) + (D3Info->CalledPartyNumber[3] - '0'));
								}
							}
						}
#              			if defined (DEBUG)
						if (i < 2) i = 2;
						if (D3Info->CalledPartyNumber[0] > 1)
							CA_PRINTF("SIP%d INCOMMING: MSN %.*s CPN %.*s\n",sipindex,D3Info->CalledPartyNumber[0]-1,&D3Info->CalledPartyNumber[2],i-2,&D3Info->CallingPartyNumber[3]);
						else
							CA_PRINTF("SIP%d INCOMMING: NO_MSN CPN %.*s\n",sipindex,i-2,&D3Info->CallingPartyNumber[3]);
#              			endif
					}
                } else if ((D3Info->CallingPartyNumber[0] >= 4) &&
                           (D3Info->CallingPartyNumber[3] == '*') && (D3Info->CallingPartyNumber[4] == '*')) {
                    /* intern Telefon -> Voipd */
                    sipindex = (unsigned int)(maxSIPAccounts + 1); 
#                   if defined (DEBUG)
                    if (i < 1) i = 1;
                    if (D3Info->CallingPartyNumber[0] > 2)
                        CA_PRINTF("SIP internal SENDING_COMPLETE: CPN %.*s USER %.*s\n", D3Info->CallingPartyNumber[0]-2,&D3Info->CallingPartyNumber[3], i-1,&D3Info->CalledPartyNumber[2]);
                    else
                        CA_PRINTF("SIP internal SENDING_COMPLETE: NO_CPN USER %.*s\n", i-1,&D3Info->CalledPartyNumber[2]);
#                   endif
				} else if (i > 1) {
					if ((D3Info->CallingPartyNumber[0] > 2) &&
 						(D3Info->CallingPartyNumber[3] >= '0') && (D3Info->CallingPartyNumber[3] <= '9')) {
						sipindex = (unsigned int)(D3Info->CallingPartyNumber[3] - '0');
						if ((D3Info->CallingPartyNumber[0] > 3) &&
							(D3Info->CallingPartyNumber[4] >= '0') && (D3Info->CallingPartyNumber[4] <= '9')) {
							sipindex = (unsigned int)((sipindex * 10) + (D3Info->CallingPartyNumber[4] - '0'));
						}
					}
					switch (D3Info->CalledPartyNumber[1] & 0x70) {
					case 0x10:  /*----- international number, add '00' -----*/
						memmove(&D3Info->CalledPartyNumber[2+2], &D3Info->CalledPartyNumber[2],CAP20_ADDRESS_LEN-2-2);
						D3Info->CalledPartyNumber[0] += 2;
						D3Info->CalledPartyNumber[2] = '0';
						D3Info->CalledPartyNumber[3] = '0';
						goto Numbercorrection;
					case 0x20:  /*----- national number, add '0' -----*/                            
#if defined(FRITZX)        
        				if ((Troja_Country != _COUNTRY_ESPAN_) && (Troja_Country != _COUNTRY_DK_) &&
        					(Troja_Country != _COUNTRY_LET_))
#endif        	
						{
							memmove(&D3Info->CalledPartyNumber[2+1], &D3Info->CalledPartyNumber[2],CAP20_ADDRESS_LEN-2-1);
							D3Info->CalledPartyNumber[0] += 1;
							D3Info->CalledPartyNumber[2] = '0';
						}
                        /*--- kein break; ---*/
					case 0x00:  /*----- unknown number -----*/                            
					case 0x40:  /*----- subscriber number -----*/                            
Numbercorrection:
						if ((D3Info->CalledPartySubaddress[0] == 0) && (SIPRules[maxSIPAccounts][0] > 0)) {
							memcpy(D3Info->CalledPartySubaddress, D3Info->CalledPartyNumber, i+1);
							/* keine Subaddres, also Enum bauen */
							i = (BYTE)(Make_ISDN2SIP_Number(&(D3Info->CalledPartySubaddress[2]), i-1, (CAP20_SUBADDRESS_LEN-1),
														maxSIPAccounts, 0) + 1 );
							D3Info->CalledPartySubaddress[0] = i;
                            /*--- D3Info->CalledPartySubaddress[1] = 0x80; ---*/
                    		D3Info->CalledPartySubaddress[1] = 0x91; /* International number, ISDN E.164 numbering plan */
#               			if defined (DEBUG)
            				CA_PRINTF("SIP_Enum :%.*s\n",i-1,&D3Info->CalledPartySubaddress[2]);
#               			endif
							i = D3Info->CalledPartyNumber[0];
						}
 					
						i = (BYTE)(Make_ISDN2SIP_Number(&(D3Info->CalledPartyNumber[2]), i-1, (CAP20_ADDRESS_LEN-1),
													sipindex, ((D3Info->CallingPartyNumber[2] & 0x60) == 0x20)) + 1 );
						D3Info->CalledPartyNumber[0] = i;
                    	D3Info->CalledPartyNumber[1] = 0xB0; /* network specific type of Number, Unknown numbering plan */
						break;
					default:
                    /*--- case 0x30: ---*/  /*----- network specific, use as is -----*/                            
						break;
					}
#               	if defined (DEBUG)
					if (D3Info->CallingPartyNumber[0] > 2)
            			CA_PRINTF("SIP%d SENDING_COMPLETE: MSN %.*s CPN %.*s\n",sipindex, D3Info->CallingPartyNumber[0]-2,&D3Info->CallingPartyNumber[3], i-1,&D3Info->CalledPartyNumber[2]);
					else
            			CA_PRINTF("SIP%d SENDING_COMPLETE: NO_MSN CPN %.*s\n",sipindex, i-1,&D3Info->CalledPartyNumber[2]);
#               	endif
				}
#          		if defined (DEBUG)
				if ((D3Info->FacilityDataArray[0] > 3) && (D3Info->FacilityDataArray[1] == IET_CALLED_PARTY_NUMBER)) {
            		CA_PRINTF("SIP%d SENDING_COMPLETE: AlphaCPN %.*s\n",sipindex, D3Info->FacilityDataArray[2] - 1,&D3Info->FacilityDataArray[4]);
				}
#             	endif
#if defined(TRACE)
				if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
					memcpy(D3_CAPIParam.CalledPartyNumber, D3Info->CalledPartyNumber, sizeof(D3_CAPIParam.CalledPartyNumber));
					memcpy(D3_CAPIParam.CalledPartySubaddress, D3Info->CalledPartySubaddress, sizeof(D3_CAPIParam.CalledPartySubaddress));
					memcpy(D3_CAPIParam.KeypadFacility, D3Info->KeypadFacility, sizeof(D3_CAPIParam.KeypadFacility));
                    memcpy(D3_CAPIParam.UserUserData, D3Info->UserUserData, sizeof(D3_CAPIParam.UserUserData));
					memcpy(D3_CAPIParam.FacilityDataArray, D3Info->FacilityDataArray, sizeof(D3_CAPIParam.FacilityDataArray));

                    D3_CAPIParam.SendingComplete = 1;
					D3_Send_Info(); 
    				if (pD3_CAPIParam == &DEFAULTCapiParam) memset (&DEFAULTCapiParam, 0, sizeof(DEFAULTCapiParam));
				}
#endif
				i = D3Info->KeypadFacility[0];
				if (i > 0) {
					int j = D3Info->FacilityDataArray[0];
#             		if defined (DEBUG)
            		CA_PRINTF("SIP%d SENDING_COMPLETE: keypads %.*s\n",sipindex, i,&D3Info->KeypadFacility[1]);
#               	endif

					D3Info->FacilityDataArray[0] = j + i + 2;
					D3Info->FacilityDataArray[j+1] = IET_KEYPAD_FACILITY;
					memcpy(&(D3Info->FacilityDataArray[j+2]), D3Info->KeypadFacility, i+1);
				}
                D3_PLCIInUseByAppl = TRUE; /* PLCI als tatsächlich in Benutzung kennzeichnen ? */
            	/* Nachricht abschicken */
            	CAPI_DEnqueue32(NL_ACTIVATE_IND, D3Data.plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
            	D3_SetTimer(D3_ChanId, 4/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_NoUserResponding);
			} else {
				int j = D3Info->KeypadFacility[0];
#               if defined (DEBUG)
            	if ((i > 1) || (j > 0)) CA_PRINTF("Collect_SENDING: %.*s keypads: %.*s\n",((i > 1) ? i-1 : 0),&D3Info->CalledPartyNumber[2],j,&D3Info->KeypadFacility[1]);
#               endif
				pD3SIPSetupInfo[D3Data.plci] = D3Info;
				if (i > 1) {
					if (D3Info->ExtendedCharges == 0) D3Info->ExtendedCharges = (int32)CA_MSEC();
					if (FastCPNfound) {
						i = 1;
					} else {
						if (i >= (1 + 5)) {
							i = 4 + ((((int32)CA_MSEC() - D3Info->ExtendedCharges) + 999) / ((1000/3/* 3 perioden */)* ((i-1)-1)));
							if (i>10) i = 10;
						} else i = 10;
					}
					D3_SetTimer(D3_ChanId, i /* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
				} else if (j > 0) {
					if (D3Info->ExtendedCharges == 0) D3Info->ExtendedCharges = (int32)CA_MSEC();
					if (j >= 3) {
						j = 4 + ((((int32)CA_MSEC() - D3Info->ExtendedCharges) + 999) / ((1000/3/* 3 perioden */)* (j-1)));
						if (j>10) j = 10;
					} else j = 5;
					D3_SetTimer(D3_ChanId, j /* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_AddressIncomplete);
				} else {
    				D3_INFO *D3Info1;
					D3Info1 = AllocSIPInfo();
					if (D3Info1 == 0) {
						RemoteReleaseCause = D3_TemporaryFailure;
                        if (pD3_CAPIParam != &DEFAULTCapiParam)
                            FreeCAPIParams();
                        pD3_CAPIParam = &DEFAULTCapiParam;
						goto SIP_RELEASE;
					}
					memcpy(D3Info1, D3Info, sizeof(D3_INFO));
					D3_PLCIInUseByAppl = TRUE; /* PLCI als tatsächlich in Benutzung kennzeichnen ? */
					D3_State = 6;
					/* Nachricht abschicken */
					CAPI_DEnqueue32(NL_ACTIVATE_IND, D3Data.plci, QUEUE_Ptr2Param(D3Info1), D3_ChanId);
					D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)plci, D3_REASON_LAYER1/*D3_ResourceUnavail*/);
				}
			}
			if (D3_State == 0) {
				D3_State = 6;
#if defined(TRACE)
                if (D3_SIP_UnrestrictedData == FALSE) {
                    D3_CAPIParam.FacilityDataArray[0] = 4;
                    D3_CAPIParam.FacilityDataArray[1] = IET_PROGRESS_INDICATOR;
                    D3_CAPIParam.FacilityDataArray[2] = 2;
                    D3_CAPIParam.FacilityDataArray[3] = 0x81; /* Private Network */
                    D3_CAPIParam.FacilityDataArray[4] = 0x88; /* Inband Avail */
                }
				D3_Send_SetupAck(); 
				if (pD3_CAPIParam == &DEFAULTCapiParam) memset (&DEFAULTCapiParam, 0, sizeof(DEFAULTCapiParam));
#endif
				BCh = D3_BCh;
				D3_SetTransAction(plci);
				if (D3_State < 2) {
					D3_State = 2;
                    if (D3_SIP_UnrestrictedData == FALSE) {
#                      if defined (DEBUG)
                       if (D3_BOpen(TRUE) == 0) CA_PRINTF("D3_BOpen(%d): EarlyB3 PLCI: %u\n",D3_BCh,plci);
#                      else
                       D3_BOpen(TRUE);
#                      endif
                    }
					D3Info = AllocSIPInfo();
					if (D3Info != 0) { /* Ton an */
                        if (D3_SIP_UnrestrictedData == FALSE) {
					    	D3Info->Progress[0] = 2;
					    	D3Info->Progress[1] = 0x81; /* Private Network */
					    	D3Info->Progress[2] = 0x88; /* Inband Avail */
                        }
						/* benutzten Channel nach oben melden */
						D3Info->ChannelInformation[0] = 3;
						D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
						D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
						if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
							D3Info->ChannelInformation[3] = (BYTE)(D3_BCh | 0xC0);
						} else {
							if ((unsigned int)BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {
								D3Info->ChannelInformation[3] = (BYTE)(BCh | 0x80);
							} else {
								D3Info->ChannelInformation[0] = 0;
							}
						}
						D3Info->MessageTyp = MT_SETUP_ACKNOWLEDGE; /* Netztyp!!! */
						CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
					}
				}
			}
    		if (pD3_CAPIParam != &DEFAULTCapiParam)
        	    FreeCAPIParams();
            return TRUE;

        }
		LocalReleaseCause = D3_BCnotImplemented;
#if defined(TRACE)
		D3_BCh = 0;
		D3_Send_Status(LocalReleaseCause);
		D3_BCh = UNDEF_BCHAN;
#endif
		goto SIP_RELEASE_AT_SETUP;
    }

	/* SIP Verbindung gefunden */
#   if defined (DEBUG)
	CA_PRINTF("Nachricht(%04x) mit SIP Kennung  plci(%u) ConnectedPlci(%u)\n", D3_Msg.Msg, plci, D3_SIP_ConnectedPlci);
#   endif

	switch (D3_Msg.Msg) {
#       if defined(HOLD)
	case HOLD_REQ:
		if ((D3_SIP_ConnectedPlci == NO_PLCI) || (D3_State != 10) || (D3_AuxState != 0) || (D3_SIP_UnrestrictedData != FALSE)) {
			CAPI_DEnqueue32(HOLD_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else {
			int Holdtone;
			void *p;
			if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
                D3_AuxState = 3;
#if defined(TRACE)
				D3_Send_Hold(); 
#endif
                D3_SetTransAction(D3_SIP_ConnectedPlci);
#if defined(TRACE)
				D3_Send_Hold_Ack(); 
#endif
				Holdtone = 0;
			} else {
				if ((D3_CAPIParam.CallIdentity[0] > 0) && (D3_CAPIParam.CallIdentity[1] == 1)) {
					Holdtone = 1;
				} else Holdtone = 0;
                D3_AuxState = 3;
#if defined(TRACE)
				if (Holdtone == 0) {
					D3_Send_Notify("\x03\x27\x01\xF9");
				} else {
					D3_Send_Notify("\x0F\x27\x01\xF9\x28\x0A""HOLD ALERT");
				}
#endif
			}
#           if defined (DEBUG)
            if (D3_BIncommingEarlyB3((BLK_PROTO_HOLDTONE - BLK_PROTO_TRANSP)+Holdtone) == 0) CA_PRINTF("D3_B3 HoldTone(%d) on PLCI: %u\n",Holdtone,D3Data.plci);
#		    else
            D3_BIncommingEarlyB3((BLK_PROTO_HOLDTONE - BLK_PROTO_TRANSP)+Holdtone);
#           endif
			D3_SetTransAction(plci);
            p = MEM_SubAlloc(NULL, 4);
            if (p) {
                memcpy (p, "\x27\x01\xF9", 4);
                CAPI_DEnqueue32(NOTIFY_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(p), D3_ChanId);
            }
			CAPI_DEnqueue32(HOLD_IND, plci, 0, D3_ChanId);
			CAPI_DEnqueue32(DL_DEAKT_REQ, plci, D3_BCh, D3_ChanId);
		}
		break;
	case RETRIEVE_REQ:
		if ((D3_SIP_ConnectedPlci == NO_PLCI) || (D3_State != 10) || (D3_AuxState != 3)) {
			CAPI_DEnqueue32(RETRIEVE_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		} else {
			void *p;
			int BCh;
            p = MEM_SubAlloc(NULL, 4);
            if (p) {
                memcpy (p, "\x27\x01\xFA", 4);
                CAPI_DEnqueue32(NOTIFY_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(p), D3_ChanId);
            }
			if (D3_BCh != -1) {
#       		if defined (DEBUG)
				CA_PRINTF("D3_BOpen(%d): Retrieve PLCI: %u\n",D3_BCh, D3Data.plci);
#       		endif
        		CAPI_DEnqueue32 (DL_AKT_REQ, plci, D3_BCh, D3_ChanId);
			}
			if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
#if defined(TRACE)
				D3_Send_Retrieve(); 
#endif
                D3_SetTransAction(D3_SIP_ConnectedPlci);
#if defined(TRACE)
				D3_Send_Retrieve_Ack(); 
#endif
				BCh = D3_BCh;
			} else {
				BCh = D3_BCh;

				if ((D3_GetTransAction(D3_SIP_ConnectedPlci))->AuxState == 0) {
					/* TE Seite hat auch kein Hold mehr also wieder connecten */
					D3_AuxState = 0;
				}
#if defined(TRACE)
				D3_Send_Notify("\x03\x27\x01\xFA");
#endif
			}
			if (D3_AuxState == 0) {
#       		if defined (DEBUG)
            	if (D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_B3 HoldTone off PLCI: %u\n",D3Data.plci);
#				else
            	D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP));
#       		endif
			}
			D3_SetTransAction(plci);
			D3_AuxState = 0;
			if (BCh != -1) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					/* benutzten Channel nach oben melden */
					D3Info->ChannelInformation[0] = 3;
					D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
					D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
					D3Info->ChannelInformation[3] = (BYTE) (((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) /* nur NT Seite hat echten Bkanal allociert */
															            ? (BCh | 0x80) : (BCh | 0xC0));
					D3Info->MessageTyp = 0; /* kein gueltiger Netztyp!!! */
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				}
			}
			CAPI_DEnqueue32(RETRIEVE_IND, plci, 0, D3_ChanId);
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
#   endif
#   if defined(ECT)
	case ECT_REQ:
        /*--- if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { ---*/ /* nur NT Seite hat echten Bkanal allociert */
            if ((D3_SIP_ConnectedPlci != NO_PLCI) && (D3_State == 10)) {
            	PLCI PLCIHeld = D3_CAPIParam.HeldPlci;
            	if (plci == PLCIHeld) { /*----- implicit call tranfer not supported -----*/
					CAPI_DEnqueue32(ECT_IND, plci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
					break;
				} else if (PLCIHeld != NO_PLCI) {
	                /*----- explizit call tranfer -----*/
					PLCIHeld = D3_GetTransAction(PLCIHeld)->SIP_ConnectedPlci; /* get PLCI of held connection of SIP-NT */
					if (PLCIHeld != NO_PLCI) {
#if defined(TRACE)
						int LinkID;
                        LinkID /*InvokeID*/= ECT_SendLinkIDRequest_Inv(D3_CAPIParam.FacilityDataArray);
                        D3_Send_Fac(); 
        				D3_SetTransAction(D3_SIP_ConnectedPlci);
						LinkID = ECT_SendLinkIDRequest_RR(D3_CAPIParam.FacilityDataArray, LinkID/*InvokeID*/);
                        D3_Send_Fac(); 
        				D3_SetTransAction(D3_CAPIParam.HeldPlci);
        				LinkID /*InvokeID*/ = ECT_SendExplicitExecute_Inv(D3_CAPIParam.FacilityDataArray, LinkID);
        				D3_Send_Fac();
        				D3_SetTransAction(PLCIHeld);
						ECT_SendExplicitExecute_RE(D3_CAPIParam.FacilityDataArray, LinkID/*InvokeID*/, 3 /*not available*/);
        				D3_Send_Fac();
        				D3_SetTransAction(plci);
#endif
						CAPI_DEnqueue32(ECT_IND, D3_SIP_ConnectedPlci, (PLCIHeld + 1), D3_ChanId);
						CAPI_DEnqueue32(ECT_IND, plci, 0x3603, D3_ChanId); /*--- notAvailable, damit Anwendung das erst mal selbst macht ---*/
						break;
					}
				}
            }
        /*--- } else { ---*/
            /*--- CAPI_DEnqueue32(ECT_IND, plci, 0x3604, D3_ChanId); ---*/ /*--- notImplemented ---*/
            /*--- break; ---*/
        /*--- } ---*/
		CAPI_DEnqueue32(ECT_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		break;
#   endif
#   if defined(PTY3)
	case PTY3_BEGIN_REQ:
        if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
            if ((D3_SIP_ConnectedPlci != NO_PLCI) && (D3_State == 10)) {
            	PLCI PLCIHeld = D3_CAPIParam.HeldPlci;
            	if (plci == PLCIHeld) { /*----- implicit call tranfer not supported -----*/
					CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
					break;
				} else if (PLCIHeld != NO_PLCI) {
	                /*----- explizit call tranfer -----*/
					PLCIHeld = D3_GetTransAction(PLCIHeld)->SIP_ConnectedPlci; /* get PLCI of held connection of SIP-NT */
					if (PLCIHeld != NO_PLCI) {
#if defined(TRACE)
        				PTY3_SendBegin3PTY_Inv(D3_CAPIParam.FacilityDataArray);
        				D3_Send_Fac();
#endif
        				D3_SetTransAction(D3_SIP_ConnectedPlci);
                    	D3_FacRequestPending = FAC_3PTY_BEGIN;
        				D3_SetTransAction(plci);
						CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_SIP_ConnectedPlci, (PLCIHeld + 1), D3_ChanId);
						D3_SetTimer(D3_ChanId, 1/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_FacilityRejected);
						break;
					}
				}
            }
        } else {
            if ((D3_SIP_ConnectedPlci != NO_PLCI) && (D3_State == 10) && (D3_FacRequestPending == FAC_3PTY_BEGIN)) {
				D3_STOPTIMER(plci);
#if defined(TRACE)
				PTY3_SendBegin3PTY_Inv(D3_CAPIParam.FacilityDataArray);
				D3_Send_Fac();
#endif
				D3_FacRequestPending = FAC_NOTHING;
            	CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_SIP_ConnectedPlci, 0, D3_ChanId); /*--- ok ---*/
            	break;
			}
        }
		CAPI_DEnqueue32(PTY3_BEGIN_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		break;
	case PTY3_END_REQ:
        if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
            if ((D3_SIP_ConnectedPlci != NO_PLCI) && (D3_State == 10)) {
            	PLCI PLCIHeld = D3_CAPIParam.HeldPlci;
            	if (plci == PLCIHeld) { /*----- implicit call tranfer not supported -----*/
					CAPI_DEnqueue32(PTY3_END_IND, plci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
					break;
				} else if (PLCIHeld != NO_PLCI) {
	                /*----- explizit call tranfer -----*/
					PLCIHeld = D3_GetTransAction(PLCIHeld)->SIP_ConnectedPlci; /* get PLCI of held connection of SIP-NT */
					if (PLCIHeld != NO_PLCI) {
#if defined(TRACE)
        				PTY3_SendEnd3PTY_Inv(D3_CAPIParam.FacilityDataArray);
        				D3_Send_Fac();
#endif
        				D3_SetTransAction(D3_SIP_ConnectedPlci);
                    	D3_FacRequestPending = FAC_3PTY_END;
        				D3_SetTransAction(plci);
						CAPI_DEnqueue32(PTY3_END_IND, D3_SIP_ConnectedPlci, (PLCIHeld + 1), D3_ChanId);
						D3_SetTimer(D3_ChanId, 4/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_FacilityRejected);
						break;
					}
				}
            }
        } else {
            if ((D3_SIP_ConnectedPlci != NO_PLCI) && (D3_State == 10)) {
            	if (D3_FacRequestPending == FAC_3PTY_BEGIN) {
					D3_STOPTIMER(plci);
#if defined(TRACE)
					PTY3_SendEnd3PTY_Inv(D3_CAPIParam.FacilityDataArray);
					D3_Send_Fac();
#endif
					D3_FacRequestPending = FAC_NOTHING;
					CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_SIP_ConnectedPlci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
            		break;
				}
            	if (D3_FacRequestPending == FAC_3PTY_END) {
					D3_STOPTIMER(plci);
#if defined(TRACE)
					PTY3_SendEnd3PTY_Inv(D3_CAPIParam.FacilityDataArray);
					D3_Send_Fac();
#endif
					D3_FacRequestPending = FAC_NOTHING;
            		CAPI_DEnqueue32(PTY3_END_IND, D3_SIP_ConnectedPlci, 0, D3_ChanId); /*--- ok ---*/
            		break;
				}
			}
        }
		CAPI_DEnqueue32(PTY3_END_IND, plci, 0x3607, D3_ChanId); /*--- invalidCallState ---*/
		break;
#   endif
#   if defined(SUPPL_SERVICES)
	case SUPPLSERVICE_RESP:
		break;
	case SUPPLSERVICE_REQ:
		pD3_SuppServParam = (D3_SupplServiceSETUP_INFO *)(pD3_CAPIParam);
		assert (pD3_SuppServParam != NULL);
		if (pD3_SuppServParam != NULL) {
			switch (pD3_SuppServParam->SupplServiceTyp ) {
				D3_SupplServiceINFO *pSupplServInfo;
				D3_SupplServiceINFO *pSupplServInfo1;

			case TypMCID:
				pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
				if (pSupplServInfo != 0) {
					D3_MCIDINFO          *pInfo;
					memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
					pSupplServInfo->SupplServiceTyp = pD3_SuppServParam->SupplServiceTyp;
					pInfo = &pSupplServInfo->SupplServiceInfo.MCIDInfo;
                    /*--- pInfo->SuppServReason = 0x3604; ---*/ /*--- notImplemented ---*/
					pInfo->SuppServReason = 0x0;
					pInfo->ApplId = pD3_SuppServParam->SupplServiceInfo.MCIDInfo.ApplId;
					pInfo->Operation = (enum _MCIDOperations)pD3_SuppServParam->SupplServiceInfo.MCIDInfo.Operation;
		            if (D3_SIP_ConnectedPlci != NO_PLCI) {
						CAPI_DEnqueue32(SUPPLSERVICE_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
					} else {
						CAPI_DEnqueue32(SUPPLSERVICE_IND, (D3_MAX_PLCI + D3_Interface), QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
					}
					pSupplServInfo1 = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
					if (pSupplServInfo1 != 0) {
						memcpy(pSupplServInfo1, pSupplServInfo, sizeof(D3_SupplServiceINFO));
						CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(pSupplServInfo1), D3_ChanId);
					}
#if defined(TRACE)
					MCID_Request_Inv(D3_CAPIParam.FacilityDataArray, D3_NextInvokeID());
					D3_Send_Fac(); 
#endif
				}
				break;
            case TypCCNR:
                break;
			case TypCCBS: {
				void *ssi = NULL; /* Suppl Service Info */

				pSupplServInfo = NULL; /* darf nicht benutzt werden */
				/* die Operation liegt immer an der gleichen Stelle egal ob D3_SupplServiceINFO oder D3_SupplServiceSETUP_INFO */
#				if defined (DEBUG)
				CA_PRINTF("SUPPLSERVICE_REQ CCBS: Operation(%#04x)\n", ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CCBSInfo.Operation);
#				endif
				if (((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CCBSInfo.Operation & 0x4000) {
					/* Nachricht vom SIP, enthält D3_SupplServiceINFO */
					ssi = MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
					if (ssi == NULL) break;
					/* alles umkopieren */
					*((D3_SupplServiceINFO *)ssi) = *((D3_SupplServiceINFO *)pD3_CAPIParam);
				} 
				else {
					/* Nachricht von der TelefonieAppl, enthält D3_SupplServiceSETUP_INFO */
					ssi = MEM_SubAlloc( NULL, sizeof(D3_SupplServiceSETUP_INFO) );
					if (ssi == NULL) break;
					/* alles umkopieren */
					*((D3_SupplServiceSETUP_INFO *)ssi) = *((D3_SupplServiceSETUP_INFO *)pD3_CAPIParam);
				}

				switch ((int)(((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.Operation)) {
				case CallInfoRetain | 0x4000:
				case CCBSCall:
					if (D3_SIP_ConnectedPlci == NO_PLCI) {
#						if defined (DEBUG)
						CA_PRINTF("Fehler, kein Connected PLCI vorhanden\n");
#						endif
						MEM_SubFree(NULL, ssi);
						ssi = NULL;
					}
					break;

    			case CCBSRequest:
    			case CCBSRequest | 0x4000:
    			case CCBSStatusRequest:
				   break;
    			case CCBSErase | 0x4000:
    			case CCBSRemoteUserFree | 0x4000:
    			case CCBSStatusRequest | 0x4000:
    			case CCBSBFree | 0x4000:
    			case EraseCallLinkageID | 0x4000:
    				{
						D3_CCBSINFO  *pInfo;
						unsigned int sipindex;

						pInfo =  &(((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo);
						sipindex = (unsigned int)((pInfo->CalledPartyNumber[2] <= 1) ? (maxSIPAccounts + 1) :
												  (pInfo->CalledPartyNumber[2] - '0'));

						if (pInfo->CalledPartyNumber[0] > 2) {
							if ((pInfo->CalledPartyNumber[3] >= '0') && (pInfo->CalledPartyNumber[3] <= '9')) {
								sipindex = (unsigned int)((sipindex * 10) + (pInfo->CalledPartyNumber[3] - '0'));
								if ((sipindex < maxSIPAccounts) && (pInfo->CalledPartyNumber[0] == 3)) {
									pInfo->CalledPartyNumber[4] = '#';
									memcpy(&(pInfo->CalledPartyNumber[5]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
									pInfo->CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
								}
							}
						} else if (sipindex < maxSIPAccounts) {
							pInfo->CalledPartyNumber[3] = '#';
							memcpy(&(pInfo->CalledPartyNumber[4]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
							pInfo->CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
						}

    					if ((pInfo->CDcount > 0) &&
    						(((int)(pInfo->Operation) == (CCBSRemoteUserFree | 0x4000)) ||
							 ((int)(pInfo->Operation) == (CCBSBFree | 0x4000)))) {
							int i;
							i = pInfo->CD[0].FacilityPartyNumberOfB[0];
							if (i > 3) {
								i = (BYTE)(Make_SIP2ISDN_Number(&(pInfo->CD[0].FacilityPartyNumberOfB[4]), i-3, (CAP20_FACILITYPN_LEN-3),
																sipindex) + 3);
								pInfo->CD[0].FacilityPartyNumberOfB[0] = i;
#               				if defined (DEBUG)
								CA_PRINTF("SIP%d CCBS: ControllingUserProvidedNumber %.*s\n",sipindex,i-3,&(pInfo->CD[0].FacilityPartyNumberOfB[4]));
#               				endif
							}
						}
					}
					break;

				default:
					/* unbehandelte Operation */
#					if defined (DEBUG)
					CA_PRINTF("unbehandelte CCBS Operation\n");
#					endif
					if (ssi != NULL) {
						MEM_SubFree(NULL, ssi);
						ssi = NULL;
					}
					break;
				}
				if (ssi != NULL) {
#if defined(TRACE)
					{
						static unsigned char		TxBuffer[256];

						TxBuffer[0] = 0;
						switch (((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.Operation) {
						/* D3_SupplServiceINFO */
						case CallInfoRetain | 0x4000:
							CCBS_SendCallInfoRetain_Inv(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSCallLinkageID);
							break;
						case EraseCallLinkageID | 0x4000:
							CCBS_SendEraseCallLinkageId_Inv(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSCallLinkageID);
							break;
						case CCBSRequest | 0x4000:
							CCBS_SendRequest_RR(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSCallLinkageID);
							break;
						case CCBSStatusRequest | 0x4000:
							CCBS_SendStatusRequest_Inv(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSRecallMode,
																 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].CCBSReference,
																 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].BC,
																 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].HLC,
																 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].LLC);
							AddInfoElement(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CalledPartyNumber, IET_CALLED_PARTY_NUMBER);
							AddInfoElement(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CalledPartySubaddress, IET_CALLED_PARTY_SUBADDRESS);
							break;
						case CCBSRemoteUserFree | 0x4000:
							CCBS_SendRemoteUserFree_Inv(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSRecallMode,
																  ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].CCBSReference,
																  ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].FacilityPartyNumberOfB,
																  ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].FacilityPartySubaddressOfB,
																  ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].BC,
																  ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].HLC,
																  ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].LLC);
							AddInfoElement(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CalledPartyNumber, IET_CALLED_PARTY_NUMBER);
							AddInfoElement(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CalledPartySubaddress, IET_CALLED_PARTY_SUBADDRESS);
							break;
						case CCBSErase | 0x4000:
							CCBS_SendErase_Inv(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSRecallMode,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].CCBSReference,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSEraseReason,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].FacilityPartyNumberOfB,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].FacilityPartySubaddressOfB,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].BC,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].HLC,
														 ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CD[0].LLC);
							AddInfoElement(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CalledPartyNumber, IET_CALLED_PARTY_NUMBER);
							AddInfoElement(TxBuffer, ((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.CalledPartySubaddress, IET_CALLED_PARTY_SUBADDRESS);
							break;
						/* D3_SupplServiceSETUP_INFO */
						case CCBSRequest:
							CCBS_SendRequest_Inv(TxBuffer, ((D3_SupplServiceSETUP_INFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSCallLinkageID);
							break;
						case CCBSStatusRequest:
							CCBS_SendStatusRequest_RR(TxBuffer, D3_InvokeID, ((D3_SupplServiceSETUP_INFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSStatusReport);
							break;
						case CCBSCall:
							CCBS_SendCall_Inv(TxBuffer, ((D3_SupplServiceSETUP_INFO *)ssi)->SupplServiceInfo.CCBSInfo.CCBSReference);
							break;
						default:
							break;
						}
						if (TxBuffer[0] != 0) {
							int d3bch = D3_BCh; /* BChan merken */
							if (((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.Operation & 0x4000) {
								D3_BCh = 0; /* Nachrichten von voipd -> telefon (Rx) */
							} else {
								D3_BCh = (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL); /* Nachrichten von telefon -> voipd (Tx) */
							}
							D3_Send_SuppServ(TxBuffer);
							D3_BCh = d3bch; /* BChan restaurieren */
						}
					}
#endif /* #if defined(TRACE) */
					/* Bit toggeln um die Richtung der Nachricht zu ändern */
					((D3_SupplServiceINFO *)ssi)->SupplServiceInfo.CCBSInfo.Operation ^= 0x4000;

					if (D3_SIP_ConnectedPlci != NO_PLCI) {
#						if defined (DEBUG)
						CA_PRINTF("PLCI: D3_SIP_ConnectedPlci(%d)\n", D3_SIP_ConnectedPlci);
#						endif
						CAPI_DEnqueue32(SUPPLSERVICE_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(ssi), D3_ChanId);
					}
					else {
#						if defined (DEBUG)
						CA_PRINTF("PLCI: plci(%d)\n", plci);
#						endif
						CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(ssi), D3_ChanId);
					}
				}
				break;
			}
            case TypCF:

                pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
                if (pSupplServInfo != 0) {
                    unsigned int sipindex = 0;
                    int i;
                    D3_CFINFO          *pInfo;
                    memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));
                    pSupplServInfo->SupplServiceTyp = ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceTyp;
                    pInfo = &pSupplServInfo->SupplServiceInfo.CFInfo;
                    pInfo->ApplId = ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.ApplId;
                    pInfo->Operation = (enum _CFOperations)(((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.Operation);
                    switch (pInfo->Operation) { 
                    case CFActivationStatusNotificationDiv:
                        memcpy(pInfo->ForwardedToNumber, ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.ForwardedToNumber, sizeof(pInfo->ForwardedToNumber));
                        memcpy(pInfo->ForwardedToSubaddress, ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.ForwardedToSubaddress, sizeof(pInfo->ForwardedToSubaddress));
                    case CFDeactivationStatusNotificationDiv:
                        pInfo->SuppServReason = 0;

                        pInfo->BasicService = ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.BasicService;
                        pInfo->Procedure = ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.Procedure;
                        memcpy(pInfo->ServedUserNumber, ((D3_SupplServiceINFO *)pD3_CAPIParam)->SupplServiceInfo.CFInfo.ServedUserNumber, sizeof(pInfo->ServedUserNumber));

                        if (pInfo->ServedUserNumber[0] > 3) {
                            pInfo->CalledPartyNumber[0] = pInfo->ServedUserNumber[0] - 2;
                            if (pInfo->ServedUserNumber[1] == 0x01)
                                pInfo->CalledPartyNumber[1] = pInfo->ServedUserNumber[2];
                            else pInfo->CalledPartyNumber[1] = 0x80;
                            memcpy(&(pInfo->CalledPartyNumber[2]), &(pInfo->ServedUserNumber[4]),
                                    (pInfo->ServedUserNumber[0] -  3));
                        }
                        sipindex = (unsigned int)((pInfo->CalledPartyNumber[2] <= 1) ? (maxSIPAccounts + 1) :
                                                  (pInfo->CalledPartyNumber[2] - '0'));

                        if (pInfo->CalledPartyNumber[0] > 2) {
                            if ((pInfo->CalledPartyNumber[3] >= '0') && (pInfo->CalledPartyNumber[3] <= '9')) {
                                sipindex = (unsigned int)((sipindex * 10) + (pInfo->CalledPartyNumber[3] - '0'));
                                if ((sipindex < maxSIPAccounts) && (pInfo->CalledPartyNumber[0] == 3)) {
                                    pInfo->CalledPartyNumber[4] = '#';
                                    memcpy(&(pInfo->CalledPartyNumber[5]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
                                    pInfo->CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
                                }
                            }
                        } else if (sipindex < maxSIPAccounts) {
                            pInfo->CalledPartyNumber[3] = '#';
                            memcpy(&(pInfo->CalledPartyNumber[4]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
                            pInfo->CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
                        }
#                       if defined (DEBUG)
                        i = pInfo->CalledPartyNumber[0];
                        CA_PRINTF("SIP%d CF %s: CalledNumber %.*s : Type %d Service: %d\n",sipindex,i-1,
                                  (pInfo->Operation == CFActivationStatusNotificationDiv) ? "on" : "off",
                                  &(pInfo->CalledPartyNumber[2]), pInfo->Procedure, pInfo->BasicService);
#                       endif
                        if ((sipindex < maxSIPAccounts) && (pInfo->BasicService == 1 /* BS_Speech */) && (pInfo->Procedure == 0 /* CFU */) ) {
                            if (pInfo->Operation == CFActivationStatusNotificationDiv) {
                                SIP_CF[sipindex] |= 1 << pInfo->Procedure;
                            } else {
                                SIP_CF[sipindex] &= ~(1 << pInfo->Procedure);
                            }
                        }
                        i = pInfo->ForwardedToNumber[0];
                        if (i > 3) {
                            i = (BYTE)(Make_SIP2ISDN_Number(&(pInfo->ForwardedToNumber[4]), i-3, (CAP20_FACILITYPN_LEN-3),
                                                            sipindex) + 3);
                            pInfo->ForwardedToNumber[0] = i;
#                           if defined (DEBUG)
                            CA_PRINTF("SIP%d CF: ForwardedToNumber%.*s\n",sipindex,i-3,&(pInfo->ForwardedToNumber[4]));
#                           endif
                        }
#if defined(TRACE)
                        {
                            TxBuffer[0] = 0;
                            if (pInfo->Operation == CFActivationStatusNotificationDiv) {
                                CF_SendActivate_Inv(TxBuffer,
                                                  D3_NextInvokeID(),
                                                  (BYTE)pInfo->Procedure,
                                                  (BYTE)pInfo->BasicService,
                                                  pInfo->ServedUserNumber,
                                                  pInfo->ForwardedToNumber,
                                                  pInfo->ForwardedToSubaddress);
                            } else {
                                CF_SendDeactivate_Inv(TxBuffer,
                                                  D3_NextInvokeID(),
                                                  (BYTE)pInfo->Procedure,
                                                  (BYTE)pInfo->BasicService,
                                                  pInfo->ServedUserNumber);
                                 
                            }
                            D3_BCh = 0; 
                            D3_Send_SuppServ(TxBuffer);
                            D3_BCh = UNDEF_BCHAN;
                        }
#endif
                        break;
                    default:
                        pInfo->SuppServReason = 0x3604; /*--- notImplemented ---*/
                    }
                    CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
                }
                break;
            case TypMWI:
				pSupplServInfo = (D3_SupplServiceINFO *)MEM_SubAlloc( NULL, sizeof(D3_SupplServiceINFO) );
				if (pSupplServInfo != 0) {
					unsigned int sipindex = 0;
					int i;
    				D3_MWIINFO          *pInfo;
					memset(pSupplServInfo, 0, sizeof(D3_SupplServiceINFO));

					pSupplServInfo->SupplServiceTyp = pD3_SuppServParam->SupplServiceTyp;
					pInfo = &pSupplServInfo->SupplServiceInfo.MWIInfo;
					pInfo->SuppServReason = 0;
					pInfo->ApplId = pD3_SuppServParam->SupplServiceInfo.MWIInfo.ApplId; /* wird eh nicht benutzt */
					pInfo->Operation = MWIIndicate;

        			pInfo->BasicService = pD3_SuppServParam->SupplServiceInfo.MWIInfo.BasicService;
        			pInfo->NumberOfMessages = pD3_SuppServParam->SupplServiceInfo.MWIInfo.NumberOfMessages;
        			pInfo->MessageStatus = pD3_SuppServParam->SupplServiceInfo.MWIInfo.MessageStatus;
					pInfo->MessageReference = pD3_SuppServParam->SupplServiceInfo.MWIInfo.MessageReference; 

					memcpy(pInfo->ControllingUserNumber, pD3_SuppServParam->SupplServiceInfo.MWIInfo.ControllingUserNumber, sizeof(pD3_SuppServParam->SupplServiceInfo.MWIInfo.ControllingUserNumber));
					memcpy(pInfo->ControllingUserProvidedNumber, pD3_SuppServParam->SupplServiceInfo.MWIInfo.ControllingUserProvidedNumber, sizeof(pD3_SuppServParam->SupplServiceInfo.MWIInfo.ControllingUserProvidedNumber));
					memcpy(pInfo->GeneralizedTime, pD3_SuppServParam->SupplServiceInfo.MWIInfo.GeneralizedTime, sizeof(pD3_SuppServParam->SupplServiceInfo.MWIInfo.GeneralizedTime));
					if (pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[0] > 3) {
						pInfo->CalledPartyNumber[0] = pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[0] - 2;
						if (pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[1] == 0x01)
							pInfo->CalledPartyNumber[1] = pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[2];
						else pInfo->CalledPartyNumber[1] = 0x80;
						memcpy(&(pInfo->CalledPartyNumber[2]), &(pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[4]),
								(pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[0] -  3));
					} else if (pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[0] == 1) { /* stocki-fix*/
						pInfo->CalledPartyNumber[0] = 2;
						pInfo->CalledPartyNumber[1] = 0x80;
						pInfo->CalledPartyNumber[2] = pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[1];
					}
					sipindex = (unsigned int)((pInfo->CalledPartyNumber[2] <= 1) ? (maxSIPAccounts + 1) :
											  (pInfo->CalledPartyNumber[2] - '0'));

					if (pInfo->CalledPartyNumber[0] > 2) {
						if ((pInfo->CalledPartyNumber[3] >= '0') && (pInfo->CalledPartyNumber[3] <= '9')) {
							sipindex = (unsigned int)((sipindex * 10) + (pInfo->CalledPartyNumber[3] - '0'));
							if ((sipindex < maxSIPAccounts) && (pInfo->CalledPartyNumber[0] == 3)) {
								pInfo->CalledPartyNumber[4] = '#';
								memcpy(&(pInfo->CalledPartyNumber[5]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
								pInfo->CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
							}
						}
					} else if (sipindex < maxSIPAccounts) {
						pInfo->CalledPartyNumber[3] = '#';
						memcpy(&(pInfo->CalledPartyNumber[4]), &(SIP_MSN[sipindex][1]), SIP_MSN[sipindex][0]); 
						pInfo->CalledPartyNumber[0] += SIP_MSN[sipindex][0] + 1;
					}
#                   if defined (DEBUG)
                    i = pInfo->CalledPartyNumber[0];
                    CA_PRINTF("SIP%d MWI: CalledNumber %.*s Messages: %d Service: %d\n",sipindex,i-1,&(pInfo->CalledPartyNumber[2]), pInfo->NumberOfMessages, pInfo->BasicService);
#                   endif
					if ((sipindex < maxSIPAccounts) && (pInfo->BasicService == 1 /*BS_Speech*/)) {
                        if (Troja_Country == _COUNTRY_IT_) {
					    	SIP_MWI[sipindex] = pInfo->NumberOfMessages;
                        }
					}
					i = pInfo->ControllingUserNumber[0];
					if (i > 3) {
						i = (BYTE)(Make_SIP2ISDN_Number(&(pInfo->ControllingUserNumber[4]), i-3, (CAP20_FACILITYPN_LEN-3),
														sipindex) + 3);
						pInfo->ControllingUserNumber[0] = i;
#               		if defined (DEBUG)
            			CA_PRINTF("SIP%d MWI: ControllingUserNumber %.*s\n",sipindex,i-3,&(pInfo->ControllingUserNumber[4]));
#               		endif
					}
					i = pInfo->ControllingUserProvidedNumber[0];
					if (i > 3) {
						i = (BYTE)(Make_SIP2ISDN_Number(&(pInfo->ControllingUserProvidedNumber[4]), i-3, (CAP20_FACILITYPN_LEN-3),
														sipindex) + 3);
						pInfo->ControllingUserProvidedNumber[0] = i;
#               		if defined (DEBUG)
            			CA_PRINTF("SIP%d MWI: ControllingUserProvidedNumber %.*s\n",sipindex,i-3,&(pInfo->ControllingUserProvidedNumber[4]));
#               		endif
					}
#if defined(TRACE)
					{
    					D3_MWISETUPINFO    *pMWIInfo;

						if (pInfo->CalledPartyNumber[0] > 2) {
							pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[0] = pInfo->CalledPartyNumber[0] + 2;
							memcpy(&(pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[4]), &(pInfo->CalledPartyNumber[2]),
									(pInfo->CalledPartyNumber[0] - 1));
							pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[1] = 0x01;
							pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[2] = (pInfo->CalledPartyNumber[1] & 0x7f);
							pD3_SuppServParam->SupplServiceInfo.MWIInfo.ReceivingUserNumber[3] = 0x80;
						}
						pMWIInfo = &pD3_SuppServParam->SupplServiceInfo.MWIInfo;
						MWI_Activate_Inv(pMWIInfo->FacilityDataArray,
										   D3_NextInvokeID(),
										   pMWIInfo->ReceivingUserNumber,
										   pMWIInfo->BasicService,
										   pMWIInfo->ControllingUserNumber,
										   pMWIInfo->NumberOfMessages,
										   pMWIInfo->ControllingUserProvidedNumber,
										   pMWIInfo->GeneralizedTime,
										   pMWIInfo->MessageReference,
										   pMWIInfo->MessageStatus,
										   pMWIInfo->InvocationMode );
						D3_BCh = 0; 
						D3_Send_SuppServ(pMWIInfo->FacilityDataArray);
						D3_BCh = UNDEF_BCHAN;
					}
#endif
					CAPI_DEnqueue32(SUPPLSERVICE_IND, plci, QUEUE_Ptr2Param(pSupplServInfo), D3_ChanId);
				}
				break;
			}
		}
		break;
#       endif
	case NL_ALERT_REQ:
#       if defined (DEBUG)
		CA_PRINTF("NL_ALERT_REQ\n");
#       endif
		if (D3_SIP_ConnectedPlci == NO_PLCI) {
			LocalReleaseCause = D3_InvalidCR;
#if defined(TRACE)
			D3_Send_Status(LocalReleaseCause);
#endif
			goto SIP_RELEASE_AT_SETUP;
		}
		if (((D3_State == 6) || (D3_State == 9)) &&
			(D3_CAPIParam.SendingComplete == 0)) { /*--- if SendingComplete is set, a CallProc instead of Alert will be send ---*/
			int OldD3_State;
			int BCh;
            D3_SetTransAction(D3_SIP_ConnectedPlci);
			OldD3_State = D3_State;
			BCh = D3_BCh;
            D3_State = 4;
            D3_SetTransAction(plci);
			D3_State = 7;
            if (pD3SIPSetupInfo[plci] != NULL) {
                MEM_SubFree(NULL, pD3SIPSetupInfo[plci]);
                pD3SIPSetupInfo[plci] = NULL;
            }
			D3_SetTimer(D3_ChanId, 120/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_NoAnswerFromUser);
#           if defined (DEBUG)
		    if (D3_BIncommingEarlyB3((BLK_PROTO_ALERT_TONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 AlertTone: PLCI: %u\n",D3Data.plci);
#           else
		    D3_BIncommingEarlyB3((BLK_PROTO_ALERT_TONE - BLK_PROTO_TRANSP));
#           endif
            D3_SetTransAction(D3_SIP_ConnectedPlci);
            if (D3_SIP_UnrestrictedData == FALSE) {
#      		    if defined (DEBUG)
			    if (D3_BOpen(TRUE) == 0) CA_PRINTF("D3_BOpen(%d): EarlyB3 PLCI: %u\n",D3_BCh,D3Data.plci);
#			    else
			    D3_BOpen(TRUE);
#      		    endif
            }
/*--- #           if defined (DEBUG) ---*/
            /*--- if (D3_BIncommingEarlyB3((BLK_PROTO_ALERT_TONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 AlertTone: PLCI: %u\n",D3Data.plci); ---*/
/*--- #            else ---*/
            /*--- D3_BIncommingEarlyB3((BLK_PROTO_ALERT_TONE - BLK_PROTO_TRANSP)); ---*/
/*--- #           endif ---*/
			if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
#      	    	if defined (DEBUG)
               	if (D3_BIncommingEarlyB3((BLK_PROTO_HOLD_ALERT_TONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_B3 AlertTone on PLCI: %u\n",D3Data.plci);
#		    	else
               	D3_BIncommingEarlyB3((BLK_PROTO_HOLD_ALERT_TONE - BLK_PROTO_TRANSP));
#      	    	endif
			}
            D3_SetTransAction(plci);
			if (((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) && /* nur NT Seite hat echten Bkanal allociert */
				(Fast_CPN[plci][0] >= (3+1))) {
				if ((Last_UsedCPN_Found[plci] != -1) &&
					(memcmp(&(Last_UsedCPN[Last_UsedCPN_Found[plci]][1]), &(Fast_CPN[plci][1]), Last_UsedCPN[Last_UsedCPN_Found[plci]][0]) == 0)) {
					memcpy(Last_UsedCPN[Last_UsedCPN_Found[plci]], Fast_CPN[plci], (CAP20_ADDRESS_LEN+1));
/*--- printk("override %d len %d (%s)\n", Last_UsedCPN_Found[plci], Fast_CPN[plci][0], &(Fast_CPN[plci][2])); ---*/
                    /*--- Last_UsedCPN_Found[plci] = -1; ---*/
				} else {
					memcpy(Last_UsedCPN[Last_UsedCPN_Count], Fast_CPN[plci], (CAP20_ADDRESS_LEN+1));
/*--- printk("save %d len %d (%s)\n", Last_UsedCPN_Count, Fast_CPN[plci][0], &(Fast_CPN[plci][2])); ---*/
					Last_UsedCPN_Found[plci] = Last_UsedCPN_Count;
					if (Last_UsedCPN_Count >= (SVEN_Fast_CPN-1)) Last_UsedCPN_Count = 0;
					else Last_UsedCPN_Count++;
				}
				Fast_CPN[plci][0] = 0;
			}
			D3Info = AllocSIPInfo();
			if (D3Info != 0) { /* Ton alert an */
                if (D3_SIP_UnrestrictedData == FALSE) {
			    	D3Info->Progress[0] = 2;
			    	D3Info->Progress[1] = 0x81; /* Private Network */
			    	D3Info->Progress[2] = 0x88; /* Inband Avail */
                }
				/* benutzten Channel nach oben melden */
				if (OldD3_State < 2) {
					D3Info->ChannelInformation[0] = 3;
					D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
					D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
					if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
						D3Info->ChannelInformation[3] = (BYTE)(D3_BCh | 0x80);
					} else {
						if ((unsigned int)BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {
							D3Info->ChannelInformation[3] = (BYTE)(BCh | 0xC0);
						} else {
							D3Info->ChannelInformation[0] = 0;
						}
					}
				}
#if defined(TRACE)
				if (OldD3_State < 2) {
					D3_CAPIParam.FacilityDataArray[0] = (D3_SIP_UnrestrictedData == FALSE) ? 9 : 5;
					D3_CAPIParam.FacilityDataArray[1] = IET_CHANNEL_IDENTIFICATION;
					D3_CAPIParam.FacilityDataArray[2] = 3;
					D3_CAPIParam.FacilityDataArray[3] = D3Info->ChannelInformation[1];
					D3_CAPIParam.FacilityDataArray[4] = D3Info->ChannelInformation[2];
					D3_CAPIParam.FacilityDataArray[5] = D3Info->ChannelInformation[3];
                    if (D3_SIP_UnrestrictedData == FALSE) {
				    	D3_CAPIParam.FacilityDataArray[6] = IET_PROGRESS_INDICATOR;
				    	D3_CAPIParam.FacilityDataArray[7] = 2;
				    	D3_CAPIParam.FacilityDataArray[8] = 0x81; /* Private Network  */
				    	D3_CAPIParam.FacilityDataArray[9] = 0x88; /* Inband Avail */
                    }
				} else {
                    if (D3_SIP_UnrestrictedData == FALSE) {
                        D3_CAPIParam.FacilityDataArray[0] = 4;
                        D3_CAPIParam.FacilityDataArray[1] = IET_PROGRESS_INDICATOR;
                        D3_CAPIParam.FacilityDataArray[2] = 2;
                        D3_CAPIParam.FacilityDataArray[3] = 0x81; /* Private Network  */
                        D3_CAPIParam.FacilityDataArray[4] = 0x88; /* Inband Avail */
                    }
				}
				D3_Send_Alert(); 
#endif
				D3Info->MessageTyp = MT_ALERTING; /* Netztyp!!! */
				CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
			}
		} else if ((D3_State == 6) && (D3_CAPIParam.SendingComplete != 0)) {
			int OldD3_State;
			int BCh;
            D3_SetTransAction(D3_SIP_ConnectedPlci);
			OldD3_State = D3_State;
			BCh = D3_BCh;
            D3_State = 3;
            D3_SetTransAction(plci);
			D3_State = 9;
            if (pD3SIPSetupInfo[plci] != NULL) {
                MEM_SubFree(NULL, pD3SIPSetupInfo[plci]);
                pD3SIPSetupInfo[plci] = NULL;
            }
			D3_SetTimer(D3_ChanId, 120/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_NoUserResponding);
			D3Info = AllocSIPInfo();
			if (D3Info != 0) {
				/* benutzten Channel nach oben melden */
				if (OldD3_State < 2) {
					D3Info->ChannelInformation[0] = 3;
					D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
					D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
					if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
						D3Info->ChannelInformation[3] = (BYTE)(D3_BCh | 0x80);
					} else {
						if ((unsigned int)BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {
							D3Info->ChannelInformation[3] = (BYTE)(BCh | 0xC0);
						} else {
							D3Info->ChannelInformation[0] = 0;
						}
					}
				}
#if defined(TRACE)
				if (OldD3_State < 2) {
					D3_CAPIParam.FacilityDataArray[0] = 5;
					D3_CAPIParam.FacilityDataArray[1] = IET_CHANNEL_IDENTIFICATION;
					D3_CAPIParam.FacilityDataArray[2] = 3;
					D3_CAPIParam.FacilityDataArray[3] = D3Info->ChannelInformation[1];
					D3_CAPIParam.FacilityDataArray[4] = D3Info->ChannelInformation[2];
					D3_CAPIParam.FacilityDataArray[5] = D3Info->ChannelInformation[3];
				}
            	D3_Send_CallSent(); 
#endif
				D3Info->MessageTyp = MT_CALL_PROCEEDING; /* Netztyp!!! */
				CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
			}
		}
		break;

	case NL_INFO_REQ:
#       if defined (DEBUG)
		CA_PRINTF("NL_INFO_REQ\n");
#       endif
		if (D3_SIP_ConnectedPlci == NO_PLCI) {
			LocalReleaseCause = D3_InvalidCR;
#if defined(TRACE)
			D3_Send_Status(LocalReleaseCause);
#endif
			goto SIP_RELEASE_AT_SETUP;
		}
		if (D3_CAPIParam.UserUserData[0] > 0) {
			D3Info = AllocSIPInfo();
			if (D3Info != 0) {
#if defined(TRACE)
				D3_Send_UserInformation();
#endif
				memcpy(D3Info->UserUserData, D3_CAPIParam.UserUserData, sizeof(D3Info->UserUserData));
				CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
			}
		}
		D3Info = pD3SIPSetupInfo[D3_SIP_ConnectedPlci];
		if((D3Info != NULL) && (D3Info->SendingComplete[0] == 0) && ((D3_State == 1) || (D3_State == 2))) {
			int i,j,k;

#if defined(TRACE)
			D3_Send_Info(); 
#endif
			/* SendingComplete nicht einheitlich !!! */
			if (D3_CAPIParam.SendingComplete) D3Info->SendingComplete[0] =  IET_SENDING_COMPLETE;

			i = D3_CAPIParam.KeypadFacility[0];
			if (i > 0) {
				k = D3Info->KeypadFacility[0];
				for (j = 1; i>=j; j++) {
					if (k >= CAP20_KEYPADFACILITY_LEN) {
						D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
						break;
					}
					k++;
					D3Info->KeypadFacility[k] = D3_CAPIParam.KeypadFacility[j];
				}
			    D3Info->KeypadFacility[0] = k;
			}
			i = D3_CAPIParam.CalledPartyNumber[0];
			if (i > 1) {
				k = D3Info->CalledPartyNumber[0];
				if (k <= 1) {
					if (k == 0) {
						D3Info->CalledPartyNumber[1] = D3_CAPIParam.CalledPartyNumber[1];
						k = 1;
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
			}
			if (D3Info->MessageTyp == MT_SETUP_ACKNOWLEDGE) {
				D3Info->MessageTyp = MT_PROGRESS;
				D3_SetTransAction(D3_SIP_ConnectedPlci);
#       		if defined (DEBUG)
				if (D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 NoTone: PLCI: %u\n",D3Data.plci);
#				else
            	D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP));
#       		endif
				D3_SetTransAction(plci);
				D3Info = AllocSIPInfo();
				if (D3Info != 0) { /* Ton aus */
					D3Info->Progress[0] = 2;
					D3Info->Progress[1] = 0x81; /* Private Network */
					D3Info->Progress[2] = 0x81;/*--- 0; ---*/
					D3Info->MessageTyp = MT_PROGRESS; /* Netztyp!!! */
					CAPI_DEnqueue32(NL_INFO_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				}
				D3Info = pD3SIPSetupInfo[D3_SIP_ConnectedPlci];
			}
            if ((D3_CAPIParam.FacilityDataArray[0] > 3) && (D3_CAPIParam.FacilityDataArray[1] == IET_CALLED_PARTY_NUMBER)) {
                if ((D3Info->FacilityDataArray[0] > 3) && (D3Info->FacilityDataArray[1] == IET_CALLED_PARTY_NUMBER)) {
                    j = D3_CAPIParam.FacilityDataArray[2] - 1;
                    k = D3Info->FacilityDataArray[0];
                    if ((k + j) > (int)(sizeof(D3Info->FacilityDataArray) - 1)) {
                        j = (sizeof(D3Info->FacilityDataArray) - 1 - k);
                    }
                    memcpy(&D3Info->FacilityDataArray[k], &D3_CAPIParam.FacilityDataArray[4], j);
                    D3Info->FacilityDataArray[0] = (k + j);
                    D3Info->FacilityDataArray[2] = (k + j - 2);
                } else {
                    memcpy(D3Info->FacilityDataArray, D3_CAPIParam.FacilityDataArray, sizeof(D3Info->FacilityDataArray));
                }
            }
			if ((i > 1) || (D3_CAPIParam.SendingComplete) || (D3_CAPIParam.KeypadFacility[0] > 0)) {
				pD3SIPSetupInfo[D3_SIP_ConnectedPlci] = NULL;
				D3_SetTransAction(D3_SIP_ConnectedPlci);
				goto SIP_TEST_FOR_SENDING_COMPLETE;
			}
		} else {
			int RemoteReleaseCause = CheckFacilityForCause(D3_CAPIParam.FacilityDataArray);
		    if (RemoteReleaseCause != D3_NormalCallClearung) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					D3Info->Cause[0] = 2;
					if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {/* nur NT Seite hat echten Bkanal allociert */
				    	D3Info->Cause[1] = 0x81; /* Private Network serving local user  */
					} else {
						D3Info->Cause[1] = 0x80; /* User */
					}
					D3Info->Cause[2] = (BYTE)0x80 | RemoteReleaseCause;
                    CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
#if defined(TRACE)
					D3_Send_Status(RemoteReleaseCause); 
#endif
				}
		    }
            {
                BYTE *CallinPN = CheckFacilityForCallingPartyNumber(D3_CAPIParam.FacilityDataArray);
                if (CallinPN != NULL) {
                    D3Info = AllocSIPInfo();
                    if (D3Info != 0) {
                        D3Info->FacilityDataArray[0] = CallinPN[0] + 2;
                        D3Info->FacilityDataArray[1] = IET_CALLING_PARTY_NUMBER;
                        memcpy(&(D3Info->FacilityDataArray[2]), CallinPN, CallinPN[0]+1);
                        CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
#if defined(TRACE)
                        D3_Send_Info(); 
#endif
                    }
                }
            }
			if ((D3_CAPIParam.FacilityDataArray[0] > 3) && (D3_CAPIParam.FacilityDataArray[1] == IET_FACILITY)) {
#				if defined (DEBUG)
				CA_PRINTF("Facility Info Element im FacDataArray enthalten\n");
#				endif
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					memcpy(&(D3Info->FacilityDataArray[0]), D3_CAPIParam.FacilityDataArray, sizeof(D3Info->FacilityDataArray));
					CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				}
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					//AOC dekodieren
					SIPD3_HandleFacility(&D3_CAPIParam.FacilityDataArray[3], D3Info);
					if ( (D3Info->ChargingUnits != 0) || (D3Info->ChargingCurrency != 0) || (D3Info->ExtendedCharges != 0) ) {
						CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
#						if defined (DEBUG)
						CA_PRINTF("Gebuehren enthalten\n");
#						endif
					} else {
						/* keine Gebühren in dem Facility kodiert gewesen */
#						if defined (DEBUG)
						CA_PRINTF("*keine* Gebuehren enthalten\n");
#						endif
						MEM_SubFree(NULL, D3Info);
					}
#if defined(TRACE)
				    D3_Send_Info(); 
#endif
                }
			}
			if (D3_CAPIParam.KeypadFacility[0] > 0) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					memcpy(D3Info->KeypadFacility, D3_CAPIParam.KeypadFacility, sizeof(D3Info->KeypadFacility));
					D3Info->FacilityDataArray[0] = D3_CAPIParam.KeypadFacility[0] + 2;
					D3Info->FacilityDataArray[1] = IET_KEYPAD_FACILITY;
					memcpy(&(D3Info->FacilityDataArray[2]), D3_CAPIParam.KeypadFacility, sizeof(D3_CAPIParam.KeypadFacility));
					CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
#if defined(TRACE)
                    D3_CAPIParam.CalledPartyNumber[0] = 0;
                    D3_CAPIParam.FacilityDataArray[0] = 0;
                    D3_Send_Info(); 
#endif
				}
			}
		}
		break;

	case NL_ESTABLISH_RESP:
#       if defined (DEBUG)
		CA_PRINTF("NL_ESTABLISH_RESP\n");
#       endif
		pD3_CAPIParam = &DEFAULTCapiParam; /* NL_ESTABLISH_RESP hat kein CapiParam -> also auch nicht freigeben */
        if (D3_State == 8) { 
            if (D3_SIP_ConnectedPlci == NO_PLCI) {
                LocalReleaseCause = D3_InvalidCR;
#if defined(TRACE)
                D3_Send_Status(LocalReleaseCause);
#endif
                goto SIP_RELEASE_AT_SETUP;
            }
            D3Info = pD3SIPSetupInfo[plci];
            pD3SIPSetupInfo[plci] = NULL;
#if defined(TRACE)
            if (D3Info != 0) {
                memcpy(D3_CAPIParam.LLC, D3Info->LLC, sizeof(D3_CAPIParam.LLC));
                memcpy(D3_CAPIParam.ConnectedPartyNumber, D3Info->ConnectedPartyNumber, sizeof(D3_CAPIParam.ConnectedPartyNumber));
                memcpy(D3_CAPIParam.ConnectedPartySubaddress, D3Info->ConnectedPartySubaddress, sizeof(D3_CAPIParam.ConnectedPartySubaddress));
            }
#endif
SendEstablishToOtherSide:
			Last_UsedCPN_Found[plci] = -1;
#if defined(TRACE)
            D3_Send_Conn(); 
            if (pD3_CAPIParam == &DEFAULTCapiParam) memset (&DEFAULTCapiParam, 0, sizeof(DEFAULTCapiParam));
#endif
            D3_State = 10;
			D3_STOPTIMER(D3_SIP_ConnectedPlci);
			D3_SetTransAction(D3_SIP_ConnectedPlci);
#       	if defined (DEBUG)
			if (D3_BOpen(FALSE) == 0) CA_PRINTF("D3_BOpen2(%d): PLCI: %u\n",D3_BCh,D3Data.plci);
#			else
			D3_BOpen(FALSE);
#       	endif
#if defined(TRACE)
			D3_Send_ConnAck(); 
#endif
            D3_State = 10;
			CAPI_DEnqueue32(NL_ESTABLISH_IND, D3Data.plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
		} else {
            if (pD3SIPSetupInfo[plci] != NULL) {
                MEM_SubFree(NULL, pD3SIPSetupInfo[plci]);
                pD3SIPSetupInfo[plci] = NULL;
            }
        }
		break;

	case DL_EARLYB3_CONF: /*--- kommt nur wenn DL_EARLYB3_REQ nicht geht, weil Appl kein EarlyB3 will ---*/
		break;

	case NL_ACTIVATE_RESP:
#       if defined (DEBUG)
		CA_PRINTF("NL_ACTIVATE_RESP\n");
#       endif

		if (D3_State == 8) {
        	if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
        		if (pD3SIPSetupInfo[plci] != NULL) {
#			        if defined (DEBUG)
					CA_PRINTF("NL_ACTIVATE_RESP NEW LLC Data\n");
#			        endif
            		D3Info = pD3SIPSetupInfo[plci];
					memcpy(D3Info->LLC, D3_CAPIParam.LLC, sizeof(D3Info->LLC));
					memcpy(D3Info->ConnectedPartyNumber, D3_CAPIParam.ConnectedPartyNumber, sizeof(D3Info->ConnectedPartyNumber));
            		memcpy(D3Info->ConnectedPartySubaddress, D3_CAPIParam.ConnectedPartySubaddress, sizeof(D3Info->ConnectedPartySubaddress));
        		}
        	}
			break;
		}
        if ((D3_State != 6) && (D3_State != 7) && (D3_State != 9)) break;

		if (D3_SIP_ConnectedPlci == NO_PLCI) {
			LocalReleaseCause = D3_InvalidCR;
#if defined(TRACE)
			D3_Send_Status(LocalReleaseCause);
#endif
			goto SIP_RELEASE_AT_SETUP;
		}

		Fallback[plci] = FALSE;
		assert(pD3SIPSetupInfo[plci] == NULL);
        if (pD3SIPSetupInfo[plci] != NULL) {
            MEM_SubFree(NULL, pD3SIPSetupInfo[plci]);
            pD3SIPSetupInfo[plci] = NULL;
        }
		D3Info = AllocSIPInfo();
		if (D3Info != 0) {
			memcpy(D3Info->LLC, D3_CAPIParam.LLC, sizeof(D3Info->LLC));
			memcpy(D3Info->ConnectedPartyNumber, D3_CAPIParam.ConnectedPartyNumber, sizeof(D3Info->ConnectedPartyNumber));
            memcpy(D3Info->ConnectedPartySubaddress, D3_CAPIParam.ConnectedPartySubaddress, sizeof(D3Info->ConnectedPartySubaddress));
		}
		if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
			if (Fast_CPN[plci][0] >= (3+1)) {
				if ((Last_UsedCPN_Found[plci] != -1) &&
					(memcmp(&(Last_UsedCPN[Last_UsedCPN_Found[plci]][1]), &(Fast_CPN[plci][1]), Last_UsedCPN[Last_UsedCPN_Found[plci]][0]) == 0)) {
					memcpy(Last_UsedCPN[Last_UsedCPN_Found[plci]], Fast_CPN[plci], (CAP20_ADDRESS_LEN+1));
/*--- printk("override %d len %d (%s)\n", Last_UsedCPN_Found[plci], Fast_CPN[plci][0], &(Fast_CPN[plci][2])); ---*/
                    /*--- Last_UsedCPN_Found[plci] = -1; ---*/
				} else {
					memcpy(Last_UsedCPN[Last_UsedCPN_Count], Fast_CPN[plci], (CAP20_ADDRESS_LEN+1));
/*--- printk("save %d len %d (%s)\n", Last_UsedCPN_Count, Fast_CPN[plci][0], &(Fast_CPN[plci][2])); ---*/
					Last_UsedCPN_Found[plci] = Last_UsedCPN_Count;
					if (Last_UsedCPN_Count >= (SVEN_Fast_CPN-1)) Last_UsedCPN_Count = 0;
					else Last_UsedCPN_Count++;
				}
				Fast_CPN[plci][0] = 0;
			}
            if (D3Info != 0) {
                D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
                pD3SIPSetupInfo[plci] = D3Info;
            }
			if ((D3_State == 6) || (D3_State == 9)) {
				int OldD3_State;
				int BCh;
                D3_SetTransAction(D3_SIP_ConnectedPlci);
				OldD3_State = D3_State;
				BCh = D3_BCh;
                D3_State = 4;
                D3_SetTransAction(plci);
				D3_State = 8;

				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
                    if (D3_SIP_UnrestrictedData == FALSE) {
					    D3Info->Progress[0] = 2;
					    D3Info->Progress[1] = 0x84; /* Public Network serving remote user  */
					    D3Info->Progress[2] = 0x88; /* Inband Avail */
                    }
					/* benutzten Channel nach oben melden */
					if (OldD3_State < 2) {
						D3Info->ChannelInformation[0] = 3;
						D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
						D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
						if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
							D3Info->ChannelInformation[3] = (BYTE)(D3_BCh | 0x80);
						} else {
							if ((unsigned int)BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {
								D3Info->ChannelInformation[3] = (BYTE)(BCh | 0xC0);
							} else {
								D3Info->ChannelInformation[0] = 0;
							}
						}
					}
#if defined(TRACE)
					if (OldD3_State < 2) {
	                	D3_CAPIParam.FacilityDataArray[0] = (D3_SIP_UnrestrictedData == FALSE) ? 9 : 5;
	                	D3_CAPIParam.FacilityDataArray[1] = IET_CHANNEL_IDENTIFICATION;
	                	D3_CAPIParam.FacilityDataArray[2] = 3;
	                	D3_CAPIParam.FacilityDataArray[3] = D3Info->ChannelInformation[1];
	                	D3_CAPIParam.FacilityDataArray[4] = D3Info->ChannelInformation[2];
	                	D3_CAPIParam.FacilityDataArray[5] = D3Info->ChannelInformation[3];
                        if (D3_SIP_UnrestrictedData == FALSE) {
	                    	D3_CAPIParam.FacilityDataArray[6] = IET_PROGRESS_INDICATOR;
	                    	D3_CAPIParam.FacilityDataArray[7] = 2;
	                    	D3_CAPIParam.FacilityDataArray[8] = 0x84; /* Public Network serving remote user */
	                    	D3_CAPIParam.FacilityDataArray[9] = 0x88; /* Inband Avail */
                        }
					} else {
                        if (D3_SIP_UnrestrictedData == FALSE) {
                            D3_CAPIParam.FacilityDataArray[0] = 4;
                            D3_CAPIParam.FacilityDataArray[1] = IET_PROGRESS_INDICATOR;
                            D3_CAPIParam.FacilityDataArray[2] = 2;
                            D3_CAPIParam.FacilityDataArray[3] = 0x84; /* Public Network serving remote user */
                            D3_CAPIParam.FacilityDataArray[4] = 0x88; /* Inband Avail */
                        }
					}
                	D3_Send_Alert(); 
#endif
					D3Info->MessageTyp = MT_ALERTING; /* Netztyp!!! */
					CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
				}
                D3_SetTimer(D3_ChanId, 120/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_NoAnswerFromUser);
			}
		} else { /* Alerttone bei VOIP-Incomming wieder ausschalten */
            D3_SetTransAction(D3_SIP_ConnectedPlci);
#      		if defined (DEBUG)
           	if (D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_B3 AlertTone off PLCI: %u\n",D3Data.plci);
#			else
           	D3_BIncommingEarlyB3((BLK_PROTO_TRANSP - BLK_PROTO_TRANSP));
#      		endif
            D3_SetTransAction(plci);
		}
#      	if defined (DEBUG)
		if (D3_BOpen(FALSE) == 0) CA_PRINTF("D3_BOpen1(%d): PLCI: %u\n",D3_BCh,D3Data.plci);
#		else
		D3_BOpen(FALSE);
#      	endif
		CAPI_DEnqueue32(NL_ESTABLISH_IND, plci, 0, D3_ChanId);
		if (D3_State == 8) {
            D3_SetTransAction(D3_SIP_ConnectedPlci);
            if (D3_SIP_UnrestrictedData == FALSE) {
#               if defined (DEBUG)
                if (D3_BOpen(TRUE) == 0) CA_PRINTF("D3_BOpen(%d): EarlyB3 PLCI: %u\n",D3_BCh,D3Data.plci);
#               else
                D3_BOpen(TRUE);
#               endif
            }
            D3_SetTransAction(plci);
            break;
        }
        D3_State = 8;
        if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) break; /* nur NT Seite hat echten Bkanal allociert */
        goto SendEstablishToOtherSide; 

	case TIMER_IND:
#       if defined (DEBUG)
		CA_PRINTF("TIMER_IND");
#       endif

		pD3_CAPIParam = &DEFAULTCapiParam; /* timer hat kein CapiParam -> also auch nicht freigeben */
		if (D3_SIP_ConnectedPlci == NO_PLCI) {
			LocalReleaseCause = D3_InvalidCR;
#if defined(TRACE)
			D3_Send_Status(LocalReleaseCause);
#endif
			goto SIP_RELEASE_AT_SETUP;
		}

#       if defined(PTY3)
		if((D3_Param2 == D3_FacilityRejected) && (D3_FacRequestPending == FAC_3PTY_BEGIN)) { 
			D3_FacRequestPending = FAC_NOTHING;
			CAPI_DEnqueue32(PTY3_BEGIN_IND, D3_SIP_ConnectedPlci, 0x3604, D3_ChanId); /*--- notImplemented ---*/
			break;
		}
		if((D3_Param2 == D3_FacilityRejected) && (D3_FacRequestPending == FAC_3PTY_END)) { 
			D3_FacRequestPending = FAC_NOTHING;
			CAPI_DEnqueue32(PTY3_END_IND, D3_SIP_ConnectedPlci, 0x3303, D3_ChanId); /*--- Timeout ---*/
			break;
		}
#       endif
		if(D3_Param2 == D3_AddressIncomplete) {
			D3Info = pD3SIPSetupInfo[D3_SIP_ConnectedPlci];
		    if ((D3Info != NULL) && (D3Info->SendingComplete[0] == 0) && ((D3_State == 1) || (D3_State == 2)) &&
		        ((D3Info->CalledPartyNumber[0] >= (3 + 1)) || /* midestens 3 Stellen */
		         (D3Info->KeypadFacility[0] > 0))) {
				D3_SetTransAction(D3_SIP_ConnectedPlci);
				pD3SIPSetupInfo[D3Data.plci] = NULL;
				D3Info->SendingComplete[0] = IET_SENDING_COMPLETE;
				goto SIP_TEST_FOR_SENDING_COMPLETE;
			}
		}
		RemoteReleaseCause = D3_Param2;
		LocalReleaseCause = D3_Param2;
		goto SIP_RELEASE;

    case NL_DEACTIVATE_REQ: /* Anwendung Released */
#       if defined (DEBUG)
		CA_PRINTF("NL_DEACTIVATE_REQ\n");
#       endif
		pD3_CAPIParam = &DEFAULTCapiParam; /* NL_DEACTIVATE_REQ hat kein CapiParam -> also auch nicht freigeben */
		RemoteReleaseCause = D3_NormalCallClearung;
		LocalReleaseCause = 0;
		goto SIP_RELEASE;

	case NL_RELEASE_REQ:
#       if defined (DEBUG)
		CA_PRINTF("NL_RELEASE_REQ\n");
#       endif
		switch (D3_CAPIParam.RejCause) {
		case (0x80 | D3_AddressIncomplete):
		case rj_IgnoreCall:
            if ((D3_State != 6) || (pD3SIPSetupInfo[plci] == NULL)) {
                if (D3_CAPIParam.RejCause != rj_IgnoreCall) {
                    RemoteReleaseCause = D3_AddressIncomplete;
                    break;
                }
            } else {
				int i;
				i = pD3SIPSetupInfo[plci]->CalledPartyNumber[0];
				if ((i <= 1) && (pD3SIPSetupInfo[plci]->SendingComplete[0] == 0) &&
					(pD3SIPSetupInfo[plci]->KeypadFacility[0] == 0) && (D3_SIP_ConnectedPlci != NO_PLCI) &&
					((D3_GetTransAction(D3_SIP_ConnectedPlci))->State < 2)) {
					int BCh;
					unsigned int sipindex = maxSIPAccounts;
					pD3SIPSetupInfo[plci]->MessageTyp = MT_SETUP_ACKNOWLEDGE; /* Netztyp!!! */
                    if ((pD3SIPSetupInfo[plci]->CallingPartyNumber[0] > 2) &&
                        (pD3SIPSetupInfo[plci]->CallingPartyNumber[3] >= '0') && (pD3SIPSetupInfo[plci]->CallingPartyNumber[3] < '9')) {
                        sipindex = (unsigned int)(pD3SIPSetupInfo[plci]->CallingPartyNumber[3] - '0');
                        if ((pD3SIPSetupInfo[plci]->CallingPartyNumber[0] > 3) &&
                            (pD3SIPSetupInfo[plci]->CallingPartyNumber[4] >= '0') && (pD3SIPSetupInfo[plci]->CallingPartyNumber[4] < '9')) {
                            sipindex = (unsigned int)((sipindex * 10) + (pD3SIPSetupInfo[plci]->CallingPartyNumber[4] - '0'));
                        }
                    }
					if ((sipindex < maxSIPAccounts) && ((SIP_MWI[sipindex] > 0) || (SIP_CF[sipindex] > 0))) {
#       				if defined (DEBUG)
						if (D3_BIncommingEarlyB3((BLK_PROTO_SPECDIALTONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 SpecDialingTone: PLCI: %u\n",D3Data.plci);
#						else
						D3_BIncommingEarlyB3((BLK_PROTO_SPECDIALTONE - BLK_PROTO_TRANSP));
#       				endif
					} else
					{
#       				if defined (DEBUG)
						if (D3_BIncommingEarlyB3((BLK_PROTO_DIALTONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 DialingTone: PLCI: %u\n",D3Data.plci);
#						else
						D3_BIncommingEarlyB3((BLK_PROTO_DIALTONE - BLK_PROTO_TRANSP));
#       				endif
					}
					D3_SetTimer(D3_ChanId, 30/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_REASON_LAYER3);
#if defined(TRACE)
                    if (D3_SIP_UnrestrictedData == FALSE) {
                        D3_CAPIParam.FacilityDataArray[0] = 4;
                        D3_CAPIParam.FacilityDataArray[1] = IET_PROGRESS_INDICATOR;
                        D3_CAPIParam.FacilityDataArray[2] = 2;
                        D3_CAPIParam.FacilityDataArray[3] = 0x82; /* Public Network serving local User */
                        D3_CAPIParam.FacilityDataArray[4] = 0x88; /* Inband Avail */
                    }
                    D3_Send_SetupAck(); 
#endif
                    D3_SetTransAction(D3_SIP_ConnectedPlci);
                    D3_State = 2;
					BCh = D3_BCh;
                    D3_SetTransAction(plci);
					D3Info = AllocSIPInfo();
					if (D3Info != 0) { /* Ton an */
                        if (D3_SIP_UnrestrictedData == FALSE) {
					    	D3Info->Progress[0] = 2;
					    	D3Info->Progress[1] = 0x82; /* Public Network serving local User */
					    	D3Info->Progress[2] = 0x88; /* Inband Avail */
                        }
						/* benutzten Channel nach oben melden */
						D3Info->ChannelInformation[0] = 3;
						D3Info->ChannelInformation[1] = (BYTE) (0xA9); /* other interface, BChan indicatet in following octets */
						D3Info->ChannelInformation[2] = (BYTE) (0x83); /* B-Channel Units */
						if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
							D3Info->ChannelInformation[3] = (BYTE)(D3_BCh | 0x80);
						} else {
							if ((unsigned int)BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) {
								D3Info->ChannelInformation[3] = (BYTE)(BCh | 0xC0);
							} else {
								D3Info->ChannelInformation[0] = 0;
							}
						}
						D3Info->MessageTyp = MT_SETUP_ACKNOWLEDGE; /* Netztyp!!! */
						CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
					}
				} else if (D3_CAPIParam.RejCause != rj_IgnoreCall) {
					RemoteReleaseCause = D3_AddressIncomplete;
					break;
				}
			}
			D3_STOPTIMER(plci);
			CAPI_DEnqueue32(NL_RELEASE_IND, plci, 0, D3_ChanId);
			FreeCAPIParams();
			return TRUE;
		case rj_NormalCallClearing:
			if((pD3SIPSetupInfo[plci] != NULL) && (pD3SIPSetupInfo[plci]->CalledPartyNumber[0] <= 1) &&
			   (pD3SIPSetupInfo[plci]->KeypadFacility[0] == 0) && (pD3SIPSetupInfo[plci]->SendingComplete[0] == 0) &&
			   (D3_SIP_ConnectedPlci != NO_PLCI)) {
				RemoteReleaseCause = D3_ResourceUnavail;
			} else {
				RemoteReleaseCause = CheckFacilityForCause(D3_CAPIParam.FacilityDataArray);
			}
			break;
		case rj_UserBusy:
			RemoteReleaseCause = D3_ChannelBusy;
			break;
		case rj_ChannelNotAvailable:
			RemoteReleaseCause = D3_NoChannelAvail;
			break;
		case rj_FacilityRejected:
			RemoteReleaseCause = D3_FacilityRejected;
			break;
		case rj_ChannelUnacceptable:
			RemoteReleaseCause = D3_ChannelUnacceptable;
			break;
		case rj_IncompatibleDestination:
			RemoteReleaseCause = D3_IncompatibleDestination;
			break;
		case rj_DestinationOutOfOrder:
			RemoteReleaseCause = D3_DestinationOutOfOrder;
			break;
		case rj_CallControlSupervision:
			RemoteReleaseCause = D3_NormalCallClearung;
			break;
		default:
			/* 0x34xx causes */
			RemoteReleaseCause = (D3_CAPIParam.RejCause & 0x7f);
			break;
		}
		if (((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) && /* nur NT Seite hat echten Bkanal allociert */
			((pD3SIPSetupInfo[plci] == NULL) || 
			 (pD3SIPSetupInfo[plci]->MessageTyp != MT_SETUP))) {
			switch (RemoteReleaseCause) {
				case D3_InvalidMessageUnspec:
				case D3_AddressIncomplete:
				case D3_UnallocatedNumber:
				case D3_MandatoryMissing:
				case D3_WElementError:
				case D3_ElementCoding:
				case D3_TemporaryFailure: /* extra wegen Sipgate bei 030123 */
				case D3_CallReject: /* extra wegen Sipgate 603 bei 03039 */
					if ((Last_UsedCPN_Found[plci] >= 0) &&
						(Last_UsedCPN_Found[plci] < SVEN_Fast_CPN)) {
						Last_UsedCPN[Last_UsedCPN_Found[plci]][0] = 0;
					}
					break;
				default:
					break;
			}
			if ((D3_LastCause == 0) && (D3_State > 2) && (D3_State <= 10)) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					D3_AuxState = 0;
					switch (RemoteReleaseCause) {
					case D3_NoRouteToSpecNetwork:		/*--- 0x3482: ---*/ /*--- "no route to spec. net" ---*/
					case D3_NoRouteToDestination:		/*--- 0x3483: ---*/ /*--- "no route to dest." ---*/
					case D3_NoChannelAvail:				/*--- 0x34A2: ---*/ /*--- "No circuit / channel available" ---*/
					case D3_NetworkOutOfOrder:			/*--- 0x34A6: ---*/ /*--- "Network out of order" ---*/
					case D3_TemporaryFailure:			/*--- 0x34A9: ---*/ /*--- "Temporary failure" ---*/
					case D3_SwitchingEquipment:			/*--- 0x34AA: ---*/ /*--- "Switching equipment congestion" ---*/
					case D3_AccessInformationDiscard:	/*--- 0x34AB: ---*/ /*--- "Access information discarded" ---*/
					case D3_RequestedChannelNotAvail:	/*--- 0x34AC: ---*/ /*--- "Requested circuit / channel not available" ---*/
					case D3_ResourceUnavail:			/*--- 0x34AF: ---*/ /*--- "Resources unavailable, unspecified" ---*/
						  /*----- interworking -----*/
					case D3_InterworkingUnspecified:	/*--- 0x34FF: ---*/ /*--- "Interworking, unspecified" ---*/
						 /*----- normal event -----*/
					case D3_NormalUnspecified:			/*--- 0x349F: ---*/ /*--- "Normal, unspecified" ---*/
						break;
					default:
						Fallback[plci] = FALSE;
						break;
					}

                    /*--- B1_Enqueue32(PH_DEAKT_REQ, 0, 0, D3_BCh); ---*/ /* Hack sonst geht kein Busyton */

                    if (D3_SIP_UnrestrictedData == FALSE) {
                        if (Fallback[plci] == FALSE) {
                            switch (RemoteReleaseCause) {
                            case D3_UnallocatedNumber:       /* 404 410 604*/ /*--- 0x3481: ---*/ /* unallocated nr. */
                            case D3_NoRouteToSpecNetwork:    /* 502 */ /*--- 0x3482: ---*/ /*--- "no route to spec. net" ---*/
                                  /*----- interworking -----*/
                            case D3_InterworkingUnspecified: /* 500 */ /*--- 0x34FF: ---*/ /*--- "Interworking, unspecified" ---*/
#                               if defined (DEBUG)
                                if (D3_BIncommingEarlyB3((BLK_PROTO_SITONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 SITTone: PLCI: %u\n",D3Data.plci);
#                               else
                                D3_BIncommingEarlyB3((BLK_PROTO_SITONE - BLK_PROTO_TRANSP));
#                               endif
                                break;
                            case D3_ChannelBusy:             /* 486 */ /*--- 0x3491: ---*/ /*--- User busy ---*/
                            case D3_NoChannelAvail:          /* 600 */ /*--- 0x34A2: ---*/ /*--- No channel available ---*/
#                               if defined (DEBUG)
                                if (D3_BIncommingEarlyB3((BLK_PROTO_BUSY_TONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 BusyTone: PLCI: %u\n",D3Data.plci);
#                               else
                                D3_BIncommingEarlyB3((BLK_PROTO_BUSY_TONE - BLK_PROTO_TRANSP));
#                               endif
                                break;
                            default:
#                               if defined (DEBUG)
                                if (D3_BIncommingEarlyB3((BLK_PROTO_FAST_BUSY_TONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 FastBusyTone: PLCI: %u\n",D3Data.plci);
#                               else
                                D3_BIncommingEarlyB3((BLK_PROTO_FAST_BUSY_TONE - BLK_PROTO_TRANSP));
#                               endif
                                break;
                            }
                        } else {
#       				    if defined (DEBUG)
                            if (D3_BIncommingEarlyB3((BLK_PROTO_FALLBACK_BUSY_TONE - BLK_PROTO_TRANSP)) == 0) CA_PRINTF("D3_BIncommingEarlyB3 Fallback BusyTone: PLCI: %u\n",D3Data.plci);
#						    else
                            D3_BIncommingEarlyB3((BLK_PROTO_FALLBACK_BUSY_TONE - BLK_PROTO_TRANSP));
#       				    endif
                        }
                    }
					D3_LastCause = RemoteReleaseCause;
					D3Info->MessageTyp = MT_DISCONNECT;
					D3Info->Cause[0] = 2;
					D3Info->Cause[2] = (BYTE)0x80 | D3_LastCause;
					if ((D3_CAPIParam.FacilityDataArray[0] >= 5) && (D3_CAPIParam.FacilityDataArray[1] == 0x08) &&
						(D3_CAPIParam.FacilityDataArray[2] >= 3) && ((D3_CAPIParam.FacilityDataArray[3] & 0xE0) == 0xE0)) {
				    	D3Info->Cause[1] = 0x84; /* Public Network serving remote user  */
					} else {
						D3Info->Cause[1] = 0x82; /* Public Network serving local User */
					}
                    if (D3_SIP_UnrestrictedData == FALSE) {
                        D3Info->Progress[0] = 2;
                        D3Info->Progress[2] = 0x88; /* Inband Avail */
                        D3Info->Progress[1] = D3Info->Cause[1];
                    }
#       			if defined (DEBUG)
					CA_PRINTF("Disc Cause %d nach oben!\n", D3_LastCause);
#       			endif
					CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
                    D3_SetTimer(D3_ChanId, 30/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_LastCause );
                    D3_SetTransAction(D3_SIP_ConnectedPlci);
                    D3_State = 12; 
                    if (D3_SIP_UnrestrictedData == FALSE) {
#                       if defined (DEBUG)
                        if (D3_BOpen(TRUE) == 0) CA_PRINTF("D3_BOpen(%d): EarlyB3 PLCI: %u\n",D3_BCh,D3Data.plci);
#                       else
                        D3_BOpen(TRUE);
#                       endif
                    }
                    D3_SetTransAction(plci);
                    D3_State = 11; 
					D3Info = AllocSIPInfo();
					if (D3Info != 0) {
						if (D3_LastCause > 0xff) {
							D3Info->ReleaseReason = D3_LastCause;
						} else {
							D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
							D3Info->ReleaseCause = 0x80 | D3_LastCause;
						}
#if defined(TRACE)
                        if (D3_SIP_UnrestrictedData == FALSE) {
					    	if (D3_CAPIParam.FacilityDataArray[0] == 0) {
					    		D3_CAPIParam.FacilityDataArray[0] = 4;
					    		D3_CAPIParam.FacilityDataArray[1] = IET_PROGRESS_INDICATOR;
					    		D3_CAPIParam.FacilityDataArray[2] = 2;
					    		D3_CAPIParam.FacilityDataArray[3] = 0x82; /* Public Network serving local User */
					    		D3_CAPIParam.FacilityDataArray[4] = 0x88; /* Inband Avail */
					    	} else {
					    		int i;
					    		i = D3_CAPIParam.FacilityDataArray[0];
					    		D3_CAPIParam.FacilityDataArray[0] += 4;
					    		D3_CAPIParam.FacilityDataArray[i + 1] = IET_PROGRESS_INDICATOR;
					    		D3_CAPIParam.FacilityDataArray[i + 2] = 2;
					    		D3_CAPIParam.FacilityDataArray[i + 3] = 0x84; /* Public Network serving remote user  */
					    		D3_CAPIParam.FacilityDataArray[i + 4] = 0x88; /* Inband Avail */
					    	}
                        }
                        D3_Send_Disc(D3_LastCause);
#endif
						D3Info->EarlyB3 = 1; /* wenn Appl/cap_d schikt NL_RELEASE_REQ */
						CAPI_DEnqueue32(NL_RELEASE_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
						FreeCAPIParams();
            			return TRUE;
					}
				}
			}
		} else if ((pD3SIPSetupInfo[plci] == NULL) || (pD3SIPSetupInfo[plci]->MessageTyp != MT_SETUP)) {
			if ((D3_LastCause == 0) && (D3_State > 2) && (D3_State <= 10)) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					D3_AuxState = 0;
					D3_LastCause = RemoteReleaseCause;
					D3Info->MessageTyp = MT_DISCONNECT;
					D3Info->Cause[0] = 2;
					D3Info->Cause[2] = (BYTE)0x80 | D3_LastCause;
					D3Info->Cause[1] = 0x80; /* User */
#       			if defined (DEBUG)
					CA_PRINTF("Disc Cause %d nach oben!\n", D3_LastCause);
#       			endif
					CAPI_DEnqueue32(NL_INFO_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
                    D3_SetTimer(D3_ChanId, 5/* TimerValue*/, 1/*Wiederholungen*/, (BYTE)D3_SIP_ConnectedPlci, D3_LastCause );
                    /* 5s muessen reichen um ggf. Gebuehren zu empfangen */
                    D3_SetTransAction(D3_SIP_ConnectedPlci);
                    D3_State = 12; 
                    D3_SetTransAction(plci);
                    D3_State = 11; 
					D3Info = AllocSIPInfo();
					if (D3Info != 0) {
						if (D3_LastCause > 0xff) {
							D3Info->ReleaseReason = D3_LastCause;
						} else {
							D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
							D3Info->ReleaseCause = 0x80 | D3_LastCause;
						}
#if defined(TRACE)
                        D3_Send_Disc(D3_LastCause);
#endif
						D3Info->EarlyB3 = 1; /* wenn Appl/cap_d schikt NL_RELEASE_REQ */
						CAPI_DEnqueue32(NL_RELEASE_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
						FreeCAPIParams();
            			return TRUE;
					}
				}
			}
		}
		LocalReleaseCause = RemoteReleaseCause;
SIP_RELEASE:
		D3_SetTransAction(plci);
#if defined(TRACE)
		if ((D3_State > 1) && (D3_State <= 10)) {
			D3_State = 11; 
        	D3_Send_Disc(RemoteReleaseCause);
		} else if (D3_State == 12) {
			D3_State = 19; 
            D3_Send_Rel(LocalReleaseCause, 0);
		}
#endif
		if (D3_SIP_ConnectedPlci != NO_PLCI) {
			if (RemoteReleaseCause) {
				D3Info = AllocSIPInfo();
				if (D3Info != 0) {
					D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
					D3Info->ReleaseCause = 0x80 | RemoteReleaseCause;
				}
			} else {
				D3Info = 0;
			}

			D3_STOPTIMER(D3_SIP_ConnectedPlci);
			CAPI_DEnqueue32(NL_RELEASE_IND, D3_SIP_ConnectedPlci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
			if (pD3SIPSetupInfo[D3_SIP_ConnectedPlci] != NULL) {
				MEM_SubFree(NULL, pD3SIPSetupInfo[D3_SIP_ConnectedPlci]);
				pD3SIPSetupInfo[D3_SIP_ConnectedPlci] = NULL;
			}
			D3_SetTransAction(D3_SIP_ConnectedPlci);
#if defined(TRACE)
			if (D3_State != 11) {
				D3_State = 19; 
            	D3_Send_Rel(RemoteReleaseCause, 0);
			} else {
        		D3_Send_RelAck(LocalReleaseCause);
			}
#endif
			D3_AuxState = 0;
			D3_State = 0;
			D3_CRFree();
		}
SIP_RELEASE_AT_SETUP:
        D3_SetTransAction(plci);
#if defined(TRACE)
		if (D3_State != 19) {
        	D3_Send_RelAck(LocalReleaseCause);
		}
#endif

		if (LocalReleaseCause) {
			D3Info = AllocSIPInfo();
			if (D3Info != 0) {
				if (LocalReleaseCause > 0xff) {
					D3Info->ReleaseReason = LocalReleaseCause;
				} else {
					D3Info->ReleaseReason = D3_REASON_DISCONNECTFROMNETWORK;
					D3Info->ReleaseCause = 0x80 | LocalReleaseCause;
				}
			}
		} else {
			D3Info = 0;
		}
		D3_STOPTIMER(plci);
		CAPI_DEnqueue32(NL_RELEASE_IND, plci, QUEUE_Ptr2Param(D3Info), D3_ChanId);
		if (pD3SIPSetupInfo[plci] != NULL) {
			MEM_SubFree(NULL, pD3SIPSetupInfo[plci]);
			pD3SIPSetupInfo[plci] = NULL;
		}
		D3_AuxState = 0;
		D3_State = 0;
		D3_CRFree();
		break;

	default:
#       if defined (DEBUG)
		CA_PRINTF("CheckForSip: nicht behandelte Nachricht mit SIP-Kennung !\n");
#       endif
		/* auch nix freigeben, wir kennen ja nix! */
		pD3_CAPIParam = &DEFAULTCapiParam;
		return TRUE;
	}
	/* Alle anderen Nachrichten ignorieren und verwerfen */

	if (pD3_CAPIParam != &DEFAULTCapiParam)
		FreeCAPIParams();
	return TRUE;
}

#endif /* #if defined(SIP) */




/*---------------------------------------------------------------------------*\
 Abgespeckter Facilityhandler nur für Gebühren
\*---------------------------------------------------------------------------*/
static unsigned SIPD3_HandleFacility(BYTE *Facility, D3_INFO *pD3Info)
{
    int                     InvokeID;
    int                     LinkedID;
    unsigned                OperationValue;
    BYTE                    *Component;
    BYTE                    *p;
    BYTE                    *pEnde;

#	if defined(DEBUG)
	CA_PRINTF("SIPD3_HandleFacility\n");
#	endif

    if ((*Facility & 0x1f) != 0x11) {  /* Remote Operations Protocol ? */
#       if defined(DEBUG)
        CA_PRINTF ("No Remote Operations Protocol !");
#       endif
        return 0;
    }
    Component = Facility + 1;
    pEnde = ASN1_Next(Component);
    if (pEnde == 0) return 0;
    switch (*Component) {
/*--------------------------------------------------------------------------*/
    case 0xa1:  /* Invoke */
#       if defined(DEBUG)
        CA_PRINTF("(receive) Invoke Component   ");
#       endif
        p = ASN1_Value(Component);
        if (p == 0) return 0;
        InvokeID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#       if defined(DEBUG)
        CA_PRINTF("Invoke ID %d\n", InvokeID);
#       endif
        p = ASN1_Next(p);
        if (p == 0) return 0;
        if ((*p) == (ASN1_CONTEXTSPECIFIC | 0)) {
            /* LinkedID vorhanden */
            LinkedID = (int)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
#           if defined(DEBUG)
            CA_PRINTF("LinkedID 0x%04x  %d\n", LinkedID, LinkedID);
#           endif
            p = ASN1_Next(p);
            if (p == 0) return 0;
        }
		if (*p != ASN1_INTEGER) {
			/* Operation ist nicht als Integer definiert, vermutlich ein Object Identifier */
			/* damit keine Gebühren -> raus */
			return 0;
		}
        OperationValue = (unsigned)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));

		p = ASN1_Next(p);
        if (p == 0) return 0;

        switch (OperationValue) {
        case 33:
        case 34:
        case 35:
        case 36:
            return AOC_HandleInv(OperationValue, p, pEnde, pD3Info);
            break;
		default:
			break;
        }
        break;

/*--------------------------------------------------------------------------*/
    default:
#       if !defined(NDEBUG)
        CA_PRINTF("kein Invoke Component");
#       endif
        return 0;
    }
    return 0;
}
