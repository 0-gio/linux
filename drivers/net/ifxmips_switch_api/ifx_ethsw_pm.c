/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_pm.c
   \remarks implement power management function 
 *****************************************************************************/
#include <switch_api/ifx_ethsw_pm.h>

/********************/
/* Global Variables */
/********************/
//IFX_ETHSW_PM_CTX_t *gPMCtx[IFX_ETHSW_DEV_MAX];
IFX_ETHSW_PM_CTX_t *gPMCtx;

/******************************/
/* Local Macros & Definitions */
/******************************/
char IFX_ETHSW_switchSMString[][20] = {
    "INIT" /*  */,
    "ENABLED",
    "DISABLED",
};

char IFX_ETHSW_PHY_SMString[][20] = {
    "INIT",
    "ENABLED",
    "DISABLED",
};
#ifdef IFXOS_SUPPORT 
#define IFX_ETHSW_STACKSIZE 2048
#define IFX_ETHSW_PRIORITY  64
IFXOS_ThreadCtrl_t SW_ThrCntrl;
IFXOS_ThreadCtrl_t PHY_ThrCntrl;
#endif

/**********************/
/* External Variables */
/**********************/
extern unsigned int g_debug;
extern IFX_return_t IFX_ETHSW_switchStatusGet(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_ETHSW_switchDeviceEnable(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_ETHSW_switchDeviceDisable(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_ETHSW_portEnable(IFX_void_t *pPMCtx, IFX_uint8_t nPortID);
extern IFX_return_t IFX_ETHSW_allPHY_powerup(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_ETHSW_allPHY_powerdown(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_ETHSW_portDisable(IFX_void_t *pPMCtx, IFX_uint8_t nPortID);
extern IFX_boolean_t IFX_ETHSW_PHY_mediumDetectStatusGet(IFX_void_t *pDevCtx, IFX_uint8_t nPortID);
extern IFX_boolean_t IFX_ETHSW_portLinkStatusGet(IFX_void_t *pDevCtx, IFX_uint8_t nPortID);
extern IFX_return_t IFX_ETHSW_PM_PMCU_switchStateEnabledReport(IFX_void_t *pCtx);
extern IFX_return_t IFX_ETHSW_PM_PMCU_switchStateDisabledReport(IFX_void_t *pCtx);
extern IFX_return_t IFX_ETHSW_PM_PMCU_PHY_stateEnabledReport(IFX_void_t *pCtx);
extern IFX_return_t IFX_ETHSW_PM_PMCU_PHY_stateDisabledReport(IFX_void_t *pCtx);
extern IFX_return_t IFX_ETHSW_PM_PLAT_CleanUp(IFX_void_t *pCtx);
extern IFX_void_t *IFX_ETHSW_PM_PLAT_Init(IFX_void_t *pCtx, IFX_uint8_t nModuleNr);
IFX_return_t IFX_ETHSW_Kill_Proc(IFX_int32_t tid);
extern IFX_boolean_t IFX_ETHSW_Signal_Pending(IFX_void_t *pCtx);

/*****************/
/* Function Body */
/*****************/
/**
   This is the power management module function to process PMCU active state

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_activeStateSet(IFX_void_t *pCtx)
{
    IFX_uint8_t i;
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;

#ifdef DEBUG_PMCU
    IFXOS_PRINT_INT_RAW("\n%s[%d]: entering!\n\n",__func__,__LINE__);
#endif

    IFX_ETHSW_switchDeviceEnable(pPMCtx->pCoreDev);                   // switch enable
    IFX_ETHSW_allPHY_powerup(pPMCtx->pCoreDev);

    for (i=0; i<pPMCtx->nPortNum; i++)
    {
        IFX_ETHSW_portEnable(pPMCtx->pCoreDev, i);
    }

    pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_ENABLED;

    // state machine disable
    if (pPMCtx->bStateMachineEnable == IFX_TRUE)
    {
        IFX_ETHSW_PM_stateMachineStop(pPMCtx);
    }

    return IFX_SUCCESS;
}

/**
   This is the power management module function to process PMCU automatice state

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_automativeStateSet(IFX_void_t *pCtx)
{

    IFX_uint8_t i;
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;

#ifdef DEBUG_PMCU
    IFXOS_PRINT_INT_RAW("\n%s[%d]: entering!\n\n",__func__,__LINE__);
#endif

    IFX_ETHSW_switchDeviceEnable(pPMCtx->pCoreDev);                       // switch enable 

    for (i=0; i<pPMCtx->nPortNum; i++)
    {
        IFX_ETHSW_portEnable(pPMCtx->pCoreDev, i);
    }
    pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_ENABLED;

    // state machine enable
    if (pPMCtx->bStateMachineEnable == IFX_FALSE)
        IFX_ETHSW_PM_stateMachineStart(pPMCtx);

    return IFX_SUCCESS;
}

/**
   This is the power management module function to process PMCU deactive state

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_deactiveStateSet(IFX_void_t *pCtx)
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;
    IFX_ETHSW_switchDeviceDisable(pPMCtx->pCoreDev);                      // switch disable
    IFX_ETHSW_allPHY_powerdown(pPMCtx->pCoreDev);
    pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_DISABLED;
    // state machine disable
    if (pPMCtx->bStateMachineEnable == IFX_TRUE)
        IFX_ETHSW_PM_stateMachineStop(pPMCtx);
    return IFX_SUCCESS;

}

/**
   This is the power management module function to check switch state machine

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_SW_stateMachineCheck( IFX_ETHSW_PM_CTX_t *pPMCtx ) 
{
    IFX_ETHSW_switchStateMachine_t nPrevState = pPMCtx->sSwitch_SM.eCurrState;

    switch (nPrevState)
    {
        case IFX_ETHSW_SWITCH_SM_STATE_INIT:
             switch(pPMCtx->sSwitch_SM.eOperation)
             {
                case IFX_ETHSW_SWITCH_OPER_ALL_PHYS_DISABLED:
                     pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_DISABLED;
                     break;
                case IFX_ETHSW_SWITCH_OPER_ANY_PHY_ENABLED:
                     pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_ENABLED;
                     break;
             }
             break;
        case IFX_ETHSW_SWITCH_SM_STATE_ENABLED:
             switch(pPMCtx->sSwitch_SM.eOperation)
             {
                case IFX_ETHSW_SWITCH_OPER_ALL_PHYS_DISABLED:
                     pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_DISABLED;
                     break;
                case IFX_ETHSW_SWITCH_OPER_ANY_PHY_ENABLED:
                     pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_ENABLED;
                     break;
             }
             break;
        case IFX_ETHSW_SWITCH_SM_STATE_DISABLED:
             switch(pPMCtx->sSwitch_SM.eOperation)
             {
                case IFX_ETHSW_SWITCH_OPER_ALL_PHYS_DISABLED:
                     pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_DISABLED;
                     break;
                case IFX_ETHSW_SWITCH_OPER_ANY_PHY_ENABLED:
                     pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_ENABLED;
                     break;
             }
             break;
    }

    if (nPrevState != pPMCtx->sSwitch_SM.eCurrState)
    {
        if (g_debug == 1)
            IFXOS_PRINT_INT_RAW("Switch State was changed: %s to %s\n", IFX_ETHSW_switchSMString[nPrevState], IFX_ETHSW_switchSMString[pPMCtx->sSwitch_SM.eCurrState]);

        pPMCtx->sSwitch_SM.ePrevState = nPrevState;
        switch (pPMCtx->sSwitch_SM.eCurrState)
        {
            case IFX_ETHSW_SWITCH_SM_STATE_INIT:
                 IFXOS_PRINT_INT_RAW("IFX_ETHSW_SWITCH_SM_STATE_INIT Entry Action\n");
                 break;
            case IFX_ETHSW_SWITCH_SM_STATE_ENABLED:
                 IFX_ETHSW_switchDeviceEnable(pPMCtx->pCoreDev);
                 IFX_ETHSW_PM_PMCU_switchStateEnabledReport(pPMCtx->pPMPlatCTX); 
                 break;
            case IFX_ETHSW_SWITCH_SM_STATE_DISABLED:
                 IFX_ETHSW_switchDeviceDisable(pPMCtx->pCoreDev);
                 IFX_ETHSW_PM_PMCU_switchStateDisabledReport(pPMCtx->pPMPlatCTX); 
                 break;
        }
    }

    return IFX_SUCCESS;
}

/**
   This is the power management module function to check PHY state machine

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PHY_stateMachineCheck(IFX_ETHSW_PM_CTX_t *pPMCtx ) 
{
    IFX_ETHSW_PHY_stateMachine_t ePrevState;
    IFX_ETHSW_PHY_Operation_t eOperation;
    IFX_uint8_t nPortID;

    for (nPortID=0; nPortID<pPMCtx->nPortNum; nPortID++)
    {
        ePrevState = pPMCtx->sPHY_SM[nPortID].eCurrState;
        eOperation = pPMCtx->sPHY_SM[nPortID].eOperation;

        switch (ePrevState)
        {
            case IFX_ETHSW_PHY_SM_STATE_INIT:
                 switch(eOperation)
                 {
                    case IFX_ETHSW_PHY_OPER_LINK_AVARIABLE:
                         pPMCtx->sPHY_SM[nPortID].eCurrState = IFX_ETHSW_PHY_SM_STATE_ENABLED;
                         break;
                    case IFX_ETHSW_PHY_OPER_LINK_NOT_AVARIABLE:
                         pPMCtx->sPHY_SM[nPortID].eCurrState = IFX_ETHSW_PHY_SM_STATE_DISABLED;
                         break;
                 }
                 break;
            case IFX_ETHSW_PHY_SM_STATE_ENABLED:
                 switch(eOperation)
                 {
                    case IFX_ETHSW_PHY_OPER_LINK_AVARIABLE:
                         pPMCtx->sPHY_SM[nPortID].eCurrState = IFX_ETHSW_PHY_SM_STATE_ENABLED;
                         break;
                    case IFX_ETHSW_PHY_OPER_LINK_NOT_AVARIABLE:
                         pPMCtx->sPHY_SM[nPortID].eCurrState = IFX_ETHSW_PHY_SM_STATE_DISABLED;
                         break;
                 }
                 break;
            case IFX_ETHSW_PHY_SM_STATE_DISABLED:
                 switch(eOperation)
                 {
                    case IFX_ETHSW_PHY_OPER_LINK_AVARIABLE:
                         pPMCtx->sPHY_SM[nPortID].eCurrState = IFX_ETHSW_PHY_SM_STATE_ENABLED;
                         break;
                    case IFX_ETHSW_PHY_OPER_LINK_NOT_AVARIABLE:
                         pPMCtx->sPHY_SM[nPortID].eCurrState = IFX_ETHSW_PHY_SM_STATE_DISABLED;
                         break;
                 }
                 break;
        }

        if (ePrevState != pPMCtx->sPHY_SM[nPortID].eCurrState)
        {
            if (g_debug == 1)
                IFXOS_PRINT_INT_RAW("PHY[%d] State was changed: %s to %s\n", nPortID,  IFX_ETHSW_PHY_SMString[ePrevState], IFX_ETHSW_PHY_SMString[pPMCtx->sPHY_SM[nPortID].eCurrState]);

            pPMCtx->sPHY_SM[nPortID].ePrevState = ePrevState;
            switch (pPMCtx->sPHY_SM[nPortID].eCurrState)
            {
                case IFX_ETHSW_PHY_SM_STATE_INIT:
                     IFXOS_PRINT_INT_RAW("IFX_ETHSW_PHY_SM_STATE_INIT Entry Action\n");
                     break;
                case IFX_ETHSW_PHY_SM_STATE_ENABLED:
                     IFX_ETHSW_portEnable(pPMCtx->pCoreDev, nPortID);
                     IFX_ETHSW_PM_PMCU_PHY_stateEnabledReport(pPMCtx->pPMPlatCTX);
                     break;
                case IFX_ETHSW_PHY_SM_STATE_DISABLED:
                     IFX_ETHSW_portDisable(pPMCtx->pCoreDev, nPortID);
                     IFX_ETHSW_PM_PMCU_PHY_stateDisabledReport(pPMCtx->pPMPlatCTX);
                     break;
            }
        }
    } // for

    return IFX_SUCCESS;
}

/**
   This is the power management module function to check if all PHYs disable.

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_TRUE: if all PHYs disable
   - IFX_FALSE: if any PHY enable
*/
IFX_boolean_t IFX_ETHSW_PM_allPHYs_DisableCheck(IFX_ETHSW_PM_CTX_t *pPMCtx)
{
    IFX_boolean_t result = IFX_TRUE;
    IFX_uint32_t i;
    for (i=0; i<pPMCtx->nPortNum; i++)
    {
        if (pPMCtx->sPHY_SM[i].eCurrState == IFX_ETHSW_PHY_SM_STATE_ENABLED)
        {
            result = IFX_FALSE;
            break;
        }
    }

    return result;
}

/**
   This is the power management module function to check switch state machine operation

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_SW_stateMachineOperationCheck(IFX_ETHSW_PM_CTX_t *pPMCtx) 
{

    IFX_boolean_t check;
    check = IFX_ETHSW_PM_allPHYs_DisableCheck(pPMCtx);

    if ( check == IFX_TRUE )
    {
        // check external phy
        check = IFX_ETHSW_portLinkStatusGet(pPMCtx->pCoreDev, IFX_ETHSW_EXTERNAL_PHY_ID); 
        if ( check == IFX_FALSE )
        {
            pPMCtx->sSwitch_SM.eOperation = IFX_ETHSW_SWITCH_OPER_ALL_PHYS_DISABLED; 
            return IFX_SUCCESS;
        }
    }
    pPMCtx->sSwitch_SM.eOperation = IFX_ETHSW_SWITCH_OPER_ANY_PHY_ENABLED;

    return IFX_SUCCESS;

}

/**
   This is the power management module function to poll the phy link status

   \param pDevCtx  This parameter is a pointer to the power management device context.
   \param nPortID  This parameter is a port id.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PHY_linkPolling(IFX_ETHSW_PM_CTX_t *pPMCtx, IFX_uint8_t nPortID) 
{
    IFX_boolean_t LinkAvariable;

    // make sure Switch/PHY enable
    IFX_ETHSW_PM_fullConfigRestore();
    //IFX_ETHSW_PM_PMCU_switchStateReport(pPMCtx->pPMPlatCTX); 

    LinkAvariable = IFX_ETHSW_PHY_mediumDetectStatusGet(pPMCtx->pCoreDev, nPortID); 
    switch (LinkAvariable)
    {
        case IFX_TRUE:
             pPMCtx->sPHY_SM[nPortID].eOperation = IFX_ETHSW_PHY_OPER_LINK_AVARIABLE; 
             break;
        case IFX_FALSE:
             pPMCtx->sPHY_SM[nPortID].eOperation = IFX_ETHSW_PHY_OPER_LINK_NOT_AVARIABLE; 
             break;
    }
    
    return IFX_SUCCESS;
}

/**
   This is the power management module function to check PHY state machine operation

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PHY_stateMachineOperationCheck(IFX_ETHSW_PM_CTX_t *pPMCtx ) 
{
    IFX_uint32_t i;
    IFX_boolean_t wakeup_switch = IFX_FALSE;
    IFX_boolean_t wakeup_phy[IFX_ETHSW_PHY_MAXNO];

    if (pPMCtx->nPortNum > IFX_ETHSW_PHY_MAXNO)
    {
        IFXOS_PRINT_INT_RAW("\n %s[%d]: error!\n",__func__,__LINE__);
    }

    for (i=0; i<pPMCtx->nPortNum; i++)
    {
        wakeup_phy[i] = IFX_FALSE;
    }

    // wake up switch if disbled
    if (IFX_ETHSW_switchStatusGet(pPMCtx->pCoreDev) == IFX_FALSE )
    {
       // IFX_ETHSW_PM_basicSwitchConfigRestore( );
       IFX_ETHSW_switchDeviceEnable(pPMCtx->pCoreDev); 
       wakeup_switch = IFX_TRUE;
    }

    // wake up PHY if disbled
    for (i=0; i<pPMCtx->nPortNum; i++)
    {
        switch (pPMCtx->sPHY_SM[i].eCurrState)
        {
            case IFX_ETHSW_PHY_SM_STATE_INIT:
                 break;
            case IFX_ETHSW_PHY_SM_STATE_ENABLED:
                 wakeup_phy[i] = IFX_FALSE;
                 break;
            case IFX_ETHSW_PHY_SM_STATE_DISABLED:
                 IFX_ETHSW_portEnable(pPMCtx->pCoreDev, i); 
                 wakeup_phy[i] = IFX_TRUE;
                 break;
        }
    }

    // wait for hardware status change
#ifdef IFXOS_SUPPORT 
    IFXOS_MSecSleep(pPMCtx->nWaitingTime);
#else
    sleep_on_timeout(&pPMCtx->PHY_wait, pPMCtx->nWaitingTime * HZ / 1000);
#endif

    for (i=0; i<pPMCtx->nPortNum; i++)
    {
        IFX_ETHSW_PM_PHY_linkPolling( pPMCtx, i );
    }

    if (wakeup_switch == IFX_TRUE)
         IFX_ETHSW_switchDeviceDisable(pPMCtx->pCoreDev); 

    for (i=0; i<pPMCtx->nPortNum; i++)
    {
      if (wakeup_phy[i] == IFX_TRUE)
      {
           IFX_ETHSW_portDisable(pPMCtx->pCoreDev, i); 
      }
    }

    return IFX_SUCCESS;
}

/**
   This is kernel thread for switch in the power management module

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
static int IFX_ETHSW_PM_SW_stateMachineThread(IFX_void_t *pCtx) 
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = gPMCtx;
    IFX_ETHSW_PM_SW_stateMachineOperationCheck( pPMCtx );
    IFX_ETHSW_PM_SW_stateMachineCheck( pPMCtx );

    for (;;) {
        IFX_ETHSW_PM_SW_stateMachineOperationCheck( pPMCtx );
        IFX_ETHSW_PM_SW_stateMachineCheck( pPMCtx );
#ifdef IFXOS_SUPPORT 
        IFXOS_MSecSleep(2000);
        if (IFX_ETHSW_Signal_Pending(current) == IFX_TRUE)
            break;
#else
        sleep_on_timeout(&pPMCtx->SW_wait, 2000 * HZ / 1000);
        if (kthread_should_stop())
            break;
#endif
    }
    return IFX_SUCCESS;
}

/**
   This is kernel thread for phy in the power management module

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
static int IFX_ETHSW_PM_PHY_stateMachineThread(IFX_void_t *pCtx) 
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = gPMCtx;

    for (;;) {
        IFX_ETHSW_PM_PHY_stateMachineOperationCheck( pPMCtx );
        IFX_ETHSW_PM_PHY_stateMachineCheck( pPMCtx );
#ifdef IFXOS_SUPPORT 
        IFXOS_MSecSleep(pPMCtx->nPHY_PollingTime);
        if (IFX_ETHSW_Signal_Pending(current) == IFX_TRUE)
            break;
#else
        sleep_on_timeout(&pPMCtx->PHY_wait, pPMCtx->nPHY_PollingTime * HZ / 1000);
        if (kthread_should_stop())
            break;
#endif
    }
    return IFX_SUCCESS;

}

/**
   This is the power management module function to start state machine

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/

IFX_return_t IFX_ETHSW_PM_stateMachineStart(IFX_void_t *pCtx)
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;

#ifdef DEBUG_PMCU
        IFXOS_PRINT_INT_RAW("\n%s[%d]: entering!\n\n",__func__,__LINE__);
#endif

#ifdef IFXOS_SUPPORT 
    IFXOS_ThreadInit(&SW_ThrCntrl, "SW_Thread", IFX_ETHSW_PM_SW_stateMachineThread, IFX_ETHSW_STACKSIZE, IFX_ETHSW_PRIORITY, pPMCtx, 0 ); 
    IFXOS_ThreadInit(&PHY_ThrCntrl, "PHY_Thread", IFX_ETHSW_PM_PHY_stateMachineThread, IFX_ETHSW_STACKSIZE, IFX_ETHSW_PRIORITY, pPMCtx, 0 ); 
#else

    // create SW-SM
    init_waitqueue_head(&pPMCtx->SW_wait);

    pPMCtx->pSW_stateMachineThread = kthread_create(IFX_ETHSW_PM_SW_stateMachineThread, IFX_NULL, "SW_stateMachineThread");

    if (IS_ERR(pPMCtx->pSW_stateMachineThread)) {
        return PTR_ERR(pPMCtx->pSW_stateMachineThread);
    }

    wake_up_process(pPMCtx->pSW_stateMachineThread);

    // create PHY-SM
    init_waitqueue_head(&pPMCtx->PHY_wait);

    pPMCtx->pPHY_stateMachineThread = kthread_create(IFX_ETHSW_PM_PHY_stateMachineThread, IFX_NULL, "PHY_stateMachineThread");

    if (IS_ERR(pPMCtx->pPHY_stateMachineThread)) {
        return PTR_ERR(pPMCtx->pPHY_stateMachineThread);
    }

    wake_up_process(pPMCtx->pPHY_stateMachineThread);
#endif

    // set bStateMachineEnable
    pPMCtx->bStateMachineEnable = IFX_TRUE;

    return IFX_SUCCESS;
}

/**
   This is the power management module function to stop state machine

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_stateMachineStop(IFX_void_t *pCtx)
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;

#ifdef DEBUG_PMCU
        IFXOS_PRINT_INT_RAW("\n%s[%d]: entering!\n\n",__func__,__LINE__);
#endif

#ifdef IFXOS_SUPPORT 
    IFX_ETHSW_Kill_Proc(SW_ThrCntrl.tid);
    IFXOS_ThreadShutdown(&SW_ThrCntrl, 3000);
    IFX_ETHSW_Kill_Proc(PHY_ThrCntrl.tid);
    IFXOS_ThreadShutdown(&PHY_ThrCntrl, 3000);
#else
    kthread_stop(pPMCtx->pSW_stateMachineThread);
    kthread_stop(pPMCtx->pPHY_stateMachineThread);
#endif

    pPMCtx->bStateMachineEnable = IFX_FALSE;

    return IFX_SUCCESS;
}

/**
   This is the power management module function to get pm status

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_TRUE: if enable
   - IFX_FALSE: if disable
*/
IFX_boolean_t IFX_ETHSW_PM_powerManegementStatusGet(IFX_void_t *pCtx)
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;
    return pPMCtx->bStateMachineEnable;
}

IFX_return_t IFX_ETHSW_PM_basicSwitchConfigSave(IFX_void_t)
{
    return IFX_SUCCESS;
}

IFX_return_t IFX_ETHSW_PM_basicSwitchConfigRestore(IFX_void_t)
{
    return IFX_SUCCESS;
}

IFX_return_t IFX_ETHSW_PM_fullSwitchConfigSave(IFX_void_t)
{
    return IFX_SUCCESS;
}

IFX_return_t IFX_ETHSW_PM_fullConfigRestore(IFX_void_t)
{
    return IFX_SUCCESS;
}

/**
   This is the power management module function for init

   \param pDevCtx  This parameter is a pointer to the power management device context.
   \param eDev This parameter is a device type.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_void_t *IFX_ETHSW_PM_powerManegementInit(IFX_void_t *pDev, IFX_uint8_t nModuleNr)
{
    IFX_ETHSW_PM_CTX_t *pPMCtx;
    IFX_uint8_t i;

#ifdef IFXOS_SUPPORT 
    pPMCtx = (IFX_ETHSW_PM_CTX_t*) IFXOS_BlockAlloc( sizeof (IFX_ETHSW_PM_CTX_t));
#else
    pPMCtx = (IFX_ETHSW_PM_CTX_t*) kmalloc (sizeof (IFX_ETHSW_PM_CTX_t), GFP_KERNEL);
#endif

    pPMCtx->pCoreDev = pDev;
    pPMCtx->nSW_PollingTime = SWITCH_POLLING_TIME_MIN;
    pPMCtx->nPHY_PollingTime = PHY_POLLING_TIME_MIN;
    pPMCtx->nWaitingTime = WAITING_TIME_MIN;
    pPMCtx->nPortNum = IFX_ETHSW_PHY_MAXNO;
    pPMCtx->sSwitch_SM.ePrevState = IFX_ETHSW_SWITCH_SM_STATE_INIT;
    pPMCtx->sSwitch_SM.eCurrState = IFX_ETHSW_SWITCH_SM_STATE_INIT;
    for(i=0; i<pPMCtx->nPortNum; i++)
    {
        pPMCtx->sPHY_SM[i].ePrevState = IFX_ETHSW_PHY_SM_STATE_INIT;
        pPMCtx->sPHY_SM[i].eCurrState = IFX_ETHSW_PHY_SM_STATE_INIT;
    }
    pPMCtx->bStateMachineEnable = IFX_FALSE;
#ifndef IFXOS_SUPPORT 
    pPMCtx->pSW_stateMachineThread = IFX_NULL;
    pPMCtx->pPHY_stateMachineThread = IFX_NULL;
#endif
    pPMCtx->pPMPlatCTX = IFX_ETHSW_PM_PLAT_Init(pPMCtx, nModuleNr);
    gPMCtx = pPMCtx;

    return pPMCtx;
}

/**
   This is the power management module function for cleanup.

   \param pDevCtx  This parameter is a pointer to the power management device context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_powerManegementCleanUp(IFX_void_t *pCtx)
{
    IFX_ETHSW_PM_CTX_t *pPMCtx = (IFX_ETHSW_PM_CTX_t *)pCtx;

    if (pPMCtx->bStateMachineEnable != IFX_FALSE)
    {
        IFX_ETHSW_PM_stateMachineStop(pPMCtx);
    }

    if (pPMCtx->pPMPlatCTX != IFX_NULL)
    {
        IFX_ETHSW_PM_PLAT_CleanUp(pPMCtx->pPMPlatCTX);    
    }

    if (pPMCtx != IFX_NULL)
    {
        kfree(pPMCtx);
        pPMCtx = IFX_NULL;
    }
    return IFX_SUCCESS;
}
