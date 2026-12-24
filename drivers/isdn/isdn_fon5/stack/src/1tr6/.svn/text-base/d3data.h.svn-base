/*---------------------------------------------------------------------------*\

 * $Id: d3data.h 1.4 1999/11/08 16:35:58Z HJOrtmann Exp $

 * $Log: d3data.h $
 * Revision 1.4  1999/11/08 16:35:58Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.3  1999/06/08 12:45:06Z  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.2  1999/02/08 09:16:53  HJOrtmann
 * - HJO: Unterstützung SecondCallingPartyNumber
 * Revision 1.1  1998/10/06 13:52:04  HJOrtmann
 * Initial revision
 * Revision 1.3  1996/07/15 13:37:38  HJORTMANN
 * - HJO: Anzeige CHI als INFO_IND
 * Revision 1.2  1996/07/09 18:09:14  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          Untersttzung InfoIndications zus„tzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.1  1996/03/08 16:22:22  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _INC__D3DATA

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * max. L„ngenangaben fr INFO_IND: Maxlen (ETS300102) - Header + Lenbyte
\*---------------------------------------------------------------------------*/
#define CAP20_ADDRESS_LEN		    (24-2)
#define CAP20_BC_LEN			    (13-2)
#define CAP20_CAUSE_LEN 		    (32-2)
#define CAP20_CHI_LEN			    (3-2)
#define CAP20_DATE_LEN			    (7-2)
#define CAP20_DISPLAY_LEN		    (34-2)
#define CAP20_FACILITYDATAARRAY_LEN         (256-2) /* assumed */
#define CAP20_HLC_LEN			    (5-2)
#define CAP20_KEYPADFACILITY_LEN	    (34-2)
#define CAP20_LLC_LEN			    (16-2)
#define CAP20_PROGRESS_LEN		    (4-2)
#define CAP20_SUBADDRESS_LEN		    (23-2)
#define CAP20_USERUSERDATA_LEN		    (35-2)

typedef enum {
    cu_UseBChannel = 0,
    cu_UseDChannel = 1,
    cu_UseNoChannel = 2
} D3USAGE;

typedef enum {
    rj_AcceptCall = 0,
    rj_IgnoreCall,
    rj_NormalCallClearing,
    rj_UserBusy,
    rj_ChannelNotAvailable,
    rj_FacilityRejected,
    rj_ChannelUnacceptable,
    rj_IncompatibleDestination,
    rj_DestinationOutOfOrder
} D3REJ;

/*---------------------------------------------------------------------------*\
 * Datenstruktur fr transaktions-individuelle Daten (pro PLCI)
\*---------------------------------------------------------------------------*/
typedef struct	{
	BYTE	CalledPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	CalledPartySubaddress[CAP20_SUBADDRESS_LEN+1];
	BYTE	CallingPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	CallingPartySubaddress[CAP20_SUBADDRESS_LEN+1];
	BYTE	ConnectedPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	ConnectedPartySubaddress[CAP20_SUBADDRESS_LEN+1];
	BYTE	BC[CAP20_BC_LEN+1];
	BYTE	LLC[CAP20_LLC_LEN+1];
	BYTE	HLC[CAP20_HLC_LEN+1];
	BYTE	KeypadFacility[CAP20_KEYPADFACILITY_LEN+1];
	BYTE	UserUserData[CAP20_USERUSERDATA_LEN+1];
        BYTE    FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
	D3USAGE ChannelUsage;
	D3REJ	RejCause;
} D3_SETUP_INFO;

typedef struct {
	/*--- Parameter d3_scan --> d3_hndlr --> capi */
        USHORT  MessageTyp;
        BOOL    ChargingAvailable;
	BYTE	BC[CAP20_BC_LEN+1];
	BYTE	CalledPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	CalledPartySubaddress[CAP20_SUBADDRESS_LEN+1];
	BYTE	CallingPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	CallingPartySubaddress[CAP20_SUBADDRESS_LEN+1];
	BYTE	SecondCallingPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	ChannelInformation[CAP20_CHI_LEN+1];
	BYTE	ConnectedPartyNumber[CAP20_ADDRESS_LEN+1];
	BYTE	ConnectedPartySubaddress[CAP20_SUBADDRESS_LEN+1];
	BYTE	Cause	[CAP20_CAUSE_LEN+1];
	BYTE	Date	[CAP20_DATE_LEN+1];
        BYTE    Display [CAP20_DISPLAY_LEN+1];
	BYTE	FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
	BYTE	LLC[CAP20_LLC_LEN+1];
	BYTE	HLC[CAP20_HLC_LEN+1];
	BYTE	KeypadFacility[CAP20_KEYPADFACILITY_LEN+1];
	BYTE	Progress[CAP20_PROGRESS_LEN+1];
	BYTE	UserUserData[CAP20_USERUSERDATA_LEN+1];
        D3USAGE ChannelUsage;
        USHORT  ChargingUnits;
        USHORT  ChargingCurrency;
	/*--- Private parameter d3_hndlr --> capi */
	BCHAN	BChan;			/* ConnectInd */
        int     ReleaseReason;		/* DisconnectInd */
        int     ReleaseCause;		/* DisconnectInd */
	int	EarlyB3;
} D3_INFO;

#ifdef __cplusplus
}
#endif

#define _INC__D3DATA
#endif
