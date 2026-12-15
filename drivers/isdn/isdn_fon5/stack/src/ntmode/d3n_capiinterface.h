
#ifndef _d3n_capiinterface_h_
#define _d3n_capiinterface_h_

#include "basetype.h"
#include "d3n_const.h"
#include "channel.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CapiInterfaceHandler(USHORT Msg, int32 P1, int32 P2, BCHAN BChan);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CapiInterfaceStateChange(unsigned CallHandle, CallState_Network_t State, D2_HANDLE d2handle);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_SetCIPMask(unsigned long, int);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SendBChannelInfo(unsigned CallHandle, BChannelData_t *BChanData, D3N_ChannelUsage_t ChannelUsage);
void SendProgressInfo(unsigned CallHandle, MessageType_t MessageType, unsigned char *PRO, unsigned char *CAUSE, unsigned char *UU, unsigned char *FAC);
void SendDlAktReq(D3N_CallData_t *Call);
void SendDlDeaktReq(BChannelData_t *BChanData);

#if defined(TRACE)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_EnqueueTraceData(BCHAN BCh, unsigned TraceLayer, const BYTE *buf, USHORT len);
#endif /* #if defined(TRACE) */

#endif /* #ifndef _d3n_capiinterface_h_ */
