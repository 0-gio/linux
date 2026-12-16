#ifndef _IO14434_INCLUDED
#define _IO14434_INCLUDED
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
 * Purpose:		IO and memory map for SC14434
 * Created:		25-02-2005
 * By:			ds2c (automatically)
 * Country:		The Netherlands
 *
 * $Revision: 2152 $
 *
 */
/*========================== Local macro definitions ========================*/
#ifdef __IAR_SYSTEMS_ICC__
	#define MODEL               1
	#define __far
#else
	#define MODEL               4
/* HS/13-feb-2005: Moved to 'nsstio.h' and put under control of a 'CR16C_SW_V4' 
                   definition/switch to stay compatible with Solaris/Linux 
                   V3.0.9/V3.1.6.
	#define __far 
*/
#endif

/*========================== USER DEFINED CONSTANTS =========================*/

#define MAX_DOG_TIME        0xFF

/*======================= Start of automatic generated code =================*/

/*
 * This file is generated from Meta file "Output\SC14434.meta"
 * With version number: March 11, 2005 v0.43
 * On Mar  1 2005 14:32:19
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
#define ACCESS_INT          (MODEL*16)  /* Access bus 1 and 2 interrupt */
#define KEYB_INT            (MODEL*17)  /* Keyboard Interrupt or  Port 1[2] interrupt */
#define UART2_RI_TI_INT     (MODEL*18)  /* UART 2 interrupt */
#define CT_CLASSD_INT       (MODEL*19)  /* Capture timer 1,2 interrupt or CLASSD clipping interrupt */
#define UART1_RI_INT        (MODEL*20)  /* UART1 RI interrupt */
#define UART1_TI_INT        (MODEL*21)  /* UART1 TI interrupt */
#define SPI1_AD_INT         (MODEL*22)  /* SPI 1 or ADC Interrupt */
#define TIM0_INT            (MODEL*23)  /* Timer 0 interrupt */
#define TIM1_INT            (MODEL*24)  /* Timer 1 interrupt */
#define CLK100_SPI2_INT     (MODEL*25)  /* CLK100 interrupt or SPI 2 interrupt */
#define DIP_INT             (MODEL*26)  /* DIP Interrupt */
#define DSP_INT             (MODEL*27)  /* GenDSP Interrupt */




#define RAM_START                               (0x000000)  /* Non shared RAM 24kbyte  */
#define RAM_END                                 (0x005FFF)  /*  */
#define SHARED_RAM_START                        (0x008000)  /*  */
#define SHARED_RAM_END                          (0x009FFF)  /*  */
#define PROGRAM_FLASH_START                     (0x080000)  /* Free */
#define PROGRAM_FLASH_END                       (0x0FFFFF)  /*  */
#define DIP_RAM_START                           (0xFFD000)  /* Free */
#define DIP_RAM_END                             (0xFFD1FF)  /*  */
#define DIP_RAM_2_START                         (0xFFD200)  /*  */
#define DIP_RAM_2_END                           (0xFFD3FF)  /*  */
#define P0_ENV_REG                              (0xFFE000)  /* CR16C boot mode control register */
#define P0_TEST_CTRL_REG                        (0xFFE002)  /* Test control register */
#define P0_TEST_CTRL2_REG                       (0xFFE004)  /* Test control register 2 */
#define BANDGAP_REG                             (0xFFE010)  /* Bandgap for Battery management unit */
#define BAT_CTRL_REG                            (0xFFE012)  /* Battery management control register */
#define LED_CTRL_REG                            (0xFFE014)  /* LED bias and current control  */
#define BAT_STATUS_REG                          (0xFFE016)  /* Battery management status register */
#define POWER_SOC_HIGH_REG                      (0xFFE018)  /* Power state of charge counter (high) */
#define POWER_SOC_LOW_REG                       (0xFFE01A)  /* Power state of charge counter (low) */
#define WLED_CTRL_REG                           (0xFFE01C)  /* White LED DCDC converter control register. */
#define BAT_CTRL2_REG                           (0xFFE01E)  /* Battery control register 2 and PAD reference voltage selection (depending on VDDIO) */
#define P0_IN_OUT_DATA_REG                      (0xFFE020)  /* P0 Data register */
#define P0_SET_OUTPUT_DATA_REG                  (0xFFE022)  /* P0 set port pins register */
#define P0_RESET_OUTPUT_DATA_REG                (0xFFE024)  /* P0 reset port pins register */
#define P0_DIR_REG                              (0xFFE026)  /* P0 direction register */
#define P0_MODE_REG                             (0xFFE028)  /* P0 Mode register */
#define UART1_CTRL_REG                          (0xFFE030)  /* UART control register */
#define UART1_RX_TX_REG                         (0xFFE032)  /* UART data transmit/receive register */
#define UART1_CLEAR_TX_INT_REG                  (0xFFE034)  /* UART clear transmit interrupt */
#define UART1_CLEAR_RX_INT_REG                  (0xFFE036)  /* UART clear receive interrupt */
#define UART1_ERROR_REG                         (0xFFE038)  /* UART Parity error register */
#define UART2_CTRL_REG                          (0xFFE040)  /* UART 2 control register */
#define UART2_RX_TX_REG                         (0xFFE042)  /* UART 2 data transmit/receive register */
#define UART2_CLEAR_TX_INT_REG                  (0xFFE044)  /* UART 2 clear transmit interrupt */
#define UART2_CLEAR_RX_INT_REG                  (0xFFE046)  /* UART 2 clear receive interrupt */
#define UART2_ERROR_REG                         (0xFFE048)  /* UART 2 Parity error register */
#define P1_IN_OUT_DATA_REG                      (0xFFE050)  /* P1 Data register */
#define P1_SET_OUTPUT_DATA_REG                  (0xFFE052)  /* P1 set port pins register */
#define P1_RESET_OUTPUT_DATA_REG                (0xFFE054)  /* P1 reset port pins register */
#define P1_DIR_REG                              (0xFFE056)  /* P1 direction register */
#define P1_MODE_REG                             (0xFFE058)  /* P1 Mode register */
#define P1_INT_EN_REG                           (0xFFE060)  /* P1 keyboard interrupt enable register */
#define P1_DEBOUNCE_REG                         (0xFFE062)  /* P1 keyboard debounce timer register */
#define P2_IN_OUT_DATA_REG                      (0xFFE070)  /* P2 Data register */
#define P2_SET_OUTPUT_DATA_REG                  (0xFFE072)  /* P2 set port pins register */
#define P2_RESET_OUTPUT_DATA_REG                (0xFFE074)  /* P2 reset port pins register */
#define P2_DIR_REG                              (0xFFE076)  /* P2 direction register */
#define P2_MODE_REG                             (0xFFE078)  /* P2 Mode selection. */
#define ACCESS1_IN_OUT_REG                      (0xFFE080)  /* ACCESS bus 1 receive/transmit register */
#define ACCESS1_CTRL_REG                        (0xFFE082)  /* ACCESS bus 1 Control register */
#define ACCESS1_CLEAR_INT_REG                   (0xFFE084)  /* Clear ACCESS bus 1 interrupt */
#define ACCESS2_IN_OUT_REG                      (0xFFE088)  /* ACCESS bus 2 receive/transmit register */
#define ACCESS2_CTRL_REG                        (0xFFE08A)  /* ACCESS bus 2 Control register */
#define ACCESS2_CLEAR_INT_REG                   (0xFFE08C)  /* Clear ACCESS bus 2 interrupt */
#define SPI1_CTRL_REG                           (0xFFE090)  /* SPI 1 control register */
#define SPI1_RX_TX_REG0                         (0xFFE092)  /* SPI 1 RX/TX register0 */
#define SPI1_RX_TX_REG1                         (0xFFE094)  /* SPI 1 RX/TX register1 */
#define SPI1_CLEAR_INT_REG                      (0xFFE096)  /* SPI 1 clear interrupt register */
#define SPI2_CTRL_REG                           (0xFFE098)  /* SPI 2 control register */
#define SPI2_RX_TX_REG0                         (0xFFE09A)  /* SPI 2 RX/TX register0 */
#define SPI2_RX_TX_REG1                         (0xFFE09C)  /* SPI 2 RX/TX register1 */
#define SPI2_CLEAR_INT_REG                      (0xFFE09E)  /* SPI 2 clear interrupt register */
#define P3_IN_OUT_DATA_REG                      (0xFFE0A0)  /* P3 Data register */
#define P3_SET_OUTPUT_DATA_REG                  (0xFFE0A2)  /* P3 set port pins register  */
#define P3_RESET_OUTPUT_DATA_REG                (0xFFE0A4)  /* P3 reset port pins register */
#define P3_DIR_REG                              (0xFFE0A6)  /* P3 direction register */
#define P3_MODE_REG                             (0xFFE0A8)  /* P3 mode register.  */
#define AD_CTRL_REG                             (0xFFE0B0)  /* ADC start, ADC selection */
#define AD_CTRL1_REG                            (0xFFE0B2)  /* ADC automatic mode */
#define AD_CLEAR_INT_REG                        (0xFFE0B6)  /* Clears ADC interrupt if set in AD_CTRL_REG */
#define ADC_REG                                 (0xFFE0B8)  /* ADC value or 10 bits DAC if ADC disabled ADC register stored in automatic ADC mode */
#define ADC1_REG                                (0xFFE0BA)  /* ADC1 register stored in automatic ADC mode */
#define ADC_2S_REG                              (0xFFE0BC)  /* ADC register 2's complements */
#define ADC1_2S_REG                             (0xFFE0BE)  /* ADC1 register 2's complements */
#define TONE_CTRL1_REG                          (0xFFE0C0)  /* Capture timer control register 1 */
#define TONE_COUNTER1_REG                       (0xFFE0C2)  /* Capture timer Counter 1 */
#define TONE_LATCH1_REG                         (0xFFE0C4)  /* Capture timer Latch 1 */
#define TONE_CLEAR_INT1_REG                     (0xFFE0C6)  /* Clears CT1 interrupt and TONE_LATCH1_REG */
#define TONE_CTRL2_REG                          (0xFFE0C8)  /* Capture timer control register 2  */
#define TONE_COUNTER2_REG                       (0xFFE0CA)  /* Capture timer Counter 2 */
#define TONE_LATCH2_REG                         (0xFFE0CC)  /* Capture timer Latch 2 */
#define TONE_CLEAR_INT2_REG                     (0xFFE0CE)  /* Clears CT2 interrupt and TONE_LATCH2_REG */
#define TIMER0_ON_REG                           (0xFFE0D0)  /* 16 bits Timer0 on register  */
#define TIMER0_RELOAD_M_REG                     (0xFFE0D2)  /*  */
#define TIMER0_RELOAD_N_REG                     (0xFFE0D4)  /*  */
#define TIMER1_RELOAD_M_REG                     (0xFFE0D6)  /*  */
#define TIMER1_RELOAD_N_REG                     (0xFFE0D8)  /*  */
#define TIMER_CTRL_REG                          (0xFFE0DA)  /* Starts timer0 or timer1, sets timer modes and timer clock frequencies */
#define TIMER2_RELOAD_REG                       (0xFFE0DC)  /* 2 x 8 bits Timer2 Reload on values */
#define P4_IN_OUT_DATA_REG                      (0xFFE0E0)  /* P4 Data register */
#define P4_SET_OUTPUT_DATA_REG                  (0xFFE0E2)  /* P4 set port pins register  */
#define P4_RESET_OUTPUT_DATA_REG                (0xFFE0E4)  /* P4 reset port pins register */
#define P4_DIR_REG                              (0xFFE0E6)  /* P4 direction register */
#define P5_IN_OUT_DATA_REG                      (0xFFE0F0)  /* P5 Data register */
#define P5_SET_OUTPUT_DATA_REG                  (0xFFE0F2)  /* P5 set port pins register  */
#define P5_RESET_OUTPUT_DATA_REG                (0xFFE0F4)  /* P5 reset port pins register */
#define P5_DIR_REG                              (0xFFE0F6)  /* P5 direction register */
#define P5_MODE_REG                             (0xFFE0F8)  /* P5 mode register.  */
#define PCS_CTRL_REG                            (0xFFE100)  /* Program ROM Chipselect control register. Used to insert wait cycles in on-chip ROM. */
#define CLK_DIV_REG                             (0xFFE102)  /* Bits 2-0 determines main clock divider 1,2,3,4,5,6,7,8 (def = 8) */
#define SET_FREEZE_REG                          (0xFFE104)  /* Freeze watchdog, timer1, timer0 and DIP during debugging */
#define RESET_FREEZE_REG                        (0xFFE106)  /* Release watchdog, timer1, timer0 and DIP during debugging after setting in freeze mode */
#define DEBUG_REG                               (0xFFE108)  /* DEBUG_REG for boot program control and debug contro */
#define ACS0_CTRL_REG                           (0xFFE110)  /* ACS0 control register */
#define ACS1_CTRL_REG                           (0xFFE112)  /* ACS1 control register */
#define ACS2_CTRL_REG                           (0xFFE114)  /* ACS2 control register */
#define ACS0_LOW_REG                            (0xFFE116)  /* Lower address boundary for auxiliary chip select (ACS0)  */
#define ACS0_HIGH_REG                           (0xFFE118)  /* Upper address boundary for auxiliary chip select (ACS0) */
#define ACS1_LOW_REG                            (0xFFE11A)  /* Lower address boundary for auxiliary chip select (ACS1)  */
#define ACS1_HIGH_REG                           (0xFFE11C)  /* Upper address boundary for auxiliary chip select (ACS1) */
#define ACS2_LOW_REG                            (0xFFE11E)  /* Lower address boundary for auxiliary chip select (ACS2)  */
#define ACS2_HIGH_REG                           (0xFFE120)  /* Upper address boundary for auxiliary chip select (ACS2) */
#define MEM_CONFIG_REG                          (0xFFE124)  /* Memory configuration information (FLASH/ROM) */
#define WATCHDOG_REG                            (0xFFE140)  /* Watchdog preset value. Decremented every 10 msec.  */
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
#define DMA1_A_IDX_REG                          (0xFFE1A4)  /* DMA Receive index Aof channel 1 */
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
#define PC_START_REG                            (0xFFE20A)  /* CR16 startup adress */
#define CODEC_MIC_REG                           (0xFFE220)  /* Codec microphone control register */
#define CODEC_LSR_REG                           (0xFFE222)  /* Codec loudspeaker control register */
#define CODEC_VREF_REG                          (0xFFE224)  /* Codec vref control register */
#define CODEC_TONE_REG                          (0xFFE226)  /* Codec tone control register */
#define CODEC_ADDA_REG                          (0xFFE228)  /* Codec ad/da control register */
#define CODEC_OFFSET1_REG                       (0xFFE22A)  /* Codec offset error and compensation register */
#define CODEC_TEST_CTRL_REG                     (0xFFE22C)  /* Codec test control register codec */
#define CODEC_OFFSET2_REG                       (0xFFE22E)  /* Codec offset compensation register */
#define CLASSD_CTRL_REG                         (0xFFE230)  /* Class D control register */
#define CLASSD_CLEAR_INT_REG                    (0xFFE232)  /* Class D Clear interrupt register */
#define CLASSD_BUZZER_REG                       (0xFFE234)  /* Class D buzzer register */
#define CLASSD_TEST_REG                         (0xFFE236)  /* Class D test register */
#define DSP_CTRL_REG                            (0xFFE240)  /* GenDSP control register */
#define DSP_STATUS_REG                          (0xFFE242)  /* GenDSP status register */
#define DSP_INT_MASK_REG                        (0xFFE244)  /* GenDSP interrupt mask register */
#define DSP_MAIN_CNT_REG                        (0xFFE246)  /* DSP main counter register  */
#define PCM10_CTRL_REG                          (0xFFE250)  /* PCM 1 control register 0 */
#define PCM11_CTRL_REG                          (0xFFE252)  /* PCM 1 control register 1 */
#define PCM20_CTRL_REG                          (0xFFE254)  /* PCM 2 control register 0 */
#define PCM21_CTRL_REG                          (0xFFE256)  /* PCM 2 control register 1 */
#define PHASE_INFO_REG                          (0xFFE25A)  /* PCM 8kHz phase info register */
#define DSP_ADDR_REG                            (0xFFE258)  /* GenDSP Start address register used by JPO instruction */
#define DSP_CTRL2_REG                           (0xFFE25C)  /* GenDSP control register 2 */
#define DSP_SCP_REG                             (0xFFE25E)  /* GenDSP Current SCP RAM address register */
#define DIP_STACK_REG                           (0xFFE300)  /* DIP Stack pointer. (read only). The DIP stack is 4 deep  */
#define DIP_PC_REG                              (0xFFE302)  /* DIP program counter */
#define DIP_STATUS_REG                          (0xFFE304)  /* DIP Status register, */
#define DIP_CTRL_REG                            (0xFFE306)  /* DIP Control register1  */
#define DIP_STATUS1_REG                         (0xFFE308)  /* DIP Status register1, */
#define DIP_CTRL1_REG                           (0xFFE30A)  /* DIP Control register, clears DIP_INT if read */
#define DIP_SLOT_NUMBER_REG                     (0xFFE30C)  /* DIP slot number register, returns the current slot number */
#define DIP_CTRL2_REG                           (0xFFE30E)  /* DIP Control register 2 (debug status information) */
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
#define ADPCM_CTRL_REG                          (0xFFE3A0)  /* ADPCM_CTRL_REG */
#define BOOT_ROM_START                          (0xFFF000)  /*  */
#define BOOT_ROM_END                            (0xFFF3FF)  /*  */
#define VERSION_REG0                            (0xFFFFFA)  /* Version register 0 */
#define VERSION_REG1                            (0xFFFFFB)  /* Version register 1 */
#define VERSION_REG2                            (0xFFFFFC)  /* Version register 2 */
#define VERSION_REG3                            (0xFFFFFD)  /* Version register 3 */
#define VERSION_REG4                            (0xFFFFFE)  /* Version register 4 */
#define VERSION_REG5                            (0xFFFFFF)  /* Version register 5 */




/*====================================================*/
struct __ACCESS1_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_EN_ACCESS1_BUS                     : 1;
    WORD BITFLD_ACKn                               : 1;
    WORD BITFLD_SCL_VAL                            : 1;
    WORD BITFLD_SDA_VAL                            : 1;
    WORD BITFLD_ACCESS1_INT                        : 1;
    WORD BITFLD_EN_ACCESS1_INT                     : 1;
    WORD BITFLD_SCL_OD                             : 1;
    WORD BITFLD_SDA_OD                             : 1;
    WORD BITFLD_SCK_NUM                            : 1;
    WORD BITFLD_SCK_SEL                            : 2;
};

#define EN_ACCESS1_BUS                     (0x0001)
#define ACKn                               (0x0002)
#define SCL_VAL                            (0x0004)
#define SDA_VAL                            (0x0008)
#define ACCESS1_INT                        (0x0010)
#define EN_ACCESS1_INT                     (0x0020)
#define SCL_OD                             (0x0040)
#define SDA_OD                             (0x0080)
#define SCK_NUM                            (0x0100)
#define SCK_SEL                            (0x0600)


/*====================================================*/
struct __ACCESS2_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_EN_ACCESS2_BUS                     : 1;
    WORD BITFLD_ACKn                               : 1;
    WORD BITFLD_SCL_VAL                            : 1;
    WORD BITFLD_SDA_VAL                            : 1;
    WORD BITFLD_ACCESS2_INT                        : 1;
    WORD BITFLD_EN_ACCESS2_INT                     : 1;
    WORD BITFLD_SCL_OD                             : 1;
    WORD BITFLD_SDA_OD                             : 1;
    WORD BITFLD_SCK_NUM                            : 1;
    WORD BITFLD_SCK_SEL                            : 2;
};

#define EN_ACCESS2_BUS                     (0x0001)
#define ACKn                               (0x0002)
#define SCL_VAL                            (0x0004)
#define SDA_VAL                            (0x0008)
#define ACCESS2_INT                        (0x0010)
#define EN_ACCESS2_INT                     (0x0020)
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
struct __ACS0_LOW_REG
/*====================================================*/
{
    WORD BITFLD_ACSx_LOW                           : 12;
};

#define ACSx_LOW                           (0x0FFF)


/*====================================================*/
struct __ACS1_LOW_REG
/*====================================================*/
{
    WORD BITFLD_ACSx_LOW                           : 12;
};

#define ACSx_LOW                           (0x0FFF)


/*====================================================*/
struct __ACS2_LOW_REG
/*====================================================*/
{
    WORD BITFLD_ACSx_LOW                           : 12;
};

#define ACSx_LOW                           (0x0FFF)


/*====================================================*/
struct __ACS0_HIGH_REG
/*====================================================*/
{
    WORD BITFLD_ACSx_HIGH                          : 12;
};

#define ACSx_HIGH                          (0x0FFF)


/*====================================================*/
struct __ACS1_HIGH_REG
/*====================================================*/
{
    WORD BITFLD_ACSx_HIGH                          : 12;
};

#define ACSx_HIGH                          (0x0FFF)


/*====================================================*/
struct __ACS2_HIGH_REG
/*====================================================*/
{
    WORD BITFLD_ACSx_HIGH                          : 12;
};

#define ACSx_HIGH                          (0x0FFF)


/*====================================================*/
struct __AD_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_ADC_START                          : 1;
    WORD BITFLD_ADC_AUTO                           : 1;
    WORD                                           : 1;
    WORD BITFLD_ADC_IN_3_0                         : 4;
    WORD BITFLD_ADC_TEST                           : 4;
    WORD BITFLD_ADC_INT                            : 1;
    WORD BITFLD_ADC_MINT                           : 1;
    WORD                                           : 1;
    WORD BITFLD_ADC_PR_DIS                         : 1;
};

#define ADC_START                          (0x0001)
#define ADC_AUTO                           (0x0002)
#define ADC_IN_3_0                         (0x0078)
#define ADC_TEST                           (0x0780)
#define ADC_INT                            (0x0800)
#define ADC_MINT                           (0x1000)
#define ADC_PR_DIS                         (0x4000)


/*====================================================*/
struct __AD_CTRL1_REG
/*====================================================*/
{
    WORD BITFLD_ADC_IN_3_0_1                       : 4;
};

#define ADC_IN_3_0_1                       (0x000F)


/*====================================================*/
struct __ADC_REG
/*====================================================*/
{
    WORD BITFLD_ADC_L_REG                          : 10;
};

#define ADC_L_REG                          (0x03FF)


/*====================================================*/
struct __ADC1_REG
/*====================================================*/
{
    WORD BITFLD_ADC1_L_REG                         : 10;
};

#define ADC1_L_REG                         (0x03FF)


/*====================================================*/
struct __ADPCM_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_ADPCM_DI                           : 1;
    WORD BITFLD_OUT_SATURATION_SEL                 : 1;
    WORD BITFLD_SATURATION_SEL                     : 2;
};

#define ADPCM_DI                           (0x0001)
#define OUT_SATURATION_SEL                 (0x0002)
#define SATURATION_SEL                     (0x000C)


/*====================================================*/
struct __BANDGAP_REG
/*====================================================*/
{
    WORD BITFLD_BANDGAP_VI                         : 4;
    WORD BITFLD_BANDGAP_VIT                        : 2;
    WORD BITFLD_BANDGAP_I                          : 3;
};

#define BANDGAP_VI                         (0x000F)
#define BANDGAP_VIT                        (0x0030)
#define BANDGAP_I                          (0x01C0)


/*====================================================*/
struct __BAT_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_REG_ON                             : 1;
    WORD BITFLD_LDO1_ON                            : 1;
    WORD BITFLD_DC_VOUT                            : 2;
    WORD BITFLD_LPM                                : 1;
    WORD BITFLD_CHARGE_STOP                        : 2;
    WORD BITFLD_POW_CLK_SEL                        : 3;
    WORD BITFLD_CS_DISABLE                         : 1;
    WORD BITFLD_DC_ON                              : 1;
    WORD BITFLD_LDO1_LEVEL                         : 1;
    WORD BITFLD_SOC_ON                             : 1;
    WORD BITFLD_SOC_CAL                            : 1;
    WORD BITFLD_SOC_TEST                           : 1;
};

#define REG_ON                             (0x0001)
#define LDO1_ON                            (0x0002)
#define DC_VOUT                            (0x000C)
#define LPM                                (0x0010)
#define CHARGE_STOP                        (0x0060)
#define POW_CLK_SEL                        (0x0380)
#define CS_DISABLE                         (0x0400)
#define DC_ON                              (0x0800)
#define LDO1_LEVEL                         (0x1000)
#define SOC_ON                             (0x2000)
#define SOC_CAL                            (0x4000)
#define SOC_TEST                           (0x8000)


/*====================================================*/
struct __BAT_CTRL2_REG
/*====================================================*/
{
    WORD BITFLD_PADS_A                             : 2;
    WORD BITFLD_LDO_LEVEL1                         : 1;
};

#define PADS_A                             (0x0003)
#define LDO_LEVEL1                         (0x0004)


/*====================================================*/
struct __BAT_STATUS_REG
/*====================================================*/
{
    WORD BITFLD_VBAT3_STS                          : 1;
    WORD BITFLD_PON_STS                            : 1;
    WORD BITFLD_CHARGE_STS                         : 1;
    WORD BITFLD_P2_6_STATUS                        : 1;
};

#define VBAT3_STS                          (0x0001)
#define PON_STS                            (0x0002)
#define CHARGE_STS                         (0x0004)
#define P2_6_STATUS                        (0x0008)


/*====================================================*/
struct __BMC_CTRL_REG
/*====================================================*/
{
    WORD                                           : 4;
    WORD BITFLD_GAUSS_REF                          : 1;
    WORD BITFLD_RSSI_RANGE                         : 1;
    WORD BITFLD_RSSI_TDO                           : 1;
    WORD                                           : 1;
    WORD BITFLD_SIO_PD                             : 1;
    WORD                                           : 4;
    WORD BITFLD_BCNT_INH                           : 1;
};

#define GAUSS_REF                          (0x0010)
#define RSSI_RANGE                         (0x0020)
#define RSSI_TDO                           (0x0040)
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
struct __CLASSD_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_CLASSD_PD                          : 1;
    WORD BITFLD_CLASSD_F                           : 1;
    WORD BITFLD_CLASSD_REF                         : 1;
    WORD BITFLD_CLASSD_VOUT                        : 1;
    WORD BITFLD_CLASSD_CLIP                        : 3;
    WORD BITFLD_CLASSD_INT_BIT                     : 1;
    WORD BITFLD_CLASSD_DITH_D                      : 2;
    WORD BITFLD_CLASSD_DITH_A                      : 2;
    WORD BITFLD_CLASSD_MODE                        : 1;
    WORD BITFLD_CLASSD_MINT                        : 1;
    WORD BITFLD_CLASSD_MOPEN                       : 1;
    WORD BITFLD_CLASSD_POPEN                       : 1;
};

#define CLASSD_PD                          (0x0001)
#define CLASSD_F                           (0x0002)
#define CLASSD_REF                         (0x0004)
#define CLASSD_VOUT                        (0x0008)
#define CLASSD_CLIP                        (0x0070)
#define CLASSD_INT_BIT                     (0x0080)
#define CLASSD_DITH_D                      (0x0300)
#define CLASSD_DITH_A                      (0x0C00)
#define CLASSD_MODE                        (0x1000)
#define CLASSD_MINT                        (0x2000)
#define CLASSD_MOPEN                       (0x4000)
#define CLASSD_POPEN                       (0x8000)


/*====================================================*/
struct __CLASSD_BUZZER_REG
/*====================================================*/
{
    WORD BITFLD_CLASSD_BUZ_GAIN                    : 4;
    WORD BITFLD_CLASSD_BUZ_MODE                    : 1;
};

#define CLASSD_BUZ_GAIN                    (0x000F)
#define CLASSD_BUZ_MODE                    (0x0010)


/*====================================================*/
struct __CLASSD_TEST_REG
/*====================================================*/
{
    WORD BITFLD_CLASSD_SWITCH                      : 1;
    WORD BITFLD_CLASSD_RST_D                       : 1;
    WORD BITFLD_CLASSD_RST_A                       : 1;
    WORD BITFLD_CLASSD_VISIBLE                     : 1;
    WORD BITFLD_CLASSD_FORCE                       : 1;
};

#define CLASSD_SWITCH                      (0x0001)
#define CLASSD_RST_D                       (0x0002)
#define CLASSD_RST_A                       (0x0004)
#define CLASSD_VISIBLE                     (0x0008)
#define CLASSD_FORCE                       (0x0010)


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
    WORD BITFLD_HF_SEL                             : 1;
    WORD                                           : 1;
    WORD BITFLD_RFCLK_MODE0                        : 1;
    WORD BITFLD_LDO_XTAL_ON                        : 1;
    WORD BITFLD_XTAL_SUPPLY                        : 1;
    WORD BITFLD_RFCLK_MODE3                        : 1;
    WORD BITFLD_RFCLK_MODE4                        : 1;
    WORD BITFLD_AVD_XTAL_OK                        : 1;
};

#define TESTMODE_SEL                       (0x0001)
#define CP_ON                              (0x0002)
#define XDIV                               (0x0004)
#define PLL_BYPASSn                        (0x0008)
#define VCO_ON                             (0x0010)
#define LPF_SEL                            (0x0020)
#define HF_SEL                             (0x0040)
#define RFCLK_MODE0                        (0x0100)
#define LDO_XTAL_ON                        (0x0200)
#define XTAL_SUPPLY                        (0x0400)
#define RFCLK_MODE3                        (0x0800)
#define RFCLK_MODE4                        (0x1000)
#define AVD_XTAL_OK                        (0x2000)


/*====================================================*/
struct __CLK_DIV_REG
/*====================================================*/
{
    WORD BITFLD_CLK_DIV                            : 3;
};

#define CLK_DIV                            (0x0007)


/*====================================================*/
struct __CODEC_ADDA_REG
/*====================================================*/
{
    WORD BITFLD_AD_PD                              : 1;
    WORD BITFLD_DA_PD                              : 1;
    WORD BITFLD_DA_DITH_OFF                        : 1;
    WORD BITFLD_AD_DITH_OFF                        : 1;
    WORD                                           : 2;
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
#define REFINT_PD                          (0x0040)
#define ADDA_COFF                          (0x0400)
#define CODEC_AUTO_SYNC                    (0x1000)


/*====================================================*/
struct __CODEC_DIV_REG
/*====================================================*/
{
    WORD BITFLD_CODEC_DIV                          : 6;
    WORD                                           : 1;
    WORD BITFLD_CODEC_CLK_SEL                      : 1;
};

#define CODEC_DIV                          (0x003F)
#define CODEC_CLK_SEL                      (0x0080)


/*====================================================*/
struct __CODEC_LSR_REG
/*====================================================*/
{
    WORD BITFLD_LSRP_MODE                          : 2;
    WORD BITFLD_LSRP_PD                            : 1;
    WORD BITFLD_LSRN_MODE                          : 2;
    WORD BITFLD_LSRN_PD                            : 1;
    WORD                                           : 3;
    WORD BITFLD_LSREN_SE                           : 1;
    WORD BITFLD_LSR_GND_PD                         : 1;
    WORD BITFLD_LSRATT                             : 3;
};

#define LSRP_MODE                          (0x0003)
#define LSRP_PD                            (0x0004)
#define LSRN_MODE                          (0x0018)
#define LSRN_PD                            (0x0020)
#define LSREN_SE                           (0x0200)
#define LSR_GND_PD                         (0x0400)
#define LSRATT                             (0x3800)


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
    WORD BITFLD_MICN_AGND_OUT                      : 1;
    WORD BITFLD_MICH_ON                            : 1;
};

#define MIC_MODE                           (0x0003)
#define MIC_PD                             (0x0004)
#define MIC_MUTE                           (0x0008)
#define MIC_GAIN                           (0x00F0)
#define MIC_OFFCOM_SG                      (0x0100)
#define MIC_OFFCOM_ON                      (0x0200)
#define DSP_CTRL                           (0x0400)
#define MICN_AGND_OUT                      (0x0800)
#define MICH_ON                            (0x1000)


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
struct __CODEC_TONE_REG
/*====================================================*/
{
    WORD BITFLD_CID_PD                             : 1;
    WORD BITFLD_CID_PR_DIS                         : 1;
    WORD BITFLD_RNG_PD                             : 1;
    WORD BITFLD_RNG_PR_DIS                         : 1;
    WORD BITFLD_PARA_PD                            : 1;
    WORD BITFLD_PARA_PR_DIS                        : 1;
};

#define CID_PD                             (0x0001)
#define CID_PR_DIS                         (0x0002)
#define RNG_PD                             (0x0004)
#define RNG_PR_DIS                         (0x0008)
#define PARA_PD                            (0x0010)
#define PARA_PR_DIS                        (0x0020)


/*====================================================*/
struct __CODEC_VREF_REG
/*====================================================*/
{
    WORD BITFLD_VREF_PD                            : 1;
    WORD                                           : 3;
    WORD BITFLD_VBUF_INIT                          : 1;
    WORD                                           : 1;
    WORD BITFLD_VREF_BG_PD                         : 1;
    WORD BITFLD_BIAS_PD                            : 1;
};

#define VREF_PD                            (0x0001)
#define VBUF_INIT                          (0x0010)
#define VREF_BG_PD                         (0x0040)
#define BIAS_PD                            (0x0080)


/*====================================================*/
struct __DEBUG_REG
/*====================================================*/
{
    WORD BITFLD_CLK100_EDGE                        : 1;
    WORD BITFLD_CLK100_NEG                         : 1;
    WORD BITFLD_CLK100_POS                         : 1;
    WORD BITFLD_CLK100_SRC                         : 1;
    WORD BITFLD_ENV_B01                            : 1;
    WORD                                           : 2;
    WORD BITFLD_SW_RESET                           : 1;
    WORD BITFLD_MODE0_PD                           : 1;
    WORD                                           : 2;
    WORD BITFLD_OWI_CLK                            : 1;
};

#define CLK100_EDGE                        (0x0001)
#define CLK100_NEG                         (0x0002)
#define CLK100_POS                         (0x0004)
#define CLK100_SRC                         (0x0008)
#define ENV_B01                            (0x0010)
#define SW_RESET                           (0x0080)
#define MODE0_PD                           (0x0100)
#define OWI_CLK                            (0x0800)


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
    WORD BITFLD_PD1_INT                            : 1;
    WORD BITFLD_DIP_BRK_INT                        : 1;
    WORD BITFLD_PRESCALER                          : 1;
    WORD BITFLD_URST                               : 1;
};

#define DIP_INT_VEC                        (0x000F)
#define PD1_INT                            (0x0010)
#define DIP_BRK_INT                        (0x0020)
#define PRESCALER                          (0x0040)
#define URST                               (0x0080)


/*====================================================*/
struct __DIP_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_DIP_INT_VEC                        : 4;
    WORD BITFLD_PD1_INT                            : 1;
    WORD BITFLD_DIP_BRK_INT                        : 1;
    WORD BITFLD_PRESCALER                          : 1;
    WORD BITFLD_URST                               : 1;
};

#define DIP_INT_VEC                        (0x000F)
#define PD1_INT                            (0x0010)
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
    WORD BITFLD_PD1_INT                            : 1;
    WORD BITFLD_DIP_BRK                            : 1;
};

#define PRE_ACT                            (0x0002)
#define BRK_PRE_OVR                        (0x0004)
#define PD1_INT                            (0x0010)
#define DIP_BRK                            (0x0020)


/*====================================================*/
struct __DIP_SLOT_NUMBER_REG
/*====================================================*/
{
    WORD BITFLD_SLOT_CNTER                         : 5;
};

#define SLOT_CNTER                         (0x001F)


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
    WORD BITFLD_ACH0_PD                            : 1;
    WORD BITFLD_ACH1_PD                            : 1;
    WORD BITFLD_ACH2_PD                            : 1;
    WORD BITFLD_ACH3_PD                            : 1;
    WORD BITFLD_ADC_PD                             : 1;
    WORD BITFLD_CLASSDCH_PD                        : 1;
    WORD                                           : 1;
    WORD BITFLD_OVERFLOW_PD                        : 1;
    WORD BITFLD_ZC2_PD                             : 1;
    WORD BITFLD_ZC1_PD                             : 1;
    WORD                                           : 2;
    WORD BITFLD_ADPCM_PD                           : 1;
    WORD BITFLD_GDSP_PD                            : 1;
};

#define AGC_PD                             (0x0001)
#define COD_PD                             (0x0002)
#define ACH0_PD                            (0x0004)
#define ACH1_PD                            (0x0008)
#define ACH2_PD                            (0x0010)
#define ACH3_PD                            (0x0020)
#define ADC_PD                             (0x0040)
#define CLASSDCH_PD                        (0x0080)
#define OVERFLOW_PD                        (0x0200)
#define ZC2_PD                             (0x0400)
#define ZC1_PD                             (0x0800)
#define ADPCM_PD                           (0x4000)
#define GDSP_PD                            (0x8000)


/*====================================================*/
struct __DSP_CTRL2_REG
/*====================================================*/
{
    WORD BITFLD_CODEC_AD_FORM                      : 1;
    WORD BITFLD_DSP_RAM_WAIT                       : 1;
    WORD BITFLD_SBI_RAM_WAIT                       : 1;
    WORD BITFLD_DSP_PCM_SYNC                       : 1;
    WORD                                           : 4;
    WORD BITFLD_CH13_PD                            : 1;
    WORD BITFLD_CH12_PD                            : 1;
    WORD BITFLD_CH11_PD                            : 1;
    WORD BITFLD_CH10_PD                            : 1;
    WORD BITFLD_CH20_PD                            : 1;
    WORD BITFLD_CH21_PD                            : 1;
};

#define CODEC_AD_FORM                      (0x0001)
#define DSP_RAM_WAIT                       (0x0002)
#define SBI_RAM_WAIT                       (0x0004)
#define DSP_PCM_SYNC                       (0x0008)
#define CH13_PD                            (0x0100)
#define CH12_PD                            (0x0200)
#define CH11_PD                            (0x0400)
#define CH10_PD                            (0x0800)
#define CH20_PD                            (0x1000)
#define CH21_PD                            (0x2000)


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
struct __INT0_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_TIM1_INT_PRIO                      : 3;
    WORD                                           : 1;
    WORD BITFLD_CLK100_SPI2_INT_PRIO               : 3;
    WORD                                           : 1;
    WORD BITFLD_DIP_INT_PRIO                       : 3;
    WORD                                           : 1;
    WORD BITFLD_DSP_INT_PRIO                       : 3;
};

#define TIM1_INT_PRIO                      (0x0007)
#define CLK100_SPI2_INT_PRIO               (0x0070)
#define DIP_INT_PRIO                       (0x0700)
#define DSP_INT_PRIO                       (0x7000)


/*====================================================*/
struct __INT1_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_UART1_RI_INT_PRIO                  : 3;
    WORD                                           : 1;
    WORD BITFLD_UART1_TI_INT_PRIO                  : 3;
    WORD                                           : 1;
    WORD BITFLD_SPI1_AD_INT_PRIO                   : 3;
    WORD                                           : 1;
    WORD BITFLD_TIM0_INT_PRIO                      : 3;
};

#define UART1_RI_INT_PRIO                  (0x0007)
#define UART1_TI_INT_PRIO                  (0x0070)
#define SPI1_AD_INT_PRIO                   (0x0700)
#define TIM0_INT_PRIO                      (0x7000)


/*====================================================*/
struct __INT2_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_ACCESS_INT_PRIO                    : 3;
    WORD                                           : 1;
    WORD BITFLD_KEYB_INT_PRIO                      : 3;
    WORD                                           : 1;
    WORD BITFLD_UART2_RI_TI_INT_PRIO               : 3;
    WORD                                           : 1;
    WORD BITFLD_CT_CLASSD_INT_PRIO                 : 3;
};

#define ACCESS_INT_PRIO                    (0x0007)
#define KEYB_INT_PRIO                      (0x0070)
#define UART2_RI_TI_INT_PRIO               (0x0700)
#define CT_CLASSD_INT_PRIO                 (0x7000)


/*====================================================*/
struct __LED_CTRL_REG
/*====================================================*/
{
    WORD                                           : 2;
    WORD BITFLD_LED2_MODE                          : 2;
    WORD BITFLD_LED1_MODE                          : 2;
    WORD BITFLD_LEDBIAS_SEL                        : 2;
};

#define LED2_MODE                          (0x000C)
#define LED1_MODE                          (0x0030)
#define LEDBIAS_SEL                        (0x00C0)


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
struct __PCM10_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_MASTER                             : 1;
    WORD BITFLD_DATA_FORM                          : 1;
    WORD BITFLD_PCM_CLK_FREQ                       : 1;
};

#define MASTER                             (0x0001)
#define DATA_FORM                          (0x0002)
#define PCM_CLK_FREQ                       (0x0004)


/*====================================================*/
struct __PCM11_CTRL_REG
/*====================================================*/
{
    WORD                                           : 13;
    WORD BITFLD_PCM_FSC0LEN                        : 2;
    WORD BITFLD_PCM_FSC0DEL                        : 1;
};

#define PCM_FSC0LEN                        (0x6000)
#define PCM_FSC0DEL                        (0x8000)


/*====================================================*/
struct __PCM20_CTRL_REG
/*====================================================*/
{
    WORD                                           : 1;
    WORD BITFLD_DATA_FORM                          : 1;
};

#define DATA_FORM                          (0x0002)


/*====================================================*/
struct __PCM21_CTRL_REG
/*====================================================*/
{
    WORD                                           : 13;
    WORD BITFLD_PCM_FSC0LEN                        : 2;
    WORD BITFLD_PCM_FSC0DEL                        : 1;
};

#define PCM_FSC0LEN                        (0x6000)
#define PCM_FSC0DEL                        (0x8000)


/*====================================================*/
struct __PCS_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_WR                                 : 3;
};

#define WR                                 (0x0007)


/*====================================================*/
struct __PER_DIV_REG
/*====================================================*/
{
    WORD BITFLD_PER_DIV                            : 6;
    WORD BITFLD_PERDIV8                            : 1;
    WORD BITFLD_PER_CLK_SEL                        : 1;
};

#define PER_DIV                            (0x003F)
#define PERDIV8                            (0x0040)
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
struct __P0_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DATA                          : 1;
    WORD BITFLD_Px_1_DATA                          : 1;
    WORD BITFLD_Px_2_DATA                          : 1;
    WORD BITFLD_Px_3_DATA                          : 1;
    WORD BITFLD_Px_4_DATA                          : 1;
    WORD BITFLD_Px_5_DATA                          : 1;
    WORD BITFLD_Px_6_DATA                          : 1;
    WORD BITFLD_Px_7_DATA                          : 1;
};

#define Px_0_DATA                          (0x0001)
#define Px_1_DATA                          (0x0002)
#define Px_2_DATA                          (0x0004)
#define Px_3_DATA                          (0x0008)
#define Px_4_DATA                          (0x0010)
#define Px_5_DATA                          (0x0020)
#define Px_6_DATA                          (0x0040)
#define Px_7_DATA                          (0x0080)


/*====================================================*/
struct __P1_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DATA                          : 1;
    WORD BITFLD_Px_1_DATA                          : 1;
    WORD BITFLD_Px_2_DATA                          : 1;
    WORD BITFLD_Px_3_DATA                          : 1;
    WORD BITFLD_Px_4_DATA                          : 1;
    WORD BITFLD_Px_5_DATA                          : 1;
    WORD BITFLD_Px_6_DATA                          : 1;
    WORD BITFLD_Px_7_DATA                          : 1;
};

#define Px_0_DATA                          (0x0001)
#define Px_1_DATA                          (0x0002)
#define Px_2_DATA                          (0x0004)
#define Px_3_DATA                          (0x0008)
#define Px_4_DATA                          (0x0010)
#define Px_5_DATA                          (0x0020)
#define Px_6_DATA                          (0x0040)
#define Px_7_DATA                          (0x0080)


/*====================================================*/
struct __P2_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DATA                          : 1;
    WORD BITFLD_Px_1_DATA                          : 1;
    WORD BITFLD_Px_2_DATA                          : 1;
    WORD BITFLD_Px_3_DATA                          : 1;
    WORD BITFLD_Px_4_DATA                          : 1;
    WORD BITFLD_Px_5_DATA                          : 1;
    WORD BITFLD_Px_6_DATA                          : 1;
    WORD BITFLD_Px_7_DATA                          : 1;
};

#define Px_0_DATA                          (0x0001)
#define Px_1_DATA                          (0x0002)
#define Px_2_DATA                          (0x0004)
#define Px_3_DATA                          (0x0008)
#define Px_4_DATA                          (0x0010)
#define Px_5_DATA                          (0x0020)
#define Px_6_DATA                          (0x0040)
#define Px_7_DATA                          (0x0080)


/*====================================================*/
struct __P3_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DATA                          : 1;
    WORD BITFLD_Px_1_DATA                          : 1;
    WORD BITFLD_Px_2_DATA                          : 1;
    WORD BITFLD_Px_3_DATA                          : 1;
    WORD BITFLD_Px_4_DATA                          : 1;
    WORD BITFLD_Px_5_DATA                          : 1;
    WORD BITFLD_Px_6_DATA                          : 1;
    WORD BITFLD_Px_7_DATA                          : 1;
};

#define Px_0_DATA                          (0x0001)
#define Px_1_DATA                          (0x0002)
#define Px_2_DATA                          (0x0004)
#define Px_3_DATA                          (0x0008)
#define Px_4_DATA                          (0x0010)
#define Px_5_DATA                          (0x0020)
#define Px_6_DATA                          (0x0040)
#define Px_7_DATA                          (0x0080)


/*====================================================*/
struct __P4_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DATA                          : 1;
    WORD BITFLD_Px_1_DATA                          : 1;
    WORD BITFLD_Px_2_DATA                          : 1;
    WORD BITFLD_Px_3_DATA                          : 1;
    WORD BITFLD_Px_4_DATA                          : 1;
    WORD BITFLD_Px_5_DATA                          : 1;
    WORD BITFLD_Px_6_DATA                          : 1;
    WORD BITFLD_Px_7_DATA                          : 1;
};

#define Px_0_DATA                          (0x0001)
#define Px_1_DATA                          (0x0002)
#define Px_2_DATA                          (0x0004)
#define Px_3_DATA                          (0x0008)
#define Px_4_DATA                          (0x0010)
#define Px_5_DATA                          (0x0020)
#define Px_6_DATA                          (0x0040)
#define Px_7_DATA                          (0x0080)


/*====================================================*/
struct __P5_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DATA                          : 1;
    WORD BITFLD_Px_1_DATA                          : 1;
    WORD BITFLD_Px_2_DATA                          : 1;
    WORD BITFLD_Px_3_DATA                          : 1;
    WORD BITFLD_Px_4_DATA                          : 1;
    WORD BITFLD_Px_5_DATA                          : 1;
    WORD BITFLD_Px_6_DATA                          : 1;
    WORD BITFLD_Px_7_DATA                          : 1;
};

#define Px_0_DATA                          (0x0001)
#define Px_1_DATA                          (0x0002)
#define Px_2_DATA                          (0x0004)
#define Px_3_DATA                          (0x0008)
#define Px_4_DATA                          (0x0010)
#define Px_5_DATA                          (0x0020)
#define Px_6_DATA                          (0x0040)
#define Px_7_DATA                          (0x0080)


/*====================================================*/
struct __P0_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_SET                           : 1;
    WORD BITFLD_Px_1_SET                           : 1;
    WORD BITFLD_Px_2_SET                           : 1;
    WORD BITFLD_Px_3_SET                           : 1;
    WORD BITFLD_Px_4_SET                           : 1;
    WORD BITFLD_Px_5_SET                           : 1;
    WORD BITFLD_Px_6_SET                           : 1;
    WORD BITFLD_Px_7_SET                           : 1;
};

#define Px_0_SET                           (0x0001)
#define Px_1_SET                           (0x0002)
#define Px_2_SET                           (0x0004)
#define Px_3_SET                           (0x0008)
#define Px_4_SET                           (0x0010)
#define Px_5_SET                           (0x0020)
#define Px_6_SET                           (0x0040)
#define Px_7_SET                           (0x0080)


/*====================================================*/
struct __P1_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_SET                           : 1;
    WORD BITFLD_Px_1_SET                           : 1;
    WORD BITFLD_Px_2_SET                           : 1;
    WORD BITFLD_Px_3_SET                           : 1;
    WORD BITFLD_Px_4_SET                           : 1;
    WORD BITFLD_Px_5_SET                           : 1;
    WORD BITFLD_Px_6_SET                           : 1;
    WORD BITFLD_Px_7_SET                           : 1;
};

#define Px_0_SET                           (0x0001)
#define Px_1_SET                           (0x0002)
#define Px_2_SET                           (0x0004)
#define Px_3_SET                           (0x0008)
#define Px_4_SET                           (0x0010)
#define Px_5_SET                           (0x0020)
#define Px_6_SET                           (0x0040)
#define Px_7_SET                           (0x0080)


/*====================================================*/
struct __P2_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_SET                           : 1;
    WORD BITFLD_Px_1_SET                           : 1;
    WORD BITFLD_Px_2_SET                           : 1;
    WORD BITFLD_Px_3_SET                           : 1;
    WORD BITFLD_Px_4_SET                           : 1;
    WORD BITFLD_Px_5_SET                           : 1;
    WORD BITFLD_Px_6_SET                           : 1;
    WORD BITFLD_Px_7_SET                           : 1;
};

#define Px_0_SET                           (0x0001)
#define Px_1_SET                           (0x0002)
#define Px_2_SET                           (0x0004)
#define Px_3_SET                           (0x0008)
#define Px_4_SET                           (0x0010)
#define Px_5_SET                           (0x0020)
#define Px_6_SET                           (0x0040)
#define Px_7_SET                           (0x0080)


/*====================================================*/
struct __P3_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_SET                           : 1;
    WORD BITFLD_Px_1_SET                           : 1;
    WORD BITFLD_Px_2_SET                           : 1;
    WORD BITFLD_Px_3_SET                           : 1;
    WORD BITFLD_Px_4_SET                           : 1;
    WORD BITFLD_Px_5_SET                           : 1;
    WORD BITFLD_Px_6_SET                           : 1;
    WORD BITFLD_Px_7_SET                           : 1;
};

#define Px_0_SET                           (0x0001)
#define Px_1_SET                           (0x0002)
#define Px_2_SET                           (0x0004)
#define Px_3_SET                           (0x0008)
#define Px_4_SET                           (0x0010)
#define Px_5_SET                           (0x0020)
#define Px_6_SET                           (0x0040)
#define Px_7_SET                           (0x0080)


/*====================================================*/
struct __P4_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_SET                           : 1;
    WORD BITFLD_Px_1_SET                           : 1;
    WORD BITFLD_Px_2_SET                           : 1;
    WORD BITFLD_Px_3_SET                           : 1;
    WORD BITFLD_Px_4_SET                           : 1;
    WORD BITFLD_Px_5_SET                           : 1;
    WORD BITFLD_Px_6_SET                           : 1;
    WORD BITFLD_Px_7_SET                           : 1;
};

#define Px_0_SET                           (0x0001)
#define Px_1_SET                           (0x0002)
#define Px_2_SET                           (0x0004)
#define Px_3_SET                           (0x0008)
#define Px_4_SET                           (0x0010)
#define Px_5_SET                           (0x0020)
#define Px_6_SET                           (0x0040)
#define Px_7_SET                           (0x0080)


/*====================================================*/
struct __P5_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_SET                           : 1;
    WORD BITFLD_Px_1_SET                           : 1;
    WORD BITFLD_Px_2_SET                           : 1;
    WORD BITFLD_Px_3_SET                           : 1;
    WORD BITFLD_Px_4_SET                           : 1;
    WORD BITFLD_Px_5_SET                           : 1;
    WORD BITFLD_Px_6_SET                           : 1;
    WORD BITFLD_Px_7_SET                           : 1;
};

#define Px_0_SET                           (0x0001)
#define Px_1_SET                           (0x0002)
#define Px_2_SET                           (0x0004)
#define Px_3_SET                           (0x0008)
#define Px_4_SET                           (0x0010)
#define Px_5_SET                           (0x0020)
#define Px_6_SET                           (0x0040)
#define Px_7_SET                           (0x0080)


/*====================================================*/
struct __P0_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_RESET                         : 1;
    WORD BITFLD_Px_1_RESET                         : 1;
    WORD BITFLD_Px_2_RESET                         : 1;
    WORD BITFLD_Px_3_RESET                         : 1;
    WORD BITFLD_Px_4_RESET                         : 1;
    WORD BITFLD_Px_5_RESET                         : 1;
    WORD BITFLD_Px_6_RESET                         : 1;
    WORD BITFLD_Px_7_RESET                         : 1;
};

#define Px_0_RESET                         (0x0001)
#define Px_1_RESET                         (0x0002)
#define Px_2_RESET                         (0x0004)
#define Px_3_RESET                         (0x0008)
#define Px_4_RESET                         (0x0010)
#define Px_5_RESET                         (0x0020)
#define Px_6_RESET                         (0x0040)
#define Px_7_RESET                         (0x0080)


/*====================================================*/
struct __P1_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_RESET                         : 1;
    WORD BITFLD_Px_1_RESET                         : 1;
    WORD BITFLD_Px_2_RESET                         : 1;
    WORD BITFLD_Px_3_RESET                         : 1;
    WORD BITFLD_Px_4_RESET                         : 1;
    WORD BITFLD_Px_5_RESET                         : 1;
    WORD BITFLD_Px_6_RESET                         : 1;
    WORD BITFLD_Px_7_RESET                         : 1;
};

#define Px_0_RESET                         (0x0001)
#define Px_1_RESET                         (0x0002)
#define Px_2_RESET                         (0x0004)
#define Px_3_RESET                         (0x0008)
#define Px_4_RESET                         (0x0010)
#define Px_5_RESET                         (0x0020)
#define Px_6_RESET                         (0x0040)
#define Px_7_RESET                         (0x0080)


/*====================================================*/
struct __P2_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_RESET                         : 1;
    WORD BITFLD_Px_1_RESET                         : 1;
    WORD BITFLD_Px_2_RESET                         : 1;
    WORD BITFLD_Px_3_RESET                         : 1;
    WORD BITFLD_Px_4_RESET                         : 1;
    WORD BITFLD_Px_5_RESET                         : 1;
    WORD BITFLD_Px_6_RESET                         : 1;
    WORD BITFLD_Px_7_RESET                         : 1;
};

#define Px_0_RESET                         (0x0001)
#define Px_1_RESET                         (0x0002)
#define Px_2_RESET                         (0x0004)
#define Px_3_RESET                         (0x0008)
#define Px_4_RESET                         (0x0010)
#define Px_5_RESET                         (0x0020)
#define Px_6_RESET                         (0x0040)
#define Px_7_RESET                         (0x0080)


/*====================================================*/
struct __P3_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_RESET                         : 1;
    WORD BITFLD_Px_1_RESET                         : 1;
    WORD BITFLD_Px_2_RESET                         : 1;
    WORD BITFLD_Px_3_RESET                         : 1;
    WORD BITFLD_Px_4_RESET                         : 1;
    WORD BITFLD_Px_5_RESET                         : 1;
    WORD BITFLD_Px_6_RESET                         : 1;
    WORD BITFLD_Px_7_RESET                         : 1;
};

#define Px_0_RESET                         (0x0001)
#define Px_1_RESET                         (0x0002)
#define Px_2_RESET                         (0x0004)
#define Px_3_RESET                         (0x0008)
#define Px_4_RESET                         (0x0010)
#define Px_5_RESET                         (0x0020)
#define Px_6_RESET                         (0x0040)
#define Px_7_RESET                         (0x0080)


/*====================================================*/
struct __P4_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_RESET                         : 1;
    WORD BITFLD_Px_1_RESET                         : 1;
    WORD BITFLD_Px_2_RESET                         : 1;
    WORD BITFLD_Px_3_RESET                         : 1;
    WORD BITFLD_Px_4_RESET                         : 1;
    WORD BITFLD_Px_5_RESET                         : 1;
    WORD BITFLD_Px_6_RESET                         : 1;
    WORD BITFLD_Px_7_RESET                         : 1;
};

#define Px_0_RESET                         (0x0001)
#define Px_1_RESET                         (0x0002)
#define Px_2_RESET                         (0x0004)
#define Px_3_RESET                         (0x0008)
#define Px_4_RESET                         (0x0010)
#define Px_5_RESET                         (0x0020)
#define Px_6_RESET                         (0x0040)
#define Px_7_RESET                         (0x0080)


/*====================================================*/
struct __P5_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_RESET                         : 1;
    WORD BITFLD_Px_1_RESET                         : 1;
    WORD BITFLD_Px_2_RESET                         : 1;
    WORD BITFLD_Px_3_RESET                         : 1;
    WORD BITFLD_Px_4_RESET                         : 1;
    WORD BITFLD_Px_5_RESET                         : 1;
    WORD BITFLD_Px_6_RESET                         : 1;
    WORD BITFLD_Px_7_RESET                         : 1;
};

#define Px_0_RESET                         (0x0001)
#define Px_1_RESET                         (0x0002)
#define Px_2_RESET                         (0x0004)
#define Px_3_RESET                         (0x0008)
#define Px_4_RESET                         (0x0010)
#define Px_5_RESET                         (0x0020)
#define Px_6_RESET                         (0x0040)
#define Px_7_RESET                         (0x0080)


/*====================================================*/
struct __P0_DIR_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DIR                           : 1;
    WORD BITFLD_Px_1_DIR                           : 1;
    WORD BITFLD_Px_2_DIR                           : 1;
    WORD BITFLD_Px_3_DIR                           : 1;
    WORD BITFLD_Px_4_DIR                           : 1;
    WORD BITFLD_Px_5_DIR                           : 1;
    WORD BITFLD_Px_6_DIR                           : 1;
    WORD BITFLD_Px_7_DIR                           : 1;
};

#define Px_0_DIR                           (0x0001)
#define Px_1_DIR                           (0x0002)
#define Px_2_DIR                           (0x0004)
#define Px_3_DIR                           (0x0008)
#define Px_4_DIR                           (0x0010)
#define Px_5_DIR                           (0x0020)
#define Px_6_DIR                           (0x0040)
#define Px_7_DIR                           (0x0080)


/*====================================================*/
struct __P1_DIR_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DIR                           : 1;
    WORD BITFLD_Px_1_DIR                           : 1;
    WORD BITFLD_Px_2_DIR                           : 1;
    WORD BITFLD_Px_3_DIR                           : 1;
    WORD BITFLD_Px_4_DIR                           : 1;
    WORD BITFLD_Px_5_DIR                           : 1;
    WORD BITFLD_Px_6_DIR                           : 1;
    WORD BITFLD_Px_7_DIR                           : 1;
};

#define Px_0_DIR                           (0x0001)
#define Px_1_DIR                           (0x0002)
#define Px_2_DIR                           (0x0004)
#define Px_3_DIR                           (0x0008)
#define Px_4_DIR                           (0x0010)
#define Px_5_DIR                           (0x0020)
#define Px_6_DIR                           (0x0040)
#define Px_7_DIR                           (0x0080)


/*====================================================*/
struct __P2_DIR_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DIR                           : 1;
    WORD BITFLD_Px_1_DIR                           : 1;
    WORD BITFLD_Px_2_DIR                           : 1;
    WORD BITFLD_Px_3_DIR                           : 1;
    WORD BITFLD_Px_4_DIR                           : 1;
    WORD BITFLD_Px_5_DIR                           : 1;
    WORD BITFLD_Px_6_DIR                           : 1;
    WORD BITFLD_Px_7_DIR                           : 1;
};

#define Px_0_DIR                           (0x0001)
#define Px_1_DIR                           (0x0002)
#define Px_2_DIR                           (0x0004)
#define Px_3_DIR                           (0x0008)
#define Px_4_DIR                           (0x0010)
#define Px_5_DIR                           (0x0020)
#define Px_6_DIR                           (0x0040)
#define Px_7_DIR                           (0x0080)


/*====================================================*/
struct __P3_DIR_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DIR                           : 1;
    WORD BITFLD_Px_1_DIR                           : 1;
    WORD BITFLD_Px_2_DIR                           : 1;
    WORD BITFLD_Px_3_DIR                           : 1;
    WORD BITFLD_Px_4_DIR                           : 1;
    WORD BITFLD_Px_5_DIR                           : 1;
    WORD BITFLD_Px_6_DIR                           : 1;
    WORD BITFLD_Px_7_DIR                           : 1;
};

#define Px_0_DIR                           (0x0001)
#define Px_1_DIR                           (0x0002)
#define Px_2_DIR                           (0x0004)
#define Px_3_DIR                           (0x0008)
#define Px_4_DIR                           (0x0010)
#define Px_5_DIR                           (0x0020)
#define Px_6_DIR                           (0x0040)
#define Px_7_DIR                           (0x0080)


/*====================================================*/
struct __P4_DIR_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DIR                           : 1;
    WORD BITFLD_Px_1_DIR                           : 1;
    WORD BITFLD_Px_2_DIR                           : 1;
    WORD BITFLD_Px_3_DIR                           : 1;
    WORD BITFLD_Px_4_DIR                           : 1;
    WORD BITFLD_Px_5_DIR                           : 1;
    WORD BITFLD_Px_6_DIR                           : 1;
    WORD BITFLD_Px_7_DIR                           : 1;
};

#define Px_0_DIR                           (0x0001)
#define Px_1_DIR                           (0x0002)
#define Px_2_DIR                           (0x0004)
#define Px_3_DIR                           (0x0008)
#define Px_4_DIR                           (0x0010)
#define Px_5_DIR                           (0x0020)
#define Px_6_DIR                           (0x0040)
#define Px_7_DIR                           (0x0080)


/*====================================================*/
struct __P5_DIR_REG
/*====================================================*/
{
    WORD BITFLD_Px_0_DIR                           : 1;
    WORD BITFLD_Px_1_DIR                           : 1;
    WORD BITFLD_Px_2_DIR                           : 1;
    WORD BITFLD_Px_3_DIR                           : 1;
    WORD BITFLD_Px_4_DIR                           : 1;
    WORD BITFLD_Px_5_DIR                           : 1;
    WORD BITFLD_Px_6_DIR                           : 1;
    WORD BITFLD_Px_7_DIR                           : 1;
};

#define Px_0_DIR                           (0x0001)
#define Px_1_DIR                           (0x0002)
#define Px_2_DIR                           (0x0004)
#define Px_3_DIR                           (0x0008)
#define Px_4_DIR                           (0x0010)
#define Px_5_DIR                           (0x0020)
#define Px_6_DIR                           (0x0040)
#define Px_7_DIR                           (0x0080)


/*====================================================*/
struct __P0_MODE_REG
/*====================================================*/
{
    WORD BITFLD_P0_0_MODE                          : 2;
    WORD BITFLD_P0_34_MODE                         : 2;
    WORD BITFLD_P0_5_MODE                          : 1;
    WORD BITFLD_P0_6_MODE                          : 1;
};

#define P0_0_MODE                          (0x0003)
#define P0_34_MODE                         (0x000C)
#define P0_5_MODE                          (0x0010)
#define P0_6_MODE                          (0x0020)


/*====================================================*/
struct __P0_ENV_REG
/*====================================================*/
{
    WORD BITFLD_BOOT                               : 1;
    WORD BITFLD_ENV_REG_1                          : 1;
    WORD BITFLD_ENV_SDI                            : 1;
    WORD BITFLD_ENV_REG_7_3                        : 5;
};

#define BOOT                               (0x0001)
#define ENV_REG_1                          (0x0002)
#define ENV_SDI                            (0x0004)
#define ENV_REG_7_3                        (0x00F8)


/*====================================================*/
struct __P1_MODE_REG
/*====================================================*/
{
    WORD                                           : 2;
    WORD BITFLD_P1_2_MODE                          : 1;
    WORD BITFLD_P1_3_MODE                          : 2;
    WORD BITFLD_P1_4_MODE                          : 2;
    WORD BITFLD_P1_5_MODE                          : 1;
};

#define P1_2_MODE                          (0x0004)
#define P1_3_MODE                          (0x0018)
#define P1_4_MODE                          (0x0060)
#define P1_5_MODE                          (0x0080)


/*====================================================*/
struct __P1_INT_EN_REG
/*====================================================*/
{
    WORD BITFLD_P10_INT_EN                         : 1;
    WORD BITFLD_P11_INT_EN                         : 1;
    WORD BITFLD_P12_INT_EN                         : 1;
    WORD BITFLD_P13_INT_EN                         : 1;
    WORD BITFLD_P14_INT_EN                         : 1;
    WORD BITFLD_P15_INT_EN                         : 1;
    WORD BITFLD_P16_INT_EN                         : 1;
    WORD BITFLD_P17_INT_EN                         : 1;
    WORD                                           : 3;
    WORD BITFLD_P12_CTRL                           : 3;
    WORD BITFLD_DREQ1_CTRL                         : 2;
};

#define P10_INT_EN                         (0x0001)
#define P11_INT_EN                         (0x0002)
#define P12_INT_EN                         (0x0004)
#define P13_INT_EN                         (0x0008)
#define P14_INT_EN                         (0x0010)
#define P15_INT_EN                         (0x0020)
#define P16_INT_EN                         (0x0040)
#define P17_INT_EN                         (0x0080)
#define P12_CTRL                           (0x3800)
#define DREQ1_CTRL                         (0xC000)


/*====================================================*/
struct __P1_DEBOUNCE_REG
/*====================================================*/
{
    WORD BITFLD_BOUNCE_2_0                         : 3;
    WORD                                           : 3;
    WORD BITFLD_PON_CTRL                           : 1;
    WORD BITFLD_CHARGE_CTRL                        : 1;
};

#define BOUNCE_2_0                         (0x0007)
#define PON_CTRL                           (0x0040)
#define CHARGE_CTRL                        (0x0080)


/*====================================================*/
struct __P2_MODE_REG
/*====================================================*/
{
    WORD BITFLD_P2_0_MODE                          : 3;
    WORD BITFLD_P2_1_MODE                          : 2;
    WORD BITFLD_P2_2_MODE                          : 1;
    WORD BITFLD_P2_45_MODE                         : 1;
    WORD BITFLD_P2_1_TIM2                          : 1;
    WORD BITFLD_P2_7_MODE                          : 1;
    WORD BITFLD_P2_3_MODE                          : 1;
};

#define P2_0_MODE                          (0x0007)
#define P2_1_MODE                          (0x0018)
#define P2_2_MODE                          (0x0020)
#define P2_45_MODE                         (0x0040)
#define P2_1_TIM2                          (0x0080)
#define P2_7_MODE                          (0x0100)
#define P2_3_MODE                          (0x0200)


/*====================================================*/
struct __P3_MODE_REG
/*====================================================*/
{
    WORD BITFLD_P3_0_MODE                          : 1;
    WORD BITFLD_P3_1_MODE                          : 1;
    WORD BITFLD_P3_2_MODE                          : 1;
    WORD BITFLD_P3_3_MODE                          : 2;
    WORD BITFLD_P3_4_MODE                          : 2;
    WORD BITFLD_P3_5_MODE                          : 2;
    WORD BITFLD_P3_6_MODE                          : 2;
    WORD BITFLD_P3_7_MODE                          : 2;
};

#define P3_0_MODE                          (0x0001)
#define P3_1_MODE                          (0x0002)
#define P3_2_MODE                          (0x0004)
#define P3_3_MODE                          (0x0018)
#define P3_4_MODE                          (0x0060)
#define P3_5_MODE                          (0x0180)
#define P3_6_MODE                          (0x0600)
#define P3_7_MODE                          (0x1800)


/*====================================================*/
struct __P5_MODE_REG
/*====================================================*/
{
    WORD BITFLD_P5_0_MODE                          : 2;
    WORD BITFLD_P5_1_MODE                          : 2;
    WORD BITFLD_P5_2_MODE                          : 2;
    WORD BITFLD_P5_3_MODE                          : 2;
    WORD BITFLD_P5_4_MODE                          : 2;
    WORD BITFLD_P5_5_MODE                          : 2;
};

#define P5_0_MODE                          (0x0003)
#define P5_1_MODE                          (0x000C)
#define P5_2_MODE                          (0x0030)
#define P5_3_MODE                          (0x00C0)
#define P5_4_MODE                          (0x0300)
#define P5_5_MODE                          (0x0C00)


/*====================================================*/
struct __RESET_FREEZE_REG
/*====================================================*/
{
    WORD BITFLD_FRZ_DIP                            : 1;
    WORD BITFLD_FRZ_TIM0                           : 1;
    WORD BITFLD_FRZ_TIM1                           : 1;
    WORD BITFLD_FRZ_WDOG                           : 1;
    WORD BITFLD_FRZ_DMA0                           : 1;
    WORD BITFLD_FRZ_DMA1                           : 1;
    WORD BITFLD_FRZ_DMA2                           : 1;
    WORD BITFLD_FRZ_DMA3                           : 1;
};

#define FRZ_DIP                            (0x0001)
#define FRZ_TIM0                           (0x0002)
#define FRZ_TIM1                           (0x0004)
#define FRZ_WDOG                           (0x0008)
#define FRZ_DMA0                           (0x0010)
#define FRZ_DMA1                           (0x0020)
#define FRZ_DMA2                           (0x0040)
#define FRZ_DMA3                           (0x0080)

#define ACCESS_INT_PEND                    (0x0001)
#define KEYB_INT_PEND                      (0x0002)
#define UART2_RI_TI_INT_PEND               (0x0004)
#define CT_CLASSD_INT_PEND                 (0x0008)
#define UART1_RI_INT_PEND                  (0x0010)
#define UART1_TI_INT_PEND                  (0x0020)
#define SPI1_AD_INT_PEND                   (0x0040)
#define TIM0_INT_PEND                      (0x0080)
#define TIM1_INT_PEND                      (0x0100)
#define CLK100_SPI2_INT_PEND               (0x0200)
#define DIP_INT_PEND                       (0x0400)
#define DSP_INT_PEND                       (0x0800)


/*====================================================*/
struct __SET_FREEZE_REG
/*====================================================*/
{
    WORD BITFLD_FRZ_DIP                            : 1;
    WORD BITFLD_FRZ_TIM0                           : 1;
    WORD BITFLD_FRZ_TIM1                           : 1;
    WORD BITFLD_FRZ_WDOG                           : 1;
    WORD BITFLD_FRZ_DMA0                           : 1;
    WORD BITFLD_FRZ_DMA1                           : 1;
    WORD BITFLD_FRZ_DMA2                           : 1;
    WORD BITFLD_FRZ_DMA3                           : 1;
};

#define FRZ_DIP                            (0x0001)
#define FRZ_TIM0                           (0x0002)
#define FRZ_TIM1                           (0x0004)
#define FRZ_WDOG                           (0x0008)
#define FRZ_DMA0                           (0x0010)
#define FRZ_DMA1                           (0x0020)
#define FRZ_DMA2                           (0x0040)
#define FRZ_DMA3                           (0x0080)

#define ACCESS_INT_PEND                    (0x0001)
#define KEYB_INT_PEND                      (0x0002)
#define UART2_RI_TI_INT_PEND               (0x0004)
#define CT_CLASSD_INT_PEND                 (0x0008)
#define UART1_RI_INT_PEND                  (0x0010)
#define UART1_TI_INT_PEND                  (0x0020)
#define SPI1_AD_INT_PEND                   (0x0040)
#define TIM0_INT_PEND                      (0x0080)
#define TIM1_INT_PEND                      (0x0100)
#define CLK100_SPI2_INT_PEND               (0x0200)
#define DIP_INT_PEND                       (0x0400)
#define DSP_INT_PEND                       (0x0800)


/*====================================================*/
struct __SPI1_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_SPI_ON                             : 1;
    WORD BITFLD_SPI_PHA                            : 1;
    WORD BITFLD_SPI_POL                            : 1;
    WORD BITFLD_SPI_CLK                            : 2;
    WORD BITFLD_SPI_DO                             : 1;
    WORD BITFLD_SPI_SMN                            : 1;
    WORD BITFLD_SPI_WORD                           : 2;
    WORD BITFLD_SPI_RST                            : 1;
    WORD BITFLD_SPI_FORCE_DO                       : 1;
    WORD BITFLD_SPI_TXH                            : 1;
    WORD BITFLD_SPI_DI                             : 1;
    WORD BITFLD_SPI_INT_BIT                        : 1;
    WORD BITFLD_SPI_MINT                           : 1;
    WORD BITFLD_SPI_EN_CTRL                        : 1;
};

#define SPI_ON                             (0x0001)
#define SPI_PHA                            (0x0002)
#define SPI_POL                            (0x0004)
#define SPI_CLK                            (0x0018)
#define SPI_DO                             (0x0020)
#define SPI_SMN                            (0x0040)
#define SPI_WORD                           (0x0180)
#define SPI_RST                            (0x0200)
#define SPI_FORCE_DO                       (0x0400)
#define SPI_TXH                            (0x0800)
#define SPI_DI                             (0x1000)
#define SPI_INT_BIT                        (0x2000)
#define SPI_MINT                           (0x4000)
#define SPI_EN_CTRL                        (0x8000)


/*====================================================*/
struct __SPI2_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_SPI_ON                             : 1;
    WORD BITFLD_SPI_PHA                            : 1;
    WORD BITFLD_SPI_POL                            : 1;
    WORD BITFLD_SPI_CLK                            : 2;
    WORD BITFLD_SPI_DO                             : 1;
    WORD BITFLD_SPI_SMN                            : 1;
    WORD BITFLD_SPI_WORD                           : 2;
    WORD BITFLD_SPI_RST                            : 1;
    WORD BITFLD_SPI_FORCE_DO                       : 1;
    WORD BITFLD_SPI_TXH                            : 1;
    WORD BITFLD_SPI_DI                             : 1;
    WORD BITFLD_SPI_INT_BIT                        : 1;
    WORD BITFLD_SPI_MINT                           : 1;
    WORD BITFLD_SPI_EN_CTRL                        : 1;
};

#define SPI_ON                             (0x0001)
#define SPI_PHA                            (0x0002)
#define SPI_POL                            (0x0004)
#define SPI_CLK                            (0x0018)
#define SPI_DO                             (0x0020)
#define SPI_SMN                            (0x0040)
#define SPI_WORD                           (0x0180)
#define SPI_RST                            (0x0200)
#define SPI_FORCE_DO                       (0x0400)
#define SPI_TXH                            (0x0800)
#define SPI_DI                             (0x1000)
#define SPI_INT_BIT                        (0x2000)
#define SPI_MINT                           (0x4000)
#define SPI_EN_CTRL                        (0x8000)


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
    WORD BITFLD_TIM0_CTRL                          : 1;
    WORD BITFLD_TIM1_CTRL                          : 1;
    WORD BITFLD_CLK_CTRL0                          : 1;
    WORD BITFLD_CLK_CTRL1                          : 1;
    WORD BITFLD_WDOG_CTRL                          : 1;
    WORD BITFLD_TIM1_MODE                          : 1;
    WORD BITFLD_CLK_DIV8                           : 1;
    WORD BITFLD_TIM2_CTRL                          : 1;
    WORD BITFLD_CLK_CTRL2                          : 1;
};

#define TIM0_CTRL                          (0x0001)
#define TIM1_CTRL                          (0x0002)
#define CLK_CTRL0                          (0x0004)
#define CLK_CTRL1                          (0x0008)
#define WDOG_CTRL                          (0x0010)
#define TIM1_MODE                          (0x0020)
#define CLK_DIV8                           (0x0040)
#define TIM2_CTRL                          (0x0080)
#define CLK_CTRL2                          (0x0100)


/*====================================================*/
struct __TONE_CTRL1_REG
/*====================================================*/
{
    WORD BITFLD_GATESRC1                           : 2;
    WORD BITFLD_CLKSRC1                            : 2;
    WORD BITFLD_TIMER_RELOAD1                      : 4;
    WORD BITFLD_CT1_INT                            : 1;
    WORD BITFLD_MCT1_INT                           : 1;
};

#define GATESRC1                           (0x0003)
#define CLKSRC1                            (0x000C)
#define TIMER_RELOAD1                      (0x00F0)
#define CT1_INT                            (0x0100)
#define MCT1_INT                           (0x0200)


/*====================================================*/
struct __TONE_CTRL2_REG
/*====================================================*/
{
    WORD BITFLD_GATESRC2                           : 2;
    WORD BITFLD_CLKSRC2                            : 2;
    WORD BITFLD_TIMER_RELOAD2                      : 4;
    WORD BITFLD_CT2_INT                            : 1;
    WORD BITFLD_MCT2_INT                           : 1;
};

#define GATESRC2                           (0x0003)
#define CLKSRC2                            (0x000C)
#define TIMER_RELOAD2                      (0x00F0)
#define CT2_INT                            (0x0100)
#define MCT2_INT                           (0x0200)


/*====================================================*/
struct __UART1_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_UART_REN                           : 1;
    WORD BITFLD_UART_TEN                           : 1;
    WORD BITFLD_BAUDRATE                           : 3;
    WORD BITFLD_TI                                 : 1;
    WORD BITFLD_RI                                 : 1;
    WORD BITFLD_UART_MODE                          : 1;
    WORD BITFLD_IRDA_EN                            : 1;
    WORD BITFLD_INV_URX                            : 1;
    WORD BITFLD_INV_UTX                            : 1;
};

#define UART_REN                           (0x0001)
#define UART_TEN                           (0x0002)
#define BAUDRATE                           (0x001C)
#define TI                                 (0x0020)
#define RI                                 (0x0040)
#define UART_MODE                          (0x0080)
#define IRDA_EN                            (0x0100)
#define INV_URX                            (0x0200)
#define INV_UTX                            (0x0400)


/*====================================================*/
struct __UART2_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_UART_REN                           : 1;
    WORD BITFLD_UART_TEN                           : 1;
    WORD BITFLD_BAUDRATE                           : 3;
    WORD BITFLD_TI                                 : 1;
    WORD BITFLD_RI                                 : 1;
    WORD BITFLD_UART_MODE                          : 1;
    WORD BITFLD_IRDA_EN                            : 1;
    WORD BITFLD_INV_URX                            : 1;
    WORD BITFLD_INV_UTX                            : 1;
};

#define UART_REN                           (0x0001)
#define UART_TEN                           (0x0002)
#define BAUDRATE                           (0x001C)
#define TI                                 (0x0020)
#define RI                                 (0x0040)
#define UART_MODE                          (0x0080)
#define IRDA_EN                            (0x0100)
#define INV_URX                            (0x0200)
#define INV_UTX                            (0x0400)


/*====================================================*/
struct __UART1_ERROR_REG
/*====================================================*/
{
    WORD BITFLD_PAR_STATUS                         : 1;
    WORD BITFLD_DMA_PARITY_ERROR                   : 1;
};

#define PAR_STATUS                         (0x0001)
#define DMA_PARITY_ERROR                   (0x0002)


/*====================================================*/
struct __UART2_ERROR_REG
/*====================================================*/
{
    WORD BITFLD_PAR_STATUS                         : 1;
    WORD BITFLD_DMA_PARITY_ERROR                   : 1;
};

#define PAR_STATUS                         (0x0001)
#define DMA_PARITY_ERROR                   (0x0002)


/*====================================================*/
struct __VERSION_REG4
/*====================================================*/
{
    WORD BITFLD_VMETAL                             : 4;
    WORD BITFLD_VREV                               : 4;
};

#define VMETAL                             (0x000F)
#define VREV                               (0x00F0)


/*====================================================*/
struct __WLED_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_WLED_ON                            : 1;
    WORD BITFLD_WLED_LEVEL                         : 3;
    WORD BITFLD_WLED_PROT                          : 2;
    WORD BITFLD_WLED_PWM                           : 2;
    WORD BITFLD_WLED_FREQ                          : 1;
    WORD BITFLD_WLED_MAX_D                         : 1;
    WORD BITFLD_WLED_AMP                           : 2;
    WORD BITFLD_WLED_GM                            : 3;
    WORD BITFLD_WLED_RAMP                          : 1;
};

#define WLED_ON                            (0x0001)
#define WLED_LEVEL                         (0x000E)
#define WLED_PROT                          (0x0030)
#define WLED_PWM                           (0x00C0)
#define WLED_FREQ                          (0x0100)
#define WLED_MAX_D                         (0x0200)
#define WLED_AMP                           (0x0C00)
#define WLED_GM                            (0x7000)
#define WLED_RAMP                          (0x8000)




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
    #define SetBits(a,f,d)	(((( __far volatile struct __##a *)(a))->BITFLD_##f )=(d) )
#endif
#endif

