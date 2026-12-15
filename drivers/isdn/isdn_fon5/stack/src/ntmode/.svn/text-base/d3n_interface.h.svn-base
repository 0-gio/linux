
#ifndef _d3n_interface_h_
#define _d3n_interface_h_

#include "basetype.h"
#include "d3_etsi.h"

/*---------------------------------------------------------------------------*/
enum D3N_Error_ {
    D3NERR_ok = 0,
    D3NERR_call_has_been_released,
    D3NERR_init_error,
    D3NERR_facility_error,
    D3NERR_unhandled_state,
    D3NERR_unhandled_event,
    D3NERR_unknown_call_reference,
    D3NERR_unknown_info_element_coding,
    D3NERR_alloc_error,
    D3NERR_dl_send_error,
    D3NERR_internal_error, /* Implementierungsfehler */
};
typedef enum D3N_Error_ D3N_Error;

/*---------------------------------------------------------------------------*/
enum ProgressDescription_t_ {
    D3_PD_CALL_IS_NOT_END_TO_END_ISDN = 1,
    D3_PD_DESTINATION_ADDRESS_IS_NON_ISDN = 2,
    D3_PD_ORIGINATION_ADDRESS_IS_NON_ISDN = 3,
    D3_PD_CALL_HAS_RETURNED_TO_THE_ISDN = 4,
    D3_PD_IN_BAND_INFORMATION_OR_APPROPRIATE_PATTERN_NOW_AVAILABLE = 8
};
typedef enum ProgressDescription_t_ ProgressDescription_t;

/*---------------------------------------------------------------------------*/
enum NotificationIndicator_t_ {
    D3_NI_USER_SUSPENDED = 0,
    D3_NI_USER_RESUMED = 1,
    D3_NI_BEARER_SERVICE_CHANGE = 2,
    D3_NI_REMOTE_HOLD = 0x79,
    D3_NI_REMOTE_RETRIEVAL = 0x7a
};
typedef enum NotificationIndicator_t_ NotificationIndicator_t;

/*---------------------------------------------------------------------------*/
/* Achtung, auch Events ind d3n_const.h anpassen */
enum D3N_TIMER_t_ {
    T301,
    T302,
    T303,
    T304,
    T305,
    T306,
    T307, /* SUSPEND Timer, läuft auf BChan */
    T308,
    T309,
    T310,
    T312,
    TSupplService,
    TCallForwarding,
    D3N_MAX_TIMER, /* Anzahl der Timer */
    AnyTimer = -1
};
typedef enum D3N_TIMER_t_   D3N_TIMER_t;

/*---------------------------------------------------------------------------*\
 * alle Messages durchnumeriert für interne Repräsentation
\*---------------------------------------------------------------------------*/
enum MessageIndex_t_ {
    D3N_MSG_ALERTING,
    D3N_MSG_CALL_PROCEEDING,
    D3N_MSG_CONNECT,
    D3N_MSG_CONNECT_ACKNOWLEDGE,
    D3N_MSG_DISCONNECT,
    D3N_MSG_FACILITY,
    D3N_MSG_HOLD,
    D3N_MSG_HOLD_ACKNOWLEDGE,
    D3N_MSG_HOLD_REJECT,
    D3N_MSG_INFORMATION,
    D3N_MSG_NOTIFY,
    D3N_MSG_PROGRESS,
    D3N_MSG_RELEASE,
    D3N_MSG_RELEASE_COMPLETE,
    D3N_MSG_RESTART,
    D3N_MSG_RESTART_ACKNOWLEDGE,
    D3N_MSG_RESUME,
    D3N_MSG_RESUME_ACKNOWLEDGE,
    D3N_MSG_RESUME_REJECT,
    D3N_MSG_RETRIEVE,
    D3N_MSG_RETRIEVE_ACKNOWLEDGE,
    D3N_MSG_RETRIEVE_REJECT,
    D3N_MSG_SETUP,
    D3N_MSG_SETUP_ACKNOWLEDGE,
    D3N_MSG_STATUS,
    D3N_MSG_STATUS_ENQUIRY,
    D3N_MSG_SUSPEND,
    D3N_MSG_SUSPEND_ACKNOWLEDGE,
    D3N_MSG_SUSPEND_REJECT,
    D3N_MSG_USER_INFORMATION,
    /* Zähler für Anzahl benutzter Elemente */
    D3N_MSG_ANZAHL,
    D3N_MSG_UNKNOWN,
    /* unbenutzt */
    D3N_MSG_CONGESTION_CONTROL,
    D3N_MSG_REGISTER,
    D3N_MSG_SEGMENT
};
typedef enum MessageIndex_t_ MessageIndex_t;

/*---------------------------------------------------------------------------*\
 * für Zulassung VN3, aber auch sonst gültig: bei extended coding (bit 8)
 * Platz für Extensions lassen. Geprüft in CAU,CHI,DAD,OAD,BC,HLC
\*---------------------------------------------------------------------------*/
#define IE_MAX_EXTENSION_LENGTH     20
#define IE_HEADERLEN	            2
#define MAX_ADDRESS_LEN             (23+5)	/* +5 wg. Italy NNP */
#define MAX_SUBADDRESS_LEN	        23

#define IE_BC_LEN           ( IE_HEADERLEN +  11 + IE_MAX_EXTENSION_LENGTH)
#define IE_CALL_ID_LEN      ( IE_HEADERLEN +   8 )
#define IE_CALL_STATE_LEN   ( IE_HEADERLEN +   1 )
#define IE_CALLED_LEN       ( IE_HEADERLEN +   1 + MAX_ADDRESS_LEN + IE_MAX_EXTENSION_LENGTH)
#define IE_CALLED_SUB_LEN   ( IE_HEADERLEN +   1 + MAX_SUBADDRESS_LEN)
#define IE_CALLING_LEN      ( IE_HEADERLEN +   2 + MAX_ADDRESS_LEN + IE_MAX_EXTENSION_LENGTH)
#define IE_CALLING_SUB_LEN  ( IE_HEADERLEN +   1 + MAX_SUBADDRESS_LEN )
#define IE_CAUSE_LEN        ( IE_HEADERLEN +   3 + IE_MAX_EXTENSION_LENGTH)
#define IE_CHI_LEN          ( IE_HEADERLEN +   1 + IE_MAX_EXTENSION_LENGTH)
#define IE_CONN_LEN         ( IE_HEADERLEN +   2 + MAX_ADDRESS_LEN )
#define IE_CONN_SUB_LEN     ( IE_HEADERLEN +   1 + MAX_SUBADDRESS_LEN )
#define IE_DATE_LEN         ( IE_HEADERLEN +   5 )
#define IE_DISP_LEN	        ( IE_HEADERLEN +  34 )
#define IE_FAC_LEN          ( IE_HEADERLEN + 255 )
#define IE_HLC_LEN          ( IE_HEADERLEN +   3 + IE_MAX_EXTENSION_LENGTH)
#define IE_KEYPAD_LEN       ( IE_HEADERLEN +  34 )
#define IE_LLC_LEN          ( IE_HEADERLEN +  14 )
#define IE_NOT_LEN          ( IE_HEADERLEN +  12 )
#define IE_PRO_LEN          ( IE_HEADERLEN +   2 )
#define IE_REDIRECTING_LEN  ( IE_HEADERLEN + MAX_ADDRESS_LEN + 1 )
#define IE_REDIRECTION_LEN  ( IE_HEADERLEN + MAX_ADDRESS_LEN )
#define IE_REST_LEN         ( IE_HEADERLEN +   1 )
#define IE_SEND_COMP_LEN    ( 1 )
#define IE_UU_LEN           ( IE_HEADERLEN + 255 )

/* Notification Indicator Länge erweitert für notification extension */
/*---------------------------------------------------------------------------*/
/* Struktur für D3-Messages */
typedef struct {
	unsigned        ProtocolDiscriminator;
	unsigned        CallReference;
	MessageType_t   MessageType;
	MessageIndex_t  MessageIndex;
	BYTE		    BC		    [IE_BC_LEN];
    BYTE            CALL_ID     [IE_CALL_ID_LEN];
	BYTE		    CALL_STATE  [IE_CALL_STATE_LEN];
	BYTE		    CALLED      [IE_CALLED_LEN];
	BYTE		    CALLED_SUB  [IE_CALLED_SUB_LEN];
	BYTE		    CALLING     [IE_CALLING_LEN];
	BYTE		    CALLING2    [IE_CALLING_LEN];   /* SecondCallingPartyNumber */
	BYTE		    CALLING_SUB [IE_CALLING_SUB_LEN];
	BYTE		    CAUSE       [IE_CAUSE_LEN];
	BYTE		    CAUSE2      [IE_CAUSE_LEN];
	BYTE		    CHI         [IE_CHI_LEN];
	BYTE		    CONN        [IE_CONN_LEN];
	BYTE		    CONN_SUB    [IE_CONN_SUB_LEN];
	BYTE		    DATE        [IE_DATE_LEN];
	BYTE		    DISP        [IE_DISP_LEN];
	BYTE		    FAC         [IE_FAC_LEN];
	BYTE		    HLC         [IE_HLC_LEN];
	BYTE		    KEYPAD      [IE_KEYPAD_LEN];
	BYTE		    LLC         [IE_LLC_LEN];
	BYTE		    NOT         [IE_NOT_LEN];
	BYTE		    PRO         [IE_PRO_LEN];
    BYTE            REDIRECTING [IE_REDIRECTING_LEN];
    BYTE            REDIRECTION [IE_REDIRECTION_LEN];
    BYTE            REST        [IE_REST_LEN];
	BYTE            SEND_COMP   [IE_SEND_COMP_LEN];
	BYTE		    UU		    [IE_UU_LEN];
} D3N_MSGDATA;

/*---------------------------------------------------------------------------*\
 * Haupt-Initfunktion, ruft die einzelnen Module auf
\*---------------------------------------------------------------------------*/
void D3N_Init(unsigned NtControllerCount, unsigned FirstNtControllerOffset);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_Init_phase2(void);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_Exit(void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_SetClearP2P(unsigned CapiController, unsigned P2P, unsigned Tei);

/*---------------------------------------------------------------------------*\
  Diese Funktion bekommt den CAPI Controller übergeben incl Offset. Bei ProfiVOIP 5-8
\*---------------------------------------------------------------------------*/
unsigned D3N_NewCallHandle_CAPI(unsigned CapiController);
/*---------------------------------------------------------------------------*\
  erzeugt einen neuen CallHandle für den angegebenen Controller, für D3N_NL_SETUP_REQ
  Hier interne Controllernummer übergeben, von Null beginnend
\*---------------------------------------------------------------------------*/
unsigned D3N_NewCallHandle(unsigned Controller);
                                       
#define CALLHANDLE_MASK                     0x00ffffffu                                       
#define CALLHANDLE_CTRL_OFFS                24u                                       
#define ExtractControllerFromCallhandle(h)  ((unsigned)h >> CALLHANDLE_CTRL_OFFS)
#define GetControllerDataFromCallhandle(h)  (&D3N_GlobalData.ControllerData[ExtractControllerFromCallhandle(h)])

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_NL_ALERTING_REQ       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_DISCONNECT_REQ     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_INFO_REQ           (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_USER_INFORMATION_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_MORE_INFO_REQ      (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_NOTIFY_REQ         (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_PROCEEDING_REQ     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_PROGRESS_REQ       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_REJECT_REQ         (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_RELEASE_REQ        (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_RESUME_REJECT_REQ  (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_RESUME_RESP        (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* ankommender Ruf angenommen */
D3N_Error D3N_NL_SETUP_COMPLETE_REQ (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* ankommender Ruf */
D3N_Error D3N_NL_SETUP_REQ          (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_SETUP_RESP         (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_STATUS_ENQUIRY_REQ (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_SUSPEND_REJECT_REQ (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
D3N_Error D3N_NL_SUSPEND_RESP       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);

/*---------------------------------------------------------------------------*\
  Call Control Funktionen die von D3Network aufgerufen werden
\*---------------------------------------------------------------------------*/

extern void CC_NL_ALERTING_IND  (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
/* Antwort auf ankommenden Ruf */
extern void CC_NL_CONNECT_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_DISCONNECT_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_INFO_IND      (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_MORE_INFO_IND (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_NOTIFY_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_PROCEEDING_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_PROGRESS_IND  (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_RELEASE_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_RESUME_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_SETUP_IND     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_STATUS_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_SUSPEND_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_USER_INFORMATION_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_TIMEOUT_IND   (unsigned CallHandle, D3N_TIMER_t Timer);

extern void CC_NL_RELEASE_CONF  (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
extern void CC_NL_SETUP_CONF    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);

/*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
#include "d3n_interface_debug.h"
#endif

#endif /* #ifndef _d3n_interface_h_ */
