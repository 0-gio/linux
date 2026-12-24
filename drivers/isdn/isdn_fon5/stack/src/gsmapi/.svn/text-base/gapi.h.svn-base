/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/gapi.h 1.1 2004/01/26 12:01:45Z mpommerenke Exp $

    $Id: gapi.h 1.1 2004/01/26 12:01:45Z mpommerenke Exp $

    $Log: gapi.h $
    Revision 1.1  2004/01/26 12:01:45Z  mpommerenke
    Initial revision
    Revision 1.6  2001/08/17 13:37:37Z  broesicke
    Zwischenstand vor Urlaub
    Revision 1.5  2001/08/14 12:57:34Z  broesicke
    Zwischenstand
    Revision 1.4  2001/08/10 13:19:10Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.3  2001/07/26 12:35:19Z  broesicke
    Update Sim Data implementiert
    Revision 1.2  2001/06/26 11:28:06Z  broesicke
    šbernahme von gapi_err.h
    Revision 1.1  2001/06/19 07:17:33Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _GAPI_H_
#define _GAPI_H_

/*-------------------------------------------------------------------------------------*\
 * This file contains all types and constants for implemeting GSM-API according to 
 * GSM TS 07.08 
\*-------------------------------------------------------------------------------------*/

#define GAPI_FACILITY_SELECTOR                          256

/*-------------------------------------------------------------------------------------*\
 * Functioncodes for GSM-API specific Functions
\*-------------------------------------------------------------------------------------*/
#define GAPI_REGISTER_GSM_SUPPORT                       1
#define GAPI_SEND_SHORT_MESSAGES                        2
#define GAPI_RECEIVE_SHORT_MESSAGE                      3
#define GAPI_RECEIVE_CELL_BROADCAST_MESSAGES            4
#define GAPI_IN_CALL_MODIFICATION                       5
#define GAPI_READ_SIM_DATA                              6
#define GAPI_UPDATE_SIM_DATA                            7
#define GAPI_INVALIDATE_SIM_FILE                        8
#define GAPI_REHABILITATE_SIM_FILE                      9
#define GAPI_GET_SIM_FILE_STATUS                        10
#define GAPI_HANDLE_PIN_CODE                            11
#define GAPI_GET_AVAILABLE_PLMNS                        12
#define GAPI_SET_PLMN_MODE                              13

#define GAPI_RESTRICT_SS_INFORMATION                    256
#define GAPI_MOBILE_ORIGINATED_SS_TRANSACTION           257
#define GAPI_CLEAR_MOBILE_ORIGINATED_SS_TRANSACTION     258 
#define GAPI_RECEIVE_SS_MESSAGE                         259
#define GAPI_CALL_HOLD                                  260
#define GAPI_CALL_RETRIEVE                              261
#define GAPI_CALL_USSD                                  262
#define GAPI_RECEIVE_CALL_RELATED_FACILITY              263

#define GAPI_GET_SERVICE_STATE							512
#define GAPI_RX_LEVEL									513
#define GAPI_GET_SIM_PRESENCE_INFO						514

/*-------------------------------------------------------------------------------------*\
 * bitfield coding for register gsm support
\*-------------------------------------------------------------------------------------*/
#define GAPI_SERVICE_GSM_CALLS                       (1 <<  0)
#define GAPI_SERVICE_SMS_RECEIVED_INDICATION         (1 <<  1)
#define GAPI_SERVICE_SMS_TO_APPLICATION              (1 <<  2)
#define GAPI_SERVICE_CELL_BROADCAST                  (1 <<  3)
#define GAPI_SERVICE_SUPLEMENTARY_SERVICE            (1 <<  4)
#define GAPI_SERVICE_SIM_ACCESS                      (1 <<  5)
#define GAPI_SERVICE_SERVICE_STATE_IND               (1 <<  6)
#define GAPI_SERVICE_SIM_PRESENCE_INDICATION         (1 <<  7)
#define GAPI_SERVICE_SMS_RECEIVED_ACKNOWLEDGE        (1 <<  8)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define GSM_MASK_PLMN_ALLOWED       (1 << 0)        /* siehe GetAvailPlmnsInd */
#define GSM_MASK_PLMN_IS_REGISTRED  (1 << 1)        

#define SIM_NOT_PRESENT				0
#define SIM_PRESENT_AND_ACCESSIBLE	1

/*-------------------------------------------------------------------------------------*\
 * SIM PINOperation 
\*-------------------------------------------------------------------------------------*/

#define SIM_VERIFY_CHV1		1
#define SIM_VERIFY_CHV2		2
#define SIM_CHANGE_CHV1		3
#define SIM_CHANGE_CHV2		4
#define SIM_DISABLE_CHV1	5 
#define SIM_ENABLE_CHV1 	6
#define SIM_UNBLOCK_CHV1	7
#define SIM_UNBLOCK_CHV2	8

/*-------------------------------------------------------------------------------------*\
 * Error codes according to GSM TS 07.08 GSM-API
\*-------------------------------------------------------------------------------------*/

/*--- class 0x00xx: informative values (corresponding message was processed) ---*/
#define     INF_NoError								0x0000
#define     INF_NCPINotSupported					0x0001
#define     INF_FlagsNotSupported					0x0002
#define     INF_ALERTAlreadySent					0x0003

/*---  class 0x10xx: error information concerning CAPI_REGISTER ---*/
#define		ERR_REG_TooManyApplications				0x1001		/*--- too many applications ---*/
#define		ERR_REG_BlockSizeTooSmall				0x1002		/*--- logical block size too small, shall be at least 128 bytes ---*/
#define		ERR_REG_BufferExceeds64kByte			0x1003		/*--- buffer exceeds 64 kByte ---*/
#define		ERR_REG_MessageBufferTooSmall			0x1004		/*--- message buffer size too small, shall be at least 1 024 bytes ---*/
#define		ERR_REG_MaxNumberLogConNotSupported		0x1005		/*--- max. number of logical connections not supported ---*/
#define		ERR_REG_Reserved						0x1006		/*--- reserved ---*/
#define		ERR_REG_InternalBusycondition			0x1007		/*--- the message could not be accepted because of an internal busycondition ---*/
#define		ERR_REG_OSResourceError					0x1008		/*--- OS Resource error (e.g. no memory) ---*/
#define		ERR_REG_GSMAPINotInstalled				0x1009		/*--- GSM-API not installed ---*/
#define		ERR_REG_ExtEquipmentNotSupported		0x100A		/*--- Controller does not support external equipment ---*/
#define		ERR_REG_OnlyExtEquipmentSupported		0x100B		/*--- Controller does only support external equipment ---*/

/*--- class 0x11xx: error information concerning message exchange functions ---*/
#define     ERR_IllegalApplicationNumber			0x1101
#define     ERR_IllegalCommandOrSubCommand			0x1102
#define     ERR_QueueFull							0x1103
#define     ERR_QueueIsEmpty						0x1104
#define     ERR_QueueOverflow						0x1105								 
#define     ERR_UnknownNotificationParameter		0x1106								 
#define     ERR_InternalBusyCondition		    	0x1107								 
#define     ERR_OSResource							0x1108								 
#define     ERR_CAPIIsNotInstalled					0x1109								 
#define     ERR_NoExternalEquipment					0x110A								 
#define     ERR_OnlyExternalEquipment		    	0x110B								 
																					 
/*--- class 0x20xx: error information concerning resource / coding problems ---*/	 
#define     ERR_MessageNotSupportedInCurrentState   0x2001							 
#define     ERR_IllegalController					0x2002							 
#define     ERR_IllegalPLCI							0x2002
#define     ERR_IllegalNCCI							0x2002
#define     ERR_OutOfPLCI							0x2003
#define     ERR_OutOfNCCI							0x2004
#define     ERR_OutOfLISTEN							0x2005
#define     ERR_OutOfFaxResources					0x2006
#define     ERR_IllegalMessageParameterCoding		0x2007

/*--- class 0x30xx: error information concerning requested services ---*/
#define     ERR_B1ProtocolNotSupported				0x3001
#define     ERR_B2ProtocolNotSupported				0x3002
#define     ERR_B3ProtocolNotSupported				0x3003
#define     ERR_B1ProtocolParameterNotSupported		0x3004
#define     ERR_B2ProtocolParameterNotSupported		0x3005
#define     ERR_B3ProtocolParameterNotSupported		0x3006
#define     ERR_BProtocolCombinationNotSupported	0x3007
#define     ERR_NCPINotSupported					0x3008
#define     ERR_CIPValueUnknown 					0x3009
#define     ERR_FlagsNotSupported					0x300A
#define     ERR_FacilitiesNotSupported				0x300B
#define     ERR_DataLengthNotSupported				0x300C
#define     ERR_ResetProcedureNotSupported			0x300D

/*-------------------------------------------------------------------------------------*\
 * Sim File Identifier
\*-------------------------------------------------------------------------------------*/
#define SI_NO_FILE			0x0000
#define SI_MF			    0x3F00
#define SI_EF_ICCID			0x2FE2

#define SI_DF_TELECOM		0x7F10
#define SI_EF_ADN			0x6F3A
#define SI_EF_FDN			0x6F3B
#define SI_EF_SMS			0x6F3C
#define SI_EF_CCP			0x6F3D
#define SI_EF_MSISDN		0x6F40
#define SI_EF_SMSP			0x6F42
#define SI_EF_SMSS			0x6F43
#define SI_EF_LND			0x6F44
#define SI_EF_SND			0x6F49
#define SI_EF_EXT1			0x6F4A
#define SI_EF_EXT2			0x6F4B
#define SI_EF_EXT3			0x6F4C

#define SI_DF_GSM			0x7F20
#define SI_EF_LP			0x6F05
#define SI_EF_IMSI			0x6F07
#define SI_EF_KC			0x6F20
#define SI_EF_PLMNS			0x6F30
#define SI_EF_HPLMN			0x6F31
#define SI_EF_ACMM			0x6F37
#define SI_EF_SST			0x6F38
#define SI_EF_ACM			0x6F39
#define SI_EF_GID1			0x6F3E
#define SI_EF_GID2			0x6F3F
#define SI_EF_PUCT			0x6F41
#define SI_EF_CBMI			0x6F45
#define SI_EF_SPN			0x6F46
#define SI_EF_BCCH			0x6F74
#define SI_EF_ACC			0x6F78
#define SI_EF_FPLMN			0x6F7B
#define SI_EF_LOCI			0x6F7E
#define SI_EF_AD			0x6FAD
#define SI_EF_PHASE			0x6FAE 

#define SI_EF_VGCS			0x6FB1
#define SI_EF_VGCSS			0x6FB2
#define SI_EF_VBS			0x6FB3
#define SI_EF_VBSS			0x6FB4
#define SI_EF_EMLPP			0x6FB5
#define SI_EF_AAEM			0x6FB6
#define SI_EF_CBMID			0x6F48
#define SI_EF_ECC			0x6FB7
#define SI_EF_CBMIR			0x6F50

/*-------------------------------------------------------------------------------------*\
 * Definitions for SW1 / SW2
\*-------------------------------------------------------------------------------------*/
#define SIM_SW1_NORMAL_ENDING							0x90
#define SIM_SW1_RESPONSE								0x9F
#define SIM_SW2_NORMAL_ENDING							0x00

#define SIM_SW1_MEM_ERR									0x92
#define SIM_SW2_MEMORY_PROBLEM							0x40

#define SIM_SW1_POSTPONED								0x94
#define SIM_SW2_SAT_BUSY								0x00

#define SIM_SW1_REF_ERR									0x94
#define SIM_SW2_NO_EF_SELECTED							0x00
#define SIM_SW2_OUT_OF_RANGE							0x02
#define SIM_SW2_FILE_NOT_FOUND							0x04
#define SIM_SW2_FILE_IS_INCONSISTENT_WITH_CMD			0x08

#define SIM_SW1_SEC_ERR									0x98
#define SIM_SW2_NO_CHV_INITIALISED						0x02
#define SIM_SW2_ACCESS_CONDITION_NOT_FULFILLED			0x04
#define SIM_SW2_CONTRADICTION_WITH_CHV_STATUS			0x08
#define SIM_SW2_CONTRADICTION_WITH_INVALIDATION_STATUS	0x10
#define SIM_SW2_CHV_FAILED_NO_ATTEMPT_LEFT				0x40
#define SIM_SW2_MAX_VALUE_REACHED						0x50

#define SIM_SW1_APPL_INDEP_ERR_INCORRECT_P3				0x67
#define SIM_SW1_APPL_INDEP_ERR_INCORRECT_P1P2			0x6B
#define SIM_SW1_APPL_INDEP_ERR_UNKNOWN_INSTRUCTION      0x6D
#define SIM_SW1_APPL_INDEP_ERR_WRONG_ICLASS				0x6E
#define SIM_SW1_APPL_INDEP_ERR_PROBLEM_WITHOUT_DIAGN    0x6F

#define SIM_SW1_APPL_INDEP_ERR_MASK						0x60		/*--- all appl. independent errors ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

#pragma pack( push, packdefault, 1 )

/*-------------------------------------------------------------------------------------*\
 * status words returned by the sim
\*-------------------------------------------------------------------------------------*/
struct _SimStatusWords {
	_cword			StatusWord1;
	_cword			StatusWord2;
};

/*-------------------------------------------------------------------------------------*\
 * Facility message parameter type definitions
\*-------------------------------------------------------------------------------------*/

#define MAX_PLMNS 50 


typedef struct {	/* see GSM 03.03 2.2 */
    _cword  Mcc;    /* Mobile Country Code (MCC) consisting of three digits. The MCC identifies uniquely the country of
                       domicile of the mobile subscriber; */
    _cbyte  Mnc;    /* Mobile Network Code (MNC) consisting of two digits for GSM applications. The MNC identifies the
                       home GSM PLMN of the mobile subscriber; */
} tPlmn;

typedef struct {
	_cbyte 	Length;
	tPlmn	Plmn;
} tPlmnStruct;

	
typedef struct {
    _cbyte  Status;
    tPlmn	Plmn;
} tPlmnListEntry;
        
typedef tPlmnListEntry tPlmnList[MAX_PLMNS];

/*--- ServiceStatus ---*/
#define NO_SERVICE				0
#define ATTEMPT_TO_CAMP			1
#define EMERGENCY_CALLS_ONLY	2
#define ATTEMPT_TO_REGISTER 	3
#define NORMAL_SERVICE			4

/*--- RoamStatus ---*/
#define ROAM_HOME_PLMN		0
#define ROAM_VISITED_PLMN	1
#define ROAM_UNDEFINED		0xff
										  
/*-------------------------------------------------------------------------------------*\
 * Facility message parameter structs
\*-------------------------------------------------------------------------------------*/

///*--- Registration of GSM support ---*/
//struct _GSMRegisterReq {
//    _cword GSMService;
//};

/*--- Sim File Status ---*/
#define SIM_FILE_STATUS_IND_MAX_SIZE 255   //????

struct _SimFileStatusReq {
    _cword			SimDedFileId;
	unsigned char	SimEleFileId[3];
};

struct _SimFileStatusInd {										/*--- parameter for indication to GsmApi (without function code) ---*/
	_cword			StatusWord1;	
	_cword			StatusWord2;
	_cword			DedicatedFileId;
	unsigned char	Buffer[SIM_FILE_STATUS_IND_MAX_SIZE];		/*--- subsequent cstructs ---*/
};

/*--- Get available PLMNs ---*/
struct _GetAvailPlmnsInd {
    _cword          Reason;         
    _cbyte          PlmnListLength;
    tPlmnList		PlmnList;
};

/*--- Set PLMN Mode ---*/
struct _SetPlmnModeReq {
	tPlmnStruct		Plmn;
};

struct _SetPlmnModeInd {
    _cword          Reason;         
	tPlmnStruct		Plmn;
};

/*--- Read Sim Data ---*/
#define MAX_SIM_DATA 256  + 3

struct _ReadSimDataReq {
	_cword			DedFileId;
	_cword			EleFileId;
	_cbyte			ReadCriterium[1 + 1 + 16];
};

struct _ReadSimDataInd {
	_cword			StatusWord1;	
	_cword			StatusWord2;
	_cword			DedFileId;
	_cword			EleFileId;
	_cword			MoreData;
	_cword			RecordNo;
	unsigned char   SimData[MAX_SIM_DATA];
};


/*--- Update Sim Data ---*/
struct _UpdateSimDataReq {
	_cword			DedFileId;
	_cword			EleFileId;
	_cword			RecordNo;
	unsigned char   SimData[MAX_SIM_DATA];
};

struct _UpdateSimDataInd {
	_cword			StatusWord1;	
	_cword			StatusWord2;
	_cword			DedFileId;
	_cword			EleFileId;
};


/*--- Pin-Handling ---*/
struct _SimHandlePinReq {
    _cword			PinOperation;
	unsigned char	PinCodes [1 + 8 + 1 + 8];
};

/*--- Get Service State ---*/
struct _GetServiceStateInd {
	_cword			Diagnostic;				/*--- 0 no diagnostic, 0x8101 no network, 0x82xx reject cause from network according to GSM 04.08 ---*/
	_cword			ServiceStatus;			/*--- siehe defines oben ---*/
	_cword			RoamStatus;				/*--- siehe defines oben ---*/
    tPlmnStruct		Plmn;
};

/*--- Cell Broadcast Messages ---*/

#define CB_MAX_MSG_ID_LIST_LENGTH		10			/*--- festgelegt durch Längenangabe in MS-FSPEC-MN-STD2, S. 214  ---*/
#define CB_MSG_MAX_NBR_PAGES			15			/*--- Anzahl der Pages, aus der eine CB-Msg. bestehen darf  ---*/
#define CB_MSG_BLOCK_SIZE				88
#define MAX_PAR_LENGTH					CB_MAX_MSG_ID_LIST_LENGTH * ( sizeof( _cword ) + sizeof( _cbyte )) + 3 + 3 

struct _ReceiveCBMsgReq 
{
	unsigned char Parameters[MAX_PAR_LENGTH];
};

struct _ReceiveCBMsgInd	
{
   _cword   SerialNo;
   _cword   MsgId;
   _cbyte   Dcs;
   _cbyte   PageParameter;
   unsigned char Msg[82];
};

/*--- Send Short Messages ---*/

#define MAX_LENGTH_SMS_DATA 			255  /*--- ??? ---*/

struct _SendSMSReq {
	_cbyte SMSData[MAX_LENGTH_SMS_DATA];			/*--- struct The parameter has the following structure: */
};

struct _SendSMSInd {
	_cword			Reason;
	unsigned char	SMSData[100];				/*---   
												This optional parameter contains the following information :
												In case of a successful submission the SMS-SUBMIT-REPORT RP-ACK according to GSM 03.40 [5].
												In case of an unsuccessful submit the TP-Failure Cause according to GSM 03.40 [5]. 
												---*/
};


#pragma pack( pop, packdefault )


#endif /* _GAPI_H_ */