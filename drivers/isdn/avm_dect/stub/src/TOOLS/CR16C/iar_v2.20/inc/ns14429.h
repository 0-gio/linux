#ifndef _IO14429_INCLUDED
#define _IO14429_INCLUDED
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
 * Purpose:		IO and memory map for SC14429
 * Created:		08-08-2000
 * By:			G. Wolters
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
#endif

/*========================== USER DEFINED CONSTANTS =========================*/

#define MAX_DOG_TIME        0xFF
//#define RAM_START           (RAM)
//#define	RAM_END             (RAM+0x27ff)
//#define	SHARED_RAM_START    (SHARED_RAM)
//#define	SHARED_RAM_END      (SHARED_RAM+0x2FFF)
//#define	DIP_RAM_START       (DIP_RAM)
//#define	DIP_RAM_END         (DIP_RAM+0x1FF)  
//#define	DIP_RAM_2_START     (DIP_RAM_2)
//#define	DIP_RAM_2_END       (DIP_RAM_2+0x1FF)  

/*======================= Start of automatic generated code =================*/

/*
 * This file is generated from Meta file "F:\Axis\ds_convert\final\meta_1-2-2002\Output\sc14428.meta"
 * With version number: 12 Januari 2002 - V 0.48
 * On 2/1/2002 4:55:27 PM
 */




/*  Additions for ES3 made by WR,  with new DS this this will be generarted automatically */

#define MEM_CONFIG_REG      (0xFFE124) 

/*====================================================*/
struct __MEM_CONFIG_REG
/*====================================================*/
{
    WORD BITFLD_TOTAL_FLASH_SIZE                   : 4;		 //bit0..3
    WORD BITFLD_DATA_FLASH                         : 1;		 //bit4
    WORD BITFLD_EXT_MEMORY                         : 1;		 //bit5
    WORD BITFLD_INT_ROM_SIZE                       : 4;		 //bit6..9
    WORD BITFLD_AD0_PD                             : 1;		 //bit10
};

#define TOTAL_FLASH_SIZE                          (0x000F)
#define DATA_FLASH                                (0x0010)
#define EXT_MEMORY                                (0x0020)
#define INT_ROM_SIZE                              (0x03C0)
#define AD0_PD                                    (0x0400)

/*  end Additions ES3   */







#define NMI_INT             (MODEL*1)   /* Non maskable interrupt from DIP <VNMI> and Watchdog timer */
#define SVC_TRAP            (MODEL*5)   /* Supervisor Call Trap */
#define DVZ_TRAP            (MODEL*6)   /* Divide by zero Trap */
#define FLG_TRAP            (MODEL*7)   /* Flag Trap */
#define BPT_TRAP            (MODEL*8)   /* Breakpoint Trap */
#define TRC_TRAP            (MODEL*9)   /* Trace Trap */
#define UND_TRAP            (MODEL*10)  /* Undefined Address Trap */
#define IAD_TRAP            (MODEL*12)  /* Illegal address Trap */
#define DBG_TRAP            (MODEL*14)  /* Debug Trap */
#define ISE_INT             (MODEL*15)  /* In System Emulator Interrupt caused by ISE pin or SDI */
#define ACCESS_INT          (MODEL*16)  /* Access bus 1 and 2 interrupt */
#define KEYB_INT            (MODEL*17)  /* Keyboard Interrupt. */
#define P1_INT              (MODEL*18)  /* Port 1[0] interrupt */
#define CT_INT              (MODEL*19)  /* Maskable vectored capture timer interrupt */
#define UART_RI_INT         (MODEL*20)  /* Maskable UART RI or DMA2_INT interrupt */
#define UART_TI_INT         (MODEL*21)  /* Maskable UART TI or DMA3_INT Interrupt */
#define SPI_INT             (MODEL*22)  /* SPI Interrupt */
#define TIM0_INT            (MODEL*23)  /* Maskable Timer 0 interrupt */
#define TIM1_INT            (MODEL*24)  /* Maskable Timer 1 interrupt */
#define CLK100_INT          (MODEL*25)  /* Maskable CLK100 interrupt */
#define DIP_INT             (MODEL*26)  /* Maskable DIP Interrupt */
#define DSP_INT             (MODEL*27)  /* Maskable GenDSP Interrupt */				    




#define RAM_START                               (0x000000)  /* Non Shared RAM (10 kbytes) */
#define RAM_END                                 (0x0027FF)  /*  */
/* #define -                                       (0x002800)  Reserved */
#define MIRROR1_FLASH_START                     (0x004000)  /* Mirrored from FLASH 1 or FLASH 2 */
#define MIRROR1_FLASH_END                       (0x007FFF)  /* Mirrored from FLASH 1 or FLASH 2 */
#define SHARED_RAM_START                        (0x008000)  /* Shared RAM (12k bytes) */
#define SHARED_RAM_END                          (0x00AFFF)  /* Shared RAM (12k bytes) */
/* #define -                                       (0x00B000)  Reserved */
#define MIRROR2_FLASH_START                     (0x00C000)  /* Mirrored from FLASH 1 or FLASH 2 */
#define MIRROR2_FLASH_END                       (0x00FFFF)  /* Mirrored from FLASH 1 or FLASH 2 */
#define RAM2_START                              (0x010000)  /* Non Shared RAM (128 kbytes) (ES2 version only) */
#define RAM2_END                                (0x02FFFF)  /*  */
/* #define -                                       (0x030000)  Free */
#define PROGRAM_FLASH1_START                    (0x080000)  /* Program FLASH 1 (128kx16) */
#define PROGRAM_FLASH1_END                      (0x0BFFFF)  /* Program FLASH 1 (128kx16) */
#define PROGRAM_FLASH2_START                    (0x0C0000)  /* Program FLASH 2 (128kx16) */
#define PROGRAM_FLASH2_END                      (0x0FFFFF)  /* Program FLASH 2 (128kx16) */
#define PROGRAM_FLASH3_START                    (0x100000)  /* Program FLASH 3 (128kx16) (1 Mbyte version only) */
#define PROGRAM_FLASH3_END                      (0x13FFFF)  /* Program FLASH 3 (128kx16) (1 Mbyte version only) */
#define PROGRAM_FLASH4_START                    (0x140000)  /* Program FLASH 4 (128kx16) (1 Mbyte version only) */
#define PROGRAM_FLASH4_END                      (0x17FFFF)  /* Program FLASH 4 (128kx16) (1 Mbyte version only) */
/* #define -                                       (0x180000)  Free */
#define DATA_FLASH_START                        (0xFF0000)  /* Data FLASH (8 kbytes/4  page size) */
#define DATA_FLASH_END                          (0xFF1FFF)  /* Data FLASH (8 kbytes/4  page size) */
/* #define -                                       (0xFF2000)  Free */
#define DIP_RAM_START                           (0xFFD000)  /* DIP Sequencer RAM (512 bytes) */
#define DIP_RAM_END                             (0xFFD1FF)  /* DIP Sequencer RAM (512 bytes) */
#define DIP_RAM_2_START                         (0xFFD200)  /* Sequencer RAM (512 bytes) to be addressed with new <JMPF>,<BR_B1> DiP commands */
#define DIP_RAM_2_END                           (0xFFD3FF)  /* Sequencer RAM (512 bytes) to be addressed with new <JMPF>,<BR_B1> DiP commands */
/* #define -                                       (0xFF0400)   */
#define P0_IN_OUT_DATA_REG                      (0xFFE020)  /* P0 Data register */
#define P0_SET_OUTPUT_DATA_REG                  (0xFFE022)  /* P0 set port pins register */
#define P0_RESET_OUTPUT_DATA_REG                (0xFFE024)  /* P0 reset port pins register */
#define P0_DIR_REG                              (0xFFE026)  /* P0 direction register */
#define P0_MODE_REG                             (0xFFE028)  /* P0.6 and P0.7 control bits for ACSn and AD19 */
#define P0_ENV_REG                              (0xFFE02A)  /* CR16C boot mode control register */
#define P0_TEST_CTRL_REG                        (0xFFE02C)  /* Test control register */
#define P0_UART_CTRL_REG                        (0xFFE030)  /* UART control register */
#define P0_UART_RX_TX_REG                       (0xFFE032)  /* UART data transmit/receive register */
#define P0_CLEAR_TX_INT_REG                     (0xFFE034)  /* UART clear transmit interrupt */
#define P0_CLEAR_RX_INT_REG                     (0xFFE036)  /* UART clear receive interrupt */
#define P0_UART_ERROR_REG                       (0xFFE038)  /* UART Parity error register */
#define P1_IN_OUT_DATA_REG                      (0xFFE050)  /* P1 Data register */
#define P1_SET_OUTPUT_DATA_REG                  (0xFFE052)  /* P1 set port pins register */
#define P1_RESET_OUTPUT_DATA_REG                (0xFFE054)  /* P1 reset port pins register */
#define P1_DIR_REG                              (0xFFE056)  /* P1 direction register */
#define P1_MODE_REG                             (0xFFE058)  /* P1 mode register */
#define P1_INT_EN_REG                           (0xFFE05A)  /* P1 keyboard interrupt enable register */
#define P1_DEBOUNCE_REG                         (0xFFE05C)  /* P1 keyboard debounce timer register */
#define P2_IN_OUT_DATA_REG                      (0xFFE070)  /* P2 Data register */
#define P2_SET_OUTPUT_DATA_REG                  (0xFFE072)  /* P2 set port pins register */
#define P2_RESET_OUTPUT_DATA_REG                (0xFFE074)  /* P2 reset port pins register */
#define P2_DIR_REG                              (0xFFE076)  /* P2 direction register */
#define P2_MODE_REG                             (0xFFE078)  /* P2 I/O selection. */
#define BAT_CTRL_REG                            (0xFFE07A)  /* Baterry management control register */
#define BANDGAP_REG                             (0xFFE07C)  /* Bandgap for Baterry management unit */
#define P2_ACCESS_OUT_REG                       (0xFFE080)  /* ACCESS transmit register */
#define ACCESS2_IN_OUT_REG                      (0xFFE082)  /* ACCESS receive/transmit register */
#define ACCESS2_CTRL_REG                        (0xFFE084)  /* ACCESS2 CONTROL register */
#define CLEAR_P2_ACCESS_INT_REG                 (0xFFE086)  /* clear P2 ACCESS bus interrupt */
#define CLEAR_ACCESS2_INT_REG                   (0xFFE088)  /* clear ACCESS bus 2 interrupt */
#define SPI_CTRL_REG		   		            (0xFFE090)  /* SPI control register */
#define SPI0_RX_TX_REG  	   		            (0xFFE092)  /* SPI RX/TX register0 */
#define SPI1_RX_TX_REG		   		            (0xFFE094)  /* SPI RX/TX register1 */
#define P3_IN_OUT_DATA_REG                      (0xFFE0A0)  /* P3 Data register */
#define P3_SET_OUTPUT_DATA_REG                  (0xFFE0A2)  /* P3 set port pins register */
#define P3_RESET_OUTPUT_DATA_REG                (0xFFE0A4)  /* P3 reset port pins register */
#define P3_DIR_REG                              (0xFFE0A6)  /* P3 direction register */
#define P3_MODE_REG                             (0xFFE0A8)  /* P3 mode register. */
#define AD_CTRL_REG                             (0xFFE0B0)  /* P2 DAC, ADC start, ADC selection */
#define ADC_REG                                 (0xFFE0B2)  /* 8 bits ADC value or 8 bits DAC if ADC disabled */
#define FREQ_TRIM_REG                           (0xFFE0B4)  /* 8 bits DAC value trimming register. */
#define DAC_REG                                 (0xFFE0B6)  /* 8 bits DAC value */
#define TONE_CTRL1_REG                          (0xFFE0C0)  /* Tone control register 1 */
#define TONE_COUNTER1_REG                       (0xFFE0C2)  /* Tone Counter 1 */
#define TONE_LATCH1_REG                         (0xFFE0C4)  /* Tone Latch 1 */
#define TONE_CLEAR_INT1_REG                     (0xFFE0C6)  /* Clears CT1 interrupt and TONE_LATCH1_REG */
#define TONE_CTRL2_REG                          (0xFFE0C8)  /* Tone control 2 */
#define TONE_COUNTER2_REG                       (0xFFE0CA)  /* Tone Counter 2 */
#define TONE_LATCH2_REG                         (0xFFE0CC)  /* Tone Latch 2 */
#define TONE_CLEAR_INT2_REG                     (0xFFE0CE)  /* Clears CT2 interrupt and TONE_LATCH2_REG */
#define TIMER0_ON_REG                           (0xFFE0D0)  /* 16 bits Timer0 on register */
#define TIMER0_RELOAD_M_REG                     (0xFFE0D2)  /* 2 x 16 bits reload value for Timer0. */
#define TIMER0_RELOAD_N_REG                     (0xFFE0D4)  /* 2 x 16 bits reload value for Timer0. */
#define TIMER1_RELOAD_M_REG                     (0xFFE0D6)  /* 2 x 16 bits reload value for Timer1 */
#define TIMER1_RELOAD_N_REG                     (0xFFE0D8)  /* 2 x 16 bits reload value for Timer1 */
#define TIMER_CTRL_REG                          (0xFFE0DA)  /* Starts timer0 or timer1, sets timer modes and timer clock frequencies */
#define WATCHDOG_REG                            (0xFFE0E0)  /* Watchdog preset value. Decremented every 10 msec. */
#define BAT_STATUS_REG                          (0xFFE100)  /* Battery management status register (PON, CHARGE, VBAT3) */
#define CLK_DIV_REG                             (0xFFE102)  /* Bits 2-0 determines main clock divider 1,2,3,4,5,6,7,8 (def = 8) */
#define SET_FREEZE_REG                          (0xFFE104)  /* Freeze watchdog, timer1, timer0 and DIP during debugging */
#define RESET_FREEZE_REG                        (0xFFE106)  /* Release watchdog, timer1, timer0 and DIP during debugging after setting in freeze mode */
#define DEBUG_REG                               (0xFFE108)  /* DEBUG_REG for boot program control and debug contro */
#define ACS0_CTRL_REG                           (0xFFE110)  /* ACS0 control register */
#define ACS1_CTRL_REG                           (0xFFE112)  /* ACS1 control register */
#define ACS2_CTRL_REG                           (0xFFE114)  /* ACS2 control register */
#define ACS0_LOW_REG                            (0xFFE116)  /* Lower address boundary for auxiliary chip select (ACS0) */
#define ACS0_HIGH_REG                           (0xFFE118)  /* Upper address boundary for auxiliary chip select (ACS0) */
#define ACS1_LOW_REG                            (0xFFE11A)  /* Lower address boundary for auxiliary chip select (ACS1) */
#define ACS1_HIGH_REG                           (0xFFE11C)  /* Upper address boundary for auxiliary chip select (ACS1) */
#define ACS2_LOW_REG                            (0xFFE11E)  /* Lower address boundary for auxiliary chip select (ACS2) */
#define ACS2_HIGH_REG                           (0xFFE120)  /* Upper address boundary for auxiliary chip select (ACS2) */
#define ACS3_CTRL_REG                           (0xFFE122)  /* ACS3 control register (used internally for multi die operation only) */
#define FLASH_CTRL_REG                          (0xFFE130)  /* Flash control register 1, 2 */
#define FLASH_PTNVH1_REG                        (0xFFE132)  /* Flash NVSTR hold time (mass erase) */
#define FLASH_PTPROG_REG                        (0xFFE134)  /* Flash program time */
#define FLASH_PTERASE_REG                       (0xFFE136)  /* Flash erase time (page) */
#define FLASH_PTME_REG                          (0xFFE138)  /* Flash erase time (mass) */
#define FLASH_DTPROG_REG                        (0xFFE13A)  /* Data Flash program time */
#define FLASH_DTERASE_REG                       (0xFFE13C)  /* Data Flash erase time (page) */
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
#define CODEC_OFFSET_ERROR_REG                  (0xFFE22A)  /* Codec offset error compensation register */
#define CODEC_TEST_CTRL_REG                     (0xFFE22C)  /* Codec test control register */
#define CODEC_LINE_IN_REG                       (0xFFE230)  /* Codec line in register */
#define CODEC_LINE_OUT_REG                      (0xFFE232)  /* Codec line out register */
#define CODEC_LINE_FLT_REG                      (0xFFE234)  /* Codec line filter register */
#define CODEC2_TEST_CTRL_REG                    (0xFFE236)  /* Codec test control register codec2 */
#define DSP_CTRL_REG                            (0xFFE240)  /* GenDSP control register */
#define DSP_STATUS_REG                          (0xFFE242)  /* GenDSP status register */
#define DSP_INT_MASK_REG                        (0xFFE244)  /* GenDSP interrupt mask register */
#define FSK_MARK_ERROR_REG                      (0xFFE246)  /* FSK mark error control register */
#define FSK1_IN_REG                             (0xFFE248)  /* FSK channel 1input register */
#define FSK2_IN_REG                             (0xFFE24A)  /* FSK channel 2 input register */
#define PCM0_IN_OUT_REG                         (0xFFE24C)  /* PCM channel 0 input/output register */
#define PCM1_IN_OUT_REG                         (0xFFE24E)  /* PCM channel 1 input/output register */
#define PCM2_IN_OUT_REG                         (0xFFE250)  /* PCM channel 2 input/output register */
#define PCM3_IN_OUT_REG                         (0xFFE252)  /* PCM channel 3 input/output register */
#define PCM0_CTRL_REG                           (0xFFE254)  /* PCM 0 control register */
#define PCM1_CTRL_REG                           (0xFFE256)  /* PCM 1control register */
#define DSP_ADDR_REG                            (0xFFE258)  /* GenDSP address register used by JPO instruction */
#define PHASE_INFO_REG                          (0xFFE25A)  /* PCM 8kHz phase info register */
#define TAM_CTRL_REG                            (0xFFE260)  /* TAM Control register */
#define TAM_STATUS_REG                          (0xFFE262)  /* TAM Status Register */
#define DIP_STACK_REG                           (0xFFE300)  /* DIP Stack pointer. (read only). The DIP stack is 4 deep */
#define DIP_PC_REG                              (0xFFE302)  /* DIP program counter */
#define DIP_STATUS_REG                          (0xFFE304)  /* DIP Control register, */
#define DIP_CTRL_REG                            (0xFFE306)  /* DIP Control register1 */
#define DIP_STATUS1_REG                         (0xFFE308)  /* DIP Control register, */
#define DIP_CTRL1_REG                           (0xFFE30A)  /* DIP Control register, clears DIP_INT if read */
#define DIP_SLOT_NUMBER_REG                     (0xFFE30C)  /* DIP slot number register, returns the current slot number */
#define TIM_CTRL_REG                            (0xFFE320)  /* TIM Control register */
#define CLK_CTRL_REG                            (0xFFE322)  /* Crystal, PLL control register */
#define PLL_DIV_REG                             (0xFFE324)  /* PLL control register */
#define PER_DIV_REG                             (0xFFE326)  /* Peripheral divider register */
#define CODEC_DIV_REG                           (0xFFE328)  /* Peripheral divider register */
#define SCU_CTRL_REG                            (0xFFE340)  /* SCU Control register */
#define SCU_NWIDL_REG                           (0xFFE342)  /* Network ID register Low */
#define SCU_NWIDH_REG                           (0xFFE344)  /* Network ID register High */
#define SCU_ID_REG                              (0xFFE346)  /* Connection ID register */
#define SCU_OFFSET_REG                          (0xFFE348)  /* Fixed value added to SCU_TS_xxx_REG value to tune for various RF solutions (except for SCU_TS_CRC_REG) */
#define SCU_CPS_LEN_REG                         (0xFFE34A)  /* If the number of bits between CFP1 and CFP2 is greater or equal to the value in SCU_CPS_LEN_REG, the SCU_TS_CPS_REG is updated. */
#define SCU_TS_CRC_REG                          (0xFFE350)  /* Calculated start of TDMA CRC field */
#define SCU_TS_CFP1_REG                         (0xFFE352)  /* Calculated start of CFP1 period. */
#define SCU_TS_RDL_REG                          (0xFFE354)  /* Calculated Retry downlink timeslot */
#define SCU_TS_RUL_REG                          (0xFFE356)  /* Calculated Retry uplink timeslot */
#define SCU_TS_CPS_REG                          (0xFFE358)  /* Calculated CPS timeslot. If 0 then no CPS present */
#define SCU_TS_ICBS_REG                         (0xFFE35A)  /* Calculated ICBS timeslot. If 0 then no ICBS present */
#define SCU_TS_MDL_REG                          (0xFFE35C)  /* Calculated Main downlink timeslot */
#define SCU_TS_MUL_REG                          (0xFFE35E)  /* Calculated Main uplink timeslot */
#define SCU_TS_MDLS_REG                         (0xFFE360)  /* Calculated Main downlink timeslot shadow */
#define SCU_TS_MULS_REG                         (0xFFE362)  /* Calculated Main uplink timeslot shadow */
#define SCU_TS_ANORM_REG                        (0xFFE364)  /* ANORM activation timeslot */
#define BMC_CTRL_REG                            (0xFFE380)  /* BMC control register */
/* #define -                                       (0xFFE382)   */
#define BMC_TX_SFIELDL_REG                      (0xFFE384)  /* BMC Tx S field register Low */
#define BMC_TX_SFIELDH_REG                      (0xFFE386)  /* BMC Tx S field register High */
#define BMC_RX_SFIELDL_REG                      (0xFFE388)  /* BMC Rx S field register Low */
#define BMC_RX_SFIELDH_REG                      (0xFFE38A)  /* BMC Rx S field register High */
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
struct __ACCESS2_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_EN_ACCESS_BUS2                     : 1;
    WORD BITFLD_ACKn                               : 1;
    WORD BITFLD_SCL_VAL                            : 1;
    WORD BITFLD_SDA_VAL                            : 1;
    WORD BITFLD_ACCESS1_INT                        : 1;
    WORD BITFLD_ACCESS2_INT                        : 1;
    WORD BITFLD_EN_ACCESS1_INT                     : 1;
    WORD BITFLD_EN_ACCESS2_INT                     : 1;
};

#define EN_ACCESS_BUS2                     (0x0001)
#define ACKn                               (0x0002)
#define SCL_VAL                            (0x0004)
#define SDA_VAL                            (0x0008)
#define ACCESS1_INT                        (0x0010)
#define ACCESS2_INT                        (0x0020)
#define EN_ACCESS1_INT                     (0x0040)
#define EN_ACCESS2_INT                     (0x0080)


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
struct __AD_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_ADC_START                          : 1;
    WORD BITFLD_DAC_PD                             : 1;
    WORD BITFLD_SCALER_ON                          : 1;
    WORD BITFLD_ADC_IN_3_0                         : 4;
    WORD BITFLD_ADC_TEST                           : 1;
};

#define ADC_START                          (0x0001)
#define DAC_PD                             (0x0002)
#define SCALER_ON                          (0x0004)
#define ADC_IN_3_0                         (0x0078)
#define ADC_TEST                           (0x0080)


/*====================================================*/
struct __BANDGAP_REG
/*====================================================*/
{
    WORD BITFLD_BANDGAP                            : 4;
    WORD BITFLD_BG_VOLT                            : 2;
    WORD BITFLD_BG_CUR                             : 3;
};

#define BANDGAP                            (0x000F)
#define BG_VOLT                            (0x0030)
#define BG_CUR                             (0x01C0)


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
    WORD BITFLD_DC_V_CTRL                          : 1;
    WORD BITFLD_DC_ON                              : 1;
};

#define REG_ON                             (0x0001)
#define LDO1_ON                            (0x0002)
#define DC_VOUT                            (0x000C)
#define LPM                                (0x0010)
#define CHARGE_STOP                        (0x0060)
#define POW_CLK_SEL                        (0x0380)
#define DC_V_CTRL                          (0x0400)
#define DC_ON                              (0x0800)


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
    WORD BITFLD_FIFO_PTR                           : 4;
    WORD                                           : 4;
    WORD BITFLD_DIFFENC_EN                         : 1;
    WORD                                           : 1;
    WORD BITFLD_DIFENC_INI                         : 1;
    WORD BITFLD_SCRAMBLE_MODE                      : 1;
    WORD BITFLD_RDI_DIG                            : 1;
    WORD BITFLD_BCNT_INH                           : 1;
    WORD BITFLD_RDI_HIZ                            : 1;
};

#define FIFO_PTR                           (0x000F)
#define DIFFENC_EN                         (0x0100)
#define DIFENC_INI                         (0x0400)
#define SCRAMBLE_MODE                      (0x0800)
#define RDI_DIG                            (0x1000)
#define BCNT_INH                           (0x2000)
#define RDI_HIZ                            (0x4000)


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
    WORD BITFLD_VDDRF_SEL                          : 1;
};

#define TESTMODE_SEL                       (0x0001)
#define CP_ON                              (0x0002)
#define XDIV                               (0x0004)
#define PLL_BYPASSn                        (0x0008)
#define VCO_ON                             (0x0010)
#define LPF_SEL                            (0x0020)
#define VDDRF_SEL                          (0x0040)


/*====================================================*/
struct __CLK_DIV_REG
/*====================================================*/
{
    WORD BITFLD_CLK_DIV                            : 3;
    WORD BITFLD_SCLK_SEL                           : 1;
    WORD BITFLD_PTRD                               : 1;
};

#define CLK_DIV                            (0x0007)
#define SCLK_SEL                           (0x0008)
#define PTRD                               (0x0010)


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
struct __CODEC_MIC_REG
/*====================================================*/
{
    WORD BITFLD_MIC_MODE                           : 2;
    WORD BITFLD_MIC_PD                             : 1;
    WORD BITFLD_MIC_MUTE                           : 1;
    WORD BITFLD_MIC_GAIN                           : 4;
    WORD BITFLD_OFFCOM_SG                          : 1;
    WORD BITFLD_OFFCOM_ON                          : 1;
    WORD BITFLD_DSP_CTRL                           : 1;
};

#define MIC_MODE                           (0x0003)
#define MIC_PD                             (0x0004)
#define MIC_MUTE                           (0x0008)
#define MIC_GAIN                           (0x00F0)
#define OFFCOM_SG                          (0x0100)
#define OFFCOM_ON                          (0x0200)
#define DSP_CTRL                           (0x0400)


/*====================================================*/
struct __CODEC_LSR_REG
/*====================================================*/
{
    WORD BITFLD_LSRP_MODE                          : 2;
    WORD BITFLD_LSRP_PD                            : 1;
    WORD BITFLD_LSRN_MODE                          : 2;
    WORD BITFLD_LSRN_PD                            : 1;
    WORD BITFLD_LSRHS_MODE                         : 2;
    WORD BITFLD_LSRHS_PD                           : 1;
    WORD BITFLD_LSREN_SE                           : 1;
    WORD BITFLD_LSR_GND_PD                         : 1;
    WORD BITFLD_LSRATT                             : 3;
};

#define LSRP_MODE                          (0x0003)
#define LSRP_PD                            (0x0004)
#define LSRN_MODE                          (0x0018)
#define LSRN_PD                            (0x0020)
#define LSRHS_MODE                         (0x00C0)
#define LSRHS_PD                           (0x0100)
#define LSREN_SE                           (0x0200)
#define LSR_GND_PD                         (0x0400)
#define LSRATT                             (0x3800)


/*====================================================*/
struct __CODEC_VREF_REG
/*====================================================*/
{
    WORD BITFLD_VREF_PD                            : 1;
    WORD BITFLD_VREF_HS_PD                         : 1;
    WORD BITFLD_AGND_INIT                          : 1;
    WORD BITFLD_AGND_PD                            : 1;
    WORD BITFLD_VBUF_INIT                          : 1;
    WORD BITFLD_AMP1V5_PD                          : 1;
    WORD BITFLD_VREF_BG_PD                         : 1;
    WORD BITFLD_BIAS_PD                            : 1;
};

#define VREF_PD                            (0x0001)
#define VREF_HS_PD                         (0x0002)
#define AGND_INIT                          (0x0004)
#define AGND_PD                            (0x0008)
#define VBUF_INIT                          (0x0010)
#define AMP1V5_PD                          (0x0020)
#define VREF_BG_PD                         (0x0040)
#define BIAS_PD                            (0x0080)


/*====================================================*/
struct __CODEC_TONE_REG
/*====================================================*/
{
    WORD BITFLD_RNG_CMP_PD                         : 1;
    WORD BITFLD_MTR_CMP_PD                         : 1;
    WORD BITFLD_MTR_FILT_PD                        : 1;
    WORD BITFLD_MTR_FILT                           : 1;
    WORD BITFLD_MTR_GAIN_PD                        : 1;
    WORD BITFLD_MTR_GAIN                           : 2;
    WORD BITFLD_MTR_MODE                           : 1;
    WORD BITFLD_CID_PD                             : 1;
    WORD BITFLD_CID_MODE                           : 1;
    WORD BITFLD_PR_DIS                             : 1;
};

#define RNG_CMP_PD                         (0x0001)
#define MTR_CMP_PD                         (0x0002)
#define MTR_FILT_PD                        (0x0004)
#define MTR_FILT                           (0x0008)
#define MTR_GAIN_PD                        (0x0010)
#define MTR_GAIN                           (0x0060)
#define MTR_MODE                           (0x0080)
#define CID_PD                             (0x0100)
#define CID_MODE                           (0x0200)
#define PR_DIS                             (0x0400)


/*====================================================*/
struct __CODEC_ADDA_REG
/*====================================================*/
{
    WORD BITFLD_AD_PD                              : 1;
    WORD BITFLD_DA_PD                              : 1;
    WORD BITFLD_DA_DITH_OFF                        : 1;
    WORD BITFLD_AD_DITH_OFF                        : 1;
    WORD BITFLD_DA_LPF_ADJ                         : 1;
    WORD BITFLD_AD_LPF_ADJ                         : 1;
    WORD BITFLD_REFINT_PD                          : 1;
    WORD BITFLD_BUZATT                             : 2;
    WORD BITFLD_BUZMODE                            : 1;
    WORD BITFLD_ADDA_COFF                          : 1;
};

#define AD_PD                              (0x0001)
#define DA_PD                              (0x0002)
#define DA_DITH_OFF                        (0x0004)
#define AD_DITH_OFF                        (0x0008)
#define DA_LPF_ADJ                         (0x0010)
#define AD_LPF_ADJ                         (0x0020)
#define REFINT_PD                          (0x0040)
#define BUZATT                             (0x0180)
#define BUZMODE                            (0x0200)
#define ADDA_COFF                          (0x0400)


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
    WORD BITFLD_INT_FLASH1_0                       : 2;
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
#define INT_FLASH1_0                       (0x1800)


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
    WORD BITFLD_CH23_PD                            : 1;
    WORD BITFLD_CH1_PD                             : 1;
    WORD BITFLD_CH0_PD                             : 1;
    WORD BITFLD_OVERFLOW_PD                        : 1;
    WORD BITFLD_ZC2_PD                             : 1;
    WORD BITFLD_ZC1_PD                             : 1;
    WORD BITFLD_FSK2_PD                            : 1;
    WORD BITFLD_FSK1_PD                            : 1;
    WORD BITFLD_ADPCM_PD                           : 1;
    WORD BITFLD_GDSP_PD                            : 1;
};

#define AGC_PD                             (0x0001)
#define COD_PD                             (0x0002)
#define ACH0_PD                            (0x0004)
#define ACH1_PD                            (0x0008)
#define ACH2_PD                            (0x0010)
#define ACH3_PD                            (0x0020)
#define CH23_PD                            (0x0040)
#define CH1_PD                             (0x0080)
#define CH0_PD                             (0x0100)
#define OVERFLOW_PD                        (0x0200)
#define ZC2_PD                             (0x0400)
#define ZC1_PD                             (0x0800)
#define FSK2_PD                            (0x1000)
#define FSK1_PD                            (0x2000)
#define ADPCM_PD                           (0x4000)
#define GDSP_PD                            (0x8000)


/*====================================================*/
struct __DSP_STATUS_REG
/*====================================================*/
{
    WORD BITFLD_VECTOR                             : 11;
    WORD BITFLD_ME_FSK2_INT                        : 1;
    WORD BITFLD_ME_FSK1_INT                        : 1;
    WORD BITFLD_FSK2_INT                           : 1;
    WORD BITFLD_FSK1_INT                           : 1;
    WORD BITFLD_OVERFLOW                           : 1;
};

#define VECTOR                             (0x07FF)
#define ME_FSK2_INT                        (0x0800)
#define ME_FSK1_INT                        (0x1000)
#define FSK2_INT                           (0x2000)
#define FSK1_INT                           (0x4000)
#define OVERFLOW                           (0x8000)


/*====================================================*/
struct __DSP_INT_MASK_REG
/*====================================================*/
{
    WORD BITFLD_M_VECTOR                           : 11;
    WORD BITFLD_M_ME_FSK2_INT                      : 1;
    WORD BITFLD_M_ME_FSK1_INT                      : 1;
    WORD BITFLD_M_FSK2_INT                         : 1;
    WORD BITFLD_M_FSK1_INT                         : 1;
    WORD BITFLD_M_OVERFLOW                         : 1;
};

#define M_VECTOR                           (0x07FF)
#define M_ME_FSK2_INT                      (0x0800)
#define M_ME_FSK1_INT                      (0x1000)
#define M_FSK2_INT                         (0x2000)
#define M_FSK1_INT                         (0x4000)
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
    WORD                                           : 1;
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
    WORD                                           : 1;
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
    WORD                                           : 1;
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
    WORD                                           : 1;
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
    WORD BITFLD_PARM_MASS                          : 1;
    WORD BITFLD_PARM_RDY                           : 1;
    WORD BITFLD_PARM_MODE                          : 1;
    WORD BITFLD_MIRROR_SEL                         : 1;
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
#define PARM_MASS                          (0x0800)
#define PARM_RDY                           (0x1000)
#define PARM_MODE                          (0x2000)
#define MIRROR_SEL                         (0x4000)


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
struct __FSK_MARK_ERROR_REG
/*====================================================*/
{
    WORD BITFLD_ERR_FSK2                           : 5;
    WORD BITFLD_ERR_FSK1                           : 5;
    WORD                                           : 2;
    WORD BITFLD_ME_FSK2_EN                         : 1;
    WORD BITFLD_ME_FSK1_EN                         : 1;
    WORD BITFLD_MD_FSK2_EN                         : 1;
    WORD BITFLD_MD_FSK1_EN                         : 1;
};

#define ERR_FSK2                           (0x001F)
#define ERR_FSK1                           (0x03E0)
#define ME_FSK2_EN                         (0x1000)
#define ME_FSK1_EN                         (0x2000)
#define MD_FSK2_EN                         (0x4000)
#define MD_FSK1_EN                         (0x8000)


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
    WORD BITFLD_SPI_INT_PRIO                       : 3;
    WORD                                           : 1;
    WORD BITFLD_TIM0_INT_PRIO                      : 3;
};

#define UART_RI_INT_PRIO                   (0x0007)
#define UART_TI_INT_PRIO                   (0x0070)
#define SPI_INT_PRIO                       (0x0700)
#define TIM0_INT_PRIO                      (0x7000)


/*====================================================*/
struct __INT2_PRIORITY_REG
/*====================================================*/
{
    WORD BITFLD_ACCESS_INT_PRIO                    : 3;
    WORD                                           : 1;
    WORD BITFLD_KEYB_INT_PRIO                      : 3;
    WORD                                           : 1;
    WORD BITFLD_P1_INT_PRIO                        : 3;
    WORD                                           : 1;
    WORD BITFLD_CT_INT_PRIO                        : 3;
};

#define ACCESS_INT_PRIO                    (0x0007)
#define KEYB_INT_PRIO                      (0x0070)
#define P1_INT_PRIO                        (0x0700)
#define CT_INT_PRIO                        (0x7000)


/*====================================================*/
struct __PC_START_REG
/*====================================================*/
{
    WORD BITFLD_PC_START                           : 12;
};

#define PC_START                           (0x0FFF)


/*====================================================*/
struct __PCM0_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_MASTER                             : 1;
    WORD BITFLD_DATA_FORM                          : 1;
    WORD BITFLD_PCM_CLK_FREQ                       : 1;
    WORD BITFLD_PCM_CLK_BIT                        : 1;
};

#define MASTER                             (0x0001)
#define DATA_FORM                          (0x0002)
#define PCM_CLK_FREQ                       (0x0004)
#define PCM_CLK_BIT                        (0x0008)


/*====================================================*/
struct __PCM1_CTRL_REG
/*====================================================*/
{
    WORD                                           : 10;
    WORD BITFLD_PCM_FSC1LEN                        : 2;
    WORD BITFLD_PCM_FSC1DEL                        : 1;
    WORD BITFLD_PCM_FSC0LEN                        : 2;
    WORD BITFLD_PCM_FSC0DEL                        : 1;
};

#define PCM_FSC1LEN                        (0x0C00)
#define PCM_FSC1DEL                        (0x1000)
#define PCM_FSC0LEN                        (0x6000)
#define PCM_FSC0DEL                        (0x8000)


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
struct __P0_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P0_0_DATA                          : 1;
    WORD BITFLD_P0_1_DATA                          : 1;
    WORD BITFLD_P0_2_DATA                          : 1;
    WORD BITFLD_P0_3_DATA                          : 1;
    WORD BITFLD_P0_4_DATA                          : 1;
    WORD BITFLD_P0_5_DATA                          : 1;
    WORD BITFLD_P0_6_DATA                          : 1;
    WORD BITFLD_P0_7_DATA                          : 1;
};

#define P0_0_DATA                          (0x0001)
#define P0_1_DATA                          (0x0002)
#define P0_2_DATA                          (0x0004)
#define P0_3_DATA                          (0x0008)
#define P0_4_DATA                          (0x0010)
#define P0_5_DATA                          (0x0020)
#define P0_6_DATA                          (0x0040)
#define P0_7_DATA                          (0x0080)


/*====================================================*/
struct __P1_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P1_0_DATA                          : 1;
    WORD BITFLD_P1_1_DATA                          : 1;
    WORD BITFLD_P1_2_DATA                          : 1;
    WORD BITFLD_P1_3_DATA                          : 1;
    WORD BITFLD_P1_4_DATA                          : 1;
    WORD BITFLD_P1_5_DATA                          : 1;
    WORD BITFLD_P1_6_DATA                          : 1;
    WORD BITFLD_P1_7_DATA                          : 1;
};

#define P1_0_DATA                          (0x0001)
#define P1_1_DATA                          (0x0002)
#define P1_2_DATA                          (0x0004)
#define P1_3_DATA                          (0x0008)
#define P1_4_DATA                          (0x0010)
#define P1_5_DATA                          (0x0020)
#define P1_6_DATA                          (0x0040)
#define P1_7_DATA                          (0x0080)


/*====================================================*/
struct __P2_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P2_0_DATA                          : 1;
    WORD BITFLD_P2_1_DATA                          : 1;
    WORD BITFLD_P2_2_DATA                          : 1;
    WORD BITFLD_P2_3_DATA                          : 1;
    WORD BITFLD_P2_4_DATA                          : 1;
    WORD BITFLD_P2_5_DATA                          : 1;
    WORD BITFLD_P2_6_DATA                          : 1;
    WORD BITFLD_P2_7_DATA                          : 1;
};

#define P2_0_DATA                          (0x0001)
#define P2_1_DATA                          (0x0002)
#define P2_2_DATA                          (0x0004)
#define P2_3_DATA                          (0x0008)
#define P2_4_DATA                          (0x0010)
#define P2_5_DATA                          (0x0020)
#define P2_6_DATA                          (0x0040)
#define P2_7_DATA                          (0x0080)


/*====================================================*/
struct __P3_IN_OUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P3_0_DATA                          : 1;
    WORD BITFLD_P3_1_DATA                          : 1;
    WORD BITFLD_P3_2_DATA                          : 1;
    WORD BITFLD_P3_3_DATA                          : 1;
    WORD BITFLD_P3_4_DATA                          : 1;
    WORD BITFLD_P3_5_DATA                          : 1;
    WORD BITFLD_P3_6_DATA                          : 1;
    WORD BITFLD_P3_7_DATA                          : 1;
};

#define P3_0_DATA                          (0x0001)
#define P3_1_DATA                          (0x0002)
#define P3_2_DATA                          (0x0004)
#define P3_3_DATA                          (0x0008)
#define P3_4_DATA                          (0x0010)
#define P3_5_DATA                          (0x0020)
#define P3_6_DATA                          (0x0040)
#define P3_7_DATA                          (0x0080)


/*====================================================*/
struct __P0_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P0_0_SET                           : 1;
    WORD BITFLD_P0_1_SET                           : 1;
    WORD BITFLD_P0_2_SET                           : 1;
    WORD BITFLD_P0_3_SET                           : 1;
    WORD BITFLD_P0_4_SET                           : 1;
    WORD BITFLD_P0_5_SET                           : 1;
    WORD BITFLD_P0_6_SET                           : 1;
    WORD BITFLD_P0_7_SET                           : 1;
};

#define P0_0_SET                           (0x0001)
#define P0_1_SET                           (0x0002)
#define P0_2_SET                           (0x0004)
#define P0_3_SET                           (0x0008)
#define P0_4_SET                           (0x0010)
#define P0_5_SET                           (0x0020)
#define P0_6_SET                           (0x0040)
#define P0_7_SET                           (0x0080)


/*====================================================*/
struct __P1_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P1_0_SET                           : 1;
    WORD BITFLD_P1_1_SET                           : 1;
    WORD BITFLD_P1_2_SET                           : 1;
    WORD BITFLD_P1_3_SET                           : 1;
    WORD BITFLD_P1_4_SET                           : 1;
    WORD BITFLD_P1_5_SET                           : 1;
    WORD BITFLD_P1_6_SET                           : 1;
    WORD BITFLD_P1_7_SET                           : 1;
};

#define P1_0_SET                           (0x0001)
#define P1_1_SET                           (0x0002)
#define P1_2_SET                           (0x0004)
#define P1_3_SET                           (0x0008)
#define P1_4_SET                           (0x0010)
#define P1_5_SET                           (0x0020)
#define P1_6_SET                           (0x0040)
#define P1_7_SET                           (0x0080)


/*====================================================*/
struct __P2_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P2_0_SET                           : 1;
    WORD BITFLD_P2_1_SET                           : 1;
    WORD BITFLD_P2_2_SET                           : 1;
    WORD BITFLD_P2_3_SET                           : 1;
    WORD BITFLD_P2_4_SET                           : 1;
    WORD BITFLD_P2_5_SET                           : 1;
    WORD BITFLD_P2_6_SET                           : 1;
    WORD BITFLD_P2_7_SET                           : 1;
};

#define P2_0_SET                           (0x0001)
#define P2_1_SET                           (0x0002)
#define P2_2_SET                           (0x0004)
#define P2_3_SET                           (0x0008)
#define P2_4_SET                           (0x0010)
#define P2_5_SET                           (0x0020)
#define P2_6_SET                           (0x0040)
#define P2_7_SET                           (0x0080)


/*====================================================*/
struct __P3_SET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P3_0_SET                           : 1;
    WORD BITFLD_P3_1_SET                           : 1;
    WORD BITFLD_P3_2_SET                           : 1;
    WORD BITFLD_P3_3_SET                           : 1;
    WORD BITFLD_P3_4_SET                           : 1;
    WORD BITFLD_P3_5_SET                           : 1;
    WORD BITFLD_P3_6_SET                           : 1;
    WORD BITFLD_P3_7_SET                           : 1;
};

#define P3_0_SET                           (0x0001)
#define P3_1_SET                           (0x0002)
#define P3_2_SET                           (0x0004)
#define P3_3_SET                           (0x0008)
#define P3_4_SET                           (0x0010)
#define P3_5_SET                           (0x0020)
#define P3_6_SET                           (0x0040)
#define P3_7_SET                           (0x0080)


/*====================================================*/
struct __P0_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P0_0_RESET                         : 1;
    WORD BITFLD_P0_1_RESET                         : 1;
    WORD BITFLD_P0_2_RESET                         : 1;
    WORD BITFLD_P0_3_RESET                         : 1;
    WORD BITFLD_P0_4_RESET                         : 1;
    WORD BITFLD_P0_5_RESET                         : 1;
    WORD BITFLD_P0_6_RESET                         : 1;
    WORD BITFLD_P0_7_RESET                         : 1;
};

#define P0_0_RESET                         (0x0001)
#define P0_1_RESET                         (0x0002)
#define P0_2_RESET                         (0x0004)
#define P0_3_RESET                         (0x0008)
#define P0_4_RESET                         (0x0010)
#define P0_5_RESET                         (0x0020)
#define P0_6_RESET                         (0x0040)
#define P0_7_RESET                         (0x0080)


/*====================================================*/
struct __P1_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P1_0_RESET                         : 1;
    WORD BITFLD_P1_1_RESET                         : 1;
    WORD BITFLD_P1_2_RESET                         : 1;
    WORD BITFLD_P1_3_RESET                         : 1;
    WORD BITFLD_P1_4_RESET                         : 1;
    WORD BITFLD_P1_5_RESET                         : 1;
    WORD BITFLD_P1_6_RESET                         : 1;
    WORD BITFLD_P1_7_RESET                         : 1;
};

#define P1_0_RESET                         (0x0001)
#define P1_1_RESET                         (0x0002)
#define P1_2_RESET                         (0x0004)
#define P1_3_RESET                         (0x0008)
#define P1_4_RESET                         (0x0010)
#define P1_5_RESET                         (0x0020)
#define P1_6_RESET                         (0x0040)
#define P1_7_RESET                         (0x0080)


/*====================================================*/
struct __P2_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P2_0_RESET                         : 1;
    WORD BITFLD_P2_1_RESET                         : 1;
    WORD BITFLD_P2_2_RESET                         : 1;
    WORD BITFLD_P2_3_RESET                         : 1;
    WORD BITFLD_P2_4_RESET                         : 1;
    WORD BITFLD_P2_5_RESET                         : 1;
    WORD BITFLD_P2_6_RESET                         : 1;
    WORD BITFLD_P2_7_RESET                         : 1;
};

#define P2_0_RESET                         (0x0001)
#define P2_1_RESET                         (0x0002)
#define P2_2_RESET                         (0x0004)
#define P2_3_RESET                         (0x0008)
#define P2_4_RESET                         (0x0010)
#define P2_5_RESET                         (0x0020)
#define P2_6_RESET                         (0x0040)
#define P2_7_RESET                         (0x0080)


/*====================================================*/
struct __P3_RESET_OUTPUT_DATA_REG
/*====================================================*/
{
    WORD BITFLD_P3_0_RESET                         : 1;
    WORD BITFLD_P3_1_RESET                         : 1;
    WORD BITFLD_P3_2_RESET                         : 1;
    WORD BITFLD_P3_3_RESET                         : 1;
    WORD BITFLD_P3_4_RESET                         : 1;
    WORD BITFLD_P3_5_RESET                         : 1;
    WORD BITFLD_P3_6_RESET                         : 1;
    WORD BITFLD_P3_7_RESET                         : 1;
};

#define P3_0_RESET                         (0x0001)
#define P3_1_RESET                         (0x0002)
#define P3_2_RESET                         (0x0004)
#define P3_3_RESET                         (0x0008)
#define P3_4_RESET                         (0x0010)
#define P3_5_RESET                         (0x0020)
#define P3_6_RESET                         (0x0040)
#define P3_7_RESET                         (0x0080)


/*====================================================*/
struct __P0_DIR_REG
/*====================================================*/
{
    WORD BITFLD_P0_0_DIR                           : 1;
    WORD BITFLD_P0_1_DIR                           : 1;
    WORD BITFLD_P0_2_DIR                           : 1;
    WORD BITFLD_P0_3_DIR                           : 1;
    WORD BITFLD_P0_4_DIR                           : 1;
    WORD BITFLD_P0_5_DIR                           : 1;
    WORD BITFLD_P0_6_DIR                           : 1;
    WORD BITFLD_P0_7_DIR                           : 1;
};

#define P0_0_DIR                           (0x0001)
#define P0_1_DIR                           (0x0002)
#define P0_2_DIR                           (0x0004)
#define P0_3_DIR                           (0x0008)
#define P0_4_DIR                           (0x0010)
#define P0_5_DIR                           (0x0020)
#define P0_6_DIR                           (0x0040)
#define P0_7_DIR                           (0x0080)


/*====================================================*/
struct __P1_DIR_REG
/*====================================================*/
{
    WORD BITFLD_P1_0_DIR                           : 1;
    WORD BITFLD_P1_1_DIR                           : 1;
    WORD BITFLD_P1_2_DIR                           : 1;
    WORD BITFLD_P1_3_DIR                           : 1;
    WORD BITFLD_P1_4_DIR                           : 1;
    WORD BITFLD_P1_5_DIR                           : 1;
    WORD BITFLD_P1_6_DIR                           : 1;
    WORD BITFLD_P1_7_DIR                           : 1;
};

#define P1_0_DIR                           (0x0001)
#define P1_1_DIR                           (0x0002)
#define P1_2_DIR                           (0x0004)
#define P1_3_DIR                           (0x0008)
#define P1_4_DIR                           (0x0010)
#define P1_5_DIR                           (0x0020)
#define P1_6_DIR                           (0x0040)
#define P1_7_DIR                           (0x0080)


/*====================================================*/
struct __P2_DIR_REG
/*====================================================*/
{
    WORD BITFLD_P2_0_DIR                           : 1;
    WORD BITFLD_P2_1_DIR                           : 1;
    WORD BITFLD_P2_2_DIR                           : 1;
    WORD BITFLD_P2_3_DIR                           : 1;
    WORD BITFLD_P2_4_DIR                           : 1;
    WORD BITFLD_P2_5_DIR                           : 1;
    WORD BITFLD_P2_6_DIR                           : 1;
    WORD BITFLD_P2_7_DIR                           : 1;
};

#define P2_0_DIR                           (0x0001)
#define P2_1_DIR                           (0x0002)
#define P2_2_DIR                           (0x0004)
#define P2_3_DIR                           (0x0008)
#define P2_4_DIR                           (0x0010)
#define P2_5_DIR                           (0x0020)
#define P2_6_DIR                           (0x0040)
#define P2_7_DIR                           (0x0080)


/*====================================================*/
struct __P3_DIR_REG
/*====================================================*/
{
    WORD BITFLD_P3_0_DIR                           : 1;
    WORD BITFLD_P3_1_DIR                           : 1;
    WORD BITFLD_P3_2_DIR                           : 1;
    WORD BITFLD_P3_3_DIR                           : 1;
    WORD BITFLD_P3_4_DIR                           : 1;
    WORD BITFLD_P3_5_DIR                           : 1;
    WORD BITFLD_P3_6_DIR                           : 1;
    WORD BITFLD_P3_7_DIR                           : 1;
};

#define P3_0_DIR                           (0x0001)
#define P3_1_DIR                           (0x0002)
#define P3_2_DIR                           (0x0004)
#define P3_3_DIR                           (0x0008)
#define P3_4_DIR                           (0x0010)
#define P3_5_DIR                           (0x0020)
#define P3_6_DIR                           (0x0040)
#define P3_7_DIR                           (0x0080)


/*====================================================*/
struct __P0_MODE_REG
/*====================================================*/
{
    WORD BITFLD_UTX_EN                             : 1;
    WORD                                           : 2;
    WORD BITFLD_PCM_FSC1_EN                        : 1;
    WORD BITFLD_PCM_FSC0_EN                        : 1;
    WORD BITFLD_PCM_CLK_EN                         : 1;
    WORD BITFLD_PCM_DOUT_EN                        : 1;
    WORD                                           : 1;
    WORD BITFLD_PCM_DIDO                           : 1;
};

#define UTX_EN                             (0x0001)
#define PCM_FSC1_EN                        (0x0008)
#define PCM_FSC0_EN                        (0x0010)
#define PCM_CLK_EN                         (0x0020)
#define PCM_DOUT_EN                        (0x0040)
#define PCM_DIDO                           (0x0100)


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
struct __P0_UART_CTRL_REG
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
struct __P0_UART_ERROR_REG
/*====================================================*/
{
    WORD BITFLD_PAR_STATUS                         : 1;
    WORD BITFLD_DMA_PARITY_ERROR                   : 1;
};

#define PAR_STATUS                         (0x0001)
#define DMA_PARITY_ERROR                   (0x0002)


/*====================================================*/
struct __P1_MODE_REG
/*====================================================*/
{
    WORD BITFLD_DACK0_EN                           : 1;
    WORD BITFLD_ACS1_EN                            : 1;
    WORD BITFLD_DACK1_EN                           : 1;
    WORD BITFLD_ACS2_EN                            : 1;
    WORD BITFLD_HOLD_EN                            : 1;
    WORD BITFLD_HACK_EN                            : 1;
};

#define DACK0_EN                           (0x0001)
#define ACS1_EN                            (0x0002)
#define DACK1_EN                           (0x0004)
#define ACS2_EN                            (0x0008)
#define HOLD_EN                            (0x0010)
#define HACK_EN                            (0x0020)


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
    WORD BITFLD_P10_CTRL                           : 3;
    WORD BITFLD_P12_CTRL                           : 3;
};

#define P10_INT_EN                         (0x0001)
#define P11_INT_EN                         (0x0002)
#define P12_INT_EN                         (0x0004)
#define P13_INT_EN                         (0x0008)
#define P14_INT_EN                         (0x0010)
#define P15_INT_EN                         (0x0020)
#define P16_INT_EN                         (0x0040)
#define P17_INT_EN                         (0x0080)
#define P10_CTRL                           (0x0700)
#define P12_CTRL                           (0x3800)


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
    WORD BITFLD_PWM_MODE                           : 2;
    WORD BITFLD_SCK_SEL                            : 1;
    WORD BITFLD_SCK_NUM                            : 1;
    WORD BITFLD_SDA_MODE                           : 1;
    WORD BITFLD_SPI_EN                             : 2;
    WORD BITFLD_CLK100_EN                          : 1;
};

#define PWM_MODE                           (0x0003)
#define SCK_SEL                            (0x0004)
#define SCK_NUM                            (0x0008)
#define SDA_MODE                           (0x0010)
#define SPI_EN                             (0x0060)
#define CLK100_EN                          (0x0080)


/*====================================================*/
struct __P3_MODE_REG
/*====================================================*/
{
    WORD BITFLD_P30_MODE                           : 1;
    WORD BITFLD_P3_I_MODE                          : 7;
};

#define P30_MODE                           (0x0001)
#define P3_I_MODE                          (0x00FE)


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
#define P1_INT_PEND                        (0x0004)
#define CT_INT_PEND                        (0x0008)
#define UART_RI_INT_PEND                   (0x0010)	
#define UART_TI_INT_PEND                   (0x0020)
#define SPI_INT_PEND		           (0x0040)			
#define TIM0_INT_PEND                      (0x0080)
#define TIM1_INT_PEND                      (0x0100)
#define CLK100_INT_PEND                    (0x0200)
#define DIP_INT_PEND                       (0x0400)
#define DSP_INT_PEND                       (0x0800)


/*====================================================*/
struct __SCU_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_NWID_EN                            : 1;
    WORD BITFLD_NWID_ERR                           : 1;
    WORD BITFLD_SCU_DEBUG                          : 1;
    WORD BITFLD_WR_STAT                            : 1;
};

#define NWID_EN                            (0x0001)
#define NWID_ERR                           (0x0002)
#define SCU_DEBUG                          (0x0004)
#define WR_STAT                            (0x0008)


/*====================================================*/
struct __SCU_ID_REG
/*====================================================*/
{
    WORD BITFLD_ID                                 : 4;
};

#define ID                                 (0x000F)


/*====================================================*/
struct __SCU_TS_CRC_REG
/*====================================================*/
{
    WORD BITFLD_TS_CRC                             : 13;
};

#define TS_CRC                             (0x1FFF)


/*====================================================*/
struct __SCU_TS_CFP1_REG
/*====================================================*/
{
    WORD BITFLD_TS_CFP1                            : 13;
};

#define TS_CFP1                            (0x1FFF)


/*====================================================*/
struct __SCU_TS_RDL_REG
/*====================================================*/
{
    WORD BITFLD_TS_RLD                             : 13;
};

#define TS_RLD                             (0x1FFF)


/*====================================================*/
struct __SCU_TS_RUL_REG
/*====================================================*/
{
    WORD BITFLD_TS_RUL                             : 13;
};

#define TS_RUL                             (0x1FFF)


/*====================================================*/
struct __SCU_TS_CPS_REG
/*====================================================*/
{
    WORD BITFLD_TS_CPS                             : 13;
};

#define TS_CPS                             (0x1FFF)


/*====================================================*/
struct __SCU_TS_ICBS_REG
/*====================================================*/
{
    WORD BITFLD_TS_ICBS                            : 13;
};

#define TS_ICBS                            (0x1FFF)


/*====================================================*/
struct __SCU_TS_MDL_REG
/*====================================================*/
{
    WORD BITFLD_TS_MDL                             : 13;
};

#define TS_MDL                             (0x1FFF)


/*====================================================*/
struct __SCU_TS_MUL_REG
/*====================================================*/
{
    WORD BITFLD_TS_MUL                             : 13;
};

#define TS_MUL                             (0x1FFF)


/*====================================================*/
struct __SCU_TS_MDLS_REG
/*====================================================*/
{
    WORD BITFLD_TS_MDLS                            : 13;
};

#define TS_MDLS                            (0x1FFF)


/*====================================================*/
struct __SCU_TS_MULS_REG
/*====================================================*/
{
    WORD BITFLD_TS_MULS                            : 13;
};

#define TS_MULS                            (0x1FFF)


/*====================================================*/
struct __SCU_TS_ANORM_REG
/*====================================================*/
{
    WORD BITFLD_TS_ANORM                           : 13;
};

#define TS_ANORM                           (0x1FFF)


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
#define P1_INT_PEND                        (0x0004)
#define CT_INT_PEND                        (0x0008)
#define UART_RI_INT_PEND                   (0x0010)
#define UART_TI_INT_PEND                   (0x0020)
#define SPI_INT_PEND                       (0x0040)
#define TIM0_INT_PEND                      (0x0080)
#define TIM1_INT_PEND                      (0x0100)
#define CLK100_INT_PEND                    (0x0200)
#define DIP_INT_PEND                       (0x0400)
#define DSP_INT_PEND                       (0x0800)


/*====================================================*/
struct __SPI_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_SPI_ON                              : 1;
    WORD BITFLD_SPI_PHA                             : 1;
    WORD BITFLD_SPI_POL                             : 1;
    WORD BITFLD_SPI_CLK                             : 2;
    WORD BITFLD_SPI_DO                              : 1;
    WORD BITFLD_SPI_SMN                             : 1;
    WORD BITFLD_SPI_WORD                            : 2;
};

#define SPI_ON                             (0x0001)
#define SPI_PHA                            (0x0002)
#define SPI_POL                            (0x0004)
#define SPI_CLK                            (0x0018)
#define SPI_DO                             (0x0020)
#define SPI_SMN                            (0x0040)
#define SPI_WORD                           (0x0180)

/*====================================================*/
struct __TAM_STATUS_REG
/*====================================================*/
{
    WORD BITFLD_TAM_READY                           : 1;
};

#define TAM_READY                          (0x0001)

/*====================================================*/
struct __TAM_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_TAM_RESET                           : 1;
    WORD BITFLD_TAM_START                           : 1;
};

#define TAM_RESET                          (0x0001)
#define TAM_START                          (0x0002)


/*====================================================*/
struct __TIM_CTRL_REG
/*====================================================*/
{
    WORD BITFLD_SYSMODE                            : 2;
    WORD BITFLD_DBUF                               : 1;
    WORD BITFLD_SYSPLUS                            : 1;
};

#define SYSMODE                            (0x0003)
#define DBUF                               (0x0004)
#define SYSPLUS                            (0x0008)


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
};

#define TIM0_CTRL                          (0x0001)
#define TIM1_CTRL                          (0x0002)
#define CLK_CTRL0                          (0x0004)
#define CLK_CTRL1                          (0x0008)
#define WDOG_CTRL                          (0x0010)
#define TIM1_MODE                          (0x0020)
#define CLK_DIV8                           (0x0040)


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




#define	SHF(a)	((a)>>12)
#define	MSK(a)	(((a)&0xf) << SHF(a))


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
