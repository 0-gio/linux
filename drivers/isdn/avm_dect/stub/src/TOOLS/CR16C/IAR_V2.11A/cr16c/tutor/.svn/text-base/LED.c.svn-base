#include "iosc14428.h"

void main (void)
{ 
  unsigned int i=0;
  
  // devide the clock so that we are 
  // able to see the blinking
  CLK_DIV_REG_bit.CLK_DIV     = 0x08;
  
  // stop the watchdog so that we don't
  // get any reset
  SET_FREEZE_REG_bit.FRZ_WDOG = 0x01;

  // set bit 3 to output
  P0_DIR_REG_bit.P0_3_DIR = 1;
  
  // light the LED
  P0_IN_OUT_DATA_REG_bit.P0_3_DATA = 1;

  // loop for ever  
  for(;;)
  {
    // toggle the LED
    P0_IN_OUT_DATA_REG_bit.P0_3_DATA ^= 1;
        
    // delay 
    for(i=0; i<0xFFFF; ++i);
  }
}

