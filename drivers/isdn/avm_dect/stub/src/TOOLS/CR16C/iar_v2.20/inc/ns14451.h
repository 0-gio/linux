#ifndef _IO14451_INCLUDED
#define _IO14451_INCLUDED
/*
 *-----------------------------------------------------------------------------
 *                    NNN
 *           NN     N   NN
 *         NNNNN   N    NNN
 *        NNNNNNN       NNN      N a t i o n a l
 *       NNNN NNNN     NNNN
 *      NNNN   NNNN   NNNN     S e m i c o n d u c t o r   B. V.   (S i t e l)
 *     NNNN     NNNN NNNN
 *     NNN       NNNNNNN     T h e   N e t h e r l a n d s
 *     NNN    N   NNNNN
 *      NNN  N     NN
 *        NNN
 *
 * (C) Copyright National Semiconductor B.V., unpublished work, created 1998.
 * This computer program includes Confidential, Proprietary Information and
 * is a Trade Secret of National Semiconductor B.V.
 * All use, disclosure, and/or reproduction is prohibited unless authorized
 * in writing. All Rights Reserved.
 *
 *
 * $Workfile$
 * Purpose:		IO and memory map for SC14451
 * Created:		30-01-2004
 * By:			ds2c (automatically)
 * Country:		The Netherlands
 *
 * $Revision: 2152 $
 *
 *    V0.2/30-sep-04/HS : Added manually the definitions for ACS0-2_CTRL_REG, 
 *                        ACS0-2_LOW_REG and ACS0-2_HIGH_REG.
 *    V0.1/28-sep-04/HS : Copied from 'ns14470.h'.
 *                        Manually changed '_IO14470_INCLUDED' to  '_IO14451_INCLUDED'.
 */
/*========================== Local macro definitions ========================*/

#ifdef __IAR_SYSTEMS_ICC__
	#define MODEL               1
	#define __far
#else
	#define MODEL               4
#endif

/*========================== USER DEFINED CONSTANTS =========================*/

#define MAX_DOG_TIME        0xFF

/*======================= Start of automatic generated code =================*/

/*
 * This file is generated from Meta file "Output\SC14470.meta"
 * With version number: April 15, 2004 v0.45
 * On 20/4/2004 16:16:50
 */




#define NMI_INT             (MODEL*01)  /* Non maskable interrupt from DIP <VNMI> and Watchdog timer */
#define SVC_TRAP            (MODEL*05)  /* Supervisor Call Trap */
#define DVZ_TRAP            (MODEL*06)  /* Divide by zero Trap */
#define FLG_TRAP            (MODEL*07)  /* Flag Trap */
#define BPT_TRAP            (MODEL*08)  /* Breakpoint Trap */
#define TRC_TRAP            (MODEL*09)  /* Trace Trap */
#define UND_TRAP            (MODEL*10)  /* Undefined Instruction Trap */
#define IAD_TRAP            (MODEL*12)  /* Illegal address Trap */
#define DBG_TRAP            (MODEL*14)  /* Debug Trap */
#define ISE_INT             (MODEL*15)  /* In System Emulator Interrupt caused by ISE pin or SDI */
#define ACCESS_INT          (MODEL*16)  /* ACCESS bus interrupt */
#define KEYB_INT            (MODEL*17)  /* Keyboard Interrupt */
#define DMA1_INT            (MODEL*18)  /* DMA1_INT interrupt (if DINT1 =1) */
#define USB_INT             (MODEL*19)  /* USB Interrupt */
#define UART_RI_INT         (MODEL*20)  /* UART RI or DMA2_INT interrupt */
#define UART_TI_INT         (MODEL*21)  /* UART TI or DMA3_INT Interrupt */
#define ADC_INT             (MODEL*22)  /* ADC Interrupt */
#define SW_INT              (MODEL*23)  /* Software interrupt. No hardware source as input */
#define TIM1_INT            (MODEL*24)  /* Timer 1 interrupt */
#define CLK100_INT          (MODEL*25)  /* CLK100 interrupt (8 ms) */
#define DIP_INT             (MODEL*26)  /* DIP Interrupt */
#define DSP_INT             (MODEL*27)  /* GenDSP Interrupt */




/* #define -                                       (0x000000)   */
#define SHARED_RAM_START                        (0x008000)  /* Shared RAM (k bytes) */
#define SHARED_RAM_END                          (0x009FFF)  /* Shared RAM (k bytes) */
/* #define -                                       (0x00A000)  Free */
#define SHARED_ROM_START                        (0x00B000)  /* Shared ROM (k bytes) */
#define SHARED_ROM_END                          (0x00BFFF)  /* Shared ROM (k bytes) */
/* #define -                                       (0x00C000)  Free */
#define PROGRAM_FLASH1_START                    (0x080000)  /* Program FLASH/ROM (320kbit for ROM, 512k FLASH) */
#define PROGRAM_FLASH1_END                      (0x08FFFF)  /* Program FLASH/ROM (320kbit for ROM, 512k FLASH) */
/* #define -                                       (0x090000)  Free */
#define DIP_RAM_START                           (0xFFD000)  /* DIP Sequencer RAM (512 bytes) */
#define DIP_RAM_END                             (0xFFD1FF)  /* DIP Sequencer RAM (512 bytes) */
#define DIP_RAM_2_START                         (0xFFD200)  /* Sequencer RAM (512 bytes) to be addressed with new <JMPF>,<BR_B1> DiP commands */
#define DIP_RAM_2_END                           (0xFFD3FF)  /* Sequencer RAM (512 bytes) to be addressed with new <JMPF>,<BR_B1> DiP commands */
#define TEST_ENV_REG                            (0xFFE000)  /* CR16C boot mode control register */
#define TEST_CTRL_REG                           (0xFFE002)  /* Test control register */
#define TEST_CTRL2_REG                          (0xFFE004)  /* Test control register 2 */
#define BANDGAP_REG                             (0xFFE010)  /* Bandgap register */
#define POWER_CTRL_REG                          (0xFFE012)  /* Power management control register */
#define POWER_CHARGE_REG                        (0xFFE014)  /* Power charge control register */
#define POWER_STATUS_REG                        (0xFFE016)  /* Power status register */
#define POWER_SOC_HIGH_REG                      (0xFFE018)  /* Power state of charge counter (high) */
#define POWER_SOC_LOW_REG                       (0xFFE01A)  /* Power state of charge counter (low) */
#define GPIO_DATA_REG                           (0xFFE020)  /* GPI0 Data input /out register */
#define GPIO_SET_DATA_REG                       (0xFFE022)  /* GPI0 Set port pins register */
#define GPIO_RESET_DATA_REG                     (0xFFE024)  /* GPI0 Reset port pins register */
#define GPIO_DIR_REG                            (0xFFE026)  /* GPI0 Direction register */
#define GPIO_MODE_REG                           (0xFFE028)  /* GPI0 Mode register */
#define GPIO_PUPD_REG                           (0xFFE02A)  /* GPI0 Pull-up pull-down register */
#define GPIO_INT_EN_REG                         (0xFFE02C)  /* GPI0 pin interrupt enable register */
#define GPIO_DEBOUNCE_REG                       (0xFFE02E)  /* GPI0 Keyboard debounce filter register */
#define GPI_DATA_REG                            (0xFFE030)  /* GPI Data input register */
#define GPI_MODE_REG                            (0xFFE032)  /* GPI Mode register */
#define GPI_PUPD_REG                            (0xFFE034)  /* GPI Pull-up pull-down register */
#define GPI_INT_EN_REG                          (0xFFE036)  /* GPI pin interrupt enable register */
#define GPI_ADC_PROT_REG                        (0xFFE038)  /* GPI ADC protection enable register */
#define UART_CTRL_REG                           (0xFFE060)  /* UART control register */
#define UART_RX_TX_REG                          (0xFFE062)  /* UART data transmit/receive register */
#define UART_CLEAR_TX_INT_REG                   (0xFFE064)  /* UART clear transmit interrupt */
#define UART_CLEAR_RX_INT_REG                   (0xFFE066)  /* UART clear receive interrupt */
#define UART_ERROR_REG                          (0xFFE068)  /* UART Parity error register */
#define ACCESS_IN_OUT_REG                       (0xFFE080)  /* ACCESS bus receive/transmit register */
#define ACCESS_CTRL_REG                         (0xFFE082)  /* ACCESS bus Control register */
#define ACCESS_CLEAR_INT_REG                    (0xFFE084)  /* Clear ACCESS bus interrupt */
#define ADC_CTRL_REG                            (0xFFE0B0)  /* ADC control register */
#define ADC_CTRL1_REG                           (0xFFE0B2)  /* ADC control register 1 */
#define ADC_CLEAR_INT_REG                       (0xFFE0B4)  /* Clears ADC interrupt if set in ADC_CTRL_REG */
#define ADC_REG                                 (0xFFE0B6)  /* ADC value or 10 bits DAC in test mode */
#define TIMER_CTRL_REG                          (0xFFE0C0)  /* Timers 1,2,3,4 control registers */
#define T1_RELOAD_M_REG                         (0xFFE0C2)  /* 2 x 16 bits reload value for Timer1 */
#define T1_RELOAD_N_REG                         (0xFFE0C4)  /* 2 x 16 bits reload value for Timer1 */
#define T2_DUTY_REG                             (0xFFE0C6)  /* Timer2 duty cycle */
#define T2_PRSC_REG                             (0xFFE0C8)  /* Timer2 frequency prescaler */
#define T3_DUTY_REG                             (0xFFE0CA)  /* Timer3 duty cycle */
#define T3_PRSC_REG                             (0xFFE0CC)  /* Timer3 frequency prescaler */
#define T4_DUTY_REG                             (0xFFE0CE)  /* Timer4 duty cycle */
#define T4_PRSC_REG                             (0xFFE0D0)  /* Timer4 frequency prescaler */
#define WATCHDOG_REG                            (0xFFE0E0)  /* Watchdog preset value. */
#define CLK_DIV_REG                             (0xFFE102)  /* CR16 main clock divider */
#define SET_FREEZE_REG                          (0xFFE104)  /* Freeze watchdog, timer1 and DIP during debugging */
#define RESET_FREEZE_REG                        (0xFFE106)  /* Release watchdog, timer1 and DIP during debugging after setting in freeze mode */
#define DEBUG_REG                               (0xFFE108)  /* DEBUG_REG for boot program control and debug control */
#define ACS0_CTRL_REG                           (0xFFE110)  /* (V0.2) ACS0 control register */
#define ACS1_CTRL_REG                           (0xFFE112)  /* (V0.2) ACS1 control register */
#define ACS2_CTRL_REG                           (0xFFE114)  /* (V0.2) ACS2 control register */
#define ACS0_LOW_REG                            (0xFFE116)  /* (V0.2) Lower address boundary for auxiliary chip select (ACS0) */
#define ACS0_HIGH_REG                           (0xFFE118)  /* (V0.2) Upper address boundary for auxiliary chip select (ACS0) */
#define ACS1_LOW_REG                            (0xFFE11A)  /* (V0.2) Lower address boundary for auxiliary chip select (ACS1) */
#define ACS1_HIGH_REG                           (0xFFE11C)  /* (V0.2) Upper address boundary for auxiliary chip select (ACS1) */
#define ACS2_LOW_REG                            (0xFFE11E)  /* (V0.2) Lower address boundary for auxiliary chip select (ACS2) */
#define ACS2_HIGH_REG                           (0xFFE120)  /* (V0.2) Upper address boundary for auxiliary chip select (ACS2) */
#define ACS3_CTRL_REG                           (0xFFE122)  /* On-chip FLASH control register */
#define MEM_CONFIG_REG                          (0xFFE124)  /* Memory configuration information (FLASH/ROM) */
#define FLASH_CTRL_REG                          (0xFFE130)  /* Flash control register */
#define FLASH_PTNVH1_REG                        (0xFFE132)  /* Flash NVSTR hold time (mass erase) */
#define FLASH_PTPROG_REG                        (0xFFE134)  /* Flash program time */
#define FLASH_PTERASE_REG                       (0xFFE136)  /* Flash erase time (page) */
#define FLASH_PTME_REG                          (0xFFE138)  /* Flash erase time (mass) */
#define DMA0_A_STARTL_REG                       (0xFFE180)  /* Start address Low A of DMA channel 0 */
#define DMA0_A_STARTH_REG                       (0xFFE182)  /* Start address Low A of DMA channel 0 */
#define DMA0_A_IDX_REG                          (0xFFE184)  /* DMA Receive index A of channel 0 */
#define DMA0_B_STARTL_REG                       (0xFFE186)  /* Start address Low B of DMA channel 0 */
#define DMA0_B_STARTH_REG                       (0xFFE188)  /* Start address High B of DMA channel 0 */
#define DMA0_B_IDX_REG                          (0xFFE18A)  /* DMA Receive B index channel 0 */
#define DMA0_INT_REG                            (0xFFE18C)  /* DMA receive interrupt register channel 0 */
#define DMA0_LEN_REG                            (0xFFE18E)  /* DMA receive length register channel 0 */
#define DMA0_CTRL_REG                           (0xFFE190)  /* Control register for the DMA channel 0 */
#define DMA1_A_STARTL_REG                       (0xFFE1A0)  /* Start address Low A of DMA channel 1 */
#define DMA1_A_STARTH_REG                       (0xFFE1A2)  /* Start address High A of DMA channel 1 */
#define DMA1_A_IDX_REG                          (0xFFE1A4)  /* DMA Receive index A of channel 1 */
#define DMA1_B_STARTL_REG                       (0xFFE1A6)  /* Start address Low B of DMA channel 1 */
#define DMA1_B_STARTH_REG                       (0xFFE1A8)  /* Start address High B of DMA channel 1 */
#define DMA1_B_IDX_REG                          (0xFFE1AA)  /* DMA Receive index B channel 1 */
#define DMA1_INT_REG                            (0xFFE1AC)  /* DMA receive interrupt register channel 1 */
#define DMA1_LEN_REG                            (0xFFE1AE)  /* DMA receive length register channel 1 */
#define DMA1_CTRL_REG                           (0xFFE1B0)  /* Control register for the DMA channel 1 */
#define DMA2_A_STARTL_REG                       (0xFFE1C0)  /* Start address Low A of DMA channel 2 */
#define DMA2_A_STARTH_REG                       (0xFFE1C2)  /* Start address High A of DMA channel 2 */
#define DMA2_A_IDX_REG                          (0xFFE1C4)  /* DMA Receive index A of channel 2 */
#define DMA2_B_STARTL_REG                       (0xFFE1C6)  /* Start address Low B of DMA channel 2 */
#define DMA2_B_STARTH_REG                       (0xFFE1C8)  /* Start address High B of DMA channel 2 */
#define DMA2_B_IDX_REG                          (0xFFE1CA)  /* DMA Receive index B channel 2 */
#define DMA2_INT_REG                            (0xFFE1CC)  /* DMA receive interrupt register channel 2 */
#define DMA2_LEN_REG                            (0xFFE1CE)  /* DMA receive length register channel 2 */
#define DMA2_CTRL_REG                           (0xFFE1D0)  /* Control register for the DMA channel 2 */
#define DMA3_A_STARTL_REG                       (0xFFE1E0)  /* Start address Low A of DMA channel 3 */
#define DMA3_A_STARTH_REG                       (0xFFE1E2)  /* Start address High A of DMA channel 3 */
#define DMA3_A_IDX_REG                          (0xFFE1E4)  /* DMA Receive index A of channel 3 */
#define DMA3_B_STARTL_REG                       (0xFFE1E6)  /* Start address Low B of DMA channel 3 */
#define DMA3_B_STARTH_REG                       (0xFFE1E8)  /* Start address High B of DMA channel 3 */
#define DMA3_B_IDX_REG                          (0xFFE1EA)  /* DMA Receive index B channel 3 */
#define DMA3_INT_REG                            (0xFFE1EC)  /* DMA receive interrupt register channel 3 */
#define DMA3_LEN_REG                            (0xFFE1EE)  /* DMA receive length register channel 3 */
#define DMA3_CTRL_REG                           (0xFFE1F0)  /* Control register for the DMA channel 3 */
#define SET_INT_PENDING_REG                     (0xFFE200)  /* Set interrupt pending register */
#define RESET_INT_PENDING_REG                   (0xFFE202)  /* Reset interrupt pending register */
#define INT0_PRIORITY_REG                       (0xFFE204)  /* Interrupt priority register 0 */
#define INT1_PRIORITY_REG                       (0xFFE206)  /* Interrupt priority register 1 */
#define INT2_PRIORITY_REG                       (0xFFE208)  /* Interrupt priority register 2 */
#define PC_START_REG                            (0xFFE20A)  /* CR16 startup address */
#define CODEC_MIC_REG                           (0xFFE220)  /* Codec microphone control register */
#define CODEC_LSR_REG                           (0xFFE222)  /* Codec loudspeaker control register */
#define CODEC_VREF_REG                          (0xFFE224)  /* Codec vref control register */
#define CODEC_ADDA_REG                          (0xFFE228)  /* Codec ad/da control register */
#define CODEC_OFFSET1_REG                       (0xFFE22A)  /* Codec offset error and compensation register */
#define CODEC_TEST_CTRL_REG                     (0xFFE22C)  /* Codec test control register codec */
#define CODEC_OFFSET2_REG                       (0xFFE22E)  /* Codec offset compensation register */
#define DSP_CTRL_REG                            (0xFFE240)  /* GenDSP control register */
#define DSP_STATUS_REG                          (0xFFE242)  /* GenDSP status register */
#define DSP_INT_MASK_REG                        (0xFFE244)  /* GenDSP interrupt mask register */
#define DSP_MAIN_CNT_REG                        (0xFFE246)  /* DSP main counter register */
#define DSP_ADDR_REG                            (0xFFE258)  /* GenDSP Start address register used by JPO instruction */
#define DSP_CTRL2_REG                           (0xFFE25C)  /* GenDSP control register 2 */
#define DSP_SCP_REG                             (0xFFE25E)  /* GenDSP Current SCP RAM address register */
#define DIP_STACK_REG                           (0xFFE300)  /* DIP Stack pointer. (read only). The DIP stack is 4 deep */
#define DIP_PC_REG                              (0xFFE302)  /* DIP program counter */
#define DIP_STATUS_REG                          (0xFFE304)  /* DIP Status register, */
#define DIP_CTRL_REG                            (0xFFE306)  /* DIP Control register1 */
#define DIP_STATUS1_REG                         (0xFFE308)  /* DIP Status register1, */
#define DIP_CTRL1_REG                           (0xFFE30A)  /* DIP Control register, clears DIP_INT if read */
#define DIP_SLOT_NUMBER_REG                     (0xFFE30C)  /* DIP slot number register, returns the current slot number */
#define DIP_CTRL2_REG                           (0xFFE30E)  /* DIP Control register 2 (debug status information) */
#define DIP_USB_PHASE_REG                       (0xFFE310)  /* Phase between SLOTZERO and USB SOF */
#define TIM_CTRL_REG                            (0xFFE320)  /* TIM Control register */
#define CLK_CTRL_REG                            (0xFFE322)  /* Crystal, PLL control register */
#define PLL_DIV_REG                             (0xFFE324)  /* PLL control register */
#define PER_DIV_REG                             (0xFFE326)  /* Peripheral divider register */
#define CODEC_DIV_REG                           (0xFFE328)  /* Codec divider register */
#define FREQ_TRIM_REG                           (0xFFE32A)  /* Xtal frequency trimming register. */
#define BMC_CTRL_REG                            (0xFFE380)  /* BMC control register */
#define BMC_CTRL2_REG                           (0xFFE382)  /* BMC control register 2 */
#define BMC_TX_SFIELDL_REG                      (0xFFE384)  /* BMC Tx S field register Low */
#define BMC_TX_SFIELDH_REG                      (0xFFE386)  /* BMC Tx S field register High */
#define BMC_RX_SFIELDL_REG                      (0xFFE388)  /* BMC Rx S field register Low */
#define BMC_RX_SFIELDH_REG                      (0xFFE38A)  /* BMC Rx S field register High */
#define USB_MCTRL_REG                           (0xFFE400)  /* Main Control Register) */
#define USB_XCVDIAG_REG                         (0xFFE402)  /* Transceiver diagnostic Register (for test purpose only) */
#define USB_TCR_REG                             (0xFFE404)  /* Transceiver configuration Register */
#define USB_UTR_REG                             (0xFFE406)  /* USB test Register (for test purpose only) */
#define USB_FAR_REG                             (0xFFE408)  /* Function Address Register */
#define USB_NFSR_REG                            (0xFFE40A)  /* Node Functional State Register */
#define USB_MAEV_REG                            (0xFFE40C)  /* Main Event Register */
#define USB_MAMSK_REG                           (0xFFE40E)  /* Main Mask Register */
#define USB_ALTEV_REG                           (0xFFE410)  /* Alternate Event Register */
#define USB_ALTMSK_REG                          (0xFFE412)  /* Alternate Mask Register */
#define USB_TXEV_REG                            (0xFFE414)  /* Transmit Event Register */
#define USB_TXMSK_REG                           (0xFFE416)  /* Transmit Mask Register */
#define USB_RXEV_REG                            (0xFFE418)  /* Receive Event Register */
#define USB_RXMSK_REG                           (0xFFE41A)  /* Receive Mask Register */
#define USB_NAKEV_REG                           (0xFFE41C)  /* NAK Event Register */
#define USB_NAKMSK_REG                          (0xFFE41E)  /* NAK Mask Register */
#define USB_FWEV_REG                            (0xFFE420)  /* FIFO Warning Event Register */
#define USB_FWMSK_REG                           (0xFFE422)  /* FIFO Warning Mask Register */
#define USB_FNH_REG                             (0xFFE424)  /* Frame Number High Byte Register */
#define USB_FNL_REG                             (0xFFE426)  /* Frame Number Low Byte Register */
#define USB_RESERVED_28_TO_3C                   (0xFFE428)  /* Reserved for USB */
#define USB_UX20CDR_REG                         (0xFFE43E)  /* Transceiver 2.0 Configuration and Diagnostics Register (for test purpose only) */
#define USB_EPC0_REG                            (0xFFE440)  /* Endpoint Control 0 Register */
#define USB_TXD0_REG                            (0xFFE442)  /* Transmit Data 0 Register */
#define USB_TXS0_REG                            (0xFFE444)  /* Transmit Status 0 Register */
#define USB_TXC0_REG                            (0xFFE446)  /* Transmit command 0 Register */
#define USB_EP0_NAK_REG                         (0xFFE448)  /* EP0 INNAK and OUTNAK Register */
#define USB_RXD0_REG                            (0xFFE44A)  /* Receive Data 0 Register */
#define USB_RXS0_REG                            (0xFFE44C)  /* Receive Status 0 Register */
#define USB_RXC0_REG                            (0xFFE44E)  /* Receive Command 0 Register */
#define USB_EPC1_REG                            (0xFFE450)  /* Endpoint Control Register 1 */
#define USB_TXD1_REG                            (0xFFE452)  /* Transmit Data Register 1 */
#define USB_TXS1_REG                            (0xFFE454)  /* Transmit Status Register 1 */
#define USB_TXC1_REG                            (0xFFE456)  /* Transmit Command Register 1 */
#define USB_EPC2_REG                            (0xFFE458)  /* Endpoint Control Register 2 */
#define USB_RXD1_REG                            (0xFFE45A)  /* Receive Data Register,1 */
#define USB_RXS1_REG                            (0xFFE45C)  /* Receive Status Register 1 */
#define USB_RXC1_REG                            (0xFFE45E)  /* Receive Command Register 1 */
#define USB_EPC3_REG                            (0xFFE460)  /* Endpoint Control Register 3 */
#define USB_TXD2_REG                            (0xFFE462)  /* Transmit Data Register 2 */
#define USB_TXS2_REG                            (0xFFE464)  /* Transmit Status Register 2 */
#define USB_TXC2_REG                            (0xFFE466)  /* Transmit Command Register 2 */
#define USB_EPC4_REG                            (0xFFE468)  /* Endpoint Control Register 4 */
#define USB_RXD2_REG                            (0xFFE46A)  /* Receive Data Register 2 */
#define USB_RXS2_REG                            (0xFFE46C)  /* Receive Status Register 2 */
#define USB_RXC2_REG                            (0xFFE46E)  /* Receive Command Register 2 */
#define USB_EPC5_REG                            (0xFFE470)  /* Endpoint Control Register 5 */
#define USB_TXD3_REG                            (0xFFE472)  /* Transmit Data Register 3 */
#define USB_TXS3_REG                            (0xFFE474)  /* Transmit Status Register 3 */
#define USB_TXC3_REG                            (0xFFE476)  /* Transmit Command Register 3 */
#define USB_EPC6_REG                            (0xFFE478)  /* Endpoint Control Register 6 */
#define USB_RXD3_REG                            (0xFFE47A)  /* Receive Data Register 3 */
#define USB_RXS3_REG                            (0xFFE47C)  /* Receive Status Register 3 */
#define USB_RXC3_REG                            (0xFFE47E)  /* Receive Command Register 3 */
#define USB_EPC7_REG                            (0xFFE480)  /* Endpoint Control 7Register */
#define USB_TXD4_REG                            (0xFFE482)  /* Transmit Data Register 4 */
#define USB_TXS4_REG                            (0xFFE484)  /* Transmit Status Register 4 */
#define USB_TXC4_REG                            (0xFFE486)  /* Transmit command Register 4 */
#define USB_EPC8_REG                            (0xFFE488)  /* Endpoint Control Register 8 */
#define USB_RXD4_REG                            (0xFFE48A)  /* Receive Data Register 4 */
#define USB_RXS4_REG                            (0xFFE48C)  /* Receive Status Register 4 */
#define USB_RXC4_REG                            (0xFFE48E)  /* Receive Command Register 4 */
#define USB_EPC9_REG                            (0xFFE490)  /* Endpoint Control Register 9 */
#define USB_TXD5_REG                            (0xFFE492)  /* Transmit Data Register 5 */
#define USB_TXS5_REG                            (0xFFE494)  /* Transmit Status Register 5 */
#define USB_TXC5_REG                            (0xFFE496)  /* Transmit Command Register 5 */
#define USB_EPC10_REG                           (0xFFE498)  /* Endpoint Control Register 10 */
#define USB_RXD5_REG                            (0xFFE49A)  /* Receive Data Register 5 */
#define USB_RXS5_REG                            (0xFFE49C)  /* Receive Status Register 5 */
#define USB_RXC5_REG                            (0xFFE49E)  /* Receive Command Register 5 */
#define USB_EPC11_REG                           (0xFFE4A0)  /* Endpoint Control Register 11 */
#define USB_TXD6_REG                            (0xFFE4A2)  /* Transmit Data Register 6 */
#define USB_TXS6_REG                            (0xFFE4A4)  /* Transmit Status Register 6 */
#define USB_TXC6_REG                            (0xFFE4A6)  /* Transmit Command Register 6 */
#define USB_EPC12_REG                           (0xFFE4A8)  /* Endpoint Control Register 12 */
#define USB_RXD6_REG                            (0xFFE4AA)  /* Receive Data Register 6 */
#define USB_RXS6_REG                            (0xFFE4AC)  /* Receive Status Register 6 */
#define USB_RXC6_REG                            (0xFFE4AE)  /* Receive Command Register 6 */
#define USB_EPC13_REG                           (0xFFE4B0)  /* Endpoint Control Register 13 */
#define USB_TXD7_REG                            (0xFFE4B2)  /* Transmit Data Register 7 */
#define USB_TXS7_REG                            (0xFFE4B4)  /* Transmit Status Register 7 */
#define USB_TXC7_REG                            (0xFFE4B6)  /* Transmit Command Register 7 */
#define USB_EPC14_REG                           (0xFFE4B8)  /* Endpoint Control Register 14 */
#define USB_RXD7_REG                            (0xFFE4BA)  /* Receive Data Register 7 */
#define USB_RXS7_REG                            (0xFFE4BC)  /* Receive Status Register 7 */
#define USB_RXC7_REG                            (0xFFE4BE)  /* Receive Command Register 7 */
#define USB_EPC15_REG                           (0xFFE4C0)  /* Endpoint Control Register 15 */
#define USB_TXD8_REG                            (0xFFE4C2)  /* Transmit Data Register 8 */
#define USB_TXS8_REG                            (0xFFE4C4)  /* Transmit Status Register 8 */
#define USB_TXC8_REG                            (0xFFE4C6)  /* Transmit Command Register 8 */
#define USB_EPC16_REG                           (0xFFE4C8)  /* Endpoint Control Register 16 */
#define USB_RXD8_REG                            (0xFFE4CA)  /* Receive Data Register 8 */
#define USB_RXS8_REG                            (0xFFE4CC)  /* Receive Status Register 8 */
#define USB_RXC8_REG                            (0xFFE4CE)  /* Receive Command Register 8 */
#define BOOT_ROM_START                          (0xFFF000)  /* Boot ROM (1k) */
#define BOOT_ROM_END                            (0xFFF3FF)  /* Boot ROM (1k) */
/* #define -                                       (0xFFF400)   */
#define VERSION_REG0                            (0xFFFFFA)  /* Version register 0 */
#define VERSION_REG1                            (0xFFFFFB)  /* Version register 1 */
#define VERSION_REG2                            (0xFFFFFC)  /* Version register 2 */
#define VERSION_REG3                            (0xFFFFFD)  /* Version register 3 */
#define VERSION_REG4                            (0xFFFFFE)  /* Version register 4 */
#define VERSION_REG5                            (0xFFFFFF)  /* Version register 5 */




/*====================================================*/
struct __ACCESS_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_EN_ACCESS_BUS                      : 1;
    WORD BITFLD_ACKn                               : 1;
    WORD BITFLD_SCL_VAL                            : 1;
    WORD BITFLD_SDA_VAL                            : 1;
    WORD BITFLD_ACCESS_INT_BIT                     : 1;
    WORD BITFLD_EN_ACCESS_INT                      : 1;
    WORD BITFLD_SCL_OD                             : 1;
    WORD BITFLD_SDA_OD                             : 1;
    WORD BITFLD_SCK_NUM                            : 1;
    WORD BITFLD_SCK_SEL                            : 2;
};

#define EN_ACCESS_BUS                      (0x0001)
#define ACKn                               (0x0002)
#define SCL_VAL                            (0x0004)
#define SDA_VAL                            (0x0008)
#define ACCESS_INT_BIT                     (0x0010)
#define EN_ACCESS_INT                      (0x0020)
#define SCL_OD                             (0x0040)
#define SDA_OD                             (0x0080)
#define SCK_NUM                            (0x0100)
#define SCK_SEL                            (0x0600)


/*====================================================*/
struct __ACS0_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_HRD                                : 1;
    WORD BITFLD_HWR                                : 1;
    WORD BITFLD_SRD                                : 1;
    WORD BITFLD_SWR                                : 1;
    WORD BITFLD_IPST                               : 1;
    WORD BITFLD_LW                                 : 1;
    WORD BITFLD_W                                  : 3;
    WORD BITFLD_PRDY                               : 1;
};

#define HRD                                (0x0001)
#define HWR                                (0x0002)
#define SRD                                (0x0004)
#define SWR                                (0x0008)
#define IPST                               (0x0010)
#define LW                                 (0x0020)
#define W                                  (0x01C0)
#define PRDY                               (0x0200)


/*====================================================*/
struct __ACS1_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_HRD                                : 1;
    WORD BITFLD_HWR                                : 1;
    WORD BITFLD_SRD                                : 1;
    WORD BITFLD_SWR                                : 1;
    WORD BITFLD_IPST                               : 1;
    WORD BITFLD_LW                                 : 1;
    WORD BITFLD_W                                  : 3;
    WORD BITFLD_PRDY                               : 1;
};

#define HRD                                (0x0001)
#define HWR                                (0x0002)
#define SRD                                (0x0004)
#define SWR                                (0x0008)
#define IPST                               (0x0010)
#define LW                                 (0x0020)
#define W                                  (0x01C0)
#define PRDY                               (0x0200)


/*====================================================*/
struct __ACS2_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_HRD                                : 1;
    WORD BITFLD_HWR                                : 1;
    WORD BITFLD_SRD                                : 1;
    WORD BITFLD_SWR                                : 1;
    WORD BITFLD_IPST                               : 1;
    WORD BITFLD_LW                                 : 1;
    WORD BITFLD_W                                  : 3;
    WORD BITFLD_PRDY                               : 1;
};

#define HRD                                (0x0001)
#define HWR                                (0x0002)
#define SRD                                (0x0004)
#define SWR                                (0x0008)
#define IPST                               (0x0010)
#define LW                                 (0x0020)
#define W                                  (0x01C0)
#define PRDY                               (0x0200)


/*====================================================*/
struct __ACS3_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_HRD                                : 1;
    WORD BITFLD_HWR                                : 1;
    WORD BITFLD_SRD                                : 1;
    WORD BITFLD_SWR                                : 1;
    WORD BITFLD_IPST                               : 1;
    WORD BITFLD_LW                                 : 1;
    WORD BITFLD_W                                  : 3;
    WORD BITFLD_PRDY                               : 1;
};

#define HRD                                (0x0001)
#define HWR                                (0x0002)
#define SRD                                (0x0004)
#define SWR                                (0x0008)
#define IPST                               (0x0010)
#define LW                                 (0x0020)
#define W                                  (0x01C0)
#define PRDY                               (0x0200)


/*====================================================*/
struct __ACS0_LOW_REG
/*====================================================*/
{
    WORD BITFLD_ACS0_LOW                           : 12;
};

#define ACS0_LOW                           (0x0FFF)


/*====================================================*/
struct __ACS1_LOW_REG
/*====================================================*/
{
    WORD BITFLD_ACS1_LOW                           : 12;
};

#define ACS1_LOW                           (0x0FFF)


/*====================================================*/
struct __ACS2_LOW_REG
/*====================================================*/
{
    WORD BITFLD_ACS2_LOW                           : 12;
};

#define ACS2_LOW                           (0x0FFF)


/*====================================================*/
struct __ACS0_HIGH_REG
/*====================================================*/
{
    WORD BITFLD_ACS0_HIGH                          : 12;
};

#define ACS0_HIGH                          (0x0FFF)


/*====================================================*/
struct __ACS1_HIGH_REG
/*====================================================*/
{
    WORD BITFLD_ACS1_HIGH                          : 12;
};

#define ACS1_HIGH                          (0x0FFF)


/*====================================================*/
struct __ACS2_HIGH_REG
/*====================================================*/
{
    WORD BITFLD_ACS2_HIGH                          : 12;
};

#define ACS2_HIGH                          (0x0FFF)


/*====================================================*/
struct __ADC_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_ADC_START                          : 1;
    WORD BITFLD_ADC_MODE                           : 2;
    WORD BITFLD_RF_BG_TRIM_EN                      : 1;
    WORD BITFLD_ADC_SEL                            : 4;
    WORD BITFLD_ADC_TEST                           : 4;
    WORD BITFLD_ADC_INT_BIT                        : 1;
    WORD BITFLD_ADC_MINT                           : 1;
    WORD BITFLD_ADC_AUX_SEL                        : 2;
};

#define ADC_START                          (0x0001)
#define ADC_MODE                           (0x0006)
#define RF_BG_TRIM_EN                      (0x0008)
#define ADC_SEL                            (0x00F0)
#define ADC_TEST                           (0x0F00)
#define ADC_INT_BIT                        (0x1000)
#define ADC_MINT                           (0x2000)
#define ADC_AUX_SEL                        (0xC000)


/*====================================================*/
struct __ADC_REG
/*====================================================*/
{
    WORD BITFLD_ADC_DAC                            : 10;
};

#define ADC_DAC                            (0x03FF)


/*====================================================*/
struct __BANDGAP_REG
/*====================================================*/
{
    WORD BITFLD_BANDGAP                            : 4;
};

#define BANDGAP                            (0x000F)


/*====================================================*/
struct __BMC_CTRL_REG
/*====================================================*/
{
    WORD                                           : 4;
    WORD BITFLD_GAUSS_REF                          : 1;
    WORD                                           : 3;
    WORD BITFLD_SIO_PD                             : 1;
    WORD                                           : 4;
    WORD BITFLD_BCNT_INH                           : 1;
};

#define GAUSS_REF                          (0x0010)
#define SIO_PD                             (0x0100)
#define BCNT_INH                           (0x2000)


/*====================================================*/
struct __BMC_CTRL2_REG
/*====================================================*/
{
    WORD BITFLD_DAC_TEST                           : 3;
    WORD BITFLD_RCV_CTL                            : 5;
};

#define DAC_TEST                           (0x0007)
#define RCV_CTL                            (0x00F8)


/*====================================================*/
struct __CLK_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_TESTMODE_SEL                       : 1;
    WORD BITFLD_CP_ON                              : 1;
    WORD BITFLD_XDIV                               : 1;
    WORD BITFLD_PLL_BYPASSn                        : 1;
    WORD BITFLD_VCO_ON                             : 1;
    WORD BITFLD_LPF_SEL                            : 1;
};

#define TESTMODE_SEL                       (0x0001)
#define CP_ON                              (0x0002)
#define XDIV                               (0x0004)
#define PLL_BYPASSn                        (0x0008)
#define VCO_ON                             (0x0010)
#define LPF_SEL                            (0x0020)


/*====================================================*/
struct __CLK_DIV_REG
/*====================================================*/
{
    WORD BITFLD_CLK_DIV                            : 3;
    WORD                                           : 1;
    WORD BITFLD_PTRD                               : 1;
};

#define CLK_DIV                            (0x0007)
#define PTRD                               (0x0010)


/*====================================================*/
struct __CODEC_ADDA_REG
/*====================================================*/
{
    WORD BITFLD_AD_PD                              : 1;
    WORD BITFLD_DA_PD                              : 1;
    WORD BITFLD_DA_DITH_OFF                        : 1;
    WORD BITFLD_AD_DITH_OFF                        : 1;
    WORD BITFLD_REFINT_PD                          : 1;
    WORD                                           : 3;
    WORD BITFLD_ADDA_COFF                          : 1;
    WORD                                           : 1;
    WORD BITFLD_CODEC_AUTO_SYNC                    : 1;
};

#define AD_PD                              (0x0001)
#define DA_PD                              (0x0002)
#define DA_DITH_OFF                        (0x0004)
#define AD_DITH_OFF                        (0x0008)
#define REFINT_PD                          (0x0010)
#define ADDA_COFF                          (0x0100)
#define CODEC_AUTO_SYNC                    (0x0400)


/*====================================================*/
struct __CODEC_DIV_REG
/*====================================================*/
{
    WORD BITFLD_CODEC_DIV                          : 6;
};

#define CODEC_DIV                          (0x003F)


/*====================================================*/
struct __CODEC_LSR_REG
/*====================================================*/
{
    WORD BITFLD_LSR_MODE                           : 2;
    WORD BITFLD_LSR_PD                             : 1;
    WORD BITFLD_LSREN_SE                           : 1;
    WORD BITFLD_LSRATT                             : 3;
};

#define LSR_MODE                           (0x0003)
#define LSR_PD                             (0x0004)
#define LSREN_SE                           (0x0008)
#define LSRATT                             (0x0070)


/*====================================================*/
struct __CODEC_MIC_REG
/*====================================================*/
{
    WORD BITFLD_MIC_MODE                           : 2;
    WORD BITFLD_MIC_PD                             : 1;
    WORD BITFLD_MIC_MUTE                           : 1;
    WORD BITFLD_MIC_GAIN                           : 4;
    WORD BITFLD_MIC_OFFCOM_SG                      : 1;
    WORD BITFLD_MIC_OFFCOM_ON                      : 1;
    WORD BITFLD_DSP_CTRL                           : 1;
};

#define MIC_MODE                           (0x0003)
#define MIC_PD                             (0x0004)
#define MIC_MUTE                           (0x0008)
#define MIC_GAIN                           (0x00F0)
#define MIC_OFFCOM_SG                      (0x0100)
#define MIC_OFFCOM_ON                      (0x0200)
#define DSP_CTRL                           (0x0400)


/*====================================================*/
struct __CODEC_TEST_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_TCR                                : 12;
    WORD BITFLD_COR_ON                             : 1;
    WORD BITFLD_COR_STAT                           : 1;
};

#define TCR                                (0x0FFF)
#define COR_ON                             (0x1000)
#define COR_STAT                           (0x2000)


/*====================================================*/
struct __CODEC_VREF_REG
/*====================================================*/
{
    WORD BITFLD_VREF_PD                            : 1;
    WORD BITFLD_AGND_INIT                          : 1;
    WORD BITFLD_AGND_PD                            : 1;
    WORD BITFLD_VBUF_INIT                          : 1;
    WORD BITFLD_AMP1V5_PD                          : 1;
    WORD BITFLD_VREF_BG_PD                         : 1;
    WORD BITFLD_BIAS_PD                            : 1;
};

#define VREF_PD                            (0x0001)
#define AGND_INIT                          (0x0002)
#define AGND_PD                            (0x0004)
#define VBUF_INIT                          (0x0008)
#define AMP1V5_PD                          (0x0010)
#define VREF_BG_PD                         (0x0020)
#define BIAS_PD                            (0x0040)


/*====================================================*/
struct __DEBUG_REG
/*====================================================*/
{
    WORD BITFLD_CLK100_EDGE                        : 1;
    WORD BITFLD_CLK100_NEG                         : 1;
    WORD BITFLD_CLK100_POS                         : 1;
    WORD BITFLD_CLK100_SRC                         : 1;
    WORD BITFLD_ENV_B01                            : 1;
    WORD BITFLD_READY_MI                           : 2;
    WORD BITFLD_SW_RESET                           : 1;
    WORD BITFLD_MODE0_PD                           : 1;
    WORD BITFLD_EN_BURST                           : 1;
    WORD BITFLD_EN_DMACK                           : 1;
};

#define CLK100_EDGE                        (0x0001)
#define CLK100_NEG                         (0x0002)
#define CLK100_POS                         (0x0004)
#define CLK100_SRC                         (0x0008)
#define ENV_B01                            (0x0010)
#define READY_MI                           (0x0060)
#define SW_RESET                           (0x0080)
#define MODE0_PD                           (0x0100)
#define EN_BURST                           (0x0200)
#define EN_DMACK                           (0x0400)


/*====================================================*/
struct __DIP_PC_REG
/*====================================================*/
{
    WORD BITFLD_DIP_PC                             : 8;
    WORD BITFLD_DIP_BANK                           : 1;
};

#define DIP_PC                             (0x00FF)
#define DIP_BANK                           (0x0100)


/*====================================================*/
struct __DIP_STATUS_REG
/*====================================================*/
{
    WORD BITFLD_DIP_INT_VEC                        : 4;
    WORD BITFLD_S0011_INT                          : 1;
    WORD BITFLD_DIP_BRK_INT                        : 1;
    WORD BITFLD_PRESCALER                          : 1;
    WORD BITFLD_URST                               : 1;
};

#define DIP_INT_VEC                        (0x000F)
#define S0011_INT                          (0x0010)
#define DIP_BRK_INT                        (0x0020)
#define PRESCALER                          (0x0040)
#define URST                               (0x0080)


/*====================================================*/
struct __DIP_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_DIP_INT_VEC                        : 4;
    WORD BITFLD_S0011_INT                          : 1;
    WORD BITFLD_DIP_BRK_INT                        : 1;
    WORD BITFLD_PRESCALER                          : 1;
    WORD BITFLD_URST                               : 1;
};

#define DIP_INT_VEC                        (0x000F)
#define S0011_INT                          (0x0010)
#define DIP_BRK_INT                        (0x0020)
#define PRESCALER                          (0x0040)
#define URST                               (0x0080)


/*====================================================*/
struct __DIP_STATUS1_REG
/*====================================================*/
{
    WORD BITFLD_DIP_VNMI_VEC                       : 4;
};

#define DIP_VNMI_VEC                       (0x000F)


/*====================================================*/
struct __DIP_CTRL1_REG
/*====================================================*/
{
    WORD BITFLD_DIP_VNMI_VEC                       : 4;
};

#define DIP_VNMI_VEC                       (0x000F)


/*====================================================*/
struct __DIP_CTRL2_REG
/*====================================================*/
{
    WORD                                           : 1;
    WORD BITFLD_PRE_ACT                            : 1;
    WORD BITFLD_BRK_PRE_OVR                        : 1;
    WORD                                           : 1;
    WORD BITFLD_S0011_INT                          : 1;
    WORD BITFLD_DIP_BRK                            : 1;
};

#define PRE_ACT                            (0x0002)
#define BRK_PRE_OVR                        (0x0004)
#define S0011_INT                          (0x0010)
#define DIP_BRK                            (0x0020)


/*====================================================*/
struct __DIP_SLOT_NUMBER_REG
/*====================================================*/
{
    WORD BITFLD_SLOT_CNTER                         : 5;
};

#define SLOT_CNTER                         (0x001F)


/*====================================================*/
struct __DIP_USB_PHASE_REG
/*====================================================*/
{
    WORD BITFLD_DIP_USB_PHASE                      : 13;
};

#define DIP_USB_PHASE                      (0x1FFF)


/*====================================================*/
struct __DSP_ADDR_REG
/*====================================================*/
{
    WORD BITFLD_DSP_ADDR                           : 13;
};

#define DSP_ADDR                           (0x1FFF)


/*====================================================*/
struct __DSP_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_AGC_PD                             : 1;
    WORD BITFLD_COD_PD                             : 1;
    WORD                                           : 1;
    WORD BITFLD_GDSP_PD                            : 1;
};

#define AGC_PD                             (0x0001)
#define COD_PD                             (0x0002)
#define GDSP_PD                            (0x0008)


/*====================================================*/
struct __DSP_CTRL2_REG
/*====================================================*/
{
    WORD BITFLD_CODEC_AD_FORM                      : 1;
};

#define CODEC_AD_FORM                      (0x0001)


/*====================================================*/
struct __DSP_SCP_REG
/*====================================================*/
{
    WORD BITFLD_DSP_SCP_PC                         : 13;
};

#define DSP_SCP_PC                         (0x1FFF)


/*====================================================*/
struct __DSP_STATUS_REG
/*====================================================*/
{
    WORD BITFLD_VECTOR                             : 13;
    WORD                                           : 2;
    WORD BITFLD_OVERFLOW                           : 1;
};

#define VECTOR                             (0x1FFF)
#define OVERFLOW                           (0x8000)


/*====================================================*/
struct __DSP_INT_MASK_REG
/*====================================================*/
{
    WORD BITFLD_M_VECTOR                           : 13;
    WORD                                           : 2;
    WORD BITFLD_M_OVERFLOW                         : 1;
};

#define M_VECTOR                           (0x1FFF)
#define M_OVERFLOW                         (0x8000)


/*====================================================*/
struct __DMA0_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_DMA_ON                             : 1;
    WORD BITFLD_BW                                 : 1;
    WORD BITFLD_DIR                                : 1;
    WORD BITFLD_IND                                : 1;
    WORD BITFLD_DINT_MODE                          : 1;
    WORD BITFLD_DREQ_MODE                          : 1;
    WORD BITFLD_BINC                               : 2;
    WORD BITFLD_AINC                               : 2;
    WORD BITFLD_CIRCULAR                           : 1;
    WORD BITFLD_DREQ_LEVEL                         : 1;
    WORD BITFLD_DMA_PRIO                           : 2;
};

#define DMA_ON                             (0x0001)
#define BW                                 (0x0002)
#define DIR                                (0x0004)
#define IND                                (0x0008)
#define DINT_MODE                          (0x0010)
#define DREQ_MODE                          (0x0020)
#define BINC                               (0x00C0)
#define AINC                               (0x0300)
#define CIRCULAR                           (0x0400)
#define DREQ_LEVEL                         (0x0800)
#define DMA_PRIO                           (0x3000)


/*====================================================*/
struct __DMA1_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_DMA_ON                             : 1;
    WORD BITFLD_BW                                 : 1;
    WORD BITFLD_DIR                                : 1;
    WORD BITFLD_IND                                : 1;
    WORD BITFLD_DINT_MODE                          : 1;
    WORD BITFLD_DREQ_MODE                          : 1;
    WORD BITFLD_BINC                               : 2;
    WORD BITFLD_AINC                               : 2;
    WORD BITFLD_CIRCULAR                           : 1;
    WORD BITFLD_DREQ_LEVEL                         : 1;
    WORD BITFLD_DMA_PRIO                           : 2;
};

#define DMA_ON                             (0x0001)
#define BW                                 (0x0002)
#define DIR                                (0x0004)
#define IND                                (0x0008)
#define DINT_MODE                          (0x0010)
#define DREQ_MODE                          (0x0020)
#define BINC                               (0x00C0)
#define AINC                               (0x0300)
#define CIRCULAR                           (0x0400)
#define DREQ_LEVEL                         (0x0800)
#define DMA_PRIO                           (0x3000)


/*====================================================*/
struct __DMA2_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_DMA_ON                             : 1;
    WORD BITFLD_BW                                 : 1;
    WORD BITFLD_DIR                                : 1;
    WORD BITFLD_IND                                : 1;
    WORD BITFLD_DINT_MODE                          : 1;
    WORD BITFLD_DREQ_MODE                          : 1;
    WORD BITFLD_BINC                               : 2;
    WORD BITFLD_AINC                               : 2;
    WORD BITFLD_CIRCULAR                           : 1;
    WORD BITFLD_DREQ_LEVEL                         : 1;
    WORD BITFLD_DMA_PRIO                           : 2;
};

#define DMA_ON                             (0x0001)
#define BW                                 (0x0002)
#define DIR                                (0x0004)
#define IND                                (0x0008)
#define DINT_MODE                          (0x0010)
#define DREQ_MODE                          (0x0020)
#define BINC                               (0x00C0)
#define AINC                               (0x0300)
#define CIRCULAR                           (0x0400)
#define DREQ_LEVEL                         (0x0800)
#define DMA_PRIO                           (0x3000)


/*====================================================*/
struct __DMA3_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_DMA_ON                             : 1;
    WORD BITFLD_BW                                 : 1;
    WORD BITFLD_DIR                                : 1;
    WORD BITFLD_IND                                : 1;
    WORD BITFLD_DINT_MODE                          : 1;
    WORD BITFLD_DREQ_MODE                          : 1;
    WORD BITFLD_BINC                               : 2;
    WORD BITFLD_AINC                               : 2;
    WORD BITFLD_CIRCULAR                           : 1;
    WORD BITFLD_DREQ_LEVEL                         : 1;
    WORD BITFLD_DMA_PRIO                           : 2;
};

#define DMA_ON                             (0x0001)
#define BW                                 (0x0002)
#define DIR                                (0x0004)
#define IND                                (0x0008)
#define DINT_MODE                          (0x0010)
#define DREQ_MODE                          (0x0020)
#define BINC                               (0x00C0)
#define AINC                               (0x0300)
#define CIRCULAR                           (0x0400)
#define DREQ_LEVEL                         (0x0800)
#define DMA_PRIO                           (0x3000)


/*====================================================*/
struct __FLASH_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_PROG_MODE                          : 2;
    WORD BITFLD_FLASH_SEL2                         : 1;
    WORD BITFLD_FLASH_SEL1                         : 1;
    WORD BITFLD_PROG_WRS                           : 1;
    WORD BITFLD_PROG_ERS                           : 1;
    WORD BITFLD_PROG_INFO_SEL2                     : 1;
    WORD BITFLD_PROG_INFO_SEL1                     : 1;
    WORD BITFLD_PROG_RMIN                          : 1;
    WORD BITFLD_FLASH_WPROT                        : 1;
    WORD BITFLD_FLASH_RPROT                        : 1;
};

#define PROG_MODE                          (0x0003)
#define FLASH_SEL2                         (0x0004)
#define FLASH_SEL1                         (0x0008)
#define PROG_WRS                           (0x0010)
#define PROG_ERS                           (0x0020)
#define PROG_INFO_SEL2                     (0x0040)
#define PROG_INFO_SEL1                     (0x0080)
#define PROG_RMIN                          (0x0100)
#define FLASH_WPROT                        (0x0200)
#define FLASH_RPROT                        (0x0400)


/*====================================================*/
struct __FREQ_TRIM_REG
/*====================================================*/
{
    WORD BITFLD_FINE_ADJ                           : 5;
    WORD BITFLD_COARSE_ADJ                         : 3;
    WORD BITFLD_CL_SEL                             : 1;
    WORD BITFLD_OSC_OK                             : 1;
};

#define FINE_ADJ                           (0x001F)
#define COARSE_ADJ                         (0x00E0)
#define CL_SEL                             (0x0100)
#define OSC_OK                             (0x0200)


/*====================================================*/
struct __GPIO_MODE_REG
/*====================================================*/
{
    WORD BITFLD_GPIO_0_MODE                        : 1;
    WORD BITFLD_GPIO_2_MODE                        : 1;
    WORD BITFLD_GPIO_15O_MODE                      : 1;
    WORD BITFLD_GPIO_5_MODE                        : 1;
    WORD BITFLD_GPIO_6_MODE                        : 2;
    WORD BITFLD_GPIO_7_MODE                        : 2;
    WORD BITFLD_GPIO_8_MODE                        : 2;
    WORD BITFLD_GPIO_9_MODE                        : 2;
    WORD BITFLD_GPIO_1312_MODE                     : 1;
    WORD BITFLD_GPIO_14_MODE                       : 1;
    WORD BITFLD_GPIO_15_MODE                       : 1;
};

#define GPIO_0_MODE                        (0x0001)
#define GPIO_2_MODE                        (0x0002)
#define GPIO_15O_MODE                      (0x0004)
#define GPIO_5_MODE                        (0x0008)
#define GPIO_6_MODE                        (0x0030)
#define GPIO_7_MODE                        (0x00C0)
#define GPIO_8_MODE                        (0x0300)
#define GPIO_9_MODE                        (0x0C00)
#define GPIO_1312_MODE                     (0x1000)
#define GPIO_14_MODE                       (0x2000)
#define GPIO_15_MODE                       (0x4000)


/*====================================================*/
struct __GPIO_DEBOUNCE_REG
/*====================================================*/
{
    WORD BITFLD_BOUNCE_2_0                         : 3;
};

#define BOUNCE_2_0                         (0x0007)


/*====================================================*/
struct __GPI_ADC_PROT_REG
/*====================================================*/
{
    WORD BITFLD_GPI_ADC_PROT                       : 14;
};

#define GPI_ADC_PROT                       (0x3FFF)


/*====================================================*/
struct __INT0_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_TIM1_INT_PRIO                      : 3;
    WORD                                           : 1;
    WORD BITFLD_CLK100_INT_PRIO                    : 3;
    WORD                                           : 1;
    WORD BITFLD_DIP_INT_PRIO                       : 3;
    WORD                                           : 1;
    WORD BITFLD_DSP_INT_PRIO                       : 3;
};

#define TIM1_INT_PRIO                      (0x0007)
#define CLK100_INT_PRIO                    (0x0070)
#define DIP_INT_PRIO                       (0x0700)
#define DSP_INT_PRIO                       (0x7000)


/*====================================================*/
struct __INT1_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_UART_RI_INT_PRIO                   : 3;
    WORD                                           : 1;
    WORD BITFLD_UART_TI_INT_PRIO                   : 3;
    WORD                                           : 1;
    WORD BITFLD_ADC_INT_PRIO                       : 3;
    WORD                                           : 1;
    WORD BITFLD_SW_INT_PRIO                        : 3;
};

#define UART_RI_INT_PRIO                   (0x0007)
#define UART_TI_INT_PRIO                   (0x0070)
#define ADC_INT_PRIO                       (0x0700)
#define SW_INT_PRIO                        (0x7000)


/*====================================================*/
struct __INT2_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_ACCESS_INT_PRIO                    : 3;
    WORD                                           : 1;
    WORD BITFLD_KEYB_INT_PRIO                      : 3;
    WORD                                           : 1;
    WORD BITFLD_DMA1_INT_PRIO                      : 3;
    WORD                                           : 1;
    WORD BITFLD_USB_INT_PRIO                       : 3;
};

#define ACCESS_INT_PRIO                    (0x0007)
#define KEYB_INT_PRIO                      (0x0070)
#define DMA1_INT_PRIO                      (0x0700)
#define USB_INT_PRIO                       (0x7000)


/*====================================================*/
struct __MEM_CONFIG_REG
/*====================================================*/
{
    WORD BITFLD_TOTAL_FLASH_SIZE                   : 4;
    WORD                                           : 1;
    WORD BITFLD_EXT_MEMORY                         : 1;
    WORD BITFLD_INT_ROM_SIZE                       : 4;
    WORD BITFLD_AD0_PD                             : 1;
};

#define TOTAL_FLASH_SIZE                   (0x000F)
#define EXT_MEMORY                         (0x0020)
#define INT_ROM_SIZE                       (0x03C0)
#define AD0_PD                             (0x0400)


/*====================================================*/
struct __PC_START_REG
/*====================================================*/
{
    WORD BITFLD_PC_START                           : 12;
};

#define PC_START                           (0x0FFF)


/*====================================================*/
struct __PER_DIV_REG
/*====================================================*/
{
    WORD BITFLD_PER_DIV                            : 6;
    WORD                                           : 1;
    WORD BITFLD_PER_CLK_SEL                        : 1;
};

#define PER_DIV                            (0x003F)
#define PER_CLK_SEL                        (0x0080)


/*====================================================*/
struct __PLL_DIV_REG
/*====================================================*/
{
    WORD BITFLD_XD                                 : 7;
    WORD BITFLD_DIV2                               : 1;
    WORD BITFLD_DIV1                               : 1;
    WORD BITFLD_VD                                 : 4;
    WORD BITFLD_DIV4                               : 1;
    WORD BITFLD_DIV3                               : 1;
};

#define XD                                 (0x007F)
#define DIV2                               (0x0080)
#define DIV1                               (0x0100)
#define VD                                 (0x1E00)
#define DIV4                               (0x2000)
#define DIV3                               (0x4000)


/*====================================================*/
struct __POWER_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_REG_ON                             : 1;
    WORD BITFLD_LDO_IO_ON                          : 1;
    WORD BITFLD_LDO_XTAL_ON                        : 1;
    WORD BITFLD_XTAL_SUPPLY                        : 1;
    WORD BITFLD_LDO_IO_VOLT                        : 2;
    WORD BITFLD_SOC_ON                             : 1;
    WORD BITFLD_SOC_CAL                            : 1;
    WORD BITFLD_DC_VOUT                            : 2;
    WORD BITFLD_DC_CUR                             : 2;
    WORD BITFLD_DC_ON                              : 1;
    WORD BITFLD_DC_MODE                            : 1;
    WORD BITFLD_DC_CLK_SEL                         : 2;
};

#define REG_ON                             (0x0001)
#define LDO_IO_ON                          (0x0002)
#define LDO_XTAL_ON                        (0x0004)
#define XTAL_SUPPLY                        (0x0008)
#define LDO_IO_VOLT                        (0x0030)
#define SOC_ON                             (0x0040)
#define SOC_CAL                            (0x0080)
#define DC_VOUT                            (0x0300)
#define DC_CUR                             (0x0C00)
#define DC_ON                              (0x1000)
#define DC_MODE                            (0x2000)
#define DC_CLK_SEL                         (0xC000)


/*====================================================*/
struct __POWER_CHARGE_REG
/*====================================================*/
{
    WORD BITFLD_CHARGER_ON                         : 1;
    WORD BITFLD_LDO_SMALL_ON                       : 1;
    WORD BITFLD_LDO_SUSP_CUR                       : 2;
    WORD BITFLD_CHARGE_VOLT                        : 4;
    WORD BITFLD_CHARGE_CUR                         : 3;
};

#define CHARGER_ON                         (0x0001)
#define LDO_SMALL_ON                       (0x0002)
#define LDO_SUSP_CUR                       (0x000C)
#define CHARGE_VOLT                        (0x00F0)
#define CHARGE_CUR                         (0x0700)


/*====================================================*/
struct __POWER_STATUS_REG
/*====================================================*/
{
    WORD BITFLD_NEW_BAT                            : 1;
    WORD BITFLD_GPI_WAKEUP                         : 1;
    WORD BITFLD_GPIO_WAKEUP                        : 1;
    WORD BITFLD_VBUS_OK                            : 1;
    WORD BITFLD_AVD2_OK                            : 1;
    WORD BITFLD_AVD_XTAL_OK                        : 1;
    WORD BITFLD_VDDIO_OK                           : 1;
    WORD BITFLD_VDD_USB_OK                         : 1;
    WORD BITFLD_I_LIMIT                            : 1;
    WORD BITFLD_V_LIMIT                            : 1;
};

#define NEW_BAT                            (0x0001)
#define GPI_WAKEUP                         (0x0002)
#define GPIO_WAKEUP                        (0x0004)
#define VBUS_OK                            (0x0008)
#define AVD2_OK                            (0x0010)
#define AVD_XTAL_OK                        (0x0020)
#define VDDIO_OK                           (0x0040)
#define VDD_USB_OK                         (0x0080)
#define I_LIMIT                            (0x0100)
#define V_LIMIT                            (0x0200)


/*====================================================*/
struct __RESET_FREEZE_REG
/*====================================================*/
{
    WORD BITFLD_FRZ_DIP                            : 1;
    WORD BITFLD_FRZ_USB                            : 1;
    WORD BITFLD_FRZ_TIM1                           : 1;
    WORD BITFLD_FRZ_WDOG                           : 1;
    WORD BITFLD_FRZ_DMA0                           : 1;
    WORD BITFLD_FRZ_DMA1                           : 1;
    WORD BITFLD_FRZ_DMA2                           : 1;
    WORD BITFLD_FRZ_DMA3                           : 1;
};

#define FRZ_DIP                            (0x0001)
#define FRZ_USB                            (0x0002)
#define FRZ_TIM1                           (0x0004)
#define FRZ_WDOG                           (0x0008)
#define FRZ_DMA0                           (0x0010)
#define FRZ_DMA1                           (0x0020)
#define FRZ_DMA2                           (0x0040)
#define FRZ_DMA3                           (0x0080)

#define ACCESS_INT_PEND                    (0x0001)
#define KEYB_INT_PEND                      (0x0002)
#define DMA1_INT_PEND                      (0x0004)
#define USB_INT_PEND                       (0x0008)
#define UART_RI_INT_PEND                   (0x0010)
#define UART_TI_INT_PEND                   (0x0020)
#define ADC_INT_PEND                       (0x0040)
#define SW_INT_PEND                        (0x0080)
#define TIM1_INT_PEND                      (0x0100)
#define CLK100_INT_PEND                    (0x0200)
#define DIP_INT_PEND                       (0x0400)
#define DSP_INT_PEND                       (0x0800)


/*====================================================*/
struct __SET_FREEZE_REG
/*====================================================*/
{
    WORD BITFLD_FRZ_DIP                            : 1;
    WORD BITFLD_FRZ_USB                            : 1;
    WORD BITFLD_FRZ_TIM1                           : 1;
    WORD BITFLD_FRZ_WDOG                           : 1;
    WORD BITFLD_FRZ_DMA0                           : 1;
    WORD BITFLD_FRZ_DMA1                           : 1;
    WORD BITFLD_FRZ_DMA2                           : 1;
    WORD BITFLD_FRZ_DMA3                           : 1;
};

#define FRZ_DIP                            (0x0001)
#define FRZ_USB                            (0x0002)
#define FRZ_TIM1                           (0x0004)
#define FRZ_WDOG                           (0x0008)
#define FRZ_DMA0                           (0x0010)
#define FRZ_DMA1                           (0x0020)
#define FRZ_DMA2                           (0x0040)
#define FRZ_DMA3                           (0x0080)

#define ACCESS_INT_PEND                    (0x0001)
#define KEYB_INT_PEND                      (0x0002)
#define DMA1_INT_PEND                      (0x0004)
#define USB_INT_PEND                       (0x0008)
#define UART_RI_INT_PEND                   (0x0010)
#define UART_TI_INT_PEND                   (0x0020)
#define ADC_INT_PEND                       (0x0040)
#define SW_INT_PEND                        (0x0080)
#define TIM1_INT_PEND                      (0x0100)
#define CLK100_INT_PEND                    (0x0200)
#define DIP_INT_PEND                       (0x0400)
#define DSP_INT_PEND                       (0x0800)


/*====================================================*/
struct __TEST_ENV_REG
/*====================================================*/
{
    WORD BITFLD_BOOT                               : 1;
    WORD                                           : 1;
    WORD BITFLD_ENV_JTAG                           : 1;
    WORD BITFLD_ENV_REG_7_3                        : 5;
};

#define BOOT                               (0x0001)
#define ENV_JTAG                           (0x0004)
#define ENV_REG_7_3                        (0x00F8)


/*====================================================*/
struct __TIM_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_SYSMODE                            : 2;
    WORD BITFLD_DBUF                               : 1;
    WORD BITFLD_SYSPLUS                            : 1;
    WORD BITFLD_SYSCLK430                          : 1;
};

#define SYSMODE                            (0x0003)
#define DBUF                               (0x0004)
#define SYSPLUS                            (0x0008)
#define SYSCLK430                          (0x0010)


/*====================================================*/
struct __TIMER_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_T1_CTRL                            : 1;
    WORD BITFLD_T1_CLK_CTRL                        : 1;
    WORD BITFLD_T1_MODE                            : 1;
    WORD BITFLD_T1_CLK_DIV8                        : 1;
    WORD BITFLD_WDOG_CTRL                          : 1;
    WORD BITFLD_T2_CTRL                            : 1;
    WORD BITFLD_T3_CTRL                            : 1;
    WORD BITFLD_T4_CTRL                            : 1;
    WORD BITFLD_T2_SIGD_EN                         : 1;
};

#define T1_CTRL                            (0x0001)
#define T1_CLK_CTRL                        (0x0002)
#define T1_MODE                            (0x0004)
#define T1_CLK_DIV8                        (0x0008)
#define WDOG_CTRL                          (0x0010)
#define T2_CTRL                            (0x0020)
#define T3_CTRL                            (0x0040)
#define T4_CTRL                            (0x0080)
#define T2_SIGD_EN                         (0x0100)


/*====================================================*/
struct __T2_DUTY_REG
/*====================================================*/
{
    WORD BITFLD_T2_DUTY2                           : 8;
    WORD BITFLD_T2_DUTY1                           : 8;
};

#define T2_DUTY2                           (0x00FF)
#define T2_DUTY1                           (0xFF00)


/*====================================================*/
struct __T3_DUTY_REG
/*====================================================*/
{
    WORD BITFLD_T3_DUTY2                           : 8;
    WORD BITFLD_T3_DUTY1                           : 8;
};

#define T3_DUTY2                           (0x00FF)
#define T3_DUTY1                           (0xFF00)


/*====================================================*/
struct __T4_DUTY_REG
/*====================================================*/
{
    WORD BITFLD_T4_DUTY2                           : 8;
    WORD BITFLD_T4_DUTY1                           : 8;
};

#define T4_DUTY2                           (0x00FF)
#define T4_DUTY1                           (0xFF00)


/*====================================================*/
struct __UART_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_UART_REN                           : 1;
    WORD BITFLD_UART_TEN                           : 1;
    WORD BITFLD_BAUDRATE                           : 3;
    WORD BITFLD_TI                                 : 1;
    WORD BITFLD_RI                                 : 1;
    WORD                                           : 2;
    WORD BITFLD_INV_URX                            : 1;
    WORD BITFLD_INV_UTX                            : 1;
};

#define UART_REN                           (0x0001)
#define UART_TEN                           (0x0002)
#define BAUDRATE                           (0x001C)
#define TI                                 (0x0020)
#define RI                                 (0x0040)
#define INV_URX                            (0x0200)
#define INV_UTX                            (0x0400)


/*====================================================*/
struct __UART_ERROR_REG
/*====================================================*/
{
    WORD BITFLD_PAR_STATUS                         : 1;
    WORD BITFLD_DMA_PARITY_ERROR                   : 1;
};

#define PAR_STATUS                         (0x0001)
#define DMA_PARITY_ERROR                   (0x0002)


/*====================================================*/
struct __USB_ALTEV_REG
/*====================================================*/
{
    WORD                                           : 3;
    WORD BITFLD_USB_EOP                            : 1;
    WORD BITFLD_USB_SD3                            : 1;
    WORD BITFLD_USB_SD5                            : 1;
    WORD BITFLD_USB_RESET                          : 1;
    WORD BITFLD_USB_RESUME                         : 1;
};

#define USB_EOP                            (0x0008)
#define USB_SD3                            (0x0010)
#define USB_SD5                            (0x0020)
#define USB_RESET                          (0x0040)
#define USB_RESUME                         (0x0080)


/*====================================================*/
struct __USB_ALTMSK_REG
/*====================================================*/
{
    WORD                                           : 3;
    WORD BITFLD_USB_M_EOP                          : 1;
    WORD BITFLD_USB_M_SD3                          : 1;
    WORD BITFLD_USB_M_SD5                          : 1;
    WORD BITFLD_USB_M_RESET                        : 1;
    WORD BITFLD_USB_M_RESUME                       : 1;
};

#define USB_M_EOP                          (0x0008)
#define USB_M_SD3                          (0x0010)
#define USB_M_SD5                          (0x0020)
#define USB_M_RESET                        (0x0040)
#define USB_M_RESUME                       (0x0080)


/*====================================================*/
struct __USB_EP0_NAK_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP0_INNAK                      : 1;
    WORD BITFLD_USB_EP0_OUTNAK                     : 1;
};

#define USB_EP0_INNAK                      (0x0001)
#define USB_EP0_OUTNAK                     (0x0002)


/*====================================================*/
struct __USB_EPC0_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD                                           : 2;
    WORD BITFLD_USB_DEF                            : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_DEF                            (0x0040)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC1_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC2_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC3_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC4_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC5_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC6_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC7_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC8_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC9_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC10_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC11_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC12_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC13_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC14_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC15_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_EPC16_REG
/*====================================================*/
{
    WORD BITFLD_USB_EP                             : 4;
    WORD BITFLD_USB_EP_EN                          : 1;
    WORD BITFLD_USB_ISO                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_STALL                          : 1;
};

#define USB_EP                             (0x000F)
#define USB_EP_EN                          (0x0010)
#define USB_ISO                            (0x0020)
#define USB_STALL                          (0x0080)


/*====================================================*/
struct __USB_FWEV_REG
/*====================================================*/
{
    WORD BITFLD_USB_TXWARN41                       : 4;
    WORD BITFLD_USB_RXWARN41                       : 4;
    WORD BITFLD_USB_TXWARN85                       : 4;
    WORD BITFLD_USB_RXWARN85                       : 4;
};

#define USB_TXWARN41                       (0x000F)
#define USB_RXWARN41                       (0x00F0)
#define USB_TXWARN85                       (0x0F00)
#define USB_RXWARN85                       (0xF000)


/*====================================================*/
struct __USB_FAR_REG
/*====================================================*/
{
    WORD BITFLD_USB_AD                             : 7;
    WORD BITFLD_USB_AD_EN                          : 1;
};

#define USB_AD                             (0x007F)
#define USB_AD_EN                          (0x0080)


/*====================================================*/
struct __USB_FWMSK_REG
/*====================================================*/
{
    WORD BITFLD_USB_M_TXWARN41                     : 4;
    WORD BITFLD_USB_M_RXWARN41                     : 4;
    WORD BITFLD_USB_M_TXWARN85                     : 4;
    WORD BITFLD_USB_M_RXWARN85                     : 4;
};

#define USB_M_TXWARN41                     (0x000F)
#define USB_M_RXWARN41                     (0x00F0)
#define USB_M_TXWARN85                     (0x0F00)
#define USB_M_RXWARN85                     (0xF000)


/*====================================================*/
struct __USB_FNH_REG
/*====================================================*/
{
    WORD BITFLD_USB_FN_10_8                        : 3;
    WORD                                           : 2;
    WORD BITFLD_USB_RFC                            : 1;
    WORD BITFLD_USB_UL                             : 1;
    WORD BITFLD_USB_MF                             : 1;
};

#define USB_FN_10_8                        (0x0007)
#define USB_RFC                            (0x0020)
#define USB_UL                             (0x0040)
#define USB_MF                             (0x0080)


/*====================================================*/
struct __USB_MCTRL_REG
/*====================================================*/
{
    WORD BITFLD_USBEN                              : 1;
    WORD BITFLD_USB_DBG                            : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_NAT                            : 1;
    WORD BITFLD_LSMODE                             : 1;
};

#define USBEN                              (0x0001)
#define USB_DBG                            (0x0002)
#define USB_NAT                            (0x0008)
#define LSMODE                             (0x0010)


/*====================================================*/
struct __USB_MAEV_REG
/*====================================================*/
{
    WORD BITFLD_USB_WARN                           : 1;
    WORD BITFLD_USB_ALT                            : 1;
    WORD BITFLD_USB_TX_EV                          : 1;
    WORD BITFLD_USB_FRAME                          : 1;
    WORD BITFLD_USB_NAK                            : 1;
    WORD BITFLD_USB_ULD                            : 1;
    WORD BITFLD_USB_RX_EV                          : 1;
    WORD BITFLD_USB_INTR                           : 1;
    WORD BITFLD_USB_EP0_TX                         : 1;
    WORD BITFLD_USB_EP0_RX                         : 1;
    WORD BITFLD_USB_EP0_NAK                        : 1;
};

#define USB_WARN                           (0x0001)
#define USB_ALT                            (0x0002)
#define USB_TX_EV                          (0x0004)
#define USB_FRAME                          (0x0008)
#define USB_NAK                            (0x0010)
#define USB_ULD                            (0x0020)
#define USB_RX_EV                          (0x0040)
#define USB_INTR                           (0x0080)
#define USB_EP0_TX                         (0x0100)
#define USB_EP0_RX                         (0x0200)
#define USB_EP0_NAK                        (0x0400)


/*====================================================*/
struct __USB_MAMSK_REG
/*====================================================*/
{
    WORD BITFLD_USB_M_WARN                         : 1;
    WORD BITFLD_USB_M_ALT                          : 1;
    WORD BITFLD_USB_M_TX_EV                        : 1;
    WORD BITFLD_USB_M_FRAME                        : 1;
    WORD BITFLD_USB_M_NAK                          : 1;
    WORD BITFLD_USB_M_ULD                          : 1;
    WORD BITFLD_USB_M_RX_EV                        : 1;
    WORD BITFLD_USB_M_INTR                         : 1;
    WORD BITFLD_USB_M_EP0_TX                       : 1;
    WORD BITFLD_USB_M_EP0_RX                       : 1;
    WORD BITFLD_USB_M_EP0_NAK                      : 1;
};

#define USB_M_WARN                         (0x0001)
#define USB_M_ALT                          (0x0002)
#define USB_M_TX_EV                        (0x0004)
#define USB_M_FRAME                        (0x0008)
#define USB_M_NAK                          (0x0010)
#define USB_M_ULD                          (0x0020)
#define USB_M_RX_EV                        (0x0040)
#define USB_M_INTR                         (0x0080)
#define USB_M_EP0_TX                       (0x0100)
#define USB_M_EP0_RX                       (0x0200)
#define USB_M_EP0_NAK                      (0x0400)


/*====================================================*/
struct __USB_NFSR_REG
/*====================================================*/
{
    WORD BITFLD_USB_NFS                            : 2;
};

#define USB_NFS                            (0x0003)


/*====================================================*/
struct __USB_NAKEV_REG
/*====================================================*/
{
    WORD BITFLD_USB_IN41                           : 4;
    WORD BITFLD_USB_OUT41                          : 4;
    WORD BITFLD_USB_IN85                           : 4;
    WORD BITFLD_USB_OUT85                          : 4;
};

#define USB_IN41                           (0x000F)
#define USB_OUT41                          (0x00F0)
#define USB_IN85                           (0x0F00)
#define USB_OUT85                          (0xF000)


/*====================================================*/
struct __USB_NAKMSK_REG
/*====================================================*/
{
    WORD BITFLD_USB_M_IN41                         : 4;
    WORD BITFLD_USB_M_OUT41                        : 4;
    WORD BITFLD_USB_M_IN85                         : 4;
    WORD BITFLD_USB_M_OUT85                        : 4;
};

#define USB_M_IN41                         (0x000F)
#define USB_M_OUT41                        (0x00F0)
#define USB_M_IN85                         (0x0F00)
#define USB_M_OUT85                        (0xF000)


/*====================================================*/
struct __USB_RXC0_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD BITFLD_USB_IGN_OUT                        : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_STALL_FIX                      : 1;
    WORD BITFLD_USB_SETUP_FIX                      : 1;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_OUT                        (0x0002)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_STALL_FIX                      (0x0010)
#define USB_SETUP_FIX                      (0x0020)


/*====================================================*/
struct __USB_RXC1_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC2_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC3_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC4_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC5_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC6_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC7_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXC8_REG
/*====================================================*/
{
    WORD BITFLD_USB_RX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_IGN_SETUP                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RFWL                           : 2;
};

#define USB_RX_EN                          (0x0001)
#define USB_IGN_SETUP                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFWL                           (0x0060)


/*====================================================*/
struct __USB_RXS0_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX0                     : 1;
    WORD BITFLD_USB_SETUP                          : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX0                     (0x0020)
#define USB_SETUP                          (0x0040)


/*====================================================*/
struct __USB_RXS1_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS2_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS3_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS4_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS5_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS6_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS7_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXS8_REG
/*====================================================*/
{
    WORD BITFLD_USB_RCOUNT                         : 4;
    WORD BITFLD_USB_RX_LAST                        : 1;
    WORD BITFLD_USB_TOGGLE_RX                      : 1;
    WORD BITFLD_USB_SETUP                          : 1;
    WORD BITFLD_USB_RX_ERR                         : 1;
};

#define USB_RCOUNT                         (0x000F)
#define USB_RX_LAST                        (0x0010)
#define USB_TOGGLE_RX                      (0x0020)
#define USB_SETUP                          (0x0040)
#define USB_RX_ERR                         (0x0080)


/*====================================================*/
struct __USB_RXEV_REG
/*====================================================*/
{
    WORD BITFLD_USB_RXFIFO41                       : 4;
    WORD BITFLD_USB_RXOVRRN41                      : 4;
    WORD BITFLD_USB_RXFIFO85                       : 4;
    WORD BITFLD_USB_RXOVRRN85                      : 4;
};

#define USB_RXFIFO41                       (0x000F)
#define USB_RXOVRRN41                      (0x00F0)
#define USB_RXFIFO85                       (0x0F00)
#define USB_RXOVRRN85                      (0xF000)


/*====================================================*/
struct __USB_RXMSK_REG
/*====================================================*/
{
    WORD BITFLD_USB_M_RXFIFO41                     : 4;
    WORD BITFLD_USB_M_RXOVRRN41                    : 4;
    WORD BITFLD_USB_M_RXFIFO85                     : 4;
    WORD BITFLD_USB_M_RXOVRRN85                    : 4;
};

#define USB_M_RXFIFO41                     (0x000F)
#define USB_M_RXOVRRN41                    (0x00F0)
#define USB_M_RXFIFO85                     (0x0F00)
#define USB_M_RXOVRRN85                    (0xF000)


/*====================================================*/
struct __USB_TCR_REG
/*====================================================*/
{
    WORD BITFLD_USB_CADJ                           : 5;
    WORD BITFLD_USB_VADJ                           : 3;
};

#define USB_CADJ                           (0x001F)
#define USB_VADJ                           (0x00E0)


/*====================================================*/
struct __USB_TXC0_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_TOGGLE_TX0                     : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_IGN_IN                         : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_TOGGLE_TX0                     (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_IGN_IN                         (0x0010)


/*====================================================*/
struct __USB_TXEV_REG
/*====================================================*/
{
    WORD BITFLD_USB_TXFIFO41                       : 4;
    WORD BITFLD_USB_TXUDRRN41                      : 4;
    WORD BITFLD_USB_TXFIFO85                       : 4;
    WORD BITFLD_USB_TXUDRRN85                      : 4;
};

#define USB_TXFIFO41                       (0x000F)
#define USB_TXUDRRN41                      (0x00F0)
#define USB_TXFIFO85                       (0x0F00)
#define USB_TXUDRRN85                      (0xF000)


/*====================================================*/
struct __USB_TXC1_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC2_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC3_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC4_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC5_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC6_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC7_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXC8_REG
/*====================================================*/
{
    WORD BITFLD_USB_TX_EN                          : 1;
    WORD BITFLD_USB_LAST                           : 1;
    WORD BITFLD_USB_TOGGLE_TX                      : 1;
    WORD BITFLD_USB_FLUSH                          : 1;
    WORD BITFLD_USB_RFF                            : 1;
    WORD BITFLD_USB_TFWL                           : 2;
    WORD BITFLD_USB_IGN_ISOMSK                     : 1;
};

#define USB_TX_EN                          (0x0001)
#define USB_LAST                           (0x0002)
#define USB_TOGGLE_TX                      (0x0004)
#define USB_FLUSH                          (0x0008)
#define USB_RFF                            (0x0010)
#define USB_TFWL                           (0x0060)
#define USB_IGN_ISOMSK                     (0x0080)


/*====================================================*/
struct __USB_TXMSK_REG
/*====================================================*/
{
    WORD BITFLD_USB_M_TXFIFO41                     : 4;
    WORD BITFLD_USB_M_TXUDRRN41                    : 4;
    WORD BITFLD_USB_M_TXFIFO85                     : 4;
    WORD BITFLD_USB_M_TXUDRRN85                    : 4;
};

#define USB_M_TXFIFO41                     (0x000F)
#define USB_M_TXUDRRN41                    (0x00F0)
#define USB_M_TXFIFO85                     (0x0F00)
#define USB_M_TXUDRRN85                    (0xF000)


/*====================================================*/
struct __USB_TXS0_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)


/*====================================================*/
struct __USB_TXS1_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS2_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS3_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS4_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS5_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS6_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS7_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_TXS8_REG
/*====================================================*/
{
    WORD BITFLD_USB_TCOUNT                         : 5;
    WORD BITFLD_USB_TX_DONE                        : 1;
    WORD BITFLD_USB_ACK_STAT                       : 1;
    WORD BITFLD_USB_TX_URUN                        : 1;
};

#define USB_TCOUNT                         (0x001F)
#define USB_TX_DONE                        (0x0020)
#define USB_ACK_STAT                       (0x0040)
#define USB_TX_URUN                        (0x0080)


/*====================================================*/
struct __USB_UTR_REG
/*====================================================*/
{
    WORD BITFLD_USB_UTR_RES                        : 5;
    WORD BITFLD_USB_SF                             : 1;
    WORD BITFLD_USB_NCRC                           : 1;
    WORD BITFLD_USB_DIAG                           : 1;
};

#define USB_UTR_RES                        (0x001F)
#define USB_SF                             (0x0020)
#define USB_NCRC                           (0x0040)
#define USB_DIAG                           (0x0080)


/*====================================================*/
struct __USB_UX20CDR_REG
/*====================================================*/
{
    WORD BITFLD_RPU_SSPROTEN                       : 1;
    WORD BITFLD_RPU_RCDELAY                        : 1;
    WORD BITFLD_RPU_TEST_SW1DM                     : 1;
    WORD                                           : 1;
    WORD BITFLD_RPU_TEST_EN                        : 1;
    WORD BITFLD_RPU_TEST_SW1                       : 1;
    WORD BITFLD_RPU_TEST_SW2                       : 1;
    WORD BITFLD_RPU_TEST7                          : 1;
};

#define RPU_SSPROTEN                       (0x0001)
#define RPU_RCDELAY                        (0x0002)
#define RPU_TEST_SW1DM                     (0x0004)
#define RPU_TEST_EN                        (0x0010)
#define RPU_TEST_SW1                       (0x0020)
#define RPU_TEST_SW2                       (0x0040)
#define RPU_TEST7                          (0x0080)


/*====================================================*/
struct __USB_XCVDIAG_REG
/*====================================================*/
{
    WORD BITFLD_USB_XCV_TEST                       : 1;
    WORD BITFLD_USB_XCV_TXm                        : 1;
    WORD BITFLD_USB_XCV_TXp                        : 1;
    WORD BITFLD_USB_XCV_TXEN                       : 1;
    WORD                                           : 1;
    WORD BITFLD_USB_RCV                            : 1;
    WORD BITFLD_USB_VMIN                           : 1;
    WORD BITFLD_USB_VPIN                           : 1;
};

#define USB_XCV_TEST                       (0x0001)
#define USB_XCV_TXm                        (0x0002)
#define USB_XCV_TXp                        (0x0004)
#define USB_XCV_TXEN                       (0x0008)
#define USB_RCV                            (0x0020)
#define USB_VMIN                           (0x0040)
#define USB_VPIN                           (0x0080)


/*====================================================*/
struct __VERSION_REG4
/*====================================================*/
{
    WORD BITFLD_VMETAL                             : 4;
    WORD BITFLD_VREV                               : 4;
};

#define VMETAL                             (0x000F)
#define VREV                               (0x00F0)




#define	SHF(a)	((a)>>12)
#define	MSK(a)	(((a)&0xf) << SHF(a))

/*
 * Missing bit field definitions for GPIO registers
 * This is not done in the datasheet to avoid very long tables
 * that contain no extra information.
 */


#define __GPIO_DATA_REG        __GPIO_BITFIELD_REG
#define __GPIO_DIR_REG         __GPIO_BITFIELD_REG
#define __GPIO_PUPD_REG        __GPIO_BITFIELD_REG
#define __GPIO_INT_EN_REG      __GPIO_BITFIELD_REG

/*====================================================*/
struct __GPIO_BITFIELD_REG
/*====================================================*/
{
    WORD BITFLD_GPIO_0                        : 1;
    WORD BITFLD_GPIO_1                        : 1;
    WORD BITFLD_GPIO_2                        : 1;
    WORD BITFLD_GPIO_3                        : 1;
    WORD BITFLD_GPIO_4                        : 1;
    WORD BITFLD_GPIO_5                        : 1;
    WORD BITFLD_GPIO_6                        : 1;
    WORD BITFLD_GPIO_7                        : 1;
    WORD BITFLD_GPIO_8                        : 1;
    WORD BITFLD_GPIO_9                        : 1;
    WORD BITFLD_GPIO_10                       : 1;
    WORD BITFLD_GPIO_11                       : 1;
    WORD BITFLD_GPIO_12                       : 1;
    WORD BITFLD_GPIO_13                       : 1;
    WORD BITFLD_GPIO_14                       : 1;
    WORD BITFLD_GPIO_15                       : 1;
};

#define GPIO_0                        (0x0001)
#define GPIO_1                        (0x0002)
#define GPIO_2                        (0x0004)
#define GPIO_3                        (0x0008)
#define GPIO_4                        (0x0010)
#define GPIO_5                        (0x0020)
#define GPIO_6                        (0x0040)
#define GPIO_7                        (0x0080)
#define GPIO_8                        (0x0100)
#define GPIO_9                        (0x0200)
#define GPIO_10                       (0x0400)
#define GPIO_11                       (0x0800)
#define GPIO_12                       (0x1000)
#define GPIO_13                       (0x2000)
#define GPIO_14                       (0x4000)
#define GPIO_15                       (0x8000)

#define SHIF(a) ((a)&0x0001?0:(a)&0x0002?1:(a)&0x0004?2:(a)&0x0008?3:(a)&0x0010?4:(a)&0x0020?5:(a)&0x0040?6:(a)&0x0080?7:(a)&0x0100?8:(a)&0x0200?9:(a)&0x0400?10:(a)&0x0800?11:(a)&0x1000?12:(a)&0x2000?13:(a)&0x4000?14:15)
#ifdef IO_BY_FUNCTION_CALLS
    WORD fc_get_word(BYTE* a);
    WORD fc_get_bits(BYTE* a, WORD msk);
    void fc_set_byte(BYTE* a, BYTE v);
    void fc_set_word(BYTE* a, WORD v);
    void fc_set_bits(BYTE* a, WORD msh, WORD v);

    void fc_set_PSR_I_bit(void);
    void fc_reset_PSR_I_bit(void);
    void fc_enable_interrupt(void);
    void fc_disable_interrupt(void);
    void fc_wait(void);

    #define GetByte(a)  	fc_get_byte((BYTE*)a)
    #define GetWord(a)  	fc_get_word((BYTE*)a)
    #define GetBits(a,f)	fc_get_bits((BYTE*)a,f) 
    #define SetByte(a,d)	fc_set_byte((BYTE*)a,d)
    #define SetWord(a,d)	fc_set_word((BYTE*)a,d) 
    #define SetBits(a,f,d)	fc_set_bits((BYTE*)a,f,d)
#else
    #define GetByte(a)  	(* ( __far volatile BYTE*)(a) )
    #define GetWord(a)  	(* ( __far volatile WORD*)(a) )
    #define GetBits(a,f)	(( ( __far volatile struct __##a *)(a))->BITFLD_##f )
    #define SetByte(a,d)	(* ( __far volatile BYTE*)(a)=(d) )
    #define SetWord(a,d)	(* ( __far volatile WORD*)(a)=(d) )
//#ifdef __IAR_SYSTEMS_ICC__
//    #define SetBits(a,f,d)	(((( __far volatile struct __##a *)(a))->BITFLD_##f )=(d) )
//#else
    #define SetBits(a,f,d)	( SetWord( a, (GetWord(a)&((WORD)~f)) | ((d)<<SHIF(f)) ))
//#endif
#endif
#endif
