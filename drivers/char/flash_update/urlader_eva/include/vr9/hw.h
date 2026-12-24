/*-----------------------------------------------------------------------------*/
/*                                                                             */
/*   Copyright (C) 1999-2003 by Texas Instruments, Inc.  All rights reserved.  */
/*   Copyright (C) 2001-2003 Telogy Networks.	    						   */
/*                                                                             */
/*-----------------------------------------------------------------------------*/

#ifndef	_HARDWARE_H_ADAM2_
#define	_HARDWARE_H_ADAM2_

#if !defined(FLASH_UPDATE_DRIVER)
#define CONFIG_PAGE_SIZE_4KB        /*--- for mipsregs.h ---*/
#endif

#define EMIF_SDRAM_BASE     0x80000000

#define KSEG_MSK     	    0xe0000000
#define KSEG0BASE           0x80000000
#define KSEG1BASE           0xa0000000

#ifdef __ASSEMBLY__
#define KSEG1(addr)     (((addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)     ( (addr) & ~KSEG_MSK)
#else
#define KSEG1(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG1BASE)
#define KSEG0(addr)     (((UINT32)(addr) & ~KSEG_MSK) | KSEG0BASE)
#define KUSEG(addr)   	((UINT32)(addr) & ~KSEG_MSK)
#endif

#define UNCACHED(addr)	KSEG1(addr)
#define CACHED(addr)	KSEG0(addr)
#define PHYS(addr)		KUSEG(addr)

#define CONFIG_CACHE_LINE_SIZE      32
#define CONFIG_DCACHE_SIZE      (1024*32)
#define CONFIG_ICACHE_SIZE      (1024*32)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MHZ(x)                    ((x) * 1000 * 1000)

/*------------------------------------------------------------------------------------------*\
 * die Länge des SPI-Boot Headers - wird mit ar9_spi_boot.exe hinzugefügt 
 * leider ist die Länge von den Einstellungen in ram_250_vr9.conf abhängig, muss also 
 * nachjustiert werden
\*------------------------------------------------------------------------------------------*/
#define VR9_SPI_LOAD_HEADER_OFFSET   0x244  

#define AR9_CLOCK_BASE_ADDR         (KSEG1(0x1F103000))

#define AR9_RESET_BASE_ADDR         (KSEG1(0x1F203000))
#define RESET_BASE 		            AR9_RESET_BASE_ADDR
#define     RESET_STATUS_OFF                0x04

#define RCU_BASE                    (KSEG1(0x1F203000))
#define RCU_RST_REQ_OFF                 0x10
#define RCU_STS_OFF                     0x14

/***Reset Request Register***/ 
#define RCU_RST_ALL                     (0x40000000)
#define RCU_RST_REQ_CPU0                (1 << 31)
#define RCU_RST_REQ_CPU1                (1 << 3)
#define RCU_RST_REQ_CPUSUB              (1 << 29)
#define RCU_RST_REQ_HRST                (1 << 28)
#define RCU_RST_REQ_WDT0                (1 << 27)
#define RCU_RST_REQ_WDT1                (1 << 26)
#define RCU_RST_REQ_CFG_GET(value)      (((value) >> 23) & ((1 << 3) - 1))
#define RCU_RST_REQ_CFG_SET(value)      (((( 1 << 3) - 1) & (value)) << 23)
#define RCU_RST_REQ_SWTBOOT             (1 << 22)
#define RCU_RST_REQ_DMA                 (1 << 21)
#define RCU_RST_REQ_ARC_JTAG            (1 << 20)
#define RCU_RST_REQ_ETHPHY0             (1 << 19)
#define RCU_RST_REQ_CPU0_BR             (1 << 18)

#define RCU_RST_REQ_AFE			        (1 << 11)
#define RCU_RST_REQ_DFE			        (1 << 7)

/* CPU0, CPU1, CPUSUB, HRST, WDT0, WDT1, DMA, ETHPHY1, ETHPHY0 */
#define RCU_RST_REQ_ALL                 BSP_RST_ALL

#define DDR_CTL_BASE                (KSEG1(0x1F401000))

#define AMC_BASE                    (KSEG1(0x19148000))            /*--- AsyncMemoryController ---*/
#define AR9_UARTA_BASE              (KSEG1(0x1E100400))
#define VR9_GPIO_BASE               (KSEG1(0x1E100B00))
#define     P0_OUT_OFF                  0x10
#define     P1_OUT_OFF                  0x40
#define     P2_OUT_OFF                  0x70
#define     P3_OUT_OFF                  0xA0
#define     P0_IN_OFF                   0x14
#define     P1_IN_OFF                   0x44
#define     P2_IN_OFF                   0x74
#define     P3_IN_OFF                   0xA4
#define     P0_DIR_OFF                  0x18
#define     P1_DIR_OFF                  0x48
#define     P2_DIR_OFF                  0x78
#define     P3_DIR_OFF                  0xA8
#define     P0_ALTSEL0_OFF              0x1C
#define     P1_ALTSEL0_OFF              0x4C
#define     P2_ALTSEL0_OFF              0x7C
#define     P3_ALTSEL0_OFF              0xAC
#define     P0_ALTSEL1_OFF              0x20
#define     P1_ALTSEL1_OFF              0x50
#define     P2_ALTSEL1_OFF              0x80
#define     P3_ALTSEL1_OFF              0x64
#define     P0_OD_OFF                   0x24
#define     P1_OD_OFF                   0x54
#define     P2_OD_OFF                   0x84
#define     P3_OD_OFF                   0x34
#define     P3_PUDSEL_OFF               0x38

#define AR9_UARTB_BASE              (KSEG1(0x1E100C00))

#define AR9_SPI_BASE                (KSEG1(0x1E100800))
#define VR9_SPI_BASE                (KSEG1(0x1E100800))
#define     SPI_REG_CLC_OFF                 0x00
#define     SPI_REG_PISEL_OFF               0x04
#define     SPI_REG_ID_OFF                  0x08
#define     SPI_REG_CON_OFF                 0x10
#define     SPI_REG_STAT_OFF                0x14
#define     SPI_REG_WHBSTATE_OFF            0x18
#define     SPI_REG_TB_OFF                  0x20
#define     SPI_REG_RB_OFF                  0x24
#define     SPI_REG_RXFCON_OFF              0x30
#define     SPI_REG_TXFCON_OFF              0x34
#define     SPI_REG_FSTAT_OFF               0x38
#define     SPI_REG_BRT_OFF                 0x40
#define     SPI_REG_BRSTAT_OFF              0x44
#define     SPI_REG_SFCON_OFF               0x60
#define     SPI_REG_SFSTAT_OFF              0x64
#define     SPI_REG_GPOCON_OFF              0x70
#define     SPI_REG_GPOSTAT_OFF             0x74
#define     SPI_REG_FGPO_OFF                0x78
#define     SPI_REG_RXREQ_OFF               0x80
#define     SPI_REG_RXCNT_OFF               0x84
#define     SPI_REG_DMACON_OFF              0xEC
#define     SPI_REG_IRNEN_OFF               0xF4
#define     SPI_REG_IRNICR_OFF              0xF8
#define     SPI_REG_IRNCR_OFF               0xFC

#define VR9_PMU_BASE                (KSEG1(0x1F102000))
#define BSP_PMU_BASE_ADDR 			(KSEG1(0x1F102000))
#define PMU_PWDCR_OFF       0x1C
#define PMU_PWDCR1_OFF      0x24
#define PMU_SR_OFF          0x20
#define PMU_SR1_OFF         0x28

#define BSP_PMU_PCIE0_EN        (1 << 31)
#define BSP_PMU_GPHY            (1 << 30)
#define BSP_PMU_PPE_TOP         (1 << 29)
#define PMU_DDR_DPD     (1<<29) 
#define BSP_PMU_SWITCH			(1 << 28)
#define PMU_SWITCH      (1<<28)
#define BSP_PMU_USB1			(1 << 27)
#define PMU_USB1        (1<<27)
#define BSP_PMU_USB1_PHY		(1 << 26)
#define PMU_USB1_P      (1<<26)
#define BSP_PMU_TDM			    (1 << 25)
#define PMU_TDM         (1<<25)
#define BSP_PMU_PPE_DPSS		(1 << 24)
#define PMU_DDR_MEM     (1<<25)
#define BSP_PMU_PPE_DPLUS		(1 << 23)
#define PMU_PPE_DP      (1<<23)
#define BSP_PMU_PPE_EMA			(1 << 22)
#define PMU_EMA         (1<<22)
#define BSP_PMU_PPE_TC			(1 << 21)
#define PMU_PPE_TC      (1<<21)
#define BSP_PMU_DEU			    (1 << 20)
#define PMU_DEU         (1<<20)
#define BSP_PMU_SSL01           (1 << 19)
#define BSP_PMU_PPE_QSB         (1 << 18)
#define BSP_PMU_UART1			(1 << 17)
#define PMU_UART1       (1<<17)
#define BSP_PMU_SDIO			(1 << 16)
#define PMU_SDIO        (1<<16)
#define BSP_PMU_AHBM            (1 << 15)
#define PMU_AHB         (1<<15)
#define BSP_PMU_FPIM            (1 << 14)
#define PMU_FPI0        (1<<14)
#define BSP_PMU_AHBS			(1 << 13)
#define BSP_PMU_GPTC			(1 << 12)
#define PMU_GPTC        (1<<12)
#define BSP_PMU_LEDC			(1 << 11)
#define PMU_LEDC        (1<<11)
#define BSP_PMU_EBU			    (1 << 10)
#define PMU_EBU         (1<<10)
#define BSP_PMU_DSL			    (1 << 9)
#define PMU_DSL         (1<<9)
#define BSP_PMU_SPI			    (1 << 8)
#define PMU_SPI         (1<<8)
#define BSP_PMU_USIF			(1 << 7)
#define PMU_UART0       (1<<7)
#define BSP_PMU_USB0			(1 << 6)
#define PMU_USB0        (1<<6)
#define BSP_PMU_DMA             (1 << 5)
#define PMU_DMA         (1<<5)
#define BSP_PMU_PCI			    (1 << 4)
#define PMU_PCI         (1<<4)
#define BSP_PMU_DEV1			(1 << 3)
#define BSP_PMU_DFEV0			(1 << 2)
#define BSP_PMU_FPIS            (1 << 1)
#define PMU_FPI1        (1<<1)
#define BSP_PMU_USB0_PHY		(1 << 0)
#define PMU_USB0_P      (1<<0)


#define VR9_CGU_BASE             (KSEG1(0x1F103000))
#define     CGU_PLL0_CFG_OFF        0x04
#define     CGU_PLL1_CFG_OFF        0x08
#define     CGU_SYS_OFF             0x0C
#define     CGU_CLKFSR_OFF          0x10
#define     CGU_CLKGSR_OFF          0x14
#define     CGU_CLKGCR0_OFF         0x18
#define     CGU_CLKGCR1_OFF         0x1C
#define     CGU_UPDATE_OFF          0x20
#define     CGU_IF_CLK_OFF          0x24
#define     CGU_DDR_OFF             0x28
#define     CGU_CT1SR_OFF           0x2C
#define     CGU_CT_KVAL_OFF         0x30
#define     CGU_PCMCR_OFF           0x34
#define     CGU_PCI_CR_OFF          0x38
#define     CGU_GPHY1_CFG_OFF       0x40
#define     CGU_GPHY0_CFG_OFF       0x4C
#define     CGU_PLL2_CFG_OFF        0x60

#define VR9_DMA_BASE                (KSEG1(0x1E104100))


#define VR9_EBU_BASE                (KSEG1(0x1E105300))   

#define VR9_SWITCH_BASE             (KSEG1(0x1E108000))
#define VR9_ETHSW_MAC_CTRL_0            (VR9_SWITCH_BASE + (0x900 * 4) + (0x3 * 4))
#define VR9_ETHSW_MAC_CTRL_1            (VR9_SWITCH_BASE + (0x900 * 4) + (0x4 * 4))
#define VR9_ETHSW_MAC_CTRL_2            (VR9_SWITCH_BASE + (0x900 * 4) + (0x5 * 4))
#define VR9_ETHSW_MAC_CTRL_3            (VR9_SWITCH_BASE + (0x900 * 4) + (0x6 * 4))
#define VR9_ETHSW_MAC_CTRL_4            (VR9_SWITCH_BASE + (0x900 * 4) + (0x7 * 4))
#define VR9_ETHSW_MAC_CTRL_5            (VR9_SWITCH_BASE + (0x900 * 4) + (0x8 * 4))
#define VR9_ETHSW_MAC_CTRL_6            (VR9_SWITCH_BASE + (0x900 * 4) + (0x9 * 4))

#define VR9_MAC_0_CTRL_0                (VR9_SWITCH_BASE + (0x903 * 4) )
#define VR9_MAC_1_CTRL_0                (VR9_SWITCH_BASE + (0x90F * 4) )
#define VR9_MAC_2_CTRL_0                (VR9_SWITCH_BASE + (0x91B * 4) )
#define VR9_MAC_3_CTRL_0                (VR9_SWITCH_BASE + (0x927 * 4) )
#define VR9_MAC_4_CTRL_0                (VR9_SWITCH_BASE + (0x933 * 4) )
#define VR9_MAC_5_CTRL_0                (VR9_SWITCH_BASE + (0x93F * 4) )
#define VR9_MAC_6_CTRL_0                (VR9_SWITCH_BASE + (0x94B * 4) )

#define VR9_ETHSW_BM_RAM_VAL_3_REG      (VR9_SWITCH_BASE + (0x40 * 4))
#define VR9_ETHSW_BM_RAM_VAL_2_REG      (VR9_SWITCH_BASE + (0x41 * 4))
#define VR9_ETHSW_BM_RAM_VAL_1_REG      (VR9_SWITCH_BASE + (0x42 * 4))
#define VR9_ETHSW_BM_RAM_VAL_0_REG      (VR9_SWITCH_BASE + (0x43 * 4))
#define VR9_ETHSW_BM_RAM_ADDR_REG       (VR9_SWITCH_BASE + (0x44 * 4))
#define VR9_ETHSW_BM_RAM_CTRL_REG       (VR9_SWITCH_BASE + (0x45 * 4))

#define VR9_ETHSW_BM_FSQM_GCTRL         (VR9_SWITCH_BASE + (0x46 * 4))
#define VR9_ETHSW_BM_CONS_SEG           (VR9_SWITCH_BASE + (0x47 * 4))
#define VR9_ETHSW_BM_CONS_PKT           (VR9_SWITCH_BASE + (0x48 * 4))

#define VR9_ETHSW_BM_GCTRL              (VR9_SWITCH_BASE + (0x49 * 4))

#define VR9_ETHSW_SDMA_PORT_PDI_0	    (VR9_SWITCH_BASE + (0xBC0 * 4))
#define VR9_ETHSW_SDMA_PORT_PDI_1	    (VR9_SWITCH_BASE + (0xBC6 * 4))
#define VR9_ETHSW_SDMA_PORT_PDI_2	    (VR9_SWITCH_BASE + (0xBCC * 4))
#define VR9_ETHSW_SDMA_PORT_PDI_3	    (VR9_SWITCH_BASE + (0xBD2 * 4))
#define VR9_ETHSW_SDMA_PORT_PDI_4	    (VR9_SWITCH_BASE + (0xBD8 * 4))
#define VR9_ETHSW_SDMA_PORT_PDI_5	    (VR9_SWITCH_BASE + (0xBDE * 4))
#define VR9_ETHSW_SDMA_PORT_PDI_6	    (VR9_SWITCH_BASE + (0xBE4 * 4))

#define VR9_ETHSW_PCE_PMAP_2            (VR9_SWITCH_BASE + (0x454 * 4))
#define VR9_ETHSW_PCE_PMAP_3            (VR9_SWITCH_BASE + (0x455 * 4))   


#define VR9_SWITCH_TOP_BASE         (VR9_SWITCH_BASE + (0xC40 * 4))     /*--- 0x3100 ---*/
#define VR9_ETHSW_TOP               VR9_SWITCH_TOP_BASE

#define VR9_ETHSW_GLOB_CTRL         (VR9_SWITCH_TOP_BASE + 0)

#define VR9_ETHSW_MDC_CFG_0             ( VR9_ETHSW_TOP + (0xb  * 4))
#define VR9_ETHSW_CFG_0_PEN_0           0       /*Polling state machine enable */
#define VR9_ETHSW_CFG_0_PEN_1           1       /*Polling state machine enable */
#define VR9_ETHSW_CFG_0_PEN_2           2       /*Polling state machine enable */
#define VR9_ETHSW_CFG_0_PEN_3           3       /*Polling state machine enable */
#define VR9_ETHSW_CFG_0_PEN_4           4       /*Polling state machine enable */
#define VR9_ETHSW_CFG_0_PEN_5           5       /*Polling state machine enable */

#define VR9_ETHSW_MDC_CFG_1             ( VR9_ETHSW_TOP  + (0xc * 4))
#define VR9_ETHSW_CFG_1_RES             15      /*MDIO Hardware Reset*/
#define VR9_ETHSW_CFG_1_MCEN            8       /*MDC clock enable*/
#define VR9_ETHSW_CFG_1_FREQ            0       /*MDIO interface clock rate*/

#define VR9_ETHSW_PHY_ADDR0             ( VR9_ETHSW_TOP  + (0x15 * 4))
#define VR9_ETHSW_PHY_ADDR1             ( VR9_ETHSW_TOP  + (0x14 * 4))
#define VR9_ETHSW_PHY_ADDR2             ( VR9_ETHSW_TOP  + (0x13 * 4))
#define VR9_ETHSW_PHY_ADDR3             ( VR9_ETHSW_TOP  + (0x12 * 4))
#define VR9_ETHSW_PHY_ADDR4             ( VR9_ETHSW_TOP  + (0x11 * 4))
#define VR9_ETHSW_PHY_ADDR5             ( VR9_ETHSW_TOP  + (0x10 * 4))
#define     PHY_PORT_LINK_AUTO          (0 << 13)         
#define     PHY_PORT_LINK_UP            (1 << 13)       
#define     PHY_PORT_LINK_DOWN          (2 << 13)        
#define     PHY_PORT_SPEED_10           (0 << 11)        
#define     PHY_PORT_SPEED_100          (1 << 11)
#define     PHY_PORT_SPEED_1G           (2 << 11)
#define     PHY_PORT_SPEED_AUTO         (3 << 11)
#define     PHY_PORT_FULLDUPLEX_AUTO    (0 << 9)
#define     PHY_PORT_FULLDUPLEX_EN      (1 << 9)
#define     PHY_PORT_FULLDUPLEX_DIS     (3 << 9)
#define     PHY_PORT_FLOWTX_AUTO        (0 << 7)
#define     PHY_PORT_FLOWTX_EN          (1 << 7)
#define     PHY_PORT_FLOWTX_DIS         (3 << 7)
#define     PHY_PORT_FLOWRX_AUTO        (0 << 5)
#define     PHY_PORT_FLOWRX_EN          (1 << 5)
#define     PHY_PORT_FLOWRX_DIS         (3 << 5)

#define VR9_ETHSW_MII_CFG_0             ( VR9_ETHSW_TOP + (0x36 * 4))
#define VR9_ETHSW_PCDU_0                ( VR9_ETHSW_TOP + (0x37 * 4))
#define VR9_ETHSW_MII_CFG_1             ( VR9_ETHSW_TOP + (0x38 * 4))
#define VR9_ETHSW_PCDU_1                ( VR9_ETHSW_TOP + (0x39 * 4))
#define VR9_ETHSW_MII_CFG_2             ( VR9_ETHSW_TOP + (0x3a * 4))
#define VR9_ETHSW_MII_CFG_3             ( VR9_ETHSW_TOP + (0x3c * 4))
#define VR9_ETHSW_MII_CFG_4             ( VR9_ETHSW_TOP + (0x3e * 4))
#define VR9_ETHSW_MII_CFG_5             ( VR9_ETHSW_TOP + (0x40 * 4))
#define VR9_ETHSW_PCDU_5                ( VR9_ETHSW_TOP + (0x41 * 4))

#define VR9_ETHSW_MII_CFG_RES           (1<<15)      /*Hardware reset */
#define VR9_ETHSW_MII_CFG_EN            (1<<14)      /*xMII interface enable*/
#define VR9_ETHSW_MII_CFG_RMII          (1<<7)       /* RMII Ref clock direction input(0)/output(1) */
#define VR9_ETHSW_MII_CFG_MIIRATE_M2P5  (0<<4)     /*xMII port interface clock rate 2.5MHz */
#define VR9_ETHSW_MII_CFG_MIIRATE_M25   (1<<4)     /*xMII port interface clock rate 25MHz */
#define VR9_ETHSW_MII_CFG_MIIRATE_M125  (2<<4)     /*xMII port interface clock rate 125MHz */
#define VR9_ETHSW_MII_CFG_MIIRATE_M50   (3<<4)     /*xMII port interface clock rate 50MHz */
#define VR9_ETHSW_MII_CFG_MIIRATE_AUTO  (4<<4)     /*xMII port interface clock rate, speed used from autopolling */

#define VR9_ETHSW_MII_CFG_MIIMODE_MIIP  (0<<0)     /*MII PHY  mode */
#define VR9_ETHSW_MII_CFG_MIIMODE_MIIM  (1<<0)     /*MII MAC mode */
#define VR9_ETHSW_MII_CFG_MIIMODE_RMIIP (2<<0)     /*RMII PHY mode */
#define VR9_ETHSW_MII_CFG_MIIMODE_RMIIM (3<<0)     /*RMII MAC mode */
#define VR9_ETHSW_MII_CFG_MIIMODE_RGMII (4<<0)     /*RGMII mode */
#define VR9_ETHSW_MII_CFG_MIIMODE_INTERN  (1<<0)     /*MII internal PHY  mode */

#define VR9_ETHSW_MAC_CTRL_GMII         0   /* <1:0>  interface mode selection */
#define VR9_ETHSW_MAC_CTRL_GMII_AUTO            0
#define VR9_ETHSW_MAC_CTRL_GMII_MII             1 /*MII/RMII interface mode at 10, 100 or 200 Mbit/s */
#define VR9_ETHSW_MAC_CTRL_GMII_GMII            2       /* GMII/RGMII interface mode at 1000 Mbit/s */

#define VR9_ETHSW_PMAC_HD_CTL           ( VR9_ETHSW_TOP + (0x82 * 4))
#define VR9_ETHSW_PMAC_HD_CTL_RST       (1<<8)  /* Remove special tag */
#define VR9_ETHSW_PMAC_HD_CTL_AST       (1<<7)  /* Add special tag */
#define VR9_ETHSW_PMAC_HD_CTL_RXSH      (1<<6)  /* Add status header from DMA to PMAC */
#define VR9_ETHSW_PMAC_HD_CTL_RL2       (1<<5)  /* Remove Layer 2 header */
#define VR9_ETHSW_PMAC_HD_CTL_RC        (1<<4)  /* Remove CRC  for packets from PMAC to DMA*/
#define VR9_ETHSW_PMAC_HD_CTL_AS        (1<<3)  /* Add status header from PMAC to DMA*/
#define VR9_ETHSW_PMAC_HD_CTL_AC        (1<<2)  /* Add  CRC  for packets from DMA to PMAC*/
#define VR9_ETHSW_PMAC_HD_CTL_TAG       (1<<1)  /* Add  Tag, enable the VLAN tag to packets comming from DMA to PMAC and going to the switch */
#define VR9_ETHSW_PMAC_HD_CTL_ADD       (1<<0)  /* Add  header  tag for packets comming from DMA to PMAC and going to the swicth*/

#define BSP_RCU_BASE_ADDR 		    (KSEG1(0x1F203000))
#define VR9_RCU_BASE                (KSEG1(0x1F203000))
#define     RESET_STATUS_OFF                0x04
#define     RCU_RST_REQ_OFF                 0x10
#define     RCU_STS_OFF                     0x14

#define BSP_RST_ALL                  (0x40000000)
/***Reset Request Register***/ 
#define BSP_RCU_RST_REQ_CPU0                 (1 << 31)
#define BSP_RCU_RST_REQ_CPU1                 (1 << 3)
#define BSP_RCU_RST_REQ_CPUSUB               (1 << 29)
#define BSP_RCU_RST_REQ_HRST                 (1 << 28)
#define BSP_RCU_RST_REQ_WDT0                 (1 << 27)
#define BSP_RCU_RST_REQ_WDT1                 (1 << 26)
#define BSP_RCU_RST_REQ_CFG_GET(value)       (((value) >> 23) & ((1 << 3) - 1))
#define BSP_RCU_RST_REQ_CFG_SET(value)       (((( 1 << 3) - 1) & (value)) << 23)
#define BSP_RCU_RST_REQ_SWTBOOT              (1 << 22)
#define BSP_RCU_RST_REQ_DMA                  (1 << 21)
#define BSP_RCU_RST_REQ_ARC_JTAG              (1 << 20)
#define BSP_RCU_RST_REQ_ETHPHY0              (1 << 19)
#define BSP_RCU_RST_REQ_CPU0_BR              (1 << 18)

#define BSP_RCU_RST_REQ_AFE			(1 << 11)
#define BSP_RCU_RST_REQ_DFE			(1 << 7)

/* CPU0, CPU1, CPUSUB, HRST, WDT0, WDT1, DMA, ETHPHY1, ETHPHY0 */
#define BSP_RCU_RST_REQ_ALL                  BSP_RST_ALL

#define VR9_DDR_BASE                (KSEG1(0x1f401000))
#define DDRCTRL_BASE                VR9_DDR_BASE

#endif /* _HARDWARE_H_ADAM2_ */


