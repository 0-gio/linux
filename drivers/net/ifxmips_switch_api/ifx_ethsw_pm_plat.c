/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_pm_plat.c
   \remarks implement power management function 
 *****************************************************************************/
#include <switch_api/ifx_ethsw_pm_plat.h>

IFX_ETHSW_PMPlatCTX_t *gPMPlatCtx[IFX_ETHSW_PMCU_MODULENR_MAX];
extern IFX_return_t IFX_PSB6970_switchStatusGet(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_PSB6970_switchDeviceEnable(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_PSB6970_switchDeviceDisable(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_PSB6970_portEnable(IFX_void_t *pPMCtx, IFX_uint8_t nPortID);
extern IFX_return_t IFX_PSB6970_allPHY_powerup(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_PSB6970_allPHY_powerdown(IFX_void_t *pDevCtx);
extern IFX_return_t IFX_PSB6970_portDisable(IFX_void_t *pPMCtx, IFX_uint8_t nPortID);
extern IFX_boolean_t IFX_PSB6970_PHY_mediumDetectStatusGet(IFX_void_t *pDevCtx, IFX_uint8_t nPortID);
extern IFX_boolean_t IFX_PSB6970_portLinkStatusGet(IFX_void_t *pDevCtx, IFX_uint8_t nPortID);
extern IFX_return_t IFX_ETHSW_PM_PMCU_activeStateSet(IFX_void_t *pCtx);
extern IFX_return_t IFX_ETHSW_PM_PMCU_automativeStateSet(IFX_void_t *pCtx);
extern IFX_return_t IFX_ETHSW_PM_PMCU_deactiveStateSet(IFX_void_t *pCtx);


/*****************/
/* Function Body */
/*****************/

/**
   This is the callback function to request pmcu state in the 
   power management hardware-dependent module

   \param pmcuModuleNr This parameter is a PMCU module number.
   \param pmcuState This parameter is a PMCU state.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_uint32_t IFX_ETHSW_PM_PMCU_stateRequest( IFX_uint8_t pmcuModuleNr, IFX_PMCU_STATE_t pmcuState)
{
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx;

    if (pmcuModuleNr >IFX_ETHSW_PMCU_MODULENR_MAX)
    {
        IFXOS_PRINT_INT_RAW("\n %s[%d]: error!\n\n",__func__,__LINE__);
        return (IFX_ERROR); 
    }

    pPMPlatCtx = gPMPlatCtx[pmcuModuleNr];

	/*			
      	Operation/PreState  D0	D1	D2	D3 
       		D0		        X	D0	D0	D0
       		D1		        X	X	D0	D0
       		D2		        SM	SM	X	SM
       		D3		        RST	RST	RST	X
    */
    switch(pmcuState) 
    {
        case IFX_PMCU_STATE_D0: // Ethernet switch active
             IFXOS_DBG_PRINT_USR("IFX_PMCU_STATE_D0\n");
             //if (pPMPlatCtx->ePMCU_State == IFX_PMCU_STATE_D3)
                //IFX_ETHSW_switchGPIO_Set();
             IFX_ETHSW_PM_PMCU_activeStateSet(pPMPlatCtx->pPMCtx);
             break;
        case IFX_PMCU_STATE_D1: // Not Applicable
             IFXOS_DBG_PRINT_USR("Not Applicable\n");
             //if (pPMPlatCtx->ePMCU_State == IFX_PMCU_STATE_D3)
                //IFX_ETHSW_switchGPIO_Set();
             break;
        case IFX_PMCU_STATE_D2: // Automatic traffic detection
             IFXOS_DBG_PRINT_USR("IFX_PMCU_STATE_D2\n");
             //if (pPMPlatCtx->ePMCU_State == IFX_PMCU_STATE_D3)
                //IFX_ETHSW_switchGPIO_Set();
             IFX_ETHSW_PM_PMCU_automativeStateSet(pPMPlatCtx->pPMCtx);
             break;
        case IFX_PMCU_STATE_D3: // Ethernet switch disabled
             IFXOS_DBG_PRINT_USR("IFX_PMCU_STATE_D3\n");
             IFX_ETHSW_PM_PMCU_deactiveStateSet(pPMPlatCtx->pPMCtx);
             //if (pPMPlatCtx->ePMCU_State != IFX_PMCU_STATE_D3)
                 //IFX_ETHSW_switchGPIO_Clear();
             break;
    }
    pPMPlatCtx->ePMCU_State = pmcuState;

    return IFX_SUCCESS;
}

/**
   This is the callback function to get pmcu state in the 
   power management hardware-dependent module

   \param pmcuModuleNr This parameter is a PMCU module number

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_PMCU_STATE_t IFX_ETHSW_PM_PMCU_stateGet( IFX_uint8_t pmcuModuleNr )
{
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx;
    IFX_PMCU_STATE_t state;

    if (pmcuModuleNr >IFX_ETHSW_PMCU_MODULENR_MAX)
    {
        IFXOS_PRINT_INT_RAW("\n %s[%d]: error!\n\n",__func__,__LINE__);
        return (IFX_ERROR); 
    }
    pPMPlatCtx = gPMPlatCtx[pmcuModuleNr];
    state = pPMPlatCtx->ePMCU_State;
 
    return state;
}

/**
   This is the power management hardware-dependent module fucntion to report PHY enable state .

   \param pDevCtx  This parameter is a pointer to the IFX_ETHSW_PMPlatCTX_t context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_PHY_stateEnabledReport(IFX_void_t *pCtx)
{
#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    IFX_PMCU_INFO_t pmcuInfo;
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx = (IFX_ETHSW_PMPlatCTX_t *)pCtx;

    pmcuInfo.pmcuModule = IFX_PMCU_MODULE_SWITCH; 
    pmcuInfo.pmcuModuleNr = pPMPlatCtx->nModuleNr;
    pmcuInfo.pmcuState = IFX_PMCU_STATE_D0;
    pmcuInfo.pmcuEvent = IFX_PMCU_EVENT_ACTIVATED;

    ifx_pmcu_info(&pmcuInfo);
#endif
    return IFX_SUCCESS;
}

/**
   This is the power management hardware-dependent module fucntion to report PHY disable state .

   \param pDevCtx  This parameter is a pointer to the IFX_ETHSW_PMPlatCTX_t context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_PHY_stateDisabledReport(IFX_void_t *pCtx)
{
#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    IFX_PMCU_INFO_t pmcuInfo;
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx = (IFX_ETHSW_PMPlatCTX_t *)pCtx;

    pmcuInfo.pmcuModule = IFX_PMCU_MODULE_SWITCH; 
    pmcuInfo.pmcuModuleNr = pPMPlatCtx->nModuleNr;
    pmcuInfo.pmcuState = IFX_PMCU_STATE_D3;
    pmcuInfo.pmcuEvent = IFX_PMCU_EVENT_DEACTIVATED;

    ifx_pmcu_info(&pmcuInfo);
#endif

    return IFX_SUCCESS;
}

/**
   This is the power management hardware-dependent module fucntion to report port state .

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_portStateReport(IFX_void_t)
{
    // XXX
    return IFX_SUCCESS;
}

/**
   This is the power management hardware-dependent module fucntion to report switch enable state .

   \param pDevCtx  This parameter is a pointer to the IFX_ETHSW_PMPlatCTX_t context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_switchStateEnabledReport(IFX_void_t *pCtx)
{
#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    IFX_PMCU_INFO_t pmcuInfo;
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx = (IFX_ETHSW_PMPlatCTX_t *)pCtx;

    pmcuInfo.pmcuModule = IFX_PMCU_MODULE_SWITCH; 
    pmcuInfo.pmcuModuleNr = pPMPlatCtx->nModuleNr;
    pmcuInfo.pmcuState = IFX_PMCU_STATE_D0;
    pmcuInfo.pmcuEvent = IFX_PMCU_EVENT_ACTIVATED; // Ethernet L1 link detected

    ifx_pmcu_info(&pmcuInfo);
#endif
    
    return IFX_SUCCESS;
}

/**
   This is the power management hardware-dependent module fucntion to report switch disable state .

   \param pDevCtx  This parameter is a pointer to the IFX_ETHSW_PMPlatCTX_t context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PMCU_switchStateDisabledReport(IFX_void_t *pCtx)
{
#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    IFX_PMCU_INFO_t pmcuInfo;
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx = (IFX_ETHSW_PMPlatCTX_t *)pCtx;

    pmcuInfo.pmcuModule = IFX_PMCU_MODULE_SWITCH; 
    pmcuInfo.pmcuModuleNr = pPMPlatCtx->nModuleNr;
    pmcuInfo.pmcuState = IFX_PMCU_STATE_D3;
    pmcuInfo.pmcuEvent = IFX_PMCU_EVENT_DEACTIVATED; // Ethernet L1 link lost

    ifx_pmcu_info(&pmcuInfo);
#endif
    
    return IFX_SUCCESS;
}

/**
   This is the power management hardware-dependent module function to set GPIO pin.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_switchGPIO_Set(IFX_void_t)
{
#ifdef DEBUG_PMCU
    IFXOS_PRINT_INT_RAW("\n%s[%d]: entering!\n\n",__func__,__LINE__);
#endif
    IFX_ETHSW_ALTSEL0_CLR(TANTOS_RESET);
    IFX_ETHSW_ALTSEL1_CLR(TANTOS_RESET);
    IFX_ETHSW_OD_SET(TANTOS_RESET);
    IFX_ETHSW_DIR_OUT(TANTOS_RESET);
    IFX_ETHSW_OUTPUT_SET(TANTOS_RESET);
    //mdelay(100);
    return IFX_SUCCESS;
}

/**
   This is the power management hardware-dependent module function to clear GPIO pin.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_switchGPIO_Clear(IFX_void_t)
{
#ifdef DEBUG_PMCU
    IFXOS_PRINT_INT_RAW("\n%s[%d]: entering!\n\n",__func__,__LINE__);
#endif
    IFX_ETHSW_ALTSEL0_CLR(TANTOS_RESET);
    IFX_ETHSW_ALTSEL1_CLR(TANTOS_RESET);
    IFX_ETHSW_OD_SET(TANTOS_RESET);
    IFX_ETHSW_DIR_OUT(TANTOS_RESET);
    IFX_ETHSW_OUTPUT_CLR(TANTOS_RESET);
    //mdelay(100);
    return IFX_SUCCESS;
}

/**
   This is init function in the power management hardware-dependent module.

   \param pDevCtx  This parameter is a pointer to the IFX_ETHSW_PMPlatCTX_t context.
   \param nModuleNr  This parameter is a module number for PMCU module

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
//IFX_void_t *IFX_ETHSW_PM_PLAT_Init(IFX_void_t *pCtx, IFX_PSB6970_PMCU_moduleNr_t nModuleNr)
IFX_void_t *IFX_ETHSW_PM_PLAT_Init(IFX_void_t *pCtx, IFX_uint8_t nModuleNr)
{
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx;
#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    IFX_PMCU_REGISTER_t pmcuRegister;
    IFX_PMCU_INFO_t pmcuInfo;
#endif

    // init pmcu state
    pPMPlatCtx = (IFX_ETHSW_PMPlatCTX_t*) IFXOS_BlockAlloc (sizeof (IFX_ETHSW_PMPlatCTX_t));
    pPMPlatCtx->ePMCU_State = IFX_PMCU_STATE_D0;
    pPMPlatCtx->nModuleNr = nModuleNr;
    pPMPlatCtx->pPMCtx = pCtx;
    gPMPlatCtx[nModuleNr] = pPMPlatCtx;

#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    // register nModuleNr and set callback function
    memset (&pmcuRegister, 0, sizeof(IFX_PMCU_REGISTER_t));
    pmcuRegister.pmcuModule=IFX_PMCU_MODULE_SWITCH;
    pmcuRegister.pmcuModuleNr=nModuleNr;
    /* Functions used to change CPU state */
    /* and to get actual CPU state */
    pmcuRegister.ifx_pmcu_state_req=IFX_ETHSW_PM_PMCU_stateRequest;
    pmcuRegister.ifx_pmcu_state_get=IFX_ETHSW_PM_PMCU_stateGet;
    ifx_pmcu_register ( &pmcuRegister );

    // info register
    memset (&pmcuInfo, 0, sizeof(IFX_PMCU_REGISTER_t));
    /* This is required to program PMCU with initial Switch state */
    pmcuInfo.pmcuModule=IFX_PMCU_MODULE_SWITCH;
    pmcuInfo.pmcuModuleNr=nModuleNr;
    pmcuInfo.pmcuState=pPMPlatCtx->ePMCU_State;
    ifx_pmcu_info ( &pmcuInfo );

    IFX_ETHSW_PIN_RESERVE(TANTOS_RESET);
#endif

    return pPMPlatCtx;

}

/**
   This is cleanup function in the power management hardware-dependent module.

   \param pDevCtx  This parameter is a pointer to the IFX_ETHSW_PMPlatCTX_t context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_PM_PLAT_CleanUp(IFX_void_t *pCtx)
{
#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    IFX_PMCU_REGISTER_t pmcuUnRegister;
    IFX_ETHSW_PMPlatCTX_t *pPMPlatCtx = (IFX_ETHSW_PMPlatCTX_t *)pCtx;

    // unregister nModuleNr
    pmcuUnRegister.pmcuModule = IFX_PMCU_MODULE_SWITCH; 
    pmcuUnRegister.pmcuModuleNr = pPMPlatCtx->nModuleNr;
    ifx_pmcu_unregister(&pmcuUnRegister);

    // kfree
    if (pPMPlatCtx != IFX_NULL)
    {
        IFXOS_BlockFree(pPMPlatCtx);
        pPMPlatCtx = IFX_NULL;
    }
#endif

    return IFX_SUCCESS;
}

/**
   This is kill proc function in the power management hardware-dependent module.

   \param tid  This parameter is a task id.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_Kill_Proc(IFX_int32_t tid)
{
    pid_t pid = (pid_t) tid; 
    kill_proc(pid, SIGTERM, 1);
    return IFX_SUCCESS;
}

/**
   This is signal pending function in the power management hardware-dependent module.

   \param pCtx  This parameter is a pointer to the task_struct context.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_boolean_t IFX_ETHSW_Signal_Pending(IFX_void_t *pCtx)
{
    struct task_struct *p = (struct task_struct *)pCtx;
    if (signal_pending(p))
        return IFX_TRUE;
    else 
        return IFX_FALSE;
}


/**
   This is IFX_ETHSW_switchStatusGet function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_return_t IFX_ETHSW_switchStatusGet(IFX_void_t *pDevCtx)
{
    return IFX_PSB6970_switchStatusGet(pDevCtx);
}

/**
   This is IFX_ETHSW_switchDeviceEnable function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_return_t IFX_ETHSW_switchDeviceEnable(IFX_void_t *pDevCtx)
{
    return IFX_PSB6970_switchDeviceEnable(pDevCtx);
}

/**
   This is IFX_ETHSW_switchDeviceDisable function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/

IFX_return_t IFX_ETHSW_switchDeviceDisable(IFX_void_t *pDevCtx)
{
    return IFX_PSB6970_switchDeviceDisable(pDevCtx);
}

/**
   This is IFX_ETHSW_portEnable function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_return_t IFX_ETHSW_portEnable(IFX_void_t *pPMCtx, IFX_uint8_t nPortID)
{
    return IFX_PSB6970_portEnable(pPMCtx, nPortID);
}

/**
   This is IFX_ETHSW_allPHY_powerup function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_return_t IFX_ETHSW_allPHY_powerup(IFX_void_t *pDevCtx)
{
    return IFX_PSB6970_allPHY_powerup(pDevCtx);
}

/**
   This is IFX_ETHSW_allPHY_powerdown function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_return_t IFX_ETHSW_allPHY_powerdown(IFX_void_t *pDevCtx)
{
    return IFX_PSB6970_allPHY_powerdown(pDevCtx);
}

/**
   This is IFX_ETHSW_portDisable function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_return_t IFX_ETHSW_portDisable(IFX_void_t *pPMCtx, IFX_uint8_t nPortID)
{
    return IFX_PSB6970_portDisable(pPMCtx, nPortID);
}

/**
   This is IFX_ETHSW_PHY_mediumDetectStatusGet function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_boolean_t IFX_ETHSW_PHY_mediumDetectStatusGet(IFX_void_t *pDevCtx, IFX_uint8_t nPortID)
{
    return IFX_PSB6970_PHY_mediumDetectStatusGet(pDevCtx, nPortID);
}

/**
   This is IFX_ETHSW_portLinkStatusGet function to call switch core layer.

   \param pDevCtx  This parameter is a pointer to the IFX_PSB6970_switchDev_t context.

   \return Return the result for calling function.
*/
IFX_boolean_t IFX_ETHSW_portLinkStatusGet(IFX_void_t *pDevCtx, IFX_uint8_t nPortID)
{
    return IFX_PSB6970_portLinkStatusGet(pDevCtx, nPortID);
}

