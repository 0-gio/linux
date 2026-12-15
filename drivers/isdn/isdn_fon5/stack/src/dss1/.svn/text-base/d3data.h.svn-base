/*---------------------------------------------------------------------------*\

 * $Id: d3data.h 1.27 2006/03/29 13:04:55Z strevisany Exp $

 * $Log: d3data.h $
 * Revision 1.27  2006/03/29 13:04:55Z  strevisany
 * - Notify-IE's hoch reichen
 * Revision 1.26  2006/03/21 12:29:37Z  strevisany
 * Revision 1.25  2006/02/16 18:00:22Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.24  2006/01/26 14:46:08Z  strevisany
 * Revision 1.23  2006/01/16 13:21:39Z  strevisany
 * Revision 1.22  2005/11/01 14:37:12Z  strevisany
 * - MWI-Typen richtig
 * Revision 1.21  2005/08/25 08:43:22Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.20  2004/03/18 16:51:31Z  strevisany
 * Revision 1.19  2003/05/26 12:07:29Z  strevisany
 * Revision 1.18  2003/05/26 10:10:02Z  Mplein
 * -ST/MP: ChannelInformation falsche Länge für PRI
 * Revision 1.17  2002/09/06 11:47:07Z  klinde
 * - KL: TROJA incl. Overlap Sending & Call Forwarding
 * Revision 1.16  2001/01/04 10:48:18Z  klinde
 * - KL/ST: MWI Endlosschleife gefixt
 *          MWI Called Party Number Erweiterung
 * Revision 1.15  2000/12/01 10:26:25Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.14  2000/08/16 11:45:10Z  HJOrtmann
 * - Sven: FRITZX aufraeumen
 * Revision 1.13  2000/05/26 13:59:53Z  HJOrtmann
 * - HJO/KL: SendingComplete Unterstützung
 * Revision 1.12  1999/11/08 16:42:41Z  HJOrtmann
 * - HJO: CCBS Call im Fehlerfall korrigiert
 * Revision 1.11  1999/11/08 16:36:04Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.10  1999/09/14 10:35:30Z  MPommerenke
 * - MaPom/Klinde: MCID ergänzt
 * Revision 1.9  1999/08/02 14:13:59Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.8  1999/06/29 14:44:55Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.7  1999/06/11 09:21:17  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.6  1999/06/09 14:35:37  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.5  1999/06/08 12:45:05  HJOrtmann
 * - HJO: CAPI greift auf keine D3_ Daten mehr zu
 * Revision 1.4  1999/05/31 12:40:36  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.3  1999/02/08 09:16:53  HJOrtmann
 * - HJO: Unterstützung SecondCallingPartyNumber
 * Revision 1.2  1998/11/18 16:28:33  HJOrtmann
 * - HJO/KL: Gebühren neu nach CAPI Erweiterung
 * Revision 1.1  1998/10/06 13:50:50  HJOrtmann
 * Initial revision
 * Revision 1.8  1998/09/24 11:46:36  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.7  1998/07/24 11:59:30  HJOrtmann
 * - HJO: BChannelInformation bearbeiten
 * Revision 1.6  1998/07/20 10:40:04  HJOrtmann
 * - HJO: Redirection IE Unterstützung
 * Revision 1.5  1998/02/13 10:29:07  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.4  1997/10/01 16:37:57  hjortmann
 * - HJO/KL: Suspend ok, SupplServ für alle Karten
 * Revision 1.3  1996/09/04 12:56:23  HJORTMANN
 * - HJO: UserUserData mit maximaler L„nge (255 Byte)
 * Revision 1.2  1996/07/15 13:37:40  HJORTMANN
 * - HJO: Anzeige CHI als INFO_IND
 * Revision 1.1  1996/03/08 16:22:29  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _INC__D3DATA
#define _INC__D3DATA

#include "basetype.h"
#include "capi20.h"

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * max. L„ngenangaben fr INFO_IND: Maxlen (ETS300102) - Header + Lenbyte
\*---------------------------------------------------------------------------*/
#define CAP20_ADDRESS_LEN		    (24-2+5)	/* +5 wg. Italy NNP */
#define CAP20_BC_LEN			    (13-2)
#if defined(T1) || defined(SIP)
#define CAP20_CHI_LEN			    (5-2)
#else
#define CAP20_CHI_LEN               (3-2)
#endif
#define CAP20_CAUSE_LEN 		    (32-2)
#define CAP20_DATE_LEN			    (7-2)
#define CAP20_DISPLAY_LEN		    (34-2)
#define CAP20_FACILITYDATAARRAY_LEN         (256-2) /* assumed */
#define CAP20_HLC_LEN			    (5-2)
#define CAP20_KEYPADFACILITY_LEN	    (34-2)
#define CAP20_LLC_LEN			    (16-2)
#define CAP20_PROGRESS_LEN		    (4-2)
#define CAP20_SUBADDRESS_LEN		    (23-2)
#define CAP20_USERUSERDATA_LEN		    (255-2)
#define CAP20_CALLIDENTITY_LEN              (10-2)
#define CAP20_AOC_CURRENCY_SIGN_LEN         (10)   /* nach ETS 300 182-1 */
#define CAP20_FACILITYPN_LEN                (20+3) /* ETS 300 196 Tabelle D.3 */
#define CAP20_ETSIADDRESS_LEN               (56)   /* ETS 300 196 Tabelle D.3 */
#define CAP20_ETSIPARTYNUMBER_LEN           (27)   /* ETS 300 196 Tabelle D.3 */
#define CAP20_ETSIPARTYSUBADDRESS_LEN       (27)   /* ETS 300 196 Tabelle D.3 */
#define CAP20_GENERALIZEDTIME_LEN           (30)   /* X.208 õ32 */
#define CAP20_COMPLETE_LEN		    0
#define CAP20_NOTIFY_LEN			(3-2)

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
    rj_DestinationOutOfOrder,
    rj_CallReject,
    rj_CallControlSupervision
} D3REJ;

typedef enum {
    aoc_mult_oneThousandth = 0,
    aoc_mult_oneHundredth,
    aoc_mult_oneTenth,
    aoc_mult_one,
    aoc_mult_ten,
    aoc_mult_hundred,
    aoc_mult_thousand
} AOCMULTIPLIER;

/*-------------------------------------------------*/
#if defined(SUPPL_SERVICES)
enum _CCBSOperations {
    /* Operations */
    CallInfoRetain           =  1,
    CCBSRequest              =  2,
    CCBSDeactivate           =  3,
    CCBSInterrogate          =  4,
    CCBSErase                =  5,
    CCBSRemoteUserFree       =  6,
    CCBSCall                 =  7,
    CCBSStatusRequest        =  8,
    CCBSBFree                =  9,
    EraseCallLinkageID       = 10,
    CCBSStopAlerting         = 11,
    /* Errors */
    InvalidCallLinkageID     = 20,
    InvalidCCBSReference     = 21,
    LongTermDenial           = 22,
    ShortTermDenial          = 23,
    CCBSIsAlreadyActivated   = 24,
    AlreadyAccepted          = 25,
    OutgoingCCBSQueueFull    = 26,
    CallFailureReasonNotBusy = 27,
    NotReadyForCall          = 28
};

enum _CFOperations {
    /* Operations */
    CFActivationDiversion                 =  7,
    CFDeactivationDiversion               =  8,
    CFActivationStatusNotificationDiv     =  9,
    CFDeactivationStatusNotificationDiv   = 10,
    CFInterrogationDiversion              = 11,
    CFInterrogateServedUserNumbers        = 17,
    CFDiversionInformation                = 12,
    CFCallDeflection                      = 13,
    CFCallRerouteing                      = 14,
    CFDivertingLegInformation1            = 18,
    CFDivertingLegInformation2            = 15,
    CFDivertingLegInformation3            = 19,
    /* Errors */
    CFInvalidDivertedToNr                 = 12,
    CFSpecialServiceNr                    = 14,
    CFDiversionToServedUserNumber         = 15,
    CFIncomingCallAccepted                = 23,
    CFNumberOfDiversionsExceeded          = 24,
    CFNotActivated                        = 46,
    CFRequestAlreadyAccepted              = 48
};

enum _MWIOperations {
    /* Operations */
    MWIActivate                         = 1,
    MWIDeactivate                       = 2,
    MWIIndicate                         = 3,

    /* Errors */
    MWIInvalidReceivingUserNr           = 10,
    MWIReceivingUserNotSubscribed       = 11,
    MWIControllingUserNotRegistered     = 12,
    MWIIndicationNotDelivered           = 13,
    MWIMaxNumOfControllingUsersReached  = 14,
    MWIMaxNumOfActiveInstancesReached   = 15
};

enum _MCIDOperations {
    /* Operations */
    MCIDRequest                         = 3
};

enum _CCNROperations {
    /* Operations */
    CCNRCallInfoRetain       =  0, /* ist selbstdefiniert, dient zur Unterscheidung zwischen CCBS und CCNR */
    CCNRRequest              =  1,
    CCNRInterrogate          =  2
};
/*-------------------------------------------------*/

typedef struct {
    BYTE    FacilityPartyNumberOfB[CAP20_ETSIPARTYNUMBER_LEN];
    BYTE    FacilityPartySubaddressOfB[CAP20_ETSIPARTYSUBADDRESS_LEN];
    BYTE	BC[CAP20_BC_LEN+1];
    BYTE	LLC[CAP20_LLC_LEN+1];
    BYTE	HLC[CAP20_HLC_LEN+1];
    _cword  CCBSReference;
    BYTE    InitiatorPartySubaddressOfA[CAP20_ETSIPARTYSUBADDRESS_LEN];
} D3_CCBSCallDetails;

typedef struct {
	enum _CCBSOperations	Operation;
    _cword                  CCBSCallLinkageID;
    _cword                  CCBSRecallMode;
    _cword                  CCBSEraseReason;
    BYTE	                CalledPartyNumber[CAP20_ADDRESS_LEN+1];
    BYTE	                CalledPartySubaddress[CAP20_SUBADDRESS_LEN+1];
    /*----- int                     InvokeID; -----*/
    _cword                  SuppServReason;
    _cword                  ApplId;
    _cdword                 FacilityHandle;
    BYTE                    CDcount;
    D3_CCBSCallDetails      CD[5];
} D3_CCBSINFO;      /*----- D-Kanal -> CAPI -----*/

typedef struct {
	enum _CCBSOperations	Operation;
    _cdword                 FacilityHandle;
    BYTE                    FacilityPartyNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
    _cword                  CCBSCallLinkageID;
    _cword                  CCBSReference;
    _cword                  CCBSStatusReport;
    /*----- int                     InvokeID; -----*/
    _cword                  ApplId;
} D3_CCBSSETUPINFO; /*----- CAPI -> D-Kanal -----*/
/*-------------------------------------------------*/
typedef struct {
	enum _CCNROperations    Operation;
    BYTE                    CCBSCallLinkageID;
    BYTE                    CCBSRecallMode;
    _cword                  SuppServReason;
    _cword                  ApplId;
    _cdword                 FacilityHandle;
    BYTE                    CDcount;
    D3_CCBSCallDetails      CD[5];
} D3_CCNRINFO;      /*----- D-Kanal -> CAPI -----*/

typedef struct {
	enum _CCNROperations	Operation;
    _cdword                 FacilityHandle;
    BYTE                    FacilityPartyNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
    _cword                  CCBSCallLinkageID;
    _cword                  CCBSReference;
    _cword                  ApplId;
} D3_CCNRSETUPINFO; /*----- CAPI -> D-Kanal -----*/
/*-------------------------------------------------*/
typedef struct {
    BYTE                    ServedUserNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    BasicService;
    BYTE                    Procedure;
    BYTE                    ForwardedToNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    ForwardedToSubaddress[CAP20_SUBADDRESS_LEN+1];
} D3_CFINTRESULT;

typedef struct {
    BYTE                    ServedUserNumber[CAP20_FACILITYPN_LEN+1];
} D3_CFSERVEDUSERNUMBER;

/* enum _CFOperations; */
typedef struct {
    enum _CFOperations      Operation;
    _cword                  Procedure;
    _cword                  BasicService;
    _cword                  DiversionReason;
    _cword                  LastDivertingReason;
    BYTE                    CallingNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    CallingSubaddress[CAP20_SUBADDRESS_LEN+1];
    BYTE                    ServedUserNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    ServedUserSubaddress[CAP20_SUBADDRESS_LEN+1];
    BYTE                    ForwardedToNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    ForwardedToSubaddress[CAP20_SUBADDRESS_LEN+1];
    BYTE                    OriginalCalledNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    LastDivertingNumber[CAP20_FACILITYPN_LEN+1];
	BYTE	                CalledPartyNumber[CAP20_ADDRESS_LEN+1];
    int                     IntResultCount;
    D3_CFINTRESULT          *IntResult;		/* dyamisch alloziiert */
    int                     ServedUserNumberCount;
    D3_CFSERVEDUSERNUMBER   *ServedUserNumberList;	/* dyamisch alloziiert */
    /*----- int                     InvokeID; -----*/
    _cword                  SuppServReason;
    _cword                  ApplId;
    _cdword                 FacilityHandle;
} D3_CFINFO;        /*----- D-Kanal -> CAPI -----*/

typedef struct {
    enum _CFOperations      Operation;
    _cdword                 FacilityHandle;
    BYTE                    FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
    _cword                  TypeOfCallForwarding;
    _cword                  BasicService;
    _cword                  PresentationAllowed;
    BYTE                    ServedUserNumber[CAP20_FACILITYPN_LEN+1];
    /* für Call Deflection wird die DeflectionAddress in die ForwardedTo Felder geschrieben */
    BYTE                    ForwardedToNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    ForwardedToSubaddress[CAP20_SUBADDRESS_LEN+1];
    /*----- int                     InvokeID; -----*/
    _cword                  ApplId;
#if defined(TROJA)        
    _cword                  MsgNumber;
    _cdword                 Controller;
#endif
} D3_CFSETUPINFO;   /*----- CAPI -> D-Kanal -----*/
/*-------------------------------------------------*/
typedef struct {
    enum _MWIOperations     Operation;
    BYTE                    ControllingUserNumber[CAP20_FACILITYPN_LEN+1];
    _cword                  BasicService;
    long                    NumberOfMessages;
    BYTE                    ControllingUserProvidedNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    GeneralizedTime[CAP20_GENERALIZEDTIME_LEN+1];
    _cword                  MessageReference;
    _cword                  MessageStatus;
	BYTE	                CalledPartyNumber[CAP20_ADDRESS_LEN+1];
    _cword                  SuppServReason;
    _cword                  ApplId;
    /*----- int                     InvokeID; -----*/
} D3_MWIINFO;        /*----- D-Kanal -> CAPI -----*/

typedef struct {
    enum _MWIOperations     Operation;
    BYTE                    FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
    BYTE                    ReceivingUserNumber[CAP20_FACILITYPN_LEN+1];
    _cword                  BasicService;
    BYTE                    ControllingUserNumber[CAP20_FACILITYPN_LEN+1];
    long                    NumberOfMessages;
    BYTE                    ControllingUserProvidedNumber[CAP20_FACILITYPN_LEN+1];
    BYTE                    GeneralizedTime[CAP20_GENERALIZEDTIME_LEN+1];
    _cword                  MessageReference;
    _cword                  MessageStatus;
    _cword                  InvocationMode;
    _cword                  ApplId;
} D3_MWISETUPINFO;   /*----- CAPI -> D-Kanal -----*/
/*-------------------------------------------------*/
typedef struct {
    enum _MCIDOperations     Operation;
    _cword                  SuppServReason;
    _cword                  ApplId;
    /*----- int                     InvokeID; -----*/
} D3_MCIDINFO;        /*----- D-Kanal -> CAPI -----*/

typedef struct {
    enum _MCIDOperations     Operation;
    BYTE                    FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
    _cword                  ApplId;
} D3_MCIDSETUPINFO;   /*----- CAPI -> D-Kanal -----*/

/*-------------------------------------------------*/
typedef enum {
    TypCCBS,
    TypCF,
    TypMWI,
    TypMCID,
    TypCCNR
} D3_SupplServiceTyp;

typedef struct {
    D3_SupplServiceTyp      SupplServiceTyp;    /* muß an erster Stelle stehen */
    union {
        D3_CCBSSETUPINFO    CCBSInfo;
        D3_CFSETUPINFO      CFInfo;
        D3_MWISETUPINFO     MWIInfo;
        D3_MCIDSETUPINFO    MCIDInfo;
        D3_CCNRSETUPINFO    CCNRInfo;
    } SupplServiceInfo;
} D3_SupplServiceSETUP_INFO;    /*----- CAPI -> D-Kanal -----*/

typedef struct {
    D3_SupplServiceTyp      SupplServiceTyp;    /* muß an erster Stelle stehen */
    union {
        D3_CCBSINFO         CCBSInfo;
        D3_CFINFO           CFInfo;
        D3_MWIINFO          MWIInfo;
        D3_MCIDINFO         MCIDInfo;
        D3_CCNRINFO         CCNRInfo;
    } SupplServiceInfo;
} D3_SupplServiceINFO;          /*----- D-Kanal -> CAPI -----*/
#endif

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
	BYTE	FacilityDataArray[CAP20_FACILITYDATAARRAY_LEN+1];
	BYTE	CallIdentity[CAP20_CALLIDENTITY_LEN+1];
	BYTE	ChannelInformation[CAP20_CHI_LEN+1];
	PLCI	HeldPlci;
	D3USAGE ChannelUsage;
	D3REJ	RejCause;
	unsigned SendingComplete;
#	if defined(CCBS)
	int	CCBS_CallInvocation;
#	endif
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
    int32   ChargingUnits;
    int32   ChargingCurrency;
    int32   ExtendedCharges;
    AOCMULTIPLIER ExtendedMultiplier;
    BYTE    ExtendedCurrencySign[CAP20_AOC_CURRENCY_SIGN_LEN + 1];
	BYTE	Redirecting[CAP20_ADDRESS_LEN+1+1];
	BYTE	Redirection[CAP20_ADDRESS_LEN+1];
	BYTE	SendingComplete[CAP20_COMPLETE_LEN+1];
	BYTE	Notify[CAP20_NOTIFY_LEN+1];
	/*--- Private parameter d3_hndlr --> capi */
	BCHAN	BChan;			/* ConnectInd */
    int     ReleaseReason;		/* DisconnectInd */
    int     ReleaseCause;		/* DisconnectInd */
	int	EarlyB3;
} D3_INFO;


#ifdef __cplusplus
}
#endif

#endif
