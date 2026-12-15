/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_clock_h_
#define _hw_clock_h_


/*------------------------------------------------------------------------------------------------------------------------*\
  PowerDownControlRegister
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_PDCR_OFF                    0x00
#define CLK_PDCR 	        (*(volatile unsigned *)(CLOCK_BASE+CLK_PDCR_OFF))

#define PDCR_BIT_GIBPD(mode)             ((mode) << 30)
#define PDCR_BIT_GIBPD_MODE_RUN		     0
#define PDCR_BIT_GIBPD_MODE_IDLE	     1
#define PDCR_BIT_GIBPD_MODE_STANDBY      2
#define PDCR_BIT_GIBPD_MODE_POWER_DOWN   3

#if 0
/*--- bit 29-28 reserved ---*/
#define PDCR_BIT_VLYNQ0                  27
/*--- bit 26-25 reserved ---*/
#define PDCR_BIT_EPHY                    24
/*--- bit 23 reserved ---*/
#define PDCR_BIT_EMAC1                   22
/*--- bit 21 reserved ---*/
#define PDCR_BIT_EMAC0                   20
#define PDCR_BIT_TIMER1                  19
#define PDCR_BIT_TIMER0                  18
/*--- bit 17 reserved ---*/
#define PDCR_BIT_BIST                    16
#define PDCR_BIT_DMA                     15
#define PDCR_BIT_ROM                     14
#define PDCR_BIT_RAM                     13
#define PDCR_BIT_ADSP                    12
/*--- bit 11 reserved ---*/
#define PDCR_BIT_EMIF                    10
#define PDCR_BIT_ADSL                    9
#define PDCR_BIT_SAR                     8
#define PDCR_BIT_VLYNQ1                  7
#define PDCR_BIT_GPIO                    6
#define PDCR_BIT_VDMA                    5
#define PDCR_BIT_IIC                     4
#define PDCR_BIT_UART1                   3
#define PDCR_BIT_UART0                   2
#define PDCR_BIT_WDT                     1
#define PDCR_BIT_USB                     0
#endif

/*--- bit 29-28 reserved ---*/
#define PDCR_MASK_VLYNQ0                  (1 << 27)
/*--- bit 26-25 reserved ---*/
#define PDCR_MASK_EPHY                    (1 << 24)
/*--- bit 23 reserved ---*/
#define PDCR_MASK_EMAC1                   (1 << 22)
/*--- bit 21 reserved ---*/
#define PDCR_MASK_EMAC0                   (1 << 20)
#define PDCR_MASK_TIMER1                  (1 << 19)
#define PDCR_MASK_TIMER0                  (1 << 18)
/*--- bit 17 reserved ---*/
#define PDCR_MASK_BIST                    (1 << 16)
#define PDCR_MASK_DMA                     (1 << 15)
#define PDCR_MASK_ROM                     (1 << 14)
#define PDCR_MASK_RAM                     (1 << 13)
#define PDCR_MASK_ADSP                    (1 << 12)
/*--- bit 11 reserved ---*/
#define PDCR_MASK_EMIF                    (1 << 10)
#define PDCR_MASK_ADSL                    (1 <<  9)
#define PDCR_MASK_SAR                     (1 <<  8)
#define PDCR_MASK_VLYNQ1                  (1 <<  7)
#define PDCR_MASK_GPIO                    (1 <<  6)
#define PDCR_MASK_VDMA                    (1 <<  5)
#define PDCR_MASK_IIC                     (1 <<  4)
#define PDCR_MASK_UART1                   (1 <<  3)
#define PDCR_MASK_UART0                   (1 <<  2)
#define PDCR_MASK_WDT                     (1 <<  1)
#define PDCR_MASK_USB                     (1 <<  0)

/*--- bit 29-28 reserved ---*/
#define PDCR_BIT_VLYNQ0                  (1 << 27)
/*--- bit 26-25 reserved ---*/
#define PDCR_BIT_EPHY                    (1 << 24)
/*--- bit 23 reserved ---*/
#define PDCR_BIT_EMAC1                   (1 << 22)
/*--- bit 21 reserved ---*/
#define PDCR_BIT_EMAC0                   (1 << 20)
#define PDCR_BIT_TIMER1                  (1 << 19)
#define PDCR_BIT_TIMER0                  (1 << 18)
/*--- bit 17 reserved ---*/
#define PDCR_BIT_BIST                    (1 << 16)
#define PDCR_BIT_DMA                     (1 << 15)
#define PDCR_BIT_ROM                     (1 << 14)
#define PDCR_BIT_RAM                     (1 << 13)
#define PDCR_BIT_ADSP                    (1 << 12)
/*--- bit 11 reserved ---*/
#define PDCR_BIT_EMIF                    (1 << 10)
#define PDCR_BIT_ADSL                    (1 <<  9)
#define PDCR_BIT_SAR                     (1 <<  8)
#define PDCR_BIT_VLYNQ1                  (1 <<  7)
#define PDCR_BIT_GPIO                    (1 <<  6)
#define PDCR_BIT_VDMA                    (1 <<  5)
#define PDCR_BIT_IIC                     (1 <<  4)
#define PDCR_BIT_UART1                   (1 <<  3)
#define PDCR_BIT_UART0                   (1 <<  2)
#define PDCR_BIT_WDT                     (1 <<  1)
#define PDCR_BIT_USB                     (1 <<  0)

/*------------------------------------------------------------------------------------------------------------------------*\
  PullDown/UpControlRegister
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_PDUCR_OFF                       0x08
#define CLK_PDUCR 	(*(volatile unsigned *)(CLOCK_BASE+CLK_PDUCR_OFF))

#define PDUCR_BIT_EMIF                      (1 << 30)
#define PDUCR_BIT_JTAG                      (1 << 29)
#define PDUCR_BIT_MBSP0_TFS                 (1 << 28)
#define PDUCR_BIT_MBSP0_RFS                 (1 << 27)
#define PDUCR_BIT_MBSP0_TD                  (1 << 26)
#define PDUCR_BIT_MBSP0_RD                  (1 << 25)
#define PDUCR_BIT_MBSP0_RCLK                (1 << 24)
#define PDUCR_BIT_MBSP0_TCLK                (1 << 23)
#define PDUCR_BIT_EPHY_FDUPLEX              (1 << 22)
#define PDUCR_BIT_EPHY_ACTIVITY             (1 << 21)
#define PDUCR_BIT_EPHY_LINKON               (1 << 20)
#define PDUCR_BIT_EPHY_SPEED100             (1 << 19)
#define PDUCR_BIT_EINT1                     (1 << 18)
#define PDUCR_BIT_EINT0                     (1 << 17)
#define PDUCR_BIT_MII_DCLK                  (1 << 16)
#define PDUCR_BIT_MII_DIO                   (1 << 15)
#define PDUCR_BIT_RESERVED_14               (1 << 14)
#define PDUCR_BIT_EXT_AFE_CDOUT             (1 << 13)
#define PDUCR_BIT_EXT_AFE_CDIN              (1 << 12)
#define PDUCR_BIT_EXT_AFE_RXD0              (1 << 11)
#define PDUCR_BIT_EXT_AFE_RXD1              (1 << 10)
#define PDUCR_BIT_EXT_AFE_RX_FS             (1 <<  9)
#define PDUCR_BIT_EXT_AFE_TXD               (1 <<  8)
#define PDUCR_BIT_EXT_AFE_TX_FS             (1 <<  7)
#define PDUCR_BIT_EXT_AFE_SCLK              (1 <<  6)
#define PDUCR_BIT_FSER_CLK                  (1 <<  5)
#define PDUCR_BIT_FSER_D                    (1 <<  4)
#define PDUCR_BIT_UART0_RTS                 (1 <<  3)
#define PDUCR_BIT_UART0_CTS                 (1 <<  2)
#define PDUCR_BIT_UART0_TDx                 (1 <<  1)
#define PDUCR_BIT_UART0_RDx                 (1 <<  0)

/*------------------------------------------------------------------------------------------------------------------------*\
  Wake-UpControlRegister
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_WKCR_OFF                        0x0C
#define CLK_WKCR 	(*(volatile unsigned *)(CLOCK_BASE+CLK_WKCR_OFF))

/*--- OHIO ---*/
#define PLLM                0x10

#define SCLK_OFF            0x100
#define OHIO_SYSTEM_PLLM    (*(volatile unsigned *)(CLOCK_BASE + SCLK_OFF + PLLM))

#define MCLK_OFF            0x80
#define OHIO_MIPS_PLLM      (*(volatile unsigned *)(CLOCK_BASE + MCLK_OFF + PLLM))
        
/*--- Sangam ---*/
/*------------------------------------------------------------------------------------------------------------------------*\
  SystemClockControlRegister
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_SCLKCR_OFF                  0x20
#define CLK_SCLKCR      (*(volatile unsigned *)(CLOCK_BASE+CLK_SCLKCR_OFF))
#define SCLKCR          CLK_SCLKCR

#define CLK_PRE_CLK_DIV(factor)			((factor) << 16)
#define CLK_POST_CLK_DIV(factor)		((factor) <<  0)

/*------------------------------------------------------------------------------------------------------------------------*\
  SystemClockPLL
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_SCLKPLLCR_OFF                  0x30
#define CLK_SCLKPLLCR   (*(volatile unsigned *)(CLOCK_BASE+CLK_SCLKPLLCR_OFF))
#define SCLKPLLCR       CLK_SCLKPLLCR

#define CLK_CLKPLL_BIT_PLL_MUL(factor)		((factor) << 12)
#define CLK_CLKPLL_BIT_PLL_DIV			(1 << 11)
#define CLK_CLKPLL_BIT_PLL_COUNT(value)		((value) <<  3)
#define CLK_CLKPLL_BIT_EN_PLL			(1 <<  2)
#define CLK_CLKPLL_BIT_PLL_MODE			(1 <<  1)
#define CLK_CLKPLL_BIT_STATUS			(1 <<  0)

/*------------------------------------------------------------------------------------------------------------------------*\
  MIPSClockControlRegister
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_MCLKCR_OFF                      0x40
#define CLK_MCLKCR      (*(volatile unsigned *)(CLOCK_BASE+CLK_MCLKCR_OFF))
#define MCLKCR          CLK_MCLKCR

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_MCLKPLLCR_OFF                   0x50
#define CLK_MCLKPLLCR   (*(volatile unsigned *)(CLOCK_BASE+CLK_MCLKPLLCR_OFF))
#define MCLKPLLCR       CLK_MCLKPLLCR

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_UCLKCR_OFF                      0x60
#define CLK_UCLKCR      (*(volatile unsigned *)(CLOCK_BASE+CLK_UCLKCR_OFF))

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_UCLKPLLCR_OFF                   0x70
#define CLK_UCLKPLLCR   (*(volatile unsigned *)(CLOCK_BASE+CLK_UCLKPLLCR_OFF))

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_ADSL_CLK0_CR_OFF                0x80
#define CLK_ADSL_CLK0_CR   (*(volatile unsigned *)(CLOCK_BASE+CLK_ADSL_CLK0_CR_OFF))

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_ADSL_CLKPLL0_CR_OFF             0x90
#define CLK_ADSL_CLKPLL0_CR   (*(volatile unsigned *)(CLOCK_BASE+CLK_ADSL_CLKPLL0_CR_OFF))

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_ADSL_CLK1_CR_OFF                0xA0
#define CLK_ADSL_CLK1_CR   (*(volatile unsigned *)(CLOCK_BASE+CLK_ADSL_CLK1_CR_OFF))

/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#define CLK_ADSL_CLKPLL1_CR_OFF             0xB0
#define CLK_ADSL_CLKPLL1_CR   (*(volatile unsigned *)(CLOCK_BASE+CLK_ADSL_CLKPLL1_CR_OFF))
#define ADSL_CLKPLL_BIT_DIVM(Mode)		((Mode) << 4)
#define ADSL_CLKPLL_BIT_LOCK_TIME(LockTime)	((LockTime << 8)
#define ADSL_CLKPLL_BIT_STATUS			(1 << 16)


#endif /*--- #ifndef _hw_clock_h_ ---*/
