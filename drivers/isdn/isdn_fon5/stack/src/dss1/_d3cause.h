/*---------------------------------------------------------------------------*\

 * $Id: _d3cause.h 1.11 2005/11/24 11:52:55Z strevisany Exp $

 * $Log: _d3cause.h $
 * Revision 1.11  2005/11/24 11:52:55Z  strevisany
 * - Spezieler Ton bei Fallback VOIP->PSTN
 * Revision 1.10  2005/07/22 13:35:55Z  strevisany
 * - Causemapper angepasst
 * Revision 1.9  2004/07/20 14:31:02Z  strevisany
 * - Cause im FacilityData bei SIP und Mapper SIP->Capi
 * Revision 1.8  2004/05/17 18:54:25Z  strevisany
 * Revision 1.7  2004/05/10 10:08:39Z  strevisany
 * Revision 1.6  2004/03/25 16:55:06Z  strevisany
 * Revision 1.5  2004/03/18 16:51:15Z  strevisany
 * Revision 1.4  1999/08/05 13:25:05Z  HJOrtmann
 * - HJO: temp failure
 * Revision 1.3  1999/06/11 09:21:15  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.2  1999/06/09 14:35:37  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.1  1996/03/08 16:22:28  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef __D3CAUSE_H_
#define __D3CAUSE_H_

#ifdef __cplusplus
extern "C" {
#endif

#define D3_UnallocatedNumber        1
#define D3_NoRouteToSpecNetwork		2	
#define D3_NoRouteToDestination		3
#define D3_ChannelUnacceptable		6
#define D3_NormalCallClearung		16
#define D3_ChannelBusy			    17
#define D3_NoUserResponding		    18
#define D3_NoAnswerFromUser		    19
#define D3_CallReject               21
#define D3_NumberChanged            22
#define D3_NonSelectedUserClearing	26
#define D3_DestinationOutOfOrder	27
#define D3_AddressIncomplete		28
#define D3_FacilityRejected		    29
#define D3_RespondToStatusEnq		30
#define D3_NormalUnspecified		31
#define D3_NoChannelAvail		    34
#define D3_NetworkOutOfOrder	    38
#define D3_TemporaryFailure			41
#define D3_SwitchingEquipment		42
#define D3_AccessInformationDiscard	43
#define D3_RequestedChannelNotAvail	44
#define D3_ResourceUnavail			47
#define D3_BCnotImplemented			65
#define D3_FacilityNotImplemented   69
#define D3_ServiceNotImplemented    79
#define D3_InvalidCR			    81
#define D3_IncompatibleDestination	88
#define D3_InvalidMessageUnspec	    95
#define D3_MandatoryMissing		    96
#define D3_MsgTypeError 		    98
#define D3_WElementError		    99
#define D3_ElementCoding		    100
#define D3_CallStatusInvalid		101
#define D3_TimerExpired 		    102
#define D3_ProtocolError		    111
#define D3_InterworkingUnspecified  127

#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef __D3CAUSE_H_ ---*/
