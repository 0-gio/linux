/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifndef _d3n_const_h_
#define _d3n_const_h_

#include "dconsts.h"
#include "d3n_interface.h"
#include "d3_etsi.h"
#include "ext.h"
#include "d2l.h"
#include "d3n_timer.h"

/*---------------------------------------------------------------------------*/
#define D3N_CALL_REFERENCE_FLAG     0x80u
#define D3N_GLOBAL_CALL_REFERENCE    0u
//#define D3N_GLOBAL_CALL_REFERENCE       ((unsigned)0 | D3N_CALL_REFERENCE_FLAG)
#define D3N_DUMMY_CALL_REFERENCE    ((unsigned)-1)
#define D3N_INVALID_CALL_REFERENCE    ((unsigned)-2)

/*---------------------------------------------------------------------------*/
/* Die ChanID für den ersten NT-Controller, interne Controllernummer draufaddieren */
#define D3N_ChanId   ChM_CreateChanId(ChC_DChanId, D3N_GlobalData.FirstNtControllerOffset /*NT_D_CHANNEL*/)

/*---------------------------------------------------------------------------*/
#define D3N_MAX_BCHAN   D_MAX_CHANs
#define D3N_NO_BCHAN    ((unsigned)-1)
           
/*---------------------------------------------------------------------------*/
#define ExtractControllerFromD2handle(h)    (D2L_GET_CTRLR(h))
#define GetControllerDataFromD2handle(h)    (&D3N_GlobalData.ControllerData[ExtractControllerFromD2handle(h)])

#define EncodeBroadcastD2handle(c)          (BROADCAST_D2N_HANDLE | (c << CTRLR_OFFS))
#define EncodeP2PD2handle(d2h, c)           ((d2h & BROADCAST_D2N_HANDLE) | (c << CTRLR_OFFS))
#define EncodeFacilityD2handle(d2h, c)      ((d2h & BROADCAST_D2N_HANDLE) | (c << CTRLR_OFFS))
                                      
#ifndef min
#define min(a,b)        (((a) < (b)) ? (a) : (b))
#endif /*--- #ifndef min ---*/

/*---------------------------------------------------------------------------*\
 * Network Call States nach ETS 300 102-1
\*---------------------------------------------------------------------------*/
enum CallState_Network_t_ {
    CSN_00_null_state = 0,
    CSN_01_call_initiated = 1,
    CSN_02_overlap_sending = 2,
    CSN_03_outgoing_call_proceeding = 3,
    CSN_04_call_delivered = 4,
    CSN_06_call_present = 6,
    CSN_07_call_received = 7,
    CSN_08_connect_request = 8,
    CSN_09_incoming_call_proceeding = 9,
    CSN_10_active = 10,
    CSN_11_disconnect_request = 11,
    CSN_12_disconnect_indication = 12,
    CSN_15_suspend_request = 15,
    CSN_17_resume_request = 17,
    CSN_19_release_request = 19,
    CSN_22_call_abort = 22,
    CSN_25_overlap_receiving = 25,
    CSN_NUM_STATES
};
typedef enum CallState_Network_t_ CallState_Network_t;

enum AuxState_Network_t_ {
    ASN_idle,
    ASN_hold_request,
    ASN_hold_indication,
    ASN_call_held,
    ASN_retrieve_request,
    ASN_retrieve_indication
};
typedef enum AuxState_Network_t_ AuxState_Network_t;

enum CauseClass_t_ {
    CCL_normal_event_0,
    CCL_normal_event_1,
    CCL_resource_unavailable,
    CCL_service_or_option_not_available,
    CCL_service_or_option_not_implemented,
    CCL_invalid_message,
    CCL_protocol_error,
    CCL_interworking
};
typedef enum CauseClass_t_ CauseClass_t;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
enum D3N_EventClass_t_ {
    EVENTCLASS_D3 = 0x0000,
    EVENTCLASS_DL = 0x0100,
    EVENTCLASS_NL = 0x0200,
    EVENTCLASS_INT = 0x0300,
    EVENTCLASS_INT_TO_INDIVIDUAL = 0x0300,
    EVENTCLASS_INT_TO_GLOBAL = 0x0380,
    EVENTCLASS_TIMER = 0x0400
}; 

enum D3N_RestartIndicatorClass_t_ {
    RIC_indicated_channels = 0,
    RIC_single_interface = 6,
    RIC_all_interfaces = 7
};
typedef enum D3N_RestartIndicatorClass_t_ D3N_RestartIndicatorClass_t;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
enum D3N_Events_t_ {
    /* D3 Nachrichten liegen ab 0x0000 */

    /* Ebene 2 -> Ebene 3 */
    D3E_DL_ESTABLISH_IND = EVENTCLASS_DL,
    D3E_DL_ESTABLISH_CNF,
    D3E_DL_RELEASE_IND,
    D3E_DL_RELEASE_CNF,
    D3E_DL_PH_AKT_IND,
    D3E_DL_DATA_IND,
    D3E_DL_UI_DATA_IND,
    D3E_DL_TEI_CHANGED,
    D3E_DL_ERROR_IND,
    /* Ebene 3 -> Ebene 2 */
    D3E_DL_ESTABLISH_REQ,
    D3E_DL_RELEASE_REQ,
    D3E_DL_DATA_REQ,
    D3E_DL_UI_DATA_REQ,

    /* Call Control -> Ebene 3 */
    D3E_NL_ALERTING_REQ = EVENTCLASS_NL,
    D3E_NL_DISCONNECT_REQ,
    D3E_NL_INFO_REQ,
    D3E_NL_MORE_INFO_REQ,
    D3E_NL_NOTIFY_REQ,
    D3E_NL_PROCEEDING_REQ,
    D3E_NL_PROGRESS_REQ,
    D3E_NL_REJECT_REQ,
    D3E_NL_RELEASE_REQ,
    D3E_NL_RESUME_REJECT_REQ,
    D3E_NL_RESUME_RESP,
    D3E_NL_SETUP_COMPLETE_REQ,
    D3E_NL_SETUP_REQ,
    D3E_NL_SETUP_RESP,
    D3E_NL_STATUS_ENQUIRY_REQ,
    D3E_NL_SUSPEND_REJECT_REQ,
    D3E_NL_SUSPEND_RESP,
    D3E_NL_USER_INFORMATION_REQ,
    /* Ebene 3 -> Call Control */
    /* Nachrichten werden nur versandt */
    D3E_NL_ALERTING_IND,
    D3E_NL_CONNECT_IND,
    D3E_NL_DISCONNECT_IND,
    D3E_NL_INFO_IND,
    D3E_NL_MORE_INFO_IND,
    D3E_NL_NOTIFY_IND,
    D3E_NL_PROCEEDING_IND,
    D3E_NL_PROGRESS_IND,
    D3E_NL_REJECT_IND,
    D3E_NL_RELEASE_CONF,
    D3E_NL_RELEASE_IND,
    D3E_NL_RESUME_IND,
    D3E_NL_SETUP_CONF,
    D3E_NL_SETUP_IND,
    D3E_NL_STATUS_IND,
    D3E_NL_SUSPEND_IND,
    D3E_NL_TIMEOUT_IND,
    D3E_NL_USER_INFORMATION_IND,

    /* internal, Global -> Individual */
    D3E_INT_ALERTING_REQ = EVENTCLASS_INT_TO_INDIVIDUAL,
    D3E_INT_CONNECT_REQ,
    D3E_INT_CALL_PROC_REQ,
    D3E_INT_SETUP_ACK_REQ,
    D3E_INT_END_PROCESS,
    D3E_INT_RELEASE_REQ,
    D3E_INT_INFO_REQ,
    /* internal, Individual -> Global */
    D3E_INT_ALERTING_IND = EVENTCLASS_INT_TO_GLOBAL,
    D3E_INT_CONNECT_IND,
    D3E_INT_CALL_PROC_IND,
    D3E_INT_RELEASE_IND,
    D3E_INT_INFO_IND,
    D3E_INT_PROGRESS_IND,
    D3E_INT_RELEASE_COMPLETE_IND,

    /* Timer Events */
    /* Achtung, Reihenfolge und Anzahl müssen mit D3N_TIMER_t und D3N_TimerValue übereinstimmen */
    D3E_TIMEOUT_T301 = EVENTCLASS_TIMER,
    D3E_TIMEOUT_T302,
    D3E_TIMEOUT_T303,
    D3E_TIMEOUT_T304,
    D3E_TIMEOUT_T305,
    D3E_TIMEOUT_T306,
    D3E_TIMEOUT_T307,
    D3E_TIMEOUT_T308,
    D3E_TIMEOUT_T309,
    D3E_TIMEOUT_T310,
    D3E_TIMEOUT_T312,
    D3E_TIMEOUT_TSupplService,
    D3E_TIMEOUT_TCallForwarding,
    D3E_TIMEOUT_MAX_TIMER
};
typedef enum D3N_Events_t_ D3N_Events_t;

/*---------------------------------------------------------------------------*/
enum BChannel_t_ {
    B1Channel = 1,
    B2Channel = 2
};
typedef enum BChannel_t_ BChannel_t;

/*---------------------------------------------------------------------------*/
enum D3N_Direction_t_ {
    D3N_NetworkToUser,
    D3N_UserToNetwork
};
typedef enum D3N_Direction_t_ D3N_Direction_t;

/*---------------------------------------------------------------------------*/
enum D3N_BChannelState_t_ {
    D3N_BCS_free,
    D3N_BCS_reserved,
    D3N_BCS_suspended,
    D3N_BCS_in_use_setup_to_user,
    D3N_BCS_in_use
};
typedef enum D3N_BChannelState_t_ D3N_BChannelState_t;

/*---------------------------------------------------------------------------*/
enum D3N_ChannelUsage_t_ {
    D3N_UseNoChannel = 0,
    D3N_UseBChannel = 1,
    D3N_UseAnyChannel = 3,
    D3N_UseDChannel = 4
};
typedef enum D3N_ChannelUsage_t_ D3N_ChannelUsage_t;

/*---------------------------------------------------------------------------*/
typedef struct BChannelData_t_ {
    unsigned            BChan;
    D3N_BChannelState_t State;
    D2_HANDLE           d2handle;       /* zugeordneter d2handle wenn reserved */
    unsigned            CallHandle;     /* zugeordneter Ruf wenn in use */
    unsigned            IsConnected;
    /* für SUSPEND */
    unsigned            CallIdentityInUse;
    unsigned char       CallIdentity[IE_CALL_ID_LEN - 1]; /* erstes Byte ist Länge */
	BYTE                CALLING_SETUP_ID; /* zum vergleich bei 2. ausgehenden Setups */
    D3N_TimerData_t     TimerData;
} BChannelData_t;

/*---------------------------------------------------------------------------*/
struct _listbase;

/*---------------------------------------------------------------------------*/
/* Ressource pro Controller */
typedef struct D3N_ControllerData_t_
{       
    unsigned            ControllerNumber; /* interne Nummer dieser Controllerstruktur beginnend mit 0 */
	unsigned			P2POption;
	unsigned			P2PTei;
    struct _listbase    *CallsList;
    BChannelData_t      BChannelArray[D3N_MAX_BCHAN];
    struct _listbase    *FacilityList;

} D3N_ControllerData_t;

/*---------------------------------------------------------------------------*/
/* Globale NT-Mode Ressource (nur eine Instanz) */
typedef struct D3N_GlobalData_t_
{
    unsigned                NtControllerCount;
    unsigned                FirstNtControllerOffset;
    D3N_ControllerData_t    *ControllerData;   
    unsigned                ToneOption;

} D3N_GlobalData_t;

struct D3N_FacilityData_t_;
/*---------------------------------------------------------------------------*/
/* Ressource pro CallHandle */
typedef struct D3N_CallData_t_
{
    /* die Call Reference wird so gespeichert wie sie vom Netz empfangen wird */
    /* also CR-Flag = 1 für lokal erzeugte, CR-Flag = 0 für remote erzeugte */
    /* beim antworten/senden wird das Flag invertiert */
    unsigned            CallHandle; /* eindeutiger Handle für NL-Ebene */
    D2_HANDLE           d2handle; /* ist gleich BROADCAST D2N HANDLE solange kein Gerät dem Call zugeordnet ist */
    CallState_Network_t state;
    unsigned            ReleaseCompleteReceived;
    AuxState_Network_t  auxstate; /* für HOLD/RETRIEVE */
    unsigned            DigitsReceived; /* BOOL: sind schon Ziffern übertragen worden ? */
    unsigned            SavedCause;
    D3N_ControllerData_t  *ControllerData;
    /* für CCBS */
    unsigned            CallInfoRetainAvailable;
    struct D3N_FacilityData_t_ *FacilityData;

    /* nur gültig für GlobalCalls */
    unsigned            cr;
    struct _listbase    *IndividualCallsList;
    struct D3N_CallData_t_ *PreselectedCES;
    BChannelData_t      *BChanData;
    unsigned            CallWaiting; /* Flag um festzustellen ob gültige CHI schon gesendet wurde */
    D3N_ChannelUsage_t  ChannelUsage;
    D3N_TimerData_t     Timer[D3N_MAX_TIMER];
    BYTE                *SavedSetupMsg; /* SETUP Message wird für Wiederholung hier gespeichert */
    unsigned            SavedSetupLen;
    unsigned            IsAudioCall;

    /* nur gültig für IndividualCalls */
    struct D3N_CallData_t_ *GlobalCall; /* der zugehörige GlobalCall */
} D3N_CallData_t;

/*---------------------------------------------------------------------------*/
/* Ressource pro Event */
typedef struct D3N_EventData_t_
{
    int event;
    union {
        struct {
            /* Parameter für Ebene 3 Messages (aus Ebene 2 Daten) */
            unsigned        CallHandle;
            D3N_MSGDATA     *d3msgdata;
        } nl;
        struct {
            /* Parameter für Messages aus Ebene 2 */
            D2_HANDLE       d2handle;
            DWORD           reason;
            struct _kanal_transfer *transfer;
            DWORD           used_tei;
            DWORD           cause;
            DWORD           add_info;
        } dl;
        struct {
            /* Parameter für Ebene 3 Messages (aus Ebene 2 Daten) */
            D2_HANDLE       d2handle;
            D3N_MSGDATA     *d3msgdata;
        } d3;
        struct {
            /* Parameter für INT Messages */
            D3N_CallData_t  *ICall;
            D3N_MSGDATA     *d3msgdata;
        } intern;
        struct {
            D3N_TimerData_t *Timer;
        } timer;
    } params;
} D3N_EventData_t;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern D3N_GlobalData_t D3N_GlobalData;

/*---------------------------------------------------------------------------*\
 * Debugnamen für Events incl. D3 MSGs
\*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
#include "d3n_const_debug.h"

char *Name_D3N_Events_t(int Value);
#endif /* #if !defined(NDEBUG) */

/*---------------------------------------------------------------------------*/
#endif /* _d3n_const_h_ */
