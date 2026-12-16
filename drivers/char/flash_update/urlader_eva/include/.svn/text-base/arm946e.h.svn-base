/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _ARM_946_H_
#define _ARM_946_H_

#define MS_COUNT_ARM    24000

void GPIO_ClearBit(unsigned int Bit); 
void GPIO_SetBit(unsigned int Bit); 
void GPIO_SetInput(unsigned int Bit);
void GPIO_SetOutput(unsigned int Bit);
void GPIO_DisableFunc( unsigned int Bit );
void GPIO_EnableFunc( unsigned int Bit );
void GPIO_Disable(unsigned int MaskLow, unsigned int MaskHigh);
void GPIO_Enable(unsigned int MaskLow, unsigned int MaskHigh);

void GPIO_TestSerialDebug(int TestforDisable);

unsigned short Rnd(void);

int USB_Pullup_Enabled(void);
void UnsetUSBEnable(void); 
void SetUSBEnable(void);

void MPU_Init(void);
void MPU_CacheOn(void);
void MPU_CacheOff(void);
__inline__ void SDRAM_PeriodRefresh(void); 

#endif      /*--- #ifndef _ASSEMBLER_ ---*/
#endif      /*--- #ifndef _ARM_946_H_ ---*/
