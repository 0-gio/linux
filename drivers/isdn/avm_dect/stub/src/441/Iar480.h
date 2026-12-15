/****************************************************************************
* Auto-generated file DO NOT EDIT!
* This file was created by GenHeaders.exe v1.02 by Leo Havmøller.
* Timestamp 20080204 16:19:45.
* 
* Copyright (C) by RTX TELECOM A/S, Denmark.
* These computer program listings and specifications, are the property of
* RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
* whole or in part without written permission from RTX TELECOM A/S, Denmark.
* 
****************************************************************************/

#ifndef REGS_IAR441_H
#define REGS_IAR441_H

/****************************************************************************
* Memory map.
****************************************************************************/

#define RAM_START           0x0000
#define RAM_END             0x3FFF
#define SHARED_RAM_START    0x10000
#define SHARED_RAM_END      0x17FFF
#define PROGRAM_START       0xF0000
#define PROGRAM_END         0x2EFFFF
#define BOOT_ROM_START      0xFEF000
#define BOOT_ROM_END        0xFEF7FF
#define INT_ACK_CR16_START  0xFFFC00
#define INT_ACK_CR16_END    0xFFFFFF
#define DIP_RAM_START       0x1000000
#define DIP_RAM_END         0x10001FF
#define DIP_RAM_2_START     0x1000200
#define DIP_RAM_2_END       0x10003FF
#define DSP_MC_RAM_START    0x1030000
#define DSP_MC_RAM_END      0x10307FF
#define DSP_MC_ROM_START    0x1040000
#define DSP_MC_ROM_END      0x104AFFF

/****************************************************************************
* CLK_AMBA_REG
****************************************************************************/

#define CLK_AMBA_REG_adr 0xFF4000

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short HCLK_DIV             : 3; // Bit 2-0
    unsigned short PCLK_DIV             : 2; // Bit 4-3
    unsigned short SRAM1_EN             : 1; // Bit 5
    unsigned short                      : 1; // Bit 6
    unsigned short MCRAM1_EN            : 1; // Bit 7
    unsigned short                      : 1; // Bit 8
    unsigned short HCLK_PRE             : 1; // Bit 9
#ifdef SC14480
    unsigned short MEM_STROBE           : 3; // Bit 12-10
#else
    unsigned short                      : 3; // Bit 12-10
#endif
#ifdef SC14441
    unsigned short HCLK_XTAL            : 1; /* bit 13 */ 
#endif
  };
} CLK_AMBA_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_AMBA_REG;
  struct
  {
    unsigned short HCLK_DIV             : 3; // Bit 2-0
    unsigned short PCLK_DIV             : 2; // Bit 4-3
    unsigned short SRAM1_EN             : 1; // Bit 5
    unsigned short                      : 1; // Bit 6
    unsigned short MCRAM1_EN            : 1; // Bit 7
    unsigned short                      : 1; // Bit 8
    unsigned short HCLK_PRE             : 1; // Bit 9
#ifdef SC14480
    unsigned short MEM_STROBE           : 3; // Bit 12-10
#else
    unsigned short                      : 1;
#endif
#ifdef SC14441
    unsigned short HCLK_XTAL            : 1; /* bit 13 */ 
#endif
  } CLK_AMBA_REG_bit;
} @ 0xFF4000;

#define CLK_AMBA_HCLK_DIV             0x0007 // Bit 2-0
#define CLK_AMBA_PCLK_DIV             0x0018 // Bit 4-3
#define CLK_AMBA_SRAM1_EN             0x0020 // Bit 5
#define CLK_AMBA_MCRAM1_EN            0x0080 // Bit 7
#define CLK_AMBA_HCLK_PRE             0x0200 // Bit 9
#define CLK_AMBA_MEM_STROBE           0x1C00 // Bit 12-10

/****************************************************************************
* CLK_CODEC_DIV_REG
****************************************************************************/

#define CLK_CODEC_DIV_REG_adr 0xFF4002

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CODEC_DIV            : 7; // Bit 6-0
    unsigned short CODEC_CLK_SEL        : 2; // Bit 8-7
  };
} CLK_CODEC_DIV_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_CODEC_DIV_REG;
  struct
  {
    unsigned short CODEC_DIV            : 7; // Bit 6-0
    unsigned short CODEC_CLK_SEL        : 2; // Bit 8-7
  } CLK_CODEC_DIV_REG_bit;
} @ 0xFF4002;

#define CLK_CODEC_DIV_CODEC_DIV            0x007F // Bit 6-0
#define CLK_CODEC_DIV_CODEC_CLK_SEL        0x0180 // Bit 8-7

/****************************************************************************
* CLK_CODEC_REG
****************************************************************************/

#define CLK_CODEC_REG_adr 0xFF4004

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLK_MAIN_SEL         : 2; // Bit 1-0
    unsigned short CLK_AD_SEL           : 2; // Bit 3-2
    unsigned short CLK_DA_CLASSD_SEL    : 2; // Bit 5-4
    unsigned short CLK_DA_LSR_SEL       : 2; // Bit 7-6
    unsigned short CLK_PCM_SEL          : 2; // Bit 9-8
    unsigned short CLK_MAIN_EN          : 1; // Bit 10
    unsigned short CLK_AD_EN            : 1; // Bit 11
    unsigned short CLK_DA_CLASSD_EN     : 1; // Bit 12
    unsigned short CLK_DA_LSR_EN        : 1; // Bit 13
    unsigned short CLK_PCM_EN           : 1; // Bit 14
  };
} CLK_CODEC_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_CODEC_REG;
  struct
  {
    unsigned short CLK_MAIN_SEL         : 2; // Bit 1-0
    unsigned short CLK_AD_SEL           : 2; // Bit 3-2
    unsigned short CLK_DA_CLASSD_SEL    : 2; // Bit 5-4
    unsigned short CLK_DA_LSR_SEL       : 2; // Bit 7-6
    unsigned short CLK_PCM_SEL          : 2; // Bit 9-8
    unsigned short CLK_MAIN_EN          : 1; // Bit 10
    unsigned short CLK_AD_EN            : 1; // Bit 11
    unsigned short CLK_DA_CLASSD_EN     : 1; // Bit 12
    unsigned short CLK_DA_LSR_EN        : 1; // Bit 13
    unsigned short CLK_PCM_EN           : 1; // Bit 14
  } CLK_CODEC_REG_bit;
} @ 0xFF4004;

#define CLK_CODEC_CLK_MAIN_SEL         0x0003 // Bit 1-0
#define CLK_CODEC_CLK_AD_SEL           0x000C // Bit 3-2
#define CLK_CODEC_CLK_DA_CLASSD_SEL    0x0030 // Bit 5-4
#define CLK_CODEC_CLK_DA_LSR_SEL       0x00C0 // Bit 7-6
#define CLK_CODEC_CLK_PCM_SEL          0x0300 // Bit 9-8
#define CLK_CODEC_CLK_MAIN_EN          0x0400 // Bit 10
#define CLK_CODEC_CLK_AD_EN            0x0800 // Bit 11
#define CLK_CODEC_CLK_DA_CLASSD_EN     0x1000 // Bit 12
#define CLK_CODEC_CLK_DA_LSR_EN        0x2000 // Bit 13
#define CLK_CODEC_CLK_PCM_EN           0x4000 // Bit 14

/****************************************************************************
* CLK_DSP_REG
****************************************************************************/

#define CLK_DSP_REG_adr 0xFF4006

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLK_DSP_DIV          : 3; // Bit 2-0
    unsigned short CLK_DSP_EN           : 1; // Bit 3
  };
} CLK_DSP_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_DSP_REG;
  struct
  {
    unsigned short CLK_DSP_DIV          : 3; // Bit 2-0
    unsigned short CLK_DSP_EN           : 1; // Bit 3
  } CLK_DSP_REG_bit;
} @ 0xFF4006;

#define CLK_DSP_CLK_DSP_DIV          0x0007 // Bit 2-0
#define CLK_DSP_CLK_DSP_EN           0x0008 // Bit 3

/****************************************************************************
* CLK_FREQ_TRIM_REG
****************************************************************************/

#define CLK_FREQ_TRIM_REG_adr 0xFF400A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short FINE_ADJ             : 8; // Bit 7-0
    unsigned short COARSE_ADJ           : 3; // Bit 10-8
  };
} CLK_FREQ_TRIM_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_FREQ_TRIM_REG;
  struct
  {
    unsigned short FINE_ADJ             : 8; // Bit 7-0
    unsigned short COARSE_ADJ           : 3; // Bit 10-8
  } CLK_FREQ_TRIM_REG_bit;
} @ 0xFF400A;

#define CLK_FREQ_TRIM_FINE_ADJ             0x00FF // Bit 7-0
#define CLK_FREQ_TRIM_COARSE_ADJ           0x0700 // Bit 10-8

/****************************************************************************
* CLK_PER_DIV_REG
****************************************************************************/

#define CLK_PER_DIV_REG_adr 0xFF400C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PER_DIV              : 7; // Bit 6-0
    unsigned short PER_CLK_SEL          : 2; // Bit 8-7
  };
} CLK_PER_DIV_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_PER_DIV_REG;
  struct
  {
    unsigned short PER_DIV              : 7; // Bit 6-0
    unsigned short PER_CLK_SEL          : 2; // Bit 8-7
  } CLK_PER_DIV_REG_bit;
} @ 0xFF400C;

#define CLK_PER_DIV_PER_DIV              0x007F // Bit 6-0
#define CLK_PER_DIV_PER_CLK_SEL          0x0180 // Bit 8-7

/****************************************************************************
* CLK_PER10_DIV_REG
****************************************************************************/

#define CLK_PER10_DIV_REG_adr 0xFF400E

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PER10_DIV            : 3; // Bit 2-0
    unsigned short PER10_CLK_SEL        : 2; // Bit 4-3
    unsigned short PER20_DIV            : 3; // Bit 7-5
  };
} CLK_PER10_DIV_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_PER10_DIV_REG;
  struct
  {
    unsigned short PER10_DIV            : 3; // Bit 2-0
    unsigned short PER10_CLK_SEL        : 2; // Bit 4-3
    unsigned short PER20_DIV            : 3; // Bit 7-5
    unsigned short QSPI_DIV             : 2; // Bit 9-8
  } CLK_PER10_DIV_REG_bit;
} @ 0xFF400E;

#define CLK_PER10_DIV_PER10_DIV            0x0007 // Bit 2-0
#define CLK_PER10_DIV_PER10_CLK_SEL        0x0018 // Bit 4-3
#define CLK_PER10_DIV_PER20_DIV            0x00E0 // Bit 7-5

/****************************************************************************
* CLK_PLL_CTRL_REG
****************************************************************************/

#define CLK_PLL_CTRL_REG_adr 0xFF4010

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TESTMODE_SEL         : 1; // Bit 0
    unsigned short CP_ON                : 1; // Bit 1
    unsigned short PLL_OUT_DIV          : 1; // Bit 2
    unsigned short PLL_CLK_SEL          : 1; // Bit 3
    unsigned short VCO_ON               : 1; // Bit 4
    unsigned short                      : 1; // Bit 5
    unsigned short HF_SEL               : 1; // Bit 6
    unsigned short PLL_DIP_DIV          : 4; // Bit 10-7
    unsigned short DYN_SW               : 1; // Bit 11
    unsigned short DIV2_CLK_SEL         : 1; // Bit 12
  };
} CLK_PLL_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_PLL_CTRL_REG;
  struct
  {
    unsigned short TESTMODE_SEL         : 1; // Bit 0
    unsigned short CP_ON                : 1; // Bit 1
    unsigned short PLL_OUT_DIV          : 1; // Bit 2
    unsigned short PLL_CLK_SEL          : 1; // Bit 3
    unsigned short VCO_ON               : 1; // Bit 4
    unsigned short                      : 1; // Bit 5
    unsigned short HF_SEL               : 1; // Bit 6
    unsigned short PLL_DIP_DIV          : 4; // Bit 10-7
    unsigned short DYN_SW               : 1; // Bit 11
    unsigned short DIV2_CLK_SEL         : 1; // Bit 12
  } CLK_PLL_CTRL_REG_bit;
} @ 0xFF4010;

#define CLK_PLL_CTRL_TESTMODE_SEL         0x0001 // Bit 0
#define CLK_PLL_CTRL_CP_ON                0x0002 // Bit 1
#define CLK_PLL_CTRL_PLL_OUT_DIV          0x0004 // Bit 2
#define CLK_PLL_CTRL_PLL_CLK_SEL          0x0008 // Bit 3
#define CLK_PLL_CTRL_VCO_ON               0x0010 // Bit 4
#define CLK_PLL_CTRL_HF_SEL               0x0040 // Bit 6
#define CLK_PLL_CTRL_PLL_DIP_DIV          0x0780 // Bit 10-7
#define CLK_PLL_CTRL_DYN_SW               0x0800 // Bit 11
#define CLK_PLL_CTRL_DIV2_CLK_SEL         0x1000 // Bit 12

/****************************************************************************
* CLK_PLL_DIV_REG
****************************************************************************/

#define CLK_PLL_DIV_REG_adr 0xFF4012

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short XD1                  : 2; // Bit 1-0
    unsigned short VD1                  : 3; // Bit 4-2
  };
} CLK_PLL_DIV_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_PLL_DIV_REG;
  struct
  {
    unsigned short XD1                  : 2; // Bit 1-0
    unsigned short VD1                  : 3; // Bit 4-2
  } CLK_PLL_DIV_REG_bit;
} @ 0xFF4012;

#define CLK_PLL_DIV_XD1                  0x0003 // Bit 1-0
#define CLK_PLL_DIV_VD1                  0x001C // Bit 4-2

/****************************************************************************
* CLK_XTAL_CTRL_REG
****************************************************************************/

#define CLK_XTAL_CTRL_REG_adr 0xFF4018

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short OSC300KHZ            : 1; // Bit 0
    unsigned short XTAL_DIV             : 1; // Bit 1
  };
} CLK_XTAL_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_XTAL_CTRL_REG;
  struct
  {
    unsigned short OSC300KHZ            : 1; // Bit 0
    unsigned short XTAL_DIV             : 1; // Bit 1
  } CLK_XTAL_CTRL_REG_bit;
} @ 0xFF4018;

#define CLK_XTAL_CTRL_OSC300KHZ            0x0001 // Bit 0
#define CLK_XTAL_CTRL_XTAL_DIV             0x0002 // Bit 1

/****************************************************************************
* CLK_AUX_REG
****************************************************************************/

#define CLK_AUX_REG_adr 0xFF401A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 3; // Bit 2-0
    unsigned short BXTAL_EN             : 2; // Bit 4-3
    unsigned short OWI_DIV              : 2; // Bit 6-5
    unsigned short OWI_SEL              : 1; // Bit 7
    unsigned short XDIV                 : 1; // Bit 8
  };
} CLK_AUX_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_AUX_REG;
  struct
  {
    unsigned short                      : 3; // Bit 2-0
    unsigned short BXTAL_EN             : 2; // Bit 4-3
    unsigned short OWI_DIV              : 2; // Bit 6-5
    unsigned short OWI_SEL              : 1; // Bit 7
    unsigned short XDIV                 : 1; // Bit 8
  } CLK_AUX_REG_bit;
} @ 0xFF401A;

#define CLK_AUX_BXTAL_EN             0x0018 // Bit 4-3
#define CLK_AUX_OWI_DIV              0x0060 // Bit 6-5
#define CLK_AUX_OWI_SEL              0x0080 // Bit 7
#define CLK_AUX_XDIV                 0x0100 // Bit 8


/****************************************************************************
* CLK_PCM_DIV_REG
****************************************************************************/

#define CLK_PCM_DIV_REG_adr 0xFF401C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PCM_DIV              : 7;
    unsigned short PCM_CLK_SEL          : 2;
    unsigned short PCM_STEP             : 4;
  };
} CLK_PCM_DIV_REG_type;

__root __no_init volatile union
{
  unsigned short CLK_PCM_DIV_REG;
  struct
  {
    unsigned short PCM_DIV              : 7;
    unsigned short PCM_CLK_SEL          : 2;
    unsigned short PCM_STEP             : 4;
  } CLK_PCM_DIV_REG_bit;
} @ 0xFF401C;

#define CLK_PCM_DIV_PCM_DIV          0x007f
#define CLK_PCM_DIV_PCM_CLK_SEL      0x0180
#define CLK_PCM_DIV_PCM_STEP         0x1e00

/****************************************************************************
* DMA0_A_STARTL_REG
****************************************************************************/

#define DMA0_A_STARTL_REG_adr 0xFF4400

__root __no_init volatile unsigned short DMA0_A_STARTL_REG @ 0xFF4400;

/****************************************************************************
* DMA0_A_STARTH_REG
****************************************************************************/

#define DMA0_A_STARTH_REG_adr 0xFF4402

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  };
} DMA0_A_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA0_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  } DMA0_A_STARTH_REG_bit;
} @ 0xFF4402;

#define DMA0_A_STARTH_DMAx_A_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA0_B_STARTL_REG
****************************************************************************/

#define DMA0_B_STARTL_REG_adr 0xFF4404

__root __no_init volatile unsigned short DMA0_B_STARTL_REG @ 0xFF4404;

/****************************************************************************
* DMA0_B_STARTH_REG
****************************************************************************/

#define DMA0_B_STARTH_REG_adr 0xFF4406

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  };
} DMA0_B_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA0_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  } DMA0_B_STARTH_REG_bit;
} @ 0xFF4406;

#define DMA0_B_STARTH_DMAx_B_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA0_INT_REG
****************************************************************************/

#define DMA0_INT_REG_adr 0xFF4408

__root __no_init volatile unsigned short DMA0_INT_REG @ 0xFF4408;

/****************************************************************************
* DMA0_LEN_REG
****************************************************************************/

#define DMA0_LEN_REG_adr 0xFF440A

__root __no_init volatile unsigned short DMA0_LEN_REG @ 0xFF440A;

/****************************************************************************
* DMA0_CTRL_REG
****************************************************************************/

#define DMA0_CTRL_REG_adr 0xFF440C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
  };
} DMA0_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DMA0_CTRL_REG;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
  } DMA0_CTRL_REG_bit;
} @ 0xFF440C;

#define DMA0_CTRL_DMA_ON               0x0001 // Bit 0
#define DMA0_CTRL_BW                   0x0006 // Bit 2-1
#define DMA0_CTRL_DINT_MODE            0x0008 // Bit 3
#define DMA0_CTRL_DREQ_MODE            0x0010 // Bit 4
#define DMA0_CTRL_BINC                 0x0020 // Bit 5
#define DMA0_CTRL_AINC                 0x0040 // Bit 6
#define DMA0_CTRL_CIRCULAR             0x0080 // Bit 7
#define DMA0_CTRL_DMA_PRIO             0x0300 // Bit 9-8

/****************************************************************************
* DMA0_IDX_REG
****************************************************************************/

#define DMA0_IDX_REG_adr 0xFF440E

__root __no_init volatile unsigned short DMA0_IDX_REG @ 0xFF440E;

/****************************************************************************
* DMA1_A_STARTL_REG
****************************************************************************/

#define DMA1_A_STARTL_REG_adr 0xFF4410

__root __no_init volatile unsigned short DMA1_A_STARTL_REG @ 0xFF4410;

/****************************************************************************
* DMA1_A_STARTH_REG
****************************************************************************/

#define DMA1_A_STARTH_REG_adr 0xFF4412

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  };
} DMA1_A_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA1_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  } DMA1_A_STARTH_REG_bit;
} @ 0xFF4412;

#define DMA1_A_STARTH_DMAx_A_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA1_B_STARTL_REG
****************************************************************************/

#define DMA1_B_STARTL_REG_adr 0xFF4414

__root __no_init volatile unsigned short DMA1_B_STARTL_REG @ 0xFF4414;

/****************************************************************************
* DMA1_B_STARTH_REG
****************************************************************************/

#define DMA1_B_STARTH_REG_adr 0xFF4416

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  };
} DMA1_B_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA1_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  } DMA1_B_STARTH_REG_bit;
} @ 0xFF4416;

#define DMA1_B_STARTH_DMAx_B_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA1_INT_REG
****************************************************************************/

#define DMA1_INT_REG_adr 0xFF4418

__root __no_init volatile unsigned short DMA1_INT_REG @ 0xFF4418;

/****************************************************************************
* DMA1_LEN_REG
****************************************************************************/

#define DMA1_LEN_REG_adr 0xFF441A

__root __no_init volatile unsigned short DMA1_LEN_REG @ 0xFF441A;

/****************************************************************************
* DMA1_CTRL_REG
****************************************************************************/

#define DMA1_CTRL_REG_adr 0xFF441C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
    unsigned short DMA_IDLE             : 1; /* bit 10 */ 
    unsigned short DMA_INIT             : 1; /* bit 11 */ 
  };
} DMA1_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DMA1_CTRL_REG;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
    unsigned short DMA_IDLE             : 1; /* bit 10 */ 
    unsigned short DMA_INIT             : 1; /* bit 11 */ 
  } DMA1_CTRL_REG_bit;
} @ 0xFF441C;

#define DMA1_CTRL_DMA_ON               0x0001 // Bit 0
#define DMA1_CTRL_BW                   0x0006 // Bit 2-1
#define DMA1_CTRL_DINT_MODE            0x0008 // Bit 3
#define DMA1_CTRL_DREQ_MODE            0x0010 // Bit 4
#define DMA1_CTRL_BINC                 0x0020 // Bit 5
#define DMA1_CTRL_AINC                 0x0040 // Bit 6
#define DMA1_CTRL_CIRCULAR             0x0080 // Bit 7
#define DMA1_CTRL_DMA_PRIO             0x0300 // Bit 9-8

/****************************************************************************
* DMA1_IDX_REG
****************************************************************************/

#define DMA1_IDX_REG_adr 0xFF441E

__root __no_init volatile unsigned short DMA1_IDX_REG @ 0xFF441E;

/****************************************************************************
* DMA2_A_STARTL_REG
****************************************************************************/

#define DMA2_A_STARTL_REG_adr 0xFF4420

__root __no_init volatile unsigned short DMA2_A_STARTL_REG @ 0xFF4420;

/****************************************************************************
* DMA2_A_STARTH_REG
****************************************************************************/

#define DMA2_A_STARTH_REG_adr 0xFF4422

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  };
} DMA2_A_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA2_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  } DMA2_A_STARTH_REG_bit;
} @ 0xFF4422;

#define DMA2_A_STARTH_DMAx_A_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA2_B_STARTL_REG
****************************************************************************/

#define DMA2_B_STARTL_REG_adr 0xFF4424

__root __no_init volatile unsigned short DMA2_B_STARTL_REG @ 0xFF4424;

/****************************************************************************
* DMA2_B_STARTH_REG
****************************************************************************/

#define DMA2_B_STARTH_REG_adr 0xFF4426

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  };
} DMA2_B_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA2_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  } DMA2_B_STARTH_REG_bit;
} @ 0xFF4426;

#define DMA2_B_STARTH_DMAx_B_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA2_INT_REG
****************************************************************************/

#define DMA2_INT_REG_adr 0xFF4428

__root __no_init volatile unsigned short DMA2_INT_REG @ 0xFF4428;

/****************************************************************************
* DMA2_LEN_REG
****************************************************************************/

#define DMA2_LEN_REG_adr 0xFF442A

__root __no_init volatile unsigned short DMA2_LEN_REG @ 0xFF442A;

/****************************************************************************
* DMA2_CTRL_REG
****************************************************************************/

#define DMA2_CTRL_REG_adr 0xFF442C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
  };
} DMA2_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DMA2_CTRL_REG;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
  } DMA2_CTRL_REG_bit;
} @ 0xFF442C;

#define DMA2_CTRL_DMA_ON               0x0001 // Bit 0
#define DMA2_CTRL_BW                   0x0006 // Bit 2-1
#define DMA2_CTRL_DINT_MODE            0x0008 // Bit 3
#define DMA2_CTRL_DREQ_MODE            0x0010 // Bit 4
#define DMA2_CTRL_BINC                 0x0020 // Bit 5
#define DMA2_CTRL_AINC                 0x0040 // Bit 6
#define DMA2_CTRL_CIRCULAR             0x0080 // Bit 7
#define DMA2_CTRL_DMA_PRIO             0x0300 // Bit 9-8

/****************************************************************************
* DMA2_IDX_REG
****************************************************************************/

#define DMA2_IDX_REG_adr 0xFF442E

__root __no_init volatile unsigned short DMA2_IDX_REG @ 0xFF442E;

/****************************************************************************
* DMA3_A_STARTL_REG
****************************************************************************/

#define DMA3_A_STARTL_REG_adr 0xFF4430

__root __no_init volatile unsigned short DMA3_A_STARTL_REG @ 0xFF4430;

/****************************************************************************
* DMA3_A_STARTH_REG
****************************************************************************/

#define DMA3_A_STARTH_REG_adr 0xFF4432

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  };
} DMA3_A_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA3_A_STARTH_REG;
  struct
  {
    unsigned short DMAx_A_STARTH        : 9; // Bit 8-0
  } DMA3_A_STARTH_REG_bit;
} @ 0xFF4432;

#define DMA3_A_STARTH_DMAx_A_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA3_B_STARTL_REG
****************************************************************************/

#define DMA3_B_STARTL_REG_adr 0xFF4434

__root __no_init volatile unsigned short DMA3_B_STARTL_REG @ 0xFF4434;

/****************************************************************************
* DMA3_B_STARTH_REG
****************************************************************************/

#define DMA3_B_STARTH_REG_adr 0xFF4436

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  };
} DMA3_B_STARTH_REG_type;

__root __no_init volatile union
{
  unsigned short DMA3_B_STARTH_REG;
  struct
  {
    unsigned short DMAx_B_STARTH        : 9; // Bit 8-0
  } DMA3_B_STARTH_REG_bit;
} @ 0xFF4436;

#define DMA3_B_STARTH_DMAx_B_STARTH        0x01FF // Bit 8-0

/****************************************************************************
* DMA3_INT_REG
****************************************************************************/

#define DMA3_INT_REG_adr 0xFF4438

__root __no_init volatile unsigned short DMA3_INT_REG @ 0xFF4438;

/****************************************************************************
* DMA3_LEN_REG
****************************************************************************/

#define DMA3_LEN_REG_adr 0xFF443A

__root __no_init volatile unsigned short DMA3_LEN_REG @ 0xFF443A;

/****************************************************************************
* DMA3_CTRL_REG
****************************************************************************/

#define DMA3_CTRL_REG_adr 0xFF443C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
  };
} DMA3_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DMA3_CTRL_REG;
  struct
  {
    unsigned short DMA_ON               : 1; // Bit 0
    unsigned short BW                   : 2; // Bit 2-1
    unsigned short DINT_MODE            : 1; // Bit 3
    unsigned short DREQ_MODE            : 1; // Bit 4
    unsigned short BINC                 : 1; // Bit 5
    unsigned short AINC                 : 1; // Bit 6
    unsigned short CIRCULAR             : 1; // Bit 7
    unsigned short DMA_PRIO             : 2; // Bit 9-8
  } DMA3_CTRL_REG_bit;
} @ 0xFF443C;

#define DMA3_CTRL_DMA_ON               0x0001 // Bit 0
#define DMA3_CTRL_BW                   0x0006 // Bit 2-1
#define DMA3_CTRL_DINT_MODE            0x0008 // Bit 3
#define DMA3_CTRL_DREQ_MODE            0x0010 // Bit 4
#define DMA3_CTRL_BINC                 0x0020 // Bit 5
#define DMA3_CTRL_AINC                 0x0040 // Bit 6
#define DMA3_CTRL_CIRCULAR             0x0080 // Bit 7
#define DMA3_CTRL_DMA_PRIO             0x0300 // Bit 9-8

/****************************************************************************
* DMA3_IDX_REG
****************************************************************************/

#define DMA3_IDX_REG_adr 0xFF443E

__root __no_init volatile unsigned short DMA3_IDX_REG @ 0xFF443E;

/****************************************************************************
* TEST_ENV_REG
****************************************************************************/

#define TEST_ENV_REG_adr 0xFF4800

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short BOOT                 : 1; // Bit 0
    unsigned short                      : 1; // Bit 1
    unsigned short ENV_SDI_W            : 1; // Bit 2
    unsigned short                      : 1; // Bit 3
    unsigned short ENV_SDI              : 1; // Bit 4
    unsigned short ENV_REG7_5           : 3; // Bit 7-5
  };
} TEST_ENV_REG_type;

__root __no_init volatile union
{
  unsigned short TEST_ENV_REG;
  struct
  {
    unsigned short BOOT                 : 1; // Bit 0
    unsigned short                      : 1; // Bit 1
    unsigned short ENV_SDI_W            : 1; // Bit 2
    unsigned short                      : 1; // Bit 3
    unsigned short ENV_SDI              : 1; // Bit 4
    unsigned short ENV_REG7_5           : 3; // Bit 7-5
  } TEST_ENV_REG_bit;
} @ 0xFF4800;

#define TEST_ENV_BOOT                 0x0001 // Bit 0
#define TEST_ENV_ENV_SDI_W            0x0004 // Bit 2
#define TEST_ENV_ENV_SDI              0x0010 // Bit 4
#define TEST_ENV_ENV_REG7_5           0x00E0 // Bit 7-5

/****************************************************************************
* TEST_CTRL_REG
****************************************************************************/

#define TEST_CTRL_REG_adr 0xFF4802

__root __no_init volatile unsigned short TEST_CTRL_REG @ 0xFF4802;

/****************************************************************************
* TEST_CTRL2_REG
****************************************************************************/

#define TEST_CTRL2_REG_adr 0xFF4804

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 1; // Bit 0
    unsigned short T2_FRZ_DIS           : 1; // Bit 1
    unsigned short BXTAL_DIV            : 1; // Bit 2
  };
} TEST_CTRL2_REG_type;

__root __no_init volatile union
{
  unsigned short TEST_CTRL2_REG;
  struct
  {
    unsigned short                      : 1; // Bit 0
    unsigned short T2_FRZ_DIS           : 1; // Bit 1
    unsigned short BXTAL_DIV            : 1; // Bit 2
  } TEST_CTRL2_REG_bit;
} @ 0xFF4804;

#define TEST_CTRL2_T2_FRZ_DIS           0x0002 // Bit 1
#define TEST_CTRL2_BXTAL_DIV            0x0004 // Bit 2

/****************************************************************************
* BANDGAP_REG
****************************************************************************/

#define BANDGAP_REG_adr 0xFF4810

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short BANDGAP_VI           : 4; // Bit 3-0
    unsigned short BANDGAP_VIT          : 2; // Bit 5-4
    unsigned short BANDGAP_I            : 3; // Bit 8-6
  };
} BANDGAP_REG_type;

__root __no_init volatile union
{
  unsigned short BANDGAP_REG;
  struct
  {
    unsigned short BANDGAP_VI           : 4; // Bit 3-0
    unsigned short BANDGAP_VIT          : 2; // Bit 5-4
    unsigned short BANDGAP_I            : 3; // Bit 8-6
  } BANDGAP_REG_bit;
} @ 0xFF4810;

#define BANDGAP_BANDGAP_VI           0x000F // Bit 3-0
#define BANDGAP_BANDGAP_VIT          0x0030 // Bit 5-4
#define BANDGAP_BANDGAP_I            0x01C0 // Bit 8-6

/****************************************************************************
* BAT_CTRL_REG
****************************************************************************/

#define BAT_CTRL_REG_adr 0xFF4812

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short REG_ON               : 1; // Bit 0
    unsigned short LDORF_ON             : 1; // Bit 1
    unsigned short LDORF_LEVEL          : 2; // Bit 3-2
  };
} BAT_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short BAT_CTRL_REG;
  struct
  {
    unsigned short REG_ON               : 1; // Bit 0
    unsigned short LDORF_ON             : 1; // Bit 1
    unsigned short LDORF_LEVEL          : 2; // Bit 3-2
  } BAT_CTRL_REG_bit;
} @ 0xFF4812;

#define BAT_CTRL_REG_ON               0x0001 // Bit 0
#define BAT_CTRL_LDORF_ON             0x0002 // Bit 1
#define BAT_CTRL_LDORF_LEVEL_30       0x000C // Bit 3-2
#define BAT_CTRL_LDORF_LEVEL_25       0x0004 // Bit 3-2
#define BAT_CTRL_LDORF_LEVEL_20       0x000C // Bit 3-2
#define BAT_CTRL_LDORF_LEVEL_18       0x0000 // Bit 3-2
#define BAT_CTRL_VBATC_LEVEL_200      0x0030 // Bit 5-4
#define BAT_CTRL_VBATC_LEVEL_206      0x0020 // Bit 5-4
#define BAT_CTRL_VBATC_LEVEL_212      0x0010 // Bit 5-4
#define BAT_CTRL_VBATC_LEVEL_218      0x0000 // Bit 5-4
#define BAT_CTRL_VBATC_OUTPUT         0x0040 // Bit 6
#define BAT_CTRL_DC_ON_BOOST          0x0100 // Bit 8-7
#define BAT_CTRL_DC_ON_BUCK           0x0080 // Bit 8-7
#define BAT_CTRL_DC_ON_STARTUP        0x0180 // Bit 8-7
#define BAT_CTRL_DC_OFF               0x0000 // Bit 8-7
#define BAT_CTRL_DC_MODE_2_NORM       0x0000 // Bit 10-9
#define BAT_CTRL_DC_MODE_2_REDUCED    0x0200 // Bit 10-9
#define BAT_CTRL_DC_MODE_2_LOWEST     0x0400 // Bit 10-9
#define BAT_CTRL_DC_MODE_2_HIGHEST    0x0600 // Bit 10-9
#define BAT_CTRL_DC_HYST              0x0800 // Bit 11
#define BAT_CTRL_DC_MODE_1            0x1000 // Bit 12
#define BAT_CTRL_DC_FREQ_1152         0x0000 // Bit 14-13
#define BAT_CTRL_DC_FREQ_576          0x2000 // Bit 14-13
#define BAT_CTRL_DC_FREQ_288          0x4000 // Bit 14-13
#define BAT_CTRL_DC_FREQ_115          0x6000 // Bit 14-13
#define BAT_CTRL_DC_CLK_SEL           0x8000 // Bit 15



/****************************************************************************
* BAT_CTRL2_REG
****************************************************************************/

#define BAT_CTRL2_REG_adr 0xFF4814

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CHARGE_LEVEL         : 5; // Bit 4-0
    unsigned short CHARGE_ON            : 1; // Bit 5
    unsigned short NTC_DISABLE          : 1; // Bit 6
    unsigned short                      : 1; // Bit 7
    unsigned short CHARGE_CUR           : 3; // Bit 10-8
    unsigned short SOC_ON               : 1; // Bit 11
    unsigned short SOC_CAL              : 1; // Bit 12
    unsigned short SOC_TEST1            : 1; // Bit 13
    unsigned short SOC_TEST2            : 1; // Bit 14
  };
} BAT_CTRL2_REG_type;

__root __no_init volatile union
{
  unsigned short BAT_CTRL2_REG;
  struct
  {
    unsigned short CHARGE_LEVEL         : 5; // Bit 4-0
    unsigned short CHARGE_ON            : 1; // Bit 5
    unsigned short NTC_DISABLE          : 1; // Bit 6
    unsigned short                      : 1; // Bit 7
    unsigned short CHARGE_CUR           : 3; // Bit 10-8
    unsigned short SOC_ON               : 1; // Bit 11
    unsigned short SOC_CAL              : 1; // Bit 12
    unsigned short SOC_TEST1            : 1; // Bit 13
    unsigned short SOC_TEST2            : 1; // Bit 14
  } BAT_CTRL2_REG_bit;
} @ 0xFF4814;

#define BAT_CTRL2_CHARGE_LEVEL         0x001F // Bit 4-0
#define BAT_CTRL2_CHARGE_ON            0x0020 // Bit 5
#define BAT_CTRL2_NTC_DISABLE          0x0040 // Bit 6
#define BAT_CTRL2_CHARGE_CUR           0x0700 // Bit 10-8
#define BAT_CTRL2_SOC_ON               0x0800 // Bit 11
#define BAT_CTRL2_SOC_CAL              0x1000 // Bit 12
#define BAT_CTRL2_SOC_TEST1            0x2000 // Bit 13
#define BAT_CTRL2_SOC_TEST2            0x4000 // Bit 14

/****************************************************************************
* BAT_STATUS_REG
****************************************************************************/

#define BAT_STATUS_REG_adr 0xFF4816

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short VBAT3_STS            : 1; // Bit 0
    unsigned short PON_STS              : 1; // Bit 1
    unsigned short CHARGE_STS           : 1; // Bit 2
    unsigned short CHARGE_I_LIMIT       : 1; // Bit 3
  };
} BAT_STATUS_REG_type;

__root __no_init volatile union
{
  unsigned short BAT_STATUS_REG;
  struct
  {
    unsigned short VBAT3_STS            : 1; // Bit 0
    unsigned short PON_STS              : 1; // Bit 1
    unsigned short CHARGE_STS           : 1; // Bit 2
    unsigned short CHARGE_I_LIMIT       : 1; // Bit 3
  } BAT_STATUS_REG_bit;
} @ 0xFF4816;

#define BAT_STATUS_VBAT3_STS            0x0001 // Bit 0
#define BAT_STATUS_PON_STS              0x0002 // Bit 1
#define BAT_STATUS_CHARGE_STS           0x0004 // Bit 2
#define BAT_STATUS_CHARGE_I_LIMIT       0x0008 // Bit 3

/****************************************************************************
* BAT_SOC_HIGH_REG
****************************************************************************/

#define BAT_SOC_HIGH_REG_adr 0xFF4818

__root __no_init volatile unsigned short BAT_SOC_HIGH_REG @ 0xFF4818;

/****************************************************************************
* BAT_SOC_LOW_REG
****************************************************************************/

#define BAT_SOC_LOW_REG_adr 0xFF481A

__root __no_init volatile unsigned short BAT_SOC_LOW_REG @ 0xFF481A;

/****************************************************************************
* CP_CTRL_REG
****************************************************************************/

#define CP_CTRL_REG_adr 0xFF481C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CP_EN                : 2; // Bit 1-0
    unsigned short CP_LEVEL1            : 2; // Bit 3-2
    unsigned short CP_LEVEL2            : 2; // Bit 5-4
    unsigned short CP_PWM1              : 1; // Bit 6
    unsigned short CP_PWM2              : 1; // Bit 7
    unsigned short CP_FREQ              : 2; // Bit 9-8
    unsigned short CP_PARALLEL          : 1; // Bit 10
    unsigned short CP_MODE              : 1; // Bit 11
    unsigned short CP_TEST_ADC1         : 1; // Bit 12
    unsigned short CP_TEST_ADC2         : 1; // Bit 13
    unsigned short CP_FORCE_MODE        : 2; // Bit 15-14
  };
} CP_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short CP_CTRL_REG;
  struct
  {
    unsigned short CP_EN                : 2; // Bit 1-0
    unsigned short CP_LEVEL1            : 2; // Bit 3-2
    unsigned short CP_LEVEL2            : 2; // Bit 5-4
    unsigned short CP_PWM1              : 1; // Bit 6
    unsigned short CP_PWM2              : 1; // Bit 7
    unsigned short CP_FREQ              : 2; // Bit 9-8
    unsigned short CP_PARALLEL          : 1; // Bit 10
    unsigned short CP_MODE              : 1; // Bit 11
    unsigned short CP_TEST_ADC1         : 1; // Bit 12
    unsigned short CP_TEST_ADC2         : 1; // Bit 13
    unsigned short CP_FORCE_MODE        : 2; // Bit 15-14
  } CP_CTRL_REG_bit;
} @ 0xFF481C;

#define CP_CTRL_CP_EN                0x0003 // Bit 1-0
#define CP_CTRL_CP_LEVEL1            0x000C // Bit 3-2
#define CP_CTRL_CP_LEVEL2            0x0030 // Bit 5-4
#define CP_CTRL_CP_PWM1              0x0040 // Bit 6
#define CP_CTRL_CP_PWM2              0x0080 // Bit 7
#define CP_CTRL_CP_FREQ              0x0300 // Bit 9-8
#define CP_CTRL_CP_PARALLEL          0x0400 // Bit 10
#define CP_CTRL_CP_MODE              0x0800 // Bit 11
#define CP_CTRL_CP_TEST_ADC1         0x1000 // Bit 12
#define CP_CTRL_CP_TEST_ADC2         0x2000 // Bit 13
#define CP_CTRL_CP_FORCE_MODE        0xC000 // Bit 15-14

/****************************************************************************
* PAD_CTRL_REG
****************************************************************************/

#define PAD_CTRL_REG_adr 0xFF481E

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short P04567_OD            : 1; // Bit 0
    unsigned short P023_OD              : 1; // Bit 1
    unsigned short P001_OD              : 1; // Bit 2
    unsigned short P27_OD               : 1; // Bit 3
    unsigned short P225_OD              : 1; // Bit 4
    unsigned short P234_OD              : 1; // Bit 5
    unsigned short P21_OD               : 1; // Bit 6
    unsigned short P20_OD               : 1; // Bit 7
    unsigned short LED3_CUR             : 1; // Bit 8
    unsigned short LED4_CUR             : 1; // Bit 9
    unsigned short P4_OD                : 1; // Bit 10
    unsigned short P5_OD                : 1; // Bit 11
  };
} PAD_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short PAD_CTRL_REG;
  struct
  {
    unsigned short P04567_OD            : 1; // Bit 0
    unsigned short P023_OD              : 1; // Bit 1
    unsigned short P001_OD              : 1; // Bit 2
    unsigned short P27_OD               : 1; // Bit 3
    unsigned short P225_OD              : 1; // Bit 4
    unsigned short P234_OD              : 1; // Bit 5
    unsigned short P21_OD               : 1; // Bit 6
    unsigned short P20_OD               : 1; // Bit 7
    unsigned short LED3_CUR             : 1; // Bit 8
    unsigned short LED4_CUR             : 1; // Bit 9
    unsigned short P4_OD                : 1; // Bit 10
    unsigned short P5_OD                : 1; // Bit 11
  } PAD_CTRL_REG_bit;
} @ 0xFF481E;

#define PAD_CTRL_P04567_OD            0x0001 // Bit 0
#define PAD_CTRL_P023_OD              0x0002 // Bit 1
#define PAD_CTRL_P001_OD              0x0004 // Bit 2
#define PAD_CTRL_P27_OD               0x0008 // Bit 3
#define PAD_CTRL_P225_OD              0x0010 // Bit 4
#define PAD_CTRL_P234_OD              0x0020 // Bit 5
#define PAD_CTRL_P21_OD               0x0040 // Bit 6
#define PAD_CTRL_P20_OD               0x0080 // Bit 7
#define PAD_CTRL_LED3_CUR             0x0100 // Bit 8
#define PAD_CTRL_LED4_CUR             0x0200 // Bit 9
#define PAD_CTRL_P4_OD                0x0400 // Bit 10
#define PAD_CTRL_P5_OD                0x0800 // Bit 11

/****************************************************************************
* CP2_CTRL_REG
****************************************************************************/

#define CP2_CTRL_REG_adr 0xFF4820

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CP2_EN               : 1; // Bit 0
    unsigned short CP2_LEVEL            : 2; // Bit 2-1
    unsigned short CP2_FREQ             : 2; // Bit 4-3
    unsigned short CP2_CUR              : 1; // Bit 5
    unsigned short CP2_COMP_PD          : 1; // Bit 6
    unsigned short CP2_FF_EN            : 1; // Bit 7
    unsigned short CP2_PS_EN            : 1; // Bit 8
    unsigned short CP2_TEST_ADC         : 2; // Bit 10-9
  };
} CP2_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short CP2_CTRL_REG;
  struct
  {
    unsigned short CP2_EN               : 1; // Bit 0
    unsigned short CP2_LEVEL            : 2; // Bit 2-1
    unsigned short CP2_FREQ             : 2; // Bit 4-3
    unsigned short CP2_CUR              : 1; // Bit 5
    unsigned short CP2_COMP_PD          : 1; // Bit 6
    unsigned short CP2_FF_EN            : 1; // Bit 7
    unsigned short CP2_PS_EN            : 1; // Bit 8
    unsigned short CP2_TEST_ADC         : 2; // Bit 10-9
  } CP2_CTRL_REG_bit;
} @ 0xFF4820;

#define CP2_CTRL_CP2_EN               0x0001 // Bit 0
#define CP2_CTRL_CP2_LEVEL            0x0006 // Bit 2-1
#define CP2_CTRL_CP2_FREQ             0x0018 // Bit 4-3
#define CP2_CTRL_CP2_CUR              0x0020 // Bit 5
#define CP2_CTRL_CP2_COMP_PD          0x0040 // Bit 6
#define CP2_CTRL_CP2_FF_EN            0x0080 // Bit 7
#define CP2_CTRL_CP2_PS_EN            0x0100 // Bit 8
#define CP2_CTRL_CP2_TEST_ADC         0x0600 // Bit 10-9

/****************************************************************************
* P0_DATA_REG
****************************************************************************/

#define P0_DATA_REG_adr 0xFF4830

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  };
} P0_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P0_DATA_REG;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  } P0_DATA_REG_bit;
} @ 0xFF4830;

#define P0_DATA_Px_0_DATA            0x0001 // Bit 0
#define P0_DATA_Px_1_DATA            0x0002 // Bit 1
#define P0_DATA_Px_2_DATA            0x0004 // Bit 2
#define P0_DATA_Px_3_DATA            0x0008 // Bit 3
#define P0_DATA_Px_4_DATA            0x0010 // Bit 4
#define P0_DATA_Px_5_DATA            0x0020 // Bit 5
#define P0_DATA_Px_6_DATA            0x0040 // Bit 6
#define P0_DATA_Px_7_DATA            0x0080 // Bit 7

/****************************************************************************
* P0_SET_DATA_REG
****************************************************************************/

#define P0_SET_DATA_REG_adr 0xFF4832

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  };
} P0_SET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P0_SET_DATA_REG;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  } P0_SET_DATA_REG_bit;
} @ 0xFF4832;

#define P0_SET_DATA_Px_0_SET             0x0001 // Bit 0
#define P0_SET_DATA_Px_1_SET             0x0002 // Bit 1
#define P0_SET_DATA_Px_2_SET             0x0004 // Bit 2
#define P0_SET_DATA_Px_3_SET             0x0008 // Bit 3
#define P0_SET_DATA_Px_4_SET             0x0010 // Bit 4
#define P0_SET_DATA_Px_5_SET             0x0020 // Bit 5
#define P0_SET_DATA_Px_6_SET             0x0040 // Bit 6
#define P0_SET_DATA_Px_7_SET             0x0080 // Bit 7

/****************************************************************************
* P0_RESET_DATA_REG
****************************************************************************/

#define P0_RESET_DATA_REG_adr 0xFF4834

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  };
} P0_RESET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P0_RESET_DATA_REG;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  } P0_RESET_DATA_REG_bit;
} @ 0xFF4834;

#define P0_RESET_DATA_Px_0_RESET           0x0001 // Bit 0
#define P0_RESET_DATA_Px_1_RESET           0x0002 // Bit 1
#define P0_RESET_DATA_Px_2_RESET           0x0004 // Bit 2
#define P0_RESET_DATA_Px_3_RESET           0x0008 // Bit 3
#define P0_RESET_DATA_Px_4_RESET           0x0010 // Bit 4
#define P0_RESET_DATA_Px_5_RESET           0x0020 // Bit 5
#define P0_RESET_DATA_Px_6_RESET           0x0040 // Bit 6
#define P0_RESET_DATA_Px_7_RESET           0x0080 // Bit 7

/****************************************************************************
* P0_DIR_REG
****************************************************************************/

#define P0_DIR_REG_adr 0xFF4836

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  };
} P0_DIR_REG_type;

__root __no_init volatile union
{
  unsigned short P0_DIR_REG;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  } P0_DIR_REG_bit;
} @ 0xFF4836;

#define P0_DIR_Px_0_DIR             0x0003 // Bit 1-0
#define P0_DIR_Px_1_DIR             0x000C // Bit 3-2
#define P0_DIR_Px_2_DIR             0x0030 // Bit 5-4
#define P0_DIR_Px_3_DIR             0x00C0 // Bit 7-6
#define P0_DIR_Px_4_DIR             0x0300 // Bit 9-8
#define P0_DIR_Px_5_DIR             0x0C00 // Bit 11-10
#define P0_DIR_Px_6_DIR             0x3000 // Bit 13-12
#define P0_DIR_Px_7_DIR             0xC000 // Bit 15-14

/****************************************************************************
* P0_MODE_REG
****************************************************************************/

#define P0_MODE_REG_adr 0xFF4838

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short P0_0_MODE            : 1; // Bit 0
    unsigned short P0_1_MODE            : 1; // Bit 1
    unsigned short P0_2_MODE            : 2; // Bit 3-2
    unsigned short P0_3_MODE            : 2; // Bit 5-4
    unsigned short P0_4_MODE            : 2; // Bit 7-6
    unsigned short P0_5_MODE            : 2; // Bit 9-8
    unsigned short P0_6_MODE            : 2; // Bit 11-10
    unsigned short P0_7_MODE            : 2; // Bit 13-12
  };
} P0_MODE_REG_type;

__root __no_init volatile union
{
  unsigned short P0_MODE_REG;
  struct
  {
    unsigned short P0_0_MODE            : 1; // Bit 0
    unsigned short P0_1_MODE            : 1; // Bit 1
    unsigned short P0_2_MODE            : 2; // Bit 3-2
    unsigned short P0_3_MODE            : 2; // Bit 5-4
    unsigned short P0_4_MODE            : 2; // Bit 7-6
    unsigned short P0_5_MODE            : 2; // Bit 9-8
    unsigned short P0_6_MODE            : 2; // Bit 11-10
    unsigned short P0_7_MODE            : 2; // Bit 13-12
  } P0_MODE_REG_bit;
} @ 0xFF4838;

#define P0_MODE_P0_0_MODE            0x0001 // Bit 0
#define P0_MODE_P0_1_MODE            0x0002 // Bit 1
#define P0_MODE_P0_2_MODE            0x000C // Bit 3-2
#define P0_MODE_P0_3_MODE            0x0030 // Bit 5-4
#define P0_MODE_P0_4_MODE            0x00C0 // Bit 7-6
#define P0_MODE_P0_5_MODE            0x0300 // Bit 9-8
#define P0_MODE_P0_6_MODE            0x0C00 // Bit 11-10
#define P0_MODE_P0_7_MODE            0x3000 // Bit 13-12

/****************************************************************************
* P1_DATA_REG
****************************************************************************/

#define P1_DATA_REG_adr 0xFF4840

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  };
} P1_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P1_DATA_REG;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  } P1_DATA_REG_bit;
} @ 0xFF4840;

#define P1_DATA_Px_0_DATA            0x0001 // Bit 0
#define P1_DATA_Px_1_DATA            0x0002 // Bit 1
#define P1_DATA_Px_2_DATA            0x0004 // Bit 2
#define P1_DATA_Px_3_DATA            0x0008 // Bit 3
#define P1_DATA_Px_4_DATA            0x0010 // Bit 4
#define P1_DATA_Px_5_DATA            0x0020 // Bit 5
#define P1_DATA_Px_6_DATA            0x0040 // Bit 6
#define P1_DATA_Px_7_DATA            0x0080 // Bit 7

/****************************************************************************
* P1_SET_DATA_REG
****************************************************************************/

#define P1_SET_DATA_REG_adr 0xFF4842

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  };
} P1_SET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P1_SET_DATA_REG;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  } P1_SET_DATA_REG_bit;
} @ 0xFF4842;

#define P1_SET_DATA_Px_0_SET             0x0001 // Bit 0
#define P1_SET_DATA_Px_1_SET             0x0002 // Bit 1
#define P1_SET_DATA_Px_2_SET             0x0004 // Bit 2
#define P1_SET_DATA_Px_3_SET             0x0008 // Bit 3
#define P1_SET_DATA_Px_4_SET             0x0010 // Bit 4
#define P1_SET_DATA_Px_5_SET             0x0020 // Bit 5
#define P1_SET_DATA_Px_6_SET             0x0040 // Bit 6
#define P1_SET_DATA_Px_7_SET             0x0080 // Bit 7

/****************************************************************************
* P1_RESET_DATA_REG
****************************************************************************/

#define P1_RESET_DATA_REG_adr 0xFF4844

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  };
} P1_RESET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P1_RESET_DATA_REG;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  } P1_RESET_DATA_REG_bit;
} @ 0xFF4844;

#define P1_RESET_DATA_Px_0_RESET           0x0001 // Bit 0
#define P1_RESET_DATA_Px_1_RESET           0x0002 // Bit 1
#define P1_RESET_DATA_Px_2_RESET           0x0004 // Bit 2
#define P1_RESET_DATA_Px_3_RESET           0x0008 // Bit 3
#define P1_RESET_DATA_Px_4_RESET           0x0010 // Bit 4
#define P1_RESET_DATA_Px_5_RESET           0x0020 // Bit 5
#define P1_RESET_DATA_Px_6_RESET           0x0040 // Bit 6
#define P1_RESET_DATA_Px_7_RESET           0x0080 // Bit 7

/****************************************************************************
* P1_DIR_REG
****************************************************************************/

#define DIR_INPUT           0
#define DIR_INPUT_PULLUP    1
#define DIR_INPUT_PULLDOWN  2
#define DIR_OUPUT           3 

#define P1_DIR_REG_adr 0xFF4846

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  };
} P1_DIR_REG_type;

__root __no_init volatile union
{
  unsigned short P1_DIR_REG;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  } P1_DIR_REG_bit;
} @ 0xFF4846;

#define P1_DIR_Px_0_DIR             0x0003 // Bit 1-0
#define P1_DIR_Px_1_DIR             0x000C // Bit 3-2
#define P1_DIR_Px_2_DIR             0x0030 // Bit 5-4
#define P1_DIR_Px_3_DIR             0x00C0 // Bit 7-6
#define P1_DIR_Px_4_DIR             0x0300 // Bit 9-8
#define P1_DIR_Px_5_DIR             0x0C00 // Bit 11-10
#define P1_DIR_Px_6_DIR             0x3000 // Bit 13-12
#define P1_DIR_Px_7_DIR             0xC000 // Bit 15-14

/****************************************************************************
* P1_MODE_REG
****************************************************************************/

#define P1_MODE_REG_adr 0xFF4848

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short P1_0_MODE            : 1; // Bit 0
    unsigned short P1_1_MODE            : 1; // Bit 1
    unsigned short P1_2_MODE            : 1; // Bit 2
    unsigned short P1_3_MODE            : 1; // Bit 3
    unsigned short P1_4_MODE            : 1; // Bit 4
    unsigned short P1_5_MODE            : 3; // Bit 7-5
    unsigned short RF_BB_MODE           : 2; // Bit 9-8
  };
} P1_MODE_REG_type;

__root __no_init volatile union
{
  unsigned short P1_MODE_REG;
  struct
  {
    unsigned short P1_0_MODE            : 1; // Bit 0
    unsigned short P1_1_MODE            : 1; // Bit 1
    unsigned short P1_2_MODE            : 1; // Bit 2
    unsigned short P1_3_MODE            : 1; // Bit 3
    unsigned short P1_4_MODE            : 1; // Bit 4
    unsigned short P1_5_MODE            : 3; // Bit 7-5
    unsigned short RF_BB_MODE           : 2; // Bit 9-8
  } P1_MODE_REG_bit;
} @ 0xFF4848;

#define P1_MODE_P1_0_MODE            0x0001 // Bit 0
#define P1_MODE_P1_1_MODE            0x0002 // Bit 1
#define P1_MODE_P1_2_MODE            0x0004 // Bit 2
#define P1_MODE_P1_3_MODE            0x0008 // Bit 3
#define P1_MODE_P1_4_MODE            0x0010 // Bit 4
#define P1_MODE_P1_5_MODE            0x00E0 // Bit 7-5
#define P1_MODE_RF_BB_MODE           0x0300 // Bit 9-8

/****************************************************************************
* P2_DATA_REG
****************************************************************************/

#define P2_DATA_REG_adr 0xFF4850

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  };
} P2_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P2_DATA_REG;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  } P2_DATA_REG_bit;
} @ 0xFF4850;

#define P2_DATA_Px_0_DATA            0x0001 // Bit 0
#define P2_DATA_Px_1_DATA            0x0002 // Bit 1
#define P2_DATA_Px_2_DATA            0x0004 // Bit 2
#define P2_DATA_Px_3_DATA            0x0008 // Bit 3
#define P2_DATA_Px_4_DATA            0x0010 // Bit 4
#define P2_DATA_Px_5_DATA            0x0020 // Bit 5
#define P2_DATA_Px_6_DATA            0x0040 // Bit 6
#define P2_DATA_Px_7_DATA            0x0080 // Bit 7

/****************************************************************************
* P2_SET_DATA_REG
****************************************************************************/

#define P2_SET_DATA_REG_adr 0xFF4852

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  };
} P2_SET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P2_SET_DATA_REG;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  } P2_SET_DATA_REG_bit;
} @ 0xFF4852;

#define P2_SET_DATA_Px_0_SET             0x0001 // Bit 0
#define P2_SET_DATA_Px_1_SET             0x0002 // Bit 1
#define P2_SET_DATA_Px_2_SET             0x0004 // Bit 2
#define P2_SET_DATA_Px_3_SET             0x0008 // Bit 3
#define P2_SET_DATA_Px_4_SET             0x0010 // Bit 4
#define P2_SET_DATA_Px_5_SET             0x0020 // Bit 5
#define P2_SET_DATA_Px_6_SET             0x0040 // Bit 6
#define P2_SET_DATA_Px_7_SET             0x0080 // Bit 7

/****************************************************************************
* P2_RESET_DATA_REG
****************************************************************************/

#define P2_RESET_DATA_REG_adr 0xFF4854

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  };
} P2_RESET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P2_RESET_DATA_REG;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  } P2_RESET_DATA_REG_bit;
} @ 0xFF4854;

#define P2_RESET_DATA_Px_0_RESET           0x0001 // Bit 0
#define P2_RESET_DATA_Px_1_RESET           0x0002 // Bit 1
#define P2_RESET_DATA_Px_2_RESET           0x0004 // Bit 2
#define P2_RESET_DATA_Px_3_RESET           0x0008 // Bit 3
#define P2_RESET_DATA_Px_4_RESET           0x0010 // Bit 4
#define P2_RESET_DATA_Px_5_RESET           0x0020 // Bit 5
#define P2_RESET_DATA_Px_6_RESET           0x0040 // Bit 6
#define P2_RESET_DATA_Px_7_RESET           0x0080 // Bit 7

/****************************************************************************
* P2_DIR_REG
****************************************************************************/

#define P2_DIR_REG_adr 0xFF4856

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  };
} P2_DIR_REG_type;

__root __no_init volatile union
{
  unsigned short P2_DIR_REG;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  } P2_DIR_REG_bit;
} @ 0xFF4856;

#define P2_DIR_Px_0_DIR             0x0003 // Bit 1-0
#define P2_DIR_Px_1_DIR             0x000C // Bit 3-2
#define P2_DIR_Px_2_DIR             0x0030 // Bit 5-4
#define P2_DIR_Px_3_DIR             0x00C0 // Bit 7-6
#define P2_DIR_Px_4_DIR             0x0300 // Bit 9-8
#define P2_DIR_Px_5_DIR             0x0C00 // Bit 11-10
#define P2_DIR_Px_6_DIR             0x3000 // Bit 13-12
#define P2_DIR_Px_7_DIR             0xC000 // Bit 15-14

/****************************************************************************
* P2_MODE_REG
****************************************************************************/

#define P2_MODE_REG_adr 0xFF4858

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short P2_0_MODE            : 2; // Bit 1-0
    unsigned short P2_1_MODE            : 2; // Bit 3-2
    unsigned short P2_2_MODE            : 2; // Bit 5-4
    unsigned short P2_3_MODE            : 2; // Bit 7-6
    unsigned short P2_4_MODE            : 2; // Bit 9-8
    unsigned short P2_5_MODE            : 2; // Bit 11-10
    unsigned short INT6_MODE            : 1; // Bit 12
    unsigned short P2_6_MODE            : 1; // Bit 13
    unsigned short INT7_MODE            : 1; // Bit 14
    unsigned short P2_7_MODE            : 1; // Bit 15
  };
} P2_MODE_REG_type;

__root __no_init volatile union
{
  unsigned short P2_MODE_REG;
  struct
  {
    unsigned short P2_0_MODE            : 2; // Bit 1-0
    unsigned short P2_1_MODE            : 2; // Bit 3-2
    unsigned short P2_2_MODE            : 2; // Bit 5-4
    unsigned short P2_3_MODE            : 2; // Bit 7-6
    unsigned short P2_4_MODE            : 2; // Bit 9-8
    unsigned short P2_5_MODE            : 2; // Bit 11-10
    unsigned short INT6_MODE            : 1; // Bit 12
    unsigned short P2_6_MODE            : 1; // Bit 13
    unsigned short INT7_MODE            : 1; // Bit 14
    unsigned short P2_7_MODE            : 1; // Bit 15
  } P2_MODE_REG_bit;
} @ 0xFF4858;

#define P2_MODE_P2_0_MODE            0x0003 // Bit 1-0
#define P2_MODE_P2_1_MODE            0x000C // Bit 3-2
#define P2_MODE_P2_2_MODE            0x0030 // Bit 5-4
#define P2_MODE_P2_3_MODE            0x00C0 // Bit 7-6
#define P2_MODE_P2_4_MODE            0x0300 // Bit 9-8
#define P2_MODE_P2_5_MODE            0x0C00 // Bit 11-10
#define P2_MODE_INT6_MODE            0x1000 // Bit 12
#define P2_MODE_P2_6_MODE            0x2000 // Bit 13
#define P2_MODE_INT7_MODE            0x4000 // Bit 14
#define P2_MODE_P2_7_MODE            0x8000 // Bit 15

/****************************************************************************
* P3_DATA_REG
****************************************************************************/

#define P3_DATA_REG_adr 0xFF4860

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  };
} P3_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P3_DATA_REG;
  struct
  {
    unsigned short Px_0_DATA            : 1; // Bit 0
    unsigned short Px_1_DATA            : 1; // Bit 1
    unsigned short Px_2_DATA            : 1; // Bit 2
    unsigned short Px_3_DATA            : 1; // Bit 3
    unsigned short Px_4_DATA            : 1; // Bit 4
    unsigned short Px_5_DATA            : 1; // Bit 5
    unsigned short Px_6_DATA            : 1; // Bit 6
    unsigned short Px_7_DATA            : 1; // Bit 7
  } P3_DATA_REG_bit;
} @ 0xFF4860;

#define P3_DATA_Px_0_DATA            0x0001 // Bit 0
#define P3_DATA_Px_1_DATA            0x0002 // Bit 1
#define P3_DATA_Px_2_DATA            0x0004 // Bit 2
#define P3_DATA_Px_3_DATA            0x0008 // Bit 3
#define P3_DATA_Px_4_DATA            0x0010 // Bit 4
#define P3_DATA_Px_5_DATA            0x0020 // Bit 5
#define P3_DATA_Px_6_DATA            0x0040 // Bit 6
#define P3_DATA_Px_7_DATA            0x0080 // Bit 7

/****************************************************************************
* P3_SET_DATA_REG
****************************************************************************/

#define P3_SET_DATA_REG_adr 0xFF4862

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  };
} P3_SET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P3_SET_DATA_REG;
  struct
  {
    unsigned short Px_0_SET             : 1; // Bit 0
    unsigned short Px_1_SET             : 1; // Bit 1
    unsigned short Px_2_SET             : 1; // Bit 2
    unsigned short Px_3_SET             : 1; // Bit 3
    unsigned short Px_4_SET             : 1; // Bit 4
    unsigned short Px_5_SET             : 1; // Bit 5
    unsigned short Px_6_SET             : 1; // Bit 6
    unsigned short Px_7_SET             : 1; // Bit 7
  } P3_SET_DATA_REG_bit;
} @ 0xFF4862;

#define P3_SET_DATA_Px_0_SET             0x0001 // Bit 0
#define P3_SET_DATA_Px_1_SET             0x0002 // Bit 1
#define P3_SET_DATA_Px_2_SET             0x0004 // Bit 2
#define P3_SET_DATA_Px_3_SET             0x0008 // Bit 3
#define P3_SET_DATA_Px_4_SET             0x0010 // Bit 4
#define P3_SET_DATA_Px_5_SET             0x0020 // Bit 5
#define P3_SET_DATA_Px_6_SET             0x0040 // Bit 6
#define P3_SET_DATA_Px_7_SET             0x0080 // Bit 7

/****************************************************************************
* P3_RESET_DATA_REG
****************************************************************************/

#define P3_RESET_DATA_REG_adr 0xFF4864

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  };
} P3_RESET_DATA_REG_type;

__root __no_init volatile union
{
  unsigned short P3_RESET_DATA_REG;
  struct
  {
    unsigned short Px_0_RESET           : 1; // Bit 0
    unsigned short Px_1_RESET           : 1; // Bit 1
    unsigned short Px_2_RESET           : 1; // Bit 2
    unsigned short Px_3_RESET           : 1; // Bit 3
    unsigned short Px_4_RESET           : 1; // Bit 4
    unsigned short Px_5_RESET           : 1; // Bit 5
    unsigned short Px_6_RESET           : 1; // Bit 6
    unsigned short Px_7_RESET           : 1; // Bit 7
  } P3_RESET_DATA_REG_bit;
} @ 0xFF4864;

#define P3_RESET_DATA_Px_0_RESET           0x0001 // Bit 0
#define P3_RESET_DATA_Px_1_RESET           0x0002 // Bit 1
#define P3_RESET_DATA_Px_2_RESET           0x0004 // Bit 2
#define P3_RESET_DATA_Px_3_RESET           0x0008 // Bit 3
#define P3_RESET_DATA_Px_4_RESET           0x0010 // Bit 4
#define P3_RESET_DATA_Px_5_RESET           0x0020 // Bit 5
#define P3_RESET_DATA_Px_6_RESET           0x0040 // Bit 6
#define P3_RESET_DATA_Px_7_RESET           0x0080 // Bit 7

/****************************************************************************
* P3_DIR_REG
****************************************************************************/

#define P3_DIR_REG_adr 0xFF4866

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  };
} P3_DIR_REG_type;

__root __no_init volatile union
{
  unsigned short P3_DIR_REG;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  } P3_DIR_REG_bit;
} @ 0xFF4866;

#define P3_DIR_Px_0_DIR             0x0003 // Bit 1-0
#define P3_DIR_Px_1_DIR             0x000C // Bit 3-2
#define P3_DIR_Px_2_DIR             0x0030 // Bit 5-4
#define P3_DIR_Px_3_DIR             0x00C0 // Bit 7-6
#define P3_DIR_Px_4_DIR             0x0300 // Bit 9-8
#define P3_DIR_Px_5_DIR             0x0C00 // Bit 11-10
#define P3_DIR_Px_6_DIR             0x3000 // Bit 13-12
#define P3_DIR_Px_7_DIR             0xC000 // Bit 15-14

/****************************************************************************
* P3_MODE_REG
****************************************************************************/

#define P3_MODE_REG_adr 0xFF4868

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short P3_0_MODE            : 2; // Bit 1-0
    unsigned short P3_1_MODE            : 2; // Bit 3-2
    unsigned short P3_2_MODE            : 2; // Bit 5-4
    unsigned short P3_3_MODE            : 2; // Bit 7-6
    unsigned short P3_4_MODE            : 2; // Bit 9-8
    unsigned short P3_5_MODE            : 2; // Bit 11-10
    unsigned short P3_6_MODE            : 2; // Bit 13-12
    unsigned short P3_7_MODE            : 2; // Bit 15-14
  };
} P3_MODE_REG_type;

__root __no_init volatile union
{
  unsigned short P3_MODE_REG;
  struct
  {
    unsigned short P3_0_MODE            : 2; // Bit 1-0
    unsigned short P3_1_MODE            : 2; // Bit 3-2
    unsigned short P3_2_MODE            : 2; // Bit 5-4
    unsigned short P3_3_MODE            : 2; // Bit 7-6
    unsigned short P3_4_MODE            : 2; // Bit 9-8
    unsigned short P3_5_MODE            : 2; // Bit 11-10
    unsigned short P3_6_MODE            : 2; // Bit 13-12
    unsigned short P3_7_MODE            : 2; // Bit 15-14
  } P3_MODE_REG_bit;
} @ 0xFF4868;

#define P3_MODE_P3_0_MODE            0x0003 // Bit 1-0
#define P3_MODE_P3_1_MODE            0x000C // Bit 3-2
#define P3_MODE_P3_2_MODE            0x0030 // Bit 5-4
#define P3_MODE_P3_3_MODE            0x00C0 // Bit 7-6
#define P3_MODE_P3_4_MODE            0x0300 // Bit 9-8
#define P3_MODE_P3_5_MODE            0x0C00 // Bit 11-10
#define P3_MODE_P3_6_MODE            0x3000 // Bit 13-12
#define P3_MODE_P3_7_MODE            0xC000 // Bit 15-14

/****************************************************************************
* P5_DIR_REG
****************************************************************************/

#define P5_DIR_REG_adr 0xFF4886

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  };
} P5_DIR_REG_type;

__root __no_init volatile union
{
  unsigned short P5_DIR_REG;
  struct
  {
    unsigned short Px_0_DIR             : 2; // Bit 1-0
    unsigned short Px_1_DIR             : 2; // Bit 3-2
    unsigned short Px_2_DIR             : 2; // Bit 5-4
    unsigned short Px_3_DIR             : 2; // Bit 7-6
    unsigned short Px_4_DIR             : 2; // Bit 9-8
    unsigned short Px_5_DIR             : 2; // Bit 11-10
    unsigned short Px_6_DIR             : 2; // Bit 13-12
    unsigned short Px_7_DIR             : 2; // Bit 15-14
  } P5_DIR_REG_bit;
} @ 0xFF4886;

#define P5_DIR_Px_0_DIR             0x0003 // Bit 1-0
#define P5_DIR_Px_1_DIR             0x000C // Bit 3-2
#define P5_DIR_Px_2_DIR             0x0030 // Bit 5-4
#define P5_DIR_Px_3_DIR             0x00C0 // Bit 7-6
#define P5_DIR_Px_4_DIR             0x0300 // Bit 9-8
#define P5_DIR_Px_5_DIR             0x0C00 // Bit 11-10
#define P5_DIR_Px_6_DIR             0x3000 // Bit 13-12
#define P5_DIR_Px_7_DIR             0xC000 // Bit 15-14

/****************************************************************************
* UART_CTRL_REG
****************************************************************************/

#define UART_CTRL_REG_adr 0xFF4900

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short UART_REN             : 1; // Bit 0
    unsigned short UART_TEN             : 1; // Bit 1
    unsigned short BAUDRATE             : 3; // Bit 4-2
    unsigned short TI                   : 1; // Bit 5
    unsigned short RI                   : 1; // Bit 6
    unsigned short UART_MODE            : 1; // Bit 7
    unsigned short IRDA_EN              : 1; // Bit 8
    unsigned short INV_URX              : 1; // Bit 9
    unsigned short INV_UTX              : 1; // Bit 10
  };
} UART_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short UART_CTRL_REG;
  struct
  {
    unsigned short UART_REN             : 1; // Bit 0
    unsigned short UART_TEN             : 1; // Bit 1
    unsigned short BAUDRATE             : 3; // Bit 4-2
    unsigned short TI                   : 1; // Bit 5
    unsigned short RI                   : 1; // Bit 6
    unsigned short UART_MODE            : 1; // Bit 7
    unsigned short IRDA_EN              : 1; // Bit 8
    unsigned short INV_URX              : 1; // Bit 9
    unsigned short INV_UTX              : 1; // Bit 10
  } UART_CTRL_REG_bit;
} @ 0xFF4900;

#define UART_CTRL_UART_REN             0x0001 // Bit 0
#define UART_CTRL_UART_TEN             0x0002 // Bit 1
#define UART_CTRL_BAUDRATE             0x001C // Bit 4-2
#define UART_CTRL_TI                   0x0020 // Bit 5
#define UART_CTRL_RI                   0x0040 // Bit 6
#define UART_CTRL_UART_MODE            0x0080 // Bit 7
#define UART_CTRL_IRDA_EN              0x0100 // Bit 8
#define UART_CTRL_INV_URX              0x0200 // Bit 9
#define UART_CTRL_INV_UTX              0x0400 // Bit 10

/****************************************************************************
* UART_RX_TX_REG
****************************************************************************/

#define UART_RX_TX_REG_adr 0xFF4902

__root __no_init volatile unsigned short UART_RX_TX_REG @ 0xFF4902;

/****************************************************************************
* UART_CLEAR_TX_INT_REG
****************************************************************************/

#define UART_CLEAR_TX_INT_REG_adr 0xFF4904

__root __no_init volatile unsigned short UART_CLEAR_TX_INT_REG @ 0xFF4904;

/****************************************************************************
* UART_CLEAR_RX_INT_REG
****************************************************************************/

#define UART_CLEAR_RX_INT_REG_adr 0xFF4906

__root __no_init volatile unsigned short UART_CLEAR_RX_INT_REG @ 0xFF4906;

/****************************************************************************
* UART_ERROR_REG
****************************************************************************/

#define UART_ERROR_REG_adr 0xFF4908

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PAR_STATUS           : 1; // Bit 0
    unsigned short DMA_PARITY_ERROR     : 1; // Bit 1
  };
} UART_ERROR_REG_type;

__root __no_init volatile union
{
  unsigned short UART_ERROR_REG;
  struct
  {
    unsigned short PAR_STATUS           : 1; // Bit 0
    unsigned short DMA_PARITY_ERROR     : 1; // Bit 1
  } UART_ERROR_REG_bit;
} @ 0xFF4908;

#define UART_ERROR_PAR_STATUS           0x0001 // Bit 0
#define UART_ERROR_DMA_PARITY_ERROR     0x0002 // Bit 1

/****************************************************************************
* ACCESS1_IN_OUT_REG
****************************************************************************/

#define ACCESS1_IN_OUT_REG_adr 0xFF4920

__root __no_init volatile unsigned short ACCESS1_IN_OUT_REG @ 0xFF4920;

/****************************************************************************
* ACCESS1_CTRL_REG
****************************************************************************/

#define ACCESS1_CTRL_REG_adr 0xFF4922

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short EN_ACCESS_BUS        : 1; // Bit 0
    unsigned short ACKn                 : 1; // Bit 1
    unsigned short SCL_VAL              : 1; // Bit 2
    unsigned short SDA_VAL              : 1; // Bit 3
    unsigned short ACCESSx_INT          : 1; // Bit 4
    unsigned short EN_ACCESS_INT        : 1; // Bit 5
    unsigned short SCL_OD               : 1; // Bit 6
    unsigned short SDA_OD               : 1; // Bit 7
    unsigned short SCK_NUM              : 1; // Bit 8
    unsigned short SCK_SEL              : 2; // Bit 10-9
  };
} ACCESS1_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short ACCESS1_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS_BUS        : 1; // Bit 0
    unsigned short ACKn                 : 1; // Bit 1
    unsigned short SCL_VAL              : 1; // Bit 2
    unsigned short SDA_VAL              : 1; // Bit 3
    unsigned short ACCESSx_INT          : 1; // Bit 4
    unsigned short EN_ACCESS_INT        : 1; // Bit 5
    unsigned short SCL_OD               : 1; // Bit 6
    unsigned short SDA_OD               : 1; // Bit 7
    unsigned short SCK_NUM              : 1; // Bit 8
    unsigned short SCK_SEL              : 2; // Bit 10-9
  } ACCESS1_CTRL_REG_bit;
} @ 0xFF4922;

#define ACCESS1_CTRL_EN_ACCESS_BUS        0x0001 // Bit 0
#define ACCESS1_CTRL_ACKn                 0x0002 // Bit 1
#define ACCESS1_CTRL_SCL_VAL              0x0004 // Bit 2
#define ACCESS1_CTRL_SDA_VAL              0x0008 // Bit 3
#define ACCESS1_CTRL_ACCESSx_INT          0x0010 // Bit 4
#define ACCESS1_CTRL_EN_ACCESS_INT        0x0020 // Bit 5
#define ACCESS1_CTRL_SCL_OD               0x0040 // Bit 6
#define ACCESS1_CTRL_SDA_OD               0x0080 // Bit 7
#define ACCESS1_CTRL_SCK_NUM              0x0100 // Bit 8
#define ACCESS1_CTRL_SCK_SEL              0x0600 // Bit 10-9

/****************************************************************************
* ACCESS1_CLEAR_INT_REG
****************************************************************************/

#define ACCESS1_CLEAR_INT_REG_adr 0xFF4924

__root __no_init volatile unsigned short ACCESS1_CLEAR_INT_REG @ 0xFF4924;

/****************************************************************************
* ACCESS2_IN_OUT_REG
****************************************************************************/

#define ACCESS2_IN_OUT_REG_adr 0xFF4930

__root __no_init volatile unsigned short ACCESS2_IN_OUT_REG @ 0xFF4930;

/****************************************************************************
* ACCESS2_CTRL_REG
****************************************************************************/

#define ACCESS2_CTRL_REG_adr 0xFF4932

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short EN_ACCESS_BUS        : 1; // Bit 0
    unsigned short ACKn                 : 1; // Bit 1
    unsigned short SCL_VAL              : 1; // Bit 2
    unsigned short SDA_VAL              : 1; // Bit 3
    unsigned short ACCESSx_INT          : 1; // Bit 4
    unsigned short EN_ACCESS_INT        : 1; // Bit 5
    unsigned short SCL_OD               : 1; // Bit 6
    unsigned short SDA_OD               : 1; // Bit 7
    unsigned short SCK_NUM              : 1; // Bit 8
    unsigned short SCK_SEL              : 2; // Bit 10-9
  };
} ACCESS2_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short ACCESS2_CTRL_REG;
  struct
  {
    unsigned short EN_ACCESS_BUS        : 1; // Bit 0
    unsigned short ACKn                 : 1; // Bit 1
    unsigned short SCL_VAL              : 1; // Bit 2
    unsigned short SDA_VAL              : 1; // Bit 3
    unsigned short ACCESSx_INT          : 1; // Bit 4
    unsigned short EN_ACCESS_INT        : 1; // Bit 5
    unsigned short SCL_OD               : 1; // Bit 6
    unsigned short SDA_OD               : 1; // Bit 7
    unsigned short SCK_NUM              : 1; // Bit 8
    unsigned short SCK_SEL              : 2; // Bit 10-9
  } ACCESS2_CTRL_REG_bit;
} @ 0xFF4932;

#define ACCESS2_CTRL_EN_ACCESS_BUS        0x0001 // Bit 0
#define ACCESS2_CTRL_ACKn                 0x0002 // Bit 1
#define ACCESS2_CTRL_SCL_VAL              0x0004 // Bit 2
#define ACCESS2_CTRL_SDA_VAL              0x0008 // Bit 3
#define ACCESS2_CTRL_ACCESSx_INT          0x0010 // Bit 4
#define ACCESS2_CTRL_EN_ACCESS_INT        0x0020 // Bit 5
#define ACCESS2_CTRL_SCL_OD               0x0040 // Bit 6
#define ACCESS2_CTRL_SDA_OD               0x0080 // Bit 7
#define ACCESS2_CTRL_SCK_NUM              0x0100 // Bit 8
#define ACCESS2_CTRL_SCK_SEL              0x0600 // Bit 10-9

/****************************************************************************
* ACCESS2_CLEAR_INT_REG
****************************************************************************/

#define ACCESS2_CLEAR_INT_REG_adr 0xFF4934

__root __no_init volatile unsigned short ACCESS2_CLEAR_INT_REG @ 0xFF4934;

/****************************************************************************
* SPI_CTRL_REG
****************************************************************************/

#define SPI_CTRL_REG_adr 0xFF4940
#define SPI2_CTRL_REG_adr 0xFF4950

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SPI_ON               : 1; // Bit 0
    unsigned short SPI_PHA              : 1; // Bit 1
    unsigned short SPI_POL              : 1; // Bit 2
    unsigned short SPI_CLK              : 2; // Bit 4-3
    unsigned short SPI_DO               : 1; // Bit 5
    unsigned short SPI_SMN              : 1; // Bit 6
    unsigned short SPI_WORD             : 2; // Bit 8-7
    unsigned short SPI_RST              : 1; // Bit 9
    unsigned short SPI_FORCE_DO         : 1; // Bit 10
    unsigned short SPI_TXH              : 1; // Bit 11
    unsigned short SPI_DI               : 1; // Bit 12
    unsigned short SPI_INT_BIT          : 1; // Bit 13
    unsigned short SPI_MINT             : 1; // Bit 14
    unsigned short SPI_EN_CTRL          : 1; // Bit 15
  };
} SPI_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short SPI_CTRL_REG;
  struct
  {
    unsigned short SPI_ON               : 1; // Bit 0
    unsigned short SPI_PHA              : 1; // Bit 1
    unsigned short SPI_POL              : 1; // Bit 2
    unsigned short SPI_CLK              : 2; // Bit 4-3
    unsigned short SPI_DO               : 1; // Bit 5
    unsigned short SPI_SMN              : 1; // Bit 6
    unsigned short SPI_WORD             : 2; // Bit 8-7
    unsigned short SPI_RST              : 1; // Bit 9
    unsigned short SPI_FORCE_DO         : 1; // Bit 10
    unsigned short SPI_TXH              : 1; // Bit 11
    unsigned short SPI_DI               : 1; // Bit 12
    unsigned short SPI_INT_BIT          : 1; // Bit 13
    unsigned short SPI_MINT             : 1; // Bit 14
    unsigned short SPI_EN_CTRL          : 1; // Bit 15
  } SPI_CTRL_REG_bit;
} @ 0xFF4940;

__root __no_init volatile union
{
  unsigned short SPI2_CTRL_REG;
  struct
  {
    unsigned short SPI_ON               : 1; // Bit 0
    unsigned short SPI_PHA              : 1; // Bit 1
    unsigned short SPI_POL              : 1; // Bit 2
    unsigned short SPI_CLK              : 2; // Bit 4-3
    unsigned short SPI_DO               : 1; // Bit 5
    unsigned short SPI_SMN              : 1; // Bit 6
    unsigned short SPI_WORD             : 2; // Bit 8-7
    unsigned short SPI_RST              : 1; // Bit 9
    unsigned short SPI_FORCE_DO         : 1; // Bit 10
    unsigned short SPI_TXH              : 1; // Bit 11
    unsigned short SPI_DI               : 1; // Bit 12
    unsigned short SPI_INT_BIT          : 1; // Bit 13
    unsigned short SPI_MINT             : 1; // Bit 14
    unsigned short SPI_EN_CTRL          : 1; // Bit 15
  } SPI2_CTRL_REG_bit;
} @ 0xFF4950;

#define SPI_CTRL_SPI_ON               0x0001 // Bit 0
#define SPI_CTRL_SPI_PHA              0x0002 // Bit 1
#define SPI_CTRL_SPI_POL              0x0004 // Bit 2
#define SPI_CTRL_SPI_CLK              0x0018 // Bit 4-3
#define SPI_CTRL_SPI_DO               0x0020 // Bit 5
#define SPI_CTRL_SPI_SMN              0x0040 // Bit 6
#define SPI_CTRL_SPI_WORD             0x0180 // Bit 8-7
#define SPI_CTRL_SPI_RST              0x0200 // Bit 9
#define SPI_CTRL_SPI_FORCE_DO         0x0400 // Bit 10
#define SPI_CTRL_SPI_TXH              0x0800 // Bit 11
#define SPI_CTRL_SPI_DI               0x1000 // Bit 12
#define SPI_CTRL_SPI_INT_BIT          0x2000 // Bit 13
#define SPI_CTRL_SPI_MINT             0x4000 // Bit 14
#define SPI_CTRL_SPI_EN_CTRL          0x8000 // Bit 15

/****************************************************************************
* SPI_CTRL_REG1, SPI2_CTRL_REG1
****************************************************************************/

#define SPI_CTRL_REG1_adr 0xFF4948
#define SPI2_CTRL_REG1_adr 0xFF4958

typedef union
{
  unsigned short Value;
  struct
  {
      unsigned short SPI_FIFO_MODE        : 2; // Bit 0..1
      unsigned short SPI_PRIORITY         : 1; // Bit 2
      unsigned short SPI_BUSY             : 1; // Bit 3
  };
} SPI_CTRL_REG1_type;

__root __no_init volatile union
{
  unsigned short SPI_CTRL_REG1;
  struct
  {
    unsigned short SPI_FIFO_MODE        : 2; // Bit 0..1
    unsigned short SPI_PRIORITY         : 1; // Bit 2
    unsigned short SPI_BUSY             : 1; // Bit 3
  } SPI_CTRL_REG1_bit;
} @ 0xFF4948;

__root __no_init volatile union
{
  unsigned short SPI2_CTRL_REG1;
  struct
  {
    unsigned short SPI_FIFO_MODE        : 2; // Bit 0..1
    unsigned short SPI_PRIORITY         : 1; // Bit 2
    unsigned short SPI_BUSY             : 1; // Bit 3
  } SPI2_CTRL_REG1_bit;
} @ 0xFF4958;

/****************************************************************************
* QSPIC_GP_REG
****************************************************************************/
__root __no_init volatile union
{
  unsigned short QSPIC_GP_REG;
  struct
  {
    unsigned short AHB_QSPIC_OFFSET : 2; // Bit 0..1
    unsigned short QSPIC_MEM_OFFSET : 3; // Bit 2..4
    unsigned short QSPI_PIN_CUR     : 2; // Bit 5..6
    unsigned short SWITCH_QSPI_SPI  : 1; // Bit 7
    unsigned short SWITCH_SPI1_SPI2 : 1; // Bit 8
  } QSPIC_GP_REG_bit;
} @ 0xFF0C3C;



/****************************************************************************
* SPI_RX_TX_REG0
****************************************************************************/

#define SPI_RX_TX_REG0_adr 0xFF4942

__root __no_init volatile unsigned short SPI_RX_TX_REG0 @ 0xFF4942;

/****************************************************************************
* SPI_RX_TX_REG1
****************************************************************************/

#define SPI_RX_TX_REG1_adr 0xFF4944

__root __no_init volatile unsigned short SPI_RX_TX_REG1 @ 0xFF4944;

/****************************************************************************
* SPI_CLEAR_INT_REG
****************************************************************************/

#define SPI_CLEAR_INT_REG_adr 0xFF4946

__root __no_init volatile unsigned short SPI_CLEAR_INT_REG @ 0xFF4946;

/****************************************************************************
* ADC_CTRL_REG
****************************************************************************/

#define ADC_CTRL_REG_adr 0xFF4960

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short ADC_START            : 1; // Bit 0
    unsigned short ADC_AUTO             : 1; // Bit 1
    unsigned short ADC_ALT              : 1; // Bit 2
    unsigned short ADC_IN_3_0           : 4; // Bit 6-3
    unsigned short ADC_TEST             : 4; // Bit 10-7
    unsigned short ADC_INT              : 1; // Bit 11
    unsigned short ADC_MINT             : 1; // Bit 12
    unsigned short ADC0_PR_DIS          : 1; // Bit 13
    unsigned short ADC1_PR_DIS          : 1; // Bit 14
    unsigned short ADC2_PR_DIS          : 1; // Bit 15
  };
} ADC_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short ADC_CTRL_REG;
  struct
  {
    unsigned short ADC_START            : 1; // Bit 0
    unsigned short ADC_AUTO             : 1; // Bit 1
    unsigned short ADC_ALT              : 1; // Bit 2
    unsigned short ADC_IN_3_0           : 4; // Bit 6-3
    unsigned short ADC_TEST             : 4; // Bit 10-7
    unsigned short ADC_INT              : 1; // Bit 11
    unsigned short ADC_MINT             : 1; // Bit 12
    unsigned short ADC0_PR_DIS          : 1; // Bit 13
    unsigned short ADC1_PR_DIS          : 1; // Bit 14
    unsigned short ADC2_PR_DIS          : 1; // Bit 15
  } ADC_CTRL_REG_bit;
} @ 0xFF4960;

#define ADC_CTRL_ADC_START            0x0001 // Bit 0
#define ADC_CTRL_ADC_AUTO             0x0002 // Bit 1
#define ADC_CTRL_ADC_ALT              0x0004 // Bit 2
#define ADC_CTRL_ADC_IN_3_0           0x0078 // Bit 6-3
#define ADC_CTRL_ADC_TEST             0x0780 // Bit 10-7
#define ADC_CTRL_ADC_INT              0x0800 // Bit 11
#define ADC_CTRL_ADC_MINT             0x1000 // Bit 12
#define ADC_CTRL_ADC0_PR_DIS          0x2000 // Bit 13
#define ADC_CTRL_ADC1_PR_DIS          0x4000 // Bit 14
#define ADC_CTRL_ADC2_PR_DIS          0x8000 // Bit 15

/****************************************************************************
* ADC_CTRL1_REG
****************************************************************************/

#define ADC_CTRL1_REG_adr 0xFF4962

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short ADC_IN_3_0_1         : 4; // Bit 3-0
  };
} ADC_CTRL1_REG_type;

__root __no_init volatile union
{
  unsigned short ADC_CTRL1_REG;
  struct
  {
    unsigned short ADC_IN_3_0_1         : 4; // Bit 3-0
  } ADC_CTRL1_REG_bit;
} @ 0xFF4962;

#define ADC_CTRL1_ADC_IN_3_0_1         0x000F // Bit 3-0

/****************************************************************************
* ADC_CLEAR_INT_REG
****************************************************************************/

#define ADC_CLEAR_INT_REG_adr 0xFF4964

__root __no_init volatile unsigned short ADC_CLEAR_INT_REG @ 0xFF4964;

/****************************************************************************
* ADC0_REG
****************************************************************************/

#define ADC0_REG_adr 0xFF4966

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short ADC0_VAL             : 10; // Bit 9-0
  };
} ADC0_REG_type;

__root __no_init volatile union
{
  unsigned short ADC0_REG;
  struct
  {
    unsigned short ADC0_VAL             : 10; // Bit 9-0
  } ADC0_REG_bit;
} @ 0xFF4966;

#define ADC0_ADC0_VAL             0x03FF // Bit 9-0

/****************************************************************************
* ADC1_REG
****************************************************************************/

#define ADC1_REG_adr 0xFF4968

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short ADC1_VAL             : 10; // Bit 9-0
  };
} ADC1_REG_type;

__root __no_init volatile union
{
  unsigned short ADC1_REG;
  struct
  {
    unsigned short ADC1_VAL             : 10; // Bit 9-0
  } ADC1_REG_bit;
} @ 0xFF4968;

#define ADC1_ADC1_VAL             0x03FF // Bit 9-0

/****************************************************************************
* TIMER_CTRL_REG
****************************************************************************/

#define TIMER_CTRL_REG_adr 0xFF4970

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TIM0_CTRL            : 1; // Bit 0
    unsigned short TIM1_CTRL            : 1; // Bit 1
    unsigned short CLK_CTRL0            : 1; // Bit 2
    unsigned short CLK_CTRL1            : 1; // Bit 3
    unsigned short WDOG_CTRL            : 1; // Bit 4
    unsigned short TIM1_MODE            : 1; // Bit 5
    unsigned short CLK_DIV8             : 1; // Bit 6
    unsigned short TIM2_CTRL            : 1; // Bit 7
  };
} TIMER_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short TIMER_CTRL_REG;
  struct
  {
    unsigned short TIM0_CTRL            : 1; // Bit 0
    unsigned short TIM1_CTRL            : 1; // Bit 1
    unsigned short CLK_CTRL0            : 1; // Bit 2
    unsigned short CLK_CTRL1            : 1; // Bit 3
    unsigned short WDOG_CTRL            : 1; // Bit 4
    unsigned short TIM1_MODE            : 1; // Bit 5
    unsigned short CLK_DIV8             : 1; // Bit 6
    unsigned short TIM2_CTRL            : 1; // Bit 7
  } TIMER_CTRL_REG_bit;
} @ 0xFF4970;

#define TIMER_CTRL_TIM0_CTRL            0x0001 // Bit 0
#define TIMER_CTRL_TIM1_CTRL            0x0002 // Bit 1
#define TIMER_CTRL_CLK_CTRL0            0x0004 // Bit 2
#define TIMER_CTRL_CLK_CTRL1            0x0008 // Bit 3
#define TIMER_CTRL_WDOG_CTRL            0x0010 // Bit 4
#define TIMER_CTRL_TIM1_MODE            0x0020 // Bit 5
#define TIMER_CTRL_CLK_DIV8             0x0040 // Bit 6
#define TIMER_CTRL_TIM2_CTRL            0x0080 // Bit 7

/****************************************************************************
* TIMER0_ON_REG
****************************************************************************/

#define TIMER0_ON_REG_adr 0xFF4972

__root __no_init volatile unsigned short TIMER0_ON_REG @ 0xFF4972;

/****************************************************************************
* TIMER0_RELOAD_M_REG
****************************************************************************/

#define TIMER0_RELOAD_M_REG_adr 0xFF4974

__root __no_init volatile unsigned short TIMER0_RELOAD_M_REG @ 0xFF4974;

/****************************************************************************
* TIMER0_RELOAD_N_REG
****************************************************************************/

#define TIMER0_RELOAD_N_REG_adr 0xFF4976

__root __no_init volatile unsigned short TIMER0_RELOAD_N_REG @ 0xFF4976;

/****************************************************************************
* TIMER1_RELOAD_M_REG
****************************************************************************/

#define TIMER1_RELOAD_M_REG_adr 0xFF4978

__root __no_init volatile unsigned short TIMER1_RELOAD_M_REG @ 0xFF4978;

/****************************************************************************
* TIMER1_RELOAD_N_REG
****************************************************************************/

#define TIMER1_RELOAD_N_REG_adr 0xFF497A

__root __no_init volatile unsigned short TIMER1_RELOAD_N_REG @ 0xFF497A;

/****************************************************************************
* TIMER2_DUTY1_REG
****************************************************************************/

#define TIMER2_DUTY1_REG_adr 0xFF497C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TIM2_DUTY1           : 14; // Bit 13-0
  };
} TIMER2_DUTY1_REG_type;

__root __no_init volatile union
{
  unsigned short TIMER2_DUTY1_REG;
  struct
  {
    unsigned short TIM2_DUTY1           : 14; // Bit 13-0
  } TIMER2_DUTY1_REG_bit;
} @ 0xFF497C;

#define TIMER2_DUTY1_TIM2_DUTY1           0x3FFF // Bit 13-0

/****************************************************************************
* TIMER2_DUTY2_REG
****************************************************************************/

#define TIMER2_DUTY2_REG_adr 0xFF497E

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TIM2_DUTY2           : 14; // Bit 13-0
  };
} TIMER2_DUTY2_REG_type;

__root __no_init volatile union
{
  unsigned short TIMER2_DUTY2_REG;
  struct
  {
    unsigned short TIM2_DUTY2           : 14; // Bit 13-0
  } TIMER2_DUTY2_REG_bit;
} @ 0xFF497E;

#define TIMER2_DUTY2_TIM2_DUTY2           0x3FFF // Bit 13-0

/****************************************************************************
* TIMER2_FREQ_REG
****************************************************************************/

#define TIMER2_FREQ_REG_adr 0xFF4980

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TIM2_FREQ            : 14; // Bit 13-0
  };
} TIMER2_FREQ_REG_type;

__root __no_init volatile union
{
  unsigned short TIMER2_FREQ_REG;
  struct
  {
    unsigned short TIM2_FREQ            : 14; // Bit 13-0
  } TIMER2_FREQ_REG_bit;
} @ 0xFF4980;

#define TIMER2_FREQ_TIM2_FREQ            0x3FFF // Bit 13-0

/****************************************************************************
* TONE_CTRL1_REG
****************************************************************************/

#define TONE_CTRL1_REG_adr 0xFF4990

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short GATESRC1             : 2; // Bit 1-0
    unsigned short CLKSRC1              : 2; // Bit 3-2
    unsigned short TIMER_RELOAD1        : 4; // Bit 7-4
    unsigned short CT1_INT              : 1; // Bit 8
    unsigned short MCT1_INT             : 1; // Bit 9
    unsigned short GATE_EDGE1           : 1; // Bit 10
  };
} TONE_CTRL1_REG_type;

__root __no_init volatile union
{
  unsigned short TONE_CTRL1_REG;
  struct
  {
    unsigned short GATESRC1             : 2; // Bit 1-0
    unsigned short CLKSRC1              : 2; // Bit 3-2
    unsigned short TIMER_RELOAD1        : 4; // Bit 7-4
    unsigned short CT1_INT              : 1; // Bit 8
    unsigned short MCT1_INT             : 1; // Bit 9
    unsigned short GATE_EDGE1           : 1; // Bit 10
  } TONE_CTRL1_REG_bit;
} @ 0xFF4990;

#define TONE_CTRL1_GATESRC1             0x0003 // Bit 1-0
#define TONE_CTRL1_CLKSRC1              0x000C // Bit 3-2
#define TONE_CTRL1_TIMER_RELOAD1        0x00F0 // Bit 7-4
#define TONE_CTRL1_CT1_INT              0x0100 // Bit 8
#define TONE_CTRL1_MCT1_INT             0x0200 // Bit 9
#define TONE_CTRL1_GATE_EDGE1           0x0400 // Bit 10

/****************************************************************************
* TONE_COUNTER1_REG
****************************************************************************/

#define TONE_COUNTER1_REG_adr 0xFF4992

__root __no_init volatile unsigned short TONE_COUNTER1_REG @ 0xFF4992;

/****************************************************************************
* TONE_LATCH1_REG
****************************************************************************/

#define TONE_LATCH1_REG_adr 0xFF4994

__root __no_init volatile unsigned short TONE_LATCH1_REG @ 0xFF4994;

/****************************************************************************
* TONE_CLEAR_INT1_REG
****************************************************************************/

#define TONE_CLEAR_INT1_REG_adr 0xFF4996

__root __no_init volatile unsigned short TONE_CLEAR_INT1_REG @ 0xFF4996;

/****************************************************************************
* TONE_CTRL2_REG
****************************************************************************/

#define TONE_CTRL2_REG_adr 0xFF4998

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short GATESRC2             : 2; // Bit 1-0
    unsigned short CLKSRC2              : 2; // Bit 3-2
    unsigned short TIMER_RELOAD2        : 4; // Bit 7-4
    unsigned short CT2_INT              : 1; // Bit 8
    unsigned short MCT2_INT             : 1; // Bit 9
    unsigned short GATE_EDGE2           : 1; // Bit 10
  };
} TONE_CTRL2_REG_type;

__root __no_init volatile union
{
  unsigned short TONE_CTRL2_REG;
  struct
  {
    unsigned short GATESRC2             : 2; // Bit 1-0
    unsigned short CLKSRC2              : 2; // Bit 3-2
    unsigned short TIMER_RELOAD2        : 4; // Bit 7-4
    unsigned short CT2_INT              : 1; // Bit 8
    unsigned short MCT2_INT             : 1; // Bit 9
    unsigned short GATE_EDGE2           : 1; // Bit 10
  } TONE_CTRL2_REG_bit;
} @ 0xFF4998;

#define TONE_CTRL2_GATESRC2             0x0003 // Bit 1-0
#define TONE_CTRL2_CLKSRC2              0x000C // Bit 3-2
#define TONE_CTRL2_TIMER_RELOAD2        0x00F0 // Bit 7-4
#define TONE_CTRL2_CT2_INT              0x0100 // Bit 8
#define TONE_CTRL2_MCT2_INT             0x0200 // Bit 9
#define TONE_CTRL2_GATE_EDGE2           0x0400 // Bit 10

/****************************************************************************
* TONE_COUNTER2_REG
****************************************************************************/

#define TONE_COUNTER2_REG_adr 0xFF499A

__root __no_init volatile unsigned short TONE_COUNTER2_REG @ 0xFF499A;

/****************************************************************************
* TONE_LATCH2_REG
****************************************************************************/

#define TONE_LATCH2_REG_adr 0xFF499C

__root __no_init volatile unsigned short TONE_LATCH2_REG @ 0xFF499C;

/****************************************************************************
* TONE_CLEAR_INT2_REG
****************************************************************************/

#define TONE_CLEAR_INT2_REG_adr 0xFF499E

__root __no_init volatile unsigned short TONE_CLEAR_INT2_REG @ 0xFF499E;

/****************************************************************************
* KEY_GP_INT_REG
****************************************************************************/

#define KEY_GP_INT_REG_adr 0xFF49B0

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short INT6_CTRL            : 3; // Bit 2-0
    unsigned short INT7_CTRL            : 3; // Bit 5-3
    unsigned short INT8_CTRL            : 3; // Bit 8-6
  };
} KEY_GP_INT_REG_type;

__root __no_init volatile union
{
  unsigned short KEY_GP_INT_REG;
  struct
  {
    unsigned short INT6_CTRL            : 3; // Bit 2-0
    unsigned short INT7_CTRL            : 3; // Bit 5-3
    unsigned short INT8_CTRL            : 3; // Bit 8-6
  } KEY_GP_INT_REG_bit;
} @ 0xFF49B0;

#define KEY_GP_INT_INT6_CTRL            0x0007 // Bit 2-0
#define KEY_GP_INT_INT7_CTRL            0x0038 // Bit 5-3
#define KEY_GP_INT_INT8_CTRL            0x01C0 // Bit 8-6

/****************************************************************************
* KEY_BOARD_INT_REG
****************************************************************************/

#define KEY_BOARD_INT_REG_adr 0xFF49B2

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short INT0_EN              : 1; // Bit 0
    unsigned short INT1_EN              : 1; // Bit 1
    unsigned short INT2_EN              : 1; // Bit 2
    unsigned short INT3_EN              : 1; // Bit 3
    unsigned short INT4_EN              : 1; // Bit 4
    unsigned short INT5_EN              : 1; // Bit 5
    unsigned short INT_CHARGE_EN        : 1; // Bit 6
    unsigned short INT_PON_EN           : 1; // Bit 7
    unsigned short CHARGE_CTRL          : 1; // Bit 8
    unsigned short PON_CTRL             : 1; // Bit 9
    unsigned short KEY_LEVEL            : 1; // Bit 10
    unsigned short KEY_REL              : 1; // Bit 11
    unsigned short CHARGE_EDGE          : 1; // Bit 12
  };
} KEY_BOARD_INT_REG_type;

__root __no_init volatile union
{
  unsigned short KEY_BOARD_INT_REG;
  struct
  {
    unsigned short INT0_EN              : 1; // Bit 0
    unsigned short INT1_EN              : 1; // Bit 1
    unsigned short INT2_EN              : 1; // Bit 2
    unsigned short INT3_EN              : 1; // Bit 3
    unsigned short INT4_EN              : 1; // Bit 4
    unsigned short INT5_EN              : 1; // Bit 5
    unsigned short INT_CHARGE_EN        : 1; // Bit 6
    unsigned short INT_PON_EN           : 1; // Bit 7
    unsigned short CHARGE_CTRL          : 1; // Bit 8
    unsigned short PON_CTRL             : 1; // Bit 9
    unsigned short KEY_LEVEL            : 1; // Bit 10
    unsigned short KEY_REL              : 1; // Bit 11
    unsigned short CHARGE_EDGE          : 1; // Bit 12
  } KEY_BOARD_INT_REG_bit;
} @ 0xFF49B2;

#define KEY_BOARD_INT_INT0_EN              0x0001 // Bit 0
#define KEY_BOARD_INT_INT1_EN              0x0002 // Bit 1
#define KEY_BOARD_INT_INT2_EN              0x0004 // Bit 2
#define KEY_BOARD_INT_INT3_EN              0x0008 // Bit 3
#define KEY_BOARD_INT_INT4_EN              0x0010 // Bit 4
#define KEY_BOARD_INT_INT5_EN              0x0020 // Bit 5
#define KEY_BOARD_INT_INT_CHARGE_EN        0x0040 // Bit 6
#define KEY_BOARD_INT_INT_PON_EN           0x0080 // Bit 7
#define KEY_BOARD_INT_CHARGE_CTRL          0x0100 // Bit 8
#define KEY_BOARD_INT_PON_CTRL             0x0200 // Bit 9
#define KEY_BOARD_INT_KEY_LEVEL            0x0400 // Bit 10
#define KEY_BOARD_INT_KEY_REL              0x0800 // Bit 11
#define KEY_BOARD_INT_CHARGE_EDGE          0x1000 // Bit 12

/****************************************************************************
* KEY_DEBOUNCE_REG
****************************************************************************/

#define KEY_DEBOUNCE_REG_adr 0xFF49B4

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DEBOUNCE             : 6; // Bit 5-0
    unsigned short KEY_REPEAT           : 6; // Bit 11-6
  };
} KEY_DEBOUNCE_REG_type;

__root __no_init volatile union
{
  unsigned short KEY_DEBOUNCE_REG;
  struct
  {
    unsigned short DEBOUNCE             : 6; // Bit 5-0
    unsigned short KEY_REPEAT           : 6; // Bit 11-6
  } KEY_DEBOUNCE_REG_bit;
} @ 0xFF49B4;

#define KEY_DEBOUNCE_DEBOUNCE             0x003F // Bit 5-0
#define KEY_DEBOUNCE_KEY_REPEAT           0x0FC0 // Bit 11-6

/****************************************************************************
* KEY_STATUS_REG
****************************************************************************/

#define KEY_STATUS_REG_adr 0xFF49B6

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short KEY_STATUS           : 4; // Bit 3-0
  };
} KEY_STATUS_REG_type;

__root __no_init volatile union
{
  unsigned short KEY_STATUS_REG;
  struct
  {
    unsigned short KEY_STATUS           : 4; // Bit 3-0
  } KEY_STATUS_REG_bit;
} @ 0xFF49B6;

#define KEY_STATUS_KEY_STATUS           0x000F // Bit 3-0

/****************************************************************************
* LCD_CTRL_REG
****************************************************************************/

#define LCD_CTRL_REG_adr 0xFF49C0

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short LCD_SYS_EN           : 1; // Bit 0
    unsigned short LCD_ON               : 1; // Bit 1
    unsigned short LCD_BIAS_CUR         : 1; // Bit 2
    unsigned short LCD_TEST             : 7; // Bit 9-3
  };
} LCD_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short LCD_CTRL_REG;
  struct
  {
    unsigned short LCD_SYS_EN           : 1; // Bit 0
    unsigned short LCD_ON               : 1; // Bit 1
    unsigned short LCD_BIAS_CUR         : 1; // Bit 2
    unsigned short LCD_TEST             : 7; // Bit 9-3
  } LCD_CTRL_REG_bit;
} @ 0xFF49C0;

#define LCD_CTRL_LCD_SYS_EN           0x0001 // Bit 0
#define LCD_CTRL_LCD_ON               0x0002 // Bit 1
#define LCD_CTRL_LCD_BIAS_CUR         0x0004 // Bit 2
#define LCD_CTRL_LCD_TEST             0x03F8 // Bit 9-3

/****************************************************************************
* LCD_DAC_REG
****************************************************************************/

#define LCD_DAC_REG_adr 0xFF49C2

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short LCD_DAC              : 8; // Bit 7-0
    unsigned short LCD_REF_DAC          : 7; // Bit 14-8
  };
} LCD_DAC_REG_type;

__root __no_init volatile union
{
  unsigned short LCD_DAC_REG;
  struct
  {
    unsigned short LCD_DAC              : 8; // Bit 7-0
    unsigned short LCD_REF_DAC          : 7; // Bit 14-8
  } LCD_DAC_REG_bit;
} @ 0xFF49C2;

#define LCD_DAC_LCD_DAC              0x00FF // Bit 7-0
#define LCD_DAC_LCD_REF_DAC          0x7F00 // Bit 14-8

/****************************************************************************
* WATCHDOG_REG
****************************************************************************/

#define WATCHDOG_REG_adr 0xFF4C00

__root __no_init volatile unsigned short WATCHDOG_REG @ 0xFF4C00;

/****************************************************************************
* SET_FREEZE_REG
****************************************************************************/

#define SET_FREEZE_REG_adr 0xFF5000

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short FRZ_DIP              : 1; // Bit 0
    unsigned short FRZ_TIM0             : 1; // Bit 1
    unsigned short FRZ_TIM1             : 1; // Bit 2
    unsigned short FRZ_WDOG             : 1; // Bit 3
    unsigned short FRZ_DMA0             : 1; // Bit 4
    unsigned short FRZ_DMA1             : 1; // Bit 5
    unsigned short FRZ_DMA2             : 1; // Bit 6
    unsigned short FRZ_DMA3             : 1; // Bit 7
  };
} SET_FREEZE_REG_type;

__root __no_init volatile union
{
  unsigned short SET_FREEZE_REG;
  struct
  {
    unsigned short FRZ_DIP              : 1; // Bit 0
    unsigned short FRZ_TIM0             : 1; // Bit 1
    unsigned short FRZ_TIM1             : 1; // Bit 2
    unsigned short FRZ_WDOG             : 1; // Bit 3
    unsigned short FRZ_DMA0             : 1; // Bit 4
    unsigned short FRZ_DMA1             : 1; // Bit 5
    unsigned short FRZ_DMA2             : 1; // Bit 6
    unsigned short FRZ_DMA3             : 1; // Bit 7
  } SET_FREEZE_REG_bit;
} @ 0xFF5000;

#define SET_FREEZE_FRZ_DIP              0x0001 // Bit 0
#define SET_FREEZE_FRZ_TIM0             0x0002 // Bit 1
#define SET_FREEZE_FRZ_TIM1             0x0004 // Bit 2
#define SET_FREEZE_FRZ_WDOG             0x0008 // Bit 3
#define SET_FREEZE_FRZ_DMA0             0x0010 // Bit 4
#define SET_FREEZE_FRZ_DMA1             0x0020 // Bit 5
#define SET_FREEZE_FRZ_DMA2             0x0040 // Bit 6
#define SET_FREEZE_FRZ_DMA3             0x0080 // Bit 7

/****************************************************************************
* RESET_FREEZE_REG
****************************************************************************/

#define RESET_FREEZE_REG_adr 0xFF5002

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short FRZ_DIP              : 1; // Bit 0
    unsigned short FRZ_TIM0             : 1; // Bit 1
    unsigned short FRZ_TIM1             : 1; // Bit 2
    unsigned short FRZ_WDOG             : 1; // Bit 3
    unsigned short FRZ_DMA0             : 1; // Bit 4
    unsigned short FRZ_DMA1             : 1; // Bit 5
    unsigned short FRZ_DMA2             : 1; // Bit 6
    unsigned short FRZ_DMA3             : 1; // Bit 7
  };
} RESET_FREEZE_REG_type;

__root __no_init volatile union
{
  unsigned short RESET_FREEZE_REG;
  struct
  {
    unsigned short FRZ_DIP              : 1; // Bit 0
    unsigned short FRZ_TIM0             : 1; // Bit 1
    unsigned short FRZ_TIM1             : 1; // Bit 2
    unsigned short FRZ_WDOG             : 1; // Bit 3
    unsigned short FRZ_DMA0             : 1; // Bit 4
    unsigned short FRZ_DMA1             : 1; // Bit 5
    unsigned short FRZ_DMA2             : 1; // Bit 6
    unsigned short FRZ_DMA3             : 1; // Bit 7
  } RESET_FREEZE_REG_bit;
} @ 0xFF5002;

#define RESET_FREEZE_FRZ_DIP              0x0001 // Bit 0
#define RESET_FREEZE_FRZ_TIM0             0x0002 // Bit 1
#define RESET_FREEZE_FRZ_TIM1             0x0004 // Bit 2
#define RESET_FREEZE_FRZ_WDOG             0x0008 // Bit 3
#define RESET_FREEZE_FRZ_DMA0             0x0010 // Bit 4
#define RESET_FREEZE_FRZ_DMA1             0x0020 // Bit 5
#define RESET_FREEZE_FRZ_DMA2             0x0040 // Bit 6
#define RESET_FREEZE_FRZ_DMA3             0x0080 // Bit 7

/****************************************************************************
* DEBUG_REG
****************************************************************************/

#define DEBUG_REG_adr 0xFF5004

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLK100_EDGE          : 1; // Bit 0
    unsigned short CLK100_NEG           : 1; // Bit 1
    unsigned short CLK100_POS           : 1; // Bit 2
    unsigned short CLK100_SRC           : 1; // Bit 3
    unsigned short ENV_B01              : 1; // Bit 4
    unsigned short                      : 2; // Bit 6-5
    unsigned short SW_RESET             : 1; // Bit 7
    unsigned short                      : 3; // Bit 10-8
    unsigned short CR16_DBGM            : 1; // Bit 11
  };
} DEBUG_REG_type;

__root __no_init volatile union
{
  unsigned short DEBUG_REG;
  struct
  {
    unsigned short CLK100_EDGE          : 1; // Bit 0
    unsigned short CLK100_NEG           : 1; // Bit 1
    unsigned short CLK100_POS           : 1; // Bit 2
    unsigned short CLK100_SRC           : 1; // Bit 3
    unsigned short ENV_B01              : 1; // Bit 4
    unsigned short                      : 2; // Bit 6-5
    unsigned short SW_RESET             : 1; // Bit 7
    unsigned short                      : 3; // Bit 10-8
    unsigned short CR16_DBGM            : 1; // Bit 11
  } DEBUG_REG_bit;
} @ 0xFF5004;

#define DEBUG_CLK100_EDGE          0x0001 // Bit 0
#define DEBUG_CLK100_NEG           0x0002 // Bit 1
#define DEBUG_CLK100_POS           0x0004 // Bit 2
#define DEBUG_CLK100_SRC           0x0008 // Bit 3
#define DEBUG_ENV_B01              0x0010 // Bit 4
#define DEBUG_SW_RESET             0x0080 // Bit 7
#define DEBUG_CR16_DBGM            0x0800 // Bit 11

/****************************************************************************
* MEM_CONFIG_REG
****************************************************************************/

#define MEM_CONFIG_REG_adr 0xFF5006

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short T_RC                 : 3; // Bit 2-0
  };
} MEM_CONFIG_REG_type;

__root __no_init volatile union
{
  unsigned short MEM_CONFIG_REG;
  struct
  {
    unsigned short T_RC                 : 3; // Bit 2-0
  } MEM_CONFIG_REG_bit;
} @ 0xFF5006;

#define MEM_CONFIG_T_RC                 0x0007 // Bit 2-0

/****************************************************************************
* TRACE_CTRL_REG
****************************************************************************/

#define TRACE_CTRL_REG_adr 0xFF5020

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACE_SIZE           : 3; // Bit 2-0
    unsigned short TRACE_COND           : 1; // Bit 3
    unsigned short EXT_EVENTS_ON        : 1; // Bit 4
    unsigned short DIP_EVENTS_ON        : 1; // Bit 5
    unsigned short DSP_EVENTS_ON        : 1; // Bit 6
    unsigned short BUS_EVENTS_ON        : 1; // Bit 7
    unsigned short D_TRACE_EV_ON        : 1; // Bit 8
    unsigned short I_TRACE_EV_ON        : 1; // Bit 9
    unsigned short D_TRACE_ON           : 1; // Bit 10
    unsigned short I_TRACE_ON           : 1; // Bit 11
    unsigned short TRACE_COND_EXT       : 3; // Bit 14-12
    unsigned short TRACE_MODE           : 1; // Bit 15
  };
} TRACE_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short TRACE_CTRL_REG;
  struct
  {
    unsigned short TRACE_SIZE           : 3; // Bit 2-0
    unsigned short TRACE_COND           : 1; // Bit 3
    unsigned short EXT_EVENTS_ON        : 1; // Bit 4
    unsigned short DIP_EVENTS_ON        : 1; // Bit 5
    unsigned short DSP_EVENTS_ON        : 1; // Bit 6
    unsigned short BUS_EVENTS_ON        : 1; // Bit 7
    unsigned short D_TRACE_EV_ON        : 1; // Bit 8
    unsigned short I_TRACE_EV_ON        : 1; // Bit 9
    unsigned short D_TRACE_ON           : 1; // Bit 10
    unsigned short I_TRACE_ON           : 1; // Bit 11
    unsigned short TRACE_COND_EXT       : 3; // Bit 14-12
    unsigned short TRACE_MODE           : 1; // Bit 15
  } TRACE_CTRL_REG_bit;
} @ 0xFF5020;

#define TRACE_CTRL_TRACE_SIZE           0x0007 // Bit 2-0
#define TRACE_CTRL_TRACE_COND           0x0008 // Bit 3
#define TRACE_CTRL_EXT_EVENTS_ON        0x0010 // Bit 4
#define TRACE_CTRL_DIP_EVENTS_ON        0x0020 // Bit 5
#define TRACE_CTRL_DSP_EVENTS_ON        0x0040 // Bit 6
#define TRACE_CTRL_BUS_EVENTS_ON        0x0080 // Bit 7
#define TRACE_CTRL_D_TRACE_EV_ON        0x0100 // Bit 8
#define TRACE_CTRL_I_TRACE_EV_ON        0x0200 // Bit 9
#define TRACE_CTRL_D_TRACE_ON           0x0400 // Bit 10
#define TRACE_CTRL_I_TRACE_ON           0x0800 // Bit 11
#define TRACE_CTRL_TRACE_COND_EXT       0x7000 // Bit 14-12
#define TRACE_CTRL_TRACE_MODE           0x8000 // Bit 15

/****************************************************************************
* TRACE_STATUS_REG
****************************************************************************/

#define TRACE_STATUS_REG_adr 0xFF5022

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACE_IDX            : 11; // Bit 10-0
    unsigned short                      : 2; // Bit 12-11
    unsigned short TRACE_TOUCH_TOGGLE   : 1; // Bit 13
    unsigned short TRACE_EOB            : 1; // Bit 14
    unsigned short TRACE_BUSY           : 1; // Bit 15
  };
} TRACE_STATUS_REG_type;

__root __no_init volatile union
{
  unsigned short TRACE_STATUS_REG;
  struct
  {
    unsigned short TRACE_IDX            : 11; // Bit 10-0
    unsigned short                      : 2; // Bit 12-11
    unsigned short TRACE_TOUCH_TOGGLE   : 1; // Bit 13
    unsigned short TRACE_EOB            : 1; // Bit 14
    unsigned short TRACE_BUSY           : 1; // Bit 15
  } TRACE_STATUS_REG_bit;
} @ 0xFF5022;

#define TRACE_STATUS_TRACE_IDX            0x07FF // Bit 10-0
#define TRACE_STATUS_TRACE_TOUCH_TOGGLE   0x2000 // Bit 13
#define TRACE_STATUS_TRACE_EOB            0x4000 // Bit 14
#define TRACE_STATUS_TRACE_BUSY           0x8000 // Bit 15

/****************************************************************************
* TRACE_START0_REG
****************************************************************************/

#define TRACE_START0_REG_adr 0xFF5024

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACE_START0         : 15; // Bit 14-0
  };
} TRACE_START0_REG_type;

__root __no_init volatile union
{
  unsigned short TRACE_START0_REG;
  struct
  {
    unsigned short TRACE_START0         : 15; // Bit 14-0
  } TRACE_START0_REG_bit;
} @ 0xFF5024;

#define TRACE_START0_TRACE_START0         0x7FFF // Bit 14-0

/****************************************************************************
* TRACE_LEN0_REG
****************************************************************************/

#define TRACE_LEN0_REG_adr 0xFF5026

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACE_LEN0           : 15; // Bit 14-0
  };
} TRACE_LEN0_REG_type;

__root __no_init volatile union
{
  unsigned short TRACE_LEN0_REG;
  struct
  {
    unsigned short TRACE_LEN0           : 15; // Bit 14-0
  } TRACE_LEN0_REG_bit;
} @ 0xFF5026;

#define TRACE_LEN0_TRACE_LEN0           0x7FFF // Bit 14-0

/****************************************************************************
* TRACE_START1_REG
****************************************************************************/

#define TRACE_START1_REG_adr 0xFF5028

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACE_START1         : 15; // Bit 14-0
  };
} TRACE_START1_REG_type;

__root __no_init volatile union
{
  unsigned short TRACE_START1_REG;
  struct
  {
    unsigned short TRACE_START1         : 15; // Bit 14-0
  } TRACE_START1_REG_bit;
} @ 0xFF5028;

#define TRACE_START1_TRACE_START1         0x7FFF // Bit 14-0

/****************************************************************************
* TRACE_LEN1_REG
****************************************************************************/

#define TRACE_LEN1_REG_adr 0xFF502A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACE_LEN1           : 15; // Bit 14-0
  };
} TRACE_LEN1_REG_type;

__root __no_init volatile union
{
  unsigned short TRACE_LEN1_REG;
  struct
  {
    unsigned short TRACE_LEN1           : 15; // Bit 14-0
  } TRACE_LEN1_REG_bit;
} @ 0xFF502A;

#define TRACE_LEN1_TRACE_LEN1           0x7FFF // Bit 14-0

/****************************************************************************
* TRACE_TIMERL_REG
****************************************************************************/

#define TRACE_TIMERL_REG_adr 0xFF502C

__root __no_init volatile unsigned short TRACE_TIMERL_REG @ 0xFF502C;

/****************************************************************************
* TRACE_TIMERH_REG
****************************************************************************/

#define TRACE_TIMERH_REG_adr 0xFF502E

__root __no_init volatile unsigned short TRACE_TIMERH_REG @ 0xFF502E;

/****************************************************************************
* SET_INT_PENDING_REG
****************************************************************************/

#define SET_INT_PENDING_REG_adr 0xFF5400

__root __no_init volatile unsigned short SET_INT_PENDING_REG @ 0xFF5400;

/****************************************************************************
* RESET_INT_PENDING_REG
****************************************************************************/

#define RESET_INT_PENDING_REG_adr 0xFF5402

__root __no_init volatile unsigned short RESET_INT_PENDING_REG @ 0xFF5402;

#define ACCESS_INT_PEND                0x0001
#define KEYB_INT_PEND                  0x0002
#define RESERVED_INT_PEND              0x0004
#define CT_CLASSD_INT_PEND             0x0008
#define UART_RI_INT_PEND               0x0010
#define UART_TI_INT_PEND               0x0020
#define SPI_INT_PEND                   0x0040
#define TIM0_INT_PEND                  0x0080
#define TIM1_INT_PEND                  0x0100
#define CLK100_INT_PEND                0x0200
#define DIP_INT_PEND                   0x0400
#define AD_INT_PEND                    0x0800
#define DSP_INT_PEND                   0x2000

/****************************************************************************
* INT0_PRIORITY_REG
****************************************************************************/

#define INT0_PRIORITY_REG_adr 0xFF5404

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 4; // Bit 3-0
    unsigned short DSP_INT_PRIO         : 3; // Bit 6-4
  };
} INT0_PRIORITY_REG_type;

__root __no_init volatile union
{
  unsigned short INT0_PRIORITY_REG;
  struct
  {
    unsigned short                      : 4; // Bit 3-0
    unsigned short DSP_INT_PRIO         : 3; // Bit 6-4
  } INT0_PRIORITY_REG_bit;
} @ 0xFF5404;

#define INT0_PRIORITY_DSP_INT_PRIO         0x0070 // Bit 6-4

/****************************************************************************
* INT1_PRIORITY_REG
****************************************************************************/

#define INT1_PRIORITY_REG_adr 0xFF5406

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TIM1_INT_PRIO        : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short CLK100_INT_PRIO      : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short DIP_INT_PRIO         : 3; // Bit 10-8
    unsigned short                      : 1; // Bit 11
    unsigned short AD_INT_PRIO          : 3; // Bit 14-12
  };
} INT1_PRIORITY_REG_type;

__root __no_init volatile union
{
  unsigned short INT1_PRIORITY_REG;
  struct
  {
    unsigned short TIM1_INT_PRIO        : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short CLK100_INT_PRIO      : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short DIP_INT_PRIO         : 3; // Bit 10-8
    unsigned short                      : 1; // Bit 11
    unsigned short AD_INT_PRIO          : 3; // Bit 14-12
  } INT1_PRIORITY_REG_bit;
} @ 0xFF5406;

#define INT1_PRIORITY_TIM1_INT_PRIO        0x0007 // Bit 2-0
#define INT1_PRIORITY_CLK100_INT_PRIO      0x0070 // Bit 6-4
#define INT1_PRIORITY_DIP_INT_PRIO         0x0700 // Bit 10-8
#define INT1_PRIORITY_AD_INT_PRIO          0x7000 // Bit 14-12

/****************************************************************************
* INT2_PRIORITY_REG
****************************************************************************/

#define INT2_PRIORITY_REG_adr 0xFF5408

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short UART_RI_INT_PRIO     : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short UART_TI_INT_PRIO     : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short SPI_INT_PRIO         : 3; // Bit 10-8
    unsigned short                      : 1; // Bit 11
    unsigned short TIM0_INT_PRIO        : 3; // Bit 14-12
  };
} INT2_PRIORITY_REG_type;

__root __no_init volatile union
{
  unsigned short INT2_PRIORITY_REG;
  struct
  {
    unsigned short UART_RI_INT_PRIO     : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short UART_TI_INT_PRIO     : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short SPI_INT_PRIO         : 3; // Bit 10-8
    unsigned short                      : 1; // Bit 11
    unsigned short TIM0_INT_PRIO        : 3; // Bit 14-12
  } INT2_PRIORITY_REG_bit;
} @ 0xFF5408;

#define INT2_PRIORITY_UART_RI_INT_PRIO     0x0007 // Bit 2-0
#define INT2_PRIORITY_UART_TI_INT_PRIO     0x0070 // Bit 6-4
#define INT2_PRIORITY_SPI_INT_PRIO         0x0700 // Bit 10-8
#define INT2_PRIORITY_TIM0_INT_PRIO        0x7000 // Bit 14-12

/****************************************************************************
* INT3_PRIORITY_REG
****************************************************************************/

#define INT3_PRIORITY_REG_adr 0xFF540A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short ACCESS_INT_PRIO      : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short KEYB_INT_PRIO        : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short RESERVED_INT_PRIO    : 3; // Bit 10-8
    unsigned short                      : 1; // Bit 11
    unsigned short CT_CLASSD_INT_PRIO   : 3; // Bit 14-12
  };
} INT3_PRIORITY_REG_type;

__root __no_init volatile union
{
  unsigned short INT3_PRIORITY_REG;
  struct
  {
    unsigned short ACCESS_INT_PRIO      : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short KEYB_INT_PRIO        : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short RESERVED_INT_PRIO    : 3; // Bit 10-8
    unsigned short                      : 1; // Bit 11
    unsigned short CT_CLASSD_INT_PRIO   : 3; // Bit 14-12
  } INT3_PRIORITY_REG_bit;
} @ 0xFF540A;

#define INT3_PRIORITY_ACCESS_INT_PRIO      0x0007 // Bit 2-0
#define INT3_PRIORITY_KEYB_INT_PRIO        0x0070 // Bit 6-4
#define INT3_PRIORITY_RESERVED_INT_PRIO    0x0700 // Bit 10-8
#define INT3_PRIORITY_CT_CLASSD_INT_PRIO   0x7000 // Bit 14-12

/****************************************************************************
* PC_START_REG
****************************************************************************/

#define PC_START_REG_adr 0xFF540C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PC_START10           : 2; // Bit 1-0
    unsigned short PC_START             : 14; // Bit 15-2
  };
} PC_START_REG_type;

__root __no_init volatile union
{
  unsigned short PC_START_REG;
  struct
  {
    unsigned short PC_START10           : 2; // Bit 1-0
    unsigned short PC_START             : 14; // Bit 15-2
  } PC_START_REG_bit;
} @ 0xFF540C;

#define PC_START_PC_START10           0x0003 // Bit 1-0
#define PC_START_PC_START             0xFFFC // Bit 15-2

/****************************************************************************
* CODEC_MIC_REG
****************************************************************************/

#define CODEC_MIC_REG_adr 0xFF5800

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short MIC_MODE             : 2; // Bit 1-0
    unsigned short MIC_PD               : 1; // Bit 2
    unsigned short MIC_MUTE             : 1; // Bit 3
    unsigned short MIC_GAIN             : 4; // Bit 7-4
    unsigned short MIC_OFFCOM_SG        : 1; // Bit 8
    unsigned short MIC_OFFCOM_ON        : 1; // Bit 9
    unsigned short DSP_CTRL             : 1; // Bit 10
    unsigned short MICH_ON              : 1; // Bit 11
    unsigned short MIC_CADJ             : 2; // Bit 13-12
  };
} CODEC_MIC_REG_type;

__root __no_init volatile union
{
  unsigned short CODEC_MIC_REG;
  struct
  {
    unsigned short MIC_MODE             : 2; // Bit 1-0
    unsigned short MIC_PD               : 1; // Bit 2
    unsigned short MIC_MUTE             : 1; // Bit 3
    unsigned short MIC_GAIN             : 4; // Bit 7-4
    unsigned short MIC_OFFCOM_SG        : 1; // Bit 8
    unsigned short MIC_OFFCOM_ON        : 1; // Bit 9
    unsigned short DSP_CTRL             : 1; // Bit 10
    unsigned short MICH_ON              : 1; // Bit 11
    unsigned short MIC_CADJ             : 2; // Bit 13-12
  } CODEC_MIC_REG_bit;
} @ 0xFF5800;

#define CODEC_MIC_MIC_MODE             0x0003 // Bit 1-0
#define CODEC_MIC_MIC_PD               0x0004 // Bit 2
#define CODEC_MIC_MIC_MUTE             0x0008 // Bit 3
#define CODEC_MIC_MIC_GAIN             0x00F0 // Bit 7-4
#define CODEC_MIC_MIC_OFFCOM_SG        0x0100 // Bit 8
#define CODEC_MIC_MIC_OFFCOM_ON        0x0200 // Bit 9
#define CODEC_MIC_DSP_CTRL             0x0400 // Bit 10
#define CODEC_MIC_MICH_ON              0x0800 // Bit 11
#define CODEC_MIC_MIC_CADJ             0x3000 // Bit 13-12

__root __no_init volatile union
{
  unsigned short CODEC_MIC2_REG;
  struct
  {
    unsigned short MIC2_PD              : 1; // Bit 0
    unsigned short MIC2_MUTE            : 1; // Bit 1
    unsigned short MIC2_OFFCOM_SG       : 1; // Bit 2
    unsigned short MIC2_OFFCOM_ON       : 1; // Bit 3
    unsigned short MIC2_GAIN            : 4; // Bit 7-4
    unsigned short MIC2_PMUX            : 3; // Bit 10-8
    unsigned short MIC2_NMUX            : 3; // Bit 13-11
    unsigned short MIC2_CADJ            : 2; // Bit 15-14
  } CODEC_MIC2_REG_bit;
} @ 0xFF5810;

/****************************************************************************
 * CODEC_LSR_AUTO_REG 
****************************************************************************/
__root __no_init volatile union
{
  unsigned short CODEC_LSR_AUTO_REG;
  struct
  {
    unsigned short LSR_CONFIG           : 3; 
  } CODEC_LSR_AUTO_REG_bit;
} @ 0xFF5818;

/****************************************************************************
* CODEC_LSR_REG
****************************************************************************/
__root __no_init volatile union
{
  unsigned short CLASSD_MIC2_REG;
  struct
  {
    unsigned short MIC2_AD_ON           : 1; 
    unsigned short MIC2_PAOUT           : 1;
    unsigned short MIC2_PAOUT_GAIN      : 1;
    unsigned short MIC2_PAOUT_PSRR      : 1;
    unsigned short PAOUT_INPUT          : 1;
    unsigned short not_used             : 11;
  } CLASSD_MIC2_REG_bit;
} @ 0xFF5C0A;

/****************************************************************************
* CODEC_LSR_REG
****************************************************************************/

#define CODEC_LSR_REG_adr 0xFF5802

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short LSRP_MODE            : 2; // Bit 1-0
    unsigned short LSRP_PD              : 1; // Bit 2
    unsigned short LSRN_MODE            : 2; // Bit 4-3
    unsigned short LSRN_PD              : 1; // Bit 5
    unsigned short LSRATT               : 3; // Bit 8-6
    unsigned short LSREN_SE             : 1; // Bit 9
  };
} CODEC_LSR_REG_type;

__root __no_init volatile union
{
  unsigned short CODEC_LSR_REG;
  struct
  {
    unsigned short LSRP_MODE            : 2; // Bit 1-0
    unsigned short LSRP_PD              : 1; // Bit 2
    unsigned short LSRN_MODE            : 2; // Bit 4-3
    unsigned short LSRN_PD              : 1; // Bit 5
    unsigned short LSRATT               : 3; // Bit 8-6
    unsigned short LSREN_SE             : 1; // Bit 9
  } CODEC_LSR_REG_bit;
} @ 0xFF5802;

#define CODEC_LSR_LSRP_MODE            0x0003 // Bit 1-0
#define CODEC_LSR_LSRP_PD              0x0004 // Bit 2
#define CODEC_LSR_LSRN_MODE            0x0018 // Bit 4-3
#define CODEC_LSR_LSRN_PD              0x0020 // Bit 5
#define CODEC_LSR_LSRATT               0x01C0 // Bit 8-6
#define CODEC_LSR_LSREN_SE             0x0200 // Bit 9

/****************************************************************************
* CODEC_VREF_REG
****************************************************************************/

#define CODEC_VREF_REG_adr 0xFF5804

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short VREF_PD              : 1; // Bit 0
    unsigned short VREF_FILT_PD         : 1; // Bit 1
    unsigned short VREF_FILT_CADJ       : 2; // Bit 3-2
    unsigned short VREF_INIT            : 1; // Bit 4
    unsigned short AMP1V5_PD            : 1; // Bit 5
    unsigned short VREF_BG_PD           : 1; // Bit 6
    unsigned short BIAS_PD              : 1; // Bit 7
    unsigned short AGND_LSR_PD          : 1; // Bit 8
    unsigned short REFINT_PD            : 1; // Bit 9
  };
} CODEC_VREF_REG_type;

__root __no_init volatile union
{
  unsigned short CODEC_VREF_REG;
  struct
  {
    unsigned short VREF_PD              : 1; // Bit 0
    unsigned short VREF_FILT_PD         : 1; // Bit 1
    unsigned short VREF_FILT_CADJ       : 2; // Bit 3-2
    unsigned short VREF_INIT            : 1; // Bit 4
    unsigned short AMP1V5_PD            : 1; // Bit 5
    unsigned short VREF_BG_PD           : 1; // Bit 6
    unsigned short BIAS_PD              : 1; // Bit 7
    unsigned short AGND_LSR_PD          : 1; // Bit 8
    unsigned short REFINT_PD            : 1; // Bit 9
  } CODEC_VREF_REG_bit;
} @ 0xFF5804;

#define CODEC_VREF_VREF_PD              0x0001 // Bit 0
#define CODEC_VREF_VREF_FILT_PD         0x0002 // Bit 1
#define CODEC_VREF_VREF_FILT_CADJ       0x000C // Bit 3-2
#define CODEC_VREF_VREF_INIT            0x0010 // Bit 4
#define CODEC_VREF_AMP1V5_PD            0x0020 // Bit 5
#define CODEC_VREF_VREF_BG_PD           0x0040 // Bit 6
#define CODEC_VREF_BIAS_PD              0x0080 // Bit 7
#define CODEC_VREF_AGND_LSR_PD          0x0100 // Bit 8
#define CODEC_VREF_REFINT_PD            0x0200 // Bit 9

/****************************************************************************
* CODEC_TONE_REG
****************************************************************************/

#define CODEC_TONE_REG_adr 0xFF5806

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CID_PD               : 1; // Bit 0
    unsigned short CID_PR_DIS           : 1; // Bit 1
    unsigned short RNG_PD               : 1; // Bit 2
    unsigned short RNG_PR_DIS           : 1; // Bit 3
    unsigned short PARA_PD              : 1; // Bit 4
    unsigned short PARA_PR_DIS          : 1; // Bit 5
    unsigned short RNG_CMP_PD           : 1; // Bit 6
  };
} CODEC_TONE_REG_type;

__root __no_init volatile union
{
  unsigned short CODEC_TONE_REG;
  struct
  {
    unsigned short CID_PD               : 1; // Bit 0
    unsigned short CID_PR_DIS           : 1; // Bit 1
    unsigned short RNG_PD               : 1; // Bit 2
    unsigned short RNG_PR_DIS           : 1; // Bit 3
    unsigned short PARA_PD              : 1; // Bit 4
    unsigned short PARA_PR_DIS          : 1; // Bit 5
    unsigned short RNG_CMP_PD           : 1; // Bit 6
  } CODEC_TONE_REG_bit;
} @ 0xFF5806;

#define CODEC_TONE_CID_PD               0x0001 // Bit 0
#define CODEC_TONE_CID_PR_DIS           0x0002 // Bit 1
#define CODEC_TONE_RNG_PD               0x0004 // Bit 2
#define CODEC_TONE_RNG_PR_DIS           0x0008 // Bit 3
#define CODEC_TONE_PARA_PD              0x0010 // Bit 4
#define CODEC_TONE_PARA_PR_DIS          0x0020 // Bit 5
#define CODEC_TONE_RNG_CMP_PD           0x0040 // Bit 6

/****************************************************************************
* CODEC_ADDA_REG
****************************************************************************/

#define CODEC_ADDA_REG_adr 0xFF5808

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DA_PD                : 1; // Bit 0
    unsigned short AD_PD                : 1; // Bit 1
    unsigned short DA_CADJ              : 2; // Bit 3-2
    unsigned short AD_CADJ              : 2; // Bit 5-4
    unsigned short DA_DITH_OFF          : 1; // Bit 6
    unsigned short AD_DITH_OFF          : 1; // Bit 7
    unsigned short DA_HBW               : 1; // Bit 8
    unsigned short LPF_PD               : 1; // Bit 9
    unsigned short LPF_BW               : 3; // Bit 12-10
    unsigned short ADC_VREF_LSR         : 2; // Bit 14-13
    unsigned short AUTO_SYNC            : 1; // Bit 15
  };
} CODEC_ADDA_REG_type;

__root __no_init volatile union
{
  unsigned short CODEC_ADDA_REG;
  struct
  {
    unsigned short DA_PD                : 1; // Bit 0
    unsigned short AD_PD                : 1; // Bit 1
    unsigned short DA_CADJ              : 2; // Bit 3-2
    unsigned short AD_CADJ              : 2; // Bit 5-4
    unsigned short DA_DITH_OFF          : 1; // Bit 6
    unsigned short AD_DITH_OFF          : 1; // Bit 7
    unsigned short DA_HBW               : 1; // Bit 8
    unsigned short LPF_PD               : 1; // Bit 9
    unsigned short LPF_BW               : 3; // Bit 12-10
    unsigned short ADC_VREF_LSR         : 2; // Bit 14-13
    unsigned short AUTO_SYNC            : 1; // Bit 15
  } CODEC_ADDA_REG_bit;
} @ 0xFF5808;

#define CODEC_ADDA_DA_PD                0x0001 // Bit 0
#define CODEC_ADDA_AD_PD                0x0002 // Bit 1
#define CODEC_ADDA_DA_CADJ              0x000C // Bit 3-2
#define CODEC_ADDA_AD_CADJ              0x0030 // Bit 5-4
#define CODEC_ADDA_DA_DITH_OFF          0x0040 // Bit 6
#define CODEC_ADDA_AD_DITH_OFF          0x0080 // Bit 7
#define CODEC_ADDA_DA_HBW               0x0100 // Bit 8
#define CODEC_ADDA_LPF_PD               0x0200 // Bit 9
#define CODEC_ADDA_LPF_BW               0x1C00 // Bit 12-10
#define CODEC_ADDA_ADC_VREF_LSR         0x6000 // Bit 14-13
#define CODEC_ADDA_AUTO_SYNC            0x8000 // Bit 15

/****************************************************************************
* CODEC_OFFSET1_REG
****************************************************************************/

#define CODEC_OFFSET1_REG_adr 0xFF580A

__root __no_init volatile unsigned short CODEC_OFFSET1_REG @ 0xFF580A;

/****************************************************************************
* CODEC_TEST_CTRL_REG
****************************************************************************/

#define CODEC_TEST_CTRL_REG_adr 0xFF580C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TCR                  : 12; // Bit 11-0
    unsigned short COR_ON               : 1; // Bit 12
    unsigned short COR_STAT             : 1; // Bit 13
    unsigned short CODEC_PROT           : 1; // Bit 14
  };
} CODEC_TEST_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short CODEC_TEST_CTRL_REG;
  struct
  {
    unsigned short TCR                  : 12; // Bit 11-0
    unsigned short COR_ON               : 1; // Bit 12
    unsigned short COR_STAT             : 1; // Bit 13
    unsigned short CODEC_PROT           : 1; // Bit 14
  } CODEC_TEST_CTRL_REG_bit;
} @ 0xFF580C;

#define CODEC_TEST_CTRL_TCR                  0x0FFF // Bit 11-0
#define CODEC_TEST_CTRL_COR_ON               0x1000 // Bit 12
#define CODEC_TEST_CTRL_COR_STAT             0x2000 // Bit 13
#define CODEC_TEST_CTRL_CODEC_PROT           0x4000 // Bit 14

/****************************************************************************
* CODEC_OFFSET2_REG
****************************************************************************/

#define CODEC_OFFSET2_REG_adr 0xFF580E

__root __no_init volatile unsigned short CODEC_OFFSET2_REG @ 0xFF580E;

/****************************************************************************
* CODEC_MIC2_OFFSET1_REG
****************************************************************************/

#define CODEC_MIC2_OFFSET1_REG_adr 0xFF5812

__root __no_init volatile unsigned short CODEC_MIC2_OFFSET1_REG @ 0xFF5812;

/****************************************************************************
* CODEC_MIC2_OFFSET2_REG
****************************************************************************/

#define CODEC_MIC2_OFFSET2_REG_adr 0xFF5814

__root __no_init volatile unsigned short CODEC_MIC2_OFFSET2_REG @ 0xFF5814;

/****************************************************************************
* CLASSD_CTRL_REG
****************************************************************************/

#define CLASSD_CTRL_REG_adr 0xFF5C00

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLASSD_PD            : 1; // Bit 0
    unsigned short CLASSD_PROT          : 1; // Bit 1
    unsigned short CLASSD_VOUT          : 2; // Bit 3-2
    unsigned short CLASSD_CLIP          : 3; // Bit 6-4
    unsigned short CLASSD_INT_BIT       : 1; // Bit 7
    unsigned short CLASSD_DITH_D        : 2; // Bit 9-8
    unsigned short CLASSD_DITH_A        : 2; // Bit 11-10
    unsigned short CLASSD_MODE          : 1; // Bit 12
    unsigned short CLASSD_MINT          : 1; // Bit 13
    unsigned short CLASSD_MOPEN         : 1; // Bit 14
    unsigned short CLASSD_POPEN         : 1; // Bit 15
  };
} CLASSD_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short CLASSD_CTRL_REG;
  struct
  {
    unsigned short CLASSD_PD            : 1; // Bit 0
    unsigned short CLASSD_PROT          : 1; // Bit 1
    unsigned short CLASSD_VOUT          : 2; // Bit 3-2
    unsigned short CLASSD_CLIP          : 3; // Bit 6-4
    unsigned short CLASSD_INT_BIT       : 1; // Bit 7
    unsigned short CLASSD_DITH_D        : 2; // Bit 9-8
    unsigned short CLASSD_DITH_A        : 2; // Bit 11-10
    unsigned short CLASSD_MODE          : 1; // Bit 12
    unsigned short CLASSD_MINT          : 1; // Bit 13
    unsigned short CLASSD_MOPEN         : 1; // Bit 14
    unsigned short CLASSD_POPEN         : 1; // Bit 15
  } CLASSD_CTRL_REG_bit;
} @ 0xFF5C00;

#define CLASSD_CTRL_CLASSD_PD            0x0001 // Bit 0
#define CLASSD_CTRL_CLASSD_PROT          0x0002 // Bit 1
#define CLASSD_CTRL_CLASSD_VOUT          0x000C // Bit 3-2
#define CLASSD_CTRL_CLASSD_CLIP          0x0070 // Bit 6-4
#define CLASSD_CTRL_CLASSD_INT_BIT       0x0080 // Bit 7
#define CLASSD_CTRL_CLASSD_DITH_D        0x0300 // Bit 9-8
#define CLASSD_CTRL_CLASSD_DITH_A        0x0C00 // Bit 11-10
#define CLASSD_CTRL_CLASSD_MODE          0x1000 // Bit 12
#define CLASSD_CTRL_CLASSD_MINT          0x2000 // Bit 13
#define CLASSD_CTRL_CLASSD_MOPEN         0x4000 // Bit 14
#define CLASSD_CTRL_CLASSD_POPEN         0x8000 // Bit 15

/****************************************************************************
* CLASSD_CLEAR_INT_REG
****************************************************************************/

#define CLASSD_CLEAR_INT_REG_adr 0xFF5C02

__root __no_init volatile unsigned short CLASSD_CLEAR_INT_REG @ 0xFF5C02;

/****************************************************************************
* CLASSD_BUZZER_REG
****************************************************************************/

#define CLASSD_BUZZER_REG_adr 0xFF5C04

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLASSD_BUZ_GAIN      : 4; // Bit 3-0
    unsigned short CLASSD_BUZ_MODE      : 1; // Bit 4
  };
} CLASSD_BUZZER_REG_type;

__root __no_init volatile union
{
  unsigned short CLASSD_BUZZER_REG;
  struct
  {
    unsigned short CLASSD_BUZ_GAIN      : 4; // Bit 3-0
    unsigned short CLASSD_BUZ_MODE      : 1; // Bit 4
  } CLASSD_BUZZER_REG_bit;
} @ 0xFF5C04;

#define CLASSD_BUZZER_CLASSD_BUZ_GAIN      0x000F // Bit 3-0
#define CLASSD_BUZZER_CLASSD_BUZ_MODE      0x0010 // Bit 4

/****************************************************************************
* CLASSD_TEST_REG
****************************************************************************/

#define CLASSD_TEST_REG_adr 0xFF5C06

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLASSD_SWITCH        : 1; // Bit 0
    unsigned short CLASSD_RST_D         : 1; // Bit 1
    unsigned short CLASSD_RST_A         : 1; // Bit 2
    unsigned short CLASSD_FORCE         : 1; // Bit 3
    unsigned short CLASSD_ANA_TEST      : 3; // Bit 6-4
  };
} CLASSD_TEST_REG_type;

__root __no_init volatile union
{
  unsigned short CLASSD_TEST_REG;
  struct
  {
    unsigned short CLASSD_SWITCH        : 1; // Bit 0
    unsigned short CLASSD_RST_D         : 1; // Bit 1
    unsigned short CLASSD_RST_A         : 1; // Bit 2
    unsigned short CLASSD_FORCE         : 1; // Bit 3
    unsigned short CLASSD_ANA_TEST      : 3; // Bit 6-4
  } CLASSD_TEST_REG_bit;
} @ 0xFF5C06;

#define CLASSD_TEST_CLASSD_SWITCH        0x0001 // Bit 0
#define CLASSD_TEST_CLASSD_RST_D         0x0002 // Bit 1
#define CLASSD_TEST_CLASSD_RST_A         0x0004 // Bit 2
#define CLASSD_TEST_CLASSD_FORCE         0x0008 // Bit 3
#define CLASSD_TEST_CLASSD_ANA_TEST      0x0070 // Bit 6-4

/****************************************************************************
* CLASSD_NR_REG
****************************************************************************/

#define CLASSD_NR_REG_adr 0xFF5C08

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLASSD_NR_ACTIVE     : 1; // Bit 0
    unsigned short CLASSD_NR_LVL        : 3; // Bit 3-1
    unsigned short CLASSD_NR_TON        : 4; // Bit 7-4
    unsigned short CLASSD_NR_HYST       : 2; // Bit 9-8
    unsigned short CLASSD_NR_ZERO       : 2; // Bit 11-10
  };
} CLASSD_NR_REG_type;

__root __no_init volatile union
{
  unsigned short CLASSD_NR_REG;
  struct
  {
    unsigned short CLASSD_NR_ACTIVE     : 1; // Bit 0
    unsigned short CLASSD_NR_LVL        : 3; // Bit 3-1
    unsigned short CLASSD_NR_TON        : 4; // Bit 7-4
    unsigned short CLASSD_NR_HYST       : 2; // Bit 9-8
    unsigned short CLASSD_NR_ZERO       : 2; // Bit 11-10
  } CLASSD_NR_REG_bit;
} @ 0xFF5C08;

#define CLASSD_NR_CLASSD_NR_ACTIVE     0x0001 // Bit 0
#define CLASSD_NR_CLASSD_NR_LVL        0x000E // Bit 3-1
#define CLASSD_NR_CLASSD_NR_TON        0x00F0 // Bit 7-4
#define CLASSD_NR_CLASSD_NR_HYST       0x0300 // Bit 9-8
#define CLASSD_NR_CLASSD_NR_ZERO       0x0C00 // Bit 11-10

/****************************************************************************
* DIP_STACK_REG
****************************************************************************/

#define DIP_STACK_REG_adr 0xFF6000

__root __no_init volatile unsigned short DIP_STACK_REG @ 0xFF6000;

/****************************************************************************
* DIP_PC_REG
****************************************************************************/

#define DIP_PC_REG_adr 0xFF6002

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DIP_PC               : 8; // Bit 7-0
    unsigned short DIP_BANK             : 1; // Bit 8
  };
} DIP_PC_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_PC_REG;
  struct
  {
    unsigned short DIP_PC               : 8; // Bit 7-0
    unsigned short DIP_BANK             : 1; // Bit 8
  } DIP_PC_REG_bit;
} @ 0xFF6002;

#define DIP_PC_DIP_PC               0x00FF // Bit 7-0
#define DIP_PC_DIP_BANK             0x0100 // Bit 8

/****************************************************************************
* DIP_STATUS_REG
****************************************************************************/

#define DIP_STATUS_REG_adr 0xFF6004

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DIP_INT_VEC          : 4; // Bit 3-0
    unsigned short PD1_INT              : 1; // Bit 4
    unsigned short DIP_BRK_INT          : 1; // Bit 5
    unsigned short PRESCALER            : 1; // Bit 6
    unsigned short URST                 : 1; // Bit 7
  };
} DIP_STATUS_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_STATUS_REG;
  struct
  {
    unsigned short DIP_INT_VEC          : 4; // Bit 3-0
    unsigned short PD1_INT              : 1; // Bit 4
    unsigned short DIP_BRK_INT          : 1; // Bit 5
    unsigned short PRESCALER            : 1; // Bit 6
    unsigned short URST                 : 1; // Bit 7
  } DIP_STATUS_REG_bit;
} @ 0xFF6004;

#define DIP_STATUS_DIP_INT_VEC          0x000F // Bit 3-0
#define DIP_STATUS_PD1_INT              0x0010 // Bit 4
#define DIP_STATUS_DIP_BRK_INT          0x0020 // Bit 5
#define DIP_STATUS_PRESCALER            0x0040 // Bit 6
#define DIP_STATUS_URST                 0x0080 // Bit 7

/****************************************************************************
* DIP_CTRL_REG
****************************************************************************/

#define DIP_CTRL_REG_adr 0xFF6006

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DIP_INT_VEC          : 4; // Bit 3-0
    unsigned short PD1_INT              : 1; // Bit 4
    unsigned short DIP_BRK_INT          : 1; // Bit 5
    unsigned short PRESCALER            : 1; // Bit 6
    unsigned short URST                 : 1; // Bit 7
  };
} DIP_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_CTRL_REG;
  struct
  {
    unsigned short DIP_INT_VEC          : 4; // Bit 3-0
    unsigned short PD1_INT              : 1; // Bit 4
    unsigned short DIP_BRK_INT          : 1; // Bit 5
    unsigned short PRESCALER            : 1; // Bit 6
    unsigned short URST                 : 1; // Bit 7
  } DIP_CTRL_REG_bit;
} @ 0xFF6006;

#define DIP_CTRL_DIP_INT_VEC          0x000F // Bit 3-0
#define DIP_CTRL_PD1_INT              0x0010 // Bit 4
#define DIP_CTRL_DIP_BRK_INT          0x0020 // Bit 5
#define DIP_CTRL_PRESCALER            0x0040 // Bit 6
#define DIP_CTRL_URST                 0x0080 // Bit 7

/****************************************************************************
* DIP_STATUS1_REG
****************************************************************************/

#define DIP_STATUS1_REG_adr 0xFF6008

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DIP_VNMI_VEC         : 4; // Bit 3-0
  };
} DIP_STATUS1_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_STATUS1_REG;
  struct
  {
    unsigned short DIP_VNMI_VEC         : 4; // Bit 3-0
  } DIP_STATUS1_REG_bit;
} @ 0xFF6008;

#define DIP_STATUS1_DIP_VNMI_VEC         0x000F // Bit 3-0

/****************************************************************************
* DIP_CTRL1_REG
****************************************************************************/

#define DIP_CTRL1_REG_adr 0xFF600A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DIP_VNMI_VEC         : 4; // Bit 3-0
  };
} DIP_CTRL1_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_CTRL1_REG;
  struct
  {
    unsigned short DIP_VNMI_VEC         : 4; // Bit 3-0
  } DIP_CTRL1_REG_bit;
} @ 0xFF600A;

#define DIP_CTRL1_DIP_VNMI_VEC         0x000F // Bit 3-0

/****************************************************************************
* DIP_SLOT_NUMBER_REG
****************************************************************************/

#define DIP_SLOT_NUMBER_REG_adr 0xFF600C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SLOT_CNTER           : 5; // Bit 4-0
  };
} DIP_SLOT_NUMBER_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_SLOT_NUMBER_REG;
  struct
  {
    unsigned short SLOT_CNTER           : 5; // Bit 4-0
  } DIP_SLOT_NUMBER_REG_bit;
} @ 0xFF600C;

#define DIP_SLOT_NUMBER_SLOT_CNTER           0x001F // Bit 4-0

/****************************************************************************
* DIP_CTRL2_REG
****************************************************************************/

#define DIP_CTRL2_REG_adr 0xFF600E

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DBUF                 : 1; // Bit 0
    unsigned short PRE_ACT              : 1; // Bit 1
    unsigned short BRK_PRE_OVR          : 1; // Bit 2
    unsigned short                      : 1; // Bit 3
    unsigned short PD1_INT              : 1; // Bit 4
    unsigned short DIP_BRK              : 1; // Bit 5
    unsigned short                      : 1; // Bit 6
    unsigned short EN_8DIV9             : 1; // Bit 7
    unsigned short SLOTCNT_RES          : 1; // Bit 8
  };
} DIP_CTRL2_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_CTRL2_REG;
  struct
  {
    unsigned short DBUF                 : 1; // Bit 0
    unsigned short PRE_ACT              : 1; // Bit 1
    unsigned short BRK_PRE_OVR          : 1; // Bit 2
    unsigned short                      : 1; // Bit 3
    unsigned short PD1_INT              : 1; // Bit 4
    unsigned short DIP_BRK              : 1; // Bit 5
    unsigned short                      : 1; // Bit 6
    unsigned short EN_8DIV9             : 1; // Bit 7
    unsigned short SLOTCNT_RES          : 1; // Bit 8
  } DIP_CTRL2_REG_bit;
} @ 0xFF600E;

#define DIP_CTRL2_DBUF                 0x0001 // Bit 0
#define DIP_CTRL2_PRE_ACT              0x0002 // Bit 1
#define DIP_CTRL2_BRK_PRE_OVR          0x0004 // Bit 2
#define DIP_CTRL2_PD1_INT              0x0010 // Bit 4
#define DIP_CTRL2_DIP_BRK              0x0020 // Bit 5
#define DIP_CTRL2_EN_8DIV9             0x0080 // Bit 7
#define DIP_CTRL2_SLOTCNT_RES          0x0100 // Bit 8

/****************************************************************************
* DIP_MOD_SEL_REG
****************************************************************************/

#define DIP_MOD_SEL_REG_adr 0xFF6012

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short ARMOD0               : 1; // Bit 0
    unsigned short ARMOD1               : 1; // Bit 1
    unsigned short ARMOD2               : 1; // Bit 2
    unsigned short ARMOD3               : 1; // Bit 3
    unsigned short AWMOD0               : 1; // Bit 4
    unsigned short AWMOD1               : 1; // Bit 5
    unsigned short AWMOD2               : 1; // Bit 6
    unsigned short AWMOD3               : 1; // Bit 7
  };
} DIP_MOD_SEL_REG_type;

__root __no_init volatile union
{
  unsigned short DIP_MOD_SEL_REG;
  struct
  {
    unsigned short ARMOD0               : 1; // Bit 0
    unsigned short ARMOD1               : 1; // Bit 1
    unsigned short ARMOD2               : 1; // Bit 2
    unsigned short ARMOD3               : 1; // Bit 3
    unsigned short AWMOD0               : 1; // Bit 4
    unsigned short AWMOD1               : 1; // Bit 5
    unsigned short AWMOD2               : 1; // Bit 6
    unsigned short AWMOD3               : 1; // Bit 7
  } DIP_MOD_SEL_REG_bit;
} @ 0xFF6012;

#define DIP_MOD_SEL_ARMOD0               0x0001 // Bit 0
#define DIP_MOD_SEL_ARMOD1               0x0002 // Bit 1
#define DIP_MOD_SEL_ARMOD2               0x0004 // Bit 2
#define DIP_MOD_SEL_ARMOD3               0x0008 // Bit 3
#define DIP_MOD_SEL_AWMOD0               0x0010 // Bit 4
#define DIP_MOD_SEL_AWMOD1               0x0020 // Bit 5
#define DIP_MOD_SEL_AWMOD2               0x0040 // Bit 6
#define DIP_MOD_SEL_AWMOD3               0x0080 // Bit 7

/****************************************************************************
* DIP_MOD_VAL_REG
****************************************************************************/

#define DIP_MOD_VAL_REG_adr 0xFF6014

__root __no_init volatile unsigned short DIP_MOD_VAL_REG @ 0xFF6014;

/****************************************************************************
* BMC_CTRL_REG
****************************************************************************/

#define BMC_CTRL_REG_adr 0xFF6400

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 8; // Bit 7-0
    unsigned short SIO_PD               : 1; // Bit 8
    unsigned short                      : 4; // Bit 12-9
    unsigned short BCNT_INH             : 1; // Bit 13
  };
} BMC_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short BMC_CTRL_REG;
  struct
  {
    unsigned short                      : 8; // Bit 7-0
    unsigned short SIO_PD               : 1; // Bit 8
    unsigned short                      : 4; // Bit 12-9
    unsigned short BCNT_INH             : 1; // Bit 13
  } BMC_CTRL_REG_bit;
} @ 0xFF6400;

#define BMC_CTRL_SIO_PD               0x0100 // Bit 8
#define BMC_CTRL_BCNT_INH             0x2000 // Bit 13

/****************************************************************************
* BMC_CTRL2_REG
****************************************************************************/

#define BMC_CTRL2_REG_adr 0xFF6402

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 3; // Bit 2-0
    unsigned short RCV_CTL              : 5; // Bit 7-3
    unsigned short RCK_SEL              : 1; // Bit 8
  };
} BMC_CTRL2_REG_type;

__root __no_init volatile union
{
  unsigned short BMC_CTRL2_REG;
  struct
  {
    unsigned short                      : 3; // Bit 2-0
    unsigned short RCV_CTL              : 5; // Bit 7-3
    unsigned short RCK_SEL              : 1; // Bit 8
  } BMC_CTRL2_REG_bit;
} @ 0xFF6402;

#define BMC_CTRL2_RCV_CTL              0x00F8 // Bit 7-3
#define BMC_CTRL2_RCK_SEL              0x0100 // Bit 8

/****************************************************************************
* BMC_TX_SFIELDL_REG
****************************************************************************/

#define BMC_TX_SFIELDL_REG_adr 0xFF6404

__root __no_init volatile unsigned short BMC_TX_SFIELDL_REG @ 0xFF6404;

/****************************************************************************
* BMC_TX_SFIELDH_REG
****************************************************************************/

#define BMC_TX_SFIELDH_REG_adr 0xFF6406

__root __no_init volatile unsigned short BMC_TX_SFIELDH_REG @ 0xFF6406;

/****************************************************************************
* BMC_RX_SFIELDL_REG
****************************************************************************/

#define BMC_RX_SFIELDL_REG_adr 0xFF6408

__root __no_init volatile unsigned short BMC_RX_SFIELDL_REG @ 0xFF6408;

/****************************************************************************
* BMC_RX_SFIELDH_REG
****************************************************************************/

#define BMC_RX_SFIELDH_REG_adr 0xFF640A

__root __no_init volatile unsigned short BMC_RX_SFIELDH_REG @ 0xFF640A;

/****************************************************************************
* RF_BURST_MODE_CTRL_REG
****************************************************************************/

#define RF_BURST_MODE_CTRL_REG_adr 0xFF7000

typedef union
{
  unsigned long Value;
  struct
  {
    unsigned long CN                   : 7; // Bit 6-0
    unsigned long RFCAL                : 6; // Bit 12-7
    unsigned long RSSI_PA_MODE         : 1; // Bit 13
    unsigned long FAD                  : 2; // Bit 15-14
    unsigned long RX_TX                : 2; // Bit 17-16
  };
} RF_BURST_MODE_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned long RF_BURST_MODE_CTRL_REG;
  struct
  {
    unsigned long CN                   : 7; // Bit 6-0
    unsigned long RFCAL                : 6; // Bit 12-7
    unsigned long RSSI_PA_MODE         : 1; // Bit 13
    unsigned long FAD                  : 2; // Bit 15-14
    unsigned long RX_TX                : 2; // Bit 17-16
  } RF_BURST_MODE_CTRL_REG_bit;
} @ 0xFF7000;

#define RF_BURST_MODE_CTRL_CN                   0x007F // Bit 6-0
#define RF_BURST_MODE_CTRL_RFCAL                0x1F80 // Bit 12-7
#define RF_BURST_MODE_CTRL_RSSI_PA_MODE         0x2000 // Bit 13
#define RF_BURST_MODE_CTRL_FAD                  0xC000 // Bit 15-14
#define RF_BURST_MODE_CTRL_RX_TX                0x30000 // Bit 17-16

/****************************************************************************
* RF_ALW_EN_REG
****************************************************************************/

#define RF_ALW_EN_REG_adr 0xFF7008

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PORT4_ALW_EN         : 1; // Bit 0
    unsigned short PORT3_ALW_EN         : 1; // Bit 1
    unsigned short PORT2_ALW_EN         : 1; // Bit 2
    unsigned short PORT1_ALW_EN         : 1; // Bit 3
    unsigned short PLLCLOSED_ALW_EN     : 1; // Bit 4
    unsigned short SYNTH_ALW_EN         : 1; // Bit 5
    unsigned short BIAS_ALW_EN          : 1; // Bit 6
    unsigned short RSSIPH_ALW_EN        : 1; // Bit 7
    unsigned short DEM_ALW_EN           : 1; // Bit 8
    unsigned short ADC_ALW_EN           : 1; // Bit 9
    unsigned short IF_ALW_EN            : 1; // Bit 10
    unsigned short LNAMIX_ALW_EN        : 1; // Bit 11
    unsigned short PADR_ALW_EN          : 1; // Bit 12
  };
} RF_ALW_EN_REG_type;

__root __no_init volatile union
{
  unsigned short RF_ALW_EN_REG;
  struct
  {
    unsigned short PORT4_ALW_EN         : 1; // Bit 0
    unsigned short PORT3_ALW_EN         : 1; // Bit 1
    unsigned short PORT2_ALW_EN         : 1; // Bit 2
    unsigned short PORT1_ALW_EN         : 1; // Bit 3
    unsigned short PLLCLOSED_ALW_EN     : 1; // Bit 4
    unsigned short SYNTH_ALW_EN         : 1; // Bit 5
    unsigned short BIAS_ALW_EN          : 1; // Bit 6
    unsigned short RSSIPH_ALW_EN        : 1; // Bit 7
    unsigned short DEM_ALW_EN           : 1; // Bit 8
    unsigned short ADC_ALW_EN           : 1; // Bit 9
    unsigned short IF_ALW_EN            : 1; // Bit 10
    unsigned short LNAMIX_ALW_EN        : 1; // Bit 11
    unsigned short PADR_ALW_EN          : 1; // Bit 12
  } RF_ALW_EN_REG_bit;
} @ 0xFF7008;

#define RF_ALW_EN_PORT4_ALW_EN         0x0001 // Bit 0
#define RF_ALW_EN_PORT3_ALW_EN         0x0002 // Bit 1
#define RF_ALW_EN_PORT2_ALW_EN         0x0004 // Bit 2
#define RF_ALW_EN_PORT1_ALW_EN         0x0008 // Bit 3
#define RF_ALW_EN_PLLCLOSED_ALW_EN     0x0010 // Bit 4
#define RF_ALW_EN_SYNTH_ALW_EN         0x0020 // Bit 5
#define RF_ALW_EN_BIAS_ALW_EN          0x0040 // Bit 6
#define RF_ALW_EN_RSSIPH_ALW_EN        0x0080 // Bit 7
#define RF_ALW_EN_DEM_ALW_EN           0x0100 // Bit 8
#define RF_ALW_EN_ADC_ALW_EN           0x0200 // Bit 9
#define RF_ALW_EN_IF_ALW_EN            0x0400 // Bit 10
#define RF_ALW_EN_LNAMIX_ALW_EN        0x0800 // Bit 11
#define RF_ALW_EN_PADR_ALW_EN          0x1000 // Bit 12

/****************************************************************************
* RF_PORT_RSSI_SI_REG
****************************************************************************/

#define RF_PORT_RSSI_SI_REG_adr 0xFF700A

__root __no_init volatile unsigned short RF_PORT_RSSI_SI_REG @ 0xFF700A;

/****************************************************************************
* RF_TX_SI_REG
****************************************************************************/

#define RF_TX_SI_REG_adr 0xFF700C

__root __no_init volatile unsigned short RF_TX_SI_REG @ 0xFF700C;

/****************************************************************************
* RF_RX_SI_REG
****************************************************************************/

#define RF_RX_SI_REG_adr 0xFF700E

__root __no_init volatile unsigned short RF_RX_SI_REG @ 0xFF700E;

/****************************************************************************
* RF_PORT1_DCF_REG
****************************************************************************/

#define RF_PORT1_DCF_REG_adr 0xFF7010

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
    unsigned short PA_PS                : 1; // Bit 15
  };
} RF_PORT1_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PORT1_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
    unsigned short PA_PS                : 1; // Bit 15
  } RF_PORT1_DCF_REG_bit;
} @ 0xFF7010;

#define RF_PORT1_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_PORT1_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_PORT1_DCF_EN_BY_TX             0x1000 // Bit 12
#define RF_PORT1_DCF_EN_BY_RX             0x2000 // Bit 13
#define RF_PORT1_DCF_SSI                  0x4000 // Bit 14
#define RF_PORT1_DCF_PA_PS                0x8000 // Bit 15

/****************************************************************************
* RF_PORT2_DCF_REG
****************************************************************************/

#define RF_PORT2_DCF_REG_adr 0xFF7012

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
    unsigned short PA_PS                : 1; // Bit 15
  };
} RF_PORT2_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PORT2_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
    unsigned short PA_PS                : 1; // Bit 15
  } RF_PORT2_DCF_REG_bit;
} @ 0xFF7012;

#define RF_PORT2_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_PORT2_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_PORT2_DCF_EN_BY_TX             0x1000 // Bit 12
#define RF_PORT2_DCF_EN_BY_RX             0x2000 // Bit 13
#define RF_PORT2_DCF_SSI                  0x4000 // Bit 14
#define RF_PORT2_DCF_PA_PS                0x8000 // Bit 15

/****************************************************************************
* RF_PA_DRIVER_STAGE_DCF_REG
****************************************************************************/

#define RF_PA_DRIVER_STAGE_DCF_REG_adr 0xFF7014

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_PA_DRIVER_STAGE_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PA_DRIVER_STAGE_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_PA_DRIVER_STAGE_DCF_REG_bit;
} @ 0xFF7014;

#define RF_PA_DRIVER_STAGE_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_PA_DRIVER_STAGE_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_PA_DRIVER_STAGE_DCF_EN_BY_TX             0x1000 // Bit 12
#define RF_PA_DRIVER_STAGE_DCF_EN_BY_RX             0x2000 // Bit 13
#define RF_PA_DRIVER_STAGE_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_PA_FINAL_STAGE_DCF_REG
****************************************************************************/

#define RF_PA_FINAL_STAGE_DCF_REG_adr 0xFF7016

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_PA_FINAL_STAGE_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PA_FINAL_STAGE_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short EN_BY_TX             : 1; // Bit 12
    unsigned short EN_BY_RX             : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_PA_FINAL_STAGE_DCF_REG_bit;
} @ 0xFF7016;

#define RF_PA_FINAL_STAGE_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_PA_FINAL_STAGE_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_PA_FINAL_STAGE_DCF_EN_BY_TX             0x1000 // Bit 12
#define RF_PA_FINAL_STAGE_DCF_EN_BY_RX             0x2000 // Bit 13
#define RF_PA_FINAL_STAGE_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_PLLCLOSED_DCF_REG
****************************************************************************/

#define RF_PLLCLOSED_DCF_REG_adr 0xFF7018

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_PLLCLOSED_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PLLCLOSED_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_PLLCLOSED_DCF_REG_bit;
} @ 0xFF7018;

#define RF_PLLCLOSED_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_PLLCLOSED_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_PLLCLOSED_DCF_DIS                  0x1000 // Bit 12
#define RF_PLLCLOSED_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_SYNTH_DCF_REG
****************************************************************************/

#define RF_SYNTH_DCF_REG_adr 0xFF701A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
  };
} RF_SYNTH_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_SYNTH_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
  } RF_SYNTH_DCF_REG_bit;
} @ 0xFF701A;

#define RF_SYNTH_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_SYNTH_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_SYNTH_DCF_DIS                  0x1000 // Bit 12

/****************************************************************************
* RF_BIAS_DCF_REG
****************************************************************************/

#define RF_BIAS_DCF_REG_adr 0xFF701C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
  };
} RF_BIAS_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_BIAS_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
  } RF_BIAS_DCF_REG_bit;
} @ 0xFF701C;

#define RF_BIAS_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_BIAS_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_BIAS_DCF_DIS                  0x1000 // Bit 12

/****************************************************************************
* RF_RSSIPH_DCF_REG
****************************************************************************/

#define RF_RSSIPH_DCF_REG_adr 0xFF701E

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
  };
} RF_RSSIPH_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_RSSIPH_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
  } RF_RSSIPH_DCF_REG_bit;
} @ 0xFF701E;

#define RF_RSSIPH_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_RSSIPH_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_RSSIPH_DCF_DIS                  0x1000 // Bit 12

/****************************************************************************
* RF_DEM_DCF_REG
****************************************************************************/

#define RF_DEM_DCF_REG_adr 0xFF7020

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_DEM_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_DEM_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_DEM_DCF_REG_bit;
} @ 0xFF7020;

#define RF_DEM_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_DEM_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_DEM_DCF_DIS                  0x1000 // Bit 12
#define RF_DEM_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_ADC_DCF_REG
****************************************************************************/

#define RF_ADC_DCF_REG_adr 0xFF7022

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_ADC_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_ADC_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_ADC_DCF_REG_bit;
} @ 0xFF7022;

#define RF_ADC_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_ADC_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_ADC_DCF_DIS                  0x1000 // Bit 12
#define RF_ADC_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_IF_DCF_REG
****************************************************************************/

#define RF_IF_DCF_REG_adr 0xFF7024

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_IF_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_IF_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_IF_DCF_REG_bit;
} @ 0xFF7024;

#define RF_IF_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_IF_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_IF_DCF_DIS                  0x1000 // Bit 12
#define RF_IF_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_LNAMIX_DCF_REG
****************************************************************************/

#define RF_LNAMIX_DCF_REG_adr 0xFF7026

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  };
} RF_LNAMIX_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_LNAMIX_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short                      : 1; // Bit 13
    unsigned short SSI                  : 1; // Bit 14
  } RF_LNAMIX_DCF_REG_bit;
} @ 0xFF7026;

#define RF_LNAMIX_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_LNAMIX_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_LNAMIX_DCF_DIS                  0x1000 // Bit 12
#define RF_LNAMIX_DCF_SSI                  0x4000 // Bit 14

/****************************************************************************
* RF_PA_DCF_REG
****************************************************************************/

#define RF_PA_DCF_REG_adr 0xFF7028

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short RX_SENSITIVE         : 1; // Bit 13
    unsigned short PADR_SSI             : 2; // Bit 15-14
  };
} RF_PA_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PA_DCF_REG;
  struct
  {
    unsigned short SET_OFFSET           : 6; // Bit 5-0
    unsigned short RESET_OFFSET         : 6; // Bit 11-6
    unsigned short DIS                  : 1; // Bit 12
    unsigned short RX_SENSITIVE         : 1; // Bit 13
    unsigned short PADR_SSI             : 2; // Bit 15-14
  } RF_PA_DCF_REG_bit;
} @ 0xFF7028;

#define RF_PADR_DCF_SET_OFFSET           0x003F // Bit 5-0
#define RF_PADR_DCF_RESET_OFFSET         0x0FC0 // Bit 11-6
#define RF_PADR_DCF_DIS                  0x1000 // Bit 12
#define RF_PADR_DCF_RX_SENSITIVE         0x2000 // Bit 13
#define RF_PADR_DCF_PADR_SSI             0xC000 // Bit 15-14

/****************************************************************************
* RF_FAD_WINDOW_DCF_REG
****************************************************************************/

#define RF_FAD_WINDOW_DCF_REG_adr 0xFF702A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short FAD_SWAP             : 6; // Bit 5-0
    unsigned short FAD_DECIDE           : 6; // Bit 11-6
  };
} RF_FAD_WINDOW_DCF_REG_type;

__root __no_init volatile union
{
  unsigned short RF_FAD_WINDOW_DCF_REG;
  struct
  {
    unsigned short FAD_SWAP             : 6; // Bit 5-0
    unsigned short FAD_DECIDE           : 6; // Bit 11-6
  } RF_FAD_WINDOW_DCF_REG_bit;
} @ 0xFF702A;

#define RF_FAD_WINDOW_DCF_FAD_SWAP             0x003F // Bit 5-0
#define RF_FAD_WINDOW_DCF_FAD_DECIDE           0x0FC0 // Bit 11-6

/****************************************************************************
* RF_RFCAL_CTRL_REG
****************************************************************************/

#define RF_RFCAL_CTRL_REG_adr 0xFF7040

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short RFCAL_STEPS          : 3; // Bit 2-0
    unsigned short RFCAL_MODE           : 2; // Bit 4-3
    unsigned short RFCAL_PERIOD         : 2; // Bit 6-5
  };
} RF_RFCAL_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short RF_RFCAL_CTRL_REG;
  struct
  {
    unsigned short RFCAL_STEPS          : 3; // Bit 2-0
    unsigned short RFCAL_MODE           : 2; // Bit 4-3
    unsigned short RFCAL_PERIOD         : 2; // Bit 6-5
  } RF_RFCAL_CTRL_REG_bit;
} @ 0xFF7040;

#define RF_RFCAL_CTRL_RFCAL_STEPS          0x0007 // Bit 2-0
#define RF_RFCAL_CTRL_RFCAL_MODE           0x0018 // Bit 4-3
#define RF_RFCAL_CTRL_RFCAL_PERIOD         0x0060 // Bit 6-5

/****************************************************************************
* RF_DEM_CTRL_REG
****************************************************************************/

#define RF_DEM_CTRL_REG_adr 0xFF7044

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DEM_INVERT           : 1; // Bit 0
    unsigned short SLICE_EN             : 1; // Bit 1
    unsigned short SLICE_EARLY          : 1; // Bit 2
    unsigned short SLICE_VAL            : 8; // Bit 10-3
  };
} RF_DEM_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short RF_DEM_CTRL_REG;
  struct
  {
    unsigned short DEM_INVERT           : 1; // Bit 0
    unsigned short SLICE_EN             : 1; // Bit 1
    unsigned short SLICE_EARLY          : 1; // Bit 2
    unsigned short SLICE_VAL            : 8; // Bit 10-3
  } RF_DEM_CTRL_REG_bit;
} @ 0xFF7044;

#define RF_DEM_CTRL_DEM_INVERT           0x0001 // Bit 0
#define RF_DEM_CTRL_SLICE_EN             0x0002 // Bit 1
#define RF_DEM_CTRL_SLICE_EARLY          0x0004 // Bit 2
#define RF_DEM_CTRL_SLICE_VAL            0x07F8 // Bit 10-3

/****************************************************************************
* RF_PREAMBLE_REG
****************************************************************************/

#define RF_PREAMBLE_REG_adr 0xFF7046

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PREAMBLE_DEL         : 6; // Bit 5-0
    unsigned short AFC_VAL              : 2; // Bit 7-6
    unsigned short AFC_EN               : 1; // Bit 8
    unsigned short AFC_SETTLE_DEL       : 2; // Bit 10-9
    unsigned short PREAMBLE_SYM         : 2; // Bit 12-11
    unsigned short GATE_DATA            : 1; // Bit 13
    unsigned short HALF_BIT_RATE        : 1; // Bit 14
    unsigned short SYNC_RX_DATA         : 1; // Bit 15
  };
} RF_PREAMBLE_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PREAMBLE_REG;
  struct
  {
    unsigned short PREAMBLE_DEL         : 6; // Bit 5-0
    unsigned short AFC_VAL              : 2; // Bit 7-6
    unsigned short AFC_EN               : 1; // Bit 8
    unsigned short AFC_SETTLE_DEL       : 2; // Bit 10-9
    unsigned short PREAMBLE_SYM         : 2; // Bit 12-11
    unsigned short GATE_DATA            : 1; // Bit 13
    unsigned short HALF_BIT_RATE        : 1; // Bit 14
    unsigned short SYNC_RX_DATA         : 1; // Bit 15
  } RF_PREAMBLE_REG_bit;
} @ 0xFF7046;

#define RF_PREAMBLE_PREAMBLE_DEL         0x003F // Bit 5-0
#define RF_PREAMBLE_AFC_VAL              0x00C0 // Bit 7-6
#define RF_PREAMBLE_AFC_EN               0x0100 // Bit 8
#define RF_PREAMBLE_AFC_SETTLE_DEL       0x0600 // Bit 10-9
#define RF_PREAMBLE_PREAMBLE_SYM         0x1800 // Bit 12-11
#define RF_PREAMBLE_GATE_DATA            0x2000 // Bit 13
#define RF_PREAMBLE_HALF_BIT_RATE        0x4000 // Bit 14
#define RF_PREAMBLE_SYNC_RX_DATA         0x8000 // Bit 15

/****************************************************************************
* RF_RSSI_REG
****************************************************************************/

#define RF_RSSI_REG_adr 0xFF7048

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short RFCAL_CAP            : 6; // Bit 5-0
    unsigned short                      : 2; // Bit 7-6
    unsigned short RSSI_VAL             : 6; // Bit 13-8
    unsigned short FAD_CHOICE           : 1; // Bit 14
  };
} RF_RSSI_REG_type;

__root __no_init volatile union
{
  unsigned short RF_RSSI_REG;
  struct
  {
    unsigned short RFCAL_CAP            : 6; // Bit 5-0
    unsigned short                      : 2; // Bit 7-6
    unsigned short RSSI_VAL             : 6; // Bit 13-8
    unsigned short FAD_CHOICE           : 1; // Bit 14
  } RF_RSSI_REG_bit;
} @ 0xFF7048;

#define RF_RSSI_RFCAL_CAP            0x003F // Bit 5-0
#define RF_RSSI_RSSI_VAL             0x3F00 // Bit 13-8
#define RF_RSSI_FAD_CHOICE           0x4000 // Bit 14

/****************************************************************************
* RF_PORT_CTRL_REG
****************************************************************************/

#define RF_PORT_CTRL_REG_adr 0xFF704A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PORT1_INV            : 1; // Bit 0
    unsigned short PORT2_INV            : 1; // Bit 1
    unsigned short PORT3_INV            : 1; // Bit 2
    unsigned short PORT4_INV            : 1; // Bit 3
    unsigned short ANT_INACTIVE_VAL     : 1; // Bit 4
  };
} RF_PORT_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PORT_CTRL_REG;
  struct
  {
    unsigned short PORT1_INV            : 1; // Bit 0
    unsigned short PORT2_INV            : 1; // Bit 1
    unsigned short PORT3_INV            : 1; // Bit 2
    unsigned short PORT4_INV            : 1; // Bit 3
    unsigned short ANT_INACTIVE_VAL     : 1; // Bit 4
  } RF_PORT_CTRL_REG_bit;
} @ 0xFF704A;

#define RF_PORT_CTRL_PORT1_INV            0x0001 // Bit 0
#define RF_PORT_CTRL_PORT2_INV            0x0002 // Bit 1
#define RF_PORT_CTRL_PORT3_INV            0x0004 // Bit 2
#define RF_PORT_CTRL_PORT4_INV            0x0008 // Bit 3
#define RF_PORT_CTRL_ANT_INACTIVE_VAL     0x0010 // Bit 4

/****************************************************************************
* RF_PAD_IO_REG
****************************************************************************/

#define RF_PAD_IO_REG_adr 0xFF704C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short P0_OE                : 1; // Bit 0
    unsigned short P0N_OE               : 1; // Bit 1
    unsigned short P1_OE                : 1; // Bit 2
    unsigned short P2_OE                : 1; // Bit 3
    unsigned short P3_OE                : 1; // Bit 4
    unsigned short P4_OE                : 1; // Bit 5
    unsigned short P0_IE                : 1; // Bit 6
    unsigned short PAD_OE               : 6; // Bit 12-7
  };
} RF_PAD_IO_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PAD_IO_REG;
  struct
  {
    unsigned short P0_OE                : 1; // Bit 0
    unsigned short P0N_OE               : 1; // Bit 1
    unsigned short P1_OE                : 1; // Bit 2
    unsigned short P2_OE                : 1; // Bit 3
    unsigned short P3_OE                : 1; // Bit 4
    unsigned short P4_OE                : 1; // Bit 5
    unsigned short P0_IE                : 1; // Bit 6
    unsigned short PAD_OE               : 6; // Bit 12-7
  } RF_PAD_IO_REG_bit;
} @ 0xFF704C;

#define RF_PAD_IO_P0_OE                0x0001 // Bit 0
#define RF_PAD_IO_P0N_OE               0x0002 // Bit 1
#define RF_PAD_IO_P1_OE                0x0004 // Bit 2
#define RF_PAD_IO_P2_OE                0x0008 // Bit 3
#define RF_PAD_IO_P3_OE                0x0010 // Bit 4
#define RF_PAD_IO_P4_OE                0x0020 // Bit 5
#define RF_PAD_IO_P0_IE                0x0040 // Bit 6
#define RF_PAD_IO_PAD_OE               0x1F80 // Bit 12-7

/****************************************************************************
* RF_TRIM_CTRL_REG
****************************************************************************/

#define RF_TRIM_CTRL_REG_adr 0xFF704E

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 4; // Bit 3-0
    unsigned short PADR_ITRIM           : 2; // Bit 5-4
  };
} RF_TRIM_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short RF_TRIM_CTRL_REG;
  struct
  {
    unsigned short                      : 4; // Bit 3-0
    unsigned short PADR_ITRIM           : 2; // Bit 5-4
  } RF_TRIM_CTRL_REG_bit;
} @ 0xFF704E;

#define RF_TRIM_CTRL_PADR_ITRIM           0x0030 // Bit 5-4

/****************************************************************************
* RF_PLL_CTRL1_REG
****************************************************************************/

#define RF_PLL_CTRL1_REG_adr 0xFF7050

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CH_ZERO              : 13; // Bit 12-0
    unsigned short SGN_NEG              : 1; // Bit 13
    unsigned short CS_MO                : 2; // Bit 15-14
  };
} RF_PLL_CTRL1_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PLL_CTRL1_REG;
  struct
  {
    unsigned short CH_ZERO              : 13; // Bit 12-0
    unsigned short SGN_NEG              : 1; // Bit 13
    unsigned short CS_MO                : 2; // Bit 15-14
  } RF_PLL_CTRL1_REG_bit;
} @ 0xFF7050;

#define RF_PLL_CTRL1_CH_ZERO              0x1FFF // Bit 12-0
#define RF_PLL_CTRL1_SGN_NEG              0x2000 // Bit 13
#define RF_PLL_CTRL1_CS_MO                0xC000 // Bit 15-14

/****************************************************************************
* RF_PLL_CTRL2_REG
****************************************************************************/

#define RF_PLL_CTRL2_REG_adr 0xFF7052

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short GAUSS_GAIN           : 8; // Bit 7-0
    unsigned short MODINDEX             : 6; // Bit 13-8
    unsigned short MODE20M              : 1; // Bit 14
    unsigned short MODE58               : 1; // Bit 15
  };
} RF_PLL_CTRL2_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PLL_CTRL2_REG;
  struct
  {
    unsigned short GAUSS_GAIN           : 8; // Bit 7-0
    unsigned short MODINDEX             : 6; // Bit 13-8
    unsigned short MODE20M              : 1; // Bit 14
    unsigned short MODE58               : 1; // Bit 15
  } RF_PLL_CTRL2_REG_bit;
} @ 0xFF7052;

#define RF_PLL_CTRL2_GAUSS_GAIN           0x00FF // Bit 7-0
#define RF_PLL_CTRL2_MODINDEX             0x3F00 // Bit 13-8
#define RF_PLL_CTRL2_MODE20M              0x4000 // Bit 14
#define RF_PLL_CTRL2_MODE58               0x8000 // Bit 15

/****************************************************************************
* RF_PLL_CTRL3_REG
****************************************************************************/

#define RF_PLL_CTRL3_REG_adr 0xFF7054

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short FASTLOCK_PERIOD      : 10; // Bit 9-0
    unsigned short FASTLOCK             : 1; // Bit 10
    unsigned short LOCK_TIME            : 2; // Bit 12-11
  };
} RF_PLL_CTRL3_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PLL_CTRL3_REG;
  struct
  {
    unsigned short FASTLOCK_PERIOD      : 10; // Bit 9-0
    unsigned short FASTLOCK             : 1; // Bit 10
    unsigned short LOCK_TIME            : 2; // Bit 12-11
  } RF_PLL_CTRL3_REG_bit;
} @ 0xFF7054;

#define RF_PLL_CTRL3_FASTLOCK_PERIOD      0x03FF // Bit 9-0
#define RF_PLL_CTRL3_FASTLOCK             0x0400 // Bit 10
#define RF_PLL_CTRL3_LOCK_TIME            0x1800 // Bit 12-11

/****************************************************************************
* RF_PLL_CTRL4_REG
****************************************************************************/

#define RF_PLL_CTRL4_REG_adr 0xFF7056

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short MODCAL_PERIOD        : 8; // Bit 7-0
    unsigned short MODCAL_TRIG          : 1; // Bit 8
    unsigned short SD1_ORDER            : 2; // Bit 10-9
    unsigned short SD2_ORDER            : 2; // Bit 12-11
    unsigned short KMOD_ALPHA           : 3; // Bit 15-13
  };
} RF_PLL_CTRL4_REG_type;

__root __no_init volatile union
{
  unsigned short RF_PLL_CTRL4_REG;
  struct
  {
    unsigned short MODCAL_PERIOD        : 8; // Bit 7-0
    unsigned short MODCAL_TRIG          : 1; // Bit 8
    unsigned short SD1_ORDER            : 2; // Bit 10-9
    unsigned short SD2_ORDER            : 2; // Bit 12-11
    unsigned short KMOD_ALPHA           : 3; // Bit 15-13
  } RF_PLL_CTRL4_REG_bit;
} @ 0xFF7056;

#define RF_PLL_CTRL4_MODCAL_PERIOD        0x00FF // Bit 7-0
#define RF_PLL_CTRL4_MODCAL_TRIG          0x0100 // Bit 8
#define RF_PLL_CTRL4_SD1_ORDER            0x0600 // Bit 10-9
#define RF_PLL_CTRL4_SD2_ORDER            0x1800 // Bit 12-11
#define RF_PLL_CTRL4_KMOD_ALPHA           0xE000 // Bit 15-13

/****************************************************************************
* RF_SLICER_REG
****************************************************************************/

#define RF_SLICER_REG_adr 0xFF7058

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short TRACK_SLICE          : 1; // Bit 0
    unsigned short DECIDE_ON_AVG        : 1; // Bit 1
    unsigned short SLICE_LOW            : 6; // Bit 7-2
  };
} RF_SLICER_REG_type;

__root __no_init volatile union
{
  unsigned short RF_SLICER_REG;
  struct
  {
    unsigned short TRACK_SLICE          : 1; // Bit 0
    unsigned short DECIDE_ON_AVG        : 1; // Bit 1
    unsigned short SLICE_LOW            : 6; // Bit 7-2
  } RF_SLICER_REG_bit;
} @ 0xFF7058;

#define RF_SLICER_TRACK_SLICE          0x0001 // Bit 0
#define RF_SLICER_DECIDE_ON_AVG        0x0002 // Bit 1
#define RF_SLICER_SLICE_LOW            0x00FC // Bit 7-2

/****************************************************************************
* RF_SLICER_RESULT_REG
****************************************************************************/

#define RF_SLICER_RESULT_REG_adr 0xFF705A

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 6; // Bit 5-0
    unsigned short AFC_VAL              : 2; // Bit 7-6
    unsigned short SLICE_VAL            : 8; // Bit 15-8
  };
} RF_SLICER_RESULT_REG_type;

__root __no_init volatile union
{
  unsigned short RF_SLICER_RESULT_REG;
  struct
  {
    unsigned short                      : 6; // Bit 5-0
    unsigned short AFC_VAL              : 2; // Bit 7-6
    unsigned short SLICE_VAL            : 8; // Bit 15-8
  } RF_SLICER_RESULT_REG_bit;
} @ 0xFF705A;

#define RF_SLICER_RESULT_AFC_VAL              0x00C0 // Bit 7-6
#define RF_SLICER_RESULT_SLICE_VAL            0xFF00 // Bit 15-8

/****************************************************************************
* RF_GAUSS_GAIN_RESULT_REG
****************************************************************************/

#define RF_GAUSS_GAIN_RESULT_REG_adr 0xFF705C

__root __no_init volatile unsigned short RF_GAUSS_GAIN_RESULT_REG @ 0xFF705C;

/****************************************************************************
* RF_BURST_MODE_SHADOW1_REG
****************************************************************************/

#define RF_BURST_MODE_SHADOW1_REG_adr 0xFF7070

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CN_SHW               : 8; // Bit 7-0
    unsigned short RFCAL_SHW            : 6; // Bit 13-8
    unsigned short RSSI_PA_MODE_SHW     : 1; // Bit 14
  };
} RF_BURST_MODE_SHADOW1_REG_type;

__root __no_init volatile union
{
  unsigned short RF_BURST_MODE_SHADOW1_REG;
  struct
  {
    unsigned short CN_SHW               : 8; // Bit 7-0
    unsigned short RFCAL_SHW            : 6; // Bit 13-8
    unsigned short RSSI_PA_MODE_SHW     : 1; // Bit 14
  } RF_BURST_MODE_SHADOW1_REG_bit;
} @ 0xFF7070;

#define RF_BURST_MODE_SHADOW1_CN_SHW               0x00FF // Bit 7-0
#define RF_BURST_MODE_SHADOW1_RFCAL_SHW            0x3F00 // Bit 13-8
#define RF_BURST_MODE_SHADOW1_RSSI_PA_MODE_SHW     0x4000 // Bit 14

/****************************************************************************
* RF_BURST_MODE_SHADOW2_REG
****************************************************************************/

#define RF_BURST_MODE_SHADOW2_REG_adr 0xFF7072

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short FAD_SHW              : 2; // Bit 1-0
    unsigned short TX_ASSERT            : 1; // Bit 2
    unsigned short RX_ASSERT            : 1; // Bit 3
    unsigned short SHADOW_EN            : 1; // Bit 4
  };
} RF_BURST_MODE_SHADOW2_REG_type;

__root __no_init volatile union
{
  unsigned short RF_BURST_MODE_SHADOW2_REG;
  struct
  {
    unsigned short FAD_SHW              : 2; // Bit 1-0
    unsigned short TX_ASSERT            : 1; // Bit 2
    unsigned short RX_ASSERT            : 1; // Bit 3
    unsigned short SHADOW_EN            : 1; // Bit 4
  } RF_BURST_MODE_SHADOW2_REG_bit;
} @ 0xFF7072;

#define RF_BURST_MODE_SHADOW2_FAD_SHW              0x0003 // Bit 1-0
#define RF_BURST_MODE_SHADOW2_TX_ASSERT            0x0004 // Bit 2
#define RF_BURST_MODE_SHADOW2_RX_ASSERT            0x0008 // Bit 3
#define RF_BURST_MODE_SHADOW2_SHADOW_EN            0x0010 // Bit 4

/****************************************************************************
* RF_DCF_MONITOR_REG
****************************************************************************/

#define RF_DCF_MONITOR_REG_adr 0xFF7074

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DP0_SEL              : 4; // Bit 3-0
    unsigned short DP1_SEL              : 4; // Bit 7-4
    unsigned short DP2_SEL              : 4; // Bit 11-8
    unsigned short DP3_SEL              : 4; // Bit 15-12
  };
} RF_DCF_MONITOR_REG_type;

__root __no_init volatile union
{
  unsigned short RF_DCF_MONITOR_REG;
  struct
  {
    unsigned short DP0_SEL              : 4; // Bit 3-0
    unsigned short DP1_SEL              : 4; // Bit 7-4
    unsigned short DP2_SEL              : 4; // Bit 11-8
    unsigned short DP3_SEL              : 4; // Bit 15-12
  } RF_DCF_MONITOR_REG_bit;
} @ 0xFF7074;

#define RF_DCF_MONITOR_DP0_SEL              0x000F // Bit 3-0
#define RF_DCF_MONITOR_DP1_SEL              0x00F0 // Bit 7-4
#define RF_DCF_MONITOR_DP2_SEL              0x0F00 // Bit 11-8
#define RF_DCF_MONITOR_DP3_SEL              0xF000 // Bit 15-12

/****************************************************************************
* RF_SYNTH_CTRL1_REG
****************************************************************************/

#define RF_SYNTH_CTRL1_REG_adr 0xFF7080

__root __no_init volatile unsigned short RF_SYNTH_CTRL1_REG @ 0xFF7080;

/****************************************************************************
* RF_SYNTH_CTRL2_REG
****************************************************************************/

#define RF_SYNTH_CTRL2_REG_adr 0xFF7082

__root __no_init volatile unsigned short RF_SYNTH_CTRL2_REG @ 0xFF7082;

/****************************************************************************
* RF_AGC_REG
****************************************************************************/

#define RF_AGC_REG_adr 0xFF7084

__root __no_init volatile unsigned short RF_AGC_REG @ 0xFF7084;

/****************************************************************************
* RF_AGC12_TH_REG
****************************************************************************/

#define RF_AGC12_TH_REG_adr 0xFF7086

__root __no_init volatile unsigned short RF_AGC12_TH_REG @ 0xFF7086;

/****************************************************************************
* RF_AGC12_ALPHA_REG
****************************************************************************/

#define RF_AGC12_ALPHA_REG_adr 0xFF7088

__root __no_init volatile unsigned short RF_AGC12_ALPHA_REG @ 0xFF7088;

/****************************************************************************
* RF_DC_OFFSET_REG
****************************************************************************/

#define RF_DC_OFFSET_REG_adr 0xFF708C

__root __no_init volatile unsigned short RF_DC_OFFSET_REG @ 0xFF708C;

/****************************************************************************
* RF_DC_OFFSET34_REG
****************************************************************************/

#define RF_DC_OFFSET34_REG_adr 0xFF708E

__root __no_init volatile unsigned short RF_DC_OFFSET34_REG @ 0xFF708E;

/****************************************************************************
* RF_IQ_DC_OFFSET_REG
****************************************************************************/

#define RF_IQ_DC_OFFSET_REG_adr 0xFF7090

__root __no_init volatile unsigned short RF_IQ_DC_OFFSET_REG @ 0xFF7090;

/****************************************************************************
* RF_IF_CTRL_REG
****************************************************************************/

#define RF_IF_CTRL_REG_adr 0xFF7092

__root __no_init volatile unsigned short RF_IF_CTRL_REG @ 0xFF7092;

/****************************************************************************
* RF_REF_OSC_REG
****************************************************************************/

#define RF_REF_OSC_REG_adr 0xFF7094

__root __no_init volatile unsigned short RF_REF_OSC_REG @ 0xFF7094;

/****************************************************************************
* RF_ADC_CTRL_REG
****************************************************************************/

#define RF_ADC_CTRL_REG_adr 0xFF7096

__root __no_init volatile unsigned short RF_ADC_CTRL_REG @ 0xFF7096;

/****************************************************************************
* RF_RFIO_CTRL_REG
****************************************************************************/

#define RF_RFIO_CTRL_REG_adr 0xFF7098

__root __no_init volatile unsigned short RF_RFIO_CTRL_REG @ 0xFF7098;

/****************************************************************************
* RF_BIAS_CTRL_REG
****************************************************************************/

#define RF_BIAS_CTRL_REG_adr 0xFF709A

__root __no_init volatile unsigned short RF_BIAS_CTRL_REG @ 0xFF709A;

/****************************************************************************
* RF_DRIFT_TEST_REG
****************************************************************************/

#define RF_DRIFT_TEST_REG_adr 0xFF709C

__root __no_init volatile unsigned short RF_DRIFT_TEST_REG @ 0xFF709C;

/****************************************************************************
* RF_TEST_MODE_REG
****************************************************************************/

#define RF_TEST_MODE_REG_adr 0xFF709E

__root __no_init volatile unsigned short RF_TEST_MODE_REG @ 0xFF709E;

/****************************************************************************
* RF_LDO_TEST_REG
****************************************************************************/

#define RF_LDO_TEST_REG_adr 0xFF70A0

__root __no_init volatile unsigned short RF_LDO_TEST_REG @ 0xFF70A0;

/****************************************************************************
* RF_PLL_CTRL5_REG
****************************************************************************/

#define RF_PLL_CTRL5_REG_adr 0xFF70AC

__root __no_init volatile unsigned short RF_PLL_CTRL5_REG @ 0xFF70AC;

/****************************************************************************
* RF_PLL_CTRL6_REG
****************************************************************************/

#define RF_PLL_CTRL6_REG_adr 0xFF70AE

__root __no_init volatile unsigned short RF_PLL_CTRL6_REG @ 0xFF70AE;

/****************************************************************************
* RF_INTERNALPA_REG
****************************************************************************/

#define RF_INTERNALPA_REG_adr 0xFF70B0

__root __no_init volatile unsigned short RF_INTERNALPA_REG @ 0xFF70B0;

/****************************************************************************
* RF_PA_RESERVED1_REG
****************************************************************************/

#define RF_PA_RESERVED1_REG_adr 0xFF70B2

__root __no_init volatile unsigned short RF_PA_RESERVED1_REG @ 0xFF70B2;

/****************************************************************************
* RF_PA_RESERVED2_REG
****************************************************************************/

#define RF_PA_RESERVED2_REG_adr 0xFF70B4

__root __no_init volatile unsigned short RF_PA_RESERVED2_REG @ 0xFF70B4;

/****************************************************************************
* RF_IFCAL_RESULT_REG
****************************************************************************/

#define RF_IFCAL_RESULT_REG_adr 0xFF70B6

__root __no_init volatile unsigned short RF_IFCAL_RESULT_REG @ 0xFF70B6;

/****************************************************************************
* RF_DC_OFFSET12_REG
****************************************************************************/

#define RF_DC_OFFSET12_REG_adr 0xFF70B8

__root __no_init volatile unsigned short RF_DC_OFFSET12_REG @ 0xFF70B8;

/****************************************************************************
* RF_AGC_RESULT_REG
****************************************************************************/

#define RF_AGC_RESULT_REG_adr 0xFF70BA

__root __no_init volatile unsigned short RF_AGC_RESULT_REG @ 0xFF70BA;

/****************************************************************************
* RF_GAUSS_GAIN_MSB_REG
****************************************************************************/

#define RF_GAUSS_GAIN_MSB_REG_adr 0xFF70BC

__root __no_init volatile unsigned short RF_GAUSS_GAIN_MSB_REG @ 0xFF70BC;

/****************************************************************************
* FLASH_CTRL_REG
****************************************************************************/

#define FLASH_CTRL_REG_adr 0xFF7400

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PROG_MODE            : 2; // Bit 1-0
    unsigned short FLASH_SEL2           : 1; // Bit 2
    unsigned short FLASH_SEL1           : 1; // Bit 3
    unsigned short PROG_WRS             : 1; // Bit 4
    unsigned short PROG_ERS             : 1; // Bit 5
    unsigned short PROG_INFO_SEL2       : 1; // Bit 6
    unsigned short PROG_INFO_SEL1       : 1; // Bit 7
    unsigned short PROG_RMIN            : 1; // Bit 8
    unsigned short FLASH_WPROT          : 1; // Bit 9
    unsigned short FLASH_RPROT          : 1; // Bit 10
  };
} FLASH_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short FLASH_CTRL_REG;
  struct
  {
    unsigned short PROG_MODE            : 2; // Bit 1-0
    unsigned short FLASH_SEL2           : 1; // Bit 2
    unsigned short FLASH_SEL1           : 1; // Bit 3
    unsigned short PROG_WRS             : 1; // Bit 4
    unsigned short PROG_ERS             : 1; // Bit 5
    unsigned short PROG_INFO_SEL2       : 1; // Bit 6
    unsigned short PROG_INFO_SEL1       : 1; // Bit 7
    unsigned short PROG_RMIN            : 1; // Bit 8
    unsigned short FLASH_WPROT          : 1; // Bit 9
    unsigned short FLASH_RPROT          : 1; // Bit 10
  } FLASH_CTRL_REG_bit;
} @ 0xFF7400;

#define FLASH_CTRL_PROG_MODE            0x0003 // Bit 1-0
#define FLASH_CTRL_FLASH_SEL2           0x0004 // Bit 2
#define FLASH_CTRL_FLASH_SEL1           0x0008 // Bit 3
#define FLASH_CTRL_PROG_WRS             0x0010 // Bit 4
#define FLASH_CTRL_PROG_ERS             0x0020 // Bit 5
#define FLASH_CTRL_PROG_INFO_SEL2       0x0040 // Bit 6
#define FLASH_CTRL_PROG_INFO_SEL1       0x0080 // Bit 7
#define FLASH_CTRL_PROG_RMIN            0x0100 // Bit 8
#define FLASH_CTRL_FLASH_WPROT          0x0200 // Bit 9
#define FLASH_CTRL_FLASH_RPROT          0x0400 // Bit 10

/****************************************************************************
* FLASH_PTNVH1_REG
****************************************************************************/

#define FLASH_PTNVH1_REG_adr 0xFF7402

__root __no_init volatile unsigned short FLASH_PTNVH1_REG @ 0xFF7402;

/****************************************************************************
* FLASH_PTPROG_REG
****************************************************************************/

#define FLASH_PTPROG_REG_adr 0xFF7404

__root __no_init volatile unsigned short FLASH_PTPROG_REG @ 0xFF7404;

/****************************************************************************
* FLASH_PTERASE_REG
****************************************************************************/

#define FLASH_PTERASE_REG_adr 0xFF7406

__root __no_init volatile unsigned short FLASH_PTERASE_REG @ 0xFF7406;

/****************************************************************************
* FLASH_PTME_REG
****************************************************************************/

#define FLASH_PTME_REG_adr 0xFF7408

__root __no_init volatile unsigned short FLASH_PTME_REG @ 0xFF7408;

/****************************************************************************
* CHIP_ID1_REG
****************************************************************************/

#define CHIP_ID1_REG_adr 0xFFFBF8

__root __no_init volatile unsigned char CHIP_ID1_REG @ 0xFFFBF8;

/****************************************************************************
* CHIP_ID2_REG
****************************************************************************/

#define CHIP_ID2_REG_adr 0xFFFBF9

__root __no_init volatile unsigned char CHIP_ID2_REG @ 0xFFFBF9;

/****************************************************************************
* CHIP_ID3_REG
****************************************************************************/

#define CHIP_ID3_REG_adr 0xFFFBFA

__root __no_init volatile unsigned char CHIP_ID3_REG @ 0xFFFBFA;

/****************************************************************************
* CHIP_MEM_SIZE_REG
****************************************************************************/

#define CHIP_MEM_SIZE_REG_adr 0xFFFBFB

__root __no_init volatile unsigned char CHIP_MEM_SIZE_REG @ 0xFFFBFB;

/****************************************************************************
* CHIP_REVISION_REG
****************************************************************************/

#define CHIP_REVISION_REG_adr 0xFFFBFC

__root __no_init volatile unsigned char CHIP_REVISION_REG @ 0xFFFBFC;

/****************************************************************************
* CHIP_TEST1_REG
****************************************************************************/

#define CHIP_TEST1_REG_adr 0xFFFBFD

__root __no_init volatile unsigned char CHIP_TEST1_REG @ 0xFFFBFD;

/****************************************************************************
* CHIP_TEST2_REG
****************************************************************************/

#define CHIP_TEST2_REG_adr 0xFFFBFE

__root __no_init volatile unsigned char CHIP_TEST2_REG @ 0xFFFBFE;

/****************************************************************************
* DSP_MAIN_SYNC0_REG
****************************************************************************/

#define DSP_MAIN_SYNC0_REG_adr 0x1027F80

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short RAMIN0_SYNC          : 2; // Bit 1-0
    unsigned short RAMIN1_SYNC          : 2; // Bit 3-2
    unsigned short RAMIN2_SYNC          : 2; // Bit 5-4
    unsigned short RAMIN3_SYNC          : 2; // Bit 7-6
    unsigned short RAMOUT0_SYNC         : 2; // Bit 9-8
    unsigned short RAMOUT1_SYNC         : 2; // Bit 11-10
    unsigned short RAMOUT2_SYNC         : 2; // Bit 13-12
    unsigned short RAMOUT3_SYNC         : 2; // Bit 15-14
  };
} DSP_MAIN_SYNC0_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_MAIN_SYNC0_REG;
  struct
  {
    unsigned short RAMIN0_SYNC          : 2; // Bit 1-0
    unsigned short RAMIN1_SYNC          : 2; // Bit 3-2
    unsigned short RAMIN2_SYNC          : 2; // Bit 5-4
    unsigned short RAMIN3_SYNC          : 2; // Bit 7-6
    unsigned short RAMOUT0_SYNC         : 2; // Bit 9-8
    unsigned short RAMOUT1_SYNC         : 2; // Bit 11-10
    unsigned short RAMOUT2_SYNC         : 2; // Bit 13-12
    unsigned short RAMOUT3_SYNC         : 2; // Bit 15-14
  } DSP_MAIN_SYNC0_REG_bit;
} @ 0x1027F80;

#define DSP_MAIN_SYNC0_RAMIN0_SYNC          0x0003 // Bit 1-0
#define DSP_MAIN_SYNC0_RAMIN1_SYNC          0x000C // Bit 3-2
#define DSP_MAIN_SYNC0_RAMIN2_SYNC          0x0030 // Bit 5-4
#define DSP_MAIN_SYNC0_RAMIN3_SYNC          0x00C0 // Bit 7-6
#define DSP_MAIN_SYNC0_RAMOUT0_SYNC         0x0300 // Bit 9-8
#define DSP_MAIN_SYNC0_RAMOUT1_SYNC         0x0C00 // Bit 11-10
#define DSP_MAIN_SYNC0_RAMOUT2_SYNC         0x3000 // Bit 13-12
#define DSP_MAIN_SYNC0_RAMOUT3_SYNC         0xC000 // Bit 15-14

/****************************************************************************
* DSP_MAIN_SYNC1_REG
****************************************************************************/

#define DSP_MAIN_SYNC1_REG_adr 0x1027F82

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DSP_SYNC0            : 2; // Bit 1-0
    unsigned short DSP_SYNC1            : 2; // Bit 3-2
    unsigned short DSP_SYNC2            : 2; // Bit 5-4
    unsigned short AD_SYNC              : 2; // Bit 7-6
    unsigned short DA_CLASSD_SYNC       : 2; // Bit 9-8
    unsigned short DA_LSR_SYNC          : 2; // Bit 11-10
    unsigned short ADC_SYNC             : 2; // Bit 13-12
    unsigned short PCM_SYNC             : 2; // Bit 15-14
  };
} DSP_MAIN_SYNC1_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_MAIN_SYNC1_REG;
  struct
  {
    unsigned short DSP_SYNC0            : 2; // Bit 1-0
    unsigned short DSP_SYNC1            : 2; // Bit 3-2
    unsigned short DSP_SYNC2            : 2; // Bit 5-4
    unsigned short AD_SYNC              : 2; // Bit 7-6
    unsigned short DA_CLASSD_SYNC       : 2; // Bit 9-8
    unsigned short DA_LSR_SYNC          : 2; // Bit 11-10
    unsigned short ADC_SYNC             : 2; // Bit 13-12
    unsigned short PCM_SYNC             : 2; // Bit 15-14
  } DSP_MAIN_SYNC1_REG_bit;
} @ 0x1027F82;

#define DSP_MAIN_SYNC1_DSP_SYNC0            0x0003 // Bit 1-0
#define DSP_MAIN_SYNC1_DSP_SYNC1            0x000C // Bit 3-2
#define DSP_MAIN_SYNC1_DSP_SYNC2            0x0030 // Bit 5-4
#define DSP_MAIN_SYNC1_AD_SYNC              0x00C0 // Bit 7-6
#define DSP_MAIN_SYNC1_DA_CLASSD_SYNC       0x0300 // Bit 9-8
#define DSP_MAIN_SYNC1_DA_LSR_SYNC          0x0C00 // Bit 11-10
#define DSP_MAIN_SYNC1_ADC_SYNC             0x3000 // Bit 13-12
#define DSP_MAIN_SYNC1_PCM_SYNC             0xC000 // Bit 15-14

/****************************************************************************
* DSP_MAIN_CNT_REG
****************************************************************************/

#define DSP_MAIN_CNT_REG_adr 0x1027F84

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DSP_MAIN_CNT         : 8; // Bit 7-0
    unsigned short DSP_MAIN_REL         : 8; // Bit 15-8
  };
} DSP_MAIN_CNT_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_MAIN_CNT_REG;
  struct
  {
    unsigned short DSP_MAIN_CNT         : 8; // Bit 7-0
    unsigned short DSP_MAIN_REL         : 8; // Bit 15-8
  } DSP_MAIN_CNT_REG_bit;
} @ 0x1027F84;

#define DSP_MAIN_CNT_DSP_MAIN_CNT         0x00FF // Bit 7-0
#define DSP_MAIN_CNT_DSP_MAIN_REL         0xFF00 // Bit 15-8

/****************************************************************************
* DSP_ADC1S_REG
****************************************************************************/

#define DSP_ADC1S_REG_adr 0x1027F86

__root __no_init volatile unsigned short DSP_ADC1S_REG @ 0x1027F86;

/****************************************************************************
* DSP_ADC0S_REG
****************************************************************************/

#define DSP_ADC0S_REG_adr 0x1027F88

__root __no_init volatile unsigned short DSP_ADC0S_REG @ 0x1027F88;

/****************************************************************************
* DSP_CLASSD_REG
****************************************************************************/

#define DSP_CLASSD_REG_adr 0x1027F8A

__root __no_init volatile unsigned short DSP_CLASSD_REG @ 0x1027F8A;

/****************************************************************************
* DSP_CODEC_MIC_GAIN_REG
****************************************************************************/

#define DSP_CODEC_MIC_GAIN_REG_adr 0x1027F8C

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 12; // Bit 11-0
    unsigned short DSP_MIC_GAIN         : 4; // Bit 15-12
  };
} DSP_CODEC_MIC_GAIN_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_CODEC_MIC_GAIN_REG;
  struct
  {
    unsigned short                      : 12; // Bit 11-0
    unsigned short DSP_MIC_GAIN         : 4; // Bit 15-12
  } DSP_CODEC_MIC_GAIN_REG_bit;
} @ 0x1027F8C;

#define DSP_CODEC_MIC_GAIN_DSP_MIC_GAIN         0xF000 // Bit 15-12

/****************************************************************************
* DSP_CODEC_OUT_REG
****************************************************************************/

#define DSP_CODEC_OUT_REG_adr 0x1027F8E

__root __no_init volatile unsigned short DSP_CODEC_OUT_REG @ 0x1027F8E;

/****************************************************************************
* DSP_CODEC_IN_REG
****************************************************************************/

#define DSP_CODEC_IN_REG_adr 0x1027F90

__root __no_init volatile unsigned short DSP_CODEC_IN_REG @ 0x1027F90;

/****************************************************************************
* DSP_CODEC2_IN_REG
****************************************************************************/

#define DSP_CODEC2_IN_REG_adr 0x1027FC8

__root __no_init volatile unsigned short DSP_CODEC2_IN_REG @ 0x1027FC8;

/****************************************************************************
* DSP_RAM_OUT0_REG
****************************************************************************/

#define DSP_RAM_OUT0_REG_adr 0x1027F92

__root __no_init volatile unsigned short DSP_RAM_OUT0_REG @ 0x1027F92;

/****************************************************************************
* DSP_RAM_OUT1_REG
****************************************************************************/

#define DSP_RAM_OUT1_REG_adr 0x1027F94

__root __no_init volatile unsigned short DSP_RAM_OUT1_REG @ 0x1027F94;

/****************************************************************************
* DSP_RAM_OUT2_REG
****************************************************************************/

#define DSP_RAM_OUT2_REG_adr 0x1027F96

__root __no_init volatile unsigned short DSP_RAM_OUT2_REG @ 0x1027F96;

/****************************************************************************
* DSP_RAM_OUT3_REG
****************************************************************************/

#define DSP_RAM_OUT3_REG_adr 0x1027F98

__root __no_init volatile unsigned short DSP_RAM_OUT3_REG @ 0x1027F98;

/****************************************************************************
* DSP_RAM_IN0_REG
****************************************************************************/

#define DSP_RAM_IN0_REG_adr 0x1027F9A

__root __no_init volatile unsigned short DSP_RAM_IN0_REG @ 0x1027F9A;

/****************************************************************************
* DSP_RAM_IN1_REG
****************************************************************************/

#define DSP_RAM_IN1_REG_adr 0x1027F9C

__root __no_init volatile unsigned short DSP_RAM_IN1_REG @ 0x1027F9C;

/****************************************************************************
* DSP_RAM_IN2_REG
****************************************************************************/

#define DSP_RAM_IN2_REG_adr 0x1027F9E

__root __no_init volatile unsigned short DSP_RAM_IN2_REG @ 0x1027F9E;

/****************************************************************************
* DSP_RAM_IN3_REG
****************************************************************************/

#define DSP_RAM_IN3_REG_adr 0x1027FA0

__root __no_init volatile unsigned short DSP_RAM_IN3_REG @ 0x1027FA0;

/****************************************************************************
* DSP_ZCROSS1_OUT_REG
****************************************************************************/

#define DSP_ZCROSS1_OUT_REG_adr 0x1027FA2

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 15; // Bit 14-0
    unsigned short DSP_ZCROSSx          : 1; // Bit 15
  };
} DSP_ZCROSS1_OUT_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_ZCROSS1_OUT_REG;
  struct
  {
    unsigned short                      : 15; // Bit 14-0
    unsigned short DSP_ZCROSSx          : 1; // Bit 15
  } DSP_ZCROSS1_OUT_REG_bit;
} @ 0x1027FA2;

#define DSP_ZCROSS1_OUT_DSP_ZCROSSx          0x8000 // Bit 15

/****************************************************************************
* DSP_ZCROSS2_OUT_REG
****************************************************************************/

#define DSP_ZCROSS2_OUT_REG_adr 0x1027FA4

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 15; // Bit 14-0
    unsigned short DSP_ZCROSSx          : 1; // Bit 15
  };
} DSP_ZCROSS2_OUT_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_ZCROSS2_OUT_REG;
  struct
  {
    unsigned short                      : 15; // Bit 14-0
    unsigned short DSP_ZCROSSx          : 1; // Bit 15
  } DSP_ZCROSS2_OUT_REG_bit;
} @ 0x1027FA4;

#define DSP_ZCROSS2_OUT_DSP_ZCROSSx          0x8000 // Bit 15

/****************************************************************************
* DSP_PCM_OUT0_REG
****************************************************************************/

#define DSP_PCM_OUT0_REG_adr 0x1027FA6

__root __no_init volatile unsigned short DSP_PCM_OUT0_REG @ 0x1027FA6;

/****************************************************************************
* DSP_PCM_OUT1_REG
****************************************************************************/

#define DSP_PCM_OUT1_REG_adr 0x1027FA8

__root __no_init volatile unsigned short DSP_PCM_OUT1_REG @ 0x1027FA8;

/****************************************************************************
* DSP_PCM_OUT2_REG
****************************************************************************/

#define DSP_PCM_OUT2_REG_adr 0x1027FAA

__root __no_init volatile unsigned short DSP_PCM_OUT2_REG @ 0x1027FAA;

/****************************************************************************
* DSP_PCM_OUT3_REG
****************************************************************************/

#define DSP_PCM_OUT3_REG_adr 0x1027FAC

__root __no_init volatile unsigned short DSP_PCM_OUT3_REG @ 0x1027FAC;

/****************************************************************************
* DSP_PCM_IN0_REG
****************************************************************************/

#define DSP_PCM_IN0_REG_adr 0x1027FAE

__root __no_init volatile unsigned short DSP_PCM_IN0_REG @ 0x1027FAE;

/****************************************************************************
* DSP_PCM_IN1_REG
****************************************************************************/

#define DSP_PCM_IN1_REG_adr 0x1027FB0

__root __no_init volatile unsigned short DSP_PCM_IN1_REG @ 0x1027FB0;

/****************************************************************************
* DSP_PCM_IN2_REG
****************************************************************************/

#define DSP_PCM_IN2_REG_adr 0x1027FB2

__root __no_init volatile unsigned short DSP_PCM_IN2_REG @ 0x1027FB2;

/****************************************************************************
* DSP_PCM_IN3_REG
****************************************************************************/

#define DSP_PCM_IN3_REG_adr 0x1027FB4

__root __no_init volatile unsigned short DSP_PCM_IN3_REG @ 0x1027FB4;

/****************************************************************************
* DSP_PCM_CTRL_REG
****************************************************************************/

#define DSP_PCM_CTRL_REG_adr 0x1027FB6

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short PCM_EN               : 1; // Bit 0
    unsigned short PCM_MASTER           : 1; // Bit 1
    unsigned short DSP_PCM_SYNC         : 1; // Bit 2
    unsigned short PCM_FSC0LEN          : 2; // Bit 4-3
    unsigned short PCM_FSC0DEL          : 1; // Bit 5
    unsigned short PCM_PPOD             : 1; // Bit 6
    unsigned short PCM_CLKINV           : 1; // Bit 7
  };
} DSP_PCM_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_PCM_CTRL_REG;
  struct
  {
    unsigned short PCM_EN               : 1; // Bit 0
    unsigned short PCM_MASTER           : 1; // Bit 1
    unsigned short DSP_PCM_SYNC         : 1; // Bit 2
    unsigned short PCM_FSC0LEN          : 2; // Bit 4-3
    unsigned short PCM_FSC0DEL          : 1; // Bit 5
    unsigned short PCM_PPOD             : 1; // Bit 6
    unsigned short PCM_CLKINV           : 1; // Bit 7
  } DSP_PCM_CTRL_REG_bit;
} @ 0x1027FB6;

#define DSP_PCM_CTRL_PCM_EN               0x0001 // Bit 0
#define DSP_PCM_CTRL_PCM_MASTER           0x0002 // Bit 1
#define DSP_PCM_CTRL_DSP_PCM_SYNC         0x0004 // Bit 2
#define DSP_PCM_CTRL_PCM_FSC0LEN          0x0018 // Bit 4-3
#define DSP_PCM_CTRL_PCM_FSC0DEL          0x0020 // Bit 5
#define DSP_PCM_CTRL_PCM_PPOD             0x0040 // Bit 6
#define DSP_PCM_CTRL_PCM_CLKINV           0x0080 // Bit 7

/****************************************************************************
* DSP_PHASE_INFO_REG
****************************************************************************/

#define DSP_PHASE_INFO_REG_adr 0x1027FB8

__root __no_init volatile unsigned short DSP_PHASE_INFO_REG @ 0x1027FB8;

/****************************************************************************
* DSP_MAIN_CTRL_REG
****************************************************************************/

#define DSP_MAIN_CTRL_REG_adr 0x1027FBC

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DSP_MAIN_PRESET      : 8; // Bit 7-0
    unsigned short DSP_MAIN_CTRL        : 2; // Bit 9-8
  };
} DSP_MAIN_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_MAIN_CTRL_REG;
  struct
  {
    unsigned short DSP_MAIN_PRESET      : 8; // Bit 7-0
    unsigned short DSP_MAIN_CTRL        : 2; // Bit 9-8
  } DSP_MAIN_CTRL_REG_bit;
} @ 0x1027FBC;

#define DSP_MAIN_CTRL_DSP_MAIN_PRESET      0x00FF // Bit 7-0
#define DSP_MAIN_CTRL_DSP_MAIN_CTRL        0x0300 // Bit 9-8

/****************************************************************************
* DSP_CLASSD_BUZZOFF_REG
****************************************************************************/

#define DSP_CLASSD_BUZZOFF_REG_adr 0x1027FBE

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 15; // Bit 14-0
    unsigned short BUZZOFF              : 1; // Bit 15
  };
} DSP_CLASSD_BUZZOFF_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_CLASSD_BUZZOFF_REG;
  struct
  {
    unsigned short                      : 15; // Bit 14-0
    unsigned short BUZZOFF              : 1; // Bit 15
  } DSP_CLASSD_BUZZOFF_REG_bit;
} @ 0x1027FBE;

#define DSP_CLASSD_BUZZOFF_BUZZOFF              0x8000 // Bit 15

/****************************************************************************
* DSP_CTRL_REG
****************************************************************************/

#define DSP_CTRL_REG_adr 0x1027FD0

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 2; // Bit 1-0
    unsigned short DSP_EN               : 1; // Bit 2
    unsigned short DSP_CLK_EN           : 1; // Bit 3
    unsigned short DSP_CR16_INT         : 1; // Bit 4
    unsigned short                      : 3; // Bit 7-5
    unsigned short DBG_EN               : 1; // Bit 8
  };
} DSP_CTRL_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_CTRL_REG;
  struct
  {
    unsigned short                      : 2; // Bit 1-0
    unsigned short DSP_EN               : 1; // Bit 2
    unsigned short DSP_CLK_EN           : 1; // Bit 3
    unsigned short DSP_CR16_INT         : 1; // Bit 4
    unsigned short                      : 3; // Bit 7-5
    unsigned short DBG_EN               : 1; // Bit 8
  } DSP_CTRL_REG_bit;
} @ 0x1027FD0;

#define DSP_CTRL_DSP_EN               0x0004 // Bit 2
#define DSP_CTRL_DSP_CLK_EN           0x0008 // Bit 3
#define DSP_CTRL_DSP_CR16_INT         0x0010 // Bit 4
#define DSP_CTRL_DBG_EN               0x0100 // Bit 8

/****************************************************************************
* DSP_PC_REG
****************************************************************************/

#define DSP_PC_REG_adr 0x1027FD2

__root __no_init volatile unsigned short DSP_PC_REG @ 0x1027FD2;

/****************************************************************************
* DSP_PC_START_REG
****************************************************************************/

#define DSP_PC_START_REG_adr 0x1027FD4

__root __no_init volatile unsigned short DSP_PC_START_REG @ 0x1027FD4;

/****************************************************************************
* DSP_IRQ_START_REG
****************************************************************************/

#define DSP_IRQ_START_REG_adr 0x1027FD6

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short                      : 4; // Bit 3-0
    unsigned short DSP_IRQ_START        : 12; // Bit 15-4
  };
} DSP_IRQ_START_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_IRQ_START_REG;
  struct
  {
    unsigned short                      : 4; // Bit 3-0
    unsigned short DSP_IRQ_START        : 12; // Bit 15-4
  } DSP_IRQ_START_REG_bit;
} @ 0x1027FD6;

#define DSP_IRQ_START_DSP_IRQ_START        0xFFF0 // Bit 15-4

/****************************************************************************
* DSP_INT_REG
****************************************************************************/

#define DSP_INT_REG_adr 0x1027FD8

__root __no_init volatile unsigned short DSP_INT_REG @ 0x1027FD8;

/****************************************************************************
* DSP_INT_MASK_REG
****************************************************************************/

#define DSP_INT_MASK_REG_adr 0x1027FDA

__root __no_init volatile unsigned short DSP_INT_MASK_REG @ 0x1027FDA;

/****************************************************************************
* DSP_INT_PRIO1_REG
****************************************************************************/

#define DSP_INT_PRIO1_REG_adr 0x1027FDC

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short DSP_INT2_PRIO        : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short DSP_INT1_PRIO        : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short DSP_INT0_PRIO        : 3; // Bit 10-8
  };
} DSP_INT_PRIO1_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_INT_PRIO1_REG;
  struct
  {
    unsigned short DSP_INT2_PRIO        : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short DSP_INT1_PRIO        : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short DSP_INT0_PRIO        : 3; // Bit 10-8
  } DSP_INT_PRIO1_REG_bit;
} @ 0x1027FDC;

#define DSP_INT_PRIO1_DSP_INT2_PRIO        0x0007 // Bit 2-0
#define DSP_INT_PRIO1_DSP_INT1_PRIO        0x0070 // Bit 6-4
#define DSP_INT_PRIO1_DSP_INT0_PRIO        0x0700 // Bit 10-8

/****************************************************************************
* DSP_INT_PRIO2_REG
****************************************************************************/

#define DSP_INT_PRIO2_REG_adr 0x1027FDE

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short CLK_DSP_DIVN         : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short DSP_INT4_PRIO        : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short DSP_INT3_PRIO        : 3; // Bit 10-8
  };
} DSP_INT_PRIO2_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_INT_PRIO2_REG;
  struct
  {
    unsigned short CLK_DSP_DIVN         : 3; // Bit 2-0
    unsigned short                      : 1; // Bit 3
    unsigned short DSP_INT4_PRIO        : 3; // Bit 6-4
    unsigned short                      : 1; // Bit 7
    unsigned short DSP_INT3_PRIO        : 3; // Bit 10-8
  } DSP_INT_PRIO2_REG_bit;
} @ 0x1027FDE;

#define DSP_INT_PRIO2_CLK_DSP_DIVN         0x0007 // Bit 2-0
#define DSP_INT_PRIO2_DSP_INT4_PRIO        0x0070 // Bit 6-4
#define DSP_INT_PRIO2_DSP_INT3_PRIO        0x0700 // Bit 10-8

/****************************************************************************
* DSP_OVERFLOW_REG
****************************************************************************/

#define DSP_OVERFLOW_REG_adr 0x1027FE0

typedef union
{
  unsigned short Value;
  struct
  {
    unsigned short INT_OVERFLOW         : 6; // Bit 5-0
    unsigned short WTF_OVERFLOW         : 1; // Bit 6
    unsigned short IRQ_OVERFLOW         : 1; // Bit 7
    unsigned short M_INT_OVERFLOW       : 6; // Bit 13-8
    unsigned short M_WTF_OVERFLOW       : 1; // Bit 14
    unsigned short M_IRQ_OVERFLOW       : 1; // Bit 15
  };
} DSP_OVERFLOW_REG_type;

__root __no_init volatile union
{
  unsigned short DSP_OVERFLOW_REG;
  struct
  {
    unsigned short INT_OVERFLOW         : 6; // Bit 5-0
    unsigned short WTF_OVERFLOW         : 1; // Bit 6
    unsigned short IRQ_OVERFLOW         : 1; // Bit 7
    unsigned short M_INT_OVERFLOW       : 6; // Bit 13-8
    unsigned short M_WTF_OVERFLOW       : 1; // Bit 14
    unsigned short M_IRQ_OVERFLOW       : 1; // Bit 15
  } DSP_OVERFLOW_REG_bit;
} @ 0x1027FE0;

#define DSP_OVERFLOW_INT_OVERFLOW         0x003F // Bit 5-0
#define DSP_OVERFLOW_WTF_OVERFLOW         0x0040 // Bit 6
#define DSP_OVERFLOW_IRQ_OVERFLOW         0x0080 // Bit 7
#define DSP_OVERFLOW_M_INT_OVERFLOW       0x3F00 // Bit 13-8
#define DSP_OVERFLOW_M_WTF_OVERFLOW       0x4000 // Bit 14
#define DSP_OVERFLOW_M_IRQ_OVERFLOW       0x8000 // Bit 15

/****************************************************************************
* DBG_IREG_REG
****************************************************************************/

#define DBG_IREG_REG_adr 0x1027FF0

__root __no_init volatile unsigned short DBG_IREG_REG @ 0x1027FF0;

/****************************************************************************
* DBG_INOUT_REG_LSW
****************************************************************************/

#define DBG_INOUT_REG_LSW_adr 0x1027FF4

__root __no_init volatile unsigned short DBG_INOUT_REG_LSW @ 0x1027FF4;

/****************************************************************************
* DBG_INOUT_REG_MSW
****************************************************************************/

#define DBG_INOUT_REG_MSW_adr 0x1027FF6

__root __no_init volatile unsigned short DBG_INOUT_REG_MSW @ 0x1027FF6;

/****************************************************************************
* TEST_CTRL4_REG
****************************************************************************/

#define TEST_CTRL4_REG_adr 0xFF4808

__root __no_init volatile unsigned short TEST_CTRL4_REG @ 0xFF4808;

/****************************************************************************
* CACHE_CTRL_REG
****************************************************************************/

__root __no_init volatile union
{
  unsigned short CACHE_CTRL_REG;
} @ 0xFF5010;

#ifdef SC14441
/*-------------------------------------------------------------------------------------*\
 * QSPIC_CTRLMODE_REG
\*-------------------------------------------------------------------------------------*/
__root __no_init volatile union
{
  unsigned short QSPIC_CTRLMODE_REG;
  struct
  {
    unsigned short QSPIC_AUTO_MD        : 1; // bit 0
    unsigned short QSPIC_CLK_MD         : 1; // bit 1
    unsigned short QSPIC_IO2_OEN        : 1; // bit 2
    unsigned short QSPIC_IO3_OEN        : 1; // bit 3
    unsigned short QSPIC_IO2_DAT        : 1; // bit 4
    unsigned short QSPIC_IO3_DAT        : 1; // bit 5
    unsigned short QSPIC_HRDY_MD        : 1; // bit 6
    unsigned short QSPIC_RXD_NEG        : 1; // bit 7
    unsigned short QSPIC_RPIPE_EN       : 1; // bit 8
    unsigned short QSPIC_PCLK_MD        : 3; // bit 11..9
  } QSPIC_CTRLMODE_REG_bit;
} @ 0xFF0C04;

/*-------------------------------------------------------------------------------------*\
 * QSPIC_CTRLBUS_REG
\*-------------------------------------------------------------------------------------*/
__root __no_init volatile union
{
  unsigned short QSPIC_CTRLBUS_REG;
  struct
  {
    unsigned short QSPIC_SET_SINGLE      : 1; // bit 0
    unsigned short QSPIC_SET_DUAL        : 1; // bit 0
    unsigned short QSPIC_SET_QUAD        : 1; // bit 0
    unsigned short QSPIC_EN_CS           : 1; // bit 0
    unsigned short QSPIC_DIS_CS          : 1; // bit 0
  } QSPIC_CTRLBUS_REG_bit;
} @ 0xFF0C00;

__root __no_init volatile uint8 QSPIC_WRITEDATA_REG_8 @ 0xFF0C18;
__root __no_init volatile uint8 QSPIC_RECVDATA_REG_8 @ 0xFF0C08;
__root __no_init volatile uint8 QSPIC_READDATA_REG_8 @ 0xFF0C1C;
/*-------------------------------------------------------------------------------------*\
 * QSPIC_CTRLBUS_REG
\*-------------------------------------------------------------------------------------*/
__root __no_init volatile union
{
  unsigned short QSPIC_STATUS_REG;
  struct
  {
    unsigned short QSPIC_BUSY      : 1; // bit 0
  } QSPIC_STATUS_REG_bit;
} @ 0xFF0C14;

#endif
#endif

