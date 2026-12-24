/*--------------------------------------------------------------------------*\
    Modul : fac_new.h  created at  Wed 21-Jan-2004 13:58:13 by klinde
    $Id: d3n_fac_3pty.h 1.2 2006/10/16 17:09:44Z strevisany Exp $
    $Log: d3n_fac_3pty.h $
    Revision 1.2  2006/10/16 17:09:44Z  strevisany
    Revision 1.1  2005/08/03 18:12:43Z  strevisany
    Initial revision
\*--------------------------------------------------------------------------*/

#ifndef _d3n_fac_3pty_h_
#define _d3n_fac_3pty_h_

#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_facility.h"

#if defined(SUPPL_SERVICES_NT) && defined(PTY3_NT)
/*--------------------------------------------------------------------------*/

enum D3N_3PTY_Operation_t_ {
    PTY3_OP_Begin = 4,
    PTY3_OP_End = 5
};
typedef enum D3N_3PTY_Operation_t_ D3N_3PTY_Operation_t;


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_3PTY_HandleInvoke(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende);
void      D3N_3PTY_HandleReject(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, unsigned ProblemType, unsigned ProblemValue);
void      D3N_3PTY_HandleTimer (D3N_FacilityData_t *FacilityData);

void D3N_3PTY_SendReturnResult(D3N_FacilityData_t *FacilityData);
void D3N_3PTY_SendReturnError(D3N_FacilityData_t *FacilityData, unsigned ErrorValue);

void D3N_PTY3_AskForPermission(D3N_3PTY_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle);
int D3N_PTY3_Permission_Resp(unsigned Controller, D3N_3PTY_Operation_t Operation, unsigned HeldCallHandle, unsigned ActiveCallHandle);



/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#endif /* #if defined(SUPPL_SERVICES_NT) && defined(PTY3_NT) */

#endif  /* #ifndef _d3n_fac_3pty_h_ */
