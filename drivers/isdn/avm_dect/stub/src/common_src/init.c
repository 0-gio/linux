/****************************************************************************
*  Program/module: INIT.C                                                   *
*  Description:                                                             *
*                                                                           *
*  Programmer: RJE                                                          *
*  Created: 981222  10:00:00                                                *
*  Last update: 030822 11:26:43                                             *
*                                                                           *
*  All rights reserved RTX Telecom A/S, no copy/reuse allowed unless        *
*  written premission.                                                      *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
*                                                                            *
*                                                                           *
*                                                                           *
****************************************************************************/


/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   AES  $
$Date:   17 Oct 2006 10:13:24  $
$Revision:   1.8  $
$Modtime:   17 Oct 2006 10:08:40  $

*/
 
/****************************************************************************
*                              Include files                                *
****************************************************************************/

// Mandatory includes
#include <rtxdef.h>
#include <projcfg.h>
#include <osdef.h>
#include <interrup.h>
#include <portdef.h>
#include <serial.h>

// Kernel
#include <kernel.h>


// Interfaces
#include <Idspdrv.h>
#include <iError.h>
#include <eeprom.h>
#include <rf_def_fp.h>

/****************************************************************************
*                             Macro definitions                             *
****************************************************************************/

/****************************************************************************
*                                Enumerations                               *
****************************************************************************/

/****************************************************************************
*                              Type definitions                             *
****************************************************************************/

/****************************************************************************
*                              Global variables                             *
****************************************************************************/

/****************************************************************************
*                              Local variables                              *
****************************************************************************/

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/
void SetBandgapReg(uint8 Value);


/****************************************************************************
*                               Implementation                              *
****************************************************************************/

/*******************************************************************************
* Name      : InitIO                                                           *
*------------------------------------------------------------------------------*
* Description: Initialization of all IO ports and peripherial hardware in the  *
*              Base.                                                           *
*              The function is call from main() (after initialization of the   *
*              memory), just before the realtime kernel is started.            *
*******************************************************************************/
void InitIO(void) @ "LOWLEVELINIT"
{
   register uint16 w = __get_processor_register(Reg_PSR);
   __disable_interrupt();

   INT0_PRIORITY_REG = 0;
   INT1_PRIORITY_REG = 0;
   INT2_PRIORITY_REG = 0;
#if defined(SC14480) || defined(SC14488) || defined (SC14441)
   INT3_PRIORITY_REG = 0;
#endif
   __set_processor_register(Reg_PSR,w);

#if defined (SC14434)
   // Power On Ctrl, LDO1 = 2,5V
   BAT_CTRL_REG |= BIT0 | BIT12;
   SetClkDiv(SC144XX_CLK_DIV);
#elif defined(SC14480) || defined (SC14488) || defined (SC14441)
  // Power On Ctrl, LDO off
#if defined (SC14441)
   BAT_CTRL_REG |= BIT15;           //XTAL based according DC_FREQ
   BAT_CTRL_REG &= ~BIT14 & ~BIT13; // 1.152 MHz
   BAT_CTRL_REG |= BIT12;           // Used with large electrolitic capacitor 
   BAT_CTRL_REG &= ~BIT11;          // Continuous Mode
   BAT_CTRL_REG &= ~BIT10;          // Reduced loop gain
   BAT_CTRL_REG |= BIT9;            // Reduced loop gain
   BAT_CTRL_REG &= ~BIT8;           // signal DC_I = inductor current (step-up, boost) 
   BAT_CTRL_REG |= BIT7;            // signal DC_I = inductor current (step-up, boost) 
   TEST_CTRL4_REG |= BIT10;
   TEST_CTRL4_REG |= BIT7;
#else
   BAT_CTRL_REG = BIT0;
#endif
   CLK_AMBA_REG |= CLK_AMBA_SRAM1_EN;
   SET_CLK_AMBA_PCLK_DIV(1); /* max Geschwindigkeit */
   SET_CLK_AMBA_HCLK_DIV(1); /* max Geschwindigkeit */
#else
#error "init.c: unknown SC defined"
#endif

   // Program kernel timer and start
   TIMER1_RELOAD_M_REG = KERNEL_TICK;
   TIMER1_RELOAD_N_REG = KERNEL_TICK;
   TIMER_CTRL_REG |= TIMER1_RUN; // use clk_src 1.152 MHz and let timer run

#if defined (SC14434)
   /* BXTAL on P5[0] */
   P5_DIR_REG  |= 0x01; 
   P5_MODE_REG &= ~0x03;         
   P5_MODE_REG |= 0x01;          
#elif defined( SC14480) || defined (SC14488) || defined (SC14441)
   // Xtal out on P2[7]
   P2_MODE_REG |= P2_7_MODE_BXTAL;
   P2_DIR_REG |= P2_DIR_Px_7_DIR;
   CLK_AUX_REG |= BIT3;
   /* will be done with DIP Code RF_EN */
#endif
 
   DIP_CTRL_REG = BMCRESET;   // stop BMC before Dsp initialisation - 428 specific
  
   // Do not attempt to read from the EEPROM before this has EEPROM HW is initialized
#ifndef AVM_STUB
    /* to check */
   #ifndef PCCOMPILE
       EepromInit();
   #endif
#endif
#ifdef USE_SIGMA_DELTA
   spi_init_early( );
#endif
   #ifndef PCCOMPILE
   // Init DSP
   DspInit(TRUE);
   #endif

#ifndef AVM_STUB
   #ifndef PCCOMPILE
    // Keyboard hardware initialization
    KeyboardInitHw();
   #endif
#endif


    // LED port initialization
    //LED_REGISTRATION_init;
    //LED_MSG_INUSE_init;

#if !defined(AVM_STUB) || defined(AVM_PRODTEST)
   {
      uint8 bTmp;

      bTmp = EepromReadByte(EEPROM_INITIAL_TESTMODE);

      if(bTmp)
      {
         
         TestMode = TRUE;

         #ifdef USA_DECT
         if((bTmp == 0xfe) || (bTmp == 0xfd))
         {
            //P2_MODE_REG |= 0x20;
            //P2_DIR_REG |= 0x04;

            if(bTmp == 0xfd)
            {
               TestMode = FALSE;
            }
         }
         #endif
      }
   }
#endif
#if !defined(CODE_OVERLAY)
#ifdef AVM_STUB_DEBUG
   SerialInit (SERIAL_115200);
#endif
#endif
   // Init the BMC
//   build_fp_BmcInitialize();
}



/*******************************************************************************
* Name      : StartInterrupts                                                  *
*------------------------------------------------------------------------------*
* Description: Initialization of interrupt priorities and BMC/uC RAM           *
*******************************************************************************/
void init_StartInterrupts(void) @ "LOWLEVELINIT_2"
{
   RESET_INT_PENDING_REG = RESET_ALL_PENDING; // clr evt pending interrupts

   SET_TIM1_INT_PRIO(TIMER1_INTERRUPT_PRIORITY);
   STOPWATCHDOG(); /* avoid unknown external ref SET_FREEZE_REG in cstart.s45 */

#if defined(SC14480) || defined(SC14488) || defined (SC14441)
   P1_DIR_REG |= P1_DIR_Px_5_DIR;
   P1_SET_DATA_REG = BIT5;
#endif

   SetBandgapReg(EepromReadByte(EEPROM_BANDGAP));

   DspStartup();

}

/****************************************************************************
*  FUNCTION: ProjLowLevelInit
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Low level HW configuration. Setup of CS etc.
****************************************************************************/
#if 0
void ProjLowLevelInit(void) @ "LOWLEVELINIT"
{
#if defined(SC14434)
  // -------------------- AUX CS --------------------------------
  // Define memory map and speed of extern memory
  // Setup CS 

  if (ACS0_LOW_REG == 0x0080)
  {
    // Extern program access
    ACS0_HIGH_REG = 0xFF;   // Set 428 to use ACS0 chip select for addresses 80000-FFFFFF  
    ACS0_CTRL_REG = 0x0040; // Select 2 waitstates
  }
  else
  {
    // Intern program access -- do nothing
    ACS0_CTRL_REG = 0x0000; // Select 0 waitstates
  }
#endif
}
#endif


/****************************************************************************
*  FUNCTION: SetBandgapReg
*
*  INPUTS  : Value
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION: Adjusts BANDGAP_REG bit0-3 which must happen stepwise and
*               not faster than 100uS between each step (AN-D-064).
*               SystemTick is used for ensuring this delay so interrupts must be enabled.
****************************************************************************/

void SetBandgapReg(uint8 Value) @ "LOWLEVELINIT_2"
{
#ifndef PCCOMPILE
  extern volatile uint16 MailTimerTick;

  MailTimerTick = 0x00;

  if(Value > 0x0F)
  {
    Value=0x0F;
  }

  if((BANDGAP_REG & 0x0F) > Value)
  {
    while((BANDGAP_REG & 0x0F) > Value)
    {
      if(MailTimerTick > 0)
      {
        MailTimerTick = 0;
        BANDGAP_REG--;
      }
    }
  }
  else
  {
    while((BANDGAP_REG & 0x0F) < Value)
    {
      if(MailTimerTick > 0)
      {
        MailTimerTick = 0;
        BANDGAP_REG++;
      }
    }
  }
#endif
}


