/******************************************************************************
**
** FILE NAME    : ifx_ppa_api_pwm.c
** PROJECT      : UEIP
** MODULES      : PPA API (Power Management APIs)
**
** DATE         : 16 DEC 2009
** AUTHOR       : Shao Guohua
** DESCRIPTION  : PPA Protocol Stack Power Management API Implementation
** COPYRIGHT    : Copyright (c) 2006
**          Infineon Technologies AG
**          Am Campeon 1-12, 85579 Neubiberg, Germany
**
**   Any use of this software is subject to the conclusion of a respective
**   License agreement. Without such a License agreement no rights to the
**   software are granted
**
** HISTORY
** $Date        $Author              $Comment
** 16 DEC 2009  Shao Guohua          Initiate Version
*******************************************************************************/
/*!
  \defgroup IFX_PPA_API_PWM PPA API Power Management functions
  \ingroup IFX_PPA_API
  \brief IFX PPA API Power Management functions
*/

/*!
 \file ifx_ppa_api_pwm.c
 \ingroup IFX_PPA_API
 \brief source file for PPA API Power Management
*/
#include <linux/autoconf.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <asm/time.h>

//PMCU specific Head File
#include <ifx_types.h>
#include <ifx_pmcu.h>

//PPA Specific Head File
#include <net/ifx_ppa_api.h>
#include <net/ifx_ppa_ppe_hal.h>
#include "ifx_ppa_api_misc.h"
#include "ifx_ppa_api_netif.h"
#include "ifx_ppa_api_session.h"
#include "ifx_ppa_stack_al.h"
#include "ifx_ppa_api_pwm.h"
#include "ifx_ppa_api_pwm_logic.h"


 
/*! 
 \brief the callback function by pmcu to request PPA Power Mangement to change to new state
    \param pmcuState This parameter is a PMCU state.
    \return IFX_PMCU_RETURN_SUCCESS Set Power State successfully
    \return IFX_PMCU_RETURN_ERROR   Failed to set power state.
    \return IFX_PMCU_RETURN_DENIED  Not allowed to operate power state
    \ingroup IFX_PPA_API_PWM
 */
static PPA_PWM_RETURN_t ppa_pwm_state_set(PPA_PWM_STATE_t pmcuState)
{
    if( ppa_pwm_set_current_state(pmcuState, 0) == IFX_SUCCESS )
        return IFX_PMCU_RETURN_SUCCESS;
    else 
        return IFX_PMCU_RETURN_DENIED;
}

 
/*!  
 \brief the callback function by pmcu to get PPA current Power management state
    \param pmcuState Pointer to return power state.
    \return IFX_PMCU_RETURN_SUCCESS Set Power State successfully
    \return IFX_PMCU_RETURN_ERROR   Failed to set power state.
    \return IFX_PMCU_RETURN_DENIED  Not allowed to operate power state
    \ingroup IFX_PPA_API_PWM
 */
static PPA_PWM_RETURN_t ppa_pwm_state_get(PPA_PWM_STATE_t *pmcuState)
{
    if( pmcuState )
        *pmcuState = ppa_pwm_get_current_status(0);
    
    return IFX_PMCU_RETURN_SUCCESS;
}



/*!  
 \brief callback function by pmcu before a state change
    \param   pmcuModule      Module
    \param   newState        New state
    \param   oldState        Old state
    \return IFX_PMCU_RETURN_SUCCESS Set Power State successfully
    \return IFX_PMCU_RETURN_ERROR   Failed to set power state.
    \ingroup IFX_PPA_API_PWM
 */
static PPA_PWM_RETURN_t  ifx_ppa_pwm_prechange(IFX_PMCU_MODULE_t pmcuModule, PPA_PWM_STATE_t newState, PPA_PWM_STATE_t oldState)
{
    return IFX_PMCU_RETURN_SUCCESS;
}


/*!  
 \brief callback function by pmcu after a state change
    \param   pmcuModule      Module
    \param   newState        New state
    \param   oldState        Old state
    \return IFX_PMCU_RETURN_SUCCESS Set Power State successfully
    \return IFX_PMCU_RETURN_ERROR   Failed to set power state.
    \ingroup IFX_PPA_API_PWM
 */
PPA_PWM_RETURN_t ifx_ppa_pwm_postchange(IFX_PMCU_MODULE_t pmcuModule, PPA_PWM_STATE_t newState, PPA_PWM_STATE_t oldState)
{
    return IFX_PMCU_RETURN_SUCCESS;
}


/*!  
    \brief callback function when pmcu is destroyed
    \return 
    \ingroup IFX_PPA_API_PWM
 */
static PPA_PWM_RETURN_t ifx_ppa_pwm_pmcu_destroy_notice(void)
{
    return IFX_PMCU_RETURN_SUCCESS;
}


/*!  
    \brief request to change state to pmcu
    \param   newState       New state
    \param   oldState        Old state
    \return IFX_PMCU_RETURN_SUCCESS Set Power State successfully
    \return IFX_PMCU_RETURN_ERROR   Failed to set power state.
    \return IFX_PMCU_RETURN_DENIED  Not allowed to operate power state
    \ingroup IFX_PPA_API_PWM
 */
int32_t ifx_ppa_pwm_state_req_to_pmcu (PPA_PWM_STATE_t newState, PPA_PWM_STATE_t oldState ) 
{
    PPA_PWM_MODULE_STATE_t pmcuState;

    memset( &pmcuState, 0, sizeof(pmcuState) );
    
    pmcuState.pmcuModule = IFX_PMCU_MODULE_PPE;
    pmcuState.pmcuState = newState;

    return ifx_pmcu_state_req( pmcuState);
}

  
 /*! 
      \brief Init PPA Power management
       \return none 
       \ingroup IFX_PPA_API_PWM
*/
void ifx_ppa_pwm_init(void)
{
    IFX_PMCU_REGISTER_t pmcuRegister;
    IFX_PMCU_MODULE_INFO_t pmcuInfo;
    ppa_pwm_logic_init();
    
    memset (&pmcuRegister, 0, sizeof(pmcuRegister));
    memset (&pmcuInfo, 0, sizeof(pmcuInfo));
    
    pmcuRegister.pmcuModule=IFX_PMCU_MODULE_PPE;
    pmcuRegister.pmcuModuleNr = 0;
    
    /* Register callback function for PMCU*/
    pmcuRegister.ifx_pmcu_state_req = ppa_pwm_state_set;
    pmcuRegister.ifx_pmcu_state_get = ppa_pwm_state_get;
    pmcuRegister.pre= ifx_ppa_pwm_prechange;
    pmcuRegister.post=ifx_ppa_pwm_postchange;
    pmcuRegister.ifx_pmcu_destroy = ifx_ppa_pwm_pmcu_destroy_notice;
    
    if( ifx_pmcu_register ( &pmcuRegister ) != IFX_SUCCESS )
    {  
        ppa_debug(DBG_ENABLE_MASK_ERR, "ppa pwm failed to ifx_pmcu_register\n");
        return ;
    }
    
    /* This is required to program PMCU with initial PPE state */
    pmcuInfo.pmcuModule=IFX_PMCU_MODULE_PPE;
    pmcuInfo.pmcuState=ppa_pwm_get_current_status(0);
    //ifx_pmcu_info ( &pmcuInfo );
    ppa_debug(DBG_ENABLE_MASK_PWM, "ppa pwm init ok !\n");
}

  
/*! 
      \brief Exit PPA Power management
       \return none 
       \ingroup IFX_PPA_API_PWM
*/
void ifx_ppa_pwm_exit(void)
{
    IFX_PMCU_REGISTER_t pmcuUnRegister;

    memset (&pmcuUnRegister, 0, sizeof(pmcuUnRegister));   
    pmcuUnRegister.pmcuModule = IFX_PMCU_MODULE_PPE; 
    pmcuUnRegister.pmcuModuleNr = 0;
    ifx_pmcu_unregister(&pmcuUnRegister);
    ppa_debug(DBG_ENABLE_MASK_PWM, "ppa pwm exit !\n");
}

#ifdef CONFIG_IFX_PPA_API_PWM_MODULE
    module_init(ifx_ppa_pwm_init);
    module_exit(ifx_ppa_pwm_exit);
#endif  //end of CONFIG_IFX_PPA_API_PWM_MODULE

