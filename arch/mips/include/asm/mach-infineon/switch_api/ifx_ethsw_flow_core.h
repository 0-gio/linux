/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_flow_core.h
   \remarks FLOW Core Layer header file, for Infineon Ethernet switch
            drivers
 *****************************************************************************/
#ifndef _IFX_ETHSW_FLOW_CORE_H_
#define _IFX_ETHSW_FLOW_CORE_H_

//#include "ifx_ethsw_api.h"
#include "ifx_ethsw_reg_access.h"
#include "ifx_ethsw_pce.h"

#define IFX_FLOW_VLAN_ENTRY_MAX 16
#define IFX_FLOW_PORT_NUMBER_MAX 7
#define IFX_FLOW_INTERNAL_PORT_NUMBER 2
#define IFX_FLOW_EXTERNAL_PORT_NUMBER 3

/** Description */
typedef struct 
{
    /** Transparent Mode */
    IFX_boolean_t                   bTVM;
}IFX_FLOW_portConfig_t;

/** Description */
typedef struct 
{
  IFX_boolean_t                     valid;
   /* VLAN ID */
  IFX_uint16_t                      vid;
   /* Forward ID */
  IFX_uint32_t                      fid;
   /* Port Member */
  IFX_uint16_t                      pm;
   /* Tag Member */
  IFX_uint16_t                      tm;
   /* VID reserved */
  IFX_boolean_t                     reserved;  
}IFX_FLOW_VLAN_tableEntry_t;

typedef struct {
   IFX_FLOW_devType_t                   eDev;
   IFX_FLOW_portConfig_t                PortConfig[IFX_FLOW_PORT_NUMBER_MAX];
   IFX_boolean_t                        bVLAN_Aware;   
   IFX_FLOW_VLAN_tableEntry_t           VLAN_Table[IFX_FLOW_VLAN_ENTRY_MAX];
   IFX_PCE_t                            *PCE_Handler;   
   IFX_void_t                           *pRAL_Dev;
   IFX_void_t                           *pPMCtx;
   IFX_uint8_t                          nPortNumber;
   IFX_uint8_t                          nDSCPTrafficClass[64];
   IFX_uint8_t                          nPCPTrafficClass[8];
} IFX_FLOW_switchDev_t;

typedef struct 
{
   IFX_void_t                           *pDev;
   IFX_FLOW_devType_t                   eDev;
}IFX_FLOW_switchCoreInit_t;

typedef struct 
{
  IFX_uint8_t                           nTable_Index;
  IFX_uint8_t                           nOP; // operation (1:add, 2:delete)
  IFX_uint16_t                          nVId;
  IFX_uint32_t                          nFId;
}IFX_FLOW_VLAN_Filter_registerOperation_t;

/**********************/
/* Function Prototype */
/**********************/

/**********************/
/* Function Prototype */
/**********************/
IFX_return_t IFX_FLOW_VLAN_Table_Init ( IFX_void_t *pDevCtx);
IFX_boolean_t IFX_FLOW_vlan_id_exist ( IFX_void_t *pDevCtx, IFX_uint16_t vid );
IFX_return_t IFX_FLOW_VLAN_Table_Print ( IFX_void_t *pDevCtx );
IFX_uint8_t IFX_FLOW_VLAN_Table_Index_Find ( IFX_void_t *pDevCtx, IFX_uint16_t vid );
IFX_uint8_t IFX_FLOW_VLAN_Table_Entry_Avariable ( IFX_void_t *pDevCtx  );
IFX_return_t IFX_FLOW_VLAN_Table_Entry_Set ( IFX_void_t *pDevCtx, IFX_uint8_t table_index, IFX_FLOW_VLAN_tableEntry_t *pTable_Entry );
IFX_return_t IFX_FLOW_VLAN_Table_Entry_Get ( IFX_void_t *pDevCtx, IFX_uint8_t table_index, IFX_FLOW_VLAN_tableEntry_t *pTable_Entry );

IFX_boolean_t IFX_FLOW_switchStatusGet(IFX_void_t *pDevCtx);
IFX_return_t IFX_FLOW_switchDeviceEnable(IFX_void_t *pDevCtx);
IFX_return_t IFX_FLOW_switchDeviceDisable(IFX_void_t *pDevCtx);
IFX_void_t *IFX_FLOW_SwitchCoreInit(IFX_FLOW_switchCoreInit_t *pInit );
IFX_return_t IFX_FLOW_SwitchCoreCleanUP(IFX_void_t );
#endif    /* _IFX_ETHSW_PSB6970_CORE_H_ */
