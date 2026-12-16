/****************************************************************************
*  Program/file: dectcfg.h 
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LH    
*
*  MODULE:
*  CONTROLLING DOCUMENT:
*  SYSTEM DEPENDENCIES:
*   
*   
*  DESCRIPTION:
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
$Date:   27 Feb 2007 10:17:56  $
$Revision:   1.9  $
$Modtime:   27 Feb 2007 10:01:44  $
$Archive:   J:/sw/Natalie2/fp/Config/vcs/dectcfg.h_v  $

*/

#ifndef _DECTCFG_H
#define _DECTCFG_H

/****************************************************************************
*                               Include files                                 
****************************************************************************/


/****************************************************************************
*                              Macro definitions                             
****************************************************************************/

#define PINDECODE

#define PROJCFG_FP_CCF_INSTANCES       7
#ifdef undef
#define PROJCFG_FP_DLC_INSTANCES       7
#define PROJCFG_FP_CC_INSTANCES        7
#define PROJCFG_FP_MM_INSTANCES        7
#endif


// TPUI
#define DEFAULT_TPUI_0  0x00
#define DEFAULT_TPUI_1  0x11
#define DEFAULT_TPUI_2  0x00

// Enable trace of DeRegistration
//#define TRACE_DISENROLL

// defines the time interval between modualtion gain calibration runs.
#define MODCAL_TIMEOUT_BIT_PATTERN 0x0001FFFF  // ~ 22 min.
// 0x0000007F ~ 2^7 * 0.01 = 1.28 sec
// 0x000000FF ~ 2^8 * 0.01 = 2.56 sec
// 0x000001FF ~ 2^9 * 0.01 = 5.12 sec
//      :
//      :
// 0x0FFFFFFF ~ 2^28 * 0.01 = 31 days, 1 hour, 39 min., 14.56 sec

// Enable preamble diversity.
#define PROTOCOL_PREAMBLE_DIVERSITY

// Versuch, 6 Handgeraete klingeln zu lassen ohne Verlust
#define PROTOCOL_SEND_DUMMY_POSITION_ON_NEW_TBC

// Enable swissvoice support
#define PROTOCOL_SWISSVOICE_COMPATIBLE

#if defined(_2_4_GHZ_) || defined(_5_8_GHZ_)
   // Enable dual slot diversity in 2g4 and 5g8.
   #define PROTOCOL_DUAL_SLOT_DIVERSITY
#endif

#define _RFP_   // Fixed Part

#define FREQUENCYCOUNT            10

// Test
#define MINIGAPFP_TEST

// Extended freq band, used for USA DECT.
#define PROTOCOL_EXTENDED_FREQ_2

#ifdef USA_DECT
//   #define F_TC_READ_RSSI_IN_IDLE
   #define F_TC_WRITE_RSSI_LIMIT
#endif

// Place the BMC config in eeprom.
#ifndef AVM_STUB
#define PROTOCOL_BMC_CONFIG_IN_EEPROM
#endif

// Setup the dummy bearer fast.
#define PROTOCOL_FAST_DUMMY_SETUP

// Use project specific LMX 4268 parameters.
#define PROTOCOL_PROJ_LMX_4268

// Make it possible to only use some carriers.
#define PROTOCOL_USED_ONLY_SOME_RFCARRIERS
/*--- #define ZERO_FREQ ---*/

// Don't make the preable shorter in testmode.
#define PROTOCOL_NO_PROLONGED_PREAMBLE_CHECK

// Enable BMC reset functions
#define PROTOCOL_STOP_MAC

// Receive proprietary information in locate accept.
//#define PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST

// Send IWU messages during location.
//#define PROTOCOL_SEND_IWU_INFO_DURING_LOCATE
#define PROTOCOL_NUMBER_OF_IWUS 6

// Use RF parameters from eeprom.
//#define PROTOCOL_RF_PARAMETERS_IN_EEPROM

// Use freq 10, -1, -2, -3 and -4 for RF tests.
//#define PROTOCOL_EXTENDED_FREQ

// Use a eeprom parameter to shift the frequency band
#define PROTOCOL_EXTENDED_FREQ_2

// If no free subscriptions, substitute the last subscription
//#define PROTOCOL_SUBSTITUTE_LAST_SUBSCRIPTION

// Enable Escape Pt broadcast
#define PROTOCOL_ESCAPE_PT

// Enable sync window handling, i.e. move the receive slot, so that the burst
// is received with no phase error.
#define PROTOCOL_SYNC_WINDOW_TIMING

// Enable repeater support.
#define PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE

// Enable GAP COMMON compability, i.e. send IWU messages during enrollment.
#define PROTOCOL_GAP_COMMON_COMPATIBLE

// Use PD6 as CLK100, used in USA DECT.
#define PROTOCOL_USE_PD6_AS_CLK100

// Use project specific parameters for the RF frontend
#define PROTOCOL_PROJECT_LMX_PARAMETERS

/****************************************************************************
* DSP Configuration
****************************************************************************/
// AUDIO_START_ADPCM, DIP/MAC execute A_NORM
#define AUDIO_START_ADPCM  {extern void build_fp_StartAdpcm(void); build_fp_StartAdpcm();}   


/*--- #define MAC_TRACE ---*/

//*********************************************************************
// Protocol config
//*********************************************************************
//#define PINDECODE
//#define PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_ACCEPT

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/


/****************************************************************************
*                           Global variables/const
****************************************************************************/


/****************************************************************************
*                             Function prototypes
****************************************************************************/


#endif
