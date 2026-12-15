/****************************************************************************
*  Program/file: EEDEF.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: AUTOMATIC GENERATED
*
*  MODULE: Eeprom Config
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: EEPROM definition file.
*
*
*         Auto generated. DO NOT EDIT.
*         Edit the eedef.lua script file
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   SS  $
$Date:   28 Feb 2007 14:53:22  $
$Revision:   1.13  $
$Modtime:   28 Feb 2007 14:53:10  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
// Mandatory includes
#include "driver/os_src/rtxdef.h"
#include "driver/os_src/projcfg.h"
#include "driver/os_src/dspcfg.h"

#include "driver/os_src/eeprom.h"

#include <linux/string.h>
#include "driver/dect_src/iprotocolmap.h"


/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/
// Just a dummy area to make the Eetree able to scan for structs
const EepromType EepromDummyDefaults;


const BmcConfigType BmcConfigDefault =
{
   0x22,   // S_err, S_err[0..3],INV_RDI,INV_TDO,SenseA,PP/Fpn
   0x00,   // Slide_Mask, Slide & Mask
   0x20,   // Vol
   0x20,   // DAC, DAC[0..5]
   0x08,   // WIN, ADP,WIN[0..3]
   0x01,   // Enc, ENC_ON, SenseS, Ron, SCoff, DOFr, M[0..1]
};


const DefaultExtendedStructArrType DefaultExtendedStructAddrArr[] =
{
  EE_DEFAULT_ADDRESS(EepromNotInRam.BmcConfig               , EEPROM_BOTH_VAL, ((uint8*)&BmcConfigDefault)),
  EE_DEFAULT_ADDRESS(EepromNotInRam.PmSettings              , EEPROM_BOTH_VAL, ((uint8*)&PmEepCfgDefault)),
  // Keep the next one as the last (expecting (uint16)0 == NULL ) and data length as 0
  { 0x0000, 0x00, 0x00, NULL  }
};


const uint16 EepromDefaults[] =
{
   EE_DEFAULT_SIZE5(EepromInRam.Rfpi                               , EEPROM_FACTORY_VAL, 0xff,0xff,0xff,0xff,0xff),
   EE_DEFAULT_UINT8(EepromInRam.DiversityMode                      , EEPROM_FACTORY_VAL, 0x00),
   EE_DEFAULT_UINT8(EepromInRam.RfLMX4x68Length                    , EEPROM_FACTORY_VAL, 0x00),
   EE_DEFAULT_UINT8(EepromInRam.bFreqBandOffset                    , EEPROM_BOTH_VAL, 0x00),      // Default EU DECT.
   EE_DEFAULT_UINT8(EepromInRam.bMaxRssiLevel                      , EEPROM_FACTORY_VAL, 0x1F),   // Production adjusted parameter.
   EE_DEFAULT_UINT8(EepromInRam.bRssiScanType                      , EEPROM_BOTH_VAL, 0x00),      // Default EU DECT.
   EE_DEFAULT_UINT8(EepromNotInRam.TerminalCapValid                , EEPROM_FACTORY_VAL, 0x00),
   EE_DEFAULT_UINT8(EepromNotInRam.default_BMC_CTRL2_REG           , EEPROM_FACTORY_VAL, 0xF8),
   EE_DEFAULT_SIZE2(EepromNotInRam.Ac                              , EEPROM_BOTH_VAL, 0x00,0x00),
   EE_DEFAULT_UINT8(EepromNotInRam.Bandgap                         , EEPROM_FACTORY_VAL, 0x09),
   EE_DEFAULT_UINT8(EepromNotInRam.ClSelect                        , EEPROM_FACTORY_VAL, 0x01),
   EE_DEFAULT_UINT8(EepromNotInRam.DefaultFrequency                , EEPROM_FACTORY_VAL, 0x7B),
   EE_DEFAULT_UINT8(EepromNotInRam.BmcModulation                   , EEPROM_FACTORY_VAL, 0x0E),
   EE_DEFAULT_UINT8(EepromNotInRam.PowerLevel                      , EEPROM_FACTORY_VAL, 0x00),
   EE_DEFAULT_UINT8(EepromNotInRam.Tbr_22                          , EEPROM_BOTH_VAL, 0x00),
   EE_DEFAULT_UINT8(EepromNotInRam.AdvanceTimingEnable             , EEPROM_BOTH_VAL, 0x01),
   EE_DEFAULT_UINT8(EepromNotInRam.InitialTestMode                 , EEPROM_BOTH_VAL, 0x00),
   EE_DEFAULT_UINT8(EepromInRam.DualSlotReleaseHysteresis          , EEPROM_BOTH_VAL, 0x04),
   EE_DEFAULT_UINT8(EepromInRam.DualSlotReleaseOnDifference        , EEPROM_BOTH_VAL, 0x18),
   EE_DEFAULT_UINT8(EepromInRam.FreqHopNoOfExcludeFreqs            , EEPROM_BOTH_VAL, 0x14),
   EE_DEFAULT_UINT8(EepromInRam.Rf                                 , EEPROM_FACTORY_VAL, 0x12),
   EE_DEFAULT_SIZE6(EepromInRam.handset_prop                       , EEPROM_FACTORY_VAL, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00),
   EE_DEFAULT_SIZE2(EepromNotInRam.EepromUsedRfCarriers            , EEPROM_BOTH_VAL, 0x03,0xff),
   EE_DEFAULT_SIZE6(EepromNotInRam.UsedRfCarriers_5g8              , EEPROM_BOTH_VAL, 0x7f,0xff,0xff,0xff,0xff,0xff),
   EE_DEFAULT_UINT8(EepromNotInRam.RepeaterControl                 , EEPROM_BOTH_VAL, 0x02),
   EE_DEFAULT_FILL(EepromNotInRam.DeleteMmeiArr                    , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.DeleteIpui_1                     , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.DeleteIpui_2                     , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Ipui_1                           , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Ipui_2                           , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Ipui_3                           , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Ipui_4                           , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Ipui_5                           , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Ipui_6                           , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Uak_1                            , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Uak_2                            , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Uak_3                            , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Uak_4                            , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Uak_5                            , EEPROM_BOTH_VAL, 0xFF),
   EE_DEFAULT_FILL(EepromNotInRam.Uak_6                            , EEPROM_BOTH_VAL, 0xFF),

   EE_DEFAULT_UINT8(EepromNotInRam.FpConfig                        , EEPROM_BOTH_VAL, 0x00),

   EE_DEFAULT_FILL(EepromNotInRam.EmcModel                         , EEPROM_BOTH_VAL, 0x00),
   EE_DEFAULT_SIZE6(EepromNotInRam.reserved20                      , EEPROM_FACTORY_VAL, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00),
   EE_DEFAULT_FILL(EepromNotInRam.TerminalCap                      , EEPROM_BOTH_VAL, 0x00),
   EE_DEFAULT_FILL(EepromNotInRam.reserved21                       , EEPROM_BOTH_VAL, 0x00),
   EE_DEFAULT_FILL(EepromNotInRam.LogWatchdog                      , EEPROM_BOTH_VAL, 0x00),
   EE_DEFAULT_FILL(EepromNotInRam.LogException                     , EEPROM_BOTH_VAL, 0x00),
   // Keep the next one as the last (expecting (uint16)0 == NULL ) and data length as 0
   0,0,0
};

