/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#ifndef _d3n_fac_mwi_h_
#define _d3n_fac_mwi_h_

#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_facility.h"

#if defined(SUPPL_SERVICES_NT) && defined(MWI_NT)
/*--------------------------------------------------------------------------*/
enum D3N_MWI_Operation_t_ {
    MWI_OP_Activate = 1,
    MWI_OP_Deactivate = 2,
    MWI_OP_Indicate = 3
};
typedef enum D3N_MWI_Operation_t_ D3N_MWI_Operation_t;

enum D3N_MWI_Error_t_ {
    MWI_ERR_InvalidReceivingUserNr = 10,
    MWI_ERR_ReceivingUserNotSubscribed = 11,
    MWI_ERR_ControllingUserNotRegistered = 12,
    MWI_ERR_IndicationNotDelivered = 13,
    MWI_ERR_MaxNumOfControllingUsersReached = 14,
    MWI_ERR_MaxNumOfActiveInstancesReached = 15
};
typedef enum D3N_MWI_Error_t_ D3N_MWI_Error_t;


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned Send_MWI_Indicate_Inv(unsigned Controller, 
                                 BYTE  *ReceivingUserNumber,
                                 BYTE  *ControllingUserNumber,
                                 _cword BasicService,
                                 long   NumberOfMessages,
                                 BYTE  *ControllingUserProvidedNumber,
                                 BYTE  *GeneralizedTime,
                                 _cword MessageReference,
                                 _cword MessageStatus);

#endif /* #if defined(SUPPL_SERVICES_NT) && defined(MWI_NT) */

#endif /* #ifndef _d3n_fac_mwi_h_ */
