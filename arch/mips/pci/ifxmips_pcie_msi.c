/******************************************************************************
**
** FILE NAME    : ifxmips_pcie_msi.c
** PROJECT      : IFX UEIP for VRX200
** MODULES      : PCI MSI sub module
**
** DATE         : 02 Mar 2009
** AUTHOR       : Lei Chuanhua
** DESCRIPTION  : PCIe MSI Driver
** COPYRIGHT    :       Copyright (c) 2009
**                      Infineon Technologies AG
**                      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
** HISTORY
** $Date        $Author         $Comment
** 02 Mar,2009  Lei Chuanhua    Initial version
*******************************************************************************/
/*!
 \defgroup IFX_PCIE_MSI MSI OS APIs
 \ingroup IFX_PCIE
 \brief PCIe bus driver OS interface functions
*/

/*!
 \file ifxmips_pcie_msi.c
 \ingroup IFX_PCIE  
 \brief PCIe MSI OS interface file
*/

#ifndef AUTOCONF_INCLUDED
#include <linux/config.h>
#endif /* AUTOCONF_INCLUDED */
#include <linux/init.h>
#include <linux/sched.h>
#include <linux/slab.h>
#include <linux/interrupt.h>
#include <linux/kernel_stat.h>
#include <linux/pci.h>
#include <linux/msi.h>
#include <linux/module.h>
#include <asm/bootinfo.h>
#include <asm/irq.h>
#include <asm/traps.h>

#include <ifx_types.h>
#include <ifx_regs.h>
#include <common_routines.h>
#include <irq.h>

#include "ifxmips_pcie_reg.h"
#include "ifxmips_pcie.h"

#define IFX_MSI_IRQ_NUM    16

enum {
    IFX_PCIE_MSI_IDX0 = 0,
    IFX_PCIE_MSI_IDX1,
    IFX_PCIE_MSI_IDX2,
    IFX_PCIE_MSI_IDX3,
};

typedef struct ifx_msi_irq {
    int irq;
    int idx;
}IFX_MSI_IRQ_T;

/* 
 * Each bit in msi_free_irq_bitmask represents a MSI interrupt that is 
 * in use. 
 */ 
static u16 msi_free_irq_bitmask; 
 
/* 
 * Each bit in msi_multiple_irq_bitmask tells that the device using 
 * this bit in msi_free_irq_bitmask is also using the next bit. This 
 * is used so we can disable all of the MSI interrupts when a device 
 * uses multiple. 
 */ 
static u16 msi_multiple_irq_bitmask; 
 
/* 
 * This lock controls updates to msi_free_irq_bitmask and 
 * msi_multiple_irq_bitmask. 
 */ 
static DEFINE_SPINLOCK(msi_free_irq_bitmask_lock); 

static volatile struct ifx_msi_pic *ifx_msi_pic_p = (volatile struct ifx_msi_pic *)IFX_MSI_PIC_REG_BASE;

extern void plat_set_irq_affinity(unsigned int irq, cpumask_t);
extern void bsp_enable_irq(u32 irq);
extern void bsp_ack_irq(u32 irq);
extern int bsp_retrigger_irq(u32 irq);

static IFX_MSI_IRQ_T msi_irq[IFX_MSI_IRQ_NUM] = {    
    {IFX_PCIE_MSI_IR0, IFX_PCIE_MSI_IDX0}, {IFX_PCIE_MSI_IR1, IFX_PCIE_MSI_IDX1}, 
    {IFX_PCIE_MSI_IR2, IFX_PCIE_MSI_IDX2}, {IFX_PCIE_MSI_IR3, IFX_PCIE_MSI_IDX3},
    {IFX_PCIE_MSI_IR0, IFX_PCIE_MSI_IDX0}, {IFX_PCIE_MSI_IR1, IFX_PCIE_MSI_IDX1}, 
    {IFX_PCIE_MSI_IR2, IFX_PCIE_MSI_IDX2}, {IFX_PCIE_MSI_IR3, IFX_PCIE_MSI_IDX3},
    {IFX_PCIE_MSI_IR0, IFX_PCIE_MSI_IDX0}, {IFX_PCIE_MSI_IR1, IFX_PCIE_MSI_IDX1}, 
    {IFX_PCIE_MSI_IR2, IFX_PCIE_MSI_IDX2}, {IFX_PCIE_MSI_IR3, IFX_PCIE_MSI_IDX3},
    {IFX_PCIE_MSI_IR0, IFX_PCIE_MSI_IDX0}, {IFX_PCIE_MSI_IR1, IFX_PCIE_MSI_IDX1}, 
    {IFX_PCIE_MSI_IR2, IFX_PCIE_MSI_IDX2}, {IFX_PCIE_MSI_IR3, IFX_PCIE_MSI_IDX3},
};

/* XXX, Reference Counter for four irq lines */
static inline void 
ifx_pcie_msi_enable_irq(u32 irq)
{   
    int i;
    
    BUG_ON(irq > INT_NUM_IM4_IRL31);
    bsp_enable_irq(irq);    
    for (i = 0; i < IFX_MSI_IRQ_NUM; i++) {    
        if (msi_irq[i].irq == irq)  {       
            ifx_msi_pic_p->pic_table[i] &= ~IFX_MSI_PCI_INT_DISABLE;  
            break;
        }
    }
}

static inline unsigned int 
ifx_pcie_msi_startup_irq(u32 irq)
{  
    BUG_ON(irq > INT_NUM_IM4_IRL31);    
    ifx_pcie_msi_enable_irq(irq);    
    return 1;
}

static inline void 
ifx_pcie_msi_mask_irq(u32 irq)
{
    int i;
    
    BUG_ON(irq > INT_NUM_IM4_IRL31);
    bsp_disable_irq(irq);
    for (i = 0; i < IFX_MSI_IRQ_NUM; i++) {
        if (msi_irq[i].irq == irq) {
            ifx_msi_pic_p->pic_table[i] |= IFX_MSI_PCI_INT_DISABLE;
            break;
        }
    }
}

static inline void 
ifx_pcie_msi_mask_and_ack_irq(u32 irq)
{
    ifx_pcie_msi_mask_irq(irq);
    bsp_ack_irq(irq);
}

static inline void 
ifx_pcie_msi_end_irq(u32 irq)
{
    BUG_ON(irq > INT_NUM_IM4_IRL31);
    if (!(irq_desc[irq].status & (IRQ_DISABLED|IRQ_INPROGRESS))) {
        ifx_pcie_msi_enable_irq(irq);
    }
}

static struct irq_chip ifx_pcie_msi_irq_type = {       
    .name           = "PCIe_MSI",        
    .startup        = ifx_pcie_msi_startup_irq,       
    .shutdown       = ifx_pcie_msi_mask_irq,        
    .enable         = ifx_pcie_msi_enable_irq,       
    .disable        = ifx_pcie_msi_mask_irq,        
    .ack            = bsp_ack_irq,       
    .mask           = ifx_pcie_msi_mask_irq,      
    .mask_ack       = ifx_pcie_msi_mask_and_ack_irq,       
    .unmask         = ifx_pcie_msi_enable_irq,       
    .eoi            = ifx_pcie_msi_enable_irq,        
    .end            = ifx_pcie_msi_end_irq,       
    .retrigger      = bsp_retrigger_irq,
#ifdef CONFIG_MIPS_MT_SMTC_IRQAFF        
    .set_affinity   = plat_set_irq_affinity,
#endif /* CONFIG_MIPS_MT_SMTC_IRQAFF */
};

/** 
 * \fn int arch_setup_msi_irq(struct pci_dev *pdev, struct msi_desc *desc)
 * \brief Called when a driver request MSI interrupts instead of the 
 * legacy INT A-D. This routine will allocate multiple interrupts 
 * for MSI devices that support them. A device can override this by 
 * programming the MSI control bits [6:4] before calling 
 * pci_enable_msi(). 
 * 
 * \param[in] pdev   Device requesting MSI interrupts 
 * \param[in] desc   MSI descriptor 
 * 
 * \return   -EINVAL Invalid pcie root port or invalid msi bit
 * \return    0        OK
 * \ingroup IFX_PCIE_MSI
 */
int 
arch_setup_msi_irq(struct pci_dev *pdev, struct msi_desc *desc)
{
    int  irq, pos;
    u16  control;
    int  irq_idx;
    int  irq_step;
    int configured_private_bits; 
    int request_private_bits;     
    struct msi_msg msg;
    u16 search_mask;

    IFX_PCIE_PRINT(PCIE_MSG_MSI, "%s %s enter\n", __func__, pci_name(pdev));

    /* XXX, skip RC MSI itself */
    if (pdev->pcie_type == PCI_EXP_TYPE_ROOT_PORT) {
        IFX_PCIE_PRINT(PCIE_MSG_MSI, "%s RC itself doesn't use MSI interrupt\n", __func__);
        return -EINVAL;
    }
    
    /* 
     * Read the MSI config to figure out how many IRQs this device 
     * wants.  Most devices only want 1, which will give 
     * configured_private_bits and request_private_bits equal 0. 
     */ 
    pci_read_config_word(pdev, desc->msi_attrib.pos + PCI_MSI_FLAGS,  &control); 

    /* 
     * If the number of private bits has been configured then use 
     * that value instead of the requested number. This gives the 
     * driver the chance to override the number of interrupts 
     * before calling pci_enable_msi(). 
     */ 
    configured_private_bits = (control & PCI_MSI_FLAGS_QSIZE) >> 4; 
    if (configured_private_bits == 0) { 
        /* Nothing is configured, so use the hardware requested size */ 
        request_private_bits = (control & PCI_MSI_FLAGS_QMASK) >> 1; 
    } 
    else { 
        /* 
         * Use the number of configured bits, assuming the 
         * driver wanted to override the hardware request 
         * value. 
         */ 
        request_private_bits = configured_private_bits; 
    } 

    /* 
     * The PCI 2.3 spec mandates that there are at most 32 
     * interrupts. If this device asks for more, only give it one. 
     */ 
    if (request_private_bits > 5) {
        request_private_bits = 0; 
    }
again:
    /* 
     * The IRQs have to be aligned on a power of two based on the 
     * number being requested. 
     */ 
    irq_step = (1 << request_private_bits); 

    /* Mask with one bit for each IRQ */ 
    search_mask = (1 << irq_step) - 1; 

    /* 
     * We're going to search msi_free_irq_bitmask_lock for zero 
     * bits. This represents an MSI interrupt number that isn't in 
     * use. 
     */ 
    spin_lock(&msi_free_irq_bitmask_lock); 
    for (pos = 0; pos < IFX_MSI_IRQ_NUM; pos += irq_step) { 
        if ((msi_free_irq_bitmask & (search_mask << pos)) == 0) { 
            msi_free_irq_bitmask |= search_mask << pos; 
            msi_multiple_irq_bitmask |= (search_mask >> 1) << pos; 
            break; 
        } 
    } 
    spin_unlock(&msi_free_irq_bitmask_lock); 

    /* Make sure the search for available interrupts didn't fail */ 
    if (pos >= IFX_MSI_IRQ_NUM) { 
        if (request_private_bits) { 
            IFX_PCIE_PRINT(PCIE_MSG_MSI, "%s: Unable to find %d free " 
                  "interrupts, trying just one", __func__, 1 << request_private_bits); 
            request_private_bits = 0; 
            goto again; 
        }
        else {
            printk(KERN_ERR "%s: Unable to find a free MSI interrupt\n", __func__);
            return -EINVAL;
        }
    } 
    irq = msi_irq[pos].irq;
    irq_idx = msi_irq[pos].idx;

    IFX_PCIE_PRINT(PCIE_MSG_MSI, "pos %d, irq %d irq_idx %d\n", pos, irq, irq_idx);

    /* XXX, shared interrupts, reference counter? */
    dynamic_irq_init(irq);
    
    /* 
     * Initialize MSI. This has to match the memory-write endianess from the device 
     * Address bits [23:12]
     */
    ifx_msi_pic_p->pic_table[pos] = SM(irq_idx, IFX_MSI_PIC_INT_LINE) | 
                    SM((PCIE_MSI_PHY_BASE >> 12), IFX_MSI_PIC_MSG_ADDR) |
                    SM((1 << pos), IFX_MSI_PIC_MSG_DATA);
#ifdef CONFIG_IFX_PCIE_HW_SWAP
    ifx_msi_pic_p->pic_endian = IFX_MSI_PIC_LITTLE_ENDIAN; 
#else
    ifx_msi_pic_p->pic_endian = IFX_MSI_PIC_BIG_ENDIAN;
#endif /* CONFIG_IFX_PCIE_HW_SWAP */
    IFX_PCIE_PRINT(PCIE_MSG_MSI, "pic_table[%d]: 0x%08x\n", pos, ifx_msi_pic_p->pic_table[pos]);

    /* Update the number of IRQs the device has available to it */ 
    control &= ~PCI_MSI_FLAGS_QSIZE; 
    control |= (request_private_bits << 4); 
    pci_write_config_word(pdev, desc->msi_attrib.pos + PCI_MSI_FLAGS, control); 

    set_irq_msi(irq, desc);
    msg.address_hi = 0x0;
    msg.address_lo = PCIE_MSI_PHY_BASE;
    msg.data = SM((1 << pos), IFX_MSI_PIC_MSG_DATA);
    IFX_PCIE_PRINT(PCIE_MSG_MSI, "msi_data: pos %d 0x%08x\n", pos, msg.data);

    write_msi_msg(irq, &msg);
    set_irq_chip_and_handler(irq, &ifx_pcie_msi_irq_type, handle_edge_irq);
    IFX_PCIE_PRINT(PCIE_MSG_MSI, "%s exit\n", __func__);
    return 0;
}

/** 
 * \fn void arch_teardown_msi_irq(unsigned int irq)
 * \brief Called when a device no longer needs its MSI interrupts. All 
 * MSI interrupts for the device are freed. 
 * 
 * \param irq   The devices first irq number. There may be multple in sequence.
 * \return none
 * \ingroup IFX_PCIE_MSI
 */ 
void 
arch_teardown_msi_irq(unsigned int irq)
{
    int pos;
    int number_irqs; 
    u16 bitmask;
    
    IFX_PCIE_PRINT(PCIE_MSG_MSI, "%s enter\n", __func__);

    BUG_ON(irq > INT_NUM_IM4_IRL31);
    
    if (unlikely((irq != IFX_PCIE_MSI_IR0 ) && (irq != IFX_PCIE_MSI_IR1) &&
        (irq != IFX_PCIE_MSI_IR2 ) && (irq != IFX_PCIE_MSI_IR3))) {
        printk(KERN_ERR "%s: Attempted to teardown illegal " 
            "MSI interrupt (%d)\n", __func__, irq); 
        return;
    }

    /* Shift the mask to the correct bit location, not always correct 
     * Probally, the first match will be chosen.
     */
    for (pos = 0; pos < IFX_MSI_IRQ_NUM; pos++) {
        if ((msi_irq[pos].irq == irq) && (msi_free_irq_bitmask & ( 1 << pos))) {
            break;
        }
    }
    if (pos >= IFX_MSI_IRQ_NUM) {
        printk(KERN_ERR "%s: Unable to find a matched MSI interrupt\n", __func__); 
        return;
    }
    
    /* 
     * Count the number of IRQs we need to free by looking at the 
     * msi_multiple_irq_bitmask. Each bit set means that the next 
     * IRQ is also owned by this device. 
     */ 
    number_irqs = 0; 
    while (((pos + number_irqs) < IFX_MSI_IRQ_NUM) && 
        (msi_multiple_irq_bitmask & (1 << (pos + number_irqs)))) {
        number_irqs++; 
    }
    //number_irqs++;
    
    /* Mask with one bit for each IRQ */ 
    bitmask = (1 << number_irqs) - 1; 
    
    bitmask <<= pos; 
    if ((msi_free_irq_bitmask & bitmask) != bitmask) {
        printk(KERN_ERR "%s: Attempted to teardown MSI " 
             "interrupt (%d) not in use\n", __func__, irq); 
        return;
    }
    /* Checks are done, update the in use bitmask */ 
    spin_lock(&msi_free_irq_bitmask_lock); 
    msi_free_irq_bitmask &= ~bitmask; 
    msi_multiple_irq_bitmask &= ~bitmask; 
    spin_unlock(&msi_free_irq_bitmask_lock);
    /* XXX, shared interrupts */ 
    dynamic_irq_cleanup(irq);    
    IFX_PCIE_PRINT(PCIE_MSG_MSI, "%s exit\n", __func__);
}

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Chuanhua.Lei@infineon.com");
MODULE_SUPPORTED_DEVICE("Infineon PCIe IP builtin MSI PIC module");
MODULE_DESCRIPTION("Infineon PCIe IP builtin MSI PIC driver");

