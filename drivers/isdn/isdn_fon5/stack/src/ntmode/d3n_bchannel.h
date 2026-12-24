
#ifndef _d3n_bchannel_h_
#define _d3n_bchannel_h_

#include "basetype.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_timer.h"

#include "capi20.h"
#include "manufx.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_BChannelInit(void);
unsigned D3N_BChannelInit_phase2(void);
void D3N_BChannelExit(void);


/*---------------------------------------------------------------------------*\
 ein gesetztes ForceBChannelAlloc bewirkt, das wenn zu diesem Zeitpunkt noch
 kein BKanal vergeben war (z.B. bei anklopfen) jetzt einer belegt wird, 
 sofern vorhanden. Ist kein BKanal mehr frei schlägt die Funktion fehl
\*---------------------------------------------------------------------------*/
unsigned IsChannelOK(D3N_CallData_t *Call, D2_HANDLE d2handle, BYTE *CHI, 
                     unsigned *Cause, unsigned ForceBChannelAlloc);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned SelectBChannel(D3N_ControllerData_t *ControllerData, D2_HANDLE d2handle, 
                        unsigned CallHandle, BYTE *CHI, 
                        BChannelData_t **SelectedBChanData, D3N_ChannelUsage_t *Usage, 
                        D3N_Direction_t Direction, BYTE CALLING_SETUP_ID,
                        unsigned *Cause);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ConnectBChannel(D3N_CallData_t *Call);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SendDlAktReq(D3N_CallData_t *Call);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned DisconnectBChannel(unsigned CallHandle, BChannelData_t *BChanData);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ReleaseBChannel(D2_HANDLE d2handle, unsigned CallHandle, BChannelData_t *BChanData);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned SuspendBChannel(D3N_CallData_t *Call);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void PlaceBChannelInMaintenanceCondition(void);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ChannelReservation(D3N_ControllerData_t *ControllerData, D2_HANDLE d2handle, BChannelData_t *BChanData);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void RemoveReservation(D3N_ControllerData_t *ControllerData, D2_HANDLE d2handle);
/*---------------------------------------------------------------------------*\
  ETSI Kodierung für CHI ist B1 = 1; B2 = 2
\*---------------------------------------------------------------------------*/
unsigned GetCHIFromBChan(unsigned BChan);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned GetBChanFromCHI(unsigned CHIchan);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ProcessCallIdentity(D3N_ControllerData_t *ControllerData, BChannelData_t *BChanData, BYTE *CALL_ID);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ClearCallIdentity(BChannelData_t *BChanData);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned FindCallIdentity(D3N_ControllerData_t *ControllerData, BYTE *CALL_ID, BChannelData_t **BChanData);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsSuspendedCall(unsigned CallHandle, BChannelData_t **FoundBChanData);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_BChannelGetCallHandle(BChannelData_t *BChanData);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_BChannelSetD2handle(BChannelData_t *BChanData, unsigned d2handle);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void StartTone(D3N_ControllerData_t *ControllerData, BChannelData_t *BChanData, enum NTTones Tone);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void StopTone(D3N_ControllerData_t *ControllerData, BChannelData_t *BChanData);


/*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
#include "d3n_bchannel_debug.h"
#endif

/*---------------------------------------------------------------------------*/
#endif /* #ifndef _d3n_bchannel_h_ */
