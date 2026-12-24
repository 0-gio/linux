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

#define PROJCFG_FP_MAX_HANDSETS        6
#define PROJCFG_FP_DLC_INSTANCES       7
#define PROJCFG_FP_CC_INSTANCES        7
#define PROJCFG_FP_MM_INSTANCES        7

//#define FIXED_EMC  0x0002

// TPUI
#define DEFAULT_TPUI_0          0x00
#define DEFAULT_TPUI_1          0x11
#define DEFAULT_TPUI_2          0x00
#define DEFAULT_ULE_BASE_TPUI   0x0010

// Enable trace of DeRegistration
//#define TRACE_DISENROLL

// Enable preamble diversity.
#define PROTOCOL_PREAMBLE_DIVERSITY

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
#define PROTOCOL_BMC_CONFIG_IN_EEPROM

// Setup the dummy bearer fast.
#define PROTOCOL_FAST_DUMMY_SETUP

// Use project specific LMX 4268 parameters.
#define PROTOCOL_PROJ_LMX_4268

// Make it possible to only use some carriers.
#ifndef _5_8_GHZ_
   #define PROTOCOL_USED_ONLY_SOME_RFCARRIERS
#endif   

// Don't make the preable shorter in testmode.
#define PROTOCOL_NO_PROLONGED_PREAMBLE_CHECK

// Enable BMC reset functions
#define PROTOCOL_STOP_MAC

// Receive proprietary information in locate accept.
//#define PROTOCOL_ESCAPE_TO_PROPRIETARY_IN_LOCATE_REQUEST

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

// Eanble repeater support.
#define PROTOCOL_GAP_COMMON_REPEATER_COMPATIBLE

// Enable GAP COMMON compability, i.e. send IWU messages during enrollment.
#define PROTOCOL_GAP_COMMON_COMPATIBLE

// Use PD6 as CLK100, used in USA DECT.
#define PROTOCOL_USE_PD6_AS_CLK100

// Use project specific parameters for the RF frontend
#define PROTOCOL_PROJECT_LMX_PARAMETERS

#define PROTOCOL_SWISSVOICE_COMPATIBLE

//*********************************************************************
// 2g4 config
//*********************************************************************
#ifdef _2_4_GHZ_
   #define MAX_FREQ_ADJUST         0xfe
   #define MIN_FREQ_ADJUST         0x00

   #define BMC_CTRL_IV_NUM            4   // sizeof IV vector zero string
   #define BMC_CTRL_CK_NUM            0   // sizeof CK vector string

   #define ONLY_HS_DIVERSITY
   #ifdef  ONLY_HS_DIVERSITY
     #define FREQ_HOP_NUF              95   //  79
     #define SLOT_HOP_OFFSET           23
   #else
     #define FREQ_HOP_NUF              79
     #define SLOT_HOP_OFFSET            7
   #endif

   #define _NON_BLIND_SLOT_
   #define SLOTCOUNT                  4
   #define SLOTINCREMENT              1
   #ifndef PCCOMPILE
     #define BMC_TESTFREQUENCY     0xff
   #else
     #define BMC_TESTFREQUENCY     0xff
   #endif
   #define BAND_MODULATION_COMP
#endif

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

