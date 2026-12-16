/****************************************************************************
* Program/file: Registers.h
*
* Copyright (C) by RTX TELECOM A/S, Denmark.
* These computer program listings and specifications, are the property of
* RTX TELECOM A/S, Denmark and shall not be reproduced or copied or used in
* whole or in part without written permission from RTX TELECOM A/S, Denmark.
*
****************************************************************************/

/****************************************************************************
*                                  PVCS info
*****************************************************************************

$Author:   rje  $
$Date:   17 Apr 2008 14:44:06  $
$Revision:   1.8  $
$Modtime:   17 Apr 2008 14:42:20  $
$Archive:   J:/sw/Include/SOC/Sc14480/vcs/Registers.h_v  $

*/

#ifndef MAP_441_H_
#define MAP_441_H_

/****************************************************************************
*                               Include files
****************************************************************************/

#ifndef SC14441
  #error This file is for SC14441 only!
#endif

#include "iar480.h"
/*--- #include <iosc14480.h> ---*/

/****************************************************************************
*                              Macro definitions
****************************************************************************/
/*====================================================
    RTX Typedefs
====================================================*/
#define rsuint8     uint8     
#define rsint8      int8      
#define rsuint16    uint16    
#define rsint16     int16     
#define rsuint32    uint32    
#define rsint32     int32     
#define rsbitfield  bitfield  
#define rsbool      boolean   

#define RSBIT0               0x01
#define RSBIT1               0x02
#define RSBIT2               0x04
#define RSBIT3               0x08
#define RSBIT4               0x10
#define RSBIT5               0x20
#define RSBIT6               0x40
#define RSBIT7               0x80

#define RSBIT8             0x0100
#define RSBIT9             0x0200
#define RSBIT10            0x0400
#define RSBIT11            0x0800
#define RSBIT12            0x1000
#define RSBIT13            0x2000
#define RSBIT14            0x4000
#define RSBIT15            0x8000

#define RSBIT16        0x00010000
#define RSBIT17        0x00020000
#define RSBIT18        0x00040000
#define RSBIT19        0x00080000
#define RSBIT20        0x00100000
#define RSBIT21        0x00200000
#define RSBIT22        0x00400000
#define RSBIT23        0x00800000

#define RSBIT24        0x01000000
#define RSBIT25        0x02000000
#define RSBIT26        0x04000000
#define RSBIT27        0x08000000
#define RSBIT28        0x10000000
#define RSBIT29        0x20000000
#define RSBIT30        0x40000000
#define RSBIT31        0x80000000


/* Reset all interrupts */
#define RESET_ALL_PENDING        0xFFFF

#define SW_RESET                    BIT7

// Macros to force a hardware reset
#define SWRESET { DEBUG_REG_bit.SW_RESET = 1; }
#define RESET {DEBUG_REG |= DEBUG_SW_RESET;}

#define TRIGWATCHDOG(x) { WATCHDOG_REG = x; }
#define RUNWATCHDOG() { RESET_FREEZE_REG_bit.FRZ_WDOG = 1;  }
#define STOPWATCHDOG() { SET_FREEZE_REG = BIT3; }
#define HW_RESET_ON_WATCHDOG() { TIMER_CTRL_REG_bit.WDOG_CTRL = 1; }
#define HW_WD_ALREADY_ENABLED  (TIMER_CTRL_REG_bit.WDOG_CTRL)

#define SET_REG_BITFLD(reg,n_FldMask,n_Value) _SET_REG_BITFLD(&reg,n_FldMask,n_Value)

#define BMCRESET     RSBIT7   //BMC control pattern to reset

//--------------------------------------------------------------------
// CLK/PLL REGISTERS
//--------------------------------------------------------------------

// CLK_CTRL_REG (p101), Crystal, PLL control register
#define CLK_CTRL_XTAL_SUPPLY BIT10
#define CLK_CTRL_LDO_XTAL_ON BIT9
#define CLK_CTRL_RFCLOCK_MODE0 BIT8
#define CLK_CTRL_LPF_SEL     BIT5
#define CLK_CTRL_VCO_ON      BIT4
#define CLK_CTRL_PLL_SCK     BIT3
#define CLK_CTRL_XDIV        BIT2
#define CLK_CTRL_CP_ON       BIT1

// PLL_DIV_REG (p118)
#define PLL_DIV_VD12_XD3     0x6180


#if defined(PCCOMPILE)||defined(DEPLIST)
  #define CR16_NOP()
#else
  #define CR16_NOP()   __no_operation()
#endif

#define TIMER1_RUN     TIMER_CTRL_TIM1_CTRL
#define SET_TIM1_INT_PRIO(prio)                               \
   {                                                         \
         register uint16 w = __get_processor_register(Reg_PSR);   \
         DisableInterrupt();                                 \
         INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG&~(0xf)) | prio);\
         __set_processor_register(Reg_PSR,w);                \
   }

#define SET_DIP_INT_PRIO(prio)                                    \
    {                                                             \
          register uint16 w = __get_processor_register(Reg_PSR);  \
          DisableInterrupt();                                     \
          INT1_PRIORITY_REG = (uint16)((INT1_PRIORITY_REG &~(0xf<<8))| (prio << 8));      \
          __set_processor_register(Reg_PSR,w);                    \
    }

#define SET_DSP_INT_PRIO(prio)                                    \
    {                                                             \
          register uint16 w = __get_processor_register(Reg_PSR);  \
          DisableInterrupt();                                     \
          INT0_PRIORITY_REG = (uint16)((INT0_PRIORITY_REG&~(0xf<<4)) | (prio << 4));      \
          __set_processor_register(Reg_PSR,w);                    \
    }


#define UART_REN                       BIT0
#define UART_TEN                       BIT1
#define UART_RX_ENABLE                 BIT0
#define UART_TX_ENABLE                 BIT1
#define BAUDRATE_9600                  0x00
#define BAUDRATE_19200                 BIT2
#define BAUDRATE_57600                 BIT3
#define BAUDRATE_115200                (BIT2|BIT3)
#define UART_9600BAUD                  0x00
#define UART_19200BAUD                 BIT2
#define UART_57600BAUD                 BIT3
#define UART_115200BAUD                (BIT2|BIT3)
#define UART_TI                        BIT5
#define UART_RI                        BIT6
#define UART_TX_INTERRUPT              BIT5
#define UART_RX_INTERRUPT              BIT6
#define UART_10125_EVEN_PAR        BIT7
#define UART_IRDA_EN                   BIT8
#define UART_INV_URX           BIT9
#define UART_INV_UTX           BIT10

/* new register names */
#define P0_UART_TX_REG UART_RX_TX_REG
#define P0_UART_RX_REG UART_RX_TX_REG
#define P0_CLEAR_TX_INT_REG UART_CLEAR_TX_INT_REG
#define P0_CLEAR_RX_INT_REG UART_CLEAR_RX_INT_REG
#define P0_UART_CTRL_REG UART_CTRL_REG

#define ADC_START ADC_CTRL_ADC_START
#define ADC_AUTO ADC_CTRL_ADC_AUTO
#define ADC_IN_3_0 ADC_CTRL_ADC_IN_3_0
#define ADC_REG ADC0_REG;
#define AD_CTRL_REG ADC_CTRL_REG

// P0_UART_ERROR_REG
#define DMA_PARITY_ERROR         BIT1
#define PAR_STATUS               BIT0

/* Reset interrupt pending REGister address 0xffe202 */
#define CLR_TIM1_INT_PENDING     TIM1_INT_PEND
#define CLEAR_PENDING_DSP_INTERRUPT    RESET_INT_PENDING_REG = DSP_INT_PEND

#define CLEAR_PENDING_DIP_INTERRUPT    RESET_INT_PENDING_REG = DIP_INT_PEND

// P0_MODE_REG
#define UTX_EN                         BIT0

#define ENABLE_UART_RX  UART_CTRL_REG |= UART_REN
#define DISABLE_UART_RX UART_CTRL_REG &= ~UART_REN
#define ENABLE_UART_TX  UART_CTRL_REG |= UART_TEN
#define DISABLE_UART_TX UART_CTRL_REG &= ~UART_TEN
#define CLEAR_UART_TI_FLAG UART_CLEAR_TX_INT_REG = 0
#define CLEAR_UART_RI_FLAG UART_CLEAR_RX_INT_REG = 0
#define CLEAR_PENDING_UART_TI_INTERRUPT       RESET_INT_PENDING_REG = UART_TI_INT_PEND
#define CLEAR_PENDING_UART_RX_INTERRUPT       RESET_INT_PENDING_REG = UART_RI_INT_PEND


/*====================================================*/
//  ACCESS2_CTRL_REG
/*====================================================*/
#define ACCESS2_CTRL_SCK_SEL_400KHZ  BIT9
#define ACCESS2_CTRL_SCK_SEL_1152KHZ BIT10


/*====================================================*/
//  Px_DIR_REG
/*====================================================*/
// example
//  SET_DIR_REG(P2_DIR_REG,6,Px_DIR_INPUT_PULL_DN);
//
#define Px_DIR_INPUT          0
#define Px_DIR_INPUT_PULL_UP  1
#define Px_DIR_INPUT_PULL_DN  2
#define Px_DIR_OUTPUT         3
#define SET_DIR_REG(dir_reg, dir_bit,dir_val) {dir_reg=(dir_reg&~(3L<<(2*dir_bit))) | (((uint16)dir_val)<<(2*dir_bit));}


/*====================================================*/
//  P0_MODE_REG
/*====================================================*/
#define P0_MODE_7_MODE          (RSBIT12|RSBIT13)
  #define P0_MODE_7_P07         0
  #define P0_MODE_7_SPIDI       RSBIT12
  #define P0_MODE_7_PWM1        RSBIT13
#define P0_MODE_6_MODE          (RSBIT10|RSBIT11)
  #define P0_MODE_6_P06         0
  #define P0_MODE_6_MODE_SPIDO  RSBIT10
#define P0_MODE_5_MODE          (RSBIT8|RSBIT9)
  #define P0_MODE_5_P05         0
  #define P0_MODE_5_MODE_SPICLK RSBIT8
#define P0_MODE_4_MODE          (RSBIT6|RSBIT7)
  #define P0_MODE_4_P04         0
  #define P0_MODE_4_SPIEN       RSBIT6
#define P0_MODE_3_MODE          (RSBIT4|RSBIT5)
  #define P0_MODE_3_P03         0
  #define P0_MODE_3_SCL2        RSBIT4
#define P0_MODE_2_MODE          (RSBIT2|RSBIT3)
  #define P0_MODE_2_P02         0
  #define P0_MODE_2_SDA2        RSBIT2
#define P0_MODE_1_MODE          RSBIT1
  #define P0_MODE_1_P01         0
  #define P0_MODE_1_PWM0        RSBIT1
#define P0_MODE_0_MODE          RSBIT0
  #define P0_MODE_0_P00         0
  #define P0_MODE_0_MODE_UTX    RSBIT0

/*====================================================*/
//  P1_MODE_REG
/*====================================================*/
#define P1_MODE_0_MODE          RSBIT0
  #define P1_MODE_0_P10         0
  #define P1_MODE_0_ADC1        RSBIT0
#define P1_MODE_1_MODE          RSBIT1
#define P1_MODE_2_MODE          RSBIT2
#define P1_MODE_3_MODE          RSBIT3
  #define P1_MODE_3_P13_2MA     0
  #define P1_MODE_3_P13_1MA     RSBIT3
#define P1_MODE_4_MODE          RSBIT4
  #define P1_MODE_4_P14_2MA     0
  #define P1_MODE_4_P14_1MA     RSBIT4
#define P1_MODE_5_MODE          (RSBIT5|RSBIT6|RSBIT7)
#define P1_RF_BB_MODE           (RSBIT8|RSBIT9)

/*====================================================*/
//  P2_MODE_REG
/*====================================================*/
#define P2_MODE_0_MODE          (RSBIT0|RSBIT1)
  #define P2_0_MODE_P20         0
  #define P2_0_MODE_ECZ1        RSBIT0
  #define P2_0_MODE_PWM0        RSBIT1
  #define P2_0_MODE_LED3        (RSBIT0|RSBIT1)
#define P2_MODE_1_MODE          (RSBIT2|RSBIT3)
  #define P2_1_MODE_P21         0
  #define P2_1_MODE_ECZ2        RSBIT2
  #define P2_1_MODE_PWM1        RSBIT3
  #define P2_1_MODE_LED4        (RSBIT2|RSBIT3)
#define P2_MODE_2_MODE          (RSBIT4|RSBIT5)
  #define P2_2_MODE_P22         0
  #define P2_2_MODE_PCMCLK      RSBIT4
  #define P2_2_MODE_CLK100      RSBIT5
  #define P2_2_MODE_RESERVED    (RSBIT4|RSBIT5)
#define P2_MODE_3_MODE          (RSBIT6|RSBIT7)
  #define P2_3_MODE_P23         0
  #define P2_3_MODE_PCMDI       RSBIT6
  #define P2_3_MODE_SDA1        RSBIT7
  #define P2_3_MODE_DP2         (RSBIT6|RSBIT7)
#define P2_MODE_4_MODE          (RSBIT8|RSBIT9)
  #define P2_4_MODE_P24         0
  #define P2_4_MODE_PCMDO       RSBIT8
  #define P2_4_MODE_SCL1        RSBIT9
  #define P2_4_MODE_DP3         (RSBIT8|RSBIT9)
#define P2_MODE_5_MODE          (RSBIT10|RSBIT11)
  #define P2_5_MODE_P25         0
  #define P2_5_MODE_FSC         RSBIT10
  #define P2_5_MODE_SF          RSBIT11
  #define P2_5_MODE_RESERVED    (RSBIT10|RSBIT11)
#define INT6_MODE               RSBIT12
#define P2_MODE_6_MODE          RSBIT13
  #define P2_6_MODE_P26         0
  #define P2_6_MODE_WFTIN       RSBIT13
#define INT7_MODE               RSBIT14
#define P2_MODE_7_MODE          RSBIT15
  #define P2_7_MODE_P27         0
  #define P2_7_MODE_BXTAL       RSBIT15


/*====================================================*/
//  RF_SYNTH_CTRL1_REG
/*====================================================*/
#define RF_SYNTH_CTRL1_VCO_EXTERNAL   (0x0001)
#define RF_SYNTH_CTRL1_VCO_VTUNE_MID  (0x0002)
#define RF_SYNTH_CTRL1_VCO_MOD_EN     (0x0004)
#define RF_SYNTH_CTRL1_VCO_CUR_SET    (0x0008)
#define RF_SYNTH_CTRL1_LF_VCO_DIS     (0x0010)
#define RF_SYNTH_CTRL1_VCO_TUNE_EXT   (0x0020)
#define RF_SYNTH_CTRL1_DIV2_EN_ALL    (0x0080)
#define RF_SYNTH_CTRL1_DIV2_CUR_SET   (0x0700)
#define RF_SYNTH_CTRL1_PFD_SLOW_RESET (0x1000)
#define RF_SYNTH_CTRL1_PFD_POLARITY   (0x2000)
#define RF_SYNTH_CTRL1_GDAC_VCO_DIS   (0x4000)
#define RF_SYNTH_CTRL1_VCO_MOD_EXT    (0x8000)

/*====================================================*/
//  CLK_AMBA_REG
/*====================================================*/
// don't access CLK_AMBA_REG directly, use the
// following SET/CLR_CLK_AMBA_ macro's
#define SET_CLK_AMBA_HCLK_DIV(div)    _SET_CLK_AMBA_HCLK_DIV(div)
#define SET_CLK_AMBA_PCLK_DIV(div)    _SET_CLK_AMBA_BITFLD(CLK_AMBA_PCLK_DIV,div)
#define SET_CLK_AMBA_MEM_STROBE(val)
#define SET_CLK_AMBA_HCLK_PRE()       _SET_CLK_AMBA_HCLK_PRE()
#define CLR_CLK_AMBA_HCLK_PRE()       _CLR_CLK_AMBA_HCLK_PRE()
#define GET_CLK_AMBA_HCLK_DIV()       (CLK_AMBA_REG & CLK_AMBA_HCLK_DIV)

/*====================================================*/
//  CLK_PLL_CTRL_REG
/*====================================================*/
#define CLK_PLL_CTRL_PLL_DIP_DIV_BIT   7

/*====================================================*/
//  CLK_CODEC_REG
/*====================================================*/
#define CLK_CODEC_CLK_PCM_SEL_1152   (0x0000)
#define CLK_CODEC_CLK_PCM_SEL_2304   (0x0200)
#define CLK_CODEC_CLK_PCM_SEL_4608   (0x0300)

#define CLK_CODEC_RESERVED15        BIT15
#define CLK_CODEC_PCM_EN            BIT14
#define CLK_CODEC_DA_LSR_EN         BIT13
#define CLK_CODEC_DA_CLASSD_EN      BIT12
#define CLK_CODEC_AD_EN             BIT11
#define CLK_CODEC_MAIN_EN           BIT10
#define CLK_CODEC_PCM_SEL_BIT        8
#define CLK_CODEC_LSR_SEL_BIT        6
#define CLK_CODEC_DA_CLASSD_SEL_BIT  4
#define CLK_CODEC_AD_SEL_BIT         2
#define CLK_CODEC_MAIN_SEL_BIT       0

#define CLK_CODEC_CLK_SEL_1152      0
#define CLK_CODEC_CLK_SEL_2304      2
#define CLK_CODEC_CLK_SEL_4608      3

/*====================================================*/
//  DSP_OVERFLOW_REG
/*====================================================*/
#define DSP_OVERFLOW_M_IRQ_EN        RSBIT15
#define DSP_OVERFLOW_M_WTF_EN        RSBIT14
#define DSP_OVERFLOW_M_INT5_EN       RSBIT13
#define DSP_OVERFLOW_M_INT4_EN       RSBIT12
#define DSP_OVERFLOW_M_INT3_EN       RSBIT11
#define DSP_OVERFLOW_M_INT2_EN       RSBIT10
#define DSP_OVERFLOW_M_INT1_EN       RSBIT9
#define DSP_OVERFLOW_M_INT0_EN       RSBIT8
#define DSP_OVERFLOW_IRQ             RSBIT7
#define DSP_OVERFLOW_WTF             RSBIT6
#define DSP_OVERFLOW_INT5            RSBIT5
#define DSP_OVERFLOW_INT4            RSBIT4
#define DSP_OVERFLOW_INT3            RSBIT3
#define DSP_OVERFLOW_INT2            RSBIT2
#define DSP_OVERFLOW_INT1            RSBIT1
#define DSP_OVERFLOW_INT0            RSBIT0
#define DSP_OVERFLOW_INT0_5          0x1f

/*====================================================*/
//  DSP_PCM_CTRL_REG
/*====================================================*/
#define DSP_PCM_CTRL_PCM_FSC0LEN_1   (0x0000)
#define DSP_PCM_CTRL_PCM_FSC0LEN_8   (0x0008)
#define DSP_PCM_CTRL_PCM_FSC0LEN_16  (0x0010)
#define DSP_PCM_CTRL_PCM_FSC0LEN_32  (0x0018)

#define DSP_PCM_SYNC    RSBIT2
#define FSC0LEN_BITS    (RSBIT3|RSBIT4)
#define PCM_FSC0DEL     RSBIT5
#define PCM_PPOD        RSBIT6 
#define PCM_CLKINV      RSBIT7
#define PCM_FSCINV      RSBIT8
#define PCM_CLK_BIT     RSBIT9
#define PCM_CH0_DEL     (RSBIT10|RSBIT11|RSBIT12|RSBIT13|RSBIT14)
#define PCM_FSC0LEN48   RSBIT15

/*====================================================*/
//  DSP_MAIN_SYNC0_REG
/*====================================================*/
#define DSP_MAIN_SYNC0_4KHZ  0
#define DSP_MAIN_SYNC0_8KHZ  1
#define DSP_MAIN_SYNC0_16KHZ 2
#define DSP_MAIN_SYNC0_PD    3

#define DSP_MAIN_SYNC0_RAMOUT3_SYNC_BIT 14
#define DSP_MAIN_SYNC0_RAMOUT2_SYNC_BIT 12
#define DSP_MAIN_SYNC0_RAMOUT1_SYNC_BIT 10
#define DSP_MAIN_SYNC0_RAMOUT0_SYNC_BIT  8
#define DSP_MAIN_SYNC0_RAMIN3_SYNC_BIT   6
#define DSP_MAIN_SYNC0_RAMIN2_SYNC_BIT   4
#define DSP_MAIN_SYNC0_RAMIN1_SYNC_BIT   2
#define DSP_MAIN_SYNC0_RAMIN0_SYNC_BIT   0

/*====================================================*/
//  DSP_MAIN_SYNC1_REG
/*====================================================*/
#define DSP_MAIN_SYNC1_PCM_SYNC_8KHZ  (0x0000)
#define DSP_MAIN_SYNC1_PCM_SYNC_16KHZ (0x4000)
#define DSP_MAIN_SYNC1_PCM_SYNC_32KHZ (0x8000)

#define PCM_SYNC (RSBIT15|RSBIT14)

#define DSP_MAIN_SYNC1_SYNC_PD            3
#define DSP_MAIN_SYNC1_SYNC_8KHZ_INV      3  // only DSP_SYNC0..2 fields
#define DSP_MAIN_SYNC1_SYNC_32KHZ         2  // not allowed for ADC_SYNC field
#define DSP_MAIN_SYNC1_SYNC_16KHZ         1
#define DSP_MAIN_SYNC1_SYNC_8KHZ          0

#define DSP_MAIN_SYNC1_PCM_SYNC_BIT      14
#define DSP_MAIN_SYNC1_ADC_SYNC_BIT      12
#define DSP_MAIN_SYNC1_DA_LSR_SYNC_BIT   10
#define DSP_MAIN_SYNC1_DA_CLSD_SYNC_BIT   8
#define DSP_MAIN_SYNC1_AD_SYNC_BIT        6
#define DSP_MAIN_SYNC1_DSP_SYNC2_BIT      4
#define DSP_MAIN_SYNC1_DSP_SYNC1_BIT      2
#define DSP_MAIN_SYNC1_DSP_SYNC0_BIT      0

#define DSP_MAIN_CTRL_MCNTR_BIT           8  // bit 8,9
#define DSP_MAIN_CTRL_MCNTR_RESET         0
#define DSP_MAIN_CTRL_MCNTR_FREERUN       1
#define DSP_MAIN_CTRL_MCNTR_ANORM         2
#define DSP_MAIN_CTRL_MCNTR_ANORM_X       3


/*====================================================*/
//  DSP_CTRL_REG
/*====================================================*/
#define DSP_EN  RSBIT2



/*====================================================*/
//  DSP_REG_BANK
/*====================================================*/

typedef struct
{
   volatile rsuint16 DSP_MAIN_SYNC0_REG;
   volatile rsuint16 DSP_MAIN_SYNC1_REG;
   volatile rsuint16 DSP_MAIN_CNT_REG;
   volatile rsuint16 DSP_ADC1S_REG;
   volatile rsuint16 DSP_ADC0S_REG;
   volatile rsuint16 DSP_CLASSD_REG;
   volatile rsuint16 DSP_CODEC_MIC_GAIN_REG;
   volatile rsuint16 DSP_CODEC_OUT_REG;
   volatile rsuint16 DSP_CODEC_IN_REG;
   volatile rsuint16 DSP_RAM_OUT0_REG;
   volatile rsuint16 DSP_RAM_OUT1_REG;
   volatile rsuint16 DSP_RAM_OUT2_REG;
   volatile rsuint16 DSP_RAM_OUT3_REG;
   volatile rsuint16 DSP_RAM_IN0_REG;
   volatile rsuint16 DSP_RAM_IN1_REG;
   volatile rsuint16 DSP_RAM_IN2_REG;
   volatile rsuint16 DSP_RAM_IN3_REG;
   volatile rsuint16 DSP_ZCROSS1_OUT_REG;
   volatile rsuint16 DSP_ZCROSS2_OUT_REG;
   volatile rsuint16 DSP_PCM_OUT0_REG;
   volatile rsuint16 DSP_PCM_OUT1_REG;
   volatile rsuint16 DSP_PCM_OUT2_REG;
   volatile rsuint16 DSP_PCM_OUT3_REG;
   volatile rsuint16 DSP_PCM_IN0_REG;
   volatile rsuint16 DSP_PCM_IN1_REG;
   volatile rsuint16 DSP_PCM_IN2_REG;
   volatile rsuint16 DSP_PCM_IN3_REG;
   volatile rsuint16 DSP_PCM_CTRL_REG;
   volatile rsuint16 DSP_PHASE_INFO_REG;
   volatile rsuint16 reserved_0x1027fba;
   volatile rsuint16 DSP_MAIN_CTRL_REG;
   volatile rsuint16 DSP_CLASSD_BUZZOFF_REG;
#if defined (SC14488) || defined (SC14441)
   volatile rsuint16 DSP_PCM_OUT4_REG;  /* PCM channel 4 output register (SC14488A0M only) */ 
   volatile rsuint16 DSP_PCM_OUT5_REG;  /*  PCM channel 5 output register (SC14488A0M only) */ 
   volatile rsuint16 DSP_PCM_IN4_REG;   /*  PCM channel 4 input register (SC14488A0M only) */ 
   volatile rsuint16 DSP_PCM_IN5_REG;   /*   */ 
   volatile rsuint16 DSP_CODEC2_IN_REG;
   rsuint16 reserved_0x1027FCA[3];
#else
   rsuint16 reserved_0x1027FC0[8];
#endif
   // Gen2Dsp1
   volatile rsuint16 DSP_CTRL_REG;
   volatile rsuint16 DSP_PC_REG;
   volatile rsuint16 DSP_PC_START_REG;
   volatile rsuint16 DSP_IRQ_START_REG;
   volatile rsuint16 DSP_INT_REG;
   volatile rsuint16 DSP_INT_MASK_REG;
   volatile rsuint16 DSP_INT_PRIO1_REG;
   volatile rsuint16 DSP_INT_PRIO2_REG;
   volatile rsuint16 DSP_OVERFLOW_REG;
   volatile rsuint16 DSP_JTBL_REG;
   volatile rsuint16 DSP_AUX_REG;
#if defined (SC14488) || defined (SC14441)
   /* volatile rsuint16 reserved_0x1027FE6[7]; */
   /* volatile rsuint16 DBG_INOUT_REG_LSW; [+  DSP DEBUG data register (32 bits) +]  */
   /* volatile rsuint16 DBG_INOUT_REG_MSW; */
   /* volatile rsuint16 DSP_PCM_OUT4_REG;  [+ PCM channel 4 output register (SC14488A0M only) +]  */
   /* volatile rsuint16 DSP_PCM_OUT5_REG;  [+  PCM channel 5 output register (SC14488A0M only) +]  */
   /* volatile rsuint16 DSP_PCM_IN4_REG;   [+  PCM channel 4 input register (SC14488A0M only) +]  */
   /* volatile rsuint16 DSP_PCM_IN5_REG;   [+   +]  */
#endif
} DspRegBank1_t;

extern DspRegBank1_t *DspRegBank1;

/*******************************
*      CodecDrv Hacks          *
*******************************/

/*====================================================*/
//  CODEC_LSR_REG (alternative)
/*====================================================*/
// Example:
// CODEC_LSR_REG = (CODEC_LSR_LSR_MODE_AGND<<CODEC_LSR_LSRN_MODE_BIT)
//
#define CODEC_LSR_LSR_MODE_AGND  0  // AGND ref
#define CODEC_LSR_LSR_MODE_DA_LP 1  // DA-diff via extra LP filter
#define CODEC_LSR_LSR_MODE_DA    2  // DA-diff
#define CODEC_LSR_LSR_MODE_SE    3  // DA-single-ended

#define CODEC_LSR_LSRP_MODE_BIT   0
#define CODEC_LSR_LSRP_PD_BIT     2
#define CODEC_LSR_LSRN_MODE_BIT   3
#define CODEC_LSR_LSRN_PD_BIT     5
#define CODEC_LSR_LSRATT_BIT      6
#define CODEC_LSR_LSREN_SE_BIT    9

/*====================================================*/
//  CODEC_MIC_REG
/*====================================================*/
  #define CODEC_MIC_MIC_MODE_NORMAL  0
  #define CODEC_MIC_MIC_MODE_MICPLUS 1
  #define CODEC_MIC_MIC_MODE_MICNEG  2
  #define CODEC_MIC_MIC_MODE_DISABLE 3
#define CODEC_MIC_OFFCOM_SG        BIT8
#define CODEC_MIC_OFFCOM_ON        BIT9

/*====================================================*/
//  CLK_CODEC_REG
/*====================================================*/

#define CLK_CODEC_PCM_SEL_BIT        8
#define CLK_CODEC_LSR_SEL_BIT        6
#define CLK_CODEC_DA_CLASSD_SEL_BIT  4
#define CLK_CODEC_AD_SEL_BIT         2
#define CLK_CODEC_MAIN_SEL_BIT       0

#define CLK_CODEC_AFE_SEL_BIS  0x00FC

#define CLK_CODEC_CLK_SEL_1152   0
#define CLK_CODEC_CLK_SEL_2304   2
#define CLK_CODEC_CLK_SEL_4608   3


/*====================================================*/
//  CODEC_VREF_REG
/*====================================================*/
#define CODEC_VREF_INIT            BIT4
#define CODEC_VREF_FILT_PD         BIT1
#define CODEC_VREF_PD              BIT0

/*====================================================*/
//  DIP_CTRL_REG
/*====================================================*/
#define BMCCLOCKPRC  BIT6   //BMC control pattern to selec

// Stuff used by RtxDevDrv_Adc
#define AD_CTRL_REG ADC_CTRL_REG
#define ADC_START ADC_CTRL_ADC_START


/*====================================================*/
//  CODEC_TONE_REG
/*====================================================*/
#define CODEC_TONE_CID_PR_PD       BIT1
#define CODEC_TONE_RNG_PR_PD       BIT3

#define SET_PORT1(bit)  P1_SET_DATA_REG = (1<<bit)
#define CLR_PORT1(bit)  P1_RESET_DATA_REG = (1<<bit)
#define GET_PORT1(bit)  (P1_DATA_REG & (1<<bit))

#define SET_PORT2(bit)  P2_SET_DATA_REG = (1<<bit)
#define CLR_PORT2(bit)  P2_RESET_DATA_REG = (1<<bit)
#define SET_PORT3(bit)  P3_SET_DATA_REG = (1<<bit)
#define CLR_PORT3(bit)  P3_RESET_DATA_REG = (1<<bit)

/* TONE_CTRLn_REQ */
// 9
#define MCT_INT                     BIT9
// 8
#define CT_INT                      BIT8
// 7-4
#define TIMER_RELOAD_DIV1           0x00
#define TIMER_RELOAD_DIV2           0x10
#define TIMER_RELOAD_DIV3           0x20
#define TIMER_RELOAD_DIV4           0x30
#define TIMER_RELOAD_DIV5           0x40
#define TIMER_RELOAD_DIV6           0x50
#define TIMER_RELOAD_DIV7           0x60
#define TIMER_RELOAD_DIV8           0x70
#define TIMER_RELOAD_DIV9           0x80
#define TIMER_RELOAD_DIV10          0x90
#define TIMER_RELOAD_DIV11          0xa0
#define TIMER_RELOAD_DIV12          0xb0
#define TIMER_RELOAD_DIV13          0xc0
#define TIMER_RELOAD_DIV14          0xd0
#define TIMER_RELOAD_DIV15          0xe0
#define TIMER_RELOAD_DIV16          0xf0
// 3-2
#define CLKSRC_144KHZ               0x0
#define CLKSRC_METERING             0x4
#define CLKSRC_ECZ                  0x8
#define CLKSRC_ECZ2                 0xC
// 1-0
#define GATESRC_CLK100              0x0
#define GATESRC_RINGING_VBAT3       0x1
#define GATESRC_ECZ                 0x2
#define GATESRC_ECZ2                0x3

/*====================================================*/
//  DSP_AUX_REG
/*====================================================*/

#define DSP_AUX_REG_CR16_SHRA       0x0001

/****************************************************************************
*                     Enumerations/Type definitions/Structs
****************************************************************************/

/****************************************************************************
*                           Global variables/const
****************************************************************************/
#ifndef PCCOMPILE
  __root __no_init volatile rsuint16 BMC_SRam[512]        @ 0x1000000; /* DIP sequencer RAM */
#endif

/****************************************************************************
*                             Function prototypes
****************************************************************************/
void  _SET_REG_BITFLD(volatile rsuint16 *n_Addr, rsuint16 n_FldMask, rsuint16 n_Value);
void  _SET_CLK_AMBA_BITFLD(rsuint16 n_FldMask, rsuint16 n_Value);
void  _SET_CLK_AMBA_HCLK_PRE(void);
void  _CLR_CLK_AMBA_HCLK_PRE(void);
void  _SET_CLK_AMBA_HCLK_DIV(rsuint8 n_Div);

#define PCM_POWER_UP    DspRegBank1->DSP_PCM_CTRL_REG |= DSP_PCM_CTRL_PCM_EN
#define PCM_POWER_DOWN  DspRegBank1->DSP_PCM_CTRL_REG &= ~DSP_PCM_CTRL_PCM_EN

/* DSP_INT_PRIO1_REG,DSP_INT_PRIO2_REG */ 
#define DSP_SYNC0       0
#define DSP_SYNC1       1
#define DSP_SYNC2       2
#define PCM_FSC_SYNC    3
#define DIP_TRIGGER     4
#define CR16C_TRIGGER   5
#define SYNC_RESERVED   6
#define SYNC_DISALED    7


#endif

// End of file.

