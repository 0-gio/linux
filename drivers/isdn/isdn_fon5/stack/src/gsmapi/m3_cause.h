/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_cause.h 1.1 2004/01/26 12:01:51Z mpommerenke Exp $

    $Id: m3_cause.h 1.1 2004/01/26 12:01:51Z mpommerenke Exp $

    $Log: m3_cause.h $
    Revision 1.1  2004/01/26 12:01:51Z  mpommerenke
    Initial revision
    Revision 1.3  2001/08/10 13:19:11Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.2  2001/07/26 12:35:20Z  broesicke
    Update Sim Data implementiert
    Revision 1.1  2001/06/07 08:28:18Z  broesicke
    Initial revision
    Revision 1.14  2001/03/28 08:05:10Z  broesicke
    eingefügt M3StatusReport an Applikation
    Revision 1.13  2001/03/12 10:08:33Z  broesicke
    weitere Integration von SDL-Meldungen
    Revision 1.12  2001/02/16 15:40:17Z  broesicke
    Integration Registrierung PLMN
    Revision 1.11  2001/02/09 09:40:49Z  broesicke
    SIM-Implementierung/Test
    Revision 1.10  2001/02/02 15:36:35Z  broesicke
    Integration Sim-Karte
    Revision 1.9  2001/01/29 10:02:11Z  broesicke
    Neustrukturierung
    Revision 1.8  2001/01/26 15:31:47Z  broesicke
    Filestruktur geändert
    Revision 1.7  2001/01/18 11:44:15Z  RSchieck
    mbahr + rschieck: Fix memcpy-Länge, GSM-Cause
    Revision 1.6  2001/01/17 17:35:37Z  mbahr
    Revision 1.5  2001/01/16 13:39:18Z  broesicke
    broe: GetISDNCause
    Revision 1.4  2001/01/15 16:11:08Z  broesicke
    Implementierung von CONNECT_ACTIVE_IND
    Revision 1.3  2001/01/12 15:43:17Z  broesicke
    Implementierung Indications
    Revision 1.2  2001/01/04 12:42:33Z  broesicke

\*-------------------------------------------------------------------------------------*/


#ifndef _M3_CAUSEVALUES_H_
#define _M3_CAUSEVALUES_H_

/*-------------------------------------------------------------------------------------*\
 * GSM specific cause values for mobility management, GSM 04.08, Annex G
\*-------------------------------------------------------------------------------------*/

#define NO_ERROR 0

/*--- Causes related to MS identification ---*/

#define ERR_IMSI_UNKNOWN_IN_HLR			 2
#define ERR_ILLEGAL_MS					 3
#define ERR_IMSI_UNKNOWN_IN_VLR			 4
#define ERR_IMEI_NOT_ACCEPTED			 5
#define ERR_ILLEGAL_ME					 6

/*--- Cause related to subscription options ---*/

#define ERR_PLMN_NOT_ALLOWED			11
#define ERR_LA_NOT_ALLOWED				12
#define ERR_NAT_ROAMING_NOT_ALLOWED		13

/*--- Causes related to PLMN specific network failures and congestion ---*/

#define ERR_NETWORK_FAILURE				17
#define ERR_CONGESTION					22

/*--- Causes related to nature of request ---*/

#define ERR_SERVICE_NOT_SUPPORTED		32
#define ERR_REQ_SERV_NOT_DESCR			33
#define ERR_SERVICE_TEMP_OUT_OF_ORDER	34
#define ERR_CALL_NOT_IDENTIFIED			38

/*--- Causes related to invalid messages ---*/

#define ERR_SEM_INCORR_MSG				95
#define ERR_INV_MAN_IE					96
#define ERR_MSGTYP_NOT_EXIST			97
#define ERR_MSGTYP_NOT_COMPATIBLE		98
#define ERR_INF_ELEM_NOT_EXIST			99
#define ERR_INV_IE_CONTENTS				100
#define ERR_COND_IE_ERR					100
#define ERR_MSG_NOT_COMPATIBLE			101
#define ERR_PROT_ERR_UNSPECIFIED		111
#define ERR_INTERNAL					256


/*-------------------------------------------------------------------------------------*\
 * GSM specific cause values for call control, GSM 04.08, Annex H
 * cause values greater than 127 are user defined. see also msap_globals.pr
\*-------------------------------------------------------------------------------------*/

/* -------------------------------------------------------------------- */
/* --- GSM ---------------- N O R M A L C L A S S --------------------  */
/* -------------------------------------------------------------------- */

#define MN_NO_ERROR 0
#define MN_UNASSIGNED_NUMBER 1
#define MN_NO_ROUTE 3
#define MN_CHANNEL_UNACCEPTABLE 6
#define MN_OPERATOR_BARRING 8
#define MN_NORMAL_CALL_CLEARING 16
#define MN_USER_BUSY  17
#define MN_NO_USER_RESPONDING 18
#define MN_USER_ALERTING_NO_ANSWER 19
#define MN_CALL_REJECTED  21
#define MN_NUMBER_CHANGED 22
#define MN_NON_SELECTED_USER_CLEARING 26
#define MN_DESTINATION_OUT_OF_ORDER 27
#define MN_INVALID_NUMBER_FORMAT 28
#define MN_FACILITY_REJECTED 29
#define MN_RESPONSE_TO_STATUS_ENQUIRY 30
#define MN_NORMAL_UNSPECIFIED 31


/* -------------------------------------------------------------------- */
/* --- GSM - R E S O U R C E S U N A V A I L A B L E C L A S S ------   */
/* -------------------------------------------------------------------- */

#define MN_NO_CIRCUIT_AVAILABLE 34
#define MN_NETWORK_OUT_OF_ORDER 38
#define MN_TEMPORARY_FAILURE 41
#define MN_SWITCH_CONGESTION 42
#define MN_ACCESS_INFORMATION_DISCARDED 43
#define MN_REQUESTED_CIRCUIT_NOT_AVAILABLE 44
#define MN_RESOURCES_UNAVAILABLE 47

/* -------------------------------------------------------------------- */
/* --- GSM - service or option not available C L A S S ---------------- */
/* -------------------------------------------------------------------- */

#define MN_QUALITY_UNAVAILABLE 49
#define MN_FACILITY_NOT_SUBSCRIBED 50
#define MN_INCOMING_CALLS_BARRED_IN_CUG 55
#define MN_BEARER_CAPABILITY_NOT_ALLOWED 57
#define MN_BEARER_CAPABILITY_NOT_AVAILABLE 58
#define MN_SERVICE_NOT_AVAILABLE 63

/* -------------------------------------------------------------------- */
/* --- GSM - service or option not implemented C L A S S -------------- */
/* -------------------------------------------------------------------- */

#define MN_BEARER_SERVICE_NOT_IMPLEMENTED 65
#define MN_ACM_GREATER_OR_EQUAL_TO_ACMMAX  68
#define MN_FACILITY_NOT_IMPLEMENTED 69
#define MN_ONLY_RESTRICTED_DIGITAL 70
#define MN_SERVICE_NOT_IMPLEMENTED 79

/* -------------------------------------------------------------------- */
/* --- GSM ------ I N V A L I D M E S S A G E C L A S S -------------   */
/* -------------------------------------------------------------------- */

#define MN_INVALID_TI  81
#define MN_USER_NOT_IN_CUG  87
#define MN_INCOMPATIBLE_DESTINATION  88
#define MN_INVALID_TRANSIT_NETWORK 91
#define MN_SEMANTICS_INCORRECT 95

/* -------------------------------------------------------------------- */
/* ---- GSM ----- P R O T O C O L E R R O R C L A S S ---------------   */
/* -------------------------------------------------------------------- */

#define MN_INVALID_MANDATORY_INFORMATION 96
#define MN_UNKNOWN_MESSAGE_TYPE_1 97
#define MN_UNEXPECTED_MESSAGE_TYPE 98
#define MN_UNEXPECTED_IE  99
#define MN_CONDITIONAL_IE_ERROR 100
#define MN_UNKNOWN_MESSAGE_TYPE_2 101
#define MN_RECOVERY_ON_TIMER_EXPIRY 102
#define MN_PROTOCOL_ERROR 111

/* -------------------------------------------------------------------- */
/* --- GSM - I N T E R W O R K I N G C L A S S ------------------------ */
/* -------------------------------------------------------------------- */

#define MN_INTERWORKING  127

/* -------------------------------------------------------------------- */
/* --- NO GSM - Internal mn causes (.gt. than 255 ) --------------------*/
/* -------------------------------------------------------------------- */

#define MN_VOID_CAUSE 256
#define MN_OUT_OF_MEMORY 257
#define MN_INVALID_PARAM 258
#define MN_DATA_CALL_ACTIVE 259
#define MN_SPEECH_CALL_ACTIVE 260
#define MN_DTMF_REJECTED_DURING_MO_CALL_SETUP 261 
#define MN_MOC_SETUP_REJ_DUE_TO_MISSING_ACM_INFO_IND 262 
#define MN_TEMPORARY_FORBIDDEN_CALL_ATTEMPT 263
#define MN_CALLED_PARTY_IS_BLACKLISTED 264
#define MN_BLACKLIST_IS_FULL_NO_AUTO_CALL_ATTEMPTS 265
#define MN_TEMPORARY_FORBIDDEN_CALL_ATTEMPT_NO_SERVICE 266
#define MN_TEMPORARY_FORBIDDEN_CALL_ATTEMPT_LIMITED_SERVICE 267
#define MN_CLIENT_TEMPORARY_BARRED 268
#define MN_DUAL_SERVICE_CALL_ACTIVE 269
#define MN_ATC_FCLASS_NOT_SPEECH 270
#define MN_SI_UNKNOWN_ERROR 271
#define MN_DTMF_REJECTED_DUE_TO_CALL_HELD_OR_MPARTY 272
#define MN_CLIENT_NOT_REGISTRATED 273
#define MN_ACTIVE_CLIENT_GONE 274
#define MN_DTMF_REJECTED_DUE_TO_DATA_TRANSMISSION 275
#define MN_NO_APPROPRIATE_DTMF_ENTRY 276
#define MN_SIM_STATUS_FAILURE  277

#define END_OF_TABLE 0x7fff             /* avm: terminates the table */
	
/* end of GSM cause values */

/*-------------------------------------------------------------------------------------*\
 * ISDN Cause values
\*-------------------------------------------------------------------------------------*/

#define ISDN_NO_ERROR			0x0000

/* -- informative values (corresponding message was processed) -----*/
#define ISDN_NCPI_NOT_SUPPORTED 0x0001 /*  NCPI not supported by current protocol, NCPI ignored */
#define ISDN_FLAGS_NOT_SUPPORTED 0x0002 /* Flags not supported by current protocol, flags ignored */
#define ISDN_ALERT_ALREADY_SENT 0x0003 /* Alert already sent by another application */

/* -- error information concerning CAPI_REGISTER -----*/
#define ISDN_TOO_MANY_APPL  0x1001 /* Too many applications */
#define ISDN_BLOCK_SIZE_TO_SMALL 0x1002 /* Logical block size to small, must be at least 128 Bytes */
#define ISDN_BUFFER_EXCEEDS_64_KBYTE 0x1003 /* Buffer exceeds 64 kByte */
#define ISDN_MESSAGE_BUFFER_TOO_SMALL 0x1004 /* Message buffer size too small, must be at least 1024 Bytes */
#define ISDN_MAX_NUMBER_OF_LOGICAL_CONNECTIONS_NOT_SUPPORTED 0x1005 /* Max. number of logical connections not supported */
#define ISDN_RESERVED  0x1006 /* Reserved */
#define ISDN_INTERNAL_BUSY_CONDITION 0x1007 /* The message could not be accepted because of an internal busy condition */
#define ISDN_OS_RESOURCE_ERROR 0x1008 /* OS resource error (no memory ?) */
#define ISDN_CAPI_NOT_INSTALLED 0x1009 /* CAPI not installed */
#define ISDN_EXT_EQUIPMENT_NOT_SUPP 0x100A /* Controller does not support external equipment */
#define ISDN_ONLY_EXT_EQUIPMENT_SUPP 0x100B /* Controller does only support external equipment */

/* -- error information concerning message exchange functions -----*/
#define ISDN_ILLEGAL_APPLICATION_NUMBER 0x1101 /* Illegal application number */
#define ISDN_ILLEGAL_CMD_SUBCMD_MESSLENGTH 0x1102 /* Illegal command or subcommand or message length less than 12 bytes */
#define ISDN_QUEUE_FULL 0x1103 /* The message could not be accepted because of a queue full condition !! The error code does not imply that CAPI cannot receive messages directed to another controller, PLCI or NCCI */
#define ISDN_QUEUE_EMPTY 0x1104 /* Queue is empty */
#define ISDN_QUEUE_OVERFLOW 0x1105 /* Queue overflow, a message was lost !! This indicates a configuration error. The only recovery from this error is to perform a CAPI_RELEASE */
#define ISDN_UNKNOWN_NOTIF_PARAM 0x1106 /* Unknown notification parameter */

/* ???  */
//#define ISDN_INTERNAL_BUSY_COND 0x1107 /* The Message could not be accepted because of an internal busy condition */
//#define ISDN_OS_RESOURCE_ERROR 0x1108 /* OS Resource error (no memory ?) */
//#define ISDN_CAPI_NOT_INSTALLED 0x1109 /* CAPI not installed */
//#define ISDN_0x110A /* Controller does not support external equipment */
//#define ISDN_0x110B /* Controller does only support external equipment */

/* -- error information concerning resource / coding problems -----*/
#define ISDN_MESS_NOT_SUPP_IN_STATE 0x2001 /* Message not supported in current state */
#define ISDN_ILLEGAL_CONTR_PLCI_NCCI  0x2002 /* Illegal Controller / PLCI / NCCI */
#define ISDN_OUT_OF_PLCI  0x2003 /* Out of PLCI */
#define ISDN_OUT_OF_NCCI  0x2004 /* Out of NCCI */
#define ISDN_OUT_OF_LISTEN  0x2005 /* Out of LISTEN */
#define ISDN_OUT_OF_FAX_RESOURCES 0x2006 /* Out of FAX resources (protocol T.30) */
#define ISDN_ILLEGAL_MESS_PARAM_CODING  0x2007 /* Illegal message parameter coding */

/* -- error information concerning requested services  -----*/
#define ISDN_B1_PROT_NOT_SUPP 0x3001 /* B1 protocol not supported */
#define ISDN_B2_PROT_NOT_SUPP 0x3002 /* B2 protocol not supported */
#define ISDN_B3_PROT_NOT_SUPP 0x3003 /* B3 protocol not supported */
#define ISDN_B1_PROT_PARAM_NOT_SUPP  0x3004 /* B1 protocol parameter not supported */
#define ISDN_B2_PROT_PARAM_NOT_SUPP  0x3005 /* B2 protocol parameter not supported */
#define ISDN_B3_PROT_PARAM_NOT_SUPP  0x3006 /* B3 protocol parameter not supported */
#define ISDN_B_PROT_COMBINATION_NOT_SUPP  0x3007 /* B protocol combination not supported */
#define ISDN_NCPI_NOT_SUPP  0x3008 /* NCPI not supported */
#define ISDN_CIP_VALUE_UNKNOWN  0x3009 /* CIP Value unknown */
#define ISDN_FLAGS_NOT_SUPP 0x300A /* Flags not supported (reserved bits) */
#define ISDN_FACILITY_NOT_SUPP  0x300B /* Facility not supported */
#define ISDN_DATA_LENGTH_NOT_SUPP 0x300C /* Data length not supported by current protocol */
#define ISDN_RESET_PROCEDURE_NOT_SUPP 0x300D /* Reset procedure not supported by current protocol */
#define ISDN_TEI_ASSIGNMENT_FAILED 0x300E /* TEI assignment failed or supplementary service not supported */
#define ISDN_REQUEST_NOT_ALLOWED 0x3010 /* Request not allowed in this state */

/* -- informations about the clearing of a physical connection -----*/
#define ISDN_PROT_ERROR_LAYER_1  0x3301 /* protocoll error layer 1 (broken line or B-channel removed by signalling protocol) */
#define ISDN_PROT_ERROR_LAYER_2  0x3302 /* Protocol error layer 2 */
#define ISDN_PROT_ERROR_LAYER_3  0x3303 /* Protocol error layer 3 */
#define ISDN_ANOTHER_APPL_GOT_THAT_CALL  0x3304 /* Another application got that call */

/* -- T.30 specific reasons -----*/
#define ISDN_REMOTE_STATION_NO_FAX_G3 0x3311 /* Connecting not successful (remote station is no FAX G3 machine) */
#define ISDN_TRAINING_ERROR 0x3312 /* Connecting not successful (training error) */
#define ISDN_REMOTE_STATION_NO_TRANSFER_MODE 0x3313 /* Disconnected before transfer (remote station does not support transfer mode, e.g. resolution) */
#define ISDN_REMOTE_ABORT 0x3314 /* Disconnected during transfer (remote abort) */
#define ISDN_REMOTE_PROCEDURE_ERROR 0x3315 /* Disconnected during transfer (remote procedure error, e.g. unsuccessful repetition of T.30 commands) */
#define ISDN_LOCAL_TX_DATA_UNDERRUN 0x3316 /* Disconnected during transfer (local tx data underrun) */
#define ISDN_LOCAL_RX_DATA_OVERFLOW 0x3317 /* Disconnected during transfer (local rx data overflow) */
#define ISDN_LOCAL_ABORT  0x3318 /* Disconnected during transfer (local abort) */
#define ISDN_ILLEGAL_PARAM_CODING 0x3319 /* Illegal parameter coding (e.g. SFF coding error) */

/* -- disconnect causes from the network according to ETS 300 102-1/Q.931 -----*/
    /* ----- normal event -----*/
#define ISDN_UNALLOCATED_NUMBER 0x3481 /* Unallocated (unassigned) number */
#define ISDN_NO_ROUTE_TO_TRANSIT_NETWORK 0x3482 /* No route to specified transit network */
#define ISDN_NO_ROUTE_TO_DESTINATION 0x3483 /* No route to destination */
#define ISDN_CHANNEL_UNACCEPTABLE  0x3486 /* Channel unacceptable */
#define ISDN_CALL_AWARDED 0x3487 /* Call awarded and being delivered in an established channel */
#define ISDN_NORMAL_CALL_CLEARING 0x3490 /* Normal call clearing */
#define ISDN_USER_BUSY 0x3491 /* User busy */
#define ISDN_NO_USER_RESPONDING 0x3492 /* No user responding */
#define ISDN_NO_ANSWER_FROM_USER 0x3493 /* No answer from user (user alerted) */
#define ISDN_CALL_REJECTED 0x3495 /* Call rejected */
#define ISDN_NUMBER_CHANGED  0x3496 /* Number changed */
#define ISDN_NONSELECTED_USER_CLEARING 0x349A /* Non-selected user clearing */
#define ISDN_DESTINATION_OUT_OF_ORDER  0x349B /* Destination out of order */
#define ISDN_INVALID_NUMBER_FORMAT 0x349C /* Invalid number format */
#define ISDN_FACILITY_REJECTED 0x349D /* Facility rejected */
#define ISDN_RESPONSE_TO_STATUS_ENQUIRY 0x349E /* Response to STATUS ENQUIRY */
#define ISDN_NORMAL_UNSPECIFIED 0x349F /* Normal, unspecified */

    /* ----- resource unavailable -----*/
#define ISDN_CHANNEL_AVAILABLE 0x34A2 /* No circuit / channel available */
#define ISDN_NETWORK_OUT_OF_ORDER  0x34A6 /* Network out of order */
#define ISDN_TEMPORARY_FAILURE  0x34A9 /* Temporary failure */
#define ISDN_SWITCHING_EQUIPMENT_CONGESTION 0x34AA /* Switching equipment congestion */
#define ISDN_ACCESS_INFORMATION_DISCARDED 0x34AB /* Access information discarded */
#define ISDN_REQUESTED_CIRCUIT_NOT_AVAILABLE  0x34AC /* Requested circuit / channel not available */
#define ISDN_RESOURCES_UNAVAILABLE 0x34AF /* Resources unavailable, unspecified */

    /* ----- service or option not available -----*/
#define ISDN_QOS_UNAVAILABLE 0x34B1 /* Quality of service unavailable */
#define ISDN_REQUESTED_FACILITY_NOT_SUBSCRIBED 0x34B2 /* Requested facility not subscribed */
#define ISDN_BC_NOT_AUTHORIZED 0x34B9 /* Bearer capability not authorized */
#define ISDN_BC_CAPABILITY_NOT_PRESENTLY_AVAILABLE 0x34BA /* Bearer capability not presently available */
#define ISDN_SERVICE_NOT_AVAILABLE 0x34BF /* Service or option not available, unspecified */

    /* ----- service or option not implemented -----*/
#define ISDN_BC_NOT_IMPLEMENTED 0x34C1 /* Bearer capability not implemented */
#define ISDN_CHANNEL_TYPE_NOT_IMPLEMENTED 0x34C2 /* Channel type not implemented */
#define ISDN_FACILITY_NOT_IMPLEMENTED 0x34C5 /* Requested facility not implemented */
#define ISDN_ONLY_RESTRICTED_DIG_INFO_AVAILABLE 0x34C6 /* Only restricted digital information bearer capability is available */
#define ISDN_SERVICE_NOT_IMPLEMENTED 0x34CF /* Service or option not implemented, unspecified */

    /* ----- invalid message -----*/
#define ISDN_INVALID_CALL_REFERENCE_VALUE 0x34D1 /* Invalid call reference value */
#define ISDN_CHANNEL_DOES_NOT_EXIST 0x34D2 /* Identified channel does not exist */
#define ISDN_CALL_IDENTITY_DOES_NOT_EXIST  0x34D3 /* A suspended call exists, but this call identity does not */
#define ISDN_CALL_IDENTITY_IN_USE 0x34D4 /* Call identity in use */
#define ISDN_NO_CALL_SUSPENDED 0x34D5 /* No call suspended */
#define ISDN_CALL_CLEARED 0x34D6 /* Call having the requested call identity has been cleared */
#define ISDN_USER_NOT_A_MEMBER_OF_CUG 0x34D7 /* User not a member of closed user group */
#define ISDN_INCOMPATIBLE_DESTINATION 0x34D8 /* Incompatible destination */
#define ISDN_INVALID_TRANSIT_NETWORK_SELECTION 0x34DB /* Invalid transit network selection */
#define ISDN_INVALID_MESSAGE 0x34DF /* Invalid message, unspecified */

    /* ----- prot error -----*/
#define ISDN_MANDATORY_IE_MISSING 0x34E0 /* Mandatory information element is missing */
#define ISDN_MESSAGE_TYPE_NON_EXISTENT 0x34E1 /* Message type non-existent or not implemented */
#define ISDN_MESSAGE_NOT_COMPATIBLE 0x34E2 /* Message not compatible with call state or message type non-existent or not implemented */
#define ISDN_IE_NON_EXISTENT 0x34E3 /* Information element non-existent or not implemented */
#define ISDN_INVALID_IE_CONTENTS 0x34E4 /* Invalid information element contents */
#define ISDN_MESSAGE_NOT_COMPATIBLE_CALL_STATE 0x34E5 /* Message not compatible with call state */
#define ISDN_RECOVERY_ON_TIMER_EXPIRY 0x34E6 /* Recovery on timer expiry */
#define ISDN_PROT_ERROR 0x34EF /* Protocol error, unspecified */

    /* ----- interworking -----*/
#define ISDN_INTERWORKING 0x34FF /* Interworking, unspecified */

/* -- B3 protocol 7 (Modem) -----*/
#define ISDN_NORMAL_END_OF_CON 0x3500 /* Normal end of connection */
#define ISDN_CARRIER_LOST 0x3501 /* Carrier lost */
#define ISDN_ERROR_ON_NEGOTIATION 0x3502 /* Error on negotiation, i.e. no modem with error correction at other end */
#define ISDN_NO_ANSWER_TO_PROT_REQUEST 0x3503 /* No answer to protocol request */
#define ISDN_REM_MODEM_ONLY_SYNCHRONOUS_MODE 0x3504 /* Remote modem only works in synchronous mode */
#define ISDN_FRAMING_FAILS 0x3505 /* Framing fails */
#define ISDN_PROT_NEGOTIATION_FAILS 0x3506 /* Protocol negotiation fails */
#define ISDN_MODEM_SENDS_WRONG_PROT_REQUEST 0x3507 /* Other modem sends wrong protocol request */
#define ISDN_SYNC_INFORMATION_MISSING 0x3508 /* Sync information (data or flags) missing */
#define ISDN_NORMAL_END_OF_CON_OTHER_MODEM 0x3509 /* Normal end of connection from the other modem */
#define ISDN_NO_ANSWER_FROM_OTHER_MODEM 0x350a /* No answer from other modem */

//???? Doublette #define ISDN_PROT_ERROR 0x350b /* Protocol error */

#define ISDN_ERROR_ON_COMPRESSION 0x350c /* Error on compression */
#define ISDN_NO_CONNECT_TIMEOUT 0x350d /* No connect (timeout or wrong modulation) */
#define ISDN_NO_PROT_FALLBACK_ALLOWED 0x350e /* No protocol fall-back allowed */
#define ISDN_NO_MODEM_OR_FAX_AT_REQUESTED_NUMBER 0x350f /* No modem or fax at requested number */
#define ISDN_HANDSHAKE_ERROR 0x3510 /* Handshake error */

/* -- error info concerning the requested supplementary service -----*/
#define ISDN_SS_NOT_SUBSCRIBED 0x3600 /* Supplementary service not subscribed */
#define ISDN_SS_NOT_AVAILABLE 0x3603 /* Supplementary service not available */
#define ISDN_SS_NOT_IMPLEMENTED 0x3604 /* Supplementary service not implemented */
#define ISDN_INVALID_SERVED_USER_NUMBER 0x3606 /* Invalid served user number */
#define ISDN_INVALID_CALL_STATE 0x3607 /* Invalid call state */
#define ISDN_BASIC_SERVICE_NOT_PROVIDED 0x3608 /* Basic service not provided */
#define ISDN_SS_NOT_REQUESTED 0x3609 /* Supplementary service not requested for an incoming call */
#define ISDN_SS_INTERACTION_NOT_ALLOWED 0x360a /* Supplementary service interaction not allowed */
#define ISDN_RESOURCE_UNAVAILABLE 0x360b /* Resource unavailable */

/* -- error info concerning the context of a supplementary service request -----*/
#define ISDN_DUPLICATE_INVOCATION 0x3700 /* Duplicate invocation */
#define ISDN_UNRECOGNIZED_OPERATION 0x3701 /* Unrecognized operation */
#define ISDN_MISTYPED_ARGUMENT 0x3702 /* Mistyped argument */
#define ISDN_RESOURCE_LIMITATION 0x3703 /* Resource limitation */
#define ISDN_INITIATOR_RELEASING 0x3704 /* Initiator releasing */
#define ISDN_UNRECOGNIZED_LINKED_ID 0x3705 /* Unrecognized linked-ID */
#define ISDN_LINKED_RESPONSE_UNEXPECTED 0x3706 /* Linked response unexpected */
#define ISDN_UNEXPECTED_CHILD_OPERATION 0x3707 /* Unexpected child operation */

#define ISDN_NOT_YET_REFERENCED 0  /* used in GSM_CauseTable for GSM_Cause not assigned an ISDN cause */

/* end of ISDN cause values */

const char *GetGsmCauseString( _cword Gsm_Cause );
const int GetISDNCauseValue( unsigned int Gsm_Cause );


/* Sim Error Codes, see si.h of target system */
#define SI_ALW_VAL 0
#define SI_NULL 0
#define SI_CHV_1_VAL 1
#define SI_CHV_2_VAL 2
#define SI_SERVICE_ADN 2
#define SI_SM_STATUS_LGTH 2
#define SI_SERVICE_FDN 3
#define SI_SST_LGTH 4
#define SI_SERVICE_AOC 5
#define SI_ERR_SIM_REMOVED 9
#define SI_SERVICE_MSISDN 9
#define SI_ERR_SELECT_MF 11
#define SI_LOCI_LGTH 11
#define SI_ERR_NO_DF_GSM 12
#define SI_SERVICE_LND 13
#define SI_NEV_VAL 15
#define SI_SMSP_MAND_DATA_LGTH 28
#define SI_DF_GSM_PH2_ID_LO 32
#define SI_DF_GSM_PH1_ID_LO 33
#define SI_NORMAL_ENDING 144
#define SI_MEM_ERR 146
#define SI_REF_ERR 148
#define SI_SEC_ERR 152            /* security error */
#define SI_RESPONSE 159
#define SI_SMSS_NOTIFICATION_SET 254
#define SI_SMSS_NOTIFICATION_UNSET 255
#define SI_CMD_BUF_LGTH 262

#endif /* _M3_CAUSEVALUES_H_ */
