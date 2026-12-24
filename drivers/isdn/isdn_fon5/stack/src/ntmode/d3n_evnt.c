
#include "d3n_debug.h"
#include "d2l_d3.h"
#include "d3n_const.h"
#include "d3n_handler.h"
#include "d3n_interface.h"
#include "manumain.h"
#include "d3n_capiinterface.h"

#if !defined(KILL_NT_MODE)

/*---------------------------------------------------------------------------*/
#define    TRC_CC(a,b)          D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_CC, a, b)
#define    TRC_D2(a,b)          D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_D2, a, b)
#define    TRC_INT(a,b)         D_PRINTF(DEBUG_ID_D3, DEBUG_SUBID_D3N_EVENTS_INT, a, b)

/*---------------------------------------------------------------------------*/
/*--- extern BOOL lm_init( s_d3_callbacks *p_d3_callbacks ); ---*/
/*--- extern void lm_exit( void ); ---*/

/*---------------------------------------------------------------------------*/
static D3N_MSGDATA  EmptyMsgData;

static int CALLBACK dl_establish_ind ( D2_HANDLE h_d2n );
static int CALLBACK dl_establish_cnf ( D2_HANDLE h_d2n );
static int CALLBACK dl_release_ind   ( D2_HANDLE h_d2n, DWORD reason );
static int CALLBACK dl_release_cnf   ( D2_HANDLE h_d2n );
static int CALLBACK dl_ph_akt_ind    ( D2_HANDLE h_d2n );
static int CALLBACK dl_data_ind      ( D2_HANDLE h_d2n, struct _kanal_transfer *p_transfer );
static int CALLBACK dl_ui_data_ind   ( D2_HANDLE h_d2n, struct _kanal_transfer *p_transfer );
static int CALLBACK dl_tei_changed   ( D2_HANDLE h_d2n, DWORD used_tei );
static int CALLBACK dl_error_ind     ( D2_HANDLE h_d2n, DWORD cause, DWORD add_info );

static s_d3_callbacks D3Callbacks = {
    dl_establish_ind,
    dl_establish_cnf,
    dl_release_ind,
    dl_release_cnf,
    dl_ph_akt_ind,
    dl_data_ind,
    dl_ui_data_ind,
    dl_tei_changed,
    dl_error_ind
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_EventsInit(void)
{
    memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
}    

#define MAX_NT_CONTROLLER   (NT_D_CHANNEL_MAX - NT_D_CHANNEL + 1)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_EventsInit_phase2(void)
{
    unsigned u;
    unsigned char ctrlr_ids[MAX_NT_CONTROLLER]; 
           
    for (u = 0; u < MAX_NT_CONTROLLER; u++) {
        ctrlr_ids[u] = ChM_CreateChanId(ChC_DChanId, u + D3N_GlobalData.FirstNtControllerOffset);
    } 
    if ( ! d2l_init( &D3Callbacks, D3N_GlobalData.NtControllerCount, ctrlr_ids, 11 )) {
        TRC_D2( DL_ERR, ("Fehler, d2_init fehlgeschlagen\n") );
        return D3NERR_init_error;
    }
    return 0;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_EventsExit(void) {
    d2l_exit( );
}

/*##########################################################################*\
#########################                         ############################
#########################   Events von Ebene 2    ############################
#########################                         ############################
\*##########################################################################*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_establish_ind  ( D2_HANDLE d2handle )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_ESTABLISH_IND: d2handle(0x%08x = c%u, h%u)\n", d2handle, 
                        ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle) ) );
    EventData.event = D3E_DL_ESTABLISH_IND;
    EventData.params.dl.d2handle = d2handle;
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_establish_cnf  ( D2_HANDLE d2handle )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_ESTABLISH_CNF: d2handle(0x%08x = c%u, h%u)\n", d2handle, 
                        ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle) ) );
    EventData.event = D3E_DL_ESTABLISH_CNF;
    EventData.params.dl.d2handle = d2handle;
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_release_ind    ( D2_HANDLE d2handle, DWORD reason )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_RELEASE_IND: d2handle(0x%08x = c%u, h%u) reason(0x%04x)\n", d2handle, 
                                ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle), reason) );
    EventData.event = D3E_DL_RELEASE_IND;
    EventData.params.dl.d2handle = d2handle;
    EventData.params.dl.reason = reason;
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_release_cnf    ( D2_HANDLE d2handle )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_RELEASE_CNF: d2handle(0x%08x = c%u, h%u)\n", d2handle, 
                        ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle) ) );
    EventData.event = D3E_DL_RELEASE_CNF;
    EventData.params.dl.d2handle = d2handle;
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_ph_akt_ind     ( D2_HANDLE d2handle )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_PH_AKT_IND: d2handle(0x%08x = c%u, h%u)\n", d2handle, 
                        ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle) ) );
    EventData.event = D3E_DL_PH_AKT_IND;
    EventData.params.dl.d2handle = d2handle;
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_data_ind       ( D2_HANDLE d2handle, struct _kanal_transfer *transfer )
{
    D3N_EventData_t EventData;

    //TRC_D2(DL_TRC, ("DL_DATA_IND: d2handle(0x%08x = c%u, h%u) transfer(0x%p) data(0x%p) len(%u)\n", 
    //                d2handle, ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle), 
    //                transfer, transfer->Data, transfer->Header.DataLength) );
    EventData.event = D3E_DL_DATA_IND;
    EventData.params.dl.d2handle = d2handle;
    EventData.params.dl.transfer = transfer;
#if defined(TRACE)
    D3N_EnqueueTraceData(D3N_ChanId + ExtractControllerFromD2handle(d2handle), 0x100, transfer->Data, transfer->Header.DataLength );
#endif /* #if defined(TRACE) */
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_ui_data_ind    ( D2_HANDLE d2handle, struct _kanal_transfer *transfer )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_UI_DATA_IND: d2handle(0x%08x = c%u, h%u) transfer(0x%p)\n", d2handle, 
                            ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle), transfer) );
    EventData.event = D3E_DL_UI_DATA_IND;
    EventData.params.dl.d2handle = d2handle;
    EventData.params.dl.transfer = transfer;
#if defined(TRACE)
    D3N_EnqueueTraceData(D3N_ChanId + ExtractControllerFromD2handle(d2handle), 0x100, transfer->Data, transfer->Header.DataLength );
#endif /* #if defined(TRACE) */
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_tei_changed    ( D2_HANDLE d2handle, DWORD used_tei )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_TEI_CHANGED: d2handle(0x%08x = c%u, h%u) used_tei(0x%08lx)\n", d2handle, 
                            ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle), used_tei) );
    EventData.event = D3E_DL_TEI_CHANGED;
    EventData.params.dl.d2handle = d2handle;
    EventData.params.dl.used_tei = used_tei;
    return (int)D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int CALLBACK dl_error_ind      ( D2_HANDLE d2handle, DWORD cause, DWORD add_info )
{
    D3N_EventData_t EventData;

    TRC_D2(DL_TRC, ("DL_ERROR_IND: d2handle(0x%08x = c%u, h%u) cause(0x%04x) add_info(0x%04x)\n", d2handle, 
                            ExtractControllerFromD2handle(d2handle), D2L_GET_D2N(d2handle), cause, add_info) );
    EventData.event = D3E_DL_ERROR_IND;
    EventData.params.dl.d2handle = d2handle;
    EventData.params.dl.cause = cause;
    EventData.params.dl.add_info = add_info;
    return (int)D3N_Handler(&EventData);
}


/*##########################################################################*\
#########################                         ############################
######################### Events von Call Control ############################
#########################                         ############################
\*##########################################################################*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_ALERTING_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_ALERTING_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_ALERTING_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_DISCONNECT_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_DISCONNECT_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_DISCONNECT_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_INFO_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_INFO_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_INFO_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_MORE_INFO_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_MORE_INFO_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_MORE_INFO_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_NOTIFY_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_NOTIFY_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_NOTIFY_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_USER_INFORMATION_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> D3N_NL_USER_INFORMATION_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_USER_INFORMATION_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_PROCEEDING_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_PROCEEDING_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_PROCEEDING_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_PROGRESS_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_PROGRESS_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_PROGRESS_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_REJECT_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_REJECT_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_REJECT_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_RELEASE_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_RELEASE_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_RELEASE_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_RESUME_REJECT_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_RESUME_REJECT_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_RESUME_REJECT_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_RESUME_RESP(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_RESUME_RESP(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_RESUME_RESP;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_SETUP_COMPLETE_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_SETUP_COMPLETE_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_SETUP_COMPLETE_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_SETUP_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_SETUP_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.params.nl.CallHandle = CallHandle;
    EventData.event = D3E_NL_SETUP_REQ;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_SETUP_RESP(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_SETUP_RESP(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_SETUP_RESP;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_STATUS_ENQUIRY_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_STATUS_ENQUIRY_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_STATUS_ENQUIRY_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_SUSPEND_REJECT_REQ(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_SUSPEND_REJECT_REQ(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_SUSPEND_REJECT_REQ;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
D3N_Error D3N_NL_SUSPEND_RESP(unsigned CallHandle, D3N_MSGDATA *d3msgdata)
{
    D3N_EventData_t EventData;

    TRC_CC(DL_TRC, ("--> NL_SUSPEND_RESP(0x%08x = c%u, h%u)\n", CallHandle, 
                            ExtractControllerFromCallhandle(CallHandle), CallHandle & CALLHANDLE_MASK) );
    memset(&EventData, 0, sizeof(D3N_EventData_t));
    EventData.event = D3E_NL_SUSPEND_RESP;
    EventData.params.nl.CallHandle = CallHandle;
    if (d3msgdata == NULL) {
        memset(&EmptyMsgData, 0, sizeof(D3N_MSGDATA));
        d3msgdata = &EmptyMsgData;                    
    }
    EventData.params.nl.d3msgdata = d3msgdata;
    return D3N_Handler(&EventData);
}

#endif /* #if !defined(KILL_NT_MODE) */
