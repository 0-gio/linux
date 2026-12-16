/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_pm.h
   \remarks power management header file 
 ****************************************************************************/
#ifndef _IFX_ETHSW_PM_H_
#define _IFX_ETHSW_PM_H_

#include "ifx_ethsw_api.h"
#include <linux/sched.h>
#include <linux/kthread.h>

/******************************/
/* Local Macros & Definitions */
/******************************/
#define IFX_ETHSW_PHY_MAXNO 3
#define IFX_ETHSW_EXTERNAL_PHY_ID 4

/*********************************************/
/* Structure and Enumeration Type Defintions */
/*********************************************/
typedef enum {
    IFX_ETHSW_SWITCH_SM_STATE_INIT,
    IFX_ETHSW_SWITCH_SM_STATE_ENABLED,
    IFX_ETHSW_SWITCH_SM_STATE_DISABLED
} IFX_ETHSW_switchStateMachine_t;
typedef enum {
    IFX_ETHSW_PHY_SM_STATE_INIT,
    IFX_ETHSW_PHY_SM_STATE_ENABLED,
    IFX_ETHSW_PHY_SM_STATE_DISABLED
} IFX_ETHSW_PHY_stateMachine_t;

typedef enum {
    IFX_ETHSW_SWITCH_OPER_ALL_PHYS_DISABLED,
    IFX_ETHSW_SWITCH_OPER_ANY_PHY_ENABLED,
} IFX_ETHSW_switchOperation_t;

typedef enum {
    IFX_ETHSW_PHY_OPER_LINK_AVARIABLE,
    IFX_ETHSW_PHY_OPER_LINK_NOT_AVARIABLE,
} IFX_ETHSW_PHY_Operation_t;

typedef struct {
    IFX_ETHSW_switchStateMachine_t    ePrevState;
    IFX_ETHSW_switchStateMachine_t    eCurrState;
    IFX_ETHSW_switchOperation_t       eOperation;
} IFX_ETHSW_SWITCH_SM_t;

typedef struct {
    IFX_ETHSW_PHY_stateMachine_t  ePrevState;
    IFX_ETHSW_PHY_stateMachine_t  eCurrState;
    IFX_ETHSW_PHY_Operation_t     eOperation;
} IFX_ETHSW_PHY_SM_t;

typedef struct {
    IFX_void_t                  *pCoreDev;
    IFX_uint16_t                nSW_PollingTime;
    IFX_uint16_t                nPHY_PollingTime;
    IFX_uint16_t                nWaitingTime;
    IFX_uint8_t                 nPortNum;
    IFX_ETHSW_SWITCH_SM_t       sSwitch_SM;
    IFX_ETHSW_PHY_SM_t          sPHY_SM[IFX_ETHSW_PHY_MAXNO];
    IFX_boolean_t               bStateMachineEnable;
#ifndef IFXOS_SUPPORT 
    struct task_struct          *pSW_stateMachineThread;
    struct task_struct          *pPHY_stateMachineThread;
    wait_queue_head_t           SW_wait;
    wait_queue_head_t           PHY_wait;
#endif
    IFX_void_t                  *pPMPlatCTX;
} IFX_ETHSW_PM_CTX_t;

/************************/
/* Function Declaration */
/************************/
IFX_return_t IFX_ETHSW_PM_basicSwitchConfigSave(IFX_void_t);
IFX_return_t IFX_ETHSW_PM_basicSwitchConfigRestore(IFX_void_t);
IFX_return_t IFX_ETHSW_PM_fullSwitchConfigSave(IFX_void_t);
IFX_return_t IFX_ETHSW_PM_fullConfigRestore(IFX_void_t);
IFX_return_t IFX_ETHSW_PM_PMCU_activeStateSet(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_PMCU_automativeStateSet(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_PMCU_deactiveStateSet(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_SW_stateMachineCheck( IFX_ETHSW_PM_CTX_t *pSMCtx );
IFX_return_t IFX_ETHSW_PM_PHY_stateMachineCheck(IFX_ETHSW_PM_CTX_t *pSMCtx ) ;
IFX_boolean_t IFX_ETHSW_PM_allPHYs_DisableCheck(IFX_ETHSW_PM_CTX_t *pSMCtx);
IFX_return_t IFX_ETHSW_PM_SW_stateMachineOperationCheck(IFX_ETHSW_PM_CTX_t *pSMCtx) ;
IFX_return_t IFX_ETHSW_PM_PHY_linkPolling(IFX_ETHSW_PM_CTX_t *pSMCtx, IFX_uint8_t nPortID) ;
IFX_return_t IFX_ETHSW_PM_PHY_stateMachineOperationCheck(IFX_ETHSW_PM_CTX_t *pSMCtx ) ;
IFX_return_t IFX_ETHSW_PM_stateMachineStart(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_stateMachineStop(IFX_void_t *pCtx);
IFX_boolean_t IFX_ETHSW_PM_powerManegementStatusGet(IFX_void_t *pCtx);
IFX_void_t *IFX_ETHSW_PM_powerManegementInit(IFX_void_t *pDev, IFX_uint8_t nModuleNr);
IFX_return_t IFX_ETHSW_PM_powerManegementCleanUp(IFX_void_t *pCtx);

#endif    /* _IFX_ETHSW_PM_H_ */
