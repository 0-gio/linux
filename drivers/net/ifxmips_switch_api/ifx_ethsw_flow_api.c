/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_flow_api.c
   \remarks implement SWITCH API declared on ifx_ethsw_flow_ll.h
 *****************************************************************************/
#include <switch_api/ifx_ethsw_flow_core.h>
#include <switch_api/ifx_ethsw_pce.h>
#include <switch_api/ifx_ethsw_vr9_reg_access.h>


/********************/
/* Global Variables */
/********************/
IFX_FLOW_switchDev_t *pCoreDev[IFX_FLOW_DEV_MAX];

/******************************/
/* Local Macros & Definitions */
/******************************/


/**********************************/
/* External Variables & Functions */
/**********************************/
// checked: extern IFX_ETHSW_HL_DRV_CTX_t gHlDrvCtx;


/*****************/
/* Function Body */
/*****************/

/* Rate given in MBit/s */
IFX_return_t calcToken(IFX_uint32_t Rate, IFX_uint32_t *TokenTimer, IFX_uint32_t *TokenR) 
{
	 IFX_uint32_t MHZ = 25, MANT;
	 IFX_uint32_t i, EXP, EXP_data = 1;
	 
   /* Calc algorithm */
   /* MANT = (25M*64/(RATE * 2^EXP))-1 */
   MANT = ((MHZ * 64) / Rate)- 1;
   
   EXP = 0;
   while((MANT > 1024) && (EXP < 15))
   {
   	  for (i=1; i < EXP; i++)
   	    EXP_data = EXP_data * 2;
   	    
   	  MANT = (MHZ / (Rate * EXP_data)) - 1;
   	  EXP = EXP + 1; 
   }

//   printk("Rate = %dkbit/s, mant=%d, exp=%d\n", Rate, MANT, EXP);
   *TokenTimer = MANT;
   *TokenR = EXP;

   return IFX_SUCCESS;
}
IFX_return_t IFX_FLOW_VLAN_Table_Init ( IFX_void_t *pDevCtx)
{

  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  int i;
  for ( i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i += 1 )
  {
    pEthSWDev->VLAN_Table[i].valid = 0;
    pEthSWDev->VLAN_Table[i].reserved = 0;
    pEthSWDev->VLAN_Table[i].vid = 0;
    pEthSWDev->VLAN_Table[i].fid = 0;
//    pEthSWDev->VLAN_Table[i].tf = 0;
    pEthSWDev->VLAN_Table[i].pm = 0;
    pEthSWDev->VLAN_Table[i].tm = 0;
  }

  return 0;
}   /* -----  end of function IFX_FLOW_VLAN_Table_Init  ----- */

IFX_boolean_t IFX_FLOW_vlan_id_exist ( IFX_void_t *pDevCtx, IFX_uint16_t vid )
{
  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_uint8_t i , found = IFX_FALSE;


  for ( i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i += 1 )
  {
    if (vid == pEthSWDev->VLAN_Table[i].vid )
           found = IFX_TRUE;
  }

  return found;
}   /* -----  end of function IFX_FLOW_vlan_id_exist  ----- */

IFX_return_t IFX_FLOW_PCE_TRAFFIC_Table_Print(void)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i;

  printk("|======PCE Traffic FLOW Table =======|\n");

  for (i = 0; i < 64; i++)
  {
    pData.table = IFX_ETHSW_PCE_TFLOW_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
        
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("=================================================================================\n");
       printk("\t|Index = %03x|\n", i);
       printk("\t|PPPoE index = %03x|Packet length index = %03x|\n", (pData.key[7]>>8) & 0xFF, pData.key[7] & 0xFF);
       printk("\t|DSCP value  = %03x|PCP value           = %03x|\n", (pData.key[6]>>8) & 0x7F, pData.key[6] & 0xF);
       printk("\t|Des MAC     = %03x|Src MAC             = %03x|\n", (pData.key[5]>>8) & 0xFF, pData.key[5] & 0xFF);
       printk("\t|Des APP     = %03x|Src APP             = %03x|\n", (pData.key[4]>>8) & 0xFF, pData.key[4] & 0xFF);
       printk("\t|DIP MSB     = %03x|DPI LSB             = %03x|\n", (pData.key[3]>>8) & 0xFF, pData.key[3] & 0xFF);
       printk("\t|SIP MSB     = %03x|SPI LSB             = %03x|\n", (pData.key[2]>>8) & 0x1F, pData.key[2] & 0xFF);
       printk("\t|IP Protocol = %03x|Enter Type          = %03x|\n", (pData.key[1]>>8) & 0xFF, pData.key[1] & 0xFF);
       printk("\t|VLAN index  = %03x|Port ID             = %03x|\n\n",(pData.key[0]>>8) & 0xFF, pData.key[0] & 0xFF);
       
       printk("\t|Port map act= %03x|VLAN action         = %03x|\n", pData.val[0] & 0x1, pData.val[0] & (1 << 1));
       printk("\t|Traffic act = %03x|Remarking action    = %03x|\n", pData.val[0] & (1 << 2), pData.val[0] & (1 << 3));
       printk("\t|Cross VLAN  = %03x|Cross state action  = %03x|\n", pData.val[0] & (1 << 4), pData.val[0] & (1 << 5));
       printk("\t|Critical act= %03x|Time stamp action   = %03x|\n", pData.val[0] & (1 << 6), pData.val[0] & (1 << 7));
       printk("\t|IRQ Egress  = %03x|Learning action     = %03x|\n", pData.val[0] & (1 << 8), pData.val[0] & (1 << 9));
       printk("\t|Snooping act= %03x|Metering action     = %03x|\n", pData.val[0] & (1 << 10), pData.val[0] & (1 << 11));
       printk("\t|RMON act    = %03x|VLAN default        = %03x|\n", pData.val[0] & (1 << 12), pData.val[0] & (1 << 13));
       printk("\t|TrafficClass= %03x|IRQ Special Tag     = %03x|\n", pData.val[0] & (1 << 14), pData.val[0] & (1 << 15));
       printk("\t|Traffic act = %03x|VLAN action         = %03x|\n\n", pData.val[0] & (1 << 2), pData.val[0] & (1 << 3));
       printk("\t|Port Map    = %03x|\n", pData.val[1]);
       printk("\t|Alt FID     = %03x|Alt VLAN index      = %03x|\n",pData.val[2]>>8, pData.val[2] & 0xFF);
       printk("\t|VALUE[3]    = %08x|\n",pData.val[3]);
       printk("\t|VALUE[4]    = %08x|\n",pData.val[4]);
    }
  }
  return IFX_SUCCESS;
}   /* -----  end of function Traffic Flow Table  ----- */

IFX_return_t IFX_FLOW_PPPOE_Table_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;

  printk("|======PPPoE Data Table =======|\n");

  for (i = 0; i < 16; i++)
  {
    pData.table = IFX_ETHSW_PCE_PPPOE_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
        
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("|Index = %d |PPPoE Session ID = %02x \n", i, pData.key[0]);    	
    }
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function PPPoE Data Table  ----- */

IFX_return_t IFX_FLOW_PROTOCOL_Table_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;

  printk("|======Protocol Data Table =======|\n");

  for (i = 0; i < 32; i++)
  {
    pData.table = IFX_ETHSW_PCE_PROTOCOL_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
        
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("\t|Index = %d |EnterType = %02x | EnterType or protocol Mask = %02x\n", i, (pData.key[0]), pData.mask);    	
    }
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function Protocol Data Table  ----- */

IFX_return_t IFX_FLOW_APP_DATA_MSB_LSB_Table_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;

  printk("|======Application Data Table =======|\n");

  for (i = 0; i < 64; i++)
  {
    pData.table = IFX_ETHSW_PCE_APPLICATION_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
        
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("\t|Index = %d |Application Data = %02x | Mode Mask = %03x | Mode Range = %02x\n", i, pData.key[0], pData.mask, pData.mask);    	
    }
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function Application Data Table  ----- */


IFX_return_t IFX_FLOW_PacketLength_Table_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;

  printk("|======Packet Length Table =======|\n");

  for (i = 0; i < 16; i++)
  {
    pData.table = IFX_ETHSW_PCE_PACKET_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
        
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("\t|Index = %d | Packet Length = %02x | Packet Length Range = %02x\n", i, (pData.key[0]), pData.mask);    	
    }
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function Packet Length Table  ----- */

IFX_return_t IFX_FLOW_MAC_DASA_LSB_Table_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;
  
  printk("|====== MAC DASA Table =======|\n");

  for (i = 0; i < 64; i++)
  {
    pData.table = IFX_ETHSW_PCE_MAC_DASA_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
    
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("\t|MAC DA/SA LSB Table = %02d | MAC = %03x:%03x:%03x:%03x:%03x:%03x| mask = %02x\n", 
       i, (pData.key[0] & 0xFF), ((pData.key[0] >> 8) & 0xFF), (pData.key[1] & 0xFF), ((pData.key[1] >> 8) & 0xFF), 
       (pData.key[2] & 0xFF), ((pData.key[2] >> 8) & 0xFF), pData.mask);    	
    }
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function MAC DA/SA LSB Table  ----- */

IFX_return_t IFX_FLOW_IP_DASA_LSB_Table_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;

  printk("|======IP DASA LSB Table =======|\n");

  for (i = 0; i < 64; i++)
  {
    pData.table = IFX_ETHSW_PCE_IP_DASA_LSB_INDEX; 
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
    
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("\t|IP DA/SA LSB Table = %02d | DescIP = %03d.%03d.%03d.%03d | mask = %02x\n", 
       i, ((pData.key[1] >> 8) & 0xFF), (pData.key[1] & 0xFF), ((pData.key[0] >> 8) & 0xFF), (pData.key[0] & 0xFF), pData.mask);    	
    }
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function IP DA/SA LSB Table  ----- */

IFX_return_t IFX_FLOW_VLAN_ActionMappingTable_Print(IFX_void_t)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_void_t *pDevCtx =IFX_NULL;
  IFX_uint8_t i ;

  printk("|======VLAN Action/Mapping Table =======|\n");

  for (i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i++)
  {
    pData.table = IFX_ETHSW_PCE_ACTVLAN_INDEX; // PCE VLAN ACTIVE Table
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
    
    if (pData.valid == 1)
    {
       /* Print out debug info first */
       printk("\t|  VLAN Action Table  | Table = %02d  | Byte0 = %d | Byte1 = %d| FID = %d | RFLAG = %d\n", 
       i, (pData.key[0] & 0xFF), ((pData.key[0] >> 8) & 0xFF), (pData.val[0] & 0xFF), ((pData.key[0] >> 8) & 0x1 ) );    	
    }
  }

  for (i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i++)
  {
    pData.table = IFX_ETHSW_PCE_VLANMAP_INDEX; // PCE VLAN Mapping Table
    pData.table_index = i;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
    
    /* Print out debug info first */
    printk("\t|  VLAN Mapping Table  | Index = %02d  | Byte0 = %d | Byte1 = %d | PortMap = %x | TagMap = %x\n", 
     pData.table_index, (pData.val[0] & 0xFF), ((pData.val[0] >> 8) & 0xFF), pData.val[1], pData.val[2]);
  }
  
  return IFX_SUCCESS;
}   /* -----  end of function VLAN Action & Mapping Table  ----- */

IFX_return_t IFX_FLOW_VLAN_Table_Print ( IFX_void_t *pDevCtx )
{
  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_uint8_t i ;

  for ( i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i += 1 )
  {
    printk("entry[%2d]:\n", i);
    printk("            vid = %d\n", pEthSWDev->VLAN_Table[i].vid);
    printk("            fid = %d\n", pEthSWDev->VLAN_Table[i].fid);
//    printk("            tf  = %d\n", pEthSWDev->VLAN_Table[i].tf);
    printk("            pm  = %d\n", pEthSWDev->VLAN_Table[i].pm);
    printk("            tm  = %d\n", pEthSWDev->VLAN_Table[i].tm);
  }
  return IFX_SUCCESS;
}   /* -----  end of function IFX_FLOW_VLAN_Table_Print  ----- */

IFX_uint8_t IFX_FLOW_VLAN_Table_Index_Find ( IFX_void_t *pDevCtx, IFX_uint16_t vid )
{
  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_uint8_t i, index = 0xFF;

  for ( i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i += 1 )
  {
    if (vid == pEthSWDev->VLAN_Table[i].vid )
        {
           index = i;
           break;
        }
  }

  return index;
}   /* -----  end of function IFX_FLOW_VLAN_Table_Index_Find  ----- */


IFX_uint8_t IFX_FLOW_VLAN_Table_Entry_Avariable ( IFX_void_t *pDevCtx  )
{
  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_uint8_t i, index = 0xFF;

  for ( i = 0; i < IFX_FLOW_VLAN_ENTRY_MAX; i += 1 )
  {
    if (pEthSWDev->VLAN_Table[i].valid == IFX_FALSE)
        {
           index = i;
           break;
        }
  }
  return index;
}   /* -----  end of function IFX_FLOW_VLAN_Table_Entry_Avariable  ----- */

IFX_return_t IFX_FLOW_VLAN_Table_Entry_Set ( IFX_void_t *pDevCtx, IFX_uint8_t table_index, IFX_FLOW_VLAN_tableEntry_t *pTable_Entry )
{
  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  pEthSWDev->VLAN_Table[table_index].valid = pTable_Entry->valid;
  pEthSWDev->VLAN_Table[table_index].reserved = pTable_Entry->reserved;
  pEthSWDev->VLAN_Table[table_index].vid = pTable_Entry->vid;
  pEthSWDev->VLAN_Table[table_index].fid = pTable_Entry->fid;
//  pEthSWDev->VLAN_Table[table_index].tf = pTable_Entry->tf;
  pEthSWDev->VLAN_Table[table_index].pm = pTable_Entry->pm;
  pEthSWDev->VLAN_Table[table_index].tm = pTable_Entry->tm;

  return IFX_SUCCESS;
}   /* -----  end of function IFX_FLOW_VLAN_Table_Entry_Set  ----- */

IFX_return_t IFX_FLOW_VLAN_Table_Entry_Get ( IFX_void_t *pDevCtx, IFX_uint8_t table_index, IFX_FLOW_VLAN_tableEntry_t *pTable_Entry )
{
  IFX_FLOW_switchDev_t *pEthSWDev = (IFX_FLOW_switchDev_t*)pDevCtx;
  pTable_Entry->valid = pEthSWDev->VLAN_Table[table_index].valid;
  pTable_Entry->reserved = pEthSWDev->VLAN_Table[table_index].reserved;
  pTable_Entry->vid = pEthSWDev->VLAN_Table[table_index].vid;
  pTable_Entry->fid = pEthSWDev->VLAN_Table[table_index].fid;
//  pTable_Entry->tf = pEthSWDev->VLAN_Table[table_index].tf;
  pTable_Entry->pm = pEthSWDev->VLAN_Table[table_index].pm;
  pTable_Entry->tm = pEthSWDev->VLAN_Table[table_index].tm;
  return IFX_SUCCESS;
}   /* -----  end of function IFX_FLOW_VLAN_Table_Entry_Get  ----- */


/**
   This is the switch core layer init function.

   \param pInit This parameter is a pointer to the switch core context.

   \return Return value as follows:
   - pDev: if successful
*/
IFX_void_t *IFX_FLOW_SwitchCoreInit(IFX_FLOW_switchCoreInit_t *pInit )
{
    IFX_FLOW_switchDev_t *pDev;

//#ifdef IFXOS_SUPPORT
    pDev = (IFX_FLOW_switchDev_t*) IFXOS_BlockAlloc (sizeof (IFX_FLOW_switchDev_t));
    if(pDev == NULL)
        return NULL;
    memset(pDev, 0, sizeof(*pDev));
//#else
//    pDev = (IFX_FLOW_switchDev_t*) kmalloc (sizeof (IFX_FLOW_switchDev_t), GFP_KERNEL);
//#endif
    pDev->pRAL_Dev = pInit->pDev;

    pCoreDev[pInit->eDev] = pDev;
    pDev->eDev = pInit->eDev;
        
    pDev->nPortNumber = IFX_FLOW_PORT_NUMBER_MAX;
    
    /* -----  end switch  ----- */
    IFX_FLOW_VLAN_Table_Init(pDev);
    ifx_pce_table_init(pDev->PCE_Handler);
        
    return pDev;
}


IFX_return_t IFX_FLOW_MAC_TableClear(IFX_void_t *pDevCtx)
{
  
  /* Learning Limit Port Lock */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_MTFL_OFFSET,
                                          VR9_PCE_GCTRL_0_MTFL_SHIFT, VR9_PCE_GCTRL_0_MTFL_SIZE, 1);
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MAC_TableEntryAdd(IFX_void_t *pDevCtx, IFX_ETHSW_MAC_tableAdd_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_uint32_t bInitial = 0;

  pData.valid = 1;
 
  do {
    pData.table = 0xB; // PCE MAC Table Address
    pData.table_index = bInitial;
     
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
    bInitial++;

  }while (pData.valid == 1);
    
  pData.table = 0xB; // PCE MAC Table Address
  if (bInitial >= 1)
    pData.table_index = bInitial-1;

  pData.key[0] = pPar->nMAC[4] << 8 | pPar->nMAC[5];
  pData.key[1] = pPar->nMAC[2] << 8 | pPar->nMAC[3];
  pData.key[2] = pPar->nMAC[0] << 8 | pPar->nMAC[1];
  pData.key[3] = pPar->nFId;

  #if 0
  /* Print out debug info first */
       printk(" |  MAC Address Data     | Table  | AgeT | FID |\n");
       printk(" | %02x:%02x:%02x        |  %1x   | %4x  | %x  |\n",
           pData.key[0], pData.key[1], pData.key[2],
           pData.table, pPar->nAgeTimer, pData.key[3] );

  #endif

  pData.valid = 1;

  if(pPar->bStaticEntry) {
    pData.val[0] = (1 << pPar->nPortId);
    pData.val[1] = 0x1;
  }
  else
    pData.val[0] = (pPar->nPortId << 4 ) | pPar->nAgeTimer;

  ifx_ethsw_xwayflow_pce_table_cam_write(pDevCtx, &pData);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MAC_TableEntryRead(IFX_void_t *pDevCtx, IFX_ETHSW_MAC_tableRead_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_uint32_t MAC_Table_Entry;

  if (pPar->bInitial != 0)
    return IFX_ERROR;

   printk("------------------------------------------------\n");
   printk("   MAC Address       |   age    | FID  | Static | \n");
   printk("------------------------------------------------\n");    
   
  for ( MAC_Table_Entry = 0; MAC_Table_Entry < 2048 ; MAC_Table_Entry++)
  {
    pData.table = 0xB; // PCE MAC Table Address
    pData.table_index = MAC_Table_Entry;
    pData.valid = 0;
 
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);

    if (pData.valid == 1)
    { 	
      pPar->nFId = pData.key[3] & 0x3F;
      pPar->bStaticEntry = (pData.val[1] & 0x1) ;

      if (pPar->bStaticEntry)
      {
  //      printk("Static Mac\n");
        pPar->nAgeTimer = 0;
      }
      else
      {
//        pPar->nPortId = (pData.val[0] >> 4 )& 0xF;
        pPar->nAgeTimer = pData.val[0] & 0xF;
      }

      pPar->nMAC[0] = pData.key[2] >> 8;
      pPar->nMAC[1] = pData.key[2] & 0xFF;
      pPar->nMAC[2] = pData.key[1] >> 8;
      pPar->nMAC[3] = pData.key[1] & 0xFF;
      pPar->nMAC[4] = pData.key[0] >> 8;
      pPar->nMAC[5] = pData.key[0] & 0xFF;
#if 0    
      if ( pPar->bStaticEntry )
      {
      	 if ( (pData.val[0] >> pPar->nPortId ) & 0x1 == 1 )
      	 {
    /* Print out debug info first */
     //    printk("  pData.val = %x | pPar->nPortId = %x | (pData.val_0 >> pPar->nPortId )= %x\n", pData.val[0], pPar->nPortId, (pData.val[0] >> pPar->nPortId ));
     //  printk("  MAC Address       |   age    | FID | Static |\n");
       printk("  %02x:%02x:%02x:%02x:%02x:%02x  |  %4d    | %2d   | %2d |\n",
           pPar->nMAC[0], pPar->nMAC[1], pPar->nMAC[2],
           pPar->nMAC[3], pPar->nMAC[4], pPar->nMAC[5],
           pPar->nAgeTimer, pPar->nFId, pPar->bStaticEntry );     
         }
       }
       else
#endif
       {
         printk("  %02x:%02x:%02x:%02x:%02x:%02x  |  %4d    | %2d   | %2d    |\n",
         pPar->nMAC[0], pPar->nMAC[1], pPar->nMAC[2],
         pPar->nMAC[3], pPar->nMAC[4], pPar->nMAC[5],
         pPar->nAgeTimer, pPar->nFId, pPar->bStaticEntry );          	
       }
    }
  }
    pPar->bLast = 1;
    
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MAC_TableEntryRemove(IFX_void_t *pDevCtx, IFX_ETHSW_MAC_tableRemove_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_uint32_t MAC_Table_Entry;
  IFX_uint32_t value;
  IFX_uint32_t RemoveFlag = 0;

  /* Learning Limit Port Lock */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_MTFL_OFFSET,
                                          VR9_PCE_GCTRL_0_MTFL_SHIFT, VR9_PCE_GCTRL_0_MTFL_SIZE, &value);
 
  if (value == 1)
  { /* Do nothing since the Delet all bit is set */

  }
  else
  {
    for ( MAC_Table_Entry = 0; MAC_Table_Entry < 2048 ; MAC_Table_Entry++)
    {
      pData.table = 0xB; // PCE MAC Table Address
      pData.table_index = MAC_Table_Entry;
      pData.valid = 0;
 
      ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pData);
      
      if (pData.valid == 1)
      { 	
        if((pPar->nMAC[0] == (pData.key[2] >> 8)) && (pPar->nMAC[1] == (pData.key[2] & 0xFF)) 
        	&& (pPar->nMAC[2] == (pData.key[1] >> 8)) && (pPar->nMAC[3] == (pData.key[1] & 0xFF)) 
        	&& (pPar->nMAC[4] == (pData.key[0] >> 8)) && (pPar->nMAC[5] == (pData.key[0] & 0xFF)))
        {
          pData.key[0] = pPar->nMAC[4] << 8 | pPar->nMAC[5];
          pData.key[1] = pPar->nMAC[2] << 8 | pPar->nMAC[3];
          pData.key[2] = pPar->nMAC[0] << 8 | pPar->nMAC[1];
          pData.key[3] = pPar->nFId;
          pData.val[0] = 0;
          pData.val[1] = 0;
          pData.valid = 0;
          pData.table_index = MAC_Table_Entry;
          ifx_ethsw_xwayflow_pce_table_cam_write(pDevCtx, &pData);
          RemoveFlag = 1;
        }
#if 0        
        else
        {
        	printk("  %02x:%02x:%02x:%02x:%02x:%02x | %02x:%02x:%02x:%02x:%02x:%02x \n",
        	 pPar->nMAC[0], pPar->nMAC[1], pPar->nMAC[2],pPar->nMAC[3], pPar->nMAC[4], pPar->nMAC[5],
           (pData.key[2] >> 8),(pData.key[2] & 0xFF),(pData.key[1] >> 8), (pData.key[1] & 0xFF),
           (pData.key[0] >> 8), (pData.key[0] & 0xFF));  
        }
#endif       
      }
    }
  }  	
  
  if (RemoveFlag == 0)
  	printk("MAC Address search Not Found\n");
  	
  return IFX_SUCCESS;
}

#if 0
IFX_return_t IFX_FLOW_PortCfgExtendGet(IFX_void_t *pDevCtx, IFX_ETHSW_portCfgExtend_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pData;
  IFX_uint8_t portIdx;
  IFX_uint32_t value;

  portIdx = pPar->nPortId;
  if( portIdx > 8 )
    return IFX_ERROR;

  /* pData.table = */
  /* Inter Packet Gap size */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MAC_CTRL_1_IPG_OFFSET + (0xc * portIdx)),
                                          VR9_MAC_CTRL_1_IPG_SHIFT, VR9_MAC_CTRL_1_IPG_SIZE, &value);
  pPar->nIpgSize  = value;

  /* Jam pattern size */
  /* There is no Jam pattern size register bit, set it to ZERO instead */
  pPar->bJamSize  = 0;

  /* Enable FCS check */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_SDMA_PCTRL_FCSIGN_OFFSET,
                                          VR9_SDMA_PCTRL_FCSIGN_SHIFT, VR9_SDMA_PCTRL_FCSIGN_SIZE, &value);
  pPar->bFcsCheck = value;


  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortCfgExtendSet(IFX_void_t *pDevCtx, IFX_ETHSW_portCfgExtend_t *pPar)
{
  IFX_uint8_t portIdx;
  IFX_uint32_t value;

  portIdx = pPar->nPortId;
  if( portIdx > 8 )
    return IFX_ERROR;


  /* Inter Packet Gap size */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MAC_CTRL_1_IPG_OFFSET + (0xc * portIdx)),
                                          VR9_MAC_CTRL_1_IPG_SHIFT, VR9_MAC_CTRL_1_IPG_SIZE, pPar->nIpgSize);

  /* Jam pattern size */
  /* There is no Jam pattern size register bit, set it to ZERO instead */
  pPar->bJamSize  = 0;

  /* Enable FCS check */
  if (pPar->bFcsCheck == IFX_TRUE)
    value = 1;
  else
    value = 0;
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_SDMA_PCTRL_FCSIGN_OFFSET,
                                          VR9_SDMA_PCTRL_FCSIGN_SHIFT, VR9_SDMA_PCTRL_FCSIGN_SIZE, value);

  return IFX_SUCCESS;
}
#endif
IFX_return_t IFX_FLOW_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_portCfg_t *pPar)
{
  IFX_uint8_t portIdx;
  IFX_uint32_t value;

  portIdx = pPar->nPortId;
  if( portIdx > 8 )
    return IFX_ERROR;

  /* See if PORT enable or not */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_SDMA_PCTRL_PEN_OFFSET + (6 * portIdx)),
                                          VR9_SDMA_PCTRL_PEN_SHIFT, VR9_SDMA_PCTRL_PEN_SIZE, &value);

//  printk("\t eEnable [%d]\n",value);
  pPar->eEnable = value;

  /* Learning Limit */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PCE_PCTRL_1_LRNLIM_OFFSET + (0xA * portIdx)),
                                          VR9_PCE_PCTRL_1_LRNLIM_SHIFT, VR9_PCE_PCTRL_1_LRNLIM_SIZE, &value);

//  printk("\t nLearningLimit [%x]\n",value);
  pPar->nLearningLimit = value;

  /* Learning Limit Action */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_PLIMMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_PLIMMOD_SHIFT, VR9_PCE_GCTRL_0_PLIMMOD_SIZE, &value);

//  printk("\t nLearningLimitAction [%x]\n",value);
  pPar->bLearningLimitAction = value;

  /* Learning Limit Port Lock */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_PLCKMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_PLCKMOD_SHIFT, VR9_PCE_GCTRL_0_PLCKMOD_SIZE, &value);

//  printk("\t bLearningMacPortLock [%x]\n",value);
  pPar->bLearningMAC_PortLock = value;

  /* Learning Limit Port Lock */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_PLCKMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_PLCKMOD_SHIFT, VR9_PCE_GCTRL_0_PLCKMOD_SIZE, &value);

//  printk("\t bLearningMacPortLock [%x]\n",value);
  pPar->bLearningMAC_PortLock = value;

  /* Aging */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_0_AGEDIS_OFFSET,
                                          VR9_PCE_PCTRL_0_AGEDIS_SHIFT, VR9_PCE_PCTRL_0_AGEDIS_SIZE, &value);

//  printk("\t bAging [%x]\n",value);
  pPar->bAging = value;

  /* UnicastUnknownDrop */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PMAP_3_UUCMAP_OFFSET,
                                          VR9_PCE_PMAP_3_UUCMAP_SHIFT, VR9_PCE_PMAP_3_UUCMAP_SIZE, &value);
  if(value == 0xFFFF)
  {
    pPar->bUnicastUnknownDrop = 0;
    pPar->bBroadcastDrop = 0;
  }
  else
  {
  	pPar->bUnicastUnknownDrop = 1;
  	pPar->bBroadcastDrop = 0;
  }

  /* MulticastUnknownDrop */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PMAP_2_DMCPMAP_OFFSET,
                                          VR9_PCE_PMAP_2_DMCPMAP_SHIFT, VR9_PCE_PMAP_2_DMCPMAP_SIZE, &value);

  if(value == 0xFFFF)
    pPar->bMulticastUnknownDrop = 0;
  else
    pPar->bMulticastUnknownDrop = 1;

  /* Require to check later - 3M */
  pPar->bReservedPacketDrop = 0;

  /* Flow Control */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_MAC_CTRL_0_FCON_OFFSET,
                                          VR9_MAC_CTRL_0_FCON_SHIFT, VR9_MAC_CTRL_0_FCON_SIZE, &value);
   pPar->eFlowCtrl = value;                                            

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_portCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t value;

  portIdx = pPar->nPortId;
  if( portIdx > 8 )
    return IFX_ERROR;


  /* Learning Limit */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PCE_PCTRL_1_LRNLIM_OFFSET + (0xA * portIdx)),
                                          VR9_PCE_PCTRL_1_LRNLIM_SHIFT, VR9_PCE_PCTRL_1_LRNLIM_SIZE, pPar->nLearningLimit);

  /* Learning Limit Action */
  if (pPar->nLearningLimit == 0)
  	value = 0;
  else
  	value = 1;
  	
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_PLIMMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_PLIMMOD_SHIFT, VR9_PCE_GCTRL_0_PLIMMOD_SIZE, value);

  /* Learning Limit Port Lock */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_PLCKMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_PLCKMOD_SHIFT, VR9_PCE_GCTRL_0_PLCKMOD_SIZE, pPar->bLearningMAC_PortLock);

  /* Aging */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_0_AGEDIS_OFFSET,
                                          VR9_PCE_PCTRL_0_AGEDIS_SHIFT, VR9_PCE_PCTRL_0_AGEDIS_SIZE, pPar->bAging);
                                          
  if (pPar->bUnicastUnknownDrop == 1)
  	value = 0;
  else
  	value = 0xFFFF;

  /* UnicastUnknownDrop */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PMAP_3_UUCMAP_OFFSET,
                                          VR9_PCE_PMAP_3_UUCMAP_SHIFT, VR9_PCE_PMAP_3_UUCMAP_SIZE, value);

  if (pPar->bMulticastUnknownDrop == 1)
  	value = 0;
  else
  	value = 0xFFFF;

  /* MulticastUnknownDrop */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PMAP_2_DMCPMAP_OFFSET,
                                          VR9_PCE_PMAP_2_DMCPMAP_SHIFT, VR9_PCE_PMAP_2_DMCPMAP_SIZE, value);

  /* bReservedPacketDrop */
  /* bBroadcastDrop */

  /* Flow Control */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MAC_CTRL_0_FCON_OFFSET + (0xc * portIdx)),
                                          VR9_MAC_CTRL_0_FCON_SHIFT, VR9_MAC_CTRL_0_FCON_SIZE, pPar->eFlowCtrl);
  if(pPar->eEnable)
    value = 1;
  else
    value = 0;

  /* Set SDMA_PCTRL_PEN PORT enable */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_SDMA_PCTRL_PEN_OFFSET + (6 * portIdx)),
                                          VR9_SDMA_PCTRL_PEN_SHIFT, VR9_SDMA_PCTRL_PEN_SIZE, value);
  /* Set FDMA_PCTRL_EN PORT enable  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_FDMA_PCTRL_EN_OFFSET + (0x6 * portIdx)),
                                          VR9_FDMA_PCTRL_EN_SHIFT, VR9_FDMA_PCTRL_EN_SIZE, value);
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_STP_BPDU_RuleGet(IFX_void_t *pDevCtx, IFX_ETHSW_STP_BPDU_Rule_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_STP_BPDU_RuleSet(IFX_void_t *pDevCtx, IFX_ETHSW_STP_BPDU_Rule_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_STP_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_STP_portCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_STP_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_STP_portCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_IdCreate(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_IdCreate_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_int_t table_index;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;

  // validation
  if (IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId) != 0xFF )
  {
    printk("This vid exists\n");
      return IFX_ERROR;
  }

  table_index = IFX_FLOW_VLAN_Table_Entry_Avariable(pEthSWDevHandle);
  if ( table_index == 0xFF ) {
      printk("There is no table entry avariable\n");
        return IFX_ERROR;
  }

  // write to mirrored table
  VLAN_Table_Entry.valid = IFX_TRUE;
  VLAN_Table_Entry.reserved = IFX_FALSE;
  VLAN_Table_Entry.vid = pPar->nVId;
  VLAN_Table_Entry.fid = pPar->nFId;
//  VLAN_Table_Entry.tf = 0;
  VLAN_Table_Entry.pm = 0;
  VLAN_Table_Entry.tm = 0;
  IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);

  // write to ACTIVE VLAN Table
  pcetable.table_index = table_index; //index of the VLAN ID configuration
  pcetable.table = IFX_ETHSW_PCE_ACTVLAN_INDEX;
  pcetable.key[0] = pPar->nVId;
  pcetable.val[0] = pPar->nFId; //Replacement Flag=0
  pcetable.valid = IFX_TRUE;
  // We fill all the PCE table requirement data
  pcetable.group = 0;
  pcetable.type = 0;
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

    // write to VLAN MAPPING Table
  pcetable.table = IFX_ETHSW_PCE_VLANMAP_INDEX;
  //pcetable.table = 0x2;
  //printk("pcetable.table = [0x%x]\n",pcetable.table);
  pcetable.val[0] = pPar->nVId;
  pcetable.val[1] = 0; //reset Port Map and Tag Map values
  pcetable.val[2] = 0; //reset Port Map and Tag Map values
//  printk("pcetable.table (739)= [0x%x]\n",pcetable.table);
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);
//  printk("pcetable.table (741)= [0x%x]\n",pcetable.table);
  //pcetable.table = 0x2;
  //ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_IdDelete(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_IdDelete_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_int_t table_index;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;

  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId);

  if (table_index == 0xFF)
  {
    printk("This vid doesn't exists\n");
      return IFX_ERROR;
  }

  VLAN_Table_Entry.valid = IFX_FALSE;
  VLAN_Table_Entry.vid = 0;
  VLAN_Table_Entry.fid = 0;
//  VLAN_Table_Entry.tf = IFX_FALSE;
  VLAN_Table_Entry.pm = 0;
  VLAN_Table_Entry.tm = 0;
    IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  pcetable.table_index = table_index; //index of the VLAN ID configuration

  pcetable.table = IFX_ETHSW_PCE_ACTVLAN_INDEX;
  pcetable.valid = IFX_FALSE;
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

  pcetable.table = IFX_ETHSW_PCE_VLANMAP_INDEX;
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_IdGet(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_IdGet_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_int_t table_index;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;

#ifdef DEBUG
  if (pPar->nVId == 9)
  {
    VLAN_Table_Print ( pEthSWDevHandle );
    return IFX_SUCCESS;
  }
#endif

  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId);

  if (table_index == 0xFF)
  {
      printk("This vid doesn't exists\n");
        return IFX_ERROR;
  }

  IFX_FLOW_VLAN_Table_Entry_Get ( pEthSWDevHandle, table_index, &VLAN_Table_Entry );
#if 0
    printk("            vid = %x\n", pEthSWDevHandle->VLAN_Table[table_index].vid);
    printk("            fid = %x\n", pEthSWDevHandle->VLAN_Table[table_index].fid);
    printk("            tf  = %x\n", pEthSWDevHandle->VLAN_Table[table_index].tf);
    printk("            pm  = %x\n", pEthSWDevHandle->VLAN_Table[table_index].pm);
    printk("            tm  = %x\n", pEthSWDevHandle->VLAN_Table[table_index].tm);
#endif
  pPar->nFId = VLAN_Table_Entry.fid;

#ifdef DEBUG
    IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  pcetable.table = IFX_ETHSW_PCE_ACTVLAN_INDEX;
  pcetable.table_index = table_index; //index of the VLAN ID configuration
  // pcetable.key[0] = pPar->nVId;
  ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
  printk("pPar->nFId = %d\n", pcetable.val[0]);
#endif

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_portCfg_t *pPar)
{

  IFX_uint32_t value;
  IFX_int_t table_index;
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;
  // nPortId:
  // port identification (0...6)
  int bUVR, bVIMR;
  IFX_boolean_t bIMBR, bEMBR;

  // nPVid:
  // read from PCE_DEFPVID,
  // retrieve the corresponding VLAN ID from the Active VLAN Table
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_DEFPVID_PVID_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_DEFPVID_PVID_SHIFT, VR9_PCE_DEFPVID_PVID_SIZE, &value);

  table_index = value;

  IFX_FLOW_VLAN_Table_Entry_Get ( pEthSWDevHandle, table_index, &VLAN_Table_Entry );
  pPar->nPortVId = VLAN_Table_Entry.vid;

  // bVlanUnknownDrop:
  // read from PCE_VCTRL.VIMR/.UVR
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_VCTRL_UVR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_UVR_SHIFT, VR9_PCE_VCTRL_UVR_SIZE, &value);
    bUVR = value;
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_VCTRL_VIMR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VIMR_SHIFT, VR9_PCE_VCTRL_VIMR_SIZE, &value);
    bVIMR = value;

    if ( bUVR == 1 && bVIMR == 1 )
    pPar->bVLAN_UnknownDrop = IFX_TRUE;
    else
    pPar->bVLAN_UnknownDrop = IFX_FALSE;

  // bVlanReAssign:
  // read from PCE_VCTRL.VSR
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_VCTRL_VSR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VSR_SHIFT, VR9_PCE_VCTRL_VSR_SIZE, &value);
  pPar->bVLAN_ReAssign = value;

  // bVlanMemberViolationIngress:
  // read from PCE_VCTRL.VIMR
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_VCTRL_VIMR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VIMR_SHIFT, VR9_PCE_VCTRL_VIMR_SIZE, &value);
    bIMBR = value;

  // bVlanMemberViolationEgress:
  // read from PCE_VCTRL.VEMR
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_VCTRL_VEMR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VEMR_SHIFT, VR9_PCE_VCTRL_VEMR_SIZE, &value);
    bEMBR = value;

    if (bIMBR == IFX_FALSE && bEMBR == IFX_FALSE)
       pPar->eVLAN_MemberViolation = IFX_ETHSW_VLAN_MEMBER_VIOLATION_NO;
    if (bIMBR == IFX_TRUE && bEMBR == IFX_FALSE)
       pPar->eVLAN_MemberViolation = IFX_ETHSW_VLAN_MEMBER_VIOLATION_INGRESS;
    if (bIMBR == IFX_FALSE && bEMBR == IFX_TRUE)
       pPar->eVLAN_MemberViolation = IFX_ETHSW_VLAN_MEMBER_VIOLATION_EGRESS;
    if (bIMBR == IFX_TRUE && bEMBR == IFX_TRUE)
       pPar->eVLAN_MemberViolation = IFX_ETHSW_VLAN_MEMBER_VIOLATION_BOTH;

  // eAdmitMode:
  // read from PCE_VCTRL.VINR
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_VCTRL_VINR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VINR_SHIFT, VR9_PCE_VCTRL_VINR_SIZE, &value);

  switch ( value ) {
    case 0:
        pPar->eAdmitMode = IFX_ETHSW_VLAN_ADMIT_ALL;
        break;
    case 1:
        pPar->eAdmitMode = IFX_ETHSW_VLAN_ADMIT_TAGGED;
        break;
    case 2:
        pPar->eAdmitMode = IFX_ETHSW_VLAN_ADMIT_UNTAGGED;
        break;
    default:
        break;
  }       /* -----  end switch  ----- */

  // bTLS:
  // read from PCE_PCTRL.TVM
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_0_TVM_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_PCTRL_0_TVM_SHIFT, VR9_PCE_PCTRL_0_TVM_SIZE, &value);
  pPar->bTVM = value;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_portCfg_t *pPar)
{

  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_uint32_t value;
  IFX_int_t table_index;
  // nPortId:
  // port identification (0...6)

  // nPVid:
  // write the VLAN index to PCE_DEFPVID
  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nPortVId);
  if (table_index == 0xFF)
  {
    printk("This vid doesn't exists\n");
      return IFX_ERROR;
  }
  else
  {
    value = table_index;
  }
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_DEFPVID_PVID_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_DEFPVID_PVID_SHIFT, VR9_PCE_DEFPVID_PVID_SIZE, value);

  // bVlanUnknownDrop:
  // write to PCE_VCTRL.VIMR/.UVR
  if ( pPar->bVLAN_UnknownDrop == IFX_TRUE )
    value = 1;
  else
    value = 0;
  
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_UVR_OFFSET + (10 * pPar->nPortId),
      VR9_PCE_VCTRL_UVR_SHIFT, VR9_PCE_VCTRL_UVR_SIZE, value);
  
  
  // bVlanReAssign:
  // write to PCE_VCTRL.VSR
  value = pPar->bVLAN_ReAssign;
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VSR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VSR_SHIFT, VR9_PCE_VCTRL_VSR_SIZE, value);

  // bVlanMemberViolationIngress:
  // write to PCE_VCTRL.VIMR
  switch ( pPar->eVLAN_MemberViolation ) {

    case IFX_ETHSW_VLAN_MEMBER_VIOLATION_NO:
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VIMR_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_VCTRL_VIMR_SHIFT, VR9_PCE_VCTRL_VIMR_SIZE, 0);
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VEMR_OFFSET + (10 * pPar->nPortId),
        VR9_PCE_VCTRL_VEMR_SHIFT, VR9_PCE_VCTRL_VEMR_SIZE, 0);
    break;

    case IFX_ETHSW_VLAN_MEMBER_VIOLATION_INGRESS:
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VIMR_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_VCTRL_VIMR_SHIFT, VR9_PCE_VCTRL_VIMR_SIZE, 1);
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VEMR_OFFSET + (10 * pPar->nPortId),
        VR9_PCE_VCTRL_VEMR_SHIFT, VR9_PCE_VCTRL_VEMR_SIZE, 0);
    break;

    case IFX_ETHSW_VLAN_MEMBER_VIOLATION_EGRESS:
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VIMR_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_VCTRL_VIMR_SHIFT, VR9_PCE_VCTRL_VIMR_SIZE, 0);
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VEMR_OFFSET + (10 * pPar->nPortId),
        VR9_PCE_VCTRL_VEMR_SHIFT, VR9_PCE_VCTRL_VEMR_SIZE, 1);
    break;

    case IFX_ETHSW_VLAN_MEMBER_VIOLATION_BOTH:
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VIMR_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_VCTRL_VIMR_SHIFT, VR9_PCE_VCTRL_VIMR_SIZE, 1);
       ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VEMR_OFFSET + (10 * pPar->nPortId),
        VR9_PCE_VCTRL_VEMR_SHIFT, VR9_PCE_VCTRL_VEMR_SIZE, 1);
    break;

    default:
    break;
  }       /* -----  end switch  ----- */

  // eAdmitMode:
  // write to PCE_VCTRL.VINR
  switch ( pPar->eAdmitMode ) {
    case IFX_ETHSW_VLAN_ADMIT_ALL:
           value = 0;
       break;
    case IFX_ETHSW_VLAN_ADMIT_TAGGED:
           value = 1;
       break;
    case IFX_ETHSW_VLAN_ADMIT_UNTAGGED:
           value = 2;
       break;
    default:
           value = 0;
       break;
  }       /* -----  end switch  ----- */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_VCTRL_VINR_OFFSET + (10 * pPar->nPortId),
    VR9_PCE_VCTRL_VINR_SHIFT, VR9_PCE_VCTRL_VINR_SIZE, value);


  // bTLS:
  // write to PCE_PCTRL.TVM
  if ( pPar->bTVM == IFX_TRUE)
    value = 1;
  else
  	value = 0;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_0_TVM_OFFSET + (10 * pPar->nPortId),
      VR9_PCE_PCTRL_0_TVM_SHIFT, VR9_PCE_PCTRL_0_TVM_SIZE, value);


  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_PortMemberAdd(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_portMemberAdd_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_int_t table_index;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;

  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId);

  if (table_index == 0xFF)
  {
    printk("This vid doesn't exists\n");
      return IFX_ERROR;
  }

  IFX_FLOW_VLAN_Table_Entry_Get(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  if (VLAN_Table_Entry.reserved == IFX_TRUE)
  {
    printk("This vid was already reserved, can not add it\n");
    	return IFX_ERROR;
  }
    
  VLAN_Table_Entry.pm |= 1 << pPar->nPortId;
  if (pPar->bVLAN_TagEgress)
  VLAN_Table_Entry.pm |= 100 << pPar->nPortId;
  IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);

//  pcetable.table_index = table_index; //index of the VLAN ID configuration
  pcetable.table = IFX_ETHSW_PCE_VLANMAP_INDEX;
  pcetable.table_index = table_index; //vlan_index retrieved from the Active VLAN table

  ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);

  pcetable.table = 0x2;
  pcetable.table_index = table_index; //vlan_index retrieved from the Active VLAN table
  pcetable.val[1] |= 1 << pPar->nPortId;

  if (pPar->bVLAN_TagEgress)
    pcetable.val[2] |= 1 << pPar->nPortId;

  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

  pcetable.table = 0x2;
  pcetable.table_index = table_index; //vlan_index retrieved from the Active VLAN table
  pcetable.val[1] |= 1 << pPar->nPortId;

  if (pPar->bVLAN_TagEgress)
    pcetable.val[2] |= 1 << pPar->nPortId;

  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_PortMemberRemove(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_portMemberRemove_t *pPar)
{

  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;
  IFX_int_t table_index;

  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId);

  if (table_index == 0xFF)
  {
    printk("This vid doesn't exists\n");
      return IFX_ERROR;
  }

  IFX_FLOW_VLAN_Table_Entry_Get(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  VLAN_Table_Entry.pm &= ~(1 << pPar->nPortId);
  VLAN_Table_Entry.pm &= ~(100 << pPar->nPortId);
  IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);

  pcetable.table = IFX_ETHSW_PCE_VLANMAP_INDEX;
  pcetable.table_index = table_index; //vlan_index retrieved from the Active VLAN table
  ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
  pcetable.val[1] &= ~(1 << pPar->nPortId);
  pcetable.val[1] &= ~(100 << pPar->nPortId);
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_ReservedAdd(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_reserved_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_int_t table_index;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;

  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId);

  if (table_index == 0xFF)
  {
    printk("This vid doesn't exists, Please create VID first\n");
      return IFX_ERROR;
  }
  
  IFX_FLOW_VLAN_Table_Entry_Get(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  if ( VLAN_Table_Entry.pm != 0)
  {
    printk("This VID was already add into the member, can not reserve\n");
      return IFX_ERROR;  	
  }
  
  if ( VLAN_Table_Entry.tm != 0)
  {
    printk("This VID was already add into the member, can not reserve\n");
      return IFX_ERROR;  	
  }
  
  VLAN_Table_Entry.reserved = IFX_TRUE;
  IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  
  pcetable.table_index = table_index; //index of the VLAN ID configuration
  pcetable.table = IFX_ETHSW_PCE_ACTVLAN_INDEX;
  pcetable.val[0] |= (1 << 8);
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VLAN_ReservedRemove(IFX_void_t *pDevCtx, IFX_ETHSW_VLAN_reserved_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_int_t table_index;
  IFX_FLOW_VLAN_tableEntry_t VLAN_Table_Entry;

  table_index = IFX_FLOW_VLAN_Table_Index_Find(pEthSWDevHandle, pPar->nVId);

  if (table_index == 0xFF)
  {
    printk("This vid doesn't exists, Please create VID first\n");
      return IFX_ERROR;
  }

  IFX_FLOW_VLAN_Table_Entry_Get(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  if ( VLAN_Table_Entry.pm != 0)
  {
    printk("This VID was already add into the member, can not remove the reserve\n");
      return IFX_ERROR;  	
  }
  
  if ( VLAN_Table_Entry.tm != 0)
  {
    printk("This VID was already add into the member, can not remove the reserve\n");
      return IFX_ERROR;  	
  }

  if (VLAN_Table_Entry.reserved == IFX_FALSE)
  {
    printk("This VID was not reserve, please reserve it first\n");
      return IFX_ERROR;  	  	 
  }
  else
  {
    VLAN_Table_Entry.reserved = IFX_FALSE;
    IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);  	
  }
  IFX_FLOW_VLAN_Table_Entry_Set(pEthSWDevHandle, table_index, &VLAN_Table_Entry);
  
  pcetable.table_index = table_index; //index of the VLAN ID configuration
  pcetable.table = IFX_ETHSW_PCE_ACTVLAN_INDEX;
  pcetable.val[0] |= (0 << 8);
  ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);  
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_MeterCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_meterCfg_t *pPar)
{
	IFX_uint32_t nMeterId = pPar->nMeterId;
  IFX_uint32_t  value, exp, mant, i, exp_data = 1;

  
  if( nMeterId > 7 )
    return IFX_ERROR;

  /* Enable/Disable the meter shaper */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_TCM_CTRL_TCMEN_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CTRL_TCMEN_SHIFT, VR9_PCE_TCM_CTRL_TCMEN_SIZE, &value);
  pPar->bEnable = value;                                          
                                          
  /* Committed Burst Size */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_TCM_CBS_CBS_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CBS_CBS_SHIFT, VR9_PCE_TCM_CBS_CBS_SIZE, &value);
  pPar->nCbs = value;                                          	
                                          
  /* Excess Burst Size (EBS [bytes]) */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_TCM_EBS_EBS_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_EBS_EBS_SHIFT, VR9_PCE_TCM_EBS_EBS_SIZE, &value);
  pPar->nEbs = value;                                          
                                          
  /* Rate Counter Exponent */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_TCM_CIR_EXP_EXP_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CIR_EXP_EXP_SHIFT, VR9_PCE_TCM_CIR_EXP_EXP_SIZE, &exp);
                                          
  /* Rate Counter Mantissa */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_TCM_CIR_MANT_MANT_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CIR_MANT_MANT_SHIFT, VR9_PCE_TCM_CIR_MANT_MANT_SIZE, &mant);
  /* calc the Rate */
  for (i=1;i < exp;i++)
    exp_data = exp_data * 2;
    
  value = ((25 * 64) / ((mant + 1) * exp_data));
  pPar->nRate = value;                                          
                                                                                                          	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_MeterCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_meterCfg_t *pPar)
{
	IFX_uint32_t nMeterId = pPar->nMeterId;
  IFX_uint32_t  exp, mant, rate;

  
  if( nMeterId > 7 )
    return IFX_ERROR;

                                          
  /* Committed Burst Size */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_TCM_CBS_CBS_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CBS_CBS_SHIFT, VR9_PCE_TCM_CBS_CBS_SIZE, pPar->nCbs);	
                                          
  /* Excess Burst Size (EBS [bytes]) */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_TCM_EBS_EBS_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_EBS_EBS_SHIFT, VR9_PCE_TCM_EBS_EBS_SIZE, pPar->nEbs);
  
  /* Calc the Rate and convert to MANT and EXP*/
  rate = pPar->nRate;
  
  calcToken(rate, &mant, &exp);              
                     
  /* Rate Counter Exponent */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_TCM_CIR_EXP_EXP_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CIR_EXP_EXP_SHIFT, VR9_PCE_TCM_CIR_EXP_EXP_SIZE, exp);
                                          
  /* Rate Counter Mantissa */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_TCM_CIR_MANT_MANT_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CIR_MANT_MANT_SHIFT, VR9_PCE_TCM_CIR_MANT_MANT_SIZE, mant);
                                          
 /* Enable/Disable the meter shaper */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_TCM_CTRL_TCMEN_OFFSET + (nMeterId * 7),
                                          VR9_PCE_TCM_CTRL_TCMEN_SHIFT, VR9_PCE_TCM_CTRL_TCMEN_SIZE, pPar->bEnable);
                                           
                                                                                                                                                                                                                  	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_MeterPortAssign(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_meterPort_t *pPar)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
	IFX_uint32_t  EgressPortId, IngressPortId, value1, value2;

  value1 = 0;
  while ( value1++ < 8 ) {	
    pcetable.table = IFX_ETHSW_PCE_METER_INS_0_INDEX;
    pcetable.table_index = value1; //index of the Meter Ins 0 configuration

    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    
    if (pcetable.valid == 1)
    {
      EgressPortId = pcetable.key[0] & 0xF;
      IngressPortId = (pcetable.key[0] >> 8) & 0xF;
      
      value2 = 0;
      if ((EgressPortId == pPar->nPortEgressId) && (IngressPortId == pPar->nPortIngressId))
      {
      	while ( value2++ < 8 ) {
      		pcetable.table = IFX_ETHSW_PCE_METER_INS_1_INDEX;
          pcetable.table_index = value1; //index of the Meter Ins 1 configuration
      		
      		ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
      		
      		if (pcetable.valid == 1)
      		{
      			EgressPortId = pcetable.key[0] & 0xF;
      			IngressPortId = (pcetable.key[0] >> 8) & 0xF;
      			
      			if ((EgressPortId == pPar->nPortEgressId) && (IngressPortId == pPar->nPortIngressId))
      			  return IFX_ERROR;
      	  }
      	}
       }	
      
      pcetable.key[0] = (pPar->nPortEgressId << 8) | pPar->nPortIngressId;
      pcetable.mask = 0x7;
      pcetable.val[0] = pPar->nMeterId;
      pcetable.valid = 1;
      
      ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);    
     }
  	}
  	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_MeterPortDeassign(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_meterPort_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_MeterPortGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_meterPortGet_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_uint32_t value = 0;
  
  printk("-------------------------------------------------------------------\n");
  printk(" Table Index |  Meter Id  | Egress PortID | Igress PortID | eDir | \n");
  printk("-------------------------------------------------------------------\n"); 
  
  while (value++ <= 8) {	
    pcetable.table = IFX_ETHSW_PCE_METER_INS_0_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    printk("  %2d  | %02x   |   %02x   | %02x   |   %02x  |\n", value, pcetable.val[0], 
                         ((pcetable.key[0] >> 8) & 0xF), (pcetable.key[0] & 0xF), 0);
  }   
  	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_DSCP_ClassGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_DSCP_ClassCfg_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_uint32_t  value;

  for ( value =0; value <= 63; value++) {	
    pcetable.table = IFX_ETHSW_PCE_DSCP_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

//    printk("table_index = %d\n",value);
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    pPar->nTrafficClass[value] = pcetable.val[0];
  }

  return IFX_SUCCESS;

}

IFX_return_t IFX_FLOW_QoS_DSCP_ClassSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_DSCP_ClassCfg_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_uint32_t  value;

  for( value =0; value <= 63; value++) {	
    pcetable.table = IFX_ETHSW_PCE_DSCP_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

    pcetable.val[0] = pPar->nTrafficClass[value];

    ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_ClassDSCP_Get(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ClassDSCP_Cfg_t *pPar)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
	IFX_uint32_t  value;

  for ( value =0; value <= 16; value++) {	
    pcetable.table = IFX_ETHSW_PCE_REMARKING_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

//    printk("table_index = %d\n",value);
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    pPar->nDSCP[value] = pcetable.val[0] & 0x2F;
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_ClassDSCP_Set(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ClassDSCP_Cfg_t *pPar)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
	IFX_uint32_t  value;
	IFX_uint32_t  nDSCP, nPCP;

  for( value =0; value <= 16; value++) {	
    pcetable.table = IFX_ETHSW_PCE_REMARKING_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    nPCP = (pcetable.val[0] >> 8 ) & 0x7;
    nDSCP = pPar->nDSCP[value] & 0x2F;
    
    pcetable.val[0] = (nPCP << 8) | nDSCP;

    ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);
  }
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_DSCP_DropPrecedenceCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_DSCP_DropPrecedenceCfg_t *pPar)
{
	return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_DSCP_DropPrecedenceCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_DSCP_DropPrecedenceCfg_t *pPar)
{
	return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_PortRemarkingCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_portRemarkingCfg_t *pPar)
{
	IFX_uint32_t nPortId = pPar->nPortId;
	IFX_uint32_t  value, value_CLPEN=0, value_DPEN=0, value_DSCPMOD=0;
	
	if ( nPortId > 6 )
		return IFX_ERROR;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_0_CLPEN_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_0_CLPEN_SHIFT, VR9_PCE_PCTRL_0_CLPEN_SIZE, &value_CLPEN);
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_0_DPEN_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_0_DPEN_SHIFT, VR9_PCE_PCTRL_0_DPEN_SIZE, &value_DPEN);
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_2_DSCPMOD_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCPMOD_SHIFT, VR9_PCE_PCTRL_2_DSCPMOD_SIZE, &value_DSCPMOD);

  printk("GET: value_CLPEN = %x value_DPEN = %x value_DSCPMOD = %x\n",value_CLPEN, value_DPEN, value_DSCPMOD);                   		

  if (( value_CLPEN == 0 ) && ( value_DPEN == 0 ) && (value_DSCPMOD == 0))
  	pPar->eDSCP_IngressRemarkingEnable = IFX_ETHSW_DSCP_REMARK_DISABLE;
  else if (( value_CLPEN == 1 ) && ( value_DPEN == 0 ) && ( value_DSCPMOD == 0 ))
  	pPar->eDSCP_IngressRemarkingEnable = IFX_ETHSW_DSCP_REMARK_TC6;
  else if (( value_CLPEN == 1 ) && ( value_DPEN == 0 ) && ( value_DSCPMOD == 1 ))
  	pPar->eDSCP_IngressRemarkingEnable = IFX_ETHSW_DSCP_REMARK_TC3;
  else if (( value_CLPEN == 0 ) && ( value_DPEN == 1 ) && ( value_DSCPMOD == 1 ))
  	pPar->eDSCP_IngressRemarkingEnable = IFX_ETHSW_DSCP_REMARK_DP3;
  else if (( value_CLPEN == 1 ) && ( value_DPEN == 1 ) && ( value_DSCPMOD == 1 ))
  	pPar->eDSCP_IngressRemarkingEnable = IFX_ETHSW_DSCP_REMARK_DP3_TC3;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_0_PCPEN_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_0_PCPEN_SHIFT, VR9_PCE_PCTRL_0_PCPEN_SIZE, &value);

  pPar->bPCP_IngressRemarkingEnable = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_FDMA_PCTRL_DSCPRM_OFFSET + (6 * pPar->nPortId),
          VR9_FDMA_PCTRL_DSCPRM_SHIFT, VR9_FDMA_PCTRL_DSCPRM_SIZE, &value);

  pPar->bDSCP_EgressRemarkingEnable = value;  

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_FDMA_PCTRL_VLANMOD_OFFSET + (6 * pPar->nPortId),
          VR9_FDMA_PCTRL_VLANMOD_SHIFT, VR9_FDMA_PCTRL_VLANMOD_SIZE, &value);

  if ( value == 3)          
    pPar->bPCP_EgressRemarkingEnable = IFX_ENABLE;
  else
  	pPar->bPCP_EgressRemarkingEnable = IFX_DISABLE;
       
	return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_PortRemarkingCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_portRemarkingCfg_t *pPar)
{
	IFX_uint32_t nPortId = pPar->nPortId;
	IFX_uint32_t  value, value_CLPEN=0, value_DPEN=0, value_DSCPMOD=0;
	
	if ( nPortId > 6 )
		return IFX_ERROR;

	switch (pPar->eDSCP_IngressRemarkingEnable) {
		case IFX_ETHSW_DSCP_REMARK_DISABLE:
			value_CLPEN = 0;
			value_DPEN = 0;
			value_DSCPMOD = 0;
			break;
		case IFX_ETHSW_DSCP_REMARK_TC6:
			value_CLPEN = 1;
			value_DPEN = 0;
			value_DSCPMOD = 0;
			break;			
		case IFX_ETHSW_DSCP_REMARK_TC3:
			value_CLPEN = 1;
			value_DPEN = 0;
			value_DSCPMOD = 1;
			break;			
		case IFX_ETHSW_DSCP_REMARK_DP3:
			value_CLPEN = 0;
			value_DPEN = 1;
			value_DSCPMOD = 1;
			break;			
	  case IFX_ETHSW_DSCP_REMARK_DP3_TC3:
			value_CLPEN = 1;
			value_DPEN = 1;
			value_DSCPMOD = 1;
			break;	  	
	}
	
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_0_CLPEN_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_0_CLPEN_SHIFT, VR9_PCE_PCTRL_0_CLPEN_SIZE, value_CLPEN);
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_0_DPEN_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_0_DPEN_SHIFT, VR9_PCE_PCTRL_0_DPEN_SIZE, value_DPEN);
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_DSCPMOD_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCPMOD_SHIFT, VR9_PCE_PCTRL_2_DSCPMOD_SIZE, value_DSCPMOD);                    		
  
  value = pPar->bPCP_IngressRemarkingEnable;  
 
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_0_PCPEN_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_0_PCPEN_SHIFT, VR9_PCE_PCTRL_0_PCPEN_SIZE, value);
   
  value = pPar->bDSCP_EgressRemarkingEnable;   
   
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_FDMA_PCTRL_DSCPRM_OFFSET + (10 * pPar->nPortId),
          VR9_FDMA_PCTRL_DSCPRM_SHIFT, VR9_FDMA_PCTRL_DSCPRM_SIZE, value);
          
  if (pPar->bPCP_EgressRemarkingEnable == IFX_ENABLE)
  	value = 3;
  else
  	value = 0;
  
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_FDMA_PCTRL_VLANMOD_OFFSET + (6 * pPar->nPortId),
          VR9_FDMA_PCTRL_VLANMOD_SHIFT, VR9_FDMA_PCTRL_VLANMOD_SIZE, value);
                    
  value = pPar->bDSCP_EgressRemarkingEnable;
  
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_FDMA_PCTRL_DSCPRM_OFFSET + (6 * pPar->nPortId),
          VR9_FDMA_PCTRL_DSCPRM_SHIFT, VR9_FDMA_PCTRL_DSCPRM_SIZE, value);
  	
	return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_ClassPCP_Get(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ClassPCP_Cfg_t *pPar)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
	IFX_uint32_t  value;

  for ( value =0; value <= 16; value++) {	
    pcetable.table = IFX_ETHSW_PCE_REMARKING_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

//    printk("table_index = %d\n",value);
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    pPar->nPCP[value] = (pcetable.val[0] >> 8 ) & 0x7;
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_ClassPCP_Set(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ClassPCP_Cfg_t *pPar)
{
	IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
	IFX_uint32_t  value;
	IFX_uint32_t  nDSCP, nPCP;

  for( value =0; value <= 16; value++) {	
    pcetable.table = IFX_ETHSW_PCE_REMARKING_INDEX;
    pcetable.table_index = value; //index of the DSCP configuration

    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    nDSCP = pcetable.val[0] & 0x2F;
    nPCP = pPar->nPCP[value] & 0x7;
    
    pcetable.val[0] = (nPCP << 8) | nDSCP;

    ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);
  }
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_PCP_ClassGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_PCP_ClassCfg_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_uint32_t  value;

   for ( value =0; value < 8; value++) {	
    pcetable.table = IFX_ETHSW_PCE_PCP_INDEX;
    pcetable.table_index = value; //index of the PCP configuration

    //printk("table_index = %d\n",value);
    ifx_ethsw_xwayflow_pce_table_read(pDevCtx, &pcetable);
    pPar->nTrafficClass[value] = pcetable.val[0];
  }
 
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_PCP_ClassSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_PCP_ClassCfg_t *pPar)
{
  IFX_ETHSW_XWAYFLOW_PCE_TABLE_ENTRY_t pcetable;
  IFX_uint32_t  value;

  for ( value = 0; value < 8; value++) {	
    pcetable.table = IFX_ETHSW_PCE_PCP_INDEX;
    pcetable.table_index = value; //index of the PCP configuration

    pcetable.val[0] = pPar->nTrafficClass[value];

    ifx_ethsw_xwayflow_pce_table_write(pDevCtx, &pcetable);    
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_portCfg_t *pPar)
{
	IFX_uint32_t  value, value_DSCP, value_PCP;
	
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_2_DSCP_OFFSET + (10 * pPar->nPortId),
             VR9_PCE_PCTRL_2_DSCP_SHIFT, VR9_PCE_PCTRL_2_DSCP_SIZE, &value_DSCP);
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_2_PCP_OFFSET + (10 * pPar->nPortId),
             VR9_PCE_PCTRL_2_PCP_SHIFT, VR9_PCE_PCTRL_2_PCP_SIZE, &value_PCP);	
             
  if ((value_DSCP == 1) && (value_PCP == 1))
  	pPar->eClassMode = 4;
  else if ((value_DSCP == 2) && (value_PCP == 1))
  	pPar->eClassMode = 3;  	
  else if ((value_DSCP == 0) && (value_PCP == 1))
  	pPar->eClassMode = 2;
  else if ((value_DSCP == 2) && (value_PCP == 0))
  	pPar->eClassMode = 1;
  else if ((value_DSCP == 0) && (value_PCP == 0))
  	pPar->eClassMode = 0;
  else
  	pPar->eClassMode = 0;
  	
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PCTRL_2_PCLASS_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCLASS_SHIFT, VR9_PCE_PCTRL_2_PCLASS_SIZE, &value);  	

   pPar->nTrafficClass = value;
     	  	  	  	  		  	               
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_portCfg_t *pPar)
{
	switch (pPar->eClassMode) {
    case IFX_ETHSW_QOS_CLASS_SELECT_NO:
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_DSCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCP_SHIFT, VR9_PCE_PCTRL_2_DSCP_SIZE, 0);
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_PCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCP_SHIFT, VR9_PCE_PCTRL_2_PCP_SIZE, 0);
        break;          	
    case IFX_ETHSW_QOS_CLASS_SELECT_DSCP:
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_DSCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCP_SHIFT, VR9_PCE_PCTRL_2_DSCP_SIZE, 2);
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_PCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCP_SHIFT, VR9_PCE_PCTRL_2_PCP_SIZE, 0);
        break;           	
    case IFX_ETHSW_QOS_CLASS_SELECT_PCP:
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_DSCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCP_SHIFT, VR9_PCE_PCTRL_2_DSCP_SIZE, 0);
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_PCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCP_SHIFT, VR9_PCE_PCTRL_2_PCP_SIZE, 1);
        break;           	
    case IFX_ETHSW_QOS_CLASS_SELECT_DSCP_PCP:
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_DSCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCP_SHIFT, VR9_PCE_PCTRL_2_DSCP_SIZE, 2);
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_PCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCP_SHIFT, VR9_PCE_PCTRL_2_PCP_SIZE, 1);
        break;           	
    case IFX_ETHSW_QOS_CLASS_SELECT_PCP_DSCP:
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_DSCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_DSCP_SHIFT, VR9_PCE_PCTRL_2_DSCP_SIZE, 1);
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_PCP_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCP_SHIFT, VR9_PCE_PCTRL_2_PCP_SIZE, 1);
        break;           	
  }
  
  if (pPar->nTrafficClass > 0xF)
  	return IFX_ERROR;
  else
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PCTRL_2_PCLASS_OFFSET + (10 * pPar->nPortId),
          VR9_PCE_PCTRL_2_PCLASS_SHIFT, VR9_PCE_PCTRL_2_PCLASS_SIZE, pPar->nTrafficClass);  
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_QueuePortGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_queuePort_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_QueuePortSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_queuePort_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_SchedulerCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_schedulerCfg_t *pPar)
{
  IFX_int32_t nQueueId = pPar->nQueueId;
  IFX_uint32_t  value;

  if( nQueueId > 31 )
    return IFX_ERROR;

  /* Set the BM RAM ADDR  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_ADDR_ADDR_OFFSET,
                                             VR9_BM_RAM_ADDR_ADDR_SHIFT, VR9_BM_RAM_ADDR_ADDR_SIZE, nQueueId);

  /* Specify the WFQ = 0x8 */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_ADDR_OFFSET,
                                              VR9_BM_RAM_CTRL_ADDR_SHIFT, VR9_BM_RAM_CTRL_ADDR_SIZE, 0x8);

  value = 1;
  /* Active */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, value);

  while (value == 1)
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, &value);
    value = value & 0x8000;
  }                                              

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_VAL_0_VAL0_OFFSET,
                                              VR9_BM_RAM_VAL_0_VAL0_SHIFT, VR9_BM_RAM_VAL_0_VAL0_SIZE, &value);
  
  if( value == 0xFFFF )
    pPar->eType = IFX_ETHSW_QOS_SCHEDULER_STRICT;
  else
    pPar->eType = IFX_ETHSW_QOS_SCHEDULER_WFQ;
                           
  pPar->nWeight = value;                                              
     
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_SchedulerCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_schedulerCfg_t *pPar)
{
  IFX_int32_t nQueueId = pPar->nQueueId;
  IFX_uint32_t  value;

  if( nQueueId > 31 )
    return IFX_ERROR;

  /* Set the BM RAM ADDR  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_ADDR_ADDR_OFFSET,
                                             VR9_BM_RAM_ADDR_ADDR_SHIFT, VR9_BM_RAM_ADDR_ADDR_SIZE, nQueueId);

  /* Specify the WFQ = 0x8 */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_ADDR_OFFSET,
                                              VR9_BM_RAM_CTRL_ADDR_SHIFT, VR9_BM_RAM_CTRL_ADDR_SIZE, 0x8);

  if( pPar->eType == IFX_ETHSW_QOS_SCHEDULER_STRICT )
    value = 0xFFFF;
  else
    value = pPar->nWeight;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_VAL_0_VAL0_OFFSET,
                                              VR9_BM_RAM_VAL_0_VAL0_SHIFT, VR9_BM_RAM_VAL_0_VAL0_SIZE, value);

  /* Table Access Operation Mode Write */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_OPMOD_OFFSET,
                                              VR9_BM_RAM_CTRL_OPMOD_SHIFT, VR9_BM_RAM_CTRL_OPMOD_SIZE, 0x1);
  value = 1;
  /* Active */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, value);

  while (value == 1)
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, &value);
    value = value & 0x8000;
  }           
  
  return IFX_SUCCESS;

}


IFX_return_t IFX_FLOW_QoS_ShaperCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ShaperCfg_t *pPar)
{
  IFX_int32_t nRateShaperId = pPar->nRateShaperId;
  IFX_uint32_t  value, exp, mant, i, exp_data = 1;

  if ( nRateShaperId > 15)
  	return IFX_ERROR;
  	
  /* Enable/Disable the rate shaper  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_RS_CTRL_RSEN_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CTRL_RSEN_SHIFT, VR9_RS_CTRL_RSEN_SIZE, &value);
  
  pPar->bEnable = value;
  
  /* Committed Burst Size (CBS [bytes]) */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_RS_CBS_CBS_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CBS_CBS_SHIFT, VR9_RS_CBS_CBS_SIZE, &value);                                             
  pPar->nCbs = value;
                                             
  /** Rate [Mbit/s] */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_RS_CIR_EXP_EXP_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CIR_EXP_EXP_SHIFT, VR9_RS_CIR_EXP_EXP_SIZE, &exp);                                               
  
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_RS_CIR_MANT_MANT_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CIR_MANT_MANT_SHIFT, VR9_RS_CIR_MANT_MANT_SIZE, &mant);

  /* calc the Rate */
  for (i=1;i < exp;i++)
    exp_data = exp_data * 2;
  
  value = ((25 * 64) / ((mant + 1) * exp_data));
  pPar->nRate = value;                      
                                    	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_ShaperCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ShaperCfg_t *pPar)
{
  IFX_int32_t nRateShaperId = pPar->nRateShaperId;
  IFX_uint32_t  value, exp = 0, mant = 0, rate;


  if ( nRateShaperId > 15)
  	return IFX_ERROR;

  value = pPar->nCbs;
  /* Committed Burst Size (CBS [bytes]) */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_RS_CBS_CBS_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CBS_CBS_SHIFT, VR9_RS_CBS_CBS_SIZE, value);
                                             
  /* Rate [kbit/s] */
  /* Calc the Rate */
  rate = pPar->nRate;
  calcToken(rate, &mant, &exp);
  
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_RS_CIR_EXP_EXP_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CIR_EXP_EXP_SHIFT, VR9_RS_CIR_EXP_EXP_SIZE, exp);                                               
  
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_RS_CIR_MANT_MANT_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CIR_MANT_MANT_SHIFT, VR9_RS_CIR_MANT_MANT_SIZE, mant);                                              
  
  /* Enable/Disable the rate shaper  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_RS_CTRL_RSEN_OFFSET + (nRateShaperId * 0x5),
                                             VR9_RS_CTRL_RSEN_SHIFT, VR9_RS_CTRL_RSEN_SIZE, pPar->bEnable);
                                                                                          
  return IFX_SUCCESS;                                             
}

IFX_return_t IFX_FLOW_QoS_ShaperQueueAssign(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ShaperQueue_t *pPar)
{
	IFX_uint8_t nRateShaperId = pPar->nRateShaperId;
	IFX_uint8_t nQueueId = pPar->nQueueId;
	IFX_uint32_t value1, value2;
	
  /* Rate Shaper 1 Enable  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_RS_EN1_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN1_SHIFT, VR9_PQM_RS_EN1_SIZE, &value1);

  /* Rate Shaper 2 Enable  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_RS_EN2_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN2_SHIFT, VR9_PQM_RS_EN2_SIZE, &value2);
                                          	                                          
  if ( value1 == 1)
    return IFX_SUCCESS;
  else if (value2 == 1)
  	return IFX_SUCCESS;
  else if (value1 == 0) {
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_RS_RS1_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_RS1_SHIFT, VR9_PQM_RS_RS1_SIZE, nQueueId);
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_RS_EN1_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN1_SHIFT, VR9_PQM_RS_EN1_SIZE, 0x1);                          
  } else if (value2 == 0){
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_RS_RS2_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_RS2_SHIFT, VR9_PQM_RS_RS2_SIZE, nQueueId);
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_RS_EN2_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN2_SHIFT, VR9_PQM_RS_EN2_SIZE, 0x1);                          
  }  
                                                                                    
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_ShaperQueueDeassign(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_ShaperQueue_t *pPar)
{
	IFX_uint8_t nRateShaperId = pPar->nRateShaperId;
	IFX_uint8_t nQueueId = pPar->nQueueId;
	IFX_uint32_t value1, value2;
	IFX_uint32_t value3, value4;
	
  /* Rate Shaper 1 Enable  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_RS_EN1_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN1_SHIFT, VR9_PQM_RS_EN1_SIZE, &value1);
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_RS_RS1_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_RS1_SHIFT, VR9_PQM_RS_RS1_SIZE, &value2);

  /* Rate Shaper 2 Enable  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_RS_EN2_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN2_SHIFT, VR9_PQM_RS_EN2_SIZE, &value3);
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_RS_RS2_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_RS2_SHIFT, VR9_PQM_RS_RS2_SIZE, &value4);
                                                                                                                          
	if ((value1 == nRateShaperId) && (value2 == nQueueId))
  {
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_RS_EN1_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN1_SHIFT, VR9_PQM_RS_EN1_SIZE, 0);
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_RS_CTRL_RSEN_OFFSET + (nRateShaperId * 5),
                                          VR9_RS_CTRL_RSEN_SHIFT, VR9_RS_CTRL_RSEN_SIZE, 0);                                                	
  }
  else if ((value3 == nRateShaperId) && (value4 == nQueueId))
  {
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_RS_EN2_OFFSET + (nRateShaperId * 2),
                                          VR9_PQM_RS_EN2_SHIFT, VR9_PQM_RS_EN2_SIZE, 0);
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_RS_CTRL_RSEN_OFFSET + (nRateShaperId * 5),
                                          VR9_RS_CTRL_RSEN_SHIFT, VR9_RS_CTRL_RSEN_SIZE, 0);                                          
  }
                        
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_StormAdd(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_stormCfg_t *pPar)
{

  /*  Storm Control Mode  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONMOD_SHIFT, VR9_PCE_GCTRL_0_SCONMOD_SIZE, pPar->nMeterId);  
  
  /* Meter instances used for broadcast traffic  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONBC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONBC_SHIFT, VR9_PCE_GCTRL_0_SCONBC_SIZE, pPar->bBroadcast);
  /* Meter instances used for multicast traffic  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONMC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONMC_SHIFT, VR9_PCE_GCTRL_0_SCONMC_SIZE, pPar->bMulticast);
  /* Meter instances used for unknown unicast traffic  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONUC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONUC_SHIFT, VR9_PCE_GCTRL_0_SCONUC_SIZE, pPar->bUnknownUnicast);                                                                                    	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_StormCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_stormCfg_t *pPar)
{
	IFX_uint32_t value;
  
  /*  Storm Control Mode  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_SCONMOD_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONMOD_SHIFT, VR9_PCE_GCTRL_0_SCONMOD_SIZE, &value);  
  pPar->nMeterId = value;
  
  /* Meter instances used for broadcast traffic  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_SCONBC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONBC_SHIFT, VR9_PCE_GCTRL_0_SCONBC_SIZE, &value );          
  pPar->bBroadcast = value;
                                            
  /* Meter instances used for multicast traffic  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_SCONMC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONMC_SHIFT, VR9_PCE_GCTRL_0_SCONMC_SIZE, &value );           
  pPar->bMulticast = value;
  
  /* Meter instances used for unknown unicast traffic  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_SCONUC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONUC_SHIFT, VR9_PCE_GCTRL_0_SCONUC_SIZE, &value);	
  pPar->bUnknownUnicast = value;
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_StormRemove(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_stormCfg_t *pPar)
{
  /* Todo: Need to check the program sequence */
  
  /* Meter instances used for broadcast traffic  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONBC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONBC_SHIFT, VR9_PCE_GCTRL_0_SCONBC_SIZE, pPar->bBroadcast);
  /* Meter instances used for multicast traffic  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONMC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONMC_SHIFT, VR9_PCE_GCTRL_0_SCONMC_SIZE, pPar->bMulticast);
  /* Meter instances used for unknown unicast traffic  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_SCONUC_OFFSET,
                                          VR9_PCE_GCTRL_0_SCONUC_SHIFT, VR9_PCE_GCTRL_0_SCONUC_SIZE, pPar->bUnknownUnicast);
  
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_WredCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_WRED_Cfg_t *pPar)
{
	/* Description: 'Drop Probability Profile' */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_QUEUE_GCTRL_DPROB_OFFSET,
                                             VR9_BM_QUEUE_GCTRL_DPROB_SHIFT, VR9_BM_QUEUE_GCTRL_DPROB_SIZE, &pPar->eProfile);
                                             
  /* WRED Red Threshold - Minimum */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_WRED_RTH_0_MINTH_OFFSET,
                                             VR9_BM_WRED_RTH_0_MINTH_SHIFT, VR9_BM_WRED_RTH_0_MINTH_SIZE, &pPar->nRed_Min);

  /* WRED Red Threshold - Maximum */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_WRED_RTH_1_MAXTH_OFFSET,
                                             VR9_BM_WRED_RTH_1_MAXTH_SHIFT, VR9_BM_WRED_RTH_1_MAXTH_SIZE, &pPar->nRed_Max);
  
  /* WRED Yellow Threshold - Minimum */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_WRED_YTH_0_MINTH_OFFSET,
                                             VR9_BM_WRED_YTH_0_MINTH_SHIFT, VR9_BM_WRED_YTH_0_MINTH_SIZE, &pPar->nYellow_Min);
  
  /* WRED Yellow Threshold - Maximum */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_WRED_YTH_1_MAXTH_OFFSET,
                                             VR9_BM_WRED_YTH_1_MAXTH_SHIFT, VR9_BM_WRED_YTH_1_MAXTH_SIZE, &pPar->nYellow_Max);
  
  /* WRED Green Threshold - Minimum */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_WRED_GTH_0_MINTH_OFFSET,
                                             VR9_BM_WRED_GTH_0_MINTH_SHIFT, VR9_BM_WRED_GTH_0_MINTH_SIZE, &pPar->nGreen_Min);
  
  /* WRED Green Threshold - Maximum */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_WRED_GTH_1_MAXTH_OFFSET,
                                             VR9_BM_WRED_GTH_1_MAXTH_SHIFT, VR9_BM_WRED_GTH_1_MAXTH_SIZE, &pPar->nGreen_Max);
            	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_WredCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_WRED_Cfg_t *pPar)
{
	
	/* Description: 'Drop Probability Profile' */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_QUEUE_GCTRL_DPROB_OFFSET,
                                             VR9_BM_QUEUE_GCTRL_DPROB_SHIFT, VR9_BM_QUEUE_GCTRL_DPROB_SIZE, pPar->eProfile);
                                             
  /* WRED Red Threshold - Minimum */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_WRED_RTH_0_MINTH_OFFSET,
                                             VR9_BM_WRED_RTH_0_MINTH_SHIFT, VR9_BM_WRED_RTH_0_MINTH_SIZE, pPar->nRed_Min);

  /* WRED Red Threshold - Maximum */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_WRED_RTH_1_MAXTH_OFFSET,
                                             VR9_BM_WRED_RTH_1_MAXTH_SHIFT, VR9_BM_WRED_RTH_1_MAXTH_SIZE, pPar->nRed_Max);
  
  /* WRED Yellow Threshold - Minimum */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_WRED_YTH_0_MINTH_OFFSET,
                                             VR9_BM_WRED_YTH_0_MINTH_SHIFT, VR9_BM_WRED_YTH_0_MINTH_SIZE, pPar->nYellow_Min);
  
  /* WRED Yellow Threshold - Maximum */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_WRED_YTH_1_MAXTH_OFFSET,
                                             VR9_BM_WRED_YTH_1_MAXTH_SHIFT, VR9_BM_WRED_YTH_1_MAXTH_SIZE, pPar->nYellow_Max);
  
  /* WRED Green Threshold - Minimum */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_WRED_GTH_0_MINTH_OFFSET,
                                             VR9_BM_WRED_GTH_0_MINTH_SHIFT, VR9_BM_WRED_GTH_0_MINTH_SIZE, pPar->nGreen_Min);
  
  /* WRED Green Threshold - Maximum */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_WRED_GTH_1_MAXTH_OFFSET,
                                             VR9_BM_WRED_GTH_1_MAXTH_SHIFT, VR9_BM_WRED_GTH_1_MAXTH_SIZE, pPar->nGreen_Max);
            
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_WredQueueCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_WRED_QueueCfg_t *pPar)
{
  IFX_uint32_t nQueueId = pPar->nQueueId;
  IFX_uint32_t  value, addr;
  IFX_uint32_t  data0, data1;
  IFX_uint8_t ColorCode;

  if( nQueueId > 31 )
    return IFX_ERROR;

  /* For different color 0(not drop) 1(Green) 2(Yellow) 3(Red) */
  for (ColorCode = 0; ColorCode < 4; ColorCode++)
  {
    /* Set the BM RAM ADDR  */
    addr = ((nQueueId << 3 ) | ColorCode);
    printk("addr = %x\n",addr);

    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_ADDR_ADDR_OFFSET,
                                             VR9_BM_RAM_ADDR_ADDR_SHIFT, VR9_BM_RAM_ADDR_ADDR_SIZE, addr);

    /* Specify the PQMCTXT = 0x9 */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_ADDR_OFFSET,
                                              VR9_BM_RAM_CTRL_ADDR_SHIFT, VR9_BM_RAM_CTRL_ADDR_SIZE, 0x9);

    value = 1;
    /* Active */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, value);

    while (value == 1)
    {
      ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, &value);
      value = value & 0x8000;
    }

    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_VAL_0_VAL0_OFFSET,
                                              VR9_BM_RAM_VAL_0_VAL0_SHIFT, VR9_BM_RAM_VAL_0_VAL0_SIZE, &data0);

    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_VAL_1_VAL1_OFFSET,
                                              VR9_BM_RAM_VAL_1_VAL1_SHIFT, VR9_BM_RAM_VAL_1_VAL1_SIZE, &data1);

    switch (ColorCode) {
      case 3:
        pPar->nRed_Max = data1;
        pPar->nRed_Min = data0;
        break;
      case 2:
        pPar->nYellow_Max = data1;
        pPar->nYellow_Min = data0;
        break;
      case 1:
        pPar->nGreen_Max = data1;
        pPar->nGreen_Min = data0;
        break;
      case 0:
        pPar->nRed_Max = 0;
        pPar->nRed_Min = 0;
        pPar->nYellow_Max = 0;
        pPar->nYellow_Min = 0;
        pPar->nGreen_Max = 0;
        pPar->nGreen_Min = 0;
        break;
    }
  }
  /* Drop Probability Profile Get  */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PQM_DP_DPROB_OFFSET + (nQueueId * 2),
                                          VR9_PQM_DP_DPROB_SHIFT, VR9_PQM_DP_DPROB_SIZE, &value);

  pPar->eProfile = value;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_QoS_WredQueueCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_QoS_WRED_QueueCfg_t *pPar)
{
  IFX_uint32_t nQueueId = pPar->nQueueId;
  IFX_uint32_t  value, addr;
  IFX_uint8_t ColorCode;
  IFX_uint32_t  data0 = 0;
  IFX_uint32_t  data1 = 1;

  if( nQueueId > 31 )
    return IFX_ERROR;

  /* For different color 0(not drop) 1(Green) 2(Yellow) 3(Red) */
  for (ColorCode = 0; ColorCode < 4; ColorCode++)
  {
    /* Set the BM RAM ADDR  */
    addr = ((nQueueId << 3 ) | ColorCode);

    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_ADDR_ADDR_OFFSET,
                                             VR9_BM_RAM_ADDR_ADDR_SHIFT, VR9_BM_RAM_ADDR_ADDR_SIZE, addr);

    /* Specify the PQMCTXT = 0x9 */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_ADDR_OFFSET,
                                              VR9_BM_RAM_CTRL_ADDR_SHIFT, VR9_BM_RAM_CTRL_ADDR_SIZE, 0x9);

    /* Table Access Operation Mode Write */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_OPMOD_OFFSET,
                                              VR9_BM_RAM_CTRL_OPMOD_SHIFT, VR9_BM_RAM_CTRL_OPMOD_SIZE, 0x1);

    switch (ColorCode) {
      case 3:
      	printk("nRed_Max=%d - nRed_Min=%d\n",pPar->nRed_Max,pPar->nRed_Min);
        data1 = pPar->nRed_Max;
        data0 = pPar->nRed_Min;
        break;
      case 2:
      	printk("nYellow_Max=%d - nYellow_Min=%d\n",pPar->nYellow_Max,pPar->nYellow_Min);
        data1 = pPar->nYellow_Max;
        data0 = pPar->nYellow_Min;
        break;
      case 1:
      	printk("nGreen_Max=%d - nGreen_Min=%d\n",pPar->nGreen_Max,pPar->nGreen_Min);
        data1 = pPar->nGreen_Max;
        data0 = pPar->nGreen_Min;
        break;
      case 0:
      	printk("0-0\n");
        data0 = 0;
        data1 = 0;
        break;
    }

    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_VAL_0_VAL0_OFFSET,
                                              VR9_BM_RAM_VAL_0_VAL0_SHIFT, VR9_BM_RAM_VAL_0_VAL0_SIZE, data0);

    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_VAL_1_VAL1_OFFSET,
                                              VR9_BM_RAM_VAL_1_VAL1_SHIFT, VR9_BM_RAM_VAL_1_VAL1_SIZE, data1);

    value = 1;
    /* Active */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, value);
    while (value == 1)
    {
      ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, &value);
      value = value & 0x8000;
    }
  }
  /* Drop Probability Profile Set  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PQM_DP_DPROB_OFFSET + (nQueueId * 2),
                                          VR9_PQM_DP_DPROB_SHIFT, VR9_PQM_DP_DPROB_SIZE, pPar->eProfile);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastRouterPortAdd(IFX_void_t *pDevCtx, IFX_ETHSW_multicastRouter_t *pPar)
{
  IFX_uint32_t value;
  IFX_uint8_t portIdx = pPar->nPortId;

  if (portIdx > 8)
    return IFX_ERROR;

  /* Read the Default Router Port Map - DRPM */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_DRPM_DRPM_OFFSET,
                                          VR9_PCE_IGMP_DRPM_DRPM_SHIFT, VR9_PCE_IGMP_DRPM_DRPM_SIZE, &value);

  if(((value >> portIdx) & 0x1 )== 1) {
    printk("Error: the prot was already in the member\n");
  } else {
    value = (value | (1 << portIdx));
    /* Write the Default Router Port Map - DRPM  */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_DRPM_DRPM_OFFSET,
                                          VR9_PCE_IGMP_DRPM_DRPM_SHIFT, VR9_PCE_IGMP_DRPM_DRPM_SIZE, value);
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastRouterPortRead(IFX_void_t *pDevCtx, IFX_ETHSW_multicastRouterRead_t *pPar)
{
  IFX_uint32_t value_1, value_2;

  /* Read the Default Router Port Map - DRPM*/
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_DRPM_DRPM_OFFSET,
                                          VR9_PCE_IGMP_DRPM_DRPM_SHIFT, VR9_PCE_IGMP_DRPM_DRPM_SIZE, &value_1);

  /* Read the Default Router Port Map - IGPM */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_STAT_IGPM_OFFSET,
                                          VR9_PCE_IGMP_STAT_IGPM_SHIFT, VR9_PCE_IGMP_STAT_IGPM_SIZE, &value_2);

  /* Need to clarify the different between DRPM & IGPM */
  pPar->nPortId = value_1;
	
		return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastRouterPortRemove(IFX_void_t *pDevCtx, IFX_ETHSW_multicastRouter_t *pPar)
{
  IFX_uint32_t value_1, value_2;
  IFX_uint8_t portIdx = pPar->nPortId;

  if (portIdx > 8)
    return IFX_ERROR;

  /* Read the Default Router Port Map - DRPM */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_DRPM_DRPM_OFFSET,
                                          VR9_PCE_IGMP_DRPM_DRPM_SHIFT, VR9_PCE_IGMP_DRPM_DRPM_SIZE, &value_1);

  /* Read the Default Router Port Map - IGPM */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_STAT_IGPM_OFFSET,
                                          VR9_PCE_IGMP_STAT_IGPM_SHIFT, VR9_PCE_IGMP_STAT_IGPM_SIZE, &value_2);

  if(((value_1 >> portIdx) & 0x1 ) == 0) {
    printk("Error: the prot was not in the member\n");
  } else {
    value_1 = (value_1 & ~(1 << portIdx));
    /* Write the Default Router Port Map - DRPM*/
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_DRPM_DRPM_OFFSET,
                                          VR9_PCE_IGMP_DRPM_DRPM_SHIFT, VR9_PCE_IGMP_DRPM_DRPM_SIZE, value_1);
  }

  if(((value_2 >> portIdx) & 0x1 ) == 0) {
    printk("Error: the prot was not in the member\n");
  } else {
    value_2 = (value_2 & ~(1 << portIdx));
    /* Write the Default Router Port Map - IGPM*/
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_STAT_IGPM_OFFSET,
                                          VR9_PCE_IGMP_STAT_IGPM_SHIFT, VR9_PCE_IGMP_STAT_IGPM_SIZE, value_2);
  }
    return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastSnoopCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_multicastSnoopCfg_t *pPar)
{
    IFX_uint32_t value=0;
    IFX_uint32_t data_1=0, data_2=0;

    /* eIGMP_Mode read */

	/*--- fehler im lantiq-patch?! : beim Lesen wird pointer, beim Schreiben der Wert uebergeben... ---*/
	/*--- ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET, VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, &value); ---*/
	ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET, VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, value);

    if (value == 0)
    {
    	/* Todo: Need to check if SNOOP Mode is Forwarding */
      pPar->eIGMP_Mode = IFX_ETHSW_MULTICAST_SNOOP_MODE_DISABLED;
    }
    else
      pPar->eIGMP_Mode = IFX_ETHSW_MULTICAST_SNOOP_MODE_AUTOLEARNING;


    //Set bIGMPv3 ?
    /* Todo - Which register */
    pPar->bIGMPv3 = 0;

    // Set bCrossVLAN
    /* Todo - Need to write into Traffic Flow Table ? */
    pPar->bCrossVLAN = 0;

    // Get eForwardPort
    /* Todo: which register ? */
    pPar->eForwardPort = IFX_ETHSW_PORT_FORWARD_DEFAULT;

    // Get nClassOfService
    /* Todo: which register ? */
    pPar->nClassOfService = 0;

    // Get nRobust
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_CTRL_ROB_OFFSET,
                        VR9_PCE_IGMP_CTRL_ROB_SHIFT, VR9_PCE_IGMP_CTRL_ROB_SIZE, &value );
    pPar->nRobust = value;

    // Get nQueryInterval
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_CTRL_DMRT_OFFSET,
                        VR9_PCE_IGMP_CTRL_DMRT_SHIFT, VR9_PCE_IGMP_CTRL_DMRT_SIZE, &value );

    pPar->nQueryInterval = value;

    // Get eSuppressionAggregation
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_REPSUP_OFFSET,
                        VR9_PCE_IGMP_CTRL_REPSUP_SHIFT, VR9_PCE_IGMP_CTRL_REPSUP_SIZE, data_1);
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_JASUP_OFFSET,
                        VR9_PCE_IGMP_CTRL_JASUP_SHIFT, VR9_PCE_IGMP_CTRL_JASUP_SIZE, data_2 );

    if ( data_1 == 0 && data_2 == 0 ) {
      pPar->eSuppressionAggregation = IFX_ETHSW_MULTICAST_TRANSPARENT;
    } else if (data_1 == 1 && data_2 == 0) {
      pPar->eSuppressionAggregation = IFX_ETHSW_MULTICAST_REPORT;
    } else if (data_1 == 0 && data_2 == 1) {
      pPar->eSuppressionAggregation = IFX_ETHSW_MULTICAST_REPORT_JOIN;
    } else {
      pPar->eSuppressionAggregation = IFX_ETHSW_MULTICAST_TRANSPARENT;
    }

    // Get bFastLeave
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_CTRL_FLEAVE_OFFSET,
                        VR9_PCE_IGMP_CTRL_FLEAVE_SHIFT, VR9_PCE_IGMP_CTRL_FLEAVE_SIZE, &pPar->bFastLeave);

    // Get bLearningRouter
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET,
												VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, &value);
    
    pPar->bLearningRouter = value;
	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastSnoopCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_multicastSnoopCfg_t *pPar)
{
    IFX_uint32_t value=0;
    IFX_uint32_t data_1=0, data_2=0;

    /* Choose IGMP Mode */
    switch (pPar->eIGMP_Mode){
      case 0:
        /* Snooping of Router Port Disable */
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET,
                              VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, 0);
         break;
      case 1:
        /* Snooping of Router Port Enable */
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET,
                              VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, 1);
         break;
      case 2:
        /* Snooping of Router Port Disable */
        ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET,
                              VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, 0);
        if (pPar->eForwardPort == 1){
          /* Do Discard */
        } else if (pPar->eForwardPort == 3){
          /* Support Software Multicast or IGMP V3*/
        }
        break;
      default:
        printk("This Mode doesn't exists\n");
          return IFX_ERROR;
         break;
    }       /* -----  end switch  ----- */

    //Set bIGMPv3 ?
    /* Todo - Which register */

    // Set bCrossVLAN
    /* Todo - Need to write into Traffic Flow Table ? */


    switch (pPar->eForwardPort){
      case IFX_ETHSW_PORT_FORWARD_DEFAULT:
        value = 1;
         break;
      case IFX_ETHSW_PORT_FORWARD_DISCARD:
        value = 0;
         break;
      case IFX_ETHSW_PORT_FORWARD_CPU:
        if (pPar->eIGMP_Mode == 2){
          value = 2;
        } else {
          value = 1;
        }
        break;
      default:
        printk("This Port Forware Options doesn't exists\n");
         break;
    }       /* -----  end switch  ----- */

    // Set eForwardPort
    /* Todo: which register ? */

    // Set nClassOfService
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_DMRT_OFFSET,
                        VR9_PCE_IGMP_CTRL_DMRT_SHIFT, VR9_PCE_IGMP_CTRL_DMRT_SIZE, pPar->nQueryInterval );

    // Set nRobust
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_ROB_OFFSET,
                        VR9_PCE_IGMP_CTRL_ROB_SHIFT, VR9_PCE_IGMP_CTRL_ROB_SIZE, pPar->nRobust );

    // Set nQueryInterval
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_DMRT_OFFSET,
                        VR9_PCE_IGMP_CTRL_DMRT_SHIFT, VR9_PCE_IGMP_CTRL_DMRT_SIZE, pPar->nQueryInterval );

    // Set eSuppressionAggregation
    switch (pPar->eSuppressionAggregation){
      case IFX_ETHSW_MULTICAST_REPORT_JOIN:
        data_2 = 1;
        data_1 = 0;
         break;
      case IFX_ETHSW_MULTICAST_REPORT:
        data_2 = 0;
        data_1 = 1;
         break;
      case IFX_ETHSW_MULTICAST_TRANSPARENT:
        data_2 = 0;
        data_1 = 0;
        break;
      default:
        printk("The Suppression Aggregation Options doesn't exists\n");
         break;
    }       /* -----  end switch  ----- */
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_REPSUP_OFFSET,
                        VR9_PCE_IGMP_CTRL_REPSUP_SHIFT, VR9_PCE_IGMP_CTRL_REPSUP_SIZE, data_1);
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_JASUP_OFFSET,
                        VR9_PCE_IGMP_CTRL_JASUP_SHIFT, VR9_PCE_IGMP_CTRL_JASUP_SIZE, data_2 );

    // Set bFastLeave
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_FLEAVE_OFFSET,
                        VR9_PCE_IGMP_CTRL_FLEAVE_SHIFT, VR9_PCE_IGMP_CTRL_FLEAVE_SIZE, pPar->bFastLeave);

    // Set bLearningRouter
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_CTRL_SRPEN_OFFSET,
                        VR9_PCE_IGMP_CTRL_SRPEN_SHIFT, VR9_PCE_IGMP_CTRL_SRPEN_SIZE, pPar->bLearningRouter);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastTableEntryAdd(IFX_void_t *pDevCtx, IFX_ETHSW_multicastTable_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;

    if (portIdx > 8)
      return IFX_ERROR;

  switch (pPar->eIPVersion){
    case IFX_ETHSW_IP_SELECT_IPV4:
         /* Todo: write the IP Table */
      break;
    case IFX_ETHSW_IP_SELECT_IPV6:
         /* Todo: write the IP Table */
      break;
    default:
        printk("The IP version is not valid\n");
          return IFX_ERROR;
      break;
    }       /* -----  end switch  ----- */

  switch (pPar->eModeMember){
    case IFX_ETHSW_IGMP_MEMBER_INCLUDE:
         /* Todo: Rule for Include */
      break;
    case IFX_ETHSW_IGMP_MEMBER_EXCLUDE:
         /* Todo: Rule for Include */
      break;
    case IFX_ETHSW_IGMP_MEMBER_DONT_CARE:
         /* Todo: Rule for Don't Care */
      break;
    default:
      printk("The Rule is not valid\n");
        return IFX_ERROR;
      break;
  }       /* -----  end switch  ----- */


  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastTableEntryRead(IFX_void_t *pDevCtx, IFX_ETHSW_multicastTableRead_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
//    IFX_ETHSW_IGMP_commandResult_t result;
//    IFX_ETHSW_register_t data;

  if (portIdx > 8)
      return IFX_ERROR;

  /* Todo: Add read rule */

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MulticastTableEntryRemove(IFX_void_t *pDevCtx, IFX_ETHSW_multicastTable_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;

  if (portIdx > 8)
      return IFX_ERROR;


    // Check the IPversion
  if (pPar->eIPVersion == IFX_ETHSW_IP_SELECT_IPV4)
      // Remove IPv4 GDA and GSA into register
      {;}
  else if (pPar->eIPVersion == IFX_ETHSW_IP_SELECT_IPV6)
      // Remove IPv6 GDA and GSA into register
      {;}
  else
      printk("The IP version is not valid\n");

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CapGet(IFX_void_t *pDevCtx, IFX_ETHSW_cap_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_cfg_t *pPar)
{
  IFX_uint32_t value, data1, data2;

  /* Aging Counter Mantissa Value */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_AGE_1_MANT_OFFSET,
                                          VR9_PCE_AGE_1_MANT_SHIFT, VR9_PCE_AGE_1_MANT_SIZE, &data2);

  if ( data2 == 0xFB75)
    pPar->eMAC_TableAgeTimer = 5;
  else if (data2 == 0xA7A3)
    pPar->eMAC_TableAgeTimer = 4;
  else if (data2 == 0xDF85)
    pPar->eMAC_TableAgeTimer = 3;
  else if (data2 == 0x784)
    pPar->eMAC_TableAgeTimer = 2;
  else if (data2 == 0xBF)
    pPar->eMAC_TableAgeTimer = 1;
  else
    pPar->eMAC_TableAgeTimer = 0;

//    printk ("eMAC_TableAgeTimer [%x]\n",data2);

    /* IGMP Group Aging Time Exponent */
//  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_AGE_0_EXP_OFFSET,
//                                          VR9_PCE_IGMP_AGE_0_EXP_SHIFT, VR9_PCE_IGMP_AGE_0_EXP_SIZE, &data2);

  /* IGMP Group Aging Time Mantissa */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_IGMP_AGE_0_MANT_OFFSET,
                                          VR9_PCE_IGMP_AGE_0_MANT_SHIFT, VR9_PCE_IGMP_AGE_0_MANT_SIZE, &data1);

//  printk ("eMulticastTableAgeTimer [%x]\n",data2);
//  pPar->eMulticastTableAgeTimer = value;


  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_MAC_FLEN_LEN_OFFSET,
                                          VR9_MAC_FLEN_LEN_SHIFT, VR9_MAC_FLEN_LEN_SIZE, &value);
  

  pPar->nMaxPacketLen = value;  

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_MAC_PFAD_CFG_SAMOD_OFFSET,
                                          VR9_MAC_PFAD_CFG_SAMOD_SHIFT, VR9_MAC_PFAD_CFG_SAMOD_SIZE, &value);

  pPar->bPauseMAC_ModeSrc = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_GCTRL_0_VLAN_OFFSET,
                                          VR9_PCE_GCTRL_0_VLAN_SHIFT, VR9_PCE_GCTRL_0_VLAN_SIZE, &value);

  pPar->bVLAN_Aware = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_MAC_PFSA_0_PFAD_OFFSET,
                                          VR9_MAC_PFSA_0_PFAD_SHIFT, VR9_MAC_PFSA_0_PFAD_SIZE, &value);


  pPar->nPauseMAC_Src[0] = value & 0xFF;
  pPar->nPauseMAC_Src[1] = (value >> 8) & 0xFF;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_MAC_PFSA_1_PFAD_OFFSET,
                                          VR9_MAC_PFSA_1_PFAD_SHIFT, VR9_MAC_PFSA_1_PFAD_SIZE, &value);
  pPar->nPauseMAC_Src[2] = value & 0xFF;
  pPar->nPauseMAC_Src[3] = (value >> 8) & 0xFF;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_MAC_PFSA_2_PFAD_OFFSET,
                                          VR9_MAC_PFSA_2_PFAD_SHIFT, VR9_MAC_PFSA_2_PFAD_SIZE, &value);
  pPar->nPauseMAC_Src[4] = value & 0xFF;
  pPar->nPauseMAC_Src[5] = (value >> 8) & 0xFF;


  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_cfg_t *pPar)
{
  IFX_uint32_t value;
  IFX_uint32_t MANT=0, EXP=0;

  switch (pPar->eMAC_TableAgeTimer) {
    case IFX_ETHSW_AGETIMER_1_SEC:
        MANT = 0xBF; EXP = 0x2;
        break;
    case IFX_ETHSW_AGETIMER_10_SEC:
        MANT = 0x784; EXP = 0x2;
        break;
    case IFX_ETHSW_AGETIMER_300_SEC:
        MANT = 0xDF85; EXP = 0x2;
        break;
    case IFX_ETHSW_AGETIMER_1_HOUR:
        MANT = 0xA7A3; EXP = 0x3;
        break;
    case IFX_ETHSW_AGETIMER_1_DAY:
        MANT = 0xFB75; EXP = 0x10;
        break;
    }

  /* Aging Counter Exponent Value */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_AGE_0_EXP_OFFSET,
                                          VR9_PCE_AGE_0_EXP_SHIFT, VR9_PCE_AGE_0_EXP_SIZE, EXP);
  /* Aging Counter Mantissa Value */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_AGE_1_MANT_OFFSET,
                                          VR9_PCE_AGE_1_MANT_SHIFT, VR9_PCE_AGE_1_MANT_SIZE, MANT);

  switch (pPar->eMAC_TableAgeTimer) {
    case IFX_ETHSW_AGETIMER_1_SEC:
        MANT = 0xBF; EXP = 0x2;
        break;
    case IFX_ETHSW_AGETIMER_10_SEC:
        MANT = 0x784; EXP = 0x2;
        break;
    case IFX_ETHSW_AGETIMER_300_SEC:
        MANT = 0xDF85; EXP = 0x2;
        break;
    case IFX_ETHSW_AGETIMER_1_HOUR:
        MANT = 0xA7A3; EXP = 0x3;
        break;
    case IFX_ETHSW_AGETIMER_1_DAY:
        MANT = 0xFB75; EXP = 0x10;
        break;
    }

  /* IGMP Group Aging Time Exponent */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_AGE_0_EXP_OFFSET,
                                          VR9_PCE_IGMP_AGE_0_EXP_SHIFT, VR9_PCE_IGMP_AGE_0_EXP_SIZE, EXP);

  /* IGMP Group Aging Time Mantissa */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_IGMP_AGE_0_MANT_OFFSET,
                                          VR9_PCE_IGMP_AGE_0_MANT_SHIFT, VR9_PCE_IGMP_AGE_0_MANT_SIZE, MANT);

  /* Maximum Ethernet packet length */
  if (pPar->nMaxPacketLen == 0)
     value = 0x5F2;
  else if (pPar->nMaxPacketLen == 1)
     value = 0x5EE;
  else if (pPar->nMaxPacketLen == 2)
     value = 0x600;
  else
  {
  	/*--- if ( value < 0x2580 ) ---*/ /*--- aaaaah ---*/
  	if ( pPar->nMaxPacketLen < 0x2580 )
     value = pPar->nMaxPacketLen;
    else
     value = 0x2580;
  }
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_MAC_FLEN_LEN_OFFSET,
                                         VR9_MAC_FLEN_LEN_SHIFT, VR9_MAC_FLEN_LEN_SIZE, value);

  if ((pPar->nMaxPacketLen == 0 ) || (pPar->nMaxPacketLen == 2) || (pPar->nMaxPacketLen > 0x5EE))
  {                                       
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_MAC_CTRL_2_MLEN_OFFSET,
                                         VR9_MAC_CTRL_2_MLEN_SHIFT, VR9_MAC_CTRL_2_MLEN_SIZE, 1);
  }

  /* VLAN-aware Switching           */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_GCTRL_0_VLAN_OFFSET,
                                          VR9_PCE_GCTRL_0_VLAN_SHIFT, VR9_PCE_GCTRL_0_VLAN_SIZE, pPar->bVLAN_Aware);


  /* MAC Source Address Mode */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_MAC_PFAD_CFG_SAMOD_OFFSET,
                                          VR9_MAC_PFAD_CFG_SAMOD_SHIFT, VR9_MAC_PFAD_CFG_SAMOD_SIZE, pPar->bPauseMAC_ModeSrc);

  value = pPar->nPauseMAC_Src[1] << 8 | pPar->nPauseMAC_Src[0];

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_MAC_PFSA_0_PFAD_OFFSET,
                                          VR9_MAC_PFSA_0_PFAD_SHIFT, VR9_MAC_PFSA_0_PFAD_SIZE, value);

  value = pPar->nPauseMAC_Src[3] << 8 | pPar->nPauseMAC_Src[2];

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_MAC_PFSA_1_PFAD_OFFSET,
                                          VR9_MAC_PFSA_1_PFAD_SHIFT, VR9_MAC_PFSA_1_PFAD_SIZE, value);

  value = pPar->nPauseMAC_Src[5] << 8 | pPar->nPauseMAC_Src[4];

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_MAC_PFSA_2_PFAD_OFFSET,
                                          VR9_MAC_PFSA_2_PFAD_SHIFT, VR9_MAC_PFSA_2_PFAD_SIZE, value);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_HW_Init(IFX_void_t *pDevCtx, IFX_ETHSW_HW_Init_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MDIO_CfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_MDIO_cfg_t *pPar)
{
  IFX_uint32_t value;

  /* Get MDC_CFG_1.FREQ value */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDC_CFG_1_FREQ_OFFSET + 0xC40),
                                            VR9_MDC_CFG_1_FREQ_SHIFT, VR9_MDC_CFG_1_FREQ_SIZE, &value);

  pPar->eMDIO_Speed = value & 0xFF;

  /* Get MDC_CFG_1.MCEN value */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDC_CFG_1_MCEN_OFFSET + 0xC40),
                                            VR9_MDC_CFG_1_MCEN_SHIFT, VR9_MDC_CFG_1_MCEN_SIZE, &value);

  pPar->bMDIO_Enable = value;

  if(value == 1)
  	pPar->bMDIO_Enable = IFX_ENABLE;
  else
  	pPar->bMDIO_Enable = IFX_DISABLE;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MDIO_CfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_MDIO_cfg_t *pPar)
{
  IFX_uint32_t value;

  /* Set MDC_CFG_1.FREQ value */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MDC_CFG_1_FREQ_OFFSET + 0xC40),
                                            VR9_MDC_CFG_1_FREQ_SHIFT, VR9_MDC_CFG_1_FREQ_SIZE, pPar->eMDIO_Speed);
  if (pPar->bMDIO_Enable)
    value = 0x3F;
  else
    value = 0;

  /* Set Auto-Polling of connected PHYs - For all ports */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MDC_CFG_0_PEN_0_OFFSET + 0xC40),
                                            VR9_MDC_CFG_0_PEN_0_SHIFT, 6, value);

  /* Set MDC_CFG_1.MCEN value */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MDC_CFG_1_MCEN_OFFSET + 0xC40),
                                            VR9_MDC_CFG_1_MCEN_SHIFT, VR9_MDC_CFG_1_MCEN_SIZE, pPar->bMDIO_Enable);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MDIO_DataRead(IFX_void_t *pDevCtx, IFX_ETHSW_MDIO_data_t *pPar)
{
  IFX_uint32_t value;

  value = 1;
  while (value == 1)
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDIO_CTRL_MBUSY_OFFSET + 0xC40),
                                            VR9_MDIO_CTRL_MBUSY_SHIFT, VR9_MDIO_CTRL_MBUSY_SIZE, &value);
  }

  value = ((0x2 << 10 ) | ((pPar->nAddressDev & 0x1F) << 5) | (pPar->nAddressReg & 0x1F));

  /* Special write command, becouse we need to write "MDIO Control Register" once at a time */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MDIO_CTRL_MBUSY_OFFSET + 0xC40), 0, 16, value);

  value = 1;
  while (value == 1)
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDIO_CTRL_MBUSY_OFFSET + 0xC40),
                                            VR9_MDIO_CTRL_MBUSY_SHIFT, VR9_MDIO_CTRL_MBUSY_SIZE, &value);
  }

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDIO_READ_RDATA_OFFSET + 0xC40),
                                            VR9_MDIO_READ_RDATA_SHIFT, VR9_MDIO_READ_RDATA_SIZE, &value);
  pPar->nData = value & 0xFFFF;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MDIO_DataWrite(IFX_void_t *pDevCtx, IFX_ETHSW_MDIO_data_t *pPar)
{
  IFX_uint32_t value;

  value = 1;
  while (value == 1)
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDIO_CTRL_MBUSY_OFFSET + 0xC40),
                                            VR9_MDIO_CTRL_MBUSY_SHIFT, VR9_MDIO_CTRL_MBUSY_SIZE, &value);
  }

  value = pPar->nData & 0xFFFF;
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MDIO_WRITE_WDATA_OFFSET + 0xC40),
                                            VR9_MDIO_WRITE_WDATA_SHIFT, VR9_MDIO_WRITE_WDATA_SIZE, value);


  value = ((0x1 << 10 ) | ((pPar->nAddressDev & 0x1F) << 5) | (pPar->nAddressReg & 0x1F));

  /* Special write command, becouse we need to write "MDIO Control Register" once at a time */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MDIO_CTRL_MBUSY_OFFSET + 0xC40), 0, 16, value);

  value = 1;
  while (value == 1)
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MDIO_CTRL_MBUSY_OFFSET + 0xC40),
                                            VR9_MDIO_CTRL_MBUSY_SHIFT, VR9_MDIO_CTRL_MBUSY_SIZE, &value);
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MonitorPortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_monitorPortCfg_t *pPar)
{
  IFX_uint8_t portIdx;
  IFX_uint32_t value;

  portIdx = pPar->nPortId;
  
  /* Get PCE Port Map 1 */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PMAP_1_MPMAP_OFFSET ,
                                          VR9_PCE_PMAP_1_MPMAP_SHIFT, VR9_PCE_PMAP_1_MPMAP_SIZE, &value);  

  printk("Mointor = %d\n", value & (1 << portIdx));
	if ((( value & (1 << portIdx)) >> portIdx) == 1)
		pPar->bMonitorPort = IFX_TRUE;
  else
	  pPar->bMonitorPort = IFX_FALSE;	
	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_MonitorPortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_monitorPortCfg_t *pPar)
{
  IFX_uint8_t portIdx;
  IFX_uint32_t value;

  portIdx = pPar->nPortId;

 /* Get PCE Port Map 1 */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCE_PMAP_1_MPMAP_OFFSET ,
                                          VR9_PCE_PMAP_1_MPMAP_SHIFT, VR9_PCE_PMAP_1_MPMAP_SIZE, &value); 
  if (pPar->bMonitorPort == 1)
  	value |= (pPar->bMonitorPort << portIdx);
  else
  	value = (value & ~(1 << portIdx));

  printk("MonitorPort value = %x\n",(~(1 << portIdx)));
  
  /* Set PCE Port Map 1 */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCE_PMAP_1_MPMAP_OFFSET ,
                                          VR9_PCE_PMAP_1_MPMAP_SHIFT, VR9_PCE_PMAP_1_MPMAP_SIZE, value);  
	 
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortLinkCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_portLinkCfg_t *pPar)
{
  IFX_uint32_t value;
  IFX_uint8_t portIdx = pPar->nPortId;

  if( portIdx > 8 )
    return IFX_ERROR;

  /* Need to update later - 3M */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PHY_ADDR_0_FDUP_OFFSET - (0x1 * portIdx) + 0xC40),
                                          VR9_PHY_ADDR_0_FDUP_SHIFT, VR9_PHY_ADDR_0_FDUP_SIZE, &value);                                    
  pPar->eDuplex = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PHY_ADDR_0_SPEED_OFFSET - (0x1 * portIdx) + 0xC40),
                                          VR9_PHY_ADDR_0_SPEED_SHIFT, VR9_PHY_ADDR_0_SPEED_SIZE, &value);
  if (value == 3)
  	pPar->eSpeed = 4;
  else                                          
    pPar->eSpeed = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PHY_ADDR_0_LNKST_OFFSET - (0x1 * portIdx) + 0xC40),
                                          VR9_PHY_ADDR_0_LNKST_SHIFT, VR9_PHY_ADDR_0_LNKST_SIZE, &value);
  pPar->eLink = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MII_CFG_0_MIIMODE_OFFSET + (0x2 * portIdx) + 0xC40),
                                          VR9_MII_CFG_0_MIIMODE_SHIFT, VR9_MII_CFG_0_MIIMODE_SIZE, &value);
                                            
  pPar->eMII_Mode = value;

  if ((pPar->eMII_Mode == 0) || (pPar->eMII_Mode == 2))
    pPar->eMII_Type = 1;
  else
    pPar->eMII_Type = 0;


  if ((pPar->eMII_Mode == 2) || (pPar->eMII_Mode == 3))
  {
    ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MII_CFG_0_RMII_OFFSET + (0x2 * portIdx) + 0xC40),
                                            VR9_MII_CFG_0_RMII_SHIFT, VR9_MII_CFG_0_RMII_SIZE, &value);
    pPar->eClkMode = value;
  }
  else
    pPar->eClkMode = 0;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortLinkCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_portLinkCfg_t *pPar)
{
  IFX_uint32_t value, data;
  IFX_uint8_t portIdx = pPar->nPortId;

  if( portIdx > 8 )
    return IFX_ERROR;

  if (pPar->bDuplexForce == 0)
    value = 0;
  else
    value = pPar->eDuplex;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PHY_ADDR_0_FDUP_OFFSET - (0x1 * portIdx) + 0xC40),
                                          VR9_PHY_ADDR_0_FDUP_SHIFT, VR9_PHY_ADDR_0_FDUP_SIZE, value);

  if (pPar->bSpeedForce == 0)
  {
    value = 3;
  }
  else
  {
    if (pPar->eSpeed == 3)
      value = 2;
    else
    { 
    	if (pPar->eSpeed == 4)
    		value = 3;
    	else
        value = pPar->eSpeed;
    }
  }

  if (pPar->eSpeed == 3)
    data = 3;
  else
    data = 4;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MII_CFG_0_MIIRATE_OFFSET + (0x2 * portIdx) + 0xC40),
                                          VR9_MII_CFG_0_MIIRATE_SHIFT, VR9_MII_CFG_0_MIIRATE_SIZE, data);

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PHY_ADDR_0_SPEED_OFFSET - (0x1 * portIdx) + 0xC40),
                                          VR9_PHY_ADDR_0_SPEED_SHIFT, VR9_PHY_ADDR_0_SPEED_SIZE, value);

  if (pPar->bLinkForce == 0)
    value = 0;
  else
    value = pPar->eLink;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PHY_ADDR_0_LNKST_OFFSET - (0x1 * portIdx) + 0xC40),
                                          VR9_PHY_ADDR_0_LNKST_SHIFT, VR9_PHY_ADDR_0_LNKST_SIZE, value);

  value = pPar->eMII_Mode;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MII_CFG_0_MIIMODE_OFFSET + (0x2 * portIdx) + 0xC40),
                                          VR9_MII_CFG_0_MIIMODE_SHIFT, VR9_MII_CFG_0_MIIMODE_SIZE, value);

  if ((pPar->eMII_Mode == 2) || (pPar->eMII_Mode == 3))
  {
    value = pPar->eClkMode;
    ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MII_CFG_0_RMII_OFFSET + (0x2 * portIdx) + 0xC40),
                                            VR9_MII_CFG_0_RMII_SHIFT, VR9_MII_CFG_0_RMII_SIZE, value);
  }

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MII_CFG_0_RES_OFFSET + (0x2 * portIdx) + 0xC40),
                                          VR9_MII_CFG_0_RES_SHIFT, VR9_MII_CFG_0_RES_SIZE, 0x1);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortPHY_AddrGet(IFX_void_t *pDevCtx, IFX_ETHSW_portPHY_Addr_t *pPar)
{
	IFX_uint8_t portIdx = pPar->nPortId;

  if( portIdx > 8 )
    return IFX_ERROR;

  switch (portIdx) {
    case 0:
        pPar->nAddressDev = 0x0;
        break;
    case 1:
        pPar->nAddressDev = 0x1;
        break;
    case 2:
        pPar->nAddressDev = 0x11;
        break;
    case 3:
        pPar->nAddressDev = 0x12;
        break;
    case 4:
        pPar->nAddressDev = 0x13;
        break;
    case 5:
        pPar->nAddressDev = 0x5;
        break;
    }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortPHY_Query(IFX_void_t *pDevCtx, IFX_ETHSW_portPHY_Query_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortRGMII_ClkCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_portRGMII_ClkCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t value;

  if( portIdx > 8 )
    return IFX_ERROR;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MII_CFG_0_MIIMODE_OFFSET + (0x2 * portIdx) + 0xC40),
                                          VR9_MII_CFG_0_MIIMODE_SHIFT, VR9_MII_CFG_0_MIIMODE_SIZE, &value);

  if ( (portIdx == 0) || (portIdx == 1) || (portIdx == 5) )
  {
    if (portIdx == 5)
    {
      ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PCDU_5_RXDLY_OFFSET + 0xC40),
                                              VR9_PCDU_5_RXDLY_SHIFT, VR9_PCDU_5_RXDLY_SIZE, &value);
      printk("nDelayRx = %d\n",value);
      pPar->nDelayRx = value;

      ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PCDU_5_TXDLY_OFFSET + 0xC40),
                                              VR9_PCDU_5_TXDLY_SHIFT, VR9_PCDU_5_TXDLY_SIZE, &value);
      printk("nDelayTx = %d\n",value);
      pPar->nDelayTx = value;
    }
    if((portIdx == 0) || (portIdx == 1))
    {

      ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCDU_0_RXDLY_OFFSET + (0x2 * portIdx) + 0xC40,
                                              VR9_PCDU_0_RXDLY_SHIFT, VR9_PCDU_0_RXDLY_SIZE, &value);
      printk("nDelayRx = %d\n",value);
      pPar->nDelayRx = value;

      ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_PCDU_0_TXDLY_OFFSET + (0x2 * portIdx) + 0xC40,
                                              VR9_PCDU_0_TXDLY_SHIFT, VR9_PCDU_0_TXDLY_SIZE, &value);
      printk("nDelayTx = %d\n",value);
      pPar->nDelayTx = value;
    }
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortRGMII_ClkCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_portRGMII_ClkCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t value;

  if( portIdx > 8 )
    return IFX_ERROR;

  if ( (portIdx == 0) || (portIdx == 1) || (portIdx == 5) )
  {
    if ((portIdx == 0) || (portIdx == 1))
    {
      value = pPar->nDelayRx;
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PCDU_0_RXDLY_OFFSET + (0x2 * portIdx) + 0xC40),
                                              VR9_PCDU_0_RXDLY_SHIFT, VR9_PCDU_0_RXDLY_SIZE, value);
      value = pPar->nDelayTx;
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PCDU_0_TXDLY_OFFSET + (0x2 * portIdx) + 0xC40),
                                              VR9_PCDU_0_TXDLY_SHIFT, VR9_PCDU_0_TXDLY_SIZE, value);
    }
    if (portIdx == 5)
    {
      value = pPar->nDelayRx;
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCDU_5_RXDLY_OFFSET + 0xC40,
                                              VR9_PCDU_5_RXDLY_SHIFT, VR9_PCDU_5_RXDLY_SIZE, value);
      value = pPar->nDelayTx;
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_PCDU_5_TXDLY_OFFSET + 0xC40,
                                              VR9_PCDU_5_TXDLY_SHIFT, VR9_PCDU_5_TXDLY_SIZE, value);
    }
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortRedirectGet(IFX_void_t *pDevCtx, IFX_ETHSW_portRedirectCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t value;

  if( portIdx > 8 )
    return IFX_ERROR;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PCE_PCTRL_3_EDIR_OFFSET + (0xA * portIdx)),
                                          VR9_PCE_PCTRL_3_EDIR_SHIFT, VR9_PCE_PCTRL_3_EDIR_SIZE, &value);

  pPar->bRedirectEgress = value;



  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PortRedirectSet(IFX_void_t *pDevCtx, IFX_ETHSW_portRedirectCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t value;

  if( portIdx > 8 )
    return IFX_ERROR;

  value = pPar->bRedirectEgress;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PCE_PCTRL_3_EDIR_OFFSET + (0xA * portIdx)),
                                          VR9_PCE_PCTRL_3_EDIR_SHIFT, VR9_PCE_PCTRL_3_EDIR_SIZE, value);


  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RMON_Clear(IFX_void_t *pDevCtx, IFX_ETHSW_RMON_clear_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;

  if( portIdx > 8 )
    return IFX_ERROR;

  /* Reset all RMON counter */
#if 0
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_GCTRL_R_SRES_OFFSET,
                                              VR9_BM_GCTRL_R_SRES_SHIFT, VR9_BM_GCTRL_R_SRES_SIZE, 1);
#endif

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RMON_CTRL_RAM1_RES_OFFSET + (portIdx * 2),
                                              VR9_BM_RMON_CTRL_RAM1_RES_SHIFT, VR9_BM_RMON_CTRL_RAM1_RES_SIZE, 0x3);
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RMON_CTRL_RAM2_RES_OFFSET + (portIdx * 2),
                                              VR9_BM_RMON_CTRL_RAM2_RES_SHIFT, VR9_BM_RMON_CTRL_RAM2_RES_SIZE, 0x3);

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RMON_CTRL_RAM1_RES_OFFSET + (portIdx * 2),
                                              VR9_BM_RMON_CTRL_RAM1_RES_SHIFT, VR9_BM_RMON_CTRL_RAM1_RES_SIZE, 0x0);
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RMON_CTRL_RAM2_RES_OFFSET + (portIdx * 2),
                                              VR9_BM_RMON_CTRL_RAM2_RES_SHIFT, VR9_BM_RMON_CTRL_RAM2_RES_SIZE, 0x0);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RMON_Get(IFX_void_t *pDevCtx, IFX_ETHSW_RMON_cnt_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t  value;
  IFX_uint32_t  data, data0, data1;
  IFX_uint8_t i;

  if( portIdx > 8 )
    return IFX_ERROR;

  /* Enable the RMON Counter  */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_PCFG_CNTEN_OFFSET + (portIdx * 2),
                                          VR9_BM_PCFG_CNTEN_SHIFT, VR9_BM_PCFG_CNTEN_SIZE, 1);

  for (i = 0; i < 64; i++){

      /* Set the BM RAM ADDR  */
      /* Receive Frame Count  */
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_ADDR_ADDR_OFFSET,
                                              VR9_BM_RAM_ADDR_ADDR_SHIFT, VR9_BM_RAM_ADDR_ADDR_SIZE, i);

      /* Specify the port ID */
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_ADDR_OFFSET,
                                              VR9_BM_RAM_CTRL_ADDR_SHIFT, VR9_BM_RAM_CTRL_ADDR_SIZE, portIdx);

      value = 1;
      /* Active */
      ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, value);

      while (value == 1)
      {
          ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_CTRL_BAS_OFFSET,
                                              VR9_BM_RAM_CTRL_BAS_SHIFT, VR9_BM_RAM_CTRL_BAS_SIZE, &value);
          value = value & 0x8000;
      }

      ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_VAL_0_VAL0_OFFSET,
                                              VR9_BM_RAM_VAL_0_VAL0_SHIFT, VR9_BM_RAM_VAL_0_VAL0_SIZE, &data0);

      ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_BM_RAM_VAL_1_VAL1_OFFSET,
                                              VR9_BM_RAM_VAL_1_VAL1_SHIFT, VR9_BM_RAM_VAL_1_VAL1_SIZE, &data1);

  //    printk("The Data we get is = %x\n",(data1 << 16 | data0));

      data = (data1 << 16 | data0);

      switch (i){
          case 0x1F:
            /* Receive Broadcase Frme Count */
            pPar->nRxBroadcastPkts = data;
            break;
          case 0x23:
            /* Receive Unicast Frame Count */
            pPar->nRxUnicastPkts = data;
            break;
          case 0x22:
            /* Receive Multicast Frame Count1 */
            pPar->nRxMulticastPkts = data;
            break;
          case 0x21:
            /* Receive CRC Errors Count */
            pPar->nRxFCSErrorPkts = data;
            break;
          case 0x1D:
            /* Receive Undersize Good Count */
            pPar->nRxUnderSizeGoodPkts = data;
            break;
          case 0x1B:
            /* Receive Oversize Good Count */
            pPar->nRxOversizeGoodPkts = data;
            break;
          case 0x1E:
            /* Receive Undersize Bad Count */
            pPar->nRxUnderSizeErrorPkts = data;
            break;
          case 0x20:
            /* Receive Pause Good Count */
            pPar->nRxGoodPausePkts = data;
            break;
          case 0x1C:
            /* Receive Oversize Bad Count */
            pPar->nRxOversizeErrorPkts = data;
            break;
          case 0x1A:
            /* Receive Alignment Errors Count */
            pPar->nRxAlignErrorPkts = data;
            break;
          case 0x12:
            /* Receive Size 64 Frame Count1 */
            pPar->nRx64BytePkts = data;
            break;
          case 0x13:
            /* Receive Size 65-127 Frame Count */
            pPar->nRx127BytePkts = data;
            break;
          case 0x14:
            /* Receive Size 128-255 Frame Count */
            pPar->nRx255BytePkts = data;
            break;
          case 0x15:
            /* Receive Size 256-511 Frame Count */
            pPar->nRx511BytePkts = data;
            break;
          case 0x16:
            /* Receive Size 512-1023 Frame Count */
            pPar->nRx1023BytePkts = data;
            break;
          case 0x17:
            /* Receive Size Greater 1023 Frame Count */
            pPar->nRxMaxBytePkts = data;
            break;
          case 0x18:
            /* Receive Discard (Tail-Drop) Frame Count1 */
            pPar->nRxFilteredPkts = data;
            break;
    #if 0
          case 0x19:
            /* Receive Drop (Filter) Frame Count */
            pPar->nRxUnicastPkts = data;
            break;
          case 0x24:
            /* Receive Good Byte Count (Low) */
            pPar->nRxUnicastPkts = data;
            break;
          case 0x25:
            /* Receive Good Byte Count (High) */
            pPar->nRxUnicastPkts = data;
            break;
          case 0x26:
            /* Receive Bad Byte Count (Low) */
            pPar->nRxUnicastPkts = data;
            break;
          case 0x27:
            /* Receive Bad Byte Count (High) */
            pPar->nRxUnicastPkts = data;
            break;
          case 0x11:
            /* Receive Discard (Active Congestion Management) Frame Count */
            pPar->nRxUnicastPkts = data;
            break;
    #endif
      /* =================== */
          case 0x0C:
            /* Transmit Frame Count */
            pPar->nTxBroadcastPkts = data;
            break;
          case 0x06:
            /* Transmit Unicast Frame Count */
            pPar->nTxUnicastPkts = data;
            break;
          case 0x07:
            /* Transmit Multicast Frame Count1 */
            pPar->nTxMulticastPkts = data;
            break;
          case 0x00:
            /* Transmit Size 64 Frame Count */
            pPar->nTx64BytePkts = data;
            break;
          case 0x01:
            /* Transmit Size 65-127 Frame Count */
            pPar->nTx127BytePkts = data;
            break;
          case 0x02:
            /* Transmit Size 128-255 Frame Count */
            pPar->nTx255BytePkts = data;
            break;
          case 0x03:
            /* Transmit Size 256-511 Frame Count */
            pPar->nTx511BytePkts = data;
            break;
          case 0x04:
            /* Transmit Size 512-1023 Frame Count */
            pPar->nTx1023BytePkts = data;
            break;
          case 0x05:
            /* Transmit Size Greater 1024 Frame Count */
            pPar->nTxMaxBytePkts = data;
            break;
          case 0x08:
            /* Transmit Single Collision Count. */
            pPar->nTxSingleCollCount = data;
            break;
          case 0x09:
            /* Transmit Multiple Collision Count */
            pPar->nTxMultCollCount = data;
            break;
          case 0x0A:
            /* Transmit Late Collision Count */
            pPar->nTxLateCollCount = data;
            break;
          case 0x0B:
            /* Transmit Excessive Collision.*/
            pPar->nTxExcessCollCount = data;
            break;
          case 0x0D:
            /* Transmit Pause Frame Count */
            pPar->nTxPauseCount = data;
            break;
          case 0x10:
            /* Transmit Drop Frame Count */
            pPar->nRxDroppedPkts = data;
            break;
          case 0x0E:
            /* Transmit Good Byte Count (Low) */
            pPar->nRxGoodBytes = data;
            break;
          case 0x0F:
            /* Transmit Good Byte Count (High) */
            pPar->nRxBadBytes = data;
            break;
        }
  }

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_8021X_EAPOL_RuleGet(IFX_void_t *pDevCtx, IFX_ETHSW_8021X_EAPOL_Rule_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_8021X_EAPOL_RuleSet(IFX_void_t *pDevCtx, IFX_ETHSW_8021X_EAPOL_Rule_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_8021X_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_8021X_portCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_8021X_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_8021X_portCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CPU_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_CPU_PortCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;
  IFX_uint32_t value;


  if (portIdx != 6)
  	pPar->bCPU_PortValid = 1;
  else
  	pPar->bCPU_PortValid = 0; 
  	   
  /* Special Tag Egress*/
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_FDMA_PCTRL_STEN_OFFSET + ( 0x6 * portIdx)),
                                          VR9_FDMA_PCTRL_STEN_SHIFT, VR9_FDMA_PCTRL_STEN_SIZE, &value);
  pPar->bSpecialTagEgress = value;                                            

  /* Special Tag Igress*/
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PCE_PCTRL_0_IGSTEN_OFFSET + ( 0xa * portIdx)),
                                          VR9_PCE_PCTRL_0_IGSTEN_SHIFT, VR9_PCE_PCTRL_0_IGSTEN_SIZE, &value);
  pPar->bSpecialTagIngress = value;                                            

  /* FCS Check */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, VR9_SDMA_PCTRL_FCSIGN_OFFSET,
                                          VR9_SDMA_PCTRL_FCSIGN_SHIFT, VR9_SDMA_PCTRL_FCSIGN_SIZE, &value);
  pPar->bFcsCheck = value;                                            
   
  /* FCS Generate */
  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_MAC_CTRL_0_FCS_OFFSET + ( 0xC * portIdx)),
                                          VR9_MAC_CTRL_0_FCS_SHIFT, VR9_MAC_CTRL_0_FCS_SIZE, &value);
  pPar->bFcsGenerate = value;                                            
              	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CPU_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_CPU_PortCfg_t *pPar)
{
  IFX_uint8_t portIdx = pPar->nPortId;

  if (portIdx != 6)
  	return IFX_ERROR;
    
  /* Special Tag Egress*/
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_FDMA_PCTRL_STEN_OFFSET + ( 0x6 * portIdx)),
                                          VR9_FDMA_PCTRL_STEN_SHIFT, VR9_FDMA_PCTRL_STEN_SIZE, pPar->bSpecialTagEgress);
 
  /* Special Tag Igress*/
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PCE_PCTRL_0_IGSTEN_OFFSET + ( 0xa * portIdx)),
                                          VR9_PCE_PCTRL_0_IGSTEN_SHIFT, VR9_PCE_PCTRL_0_IGSTEN_SIZE, pPar->bSpecialTagIngress);                                        

  /* FCS Check */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, VR9_SDMA_PCTRL_FCSIGN_OFFSET,
                                          VR9_SDMA_PCTRL_FCSIGN_SHIFT, VR9_SDMA_PCTRL_FCSIGN_SIZE, pPar->bFcsCheck);                                          
   
  /* FCS Generate */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_MAC_CTRL_0_FCS_OFFSET + ( 0xC * portIdx)),
                                          VR9_MAC_CTRL_0_FCS_SHIFT, VR9_MAC_CTRL_0_FCS_SIZE, pPar->bFcsGenerate);
                                            	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CPU_PortExtendCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_CPU_PortExtendCfg_t *pPar)
{
  IFX_uint32_t  value, value_add, value_vlan;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_HD_CTL_ADD_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_ADD_SHIFT, VR9_PMAC_HD_CTL_ADD_SIZE, &value_add);

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_HD_CTL_TAG_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_TAG_SHIFT, VR9_PMAC_HD_CTL_TAG_SIZE, &value_vlan);
  if (value_add == 0 && value_vlan == 0)
  	pPar->eHeaderAdd = 0;
  else if ( value_add == 1 && value_vlan == 0)
    pPar->eHeaderAdd = 1;
  else if ( value_add == 0 && value_vlan == 1)
  	pPar->eHeaderAdd = 2;
  else
  	pPar->eHeaderAdd = 0;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_HD_CTL_RL2_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_RL2_SHIFT, VR9_PMAC_HD_CTL_RL2_SIZE, &value);
  pPar->bHeaderRemove = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_HD_CTL_FC_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_FC_SHIFT, VR9_PMAC_HD_CTL_FC_SIZE, &value);
  pPar->ePauseCtrl = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_HD_CTL_RC_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_RC_SHIFT, VR9_PMAC_HD_CTL_RC_SIZE, &value);
  pPar->bFcsRemove = value;

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_EWAN_EWAN_OFFSET + 0xC40),
                                              VR9_PMAC_EWAN_EWAN_SHIFT, VR9_PMAC_EWAN_EWAN_SIZE, &value);
  pPar->nWAN_Ports = value;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_CPU_PortExtendCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_CPU_PortExtendCfg_t *pPar)
{
  IFX_uint32_t  value, value_add, value_vlan;

 switch (pPar->eHeaderAdd) {
    case 0:
    	value_add = 0;
    	value_vlan = 0;
    	break;
    case 1:
    	value_add = 1;
    	value_vlan = 0;
    	break;
    case 2:
    	value_add = 0;
    	value_vlan = 1;
    	break;
    default:
    	value_add = 0;
    	value_vlan = 0;
    	break;
	}

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PMAC_HD_CTL_ADD_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_ADD_SHIFT, VR9_PMAC_HD_CTL_ADD_SIZE, value_add);

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PMAC_HD_CTL_TAG_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_TAG_SHIFT, VR9_PMAC_HD_CTL_TAG_SIZE, value_vlan);

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PMAC_HD_CTL_RL2_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_RL2_SHIFT, VR9_PMAC_HD_CTL_RL2_SIZE, pPar->bHeaderRemove);
  pPar->bHeaderRemove = value;

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PMAC_HD_CTL_FC_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_FC_SHIFT, VR9_PMAC_HD_CTL_FC_SIZE, pPar->ePauseCtrl);

  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PMAC_HD_CTL_RC_OFFSET + 0xC40),
                                              VR9_PMAC_HD_CTL_RC_SHIFT, VR9_PMAC_HD_CTL_RC_SIZE, pPar->bFcsRemove);

  ifx_ethsw_ll_DirectAccessRead(pDevCtx, (VR9_PMAC_EWAN_EWAN_OFFSET + 0xC40),
                                              VR9_PMAC_EWAN_EWAN_SHIFT, VR9_PMAC_EWAN_EWAN_SIZE, &value);

  switch(pPar->nWAN_Ports) {
  	case 0:
  		value |= (1 << 0);
      break;
  	case 1:
  		value |= (1 << 1);
      break;  		
  	case 2:
  		value |= (1 << 2);
      break;  		
  	case 3:
  		value |= (1 << 3);
      break;  		
  	case 4:
  		value |= (1 << 4);
      break;  		
  	case 5:
  		value |= (1 << 5);
      break;
    default:
    	break;  		
  }
  
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_PMAC_EWAN_EWAN_OFFSET + 0xC40),
                                              VR9_PMAC_EWAN_EWAN_SHIFT, VR9_PMAC_EWAN_EWAN_SIZE, value);

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_WoL_CfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_WoL_Cfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_WoL_CfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_WoL_Cfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_WoL_PortCfgGet(IFX_void_t *pDevCtx, IFX_ETHSW_WoL_PortCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_WoL_PortCfgSet(IFX_void_t *pDevCtx, IFX_ETHSW_WoL_PortCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RegisterGet(IFX_void_t *pDevCtx, IFX_FLOW_register_t *pPar)
{
    IFX_uint32_t regValue;
    IFX_uint32_t regAddr;

  regAddr = pPar->nRegAddr;

  regValue = VR9_REG32_ACCESS(VR9_BASE_ADDRESS + regAddr * 4);

  pPar->nData = regValue;

//  IFX_FLOW_PCE_Table_Print();

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RegisterSet(IFX_void_t *pDevCtx, IFX_FLOW_register_t *pPar)
{

  IFX_uint32_t regValue;
  IFX_uint32_t regAddr;

  regAddr = pPar->nRegAddr;
  regValue = pPar->nData;

  VR9_REG32_ACCESS(VR9_BASE_ADDRESS + regAddr * 4) = regValue;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_IrqGet(IFX_void_t *pDevCtx, IFX_FLOW_irq_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_IrqMaskGet(IFX_void_t *pDevCtx, IFX_FLOW_irq_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_IrqMaskSet(IFX_void_t *pDevCtx, IFX_FLOW_irq_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_IrqStatusClear(IFX_void_t *pDevCtx, IFX_FLOW_irq_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PceRuleRead(IFX_void_t *pDevCtx, IFX_FLOW_PCE_rule_t *pPar)
{
	IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
		
  /*--- Fehler im lantiq-patch?!: PCE_Handler ist schon der Pointer ---*/
  /*--- if (0 != ifx_pce_rule_read(&pEthSWDevHandle->PCE_Handler, pPar)) ---*/
  if (0 != ifx_pce_rule_read(pEthSWDevHandle->PCE_Handler, pPar))
      return IFX_ERROR;

//  if (0 != ifx_pce_print_tables(&pEthSWDevHandle->PCE_Handler))
//      return IFX_ERROR;

  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PceRuleWrite(IFX_void_t *pDevCtx, IFX_FLOW_PCE_rule_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;
  /*--- IFX_PCE_t *pPceTable = &pEthSWDevHandle->PCE_Handler; ---*/
	
  /*--- Fehler im lantiq-patch?!: PCE_Handler ist schon der Pointer ---*/
  /*--- if (0 != ifx_pce_rule_write(&pEthSWDevHandle->PCE_Handler, pPar)) ---*/
  if (0 != ifx_pce_rule_write(pEthSWDevHandle->PCE_Handler, pPar))
      return IFX_ERROR;
   
//  if (0 != ifx_pce_print_tables(&pEthSWDevHandle->PCE_Handler))
//     return IFX_ERROR;
#if 0
  if (pPar->pattern.bPktLngEnable)
    IFX_FLOW_PacketLength_Table_Print();
    
  if (pPar->pattern.bMAC_DstEnable || pPar->pattern.bMAC_SrcEnable )
  	IFX_FLOW_MAC_DASA_LSB_Table_Print();
  	  	
  if (pPar->pattern.bAppDataMSB_Enable || pPar->pattern.bAppDataLSB_Enable)
  	IFX_FLOW_APP_DATA_MSB_LSB_Table_Print();

  if (pPar->pattern.eDstIP_Select || pPar->pattern.eSrcIP_Select) 
    IFX_FLOW_IP_DASA_LSB_Table_Print();
    
  if (pPar->pattern.bEtherTypeEnable || pPar->pattern.bProtocolEnable) 
  	IFX_FLOW_PROTOCOL_Table_Print();

  if (pPar->pattern.bSessionIdEnable)
  	IFX_FLOW_PPPOE_Table_Print();

  IFX_FLOW_PCE_TRAFFIC_Table_Print();
#endif              	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_PceRuleDelete(IFX_void_t *pDevCtx, IFX_FLOW_PCE_ruleDelete_t *pPar)
{
  IFX_FLOW_switchDev_t *pEthSWDevHandle = (IFX_FLOW_switchDev_t*)pDevCtx;	
	IFX_uint32_t value;

	value = pPar->nIndex;
  /*--- Fehler im lantiq-patch?!: PCE_Handler ist schon der Pointer ---*/
  /*--- if (0 != ifx_pce_pattern_delete(&pEthSWDevHandle->PCE_Handler, value)) ---*/
  if (0 != ifx_pce_pattern_delete(pEthSWDevHandle->PCE_Handler, value))
      return IFX_ERROR;

  /*--- Fehler im lantiq-patch?!: PCE_Handler ist schon der Pointer ---*/
  /*--- if (0 != ifx_pce_action_delete(&pEthSWDevHandle->PCE_Handler, value)) ---*/
  if (0 != ifx_pce_action_delete(pEthSWDevHandle->PCE_Handler, value))
      return IFX_ERROR;

  	
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_BootGet(IFX_void_t *pDevCtx, IFX_FLOW_bootCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_BootSet(IFX_void_t *pDevCtx, IFX_FLOW_bootCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_ClockCfgGet(IFX_void_t *pDevCtx, IFX_FLOW_clockCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_ClockCfgSet(IFX_void_t *pDevCtx, IFX_FLOW_clockCfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_LED_Get(IFX_void_t *pDevCtx, IFX_FLOW_LED_cfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_LED_Set(IFX_void_t *pDevCtx, IFX_FLOW_LED_cfg_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RMON_ExtendClear(IFX_void_t *pDevCtx, IFX_FLOW_RMON_extendClear_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RMON_ExtendGet(IFX_void_t *pDevCtx, IFX_FLOW_RMON_extendGet_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_RMON_ExtendSet(IFX_void_t *pDevCtx, IFX_FLOW_RMON_extendSet_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_Reset(IFX_void_t *pDevCtx, IFX_FLOW_reset_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_VersionGet(IFX_void_t *pDevCtx, IFX_ETHSW_version_t *pPar)
{
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_Enable(IFX_void_t *pDevCtx)
{
  printk("Enable the SWITCH\n");
  
  /* Set GLOB_CTRL.SE */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_GLOB_CTRL_SE_OFFSET + 0xC40),
                            VR9_GLOB_CTRL_SE_SHIFT, VR9_GLOB_CTRL_SE_SIZE, 1);  
 
  return IFX_SUCCESS;
}

IFX_return_t IFX_FLOW_Disable(IFX_void_t *pDevCtx)
{
  printk("Disable the SWITCH\n");
  
  /* Set GLOB_CTRL.SE */
  ifx_ethsw_ll_DirectAccessWrite(pDevCtx, (VR9_GLOB_CTRL_SE_OFFSET + 0xC40),
                            VR9_GLOB_CTRL_SE_SHIFT, VR9_GLOB_CTRL_SE_SIZE, 0);

  return IFX_SUCCESS;
}
