/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

#ifndef _d3n_fac_cf_h_
#define _d3n_fac_cf_h_

#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_facility.h"
#include "d3data.h"

#if defined(SUPPL_SERVICES_NT) && defined(CF_NT)
/*--------------------------------------------------------------------------*/

enum D3N_CF_Operation_t_ {
    CF_OP_ActivationDiversion = 7,
    CF_OP_DeactivationDiversion = 8,
    CF_OP_ActivationStatusNotificationDiversion = 9,
    CF_OP_DeactivationStatusNotificationDiversion = 10,
    CF_OP_InterrogationDiversion = 11,
    CF_OP_InterrogateServedUserNumbers = 17,
    CF_OP_DiversionInformation = 12,
    CF_OP_CallDeflection = 13,
    CF_OP_CallRerouteing = 14,
    CF_OP_DivertingLegInformation1 = 18,
    CF_OP_DivertingLegInformation2 = 15,
    CF_OP_DivertingLegInformation3 = 19
};
typedef enum D3N_CF_Operation_t_ D3N_CF_Operation_t;

enum D3N_CF_Error_t_ {
    CF_ERR_InvalidDivertedToNr = 12,
    CF_ERR_SpecialServiceNr = 14,
    CF_ERR_DiversionToServedUserNr = 15,
    CF_ERR_IncomingCallAccepted = 23,
    CF_ERR_NumberOfDiversionsExceeded = 24,
    CF_ERR_NotActivated = 46,
    CF_ERR_RequestAlreadyAccepted = 48
};
typedef enum D3N_CF_Error_t_ D3N_CF_Error_t;

enum D3N_CF_Procedure_t_ {
    CF_PRO_Cfu = 0,
    CF_PRO_Cfb = 1,
    CF_PRO_Cfnr = 2
};
    
enum D3N_CF_DiversionReason_t_ {
    CF_DR_Unknown = 0,
    CF_DR_Cfu = 1,
    CF_DR_Cfb = 2,
    CF_DR_Cfnr = 3,
    CF_DR_CdAlerting = 4,
    CF_DR_CdImmediate = 5
};

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_CF_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende);
void      D3N_CF_HandleReject(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, unsigned ProblemType, unsigned ProblemValue);
void      D3N_CF_HandleTimer(D3N_FacilityData_t *FacilityData);

void D3N_CF_SendReturnResult(D3N_FacilityData_t *FacilityData);
void D3N_CF_SendReturnError(D3N_FacilityData_t *FacilityData, unsigned ErrorValue);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3N_CF_Req(unsigned Controller, D3_CFINFO *CFInfo, unsigned CallHandle);



/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#endif /* #if defined(SUPPL_SERVICES_NT) && defined(CF_NT) */

#endif  /* #ifndef _d3n_fac_cf_h_ */
