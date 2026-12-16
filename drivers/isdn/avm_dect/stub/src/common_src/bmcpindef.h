/****************************************************************************
*  Program/file: BMCP401.H
*  
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: FM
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
$Date:   13 Feb 2007 12:41:38  $
$Revision:   1.3  $
$Modtime:   08 Feb 2007 12:10:32  $
$Archive:   J:/sw/MODULES/Dect/Minigap/MACFP/NATIONAL/vcs/bmcpindef.h_v  $

*/

#ifndef __BMCPINDEF_H
#define __BMCPINDEF_H

// BMC Port definitions for simulation and decoding -- NOT for TARGET environment - which is defined in projcfg.h

  #define RSSI_BIT_NR         0
  #define RSSI_BIT_SIM        (0x01<<RSSI_BIT_NR)
  #define DIP_ADC_END_SIM     P_LDH,RSSI_BIT_SIM
  #define DIP_ADC_START_SIM   P_LDL,RSSI_BIT_SIM


  #define SAMP_BIT_NR         1
  #define SAMP_BIT_SIM        (0x01<<SAMP_BIT_NR)
  #define RDI_SAMPLE_SIM      P_LDH,SAMP_BIT_SIM
  #define RDI_HOLD_SIM        P_LDL,SAMP_BIT_SIM

  #define PLL_ON_BIT_NR       2
  #define PLL_ON_BIT_SIM      (0x01<<PLL_ON_BIT_NR)
  #define PLL_ON_SIM          P_LDH,PLL_ON_BIT_SIM
  #define PLL_OFF_SIM         P_LDL,PLL_ON_BIT_SIM

  #define RF_ON_BIT_NR        3
  #define RF_ON_BIT_SIM       (0x01<<RF_ON_BIT_NR)
  #define RF_ON_SIM           P_LDH,RF_ON_BIT_SIM
  #define RF_OFF_SIM          P_LDL,RF_ON_BIT_SIM

  #define PA_ON_BIT_NR        4
  #define PA_ON_BIT_SIM       (0x01<<PA_ON_BIT_NR)
  #define PA_ON_SIM           P_LDH,PA_ON_BIT_SIM
  #define PA_OFF_SIM          P_LDL,PA_ON_BIT_SIM

  #define TRSW_BIT_NR         5
  #define TRSW_BIT_SIM        (0x01<<TRSW_BIT_NR)
  #define TRSW_ON_SIM         P_LDH,TRSW_BIT_SIM
  #define TRSW_OFF_SIM        P_LDL,TRSW_BIT_SIM

  #ifdef _5_8_GHZ_
     #define RX_ANT2_PD_PIN_SIM     6
     #define RX_ANT1_PD_PIN_SIM     7
     #define TX_ANT2_PD_PIN_SIM     1
     #define TX_ANT1_PD_PIN_SIM     2
     #define RX_ANT2_BIT_SIM        (0x01<<RX_ANT2_PD_PIN_SIM)
     #define RX_ANT1_BIT_SIM        (0x01<<RX_ANT1_PD_PIN_SIM)
     #define TX_ANT2_BIT_SIM        (0x01<<TX_ANT2_PD_PIN_SIM)
     #define TX_ANT1_BIT_SIM        (0x01<<TX_ANT1_PD_PIN_SIM)
     #define SELECT_NEW_RX_ANT2_SIM P_LDH,RX_ANT2_BIT_SIM
     #define SELECT_NEW_RX_ANT1_SIM P_LDH,RX_ANT1_BIT_SIM
     #define SELECT_NEW_TX_ANT2_SIM P_LDH,TX_ANT2_BIT_SIM
     #define SELECT_NEW_TX_ANT1_SIM P_LDH,TX_ANT1_BIT_SIM
     #define ANT_OFF_SIM      P_LDL,(RX_ANT1_BIT_SIM|RX_ANT2_BIT_SIM|TX_ANT1_BIT_SIM|TX_ANT2_BIT_SIM)
  #else
     #define ANT2_PD_PIN_SIM     6
     #define ANT1_PD_PIN_SIM     7
     #define ANT2_BIT_SIM        (0x01<<ANT2_PD_PIN_SIM)
     #define ANT1_BIT_SIM        (0x01<<ANT1_PD_PIN_SIM)
     #define SELECT_NEW_ANT2_SIM P_LDH,ANT2_BIT_SIM
     #define SELECT_NEW_ANT1_SIM P_LDH,ANT1_BIT_SIM
     #define ANT12_OFF_SIM       P_LDL,(ANT1_BIT_SIM|ANT2_BIT_SIM)
  #endif

  #if defined(LMX4169_SINGLE_ENDED) || defined(LMX4169) || defined(LMX4180)
     // Inverted in 4169.
     #define PLLSTB_HIGH_SIM     MEN1N
     #define PLLSTB_LOW_SIM      MEN1
  #else
     #define PLLSTB_HIGH_SIM     MEN1
     #define PLLSTB_LOW_SIM      MEN1N
  #endif



#endif
