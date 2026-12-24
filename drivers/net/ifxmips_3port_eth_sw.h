/**
** FILE NAME    : ifxmips_3port_eth_sw.h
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

#ifndef _IFXMIPS_3PORT_SW_H_
#define _IFXMIPS_3PORT_SW_H_
/*!
  \file ifxmips_3port_eth_sw.h
  \ingroup IFX_ETH_DRV
  \brief Header file for ARx ETH driver internal definitions
*/

#include <ifx_gpio.h>

#include "ethswitch.h"

/*!
  \addtogroup IFX_ETH_DRV_STRUCTURE
 */
 
/*@{*/

/*! \typedef  cpu_ingress_pkt_header_t
* \brief Pseudo MAC(PMAC) cpu ingress packet header structure(4-bytes)

    This structure is used internal purpose
*/
typedef struct
{
    u32	res31_27                :5; /*!< reserved bits */
    u32 	SPID                :3; /*!< Source port ID*/
    u32	res23_18                :6; /*!< reserved bits */
    u32     DPID                :2; /*!< Destination Physical Port ID valid only when DIRECT is set*/
    u32	res15_10                :6; /*!< reserved bits */
    u32	QID                     :2; /*!< Queue ID of destination Physical port, valid only when Direct is set*/
    u32	res7_1                  :7; /*!< reserved bits */
    u32      DIRECT             :1; /*!< Direct Forwarding Enable*/
}cpu_ingress_pkt_header_t;

/*! \typedef  cpu_egress_pkt_header_t
* \brief Pseudo MAC(PMAC) cpu egress packet header structure (8-bytes)

    This structure is used internal purpose
*/
typedef struct
{
    u32 ipOffset                :8; /*!< IP offset*/
    u32 destPortMap             :8; /*!< destination port map*/
    u32 srcPortID               :3; /*!< Source port id*/
    u32 inputTag                :1; /*!< input tag flag, packet is received with VALN tag or not*/
    u32 managementPacket        :1; /*!< management flag, packet is classifield as managemnt packet*/
    u32 outputTag               :1; /*!< packet is transmitted with VLAN tag to CPU */
    u32 queueID                 :2; /*!< Queue ID*/
    u32 crcGenerated            :1; /*!< packet include CRC*/
    u32 crcErr                  :1; /*!< crc error packet*/
    u32 arpRarpPacket           :1; /*!< ARP/RARP packet*/
    u32 PPPoEPacket             :1; /*!< PPPoE packet*/
    u32 iPv6Packet              :1; /*!< IPv6 packet*/
    u32 res                     :1; /*!< reserved */
    u32 iPv4Packet              :1; /*!< IPv4 packet*/
    u32 mirrored                :1; /*!< Packet was mirrored*/
    u32 res_31_16               :16;    /*!< reserved */
    u32 PKTLEN_8                :8; /*!< packet length Lower 8 bits*/
    u32 res_7_3                 :5; /*!< reserved bits 7~3*/
    u32 PKTLEN_3                :3; /*!< packet length higher 3 bits*/
}cpu_egress_pkt_header_t;
/* @} */

unsigned short ar9_smi_reg_read(unsigned short reg_addr)
{
    unsigned int reg;
    reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    while (reg & MDIO_CTL_MBUSY ) {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }
    reg = MDIO_CTL_OP_READ | ( reg_addr & 0x3FF) | MDIO_CTL_MBUSY;
    IFX_REG_W32( reg, IFX_AR9_ETH_MDIO_CTL);
    reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    while (reg & MDIO_CTL_MBUSY ) {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }
    
    return(IFX_REG_R32(IFX_AR9_ETH_MDIO_DATA) & MDIO_CTL_RD_MASK);
}

void ar9_smi_reg_write(unsigned short reg_addr, unsigned short data)
{
    
    unsigned int reg;
    reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    while (reg & MDIO_CTL_MBUSY ) {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }
    reg = MDIO_CTL_WD(data) | MDIO_CTL_OP_WRITE | (reg_addr & 0x3FF) | MDIO_CTL_MBUSY;
    IFX_REG_W32( reg, IFX_AR9_ETH_MDIO_CTL);
    reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    while (reg & MDIO_CTL_MBUSY ) {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }
    return ;
}
void ar9_switch_write_mdio(unsigned int uPhyAddr, unsigned int uRegAddr,unsigned int data )
{
    unsigned int reg;

    reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    while (reg & MDIO_CTL_MBUSY ) {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    }
  
    reg = (MDIO_CTL_WD(data) | MDIO_CTL_OP_WRITE        \
        | MDIO_CTL_MBUSY | MDIO_CTL_PHYAD_SET(uPhyAddr) \
        | MDIO_CTL_REGAD_SET(uRegAddr));
    IFX_REG_W32( reg, IFX_AR9_ETH_MDIO_CTL);

    do {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    } while(reg & MDIO_CTL_MBUSY);

    return ; 
}
EXPORT_SYMBOL(ar9_switch_write_mdio);

unsigned short ar9_switch_read_mdio(unsigned int uPhyAddr, unsigned int uRegAddr )
{
    unsigned int reg, reg2;

    do {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    } while(reg & MDIO_CTL_MBUSY);

    reg =   MDIO_CTL_OP_READ | MDIO_CTL_MBUSY \
          | MDIO_CTL_PHYAD_SET(uPhyAddr) | MDIO_CTL_REGAD_SET(uRegAddr);
    IFX_REG_W32( reg, IFX_AR9_ETH_MDIO_CTL);
    reg2 = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);

    do {
        schedule();
        reg = IFX_REG_R32(IFX_AR9_ETH_MDIO_CTL);
    } while(reg & MDIO_CTL_MBUSY);

    return(IFX_REG_R32(IFX_AR9_ETH_MDIO_DATA) & MDIO_CTL_RD_MASK);
}
EXPORT_SYMBOL(ar9_switch_read_mdio);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ar9_switch_read(unsigned int uRegAddr) {
    return IFX_REG_R32((volatile unsigned int*) (IFX_AR9_ETH_REG_BASE + uRegAddr));
}
EXPORT_SYMBOL(ar9_switch_read);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ar9_switch_write(unsigned int uRegAddr, unsigned int data) {
    IFX_REG_W32((volatile unsigned int*) (IFX_AR9_ETH_REG_BASE + uRegAddr), data);
}
EXPORT_SYMBOL(ar9_switch_write);


/** 3 port switch HW init */
void switch_hw_init(int mode, int port)
{
    /* Initialize the external switch */
    if ( port == 0) {
        if (!ifx_ext_switch.init()) {
            ifx_ext_switch.reset(port);
        }
    }
    ifx_ext_switch.config(mode, port);


}

#if defined (CONFIG_MII1_AUTONEG) && CONFIG_MII1_AUTONEG
/* mii1 gphy status structure */
static struct mii1_gphy_status gphy_status;
#endif /*CONFIG_MII1_AUTONEG*/

/* Init of the 3 port switch */
int ar9_3port_sw_hw_init(void)
{
    unsigned int reg;
    int result = 0;

    SWITCH_PMU_SETUP(IFX_PMU_ENABLE);
    /**Enable Switch  */
    IFX_REG_W32 ( (IFX_REG_R32(IFX_AR9_ETH_GCTL0) | GCTL0_SE), IFX_AR9_ETH_GCTL0) ;
    
    /** Disable MDIO auto polling mode */
    IFX_REG_W32 ( (IFX_REG_R32(IFX_AR9_ETH_P0_CTL) | PX_CTL_DMDIO), IFX_AR9_ETH_P0_CTL) ;
    switch_hw_init(MII0_MODE_SETUP,0);
#if defined( CONFIG_IFX_MAC1) && CONFIG_IFX_MAC1
#if defined(SELECT_25MHZ_CLOCK_FROM_GPIO) && SELECT_25MHZ_CLOCK_FROM_GPIO
    if(ifx_ext_switch.select_int_clock)
        ifx_ext_switch.select_int_clock();
#endif /* SELECT_25MHZ_CLOCK_FROM_GPIO */
    /*Reset GPHY*/
    switch_hw_init(MII1_MODE_SETUP,1);
    ifx_ext_switch.reset(1);
#endif /** CONFIG_IFX_MAC1 */
    reg = IFX_REG_R32(IFX_AR9_ETH_GCTL0 );
    reg &= ~GCTL0_MPL_MASK;
    reg |= GCTL0_MPL_1522;
    IFX_REG_W32( reg, IFX_AR9_ETH_GCTL0);
    
    reg = IFX_REG_R32(IFX_AR9_ETH_P2_CTL );
    reg |= PX_CTL_BYPASS;
    reg |= PX_CTL_FLP;
    reg |= (PX_CTL_IPVLAN | PX_CTL_SPE | PX_CTL_VPE);
    IFX_REG_W32( reg, IFX_AR9_ETH_P2_CTL);
    reg = IFX_REG_R32(IFX_AR9_ETH_PMAC_HD_CTL );
    reg |= PMAC_HD_CTL_AC;
#if defined(CONFIG_PMAC_DMA_ENABLE) && CONFIG_PMAC_DMA_ENABLE
    reg |= PMAC_HD_CTL_AS;
#else
    reg &= ~PMAC_HD_CTL_AS;
#endif
#if defined(CONFIG_DMA_PMAC_ENABLE) && CONFIG_DMA_PMAC_ENABLE
    reg |= PMAC_HD_CTL_RXSH;
#else
    reg &= ~PMAC_HD_CTL_RXSH;
#endif
    IFX_REG_W32( reg, IFX_AR9_ETH_PMAC_HD_CTL);
    
/** Due to traffic halt when burst length 8, replace default IPG value with 0x3B*/
     IFX_REG_W32( 0x3B, IFX_AR9_ETH_PMAC_RX_IPG);
    /*Queue Mapping */
    IFX_REG_W32( 0xFA41, IFX_AR9_ETH_1P_PRT);
    IFX_REG_W32( 0x11100000, IFX_AR9_ETH_DFSRV_MAP0);
    IFX_REG_W32( 0x22211111, IFX_AR9_ETH_DFSRV_MAP1);
    IFX_REG_W32( 0x30222222, IFX_AR9_ETH_DFSRV_MAP2);
    IFX_REG_W32( 0x00030003, IFX_AR9_ETH_DFSRV_MAP3);
    
/** Scheduling Scheme
**  Strict Priority scheduling is used for all ports and Rate limit is disabled*/
    IFX_REG_W32( 0x03E803E8, IFX_AR9_ETH_P0_ECS_Q32_REG);
    IFX_REG_W32( 0x03E803E8, IFX_AR9_ETH_P0_ECS_Q10_REG);
    IFX_REG_W32( 0x03E803E8, IFX_AR9_ETH_P1_ECS_Q32_REG);
    IFX_REG_W32( 0x03E803E8, IFX_AR9_ETH_P1_ECS_Q10_REG);
    IFX_REG_W32( 0x03E803E8, IFX_AR9_ETH_P2_ECS_Q32_REG);
    IFX_REG_W32( 0x03E803E8, IFX_AR9_ETH_P2_ECS_Q10_REG);
    
    IFX_REG_W32( 0, IFX_AR9_ETH_P0_ECW_Q32_REG);
    IFX_REG_W32( 0, IFX_AR9_ETH_P0_ECW_Q10_REG);
    IFX_REG_W32( 0, IFX_AR9_ETH_P1_ECW_Q32_REG);
    IFX_REG_W32( 0, IFX_AR9_ETH_P1_ECW_Q10_REG);
    IFX_REG_W32( 0, IFX_AR9_ETH_P2_ECW_Q32_REG);
    IFX_REG_W32( 0, IFX_AR9_ETH_P2_ECW_Q10_REG);

#if defined (CONFIG_MII1_AUTONEG) && CONFIG_MII1_AUTONEG   
    ifx_ext_switch.config_gpio(); /*--- => XXX TODO: besser vor ifx_ext_switch.init() ? ---*/
    result = request_irq(MII1_GPHY_INT, ifx_ext_switch.int_handler, IRQF_DISABLED, "ifx_mii1_gphy", (void*)&gphy_status);
    if ( result ){
        printk("*error, cannot get ext int3 irq!\n");
        return -EFAULT;
    }
    ar9_switch_write_mdio(0x11, 0x19, 0xf000);
    /*Falling edge */
    reg = IFX_REG_R32(IFX_ICU_EIU_EXIN_C );
    reg |= (0x2 << (MII1_GPHY_INT_EXT_INT_NO * 4) );
    IFX_REG_W32( reg, IFX_ICU_EIU_EXIN_C);
    reg = IFX_REG_R32(IFX_ICU_EIU_INEN );
    /*Enable External interrupt*/
    reg |= (0x1 << (MII1_GPHY_INT_EXT_INT_NO ) );
    IFX_REG_W32( reg, IFX_ICU_EIU_INEN);
#endif /** CONFIG_MII1_AUTONEG */
    return result;
}


#endif /*_IFXMIPS_3PORT_SW_H_  */

