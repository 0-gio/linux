/*---------------------------------------------------------------------------*\

 * $Id: _d3cause.h 1.4 1999/09/08 13:03:18Z MPommerenke Exp $

 * $Log: _d3cause.h $
 * Revision 1.4  1999/09/08 13:03:18Z  MPommerenke
 * - MaPom: multiple include
 * Revision 1.3  1996/12/12 15:53:52Z  HJORTMANN
 * - HJO: :-(
 * Revision 1.2  1996/12/12 15:52:39  HJORTMANN
 * - HJO: bei Rel auch Cause senden
 * Revision 1.1  1996/03/08 16:22:22  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef __D3CAUSE_H_
#define __D3CAUSE_H_

#ifdef __cplusplus
extern "C" {
#endif

#define D3_ChannelUnacceptable		6
#define D3_NormalCallClearung		16
#define D3_ChannelBusy			17
#define D3_DestinationOutOfOrder	27
#define D3_FacilityRejected		29
#define D3_RespondToStatusEnq		30
#define D3_NoChannelAvail		34
#define D3_InvalidCR			81
#define D3_IncompatibleDestination	88
#define D3_MandatoryMissing		96
#define D3_MsgTypeError 		98
#define D3_WElementError		99
#define D3_ElementCoding		100
#define D3_CallStatusInvalid		101
#define D3_TimerExpired 		102
#define D3_ProtocolError		111

/*---------------------------------------------------------------------------*\
 *  Cause 113..126 in Maptabelle fÅr special purpose mapping (DKZN)
 *  (kein 1TR67!)
\*---------------------------------------------------------------------------*/
#undef	D3_MandatoryMissing
#define D3_MandatoryMissing		113
#undef	D3_ElementCoding
#define D3_ElementCoding		114

#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef __D3CAUSE_H_ ---*/
