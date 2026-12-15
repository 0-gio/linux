/****************************************************************************
*  Program/file: <FILENAME>
*   
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of 
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in 
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: <USER>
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


*/


/****************************************************************************
*                               Include files                                 
****************************************************************************/
#include <rtxdef.h>
#include <projcfg.h> 
#include <portdef.h>


/****************************************************************************
* Types
****************************************************************************/

/****************************************************************************
*                            Global variables/const                           
****************************************************************************/


/****************************************************************************
* Implementation
****************************************************************************/
/****************************************************************************
*  FUNCTION: SetClkDiv
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION :  Interrupt safe function to change CLK DIV at runtime
****************************************************************************/


// CLK_DIV_REG 
void SetClkDiv(uint16 div)
{
#ifndef PCCOMPILE
  register uint16 w = __get_processor_register(Reg_PSR); 
  DISABLE_INTERRUPTS; 
  /* Wenn PLL in bypass oder untere 3 Bit von div >= 2 (ist der Fall) */
  if ((!(CLK_CTRL_REG & CLK_CTRL_PLL_SCK)) || ((div & CLK_DIV_RATIO)>=CLK_DIV_PLL_ON_MIN))  
  { \
    CLK_DIV_REG_READ_ONLY=div;
    CR16_NOP();
    CR16_NOP();
    CR16_NOP();
    CR16_NOP();
  }
  __set_processor_register(Reg_PSR,w);
#endif //PCCOMPILE
}

void SetClkDivDyn(uint16 div)
{
  volatile uint16 i=0x0FFF;

  register uint16 w = __get_processor_register(Reg_PSR); 

  DISABLE_INTERRUPTS; 

  SET_CLK_CTRL_PLL_BYPASS_ON();
  CLK_CTRL_REG &=~(CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON); // power down PLL

  /*--- SerialPutString("SetClkDivDyn:CLK_CTRL_REG: %x\n", CLK_CTRL_REG ); ---*/
  if ((!(CLK_CTRL_REG & CLK_CTRL_PLL_SCK)) || ((div & CLK_DIV_RATIO)>=CLK_DIV_PLL_ON_MIN))  
  { \
    CLK_DIV_REG_READ_ONLY=div;
    /*--- SerialPutString("SetClkDivDyn: %x\n", div ); ---*/
    CR16_NOP();
    CR16_NOP();
    CR16_NOP();
    CR16_NOP();
  }

  CLK_CTRL_REG |=(CLK_CTRL_VCO_ON|CLK_CTRL_CP_ON);
  // Delay
  while(i--) {};
  SET_CLK_CTRL_PLL_BYPASS_OFF();

  __set_processor_register(Reg_PSR,w);
}
/****************************************************************************
*  FUNCTION: SetClkDivRatio
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Interrupt safe function to change CLK DIV at runtime
****************************************************************************/

void SetClkDivRatio(uint16 div)
{                
  #ifndef PCCOMPILE
  register uint16 wReg;
  register uint16 w = __get_processor_register(Reg_PSR);
  DISABLE_INTERRUPTS;
  wReg = (CLK_DIV_REG_READ_ONLY&~CLK_DIV_RATIO)|div ;
  if ((!(CLK_CTRL_REG & CLK_CTRL_PLL_SCK)) || ((div & CLK_DIV_RATIO)>=CLK_DIV_PLL_ON_MIN)) 
  {
    CLK_DIV_REG_READ_ONLY=wReg;
    CR16_NOP();
    CR16_NOP();
    CR16_NOP();
    CR16_NOP();
  }
  __set_processor_register(Reg_PSR,w);
#endif // PCCOMPILE
}

/****************************************************************************
*  End Of File
*****************************************************************************/








