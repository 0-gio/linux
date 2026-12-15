/**
 ** FILE NAME    : ifxmips_7port_sw_reg.h
 ** PROJECT      : IFX UEIP
 ** MODULES      : ETH
 ** DATE         : 24 July 2009
 ** AUTHOR       : Reddy Mallikarjuna
 ** DESCRIPTION  : IFX ETH driver header file
 ** COPYRIGHT    :       Copyright (c) 2009
 **                      Infineon Technologies AG
 **                      Am Campeon 1-12, 85579 Neubiberg, Germany
 **
 **    This program is free software; you can redistribute it and/or modify
 **    it under the terms of the GNU General Public License as published by
 **    the Free Software Foundation; either version 2 of the License, or
 **    (at your option) any later version.
 **
 ** HISTORY
 ** $Date            $Author         $Comment
 ** 24 July 2009     Reddy Mallikarjuna  Initial release
 *******************************************************************************/

#ifndef _CPMAC_IFXMIPS_7PORT_REG_H
#define _CPMAC_IFXMIPS_7PORT_REG_H 
/*!
 \file ifxmips_7port_sw_reg.h
 \ingroup IFX_ETH_DRV
 \brief IFX Eth module register definition for VRx platforms
 */

/** ==========================  */
/* Include files                */
/** =========================== */
#include <ifx_regs.h>
#include <avmnet_debug.h>

/* ============================= */
/* Local Macros & Definitions    */
/* ============================= */

#if defined(AVMNET_DEBUG_LEVEL) && (AVMNET_DEBUG_LEVEL & AVMNET_DEBUG_LEVEL_DEBUG)
inline static void sw_write_reg32_debug(const char *func, unsigned int address, unsigned int value) {
    AVMNET_DEBUG("[%s] sw_write_reg32 addr %#x = %#x\n", func, address, value);
    IFX_REG_W32(value, (volatile unsigned int *) (address));
}

inline static unsigned int sw_read_reg32_debug(const char *func, unsigned int address) {
    unsigned int result = IFX_REG_R32((volatile unsigned int *) address);
    AVMNET_DEBUG("[%s] sw_read_reg32 addr %#x = %#x\n", func, address, result);
    return result;
}
#define SW_WRITE_REG32(data,addr)         sw_write_reg32_debug(__FUNCTION__, (unsigned int) (addr), (data))
#define SW_READ_REG32(addr)               sw_read_reg32_debug(__FUNCTION__, (unsigned int) (addr))
#else /*--- #if defined(AVMNET_DEBUG_LEVEL) && (AVMNET_DEBUG_LEVEL & AVMNET_DEBUG_LEVEL_DEBUG) ---*/
#define SW_WRITE_REG32(data,addr)         IFX_REG_W32((data), (volatile unsigned int *) (addr))
#define SW_READ_REG32(addr)               IFX_REG_R32((volatile unsigned int *) (addr))
#endif /*--- #else ---*/ /*--- #if defined(AVMNET_DEBUG_LEVEL) && (AVMNET_DEBUG_LEVEL & AVMNET_DEBUG_LEVEL_DEBUG) ---*/

#define SW_WRITE_REG32_MASK(_clr, _set, _r)   SW_WRITE_REG32((SW_READ_REG32((_r)) & ~(_clr)) | (_set), (_r))

/*
 *  PPE Reset Registers
 */
#define RCU_BASE_ADDR                           (KSEG1 | 0x1F203000)
#define RCU_RST_REQ                             ((volatile u32*)(RCU_BASE_ADDR + 0x0010))
#define RCU_RST_STAT                            ((volatile u32*)(RCU_BASE_ADDR + 0x0014))
#define RCU_PPE_CONF                            ((volatile u32*)(RCU_BASE_ADDR + 0x002C))

/** Registers Description */

#define VR9_SWIP_BASE_ADDR                  (KSEG1 | 0x1E108000)
#define VR9_SWIP_TOP_BASE_ADDR              (VR9_SWIP_BASE_ADDR + (0x0C40 * 4))
#define VR9_SWIP_MACRO_REG(off)             ((volatile u32*)(VR9_SWIP_BASE_ADDR + (off) * 4))
#define VR9_SWIP_TOP                        (VR9_SWIP_BASE_ADDR | (0x0C40 * 4))
#define VR9_SWIP_TOP_REG(off)               ((volatile u32*)(VR9_SWIP_TOP + (off) * 4))
/** Switch Reset Control register */
#define ETHSW_SWRES_REG                     VR9_SWIP_MACRO_REG(0x00)
/** Register Configuration Resets all registers to their default state (such as after a hardware reset).
 * 0B RUN reset is off, 1B STOP reset is active */
#define SWRES_R0                            0x0001
/** Hardware Reset Reset all hardware modules except for the register settings.
 * 0B RUN reset is off, 1B STOP reset is active */
#define SWRES_R1                            0x0002

/** Ethernet Switch Clock Control Register */
#define ETHSW_CLK_REG                       VR9_SWIP_MACRO_REG(0x01)

#define ETHSW_BM_RAM_VAL_3_REG              VR9_SWIP_MACRO_REG(0x40)
#define ETHSW_BM_RAM_VAL_2_REG              VR9_SWIP_MACRO_REG(0x41)
#define ETHSW_BM_RAM_VAL_1_REG              VR9_SWIP_MACRO_REG(0x42)
#define ETHSW_BM_RAM_VAL_0_REG              VR9_SWIP_MACRO_REG(0x43)
#define ETHSW_BM_RAM_ADDR_REG               VR9_SWIP_MACRO_REG(0x44)
#define ETHSW_BM_RAM_CTRL_REG               VR9_SWIP_MACRO_REG(0x45)
#define BM_RAM_CTRL_BAS             ( 0x01   << 15 )
#define BM_RAM_CTRL_OPMOD_WR        ( 0x01   << 5 )
#define BM_RAM_CTRL_ADDR_MASK       ( 0x1f   << 0 )
#define BM_RAM_CTRL_ADDR_RMONP0     ( 0x00 )
#define BM_RAM_CTRL_ADDR_RMONP1     ( 0x01 )
#define BM_RAM_CTRL_ADDR_RMONP2     ( 0x02 )
#define BM_RAM_CTRL_ADDR_RMONP3     ( 0x03 )
#define BM_RAM_CTRL_ADDR_RMONP4     ( 0x04 )
#define BM_RAM_CTRL_ADDR_RMONP5     ( 0x05 )
#define BM_RAM_CTRL_ADDR_RMONP6     ( 0x06 )
#define BM_RAM_CTRL_ADDR_RMONP7     ( 0x07 )
#define BM_RAM_CTRL_ADDR_WFQ        ( 0x08 )
#define BM_RAM_CTRL_ADDR_PQMCTXT    ( 0x09 )
#define BM_RAM_CTRL_ADDR_PQMPP      ( 0x0a )
#define BM_RAM_CTRL_ADDR_SLLNP      ( 0x0b )
#define BM_RAM_CTRL_ADDR_SLLHD1     ( 0x0c )
#define BM_RAM_CTRL_ADDR_SLLHD2     ( 0x0d )
#define BM_RAM_CTRL_ADDR_QMAP       ( 0x0e )

/*Buffer manager per port registrs*/
//#define ETHSW_BM_PCFG_REG(port)       (VR9_SWIP_BASE_ADDR + (0x80 * 4) )
//#define ETHSW_BM_RMON_CTRL_REG  (VR9_SWIP_BASE_ADDR + (0x81 * 4))

#define ETHSW_BM_PCFG_REG(port)                 VR9_SWIP_MACRO_REG(0x80 + (port) * 2)   //  port < 7
#define ETHSW_BM_RMON_CTRL_REG(port)            VR9_SWIP_MACRO_REG(0x81 + (port) * 2)   //  port < 7

#define BM_PCFG_CNTEN(val)      (((val & 0x1) << 0 ) )

/** MAC Frame Length Register */
#define MAC_FLEN_REG                        VR9_SWIP_MACRO_REG(0x8C5)
#define MAC_FLEN(arg)                       ( (arg & 0x3FFF))

/** MAC Port Status Register */
#define MAC_0_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x900 * 4) )
#define MAC_1_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x90C * 4) )
#define MAC_2_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x918 * 4) )
#define MAC_3_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x924 * 4) )
#define MAC_4_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x930 * 4) )
#define MAC_5_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x93C * 4) )
#define MAC_6_PSTAT_REG                     (VR9_SWIP_BASE_ADDR + (0x948 * 4) )
#define MAC_PSTAT_REG(port)                 VR9_SWIP_MACRO_REG(0x900 + (port) * 0xC)//  port < 7

/** MAC Control Register 0 */
#define MAC_0_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x903 * 4) )
#define MAC_1_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x90F * 4) )
#define MAC_2_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x91B * 4) )
#define MAC_3_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x927 * 4) )
#define MAC_4_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x933 * 4) )
#define MAC_5_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x93F * 4) )
#define MAC_6_CTRL_0                        (VR9_SWIP_BASE_ADDR + (0x94B * 4) )
#define MAC_CTRL(port, reg)                 VR9_SWIP_MACRO_REG(0x903 + (port) * 0xC + (reg))    //  port < 7, reg < 7
#define MAC_CTRL_REG(port, reg)             MAC_CTRL((port), (reg))

#define MAC_CTRL_0_FCS_EN                   0x0080
#define MAC_CTRL_0_FCON_MASK                0x0070
#define MAC_CTRL_0_FCON_AUTO                0x0000
#define MAC_CTRL_0_FCON_RX                  0x0010
#define MAC_CTRL_0_FCON_TX                  0x0020
#define MAC_CTRL_0_FCON_RXTX                0x0030
#define MAC_CTRL_0_FCON_NONE                0x0040

#define MAC_CTRL_0_FDUP_MASK                0x000C
#define MAC_CTRL_0_FDUP_AUTO                0x0000
#define MAC_CTRL_0_FDUP_EN                  0x0004
#define MAC_CTRL_0_FDUP_DIS                 0x000C

#define MAC_CTRL_0_GMII_MASK                0x0003
#define MAC_CTRL_0_GMII_AUTO                0x0000
#define MAC_CTRL_0_GMII_MII                 0x0001
#define MAC_CTRL_0_GMII_RGMII               0x0002

//  Buffer manager per port registrs
#define ETHSW_BM_PCFG_REG(port)             VR9_SWIP_MACRO_REG(0x80 + (port) * 2)   //  port < 7
#define ETHSW_BM_RMON_CTRL_REG(port)        VR9_SWIP_MACRO_REG(0x81 + (port) * 2)   //  port < 7
#define PCE_PMAP_REG(reg)                   VR9_SWIP_MACRO_REG(0x453 + (reg) - 1)   //  1 <= reg <= 3
//  Parser & Classification Engine
#define PCE_TBL_KEY(n)                      VR9_SWIP_MACRO_REG(0x440 + 7 - (n))                 //  n < 7
#define PCE_TBL_MASK                        VR9_SWIP_MACRO_REG(0x448)
#define PCE_TBL_VAL(n)                      VR9_SWIP_MACRO_REG(0x449 + 5 - (n))                 //  n < 5;
#define PCE_TBL_ADDR                        VR9_SWIP_MACRO_REG(0x44E)
#define PCE_TBL_CTRL                        VR9_SWIP_MACRO_REG(0x44F)
#define PCE_TBL_STAT                        VR9_SWIP_MACRO_REG(0x450)
#define PCE_GCTRL_REG(reg)                  VR9_SWIP_MACRO_REG(0x456 + (reg))
#define PCE_PCTRL_REG(port, reg)            VR9_SWIP_MACRO_REG(0x480 + (port) * 0xA + (reg))    //  port < 12, reg < 4

//  MAC Port Status Register
//  Ethernet Switch Fetch DMA Port Control, Controls per-port functions of the Fetch DMA
#define FDMA_PCTRL_REG(port)                VR9_SWIP_MACRO_REG(0xA80 + (port) * 6)  //  port < 7
//  Ethernet Switch Store DMA Port Control, Controls per-ingress-port functions of the Store DMA
#define SDMA_PCTRL_REG(port)                VR9_SWIP_MACRO_REG(0xBC0 + (port) * 6)  //  port < 7

/** Ethernet Switch Fetch DMA Port Control 
 Controls per-port functions of the Fetch DMA */
#define FDMA_PCTRL_PORT6                    (VR9_SWIP_BASE_ADDR + (0xAA4 * 4))
/** Special Tag Insertion Enable(to egress frames )*/
#define FDMA_PCTRL_STEN                     (1 << 1)

/** Ethernet Switch Store DMA Port Control 
 Controls per-port functions of the Store DMA */
#define SDMA_PCTRL_PORT(port)               (VR9_SWIP_BASE_ADDR + 4 * (0xBC0 + 6 * (port)))
#define SDMA_PCTRL_PORT_ENABLE              (1 << 0)

/** Global Software Reset Reset all hardware modules excluding the register settings.
 * 0B OFF reset is off, 1B ON reset is active */
#define GLOB_CTRL_SWRES                     0x0001
/** Global Hardware Reset Reset all hardware modules including the register settings.
 * 0B OFF reset is off, 1B ON reset is active */
#define GLOB_CTRL_HWRES                     0x0002
/** Global Switch Macro Enable If set to OFF, the switch macro is inactive and frame forwarding is disabled.
 * 0B OFF switch macro is not active, 1B ON switch macro is active */
#define GLOB_CTRL_SE                        0x8000

/** MDIO Control Register */
#define MDIO_CTRL_REG                       VR9_SWIP_TOP_REG(0x08)
/** MDIO Busy*/
#define MDIO_CTRL_MBUSY                     0x1000
#define MDIO_CTRL_OP_MASK                   0x0C00
#define MDIO_CTRL_OP_WR                     0x0400
#define MDIO_CTRL_OP_RD                     0x0800
#define MDIO_CTRL_PHYAD_SET(arg)            ((arg & 0x1F) << 5)
#define MDIO_CTRL_PHYAD_GET(arg)            ( (arg >> 5 ) & 0x1F)
#define MDIO_CTRL_REGAD(arg)                ( arg & 0x1F)

/** MDIO Read Data Register */
#define MDIO_READ_REG                       VR9_SWIP_TOP_REG(0x09)
#define MDIO_READ_RDATA(arg)                (arg & 0xFFFF)

/** MDIO Write Data Register */
#define MDIO_WRITE_REG                      VR9_SWIP_TOP_REG(0x0A)
#define MDIO_READ_WDATA(arg)                (arg & 0xFFFF)

/** MDC Clock Configuration Register 0 */
#define MDC_CFG_0_REG                       VR9_SWIP_TOP_REG(0x0B)
#define MDC_CFG_0_PEN_SET(port)             (0x1 << port)
#define MDC_CFG_0_PEN_GET(port, reg_data)   ((reg_data >> port ) & 0x1 )
/** MDC Clock Configuration Register 1 */
#define MDC_CFG_1_REG                       VR9_SWIP_TOP_REG(0x0C)
#  define MDC_CFG_1_RES                     (1 << 15)
#  define MDC_CFG_1_MCEN                    (1 << 8)
#  define MDC_CFG_1_25MHZ                   0x00
#  define MDC_CFG_1_12_5MHZ                 0x01
#  define MDC_CFG_1_6_25MHZ                 0x02
#  define MDC_CFG_1_4_167MHZ                0x03
#  define MDC_CFG_1_3_125MHZ                0x04
#  define MDC_CFG_1_2_5MHZ                  0x05
#  define MDC_CFG_1_2_083MHZ                0x06
/* ... */

//  Global Control Register 0
#define GLOB_CTRL_REG                       VR9_SWIP_TOP_REG(0x00)

/** PHY Address Register PORT 5~0 */
#define PHY_ADDR_5                          (VR9_SWIP_TOP_BASE_ADDR + (0x10 * 4))
#define PHY_ADDR_4                          (VR9_SWIP_TOP_BASE_ADDR + (0x11 * 4))
#define PHY_ADDR_3                          (VR9_SWIP_TOP_BASE_ADDR + (0x12 * 4))
#define PHY_ADDR_2                          (VR9_SWIP_TOP_BASE_ADDR + (0x13 * 4))
#define PHY_ADDR_1                          (VR9_SWIP_TOP_BASE_ADDR + (0x14 * 4))
#define PHY_ADDR_0                          (VR9_SWIP_TOP_BASE_ADDR + (0x15 * 4))
#define PHY_ADDR(port)                      VR9_SWIP_TOP_REG(0x15 - (port))     //  port < 6
#define PHY_ADDR_REG(port)                  PHY_ADDR(port)

/** Link Status Control */
#define PHY_ADDR_LINKST_SHIFT               13
#define PHY_ADDR_LINKST_SIZE                2
#define PHY_ADDR_LINKST_MASK                0x6000
#define PHY_ADDR_LINKST_AUTO                0x0000
#define PHY_ADDR_LINKST_UP                  0x2000
#define PHY_ADDR_LINKST_DOWN                0x4000
/** Speed Control */
#define PHY_ADDR_SPEED_MASK                 0x1800
#define PHY_ADDR_SPEED_10                   0x0000
#define PHY_ADDR_SPEED_100                  0x0800
#define PHY_ADDR_SPEED_1000                 0x1000
#define PHY_ADDR_SPEED_AUTO                 0x1800
/** Full Duplex Control */
#define PHY_ADDR_FDUP_MASK                  0x0600
#define PHY_ADDR_FDUP_AUTO                  0x0000
#define PHY_ADDR_FDUP_EN                    0x0200
#define PHY_ADDR_FDUP_DIS                   0x0600
/** Flow Control Mode TX */
#define PHY_ADDR_FCONTX_MASK                0x0180
#define PHY_ADDR_FCONTX_AUTO                0x0000
#define PHY_ADDR_FCONTX_EN                  0x0080
#define PHY_ADDR_FCONTX_DIS                 0x0180
/** Flow Control Mode RX */
#define PHY_ADDR_FCONRX_MASK                0x0060
#define PHY_ADDR_FCONRX_AUTO                0x0000
#define PHY_ADDR_FCONRX_EN                  0x0020
#define PHY_ADDR_FCONRX_DIS                 0x0060
/** PHY Address */
#define PHY_ADDR_ADDR_MASK                  0x001F
#define PHY_ADDR_ADDR(arg)                  (arg & 0x001F)

/** PHY MDIO Polling Status per PORT */
#define MDIO_STAT_0_REG                     (VR9_SWIP_TOP_BASE_ADDR + (0x16 * 4))
#define MDIO_STAT_1_REG                     (VR9_SWIP_TOP_BASE_ADDR + (0x17 * 4))
#define MDIO_STAT_2_REG                     (VR9_SWIP_TOP_BASE_ADDR + (0x18 * 4))
#define MDIO_STAT_3_REG                     (VR9_SWIP_TOP_BASE_ADDR + (0x19 * 4))
#define MDIO_STAT_4_REG                     (VR9_SWIP_TOP_BASE_ADDR + (0x1A * 4))
#define MDIO_STAT_5_REG                     (VR9_SWIP_TOP_BASE_ADDR + (0x1B * 4))
#define MDIO_STAT_REG(port)                 VR9_SWIP_TOP_REG(0x16 + (port))     //  port < 6

/** PHY Active Status */
#define MDIO_STAT_PACT                      0x0040
#define MDIO_STAT_LSTAT                     0x0020
#define MDIO_STAT_SPEED(arg)                ( (arg >> 0x3) & 0x03)
#define MDIO_STAT_FDUP                      0x0004
#define MDIO_STAT_RXPAUEN                   0x0002
#define MDIO_STAT_TXPAUEN                   0x0001

/** xMII Control Registers */
/** xMII Port 0 Configuration register */
#define MII_CFG_0_REG                       (VR9_SWIP_TOP_BASE_ADDR + (0x36 * 4))
#define MII_CFG_1_REG                       (VR9_SWIP_TOP_BASE_ADDR + (0x38 * 4))
#define MII_CFG_2_REG                       (VR9_SWIP_TOP_BASE_ADDR + (0x3A * 4))
#define MII_CFG_3_REG                       (VR9_SWIP_TOP_BASE_ADDR + (0x3C * 4))
#define MII_CFG_4_REG                       (VR9_SWIP_TOP_BASE_ADDR + (0x3E * 4))
#define MII_CFG_5_REG                       (VR9_SWIP_TOP_BASE_ADDR + (0x40 * 4))
#define MII_CFG_REG(port)                   VR9_SWIP_TOP_REG(0x36 + (port) * 2) //  port < 6

#define MII_CFG_RES                         0x8000
#define MII_CFG_EN                          0x4000
/** Bits are only valid in PHY Mode */
#define MII_CFG_CRS_SET(arg)                ( (arg & 0x03) << 0x9)
#define MII_CFG_CRS_GET(arg)                ( (arg >> 0x9) & 0x03)
/** RGMII In Band Status */
#define MII_CFG_RGMII_IBS                   0x0100
/** RMII Reference Clock Direction of the Port */
#define MII_CFG_RMII_OUT                    0x0080
/** xMII Port Interface Clock Rate */
#define MII_CFG_MIIRATE_MASK                0x0070
#define MII_CFG_MIIRATE_2_5MHZ              0x0000
#define MII_CFG_MIIRATE_25MHZ               0x0010
#define MII_CFG_MIIRATE_125MHZ              0x0020
#define MII_CFG_MIIRATE_50MHZ               0x0030
#define MII_CFG_MIIRATE_AUTO                0x0040
/** xMII Interface Mode */
#define MII_CFG_MIIMODE_MASK                0x000F
#define MII_CFG_MIIMODE_MIIP                0x0000
#define MII_CFG_MIIMODE_MIIM                0x0001
#define MII_CFG_MIIMODE_RMIIP               0x0002
#define MII_CFG_MIIMODE_RMIIM               0x0003
#define MII_CFG_MIIMODE_RGMII               0x0004

/** Configuration of Clock Delay for Port 0 (used for RGMII mode only)*/
#define MII_PCDU_0_REG                      (VR9_SWIP_TOP_BASE_ADDR + (0x37 * 4))
#define MII_PCDU_1_REG                      (VR9_SWIP_TOP_BASE_ADDR + (0x39 * 4))
#define MII_PCDU_5_REG                      (VR9_SWIP_TOP_BASE_ADDR + (0x41 * 4))
#define MII_PCDU_REG(port)                  VR9_SWIP_TOP_REG(0x37 + (port) * 2) //  port < 6

#define MII_PCDU_RXLOCK                     0x8000
#define MII_PCDU_TXLOCK                     0x4000
#define MII_PCDU_RXSEL_CLK_MASK             0x3000
#define MII_PCDU_RXSEL_CLK_AUTO             0x0000
#define MII_PCDU_RXSEL_CLK_RXCLK            0x1000
#define MII_PCDU_RXSEL_CLK_CLKREF           0x2000
#define MII_PCDU_RXINIT                     0x0800
#define MII_PCDU_RXPD                       0x0400
#define MII_PCDU_RXDLY_MASK                 0x0380

#define MII_PCDU_TXSEL_CLK_MASK             0x0060
#define MII_PCDU_TXSEL_CLK_AUTO             0x0000
#define MII_PCDU_TXSEL_CLK_TXCLK            0x0020
#define MII_PCDU_TXSEL_CLK_CLKREF           0x0040
#define MII_PCDU_TXINIT                     0x0010
#define MII_PCDU_TXPD                       0x0008
#define MII_PCDU_TXDLY_MASK                 0x0007

/** PMAC Header Control Register */
#define PMAC_HD_CTL_REG                     VR9_SWIP_TOP_REG(0x82)
#define PMAC_HD_CTL_FC                      0x0400
#define PMAC_HD_CTL_CCRC                    0x0200
#define PMAC_HD_CTL_RST                     0x0100
#define PMAC_HD_CTL_AST                     0x0080
#define PMAC_HD_CTL_RXSH                    0x0040
#define PMAC_HD_CTL_RL2                     0x0020
#define PMAC_HD_CTL_RC                      0x0010
#define PMAC_HD_CTL_AS                      0x0008
#define PMAC_HD_CTL_AC                      0x0004
#define PMAC_HD_CTL_TAG                     0x0002
#define PMAC_HD_CTL_ADD                     0x0001

/** PMAC Type/Length register */
#define PMAC_TL_REG                         VR9_SWIP_TOP_REG(0x83)
/** PMAC Source Address Register */
#define PMAC_SA1_REG                        VR9_SWIP_TOP_REG(0x84)
#define PMAC_SA2_REG                        VR9_SWIP_TOP_REG(0x85)
#define PMAC_SA3_REG                        VR9_SWIP_TOP_REG(0x86)
/** PMAC Destination Address Register */
#define PMAC_DA1_REG                        VR9_SWIP_TOP_REG(0x87)
#define PMAC_DA2_REG                        VR9_SWIP_TOP_REG(0x88)
#define PMAC_DA3_REG                        VR9_SWIP_TOP_REG(0x89)
/** PMAC VLAN register */
#define PMAC_VLAN_REG                       VR9_SWIP_TOP_REG(0x8A)
/** PMAC Inter Packet Gap in RX Direction */
#define PMAC_RX_IPG_REG                     VR9_SWIP_TOP_REG(0x8B)
/** PMAC Special Tag Ethertype */
#define PMAC_ST_ETYPE_REG                   VR9_SWIP_TOP_REG(0x8C)
/** PMAC Ethernet WAN Group */
#define PMAC_EWAN_REG                       VR9_SWIP_TOP_REG(0x8D)

#define VR9_RCU_BASE_ADDR                   (0xBF203000)

/* Reset Request Register                        */
#define RST_REQ								(VR9_RCU_BASE_ADDR + 0x10)
/* GPHY0 Firmware Base Address Register			 */
#define GFS_ADD0							(VR9_RCU_BASE_ADDR + 0x20)
/* GPHY1 Firmware Base Address Register			 */
#define GFS_ADD1							(VR9_RCU_BASE_ADDR + 0x68)
/* GPHY0/1 MDIO address register                 */
#define GFMDIO_ADD                          (VR9_RCU_BASE_ADDR + 0x44)

/*
 *  FPI Configuration Bus Register and Memory Address Mapping
 */
#define IFX_PPE                                 (KSEG1 | 0x1E200000)
#define PP32_DEBUG_REG_ADDR(i, x)               ((volatile unsigned int*)(IFX_PPE + (((x) + 0x000000 + (i) * 0x00010000) << 2)))
#define CDM_CODE_MEMORY(i, x)                   ((volatile unsigned int*)(IFX_PPE + (((x) + 0x001000 + (i) * 0x00010000) << 2)))
#define CDM_DATA_MEMORY(i, x)                   ((volatile unsigned int*)(IFX_PPE + (((x) + 0x004000 + (i) * 0x00010000) << 2)))
#define SB_RAM0_ADDR(x)                         ((volatile unsigned int*)(IFX_PPE + (((x) + 0x008000) << 2)))
#define SB_RAM1_ADDR(x)                         ((volatile unsigned int*)(IFX_PPE + (((x) + 0x009000) << 2)))
#define SB_RAM2_ADDR(x)                         ((volatile unsigned int*)(IFX_PPE + (((x) + 0x00A000) << 2)))
#define SB_RAM3_ADDR(x)                         ((volatile unsigned int*)(IFX_PPE + (((x) + 0x00B000) << 2)))
#define PPE_REG_ADDR(x)                         ((volatile unsigned int*)(IFX_PPE + (((x) + 0x00D000) << 2)))
#define QSB_CONF_REG_ADDR(x)                    ((volatile unsigned int*)(IFX_PPE + (((x) + 0x00E000) << 2)))
#define QSB_CONF_REG(x)                         QSB_CONF_REG_ADDR(x)
#define SB_RAM6_ADDR(x)                         ((volatile unsigned int*)(IFX_PPE + (((x) + 0x018000) << 2)))


/*
 *  DPlus Registers
 */
#define DM_RXDB                                 PPE_REG_ADDR(0x0612)
#define DM_RXCB                                 PPE_REG_ADDR(0x0613)
#define DM_RXCFG                                PPE_REG_ADDR(0x0614)
#define DM_RXPGCNT                              PPE_REG_ADDR(0x0615)
#define DM_RXPKTCNT                             PPE_REG_ADDR(0x0616)
#define DS_RXDB                                 PPE_REG_ADDR(0x0710)
#define DS_RXCB                                 PPE_REG_ADDR(0x0711)
#define DS_RXCFG                                PPE_REG_ADDR(0x0712)
#define DS_RXPGCNT                              PPE_REG_ADDR(0x0713)

/*
 *  SAR Registers
 */
#define SAR_MODE_CFG                            PPE_REG_ADDR(0x080A)
#define SAR_RX_CMD_CNT                          PPE_REG_ADDR(0x080B)
#define SAR_TX_CMD_CNT                          PPE_REG_ADDR(0x080C)
#define SAR_RX_CTX_CFG                          PPE_REG_ADDR(0x080D)
#define SAR_TX_CTX_CFG                          PPE_REG_ADDR(0x080E)
#define SAR_TX_CMD_DONE_CNT                     PPE_REG_ADDR(0x080F)
#define SAR_POLY_CFG_SET0                       PPE_REG_ADDR(0x0812)
#define SAR_POLY_CFG_SET1                       PPE_REG_ADDR(0x0813)
#define SAR_POLY_CFG_SET2                       PPE_REG_ADDR(0x0814)
#define SAR_POLY_CFG_SET3                       PPE_REG_ADDR(0x0815)
#define SAR_CRC_SIZE_CFG                        PPE_REG_ADDR(0x0816)

/*
 *  PDMA/EMA Registers
 */
#define PDMA_CFG                                PPE_REG_ADDR(0x0A00)
#define PDMA_RX_CMDCNT                          PPE_REG_ADDR(0x0A01)
#define PDMA_TX_CMDCNT                          PPE_REG_ADDR(0x0A02)
#define PDMA_RX_FWDATACNT                       PPE_REG_ADDR(0x0A03)
#define PDMA_TX_FWDATACNT                       PPE_REG_ADDR(0x0A04)
#define PDMA_RX_CTX_CFG                         PPE_REG_ADDR(0x0A05)
#define PDMA_TX_CTX_CFG                         PPE_REG_ADDR(0x0A06)
#define PDMA_RX_MAX_LEN_REG                     PPE_REG_ADDR(0x0A07)
#define PDMA_RX_DELAY_CFG                       PPE_REG_ADDR(0x0A08)
#define PDMA_INT_FIFO_RD                        PPE_REG_ADDR(0x0A09)
#define PDMA_ISR                                PPE_REG_ADDR(0x0A0A)
#define PDMA_IER                                PPE_REG_ADDR(0x0A0B)
#define PDMA_SUBID                              PPE_REG_ADDR(0x0A0C)
#define PDMA_BAR0                               PPE_REG_ADDR(0x0A0D)
#define PDMA_BAR1                               PPE_REG_ADDR(0x0A0E)

#define SAR_PDMA_RX_CMDBUF_CFG                  PPE_REG_ADDR(0x0F00)
#define SAR_PDMA_TX_CMDBUF_CFG                  PPE_REG_ADDR(0x0F01)
#define SAR_PDMA_RX_FW_CMDBUF_CFG               PPE_REG_ADDR(0x0F02)
#define SAR_PDMA_TX_FW_CMDBUF_CFG               PPE_REG_ADDR(0x0F03)
#define SAR_PDMA_RX_CMDBUF_STATUS               PPE_REG_ADDR(0x0F04)
#define SAR_PDMA_TX_CMDBUF_STATUS               PPE_REG_ADDR(0x0F05)

/*
 *  PP32 Debug Control Register
 */
#define PP32_FREEZE                             PPE_REG_ADDR(0x0000)
#define PP32_SRST                               PPE_REG_ADDR(0x0020)

/*
 *  SLL Registers
 */
#define SLL_CMD1                                PPE_REG_ADDR(0x900)
#define SLL_CMD0                                PPE_REG_ADDR(0x901)
#define SLL_KEY(x)                              PPE_REG_ADDR(0x910+x)
#define SLL_RESULT                              PPE_REG_ADDR(0x920)

#define PP32_DBG_CTRL(n)                        PP32_DEBUG_REG_ADDR(n, 0x0000)

#define DBG_CTRL_RESTART                        0
#define DBG_CTRL_STOP                           1

#define PP32_CTRL_CMD(n)                        PP32_DEBUG_REG_ADDR(n, 0x0B00)
#define PP32_CTRL_CMD_RESTART                 (1 << 0)
#define PP32_CTRL_CMD_STOP                    (1 << 1)
#define PP32_CTRL_CMD_STEP                    (1 << 2)
#define PP32_CTRL_CMD_BREAKOUT                (1 << 3)

#define PP32_CTRL_OPT(n)                        PP32_DEBUG_REG_ADDR(n, 0x0C00)
#define PP32_CTRL_OPT_BREAKOUT_ON_STOP_ON     (3 << 0)
#define PP32_CTRL_OPT_BREAKOUT_ON_STOP_OFF    (2 << 0)
#define PP32_CTRL_OPT_BREAKOUT_ON_BREAKIN_ON  (3 << 2)
#define PP32_CTRL_OPT_BREAKOUT_ON_BREAKIN_OFF (2 << 2)
#define PP32_CTRL_OPT_STOP_ON_BREAKIN_ON      (3 << 4)
#define PP32_CTRL_OPT_STOP_ON_BREAKIN_OFF     (2 << 4)
#define PP32_CTRL_OPT_STOP_ON_BREAKPOINT_ON   (3 << 6)
#define PP32_CTRL_OPT_STOP_ON_BREAKPOINT_OFF  (2 << 6)
#define PP32_CTRL_OPT_BREAKOUT_ON_STOP(n)     (*PP32_CTRL_OPT(n) & (1 << 0))
#define PP32_CTRL_OPT_BREAKOUT_ON_BREAKIN(n)  (*PP32_CTRL_OPT(n) & (1 << 2))
#define PP32_CTRL_OPT_STOP_ON_BREAKIN(n)      (*PP32_CTRL_OPT(n) & (1 << 4))
#define PP32_CTRL_OPT_STOP_ON_BREAKPOINT(n)   (*PP32_CTRL_OPT(n) & (1 << 6))

#define PP32_BRK_PC(n, i)                       PP32_DEBUG_REG_ADDR(n, 0x0900 + (i) * 2)
#define PP32_BRK_PC_MASK(n, i)                  PP32_DEBUG_REG_ADDR(n, 0x0901 + (i) * 2)
#define PP32_BRK_DATA_ADDR(n, i)                PP32_DEBUG_REG_ADDR(n, 0x0904 + (i) * 2)
#define PP32_BRK_DATA_ADDR_MASK(n, i)           PP32_DEBUG_REG_ADDR(n, 0x0905 + (i) * 2)
#define PP32_BRK_DATA_VALUE_RD(n, i)            PP32_DEBUG_REG_ADDR(n, 0x0908 + (i) * 2)
#define PP32_BRK_DATA_VALUE_RD_MASK(n, i)       PP32_DEBUG_REG_ADDR(n, 0x0909 + (i) * 2)
#define PP32_BRK_DATA_VALUE_WR(n, i)            PP32_DEBUG_REG_ADDR(n, 0x090C + (i) * 2)
#define PP32_BRK_DATA_VALUE_WR_MASK(n, i)       PP32_DEBUG_REG_ADDR(n, 0x090D + (i) * 2)
#  define PP32_BRK_CONTEXT_MASK(i)              (1 << (i))
#  define PP32_BRK_CONTEXT_MASK_EN              (1 << 4)
#  define PP32_BRK_COMPARE_GREATER_EQUAL        (1 << 5)    //  valid for break data value rd/wr only
#  define PP32_BRK_COMPARE_LOWER_EQUAL          (1 << 6)
#  define PP32_BRK_COMPARE_EN                   (1 << 7)

#define PP32_BRK_TRIG(n)                        PP32_DEBUG_REG_ADDR(n, 0x0F00)
#  define PP32_BRK_GRPi_PCn_ON(i, n)            ((3 << ((n) * 2)) << ((i) * 16))
#  define PP32_BRK_GRPi_PCn_OFF(i, n)           ((2 << ((n) * 2)) << ((i) * 16))
#  define PP32_BRK_GRPi_DATA_ADDRn_ON(i, n)     ((3 << ((n) * 2 + 4)) << ((i) * 16))
#  define PP32_BRK_GRPi_DATA_ADDRn_OFF(i, n)    ((2 << ((n) * 2 + 4)) << ((i) * 16))
#  define PP32_BRK_GRPi_DATA_VALUE_RDn_ON(i, n) ((3 << ((n) * 2 + 8)) << ((i) * 16))
#  define PP32_BRK_GRPi_DATA_VALUE_RDn_OFF(i, n)((2 << ((n) * 2 + 8)) << ((i) * 16))
#  define PP32_BRK_GRPi_DATA_VALUE_WRn_ON(i, n) ((3 << ((n) * 2 + 12)) << ((i) * 16))
#  define PP32_BRK_GRPi_DATA_VALUE_WRn_OFF(i, n)((2 << ((n) * 2 + 12)) << ((i) * 16))
#  define PP32_BRK_GRPi_PCn(k, i, n)            (*PP32_BRK_TRIG(k) & ((1 << ((n))) << ((i) * 8)))
#  define PP32_BRK_GRPi_DATA_ADDRn(k, i, n)     (*PP32_BRK_TRIG(k) & ((1 << ((n) + 2)) << ((i) * 8)))
#  define PP32_BRK_GRPi_DATA_VALUE_RDn(k, i, n) (*PP32_BRK_TRIG(k) & ((1 << ((n) + 4)) << ((i) * 8)))
#  define PP32_BRK_GRPi_DATA_VALUE_WRn(k, i, n) (*PP32_BRK_TRIG(k) & ((1 << ((n) + 6)) << ((i) * 8)))

#define PP32_CPU_STATUS(n)                      PP32_DEBUG_REG_ADDR(n, 0x0D00)
#define PP32_HALT_STAT(n)                       PP32_CPU_STATUS(n)
#define PP32_DBG_CUR_PC(n)                      PP32_CPU_STATUS(n)
#  define PP32_CPU_USER_STOPPED(n)              (*PP32_CPU_STATUS(n) & (1 << 0))
#  define PP32_CPU_USER_BREAKIN_RCV(n)          (*PP32_CPU_STATUS(n) & (1 << 1))
#  define PP32_CPU_USER_BREAKPOINT_MET(n)       (*PP32_CPU_STATUS(n) & (1 << 2))
#  define PP32_CPU_CUR_PC(n)                    (*PP32_CPU_STATUS(n) >> 16)

#define PP32_BREAKPOINT_REASONS(n)              PP32_DEBUG_REG_ADDR(n, 0x0A00)
#  define PP32_BRK_PC_MET(n, i)                 (*PP32_BREAKPOINT_REASONS(n) & (1 << (i)))
#  define PP32_BRK_DATA_ADDR_MET(n, i)          (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) + 2)))
#  define PP32_BRK_DATA_VALUE_RD_MET(n, i)      (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) + 4)))
#  define PP32_BRK_DATA_VALUE_WR_MET(n, i)      (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) + 6)))
#  define PP32_BRK_DATA_VALUE_RD_LO_EQ(n, i)    (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) * 2 + 8)))
#  define PP32_BRK_DATA_VALUE_RD_GT_EQ(n, i)    (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) * 2 + 9)))
#  define PP32_BRK_DATA_VALUE_WR_LO_EQ(n, i)    (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) * 2 + 12)))
#  define PP32_BRK_DATA_VALUE_WR_GT_EQ(n, i)    (*PP32_BREAKPOINT_REASONS(n) & (1 << ((i) * 2 + 13)))
#  define PP32_BRK_CUR_CONTEXT(n)               ((*PP32_BREAKPOINT_REASONS(n) >> 16) & 0x03)

#define PP32_GP_REG_BASE(n)                     PP32_DEBUG_REG_ADDR(n, 0x0E00)
#define PP32_GP_CONTEXTi_REGn(n, i, j)          PP32_DEBUG_REG_ADDR(n, 0x0E00 + (i) * 16 + (j))

/*
 *    Code/Data Memory (CDM) Interface Configuration Register
 */
#define CDM_CFG                                 PPE_REG_ADDR(0x0100)

#define CDM_CFG_RAM1_SET(value)                 SET_BITS(0, 3, 2, value)
#define CDM_CFG_RAM0_SET(value)                 ((value) ? (1 << 1) : 0)

/*
 *  QSB Internal Cell Delay Variation Register
 */
#define QSB_ICDV                                QSB_CONF_REG(0x0007)

#define QSB_ICDV_TAU                            GET_BITS(*QSB_ICDV, 5, 0)

#define QSB_ICDV_TAU_SET(value)                 SET_BITS(0, 5, 0, value)

/*
 *  QSB Scheduler Burst Limit Register
 */
#define QSB_SBL                                 QSB_CONF_REG(0x0009)

#define QSB_SBL_SBL                             GET_BITS(*QSB_SBL, 3, 0)

#define QSB_SBL_SBL_SET(value)                  SET_BITS(0, 3, 0, value)

/*
 *  QSB Configuration Register
 */
#define QSB_CFG                                 QSB_CONF_REG(0x000A)

#define QSB_CFG_TSTEPC                          GET_BITS(*QSB_CFG, 1, 0)

#define QSB_CFG_TSTEPC_SET(value)               SET_BITS(0, 1, 0, value)

/*
 *  QSB RAM Transfer Table Register
 */
#define QSB_RTM                                 QSB_CONF_REG(0x000B)

#define QSB_RTM_DM                              (*QSB_RTM)

#define QSB_RTM_DM_SET(value)                   ((value) & 0xFFFFFFFF)

/*
 *  QSB RAM Transfer Data Register
 */
#define QSB_RTD                                 QSB_CONF_REG(0x000C)

#define QSB_RTD_TTV                             (*QSB_RTD)

#define QSB_RTD_TTV_SET(value)                  ((value) & 0xFFFFFFFF)

/*
 *  QSB RAM Access Register
 */
#define QSB_RAMAC                               QSB_CONF_REG(0x000D)

#define QSB_RAMAC_RW                            (*QSB_RAMAC & (1 << 31))
#define QSB_RAMAC_TSEL                          GET_BITS(*QSB_RAMAC, 27, 24)
#define QSB_RAMAC_LH                            (*QSB_RAMAC & (1 << 16))
#define QSB_RAMAC_TESEL                         GET_BITS(*QSB_RAMAC, 9, 0)

#define QSB_RAMAC_RW_SET(value)                 ((value) ? (1 << 31) : 0)
#define QSB_RAMAC_TSEL_SET(value)               SET_BITS(0, 27, 24, value)
#define QSB_RAMAC_LH_SET(value)                 ((value) ? (1 << 16) : 0)
#define QSB_RAMAC_TESEL_SET(value)              SET_BITS(0, 9, 0, value)


/*
 *  Mailbox IGU0 Registers
 */
#define MBOX_IGU0_ISRS                          PPE_REG_ADDR(0x0200)
#define MBOX_IGU0_ISRC                          PPE_REG_ADDR(0x0201)
#define MBOX_IGU0_ISR                           PPE_REG_ADDR(0x0202)
#define MBOX_IGU0_IER                           PPE_REG_ADDR(0x0203)

/*
 *  Mailbox IGU1 Registers
 */
#define MBOX_IGU1_ISRS                          PPE_REG_ADDR(0x0204)
#define MBOX_IGU1_ISRC                          PPE_REG_ADDR(0x0205)
#define MBOX_IGU1_ISR                           PPE_REG_ADDR(0x0206)
#define MBOX_IGU1_IER                           PPE_REG_ADDR(0x0207)

/*
 *  RTHA/TTHA Registers
 */
#define RFBI_CFG                                PPE_REG_ADDR(0x0400)
#define RBA_CFG0                                PPE_REG_ADDR(0x0404)
#define RBA_CFG1                                PPE_REG_ADDR(0x0405)
#define RCA_CFG0                                PPE_REG_ADDR(0x0408)
#define RCA_CFG1                                PPE_REG_ADDR(0x0409)
#define RDES_CFG0                               PPE_REG_ADDR(0x040C)
#define RDES_CFG1                               PPE_REG_ADDR(0x040D)
#define SFSM_STATE0                             PPE_REG_ADDR(0x0410)
#define SFSM_STATE1                             PPE_REG_ADDR(0x0411)
#define SFSM_DBA0                               PPE_REG_ADDR(0x0412)
#define SFSM_DBA1                               PPE_REG_ADDR(0x0413)
#define SFSM_CBA0                               PPE_REG_ADDR(0x0414)
#define SFSM_CBA1                               PPE_REG_ADDR(0x0415)
#define SFSM_CFG0                               PPE_REG_ADDR(0x0416)
#define SFSM_CFG1                               PPE_REG_ADDR(0x0417)
#define SFSM_PGCNT0                             PPE_REG_ADDR(0x041C)
#define SFSM_PGCNT1                             PPE_REG_ADDR(0x041D)
#define FFSM_DBA0                               PPE_REG_ADDR(0x0508)
#define FFSM_DBA1                               PPE_REG_ADDR(0x0509)
#define FFSM_CFG0                               PPE_REG_ADDR(0x050A)
#define FFSM_CFG1                               PPE_REG_ADDR(0x050B)
#define FFSM_IDLE_HEAD_BC0                      PPE_REG_ADDR(0x050E)
#define FFSM_IDLE_HEAD_BC1                      PPE_REG_ADDR(0x050F)
#define FFSM_PGCNT0                             PPE_REG_ADDR(0x0514)
#define FFSM_PGCNT1                             PPE_REG_ADDR(0x0515)

/*
 *  PPE TC Logic Registers (partial)
 */
#define DREG_A_VERSION                          PPE_REG_ADDR(0x0D00)
#define DREG_A_CFG                              PPE_REG_ADDR(0x0D01)
#define DREG_AT_CTRL                            PPE_REG_ADDR(0x0D02)
#define DREG_AT_CB_CFG0                         PPE_REG_ADDR(0x0D03)
#define DREG_AT_CB_CFG1                         PPE_REG_ADDR(0x0D04)
#define DREG_AR_CTRL                            PPE_REG_ADDR(0x0D08)
#define DREG_AR_CB_CFG0                         PPE_REG_ADDR(0x0D09)
#define DREG_AR_CB_CFG1                         PPE_REG_ADDR(0x0D0A)
#define DREG_A_UTPCFG                           PPE_REG_ADDR(0x0D0E)
#define DREG_A_STATUS                           PPE_REG_ADDR(0x0D0F)
#define DREG_AT_CFG0                            PPE_REG_ADDR(0x0D20)
#define DREG_AT_CFG1                            PPE_REG_ADDR(0x0D21)
#define DREG_AT_FB_SIZE0                        PPE_REG_ADDR(0x0D22)
#define DREG_AT_FB_SIZE1                        PPE_REG_ADDR(0x0D23)
#define DREG_AT_CELL0                           PPE_REG_ADDR(0x0D24)
#define DREG_AT_CELL1                           PPE_REG_ADDR(0x0D25)
#define DREG_AT_IDLE_CNT0                       PPE_REG_ADDR(0x0D26)
#define DREG_AT_IDLE_CNT1                       PPE_REG_ADDR(0x0D27)
#define DREG_AT_IDLE0                           PPE_REG_ADDR(0x0D28)
#define DREG_AT_IDLE1                           PPE_REG_ADDR(0x0D29)
#define DREG_AR_CFG0                            PPE_REG_ADDR(0x0D60)
#define DREG_AR_CFG1                            PPE_REG_ADDR(0x0D61)
#define DREG_AR_CELL0                           PPE_REG_ADDR(0x0D68)
#define DREG_AR_CELL1                           PPE_REG_ADDR(0x0D69)
#define DREG_AR_IDLE_CNT0                       PPE_REG_ADDR(0x0D6A)
#define DREG_AR_IDLE_CNT1                       PPE_REG_ADDR(0x0D6B)
#define DREG_AR_AIIDLE_CNT0                     PPE_REG_ADDR(0x0D6C)
#define DREG_AR_AIIDLE_CNT1                     PPE_REG_ADDR(0x0D6D)
#define DREG_AR_BE_CNT0                         PPE_REG_ADDR(0x0D6E)
#define DREG_AR_BE_CNT1                         PPE_REG_ADDR(0x0D6F)
#define DREG_AR_HEC_CNT0                        PPE_REG_ADDR(0x0D70)
#define DREG_AR_HEC_CNT1                        PPE_REG_ADDR(0x0D71)
#define DREG_AR_IDLE0                           PPE_REG_ADDR(0x0D74)
#define DREG_AR_IDLE1                           PPE_REG_ADDR(0x0D75)
#define DREG_AR_CVN_CNT0                        PPE_REG_ADDR(0x0DA4)
#define DREG_AR_CVN_CNT1                        PPE_REG_ADDR(0x0DA5)
#define DREG_AR_CVNP_CNT0                       PPE_REG_ADDR(0x0DA6)
#define DREG_AR_CVNP_CNT1                       PPE_REG_ADDR(0x0DA7)
#define DREG_B0_LADR                            PPE_REG_ADDR(0x0DA8)
#define DREG_B1_LADR                            PPE_REG_ADDR(0x0DA9)

#define NUM_OF_PORTS_INCLUDE_CPU_PORT 			7

#endif /*_CPMAC_IFXMIPS_7PORT_REG_H  */
