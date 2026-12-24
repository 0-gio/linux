/*
 * Realtek Semiconductor Corp.
 *
 * bsp/irq-ictl.c
 *   DesignWare ICTL initialization and handlers
 *
 * This file is to part of BSP irq handlers, and will
 * be included by bsp/irq.c if CONFIG_IRQ_ICTL is set.
 *
 * Copyright (C) 2006-2015 Tony Wu (tonywu@realtek.com)
 */

#include <linux/irq.h>
#include <linux/irqchip.h>
#include <linux/irqdomain.h>
#include <linux/of_irq.h>
#include <linux/of_address.h>
#define DEBUG 0
#define RTL8686_ICTL_BASE	0
#define RTL8686_ICTL_NUM	64

#define IRR_REDIRCT_IP2			0x2
#define IRRX_0_SETTING    ((IRR_REDIRCT_IP2 << 28) | \
					(IRR_REDIRCT_IP2 << 24) | \
					(IRR_REDIRCT_IP2 << 20) | \
					(IRR_REDIRCT_IP2 << 16) | \
					(IRR_REDIRCT_IP2 << 12) | \
					(IRR_REDIRCT_IP2 << 8) | \
					(IRR_REDIRCT_IP2 << 4) | \
					(IRR_REDIRCT_IP2<< 0) \
					)

enum ictl_regs_enum {
	ICTL_REG_GIMR0_0 =0,
	ICTL_REG_GIMR1_0,
	ICTL_REG_GISR0_0,
	ICTL_REG_GISR1_0,
	ICTL_REG_IRR0_0,
	ICTL_REG_IRR1_0,
	ICTL_REG_IRR2_0,
	ICTL_REG_IRR3_0,
	ICTL_REG_IRR4_0,
	ICTL_REG_IRR5_0,
	ICTL_REG_IRR6_0,
};

static void __iomem *ictl_membase;

static inline u32 read_ictl_reg(unsigned reg)
{
	return __raw_readl(ictl_membase + 4*reg);
}

static inline void write_ictl_reg(u32 val, unsigned reg)
{
	__raw_writel(val, ictl_membase + 4*reg);
}

static inline void set_ictl_reg(u32 val, unsigned reg)
{
	u32 ori = read_ictl_reg(reg);
	u32 new = (ori | val);

	__raw_writel(new, ictl_membase + 4*reg);
}

static inline void clear_ictl_reg(u32 val, unsigned reg)
{
	u32 ori = read_ictl_reg(reg);
	u32 new = (ori & ~val);

	__raw_writel(new, ictl_membase + 4*reg);
}

static void ictl_irq_mask(struct irq_data *d)
{
	if(d->hwirq < 32){ 
		clear_ictl_reg(BIT(d->hwirq), ICTL_REG_GIMR0_0);
	}else{
		clear_ictl_reg(BIT(d->hwirq - 32), ICTL_REG_GIMR1_0);
	}
}

static void ictl_irq_unmask(struct irq_data *d)
{
	if(d->hwirq < 32){ 
		set_ictl_reg(BIT(d->hwirq), ICTL_REG_GIMR0_0);
	}else{
		set_ictl_reg(BIT(d->hwirq - 32), ICTL_REG_GIMR1_0);
	}
}

static struct irq_chip ictl_irq_controller = {
	.name = "RTL8686_ICTL",
	.irq_mask_ack = ictl_irq_mask,
	.irq_mask = ictl_irq_mask,
	.irq_unmask = ictl_irq_unmask,
};
#ifdef INTERRUPT_PARENT_SUPPORT /* cpuintc: interrupt-controller */
static void ictl_irq_handler(struct irq_desc *desc)
{
	u64 pending1, pending0;
	u64 pending;
	pending1 = read_ictl_reg(ICTL_REG_GISR1_0) & read_ictl_reg(ICTL_REG_GIMR1_0);
	pending0 = read_ictl_reg(ICTL_REG_GISR0_0) & read_ictl_reg(ICTL_REG_GIMR0_0);
	
	pending = (pending1 << 32) | pending0;

	if (pending) {
		struct irq_domain *domain = irq_desc_get_handler_data(desc);
		generic_handle_irq(irq_find_mapping(domain, __ffs(pending)));
	} else {
		spurious_interrupt();
	}
}
#endif
static int ictl_intc_map(struct irq_domain *d, unsigned int irq, irq_hw_number_t hw)
{
	irq_set_chip_and_handler(irq, &ictl_irq_controller, handle_level_irq);

	return 0;
}

static const struct irq_domain_ops irq_domain_ops = {
	.xlate = irq_domain_xlate_onecell,
	.map = ictl_intc_map,
};

static void __init __rtk_ictl_init(struct device_node *node,
				  unsigned int cpu_vec)
{
	struct irq_domain *domain;
	int irq;

	irq = cpu_vec;

	/* disable ICTL  */
	write_ictl_reg( 1<<12 , ICTL_REG_GIMR0_0); //PERIPHERAL_IE default enabled
	write_ictl_reg(0, ICTL_REG_GIMR1_0);

	/* IRR 0~6 to IP2 of CPU */
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR0_0);
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR1_0);
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR2_0);
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR3_0);
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR4_0);
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR5_0);
	write_ictl_reg(IRRX_0_SETTING, ICTL_REG_IRR6_0);

#if DEBUG
	printk("[%s %d]ICTL_REG_GIMR0_0 : 0x%x\n", __func__, __LINE__, read_ictl_reg(ICTL_REG_GIMR0_0));
	printk("[%s %d]ICTL_REG_IRR0_0  : 0x%x\n", __func__, __LINE__, read_ictl_reg(ICTL_REG_IRR0_0));
#endif


	domain = irq_domain_add_legacy(node, RTL8686_ICTL_NUM, RTL8686_ICTL_BASE, 0,
				       &irq_domain_ops, NULL);

	if (!domain)
		panic("Failed to add irqdomain");
#ifdef INTERRUPT_PARENT_SUPPORT /* cpuintc: interrupt-controller */
	/* cpuintr -> itcl -> device */
	irq_set_chained_handler_and_data(irq, ictl_irq_handler, domain);
#endif
}

void __init dw_ictl_init(unsigned long ictl_base_addr,
			 unsigned int cpu_vec)
{
	ictl_membase = (void __iomem *)ictl_base_addr;
	__rtk_ictl_init(NULL, cpu_vec);
}

static int __init rtk_ictl_of_init(struct device_node *node,
				  struct device_node *parent)
{
	struct resource res;
	unsigned int cpu_vec;

	cpu_vec = irq_of_parse_and_map(node, 0);

	if (of_address_to_resource(node, 0, &res))
		panic("Failed to get ictl memory range");

	if (!request_mem_region(res.start, resource_size(&res), res.name))
		pr_err("Failed to request ictl memory");

	ictl_membase = ioremap(res.start,
			       resource_size(&res));
	if (!ictl_membase)
		panic("Failed to remap ictl memory");

	__rtk_ictl_init(node, cpu_vec);
	return 0;
}

IRQCHIP_DECLARE(dw_ictl, "rtk,rtl8686-ictl", rtk_ictl_of_init);
