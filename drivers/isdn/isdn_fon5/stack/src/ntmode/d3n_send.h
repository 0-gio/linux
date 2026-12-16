
#ifndef _d3n_send_h_
#define _d3n_send_h_

#include "d3n_interface.h"
#include "d3n_const.h"
#include "d3n_scan.h"
#include "d3n_bchannel.h"
#include "ext.h"
#include "d2l.h"

/*---------------------------------------------------------------------------*/
#define DKANAL_KENN               0x80
#define BKANAL_KENN               0x00

/*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_ALERTING          (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_SETUP             (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call);
D3N_Error Send_D3N_MSG_SETUP_ACKNOWLEDGE (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_PROGRESS          (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_CONNECT           (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_CONNECT_ACKNOWLEDGE(unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata, unsigned IncludeCHI);
D3N_Error Send_D3N_MSG_CALL_PROCEEDING   (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_DISCONNECT        (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RELEASE           (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RELEASE_COMPLETE  (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_INFORMATION       (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_STATUS            (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_NOTIFY            (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_SUSPEND_ACKNOWLEDGE(unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_SUSPEND_REJECT    (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RESTART           (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RESTART_ACKNOWLEDGE (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RESUME_ACKNOWLEDGE(unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RESUME_REJECT     (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_HOLD_ACKNOWLEDGE  (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_HOLD_REJECT       (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RETRIEVE_ACKNOWLEDGE(unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_RETRIEVE_REJECT   (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_FACILITY          (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);
D3N_Error Send_D3N_MSG_USER_INFORMATION  (unsigned CallReference, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata);

D3N_Error Send_D3N_StoredSETUP           (D3N_CallData_t *Call);

/*---------------------------------------------------------------------------*/
void GenerateCAUSE(unsigned char *CAU, unsigned Cause);
void GeneratePRO(unsigned char *PRO, ProgressDescription_t Progress);
void GenerateCALL_STATE(unsigned char *CALL_STATE, CallState_Network_t State);
void GenerateCHI(unsigned char *CHI, D3N_ChannelUsage_t usage, BChannelData_t *BChanData, unsigned Exclusive);
void GenerateNOT(unsigned char *NOT, NotificationIndicator_t NotificationIndicator);
void GenerateDISP(unsigned char *DISP, char *DisplayMessage);

/*---------------------------------------------------------------------------*/
unsigned Send_NL_SETUP_IND      (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_DISCONNECT_IND (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_RESUME_IND     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_RELEASE_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_INFO_IND       (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_TIMEOUT_IND    (unsigned CallHandle, D3N_TIMER_t timer);
unsigned Send_NL_MORE_INFO_IND  (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_PROCEEDING_IND (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_ALERTING_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_CONNECT_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_PROGRESS_IND   (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_SUSPEND_IND    (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_NOTIFY_IND     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_STATUS_IND     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_USER_INFORMATION_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata);

unsigned Send_NL_SETUP_CONF     (unsigned CallHandle, D3N_MSGDATA *d3msgdata);
unsigned Send_NL_RELEASE_CONF   (unsigned CallHandle, D3N_MSGDATA *d3msgdata);

/*---------------------------------------------------------------------------*/
/* global -> individual */
D3N_Error Send_INT_ALERTING_REQ         (D3N_CallData_t *ICall);
D3N_Error Send_INT_CALL_PROC_REQ        (D3N_CallData_t *ICall);
D3N_Error Send_INT_CONNECT_REQ          (D3N_CallData_t *ICall);
D3N_Error Send_INT_END_PROCESS          (D3N_CallData_t *ICall);
D3N_Error Send_INT_INFO_REQ             (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_INFO_REQ_ToAllCES    (D3N_CallData_t *Call,  D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_RELEASE_REQ          (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_RELEASE_REQ_ToAllCES (D3N_CallData_t *Call,  D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_SETUP_ACK_REQ        (D3N_CallData_t *ICall);
/* individual -> global */
D3N_Error Send_INT_ALERTING_IND         (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_CALL_PROC_IND        (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_CONNECT_IND          (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_INFO_IND             (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_PROGRESS_IND         (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_RELEASE_IND          (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);
D3N_Error Send_INT_RELEASE_COMPLETE_IND (D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata);


/*---------------------------------------------------------------------------*/
#endif /* #ifndef _d3n_send_h_ */
