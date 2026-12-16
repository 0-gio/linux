/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

#ifndef _d3n_fac_mcid_h_
#define _d3n_fac_mcid_h_

#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_facility.h"

#if defined(SUPPL_SERVICES_NT) && defined(MCID_NT)
/*--------------------------------------------------------------------------*/

enum D3N_MCID_Operation_t_ {
    MCID_OP_Request = 3,
};
typedef enum D3N_MCID_Operation_t_ D3N_MCID_Operation_t;

#if defined (MCID_NT)
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_MCID_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_MCID_SendReturnResult(D3N_FacilityData_t *FacilityData);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void D3N_MCID_SendReturnError(D3N_FacilityData_t *FacilityData, D3N_SupplServices_t ErrorObjID, unsigned ErrorValue);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_MCID_SendIndication(D3N_FacilityData_t *FacilityData);


#endif /* #if defined (MCID_NT) */

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#endif /* #if defined(SUPPL_SERVICES_NT) && defined(MCID_NT) */

#endif /* #ifndef _d3n_fac_mcid_h_ */
