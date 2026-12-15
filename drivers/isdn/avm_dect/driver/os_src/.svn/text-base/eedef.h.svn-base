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
#include "driver/os_src/eeprom.h"
#endif

#ifndef EEDEF_H
#define EEDEF_H

/****************************************************************************
*                              Include files                                *
****************************************************************************/
#include <stddef.h>

#include "driver/os_src/dspcfg.h"

#include "driver/dect_src/iminigap.h"

#include "driver/dect_src/iprotocolmap.h"

/* #include <lineintf/pstn/linetask/licfg.h> */
/* #include <drivers/lineintf/pstn/sc14428/lidrvcfg.h> */

// #include "driver/os_src/phbcfg.h"
// #include "driver/os_src/ierror.h"
// #include "driver/dect_src/ispkph.h"
#include "driver/dect_src/ilinemap.h"
#include <apiintf.h>

#ifdef PROJCFG_SMS_INCLUDED
  #include <modules/interfaces/sms/ismsctrl.h>
  #include <modules/interfaces/sms/ifskdrv.h>
  #include <modules/interfaces/sms/protocol1/smte/ismsdll.h>
  #include <modules/interfaces/sms/protocol1/smte/ismstl.h>
  #include <modules/interfaces/sms/protocol2/smte/ismsdll2.h>
  #include <modules/interfaces/smsstorage/ismsstoragetask.h>
#endif


/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
#define DECLARE_EEPROM_DEFAULT(x) static const uint8 x[]
#define EEPROM_DEFINE_DEFAULT(x,y,z) LOW_BYTE(x),HIGH_BYTE(x),y,z

#define EEPROM_SIZE             0x2000

#define EEPROM_BLOCK_SIZE       0x10
#define EEPROM_BLOCK_SIZE_MASK  (EEPROM_BLOCK_SIZE-1)

#define EEPROM_WRITE_DELAY (0x1) // Time between spooling of two transactions in kernel ticks.

#define USE_EEPROM_EXTENDED_DEFAULT_TYPE
#define USE_EEPROM_EXTENDED_STRUCTURE_LAYOUT

#define NO_OF_VARIANT_PAR 14 //The number of parameter lists for variant default + 1 for null terminator

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
// Prodtest defines
#define EE_QUADRATURE                           EENIR_OFFS(PowerLevel)
#define EE_DEFAULT_FREQUENCY                    EENIR_OFFS(DefaultFrequency)
/* #define EE_BMC_MODULATION_DEVIATION_ARR         EEIR_OFFS(BmcModulationDeviation_Array[0]) */
#define EE_BMC_MODULATION                       EENIR_OFFS(BmcModulation)
#define EE_BANDGAP                              EENIR_OFFS(Bandgap)
#define DEFAULT_FREQUENCY_ADDRESS               EENIR_OFFS(DefaultFrequency)
#define CL_SELECT_ADDRESS                       EENIR_OFFS(ClSelect)
#define BMC_MODULATION_ADDRESS                  EENIR_OFFS(BmcModulation)
#define BMC_POWER_LEVEL_ADDRESS                 EENIR_OFFS(PowerLevel)
#define EE_HANDSET_PROP(i)                      EEIR_OFFS(handset_prop[i])
#define EE_EMC_MODEL(i)                         EENIR_OFFS(EmcModel[i])
#define EE_TERMINAL_CAP(i)                      EENIR_OFFS(TerminalCap[i])
#define EE_TERMINAL_CAP_ADDITIONAL_OPTIONS(i)   EENIR_OFFS(terminalCapAdditionalOptions[i])
#define EE_VERSION_INFO(i)                      EENIR_OFFS(VersionInfo[i])
#define EE_TERMINAL_LANGUAGE(i)                 EENIR_OFFS(TerminalLanguage[i])

typedef enum
{
  NUMBER_OF_VARIANTS
} ENUM8(VariantType);

typedef struct
{
  uint16 ParmAddr;
  uint16 PatchValue;
} ___linux_packed___ DspPatchType;

typedef struct
{
  uint16  ParamAddr[12];
  uint16  ParamVal[DSP_NUMBER_OF_VOL_STEPS][12];
} ___linux_packed___ DspAecVolParamType;

#ifdef undef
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
} ___linux_packed___ OsLogType;


#endif

typedef struct
{
  uint8 ProgramCounterMsb;
  uint8 ProgramCounterMb;
  uint8 ProgramCounterLsb;
  uint8 PSRLsb;
  uint8 PSRMsb;
  uint8 CurrentTask;
  uint16 ErrorCount;
} ___linux_packed___ ProgramCounterLogType;

typedef struct
{
  bitfield Count : 4;
  bitfield Resolution : 4;
} ___linux_packed___ EeEnrollPageType;

typedef struct
{
  bitfield BroadcastClip : 1;
  bitfield Unused1 : 7;
} ___linux_packed___ FpConfigType;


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
 } ___linux_packed___ SmsSettingsType;
#endif

typedef struct
{
   uint8   S_err;       // S_err[0..3],INV_RDI,INV_TDO,SenseA,PP/Fpn
   uint8   Slide_Mask;  // Slide & Mask
   uint8   Vol;
   uint8   DAC;         // DAC[0..5]
   uint8   WIN;         // ADP,WIN[0..3]
   uint8   Enc;         // ENC_ON, SenseS, Ron, SCoff, DOFr, M[0..1]
} ___linux_packed___ BmcConfigType;

/****************************************************************************
*  Fixed EEPROM Address parameters BEGIN
*
*  Contains parameters that are unique for each target
*  e.g. calibration of BB and RF.
*  Changes in par. order in this area must be avoided
*  New parameters in this area must be added at the end
****************************************************************************/
typedef struct
{
#ifndef AVM_STUB
  uint8  Reserved[16-1];
  uint8  FreqHopNoOfExcludeFreqs;
#endif
  uint8  Rfpi[5];           /* vorbelegt mit 0xff 0xff 0xff 0xff 0xff */
  uint8  DiversityMode;
  uint8  RfLMX4x68Length;
  uint8  DualSlotReleaseHysteresis;     /* vorbelegt mit 0x04 */
  uint8  DualSlotReleaseOnDifference;   /* vorbelegt mit 0x18 */
  uint8  Rf;                            /* vorbelegt mit 0x12 */
#if !defined(AVM_STUB)
  uint8  handset_prop[6];        
#endif
  uint8  unused_2[2];
  uint8  bFreqBandOffset;
  uint8  bMaxRssiLevel;                 /* vorbelegt mit 0x1f */
  uint8  bRssiScanType;
} ___linux_packed___ EepromInRamType;

typedef struct
{
  uint8 TerminalLanguage[6];
  uint8 unused_21[34];
  uint16 BaseHwVersion;
  uint16 BaseFwVersion;
  uint8 Ac[2];
  uint8 Bandgap;            /* vorbelegt mit 0x09 */
  uint8 ClSelect;           /* vorbelegt mit 0x01 */
  uint8 DefaultFrequency;   /* vorbelegt mit 0x7B */
  uint8 BmcModulation;      /* vorbelegt mit 0x0e */
  uint8 PowerLevel;

  //RF patch
  uint8                  RfLMX4x68Data[40];               // 0x00F8
#ifndef AVM_STUB
  uint8                  Free6[0x124];

  // Protocol settings
  uint8 Tbr_22;
#endif
  uint8 AdvanceTimingEnable;
#ifndef AVM_STUB
  uint8 InitialTestMode;
#endif
  uint8 EepromUsedRfCarriers[2];
  uint8 RepeaterControl;
  BmcConfigType BmcConfig;
#ifndef AVM_STUB

  // Reserved settings
  uint8 RxSynthPattern[8];
  uint8 RxSynthPatternModulation;
#endif
  uint8 TerminalCapValid;
  uint8 default_BMC_CTRL2_REG;
#ifndef AVM_STUB
  uint8  UsedRfCarriers_5g8[6];
  uint8  Free1[11];


/****************************************************************************
* Fixed EEPROM Address parameters END
* Product specific par. for creating product variants
*****************************************************************************/
  // Base settings
  PmEepCfgType           PmSettings;
  //uint8                  SwEepConfig_reserved[0x20-sizeof(SwEepConfigType)];
  uint8                  ReservedBaseSettings[0x20];

  uint8                  reserved_for_compatibility[299];  

/****************************************************************************
*                         User specific parameters
*****************************************************************************/
  // Deregistration
  uint8 DeleteMmeiArr[16];
  uint8 DeleteIpui_1[5];
  uint8 DeleteIpui_2[5];

  // Subscription
  uint8 Ipui_1[5];
  uint8 Ipui_2[5];
  uint8 Ipui_3[5];
  uint8 Ipui_4[5];
  uint8 Ipui_5[5];
  uint8 Ipui_6[5];
  uint8 Uak_1[16];
  uint8 Uak_2[16];
  uint8 Uak_3[16];
  uint8 Uak_4[16];
  uint8 Uak_5[16];
  uint8 Uak_6[16];

  FpConfigType FpConfig;

#ifdef PROJCFG_SMS_INCLUDED
  SmsSettingsType SmsSettings;
  SmsStorageEepromConfigType SmsStorageEepromConfig;
  SmsStorageEepromFATType SmsStorageEepromFAT[SMS_STORAGE_MAX_MESSAGES];
  SmsStorageEepromMessageType SmsStorageEepromMessage[SMS_STORAGE_MAX_MESSAGES];
#endif
            
/****************************************************************************
*                          Error Logging parameters
*****************************************************************************/
    // System log
    EmcModelType          EmcModel[6];
    uint8                 reserved20[6];               
    TerminalCapType       TerminalCap[6];
    uint8                 reserved21[10];               
    ProgramCounterLogType LogWatchdog;
    ProgramCounterLogType LogException;

    uint8                 NativeTestMode;
    uint8                 NativeTestCarrier;
    uint8                 NativeTestAddParam0;
    uint8                 NativeTestAddParam1;
  
    uint8                 terminalCapAdditionalOptions[6];
    uint32                VersionInfo[6];    /* fw.high fw.low hw.high hw.low */

    uint8                 NativeTestAddParam2;
    uint8                 NativeTestAddParam3;

    // informations abount the fixed part we are repeating or analyzing
    uint8                 other_peer_rfpi[5];    // rfpi to be repeated or analyzed (we are repeater/analyzer)
    uint8                 other_peer_uak[16]; 
    
    // informations about repeaters we are serving as a fixed part
    uint8                 repeater_id_2[5];      // rfpi 2..7 of repeaters (we are base/fp)
    uint8                 repeater_id_3[5];
    uint8                 repeater_id_4[5];
    uint8                 repeater_id_5[5];
    uint8                 repeater_id_6[5];
    uint8                 repeater_id_7[5];
    uint8                 repeater_uak_2[16]; 
    uint8                 repeater_uak_3[16]; 
    uint8                 repeater_uak_4[16]; 
    uint8                 repeater_uak_5[16]; 
    uint8                 repeater_uak_6[16]; 
    uint8                 repeater_uak_7[16]; 
    uint32                repeater_version_2; 
    uint32                repeater_version_3; 
    uint32                repeater_version_4; 
    uint32                repeater_version_5;
    uint32                repeater_version_6; 
    uint32                repeater_version_7; 
    uint8                 repeater_flags_2; 
    uint8                 repeater_flags_3; 
    uint8                 repeater_flags_4; 
    uint8                 repeater_flags_5; 
    uint8                 repeater_flags_6; 
    uint8                 repeater_flags_7;

    // informations abount protable parts we are repeating or analyzing
    uint8                 repeated_ipui_1[5];                 
    uint8                 repeated_ipui_2[5];                 
    uint8                 repeated_ipui_3[5];                 
    uint8                 repeated_ipui_4[5];                 
    uint8                 repeated_ipui_5[5];                 
    uint8                 repeated_ipui_6[5];
    uint8                 repeated_uak_1[16];
    uint8                 repeated_uak_2[16];
    uint8                 repeated_uak_3[16];
    uint8                 repeated_uak_4[16];
    uint8                 repeated_uak_5[16];
    uint8                 repeated_uak_6[16];

    /* OPTIMIZE:SIZE */
    uint8 CustomerArea[( ( (0x5E2 - 21) - ( 6 * 26)) - ( 6 * 21)) - sizeof( uint32)]; // Needs to be defined in order to avoid warning during pcsim startup.

    uint32 extensionLength;
#endif
} ___linux_packed___ EepromNotInRamType;

typedef struct
{
  EepromInRamType        EepromInRam;
  EepromNotInRamType     EepromNotInRam;
} ___linux_packed___ EepromType;



/****************************************************************************
*                        Direct reference definitions
*****************************************************************************/
/* EepromInRam */                                                                     // NewAddr  // OldAddr
#define EEPROM_RFPI                            EEIR_OFFS(Rfpi)                        // (0x0010) // (0x0000)   /* EEPROMINRAMGENERAL - 5 BYTE */

/* EepromNotInRam */
#define EEPROM_TBR_22                          EENIR_OFFS(Tbr_22)                     // (0x0028) // (0x0020)   /* EEPROMNOTINRAMGENERAL - 1 BYTE */
#define EEPROM_INITIAL_TESTMODE                EENIR_OFFS(InitialTestMode)
#define EEPROM_AC                              EENIR_OFFS(Ac)                         // NoChange // (0x0021)   /* EEPROMNOTINRAMGENERAL - 2 BYTE */
#define EEPROM_BASE_HW_VERSION                 EENIR_OFFS(BaseHwVersion)
#define EEPROM_BASE_FW_VERSION                 EENIR_OFFS(BaseFwVersion)
#define EEPROM_DELETE_MMEI_ARR                 EENIR_OFFS(DeleteMmeiArr)              // NoChange // (0x0050)   /* EEPROMNOTINRAMGENERAL - 16 BYTE */
#define EEPROM_DELETE_IPUI_1                   EENIR_OFFS(DeleteIpui_1)               // NoChange // (0x0060)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_DELETE_IPUI_2                   EENIR_OFFS(DeleteIpui_2)               // NoChange // (0x0065)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_IPUI_1                          EENIR_OFFS(Ipui_1)                     // NoChange // (0x0070)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_IPUI_2                          EENIR_OFFS(Ipui_2)                     // NoChange // (0x0075)   /* EEPROMNOTINRAMGENERAL - 5 BYTE */
#define EEPROM_UAK_1                           EENIR_OFFS(Uak_1)                      // NoChange // (0x0090)   /* EEPROMNOTINRAMGENERAL - 16 BYTE */
#define EEPROM_PHB_CLIP_FIRST_ADR              ((uint16)(EENIR_OFFS(PhbEepCfg.Data))) // start address of phb and clip list
#define EEPROM_USED_RF_CARRIERS                EENIR_OFFS(EepromUsedRfCarriers)
#define EEPROM_NATIVE_TEST_MODE                EENIR_OFFS( NativeTestMode)
#define EEPROM_NATIVE_TEST_CARRIER             EENIR_OFFS( NativeTestCarrier)
#define EEPROM_NATIVE_TEST_ADD_PARAM_0         EENIR_OFFS( NativeTestAddParam0)
#define EEPROM_NATIVE_TEST_ADD_PARAM_1         EENIR_OFFS( NativeTestAddParam1)
#define EEPROM_NATIVE_TEST_ADD_PARAM_2         EENIR_OFFS( NativeTestAddParam2)
#define EEPROM_NATIVE_TEST_ADD_PARAM_3         EENIR_OFFS( NativeTestAddParam3)
#define EEPROM_OTHER_PEER_RFPI                 EENIR_OFFS( other_peer_rfpi)
#define EEPROM_OTHER_PEER_UAK                  EENIR_OFFS( other_peer_uak)
#define EEPROM_REPEATER_ID_2                   EENIR_OFFS( repeater_id_2)
#define EEPROM_REPEATER_ID_3                   EENIR_OFFS( repeater_id_3)
#define EEPROM_REPEATER_UAK_2                  EENIR_OFFS( repeater_uak_2)
#define EEPROM_REPEATER_UAK_3                  EENIR_OFFS( repeater_uak_3)
#define EEPROM_REPEATER_VERSION_2              EENIR_OFFS( repeater_version_2)
#define EEPROM_REPEATER_VERSION_3              EENIR_OFFS( repeater_version_3)
#define EEPROM_REPEATER_FLAGS_2                EENIR_OFFS( repeater_flags_2)
#define EEPROM_REPEATER_FLAGS_3                EENIR_OFFS( repeater_flags_3)
#define EEPROM_REPEATED_IPUI_1                 EENIR_OFFS( repeated_ipui_1)
#define EEPROM_REPEATED_IPUI_2                 EENIR_OFFS( repeated_ipui_2)
#define EEPROM_REPEATED_UAK_1                  EENIR_OFFS( repeated_uak_1)
#define EEPROM_REPEATED_UAK_2                  EENIR_OFFS( repeated_uak_2)

#define EEPROM_EXTENSION_LENGTH                EENIR_OFFS( extensionLength)

/**************************** STACK DEBUG **************************************/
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

#endif // _EEDEF_H
