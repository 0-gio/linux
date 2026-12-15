/****************************************************************************
*  Program/file: EEDEF.H
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: JBS
*
*  MODULE: Eeprom Config
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: EEPROM definition file.
*
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   lhj  $
$Date:   31 Oct 2005 19:51:40  $
$Revision:   1.15  $
$Modtime:   31 Oct 2005 13:54:02  $

*/

// The interface file eeprom must be included before the eedef.h

#ifndef EEPROM_H
#include <eeprom.h>
#endif

#ifndef EEDEF_H
#define EEDEF_H

/****************************************************************************
*                              Include files                                *
****************************************************************************/
#include <stddef.h>

#include <dspcfg.h>

#include <iminigap.h>

#include <iprotocolmap.h>

/* #include <Lineintf\Pstn\linetask\licfg.h> */
/* #include <drivers\lineintf\pstn\sc14428\lidrvcfg.h> */

/* #include <MODULES\INTERFACES\Lineintf\Pstn\linetask\ilinecfg.h> */
/* #include <MODULES\INTERFACES\DRIVERS\Lineintf\Pstn\sc14428\isclidrvcfg.h> */
/* #include <MODULES\INTERFACES\DRIVERS\Lineintf\Pstn\plugpol\iplugpolcfg.h> */
#include <PhbCfg.h>
#include <IError.h>
/* #include <Natalie2\modules\interfaces\general\lay4msg.h> */
/* #include <Natalie2\modules\interfaces\spkph\ispkph.h> */
//#include <Natalie2\modules\interfaces\fpui\iFpUi.h>
/* #include <Natalie2\modules\interfaces\LineMap\iLineMap.h> */
/* #include <modules\interfaces\lineintf\pstn\clip\iclipcfg.h> */
/* #include <Natalie2\fp\config\lineintf\pstn\sigdetec\sigdetcfg.h> */

#ifdef PROJCFG_SMS_INCLUDED
  #include <Modules\Interfaces\Sms\iSmsCtrl.h>
  #include <Modules\Interfaces\Sms\iFskDrv.h>
  #include <Modules\Interfaces\Sms\Protocol1\Smte\iSmsdll.h>
  #include <Modules\Interfaces\Sms\Protocol1\Smte\iSmsTl.h>
  #include <Modules\Interfaces\Sms\Protocol2\Smte\iSmsDll2.h>
  #include <Modules\Interfaces\SmsStorage\ISmsStorageTask.h>
#endif


/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
#define DECLARE_EEPROM_DEFAULT(x) static const uint8 x[]
#define EEPROM_DEFINE_DEFAULT(x,y,z) LOW_BYTE(x),HIGH_BYTE(x),y,z

#define EEPROM_SIZE             0x2000

#define EEPROM_BLOCK_SIZE       0x10
#define EEPROM_BLOCK_SIZE_MASK  EEPROM_BLOCK_SIZE-1

#define EEPROM_WRITE_DELAY (0x1) // Time between spooling of two transactions in kernel ticks.

#define USE_EEPROM_EXTENDED_DEFAULT_TYPE
#define USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT

#define NO_OF_VARIANT_PAR 14 //The number of parameter lists for variant default + 1 for null terminator

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
/* all AVM_STUB known eeprom struct elements */
#define EE_ID_RFPI                          1
#define EE_ID_FREQ                          2
#define EE_ID_BMC_MODULATION                3
#define EE_ID_BANDGAP                       4
#define EE_ID_INITIAL_TESTMODE              5
#define EE_ID_TEMP_COEFF                    6
/* 1 Byte fuer PCM Mode und Codec, etc */
#define EE_ID_MODE                          7
// for native hardware tests (non TBR6)

// Prodtest define
#define EE_DEFAULT_FREQUENCY        EENIR_OFFS(DefaultFrequency)

#ifdef AVM_STUB
#define EEPROM_RFPI                 EE_ID_RFPI
#define DEFAULT_FREQUENCY_ADDRESS   EE_ID_FREQ
#define BMC_MODULATION_ADDRESS      EE_ID_BMC_MODULATION
#define EEPROM_BANDGAP              EE_ID_BANDGAP
#define EEPROM_INITIAL_TESTMODE     EE_ID_INITIAL_TESTMODE
#else
#define EEPROM_RFPI                 EEIR_OFFS(Rfpi)
#define DEFAULT_FREQUENCY_ADDRESS   EENIR_OFFS(DefaultFrequency)
#define BMC_MODULATION_ADDRESS      EENIR_OFFS(BmcModulation)
#define EEPROM_BANDGAP              EENIR_OFFS(Bandgap)
#define EEPROM_INITIAL_TESTMODE     EENIR_OFFS(InitialTestMode)
/* not used by AVM_STUB */
#define BMC_POWER_LEVEL_ADDRESS     EENIR_OFFS(PowerLevel)
#endif

typedef enum
{
  NUMBER_OF_VARIANTS
} ENUM8(VariantType);

typedef struct
{
  uint16 ParmAddr;
  uint16 PatchValue;
} DspPatchType;

typedef struct
{
  uint16 OsStackUsage;
  uint16 OsIStackUsage;
  uint16 OsMaxHeapBlockSize;
  uint16 OsMaxNoOfMailBytesUsed;
  uint16 OsMaxNoOfMailsAllocated;
  uint16 OsMaxMailSize;
  uint16 OsMaxNoOfHeapBlocksAllocated;
  uint16 OsMaxNoOfHeapBytesAllocated;
  uint16 OsMaxNoOfHeapBlocks;
  uint16 OsMinNoOfHeapBlocks;
  uint8  OsMaxMailTask;
  uint8  OsMaxHeapBlockSizeTask;
} OsLogType;

typedef struct
{
  ErrorCodeType Error0;
  ErrorCodeType Error1;
  ErrorCodeType Error2;
  uint16        ErrorReserved;
  ErrorCountType ErrorCount;
  uint16 ErrorAssertLineNumber;
} ErrorLogType;

typedef struct
{
  uint8 ProgramCounterMsb;
  uint8 ProgramCounterMb;
  uint8 ProgramCounterLsb;
  uint8 PSRLsb;
  uint8 PSRMsb;
  uint8 CurrentTask;
  uint16 ErrorCount;
} ProgramCounterLogType;

typedef struct
{
  bitfield Count : 4;
  bitfield Resolution : 4;
} EeEnrollPageType;

typedef struct
{
  bitfield BroadcastClip : 1;
  bitfield Unused1 : 7;
} FpConfigType;


#ifdef PROJCFG_SMS_INCLUDED
 typedef struct
 { 
   uint8 CountryCode;        // 1 Byte
   // Sms protocol 1
   SmsDll1EepromType Dll1;   // 4 Bytes
   SmsTl1EepromType  Tl1;    // 2 Bytes

   // Sms protocol 2
   SmsDll2EepromType Dll2;   // 10 Bytes

   SmsFskType FskDrv;           // 2 Byte
   SmsCtrlEepromType CtrlTask;  // 3*24 + 3*24 + 6 Bytes
   uint8 SMSOff;             // 1 Byte
 } SmsSettingsType;
#endif

typedef struct
{
   uint8   S_err;       // S_err[0..3],INV_RDI,INV_TDO,SenseA,PP/Fpn
   uint8   Slide_Mask;  // Slide & Mask
   uint8   Vol;
   uint8   DAC;         // DAC[0..5]
   uint8   WIN;         // ADP,WIN[0..3]
   uint8   Enc;         // ENC_ON, SenseS, Ron, SCoff, DOFr, M[0..1]
} BmcConfigType;

/****************************************************************************
*  Fixed EEPROM Address parameters BEGIN               
*                                                      
*  Contains parameters that are unique for each target 
*  e.g. calibration of BB and RF.                       
*  Changes in par. order in this area must be avoided  
*  New parameters in this area must be added at the end
****************************************************************************/
extern uint8 DiversityMode;
extern uint8 Rf;

/****************************************************************************
*                        Direct reference definitions
*****************************************************************************/
/* EepromNotInRam */
#define EEPROM_TBR_22                          EENIR_OFFS(Tbr_22)                     // (0x0028) // (0x0020)   /* EEPROMNOTINRAMGENERAL - 1 BYTE */
#define EEPROM_AC                              EENIR_OFFS(Ac)                         // NoChange // (0x0021)   /* EEPROMNOTINRAMGENERAL - 2 BYTE */
#define EEPROM_DELETE_MMEI_ARR                 EENIR_OFFS(DeleteMmeiArr)              // NoChange // (0x0050)   /* EEPROMNOTINRAMGENERAL - 16 BYTE */
#define EEPROM_DELETE_IPUI_1                   EENIR_OFFS(DeleteIpui_1)               // NoChange // (0x0060)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_DELETE_IPUI_2                   EENIR_OFFS(DeleteIpui_2)               // NoChange // (0x0065)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_IPUI_1                          EENIR_OFFS(Ipui_1)                     // NoChange // (0x0070)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_IPUI_2                          EENIR_OFFS(Ipui_2)                     // NoChange // (0x0075)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_UAK_1                           EENIR_OFFS(Uak_1)                      // NoChange // (0x0090)   /* EEPROMNOTINRAMGENERAL - 16 BYTE */
#define EEPROM_PHB_CLIP_FIRST_ADR              ((uint16)(EENIR_OFFS(PhbEepCfg.Data))) // start address of phb and clip list
#define FIXED_EMC                              0x0

/**************************** STACK DEBUG **************************************/
#define EEPROM_OS_STACK_USAGE                  EENIR_OFFS(LogOs.OsStackUsage)                 // (0x3fc2) /* STACK - 2 byte */
#define EEPROM_OS_ISTACK_USAGE                 EENIR_OFFS(LogOs.OsIStackUsage)                // (0x3fc4) /* STACK - 2 byte */
#define EEPROM_MAX_HEAP_BLOCK_SIZE             EENIR_OFFS(LogOs.OsMaxHeapBlockSize)           // (0x3fc6) /* HEAP - 2 byte */
#define EEPROM_MAX_NO_OF_MAIL_BYTES_USED       EENIR_OFFS(LogOs.OsMaxNoOfMailBytesUsed)       // (0x3fc8) /* MAIL - 2 byte */
#define EEPROM_MAX_NO_OF_MAILS_ALLOCATED       EENIR_OFFS(LogOs.OsMaxNoOfMailsAllocated)      // (0x3fca) /* MAIL - 2 byte */
#define EEPROM_MAX_MAIL_SIZE                   EENIR_OFFS(LogOs.OsMaxMailSize)                // (0x3fcc) /* MAIL - 2 byte */
#define EEPROM_MAX_NO_OF_HEAP_BLOCKS_ALLOCATED EENIR_OFFS(LogOs.OsMaxNoOfHeapBlocksAllocated) // (0x3fce) /* HEAP - 2 byte */
#define EEPROM_MAX_NO_OF_HEAP_BYTES_ALLOCATED  EENIR_OFFS(LogOs.OsMaxNoOfHeapBytesAllocated)  // (0x3fd0) /* HEAP - 2 byte */
#define EEPROM_MAX_NO_OF_HEAP_BLOCKS           EENIR_OFFS(LogOs.OsMaxNoOfHeapBlocks)          // (0x3fd2) /* HEAP - 2 byte */
#define EEPROM_MIN_NO_OF_HEAP_BLOCKS           EENIR_OFFS(LogOs.OsMinNoOfHeapBlocks)          // (0x3fd3) /* HEAP - 2 byte */
#define EEPROM_MAX_MAIL_TASK                   EENIR_OFFS(LogOs.OsMaxMailTask)                // (0x3fd5) /* MAIL - 1 byte */
#define EEPROM_MAX_HEAP_BLOCK_SIZE_TASK_ID     EENIR_OFFS(LogOs.OsMaxHeapBlockSizeTask)       // (0x3fd6) /* HEAP - 1 byte */

/************************** RUNTIME ERROR'S STORED HERE ************************/
#define EEPROM_ERROR_FIRST_ERROR               EENIR_OFFS(LogError.Error0)                    // (0x3fd7) /* ERROR - 2 bytes */
#define EEPROM_ERROR_COUNT                     EENIR_OFFS(LogError.ErrorCount)                // (0x3fec) /* ERROR - 2 bytes  */
#define EEPROM_ERROR_ASSERT_LINE_NUMBER        EENIR_OFFS(LogError.ErrorAssertLineNumber)     // (0x3fee) /* ERROR - 2 bytes  */
                                                                                            
/************************** WATCHDOG ERROR'S STORED HERE ***********************/
#define EEPROM_WATCH_DOG_ERROR                 EENIR_OFFS(LogWatchdog.ProgramCounterMsb)      // (0x3ff0) /* ERROR - 7 bytes */
#define EEPROM_WATCH_DOG_COUNT                 EENIR_OFFS(LogWatchdog.ErrorCount)             // (0x3ff6) /* ERROR - 2 bytes */

/************************** EXCEPTION ERROR'S STORED HERE ***********************/
#define EEPROM_EXCEP_ERROR                     EENIR_OFFS(LogException.ProgramCounterMsb)     // (0x3ff8) /* ERROR - 7 bytes */
#define EEPROM_EXCEP_COUNT                     EENIR_OFFS(LogException.ErrorCount)            // (0x3ffe) /* ERROR - 2 bytes */

uint8 *EepromFindVal (uint8 Type);

#endif // _EEDEF_H
