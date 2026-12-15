/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

#ifndef _d3n_fac_ect_h_
#define _d3n_fac_ect_h_

#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_facility.h"

#if defined(SUPPL_SERVICES_NT) && defined(ECT_NT)
/*--------------------------------------------------------------------------*/

enum D3N_ECT_Operation_t_ {
    ECT_OP_EctLoopTest = 0, /* Entspricht eigentlich ObjID 6, wegen Überschneidung mit LocalValue 6 intern als 0 repräsentiert */
    ECT_OP_ExplicitEctExecute = 1,
    ECT_OP_RequestSubaddress = 2,
    ECT_OP_SubaddressTransfer = 3,
    ECT_OP_EctLinkidRequest = 4,
    ECT_OP_EctInform = 5,
    ECT_OP_EctExecute = 6
};
typedef enum D3N_ECT_Operation_t_ D3N_ECT_Operation_t;


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_ECT_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende);
void      D3N_ECT_HandleReject(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, unsigned ProblemType, unsigned ProblemValue);
void      D3N_ECT_HandleTimer(D3N_FacilityData_t *FacilityData);

void D3N_ECT_SendReturnResult(D3N_FacilityData_t *FacilityData);
void D3N_ECT_SendReturnError(D3N_FacilityData_t *FacilityData, D3N_SupplServices_t ErrorObjID, unsigned ErrorValue);

void D3N_ECT_AskForPermission(D3N_ECT_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle);
int D3N_ECT_Permission_Resp(unsigned Controller, D3N_ECT_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle);



/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#endif /* #if defined(SUPPL_SERVICES_NT) && defined(ECT_NT) */

#endif  /* #ifndef _d3n_fac_3pty_h_ */
