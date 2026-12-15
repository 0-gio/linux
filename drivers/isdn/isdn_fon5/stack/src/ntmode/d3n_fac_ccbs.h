/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

#ifndef _d3n_fac_ccbs_h_
#define _d3n_fac_ccbs_h_

#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_facility.h"
#include "d3data.h"

#if defined(SUPPL_SERVICES_NT) && defined(CCBS_NT)
/*--------------------------------------------------------------------------*/

enum D3N_CCBS_Operation_t_ {
    CCBS_OP_CallInfoRetain      = 1,
    CCBS_OP_CcbsRequest         = 2,
    CCBS_OP_CcbsDeactivate      = 3,
    CCBS_OP_CcbsInterrogate     = 4,
    CCBS_OP_CcbsErase           = 5,
    CCBS_OP_CcbsRemoteUserFree  = 6,
    CCBS_OP_CcbsCall            = 7,
    CCBS_OP_CcbsStatusRequest   = 8,
    CCBS_OP_CcbsFree            = 9,
    CCBS_OP_EraseCallLinkageID  = 10,
    CCBS_OP_CcbsStopAlerting    = 11
};
typedef enum D3N_CCBS_Operation_t_ D3N_CCBS_Operation_t;

enum D3N_CCBS_Error_t_ {
    CCBS_ERR_InvalidCallLinkageID   = 20,
    CCBS_ERR_InvalidCcbsReference   = 21,
    CCBS_ERR_LongTermDenial         = 22,
    CCBS_ERR_ShortTermDenial        = 23,
    CCBS_ERR_CcbsIsAlreadyActivated = 24,
    CCBS_ERR_AlreadyAccepted        = 25,
    CCBS_ERR_OutgoingCcbsQueueFull  = 26,
    CCBS_ERR_CallFailureReasonNotBusy = 27,
    CCBS_ERR_NotReadyForCall        = 28
};
typedef enum D3N_CCBS_Error_t_ D3N_CCBS_Error_t;

enum D3N_CCBS_EraseReason_t_ {
    CCBS_ER_normal_unspecified = 0,
    CCBS_ER_t_CCBS2_timeout = 1,
    CCBS_ER_t_CCBS3_timeout = 2,
    CCBS_ER_basic_call_failed = 3
};
    
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_CCBS_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende);
D3N_Error D3N_CCBS_HandleReturnResult(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Result,   BYTE *Ende);
void      D3N_CCBS_HandleReturnError(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Error,    BYTE *Ende);
void      D3N_CCBS_HandleReject(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, unsigned ProblemType, unsigned ProblemValue);
void      D3N_CCBS_HandleTimer(D3N_FacilityData_t *FacilityData);

void D3N_CCBS_SendReturnResult(D3N_FacilityData_t *FacilityData);
void D3N_CCBS_SendReturnError(D3N_FacilityData_t *FacilityData, unsigned ErrorValue);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3N_CCBS_Req(unsigned Controller, D3_CCBSINFO *CCBSInfo, unsigned CallHandle);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CCBS_CodeCallInfoRetain(unsigned CallLinkageID, int InvokeID, unsigned char *FAC);



/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#endif /* #if defined(SUPPL_SERVICES_NT) && defined(CCBS_NT) */

#endif  /* #ifndef _d3n_fac_ccbs_h_ */
