/****************************************************************************
*  Program/module: PORTDEF.H                                                *
*  Description:                                                             *
*                                                                           *
*  Programmer: FM                                                           *
*  Created: 981222  10:00:00                                                *
*  Last update: 021003 15:32:08                                             *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
****************************************************************************/

/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   jbl  $
$Date:   27 Feb 2007 10:19:38  $
$Revision:   1.7  $
$Modtime:   27 Feb 2007 10:05:18  $

*/

#ifndef __PORTDEF_H
#define __PORTDEF_H
/****************************************************************************
*                              Include files                                *
****************************************************************************/
#if defined (__KERNEL__)
#else /*--- #if defined (__KERNEL__) ---*/
#if defined (SC14428)
#include <modules/port/428/map_428.h>
#include <modules/port/428/instr428.h>
#elif defined(SC14434)
#include <modules/port/434/map_434.h>
#include <modules/port/434/instr434.h>
#else
#include <modules/port/430/map_430.h>
#include <modules/port/430/instr430.h>
#endif

/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/

/***********************************************************************\
*  LED port configuration
\***********************************************************************/
// Registration LED
#define LED_REGISTRATION_port           P1_IN_OUT_DATA_REG
#define LED_REGISTRATION_dir            P1_DIR_REG
#define LED_REGISTRATION_bit            2
#define LED_REGISTRATION_port_active    CLR_PORT1 (LED_REGISTRATION_bit)
#define LED_REGISTRATION_port_inactive  SET_PORT1 (LED_REGISTRATION_bit)
#define LED_REGISTRATION_init           {P1_DIR_REG |= BIT2; LED_REGISTRATION_port_inactive;}


// Msg/Inuse LED:
#define LED_MSG_INUSE_port              P1_IN_OUT_DATA_REG
#define LED_MSG_INUSE_dir               P1_DIR_REG
#define LED_MSG_INUSE_bit               5
#define LED_MSG_INUSE_port_active       CLR_PORT1( LED_MSG_INUSE_bit )
#define LED_MSG_INUSE_port_inactive     SET_PORT1( LED_MSG_INUSE_bit )
#define LED_MSG_INUSE_init              {P1_DIR_REG |= BIT5; LED_MSG_INUSE_port_inactive;}


/***********************************************************************
  Fp Registration key
***********************************************************************/
#define REG_KEY_dir               P1_DIR_REG
#define REG_KEY_bit               0
#define REG_KEY_active            SET_PORT1( REG_KEY_bit )
#define REG_KEY_inactive          CLR_PORT1( REG_KEY_bit )
#define REG_KEY_get               (!GET_PORT1( REG_KEY_bit ))
#define INIT_REG_KEY_PORT         INPUT_PORT( REG_KEY_dir, REG_KEY_bit )


/***********************************************************************
 RF config
***********************************************************************/

#define RF_FRONTEND_TYPE_BITS    (BIT3|BIT2|BIT1|BIT0)                   // LMX4280, LMX4268, ....
#define RF_FRONTEND_VOLTAGE_BIT  BIT4                                    // LDO1 level 1.8V (0) or 2.5V (1)
#define RF_FRONTEND_UNUSED_BITS  (BIT7|BIT6|BIT5)
#define RF_FRONTEND_TYPE         (EEIR_VAL(Rf)&RF_FRONTEND_TYPE_BITS)
#define RF_FRONTEND_VOLTAGE      (EEIR_VAL(Rf)&RF_FRONTEND_VOLTAGE_BIT)
#define RF_FRONTEND_CFG          (EEIR_VAL(Rf))

/*   #define QUADRATUR_TUNE        1   // 1 = enabled

   #define RSSI_BIT            0x01

   #define SAMP_BIT            0x02
//   #define SAMP_REVERSED       0x01   // active low
   #define SAMP_REVERSED       0x00   // active high

   // also called DRON, reversed in the bmc program
   #define PLL_ON_BIT          0x04
//   #define PLLSW_BIT_REVERSED  0x01 // active low
   #define PLLSW_BIT_REVERSED  0x01 // active high

//   #define RF_ON_BIT           0x08
//   #define RFSW_REVERSED       0x00   // active high

   #define PA_ON_BIT           0x08
   #define PASW_REVERSED       0x00   // active high

   // Not used, but bit must be set.
   #define TRSW_BIT            0x40
   #define TRSW_REVERSED       0x00   // active high

   #define ANT_REVERSED        0x00   // active high

  #define ANT2_PD_PIN          4
  #define ANT2_BIT              (1<<ANT2_PD_PIN)
  #define ANT1_PD_PIN            5
  #define ANT1_BIT              (1<<ANT1_PD_PIN)
//#endif */



#ifdef _2_4_GHZ_
   #ifdef _RF_SOL3_
      #define RX_DSG_BIT_2G4          (0x02 | 0x08)
      #define RX_DSG_REVERSED_2G4     0x00   // active high

      #define INF_PLL_ON_BIT_2G4      0x04   // not used
      #define INF_PLLSW_BIT_REVERSED_2G4  0x00

      #define INF_RF_ON_BIT_2G4       0x02   // not used
      #define INF_RFSW_REVERSED_2G4   0x00

      #define INF_PA_ON_BIT_2G4       0x10
      #define INF_PASW_REVERSED_2G4   0x00   // active high

      #define INF_TRSW_BIT_2G4        0x20
      #define INF_TRSW_REVERSED_2G4   0x00   // active high
   #endif

   #define QUADRATUR_TUNE        1   // 1 = enabled

   #define RSSI_BIT_2G4            0x01

   #define SAMP_BIT_2G4            0x02
   #define SAMP_REVERSED_2G4       0x01   // active low

   #define PLL_ON_BIT_2G4          0x04
   #define PLLSW_BIT_REVERSED_2G4  0x01 // active low

   #define RF_ON_BIT_2G4           0x08
   #define RFSW_REVERSED_2G4       0x00   // active high

   #define PA_ON_BIT_2G4           0x10
   #define PASW_REVERSED_2G4       0x00   // active high

   #define TRSW_BIT_2G4            0x20
   #define TRSW_REVERSED_2G4       0x00   // active high

   #define ANT_REVERSED_2G4        0x00   // active high

   #define ANT2_PD_PIN_2G4            1
   #define ANT2_BIT_2G4            (1<<ANT2_PD_PIN_2G4)
   #define ANT1_PD_PIN_2G4            2
   #define ANT1_BIT_2G4            (1<<ANT1_PD_PIN_2G4)
#else
   #define RX_DSG_BIT          0x08
   #define RX_DSG_REVERSED     0x00   // active high

   #define INF_PLL_ON_BIT      0x04   // not used
   #define INF_PLLSW_BIT_REVERSED  0x00

   #define INF_RF_ON_BIT       0x02   // not used
   #define INF_RFSW_REVERSED   0x00

   #define INF_PA_ON_BIT       0x10
   #define INF_PASW_REVERSED   0x00   // active high

   #define INF_TRSW_BIT        0x20
   #define INF_TRSW_REVERSED   0x00   // active high

   // XXXXXXXXXXXXXXXXXXXXXXX
   #define ANT_REVERSED        0x00   // active high
   #define INF_ANT_REVERSED    0x00   // active low

   #define INF_ANT2_PD_PIN      1
   #define INF_ANT2_BIT          (1<<ANT2_PD_PIN)
   #define INF_ANT1_PD_PIN        7
   #define INF_ANT1_BIT          (1<<ANT1_PD_PIN)

   #define RSSI_BIT            0x01

   #define ANT2_PD_PIN          6
   #define ANT2_BIT              (1<<ANT2_PD_PIN)
   #define ANT1_PD_PIN            7
   #define ANT1_BIT              (1<<ANT1_PD_PIN)
   #define RX_ANT1_BIT          ANT1_BIT
   #define RX_ANT2_BIT          ANT2_BIT
   #define TX_ANT1_BIT          ANT1_BIT
   #define TX_ANT2_BIT          ANT2_BIT
#endif


/***********************************************************************\
*  PSTN-line 0  configuration
\***********************************************************************/

#define LINE_PORT_INIT

// HOOK port P10
#define LINE_HOOK_PORT_bit             1
#define LINE_HOOK_PORT_dir             P1_DIR_REG
#define LINE_HOOK_PORT_INIT            OUTPUT_PORT( LINE_HOOK_PORT_dir, LINE_HOOK_PORT_bit );LINE_HOOK_PORT_INACTIVE
#define LINE_HOOK_PORT_ACTIVE          SET_PORT1( LINE_HOOK_PORT_bit )
#define LINE_HOOK_PORT_INACTIVE        CLR_PORT1( LINE_HOOK_PORT_bit )

// PULSE port (REV_POL/PULSE) P23
#define LINE_LOWIMP_PORT_bit            3
#define LINE_LOWIMP_PORT_dir            P1_DIR_REG
#define LINE_LOWIMP_PORT_INIT           OUTPUT_PORT( LINE_LOWIMP_PORT_dir, LINE_LOWIMP_PORT_bit );LINE_LOWIMP_PORT_INACTIVE
#define LINE_LOWIMP_PORT_ACTIVE         SET_PORT1( LINE_LOWIMP_PORT_bit )
#define LINE_LOWIMP_PORT_INACTIVE       CLR_PORT1( LINE_LOWIMP_PORT_bit )

// CLIP_STATE port (CLIP_STATE/RELAY/EARTH) P25
#define LINE_CLIPIMP_PORT_bit           5
#define LINE_CLIPIMP_PORT_dir           P2_DIR_REG
#define LINE_CLIPIMP_PORT_INIT          OUTPUT_PORT( LINE_CLIPIMP_PORT_dir, LINE_CLIPIMP_PORT_bit );LINE_CLIPIMP_PORT_INACTIVE
#define LINE_CLIPIMP_PORT_ACTIVE        SET_PORT2( LINE_CLIPIMP_PORT_bit )
#define LINE_CLIPIMP_PORT_INACTIVE      CLR_PORT2( LINE_CLIPIMP_PORT_bit )

// RELAY port (CLIP_STATE/RELAY/EARTH) P25
#define LINE_RELAY_PORT_bit             5
#define LINE_RELAY_PORT_dir             P2_DIR_REG
#define LINE_RELAY_PORT_INIT            OUTPUT_PORT( LINE_RELAY_PORT_dir, LINE_RELAY_PORT_bit );LINE_RELAY_PORT_INACTIVE
#define LINE_RELAY_PORT_ACTIVE          SET_PORT2( LINE_RELAY_PORT_bit )
#define LINE_RELAY_PORT_INACTIVE        CLR_PORT2( LINE_RELAY_PORT_bit )

// EARTH port (CLIP_STATE/RELAY/EARTH) P25
#define LINE_EARTH_PORT_bit             5
#define LINE_EARTH_PORT_dir             P2_DIR_REG
#define LINE_EARTH_PORT_INIT            OUTPUT_PORT( LINE_EARTH_PORT_dir, LINE_EARTH_PORT_bit );LINE_EARTH_PORT_INACTIVE
#define LINE_EARTH_PORT_ACTIVE          SET_PORT2( LINE_EARTH_PORT_bit )
#define LINE_EARTH_PORT_INACTIVE        CLR_PORT2( LINE_EARTH_PORT_bit )

// LINESENSE port (LINESENSE/LINEAGC) ADC2
#define LI_POLA_ADC_ID                    ADC_ID0

// REV_POL port (REV_POL/PULSE) ADC0
#define LI_POLB_ADC_ID                    ADC_ID1

// LINEAGC port (LINESENSE/LINEAGC) ADC2
#define LI_LINEAGC_ADC_ID                 ADC_ID0


///////////////////////////////////////////////////
// Unused defines, included only for compilability
///////////////////////////////////////////////////
#define LINE_TEST_PORT_INIT
#define LINE_TEST_PORT_ACTIVE
#define LINE_TEST_PORT_INACTIVE

/***********************************************************************\
  Power on port
\***********************************************************************/

#define SET_POWER_ON_LATCH          (BAT_CTRL_REG |= 0x01)
#define CLR_POWER_ON_LATCH          (BAT_CTRL_REG &= ~0x01)

/***********************************************************************\
  SW reset
\***********************************************************************/


#endif /*--- #else ---*/ /*--- #if defined (__KERNEL__) ---*/
#endif //__PORTDEF_H
