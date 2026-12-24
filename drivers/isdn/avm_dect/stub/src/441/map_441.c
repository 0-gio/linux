/****************************************************************************
*  Program/file: Registers.c
*
*  Copyright (C) by RTX TELECOM A/S, Denmark.
*  These computer program listings and specifications, are the property of
*  RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
*  whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
*  Programmer: LKA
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

$Author:   LEH  $
$Date:   Apr 17 2008 14:12:16  $
$Revision:   1.2  $
$Modtime:   Apr 17 2008 14:11:46  $
$Archive:   J:/sw/Components/SOC/SC14480/vcs/Registers.c_v  $

*/


/****************************************************************************
*                               Include files
****************************************************************************/
#include <rtxdef.h>
#include <projcfg.h> 
#include <portdef.h>

/****************************************************************************
*                              Macro definitions
****************************************************************************/
#define SHIF(a) ((a)&0x0001?0: (a)&0x0002?1: (a)&0x0004?2: (a)&0x0008?3:\
                 (a)&0x0010?4: (a)&0x0020?5: (a)&0x0040?6: (a)&0x0080?7:\
                 (a)&0x0100?8: (a)&0x0200?9: (a)&0x0400?10:(a)&0x0800?11:\
                 (a)&0x1000?12:(a)&0x2000?13:(a)&0x4000?14: 15)

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/


/****************************************************************************
*                            Global variables/const
****************************************************************************/

/****************************************************************************
*                            Local variables/const
****************************************************************************/


/****************************************************************************
*                          Local Function prototypes
****************************************************************************/
/// For saving interrupt status, returned from \ref RsDisableInterrupts.
typedef unsigned short RsIntStatusType;

#pragma inline=forced
RsIntStatusType RsDisableInterrupts(void)
{
  RsIntStatusType saved = __get_processor_register(__PSR);
  __disable_interrupt();
  return saved;
}

#pragma inline=forced
void RsEnableInterrupts(RsIntStatusType Saved)
{
  if (Saved & __PSR_E)
  {
    __enable_interrupt();
  }
}



/****************************************************************************
*                                Implementation
****************************************************************************/



/****************************************************************************
*  FUNCTION: _SET_REG_BITFLD
*
*  INPUTS  : <n_Addr>   , register
*            <n_FldMask>, bit-field mask
*            <n_Value>  , bit-field value
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Interrupt safe function to set CLK_AMBA_REG.bitfield at runtime.
*                Ensures MEM_STROBE is zero before modifying the CLK_AMB_REG.
*  NOTES :
*     HCLK_DIV and PCLK_DIV must not be set at the same time
*     MEM_STROBE must be zero when changing HCLK_DIV (see tbl)
****************************************************************************/
void
_SET_REG_BITFLD(volatile rsuint16 *n_Addr, rsuint16 n_FldMask, rsuint16 n_Value)
{
  rsuint16 w;

  w= *n_Addr & ~n_FldMask |n_Value<<SHIF(n_FldMask);
  *n_Addr=w;
}



/****************************************************************************
*  FUNCTION: _SET_CLK_AMBA_BITFLD
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Interrupt safe function to set CLK_AMBA_REG.bitfield at runtime.
*                At the same time impl. required sw-workarounds
*  NOTES :
*     HCLK_DIV and PCLK_DIV must not be set at the same time
*     MEM_STROBE must be zero when changing HCLK_DIV (see tbl)
****************************************************************************/
void
_SET_CLK_AMBA_BITFLD(rsuint16 n_FldMask, rsuint16 n_Value)
{
  RsIntStatusType saved = RsDisableInterrupts();
  register rsuint16 MemStrobe;

  MemStrobe = CLK_AMBA_REG & CLK_AMBA_MEM_STROBE;
  CLK_AMBA_REG &= ~CLK_AMBA_MEM_STROBE;  // MEM_STROBE=0 , safe value
  SET_REG_BITFLD(CLK_AMBA_REG,n_FldMask,n_Value);
  if (n_FldMask!=CLK_AMBA_MEM_STROBE)
  {
    CLK_AMBA_REG |= MemStrobe;
  }
  RsEnableInterrupts(saved);
}


/****************************************************************************
*  FUNCTION: _SET_CLK_AMBA_HCLK_DIV
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Interrupt safe function to set CLK_AMBA_REG.HCLK DIV at runtime
*  NOTES :
*     Called from interrups so not using _SET_CLK_AMBA_BITFLD
*     HCLK_DIV and PCLK_DIV must not be set at the same time
*     MEM_STROBE must be zero when changing HCLK_DIV (see tbl
****************************************************************************/
void
_SET_CLK_AMBA_HCLK_DIV(rsuint8 n_Div)
{
  RsIntStatusType saved = RsDisableInterrupts();
  register rsuint16 lw;
  register rsuint16 MemStrobe;

  MemStrobe = CLK_AMBA_REG & CLK_AMBA_MEM_STROBE;
  CLK_AMBA_REG &= ~CLK_AMBA_MEM_STROBE;  // MEM_STROBE=0

  lw=CLK_AMBA_REG & ~CLK_AMBA_HCLK_DIV;
  lw|=n_Div;
  CLK_AMBA_REG=lw;
  CLK_AMBA_REG |= MemStrobe;
  RsEnableInterrupts(saved);
}




/****************************************************************************
*  FUNCTION: _SET_CLK_AMBA_HCLK_PRE
*
*  INPUTS  : none
*  OUTPUTS : none
*  RETURNS : none
*
*  DESCRIPTION : Interrupt safe function to set CLK_AMBA_REG.HCLK_PRE at runtime
*                Includes  sw-workaround for MEM_STROBE-bug
*   NOTES:
*                Called from interrups so not using _SET_CLK_AMBA_BITFLD
****************************************************************************/
void _SET_CLK_AMBA_HCLK_PRE(void)
{
  RsIntStatusType saved = RsDisableInterrupts();
#ifdef SC14480
  register CLK_AMBA_REG_type r;
  r.Value = CLK_AMBA_REG;
  CLK_AMBA_REG_bit.MEM_STROBE = 0;
#endif
  CLK_AMBA_REG_bit.HCLK_PRE = 1;
#ifdef SC14480
  CLK_AMBA_REG_bit.MEM_STROBE = r.MEM_STROBE;
#endif
  RsEnableInterrupts(saved);
}

void _CLR_CLK_AMBA_HCLK_PRE(void)
{
  RsIntStatusType saved = RsDisableInterrupts();
#ifdef SC14480
  register CLK_AMBA_REG_type r;
  r.Value = CLK_AMBA_REG;
  CLK_AMBA_REG_bit.MEM_STROBE = 0;
#endif
  CLK_AMBA_REG_bit.HCLK_PRE = 0;
#ifdef SC14480
  CLK_AMBA_REG_bit.MEM_STROBE = r.MEM_STROBE;
#endif
  RsEnableInterrupts(saved);
}

// End of file.

