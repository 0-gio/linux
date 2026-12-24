
#include "basetype.h"
#include "d3n_debug.h"
#include "d3_etsi.h"
#include "d3n_send.h"
#include "d3n_const.h"
#include "d3n_liste.h"
#include "d3n_cause.h"
#include "d3n_handler.h"
#include "d3n_bchannel.h"
#include "d3n_interface.h"
#include "d3n_capiinterface.h"
#include "ext.h"
#include "d2l.h"
#include "d2l_d3.h"

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC_CC(a,b)          D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_CC, a, b)
#define    TRC_D2(a,b)          D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_D2, a, b)
#define    TRC_D3(a,b)          D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_D3, a, b)
#define    TRC_INT(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_INT, a, b)

extern unsigned FakeD2(MessageIndex_t Msg, unsigned cr, D2_HANDLE d2handle);
/*##########################################################################*\
########################                           ###########################
######################## Messages für Call Control ###########################
########################                           ###########################
\*##########################################################################*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_SETUP_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_SETUP_IND(%d)\n", CallHandle) );
    CC_NL_SETUP_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_DISCONNECT_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_DISCONNECT_IND(%d)\n", CallHandle) );
    CC_NL_DISCONNECT_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_RESUME_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_RESUME_IND(%d)\n", CallHandle) );
    CC_NL_RESUME_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_RELEASE_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_RELEASE_IND(%d)\n", CallHandle) );
    CC_NL_RELEASE_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_INFO_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_INFO_IND(%d)\n", CallHandle) );
    CC_NL_INFO_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_TIMEOUT_IND(unsigned CallHandle, D3N_TIMER_t timer)
{
    TRC_CC(DL_TRC, ("<-- NL_TIMEOUT_IND(%d)\n", CallHandle) );
    CC_NL_TIMEOUT_IND(CallHandle, timer);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_MORE_INFO_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_MORE_INFO_IND(%d)\n", CallHandle) );
    CC_NL_MORE_INFO_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_PROCEEDING_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_PROCEEDING_IND(%d)\n", CallHandle) );
    CC_NL_PROCEEDING_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_ALERTING_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_ALERTING_IND(%d)\n", CallHandle) );
    CC_NL_ALERTING_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_CONNECT_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_CONNECT_IND(%d)\n", CallHandle) );
    CC_NL_CONNECT_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_PROGRESS_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_PROGRESS_IND(%d)\n", CallHandle) );
    CC_NL_PROGRESS_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_SUSPEND_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_SUSPEND_IND(%d)\n", CallHandle) );
    CC_NL_SUSPEND_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_NOTIFY_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("NOTIFY_IND(%d)\n", CallHandle) );
    CC_NL_NOTIFY_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_STATUS_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_STATUS_IND(%d)\n", CallHandle) );
    CC_NL_STATUS_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_USER_INFORMATION_IND(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("USER_INFORMATION_IND(%d)\n", CallHandle) );
    CC_NL_USER_INFORMATION_IND(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_SETUP_CONF(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_SETUP_CONF(%d)\n", CallHandle) );
    CC_NL_SETUP_CONF(CallHandle, d3msgdata);
    return 0;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned Send_NL_RELEASE_CONF(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    TRC_CC(DL_TRC, ("<-- NL_RELEASE_CONF(%d)\n", CallHandle) );
    CC_NL_RELEASE_CONF(CallHandle, d3msgdata);
    return 0;
}

/*##########################################################################*\
#########################                         ############################
#########################    interne Messages     ############################
#########################                         ############################
\*##########################################################################*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_INFO_REQ_ToAllCES(D3N_CallData_t *Call, D3N_MSGDATA *d3msgdata)
{
    D3N_CallData_t *ICall;

    ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
    while (ICall != 0) {
        Send_INT_INFO_REQ(ICall, d3msgdata);
        ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
    }
    return D3NERR_ok;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_RELEASE_REQ_ToAllCES(D3N_CallData_t *Call, D3N_MSGDATA *d3msgdata)
{
    D3N_CallData_t *ICall;

    ICall = (D3N_CallData_t *)LI_Set(Call->IndividualCallsList, LI_FIRST);
    while (ICall != 0) {
        Send_INT_RELEASE_REQ(ICall, d3msgdata);
        ICall = (D3N_CallData_t *)LI_Next(Call->IndividualCallsList);
    }
    return D3NERR_ok;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_RELEASE_REQ(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_RELEASE_REQ(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_RELEASE_REQ;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_SETUP_ACK_REQ(D3N_CallData_t *ICall)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_SETUP_ACK_REQ(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_SETUP_ACK_REQ;
    EventData.params.intern.ICall = ICall;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_CALL_PROC_REQ(D3N_CallData_t *ICall)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_CALL_PROC_REQ(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_CALL_PROC_REQ;
    EventData.params.intern.ICall = ICall;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_ALERTING_REQ(D3N_CallData_t *ICall)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_ALERTING_REQ(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_ALERTING_REQ;
    EventData.params.intern.ICall = ICall;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_CONNECT_REQ(D3N_CallData_t *ICall)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_CONNECT_REQ(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_CONNECT_REQ;
    EventData.params.intern.ICall = ICall;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_INFO_REQ(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_INFO_REQ(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_INFO_REQ;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_END_PROCESS(D3N_CallData_t *ICall)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_END_PROCESS(%d)(0x%02X, %3d) ->\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_END_PROCESS;
    EventData.params.intern.ICall = ICall;
    return D3N_Handler(&EventData);
}



/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_RELEASE_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_RELEASE_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_RELEASE_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_RELEASE_COMPLETE_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_RELEASE_COMPLETE_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_RELEASE_COMPLETE_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_CONNECT_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_CONNECT_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_CONNECT_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_PROGRESS_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_PROGRESS_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_PROGRESS_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_INFO_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_INFO_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_INFO_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_ALERTING_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_ALERTING_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_ALERTING_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_INT_CALL_PROC_IND(D3N_CallData_t *ICall, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_INT(DL_TRC, ("    INT_CALL_PROC_IND(%d)(0x%02X, %3d) <-\n", ICall->GlobalCall->CallHandle, ICall->GlobalCall->cr, ICall->d2handle) );
    EventData.event = D3E_INT_CALL_PROC_IND;
    EventData.params.intern.ICall = ICall;
    EventData.params.intern.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}

/*##########################################################################*\
#########################                         ############################
#########################    Ebene 3 Messages     ############################
#########################                         ############################
\*##########################################################################*/

static unsigned IsDummyCR(unsigned cr)
{
    return cr == D3N_DUMMY_CALL_REFERENCE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static struct _kanal_transfer *D3N_InitD3Message ( unsigned CallReference, BYTE MessageTyp)
{
    struct _kanal_transfer *transfer;

    transfer = Transfer_Alloc();
    assert( transfer != NULL );
    if ( transfer == NULL ) {
        return 0;
    }
    transfer->Header.Kanal      = DKANAL_KENN;
    //transfer->Header.Kontroller = 0;

    transfer->Data[0] = D3N_PROTOCOL_N1;

    if ( IsDummyCR(CallReference) ) {
        transfer->Data[1] = 0;
        transfer->Data[2] = MessageTyp;
        transfer->Header.DataLength = 3;
    }
    else {
        transfer->Data[1] = 0x01;
        transfer->Data[2] = (BYTE) (CallReference ^ D3N_CALL_REFERENCE_FLAG);
        transfer->Data[3] = MessageTyp;
        transfer->Header.DataLength = 4;
    }

    return transfer;
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static D3N_Error D3N_SendD3Message(D2_HANDLE d2handle, struct _kanal_transfer *transfer)
{
    BOOL Result;

    assert( transfer != NULL );

    //TRC_D3(DL_TRC, ("D3N_SendD3Message: \n") );
#if defined(TRACE)
    D3N_EnqueueTraceData(D3N_ChanId + ExtractControllerFromD2handle(d2handle), 0x200, transfer->Data, transfer->Header.DataLength );
#endif /* #if defined(TRACE) */
    if ( (d2handle & 0x00ffffffu) == BROADCAST_D2N_HANDLE) {
        Result = d2l_dl_ui_data_req(d2handle, transfer);
        Transfer_Unlink(transfer);
    }
    else {
        Result = d2l_dl_data_req(d2handle, transfer);
        Transfer_Unlink(transfer);
    }

    if (Result) return D3NERR_ok;
    return D3NERR_dl_send_error;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void GenerateCALL_STATE(unsigned char *CALL_STATE, CallState_Network_t State)
{
    *CALL_STATE++   = IET_CALL_STATE;
    *CALL_STATE++   = 1;
    *CALL_STATE++   = (unsigned char)(State & 0x3f);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void GenerateCAUSE(unsigned char *CAU, unsigned Cause)
{
    *CAU++      = IET_CAUSE;
    if ( Cause == 0 )
        Cause = D3_NormalCallClearing;
    *CAU++      = 2;
    *CAU++      = (BYTE) 0x81; /* location: private network serving the local user */
    *CAU++      = (BYTE) (0x80 | Cause);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void GeneratePRO(unsigned char *PRO, ProgressDescription_t Progress)
{
    *PRO++      = IET_PROGRESS_INDICATOR;
    *PRO++      = 2;
    *PRO++      = (BYTE) 0x81; /* location: private network serving the local user */
    *PRO++      = (BYTE) (0x80 | Progress);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void GenerateCHI(unsigned char *CHI, D3N_ChannelUsage_t usage, BChannelData_t *BChanData, unsigned Exclusive)
{                                                                                       
    BChannel_t BChan;
    
    if (BChanData == NULL)
        BChan = D3N_NO_BCHAN;
    else
        BChan = BChanData->BChan;
        
    *CHI++ = IET_CHANNEL_IDENTIFICATION;
    *CHI++ = 1;

    if (usage == D3N_UseBChannel)
        *CHI = (BYTE)(0x80 | GetCHIFromBChan(BChan));
    else
        *CHI = (BYTE)(0x80 | usage);

    if (Exclusive && (usage == D3N_UseBChannel))
        *CHI |= (BYTE)0x08;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void GenerateNOT(unsigned char *NOT, NotificationIndicator_t NotificationIndicator)
{
    /* Kennung geändert zur Unterscheidung von selbstgenerierten Notifications gegenüber vom Bus durchgereichten */
    *NOT++      = 0; /*IET_NOTIFICATION_INDICATOR */
    *NOT++      = 1;
    *NOT++      = (BYTE)(NotificationIndicator | 0x80);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void GenerateDISP(unsigned char *DISP, char *DisplayMessage)
{
    unsigned len;

    *DISP++      = IET_DISPLAY;
    len = strlen(DisplayMessage);
    if (len > (IE_DISP_LEN - IE_HEADERLEN))
        len = IE_DISP_LEN - IE_HEADERLEN;
    *DISP++      = len;
    memcpy(DISP, DisplayMessage, len);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static struct _kanal_transfer *Append_IE(struct _kanal_transfer *transfer, BYTE *pIE)
{
    unsigned char *s;

    assert( transfer != NULL );
    assert( pIE != NULL );
    if (*pIE == 0) return transfer;
    s = transfer->Data + transfer->Header.DataLength;

    if (*pIE & 0x80) {
        /* single octet info Element */
        *s++ = (unsigned char)*pIE;
        transfer->Header.DataLength++;
    }
    else if ( pIE[1] != 0 ) {
        memcpy( s, pIE, pIE[1] + 2 );
        s += pIE[1] + 2;
        transfer->Header.DataLength += pIE[1] + 2;
    }
    return transfer;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static struct _kanal_transfer *Append_Data(struct _kanal_transfer *transfer, BYTE *pIEs)
{
    BYTE *s;

    assert( transfer != NULL );
    s = transfer->Data + transfer->Header.DataLength;

    if (pIEs[0] != 0)
    {
        memcpy( s, pIEs+1, pIEs[0] );
        s += pIEs[0];
        transfer->Header.DataLength += pIEs[0];
    }
    return transfer;
}

/*****************************************************************************\
\*****************************************************************************/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_ALERTING (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_ALERTING(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_ALERTING);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_Data(Msg, d3msgdata->FAC);
    Append_IE(Msg, d3msgdata->PRO);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->UU);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_CALL_PROCEEDING (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_CALL_PROCEEDING(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_CALL_PROCEEDING);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_Data(Msg, d3msgdata->FAC); /* Erweiterung, ermöglicht senden beliebiger Info Elemente */
    Append_IE(Msg, d3msgdata->PRO);
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_CONNECT (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_CONNECT(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_CONNECT);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_Data(Msg, d3msgdata->FAC);
    Append_IE(Msg, d3msgdata->PRO);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->DATE);
    Append_IE(Msg, d3msgdata->CONN);
    Append_IE(Msg, d3msgdata->CONN_SUB);
    Append_IE(Msg, d3msgdata->LLC);
    Append_IE(Msg, d3msgdata->UU);
    return D3N_SendD3Message (d2handle, Msg);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_CONNECT_ACKNOWLEDGE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata, unsigned IncludeCHI)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_CONNECT_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_CONNECT_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    if (IncludeCHI)
        Append_IE(Msg, d3msgdata->CHI);
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_DISCONNECT (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_DISCONNECT(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_DISCONNECT);
    if (Msg == 0) return D3NERR_alloc_error;
    if (!((d3msgdata->FAC[0] >= 4) && (d3msgdata->FAC[1] == IET_CAUSE))) {
        /* kein CAUSE im FacilityDataArray -> CAUSE Element hinzufügen */
        Append_IE(Msg, d3msgdata->CAUSE); /* mandatory */
    }
#if !defined(NDEBUG)
    else if (d3msgdata->CAUSE[0] != 0) {
        TRC_D3(DL_TRC, ("D3N_MSG_DISCONNECT: CAUSE im FacDataArray unterdrückt regulären CAUSE\n", cr, d2handle) );
    }
#endif
    Append_Data(Msg, d3msgdata->FAC);
    Append_IE(Msg, d3msgdata->PRO);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->UU);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_FACILITY (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_FACILITY(0x%02X, %3d) -->\n", cr, d2handle) );
	Msg = D3N_InitD3Message (cr, MT_FACILITY);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_Data(Msg, d3msgdata->FAC);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->CALLED);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_INFORMATION (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_INFORMATION(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_INFORMATION);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->SEND_COMP);
    Append_Data(Msg, d3msgdata->FAC); /* Erweiterung, ermöglicht senden beliebiger Info Elemente */
    Append_IE(Msg, d3msgdata->CAUSE);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->CALLED);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_NOTIFY (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_NOTIFY(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_NOTIFY);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_Data(Msg, d3msgdata->FAC); /* Erweiterung, ermöglicht senden beliebiger Info Elemente */
    Append_IE(Msg, d3msgdata->NOT);
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message(d2handle, Msg);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_PROGRESS(unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_PROGRESS(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_PROGRESS);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_Data(Msg, d3msgdata->FAC); /* Erweiterung, ermöglicht senden beliebiger Info Elemente */
    Append_IE(Msg, d3msgdata->CAUSE);
    Append_IE(Msg, d3msgdata->PRO);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->UU);
    return D3N_SendD3Message(d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RELEASE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RELEASE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RELEASE);
    if (Msg == 0) return D3NERR_alloc_error;
    if (!((d3msgdata->FAC[0] >= 4) && (d3msgdata->FAC[1] == IET_CAUSE))) {
        /* kein CAUSE im FacilityDataArray -> CAUSE Element hinzufügen */
        Append_IE(Msg, d3msgdata->CAUSE); /* mandatory */
        Append_IE(Msg, d3msgdata->CAUSE2);
        Append_Data(Msg, d3msgdata->FAC);
    }
    else {
        /* CAUSE im FacDataArray vorhanden */
        Append_Data(Msg, d3msgdata->FAC);
        Append_IE(Msg, d3msgdata->CAUSE2); /* CAUSE2 erst nach dem Hauptcause eintragen falls vorhanden */
#if !defined(NDEBUG)
        if (d3msgdata->CAUSE[0] != 0) {
            TRC_D3(DL_TRC, ("Send_D3N_MSG_RELEASE: CAUSE im FacDataArray unterdrückt regulären CAUSE\n", cr, d2handle) );
        }
#endif
    }
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->UU);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RELEASE_COMPLETE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RELEASE_COMPLETE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RELEASE_COMPLETE);
    if (Msg == 0) return D3NERR_alloc_error;
    if (!((d3msgdata->FAC[0] >= 4) && (d3msgdata->FAC[1] == IET_CAUSE))) {
        /* kein CAUSE im FacilityDataArray -> CAUSE Element hinzufügen */
        Append_IE(Msg, d3msgdata->CAUSE); /* mandatory when sent as a result of error handling condition */
    }
#if !defined(NDEBUG)
    else if (d3msgdata->CAUSE[0] != 0) {
        TRC_D3(DL_TRC, ("Send_D3N_MSG_RELEASE_COMPLETE: CAUSE im FacDataArray unterdrückt regulären CAUSE\n", cr, d2handle) );
    }
#endif
    Append_Data(Msg, d3msgdata->FAC);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->UU);
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RESTART (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RESTART(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RESTART);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->REST); /* mandatory */
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RESTART_ACKNOWLEDGE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RESTART_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RESTART_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->REST); /* mandatory */
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RESUME_ACKNOWLEDGE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RESUME_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RESUME_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI); /* mandatory */
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RESUME_REJECT (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RESUME_REJECT(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RESUME_REJECT);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CAUSE); /* mandatory */
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_SETUP (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_SETUP(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_SETUP);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->SEND_COMP);
    Append_IE(Msg, d3msgdata->BC); /* mandatory */
    Append_IE(Msg, d3msgdata->CHI);
    Append_Data(Msg, d3msgdata->FAC);
    Append_IE(Msg, d3msgdata->PRO);
    /* Network Specific Facilities bisher nicht unterstützt */
    Append_IE(Msg, d3msgdata->DISP);
    Append_IE(Msg, d3msgdata->CALLING);
    Append_IE(Msg, d3msgdata->CALLING_SUB);
    Append_IE(Msg, d3msgdata->CALLED);
    Append_IE(Msg, d3msgdata->CALLED_SUB);
    Append_IE(Msg, d3msgdata->LLC);
    Append_IE(Msg, d3msgdata->HLC);
    Append_IE(Msg, d3msgdata->UU);
    Call->SavedSetupMsg = (BYTE *)MEM_SubAlloc(NULL, Msg->Header.DataLength);
    if (Call->SavedSetupMsg == 0) {
        TRC_D3(DL_ERR, ("    D3N_MSG_SETUP: MEM_SubAlloc fehlgeschlagen\n") );
    	Call->SavedSetupLen = 0;
    } else {
    	memcpy(Call->SavedSetupMsg, Msg->Data, Msg->Header.DataLength);
    	Call->SavedSetupLen = Msg->Header.DataLength;
	}
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_StoredSETUP(D3N_CallData_t *Call)
{
    struct _kanal_transfer *Msg;

	if (Call->SavedSetupLen == 0)  return D3NERR_alloc_error;
    TRC_D3(DL_TRC, ("    D3N_MSG_SETUP-repeat(0x%02X, %3d) -->\n", Call->cr, Call->d2handle) );
    Msg = D3N_InitD3Message (Call->cr, MT_SETUP);
    if (Msg == 0) return D3NERR_alloc_error;
    memcpy(Msg->Data, Call->SavedSetupMsg, Call->SavedSetupLen);
    Msg->Header.DataLength = Call->SavedSetupLen;
    MEM_SubFree(NULL, Call->SavedSetupMsg);
    Call->SavedSetupMsg = 0;
    Call->SavedSetupLen = 0;
    return D3N_SendD3Message (Call->d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_SETUP_ACKNOWLEDGE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_SETUP_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_SETUP_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_IE(Msg, d3msgdata->PRO);
    //Append_IE(Msg, d3msgdata->UU); /* laut Spec hier nicht drin */
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_STATUS (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_STATUS(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_STATUS);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CAUSE); /* mandatory */
    Append_IE(Msg, d3msgdata->CALL_STATE); /* mandatory */
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_STATUS_ENQUIRY (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_STATUS_ENQUIRY(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_STATUS_ENQUIRY);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_SUSPEND_ACKNOWLEDGE(unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_SUSPEND_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_SUSPEND_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_SUSPEND_REJECT (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_SUSPEND_REJECT(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_SUSPEND_REJECT);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CAUSE); /* mandatory */
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_USER_INFORMATION (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_USER_INFORMATION(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_USER_INFORMATION);
    if (Msg == 0) return D3NERR_alloc_error;
    //Append_IE(Msg, IET_MORE_DATA, d3msgdata->);
    Append_IE(Msg, d3msgdata->UU); /* mandatory */
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_HOLD_ACKNOWLEDGE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_HOLD_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_HOLD_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_HOLD_REJECT (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_HOLD_REJECT(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_HOLD_REJECT);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CAUSE); /* mandatory */
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RETRIEVE_ACKNOWLEDGE (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RETRIEVE_ACKNOWLEDGE(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RETRIEVE_ACKNOWLEDGE);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CHI);
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error Send_D3N_MSG_RETRIEVE_REJECT (unsigned cr, D2_HANDLE d2handle, D3N_MSGDATA *d3msgdata)
{
    struct _kanal_transfer *Msg;

    TRC_D3(DL_TRC, ("    D3N_MSG_RETRIEVE_REJECT(0x%02X, %3d) -->\n", cr, d2handle) );
    Msg = D3N_InitD3Message (cr, MT_RETRIEVE_REJECT);
    if (Msg == 0) return D3NERR_alloc_error;
    Append_IE(Msg, d3msgdata->CAUSE);/* mandatory */
    Append_IE(Msg, d3msgdata->DISP);
    return D3N_SendD3Message (d2handle, Msg);
}

#endif /* #if !defined(KILL_NT_MODE) */
