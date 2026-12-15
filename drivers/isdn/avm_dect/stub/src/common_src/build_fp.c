/****************************************************************************
*  Program/file: BUILD_FP.C
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LHJ
*
*  MODULE: MACFP
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*
*
*  DESCRIPTION: Interface to the BMC in the FP.
*
*
*
* 
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   jbl  $
$Date:   27 Feb 2007 10:15:56  $
$Revision:   1.58  $
$Modtime:   27 Feb 2007 10:15:38  $

*/

/* #define NSTART_BMC */

#if defined ( SC14488)
    #define STUB_DEBUG_BUILD
#endif

#include <rtxdef.h>
#include <projcfg.h>
#include <portdef.h>

#include <kernel.h>
// Interfaces
#include <eeprom.h>
#include <ipcm.h>

#include <rf_def_fp.h>
#include <bmcintf_f.h>
//#include <modules\dect\minigap\macfp\national\bmcp422.h>
#include <fpslotsw.h>
#include <interrup.h>

#include <dsp_dat.h>
#include <string.h>
#include <serial.h>

#include <build_fp.h>
#include <fp_xbc.h>
#ifdef ANALYZER_MODE_FEATURE
    #include <uni_bmch.h>
    #include <uni_bld.h>
    #include <uni_xbc.h>
#endif

#ifdef EMULATOR
#include <stdio.h>
#endif
#include <bmc_fp.h>

#ifdef ANALYZER_MODE_FEATURE
#define CSF_START_MODE_OFF        0
#define CSF_START_MODE_FIXED_PART 1
#define CSF_START_MODE_REPEATER   2
#define CSF_START_MODE_ANALYZER   3

extern uint8 CsfStartMode;
#endif

#if defined( AVM_PRODTEST)
    #define BUILD_FULL_SLOT_SYNTH
#endif

extern uint8 RunModulationCalibrationProgram;
extern state_XbcType XDATA fp_xbc_XbcState[MAX_SLOT_INDEX];      // State in the XBC interrupt

#undef SIEMENS_SLOT_CHANGE_HACK

/*--- #define RTX_RADIO_SETTINGS ---*/
#define AVM_RADIO_SETTINGS
/*--- #define AVM_RTX_RADIO_SETTINGS ---*/
/*--- #define SITEL_RADIO_SETTINGS ---*/
/*--- #define ERGUEN_RADIO_SETTINGS ---*/

/* some few 7270 boards will have problems with radio reinit after StopBmc/StartBmc: avoid this */
#define BMC_REINIT_WORKAROUND


#ifdef PROTOCOL_RF_POWER_CONTROL
   static void build_fp_SetPowerLevelDriver(uint8 bPowerLevel);
   uint8 bCurrentPowerLevel[NUMBER_OF_SLOT_DATA];
   uint8 bMaxPowerLevel;
   uint8 bLowPowerDummyLevel;
#endif
#if defined(SC14408) || defined(SC14428) || defined (PROTOCOL_RF_POWER_CONTROL)
void build_fp_SetPowerLevel(uint8 bPowerLevel);
#endif

#ifdef PROTOCOL_SUSPEND_CONNECTION
   uint8 bConnectionSuspended = 0;
#endif

void InitBmc( dip_start_mode_t StartMode);

extern void FpSlotSw_InitVariables(void);

#ifdef LOG_MAC_BMC_STATUS
uint8 ANTENNA_SELECT;
#endif

uint8 ant1, ant2;       /* testing!!! */
uint8 VCO_Cal;
#if defined(SC14488) || defined(SC14441)
#define MODCAL_SETTLE_RANGE 3
volatile uint8 ModCalSettled = 0;
uint8 ModCalCurGaussGain = 0;
uint8 ModCalCurModIndex = 0;
uint8 ModCalPllCtrl2Clk = 0;
#endif

uint32 w32MultiFrameAndFrameNo;

uint8 build_fp_MuteCount[6];

#ifdef ADPCM0_MUTE
uint8 build_fp_NorminalVolumeLevel = 0;
uint8 build_fp_CurrentBmcVolumeLevel;
static const uint8 VolumenLevelTable[] = {
    A_RCV0,  A_RCV3,  A_RCV6,  A_RCV9,
    A_RCV12, A_RCV15, A_RCV18, A_RCV21,
    A_RCV24, A_RCV27, A_RCV30, A_RCV33, A_RCV36 };
#endif

#if defined(PROTOCOL_EXTENDED_FREQ_BAND) || defined(PROTOCOL_SA_FREQ)
uint8 bFreqBand = 0;
#endif

typedef struct
{
  uint8 Lmx[3];
}SiTelRadioRegisterType;

typedef struct
{
  SiTelRadioRegisterType DummyTxFromFull;
  SiTelRadioRegisterType DummyTxFromLong;
  SiTelRadioRegisterType FullTxFromFull;
  SiTelRadioRegisterType FullTxFromLong;
  SiTelRadioRegisterType FullRxFromFull;
  SiTelRadioRegisterType FullRxFromLong;
  SiTelRadioRegisterType LongTxFromFull;
  SiTelRadioRegisterType LongTxFromLong;
  SiTelRadioRegisterType LongRxFromFull;
  SiTelRadioRegisterType LongRxFromLong;
#if defined(AVM_PRODTEST)
  SiTelRadioRegisterType TestModeDummyTxFromFull;
  SiTelRadioRegisterType TestModeDummyTxFromLong;
  SiTelRadioRegisterType TestModeFullTxFromFull;
  SiTelRadioRegisterType TestModeFullTxFromLong;
#endif
}SlotLengthCfgType;

typedef enum
{
  SLOT_MODE_RX,
  SLOT_MODE_TX,
  SLOT_MODE_DUMMY,
  SLOT_MODE_TX_RSSI
} SlotModeType;

#if defined(SC14488) || defined(SC14441)
typedef enum
{
  ADPCM_IDLE,
  ADPCM_START_PENDING_1,
  ADPCM_START_PENDING_2,
  ADPCM_RUNNING,
  ADPCM_WNTM1_STOP = 0x08,
  ADPCM_WNTM1 = 0x10,
  ADPCM_WNTP1_STOP = 0x20,
  ADPCM_WNTP1 = 0x40,
  ADPCM_STOP_PENDING = 0x80
}ENUM8(StartAdpcmType);
#endif

// BMC data Ram
#if (__IAR_SYSTEMS_ICC__ >= 5)
 #pragma dataseg=BMCDATARAMSEG
 __no_init BmcDataRamType BMC_DRam;
 #pragma dataseg=default
#else
 #ifndef DEPLIST
   #error Compiler specific
 #endif
#endif

BmcDataRamType  *BMCdataRamPtr = &BMC_DRam;    // BMC data memory

// Global destination point, which must be setup before instructions 
// can be loaded using the "Put Ctrl Command"
uint16 CtrlTimRamPtr;

FpSuperBankType *FpSuperBankPtr;


uint8 SlotLengthArray[6] = { 2, 2, 2, 2, 2, 2};
uint8 SlotOffsetArray[6] = { 0, 2, 4, 6, 8, 10};
uint8 SlotIndexArray[12] = { 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5};

const uint16 TxSlotAddress [6] =
   {FP_SLOT_0, FP_SLOT_2, FP_SLOT_4, FP_SLOT_6, FP_SLOT_8, FP_SLOT_10};
const uint16 TxPrepSlotAddress [6] =
   {FP_SLOT_22 + RX_SLOT_OFFSET_PREP,
    FP_SLOT_0 + TX_SLOT_OFFSET_PREP, 
    FP_SLOT_2 + TX_SLOT_OFFSET_PREP, 
    FP_SLOT_4 + TX_SLOT_OFFSET_PREP, 
    FP_SLOT_6 + TX_SLOT_OFFSET_PREP, 
    FP_SLOT_8 + TX_SLOT_OFFSET_PREP};
const uint16 RxSlotAddress [6] =
   {FP_SLOT_12, FP_SLOT_14, FP_SLOT_16, FP_SLOT_18, FP_SLOT_20, FP_SLOT_22};
const uint16 RxPrepSlotAddress [6] =
   {FP_SLOT_10 + TX_SLOT_OFFSET_PREP,
    FP_SLOT_12 + RX_SLOT_OFFSET_PREP, 
    FP_SLOT_14 + RX_SLOT_OFFSET_PREP, 
    FP_SLOT_16 + RX_SLOT_OFFSET_PREP, 
    FP_SLOT_18 + RX_SLOT_OFFSET_PREP, 
    FP_SLOT_20 + RX_SLOT_OFFSET_PREP};

SlotModeType TxSlotModeArray[6] = {
    SLOT_MODE_TX, 
    SLOT_MODE_TX, 
    SLOT_MODE_TX, 
    SLOT_MODE_TX, 
    SLOT_MODE_TX, 
    SLOT_MODE_TX};

SlotModeType RxSlotModeArray[6] = {
    SLOT_MODE_RX, 
    SLOT_MODE_RX, 
    SLOT_MODE_RX, 
    SLOT_MODE_RX, 
    SLOT_MODE_RX, 
    SLOT_MODE_RX};

// size may not exceed 0xf3 -> radio will be loaded from offset 0x0 to offset 0xf0 */
#if defined (SC14434)
const SiTelRadioRegisterType Lmx4180Register[] =
{
  {{0x04, 0x00, 0x00}}  // patch address: 0x00 ALW_EN_REG
, {{0x05, 0x39, 0x09}}  // patch address: 0x01 PORT_RSSI_SI_REG
, {{0x06, 0x6C, 0x2E}}  // patch address: 0x02 TX_SI_REG
, {{0x07, 0x6B, 0x2E}}  // patch address: 0x03 RX_SI_REG
, {{0x08, 0x24, 0x86}}  // patch address: 0x04 PORT1_DCF_REG
, {{0x09, 0x16, 0x60}}  // patch address: 0x05 PORT2_DCF_REG
//org, {{0x09, 0x15, 0xA0}}  // patch address: 0x05 PORT2_DCF_REG
, {{0x0A, 0x00, 0x00}}  // patch address: 0x06 PORT3_DCF_REG
, {{0x0B, 0x12, 0x33}}  // patch address: 0x07 PORT4_DCF_REG
//org:, {{0x0B, 0x11, 0x73}}  // patch address: 0x07 PORT4_DCF_REG
, {{0x0C, 0x0A, 0xD4}}  // patch address: 0x08 PLLCLOSED_DCF_REG
, {{0x0D, 0x08, 0x94}}  // patch address: 0x09 SYNTH_DCF_REG
, {{0x0E, 0x08, 0xC0}}  // patch address: 0x0A BIAS_DCF_REG
, {{0x0F, 0x01, 0x3A}}  // patch address: 0x0B RSSIPH_DCF_REG
, {{0x10, 0x04, 0x12}}  // patch address: 0x0C DEM_DCF_REG
, {{0x11, 0x06, 0x00}}  // patch address: 0x0D ADC_DCF_REG
, {{0x12, 0x05, 0x82}}  // patch address: 0x0E IF_DCF_REG
, {{0x13, 0x05, 0x04}}  // patch address: 0x0F LNAMIX_DCF_REG
, {{0x14, 0x89, 0x2C}}  // patch address: 0x10 PADR_DCF_REG
//org:, {{0x14, 0x88, 0x6C}}  // patch address: 0x10 PADR_DCF_REG
/*--- , {{0x15, 0x0E, 0x74}}  // ant decision 5 bits later ---*/
/*--- , {{0x15, 0x0E, 0x33}}  // ant decision 4 bits later ---*/
, {{0x15, 0x0E, 0xF3}}  // ant decision 4 bits later
/*--- , {{0x15, 0x0D, 0xF2}}  // ant decision 3 bits later ---*/
/*org:, {{0x15, 0x0D, 0x2F}}  // patch address: 0x11 FAD_WINDOW_DCF_REG (rtx orig) ---*/
/* vco cal mode 2, 3 cal steps */
, {{0x20, 0x00, 0x13}}  // patch address: 0x12 RFCAL_CTRL_REG
//, {{0x20, 0x00, 0x00}}  // patch address: 0x12 RFCAL_CTRL_REG
//org:, {{0x21, 0x38, 0x94}}  // patch address: 0x13 PLL_CTRL_REG - 1897 MHz
, {{0x21, 0x38, 0x94}}  // patch address: 0x13 PLL_CTRL_REG - 1897 MHz
, {{0x22, 0x00, 0x7B}}  // patch address: 0x14 DEM_CTEL_REG
, {{0x23, 0x04, 0x78}}  // patch address: 0x15 PREAMBLE_REG
//org:, {{0x23, 0x04, 0x79}}  // patch address: 0x15 PREAMBLE_REG
, {{0x25, 0x00, 0x00}}  // patch address: 0x16 PORT_CTRL_REG
/*T*/
, {{0x26, 0x02, 0x3F}}  // patch address: 0x17 PAD_IO_REG
/* disable PA */
//, {{0x26, 0x02, 0x1F}}  // patch address: 0x17 PAD_IO_REG
/*T*/
, {{0x40, 0x4C, 0x84}}  // patch address: 0x18 SYNTH_CTRL1_REG
, {{0x41, 0x0C, 0xC0}}  // patch address: 0x19 SYNTH_CTRL2_REG
/* external loop filter */
/*--- , {{0x41, 0x0C, 0x40}}  // patch address: 0x1A SYNTH_CTRL2_REG ---*/
, {{0x42, 0x02, 0x38}}  // patch address: 0x1A AGC_REG
// , {{0x42, 0x02, 0x3C}}  // patch address: 0x1A AGC_REG
, {{0x43, 0x39, 0x9A}}  // patch address: 0x1B AGC12_TH_REG
, {{0x44, 0x00, 0x38}}  // patch address: 0x1C AGC12_ALPHA_REG
, {{0x45, 0xE3, 0xB0}}  // patch address: 0x1D AGC3_CTRL_REG
, {{0x46, 0x00, 0x00}}  // patch address: 0x1E DC_OFFSET12_REG
, {{0x47, 0x00, 0x00}}  // patch address: 0x1F DC_OFFSET345_REG
, {{0x48, 0x01, 0x00}}  // patch address: 0x20 IQ_DC_OFFSET_REG
, {{0x49, 0x05, 0x9C}}  // patch address: 0x21 IF_CTRL_REG
, {{0x4A, 0x22, 0x56}}  // patch address: 0x22 REF_OSC_REG
, {{0x4B, 0x00, 0x07}}  // patch address: 0x23 ADC_CTRL_REG
, {{0x4C, 0x08, 0x10}}  // patch address: 0x24 RFIO_CTRL_REG
, {{0x4D, 0x00, 0x00}}  // patch address: 0x25 BIAS_CTRL_REG
, {{0x4F, 0x00, 0x04}}  // patch address: 0x26
, {{0x50, 0x00, 0x00}}  // patch address: 0x27
/* Nach Ruecksprache mit Hans-Joachim Raddant Korrektur auf 0x23 wegen besserer Freqdrifts + offsets */
, {{0x51, 0x00, 0x23}}  // patch address: 0x28
/*--- , {{0x51, 0x00, 0x21}}  // patch address: 0x28 ---*/
, {{0x52, 0x00, 0x00}}  // patch address: 0x29
, {{0x53, 0x00, 0x00}}  // patch address: 0x2A
, {{0x54, 0x00, 0x00}}  // patch address: 0x2B
, {{0x55, 0x00, 0x00}}  // patch address: 0x2C
, {{0x27, 0x00, 0x28}}  // patch address: 0x2D
, {{0x03, 0x00, 0x05}}  // patch address: 0x2E Initial calibration
};

#elif defined(SC14480) || defined (SC14488)

const SiTelRadioRegisterType SC14488RadioRegister[] =
{
  {{0x04, 0x00, 0x00}}  // patch address: 0x00 ALW_EN_REG
, {{0x05, 0x39, 0x09}}  // patch address: 0x01 PORT_RSSI_SI_REG
, {{0x06, 0x6C, 0x2E}}  // patch address: 0x02 TX_SI_REG
, {{0x07, 0x6B, 0x2E}}  // patch address: 0x03 RX_SI_REG
, {{0x08, 0x24, 0x86}}  // patch address: 0x04 PORT1_DCF_REG
/*--- org: , {{0x09, 0x16, 0x60}}  // patch address: 0x05 PORT2_DCF_REG ---*/
, {{0x09, 0x15, 0x9E}}  // patch address: 0x05 PORT2_DCF_REG
/*--- org: , {{0x0A, 0x98, 0x56}}  // patch address: 0x06 PORT3_DCF_REG    (2 changed) ---*/
, {{0x0A, 0x97, 0x94}}  // patch address: 0x06 PORT3_DCF_REG    (2 changed)
/*--- org: , {{0x0B, 0x12, 0x33}}  // patch address: 0x07 PORT4_DCF_REG ---*/
, {{0x0B, 0x11, 0x71}}  // patch address: 0x07 PORT4_DCF_REG
, {{0x0C, 0x47, 0x20}}  // patch address: 0x08 PLLCLOSED_DCF_REG (changed)
/*--- , {{0x0C, 0x4A, 0xD4}}  // patch address: 0x08 PLLCLOSED_DCF_REG (changed) ---*/
, {{0x0D, 0x08, 0x94}}  // patch address: 0x09 SYNTH_DCF_REG
, {{0x0E, 0x08, 0xC0}}  // patch address: 0x0A BIAS_DCF_REG
, {{0x0F, 0x01, 0x3A}}  // patch address: 0x0B RSSIPH_DCF_REG
, {{0x10, 0x44, 0x12}}  // patch address: 0x0C DEM_DCF_REG  (changed)
, {{0x11, 0x46, 0x00}}  // patch address: 0x0D ADC_DCF_REG  (changed)
, {{0x12, 0x45, 0x82}}  // patch address: 0x0E IF_DCF_REG   (changed)
, {{0x13, 0x45, 0x04}}  // patch address: 0x0F LNAMIX_DCF_REG (changed)
, {{0x14, 0x89, 0x2C}}  // patch address: 0x10 PADR_DCF_REG
, {{0x15, 0x0E, 0xF3}}  // patch address: 0x11 FAD_WINDOW_DCF_REG
, {{0x20, 0x00, 0x33}}  // patch address: 0x12 RFCAL_CTRL_REG   (changed)
, {{0x22, 0x0A, 0x03}}  // patch address: 0x13 DEM_CTEL_REG     (changed)
, {{0x23, 0x05, 0x35}}  // patch address: 0x14 PREAMBLE_REG     (2 changed)
, {{0x25, 0x00, 0x00}}  // patch address: 0x15 PORT_CTRL_REG
, {{0x26, 0x00, 0x3F}}  // patch address: 0x16 PAD_IO_REG
/* disable PA */
//, {{0x26, 0x00, 0x1F}}  // patch address: 0x16 PAD_IO_REG
, {{0x27, 0x00, 0x20}}  // patch address: 0x17 RF_TRIM_CTRL_REG
, {{0x28, 0x68, 0x94}}  // patch address: 0x18 PLL_CTRL1_REG - 1897 MHz
, {{0x29, 0x25, 0x3C}}  // patch address: 0x19 PLL_CTRL2_REG
, {{0x2A, 0x08, 0x00}}  // patch address: 0x1A PLL_CTRL3_REG
, {{0x2B, 0xDA, 0x48}}  // patch address: 0x1B PLL_CTRL4_REG
, {{0x2C, 0x00, 0xE0}}  // patch address: 0x1C SLICER_REG
, {{0x3A, 0x00, 0x00}}  // patch address: 0x1D DCF_MONITOR_REG
, {{0x40, 0x02, 0x8E}}  // patch address: 0x1E SYNTH_CTRL1_REG
, {{0x41, 0x67, 0x81}}  // patch address: 0x1F SYNTH_CTRL2_REG
, {{0x42, 0x02, 0x38}}  // patch address: 0x20 AGC_REG
, {{0x43, 0x39, 0x9A}}  // patch address: 0x21 AGC12_TH_REG
, {{0x44, 0x00, 0x38}}  // patch address: 0x22 AGC12_ALPHA_REG
, {{0x46, 0x00, 0x00}}  // patch address: 0x23 DC_OFFSET_REG
, {{0x47, 0x00, 0x00}}  // patch address: 0x24 DC_OFFSET34_REG
, {{0x48, 0x40, 0x00}}  // patch address: 0x25 IQ_DC_OFFSET_REG
, {{0x49, 0x05, 0x9C}}  // patch address: 0x26 IF_CTRL_REG
, {{0x4A, 0x23, 0x96}}  // patch address: 0x27 REF_OSC_REG
, {{0x4B, 0x00, 0x0F}}  // patch address: 0x28 ADC_CTRL_REG
, {{0x4C, 0x08, 0x10}}  // patch address: 0x29 RFIO_CTRL_REG
, {{0x4D, 0x00, 0x07}}  // patch address: 0x2A BIAS_CTRL_REG
, {{0x4E, 0x00, 0x00}}  // patch address: 0x2B DRIFT_TEST_REG
, {{0x4F, 0x00, 0x01}}  // patch address: 0x2C TEST_MODE_REG
, {{0x50, 0x00, 0x00}}  // patch address: 0x2D LDO_TEST_REG
, {{0x56, 0x00, 0x00}}  // patch address: 0x2E PLL_CTRL5_REG
, {{0x57, 0x08, 0x00}}  // patch address: 0x2F PLL_CTRL6_REG
, {{0x58, 0x00, 0x00}}  // patch address: 0x30
, {{0x59, 0x00, 0x00}}  // patch address: 0x31
, {{0x5A, 0x00, 0x00}}  // patch address: 0x32

, {{0x03, 0x00, 0x05}}  // patch address: 0x33   Initial calibration 
};
#elif defined (SC14441)
// array structure:
// (addr-FF7000)/2, BIT 15 - 8, BIT 7 - 0 
const SiTelRadioRegisterType SC14488RadioRegister[] =
{
  {{0x04, 0x00, 0x00}}  // patch address: 0x00 ALW_EN_REG
, {{0x05, 0x39, 0x09}}  // patch address: 0x01 PORT_RSSI_SI_REG
, {{0x06, 0x6C, 0x2E}}  // patch address: 0x02 TX_SI_REG
, {{0x07, 0x6B, 0x2E}}  // patch address: 0x03 RX_SI_REG
, {{0x08, 0x24, 0x86}}  // patch address: 0x04 PORT1_DCF_REG
, {{0x09, 0x15, 0x9E}}  // patch address: 0x05 PORT2_DCF_REG
, {{0x0A, 0x10, 0x2d}}  // patch address: 0x06 RF_PA_DRIVER_STAGE_DCF_REG <--change 0x10, 0x2D
, {{0x0B, 0x10, 0x2d}}  // patch address: 0x07 RF_PA_FINAL_STAGE_DCF_REG <--change 0x10, 0x2D
, {{0x0C, 0x47, 0x20}}  // patch address: 0x08 PLLCLOSED_DCF_REG
, {{0x0D, 0x08, 0x94}}  // patch address: 0x09 SYNTH_DCF_REG
, {{0x0E, 0x08, 0xC0}}  // patch address: 0x0A BIAS_DCF_REG
, {{0x0F, 0x01, 0x3A}}  // patch address: 0x0B RSSIPH_DCF_REG
, {{0x10, 0x44, 0x12}}  // patch address: 0x0C DEM_DCF_REG 
, {{0x11, 0x46, 0x00}}  // patch address: 0x0D ADC_DCF_REG 
, {{0x12, 0x45, 0x82}}  // patch address: 0x0E IF_DCF_REG  
, {{0x13, 0x45, 0x04}}  // patch address: 0x0F LNAMIX_DCF_REG
, {{0x14, 0x07, 0x19}}  // patch address: 0x10 PADR_DCF_REG <--? 0x07, 0x19
, {{0x15, 0x0E, 0xF3}}  // patch address: 0x11 FAD_WINDOW_DCF_REG
, {{0x20, 0x00, 0x33}}  // patch address: 0x12 RFCAL_CTRL_REG  
, {{0x22, 0x0A, 0x03}}  // patch address: 0x13 DEM_CTRL_REG    
, {{0x23, 0x05, 0x35}}  // patch address: 0x14 PREAMBLE_REG
, {{0x25, 0x00, 0x00}}  // patch address: 0x15 PORT_CTRL_REG
, {{0x26, 0x00, 0x3F}}  // patch address: 0x16 PAD_IO_REG
/* disable PA */
//, {{0x26, 0x00, 0x1F}}  // patch address: 0x16 PAD_IO_REG
, {{0x28, 0x68, 0x94}}  // patch address: 0x18 PLL_CTRL1_REG - 1897 MHz
, {{0x29, 0x25, 0x3C}}  // patch address: 0x19 PLL_CTRL2_REG
, {{0x2A, 0x08, 0x00}}  // patch address: 0x1A PLL_CTRL3_REG
, {{0x2B, 0xD8, 0x48}}  // patch address: 0x1B PLL_CTRL4_REG <-- 0xD8, 0x48
, {{0x2C, 0x00, 0xE0}}  // patch address: 0x1C SLICER_REG
, {{0x3A, 0x00, 0x00}}  // patch address: 0x1D DCF_MONITOR_REG

// ---- These registers shall not be modified unless instructed by SiTel -----
, {{0x40, 0x02, 0x8E}}  // patch address: 0x1E SYNTH_CTRL1_REG
, {{0x41, 0x67, 0x81}}  // patch address: 0x1F SYNTH_CTRL2_REG
, {{0x42, 0x02, 0x38}}  // patch address: 0x20 AGC_REG
, {{0x43, 0x39, 0x9A}}  // patch address: 0x21 AGC12_TH_REG
, {{0x44, 0x00, 0x38}}  // patch address: 0x22 AGC12_ALPHA_REG
, {{0x46, 0x00, 0x00}}  // patch address: 0x23 DC_OFFSET_REG
, {{0x47, 0x00, 0x00}}  // patch address: 0x24 DC_OFFSET34_REG
, {{0x48, 0x40, 0x00}}  // patch address: 0x25 IQ_DC_OFFSET_REG
, {{0x49, 0x05, 0x9C}}  // patch address: 0x26 IF_CTRL_REG
, {{0x4A, 0x23, 0x96}}  // patch address: 0x27 REF_OSC_REG
, {{0x4B, 0x00, 0x0F}}  // patch address: 0x28 ADC_CTRL_REG
, {{0x4C, 0x08, 0x10}}  // patch address: 0x29 RFIO_CTRL_REG
, {{0x4D, 0x00, 0x07}}  // patch address: 0x2A BIAS_CTRL_REG
, {{0x4E, 0x00, 0x00}}  // patch address: 0x2B DRIFT_TEST_REG
, {{0x4F, 0x00, 0x01}}  // patch address: 0x2C TEST_MODE_REG
, {{0x50, 0x00, 0x00}}  // patch address: 0x2D LDO_TEST_REG
, {{0x56, 0x00, 0x00}}  // patch address: 0x2E PLL_CTRL5_REG
, {{0x57, 0x08, 0x00}}  // patch address: 0x2F PLL_CTRL6_REG
// ---- These registers shall not be modified unless instructed by SiTel -----

, {{0x58, 0x03, 0x80}}  // patch address: 0xB0 RF_BBADC_CTRL_REG <++
, {{0x59, 0x0A, 0x50}}  // patch address: 0xB2 RF_PA_CTRL1_REG <++
, {{0x60, 0x00, 0x05}}  // patch address: 0xC0 RF_FAFC_CTRL_REG <++
, {{0x62, 0x00, 0x68}}  // patch address: 0xC4 RF_TEST_MODE2_REG <++

, {{0x03, 0x00, 0x05}}  // patch address: 0x33   Initial calibration 
};
#else
#error "Radiosettings must be defined"
#endif

#if defined (SC14434)
#define START_TX_FROM_FULL 0x32     /* MT-C: max 0x38 */
#define END_TX_FROM_FULL 0x70       /* Sinus 501: mind 0x70 */
#define START_RX_FROM_FULL 0x33     /* S45 / MT-C: max 0x35 (0x34: high BER) */
#define END_RX_FROM_FULL 0x71       /* Simus 501: mind 0x6F */
#define END_TX_DUMMY_FROM_FULL 0x48   /* Dummy Slot */
#define START_TX_FROM_LONG 0x0C
#define END_TX_FROM_LONG 0x4A       /* Sinus 501: mind 0x4A */
#define START_RX_FROM_LONG 0x0D     /* Sinus 501: max 0xf */
#define END_RX_FROM_LONG 0x4B       /* Simus 501: mind 0x49 */
#define END_TX_DUMMY_FROM_LONG 0x26   /* Dummy Slot */

#elif defined(SC14480) || defined (SC14488) || defined (SC14441)

#if defined(SITEL_RADIO_SETTINGS)

#define START_TX_FROM_FULL 0x32     /* MT-C: max 0x38 */
#define END_TX_FROM_FULL 0x71       /* Sinus 501: mind 0x70 */
#define START_RX_FROM_FULL 0x32     /* S45 / MT-C: max 0x35 (0x34: high BER) */
#define END_RX_FROM_FULL 0x71       /* Simus 501: mind 0x6F */
#define END_TX_DUMMY_FROM_FULL 0x48   /* Dummy Slot */
#define START_TX_FROM_LONG 0x0C
#define END_TX_FROM_LONG 0x4B       /* Sinus 501: mind 0x4A */
#define START_RX_FROM_LONG 0x0C     /* Sinus 501: max 0xf */
#define END_RX_FROM_LONG 0x4B       /* Simus 501: mind 0x49 */
#define END_TX_DUMMY_FROM_LONG 0x26   /* Dummy Slot */

#elif defined(ERGUEN_RADIO_SETTINGS)

#define START_TX_FROM_FULL 0x32     /* MT-C: max 0x38 */
#define END_TX_FROM_FULL 0x71       /* Sinus 501: mind 0x70 */
#define START_RX_FROM_FULL 0x32     /* S45 / MT-C: max 0x35 (0x34: high BER) */
#define END_RX_FROM_FULL 0x71       /* Simus 501: mind 0x6F */
#define END_TX_DUMMY_FROM_FULL 0x48   /* Dummy Slot */
#define START_TX_FROM_LONG 0x0C
#define END_TX_FROM_LONG 0x4B       /* Sinus 501: mind 0x4A */
#define START_RX_FROM_LONG 0x0C     /* Sinus 501: max 0xf */
#define END_RX_FROM_LONG 0x4B       /* Simus 501: mind 0x49 */
#define END_TX_DUMMY_FROM_LONG 0x26   /* Dummy Slot */

#elif defined(RTX_RADIO_SETTINGS)

#define START_TX_FROM_FULL 0x32     /* MT-C: max 0x38 */
#define END_TX_FROM_FULL 0x70       /* Sinus 501: mind 0x70 */
#define START_RX_FROM_FULL 0x32     /* S45 / MT-C: max 0x35 (0x34: high BER) */
#define END_RX_FROM_FULL 0x70       /* Simus 501: mind 0x6F */
#define END_TX_DUMMY_FROM_FULL 0x47   /* Dummy Slot */
#define START_TX_FROM_LONG 0x0C
#define END_TX_FROM_LONG 0x4A       /* Sinus 501: mind 0x4A */
#define START_RX_FROM_LONG 0x0C     /* Sinus 501: max 0xf */
#define END_RX_FROM_LONG 0x4A       /* Simus 501: mind 0x49 */
#define END_TX_DUMMY_FROM_LONG 0x25   /* Dummy Slot */

#elif defined(AVM_RADIO_SETTINGS)
#define START_TX_FROM_FULL 0x32     /* MT-C: max 0x38 */
#define END_TX_FROM_FULL 0x70       /* Sinus 501: mind 0x70 */
#define START_RX_FROM_FULL 0x32     /* S45 / MT-C: max 0x35 (0x34: high BER) */
#define END_RX_FROM_FULL 0x70       /* Simus 501: mind 0x6F */
#define END_TX_DUMMY_FROM_FULL 0x47   /* Dummy Slot */
#define START_TX_FROM_LONG 0x0C
#define END_TX_FROM_LONG 0x4A       /* Sinus 501: mind 0x4A */
#define START_RX_FROM_LONG 0x0C     /* Sinus 501: max 0xf */
#define END_RX_FROM_LONG 0x4A       /* Simus 501: mind 0x49 */
#define END_TX_DUMMY_FROM_LONG 0x25   /* Dummy Slot */

#elif defined(AVM_RTX_RADIO_SETTINGS)

#define START_TX_FROM_FULL 0x33     /* MT-C: max 0x38 */
#define END_TX_FROM_FULL 0x6F       /* Sinus 501: mind 0x70 */
#define START_RX_FROM_FULL 0x32     /* S45 / MT-C: max 0x35 (0x34: high BER) */
#define END_RX_FROM_FULL 0x70       /* Simus 501: mind 0x6F */
#define END_TX_DUMMY_FROM_FULL 0x46   /* Dummy Slot */
#define START_TX_FROM_LONG 0x0D
#define END_TX_FROM_LONG 0x4A       /* Sinus 501: mind 0x4A */
#define START_RX_FROM_LONG 0x0D     /* Sinus 501: max 0xf */
#define END_RX_FROM_LONG 0x4A       /* Simus 501: mind 0x49 */
#define END_TX_DUMMY_FROM_LONG 0x24   /* Dummy Slot */

#endif

#endif

SlotLengthCfgType SlotLengthCfg =
{
  {0x06, END_TX_DUMMY_FROM_FULL, START_TX_FROM_FULL},     /* DummyTxFromFull */
  {0x06, END_TX_DUMMY_FROM_LONG, START_TX_FROM_LONG},     /* DummyTxFromLong */
  {0x06, END_TX_FROM_FULL, START_TX_FROM_FULL},           /* FullTxFromFull  */
  {0x06, END_TX_FROM_LONG, START_TX_FROM_LONG},           /* FullTxFromLong  */
  {0x07, END_RX_FROM_FULL, START_RX_FROM_FULL},           /* FullRxFromFull  */ /* Gigaset S45 & MT-C: 0x37 zu spaet! */
  {0x07, END_RX_FROM_LONG, START_RX_FROM_LONG},           /* FullRxFromLong  */
  {0x06, END_TX_FROM_FULL + 0x28, START_TX_FROM_FULL},    /* LongTxFromFull  */
  {0x06, END_TX_FROM_LONG + 0x28, START_TX_FROM_LONG},    /* LongTxFromLong  */
  {0x07, END_RX_FROM_FULL + 0x28, START_RX_FROM_FULL},    /* LongRxFromFull  */
  {0x07, END_RX_FROM_LONG + 0x28, START_RX_FROM_LONG},    /* LongRxFromLong  */  /* Sinus 501: 0x10 zu spaet */
#if defined(AVM_PRODTEST)
  {0x06, END_TX_DUMMY_FROM_FULL, START_TX_FROM_FULL + 2},  /* +2: TestMode ohne Prolonged Preamble */
                                                           /* (alternativ: im CMD65 Packet PP32Z waehlen)*/
  {0x06, END_TX_DUMMY_FROM_LONG, START_TX_FROM_LONG + 2},
  {0x06, END_TX_FROM_FULL, START_TX_FROM_FULL + 2},
  {0x06, END_TX_FROM_LONG, START_TX_FROM_LONG + 2},
#endif
};

#ifdef PROTOCOL_SYNC_WINDOW_TIMING
   // Sync window handling. The sync window can be moved -4 +15 bits.
   uint8 bSyncPosition[6] = {0x80, 0x80, 0x80, 0x80, 0x80};     // 0x80 = 0.
   uint8 bSyncOffset[7] = {20, 20, 20, 20, 20, 20, 20};         // Remark, 7 instances, must be before and after each slot.
#endif

static const uint8 bBmcConfigArr[BMC_CONFIG_DATA_SIZE] = {
#if defined(SC14434)
    0x24 /* |SENSE_A */,
    0x80,           /* Slidingtest Bits 8-15 dafuer benutzen */
    0x20,
    0x00,           /* was 0x20 for DAC on SC14428, SC14434: no use */
    0x08,
    0x01
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
    0x20 /* |SENSE_A */,
    0x80,           /* Slidingtest Bits 8-15 dafuer benutzen */
    0x00,           /* Vol not in use for SC14480/SC14488 */
    0x00,           /* was 0x20 for DAC on SC14428, SC14434: no use */
    0x08,
    /*--- 0x10 ---*/            /* testing!!! mutelevel 1; no gaussian mode anymore */
    0x00            /* mute level 0; no gaussian mode anymore */
#endif
    };

#ifdef undef
static uint8 G726_400Hz[40] = {
  0x00, 0x02, 0x04, 0x06, 0x08, 0x0a, 0x0c, 0x0e,
  0x10, 0x12, 0x12, 0x10, 0x0e, 0x0c, 0x0a, 0x08,
  0x06, 0x04, 0x02, 0x00, 0x00, 0xfe, 0xfc, 0xfa,
  0xf8, 0xf6, 0xf4, 0xf2, 0xf0, 0xee, 0xee, 0xf0, 
  0xf2, 0xf4, 0xf6, 0xf8, 0xfa, 0xfc, 0xfe, 0x00
};
#endif

#if defined(SC14488) || defined (SC14441)
static StartAdpcmType StartAdpcmNextFrame = ADPCM_IDLE;
#endif

static uint8 TxSlotActive[MAX_SLOT_INDEX];

uint8 AudioConnectMode[MAX_SLOT_INDEX];

const uint8 BK_C_SuperBankarray[MAX_SLOT_INDEX] = { SUPER_BANK_0, SUPER_BANK_1, SUPER_BANK_2,
                                                    SUPER_BANK_3, SUPER_BANK_4, SUPER_BANK_5};

#if defined(SC14434)
const uint16 bAdpcmRxAddress[4] = {FP_DECT_RX_ADPCM_BUFFER_0_OFS, 
                                   FP_DECT_RX_ADPCM_BUFFER_1_OFS, 
                                   FP_DECT_RX_ADPCM_BUFFER_2_OFS, 
                                   FP_DECT_RX_ADPCM_BUFFER_3_OFS};
#endif

#ifndef ANALYZER_MODE_FEATURE
const uint16 bDataRxAddress[7] = { FP_DECT_RX_MUTE_BUFFER_OFS, 
                                   FP_DECT_RX_DATA_BUFFER_1_OFS, 
                                   FP_DECT_RX_DATA_BUFFER_2_OFS, 
                                   FP_DECT_RX_DATA_BUFFER_3_OFS,
                                   FP_DECT_RX_DATA_BUFFER_4_OFS, 
                                   FP_DECT_RX_DATA_BUFFER_5_OFS, 
                                   FP_DECT_RX_DATA_BUFFER_6_OFS};
#endif
#ifdef ANALYZER_MODE_FEATURE
// define TX for RX to have more receive buffer possibilities for special purposes (e.g. analyzer)
const uint16 bDataRxAddress[13] = { FP_DECT_RX_MUTE_BUFFER_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_1_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_2_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_3_OFS,
                                    FP_DECT_RX_DATA_BUFFER_4_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_5_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_6_OFS,
                                    FP_DECT_TX_DATA_BUFFER_1_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_2_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_3_OFS,
                                    FP_DECT_TX_DATA_BUFFER_4_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_5_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_6_OFS};
#endif

// define RX for TX to have more send buffer possibilities for special purposes (e.g. no emission dummy pointer)
const uint16 bDataTxAddress[13] = { FP_DECT_TX_MUTE_BUFFER_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_1_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_2_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_3_OFS,
                                    FP_DECT_TX_DATA_BUFFER_4_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_5_OFS, 
                                    FP_DECT_TX_DATA_BUFFER_6_OFS,
                                    FP_DECT_RX_DATA_BUFFER_1_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_2_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_3_OFS,
                                    FP_DECT_RX_DATA_BUFFER_4_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_5_OFS, 
                                    FP_DECT_RX_DATA_BUFFER_6_OFS};

volatile uint16 radioPort2RegValue;

void PutCtrlProgram(uint16 dest, uint16 src, uint16 cnt)
{
   CtrlTimRamPtr = dest;
   while(cnt)
   {
      PutCtrlCommand(bmcprg_fp_AbsBMCprogram[(uint16) (src*2)], bmcprg_fp_AbsBMCprogram[(uint16) (src*2+1)]);
      src++;
      cnt--;
   }
}

void intr_b_PutCtrlCommandProc(uint16 w16Instruction)
{
  BMC_SRam[CtrlTimRamPtr] = w16Instruction;
  CtrlTimRamPtr++;
}


void _PutMainProgramCommand(uint8 Opcode, uint8 Operand, uint16 Address)
{
  BMC_SRam[Address] = (uint16)((Opcode << 8) | Operand);
}

/****************************************************************************
****************************************************************************/
SiTelRadioRegisterType *build_fp_FindRadioInitValue (SiTelRadioRegisterType *TableEntry, 
    unsigned short MaxEntries, unsigned char RadioReg)
{
  unsigned int i;

  MaxEntries /= sizeof (SiTelRadioRegisterType);
  for (i=0; i<MaxEntries; i++, TableEntry++) {
    if (TableEntry->Lmx[0] == RadioReg) {
      return TableEntry;
    }
  }
  return NULL;
}

/****************************************************************************
* Name      : MuteSpeechBuffer                                              *
* Input     :                                                               *
* Output    :  -                                                            *
* Modifies  :                                                               *
*---------------------------------------------------------------------------*
* Description: Fill up the speechbuffer with zeros                          *
****************************************************************************/
void build_fp_MuteRxBuffer(uint8 rx_audio, uint8 pcm_slot)
{
  uint8 len, pcm_index, mute_pattern;
  uint8 *p = NULL;

  pcm_index = rx_audio & AUDIO_BUFFER_PCM_MASK;
  if (pcm_index) {
    if (rx_audio & AUDIO_BUFFER_WIDEBAND) {
      mute_pattern = AUDIO_CODEC_G722_MUTE_PATTERN;
      len = 80; 
      p = ((uint8 *)FpDectBmcDataRam(SlotBank)) + bDataRxAddress[pcm_index];
    } else {
      mute_pattern = AUDIO_CODEC_G726_MUTE_PATTERN;
      len = 40;
#if defined(SC14434)
      p = ((uint8 *)FpDectBmcDataRam(SlotBank)) + bAdpcmRxAddress[pcm_slot];
#else
      p = ((uint8 *)FpDectBmcDataRam(SlotBank)) + bDataRxAddress[pcm_index];
#endif
    }
    memset(p, mute_pattern, len);
#ifdef undef
  } else {  /* keine Ausgaben im Interruptkontext */
    PRINTF ("MuteRxBuffer, unexpected pcm_slot, 0x%x\n",
      rx_audio);
#endif
  }
}

/****************************************************************************
* Name      : MuteTxBuffer                                                  *
* Input     :                                                               *
* Output    :  -                                                            *
* Modifies  :                                                               *
*---------------------------------------------------------------------------*
* Description: Fill up the buffer with "G.logical" zeros                    *
****************************************************************************/
void build_fp_MuteTxBuffer( uint8 txPayloadBuffer)
{
    if ( txPayloadBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK)
    {
        uint8 *bufferPtr = build_fp_GetDataTxAddress( txPayloadBuffer);

        if ( txPayloadBuffer & AUDIO_BUFFER_WIDEBAND)
            memset( bufferPtr, AUDIO_CODEC_G722_MUTE_PATTERN, 80);
        else    
            memset( bufferPtr, AUDIO_CODEC_G722_MUTE_PATTERN, 80);
            // memset( bufferPtr, AUDIO_CODEC_G726_MUTE_PATTERN, 40);
    }
}    

/*******************************************************************************
* Name       : SetFrameNumber                                                  *
* Input      : FrameNumber                                                     *
*              In slave-base: BaseLinkMasterFrameSync                          *
* Output     :                                                                 *
* Modifies   : In master-base: BaseLinkMasterFrameSync                         *
*------------------------------------------------------------------------------*
* Description: If not in RF-loop-back mode the BMC is loaded with the new      *
*              frame- and multiframenumber that is used for scrambler          *
*              and encryption. The last three bytes of the multiframecnt       *
*              is only loaded when a new value is issued due to speed          *
*              optimization.                                                   *
*******************************************************************************/
void build_Fp_SetFrameNumber(void)
{
/* 
    if ( fp_xbc_XbcState[CurrentSlotIndex] == xbc_state_TBC)
    if ( !FpSuperBankPtr->ControlDataField2.MFR0_FR_nr)
        PRINTF( "NUM: %d, %x %x %x %x, %x, %x, %*B, %*B\n",
                CurrentSlotIndex,
                FpSuperBankPtr->ControlDataField.MFR20_IV28,
                FpSuperBankPtr->ControlDataField.MFR12,
                FpSuperBankPtr->ControlDataField.MFR4,
                FpSuperBankPtr->ControlDataField.MFR0_FR_nr,
                FpSuperBankPtr->ControlDataField2.MFR0_FR_nr,
                FpSuperBankPtr->ControlDataField.IV32[0],
                8, FpSuperBankPtr->ControlDataField.CK,
                11, FpSuperBankPtr->UnionData.EncryptStatus);
*/
   FpSuperBankPtr->ControlDataField.MFR0_FR_nr = (uint8) w32MultiFrameAndFrameNo;
   FpSuperBankPtr->ControlDataField2.MFR0_FR_nr = (uint8) w32MultiFrameAndFrameNo;

   #ifndef PROTOCOL_SUSPEND_CONNECTION
   if(((uint8)w32MultiFrameAndFrameNo)==0)
   #endif
   {
      FpSuperBankPtr->ControlDataField.MFR4       = (uint8)(w32MultiFrameAndFrameNo>>8);
      FpSuperBankPtr->ControlDataField.MFR12      = (uint8)(w32MultiFrameAndFrameNo>>16);
      FpSuperBankPtr->ControlDataField.MFR20_IV28 = (uint8) (((uint8)(w32MultiFrameAndFrameNo>>24)) & (0x0f));
   }
}

void build_fp_SetFrequency( uint8 bFrequency, FrequencyType FreqType)
{
  /*--- bFrequency = 5; ---*/   /* testing!!! */
  if (FreqType == FREQ_RX) {
    FpSuperBankPtr->bRxFreqArr[0] = RX_LMX4180_00(bFrequency);
    FpSuperBankPtr->bRxFreqArr[1] = RX_LMX4180_01(bFrequency);
    FpSuperBankPtr->bRxFreqArr[2] = RX_LMX4180_02(bFrequency);
  } else {
    if (FreqType == FREQ_RX_IN_TX_SYNTH) {
      FpSuperBankPtr->bTxFreqArr[0] = RX_LMX4180_00(bFrequency);
      FpSuperBankPtr->bTxFreqArr[1] = RX_LMX4180_01(bFrequency);
      FpSuperBankPtr->bTxFreqArr[2] = RX_LMX4180_02(bFrequency);
    } else {
      FpSuperBankPtr->bTxFreqArr[0] = TX_LMX4180_00(bFrequency);
#if defined (SC14488) || defined (SC14441)
      FpSuperBankPtr->bTxFreqArr[1] = TX_LMX4180_01(bFrequency) | BIT5;   /* powermode testing!!! */
#else
      FpSuperBankPtr->bTxFreqArr[1] = TX_LMX4180_01(bFrequency);   /* powermode testing!!! */
#endif
      FpSuperBankPtr->bTxFreqArr[2] = TX_LMX4180_02(bFrequency);
    }
  }
}

SiTelRadioRegisterType *build_fp_GetSlotLengthCfg (SlotModeType Mode, int IsLong, uint8 SlotIndex)
{
  if (fp_xbc_is_long (SlotIndex ? (SlotIndex - 1) : MAX_SLOT_INDEX-1)) {
    if (Mode == SLOT_MODE_TX) {
      return IsLong ? &SlotLengthCfg.LongTxFromLong : &SlotLengthCfg.FullTxFromLong;
    }
    if ((Mode == SLOT_MODE_RX) || (Mode == SLOT_MODE_TX_RSSI)) {
      return IsLong ? &SlotLengthCfg.LongRxFromLong : &SlotLengthCfg.FullRxFromLong;
    }
    return &SlotLengthCfg.DummyTxFromLong;
  } else {
    if (Mode == SLOT_MODE_TX) {
#ifdef SIMUL_LONG_TX
      if (SlotIndex) {
        return &SlotLengthCfg.FullTxFromLong;
      }
#endif
      return IsLong ? &SlotLengthCfg.LongTxFromFull : &SlotLengthCfg.FullTxFromFull;
    }
    if ((Mode == SLOT_MODE_RX) || (Mode == SLOT_MODE_TX_RSSI)) {
#ifdef SIMUL_LONG_TX
      if (!SlotIndex) {
        return &SlotLengthCfg.FullRxFromLong;
      }
#endif
      return IsLong ? &SlotLengthCfg.LongRxFromFull : &SlotLengthCfg.FullRxFromFull;
    }
#ifdef SIMUL_LONG_TX
    if (SlotIndex) {  /* testing!!! */
      return &SlotLengthCfg.DummyTxFromLong;
    }
#endif
    return &SlotLengthCfg.DummyTxFromFull;
  }
}

static void build_fp_SetSlotLengthCfg (FpSuperBankType *SuperBankPtr, 
  SlotModeType Mode, int IsLong, uint8 SlotIndex)
{
  SlotModeType *SlotModeArray;

  /* aktuellen Slot behandeln */
  if (Mode == SLOT_MODE_RX) {
    SlotModeArray = &RxSlotModeArray[0];
  } else {
    SlotModeArray = &TxSlotModeArray[0];
  }
  SlotModeArray[SlotIndex] = Mode;
  if ((Mode == SLOT_MODE_TX) || (Mode == SLOT_MODE_DUMMY) || 
      (Mode == SLOT_MODE_TX_RSSI)) {
    memcpy (SuperBankPtr->bTxSlotLength, 
      build_fp_GetSlotLengthCfg (Mode, IsLong, SlotIndex),
      sizeof (SiTelRadioRegisterType));
  } else {
    memcpy (SuperBankPtr->bRxSlotLength, 
      build_fp_GetSlotLengthCfg (Mode, IsLong, SlotIndex),
      sizeof (SiTelRadioRegisterType));
  }
  /* aktueller Slot beeinflusst Timing fuer Vorbereitung des naechsten Slots */
  SlotIndex++;
  
  if (SlotIndex == MAX_SLOT_INDEX) {
    SlotIndex = 0;
    /* tx/rx Wechsel */
    if (Mode == SLOT_MODE_RX) {
      SlotModeArray = &TxSlotModeArray[0];
    } else {
      SlotModeArray = &RxSlotModeArray[0];
    }
  }
  Mode = SlotModeArray[SlotIndex];
  IsLong = fp_xbc_is_long (SlotIndex);
  if (SuperBankPtr == &FpDectBmcDataRam (SlotBank[MAX_SLOT_INDEX-1])) {
    SuperBankPtr = &FpDectBmcDataRam (SlotBank[0]);
  } else {
    SuperBankPtr++;
  }
  if ((Mode == SLOT_MODE_TX) || (Mode == SLOT_MODE_DUMMY) || 
      (Mode == SLOT_MODE_TX_RSSI)) {
    memcpy (SuperBankPtr->bTxSlotLength, 
      build_fp_GetSlotLengthCfg (Mode, IsLong, SlotIndex),
      sizeof (SiTelRadioRegisterType));
  } else {
    memcpy (SuperBankPtr->bRxSlotLength, 
      build_fp_GetSlotLengthCfg (Mode, IsLong, SlotIndex),
      sizeof (SiTelRadioRegisterType));
  }
}

static void build_fp_SetExtWireRadioData( FpSuperBankType *SuperBankPtr, uint8 wireRadioRegister, uint16 wireRadioData)
{
    SuperBankPtr->extWireRadioData[0] = wireRadioRegister;
    SuperBankPtr->extWireRadioData[1] = wireRadioData >> 8;
    SuperBankPtr->extWireRadioData[2] = wireRadioData;
}

void build_fp_SetAllExtWireRadioData( uint8 wireRadioRegister, uint16 wireRadioData)
{
    uint8 instanceIndex;

    for ( instanceIndex = 0; instanceIndex < MAX_SLOT_INDEX; instanceIndex++)
        build_fp_SetExtWireRadioData( &FpDectBmcDataRam( SlotBank[instanceIndex]), wireRadioRegister, wireRadioData);
}

static void InitialControlBmc( dip_start_mode_t StartMode)
{
  DIP_CTRL_REG = BMCRESET;
  SET_DIP_INT_PRIO(INTERRUPT_DISABLED);              // Disable DIP interrupt
  {
    uint8 i;
    i = DIP_CTRL_REG;                              // do nothing but clear interrupt
    if(i)   ;                                      // dummy to avoid warning
  }
  CLEAR_PENDING_DIP_INTERRUPT;                       // Reset the interrupt pending bit

  #if defined(LMX4180)
  #if defined(SC14434)
  /* to check: what to do with SC14488? */
  CLK_CTRL_REG |= (CLK_CTRL_XTAL_SUPPLY | CLK_CTRL_LDO_XTAL_ON | CLK_CTRL_LPF_SEL );
#ifdef undef
  if (StartMode == DIP_START_MODE_STOP) {
    CLK_CTRL_REG |= CLK_CTRL_XDIV;
  } else {
    CLK_CTRL_REG &= ~CLK_CTRL_XDIV;
  }
#endif
  #endif
  #endif

  CtrlTimRamPtr = 0;
  PutCtrlCommand(WT,1);

  PutCtrlCommand(WT,1);
  PutCtrlCommand(BR,2);

  DIP_CTRL_REG = 0;   /* clear all but BMCRESET */ 
}

static uint16 ExecuteBmcInitializationCode (dip_start_mode_t StartMode, uint16 ProgramAddress, uint16 ProgramAddressEnd, uint16 MaxWaitCount)
{
  uint16 w;

  PutCtrlProgram(3, (uint16) ProgramAddress, (uint16)(ProgramAddressEnd-ProgramAddress));         // Load initialization part of the BMC-code

#if defined (SC14434)
  FpDectBmcDataRam( RxAdpcmBuffer0[0]) = 0xaa;
#endif
#if defined (SC14488) || defined (SC14441)
  FpDectBmcDataRam( xRxMuteBuffer[0]) = 0xaa;
#endif

#ifdef undef
  /* testing!!! */
  if (StartMode == DIP_START_MODE_RESTART) {
    uint8 i;

#ifdef undef
    CtrlTimRamPtr = 3 + 3;
    for (i=0; i<13-10; i++) {
      PutCtrlCommand(WT,1);
    }
#endif
#ifdef undef
    CtrlTimRamPtr = 3 + 15;
    for (i=0; i< 11; i++) {
      PutCtrlCommand(WT,1);
    }
#endif
#ifdef undef
    CtrlTimRamPtr = 3 + 15 + 11 + 1 + (2 * 81) + 4;
    for (i=0; i<4; i++) {
      PutCtrlCommand(WT,1);
    }
#endif
  }
#endif

  CtrlTimRamPtr = 1;
  PutCtrlCommand(BR,1);
  PutCtrlCommand(WT,1);

  /* DIP_CTRL_REG |= 0x40; // BMC_Go = !0x80, prescalar */
  w = 0;
#if defined (SC14434)
  while ((FpDectBmcDataRam( RxAdpcmBuffer0[0]) == 0xaa) && (w<MaxWaitCount))
#endif
#if defined (SC14488) || defined (SC14441)
  while ((FpDectBmcDataRam( xRxMuteBuffer[0]) == 0xaa) && (w<MaxWaitCount))
#endif
  {
    w++;  // Wait for initialization
  }
  return w;
}


#if !defined (BMC_REINIT_WORKAROUND)
static void BmcClearDipInt (void)
{
  uint8 i;

  i = DIP_CTRL_REG;                     // do nothing but clear interrupt
  if(i)   ;                             // dummy to avoid warning
  CLEAR_PENDING_DIP_INTERRUPT;          // Reset the interrupt pending bit
}
#endif

static void InitBmcDataRamForInit(void)
{
  memset(&FpDectBmcDataRam(SlotBank[0]),0,(uint16)(sizeof(BmcDataRamType)));// reset segments used in BMC and do not touch areas used by uC
    
  // Bank 3: radio initialization data.
#if defined (SC14434)
  memcpy ((uint8 *)(BMCdataRamPtr->FpDectDataRam.RxDataBuffer4), 
    (uint8 *)&Lmx4180Register, sizeof(Lmx4180Register));
  memset ((uint8 *)(BMCdataRamPtr->FpDectDataRam.RxDataBuffer4) + 
    sizeof (Lmx4180Register), 0, 0x100 - sizeof (Lmx4180Register));
#elif defined(SC14480) || defined (SC14488) || defined (SC14441)
  memcpy ((uint8 *)(BMCdataRamPtr->FpDectDataRam.RxDataBuffer4), 
    (uint8 *)&SC14488RadioRegister, sizeof(SC14488RadioRegister));
  memset ((uint8 *)(BMCdataRamPtr->FpDectDataRam.RxDataBuffer4) + 
    sizeof (SC14488RadioRegister), 0, 0x100 - sizeof (SC14488RadioRegister));
#endif

#if defined(AVM_PRODTEST)

  if (TESTMODEFLAG) {
    SlotLengthCfg.DummyTxFromFull = SlotLengthCfg.TestModeDummyTxFromFull;
    SlotLengthCfg.DummyTxFromLong = SlotLengthCfg.TestModeDummyTxFromLong;
    SlotLengthCfg.FullTxFromFull = SlotLengthCfg.TestModeFullTxFromFull;
    SlotLengthCfg.FullTxFromLong = SlotLengthCfg.TestModeFullTxFromLong;
  }

#endif
}

void build_Fp_InitBmcDataRam(void)
{
   uint8 bBMCconfig[BMC_CONFIG_DATA_SIZE];
   uint8 SlotPointer;
#if defined(SC14434)
   uint8 TempModulation;

   TempModulation = EepromReadByte(BMC_MODULATION_ADDRESS);
#endif

   #ifdef PROTOCOL_RF_POWER_CONTROL
      bLowPowerDummyLevel = EepromReadByte(BMC_DUMMY_LOW_POWER_LEVEL_ADDRESS);
   #endif
   #if defined(PROTOCOL_EXTENDED_FREQ_BAND) || defined(PROTOCOL_SA_FREQ)
      bFreqBand = EepromReadByte(EENIR_OFFS(RfBand));
   #endif

   // Clear BMC data memory
   memset(BMCdataRamPtr, BMC_RAM_INIT_PATTERN, sizeof(BmcDataRamType));

   // Read BMC control data into data ram
   memcpy(bBMCconfig, bBmcConfigArr, BMC_CONFIG_DATA_SIZE); 

   memset(AudioConnectMode, 0, 6);

   for(SlotPointer=0; SlotPointer<6; SlotPointer++)                                    // Copy to all 6 places in ram
   {
      FpSuperBankPtr = &FpDectBmcDataRam(SlotBank[SlotPointer]);

      // Load BMC control data into each superbank, seperate data for Rx and Tx slots due to encryption start.
      memcpy(&FpSuperBankPtr->ControlDataField.S_err, bBMCconfig, BMC_CONFIG_DATA_SIZE);
      FpSuperBankPtr->ControlDataField2.Enc = FpSuperBankPtr->ControlDataField.Enc;

      // load freq 0 at start
      build_fp_SetFrequency (0, FREQ_RX);
      build_fp_SetFrequency (0, FREQ_TX);
    
      // Setup slot length (default to full slot Rx and Tx)
#ifdef SIMUL_LONG_TX
      if (!SlotPointer) {
        memcpy(FpSuperBankPtr->bRxSlotLength, 
          &SlotLengthCfg.FullRxFromLong, sizeof(SiTelRadioRegisterType));
        memcpy(FpSuperBankPtr->bTxSlotLength, 
          &SlotLengthCfg.FullTxFromFull, sizeof(SiTelRadioRegisterType));
      } else {
        memcpy(FpSuperBankPtr->bRxSlotLength, 
          &SlotLengthCfg.FullRxFromFull, sizeof(SiTelRadioRegisterType));
        memcpy(FpSuperBankPtr->bTxSlotLength, 
          &SlotLengthCfg.FullTxFromLong, sizeof(SiTelRadioRegisterType));
      }
#else
      memcpy(FpSuperBankPtr->bRxSlotLength, 
        &SlotLengthCfg.FullRxFromFull, sizeof(SiTelRadioRegisterType));
      memcpy(FpSuperBankPtr->bTxSlotLength, 
        &SlotLengthCfg.FullTxFromFull, sizeof(SiTelRadioRegisterType));
#endif

#if defined(SC14434)
      /* SC14488 does it different */
      FpSuperBankPtr->ControlDataField.Vol = (uint8) ((FpSuperBankPtr->ControlDataField.Vol&~0x3F)|(TempModulation&0x3F));
#endif

      #if defined(LMX4180)
         // Only LMX4180 defined
         FpSuperBankPtr->RssiData.RegAdr = 0xA4;
      #endif

/* droped; disable scrambler selective for selected slot
      #if !defined(AVM_STUB) || defined(AVM_PRODTEST)
      if(TESTMODEFLAG)
      {
         // Disable scrambling
         FpSuperBankPtr->ControlDataField.Enc |= 0x08;
         FpSuperBankPtr->ControlDataField2.Enc |= 0x08;
      }
      #endif
*/
   }

   memset (TxSlotActive, 0, sizeof (TxSlotActive));

   /* init G.722 tx buffer with mute pattern */
   memset( &FpDectBmcDataRam( TxMuteBuffer), AUDIO_CODEC_G722_MUTE_PATTERN, 80);

}
   
uint8 SC_IFC_StartInboundBroadcastBearerChannel();

void InitBmc( dip_start_mode_t StartMode)
{
#if defined(SC14434) || defined(SC14480) || defined(SC14488) || defined (SC14441)
   BMC_CTRL_REG = 0;
   BMC_CTRL2_REG = 0xf0;
#endif

#if defined (BMC_REINIT_WORKAROUND)
   if (StartMode == DIP_START_MODE_START)
#else
   if (StartMode != DIP_START_MODE_STOP) 
#endif
   {
      // if StartMode == DIP_START_MODE_STOP, the BMC is going to be stopped, only make minimal initialization.
#if defined (SC14434)
      FREQ_TRIM_REG  = (uint16) ((1<<CL_SELECT_BIT) | 
        EepromReadByte((uint16) DEFAULT_FREQUENCY_ADDRESS));
#elif defined(SC14480) || defined (SC14488) || defined (SC14441)
      {
        unsigned short frequency;

        EepromRead (DEFAULT_FREQUENCY_ADDRESS, 2, (unsigned char *)&frequency);
        build_fp_SetClockFrequency (frequency >> 8, frequency & 0xff, 0, 1);
      }
#endif
   }

#if defined (BMC_REINIT_WORKAROUND)
   if (StartMode == DIP_START_MODE_START) {
#endif
     FpSlotSw_InitVariables();
#if defined (BMC_REINIT_WORKAROUND)
   }
#endif

#if !defined (BMC_REINIT_WORKAROUND)
   // Reset BMC, disable interrupt
   InitialControlBmc (StartMode); 
   // afterwards endless loop at 2 
#endif

   if ( StartMode == DIP_START_MODE_STOP) {
        // StartMode == DIP_START_MODE_STOP: stop, only make minimal initialization.
#ifdef ANALYZER_MODE_FEATURE
        uint8 instanceIndex;
#endif
#if defined (BMC_REINIT_WORKAROUND)
#ifndef ANALYZER_MODE_FEATURE
        CtrlTimRamPtr = 1;
        PutCtrlCommand( BR, 1);
        CtrlTimRamPtr = FP_SLOT_LOOP_BR;
        PutCtrlCommand( BR, 1);
        /* afterwards: endless loop at 1 */
#endif
#ifdef ANALYZER_MODE_FEATURE
        switch ( CsfStartMode)
        {
            case CSF_START_MODE_REPEATER :
            case CSF_START_MODE_ANALYZER :
        
                // DIP code platt platt
                CtrlTimRamPtr = 1;
                while ( CtrlTimRamPtr < 512)
                    PutCtrlCommand( BR_B0, 1);
  
#ifdef STUB_DEBUG_BUILD
                PRINTF( "REP/ANA DIP in idle loop PC: %x\n", DIP_PC_REG);
#endif // ifdef STUB_DEBUG_BUILD
                while ( DIP_PC_REG != 1)
                    ; // wait for DIP in idle on PC = 1
                 
                SC_MAC_Init();
                SC_BUILD_InitBMCControlSet();

                // Load DIP program
                
                // set jump to adpcm sync
                _PutMainProgramCommand( JMPF, SC_ADPCMSYNCSTART & 0xFF, SC_SequencerMainProgramStart);

                // synthesize main loop
                for ( instanceIndex = 0; instanceIndex < SC_BMC_NUMBER_OF_INSTANCE_SETS; instanceIndex++) 
                {
                    SC_BUILD_DisableEncryption( instanceIndex, 1);
                    SC_BUILD_BuildTxIdleSlotCombo( instanceIndex);
                    
                    SC_BUILD_DisableEncryption( instanceIndex, 0);
                    SC_BUILD_BuildRxSlotCombo( instanceIndex, 
                                               5, 
                                               BFIELD_TYPE_DUMMY_BEARER, 
                                               0, 
                                               SC_PART_TO_ACT_AS_FIXED, 
                                               SC_RECEIVE_MODE_AFIELD_STANDARD, 
                                               SC_RECEIVE_MODE_BFIELD_UNPROTECTED_FULL);
                }
      
                SC_BUILD_LoadBMCPrograms();

#ifdef SC_INTERNAL_RADIO_CALIBRATION
                // set the calibration data to analyzer program
                build_fp_SetModulationCalibrationData();
#endif // SC_INTERNAL_RADIO_CALIBRATION

                // let the DIP programm run...
                CtrlTimRamPtr = 1;
                PutCtrlCommand( WT, 1);

                // kick the inbound dummy bearer resolver
                SC_IFC_StartInboundBroadcastBearerChannel();

#ifdef undef        
                {
                    uint16 xxxCount  = 100;
                    uint32 yyyCount  = 600000;
                    uint16 lastDipPc = 0;

                    while ( xxxCount && --yyyCount)
                    {
                        uint16 currentDipPc = DIP_PC_REG;
                        
                        if ( currentDipPc != lastDipPc)
                        {
                            PRINTF( " d:%x", DIP_PC_REG);
                            if ( !( xxxCount % 20))
                                PRINTF( "\n");

                            lastDipPc = currentDipPc;
                            xxxCount--;
                        }
                    }
                }
#endif

                DisableInterrupt();
                {
                    uint8 i;

                    i = DIP_CTRL_REG;                               // clear dip register
                    if ( i) ;                                       // dummy to avoid warning
                }
                CLEAR_PENDING_DIP_INTERRUPT;
                SET_DIP_INT_PRIO( MAC_INTERRUPT_PRIORITY);
                EnableInterrupt();
                break;

            case CSF_START_MODE_OFF :
            default :
                // DIP code platt platt
                CtrlTimRamPtr = 1;
                while ( CtrlTimRamPtr < 512)
                    PutCtrlCommand( BR_B0, 1);

#ifdef STUB_DEBUG_BUILD
                PRINTF( "X DIP in idle loop PC: %x\n", DIP_PC_REG);
#endif // ifdef STUB_DEBUG_BUILD
                while ( DIP_PC_REG != 1)
                    ; // wait for DIP in idle on PC = 1
                 
#ifdef undef        
                {
                    uint16 xxxCount  = 100;
                    uint16 yyyCount  = 60000;
                    uint16 lastDipPc = 0;

                    while ( xxxCount && --yyyCount)
                    {
                        uint16 currentDipPc = DIP_PC_REG;
                        
                        if ( ( currentDipPc != lastDipPc) || ( currentDipPc == 1))
                        {
                            PRINTF( " d:%x", DIP_PC_REG);
                            if ( !( xxxCount % 20))
                                PRINTF( "\n");

                            lastDipPc = currentDipPc;
                            xxxCount--;
                        }
                    }
                }
#endif
                break;
        }        
#endif

#else
#if defined(SC14434)
      DIP_CTRL_REG |= 0x40;         /*--- prescaler enable ---*/

#endif
      /* endless loop at 2 */
      ExecuteBmcInitializationCode( 0, StopBMCprogram, StopBMCprogramEnd, 0);  

      /* afterwards: endless loop at 1 */
#endif

#if !defined (BMC_REINIT_WORKAROUND)
      SET_DIP_INT_PRIO( INTERRUPT_DISABLED);   /*--- Disable DIP interrupt ---*/

      BmcClearDipInt ();
#endif
   } else {
      SiTelRadioRegisterType *Ptr;
#if defined (BMC_REINIT_WORKAROUND)
      if (StartMode == DIP_START_MODE_START) {
        // Reset BMC, disable interrupt
        InitialControlBmc (StartMode); 
        // afterwards endless loop at 2 
#endif
        /* InitBmc kopiert die Radioregistertabelle in fuer den DIPCode fest programmierten */
        /* Shared RAM Speicherbereich (hardwareabhaengig, initial ggf. Bootloaderbereich). */
        /* Diese Kopie wird im Folgenden registerweise modifiziert und dann insgesamt gestartet */
        InitBmcDataRamForInit();
#if defined(SC14480) || defined(SC14488) || defined (SC14441)
        /* Pointer auf die Kopie der Radioregister holen (s.o.) */
        if ( ( Ptr = build_fp_FindRadioInitValue( ( SiTelRadioRegisterType *)BMCdataRamPtr->FpDectDataRam.RxDataBuffer4, 
                                                  sizeof( SC14488RadioRegister), 
                                                  0x29))) 
        {
          uint8 bModDev = EepromReadByte( BMC_MODULATION_ADDRESS);

          if (bModDev != 0xFF) {
            Ptr->Lmx[1] = (Ptr->Lmx[1] & ~0x3f) | (bModDev & 0x3f);
          }
          ModCalPllCtrl2Clk = Ptr->Lmx[1] & 0xc0;
          ModCalCurModIndex = Ptr->Lmx[1] & 0x3f;
          ModCalCurGaussGain = Ptr->Lmx[2];
        } else {
#ifdef STUB_DEBUG_BUILD
          PRINTF ("InitBmc, missing radio reg 0x29");
#endif // ifdef STUB_DEBUG_BUILD
        }
#endif
        /* Pointer auf die Kopie der Radioregister holen (s.o.) */
        if ((Ptr = build_fp_FindRadioInitValue (
#if defined (SC14434)
            (SiTelRadioRegisterType *)BMCdataRamPtr->FpDectDataRam.RxDataBuffer4, 
            sizeof(Lmx4180Register), 
#elif defined (SC14480) || defined (SC14488) || defined (SC14441)
            (SiTelRadioRegisterType *)BMCdataRamPtr->FpDectDataRam.RxDataBuffer4, 
            sizeof(SC14488RadioRegister), 
#else
#error InitBmc: Missing Radio Define
#endif
            0x9))) {
          radioPort2RegValue = (Ptr->Lmx[1] << 8) | Ptr->Lmx[2];
        } else {
#ifdef STUB_DEBUG_BUILD
          PRINTF ("InitBmc, missing radio reg 0x9");
#endif // ifdef STUB_DEBUG_BUILD
        }
#if defined (BMC_REINIT_WORKAROUND)
      }
#endif
#if defined (BMC_REINIT_WORKAROUND)
      if (StartMode == DIP_START_MODE_RESTART) {

#ifdef ANALYZER_MODE_FEATURE
        if ( CsfStartMode == CSF_START_MODE_FIXED_PART)
        {
            // reset DIP to PC = 1
            CtrlTimRamPtr = 1;
            while ( CtrlTimRamPtr < 512)
                PutCtrlCommand( BR_B0, 1);
            /* afterwards: endless loop at 1 */
            
#ifdef STUB_DEBUG_BUILD
            PRINTF( "FP DIP in idle loop PC: %x\n", DIP_PC_REG);
#endif // ifdef STUB_DEBUG_BUILD
            while ( DIP_PC_REG != 1)
                ; // wait for DIP in idle on PC = 1

#ifndef ANALYZER_MODE_FP_STRIPPED
            // Load BMC program
            PutCtrlProgram( 2, ( uint16)FP_MainProgramStart, ( uint16)( MainProgramEnd - FP_MainProgramStart));
            // program loaded and BMC running at loop at address 1
#endif // ifndef ANALYZER_MODE_FP_STRIPPED
            
            build_Fp_InitBmcDataRam();
#if defined(SC14488) || defined (SC14441)
            build_fp_SetModulationCalibrationData();
#endif
        }         
#endif

#ifndef ANALYZER_MODE_FP_STRIPPED
        CtrlTimRamPtr = FP_SLOT_LOOP_BR;
        PutCtrlCommand( BR, FP_SLOT_0);
        CtrlTimRamPtr = 1;
        PutCtrlCommand( WT,1);
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

      } else {
#endif
        ExecuteBmcInitializationCode( StartMode, InitBMCprogram, InitBMCprogramEnd, 50000);  // setup port and codec, loop at 1

#ifndef ANALYZER_MODE_FP_STRIPPED
        // Load BMC program
        PutCtrlProgram( 2, ( uint16)FP_MainProgramStart, ( uint16)( MainProgramEnd - FP_MainProgramStart));
        // program loaded and BMC running at loop at address 1
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

        build_Fp_InitBmcDataRam();
#if defined(SC14488) || defined (SC14441)
        build_fp_SetModulationCalibrationData();
#endif

#ifndef ANALYZER_MODE_FP_STRIPPED
        DisableInterrupt();
        CtrlTimRamPtr = 1;
        PutCtrlCommand( WT,1);
        EnableInterrupt();
#endif // ifndef ANALYZER_MODE_FP_STRIPPED

        //fpslotsw_LetRunBmcInterrupt();
        DisableInterrupt();
        {
          uint8 i;
          i = DIP_CTRL_REG;                               // clear dip register
          if(i)   ;                                       // dummy to avoid warning
        }
        CLEAR_PENDING_DIP_INTERRUPT;
        SET_DIP_INT_PRIO(MAC_INTERRUPT_PRIORITY);
        EnableInterrupt();

#if defined (BMC_REINIT_WORKAROUND)
      }
#endif
   }
}

void build_fp_StopBmc(void)
{
   InitBmc( DIP_START_MODE_STOP);
}

void build_fp_StartBmc( dip_start_mode_t StartMode)
{
   InitBmc( StartMode);
}

#if defined(SC14408) || defined(SC14428) || defined (PROTOCOL_RF_POWER_CONTROL)
void build_fp_SetPowerLevel(uint8 bPowerLevel)
{
   #if defined(SC14408) || defined(SC14428)
      DAC_REG = bPowerLevel;   // Not implemented in 430 and 438
   #endif

#ifdef PROTOCOL_RF_POWER_CONTROL
      {
         uint8 i;

         bMaxPowerLevel = bPowerLevel;
         for(i=0; i<MAX_SLOT_INDEX; i++)
         {
            bCurrentPowerLevel[i] = bPowerLevel;
         }
      }
#endif
}
#endif

#ifdef PROTOCOL_RF_POWER_CONTROL
static void build_fp_SetPowerLevelDriver(uint8 bPowerLevel)
{
   DAC_REG = bPowerLevel;
}
#endif

static void build_fp_PatchTxLongSlot (FpSuperBankType *SuperBank, uint8 SlotIndex, uint16 Adr, uint8 Sync)
{
  /* HINT: CtrlTimRamPtr must be initialized */
  PutCtrlCommand (BK_C, (uint8)((Adr & 0xff00) >> BMCBANKSHIFT));
  PutCtrlCommand (B_BT, (uint8)(Adr & 0xff));
  if (Sync) {
    PutCtrlCommand (JMPF, (uint8) TX_LONG_SLOT_SYNC);
  } else {
    PutCtrlCommand (JMP, (uint8) TX_LONG_SLOT);
  }
  CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_AFTER_WORK;
  PutCtrlCommand (BK_C, BK_C_SuperBankarray[SlotIndex]);
  PutCtrlCommand (JMP, (uint8)WRITE_TX_STATUS);
  // Setup slot length
  build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_TX, 1, SlotIndex);
  /*--- PRINTF ("build_fp_PatchLongSlot: [%*B]", 2, (uint8 *)&Adr); ---*/
}

static void build_fp_PatchTxContFullSlot( FpSuperBankType *SuperBank, uint8 SlotIndex, uint8 Sync)
{
  /* HINT: CtrlTimRamPtr must be initialized */
#if defined(SC14480) || defined(SC14488) || defined (SC14441)
  if (Sync) {
    PutCtrlCommand (JMPF, (uint8) TX_FULL_SLOT_SYNC);
  } else {
#endif
    PutCtrlCommand (JMP, (uint8) TX_FULL_SLOT);
#if defined(SC14480) || defined(SC14488) || defined (SC14441)
  }
#endif

  CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_AFTER_WORK;
  PutCtrlCommand (BK_C, BK_C_SuperBankarray[SlotIndex]);
  PutCtrlCommand (JMP, (uint8) WRITE_TX_STATUS);
  
  build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_TX, 0, SlotIndex);
}

static void build_fp_PatchTxContFullData38Slot( FpSuperBankType *SuperBank, uint8 SlotIndex)
{
  /* HINT: CtrlTimRamPtr must be initialized */
  PutCtrlCommand( JMPF, ( uint8)NIC_AND_TX_FULL_SLOT);
  
  CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_AFTER_WORK;
  PutCtrlCommand( BK_C, BK_C_SuperBankarray[SlotIndex]);
  PutCtrlCommand( JMP, ( uint8)WRITE_TX_STATUS);
  
  build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_TX, 0, SlotIndex);
}

static void build_fp_PatchTxDummyBearerSlot (FpSuperBankType *SuperBank, uint8 SlotIndex)
{
  PutCtrlCommand(WT, 10);
  PutCtrlCommand(D_RST, 0);
  PutCtrlCommand(B_RST, 0);
#ifdef SIMUL_LONG_TX
  PutCtrlCommand(JMP, WAIT_675);
#else
  PutCtrlCommand(JMP, WAIT_FRAMESYNC);
#endif

  CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_AFTER_WORK;
  PutCtrlCommand(WT, 1);
  PutCtrlCommand(JMP, WAIT_FRAMESYNC);
  build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_DUMMY, 0, SlotIndex);
}

static void build_fp_PatchTxMuteFullSlot (FpSuperBankType *SuperBank, uint8 SlotIndex)
{
  /* HINT: CtrlTimRamPtr must be initialized */
  PutCtrlCommand(BK_C,   0x00);
  PutCtrlCommand(B_BTFM, 0x00);
  build_fp_PatchTxContFullSlot (SuperBank, SlotIndex, 0);
}

static void build_fp_PatchRxMuteLongSlot (FpSuperBankType *SuperBank, uint8 SlotIndex)
{
  // Always receive in a fixed buffer.
  PutCtrlCommand( BK_C, ( uint8)( ( FP_DECT_RX_MUTE_BUFFER_OFS & 0xff00) >> BMCBANKSHIFT));
  PutCtrlCommand( B_BR, ( uint8)( FP_DECT_RX_MUTE_BUFFER_OFS & 0xff));
  PutCtrlCommand( JMP,  RX_LONG_SLOT);
#ifdef BUILD_FULL_SLOT_SYNTH
  PutCtrlCommand( BK_C, ( uint8)BK_C_SuperBankarray[SlotIndex]);
#endif
#ifndef BUILD_FULL_SLOT_SYNTH
  CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_STATUS;
#endif
  PutCtrlCommand(JMP, READ_LONG_RX_STATUS);
   
  // Setup slot length
  build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_RX, 1, SlotIndex);
}

static void build_fp_PatchRxMuteFullSlot (FpSuperBankType *SuperBank, 
    uint8 SlotIndex)
{
  PutCtrlCommand( BK_C,   ( uint8)( ( FP_DECT_RX_MUTE_BUFFER_OFS & 0xFF00) >> BMCBANKSHIFT));
  PutCtrlCommand( B_BRFU, ( uint8)( FP_DECT_RX_MUTE_BUFFER_OFS & 0x00FF));
  PutCtrlCommand( JMP,    WAIT_325);
#ifdef BUILD_FULL_SLOT_SYNTH
  PutCtrlCommand( BK_C,   ( uint8)BK_C_SuperBankarray[SlotIndex]);
#endif
#ifndef BUILD_FULL_SLOT_SYNTH
  CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_STATUS;
#endif
  PutCtrlCommand(JMP, READ_FULL_RX_STATUS);

  // Setup slot length
  build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_RX, 0, SlotIndex);
}

void build_fp_PatchRxSAField( uint8 slotNumber, uint8 receiveMode)
{
    uint8 slotIndex = GET_INDEX_FROM_SLOT( ( ( slotNumber >= 12) ? ( slotNumber - 12) : slotNumber));

    CtrlTimRamPtr = RxSlotAddress[slotIndex] + RX_SLOT_OFFSET_SA_FIELD;
    switch ( receiveMode)
    {
        case RECEIVE_MODE_STANDARD :
            PutCtrlCommand( JMP, ( uint8)RX_SA_FIELD);
            break;

        case RECEIVE_MODE_LOCK_NEW :
            PutCtrlCommand( JMPF, RX_SA_FIELD_LOCK_NEW & 0xFF);
            break;
    }
}

void build_fp_PatchSlotLoopBranch( uint8 slotLoopBranchMode)
{
    CtrlTimRamPtr = FP_SLOT_LOOP_BR;
    switch ( slotLoopBranchMode)
    {
        case SLOT_LOOP_BRANCH_MODE_STANDARD :
            PutCtrlCommand( BR, ( uint8)FP_SLOT_0);
            break;

        case SLOT_LOOP_BRANCH_MODE_ADPCM_SYNC_START :
            PutCtrlCommand( BR, ( uint8)JMPF_ADPCMSYNCSTART);
            break;
    }
}

#ifndef undef
void build_fp_print_slots (void)
{
  unsigned int i;
  FpSuperBankType *SuperBankPtr = &FpDectBmcDataRam (SlotBank[0]);

  for (i=0; i<6; i++, SuperBankPtr++) {
   PRINTF ("%u: state: 0x%x, Tx: %x, %x,  Rx: %x, %x\n",
     i,
     fp_xbc_XbcState[i],
     SuperBankPtr->bTxSlotLength[1],
     SuperBankPtr->bTxSlotLength[2],
     SuperBankPtr->bRxSlotLength[1],
     SuperBankPtr->bRxSlotLength[2]);
  }
}
#endif

void build_fp_clear_tx_traffic_slot( void)
{
  PutCtrlCommand(WT,  1);
  PutCtrlCommand(WT,  1);
  PutCtrlCommand(WT,  1);
  PutCtrlCommand(WT,  1);
  PutCtrlCommand(WT,  1);
#ifdef SIMUL_LONG_TX
  PutCtrlCommand(JMP, WAIT_778);
#else
  PutCtrlCommand(JMP, WAIT_FRAMESYNC);
#endif
}
   
void build_fp_BuildFullTxSlot (uint8 SlotPointer, uint8 bFrequency, uint8 Bfield)
{
   uint8 SlotIndex = GET_INDEX_FROM_SLOT(SlotPointer);

   build_fp_SetFrequency (bFrequency, FREQ_TX);

   CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_SET_BK;
   if ( Bfield & BFIELD_UNMODULATED_CARRIER) {
      build_fp_clear_tx_traffic_slot();
      if (Bfield & BFIELD_DUMMY_BEARER) {
         build_fp_SetSlotLengthCfg (FpSuperBankPtr, SLOT_MODE_DUMMY, 0, SlotIndex);
      } else {
         if (Bfield & BFIELD_SLOT_LONG) {
            build_fp_SetSlotLengthCfg (FpSuperBankPtr, SLOT_MODE_TX, 1, SlotIndex);
         } else {
            build_fp_SetSlotLengthCfg (FpSuperBankPtr, SLOT_MODE_TX, 0, SlotIndex);
         }
      }
   } else {
      PutCtrlCommand(BK_C,   (uint8) BK_C_SuperBankarray[SlotIndex]);
      PutCtrlCommand(JMP,    (uint8) TX_SA_FIELD);

      if (Bfield & BFIELD_DUMMY_BEARER) {
         build_fp_PatchTxDummyBearerSlot (FpSuperBankPtr, SlotIndex);
      } else {
         if (Bfield & BFIELD_SLOT_LONG) {
            PutCtrlCommand(WT, 1);
            build_fp_PatchTxLongSlot (FpSuperBankPtr, SlotIndex, bDataTxAddress[0], 0);
         } else {
            PutCtrlCommand(WT, 1);
            build_fp_PatchTxMuteFullSlot (FpSuperBankPtr, SlotIndex);
         }
      }
   }

   build_fp_SetExtWireRadioData( FpSuperBankPtr, 0x09, radioPort2RegValue);
   
   TxSlotActive[SlotIndex] = 1;

   CtrlTimRamPtr = TxPrepSlotAddress[SlotIndex];
   PutCtrlCommand (BK_C, BK_C_SuperBankarray[SlotIndex]);
   PutCtrlCommand (JMPF, ( uint8)(TX_SYNT_EXT & 0x00ff));

   if (Bfield & BFIELD_ENC_OFF) {
     FpSuperBankPtr->ControlDataField.Enc |= ENC_OFF;
     FpSuperBankPtr->ControlDataField2.Enc |= ENC_OFF;
   }

   #ifdef PROTOCOL_RF_POWER_CONTROL
      // Go to full power
      build_fp_IncreaseRfPower(SlotPointer, 0xff);
   #endif
}

void build_fp_BuildFullRxSlot(uint8 SlotPointer, uint8 bFrequency, uint8 Bfield)
{
   uint8 SlotIndex = GET_INDEX_FROM_SLOT (SlotPointer-12);

   /* special handling for pcm 0 */
#ifdef ADPCM0_MUTE
   if (!(AudioConnectMode[SlotIndex] & AUDIO_BUFFER_WIDEBAND)) {
      build_fp_CurrentBmcVolumeLevel = build_fp_NorminalVolumeLevel;
      CtrlTimRamPtr = A_RCV_COMMAND;
      PutCtrlCommand( VolumenLevelTable[build_fp_CurrentBmcVolumeLevel], 0);
   }
#endif

#ifdef BUILD_FULL_SLOT_SYNTH
    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_SET_BK;
    PutCtrlCommand( BK_C,   ( uint8)BK_C_SuperBankarray[SlotIndex]);
    PutCtrlCommand( JMP,    ( uint8)RX_SA_FIELD);
    PutCtrlCommand( LD_PTR, ( ( ( SlotIndex + 1) << 1) | DIP_INT_VECTOR_MASK_RX));
#endif
#ifndef BUILD_FULL_SLOT_SYNTH
    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_AUDIO;
#endif
    if (Bfield & BFIELD_SLOT_LONG) {
       build_fp_PatchRxMuteLongSlot (FpSuperBankPtr, SlotIndex);
    } else {
       build_fp_PatchRxMuteFullSlot (FpSuperBankPtr, SlotIndex);
    }

    build_fp_SetFrequency (bFrequency, FREQ_RX);

#ifdef BUILD_FULL_SLOT_SYNTH
    CtrlTimRamPtr = RxPrepSlotAddress[SlotIndex];
    PutCtrlCommand( BK_C,   BK_C_SuperBankarray[SlotIndex]);
    PutCtrlCommand( JMPF,   ( uint8)( RX_SYNT & 0x00ff));
    
    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_AFTER_WORK;
    PutCtrlCommand( BK_C,   ( uint8)BK_C_SuperBankarray[SlotIndex]);
    PutCtrlCommand( JMP,    READ_RX_RSSI);
#endif
}

void build_fp_SetAntenna(uint8 bSlot, uint8 Antenna)
{
#if defined(AVM_PRODTEST)
   if (DIVERSITY_MODE) {   /* Produktionstest ueberschreibt */
      if (DIVERSITY_MODE == 1) {
          Antenna = 0;
      } else if (DIVERSITY_MODE == 2) {
          Antenna = 1;
      } else if (DIVERSITY_MODE == 5) {
          Antenna = 2;
      }
   }
#endif
#ifdef LOG_MAC_BMC_STATUS
   if(Antenna == 0) {
      ANTENNA_SELECT = 0;
   } else {
      ANTENNA_SELECT = 1;
   }
#endif

   if(bSlot < 12) {
      // Tx slot.
      if(TxSlotActive[GET_INDEX_FROM_SLOT(bSlot)]) {
         if (Antenna == 2) {
            LMX4180_USE_TX_NO_ANTENNA;
         } else if (Antenna) {
            LMX4180_USE_TX_ANTENNA_2;
         } else {
            LMX4180_USE_TX_ANTENNA_1;
         }
      }
   } else {
      // Rx slot
      if (Antenna == 2) {
         LMX4180_USE_RX_NO_ANTENNA;
      } else if(Antenna) {
         LMX4180_USE_RX_ANTENNA_2;
      } else {
         LMX4180_USE_RX_ANTENNA_1;
      }
   }
}

#ifdef PROTOCOL_PREAMBLE_DIVERSITY
void build_fp_EnablePreambleDiversity(uint8 bSlotPair)
{
    // Set the Rx receive program to preamble diversity.
    LMX4180_USE_FAD;
}


uint8 build_fp_GetAntenna(void)
{
   return 0;
}


void build_fp_RunPreambleDiversity(uint8 bSlotPair)
{
   uint8 ant;

#if defined(SC14434)
   ant = FpSuperBankPtr->RssiData.RxHalf[0] >> 7;
#elif defined(SC14480) || defined(SC14488) || defined (SC14441)
   ant = FpSuperBankPtr->RssiData.RxHalf[0] >> 6;
#endif
   ant &= 1;

#ifdef undef
   static uint8 TestCnt2;

   if (ant) {
      ant2++;
   } else {
      ant1++;
   }
   if (!(TestCnt2++ & 0x3f)) {
     PRINTF ("SetAnt: %u, %u\n",
       ant1, ant2);
   }
#endif
   build_fp_SetAntenna(bSlotPair, ant);
   // Set the Rx receive program to preamble diversity.
   LMX4180_USE_FAD;
}
#endif

void build_fp_BuildIdleTxSlot(uint8 SlotPointer)
{
   if (SlotPointer < 12) {
      uint8 SlotIndex = GET_INDEX_FROM_SLOT (SlotPointer);

      CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_SET_BK;
      build_fp_clear_tx_traffic_slot();

      CtrlTimRamPtr = TxPrepSlotAddress[SlotIndex];
      PutCtrlCommand(WT,  1);
      PutCtrlCommand(WT,  1);

      CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_AFTER_WORK;
      PutCtrlCommand(WT,  1);
      PutCtrlCommand(JMP, WAIT_FRAMESYNC);

      FpSuperBankPtr->ControlDataField.Enc |= ENC_OFF;
      FpSuperBankPtr->ControlDataField2.Enc |= ENC_OFF;

      TxSlotActive[SlotIndex] = 0;
   }
}

#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
void build_fp_BuildIdleRxSlot( uint8 SlotPointer, uint8 uWireAddress0, uint16 uWireData0, uint8 uWireAddress1, uint16 uWireData1)
{
    uint8 SlotIndex = GET_INDEX_FROM_SLOT( SlotPointer - 12);

    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_SET_BK;
    PutCtrlCommand( WT,  1);
    PutCtrlCommand( WT,  1);
    PutCtrlCommand( WT,  1);
    if ( uWireAddress0 || uWireAddress1)
    {
        // use TX_SYNT uWire sequence to wire 2 registers to radio
        FpDectBmcDataRam( SlotBank[SlotIndex]).bTxSlotLength[0] = uWireAddress0;
        FpDectBmcDataRam( SlotBank[SlotIndex]).bTxSlotLength[1] = uWireData0 >> 8;
        FpDectBmcDataRam( SlotBank[SlotIndex]).bTxSlotLength[2] = uWireData0;
        FpDectBmcDataRam( SlotBank[SlotIndex]).bTxFreqArr[0] = uWireAddress1;
        FpDectBmcDataRam( SlotBank[SlotIndex]).bTxFreqArr[1] = uWireData1 >> 8;
        FpDectBmcDataRam( SlotBank[SlotIndex]).bTxFreqArr[2] = uWireData1;
        
        PutCtrlCommand( BK_C, ( uint8)BK_C_SuperBankarray[SlotIndex]);
        PutCtrlCommand( JMPF, ( uint8)( TX_SYNT & 0x00FF));
    }
    else
    {
        PutCtrlCommand( WT, 1);
        PutCtrlCommand( WT, 1);
    }
    PutCtrlCommand( LD_PTR, ( ( ( SlotIndex + 1) << 1) | DIP_INT_VECTOR_MASK_RX));
    PutCtrlCommand( U_VINT, 0xFF);

    PutCtrlCommand( JMP, WAIT_FRAMESYNC);

    CtrlTimRamPtr = RxPrepSlotAddress[SlotIndex];
    PutCtrlCommand( WT,  1);
    PutCtrlCommand( WT,  1);
    
    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_AFTER_WORK;
    PutCtrlCommand( WT,  1);
    PutCtrlCommand( JMP, WAIT_FRAMESYNC);

/* basic structure of rx work slot for reference purpose
    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_SET_BK;
    PutCtrlCommand( BK_C,   ( uint8)BK_C_SuperBankarray[SlotIndex]);
    PutCtrlCommand( JMP,    ( uint8)RX_SA_FIELD);
    PutCtrlCommand( LD_PTR, ( ( ( SlotIndex + 1) << 1) | DIP_INT_VECTOR_MASK_RX));

    PutCtrlCommand( BK_C,   ( uint8)( INT_SPEECHBUFFER0_OFS >> BMCBANKSHIFT));
    PutCtrlCommand( B_BRFU, ( uint8)( INT_SPEECHBUFFER0_OFS & 0x00ff));
    PutCtrlCommand( JMP,    WAIT_325);
    PutCtrlCommand( BK_C,   ( uint8)BK_C_SuperBankarray[SlotIndex]);

    PutCtrlCommand( JMP,    READ_FULL_RX_STATUS);

    // Setup slot length
    build_fp_SetSlotLengthCfg( &FpDectBmcDataRam( SlotBank[SlotIndex]), SLOT_MODE_RX, 0, SlotIndex);

    CtrlTimRamPtr = RxPrepSlotAddress[SlotIndex];
    PutCtrlCommand( BK_C,   BK_C_SuperBankarray[SlotIndex]);
    PutCtrlCommand( JMPF,   ( uint8)( RX_SYNT & 0x00ff));
    
    CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_AFTER_WORK;
    PutCtrlCommand( BK_C,   ( uint8)BK_C_SuperBankarray[SlotIndex]);
    PutCtrlCommand( JMP,    READ_RX_RSSI);
*/
}
#endif

#ifdef USA_DECT
void build_fp_BuildRssiScanSlot_SetAnt(uint8 SlotPointer, uint8 bAnt)
{
   // The argument "bAnt" is interpreted differently in this function than in 
   // other places, e.g. build_fp_SetAntenna. This simply causes the antennas 
   // to be switched in TX rssi scan slots which is no problem since we measure
   // once on each antenna.
   #if defined(LMX4180)
   // Only LMX4180 defined
      if(bAnt == 0)
      {
        LMX4180_USE_TX_ANTENNA_1;
      }
      else
      {
        LMX4180_USE_TX_ANTENNA_2;
      }
   #endif
}
#endif

/* RSSI fuer die Auswahl eines geeigneten DummyBearers messen */
void build_fp_BuildRssiScanSlot(uint8 SlotPointer, uint8 bFrequency)
{
   uint8 SlotIndex = GET_INDEX_FROM_SLOT(SlotPointer);

  /*--- PRINTF ("RssiScanSlot, slot %u, freq %u\n", ---*/ 
    /*--- SlotPointer, bFrequency); ---*/ /* testing!!! */

   // Tx slot.
   CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_SET_BK;

   build_fp_clear_tx_traffic_slot();

   CtrlTimRamPtr = TxPrepSlotAddress[SlotIndex];
   PutCtrlCommand(BK_C, BK_C_SuperBankarray[SlotIndex]);
   PutCtrlCommand(JMPF, (uint8) (RX_SYNT_TX_RSSI&0x00ff));

   CtrlTimRamPtr = TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_AFTER_WORK;
   PutCtrlCommand(BK_C, BK_C_SuperBankarray[SlotIndex]);
   PutCtrlCommand(JMPF, (uint8) (RSSI_SCAN_FULL_SLOT&0xff));   

   TxSlotActive[SlotIndex] = 0;
   // Set the frequency. Remark, Rx freq copied to the bTxFreqArr, because bRxFreqArr
   // used for second half slot.
   build_fp_SetFrequency (bFrequency, FREQ_RX_IN_TX_SYNTH);
   build_fp_SetSlotLengthCfg (FpSuperBankPtr, SLOT_MODE_TX_RSSI, 0, SlotIndex);
}

void build_fp_handle_dsp_sync (uint8 SlotIndex)
{
    dsp_conn_buf_tx_ready( FpSlotData[SlotIndex].pcmSlotNumber, 0);
//    dsp_conn_buf_tx_ready( AudioConnectMode[SlotIndex] & AUDIO_BUFFER_PCM_MASK, 0);

  /* DIP TX Sync Int abschalten */
  _PutMainProgramCommand (WT, 1, 
    (uint16) (TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_DSP_INT));
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
  if (AudioConnectMode[SlotIndex] & AUDIO_BUFFER_WIDEBAND) {
#endif
    _PutMainProgramCommand (JMP, (uint8) TX_LONG_SLOT, 
      (uint16) (TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_WORK));
#if defined(SC14480) || defined(SC14488) || defined(SC14441)
  } else {
    _PutMainProgramCommand (JMP, (uint8) TX_FULL_SLOT, 
      (uint16) (TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_WORK));
  }
#endif
}

#ifdef HOST_XCRC_HANDLING
void build_fp_init_xcrc (void)
{
  /* do this init after FPGA has loaded (needs SPI pins also) */
  /* early init has caused problems to 7270v1/v2 */
#if defined(SC14434)
  /* RxVoiceFrame Fehlersignal an Host (Bit 6) */
  P0_DIR_REG |= 0x00E0;
#elif defined(SC14488)
  /* RxVoiceFrame Fehlersignal an Host */
  P0_MODE_REG_bit.P0_5_MODE  = 0;
  P0_DIR_REG_bit.Px_5_DIR    = 3;
  P0_MODE_REG_bit.P0_6_MODE  = 0;
  P0_DIR_REG_bit.Px_6_DIR    = 3;
  P0_MODE_REG_bit.P0_7_MODE  = 0;
  P0_DIR_REG_bit.Px_7_DIR    = 3;
#endif
}

void build_fp_signal_xcrc (uint8 pcm_slot, uint8 is_crc_error)
{
  if (pcm_slot == 1) {
    if (is_crc_error) {
#if defined(SC14434)
      P0_SET_OUTPUT_DATA_REG |= 0x0040;
#elif defined(SC14488)
      P0_SET_DATA_REG_bit.Px_6_SET = 1;
#endif
    } else {
#if defined(SC14434)
      P0_RESET_OUTPUT_DATA_REG |= 0x0040;
#elif defined(SC14488)
      P0_RESET_DATA_REG_bit.Px_6_RESET = 1;
#endif
    }
  } else if (pcm_slot == 2) {
    if (is_crc_error) {
#if defined(SC14434)
      P0_SET_OUTPUT_DATA_REG |= 0x0080;
#elif defined(SC14488)
      P0_SET_DATA_REG_bit.Px_7_SET = 1;
#endif
    } else {
#if defined(SC14434)
      P0_RESET_OUTPUT_DATA_REG |= 0x0080;
#elif defined(SC14488)
      P0_RESET_DATA_REG_bit.Px_7_RESET = 1;
#endif
    }
  } else if (pcm_slot == 3) {
    if (is_crc_error) {
#if defined(SC14434)
      P0_SET_OUTPUT_DATA_REG |= 0x0020;
#elif defined(SC14488)
      P0_SET_DATA_REG_bit.Px_5_SET = 1;
#endif
    } else {
#if defined(SC14434)
      P0_RESET_OUTPUT_DATA_REG |= 0x0020;
#elif defined(SC14488)
      P0_RESET_DATA_REG_bit.Px_5_RESET = 1;
#endif
    }
  }
}
#endif

// excluded since triggering of RX-Phase
void build_fp_handle_voice_CRC (uint8 slot)
{
  uint8 slot_index = GET_INDEX_FROM_SLOT(slot);
  uint8 rx_audio = FpSlotData[slot_index].rxPayloadBuffer;
  uint8 pcm_slot = FpSlotData[slot_index].pcmSlotNumber;

  // FpSuperBankPtr = &FpDectBmcDataRam(SlotBank[slot_index]);
  if (fp_xbc_XbcState[slot_index] == xbc_state_TBC) {
    uint8 sync_count = FpSlotData[slot_index].SyncCount;
    uint8 crcresult = FpDectBmcDataRam(SlotBank[slot_index]).ReceiveData.crcresult;

    if (crcresult & SYNCMASK) {
      if (sync_count < XBC_SYNC_MIN_LEVEL) { /* ein einzelner (falscher) Sync soll nicht gleich unmuten */
        sync_count++;
      }
    } else {
      sync_count = 0;
      crcresult &= ~XCRCMASK;   /* wenn SYNC err dann XCRC err */
    }
    FpSlotData[slot_index].SyncCount = sync_count;
    if (!( FpSlotData[slot_index].bFlags & ( XBC_FLAGS_BFIELD_PROTECTED_DATA_UOTA_RUNNING 
                                           | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_TX 
                                           | XBC_FLAGS_BFIELD_PROTECTED_DATA_DLC_RUNNING_RX)) &&
        !( rx_audio & AUDIO_BUFFER_DATA_TYPE_MASK)) {
      if (sync_count < XBC_SYNC_MIN_LEVEL) {
        build_fp_MuteRxBuffer (rx_audio, pcm_slot);
      }
#ifdef HOST_XCRC_HANDLING
      if (crcresult & XCRCMASK) {
        /* kein XCRC (oder SYNC) Fehler */
        build_fp_signal_xcrc (pcm_slot, 0);
      } else {
        /* Host unterrichten */
        build_fp_signal_xcrc (pcm_slot, 1);       /* Host Problem zeigen */
      }
#endif
    }
  }
}

void build_fp_ConnectTxAudio( uint8 SlotPointer, uint8 Wideband, uint8 bTxBuffer)
{
  FpSuperBankType *SuperBank;
  uint8 SlotIndex = GET_INDEX_FROM_SLOT(SlotPointer);

  SuperBank = &FpDectBmcDataRam(SlotBank[SlotIndex]);
  CtrlTimRamPtr = (uint16) (TxSlotAddress[SlotIndex] + TX_SLOT_OFFSET_DSP_INT);
  AudioConnectMode[SlotIndex] = bTxBuffer;

//  PRINTF ("ConnectTxAudio, slot %u, wide %u, mode %x, addr %x\n", SlotPointer, Wideband, bTxBuffer, bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK]);

  if ( ( bTxBuffer & ( AUDIO_BUFFER_WIDEBAND | AUDIO_BUFFER_MUTE)) == AUDIO_BUFFER_WIDEBAND) {
    if ( Wideband) {
      if ( bTxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) {
        PutCtrlCommand( WT, 1);
        build_fp_PatchTxLongSlot( SuperBank, SlotIndex, bDataTxAddress[bTxBuffer & AUDIO_BUFFER_PCM_MASK], 0);
      } else {
        PutCtrlCommand( LD_PTR, ( SlotIndex + 1) << 1);
        build_fp_PatchTxLongSlot( SuperBank, SlotIndex, bDataTxAddress[bTxBuffer & AUDIO_BUFFER_PCM_MASK], 1);
      }
    } else {
      PutCtrlCommand(WT, 1);
      /* full slots: Ruhe senden */
      build_fp_PatchTxMuteFullSlot (SuperBank, SlotIndex);
    }
  } else if (Wideband) {
    PutCtrlCommand(WT, 1); /* no tx int */
    build_fp_PatchTxLongSlot (SuperBank, SlotIndex, bDataTxAddress[0], 0);
#if !defined(AVM_PRODTEST)
  } else if ( bTxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) {
    // PRINTF( "ConnectTxAudio Data\n"); 
    
    // TX int for DPS synch off
    PutCtrlCommand( WT, 1);

    // use same RAM for protected data, as store and foreward from DSP
//    PutCtrlCommand( BK_C, ( uint8)( ( PcmToDoubleSlotBufferTable[bTxBuffer & AUDIO_BUFFER_PCM_MASK] & 0xFF00) >> BMCBANKSHIFT));
//    PutCtrlCommand( B_BTFP, ( uint8)( PcmToDoubleSlotBufferTable[bTxBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
    PutCtrlCommand( BK_C, ( uint8)( ( bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK] & 0xFF00) >> BMCBANKSHIFT));
    
    // finalize TX slot
    if ( ( bTxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) == AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA) {
        PutCtrlCommand (B_BTFU, ( uint8)( bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK] & 0x00FF));
        build_fp_PatchTxContFullSlot (SuperBank, SlotIndex, 0);
    } else {
        PutCtrlCommand (B_BTFP, ( uint8)( bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK] & 0x00FF));
        if ( ( bTxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) == AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38)
            build_fp_PatchTxContFullData38Slot( SuperBank, SlotIndex);
        else
            build_fp_PatchTxContFullSlot (SuperBank, SlotIndex, 0); // AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_4x8
    }
#endif
  } else if (bTxBuffer & AUDIO_BUFFER_MUTE) { /* idle */
    PutCtrlCommand(WT, 1);
    build_fp_PatchTxMuteFullSlot (SuperBank, SlotIndex);
  } else {
#if defined(SC14434)
    PutCtrlCommand( WT, 1);
    PutCtrlCommand( A_TX, FpSlotData[SlotIndex].pcmSlotNumber);
    // PutCtrlCommand( A_TX, ( uint16)( bTxBuffer & AUDIO_BUFFER_PCM_MASK));
    PutCtrlCommand( B_BTFU, ( uint16)0xfc);
    build_fp_PatchTxContFullSlot (SuperBank, SlotIndex, 0);
#elif defined(SC14488) || defined(SC14441)
    PutCtrlCommand( LD_PTR, (SlotIndex + 1) << 1);
    PutCtrlCommand( BK_C, ( uint8)( ( bDataTxAddress[bTxBuffer & AUDIO_BUFFER_PCM_MASK] & 0xFF00) >> BMCBANKSHIFT));
    PutCtrlCommand( B_BTFU, ( uint8)( bDataTxAddress[bTxBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
    build_fp_PatchTxContFullSlot (SuperBank, SlotIndex, 1);
#else
#error "build_fp_ConnectTxAudio, missing define"
#endif
  }
}

void build_fp_ConnectRxAudio(uint8 SlotPointer, uint8 Wideband, uint8 bRxBuffer)
{
  FpSuperBankType *SuperBank;
  uint8 SlotIndex = GET_INDEX_FROM_SLOT (SlotPointer);

  AudioConnectMode[SlotIndex] = bRxBuffer;

//  PRINTF ("ConnectRxAudio, slot %u, wide %u, mode %x, addr %x\n", SlotPointer, Wideband, bRxBuffer, bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK]);

  SuperBank = &FpDectBmcDataRam (SlotBank[SlotIndex]);
  if ((bRxBuffer & (AUDIO_BUFFER_WIDEBAND | AUDIO_BUFFER_MUTE)) == 
      AUDIO_BUFFER_WIDEBAND) {
    if (Wideband) {
      CtrlTimRamPtr = (uint16) (RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_AUDIO);
      PutCtrlCommand( BK_C, ( uint8)( ( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0xff00) >> BMCBANKSHIFT));
      PutCtrlCommand( B_BR, ( uint8)( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0xff));
      PutCtrlCommand(JMP, RX_LONG_SLOT);
      CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_STATUS;
      PutCtrlCommand(JMP, READ_LONG_RX_STATUS);
      build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_RX, 1, SlotIndex);
    }
  } else {
    CtrlTimRamPtr = (uint16) (RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_AUDIO);
    if (Wideband) {
      build_fp_PatchRxMuteLongSlot (SuperBank, SlotIndex);
#if !defined(AVM_PRODTEST)
    } else if ( bRxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) {
//        PRINTF( "ConnectRxAudio Data\n"); 
     
      // set protected data receive process to RAM (the same RAM, as used for the transfer to DSP in case of long slot HD)     
//      PutCtrlCommand( BK_C, ( uint8)( ( PcmToDoubleSlotBufferTable[( bRxBuffer & AUDIO_BUFFER_PCM_MASK) + 4] & 0xFF00) >> BMCBANKSHIFT));
//      PutCtrlCommand( B_BRFP, ( uint8)( PcmToDoubleSlotBufferTable[( bRxBuffer & AUDIO_BUFFER_PCM_MASK) + 4] & 0x00FF));
      PutCtrlCommand( BK_C, ( uint8)( ( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0xFF00) >> BMCBANKSHIFT));
      
      if ( ( bRxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) == AUDIO_BUFFER_DATA_TYPE_UNPROTECTED_DATA) {
          PutCtrlCommand( B_BRFU, ( uint8)( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
          PutCtrlCommand( JMP, WAIT_325);
      } else {
          PutCtrlCommand( B_BRFP, ( uint8)( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
          if ( ( bRxBuffer & AUDIO_BUFFER_DATA_TYPE_MASK) == AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_38)
              PutCtrlCommand( JMPF, NIC_AND_WAIT_324);
          else    
              PutCtrlCommand( JMP, WAIT_325); // AUDIO_BUFFER_DATA_TYPE_PROTECTED_DATA_4x8
      }
      // finalize RX slot by reading state
      CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_STATUS;
      PutCtrlCommand( JMP, READ_FULL_RX_STATUS);

      build_fp_SetSlotLengthCfg( SuperBank, SLOT_MODE_RX, 0, SlotIndex);
#endif
    } else if (bRxBuffer & AUDIO_BUFFER_MUTE) {
      build_fp_PatchRxMuteFullSlot (SuperBank, SlotIndex);
    } else {

#if defined (SC14434)
      PutCtrlCommand( A_RX, FpSlotData[SlotIndex].pcmSlotNumber);
      // PutCtrlCommand( A_RX, ( uint16)( bRxBuffer & AUDIO_BUFFER_PCM_MASK));
      PutCtrlCommand( B_BRFU, ( uint16)0xfc);
#elif defined (SC14488) || defined(SC14441)
      PutCtrlCommand( BK_C, ( uint8)( ( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0xFF00) >> BMCBANKSHIFT));
      PutCtrlCommand( B_BRFU, ( uint8)( bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
#else
#error "build_fp_ConnectRxAudio, missing define"
#endif
      
      PutCtrlCommand(JMP, WAIT_325);
      CtrlTimRamPtr = RxSlotAddress[SlotIndex] + RX_SLOT_OFFSET_STATUS;
      PutCtrlCommand(JMP, READ_FULL_RX_STATUS);
      build_fp_SetSlotLengthCfg (SuperBank, SLOT_MODE_RX, 0, SlotIndex);
    }
  }
}

/* Function must return uint16 compatible adr */
uint8 *build_fp_GetDataTxAddress( uint8 bTxBuffer)
{
    return ( ( uint8 *)FpDectBmcDataRam( SlotBank)) + bDataTxAddress[bTxBuffer & AUDIO_BUFFER_DATA_BUFFER_MASK];
}

/* Function must return uint16 compatible adr */
uint8 *build_fp_GetDataRxAddress( uint8 bRxBuffer)
{
    return ( ( uint8 *)FpDectBmcDataRam( SlotBank)) + bDataRxAddress[bRxBuffer & AUDIO_BUFFER_PCM_MASK];
}

/* wird verwendet, um einen geeigneten DummyBearer Kanal zu finden */
uint8 build_fp_GetRssi(uint8 bSlot)
{
  uint8 Rssi;

  if (bSlot < NUMBER_OF_SLOTS) {
    // Tx slot
    Rssi = FpSuperBankPtr->RssiData.TxHalf[0];
  } else {
    Rssi = FpSuperBankPtr->RssiData.RxHalf[0];
  }
#if defined(SC14434)
  Rssi >>= 1;
#endif
  return Rssi & 0x3f;
}

#if defined(SC14480) || defined(SC14488) || defined(SC14441)
void build_fp_ResetDummyBearerRssi (void)
{
  uint8 i;

  for (i = 0; i < MAX_SLOT_INDEX; i++) {
    // Set RSSI of Tx half to max just in case modulation gain calibration 
    // ran while we were making RSSI scannning.
    FpDectBmcDataRam(SlotBank[i]).RssiData.TxHalf[0] = 0x3F;
  }
}
#endif

void build_fp_EnableScrambler( uint8 bSlot)
{
    if ( bSlot >= 12)
        // Rx slot.
        FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot - 12)]).ControlDataField2.Enc &= ~SCRAMBLE_OFF;
    else 
        // Tx slot
        FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot)]).ControlDataField.Enc &= ~SCRAMBLE_OFF;
   
//    PRINTF("INFO MAC: enable scrambler, %d\n", bSlot);
}

void build_fp_DisableScrambler( uint8 bSlot)
{
    if ( bSlot >= 12)
        // Rx slot.
        FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot - 12)]).ControlDataField2.Enc |= SCRAMBLE_OFF;
    else 
        // Tx slot
        FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot)]).ControlDataField.Enc |= SCRAMBLE_OFF;
   
//    PRINTF("INFO MAC: disable scrambler, %d\n", bSlot);
}

void build_fp_EnableEncryption( uint8 bSlot)
{
   if ( bSlot >= 12)
   {
      // Rx slot.
      FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot - 12)]).ControlDataField2.Enc &= ~ENC_OFF;
   } else {
      // Tx slot
      FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot)]).ControlDataField.Enc &= ~ENC_OFF;
   }
//   PRINTF("MAC: enable encryption, %d\n", bSlot);
}

void build_fp_DisableEncryption( uint8 bSlot)
{
   if ( bSlot >= 12)
   {
      // Rx slot.
      FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot - 12)]).ControlDataField2.Enc |= ENC_OFF;
   } else {
      // Tx slot
      FpDectBmcDataRam( SlotBank[GET_INDEX_FROM_SLOT( bSlot)]).ControlDataField.Enc |= ENC_OFF;
   }
//   PRINTF("MAC: disable encryption, %d\n", bSlot);
}

#if defined(USE_DECT_MONITOR)
uint8 build_fp_is_encryption_active( uint8 slot )
{
   uint8 encr_off;  
   if ( slot >= 12 )
       slot -= 12; 
   encr_off = FpDectBmcDataRam(SlotBank[GET_INDEX_FROM_SLOT(slot)]).ControlDataField2.Enc & ENC_OFF;
   return encr_off ? 0 : 1;
}
#endif

void build_fp_LoadEncryptionKey(uint8 bSlotPairIndex, uint8 *bKeyPtr)
{
   FpSuperBankType *Ptr;

   #ifdef PCCOMPILE
      PrintfInt("build_fp_LoadEncryptionKey, SlotIndex %d, key %02X %02X %02X %02X %02X %02X %02X %02X\n", bSlotPairIndex,
                            bKeyPtr[0], bKeyPtr[1], bKeyPtr[2], bKeyPtr[3], bKeyPtr[4], bKeyPtr[5], bKeyPtr[6], bKeyPtr[7]);
   #endif
     
    // PRINTF( "KEY: %d, %*B", bSlotPairIndex, 8, bKeyPtr);

    Ptr = &FpDectBmcDataRam( SlotBank[bSlotPairIndex]);
    memcpy( Ptr->ControlDataField.CK, bKeyPtr, 8);
}


void build_fp_CopyEncryptionKey(uint8 ToSlotIndex, uint8 FromSlotIndex)
{
   #ifdef PCCOMPILE
      PrintfInt("build_fp_CopyEncryptionKey, ToSlotIndex %d, FromSlotIndex\n", ToSlotIndex, FromSlotIndex);
   #endif

  if((ToSlotIndex<7)&&(FromSlotIndex<7))
  {
    FpSuperBankType *Ptr1, *Ptr2;

    Ptr1 = &FpDectBmcDataRam(SlotBank[ToSlotIndex]);
    Ptr2 = &FpDectBmcDataRam(SlotBank[FromSlotIndex]);

    memcpy(Ptr1->ControlDataField.CK, Ptr2->ControlDataField.CK, 8);
  }
  else
  {
    // Error condition
  }
}


void build_fp_LoopBackData( uint8 bSlotIndex, uint8 loopBuffer)
{
    uint8 i;

    // Rx data into local audio buffer
    CtrlTimRamPtr = ( uint16)( RxSlotAddress[bSlotIndex] + RX_SLOT_OFFSET_AUDIO);
    PutCtrlCommand( BK_C, ( uint8)( ( bDataRxAddress[loopBuffer & AUDIO_BUFFER_PCM_MASK] & 0xff00) >> BMCBANKSHIFT));
    if ( fp_xbc_is_long( bSlotIndex))
        PutCtrlCommand( B_BR, ( uint8)( bDataRxAddress[loopBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
    else
        PutCtrlCommand( B_BRFU, ( uint8)( bDataRxAddress[loopBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));

    // Tx data from local audio buffer
    CtrlTimRamPtr = ( uint16)( TxSlotAddress[bSlotIndex] + TX_SLOT_OFFSET_AUDIO);
    PutCtrlCommand( BK_C, ( uint8)( ( bDataRxAddress[loopBuffer & AUDIO_BUFFER_PCM_MASK] & 0xff00) >> BMCBANKSHIFT));
    if ( fp_xbc_is_long( bSlotIndex))
        PutCtrlCommand( B_BT, ( uint8)( bDataRxAddress[loopBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));
    else
        PutCtrlCommand( B_BTFU, ( uint8)( bDataRxAddress[loopBuffer & AUDIO_BUFFER_PCM_MASK] & 0x00FF));

/*
    // Rx data into local audio buffer 1
    CtrlTimRamPtr = (uint16)(RxSlotAddress[bSlotIndex] + RX_SLOT_OFFSET_AUDIO);
    PutCtrlCommand(BK_C, (uint8)((FP_DECT_RX_DATA_BUFFER_1_OFS & 0xff00) >> BMCBANKSHIFT));
    if ( fp_xbc_is_long (bSlotIndex)) {
        PutCtrlCommand(B_BR, (uint8)(FP_DECT_RX_DATA_BUFFER_1_OFS & 0x00FF));
    } else {
        PutCtrlCommand(B_BRFU, (uint8)(FP_DECT_RX_DATA_BUFFER_1_OFS & 0x00FF));
    }

    // Tx data from local audio buffer 1
    CtrlTimRamPtr = (uint16) (TxSlotAddress[bSlotIndex] + TX_SLOT_OFFSET_AUDIO);
    PutCtrlCommand(BK_C, (uint8)((FP_DECT_RX_DATA_BUFFER_1_OFS & 0xff00) >> BMCBANKSHIFT));
    if ( fp_xbc_is_long (bSlotIndex)) {
        PutCtrlCommand(B_BT, ( uint8)(FP_DECT_RX_DATA_BUFFER_1_OFS & 0x00FF));
    } else {
        PutCtrlCommand(B_BTFU, (uint8)(FP_DECT_RX_DATA_BUFFER_1_OFS & 0x00FF));
    }
*/

    for ( i=0; i<6; i++)  // Disable sense A - field in all slots
    {
        FpSuperBankType *Ptr;

        Ptr = &FpDectBmcDataRam( SlotBank[i]);
        Ptr->ControlDataField.S_err &= ~SENSE_A;
    }
}

#ifdef undef
void build_fp_ContinuousTransmit(uint8 bAntenna)
{
#ifndef undef
  build_fp_BuildFullTxSlot (0, 0, BFIELD_MUTE|BFIELD_ENC_OFF);
  CtrlTimRamPtr = (uint16) TxPrepSlotAddress[1];
  PutCtrlCommand (BK_C, BK_C_SuperBankarray[0]);
  PutCtrlCommand (JMPF, (uint8) (TX_SYNT&0x00ff));
  CtrlTimRamPtr = (uint16) TxSlotAddress[1];
  PutCtrlCommand (BR, (uint8) FP_SLOT_0);
#else
  uint16 LoopStart, SendUWire;

  DIP_CTRL_REG |= BMCRESET;
  SET_DIP_INT_PRIO(INTERRUPT_DISABLED);              // Disable DIP interrupt
  {
    uint8 i;
    i = DIP_CTRL_REG;                              // do nothing but clear interrupt
    if(i)   ;                                      // dummy to avoid warning
  }
  CLEAR_PENDING_DIP_INTERRUPT;                       // Reset the interrupt pending bit
  /* to check: what to do with SC14488? */
#if defined(SC14434)
  CLK_CTRL_REG |= (CLK_CTRL_XTAL_SUPPLY | CLK_CTRL_LDO_XTAL_ON | CLK_CTRL_LPF_SEL );
#endif
  CtrlTimRamPtr = 1;
  PutCtrlCommand(BR,2);
  PutCtrlCommand(BR,2);

  CtrlTimRamPtr = 0;
  PutCtrlCommand(BR,1);

  DIP_CTRL_REG = 0;   /* clear all but BMCRESET */ 
  ExecuteBmcInitializationCode(0, InitBMCprogram, InitBMCprogramEnd, 50000);  /*--- // setup port and codec ---*/

#ifdef undef
  FpDectBmcDataRam(SlotBank[0]).bTxFreqArr[0] = TX_LMX4180_00(0);
  FpDectBmcDataRam(SlotBank[0]).bTxFreqArr[1] = TX_LMX4180_01(0);
  FpDectBmcDataRam(SlotBank[0]).bTxFreqArr[2] = TX_LMX4180_02(0);
#else
  build_fp_SetFrequency (0, FREQ_TX);
#endif
  // Setup slot length
#ifndef undef
  FpDectBmcDataRam(SlotBank[0]).bTxSlotLength[0] = 0x06;
  FpDectBmcDataRam(SlotBank[0]).bTxSlotLength[1] = 0x6C;
  FpDectBmcDataRam(SlotBank[0]).bTxSlotLength[2] = 0x2E;
#else
  build_fp_SetSlotLengthCfg (&FpDectBmcDataRam(SlotBank[0]), SLOT_MODE_TX, 0, 0);
#endif
  
  FpDectBmcDataRam(SlotBank[0]).ControlDataField.Enc |= ( ENC_OFF | SCRAMBLE_OFF);   /* notwendig? */

  CtrlTimRamPtr = 2;

  LoopStart = CtrlTimRamPtr;

  PutCtrlCommand(BK_C,   ( SLOT_BANK_BASE_OFS >> BMCBANKSHIFT)); // Use slot 0  bank offset

  /* Laenge */
  PutCtrlCommand(MEN1,   0x0);
  PutCtrlCommand(M_WR,   0x9);
  PutCtrlCommand(WT,     0x4);
  PutCtrlCommand(M_RST,  0x0);
  PutCtrlCommand(MEN1N,  0x0);

  /* Antenne, Kanal, Tx Init */
  PutCtrlCommand(MEN1,   0x0);
  PutCtrlCommand(M_WR,   0x3);
  PutCtrlCommand(WT,     0x4);
  PutCtrlCommand(M_RST,  0x0);
  PutCtrlCommand(MEN1N,  0x0);

  /* ControlDataField */
  PutCtrlCommand(B_RC,   0x1d);
  PutCtrlCommand(WT,     0x8);
  PutCtrlCommand(B_PPT,  0x0);  /* verlängerte Praeambel senden */

  PutCtrlCommand(WNT,    0x1);

  PutCtrlCommand(B_ST2,  0x0);
  PutCtrlCommand(WT,     0x1f);
  PutCtrlCommand(B_AT2,  0x32);
  PutCtrlCommand(WT,     0x3f);
  PutCtrlCommand(B_BTFM, 0x00);
  
  /* Wartezeit von 328+6 Bits (Slotlaenge) */
  PutCtrlCommand(WT,     0xc8);
  PutCtrlCommand(WT,     0x86);

  PutCtrlCommand(B_RST,  0x0);
  PutCtrlCommand(WT,     0x30);

  PutCtrlCommand(BR,     LoopStart);    /* naechste verlaengerte Praeambel */

  {
    uint8 i;

    i = DIP_CTRL_REG;                               // clear dip register
    if(i)   ;                                       // dummy to avoid warning
  }
  CLEAR_PENDING_DIP_INTERRUPT;
  SET_DIP_INT_PRIO(MAC_INTERRUPT_PRIORITY);

  CtrlTimRamPtr = 1;
  PutCtrlCommand(WT,1);

#endif
}
#endif

/****************************************************************************
* Name      : IncreaseToNormVolume                                          *
* Input     :                                                               *
* Output    :  -                                                            *
* Modifies  :                                                               *
*---------------------------------------------------------------------------*
* Description:                                                              *
****************************************************************************/
#ifdef ADPCM0_MUTE
static void IncreaseToNormVolume(uint8 SlotNr)
{
  if(!(AudioConnectMode[GET_INDEX_FROM_SLOT(SlotNr)] & AUDIO_BUFFER_WIDEBAND))
  {
    CtrlTimRamPtr = A_RCV_COMMAND;
    if (build_fp_CurrentBmcVolumeLevel > build_fp_NorminalVolumeLevel)
      build_fp_CurrentBmcVolumeLevel--;
    else
      build_fp_CurrentBmcVolumeLevel = build_fp_NorminalVolumeLevel;
    PutCtrlCommand( VolumenLevelTable[build_fp_CurrentBmcVolumeLevel], 0);
  }
}
#endif

/****************************************************************************
* Name      : ReduceActualVolume                                            *
* Input     :                                                               *
* Output    :  -                                                            *
* Modifies  :                                                               *
*---------------------------------------------------------------------------*
* Description:                                                              *
****************************************************************************/
#ifdef ADPCM0_MUTE
static uint8 ReduceActualVolume(uint8 SlotNr)
{
  if(!(AudioConnectMode[GET_INDEX_FROM_SLOT(SlotNr)] & AUDIO_BUFFER_WIDEBAND) &&
      (build_fp_CurrentBmcVolumeLevel < (sizeof(VolumenLevelTable)-1)))
  {
    build_fp_CurrentBmcVolumeLevel++;
    CtrlTimRamPtr = A_RCV_COMMAND;
    PutCtrlCommand( VolumenLevelTable[build_fp_CurrentBmcVolumeLevel], 0);
    return TRUE;
  }
  else
    return FALSE;
}
#endif

#if defined (AVM_PRODTEST) || defined (SC14488) || defined (SC14441)
/* CLK Clk */
void build_fp_SetClockFrequency(uint8 Coarse_adjust, uint8 Fine_adjust, uint8 Cl_select, uint8 do_write)
{
#if defined (SC14434)
  uint8 TempFrequency;

  TempFrequency = (uint8) (((Coarse_adjust&0x07)<<COARSE_ADJ_BIT) | 
    ((Fine_adjust&0x1F)<<FINE_ADJ_BIT));
  if (do_write) {
    EepromWrite((uint16) DEFAULT_FREQUENCY_ADDRESS, 0x01, &TempFrequency);
  }
  FREQ_TRIM_REG  = (uint16) (((Cl_select&0x01)<<CL_SELECT_BIT) | TempFrequency);
#elif defined(SC14480) || defined (SC14488) || defined(SC14441)
  if (Coarse_adjust >= 1)
  {
     // Change 1 capacitor at the time, to minimize phasejumps
     uint16 bitcnt = 0x0080;
     uint16 TempAdjust =  (CLK_FREQ_TRIM_REG&0x07FF); // Read current freq
     uint16 MsbAdjust,LsbAdjust;

     // 3 MSB
     MsbAdjust = (Coarse_adjust<<8) & 0x0700;
     while ( MsbAdjust > (TempAdjust & 0x0700))
     {
       TempAdjust += 0x0100;
       CLK_FREQ_TRIM_REG = TempAdjust;

     }
     // fall through if equal
     while( MsbAdjust < (TempAdjust &0x0700))
     {
       TempAdjust -= 0x0100;
       CLK_FREQ_TRIM_REG = TempAdjust;
     }

     // Adjust 8 LSB one bit at the time
     LsbAdjust = Fine_adjust & 0x00FF;
     while (bitcnt)
     {
       if (LsbAdjust&bitcnt)
       {
         TempAdjust |= bitcnt; // Set bit
       }
       else
       {
         TempAdjust &= (~bitcnt); // Clear bit
       }
       CLK_FREQ_TRIM_REG = TempAdjust;
       bitcnt >>=1;
     }
     if (do_write) {
       TempAdjust = (Coarse_adjust << 8) | (Fine_adjust);
       EepromWrite((uint16) DEFAULT_FREQUENCY_ADDRESS, 0x02, (uint8 *)&TempAdjust);
     }
  }
#endif
}

void build_fp_SetModulation(uint8 Modulation)
{
   uint8 SlotPointer;

   if(Modulation > 0x3F) // No modulation
   {
      for(SlotPointer=0; SlotPointer<6; SlotPointer++) {
         FpDectBmcDataRam(SlotBank[SlotPointer].ControlDataField.Enc) = (uint8) (((FpDectBmcDataRam(SlotBank[SlotPointer].ControlDataField.Enc)  & ~0x03) | (Modulation&0x03)));
         FpDectBmcDataRam(SlotBank[SlotPointer].ControlDataField2.Enc) = FpDectBmcDataRam(SlotBank[SlotPointer].ControlDataField.Enc);
      }
   }
   else
   {
#if defined (SC14434)
      uint8 TempVol;

      EepromWrite((uint16)BMC_MODULATION_ADDRESS, 0x01, &Modulation);
      TempVol = Modulation;

      for(SlotPointer=0; SlotPointer<6; SlotPointer++)
      {
         FpDectBmcDataRam(SlotBank[SlotPointer].ControlDataField.Vol) = (uint8) ((FpDectBmcDataRam(SlotBank[SlotPointer].ControlDataField.Vol)&~0x3F)|(TempVol&0x3F));
      }
#elif defined(SC14480) || defined(SC14488) || defined(SC14441)
      EepromWrite((uint16)BMC_MODULATION_ADDRESS, 0x01, &Modulation);
      RF_PLL_CTRL2_REG = ((ModCalPllCtrl2Clk | ModCalCurModIndex) << 8) | ModCalCurGaussGain;
      ModCalCurModIndex = Modulation & 0x3f;
      if (RunModulationCalibrationProgram == 0x00)
      {
        RunModulationCalibrationProgram = 0x01;
      }
#endif
   }
}
#endif


#ifdef PROTOCOL_RF_POWER_CONTROL
void build_fp_ReduceRfPower(uint8 Slot, uint8 bSteps)
{
   uint8 bSlotIndex = GET_INDEX_FROM_SLOT(Slot);

   if(bSteps == 0xff)
   {
      // Go to low power level on dummy.
      bCurrentPowerLevel[bSlotIndex] = bLowPowerDummyLevel;
   }
   else if(bCurrentPowerLevel[bSlotIndex] >= bSteps)
   {
      bCurrentPowerLevel[bSlotIndex] -= bSteps;
   }
   else
   {
      bCurrentPowerLevel[bSlotIndex] = 0;
   }
}

void build_fp_IncreaseRfPower(uint8 Slot, uint8 bSteps)
{
   uint8 bSlotIndex = GET_INDEX_FROM_SLOT(Slot);

   if(bSteps == 0xff)
   {
      // Go to full power.
      bCurrentPowerLevel[bSlotIndex] = bMaxPowerLevel;
   }
   else if(bCurrentPowerLevel[bSlotIndex] <= (bMaxPowerLevel - bSteps))
   {
      bCurrentPowerLevel[bSlotIndex] += bSteps;
   }
   else
   {
      bCurrentPowerLevel[bSlotIndex] = bMaxPowerLevel;
   }
}

void build_fp_CopyRfPower(uint8 ToSlot, uint8 FromSlot)
{
   bCurrentPowerLevel[GET_INDEX_FROM_SLOT(ToSlot)] = bCurrentPowerLevel[GET_INDEX_FROM_SLOT(FromSlot)];
}

uint8 build_fp_GetTxPower(uint8 bSlot)
{
   return bCurrentPowerLevel[GET_INDEX_FROM_SLOT(bSlot)];
}


// Called from fp_slotsw.c, sets the power level on DAC2 for each slot.
void build_fp_SetTxPower(uint8 bSlot)
{
/*   #ifdef PCCOMPILE
      PrintfInt("build_fp_SetTxPower, slot %d\n", bSlot);
   #endif */
   build_fp_SetPowerLevelDriver(bCurrentPowerLevel[GET_INDEX_FROM_SLOT(bSlot)]);
}
#endif


// Cf buffer allocation

#ifdef PROTOCOL_SYNC_WINDOW_TIMING
void build_fp_SetNewSyncOffset(uint8 bIndex)
{
#ifdef undef
  bSyncOffset[bIndex] = 20;
  if(bIndex > 0)
  {
     bSyncOffset[bIndex] -= (uint8) ((bSyncPosition[bIndex-1] - 0x80));
  }
  bSyncOffset[bIndex] += (uint8) ((bSyncPosition[bIndex] - 0x80));

  CtrlTimRamPtr = RX_DELAY_COMP[bIndex];
  PutCtrlCommand(WT, bSyncOffset[bIndex]);

  bIndex++;
  bSyncOffset[bIndex] = 20 - (uint8) ((bSyncPosition[bIndex-1] - 0x80));
  #if defined (PROTOCOL_DOUBLE_SLOT) || defined (CATIQ)
  if(bIndex < 4)
  #else
  if(bIndex < 6)
  #endif
  {
     bSyncOffset[bIndex] += (uint8) ((bSyncPosition[bIndex] - 0x80));
  }

  #ifdef PROTOCOL_SUSPEND_CONNECTION
  if((bConnectionSuspended == 0) || (bIndex < 6)) {
  #endif
     CtrlTimRamPtr = RX_DELAY_COMP[bIndex];
     PutCtrlCommand(WT, bSyncOffset[bIndex]);
  #ifdef PROTOCOL_SUSPEND_CONNECTION
  }
  #endif
#endif
}

void build_fp_ResetSyncPosition(uint8 bSlot)
{
   uint8 bIndex = GET_INDEX_FROM_SLOT(bSlot);

   bSyncPosition[bIndex] = 0x80;

   build_fp_SetNewSyncOffset(bIndex);
}

void build_fp_NewSyncWindow(uint8 bSlot)
{
  uint8 bIndex = GET_INDEX_FROM_SLOT(bSlot);

#ifdef undef
  if((FpSuperBankPtr->ReceiveData.Phase > 0) && (FpSuperBankPtr->ReceiveData.Phase < 0x0f))
  {
     if(bSyncPosition[bIndex] > 0x7c)
     {
        bSyncPosition[bIndex]--;
     }
  }
  else if((FpSuperBankPtr->ReceiveData.Phase > 0xf0) && (FpSuperBankPtr->ReceiveData.Phase <= 0xff))
  {
     if(bSyncPosition[bIndex] < 0x8f)
     {
        bSyncPosition[bIndex]++;
     }
  }
#endif

  build_fp_SetNewSyncOffset(bIndex);

#ifdef undef
  if (FpSuperBankPtr->ReceiveData.Phase != bSyncPosition[bIndex]) {
    bSyncPosition[bIndex] = FpSuperBankPtr->ReceiveData.Phase;
    PRINTF ("Mac-Sync: Slot %u, %u\n",
      bIndex, FpSuperBankPtr->ReceiveData.Phase);
  }
#endif
}
#endif

#if defined(SC14488) || defined(SC14441)

void build_fp_PrintModData (void)
{
  PRINTF ("ModCal PLL_CTRL2 %x, (%x, %x, %x, %x, %x, %x)\n",
    
    RF_PLL_CTRL2_REG,
    *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFzero[0]),
    *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFzero[0]),
    *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmax[0]),
    *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmax[0]),
    *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmin[0]),
    *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmin[0]));
}

void build_fp_SetModulationCalibrationProgram(void)
{
  CtrlTimRamPtr = FP_SLOT_LOOP_BR;
  PutCtrlCommand( BR_B1, MODCAL_START);
}

void build_fp_RemoveModulationCalibrationProgram(void)
{
  CtrlTimRamPtr = FP_SLOT_LOOP_BR;
  PutCtrlCommand( BR, FP_SLOT_0);
}

void build_fp_SetModulationCalibrationData(void)
{ 
  uint16 waittime = (RF_PLL_CTRL4_REG & RF_PLL_CTRL4_MODCAL_PERIOD) + 1;
  uint16 ModulationCalibrationTime;
  uint8  NumberOfWNT;
  uint32 SanityCheck;
  uint16 ModCalPeriod = (RF_PLL_CTRL4_REG & RF_PLL_CTRL4_MODCAL_PERIOD);
  uint16 ModIndex = ((RF_PLL_CTRL2_REG & RF_PLL_CTRL2_MODINDEX) >> 8);

  SanityCheck = (uint32)ModCalCurGaussGain *
                (uint32)ModCalPeriod * 
                (uint32)ModCalPeriod *     // MODCAL_PERIOD squared 
                (uint32)ModIndex;          // MODINDEX
  
#ifdef STUB_DEBUG_BUILD
  if ( SanityCheck > 0xFFFFFF)
  {
    PRINTF ("Calibr value overflow\n");
  }
#endif // ifdef STUB_DEBUG_BUILD
    
  ModulationCalibrationTime = 326                   // length of fixed part of the program
                            + ( 3 * 4) * waittime;  // number of WT waittime patches

#if defined( ANALYZER_MODE_FEATURE) && defined( SC_INTERNAL_RADIO_CALIBRATION)
    if ( ( CsfStartMode == CSF_START_MODE_REPEATER) || ( CsfStartMode == CSF_START_MODE_ANALYZER))
    { 
        CtrlTimRamPtr = 0x100 | SC_MODCAL_WT;
        PutCtrlCommand( WT, waittime);
        PutCtrlCommand( WT, waittime);
        PutCtrlCommand( WT, waittime);
        PutCtrlCommand( WT, waittime);

        CtrlTimRamPtr = ( SC_MODCAL_WNT_LABEL);
        PutCtrlCommand( WNT, ( uint8)( 11 - ( ModulationCalibrationTime / 480)));
        
        /* set this in SC_BUILD_SetModulationCalibrationProgram 
        CtrlTimRamPtr = ( SC_MODCAL_RETURN_LABEL);
        PutCtrlCommand( BR, SC_BUILD_GetSlotAddress( 23));
        */
    }
    else
    {
#endif // defined( ANALYZER_MODE_FEATURE) && defined( SC_INTERNAL_RADIO_CALIBRATION)  
        CtrlTimRamPtr = 0x100 | MODCAL_WT;
        PutCtrlCommand( WT, waittime);
        PutCtrlCommand( WT, waittime);
        PutCtrlCommand( WT, waittime);
        PutCtrlCommand( WT, waittime);

        RunModulationCalibrationProgram = 0x01;

        CtrlTimRamPtr = ( 0x100 | MODCAL_RETURN_LABEL);

        NumberOfWNT = 11 - ModulationCalibrationTime / 480;
        PutCtrlCommand( WNT, NumberOfWNT);
        PutCtrlCommand( BR_B0, FP_SLOT_11);
#if defined( ANALYZER_MODE_FEATURE) && defined( SC_INTERNAL_RADIO_CALIBRATION)
    }
#endif // defined( ANALYZER_MODE_FEATURE) && defined( SC_INTERNAL_RADIO_CALIBRATION)    

  FpDectBmcDataRam(ModulationCalibrationData.PllFzero[0])            = 0x56;
#if defined(SC14488)
  FpDectBmcDataRam(ModulationCalibrationData.PllFzero[1])            = 0x14;
#else
  FpDectBmcDataRam(ModulationCalibrationData.PllFzero[1])            = 0x04;
#endif
  FpDectBmcDataRam(ModulationCalibrationData.PllFzero[2])            = 0x00;
  FpDectBmcDataRam(ModulationCalibrationData.PllFmax[0])             = 0x56;
#if defined(SC14488)
  FpDectBmcDataRam(ModulationCalibrationData.PllFmax[1])             = 0x15;
#else
  FpDectBmcDataRam(ModulationCalibrationData.PllFmax[1])             = 0x05;
#endif
  FpDectBmcDataRam(ModulationCalibrationData.PllFmax[2])             = 0xC7;
  FpDectBmcDataRam(ModulationCalibrationData.PllFmin[0])             = 0x56;
#if defined(SC14488)
  FpDectBmcDataRam(ModulationCalibrationData.PllFmin[1])             = 0x16;
#else
  FpDectBmcDataRam(ModulationCalibrationData.PllFmin[1])             = 0x06;
#endif
  FpDectBmcDataRam(ModulationCalibrationData.PllFmin[2])             = 0x39;
  FpDectBmcDataRam(ModulationCalibrationData.ResetPll[0])            = 0x56;
  FpDectBmcDataRam(ModulationCalibrationData.ResetPll[1])            = 0x00;
  FpDectBmcDataRam(ModulationCalibrationData.ResetPll[2])            = 0x00;

  FpDectBmcDataRam(ModulationCalibrationData.SetBmcwShadow1[0])      = 0x38;
  FpDectBmcDataRam(ModulationCalibrationData.SetBmcwShadow1[1])      = (uint8)(RF_BURST_MODE_SHADOW1_REG >> 8);
  FpDectBmcDataRam(ModulationCalibrationData.SetBmcwShadow1[2])      = (uint8)(RF_BURST_MODE_SHADOW1_REG | 0x09);
  FpDectBmcDataRam(ModulationCalibrationData.SetBmcwShadow2[0])      = 0x39;
  FpDectBmcDataRam(ModulationCalibrationData.SetBmcwShadow2[1])      = (uint8)(RF_BURST_MODE_SHADOW2_REG >> 8);
  FpDectBmcDataRam(ModulationCalibrationData.SetBmcwShadow2[2])      = (uint8)((RF_BURST_MODE_SHADOW2_REG & ~(RF_BURST_MODE_SHADOW2_RX_ASSERT | RF_BURST_MODE_SHADOW2_TX_ASSERT)) | RF_BURST_MODE_SHADOW2_TX_ASSERT);
  
  FpDectBmcDataRam(ModulationCalibrationData.ResetBmcwShadow1[0])    = 0x38;
  FpDectBmcDataRam(ModulationCalibrationData.ResetBmcwShadow1[1])    = (uint8)(RF_BURST_MODE_SHADOW1_REG >> 8);
  FpDectBmcDataRam(ModulationCalibrationData.ResetBmcwShadow1[2])    = (uint8)(RF_BURST_MODE_SHADOW1_REG);
  FpDectBmcDataRam(ModulationCalibrationData.ResetBmcwShadow2[0])    = 0x39;
  FpDectBmcDataRam(ModulationCalibrationData.ResetBmcwShadow2[1])    = (uint8)(RF_BURST_MODE_SHADOW2_REG >> 8);
  FpDectBmcDataRam(ModulationCalibrationData.ResetBmcwShadow2[2])    = (uint8)(RF_BURST_MODE_SHADOW2_REG);
  
  FpDectBmcDataRam(ModulationCalibrationData.SetSynthCtrl1[0])       = 0x40;
  FpDectBmcDataRam(ModulationCalibrationData.SetSynthCtrl1[1])       = (uint8)(RF_SYNTH_CTRL1_REG >> 8);
  FpDectBmcDataRam(ModulationCalibrationData.SetSynthCtrl1[2])       = (uint8)(RF_SYNTH_CTRL1_REG | RF_SYNTH_CTRL1_VCO_VTUNE_MID);
  FpDectBmcDataRam(ModulationCalibrationData.ResetSynthCtrl1[0])     = 0x40;
  FpDectBmcDataRam(ModulationCalibrationData.ResetSynthCtrl1[1])     = (uint8)(RF_SYNTH_CTRL1_REG >> 8);
  FpDectBmcDataRam(ModulationCalibrationData.ResetSynthCtrl1[2])     = (uint8)(RF_SYNTH_CTRL1_REG);

  FpDectBmcDataRam(ModulationCalibrationData.StopRf[0])              = 0x00;
  FpDectBmcDataRam(ModulationCalibrationData.StopRf[1])              = 0x00;
  FpDectBmcDataRam(ModulationCalibrationData.StopRf[2])              = 0x00;

  FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFzero[0])= 
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmax[0]) =
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmin[0]) = 0xAE;
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFzero[0])   =
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmax[0])    =  
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmin[0])    = 0xDE;
}

void build_fp_ModulationCalibration(void)
{
  // This routine is supplied by SiTel.
  // BEWARE the calculations below can with certain settings go wrong because of overflow.
  // Make sure that GAUSS_GAIN*MODINDEX*MODCAL_PERIOD**2 < 0x01000000

  uint32 scale;
  uint16 gini, ModCalPeriod = 0;
  SiTelRadioRegisterType *Ptr;

  if ((Ptr = build_fp_FindRadioInitValue (
      (SiTelRadioRegisterType *)SC14488RadioRegister, 
      sizeof(SC14488RadioRegister), 0x2B))) {
    ModCalPeriod = Ptr->Lmx[2];
  }
  scale = ModCalPeriod * ModCalCurModIndex;    
  gini = ModCalCurGaussGain;

  {
    uint32 n1, n2, n0, x, y, g0;
    // Calculate the new GAUSS_GAIN value
    x  = *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFzero[0]);
    y  = *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFzero[0]);
    n0 = ((y & 0xFF) << 16) + ((y & 0xFF00) << 0) + (x >> 8);
          
    x  = *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmax[0]);
    y  = *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmax[0]);
    n1 = ((y & 0xFF) << 16) + ((y & 0xFF00) << 0) + (x >> 8);
          
    x  = *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmin[0]);
    y  = *(uint16 *)&FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmin[0]);
    n2 = ((y & 0xFF) << 16) + ((y & 0xFF00) << 0) + (x >> 8);     

    // Calculate g0
    if ( n1 > n2 )
    {
      // PRINTF( "modcal gini %x, scale %d, ModCalPeriod %d\n", gini, scale, ModCalPeriod);
      // PRINTF( "modcal n0 %*B, n1 %*B, n2 %*B\n", 4, &n0, 4, &n1, 4, &n2);

      g0 = (((gini*scale)<<8)*ModCalPeriod) / 
           ((n1-n2)*(8636L*ModCalPeriod - n0));
      g0 = (g0 >> 1) + (g0 & 0x0001) + 1;

#ifdef ANALYZER_MODE_FEATURE
#ifdef STUB_DEBUG_BUILD
      PRINTF( "modcal calc gini %x, g0 %x\n", gini, g0);
#endif // ifdef STUB_DEBUG_BUILD
#endif

      if (ModCalSettled) {
        // PRINTF( "modcal inc/dec gini %x, g0 %*B\n", gini, 4, &g0);

        /* nur Inkr. / Dekr. des letzten Wertes (wg. moegl? Ausreisser) */
        if (g0 > gini) {
          g0 = gini + 1;
        } else if (g0 < gini) {
          g0 = gini - 1;
        }
      } else if ((g0 <= gini + MODCAL_SETTLE_RANGE) &&
        (g0 >= gini - MODCAL_SETTLE_RANGE)) {
        /* Modulationskalibrierung hat sich jetzt eingeschwungen */
        ModCalSettled = 1;
      } /* noch nicht eingeschwungen: dann g0 so nehmen wie berechnet */

      // PRINTF( "modcal calced g0 %*B\n", 4, &g0);

      g0 = (g0 > 144) ? 144 :
           (g0 <  36) ? 36  : g0; 
      
#ifdef ANALYZER_MODE_FEATURE
#ifdef STUB_DEBUG_BUILD
      PRINTF( "modcal set RF_PLL_CTRL2_REG old %x, new %x\n", RF_PLL_CTRL2_REG, ( ( ( ModCalPllCtrl2Clk | ModCalCurModIndex) << 8) | g0));
#endif // ifdef STUB_DEBUG_BUILD
#endif

      RF_PLL_CTRL2_REG = ((ModCalPllCtrl2Clk | ModCalCurModIndex) << 8) | g0;
      ModCalCurGaussGain = g0;
    } else {
#ifdef STUB_DEBUG_BUILD
      PRINTF ("modcal failed to calibrate\n");
#endif // ifdef STUB_DEBUG_BUILD
    }
  }

  // Prepare the next calibration run
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFzero[0])= 
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmax[0]) =
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainResultFmin[0]) = 0xAE;
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFzero[0])   =
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmax[0])    =  
  FpDectBmcDataRam(ModulationCalibrationData.GaussGainMSBFmin[0])    = 0xDE;
}

void build_fp_StartAdpcm(void)
{
  // A_NORM delay. The delay after A_NORM DIP intruction until the ADPCM clock is started
  // can be controlled via the DSP_MAIN_REG register. The value of this is depends on the 
  // placement of the A_NORM DIP instruction relative to the receive/transmit instructions.
  // The setting of DSP_MAIN_REG is placed here because the value is so closely tied to the
  // DIP program.
  DspRegBank1->DSP_MAIN_CTRL_REG &= 0xFF00;
  if (0x8F00 == (DspRegBank1->DSP_MAIN_CNT_REG & 0xFF00))  
  {
    DspRegBank1->DSP_MAIN_CTRL_REG |= 184;  // Main Clk is 1152 (Normal Case)
  }
  else                                    
  {
    // else assume 1536 
    // calculated as x = (257 - ((257-(1152 Preset Value)*1536/1152) )    
    DspRegBank1->DSP_MAIN_CTRL_REG |= 160; //= ( 257- ((257-184)*1536/1152) )
  }

  DisableInterrupt();
  if (StartAdpcmNextFrame == ADPCM_IDLE)
  {
    StartAdpcmNextFrame = ADPCM_START_PENDING_1;
  }
  EnableInterrupt();
}

void build_fp_StopAdpcm(void)
{
  DisableInterrupt();
  if (StartAdpcmNextFrame == ADPCM_RUNNING)
  {
    StartAdpcmNextFrame = ADPCM_IDLE;
  }
  else if (StartAdpcmNextFrame != ADPCM_IDLE)
  {
    StartAdpcmNextFrame |= ADPCM_STOP_PENDING;
  }
  EnableInterrupt();

#ifdef undef
  /* new in natalie 3.00: to do */
  // Turn off all 4 ADPCM channels
  StartRamIoDfc((0<<8) | (RAMIO_SAMPLE_FREQ_OFF));
  StartRamIoDfc((1<<8) | (RAMIO_SAMPLE_FREQ_OFF));
  StartRamIoDfc((2<<8) | (RAMIO_SAMPLE_FREQ_OFF));
  StartRamIoDfc((3<<8) | (RAMIO_SAMPLE_FREQ_OFF));
#endif
}

void build_fp_SetStartAdpcm (uint8 value)
{
  StartAdpcmNextFrame = value;
}

void build_fp_HandleStartAdpcm(void)
{
  if (StartAdpcmNextFrame & ADPCM_WNTP1) {
    CtrlTimRamPtr = A_NORM_COMMAND;
    PutCtrlCommand(WNTP1, 0);
    StartAdpcmNextFrame &= ~ADPCM_WNTP1;
    StartAdpcmNextFrame |= ADPCM_WNTP1_STOP;
  } else if (StartAdpcmNextFrame & ADPCM_WNTP1_STOP) {
    CtrlTimRamPtr = A_NORM_COMMAND;
    PutCtrlCommand(WT, 1);
    StartAdpcmNextFrame &= ~ADPCM_WNTP1_STOP;
  } else if (StartAdpcmNextFrame & ADPCM_WNTM1) {
    CtrlTimRamPtr = A_NORM_COMMAND;
    PutCtrlCommand(WNTM1, 0);
    StartAdpcmNextFrame &= ~ADPCM_WNTM1;
    StartAdpcmNextFrame |= ADPCM_WNTM1_STOP;
  } else if (StartAdpcmNextFrame & ADPCM_WNTM1_STOP) {
    CtrlTimRamPtr = A_NORM_COMMAND;
    PutCtrlCommand(WT, 1);
    StartAdpcmNextFrame &= ~ADPCM_WNTM1_STOP;
  }
  if ((StartAdpcmNextFrame & ~ADPCM_STOP_PENDING) == ADPCM_START_PENDING_1)
  {
    CtrlTimRamPtr = A_NORM_COMMAND;
    PutCtrlCommand(A_NORM, 0);
    StartAdpcmNextFrame = (StartAdpcmNextFrame & ADPCM_STOP_PENDING) | ADPCM_START_PENDING_2;
  }
  else if ((StartAdpcmNextFrame & ~ADPCM_STOP_PENDING) == ADPCM_START_PENDING_2)
  {
    CtrlTimRamPtr = A_NORM_COMMAND;
    PutCtrlCommand(WT, 1);
    if (StartAdpcmNextFrame & ADPCM_STOP_PENDING)
    {
      StartAdpcmNextFrame = ADPCM_IDLE;
    }
    else
    {
      StartAdpcmNextFrame = ADPCM_RUNNING;
    }
  }
}
#endif

