/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_pm_plat.h
   \remarks power management header file 
 ****************************************************************************/
#ifndef _IFX_ETHSW_PM_PLAT_H_
#define _IFX_ETHSW_PM_PLAT_H_

#include <ifx_ethsw_api.h>
#include <linux/sched.h>
#include <asm/amazon_s/amazon_s_pmcu.h>
#include <asm/amazon_s/amazon_s_gpio.h>

/******************************/
/* Local Macros & Definitions */
/******************************/
#define TANTOS_RESET       55  /*GPIO 55 (P3.7) */
#define MAX_PIN_PER_PORT   16
#define PIN2PORT(pin)      ((((pin) >> 4) & 0x3))
#define PIN2PORTPIN(pin)   ((pin) % (MAX_PIN_PER_PORT))

#ifdef IFX_ETHSW_PM_PLATFORM_SUPPORT
    #define IFX_ETHSW_PIN_RESERVE(pin) \
                bsp_port_reserve_pin((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_DIR_OUT(pin) \
                bsp_port_set_dir_out((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_DIR_IN(pin) \
                bsp_port_set_dir_in((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_OUTPUT_SET(pin) \
                bsp_port_set_output((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_OUTPUT_CLR(pin) \
                bsp_port_clear_output((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_ALTSEL0_SET(pin) \
                bsp_port_set_altsel0((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_ALTSEL0_CLR(pin) \
                bsp_port_clear_altsel0((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_OD_SET(pin) \
                bsp_port_set_open_drain((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_OD_CLR(pin) \
                bsp_port_clear_open_drain((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_ALTSEL1_SET(pin) \
                bsp_port_set_altsel1((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_ALTSEL1_CLR(pin) \
                bsp_port_clear_altsel1((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_PUDSEL_SET(pin) \
                bsp_port_set_pudsel((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
    #define IFX_ETHSW_PUDEN_SET(pin) \
                bsp_port_set_puden((PIN2PORT(pin)), (PIN2PORTPIN(pin)), (PORT_MODULE_SWITCH))
#else
    #define IFX_ETHSW_PIN_RESERVE(pin) 
    #define IFX_ETHSW_DIR_OUT(pin) 
    #define IFX_ETHSW_DIR_IN(pin) 
    #define IFX_ETHSW_OUTPUT_SET(pin) 
    #define IFX_ETHSW_OUTPUT_CLR(pin) 
    #define IFX_ETHSW_ALTSEL0_SET(pin) 
    #define IFX_ETHSW_ALTSEL0_CLR(pin) 
    #define IFX_ETHSW_OD_SET(pin) 
    #define IFX_ETHSW_OD_CLR(pin) 
    #define IFX_ETHSW_ALTSEL1_SET(pin) 
    #define IFX_ETHSW_ALTSEL1_CLR(pin) 
    #define IFX_ETHSW_PUDSEL_SET(pin) 
    #define IFX_ETHSW_PUDEN_SET(pin) 
#endif

/*********************************************/
/* Structure and Enumeration Type Defintions */
/*********************************************/
typedef struct {
	IFX_PMCU_STATE_t 	ePMCU_State;
	IFX_uint8_t 		nModuleNr;
    IFX_void_t          *pPMCtx;
} IFX_ETHSW_PMPlatCTX_t;


/************************/
/* Function Declaration */
/************************/
IFX_uint32_t IFX_ETHSW_PM_PMCU_stateRequest( IFX_uint8_t pmcuModuleNr, IFX_PMCU_STATE_t pmcuState);
IFX_PMCU_STATE_t IFX_ETHSW_PM_PMCU_stateGet( IFX_uint8_t pmcuModuleNr );
IFX_return_t IFX_ETHSW_PM_PMCU_PHY_stateEnabledReport(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_PMCU_PHY_stateDisabledReport(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_PMCU_portStateReport(IFX_void_t);
IFX_return_t IFX_ETHSW_PM_PMCU_switchStateEnabledReport(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_PM_PMCU_switchStateDisabledReport(IFX_void_t *pCtx);
IFX_return_t IFX_ETHSW_switchGPIO_Set(IFX_void_t);
IFX_return_t IFX_ETHSW_switchGPIO_Clear(IFX_void_t);
IFX_void_t *IFX_ETHSW_PM_PLAT_Init(IFX_void_t *pCtx, IFX_uint8_t nModuleNr);
IFX_return_t IFX_ETHSW_PM_PLAT_CleanUp(IFX_void_t *pCtx);

#endif    /* _IFX_ETHSW_PM_PLAT_H_ */
