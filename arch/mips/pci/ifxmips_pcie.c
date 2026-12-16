/******************************************************************************
**
** FILE NAME    : ifxmips_pcie.c
** PROJECT      : IFX UEIP for VRX200
** MODULES      : PCI MSI sub module
**
** DATE         : 02 Mar 2009
** AUTHOR       : Lei Chuanhua
** DESCRIPTION  : PCIe Root Complex Driver
** COPYRIGHT    :       Copyright (c) 2009
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
** HISTORY
** $Version $Date        $Author         $Comment
** 0.0.1    02 Mar,2009  Lei Chuanhua    Initial version
*******************************************************************************/
 /*!
  \file ifxmips_pcie.c
  \ingroup IFX_PCIE
  \brief PCI express bus driver source file
*/
#ifndef AUTOCONF_INCLUDED
#include <linux/config.h>
#endif /* AUTOCONF_INCLUDED */
#include <linux/types.h>
#include <linux/pci.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/delay.h>
#include <linux/mm.h>
#include <asm/paccess.h>
#include <linux/pci.h>
#include <linux/pci_regs.h>

/* Project header file */
#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>
#include <irq.h>
#include <ifx_pmu.h>
#include <ifx_gpio.h>

#include "ifxmips_pcie_reg.h"
#include "ifxmips_pcie.h"

#include <linux/avm_hw_config.h>

#ifdef CONFIG_IFX_PMCU
#include "ifxmips_pcie_pm.h"
#endif /* CONFIG_IFX_PMCU */

#define IFX_PCIE_VER_MAJOR          1
#define IFX_PCIE_VER_MID            2
#define IFX_PCIE_VER_MINOR          0
//#define IFX_PCIE_PHY_DBG

/* Enable 32bit io due to its mem mapped io nature */
#define IFX_PCIE_IO_32BIT

#ifndef CONFIG_IFX_PCIE_VR9_A11_HRST
/* PCIe EP reset GPIO pin number */
#define IFX_PCIE_GPIO_RESET  21 /* Lantiq: 38 */
#endif /* CONFIG_IFX_PCIE_VR9_A11_HRST */

static const int ifx_pcie_gpio_module_id = IFX_GPIO_MODULE_PCIE;

static volatile void __iomem *ifx_pcie_cfg_base;
static DEFINE_SPINLOCK(ifx_pcie_lock);

u32 g_pcie_debug_flag = PCIE_MSG_ANY & (~PCIE_MSG_CFG);

void 
ifx_pcie_debug(const char *fmt, ...)
{
    static char buf[256] = {0};      /* XXX */
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap); 
    
    printk("%s", buf);
}

#ifdef IFX_PCI_PHY_DBG
/* Generate hot reset, XXX must catpure to verify */
static INLINE void 
pcie_secondary_bus_reset(void)
{
    int i;
    u32 reg;
#define IFX_PCIE_RESET_TIME   20

    /* Assert Secondary Bus Reset */
    reg = IFX_REG_R32(PCIE_INTRBCTRL);
    reg |= PCIE_INTRBCTRL_RST_SECONDARY_BUS;
    IFX_REG_W32(reg, PCIE_INTRBCTRL);

    /* De-assert Secondary Bus Reset */
    reg &= ~PCIE_INTRBCTRL_RST_SECONDARY_BUS;
    IFX_REG_W32(reg, PCIE_INTRBCTRL);
    
    /* XXX, wait at least 100 ms, then restore again */
    for (i = 0; i < IFX_PCIE_RESET_TIME; i++) {
        mdelay(10);
    }
#undef IFX_PCIE_RESET_TIME
}

/* Error or L0s to L0 */
static INLINE int 
pcie_retrain_link(void)
{
    int i;
    u32 reg;
#define IFX_PCIE_RETRAIN_TIME  1000

    reg = IFX_REG_R32(PCIE_LCTLSTS);
    reg |= PCIE_LCTLSTS_RETRIAN_LINK;
    IFX_REG_W32(reg, PCIE_LCTLSTS);
    
    /* Wait for the link to come up */
    for (i = 0; i < IFX_PCIE_RETRAIN_TIME; i++) {
        if (!(IFX_REG_R32(PCIE_LCTLSTS) & PCIE_LCTLSTS_RETRAIN_PENDING)) {
            break;
        }
        udelay(100);
    }
    if (i >= IFX_PCIE_RETRAIN_TIME) {
        IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s retrain timeout\n", __func__);
        return -1;
    }
    return 0;
#undef IFX_PCIE_RETRAIN_TIME
}

static INLINE void 
pcie_disable_scrambling(void)
{
    u32 reg;

    reg = IFX_REG_R32(PCIE_PLCR);
    reg |= PCIE_PLCR_SCRAMBLE_DISABLE;
    IFX_REG_W32(reg, PCIE_PLCR);
}
#endif /* IFX_PCI_PHY_DBG */

static INLINE int 
pcie_ltssm_enable(void) 
{
    int i;
#define IFX_PCIE_LTSSM_ENABLE_TIMEOUT 10

    IFX_REG_W32(PCIE_RC_CCR_LTSSM_ENABLE, PCIE_RC_CCR); /* Enable LTSSM */

    /* Wait for the link to come up */
    for (i = 0; i < IFX_PCIE_LTSSM_ENABLE_TIMEOUT; i++) {
        if (!(IFX_REG_R32(PCIE_LCTLSTS) & PCIE_LCTLSTS_RETRAIN_PENDING)) {
            break;
        }
        udelay(10);
    }
    if (i >= IFX_PCIE_LTSSM_ENABLE_TIMEOUT) {
        IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s link timeout!!!!!\n", __func__);
        return -1;
    }
    return 0;
#undef IFX_PCIE_LTSSM_ENABLE_TIMEOUT
}

static INLINE void 
pcie_ltssm_disable(void) 
{
    IFX_REG_W32(0, PCIE_RC_CCR); /* Disable LTSSM */
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_RC_CCR 0x%08x\n", __func__, IFX_REG_R32(PCIE_RC_CCR));
}

static INLINE void
pcie_ahb_bus_error_suppress(void)
{
    IFX_REG_W32(PCIE_AHB_CTRL_BUS_ERROR_SUPPRESS, PCIE_AHB_CTRL);
}

static INLINE void 
pcie_status_register_clear(void)
{
   /* Clear the status register, XXX, seperate function */
    IFX_REG_W32(0, PCIE_RC_DR);
    IFX_REG_W32(0, PCIE_PCICMDSTS);
    IFX_REG_W32(0, PCIE_DCTLSTS);
    IFX_REG_W32(0, PCIE_LCTLSTS);
    IFX_REG_W32(0, PCIE_SLCTLSTS);
    IFX_REG_W32(0, PCIE_RSTS);
    IFX_REG_W32(0, PCIE_UES_R);
    IFX_REG_W32(0, PCIE_UEMR);
    IFX_REG_W32(0, PCIE_UESR);
    IFX_REG_W32(0, PCIE_CESR);
    IFX_REG_W32(0, PCIE_CEMR);
    IFX_REG_W32(0, PCIE_RESR);
    IFX_REG_W32(0, PCIE_PVCCRSR);
    IFX_REG_W32(0, PCIE_VC0_RSR0);
    IFX_REG_W32(0, PCIE_TPFCS);
    IFX_REG_W32(0, PCIE_TNPFCS);
    IFX_REG_W32(0, PCIE_TCFCS);
    IFX_REG_W32(0, PCIE_QSR);
    IFX_REG_W32(0, PCIE_IOBLSECS);
}

#ifdef IFX_PCIE_DBG
static void 
pcie_status_registers_dump(void)
{
    printk(KERN_INFO "PCIe_PCICMDSTS: 0x%08x\n", IFX_REG_R32(PCIE_PCICMDSTS));
    printk(KERN_INFO "PCIe_RC_DR:     0x%08x\n", IFX_REG_R32(PCIE_RC_DR));
    printk(KERN_INFO "PCIe_DCTLSTS:   0x%08x\n", IFX_REG_R32(PCIE_DCTLSTS));
    printk(KERN_INFO "PCIe_LCTLSTS:   0x%08x\n", IFX_REG_R32(PCIE_LCTLSTS));
    printk(KERN_INFO "PCIe_SLCTLSTS:  0x%08x\n", IFX_REG_R32(PCIE_SLCTLSTS));
    printk(KERN_INFO "PCIe_RSTS:      0x%08x\n", IFX_REG_R32(PCIE_RSTS));
    printk(KERN_INFO "PCIe_UES_R:     0x%08x\n", IFX_REG_R32(PCIE_UES_R));
    printk(KERN_INFO "PCIe_UEMR:      0x%08x\n", IFX_REG_R32(PCIE_UEMR));
    printk(KERN_INFO "PCIe_UESR:      0x%08x\n", IFX_REG_R32(PCIE_UESR));
    printk(KERN_INFO "PCIe_CESR:      0x%08x\n", IFX_REG_R32(PCIE_CESR));
    printk(KERN_INFO "PCIe_CEMR:      0x%08x\n", IFX_REG_R32(PCIE_CEMR));
    printk(KERN_INFO "PCIe_RESR:      0x%08x\n", IFX_REG_R32(PCIE_RESR));
    printk(KERN_INFO "PCIe_ESIR:      0x%08x\n", IFX_REG_R32(PCIE_ESIR));
    printk(KERN_INFO "PCIe_PVCCRSR:   0x%08x\n", IFX_REG_R32(PCIE_PVCCRSR));
    printk(KERN_INFO "PCIe_VC0_RSR0:  0x%08x\n", IFX_REG_R32(PCIE_VC0_RSR0));
    printk(KERN_INFO "PCIe_TPFCS:     0x%08x\n", IFX_REG_R32(PCIE_TPFCS));
    printk(KERN_INFO "PCIe_TNPFCS:    0x%08x\n", IFX_REG_R32(PCIE_TNPFCS));
    printk(KERN_INFO "PCIe_TCFCS:     0x%08x\n", IFX_REG_R32(PCIE_TCFCS));
    printk(KERN_INFO "PCIe_QSR:       0x%08x\n", IFX_REG_R32(PCIE_QSR));
    printk(KERN_INFO "PCIe_VCTAR1:    0x%08x\n", IFX_REG_R32(PCIE_VCTAR1));
    printk(KERN_INFO "PCIe_VCTAR2:    0x%08x\n", IFX_REG_R32(PCIE_VCTAR2));
    printk(KERN_INFO "PCIe_IOBLSECS:  0x%08x\n", IFX_REG_R32(PCIE_IOBLSECS));
    printk(KERN_INFO "PCIe_ALTRT:     0x%08x\n", IFX_REG_R32(PCIE_ALTRT));
    printk(KERN_INFO "PCIe_SNR:       0x%08x\n", IFX_REG_R32(PCIE_SNR));
    printk(KERN_INFO "PCIe_DBR0:      0x%08x\n", IFX_REG_R32(PCIE_DBR0));
    printk(KERN_INFO "PCIe_DBR1:      0x%08x\n", IFX_REG_R32(PCIE_DBR1));
}

static void 
pcie_post_dump(void)
{
    printk(KERN_INFO "PCIe_PCICMDSTS:  0x%08x\n", IFX_REG_R32(PCIE_PCICMDSTS));
    printk(KERN_INFO "PCIe_MBML:       0x%08x\n", IFX_REG_R32(PCIE_MBML));
    printk(KERN_INFO "PCIe_PBML:       0x%08x\n", IFX_REG_R32(PCIE_PMBL));
    printk(KERN_INFO "PCIe_IOBLSECS:   0x%08x\n", IFX_REG_R32(PCIE_IOBLSECS));
    printk(KERN_INFO "PCIe_IO_BANDL:   0x%08x\n", IFX_REG_R32(PCIE_IO_BANDL));
    printk(KERN_INFO "PCIe_INTRBCTRL:  0x%08x\n", IFX_REG_R32(PCIE_INTRBCTRL));
    printk(KERN_INFO "Power State:     D%1d\n", IFX_REG_R32(PCIE_PM_CSR) & PCIE_PM_CSR_POWER_STATE);
    printk(KERN_INFO "Negotiated Link Width: %d\n", MS(IFX_REG_R32(PCIE_LCTLSTS), PCIE_LCTLSTS_NEGOTIATED_LINK_WIDTH));
    printk(KERN_INFO "Number of VCs:    %d\n", IFX_REG_R32(PCIE_PVC1) & PCIE_PVC1_EXT_VC_CNT);
    printk(KERN_INFO "Low-priority VCs: %d\n", MS(IFX_REG_R32(PCIE_PVC1), PCIE_PVC1_LOW_PRI_EXT_VC_CNT));
    printk(KERN_INFO "VC Arbitration:   0x%08x\n", IFX_REG_R32(PCIE_PVC2) & PCIE_PVC2_VC_ARB_WRR);
    printk(KERN_INFO "Port Arbitration: 0x%08x\n", IFX_REG_R32(PCIE_VC0_RC) & PCIE_VC0_RC_PORT_ARB);

    if ((IFX_REG_R32(PCIE_PHY_SR) & PCIE_PHY_SR_PHY_LINK_UP)) {
        printk(KERN_INFO "PCIe PHY Link is UP\n");
    }
    else {
        printk(KERN_INFO "PCIe PHY Link is DOWN!\n");
    }
    if ((IFX_REG_R32(PCIE_RC_DR) & PCIE_RC_DR_DLL_UP)) {
        printk(KERN_INFO "PCIe DLL is UP\n");
    }
    else {
        printk(KERN_INFO "PCIe DLL is DOWN!\n");
    }
    
    if ((IFX_REG_R32(PCIE_LCTLSTS) & PCIE_LCTLSTS_DLL_ACTIVE)) {
        printk(KERN_INFO "PCIE_LCTLSTS in DL_Active state!\n");
    }
    else {
        printk(KERN_INFO "PCIE_LCTLSTS NOT in DL_Active state!\n");
    }
 }
#endif /* IFX_PCIE_DBG */

static INLINE void
pcie_rcu_endian_setup(void)
{
    u32 reg;
    
    reg = IFX_REG_R32(IFX_RCU_AHB_ENDIAN);
#ifdef CONFIG_IFX_PCIE_HW_SWAP
    reg |= IFX_RCU_AHB_BE_PCIE_M;
    reg |= IFX_RCU_AHB_BE_PCIE_S;
    reg &= ~IFX_RCU_AHB_BE_XBAR_M;    
#else 
    reg |= IFX_RCU_AHB_BE_PCIE_M;
    reg &= ~IFX_RCU_AHB_BE_PCIE_S;
    reg &= ~IFX_RCU_AHB_BE_XBAR_M;
#endif /* CONFIG_IFX_PCIE_HW_SWAP */
    IFX_REG_W32(reg, IFX_RCU_AHB_ENDIAN);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s IFX_RCU_AHB_ENDIAN: 0x%08x\n", __func__, IFX_REG_R32(IFX_RCU_AHB_ENDIAN));
}

#ifndef CONFIG_IFX_PCIE_VR9_A11_HRST
static INLINE void
pcie_gpio_ep_reset_init(void)
{
    int ret, pin;
    enum _avm_hw_param param;

    ret = avm_get_hw_config(AVM_HW_CONFIG_VERSION, "gpio-wlan_offload_wasp_reset", &pin, &param);
    if(ret == 0 && pin == IFX_PCIE_GPIO_RESET){
        IFX_PCIE_PRINT(PCIE_MSG_ERR "%s: GPIO-pin 0x%04d reserved through avm_hw_config, aborting\n", __func__, pin);
        return;
    }
    
    ifx_gpio_pin_reserve(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
    ifx_gpio_output_set(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
    ifx_gpio_dir_out_set(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
    ifx_gpio_altsel0_clear(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
    ifx_gpio_altsel1_clear(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
    ifx_gpio_open_drain_set(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
}
#endif /* CONFIG_IFX_PCIE_VR9_A11_HRST */

/* 
 * PCIe external device reset is done bye HRST, this is subject to change
 * XXX, modify these two functions later.
 */
static INLINE void
pcie_device_reset_activate(void)
{
#ifdef CONFIG_IFX_PCIE_VR9_A11_HRST
    u32 reg;

    /* 
     * Hardware reset for PCIe device, but sw programmable. Tristate gate used 
     * XXX, change this reset to GPIO later according to hardware board
     */
    reg = 0x00000021;
    IFX_REG_W32(reg, IFX_RCU_RST_REQ);
#else
    int ret, pin;
    enum _avm_hw_param param;

    ret = avm_get_hw_config(AVM_HW_CONFIG_VERSION, "gpio-wlan_offload_wasp_reset", &pin, &param);
    if(ret == 0 && pin == IFX_PCIE_GPIO_RESET){
        IFX_PCIE_PRINT(PCIE_MSG_ERR "%s: GPIO-pin 0x%04d reserved through avm_hw_config, aborting\n", __func__, pin);
        return;
    }

    ifx_gpio_output_clear(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
#endif  /* CONFIG_IFX_PCIE_VR9_A11_HRST */
}


static INLINE void
pcie_device_reset_disactivate(void)
{
#ifdef CONFIG_IFX_PCIE_VR9_A11_HRST
    u32 reg;

    /*
     * Make sure that at least one mili-second delay so it is compliant to PCI standard 
     * But some EPs need more reset time
     */
    mdelay(100);

    /* 
     * Hardware reset for PCIe device, but sw programmable. Tristate gate used  
     * XXX, change this reset to GPIO later according to hardware board
     */
    reg = 0x00000020;
    IFX_REG_W32(reg, IFX_RCU_RST_REQ);
#else
    int ret, pin;
    enum _avm_hw_param param;

    ret = avm_get_hw_config(AVM_HW_CONFIG_VERSION, "gpio-wlan_offload_wasp_reset", &pin, &param);
    if(ret == 0 && pin == IFX_PCIE_GPIO_RESET){
        IFX_PCIE_PRINT(PCIE_MSG_ERR "%s: GPIO-pin 0x%04d reserved through avm_hw_config, aborting\n", __func__, pin);
        return;
    }

    mdelay(100);
    ifx_gpio_output_set(IFX_PCIE_GPIO_RESET, ifx_pcie_gpio_module_id);
#endif /* CONFIG_IFX_PCIE_VR9_A11_HRST */
}

static INLINE void
pcie_ahb_pmu_setup(void) 
{     
    /* Enable AHB bus master/slave */
    AHBM_PMU_SETUP(IFX_PMU_ENABLE);
    AHBS_PMU_SETUP(IFX_PMU_ENABLE);
}

static INLINE void
pcie_core_pmu_setup(void)
{
    /* PCIe Core controller enabled */
    PCIE_CTRL_PMU_SETUP(IFX_PMU_ENABLE);
    
    /* Enable PCIe L0 Clock */
    PCIE_L0_CLK_PMU_SETUP(IFX_PMU_ENABLE);

#ifdef CONFIG_PCI_MSI
    MSI_PMU_SETUP(IFX_PMU_ENABLE);
#endif /* CONFIG_PCI_MSI */
}

static INLINE void
pcie_mem_io_setup(void)
{
    u32 reg;
    /*
     * BAR[0:1] readonly register 
     * RC contains only minimal BARs for packets mapped to this device 
     * Mem/IO filters defines a range of memory occupied by memory mapped IO devices that
     * reside on the downstream side fo the bridge.
     */
    reg = SM((PCIE_MEM_PHY_END >> 20), PCIE_MBML_MEM_LIMIT_ADDR)
        | SM((PCIE_MEM_PHY_BASE >> 20), PCIE_MBML_MEM_BASE_ADDR);

    IFX_REG_W32(reg, PCIE_MBML);

    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_MBML: 0x%08x\n", __func__, IFX_REG_R32(PCIE_MBML));

#ifdef IFX_PCIE_PREFETCH_MEM_64BIT
    reg = SM((PCIE_MEM_PHY_END >> 20), PCIE_PMBL_END_ADDR)
        | SM((PCIE_MEM_PHY_BASE >> 20), PCIE_PMBL_UPPER_12BIT)
        | PCIE_PMBL_64BIT_ADDR;
    IFX_REG_W32(reg, PCIE_PMBL);
    
    /* Must configure upper 32bit */
    IFX_REG_W32(0, PCIE_PMBU32);
    IFX_REG_W32(0, PCIE_PMLU32);
#else
    /* PCIe_PBML, same as MBML */
    IFX_REG_W32(IFX_REG_R32(PCIE_MBML), PCIE_PMBL);
#endif 
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_PMBL: 0x%08x\n", __func__, IFX_REG_R32(PCIE_PMBL));

    /* IO Address Range */
    reg = SM((PCIE_IO_PHY_END >> 12), PCIE_IOBLSECS_IO_LIMIT_ADDR)
        | SM((PCIE_IO_PHY_BASE >> 12), PCIE_IOBLSECS_IO_BASE_ADDR);
#ifdef IFX_PCIE_IO_32BIT    
    reg |= PCIE_IOBLSECS_32BIT_IO_ADDR;
#endif /* IFX_PCIE_IO_32BIT */
    IFX_REG_W32(reg, PCIE_IOBLSECS);
    
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_IOBLSECS: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IOBLSECS));
#ifdef IFX_PCIE_IO_32BIT
    reg = SM((PCIE_IO_PHY_END >> 16), PCIE_IO_BANDL_UPPER_16BIT_IO_LIMIT)
        | SM((PCIE_IO_PHY_BASE >> 16), PCIE_IO_BANDL_UPPER_16BIT_IO_BASE);
    IFX_REG_W32(reg, PCIE_IO_BANDL);

    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_IO_BANDL: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IO_BANDL));
#endif /* IFX_PCIE_IO_32BIT */
}

static INLINE void
pcie_msi_setup(void)
{
    u32 reg;
    
    /* XXX, MSI stuff should only apply to EP */
    /* MSI Capability: Only enable 32-bit addresses */
    reg = IFX_REG_R32(PCIE_MCAPR);
    reg &= ~PCIE_MCAPR_ADDR64_CAP;

    reg |= PCIE_MCAPR_MSI_ENABLE;
    
    /* Disable multiple message */
    reg &= ~(PCIE_MCAPR_MULTI_MSG_CAP | PCIE_MCAPR_MULTI_MSG_ENABLE);
    IFX_REG_W32(reg, PCIE_MCAPR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_MCAPR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_MCAPR));
}

static INLINE void
pcie_pm_setup(void)
{
    u32 reg;

    /* Enable PME, Soft reset enabled */
    reg = IFX_REG_R32(PCIE_PM_CSR);
    reg |= PCIE_PM_CSR_PME_ENABLE | PCIE_PM_CSR_SW_RST;
    IFX_REG_W32(reg, PCIE_PM_CSR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_PM_CSR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_PM_CSR));
}

static INLINE void
pcie_bus_setup(void) 
{
    u32 reg;
    
    reg = SM(0, PCIE_BNR_PRIMARY_BUS_NUM) | SM(1, PCIE_PNR_SECONDARY_BUS_NUM) | SM(0xFF, PCIE_PNR_SUB_BUS_NUM);
    IFX_REG_W32(reg, PCIE_BNR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_BNR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_BNR));
}

static INLINE void
pcie_device_setup(void)
{
    u32 reg;
    
    /* Device capability register, set up Maximum payload size */
    reg = IFX_REG_R32(PCIE_DCAP);
    reg |= PCIE_DCAP_ROLE_BASE_ERR_REPORT;
    reg |= SM(PCIE_MAX_PAYLOAD_128, PCIE_DCAP_MAX_PAYLOAD_SIZE);

    /* Only available for EP */
    reg &= ~(PCIE_DCAP_EP_L0S_LATENCY | PCIE_DCAP_EP_L1_LATENCY);
    IFX_REG_W32(reg, PCIE_DCAP);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_DCAP: 0x%08x\n", __func__, IFX_REG_R32(PCIE_DCAP));

    /* Device control and status register */
    /* Set Maximum Read Request size for the device as a Requestor */
    reg = IFX_REG_R32(PCIE_DCTLSTS);
    
    /* 
     * Request size can be larger than the MPS used, but the completions returned 
     * for the read will be bounded by the MPS size.
     * In our system, Max request size depends on AHB burst size. It is 64 bytes.
     * but we set it as 128 as minimum one.
     */
    reg |= SM(PCIE_MAX_PAYLOAD_128, PCIE_DCTLSTS_MAX_READ_SIZE)
            | SM(PCIE_MAX_PAYLOAD_128, PCIE_DCTLSTS_MAX_PAYLOAD_SIZE);

    /* Enable relaxed ordering, no snoop, and all kinds of errors */
    reg |= PCIE_DCTLSTS_RELAXED_ORDERING_EN | PCIE_DCTLSTS_ERR_EN | PCIE_DCTLSTS_NO_SNOOP_EN;
     
    IFX_REG_W32(reg, PCIE_DCTLSTS);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_DCTLSTS: 0x%08x\n", __func__, IFX_REG_R32(PCIE_DCTLSTS));
}

static INLINE void
pcie_link_setup(void)
{
    u32 reg;
    
    /*
     * XXX, Link capability register, bit 18 for EP CLKREQ# dynamic clock management for L1, L2/3 CPM 
     * L0s is reported during link training via TS1 order set by N_FTS
     */
    reg = IFX_REG_R32(PCIE_LCAP);
    reg &= ~PCIE_LCAP_L0S_EIXT_LATENCY;
    reg |= SM(3, PCIE_LCAP_L0S_EIXT_LATENCY);
    IFX_REG_W32(reg, PCIE_LCAP);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_LCAP: 0x%08x\n", __func__, IFX_REG_R32(PCIE_LCAP));
    
    /* Link control and status register */
    reg = IFX_REG_R32(PCIE_LCTLSTS);

    /* Link Enable, ASPM enabled  */
    reg &= ~PCIE_LCTLSTS_LINK_DISABLE;

#ifdef CONFIG_PCIEASPM
    /*  
     * We use the same physical reference clock that the platform provides on the connector 
     * It paved the way for ASPM to calculate the new exit Latency
     */
    reg |= PCIE_LCTLSTS_SLOT_CLK_CFG;
    reg |= PCIE_LCTLSTS_COM_CLK_CFG;
    /*
     * We should disable ASPM by default except that we have dedicated power management support
     * Enable ASPM will cause the system hangup/instability, performance degration
     */
    reg |= PCIE_LCTLSTS_ASPM_ENABLE;
#else
    reg &= ~PCIE_LCTLSTS_ASPM_ENABLE;
#endif /* CONFIG_PCIEASPM */

    /* 
     * The maximum size of any completion with data packet is bounded by the MPS setting 
     * in  device control register 
     */
     
    /* RCB may cause multiple split transactions, two options available, we use 64 byte RCB */
    reg &= ~ PCIE_LCTLSTS_RCB128;
    
    IFX_REG_W32(reg, PCIE_LCTLSTS);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_LCTLSTS: 0x%08x\n", __func__, IFX_REG_R32(PCIE_LCTLSTS));
}

static INLINE void
pcie_error_setup(void)
{
    u32 reg;

    /* 
     * Forward ERR_COR, ERR_NONFATAL, ERR_FATAL to the backbone 
     * Poisoned write TLPs and completions indicating poisoned TLPs will set the PCIe_PCICMDSTS.MDPE 
     */
    reg = IFX_REG_R32(PCIE_INTRBCTRL);
    reg |= PCIE_INTRBCTRL_SERR_ENABLE | PCIE_INTRBCTRL_PARITY_ERR_RESP_ENABLE;
 
    IFX_REG_W32(reg, PCIE_INTRBCTRL);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_INTRBCTRL: 0x%08x\n", __func__, IFX_REG_R32(PCIE_INTRBCTRL));

    /* Uncorrectable Error Mask Register, Unmask <enable> all bits in PCIE_UESR */
    reg = IFX_REG_R32(PCIE_UEMR);
    reg &= ~PCIE_ALL_UNCORRECTABLE_ERR;
    IFX_REG_W32(reg, PCIE_UEMR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_UEMR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_UEMR));

    /* Uncorrectable Error Severity Register, ALL errors are FATAL */
    IFX_REG_W32(PCIE_ALL_UNCORRECTABLE_ERR, PCIE_UESR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_UESR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_UESR));

    /* Correctable Error Mask Register, unmask <enable> all bits */
    reg = IFX_REG_R32(PCIE_CEMR);
    reg &= ~PCIE_CORRECTABLE_ERR;
    IFX_REG_W32(reg, PCIE_CEMR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_CEMR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_CEMR));

    /* Advanced Error Capabilities and Control Registr */
    reg = IFX_REG_R32(PCIE_AECCR);
    reg |= PCIE_AECCR_ECRC_CHECK_EN | PCIE_AECCR_ECRC_GEN_EN;
    IFX_REG_W32(reg, PCIE_AECCR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_AECCR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_AECCR));

    /* Root Error Command Register, Report all types of errors */
    reg = IFX_REG_R32(PCIE_RECR);
    reg |= PCIE_RECR_ERR_REPORT_EN;
    IFX_REG_W32(reg, PCIE_RECR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_RECR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_RECR));

    /* Clear the Root status register */ 
    reg = IFX_REG_R32(PCIE_RESR);
    IFX_REG_W32(reg, PCIE_RESR);
}

static INLINE void
pcie_root_setup(void)
{
    u32 reg;
    
    /* Root control and capabilities register */
    reg = IFX_REG_R32(PCIE_RCTLCAP);
    reg |= PCIE_RCTLCAP_SERR_ENABLE | PCIE_RCTLCAP_PME_INT_EN;
    IFX_REG_W32(reg, PCIE_RCTLCAP);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_RCTLCAP: 0x%08x\n", __func__, IFX_REG_R32(PCIE_RCTLCAP));
}

static INLINE void
pcie_vc_setup(void)
{
    u32 reg;
    
    /* Port VC Capability Register 2 */
    reg = IFX_REG_R32(PCIE_PVC2);
    reg &= ~PCIE_PVC2_VC_ARB_WRR;
    reg |= PCIE_PVC2_VC_ARB_16P_FIXED_WRR;
    IFX_REG_W32(reg, PCIE_PVC2);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_PVC2: 0x%08x\n", __func__, IFX_REG_R32(PCIE_PVC2));

    /* VC0 Resource Capability Register */
    reg = IFX_REG_R32(PCIE_VC0_RC);
    reg &= ~PCIE_VC0_RC_REJECT_SNOOP;
    IFX_REG_W32(reg, PCIE_VC0_RC);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_VC0_RC: 0x%08x\n", __func__, IFX_REG_R32(PCIE_VC0_RC));

}

static INLINE void
pcie_port_logic_setup(void)
{
    u32 reg;

    /* FTS number, default 12, increase to 63, may increase time from/to L0s to L0  */
    reg = IFX_REG_R32(PCIE_AFR);
    reg &= ~(PCIE_AFR_FTS_NUM | PCIE_AFR_COM_FTS_NUM);
    reg |= SM(PCIE_AFR_FTS_NUM_DEFAULT, PCIE_AFR_FTS_NUM)
        | SM(PCIE_AFR_FTS_NUM_DEFAULT, PCIE_AFR_COM_FTS_NUM);
    /* L0s and L1 entry latency */
    reg &= ~(PCIE_AFR_L0S_ENTRY_LATENCY | PCIE_AFR_L1_ENTRY_LATENCY);
    reg |= SM(PCIE_AFR_L0S_ENTRY_LATENCY_DEFAULT, PCIE_AFR_L0S_ENTRY_LATENCY)
        | SM(PCIE_AFR_L1_ENTRY_LATENCY_DEFAULT, PCIE_AFR_L1_ENTRY_LATENCY);
    IFX_REG_W32(reg, PCIE_AFR);
    
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_AFR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_AFR));
    
    /* Port Link Control Register */
    reg = IFX_REG_R32(PCIE_PLCR);
    reg |= PCIE_PLCR_DLL_LINK_EN;  /* Enable the DLL link */
    IFX_REG_W32(reg, PCIE_PLCR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_PLCR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_PLCR));

    /* Lane Skew Register */
    reg = IFX_REG_R32(PCIE_LSR);
    /* Enable ACK/NACK and FC */
    reg &= ~(PCIE_LSR_ACKNAK_DISABLE | PCIE_LSR_FC_DISABLE); 
    IFX_REG_W32(reg, PCIE_LSR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_LSR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_LSR));

    /* Symbol Timer Register and Filter Mask Register 1 */
    reg = IFX_REG_R32(PCIE_STRFMR);
    
    /* Default SKP interval is very accurate already, 5us */
    /* Enable IO/CFG transaction */
    reg |= PCIE_STRFMR_RX_CFG_TRANS_ENABLE | PCIE_STRFMR_RX_IO_TRANS_ENABLE;
    /* Disable FC WDT */
    reg &= ~PCIE_STRFMR_FC_WDT_DISABLE;
    IFX_REG_W32(reg, PCIE_STRFMR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_STRFMR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_STRFMR));
    
    /* Filter Masker Register 2 */
    reg = IFX_REG_R32(PCIE_FMR2);
    reg |= PCIE_FMR2_VENDOR_MSG1_PASSED_TO_TRGT1 | PCIE_FMR2_VENDOR_MSG0_PASSED_TO_TRGT1;
    IFX_REG_W32(reg, PCIE_FMR2);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_FMR2: 0x%08x\n", __func__, IFX_REG_R32(PCIE_FMR2));

    /* VC0 Completion Receive Queue Control Register */
    reg = IFX_REG_R32(PCIE_VC0_CRQCR);
    reg &= ~PCIE_VC0_CRQCR_CPL_TLP_QUEUE_MODE;
    reg |= SM(PCIE_VC0_TLP_QUEUE_MODE_BYPASS, PCIE_VC0_CRQCR_CPL_TLP_QUEUE_MODE);
    IFX_REG_W32(reg, PCIE_VC0_CRQCR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_VC0_CRQCR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_VC0_CRQCR));
}

static INLINE void 
pcie_rc_cfg_reg_setup(void)
{
    pcie_ltssm_disable();
    pcie_mem_io_setup();
    pcie_msi_setup();
    pcie_pm_setup();
    pcie_bus_setup();
    pcie_device_setup();
    pcie_link_setup();
    pcie_error_setup();
    pcie_root_setup();
    pcie_vc_setup();
    pcie_port_logic_setup();    
}

static int 
ifx_pcie_wait_phy_link_up(void)
{
#define IFX_PCIE_PHY_LINK_UP_TIMEOUT  1000 /* XXX, tunable */
    int i;

    /* Wait for PHY link is up */
    for (i = 0; i < IFX_PCIE_PHY_LINK_UP_TIMEOUT; i++) {
        if ((IFX_REG_R32(PCIE_PHY_SR) & PCIE_PHY_SR_PHY_LINK_UP)) {
            break;
        }
        udelay(100);
    }
    if (i >= IFX_PCIE_PHY_LINK_UP_TIMEOUT) {
        printk(KERN_ERR "%s timeout\n", __func__);
        return -1;
    }

    /* Check data link up or not */
    if (!(IFX_REG_R32(PCIE_RC_DR) & PCIE_RC_DR_DLL_UP)) {
        printk(KERN_ERR "%s DLL link is still down\n", __func__);
        return -1;
    }

    /* Check Data link active or not */
    if (!(IFX_REG_R32(PCIE_LCTLSTS) & PCIE_LCTLSTS_DLL_ACTIVE)) {
        printk(KERN_ERR "%s DLL is not active\n", __func__);
        return -1;
    }
    return 0;
#undef IFX_PCIE_PHY_LINK_UP_TIMEOUT   
}

static INLINE int
pcie_app_loigc_setup(void)
{
#ifdef IFX_PCIE_PHY_DBG
    pcie_disable_scrambling();
#endif /* IFX_PCIE_PHY_DBG */
    pcie_ahb_bus_error_suppress();

    /* Pull PCIe EP out of reset */
    pcie_device_reset_disactivate();

    /* Start LTSSM training between RC and EP */
    pcie_ltssm_enable();
    
    /* Check PHY status after enabling LTSSM */
    if (ifx_pcie_wait_phy_link_up() != 0) {
        return -1;
    }
    return 0;
}

/* 
 * Must be done after ltssm due to based on negotiated link 
 * width and payload size
 * Update the Replay Time Limit. Empirically, some PCIe 
 * devices take a little longer to respond than expected under 
 * load. As a workaround for this we configure the Replay Time 
 * Limit to the value expected for a 512 byte MPS instead of 
 * our actual 128 byte MPS. The numbers below are directly 
 * from the PCIe spec table 3-4/5. 
 */ 
static INLINE void
pcie_replay_time_update(void)
{
    u32 reg;
    int nlw;
    int rtl;
    
    reg = IFX_REG_R32(PCIE_LCTLSTS);

    nlw = MS(reg, PCIE_LCTLSTS_NEGOTIATED_LINK_WIDTH);
    switch (nlw) {
        case PCIE_MAX_LENGTH_WIDTH_X1:
            rtl = 1677;
            break;
        case PCIE_MAX_LENGTH_WIDTH_X2:
            rtl = 867;
            break;
        case PCIE_MAX_LENGTH_WIDTH_X4:
            rtl = 462;
            break;
        case PCIE_MAX_LENGTH_WIDTH_X8:
            rtl = 258;
            break;
        default:
            rtl = 1677;
            break;
    }
    reg = IFX_REG_R32(PCIE_ALTRT);
    reg &= ~PCIE_ALTRT_REPLAY_TIME_LIMIT;
    reg |= SM(rtl, PCIE_ALTRT_REPLAY_TIME_LIMIT);
    IFX_REG_W32(reg, PCIE_ALTRT);
    
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_ALTRT 0x%08x\n", __func__, IFX_REG_R32(PCIE_ALTRT));
}

static inline int 
ifx_pcie_link_up(void)
{
    return (IFX_REG_R32(PCIE_PHY_SR) & PCIE_PHY_SR_PHY_LINK_UP) ? 1 : 0;
}

/*
 * Table 359 Enhanced Configuration Address Mapping1)
 * 1) This table is defined in Table 7-1, page 341, PCI Express Base Specification v1.1
 * Memory Address PCI Express Configuration Space
 * A[(20+n-1):20] Bus Number 1 < n < 8
 * A[19:15] Device Number
 * A[14:12] Function Number
 * A[11:8] Extended Register Number
 * A[7:2] Register Number
 * A[1:0] Along with size of the access, used to generate Byte Enables
 * For VR9, only the address bits [22:0] are mapped to the configuration space:
 * . Address bits [22:20] select the target bus (1-of-8)1)
 * . Address bits [19:15] select the target device (1-of-32) on the bus
 * . Address bits [14:12] select the target function (1-of-8) within the device.
 * . Address bits [11:2] selects the target dword (1-of-1024) within the selected function.s configuration space
 * . Address bits [1:0] define the start byte location within the selected dword.
 */
static inline u32
pcie_bus_addr(u8 bus_num, u16 devfn, int where)
{
    u32 addr;
    u8  bus;

    if (!bus_num) {
        /* type 0 */
        addr = ((PCI_SLOT(devfn) & 0x1F) << 15) | ((PCI_FUNC(devfn) & 0x7) << 12) | ((where & 0xFFF)& ~3);
    } 
    else {
        bus = bus_num;
        /* type 1, only support 8 buses  */
        addr = ((bus & 0x7) << 20) | ((PCI_SLOT(devfn) & 0x1F) << 15) |
                ((PCI_FUNC(devfn) & 0x7) << 12) | ((where & 0xFFF) & ~3);
    }
    IFX_PCIE_PRINT(PCIE_MSG_CFG, "%s: bus addr : %02x:%02x.%01x/%02x, addr=%08x\n",
        __func__, bus_num, PCI_SLOT(devfn), PCI_FUNC(devfn), where, addr);
    return addr;
}

static int 
pcie_valid_config(int bus, int dev)
{
    /* RC itself */
    if ((bus == 0) && (dev == 0)) {
         return 1;
    }

    /* No physical link */
    if (!ifx_pcie_link_up()) {
        return 0;
    }

    /* Bus zero only has RC itself
     * XXX, check if EP will be integrated 
     */
    if ((bus == 0) && (dev != 0)) {
        return 0;
    }

    /* Maximum 8 buses supported for VRX */
    if (bus > 9) {
        return 0;
    }

    /* 
     * PCIe is PtP link, one bus only supports only one device 
     * except bus zero and PCIe switch which is virtual bus device
     * The following two conditions really depends on the system design
     * and attached the device.
     * XXX, how about more new switch
     */
    if ((bus == 1) && (dev != 0)) {
        return 0;
    }
    
    if ((bus >= 3) && (dev != 0)) {
        return 0;
    }    
    return 1;
}

static INLINE u32 
ifx_pcie_cfg_rd(u32 reg)
{   
    return IFX_REG_R32((volatile u32 *)((u32)ifx_pcie_cfg_base + reg));
}

static INLINE void 
ifx_pcie_cfg_wr(unsigned int reg, u32 val)
{
    IFX_REG_W32( val, (volatile u32 *)((u32)ifx_pcie_cfg_base + reg));
}

static INLINE u32 
ifx_pcie_rc_cfg_rd(u32 reg)
{
    return IFX_REG_R32((volatile u32 *)(PCIE_RC_CFG_BASE + reg));
}

static INLINE void 
ifx_pcie_rc_cfg_wr(unsigned int reg, u32 val)
{
    IFX_REG_W32(val, (volatile u32 *)(PCIE_RC_CFG_BASE + reg));
}

/** 
 * \fn static int ifx_pcie_read_config(struct pci_bus *bus, u32 devfn, 
 *                   int where, int size, u32 *value)
 * \brief Read a value from configuration space 
 * 
 * \param[in] bus    Pointer to pci bus
 * \param[in] devfn  PCI device function number
 * \param[in] where  PCI register number 
 * \param[in] size   Register read size
 * \param[out] value    Pointer to return value
 * \return  PCIBIOS_BAD_REGISTER_NUMBER Invalid register number
 * \return  PCIBIOS_FUNC_NOT_SUPPORTED  PCI function not supported
 * \return  PCIBIOS_DEVICE_NOT_FOUND    PCI device not found
 * \return  PCIBIOS_SUCCESSFUL          OK
 * \ingroup IFX_PCIE_OS
 */ 
static int 
ifx_pcie_read_config(struct pci_bus *bus, u32 devfn, 
                    int where, int size, u32 *value)
{
    u32 data = 0;
    int bus_number = bus->number;
    static u32 mask[8] = {0, 0xff, 0xffff, 0, 0xffffffff, 0, 0, 0};    
    int ret = PCIBIOS_SUCCESSFUL;

    if (unlikely(size != 1 && size != 2 && size != 4)){
        ret = PCIBIOS_BAD_REGISTER_NUMBER;
        goto out;
    }

    /* Make sure the address is aligned to natural boundary */
    if (unlikely(((size - 1) & where))) {
        ret = PCIBIOS_BAD_REGISTER_NUMBER;
        goto out;
    }
#ifdef CONFIG_IFX_PCI
    /*
     * WAR, multiple host-PCI/PCIe controllers are not supported well in MIPS Linux kernel 
     * PCIe device should be in bus 1, but unfortunately, it belongs to bus 2 if PCI host 
     * controller exists. Internally, PCIe is a standalone bus, it starts from bus 0 to max
     * instead of bus 1.
     */
    if (bus_number > 0) {
        bus_number -= 1;
    }
#endif /* CONFIG_IFX_PCI */ 
    /* 
     * We need to force the bus number to be zero on the root 
     * bus. Linux numbers the 2nd root bus to start after all 
     * busses on root 0. 
     */ 
    if (bus->parent == NULL) {
        bus_number = 0; 
    }

    /* 
     * PCIe only has a single device connected to it. It is 
     * always device ID 0. Don't bother doing reads for other 
     * device IDs on the first segment. 
     */ 
    if ((bus_number == 0) && (PCI_SLOT(devfn) != 0)) {
        ret = PCIBIOS_FUNC_NOT_SUPPORTED;
        goto out; 
    }

    if (pcie_valid_config(bus_number, PCI_SLOT(devfn)) == 0) {
        *value = 0xffffffff;
        ret = PCIBIOS_DEVICE_NOT_FOUND;
        goto out;
    }

    IFX_PCIE_PRINT(PCIE_MSG_READ_CFG, "%s: %02x:%02x.%01x/%02x:%01d\n", __func__, bus_number,
        PCI_SLOT(devfn), PCI_FUNC(devfn), where, size); 

    
    PCIE_IRQ_LOCK(ifx_pcie_lock);
    if (bus_number == 0) { /* RC itself */
        u32 t;

        t = (where & ~3);
        data = ifx_pcie_rc_cfg_rd(t);
        IFX_PCIE_PRINT(PCIE_MSG_READ_CFG, "%s: rd local cfg, offset:%08x, data:%08x\n",
            __func__, t, data);
    }
    else {
        u32 addr = pcie_bus_addr(bus_number, devfn, where);

        data = ifx_pcie_cfg_rd(addr);
    #ifdef CONFIG_IFX_PCIE_HW_SWAP
        data = le32_to_cpu(data);
    #endif /* CONFIG_IFX_PCIE_HW_SWAP */
        IFX_PCIE_PRINT(PCIE_MSG_READ_CFG, "%s: rd cfg, offset:%08x, data:%08x\n",
             __func__, addr, data);   
    }
    PCIE_IRQ_UNLOCK(ifx_pcie_lock);
    IFX_PCIE_PRINT(PCIE_MSG_READ_CFG, "%s: read config: data=%08x raw=%08x\n",
        __func__, (data >> (8 * (where & 3))) & mask[size & 7], data); 
    
    *value = (data >> (8 * (where & 3))) & mask[size & 7];
out:
    return ret;
}

/** 
 * \fn static static int ifx_pcie_write_config(struct pci_bus *bus, u32 devfn,
 *                 int where, int size, u32 value)
 * \brief Write a value to PCI configuration space 
 * 
 * \param[in] bus    Pointer to pci bus
 * \param[in] devfn  PCI device function number
 * \param[in] where  PCI register number 
 * \param[in] size   The register size to be written
 * \param[in] value  The valule to be written
 * \return PCIBIOS_BAD_REGISTER_NUMBER Invalid register number
 * \return PCIBIOS_DEVICE_NOT_FOUND    PCI device not found
 * \return PCIBIOS_SUCCESSFUL          OK
 * \ingroup IFX_PCIE_OS
 */ 
static int 
ifx_pcie_write_config(struct pci_bus *bus, u32 devfn,
                  int where, int size, u32 value)
{
    int bus_number = bus->number;
    int ret = PCIBIOS_SUCCESSFUL;

    /* Make sure the address is aligned to natural boundary */
    if (unlikely(((size - 1) & where))) {
        ret = PCIBIOS_BAD_REGISTER_NUMBER;
        goto out;
    }

#ifdef CONFIG_IFX_PCI
    /*
     * WAR, multiple host-PCI/PCIe controllers are not supported well in MIPS Linux kernel 
     * PCIe device should be in bus 1, but unfortunately, it belongs to bus 2 if PCI host 
     * controller exists. Internally, PCIe is a standalone bus, it starts from bus 0 to max
     * instead of bus 1.
     */
    if (bus_number > 0) {
        bus_number -= 1;
    }
#endif /* CONFIG_IFX_PCI */
    /* 
     * We need to force the bus number to be zero on the root 
     * bus. Linux numbers the 2nd root bus to start after all 
     * busses on root 0. 
     */ 
    if (bus->parent == NULL) {
        bus_number = 0; 
    }
    
    if (pcie_valid_config(bus_number, PCI_SLOT(devfn)) == 0) {
        ret = PCIBIOS_DEVICE_NOT_FOUND;
        goto out;
    }

    IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG, "%s: %02x:%02x.%01x/%02x:%01d value=%08x\n", __func__, 
        bus_number, PCI_SLOT(devfn), PCI_FUNC(devfn), where, size, value);

    /* XXX, some PCIe device may need some delay */
    PCIE_IRQ_LOCK(ifx_pcie_lock);

#ifdef CONFIG_IFX_PCI
    /*
     * WAR, multiple host-PCI/PCIe controllers are not supported well in MIPS Linux kernel 
     * PCI bridge starts from bridge 1 if PCI host controller exists. To make PCIe bridge starts
     * from bridge 0, primary/secondary/suborndate number must be minus one from the PCI subsystem
     */
    if (where == PCI_PRIMARY_BUS) {
        u8 primary, secondary, subordinate;

        primary = value & 0xFF;
        secondary = (value >> 8) & 0xFF;
        subordinate = (value >> 16) & 0xFF;
        if (primary > 0 && primary != 0xFF) {
            primary -= 1;
        }

        if (secondary > 0 && secondary != 0xFF) {
            secondary -= 1;
        }
        value = (value & 0xFF000000) | (u32)primary | (u32)(secondary << 8) | (u32)(subordinate << 16);
    }

    if (where == PCI_SUBORDINATE_BUS) {
        u8 subordinate = value & 0xFF;
        
        subordinate = subordinate > 0 ? subordinate - 1 : 0;
        value = subordinate;
    }
#endif /* CONFIG_IFX_PCI */

    if (bus_number == 0) { /* RC itself */
        u32 t;
        u32 data, shift;
        
        t = (where & ~3);
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG,"%s: wr local cfg, offset:%08x, fill:%08x\n", __func__, t, value);
        data = ifx_pcie_rc_cfg_rd(t);
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG,"%s: rd local cfg, offset:%08x, data:%08x\n", __func__, t, data);
        
        switch (size) {
            case 1:
                shift = (where & 0x3) << 3;
                data &= ~(0xffU << shift);
                data |= ((value & 0xffU) << shift);
                break;
            case 2:
                shift = (where & 3) << 3;
                data &= ~(0xffffU << shift);
                data |= ((value & 0xffffU) << shift);
                break;
            case 4:
                data = value;
                break;
        }
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG,"%s: wr local cfg, offset:%08x, value:%08x\n", __func__, t, data);
        ifx_pcie_rc_cfg_wr(t, data);     
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG,"%s: rd local cfg, offset:%08x, value:%08x\n", __func__, t, ifx_pcie_rc_cfg_rd(t));

    }
    else {
        u32 data, shift;
        u32 addr = pcie_bus_addr(bus_number, devfn, where);

        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG,"%s: wr cfg, offset:%08x, fill:%08x\n", __func__, addr, value);
        data = ifx_pcie_cfg_rd(addr);
    #ifdef CONFIG_IFX_PCIE_HW_SWAP
        data = le32_to_cpu(data);    
    #endif /* CONFIG_IFX_PCIE_HW_SWAP */
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG,"%s: rd cfg, offset:%08x, data:%08x\n", __func__, addr, data);
        switch (size) {
            case 1:
                shift = (where & 0x3) << 3;
                data &= ~(0xffU << shift);
                data |= ((value & 0xffU) << shift);
                break;
            case 2:
                shift = (where & 3) << 3;
                data &= ~(0xffffU << shift);
                data |= ((value & 0xffffU) << shift);
                break;
            case 4:
                data = value;
                break;
        }

    #ifdef CONFIG_IFX_PCIE_HW_SWAP
        data = cpu_to_le32(data);
    #endif /* CONFIG_IFX_PCIE_HW_SWAP */
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG, "%s: wr cfg, offset:%08x, value:%08x\n", __func__, addr, data);
        ifx_pcie_cfg_wr(addr, data);
        IFX_PCIE_PRINT(PCIE_MSG_WRITE_CFG, "%s: rd cfg, offset:%08x, value:%08x\n", __func__, addr, ifx_pcie_cfg_rd(addr));
        
    }
    PCIE_IRQ_UNLOCK(ifx_pcie_lock);
out:    
    return ret;
}

#ifdef IFX_PCIE_ERROR_INT
static INLINE void 
pcie_core_int_clear_all(void)
{
    u32 reg;
    
    reg = IFX_REG_R32(PCIE_IRNCR);
    IFX_PCIE_PRINT(PCIE_MSG_ISR, "%s PCIE_IRNCR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IRNCR));
    reg &= PCIE_RC_CORE_COMBINED_INT;
    IFX_REG_W32(reg, PCIE_IRNCR);
}

static irqreturn_t
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,19)
pcie_rc_core_isr(int irq, void *dev_id)
#else
pcie_rc_core_isr(int irq, void *dev_id, struct pt_regs *regs)
#endif
{
    IFX_PCIE_PRINT(PCIE_MSG_ISR, "PCIe RC error intr %d\n", irq);
    pcie_core_int_clear_all();
    return IRQ_HANDLED;
}

static int
pcie_rc_core_int_init(void)
{
    int ret;

    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s enter \n", __func__);

    /* Enable core interrupt */
    IFX_REG_SET_BIT(PCIE_RC_CORE_COMBINED_INT, PCIE_IRNEN);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_IRNEN: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IRNEN));

    /* Clear it first */
    IFX_REG_SET_BIT(PCIE_RC_CORE_COMBINED_INT, PCIE_IRNCR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_IRNCR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IRNCR));
    
    ret = request_irq(IFX_PCIE_IR, pcie_rc_core_isr, IRQF_DISABLED,
                "ifx_pcie_rc", NULL);
    if (ret) {
        printk(KERN_ERR "%s request irq %d failed\n", __func__, IFX_PCIE_IR);
    }
    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s exit \n", __func__);
    
    return ret;
}
#endif /* IFX_PCIE_ERROR_INT */

static irqreturn_t
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2,6,19)
pcie_ahb_error_isr(int irq, void *dev_id)
#else
pcie_ahb_error_isr(int irq, void *dev_id, struct pt_regs *regs)
#endif
{
    IFX_PCIE_PRINT(PCIE_MSG_ISR, "PCIe AHB bus error %d\n", irq);

    /* TODO, recovery handling */
    return IRQ_HANDLED;
}

static int
pcie_rc_ahb_bus_error_int_init(void)
{
    int ret;
    
    ret = request_irq(IFX_AHB1S_BUS_ERROR, pcie_ahb_error_isr, IRQF_DISABLED,
                "ifx_pcie_ahb_err", NULL); 
    if (ret) {
        printk(KERN_ERR "%s request irq %d failed\n", __func__, IFX_AHB1S_BUS_ERROR);
    } 
    return ret;
}

static struct resource ifxpcie_io_resource = {
    .name   = "PCIe I/O space",
    .start  = PCIE_IO_PHY_BASE,
    .end    = PCIE_IO_PHY_END,
    .flags  = IORESOURCE_IO,
};

static struct resource ifxpcie_mem_resource = {
    .name   = "PCIe Memory space",
    .start  = PCIE_MEM_PHY_BASE,
    .end    = PCIE_MEM_PHY_END,
    .flags  = IORESOURCE_MEM,
};

static struct pci_ops ifx_pcie_ops = {
    .read  = ifx_pcie_read_config,
    .write = ifx_pcie_write_config,
};

static struct pci_controller ifx_pcie_controller = {
    .pci_ops        = &ifx_pcie_ops,
    .mem_resource   = &ifxpcie_mem_resource,
    .io_resource    = &ifxpcie_io_resource,
};

/** 
 * \fn int ifx_pcie_bios_map_irq(struct pci_dev *dev, u8 slot, u8 pin)
 * \brief Map a PCI device to the appropriate interrupt line 
 * 
 * \param[in] dev    The Linux PCI device structure for the device to map 
 * \param[in] slot   The slot number for this device on __BUS 0__. Linux 
 *                   enumerates through all the bridges and figures out the 
 *                   slot on Bus 0 where this device eventually hooks to. 
 * \param[in] pin    The PCI interrupt pin read from the device, then swizzled 
 *                   as it goes through each bridge. 
 * \return Interrupt number for the device
 * \ingroup IFX_PCIE_OS
 */ 
int 
ifx_pcie_bios_map_irq(IFX_PCI_CONST struct pci_dev *dev, u8 slot, u8 pin)
{
    u32 irq_bit = 0;
    int irq = 0;
    
    IFX_PCIE_PRINT(PCIE_MSG_FIXUP, "%s dev %s slot %d pin %d \n", __func__, pci_name(dev), slot, pin);

    if ((pin == PCIE_LEGACY_DISABLE) || (pin > PCIE_LEGACY_INT_MAX)) {
        printk(KERN_WARNING "WARNING: dev %s: invalid interrupt pin %d\n", pci_name(dev), pin);
        return -1;
    }
    switch (pin) {
    case PCIE_LEGACY_INTA:
        irq_bit = PCIE_IRN_INTA;
        irq = IFX_PCIE_INTA;
        break;
        
    case PCIE_LEGACY_INTB:
        irq_bit = PCIE_IRN_INTB;
        irq = IFX_PCIE_INTB;
        break;
        
    case PCIE_LEGACY_INTC:
        irq_bit = PCIE_IRN_INTC;
        irq = IFX_PCIE_INTC;
        break;
        
    case PCIE_LEGACY_INTD:
        irq_bit = PCIE_IRN_INTD;          
        irq = IFX_PCIE_INTD;
        break;
    }
    IFX_REG_SET_BIT(irq_bit, PCIE_IRNEN);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_IRNEN: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IRNEN));
    IFX_REG_SET_BIT(irq_bit, PCIE_IRNCR);
    IFX_PCIE_PRINT(PCIE_MSG_REG, "%s PCIE_IRNCR: 0x%08x\n", __func__, IFX_REG_R32(PCIE_IRNCR));
    IFX_PCIE_PRINT(PCIE_MSG_FIXUP, "%s dev %s irq %d assigned\n", __func__, pci_name(dev), irq);
    IFX_PCIE_PRINT(PCIE_MSG_FIXUP, "%s dev %s: exit\n", __func__, pci_name(dev));
    return irq;
}

/** 
 * \fn int ifx_pcie_bios_plat_dev_init(struct pci_dev *dev)
 * \brief Called to perform platform specific PCI setup 
 * 
 * \param[in] dev The Linux PCI device structure for the device to map
 * \return OK
 * \ingroup IFX_PCIE_OS
 */ 
int 
ifx_pcie_bios_plat_dev_init(struct pci_dev *dev)
{
    u16 config;
#ifdef IFX_PCIE_ERROR_INT
    u32 dconfig; 
    int pos;
#endif /* IFX_PCIE_ERROR_INT */
    
    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s enter \n", __func__);
    /* Enable reporting System errors and parity errors on all devices */ 
    /* Enable parity checking and error reporting */ 
    pci_read_config_word(dev, PCI_COMMAND, &config);
    config |= PCI_COMMAND_PARITY | PCI_COMMAND_SERR /*| PCI_COMMAND_INVALIDATE |
          PCI_COMMAND_FAST_BACK*/;
    pci_write_config_word(dev, PCI_COMMAND, config);

    if (dev->subordinate) {
        /* Set latency timers on sub bridges */
        pci_write_config_byte(dev, PCI_SEC_LATENCY_TIMER, 48); /* XXX, */
        /* More bridge error detection */
        pci_read_config_word(dev, PCI_BRIDGE_CONTROL, &config);
        config |= PCI_BRIDGE_CTL_PARITY | PCI_BRIDGE_CTL_SERR;
        pci_write_config_word(dev, PCI_BRIDGE_CONTROL, config);
    }
#ifdef IFX_PCIE_ERROR_INT
    /* Enable the PCIe normal error reporting */
    pos = pci_find_capability(dev, PCI_CAP_ID_EXP);
    if (pos) {

        /* Disable system error generation in response to error messages */
        pci_read_config_word(dev, pos + PCI_EXP_RTCTL, &config);
        config &= ~(PCI_EXP_RTCTL_SECEE | PCI_EXP_RTCTL_SENFEE | PCI_EXP_RTCTL_SEFEE);
        pci_write_config_word(dev, pos + PCI_EXP_RTCTL, config);
        
    	/* Clear PCIE Capability's Device Status */
    	pci_read_config_word(dev, pos + PCI_EXP_DEVSTA, &config);
    	pci_write_config_word(dev, pos + PCI_EXP_DEVSTA, config);
        
        /* Update Device Control */ 
        pci_read_config_word(dev, pos + PCI_EXP_DEVCTL, &config);
        /* Correctable Error Reporting */
        config |= PCI_EXP_DEVCTL_CERE;
        /* Non-Fatal Error Reporting */
        config |= PCI_EXP_DEVCTL_NFERE;
        /* Fatal Error Reporting */
        config |= PCI_EXP_DEVCTL_FERE;
        /* Unsupported Request */
        config |= PCI_EXP_DEVCTL_URRE;
        pci_write_config_word(dev, pos + PCI_EXP_DEVCTL, config);
    }

    /* Find the Advanced Error Reporting capability */
    pos = pci_find_ext_capability(dev, PCI_EXT_CAP_ID_ERR);
    if (pos) {
        /* Clear Uncorrectable Error Status */ 
        pci_read_config_dword(dev, pos + PCI_ERR_UNCOR_STATUS, &dconfig);
        pci_write_config_dword(dev, pos + PCI_ERR_UNCOR_STATUS, dconfig);
        /* Enable reporting of all uncorrectable errors */
        /* Uncorrectable Error Mask - turned on bits disable errors */
        pci_write_config_dword(dev, pos + PCI_ERR_UNCOR_MASK, 0);
        /* 
        * Leave severity at HW default. This only controls if 
        * errors are reported as uncorrectable or 
        * correctable, not if the error is reported. 
        */ 
        /* PCI_ERR_UNCOR_SEVER - Uncorrectable Error Severity */
        /* Clear Correctable Error Status */
        pci_read_config_dword(dev, pos + PCI_ERR_COR_STATUS, &dconfig);
        pci_write_config_dword(dev, pos + PCI_ERR_COR_STATUS, dconfig);
        /* Enable reporting of all correctable errors */
        /* Correctable Error Mask - turned on bits disable errors */
        pci_write_config_dword(dev, pos + PCI_ERR_COR_MASK, 0);
        /* Advanced Error Capabilities */ 
        pci_read_config_dword(dev, pos + PCI_ERR_CAP, &dconfig);
        /* ECRC Generation Enable */
        if (dconfig & PCI_ERR_CAP_ECRC_GENC) {
            dconfig |= PCI_ERR_CAP_ECRC_GENE;
        }
        /* ECRC Check Enable */
        if (dconfig & PCI_ERR_CAP_ECRC_CHKC) {
            dconfig |= PCI_ERR_CAP_ECRC_CHKE;
        }
        pci_write_config_dword(dev, pos + PCI_ERR_CAP, dconfig);
        
        /* PCI_ERR_HEADER_LOG - Header Log Register (16 bytes) */
        /* Enable Root Port's interrupt in response to error messages */
        pci_write_config_dword(dev, pos + PCI_ERR_ROOT_COMMAND,
              PCI_ERR_ROOT_CMD_COR_EN |
              PCI_ERR_ROOT_CMD_NONFATAL_EN |
              PCI_ERR_ROOT_CMD_FATAL_EN); 
        /* Clear the Root status register */
        pci_read_config_dword(dev, pos + PCI_ERR_ROOT_STATUS, &dconfig);
        pci_write_config_dword(dev, pos + PCI_ERR_ROOT_STATUS, dconfig);
    }
#endif /* IFX_PCIE_ERROR_INT */
    /* WAR, only 128 MRRS is supported, force all EPs to support this value */
    pcie_set_readrq(dev, 128);
    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s exit \n", __func__);
    return 0;
}

static INLINE void
pcie_phy_core_reset_activate(void)
{
    u32 reg;

    reg = IFX_REG_R32(IFX_RCU_RST_REQ);

    /* Reset PCIe PHY & Core, bit 22, bit 26 may be affected if write it directly  */
    reg |= 0x00400000;
    IFX_REG_W32(reg, IFX_RCU_RST_REQ);
}

static INLINE void
pcie_phy_core_reset_disactivate(void)
{
    u32 reg;

    /* Make sure one micro-second delay */
    udelay(1);
    
    /* Reset PCIe PHY & Core, bit 22 */
    reg = IFX_REG_R32(IFX_RCU_RST_REQ);
    reg &= ~0x00400000;
    IFX_REG_W32(reg, IFX_RCU_RST_REQ);
}

/** 
 * \fn static int __init ifx_pcie_bios_init(void)
 * \brief Initialize the IFX PCIe controllers
 *
 * \return -EIO    PCIe PHY link is not up
 * \return -ENOMEM Configuration/IO space failed to map
 * \return 0       OK
 * \ingroup IFX_PCIE_OS
 */ 
static int __init 
ifx_pcie_bios_init(void)
{
    int i;
    char ver_str[128] = {0};
    void __iomem *io_map_base;
    int ret, pin;
    enum _avm_hw_param param;

    ret = avm_get_hw_config(AVM_HW_CONFIG_VERSION, "gpio-wlan_offload_wasp_reset", &pin, &param);
    if(ret == 0 && pin == IFX_PCIE_GPIO_RESET){
        printk(KERN_ERR "%s: GPIO-pin 0x%04d reserved through avm_hw_config, aborting\n", __func__, pin);
        IFX_PCIE_PRINT(PCIE_MSG_INIT "%s: GPIO-pin 0x%04d reserved through avm_hw_config, aborting\n", __func__, pin);
        return -EIO;
    }

#define IFX_PCIE_PHY_LOOP_CNT  5
    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s enter \n", __func__);

    /* Enable AHB Master/ Slave */
    pcie_ahb_pmu_setup();

    pcie_rcu_endian_setup();

#ifndef CONFIG_IFX_PCIE_VR9_A11_HRST

    pcie_gpio_ep_reset_init();
#endif /* CONFIG_IFX_PCIE_VR9_A11_HRST */

    /* 
     * XXX, PCIe elastic buffer bug will cause not to be detected. One more 
     * reset PCIe PHY will solve this issue 
     */
    for (i = 0; i < IFX_PCIE_PHY_LOOP_CNT; i++) {
        /* Disable PCIe PHY Analog part for sanity check */
        PCIE_PHY_PMU_SETUP(IFX_PMU_DISABLE);

        /* PCIe PHY & Core reset enabled, low active, sw programmed */
        pcie_phy_core_reset_activate();

        /* Put PCIe EP in reset status */
        pcie_device_reset_activate();

        /* PCI PHY & Core reset disabled, high active, sw programmed */
        pcie_phy_core_reset_disactivate();

        /* Already in a quiet state, program PLL, enable PHY, check ready bit */
        pcie_phy_clock_mode_setup();
        
        /* Enable PCIe PHY and Clock */
        pcie_core_pmu_setup();
        
        /* Clear status registers */
        pcie_status_register_clear();

#ifdef CONFIG_PCI_MSI
        ifx_pcie_msi_pic_init();
#endif /* CONFIG_PCI_MSI */
        pcie_rc_cfg_reg_setup();

        /* Once link is up, break out */
        if (pcie_app_loigc_setup() == 0) {
            break;
        }
    }
    if (i >= IFX_PCIE_PHY_LOOP_CNT) {
        printk(KERN_ERR "%s link up failed!!!!!\n", __func__);
    }
    /* NB, don't increase ACK/NACK timer timeout value, which will cause a lot of COR errors */
    pcie_replay_time_update();
#ifdef IFX_PCIE_DBG
    pcie_post_dump();
    pcie_status_registers_dump();
#endif /* IFX_PCIE_DBG */
    ifx_pcie_cfg_base = ioremap_nocache(PCIE_CFG_PHY_BASE, PCIE_CFG_SIZE);
    if (ifx_pcie_cfg_base == NULL) {
        IFX_PCIE_PRINT(PCIE_MSG_ERR, "%s configuration space ioremap failed\n", __func__);
        return -ENOMEM;
    }

    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s: ifx_pcie_cfg_base 0x%p\n", __func__, ifx_pcie_cfg_base);

    /* Otherwise, warning will pop up */
    io_map_base = ioremap(PCIE_IO_PHY_BASE, PCIE_IO_SIZE);
    if (io_map_base == NULL) {
        iounmap(ifx_pcie_cfg_base);
        IFX_PCIE_PRINT(PCIE_MSG_ERR, "%s io space ioremap failed\n", __func__);
        return -ENOMEM;
    }
    ifx_pcie_controller.io_map_base = (unsigned long)io_map_base;

    /* XXX, clear error status */
    register_pci_controller(&ifx_pcie_controller);

    IFX_PCIE_PRINT(PCIE_MSG_INIT, "%s: mem_resource 0x%p, io_resource 0x%p\n", 
                      __func__, &ifx_pcie_controller.mem_resource, &ifx_pcie_controller.io_resource);

#ifdef IFX_PCIE_ERROR_INT
    pcie_rc_core_int_init();
#endif /* IFX_PCIE_ERROR_INT */

    pcie_rc_ahb_bus_error_int_init();
#ifdef CONFIG_IFX_PMCU
    ifx_pcie_pmcu_init();
#endif /* CONFIG_IFX_PMCU */

    ifx_drv_ver(ver_str, "PCIe Root Complex", IFX_PCIE_VER_MAJOR, IFX_PCIE_VER_MID, IFX_PCIE_VER_MINOR);
    printk(KERN_INFO "%s", ver_str);
    return 0;
#undef IFX_PCIE_PHY_LOOP_CNT
}
arch_initcall(ifx_pcie_bios_init);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Chuanhua.Lei@infineon.com");
MODULE_SUPPORTED_DEVICE("Infineon builtin PCIe RC module");
MODULE_DESCRIPTION("Infineon builtin PCIe RC driver");

