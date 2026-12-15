
#include <assert.h>
#include "basetype.h"
#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_scan.h"
#include "d3n_bchannel.h"
#include "d3n_cause.h"
#include "d3n_ressource.h"
#include "d3n_capiinterface.h"
#include "d3n_interface.h"

#include "capi20.h"
#include "manufx.h"

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_BCHANNEL, a, b)
#define    TRC_TONE(a,b)    D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_TONE, a, b)

/*---------------------------------------------------------------------------*\
 * Initialisierungen die nicht fehlschlagen können
\*---------------------------------------------------------------------------*/
void D3N_BChannelInit(void) {}
/*---------------------------------------------------------------------------*\
 * Initialisierungen mit Funktionen die Fehler liefern können
\*---------------------------------------------------------------------------*/
unsigned D3N_BChannelInit_phase2(void) {return 0;}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_BChannelExit(void) {}


/*---------------------------------------------------------------------------*\
  ETSI Kodierung für CHI ist B1 = 1; B2 = 2
\*---------------------------------------------------------------------------*/
unsigned GetCHIFromBChan(unsigned BChan)
{
    return ++BChan;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned GetBChanFromCHI(unsigned CHIchan)
{
    return --CHIchan;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_BChannelGetCallHandle(BChannelData_t *BChanData)
{
    return BChanData->CallHandle;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_BChannelSetD2handle(BChannelData_t *BChanData, unsigned d2handle)
{
    BChanData->d2handle = d2handle;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ResetChannel(BChannelData_t *BChanData)
{   
    unsigned BChan = BChanData->BChan;
    
    memset(BChanData, 0, sizeof(BChannelData_t));
    BChanData->d2handle = INVALID_D2N_HANDLE;
    BChanData->BChan = BChan;
}

#if !defined(NDEBUG)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ShowChannels(D3N_ControllerData_t *cd)
{
    unsigned BChan;
    char CallID[IE_CALL_ID_LEN];
           
    if (cd == NULL) return;
    TRC(DL_TRC, ("ShowChannels: Controller(%u)\n", cd->ControllerNumber) ); 
    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
        switch (cd->BChannelArray[BChan].State) {
        case D3N_BCS_reserved:
            TRC(DL_TRC, ("B-Kanal[%u]: State(%s) d2handle(%u)\n", BChan,
                        Name_D3N_BChannelState_t_(cd->BChannelArray[BChan].State), 
                        cd->BChannelArray[BChan].d2handle) );
            break;
        case D3N_BCS_suspended:
            CallID[0] = 0;
            if (cd->BChannelArray[BChan].CallIdentityInUse) {
                memcpy(CallID, &cd->BChannelArray[BChan].CallIdentity[1], 
                        cd->BChannelArray[BChan].CallIdentity[0]);
                CallID[cd->BChannelArray[BChan].CallIdentity[0]] = 0;
            }
            TRC(DL_TRC, ("B-Kanal[%u]: State(%s) CallHandle(%u) CallIdentity(%u, '%s')\n", BChan,
                        Name_D3N_BChannelState_t_(cd->BChannelArray[BChan].State), 
                        cd->BChannelArray[BChan].CallHandle,
                        cd->BChannelArray[BChan].CallIdentityInUse, CallID) );
            break;
        case D3N_BCS_in_use:
            TRC(DL_TRC, ("B-Kanal[%u]: State(%s) CallHandle(%u) d2handle(%u)\n", BChan,
                        Name_D3N_BChannelState_t_(cd->BChannelArray[BChan].State), 
                        cd->BChannelArray[BChan].CallHandle,
                        cd->BChannelArray[BChan].d2handle) );
            break;
        case D3N_BCS_free:
        default:
            TRC(DL_TRC, ("B-Kanal[%u]: State(%s)\n", BChan,
                        Name_D3N_BChannelState_t_(cd->BChannelArray[BChan].State)) );
            break;
        }
    }
}
#endif

/*---------------------------------------------------------------------------*\
 TODO: richtige Causes vergeben
\*---------------------------------------------------------------------------*/
unsigned IsChannelOK(D3N_CallData_t *Call, D2_HANDLE d2handle, BYTE *CHI, unsigned *Cause, unsigned ForceBChannelAlloc)
{
    BChannelData_t *BChanData;
    unsigned BChan;
    D3N_ChannelUsage_t ChannelUsage;
    unsigned Result;

#if !defined(NDEBUG)
    if (CHI == 0) {
        TRC(DL_TRC, ("IsChannelOK: CR(0x%02x) CallHandle(%u) CHI(NULL)\n", Call->cr, Call->CallHandle) );
    } else {
        TRC(DL_TRC, ("IsChannelOK: CR(0x%02x) CallHandle(%u) CHI(%02x %02x %02x)\n", Call->cr, Call->CallHandle, CHI[0],CHI[1],CHI[2]) );
    }
#endif
    assert(Cause != 0);

#if !defined(NDEBUG)
    ShowChannels(Call->ControllerData);
#endif
    *Cause = 0;
    BChanData = NULL;
    if ( (CHI == 0) || (CHI[0] == 0) ) {
        if (ForceBChannelAlloc) {
        	if (Call->ChannelUsage == D3N_UseNoChannel) goto SELECT_BCHANNEL;
			/* SVENT: beim Setup zum Endgeraet, kann der B-Kanal mehrfach benutzt werden und wird erst beim Annehmen exclusiv belegt */
			if ((Call->ChannelUsage == D3N_UseBChannel) &&
				(Call->BChanData != NULL)) {
				BChanData = Call->BChanData;
        		if ((BChanData->State == D3N_BCS_in_use_setup_to_user) || 
        			(BChanData->State == D3N_BCS_free)) {
					BChanData->State = D3N_BCS_in_use;
					BChanData->CallHandle = Call->CallHandle;
					BChanData->d2handle = d2handle;
				} else if (BChanData->CallHandle != Call->CallHandle) {
                	*Cause = D3_NoChannelAvailable;
					Call->ChannelUsage = D3N_UseNoChannel;
					Call->BChanData = NULL;
					/* da hat wohl wer anderes den Kanal bekommen*/
					return 0;
				}
			}
		}

        return 1; /* nichts angegeben heißt Vorgabe akzeptiert */
    }
    ChannelUsage = ExtractChannelUsage(CHI);

    switch (ChannelUsage) {
    case D3N_UseDChannel:
        if (ChannelUsage != Call->ChannelUsage)
            return 0;
        return 1;

    case D3N_UseNoChannel:
        if (ChannelUsage != Call->ChannelUsage)
            return 0;
        if (ForceBChannelAlloc)
            goto SELECT_BCHANNEL;

        return 1;

    case D3N_UseBChannel:
        if (Call->ChannelUsage == D3N_UseNoChannel)
            goto SELECT_BCHANNEL;
        
        BChan = GetBChanFromCHI(IE_CHI_Channel(CHI));
        if ((BChan == Call->BChanData->BChan) && (ChannelUsage == Call->ChannelUsage)) {
			/* SVENT: beim Setup zum Endgeraet, kann der B-Kanal mehrfach benutzt werden und wird erst beim Annehmen exclusiv belegt */
        	if (ForceBChannelAlloc) {
        		if ((Call->BChanData->State == D3N_BCS_in_use_setup_to_user) || 
        			(Call->BChanData->State == D3N_BCS_free)) {
					Call->BChanData->State = D3N_BCS_in_use;
					Call->BChanData->CallHandle = Call->CallHandle;
					Call->BChanData->d2handle = d2handle;
				} else if (Call->ControllerData->BChannelArray[BChan].CallHandle != Call->CallHandle) {
                	*Cause = D3_NoChannelAvailable;
					Call->ChannelUsage = D3N_UseNoChannel;
					Call->BChanData = NULL;
					/* da hat wohl wer anderes den Kanal bekommen*/
					return 0;
				}
			}
            return 1;
		}
        /* Netzwerk Vorgabe gilt ! */
        return 0;

    case D3N_UseAnyChannel:
        if (Call->ChannelUsage == D3N_UseNoChannel)
            goto SELECT_BCHANNEL;

        /* AnyChannel kann nicht vorher eingestellt gewesen sein, dann wäre schon ein Kanal vergeben worden */
        return 0;

    default:
        assert(!"unbekannte ChannelUsage");
    }
    return 0;

SELECT_BCHANNEL:
    /* es war noch kein Kanal zugeordnet, dann versuchen wir jetzt einen zu belegen */
    Result = SelectBChannel(Call->ControllerData, d2handle, Call->CallHandle, CHI, &Call->BChanData, 
                                   &Call->ChannelUsage, D3N_UserToNetwork, (BYTE)-1, Cause);
    if (Result == 0)
        SendBChannelInfo(Call->CallHandle, Call->BChanData, Call->ChannelUsage);

    return Result == 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ReservedChannelExist(D3N_ControllerData_t *cd, D2_HANDLE d2handle, unsigned *ReservedChannel)
{
    unsigned BChan;

    assert(ReservedChannel != 0);
    if (d2handle == INVALID_D2N_HANDLE) return 0;
    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
        if ((cd->BChannelArray[BChan].State == D3N_BCS_reserved) &&
            (cd->BChannelArray[BChan].d2handle == d2handle)) 
        {
            *ReservedChannel = BChan;
            TRC(DL_TRC, ("ReservedChannelExist: reservierten Kanal(%u) für d2handle(%u) gefunden\n", BChan, d2handle) );
            return 1;
        }
    }
    *ReservedChannel = D3N_NO_BCHAN;
    TRC(DL_TRC, ("ReservedChannelExist: keinen reservierten Kanal für d2handle(%u) gefunden\n", d2handle) );
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned FindFreeChannel(D3N_ControllerData_t *cd)
{
    unsigned BChan;

    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++)
        if (cd->BChannelArray[BChan].State == D3N_BCS_free)
            return BChan;

    return D3N_NO_BCHAN;
}
/*---------------------------------------------------------------------------*\
  liefert bei Ablehnung einen passenden Cause zurück
\*---------------------------------------------------------------------------*/
unsigned SelectBChannel(D3N_ControllerData_t *cd,D2_HANDLE d2handle, 
                        unsigned CallHandle, BYTE *CHI, 
                        BChannelData_t **SelectedBChanData, D3N_ChannelUsage_t *Usage, 
                        D3N_Direction_t Direction, BYTE CALLING_SETUP_ID,
                        unsigned *Cause)
{
    unsigned BChan, ReservedChannel;
    D3N_ChannelUsage_t ChannelUsage;

#if !defined(NDEBUG)
    if (CHI == 0) {
        TRC(DL_TRC, ("SelectBChannel: CallHandle(%u) CHI(NULL)\n", CallHandle) );
    } else {
        TRC(DL_TRC, ("SelectBChannel: CallHandle(%u) CHI(%02x %02x %02x)\n", CallHandle, CHI[0],CHI[1],CHI[2]) );
    }
    ShowChannels(cd);
#endif
    assert(Cause != 0);

    *Cause = 0;
    BChan = D3N_NO_BCHAN;
    if ( (CHI == 0) || (CHI[0] == 0) )
        ChannelUsage = D3N_UseAnyChannel;
    else
        ChannelUsage = ExtractChannelUsage(CHI);

    TRC(DL_TRC, ("SelectBChannel: Usage in(%s)\n", Name_D3N_ChannelUsage_t_(ChannelUsage)) );
    switch (ChannelUsage) {
    case D3N_UseDChannel:
    case D3N_UseNoChannel:
        break;

    case D3N_UseBChannel:
        BChan = GetBChanFromCHI(IE_CHI_Channel(CHI));
        switch (cd->BChannelArray[BChan].State) {
        case D3N_BCS_free:
            /* angegebener Kanal ist frei */
            TRC(DL_TRC, ("SelectBChannel: geforderter Kanal(%u) war frei\n", BChan) );
            /* existiert ein reservierter Kanal für dieses Gerät (d2handle) ? */
            if (ReservedChannelExist(cd, d2handle, &ReservedChannel)) {
                /* dann geben wir den hier frei, zugunsten des gewünschten Kanals */
                ResetChannel(&cd->BChannelArray[ReservedChannel]);
            }
            goto CHANNEL_FOUND;
		case D3N_BCS_in_use_setup_to_user:
			/* SVENT: beim Setup zum Endgeraet, kann der B-Kanal mehrfach benutzt werden und wird erst beim Annehmen exclusiv belegt */
			if (Direction == D3N_NetworkToUser) goto CHANNEL_FOUND;
			goto CHANNEL_INUSE;

        case D3N_BCS_reserved:
            if (cd->BChannelArray[BChan].d2handle == d2handle) {
                /* der B-Kanal war für dieses Gerät reserviert */
                TRC(DL_TRC, ("SelectBChannel: geforderter Kanal(%u) war für das Gerät auch reserviert\n", BChan) );
                goto CHANNEL_FOUND;
            }
            /* der B-Kanal ist für ein anderes Gerät reserviert */
            /* kein break */

        default:
CHANNEL_INUSE:
            /* BChannel schon in Benutzung */
            if (IE_CHI_Exclusive(CHI)) {
                /* Fehler zurückgeben */
                *Cause = D3_RequestedChannelNotAvailable;
                TRC(DL_INFO, ("SelectBChannel: exklusiv geforderter Kanal(%u) ist belegt\n", BChan) );
                *SelectedBChanData = NULL;
                *Usage = D3N_UseNoChannel;
                return 1;
            }
            /* wenn der vorgegebene BChannel nicht exclusive gewünscht war, dann anderen belegen */
            TRC(DL_TRC, ("SelectBChannel: geforderter Kanal(%u) war belegt, anderer Kanal wird gesucht\n", BChan) );
        }
        /* kein break */

    case D3N_UseAnyChannel:
        /* erst schauen ob ein Kanal reserviert ist */
        if (!ReservedChannelExist(cd, d2handle, &BChan)) {
            /* wenn nicht, dann unbenutzten Kanal suchen */
            for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
                if (cd->BChannelArray[BChan].State == D3N_BCS_free) {
                    break;
                }
            }
			/* SVENT: beim Setup zum Endgeraet, kann der B-Kanal mehrfach benutzt werden und wird erst beim Annehmen exclusiv belegt */
            if ((BChan == D3N_MAX_BCHAN) && (Direction == D3N_NetworkToUser)) {
            	for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
                	if (cd->BChannelArray[BChan].State == D3N_BCS_in_use_setup_to_user) {
						if (((CALLING_SETUP_ID & 0xC0) == 0) && (cd->BChannelArray[BChan].CALLING_SETUP_ID == CALLING_SETUP_ID))
                	    	break;
					}
				}
            }
            if (BChan == D3N_MAX_BCHAN) {
                /* nichts frei */
                if (Direction == D3N_NetworkToUser) {
                    ChannelUsage = D3N_UseNoChannel;
                    BChan = D3N_NO_BCHAN;
                    TRC(DL_INFO, ("SelectBChannel: kein Kanal frei, anklopfen\n") );
                    break;
                }
                *Cause = D3_NoChannelAvailable;
                TRC(DL_INFO, ("SelectBChannel: kein Kanal frei\n") );
                *SelectedBChanData = NULL;
                *Usage = D3N_UseNoChannel;
                return 2;
            }
        }
        /* Kanal gefunden */
        ChannelUsage = D3N_UseBChannel;
    }

CHANNEL_FOUND:
    if (BChan != D3N_NO_BCHAN) {
		/* SVENT: beim Setup zum Endgeraet, kann der B-Kanal mehrfach benutzt werden und wird erst beim Annehmen exclusiv belegt */
		if (Direction == D3N_NetworkToUser) {
			cd->BChannelArray[BChan].State = D3N_BCS_in_use_setup_to_user;
			cd->BChannelArray[BChan].CALLING_SETUP_ID = CALLING_SETUP_ID; 
		} else {
			cd->BChannelArray[BChan].State = D3N_BCS_in_use;
			cd->BChannelArray[BChan].CALLING_SETUP_ID = (BYTE)-1; 
		}
		cd->BChannelArray[BChan].CallHandle = CallHandle;
		cd->BChannelArray[BChan].d2handle = d2handle;
	    *SelectedBChanData = &cd->BChannelArray[BChan];
    }
    else {
	    *SelectedBChanData = NULL;
    }        
    *Usage = ChannelUsage;
    TRC(DL_TRC, ("SelectBChannel: SelectedBChan(%u) Usage(%s)\n", 
                    BChan, Name_D3N_ChannelUsage_t_(ChannelUsage)) );

    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ConnectBChannel(D3N_CallData_t *Call)
{      
    if (Call->BChanData == NULL) return 0;
    TRC(DL_TRC, ("ConnectBChannel: CR(0x%02x) BChan(%u) Usage(%s)\n",
                Call->cr, Call->BChanData->BChan, Name_D3N_ChannelUsage_t_(Call->ChannelUsage)) );
    if ((Call->ChannelUsage == D3N_UseBChannel) && 
        !Call->BChanData->IsConnected ) {
        Call->BChanData->IsConnected = 1;
        SendDlAktReq(Call);
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned DisconnectBChannel(unsigned CallHandle, BChannelData_t *BChanData)
{                                                         
    if (BChanData == NULL) return 0;
    TRC(DL_TRC, ("DisconnectBChannel: CallHandle(%u) BChan(%u)\n", CallHandle, BChanData->BChan) );
	if (BChanData->CallHandle != CallHandle) return 0;
    if (BChanData->IsConnected) {
        StopTone(GetControllerDataFromCallhandle(CallHandle), BChanData);
        SendDlDeaktReq(BChanData);
        BChanData->IsConnected = 0;
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ReleaseBChannel(D2_HANDLE d2handle, unsigned CallHandle, BChannelData_t *BChanData)
{
    if (BChanData == NULL) return 0;
    TRC(DL_TRC, ("ReleaseBChannel: d2handle(%d) CallHandle(%u) BChan(%u)\n", d2handle, CallHandle, BChanData->BChan) );

	if (BChanData->CallHandle != CallHandle) return 0;

    if (D3N_IsTimerRunning_Ex(&BChanData->TimerData))
        D3N_TimerStop_Ex(&BChanData->TimerData);

    StopTone(GetControllerDataFromCallhandle(CallHandle), BChanData);
    if (BChanData->IsConnected)
        SendDlDeaktReq(BChanData);
    
    ResetChannel(BChanData);
    if (d2handle != INVALID_D2N_HANDLE)
        ChannelReservation(GetControllerDataFromCallhandle(CallHandle), d2handle, BChanData);
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned SuspendBChannel(D3N_CallData_t *Call)
{
    assert(Call->BChanData != NULL);
    TRC(DL_TRC, ("SuspendBChannel: CR(0x%02x) BChan(%u) Usage(%s)\n",
                Call->cr, Call->BChanData->BChan, Name_D3N_ChannelUsage_t_(Call->ChannelUsage)) );

    if (Call->ChannelUsage != D3N_UseBChannel) return 1;

    assert(Call->BChanData->CallHandle == Call->CallHandle);
    Call->BChanData->State = D3N_BCS_suspended;
    /* wenn das der letzte aktive B-Kanal des Gerätes war und noch Rufe gehalten werden, dann jetzt einen Kanal reservieren */
    ChannelReservation(Call->ControllerData, Call->d2handle, NULL);
    Call->BChanData = NULL;
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void PlaceBChannelInMaintenanceCondition(void)
{
}

/*---------------------------------------------------------------------------*\
 Als SuggestedBChan wird der Kanal übergeben der gerade freigemacht wurde.
 Ansonsten NULL übergeben, dann wird einer gesucht
\*---------------------------------------------------------------------------*/
//unsigned ChannelReservation(D3N_ControllerData_t *cd, D2_HANDLE d2handle, unsigned SuggestedBChan)
unsigned ChannelReservation(D3N_ControllerData_t *cd, D2_HANDLE d2handle, BChannelData_t *SuggestedBChan)
{
    unsigned BChan;
    BChannelData_t *BChanData;

    TRC(DL_TRC, ("ChannelReservation: Controller(%u) d2handle(%u) SuggestedBChan(%p)\n", 
                                        cd->ControllerNumber, d2handle, SuggestedBChan) );
#if !defined(NDEBUG)
    ShowChannels(cd);
#endif
    if (d2handle == INVALID_D2N_HANDLE) return 1;
    
    if (!HasHeldCall(d2handle)) return 0;

    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
        BChanData = &cd->BChannelArray[BChan];
        if ((BChanData->State != D3N_BCS_free) && (BChanData->d2handle == d2handle)) {
            switch (BChanData->State) {
            case D3N_BCS_reserved:
                TRC(DL_TRC, ("ChannelReservation: Kanal(%u) ist schon reserviert\n", BChan) );
                /* es gibt schon einen reservierten Kanal, raus */
                return 0;

            case D3N_BCS_in_use:
                TRC(DL_TRC, ("ChannelReservation: Reservierung nicht nötig, Gerät hat aktive Kanäle\n", BChan) );
                /* wenn das Gerät andere Kanäle in Benutzung hat ist keine Reservierung nötig */
                return 0;
            default :
                break;
            }
        }
    }
    /* keine anderen zu dem Gerät gehörenden Kanäle gefunden */
    if (SuggestedBChan == NULL) {
        /* kein BChan übergeben worden */
        BChan = FindFreeChannel(cd);
        if (BChan == D3N_NO_BCHAN) {
            TRC(DL_TRC, ("ChannelReservation: Kein freier Kanal mehr vorhanden\n") );
            /* kein freier Kanal zur Reservierung vorhanden */
            return 2;
        }
    }
    else 
        BChanData = SuggestedBChan;

    BChanData->State = D3N_BCS_reserved;
    BChanData->d2handle = d2handle;
                       
    TRC(DL_TRC, ("ChannelReservation: Kanal(%u) wurde reserviert\n", BChanData->BChan) );
    return 0;
}
/*---------------------------------------------------------------------------*\
 Wenn ein Gerät einen Ruf über RESUME wieder aufnimmt wird eine Reservierung überflüssig
\*---------------------------------------------------------------------------*/
void RemoveReservation(D3N_ControllerData_t *cd, D2_HANDLE d2handle)
{
    unsigned BChan;

    TRC(DL_TRC, ("RemoveReservation: Controller(%u) d2handle(0x%02x)\n", cd->ControllerNumber, d2handle) );
    if (d2handle == INVALID_D2N_HANDLE) return;
    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
        if ((cd->BChannelArray[BChan].State == D3N_BCS_reserved) &&
            (cd->BChannelArray[BChan].d2handle == d2handle)) 
        {
            TRC(DL_TRC, ("RemoveReservation: BKanal(%u) freigegeben\n", BChan) );
            ResetChannel(&cd->BChannelArray[BChan]);
        }
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ProcessCallIdentity(D3N_ControllerData_t *cd, BChannelData_t *BChanData, BYTE *CALL_ID)
{
    unsigned BChan;
    BYTE DummyCallId[2] = {0,0};

    if (CALL_ID == 0) CALL_ID = DummyCallId;
    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
        if ((cd->BChannelArray[BChan].State == D3N_BCS_in_use) &&
             cd->BChannelArray[BChan].CallIdentityInUse) 
        {
            TRC(DL_TRC, ("ProcessCallIdentity: BKanal(%u) hat eine Call Identity gesetzt\n", BChan) );
            if (CALL_ID[1] == cd->BChannelArray[BChan].CallIdentity[0]) {
                if ((CALL_ID[1] == 0) ||
                    (memcmp(&CALL_ID[2], &cd->BChannelArray[BChan].CallIdentity[1], CALL_ID[1]) == 0)) {

                    TRC(DL_TRC, ("ProcessCallIdentity: BKanal(%u) verwendet die gleiche Call Identity\n", BChan) );
                    return D3_CallIdentityInUse; /* die gleiche Call Identity wird schon verwendet */
                }
            }
        }
    }
    memcpy(BChanData->CallIdentity, &CALL_ID[1], CALL_ID[1] + 1);
    BChanData->CallIdentityInUse = 1;
    return 0; /* Call Identity ist okay */
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ClearCallIdentity(BChannelData_t *BChanData)
{
    BChanData->CallIdentityInUse = 0;
    BChanData->CallIdentity[0] = 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned FindCallIdentity(D3N_ControllerData_t *cd, BYTE *CALL_ID, BChannelData_t **BChanData)
{
    BYTE DummyCallId[2] = {0,0};
    unsigned SuspendedCount = 0;
    unsigned BChan;

    assert(BChanData != 0);
    TRC(DL_TRC, ("FindCallIdentity: CALL_ID(%p)\n", CALL_ID) );
    if (CALL_ID == 0) CALL_ID = DummyCallId;
    for (BChan = 0; BChan < D3N_MAX_BCHAN; (BChan)++) {
        if (cd->BChannelArray[BChan].State == D3N_BCS_suspended) {
            SuspendedCount++;
            if (CALL_ID[1] == cd->BChannelArray[BChan].CallIdentity[0]) {
                /* Längen stimmen überein */
                if ((CALL_ID[1] == 0) ||
                    (memcmp(&CALL_ID[2], &cd->BChannelArray[BChan].CallIdentity[1], CALL_ID[1]) == 0)) {
                                                            
                    *BChanData = &cd->BChannelArray[BChan];
                    TRC(DL_TRC, ("FindCallIdentity: Call Identity auf BKanal(%u) gefunden\n", BChan) );
                    return 0; /* Call Identity gefunden */
                }
            }
        }
    }
    *BChanData = NULL;
    if (SuspendedCount > 0) {
        TRC(DL_TRC, ("FindCallIdentity: Call Identity nicht gefunden, es existiert aber ein Suspended Call\n") );
        return D3_SuspendedCallExistsButThisCallIdentityDoesNot;
    }
    TRC(DL_TRC, ("FindCallIdentity: keine Suspended Calls vorhanden\n") );
    return D3_NoCallSuspended;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsSuspendedCall(unsigned CallHandle, BChannelData_t **FoundBChanData)
{
    unsigned BChan;
    D3N_ControllerData_t *cd = GetControllerDataFromCallhandle(CallHandle);

    TRC(DL_TRC, ("IsSuspendedCR: CallHandle(%02x)\n", CallHandle) );
    for (BChan = 0; BChan < D3N_MAX_BCHAN; BChan++) {
        if ((cd->BChannelArray[BChan].State == D3N_BCS_suspended) &&
            (cd->BChannelArray[BChan].CallHandle == CallHandle)) 
        {
            *FoundBChanData = &cd->BChannelArray[BChan];
            TRC(DL_TRC, ("IsSuspendedCR: BKanal(%u) gefunden\n", BChan) );
            return 1;
        }
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
 für GetBChannelInfo
\*---------------------------------------------------------------------------*/
int D3N_BGetState(int BKanal __attribute__((unused))) {return 0;}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void StartTone(D3N_ControllerData_t *cd, BChannelData_t *BChanData, enum NTTones Tone)
{                  
    if (BChanData == 0) return;
    TRC_TONE(DL_TRC, ("StartTone: BChan(%d) FBoxChan(%d) Tone(%d)\n", BChanData->BChan, 
               ((cd->ControllerNumber + D3N_GlobalData.FirstNtControllerOffset) * D3N_MAX_BCHAN) + BChanData->BChan, Tone) );
    Set_NTTone(((cd->ControllerNumber + D3N_GlobalData.FirstNtControllerOffset) * D3N_MAX_BCHAN) + BChanData->BChan, Tone);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void StopTone(D3N_ControllerData_t *cd, BChannelData_t *BChanData)
{                              
    if (BChanData == 0) return;
    TRC_TONE(DL_TRC, ("StopTone: BChan(%d) FBoxChan(%d)\n", BChanData->BChan, 
               ((cd->ControllerNumber + D3N_GlobalData.FirstNtControllerOffset) * D3N_MAX_BCHAN) + BChanData->BChan) );
    Set_NTTone(((cd->ControllerNumber + D3N_GlobalData.FirstNtControllerOffset) * D3N_MAX_BCHAN) + BChanData->BChan, NTTone_Off);
}

#endif /* #if !defined(KILL_NT_MODE) */
