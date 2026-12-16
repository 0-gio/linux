/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/gapi_facifunc.h 1.1 2004/01/26 12:01:47Z mpommerenke Exp $

    $Id: gapi_facifunc.h 1.1 2004/01/26 12:01:47Z mpommerenke Exp $

    $Log: gapi_facifunc.h $
    Revision 1.1  2004/01/26 12:01:47Z  mpommerenke
    Initial revision
    Revision 1.8  2001/08/17 13:37:36Z  broesicke
    Zwischenstand vor Urlaub
    Revision 1.7  2001/08/14 12:57:34Z  broesicke
    Zwischenstand
    Revision 1.6  2001/08/10 13:19:10Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.5  2001/07/26 12:35:19Z  broesicke
    Update Sim Data implementiert
    Revision 1.4  2001/06/26 11:42:12Z  broesicke
    Zwischenstand ReadSimData
    Revision 1.3  2001/06/26 11:31:01Z  broesicke
    Revision 1.2  2001/06/19 07:02:37Z  broesicke
    Zwischenstand für Abgleich mit R. Schieck
    Revision 1.1  2001/06/07 08:28:13Z  broesicke
    Initial revision
    Revision 1.2  2001/05/18 08:43:47Z  broesicke
    SI_GENERIC_CMD
    Revision 1.1  2001/05/15 09:01:39Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/


#ifndef _GAPI_FACFUNC_H_
#define _GAPI_FACFUNC_H_

#ifndef NDEBUG
#define DEBUG_GAPI_FACIFUNC
#endif /* NDEBUG */

/*-------------------------------------------------------------------------------------*\
 * typ definitions, according to GSM-API Facility parameters
\*-------------------------------------------------------------------------------------*/

#define NO_GEN_CMD_PENDING      0

#define TIMER_GENERIC_CMD 5000					/*--- ms waiting for _IND ---*/

#define ERR_NO_ERROR			INF_NoError
#define ERR_INVALID_IND_PAR		INF_NoError + 1
#define ERR_BAD_STATUS_COND		INF_NoError + 2
#define ERR_SETUP_READ_SIM		INF_NoError + 3
#define ERR_SENDING_FAILED      INF_NoError + 4
#define ERR_INVALID_STATUS      INF_NoError + 5

#pragma pack(push, pack_gapi_simcodes, 1)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/

struct _GApiGetServiceStateInd {
	struct _facility_header header;
	struct _GetServiceStateInd Param; 
};

struct _GApiGetAvailPlmnsInd {
	struct _facility_header header;
	struct _GetAvailPlmnsInd Param; 
};

struct _GApiSetPlmnModeInd 
{
    struct _facility_header header;
	struct _SetPlmnModeInd Param;
};

struct _GApiSimFileStatusReq 
{							
	_cword SimDedicatedFileId;
	unsigned char SimElementaryFileId[3];				/*--- ist in Gapi _cstruct ---*/
};

struct _GApiSimFileStatusInd 
{
    struct _facility_header		header;
	struct _SimFileStatusInd   	SimFileStatusInd;
};

struct _GApiSimPresentInfo 
{
    struct _facility_header header;
    _cword SimPresent;
};

struct _GApiSimHandlePinInd	
{
    struct _facility_header		header;
	struct _SimStatusWords		SimStatusWords;
};

struct _GApiReadSimDataInd	
{
    struct _facility_header		header;
	struct _ReadSimDataInd		ReadSimDataInd;
};

struct _GApiUpdateSimDataInd	
{
    struct _facility_header		header;
	struct _UpdateSimDataInd	UpdateSimDataInd;
};

struct _GApiReceiveCBMsgInd 
{
    struct _facility_header		header;
	unsigned char				CBSData[ sizeof( struct _ReceiveCBMsgInd ) + 1];  /*--- Contains one page of CB message coded according to GSM 03.41 ---*/
};

struct _GApiSendSmsInd
{
    struct _facility_header		header;
	struct _SendSMSInd			SendSMSInd;
};

#pragma pack(pop, pack_gapi_simcodes, 1)

/*-------------------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------------------*/

/*--- ???????????????? ---*/

#define MAX_GENERIC_CMD_DATA 256

struct _SimEleFileStatus {			/*--- Elementary File ---*/
	_cword RFU_1;
	_cword FileSize;				/*--- for transparent EF: the length of the body part of the EF  ---*/
									/*--- for linear fixed or cyclic EF: record length multiplied by the number of records of the EF ---*/
	_cword FileId;
	_cbyte FileType;
	_cbyte IncreaseAllowed;			/*--- For transparent and linear fixed EFs this byte is RFU. For a cyclic EF all bits except bit 7 are RFU;
										  b7=1 indicates that the INCREASE command is allowed on the selected cyclic file. ---*/
	unsigned char AccessConditions[3]; 
	_cbyte FileStatus;	
	_cbyte Length;					/*--- Length of the following data ---*/
	_cbyte FileStructure;
	_cbyte LengthOfRecord;
};

struct _SimData {
	unsigned char *pSimData;
	unsigned char *pCurSimData;
	unsigned	  Bytes;
};

struct _ReadSimData {				/*--- gobal for handling of all actions required for ReadSimData operation ---*/
	/*--- Status of whole operation ---*/
	enum _StatusReadSimData Status;

	/*--- request / indication data ---*/
	_cword					ApplId;
	_cword					DedFileId;
	_cword					EleFileId;
	_cbyte					ReadCriterium[1 + 1 + 16];
	_cword					StatusWord1;	
	_cword					StatusWord2;
	_cword					MoreData;
	_cword					RecordNo;						/*--- Index der aktuellen Indication oder Record Number ( first record is record number 1 ) ---*/
	struct _SimData			SimData;						/*--- empfangene Daten ---*/

	/*--- FileStatus of elementry file  ---*/
	struct _SimEleFileStatus FileStatus;

	/*--- vars for flow control of the operation ---*/
	_cword					Records;						/*--- Anzahl der Records ---*/
	unsigned				SimIndications;					/*--- Anzahl der benötigten Indications von der Sim ---*/
	unsigned				BytesPerIndication;				/*--- Bytes pro Indication zur Applikation ---*/
	unsigned				BytesInLastIndication;			/*--- Anzahl der Bytes, die in der letzten Indication übertragen werden ---*/
	unsigned				IndicationIdx;					/*--- Nummer der aktuellen Indication ---*/

	/*--- Daten für Generic Cmd Req ---*/
	T_MI_SI_GENERIC_CMD_REQ	mi_si_generic_cmd_req;
};

enum _GapiTimerStatus {
	T_NULL,
	T_ACTIV,
	T_ELLAPSED
};

enum _GenericCmdOriginator {
	READ_SIM_DATA,
	SIM_FILE_STATUS, 
	NO_ORIGINATOR
};

struct _GenericCmdProp {					
	unsigned int Timer;
	enum _GenericCmdOriginator Originator;
};

extern struct _GenericCmdProp		gGenericCmdProp; 
extern struct _ReadSimData			gSimData;

enum _EventReadSimData {
	EVENT_READ_SIM_DATA_REQ,
	EVENT_GENERIC_CMD_IND,
};

enum _StatusReadSimData {
	S_NULL,							/*--- Intialzustand, ReadSimData -> >>>ReqSimFileStatus -> S_WAIT_FOR_FILE_STATUS ---*/
	S_WAIT_FOR_FILE_STATUS,			/*--- IndSimFileStatus i.O. -> ReqReadSimData() -> S_WAIT_FOR_DATA_IND ---*/
	S_WAIT_FOR_SIM_DATA_IND,		/*--- IndReadSimData -> if ( complete ) -> S_NULL else S_WAIT_FOR_DATA_IND ---*/
};

extern void RouteGenericCmdInd( T_MI_SI_GENERIC_CMD_IND *MessStruct );
extern _cword ReadSimDataEventHandler( enum _EventReadSimData Event, unsigned P1 );
extern unsigned SetupReadSimData( T_MI_SI_GENERIC_CMD_REQ	*mi_si_generic_cmd_req );
extern void ResetReadSimData( );

/*--- ??????????????? ---*/

extern struct _GApiGetServiceStateInd	*gpGApiGetServiceStateInd;

extern struct _GApiSimPresentInfo		*gpGApiSimPresentInfo;
extern struct _GApiSimPresentInfo		gNoMemGApiSimPresentInfo;
extern struct _GApiGetAvailPlmnsInd		*gpGApiGetAvailPlmnsInd;
extern struct _GApiSetPlmnModeInd		*gpGApiSetPlmnModeInd;
extern struct _GApiSimFileStatusInd		*gpGApiSimFileStatusInd;
extern struct _GApiReadSimDataInd		*gpGApiReadSimDataInd;
extern struct _GApiUpdateSimDataInd		*gpGApiUpdateSimDataInd;
extern struct _GApiSimHandlePinInd		*gpGApiSimHandlePinInd;
extern struct _GApiReceiveCBMsgInd		*gpGApiReceiveCBMsgInd;
extern struct _GApiSendSmsInd			*gpGApiSendSmsInd;

extern struct _ReadSimData				gSimData;					/*--- Storage of data required for Read Sim handling ---*/
extern struct _GetServiceStateInd		gServiceState;					/*--- ...						for Get Service State ---*/

extern _cword							gSimPresence;

extern unsigned							gPendingGenericCmdReq;

/*-------------------------------------------------------------------------------------*\
 * exported functions
\*-------------------------------------------------------------------------------------*/

extern unsigned char		   *BuildCStruct(unsigned char * pDest, const unsigned char *pSrc, unsigned Len);
extern unsigned char		   *ReadCStruct( unsigned char *pDest,  unsigned char *pSrc );
extern unsigned short			GetCStructLen( unsigned char *pCStruct );

extern unsigned char			GetPin( unsigned char *pDestBuf, _cstruct *pSrcBuf );

extern BOOL						UpdateServiceState( T_MI_REGISTRATION_STATE RegState, T_MI_PLMN Plmn, T_MI_REG_REJECT_CAUSE RegRejCause );

extern unsigned int				SetGapiTimer( unsigned int *TimerVar, unsigned int TimerOffset );
extern enum _GapiTimerStatus	GetGapiTimerStatus( unsigned int *TimerVar );
extern void						ResetGapiTimer( unsigned int *TimerVar );

extern void						InitialIndications(void);

extern unsigned short			ReqGetServiceState( _cword ApplId );
extern void						IndActiveGetServiceState( );

extern unsigned int				ReqSimPresentInfo( _cword ApplId );
extern unsigned int				IndActiveSimPresentInfo(_cword SimPresenceIndicator);


extern unsigned int				ReqSimFileStatus( 
									  _cword ApplId, 
									  struct _GApiSimFileStatusReq GapiReqSimFileStatus,
									  unsigned Originator );
extern BOOL						IndSimFileStatus(T_MI_SI_GENERIC_CMD_IND *mi_si_generic_cmd_ind);

extern unsigned int				ReqAvailPlmns(_cword ApplId, T_MI_PLMN_LIST_MODE plmn_list_mode);
extern void     				IndAvailPlmns(T_MI_MN_PLMN_LIST_CNF *mi_mn_plmn_list_cnf);

extern unsigned int				ReqSetPlmnMode( _cword ApplId, tPlmnStruct Plmn );
extern void						IndSetPlmnMode( T_MI_REG_REJECT_CAUSE RegRejCause, T_MI_PLMN Plmn );

extern unsigned short			ReqSimHandlePin(_cword ApplId, struct _SimHandlePinReq SimHandlePinReq);
extern unsigned int				IndSimChvVerify( T_MI_SI_CHV_VERIFY_IND *MessStruct );
extern unsigned int				IndSimChvEnDisable( T_MI_SI_CHV1_DISABLE_IND *MessStruct );

extern void						IndReadSimDataTranspFile( );

extern unsigned short			ReqUpdateSimData( _cword ApplId, struct _UpdateSimDataReq UpdateSimDataReq );

extern unsigned short			ReqSendSMS( _cword ApplId, struct _SendSMSReq SendSMSReq, unsigned char *TPMsgRef );
extern void						IndSendSms( T_MI_MN_SMS_SEND_PDU_REJ *mi_mn_sms_send_pdu_rej );

extern unsigned short			ReqReceiveCBMsg( unsigned char *MsgIdList, unsigned char *DcsList );
extern void						IndReceiveCBMsg( T_MI_MN_SMS_CB_DATA_IND *mi_mn_sms_cb_data_ind );

#endif /* _GAPI_FACFUNC_H_ */
