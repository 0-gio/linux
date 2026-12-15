/*
 * Copyright (c) 2014-2015, The Linux Foundation. All rights reserved.
 * Copyright 2015 Linaro Limited.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/clk.h>
#include <linux/delay.h>
#include <linux/gpio.h>
#include <linux/interrupt.h>
#include <linux/io.h>
#include <linux/iopoll.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/of_device.h>
#include <linux/of_gpio.h>
#include <linux/pci.h>
#include <linux/platform_device.h>
#include <linux/phy/phy.h>
#include <linux/reboot.h>
#include <linux/regulator/consumer.h>
#include <linux/reset.h>
#include <linux/slab.h>
#include <linux/types.h>
#include <linux/qcom-pcie.h>
#include <linux/reboot.h>
#include <soc/qcom/socinfo.h>
#include <uapi/linux/psci.h>

#include "pcie-designware.h"

#define PCIE20_PARF_SYS_CTRL			0x00
#define ECAM_BLOCKER_EN_RANGE2			BIT(30)
#define MAC_PHY_POWERDOWN_IN_P2_D_MUX_EN	BIT(29)
#define ECAM_REMOVE_OFFSET_EN			BIT(27)
#define ECAM_BLOCKER_EN				BIT(26)
#define MST_WAKEUP_EN				BIT(13)
#define SLV_WAKEUP_EN				BIT(12)
#define MSTR_ACLK_CGC_DIS			BIT(10)
#define SLV_ACLK_CGC_DIS			BIT(9)
#define CORE_CLK_CGC_DIS			BIT(6)
#define AUX_PWR_DET				BIT(4)
#define CORE_CLK_2AUX_CLK_MUX_DIS		BIT(3)
#define L23_CLK_RMV_DIS				BIT(2)
#define L1_CLK_RMV_DIS				BIT(1)

#define PCIE20_PARF_Q2A_FLUSH			0x1AC

#define PCIE20_PARF_LTSSM			0x1B0
#define LTSSM_EN				(1 << 8)

#define PCIE20_PARF_PHY_CTRL			0x40
#define PHY_CTRL_PHY_TX0_TERM_OFFSET_MASK	(0x1f << 16)
#define PHY_CTRL_PHY_TX0_TERM_OFFSET(x)		(x << 16)

#define PCIE20_PARF_PHY_REFCLK			0x4C
#define REF_SSP_EN				BIT(16)
#define REF_USE_PAD				BIT(12)

#define PCIE20_PARF_DBI_BASE_ADDR		0x168
#define PCIE20_PARF_SLV_ADDR_SPACE_SIZE		0x16c
#define PCIE20_PARF_AXI_MSTR_WR_ADDR_HALT	0x178

#define PARF_MHI_CLOCK_RESET_CTRL		0x174
#define BYPASS					BIT(4)
#define MSTR_AXI_CLK_EN				BIT(1)
#define AHB_CLK_EN				BIT(0)

#define PARF_BLOCK_SLV_AXI_WR_BASE		0x360
#define PARF_BLOCK_SLV_AXI_WR_LIMIT		0x368
#define PARF_BLOCK_SLV_AXI_RD_BASE		0x370
#define PARF_BLOCK_SLV_AXI_RD_LIMIT 		0x378
#define PARF_ECAM_BASE				0x380
#define PARF_ECAM_OFFSET_REMOVAL_BASE		0x388
#define PARF_ECAM_OFFSET_REMOVAL_LIMIT		0x390
#define PARF_BLOCK_SLV_AXI_WR_BASE_2		0x398
#define PARF_BLOCK_SLV_AXI_WR_LIMIT_2		0x3A0
#define PARF_BLOCK_SLV_AXI_RD_BASE_2		0x3A8
#define PARF_BLOCK_SLV_AXI_RD_LIMIT_2		0x3B0
#define PARF_BDF_TO_SID_TABLE                   0x2000

#define PCIE_PARF_DEVICE_TYPE			0x1000
#define DEVICE_TYPE_RC				0x4

#define PCIE20_ELBI_SYS_CTRL			0x04
#define PCIE20_ELBI_SYS_CTRL_LT_ENABLE		BIT(0)
#define PCIE20_ELBI_SYS_STTS			0x08
#define XMLH_LINK_UP				0x400

#define PCIE20_CAP				0x70
#define PCIE20_CAP_LINKCTRLSTATUS		(PCIE20_CAP + 0x10)

#define PCIE20_AXI_MSTR_RESP_COMP_CTRL0		0x818
#define PCIE20_AXI_MSTR_RESP_COMP_CTRL1		0x81c

#define PCIE20_PLR_IATU_VIEWPORT		0x900
#define PCIE20_PLR_IATU_REGION_OUTBOUND		(0x0 << 31)
#define PCIE20_PLR_IATU_REGION_INDEX(x)		(x << 0)

#define PCIE20_PLR_IATU_CTRL1			0x904
#define PCIE20_PLR_IATU_TYPE_CFG0		(0x4 << 0)
#define PCIE20_PLR_IATU_TYPE_MEM		(0x0 << 0)

#define PCIE20_PLR_IATU_CTRL2			0x908
#define PCIE20_PLR_IATU_ENABLE			BIT(31)

#define PCIE20_PLR_IATU_LBAR			0x90C
#define PCIE20_PLR_IATU_UBAR			0x910
#define PCIE20_PLR_IATU_LAR			0x914
#define PCIE20_PLR_IATU_LTAR			0x918
#define PCIE20_PLR_IATU_UTAR			0x91c

#define MSM_PCIE_DEV_CFG_ADDR		0x01000000
#define PCIE20_CAP_LINK_CAPABILITIES		(PCIE20_CAP + 0xC)
#define PCIE20_CAP_LINK_1			(PCIE20_CAP + 0x14)
#define PCIE_CAP_LINK1_VAL			0x2fd7f


#define PCIE20_COMMAND_STATUS			0x04
#define CMD_BME_VAL				0x4
#define BUS_MASTER_EN				0x7

#define PCIE20_DEVICE_CONTROL2_STATUS2		0x98
#define PCIE_CAP_CPL_TIMEOUT_DISABLE		0x10

#define PCIE30_GEN3_RELATED_OFF			0x890
#define GEN3_EQUALIZATION_DISABLE		BIT(16)
#define RXEQ_RGRDLESS_RXTS			BIT(13)
#define GEN3_ZRXDC_NONCOMPL			BIT(0)

#define PCIE20_MISC_CONTROL_1_REG		0x8BC
#define DBI_RO_WR_EN				1

#define PERST_DELAY_US				1000
/* PARF registers */
#define PCIE20_PARF_PCS_DEEMPH			0x34
#define PCS_DEEMPH_TX_DEEMPH_GEN1(x)		(x << 16)
#define PCS_DEEMPH_TX_DEEMPH_GEN2_3_5DB(x)	(x << 8)
#define PCS_DEEMPH_TX_DEEMPH_GEN2_6DB(x)	(x << 0)

#define PCIE20_PARF_PCS_SWING			0x38
#define PCS_SWING_TX_SWING_FULL(x)		(x << 8)
#define PCS_SWING_TX_SWING_LOW(x)		(x << 0)

#define PCIE20_PARF_CONFIG_BITS			0x50
#define PHY_RX0_EQ(x)				(x << 24)

#define PCIE20_LNK_CONTROL2_LINK_STATUS2        0xA0
#define PCIE_CAP_CURR_DEEMPHASIS		BIT(16)
#define SPEED_GEN1				0x1
#define SPEED_GEN2				0x2
#define SPEED_GEN3				0x3
#define PCIE_CAP_TARGET_LINK_SPEED_MASK		__mask(3, 0)

#define __set(v, a, b)	(((v) << (b)) & GENMASK(a, b))
#define __mask(a, b)	(((1 << ((a) + 1)) - 1) & ~((1 << (b)) - 1))
#define PCIE20_DEV_CAS			0x78
#define PCIE20_MRRS_MASK		__mask(14, 12)
#define PCIE20_MRRS(x)			__set(x, 14, 12)
#define PCIE20_MPS_MASK			__mask(7, 5)
#define PCIE20_MPS(x)			__set(x, 7, 5)

#define AXI_CLK_RATE		200000000
#define RCHNG_CLK_RATE		100000000

#define PCIE20_v3_PARF_SLV_ADDR_SPACE_SIZE	0x358
#define SLV_ADDR_SPACE_SZ                       0x10000000

#define PCIE_V2_PARF_SIZE	0x2000

#define PCIE20_INT_ALL_STATUS		0x224
#define PCIE20_INT_ALL_CLEAR		0x228
#define PCIE20_INT_ALL_CFG_STATUS		0x230
#define PCIE20_INT_ALL_MASK		0x22c
#define PCIE_LINK_UP			0x2000
#define PCIE_LINK_DOWN			0x2

#define PCIE_ATU_CR1_OUTBOUND_6_GEN3			0xC00
#define PCIE_ATU_CR2_OUTBOUND_6_GEN3			0xC04
#define PCIE_ATU_LOWER_BASE_OUTBOUND_6_GEN3		0xC08
#define PCIE_ATU_UPPER_BASE_OUTBOUND_6_GEN3		0xC0C
#define PCIE_ATU_LIMIT_OUTBOUND_6_GEN3			0xC10
#define PCIE_ATU_LOWER_TARGET_OUTBOUND_6_GEN3		0xC14
#define PCIE_ATU_UPPER_TARGET_OUTBOUND_6_GEN3		0xC18

#define PCIE_ATU_CR1_OUTBOUND_7_GEN3			0xE00
#define PCIE_ATU_CR2_OUTBOUND_7_GEN3			0xE04
#define PCIE_ATU_LOWER_BASE_OUTBOUND_7_GEN3		0xE08
#define PCIE_ATU_UPPER_BASE_OUTBOUND_7_GEN3		0xE0C
#define PCIE_ATU_LIMIT_OUTBOUND_7_GEN3			0xE10
#define PCIE_ATU_LOWER_TARGET_OUTBOUND_7_GEN3		0xE14
#define PCIE_ATU_UPPER_TARGET_OUTBOUND_7_GEN3		0xE18

#define PCIE_ASPM_MASK	0x3
#define PCIE_ASPM_POS	10

#define WINDOW_SELECT                  0x4003F03C
#define WINDOW_ENABLE_BIT              0x40000000
#define WINDOW_REG_ADDRESS             0x310c
#define WINDOW_VALUE_MASK              GENMASK(24, 19)
#define WINDOW_START                   0x80000
#define WINDOW_RANGE_MASK              GENMASK(18, 0)

#define PCIE_PCS_LANE1_RXEQ_DONE_CONFIG2 0x1E0ED1C

#define PCIE_LANE_OVERRIDE_REG         0x1E0ED28
#define PCIE_LANE_DISABLE_REG          0x1E0ED24
#define PCIE_PINE_RESET_DECOUPLE_REG   0x1F80000
#define PCIE_PINE_JTAG_ID              0x1E22B3C
#define PCIE_PINE_JTAG_ID2             0x1E20480 
#define PCIE_PINE_OTP_OVERRIDE		0x1E2003C
#define PCIE_PINE_OVERRIDE_MASK		0x8

#define PCIE_LANE_OVERRIDE_VAL         0x1
#define PCIE_LANE_DISABLE_VAL          0x1
#define PCIE_PINE_RESET_DECOUPLE_VAL   0x20197

/* Minimum sequence registers */
#define PCIE_PARF_BDF_TO_SID_LOCK	(pcie->parf + 0x2800)

#define PCIE_PARF_BLOCK_SLV_AXI_WR_BASE				(pcie->parf + 0x360)
#define PCIE_PARF_BLOCK_SLV_AXI_WR_LIMIT			(pcie->parf + 0x368)
#define PCIE_PARF_BLOCK_SLV_AXI_RD_LIMIT			(pcie->parf + 0x378)
#define PCIE_PARF_BLOCK_SLV_AXI_RD_BASE				(pcie->parf + 0x370)
#define PCIE_PARF_ECAM_BASE					(pcie->parf + 0x380)
#define PCIE_PARF_ECAM_OFFSET_REMOVAL_BASE			(pcie->parf + 0x388)
#define PCIE_PARF_ECAM_OFFSET_REMOVAL_LIMIT			(pcie->parf + 0x390)
#define PCIE_PARF_SYS_CTRL					(pcie->parf + 0)

#define PCIE_ATU_VIEWPORT               0x900
#define PCIE_ATU_REGION_INBOUND         (0x1 << 31)
#define PCIE_ATU_REGION_OUTBOUND        (0x0 << 31)
#define PCIE_ATU_REGION_INDEX1          (0x1 << 0)
#define PCIE_ATU_REGION_INDEX0          (0x0 << 0)
#define PCIE_ATU_CR1                    0x904
#define PCIE_ATU_TYPE_MEM               (0x0 << 0)
#define PCIE_ATU_TYPE_IO                (0x2 << 0)
#define PCIE_ATU_TYPE_CFG0              (0x4 << 0)
#define PCIE_ATU_TYPE_CFG1              (0x5 << 0)
#define PCIE_ATU_CR2                    0x908
#define PCIE_ATU_ENABLE                 (0x1 << 31)
#define PCIE_ATU_BAR_MODE_ENABLE        (0x1 << 30)
#define PCIE_ATU_LOWER_BASE             0x90C
#define PCIE_ATU_UPPER_BASE             0x910
#define PCIE_ATU_LIMIT                  0x914
#define PCIE_ATU_LOWER_TARGET           0x918
#define PCIE_ATU_BUS(x)                 (((x) & 0xff) << 24)
#define PCIE_ATU_DEV(x)                 (((x) & 0x1f) << 19)
#define PCIE_ATU_FUNC(x)                (((x) & 0x7) << 16)
#define PCIE_ATU_UPPER_TARGET           0x91C
#define PCIE_LINK_WIDTH_SPEED_CONTROL   0x80C
#define PORT_LOGIC_SPEED_CHANGE         (0x1 << 17)

typedef unsigned long (psci_fn)(unsigned long, unsigned long,
                                unsigned long, unsigned long);

asmlinkage psci_fn __invoke_psci_fn_smc;

struct qcom_pcie_resources_v0 {
	struct clk *iface_clk;
	struct clk *core_clk;
	struct clk *phy_clk;
	struct clk *aux_clk;
	struct clk *ref_clk;
	struct reset_control *pci_reset;
	struct reset_control *axi_reset;
	struct reset_control *ahb_reset;
	struct reset_control *por_reset;
	struct reset_control *phy_reset;
	struct reset_control *ext_reset;
	struct regulator *vdda;
	struct regulator *vdda_phy;
	struct regulator *vdda_refclk;
	uint8_t phy_tx0_term_offset;
};

struct qcom_pcie_resources_v1 {
	struct clk *iface;
	struct clk *aux;
	struct clk *master_bus;
	struct clk *slave_bus;
	struct reset_control *core;
	struct regulator *vdda;
};

struct qcom_pcie_resources_v2 {
	struct clk *ahb_clk;
	struct clk *axi_m_clk;
	struct clk *axi_s_clk;
	struct reset_control *axi_m_reset;
	struct reset_control *axi_s_reset;
	struct reset_control *pipe_reset;
	struct reset_control *axi_m_vmid_reset;
	struct reset_control *axi_s_xpu_reset;
	struct reset_control *parf_reset;
	struct reset_control *phy_reset;
	struct reset_control *axi_m_sticky_reset;
	struct reset_control *pipe_sticky_reset;
	struct reset_control *pwr_reset;
	struct reset_control *ahb_reset;
	struct reset_control *phy_ahb_reset;
	struct regulator *vdda;
	struct regulator *vdda_phy;
	struct regulator *vdda_refclk;
};

struct qcom_pcie_resources_v3 {
	struct clk *sys_noc_clk;
	struct clk *axi_m_clk;
	struct clk *axi_s_clk;
	struct clk *ahb_clk;
	struct clk *aux_clk;
	struct clk *axi_bridge_clk;
	struct clk *rchng_clk;
	struct reset_control *axi_m_reset;
	struct reset_control *axi_s_reset;
	struct reset_control *pipe_reset;
	struct reset_control *axi_m_sticky_reset;
	struct reset_control *axi_s_sticky_reset;
	struct reset_control *ahb_reset;
	struct reset_control *sticky_reset;
	struct reset_control *sleep_reset;

	struct regulator *vdda;
	struct regulator *vdda_phy;
	struct regulator *vdda_refclk;
};

union qcom_pcie_resources {
	struct qcom_pcie_resources_v0 v0;
	struct qcom_pcie_resources_v1 v1;
	struct qcom_pcie_resources_v2 v2;
	struct qcom_pcie_resources_v3 v3;
};

struct qcom_pcie;

struct qcom_pcie_ops {
	int (*get_resources)(struct qcom_pcie *pcie);
	int (*init)(struct qcom_pcie *pcie);
	void (*deinit)(struct qcom_pcie *pcie);
};

struct qcom_pcie {
	struct pcie_port pp;
	struct device *dev;
	union qcom_pcie_resources res;
	void __iomem *parf;
	void __iomem *dbi;
	void __iomem *elbi;
	void __iomem *dm_iatu;
	struct phy *phy;
	struct gpio_desc *reset;
	struct qcom_pcie_ops *ops;
	struct work_struct handle_wake_work;
	struct work_struct handle_e911_work;
	uint32_t force_gen1;
	uint32_t force_gen2;
	u32 is_emulation;
	u32 compliance;
	u32 use_delay;
	u32 link_retries_count;
	u32 cap_active_state_link_pm;
	u32 is_gen3;
	int global_irq;
	int wake_irq;
	int link_down_irq;
	int link_up_irq;
	int mdm2ap_e911_irq;
	bool enumerated;
	uint32_t rc_idx;
	struct qcom_pcie_register_event *event_reg;
	struct notifier_block pci_reboot_notifier;
};

struct pci_dev *pcie_dev1;

#define to_qcom_pcie(x)		container_of(x, struct qcom_pcie, pp)

#define MAX_RC_NUM	3
static struct qcom_pcie *qcom_pcie_dev[MAX_RC_NUM];
struct gpio_desc *mdm2ap_e911;

void __iomem *bar;

static inline void
writel_masked(void __iomem *addr, u32 clear_mask, u32 set_mask)
{
	u32 val = readl(addr);

	val &= ~clear_mask;
	val |= set_mask;
	writel(val, addr);
}

static void qcom_ep_reset_assert(struct qcom_pcie *pcie)
{
	gpiod_set_value(pcie->reset, 1);
	usleep_range(PERST_DELAY_US, PERST_DELAY_US + 500);
}

static void qcom_ep_reset_deassert(struct qcom_pcie *pcie)
{
	msleep(100);
	gpiod_set_value(pcie->reset, 0);
	usleep_range(PERST_DELAY_US, PERST_DELAY_US + 500);
}

void pcie_ltssm_status(struct pci_dev *dev)
{
	struct qcom_pcie *pcie;
        struct pcie_port *pp;

        pp = dev->bus->sysdata;
        pcie = to_qcom_pcie(pp);

	printk("LTSSM STATUS %x\n", readl(pcie->parf + PCIE20_PARF_LTSSM));
	printk("INT ALL STATUS %x \n", readl(pcie->parf + PCIE20_INT_ALL_STATUS));
	printk("UNCORR_ERR_STATUS_OFF %x \n", readl(pcie->dbi + 0x104));
	printk("CORR_ERR_STATUS_OFF %x \n", readl(pcie->dbi + 0x110));

	__invoke_psci_fn_smc(PSCI_0_2_FN_SYSTEM_RESET, 0, 0, 0);
}
EXPORT_SYMBOL(pcie_ltssm_status);

static irqreturn_t qcom_pcie_msi_irq_handler(int irq, void *arg)
{
	struct pcie_port *pp = arg;

	return dw_handle_msi_irq(pp);
}

static int qcom_pcie_establish_link(struct qcom_pcie *pcie)
{
	u32 val;

	if (dw_pcie_link_up(&pcie->pp))
		return 0;

	/* enable link training */
	val = readl(pcie->elbi + PCIE20_ELBI_SYS_CTRL);
	val |= PCIE20_ELBI_SYS_CTRL_LT_ENABLE;
	writel(val, pcie->elbi + PCIE20_ELBI_SYS_CTRL);

	return dw_pcie_wait_for_link(&pcie->pp);
}

static void qcom_pcie_notify_client(struct qcom_pcie *dev,
		enum qcom_pcie_event event)
{
	if (dev->event_reg && dev->event_reg->callback &&
			(dev->event_reg->events & event)) {
		struct qcom_pcie_notify *notify = &dev->event_reg->notify;
		notify->event = event;
		notify->user = dev->event_reg->user;
		pr_info("PCIe: callback RC%d for event %d.\n",
				dev->rc_idx, event);
		dev->event_reg->callback(notify);

	} else {
		pr_info(
				"PCIe: Client of RC%d does not have registered for event %d.\n",
				dev->rc_idx, event);
	}
}

static irqreturn_t handle_link_down_irq(int irq, void *data)
{
	struct qcom_pcie *qcom_pcie = data;

	pr_info("PCIe: link_down IRQ for RC=%d\n", qcom_pcie->rc_idx);

	qcom_pcie_notify_client(qcom_pcie, QCOM_PCIE_EVENT_LINKDOWN);
	return IRQ_HANDLED;
}

static irqreturn_t handle_link_up_irq(int irq, void *data)
{
	struct qcom_pcie *qcom_pcie = data;

	pr_info("PCIe: link_up IRQ for RC=%d\n", qcom_pcie->rc_idx);

	return IRQ_HANDLED;
}

/* PCIe wake-irq handler */
static void handle_wake_func(struct work_struct *work)
{
	int ret;
	struct qcom_pcie *pcie = container_of(work, struct qcom_pcie,
						handle_wake_work);
	struct pcie_port *pp = &pcie->pp;

	pci_lock_rescan_remove();
	if (pcie->enumerated) {
		pr_info("PCIe: RC%d has been already enumerated\n", pcie->rc_idx);
		pci_unlock_rescan_remove();
		return;
	}

	if (!gpiod_get_value(mdm2ap_e911)) {
		ret = dw_pcie_host_init_pm(pp);

		if (ret)
			pr_err("PCIe: failed to enable RC%d upon wake request from the device\n",
					pcie->rc_idx);
		else {
			pcie->enumerated = true;
			pr_info("PCIe: enumerated RC%d successfully upon wake request from the device\n",
					pcie->rc_idx);
		}
	}

	pci_unlock_rescan_remove();
}

static irqreturn_t qcom_pcie_wake_irq_handler(int irq, void *data)
{
	struct qcom_pcie *pcie = data;

	schedule_work(&pcie->handle_wake_work);

	return IRQ_HANDLED;
}

/* PCIe global int handler */
static irqreturn_t qcom_pcie_global_irq_handler(int irq, void *data)
{
	u32 status = 0;
	unsigned long val, val_status, val_mask;
	irqreturn_t ret = IRQ_HANDLED;
	struct qcom_pcie *pcie = data;

	val_status = readl_relaxed(pcie->parf + PCIE20_INT_ALL_STATUS);
	val_mask = readl_relaxed(pcie->parf + PCIE20_INT_ALL_MASK);
	status = val_status & val_mask;

	/* Clear PARF status register */
	val = readl_relaxed(pcie->parf + PCIE20_INT_ALL_CLEAR) | status;
	writel_relaxed(val, pcie->parf + PCIE20_INT_ALL_CLEAR);
	/* ensure data is written to hw register */
	wmb();

	if (status & PCIE_LINK_DOWN) {
		pr_info("PCIe: link_down IRQ for RC=%d\n", pcie->rc_idx);
		pr_info("LTSSM STATUS %x\n", readl(pcie->parf + PCIE20_PARF_LTSSM));
		pr_info("INT ALL STATUS %x \n", readl(pcie->parf + PCIE20_INT_ALL_STATUS));
		pr_info("UNCORR_ERR_STATUS_OFF %x \n", readl(pcie->dbi + 0x104));
		pr_info("CORR_ERR_STATUS_OFF %x \n", readl(pcie->dbi + 0x110));

		pr_info("Triggering reboot\n");
		mdelay(10);
		__invoke_psci_fn_smc(PSCI_0_2_FN_SYSTEM_RESET, 0, 0, 0);
	}

	if (status & PCIE_LINK_UP)
		pr_info("PCIe: link_up IRQ for RC=%d\n", pcie->rc_idx);

	return ret;
}

static void qcom_pcie_prog_viewport_cfg0(struct qcom_pcie *pcie, u32 busdev)
{
	struct pcie_port *pp = &pcie->pp;

	/*
	 * program and enable address translation region 0 (device config
	 * address space); region type config;
	 * axi config address range to device config address range
	 */
	writel(PCIE20_PLR_IATU_REGION_OUTBOUND |
	       PCIE20_PLR_IATU_REGION_INDEX(0),
	       pcie->dbi + PCIE20_PLR_IATU_VIEWPORT);

	writel(PCIE20_PLR_IATU_TYPE_CFG0, pcie->dbi + PCIE20_PLR_IATU_CTRL1);
	writel(PCIE20_PLR_IATU_ENABLE, pcie->dbi + PCIE20_PLR_IATU_CTRL2);
	writel(pp->cfg0_base, pcie->dbi + PCIE20_PLR_IATU_LBAR);
	writel((pp->cfg0_base >> 32), pcie->dbi + PCIE20_PLR_IATU_UBAR);
	writel((pp->cfg0_base + pp->cfg0_size - 1),
	       pcie->dbi + PCIE20_PLR_IATU_LAR);
	writel(busdev, pcie->dbi + PCIE20_PLR_IATU_LTAR);
	writel(0, pcie->dbi + PCIE20_PLR_IATU_UTAR);
}

static void qcom_pcie_prog_viewport_mem2_outbound(struct qcom_pcie *pcie)
{
	struct pcie_port *pp = &pcie->pp;

	/*
	 * program and enable address translation region 2 (device resource
	 * address space); region type memory;
	 * axi device bar address range to device bar address range
	 */
	writel(PCIE20_PLR_IATU_REGION_OUTBOUND |
	       PCIE20_PLR_IATU_REGION_INDEX(2),
	       pcie->dbi + PCIE20_PLR_IATU_VIEWPORT);

	writel(PCIE20_PLR_IATU_TYPE_MEM, pcie->dbi + PCIE20_PLR_IATU_CTRL1);
	writel(PCIE20_PLR_IATU_ENABLE, pcie->dbi + PCIE20_PLR_IATU_CTRL2);
	writel(pp->mem_base, pcie->dbi + PCIE20_PLR_IATU_LBAR);
	writel((pp->mem_base >> 32), pcie->dbi + PCIE20_PLR_IATU_UBAR);
	writel(pp->mem_base + pp->mem_size - 1,
	       pcie->dbi + PCIE20_PLR_IATU_LAR);
	writel(pp->mem_bus_addr, pcie->dbi + PCIE20_PLR_IATU_LTAR);
	writel(upper_32_bits(pp->mem_bus_addr),
	       pcie->dbi + PCIE20_PLR_IATU_UTAR);

	/* 256B PCIE buffer setting */
	writel(0x1, pcie->dbi + PCIE20_AXI_MSTR_RESP_COMP_CTRL0);
	writel(0x1, pcie->dbi + PCIE20_AXI_MSTR_RESP_COMP_CTRL1);
}

static int qcom_pcie_get_resources_v0(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v0 *res = &pcie->res.v0;
	struct device *dev = pcie->dev;

	res->vdda = devm_regulator_get(dev, "vdda");
	if (IS_ERR(res->vdda))
		return PTR_ERR(res->vdda);

	res->vdda_phy = devm_regulator_get(dev, "vdda_phy");
	if (IS_ERR(res->vdda_phy))
		return PTR_ERR(res->vdda_phy);

	res->vdda_refclk = devm_regulator_get(dev, "vdda_refclk");
	if (IS_ERR(res->vdda_refclk))
		return PTR_ERR(res->vdda_refclk);

	res->iface_clk = devm_clk_get(dev, "iface");
	if (IS_ERR(res->iface_clk))
		return PTR_ERR(res->iface_clk);

	res->core_clk = devm_clk_get(dev, "core");
	if (IS_ERR(res->core_clk))
		return PTR_ERR(res->core_clk);

	res->phy_clk = devm_clk_get(dev, "phy");
	if (IS_ERR(res->phy_clk))
		return PTR_ERR(res->phy_clk);

	res->aux_clk = devm_clk_get(dev, "aux");
	if (IS_ERR(res->aux_clk))
		return PTR_ERR(res->aux_clk);

	res->ref_clk = devm_clk_get(dev, "ref");
	if (IS_ERR(res->ref_clk))
		return PTR_ERR(res->ref_clk);

	res->pci_reset = devm_reset_control_get(dev, "pci");
	if (IS_ERR(res->pci_reset))
		return PTR_ERR(res->pci_reset);

	res->axi_reset = devm_reset_control_get(dev, "axi");
	if (IS_ERR(res->axi_reset))
		return PTR_ERR(res->axi_reset);

	res->ahb_reset = devm_reset_control_get(dev, "ahb");
	if (IS_ERR(res->ahb_reset))
		return PTR_ERR(res->ahb_reset);

	res->por_reset = devm_reset_control_get(dev, "por");
	if (IS_ERR(res->por_reset))
		return PTR_ERR(res->por_reset);

	res->phy_reset = devm_reset_control_get(dev, "phy");
	if (IS_ERR(res->phy_reset))
		return PTR_ERR(res->phy_reset);

	res->ext_reset = devm_reset_control_get(dev, "ext");
	if (IS_ERR(res->ext_reset))
		return PTR_ERR(res->ext_reset);

	if (of_property_read_u8(dev->of_node, "phy-tx0-term-offset",
				&res->phy_tx0_term_offset))
		res->phy_tx0_term_offset = 0;

	return 0;
}

static int qcom_pcie_get_resources_v1(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v1 *res = &pcie->res.v1;
	struct device *dev = pcie->dev;

	res->vdda = devm_regulator_get(dev, "vdda");
	if (IS_ERR(res->vdda))
		return PTR_ERR(res->vdda);

	res->iface = devm_clk_get(dev, "iface");
	if (IS_ERR(res->iface))
		return PTR_ERR(res->iface);

	res->aux = devm_clk_get(dev, "aux");
	if (IS_ERR(res->aux))
		return PTR_ERR(res->aux);

	res->master_bus = devm_clk_get(dev, "master_bus");
	if (IS_ERR(res->master_bus))
		return PTR_ERR(res->master_bus);

	res->slave_bus = devm_clk_get(dev, "slave_bus");
	if (IS_ERR(res->slave_bus))
		return PTR_ERR(res->slave_bus);

	res->core = devm_reset_control_get(dev, "core");
	if (IS_ERR(res->core))
		return PTR_ERR(res->core);

	return 0;
}

static int qcom_pcie_get_resources_v2(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v2 *res = &pcie->res.v2;
	struct device *dev = pcie->dev;

	res->vdda = devm_regulator_get(dev, "vdda");
	if (IS_ERR(res->vdda))
		return PTR_ERR(res->vdda);

	res->vdda_phy = devm_regulator_get(dev, "vdda_phy");
	if (IS_ERR(res->vdda_phy))
		return PTR_ERR(res->vdda_phy);

	res->vdda_refclk = devm_regulator_get(dev, "vdda_refclk");
	if (IS_ERR(res->vdda_refclk))
		return PTR_ERR(res->vdda_refclk);

	res->ahb_clk = devm_clk_get(dev, "ahb");
	if (IS_ERR(res->ahb_clk))
		return PTR_ERR(res->ahb_clk);

	res->axi_m_clk = devm_clk_get(dev, "axi_m");
	if (IS_ERR(res->axi_m_clk))
		return PTR_ERR(res->axi_m_clk);

	res->axi_s_clk = devm_clk_get(dev, "axi_s");
	if (IS_ERR(res->axi_s_clk))
		return PTR_ERR(res->axi_s_clk);

	res->axi_m_reset = devm_reset_control_get(dev, "axi_m");
	if (IS_ERR(res->axi_m_reset))
		return PTR_ERR(res->axi_m_reset);

	res->axi_s_reset = devm_reset_control_get(dev, "axi_s");
	if (IS_ERR(res->axi_s_reset))
		return PTR_ERR(res->axi_s_reset);

	res->pipe_reset = devm_reset_control_get(dev, "pipe");
	if (IS_ERR(res->pipe_reset))
		return PTR_ERR(res->pipe_reset);

	res->axi_m_vmid_reset = devm_reset_control_get(dev, "axi_m_vmid");
	if (IS_ERR(res->axi_m_vmid_reset))
		return PTR_ERR(res->axi_m_vmid_reset);

	res->axi_s_xpu_reset = devm_reset_control_get(dev, "axi_s_xpu");
	if (IS_ERR(res->axi_s_xpu_reset))
		return PTR_ERR(res->axi_s_xpu_reset);

	res->parf_reset = devm_reset_control_get(dev, "parf");
	if (IS_ERR(res->parf_reset))
		return PTR_ERR(res->parf_reset);

	res->phy_reset = devm_reset_control_get(dev, "phy");
	if (IS_ERR(res->phy_reset))
		return PTR_ERR(res->phy_reset);

	res->axi_m_sticky_reset = devm_reset_control_get(dev, "axi_m_sticky");
	if (IS_ERR(res->axi_m_sticky_reset))
		return PTR_ERR(res->axi_m_sticky_reset);

	res->pipe_sticky_reset = devm_reset_control_get(dev, "pipe_sticky");
	if (IS_ERR(res->pipe_sticky_reset))
		return PTR_ERR(res->pipe_sticky_reset);

	res->pwr_reset = devm_reset_control_get(dev, "pwr");
	if (IS_ERR(res->pwr_reset))
		return PTR_ERR(res->pwr_reset);

	res->ahb_reset = devm_reset_control_get(dev, "ahb");
	if (IS_ERR(res->ahb_reset))
		return PTR_ERR(res->ahb_reset);

	res->phy_ahb_reset = devm_reset_control_get(dev, "phy_ahb");
	if (IS_ERR(res->phy_ahb_reset))
		return PTR_ERR(res->phy_ahb_reset);

	return 0;
}


static int qcom_pcie_get_resources_v3(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v3 *res = &pcie->res.v3;
	struct device *dev = pcie->dev;

	res->vdda = devm_regulator_get(dev, "vdda");
	if (IS_ERR(res->vdda))
		return PTR_ERR(res->vdda);

	res->vdda_phy = devm_regulator_get(dev, "vdda_phy");
	if (IS_ERR(res->vdda_phy))
		return PTR_ERR(res->vdda_phy);

	res->vdda_refclk = devm_regulator_get(dev, "vdda_refclk");
	if (IS_ERR(res->vdda_refclk))
		return PTR_ERR(res->vdda_refclk);

	res->sys_noc_clk = devm_clk_get(dev, "sys_noc");
	if (IS_ERR(res->sys_noc_clk))
		return PTR_ERR(res->sys_noc_clk);

	res->axi_m_clk = devm_clk_get(dev, "axi_m");
	if (IS_ERR(res->axi_m_clk))
		return PTR_ERR(res->axi_m_clk);

	res->axi_s_clk = devm_clk_get(dev, "axi_s");
	if (IS_ERR(res->axi_s_clk))
		return PTR_ERR(res->axi_s_clk);

	res->ahb_clk = devm_clk_get(dev, "ahb");
	if (IS_ERR(res->ahb_clk))
		return PTR_ERR(res->ahb_clk);

	res->aux_clk = devm_clk_get(dev, "aux");
	if (IS_ERR(res->aux_clk))
		return PTR_ERR(res->aux_clk);

	if (pcie->is_gen3) {
		res->axi_bridge_clk = devm_clk_get(dev, "axi_bridge");
		if (IS_ERR(res->axi_bridge_clk))
			return PTR_ERR(res->axi_bridge_clk);

		res->rchng_clk = devm_clk_get(dev, "rchng");
		if (IS_ERR(res->rchng_clk))
			res->rchng_clk = NULL;
	}

	res->axi_m_reset = devm_reset_control_get(dev, "axi_m");
	if (IS_ERR(res->axi_m_reset))
		return PTR_ERR(res->axi_m_reset);

	res->axi_s_reset = devm_reset_control_get(dev, "axi_s");
	if (IS_ERR(res->axi_s_reset))
		return PTR_ERR(res->axi_s_reset);

	res->pipe_reset = devm_reset_control_get(dev, "pipe");
	if (IS_ERR(res->pipe_reset))
		return PTR_ERR(res->pipe_reset);

	res->axi_m_sticky_reset = devm_reset_control_get(dev, "axi_m_sticky");
	if (IS_ERR(res->axi_m_sticky_reset))
		return PTR_ERR(res->axi_m_sticky_reset);

	if (pcie->is_gen3) {
		res->axi_s_sticky_reset = devm_reset_control_get(dev, "axi_s_sticky");
		if (IS_ERR(res->axi_s_sticky_reset))
			return PTR_ERR(res->axi_s_sticky_reset);
	}
	res->sticky_reset = devm_reset_control_get(dev, "sticky");
	if (IS_ERR(res->sticky_reset))
		return PTR_ERR(res->sticky_reset);

	res->ahb_reset = devm_reset_control_get(dev, "ahb");
	if (IS_ERR(res->ahb_reset))
		return PTR_ERR(res->ahb_reset);

	res->sleep_reset = devm_reset_control_get(dev, "sleep");
	if (IS_ERR(res->sleep_reset))
		return PTR_ERR(res->sleep_reset);

	return 0;
}

static void qcom_pcie_deinit_v0(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v0 *res = &pcie->res.v0;

	clk_disable_unprepare(res->phy_clk);
	reset_control_assert(res->phy_reset);
	reset_control_assert(res->axi_reset);
	reset_control_assert(res->ahb_reset);
	reset_control_assert(res->por_reset);
	reset_control_assert(res->pci_reset);
	reset_control_assert(res->ext_reset);
	clk_disable_unprepare(res->iface_clk);
	clk_disable_unprepare(res->core_clk);
	clk_disable_unprepare(res->aux_clk);
	clk_disable_unprepare(res->ref_clk);
	regulator_disable(res->vdda);
	regulator_disable(res->vdda_phy);
	regulator_disable(res->vdda_refclk);
}

static int qcom_pcie_init_v0(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v0 *res = &pcie->res.v0;
	struct device *dev = pcie->dev;
	int ret;

	ret = reset_control_assert(res->ahb_reset);
	if (ret) {
		dev_err(dev, "cannot assert ahb reset\n");
		return ret;
	}

	ret = regulator_enable(res->vdda);
	if (ret) {
		dev_err(dev, "cannot enable vdda regulator\n");
		return ret;
	}

	ret = regulator_enable(res->vdda_refclk);
	if (ret) {
		dev_err(dev, "cannot enable vdda_refclk regulator\n");
		goto err_refclk;
	}

	ret = regulator_enable(res->vdda_phy);
	if (ret) {
		dev_err(dev, "cannot enable vdda_phy regulator\n");
		goto err_vdda_phy;
	}

	ret = reset_control_deassert(res->ext_reset);
	if (ret) {
		dev_err(dev, "cannot assert ext reset\n");
		goto err_reset_ext;
	}

	ret = clk_prepare_enable(res->iface_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable iface clock\n");
		goto err_iface;
	}

	ret = clk_prepare_enable(res->core_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable core clock\n");
		goto err_clk_core;
	}

	ret = clk_prepare_enable(res->aux_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable aux clock\n");
		goto err_clk_aux;
	}

	ret = clk_prepare_enable(res->ref_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable ref clock\n");
		goto err_clk_ref;
	}

	ret = reset_control_deassert(res->ahb_reset);
	if (ret) {
		dev_err(dev, "cannot deassert ahb reset\n");
		goto err_deassert_ahb;
	}

	writel_masked(pcie->parf + PCIE20_PARF_PHY_CTRL, BIT(0), 0);

	/* Set Tx termination offset */
	writel_masked(pcie->parf + PCIE20_PARF_PHY_CTRL,
		      PHY_CTRL_PHY_TX0_TERM_OFFSET_MASK,
		      PHY_CTRL_PHY_TX0_TERM_OFFSET(res->phy_tx0_term_offset));

	/* PARF programming */
	writel(PCS_DEEMPH_TX_DEEMPH_GEN1(0x18) |
	       PCS_DEEMPH_TX_DEEMPH_GEN2_3_5DB(0x18) |
	       PCS_DEEMPH_TX_DEEMPH_GEN2_6DB(0x22),
	       pcie->parf + PCIE20_PARF_PCS_DEEMPH);
	writel(PCS_SWING_TX_SWING_FULL(0x78) |
	       PCS_SWING_TX_SWING_LOW(0x78),
	       pcie->parf + PCIE20_PARF_PCS_SWING);
	writel(PHY_RX0_EQ(0x4), pcie->parf + PCIE20_PARF_CONFIG_BITS);

	/* Enable reference clock */
	writel_masked(pcie->parf + PCIE20_PARF_PHY_REFCLK,
		      REF_USE_PAD, REF_SSP_EN);


	ret = reset_control_deassert(res->phy_reset);
	if (ret) {
		dev_err(dev, "cannot deassert phy reset\n");
		return ret;
	}

	ret = reset_control_deassert(res->pci_reset);
	if (ret) {
		dev_err(dev, "cannot deassert pci reset\n");
		return ret;
	}

	ret = reset_control_deassert(res->por_reset);
	if (ret) {
		dev_err(dev, "cannot deassert por reset\n");
		return ret;
	}

	ret = reset_control_deassert(res->axi_reset);
	if (ret) {
		dev_err(dev, "cannot deassert axi reset\n");
		return ret;
	}

	ret = clk_prepare_enable(res->phy_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable phy clock\n");
		goto err_deassert_ahb;
	}

	/* wait for clock acquisition */
	usleep_range(1000, 1500);
	if (pcie->force_gen1) {
		writel_relaxed(((readl_relaxed(
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2)
			& (~PCIE_CAP_TARGET_LINK_SPEED_MASK)) | SPEED_GEN1),
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);
	}

	qcom_pcie_prog_viewport_cfg0(pcie, MSM_PCIE_DEV_CFG_ADDR);
	qcom_pcie_prog_viewport_mem2_outbound(pcie);

	return 0;

err_deassert_ahb:
	clk_disable_unprepare(res->ref_clk);
err_clk_ref:
	clk_disable_unprepare(res->aux_clk);
err_clk_aux:
	clk_disable_unprepare(res->core_clk);
err_clk_core:
	clk_disable_unprepare(res->iface_clk);
err_iface:
	reset_control_assert(res->ext_reset);
err_reset_ext:
	regulator_disable(res->vdda_phy);
err_vdda_phy:
	regulator_disable(res->vdda_refclk);
err_refclk:
	regulator_disable(res->vdda);

	return ret;
}

static void qcom_pcie_deinit_v1(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v1 *res = &pcie->res.v1;

	reset_control_assert(res->core);
	clk_disable_unprepare(res->slave_bus);
	clk_disable_unprepare(res->master_bus);
	clk_disable_unprepare(res->iface);
	clk_disable_unprepare(res->aux);
	regulator_disable(res->vdda);
}

static int qcom_pcie_init_v1(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v1 *res = &pcie->res.v1;
	struct device *dev = pcie->dev;
	int ret;

	ret = reset_control_deassert(res->core);
	if (ret) {
		dev_err(dev, "cannot deassert core reset\n");
		return ret;
	}

	ret = clk_prepare_enable(res->aux);
	if (ret) {
		dev_err(dev, "cannot prepare/enable aux clock\n");
		goto err_res;
	}

	ret = clk_prepare_enable(res->iface);
	if (ret) {
		dev_err(dev, "cannot prepare/enable iface clock\n");
		goto err_aux;
	}

	ret = clk_prepare_enable(res->master_bus);
	if (ret) {
		dev_err(dev, "cannot prepare/enable master_bus clock\n");
		goto err_iface;
	}

	ret = clk_prepare_enable(res->slave_bus);
	if (ret) {
		dev_err(dev, "cannot prepare/enable slave_bus clock\n");
		goto err_master;
	}

	ret = regulator_enable(res->vdda);
	if (ret) {
		dev_err(dev, "cannot enable vdda regulator\n");
		goto err_slave;
	}

	/* change DBI base address */
	writel(0, pcie->parf + PCIE20_PARF_DBI_BASE_ADDR);

	if (IS_ENABLED(CONFIG_PCI_MSI)) {
		u32 val = readl(pcie->parf + PCIE20_PARF_AXI_MSTR_WR_ADDR_HALT);

		val |= BIT(31);
		writel(val, pcie->parf + PCIE20_PARF_AXI_MSTR_WR_ADDR_HALT);
	}

	return 0;
err_slave:
	clk_disable_unprepare(res->slave_bus);
err_master:
	clk_disable_unprepare(res->master_bus);
err_iface:
	clk_disable_unprepare(res->iface);
err_aux:
	clk_disable_unprepare(res->aux);
err_res:
	reset_control_assert(res->core);

	return ret;
}

static void qcom_pcie_deinit_v2(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v2 *res = &pcie->res.v2;

	/* Assert pcie_pipe_ares */
	reset_control_assert(res->axi_m_reset);
	reset_control_assert(res->axi_s_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_assert(res->pipe_reset);
	reset_control_assert(res->pipe_sticky_reset);
	reset_control_assert(res->phy_reset);
	reset_control_assert(res->phy_ahb_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_assert(res->axi_m_sticky_reset);
	reset_control_assert(res->pwr_reset);
	reset_control_assert(res->ahb_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	clk_disable_unprepare(res->ahb_clk);
	clk_disable_unprepare(res->axi_m_clk);
	clk_disable_unprepare(res->axi_s_clk);
	regulator_disable(res->vdda);
	regulator_disable(res->vdda_phy);
	regulator_disable(res->vdda_refclk);
}

static int qcom_pcie_enable_resources_v2(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v2 *res = &pcie->res.v2;
	struct device *dev = pcie->dev;
	int ret;

	ret = regulator_enable(res->vdda);
	if (ret) {
		dev_err(dev, "cannot enable vdda regulator\n");
		return ret;
	}

	ret = regulator_enable(res->vdda_refclk);
	if (ret) {
		dev_err(dev, "cannot enable vdda_refclk regulator\n");
		goto err_refclk;
	}

	ret = regulator_enable(res->vdda_phy);
	if (ret) {
		dev_err(dev, "cannot enable vdda_phy regulator\n");
		goto err_vdda_phy;
	}

	ret = clk_prepare_enable(res->ahb_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable iface clock\n");
		goto err_ahb;
	}

	ret = clk_prepare_enable(res->axi_m_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable core clock\n");
		goto err_clk_axi_m;
	}

	ret = clk_prepare_enable(res->axi_s_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable phy clock\n");
		goto err_clk_axi_s;
	}

	udelay(1);

	return 0;

err_clk_axi_s:
	clk_disable_unprepare(res->axi_m_clk);
err_clk_axi_m:
	clk_disable_unprepare(res->ahb_clk);
err_ahb:
	regulator_disable(res->vdda_phy);
err_vdda_phy:
	regulator_disable(res->vdda_refclk);
err_refclk:
	regulator_disable(res->vdda);
	return ret;
}

static void qcom_pcie_v2_reset(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v2 *res = &pcie->res.v2;
	/* Assert pcie_pipe_ares */
	reset_control_assert(res->axi_m_reset);
	reset_control_assert(res->axi_s_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_assert(res->pipe_reset);
	reset_control_assert(res->pipe_sticky_reset);
	reset_control_assert(res->phy_reset);
	reset_control_assert(res->phy_ahb_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_assert(res->axi_m_sticky_reset);
	reset_control_assert(res->pwr_reset);
	reset_control_assert(res->ahb_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_deassert(res->phy_ahb_reset);
	reset_control_deassert(res->phy_reset);
	reset_control_deassert(res->pipe_reset);
	reset_control_deassert(res->pipe_sticky_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_deassert(res->axi_m_reset);
	reset_control_deassert(res->axi_m_sticky_reset);
	reset_control_deassert(res->axi_s_reset);
	reset_control_deassert(res->pwr_reset);
	reset_control_deassert(res->ahb_reset);
	usleep_range(10000, 12000); /* wait 12ms */
	wmb(); /* ensure data is written to hw register */
}

static int qcom_pcie_init_v2(struct qcom_pcie *pcie)
{
	int ret;

	printk("%s \n", __func__);

	qcom_pcie_v2_reset(pcie);
	qcom_ep_reset_assert(pcie);

	ret = qcom_pcie_enable_resources_v2(pcie);
	if (ret)
		return ret;

	writel_masked(pcie->parf + PCIE20_PARF_PHY_CTRL, BIT(0), 0);

	writel(0, pcie->parf + PCIE20_PARF_DBI_BASE_ADDR);

	writel(MST_WAKEUP_EN | SLV_WAKEUP_EN | MSTR_ACLK_CGC_DIS
		| SLV_ACLK_CGC_DIS | CORE_CLK_CGC_DIS |
		AUX_PWR_DET | L23_CLK_RMV_DIS | L1_CLK_RMV_DIS,
		pcie->parf + PCIE20_PARF_SYS_CTRL);
	writel(0, pcie->parf + PCIE20_PARF_Q2A_FLUSH);
	writel(CMD_BME_VAL, pcie->dbi + PCIE20_COMMAND_STATUS);
	writel(DBI_RO_WR_EN, pcie->dbi + PCIE20_MISC_CONTROL_1_REG);
	writel(PCIE_CAP_LINK1_VAL, pcie->dbi + PCIE20_CAP_LINK_1);

	writel_masked(pcie->dbi + PCIE20_CAP_LINK_CAPABILITIES,
		BIT(10) | BIT(11), 0);
	writel(PCIE_CAP_CPL_TIMEOUT_DISABLE, pcie->dbi +
		PCIE20_DEVICE_CONTROL2_STATUS2);
	writel(LTSSM_EN, pcie->parf + PCIE20_PARF_LTSSM);

	return 0;
}

static void qcom_pcie_deinit_v3(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v3 *res = &pcie->res.v3;

	clk_disable_unprepare(res->axi_m_clk);
	clk_disable_unprepare(res->axi_s_clk);
	clk_disable_unprepare(res->ahb_clk);
	clk_disable_unprepare(res->aux_clk);
	clk_disable_unprepare(res->sys_noc_clk);
	regulator_disable(res->vdda);
	regulator_disable(res->vdda_phy);
	regulator_disable(res->vdda_refclk);
}

static void qcom_pcie_v3_reset(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v3 *res = &pcie->res.v3;
	/* Assert pcie_pipe_ares */
	reset_control_assert(res->pipe_reset);
	reset_control_assert(res->sleep_reset);
	reset_control_assert(res->sticky_reset);
	reset_control_assert(res->axi_m_reset);
	reset_control_assert(res->axi_s_reset);
	reset_control_assert(res->ahb_reset);
	reset_control_assert(res->axi_m_sticky_reset);
	if (pcie->is_gen3)
		reset_control_assert(res->axi_s_sticky_reset);
	usleep_range(10000, 12000); /* wait 12ms */

	reset_control_deassert(res->pipe_reset);
	reset_control_deassert(res->sleep_reset);
	reset_control_deassert(res->sticky_reset);
	reset_control_deassert(res->axi_m_reset);
	reset_control_deassert(res->axi_s_reset);
	reset_control_deassert(res->ahb_reset);
	reset_control_deassert(res->axi_m_sticky_reset);
	if (pcie->is_gen3)
		reset_control_deassert(res->axi_s_sticky_reset);
	usleep_range(10000, 12000); /* wait 12ms */
	wmb(); /* ensure data is written to hw register */
}

static int qcom_pcie_enable_resources_v3(struct qcom_pcie *pcie)
{
	struct qcom_pcie_resources_v3 *res = &pcie->res.v3;
	struct device *dev = pcie->dev;
	int ret;

	ret = regulator_enable(res->vdda);
	if (ret) {
		dev_err(dev, "cannot enable vdda regulator\n");
		return ret;
	}

	ret = regulator_enable(res->vdda_refclk);
	if (ret) {
		dev_err(dev, "cannot enable vdda_refclk regulator\n");
		goto err_refclk;
	}

	ret = regulator_enable(res->vdda_phy);
	if (ret) {
		dev_err(dev, "cannot enable vdda_phy regulator\n");
		goto err_vdda_phy;
	}

	ret = clk_prepare_enable(res->sys_noc_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable core clock\n");
		goto err_clk_sys_noc;
	}

	ret = clk_prepare_enable(res->axi_m_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable core clock\n");
		goto err_clk_axi_m;
	}

	ret = clk_set_rate(res->axi_m_clk, AXI_CLK_RATE);
	if (ret) {
		dev_err(dev, "MClk rate set failed (%d)\n", ret);
		goto err_clk_axi_m;
	}

	ret = clk_prepare_enable(res->axi_s_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable axi slave clock\n");
		goto err_clk_axi_s;
	}

	ret = clk_set_rate(res->axi_s_clk, AXI_CLK_RATE);
	if (ret) {
		dev_err(dev, "MClk rate set failed (%d)\n", ret);
		goto err_clk_axi_s;
	}

	ret = clk_prepare_enable(res->ahb_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable ahb clock\n");
		goto err_clk_ahb;
	}

	ret = clk_prepare_enable(res->aux_clk);
	if (ret) {
		dev_err(dev, "cannot prepare/enable aux clock\n");
		goto err_clk_aux;
	}

	if (pcie->is_gen3) {
		ret = clk_prepare_enable(res->axi_bridge_clk);
		if (ret) {
			dev_err(dev, "cannot prepare/enable axi_bridge clock\n");
			goto err_clk_axi_bridge;
		}

		if (res->rchng_clk) {
			ret = clk_prepare_enable(res->rchng_clk);
			if (ret) {
				dev_err(dev, "cannot prepare/enable rchng_clk clock\n");
				goto err_clk_rchng;
			}

			ret = clk_set_rate(res->rchng_clk, RCHNG_CLK_RATE);
			if (ret) {
				dev_err(dev, "rchng_clk rate set failed (%d)\n",
					ret);
				goto err_clk_rchng;
			}
		}
	}


	udelay(1);

	return 0;

err_clk_rchng:
	clk_disable_unprepare(res->axi_bridge_clk);
err_clk_axi_bridge:
	clk_disable_unprepare(res->aux_clk);
err_clk_aux:
	clk_disable_unprepare(res->ahb_clk);
err_clk_ahb:
	clk_disable_unprepare(res->axi_s_clk);
err_clk_axi_s:
	clk_disable_unprepare(res->axi_m_clk);
err_clk_axi_m:
	clk_disable_unprepare(res->sys_noc_clk);
err_clk_sys_noc:
	regulator_disable(res->vdda_phy);
err_vdda_phy:
	regulator_disable(res->vdda_refclk);
err_refclk:
	regulator_disable(res->vdda);
	return ret;
}


static int qcom_pcie_init_v3(struct qcom_pcie *pcie)
{
	int ret, i;

	printk("%s \n", __func__);

	qcom_pcie_v3_reset(pcie);
	if (!pcie->is_emulation)
		qcom_ep_reset_assert(pcie);

	ret = qcom_pcie_enable_resources_v3(pcie);
	if (ret)
		return ret;

	writel(SLV_ADDR_SPACE_SZ, pcie->parf + PCIE20_v3_PARF_SLV_ADDR_SPACE_SIZE);

	ret = phy_power_on(pcie->phy);
	if (ret)
		return ret;

	writel_masked(pcie->parf + PCIE20_PARF_PHY_CTRL, BIT(0), 0);

	writel(0, pcie->parf + PCIE20_PARF_DBI_BASE_ADDR);

	if (pcie->is_gen3) {
		writel(DEVICE_TYPE_RC, pcie->parf + PCIE_PARF_DEVICE_TYPE);
		writel(BYPASS | MSTR_AXI_CLK_EN | AHB_CLK_EN,
			pcie->parf + PARF_MHI_CLOCK_RESET_CTRL);
		writel(RXEQ_RGRDLESS_RXTS |
			GEN3_ZRXDC_NONCOMPL, pcie->dbi + PCIE30_GEN3_RELATED_OFF);
	}

	writel(MST_WAKEUP_EN | SLV_WAKEUP_EN | MSTR_ACLK_CGC_DIS
			| SLV_ACLK_CGC_DIS | CORE_CLK_CGC_DIS |
			AUX_PWR_DET | L23_CLK_RMV_DIS | L1_CLK_RMV_DIS,
			pcie->parf + PCIE20_PARF_SYS_CTRL);

	writel(0, pcie->parf + PCIE20_PARF_Q2A_FLUSH);
	if (pcie->is_gen3)
		writel(BUS_MASTER_EN, pcie->dbi + PCIE20_COMMAND_STATUS);
	else
		writel(CMD_BME_VAL, pcie->dbi + PCIE20_COMMAND_STATUS);
	writel(DBI_RO_WR_EN, pcie->dbi + PCIE20_MISC_CONTROL_1_REG);
	writel(PCIE_CAP_LINK1_VAL, pcie->dbi + PCIE20_CAP_LINK_1);

	/* Configure PCIe link capabilities for ASPM */
	writel_masked(pcie->dbi + PCIE20_CAP_LINK_CAPABILITIES,
		      PCIE_ASPM_MASK << PCIE_ASPM_POS,
		      (pcie->cap_active_state_link_pm & PCIE_ASPM_MASK) << PCIE_ASPM_POS);

	writel(PCIE_CAP_CPL_TIMEOUT_DISABLE, pcie->dbi +
		PCIE20_DEVICE_CONTROL2_STATUS2);

	if (pcie->is_gen3 && !pcie->force_gen2)
		writel_relaxed(PCIE_CAP_CURR_DEEMPHASIS | SPEED_GEN3,
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);
	else if (pcie->force_gen2)
		writel_relaxed(PCIE_CAP_CURR_DEEMPHASIS | SPEED_GEN2,
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);

	if (pcie->force_gen1) {
		writel_relaxed(((readl_relaxed(
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2)
			& (~PCIE_CAP_TARGET_LINK_SPEED_MASK)) | SPEED_GEN1),
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);
	}

	writel(LTSSM_EN, pcie->parf + PCIE20_PARF_LTSSM);
	if (pcie->is_emulation)
		qcom_ep_reset_deassert(pcie);

	if (pcie->is_gen3) {
		for (i = 0; i < 255; i++)
			writel(0x0, pcie->parf + PARF_BDF_TO_SID_TABLE + (4 * i));
		writel( 0x4, pcie->dm_iatu + PCIE_ATU_CR1_OUTBOUND_6_GEN3);
		writel( 0x90000000, pcie->dm_iatu + PCIE_ATU_CR2_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_LOWER_BASE_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_UPPER_BASE_OUTBOUND_6_GEN3);
		writel( 0x00107FFFF, pcie->dm_iatu + PCIE_ATU_LIMIT_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_LOWER_TARGET_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_UPPER_TARGET_OUTBOUND_6_GEN3);
		writel( 0x5, pcie->dm_iatu + PCIE_ATU_CR1_OUTBOUND_7_GEN3);
		writel( 0x90000000, pcie->dm_iatu + PCIE_ATU_CR2_OUTBOUND_7_GEN3);
		writel( 0x200000, pcie->dm_iatu + PCIE_ATU_LOWER_BASE_OUTBOUND_7_GEN3);
		writel( 0x0, pcie->dm_iatu+ PCIE_ATU_UPPER_BASE_OUTBOUND_7_GEN3);
		writel( 0x7FFFFF, pcie->dm_iatu + PCIE_ATU_LIMIT_OUTBOUND_7_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_LOWER_TARGET_OUTBOUND_7_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_UPPER_TARGET_OUTBOUND_7_GEN3);
	}

	phy_power_off(pcie->phy);
	return 0;
}

static int qcom_pcie_init_v3_war(struct qcom_pcie *pcie, struct pcie_port *pp)
{
	int i, val;

	printk("%s \n", __func__);

	writel(SLV_ADDR_SPACE_SZ, pcie->parf + PCIE20_v3_PARF_SLV_ADDR_SPACE_SIZE);

	writel_masked(pcie->parf + PCIE20_PARF_PHY_CTRL, BIT(0), 0);

	writel(0, pcie->parf + PCIE20_PARF_DBI_BASE_ADDR);

	if (pcie->is_gen3) {
		writel(DEVICE_TYPE_RC, pcie->parf + PCIE_PARF_DEVICE_TYPE);
		writel(BYPASS | MSTR_AXI_CLK_EN | AHB_CLK_EN,
			pcie->parf + PARF_MHI_CLOCK_RESET_CTRL);
		writel(RXEQ_RGRDLESS_RXTS |
			GEN3_ZRXDC_NONCOMPL, pcie->dbi + PCIE30_GEN3_RELATED_OFF);
	}

	writel(MST_WAKEUP_EN | SLV_WAKEUP_EN | MSTR_ACLK_CGC_DIS
			| SLV_ACLK_CGC_DIS | CORE_CLK_CGC_DIS |
			AUX_PWR_DET | L23_CLK_RMV_DIS | L1_CLK_RMV_DIS,
			pcie->parf + PCIE20_PARF_SYS_CTRL);

	writel(0, pcie->parf + PCIE20_PARF_Q2A_FLUSH);
	if (pcie->is_gen3)
		writel(BUS_MASTER_EN, pcie->dbi + PCIE20_COMMAND_STATUS);
	else
		writel(CMD_BME_VAL, pcie->dbi + PCIE20_COMMAND_STATUS);
	writel(DBI_RO_WR_EN, pcie->dbi + PCIE20_MISC_CONTROL_1_REG);
	writel(PCIE_CAP_LINK1_VAL, pcie->dbi + PCIE20_CAP_LINK_1);

	/* Configure PCIe link capabilities for ASPM */
	writel_masked(pcie->dbi + PCIE20_CAP_LINK_CAPABILITIES,
		      PCIE_ASPM_MASK << PCIE_ASPM_POS,
		      (pcie->cap_active_state_link_pm & PCIE_ASPM_MASK) << PCIE_ASPM_POS);

	writel(PCIE_CAP_CPL_TIMEOUT_DISABLE, pcie->dbi +
		PCIE20_DEVICE_CONTROL2_STATUS2);

	if (pcie->is_gen3 && !pcie->force_gen2)
		writel_relaxed(PCIE_CAP_CURR_DEEMPHASIS | SPEED_GEN3,
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);
	else if (pcie->force_gen2)
		writel_relaxed(PCIE_CAP_CURR_DEEMPHASIS | SPEED_GEN2,
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);

	if (pcie->force_gen1) {
		writel_relaxed(((readl_relaxed(
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2)
			& (~PCIE_CAP_TARGET_LINK_SPEED_MASK)) | SPEED_GEN1),
			pcie->dbi + PCIE20_LNK_CONTROL2_LINK_STATUS2);
	}

	writel(LTSSM_EN, pcie->parf + PCIE20_PARF_LTSSM);

	if (pcie->is_gen3) {
		for (i = 0; i < 255; i++)
			writel(0x0, pcie->parf + PARF_BDF_TO_SID_TABLE + (4 * i));
		writel( 0x4, pcie->dm_iatu + PCIE_ATU_CR1_OUTBOUND_6_GEN3);
		writel( 0x90000000, pcie->dm_iatu + PCIE_ATU_CR2_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_LOWER_BASE_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_UPPER_BASE_OUTBOUND_6_GEN3);
		writel( 0x00107FFFF, pcie->dm_iatu + PCIE_ATU_LIMIT_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_LOWER_TARGET_OUTBOUND_6_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_UPPER_TARGET_OUTBOUND_6_GEN3);
		writel( 0x5, pcie->dm_iatu + PCIE_ATU_CR1_OUTBOUND_7_GEN3);
		writel( 0x90000000, pcie->dm_iatu + PCIE_ATU_CR2_OUTBOUND_7_GEN3);
		writel( 0x200000, pcie->dm_iatu + PCIE_ATU_LOWER_BASE_OUTBOUND_7_GEN3);
		writel( 0x0, pcie->dm_iatu+ PCIE_ATU_UPPER_BASE_OUTBOUND_7_GEN3);
		writel( 0x7FFFFF, pcie->dm_iatu + PCIE_ATU_LIMIT_OUTBOUND_7_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_LOWER_TARGET_OUTBOUND_7_GEN3);
		writel( 0x0, pcie->dm_iatu + PCIE_ATU_UPPER_TARGET_OUTBOUND_7_GEN3);
	}

               if (!pp->ops->rd_other_conf)
                       dw_pcie_prog_outbound_atu(pp, PCIE_ATU_REGION_INDEX1,
                                                 PCIE_ATU_TYPE_MEM, pp->mem_base,
                                                 pp->mem_bus_addr, pp->mem_size);

               dw_pcie_wr_own_conf(pp, PCI_BASE_ADDRESS_0, 4, 0);

               /* program correct class for RC */
               dw_pcie_wr_own_conf(pp, PCI_CLASS_DEVICE, 2, PCI_CLASS_BRIDGE_PCI);

               dw_pcie_rd_own_conf(pp, PCIE_LINK_WIDTH_SPEED_CONTROL, 4, &val);
               val |= PORT_LOGIC_SPEED_CHANGE;
               dw_pcie_wr_own_conf(pp, PCIE_LINK_WIDTH_SPEED_CONTROL, 4, val);

	return 0;
}


static int qcom_pcie_link_up(struct pcie_port *pp)
{
	struct qcom_pcie *pcie = to_qcom_pcie(pp);
	u32 val;

	val = readl_relaxed(pcie->elbi + PCIE20_ELBI_SYS_STTS);
	if (val & XMLH_LINK_UP)
		return 1;
	return 0;
}

static int qcom_pcie_host_init(struct pcie_port *pp)
{
	struct qcom_pcie *pcie = to_qcom_pcie(pp);
	int ret;

	if (gpiod_get_value(mdm2ap_e911))
		return -EBUSY;

	if (!pcie->is_emulation)
		qcom_ep_reset_assert(pcie);

	ret = pcie->ops->init(pcie);
	if (ret)
		goto err_deinit;

	ret = phy_power_on(pcie->phy);
	if (ret)
		goto err_deinit;

	if (IS_ENABLED(CONFIG_PCI_MSI)) {
		if (!pp->msi_gicm_addr)
			dw_pcie_msi_init(pp);
	}

	if (!pcie->is_emulation)
		qcom_ep_reset_deassert(pcie);

	ret = qcom_pcie_establish_link(pcie);
	if (ret)
		goto err;

	return 0;

err:
	if (pcie->compliance == 1)
		return 0;

	if (!pcie->is_emulation)
		qcom_ep_reset_assert(pcie);

	phy_power_off(pcie->phy);

err_deinit:
	if (pcie->compliance == 1)
		return 0;

	pcie->ops->deinit(pcie);
	return ret;
}

static int qcom_pcie_rd_own_conf(struct pcie_port *pp, int where, int size,
				 u32 *val)
{
	/* the device class is not reported correctly from the register */
	if (where == PCI_CLASS_REVISION && size == 4) {
		*val = readl(pp->dbi_base + PCI_CLASS_REVISION);
		*val &= 0xff;	/* keep revision id */
		*val |= PCI_CLASS_BRIDGE_PCI << 16;
		return PCIBIOS_SUCCESSFUL;
	}

	return dw_pcie_cfg_read(pp->dbi_base + where, size, val);
}

static struct pcie_host_ops qcom_pcie_dw_ops = {
	.link_up = qcom_pcie_link_up,
	.host_init = qcom_pcie_host_init,
	.rd_own_conf = qcom_pcie_rd_own_conf,
};

static const struct qcom_pcie_ops ops_v0 = {
	.get_resources = qcom_pcie_get_resources_v0,
	.init = qcom_pcie_init_v0,
	.deinit = qcom_pcie_deinit_v0,
};

static const struct qcom_pcie_ops ops_v1 = {
	.get_resources = qcom_pcie_get_resources_v1,
	.init = qcom_pcie_init_v1,
	.deinit = qcom_pcie_deinit_v1,
};

static const struct qcom_pcie_ops ops_v2 = {
	.get_resources = qcom_pcie_get_resources_v2,
	.init = qcom_pcie_init_v2,
	.deinit = qcom_pcie_deinit_v2,
};

static const struct qcom_pcie_ops ops_v3 = {
	.get_resources = qcom_pcie_get_resources_v3,
	.init = qcom_pcie_init_v3,
	.deinit = qcom_pcie_deinit_v3,
};

int qcom_pcie_rescan(void)
{
	int i, ret;
	struct pcie_port *pp;

	for (i = 0; i < MAX_RC_NUM; i++) {
		/* reset and enumerate the pcie devices */
		if (qcom_pcie_dev[i]) {
			pr_notice("---> Initializing %d\n", i);
			if (qcom_pcie_dev[i]->enumerated)
				continue;

			pp = &qcom_pcie_dev[i]->pp;
			ret = dw_pcie_host_init_pm(pp);
			if (!ret)
				qcom_pcie_dev[i]->enumerated = true;
			pr_notice(" ... done<---\n");
		}
	}
	return 0;
}

void qcom_pcie_remove_bus(void)
{
	int i;

	for (i = 0; i < MAX_RC_NUM; i++) {
		if (qcom_pcie_dev[i]) {
			struct pcie_port *pp;
			struct qcom_pcie *pcie;

			pr_notice("---> Removing %d\n", i);

			pcie = qcom_pcie_dev[i];
			if (!pcie->enumerated)
				continue;

			disable_irq(pcie->global_irq);
			pp = &qcom_pcie_dev[i]->pp;
			pci_stop_root_bus(pp->pci_bus);
			pci_remove_root_bus(pp->pci_bus);

			if (!pcie->is_emulation)
				qcom_ep_reset_assert(pcie);
			phy_power_off(pcie->phy);

			qcom_pcie_dev[i]->ops->deinit(qcom_pcie_dev[i]);
			pp->pci_bus = NULL;
			pcie->enumerated = false;

			/* Clear Link down that would have happened */
	                writel_relaxed(0x2, pcie->parf + PCIE20_INT_ALL_CLEAR);
			enable_irq(pcie->global_irq);

			pr_notice(" ... done<---\n");
		}
	}
}

static void handle_e911_func(struct work_struct *work)
{
	pci_lock_rescan_remove();

	if (gpiod_get_value(mdm2ap_e911))
		qcom_pcie_remove_bus();
	else
		qcom_pcie_rescan();

	pci_unlock_rescan_remove();
}

static irqreturn_t handle_mdm2ap_e911_irq(int irq, void *data)
{
	struct qcom_pcie *pcie = data;

	schedule_work(&pcie->handle_e911_work);

	return IRQ_HANDLED;
}

static ssize_t qcom_bus_rescan_store(struct bus_type *bus, const char *buf,
					size_t count)
{
	unsigned long val;

	if (kstrtoul(buf, 0, &val) < 0)
		return -EINVAL;

	if (gpiod_get_value(mdm2ap_e911))
		return -EBUSY;

	if (val) {
		pci_lock_rescan_remove();
		qcom_pcie_rescan();
		pci_unlock_rescan_remove();
	}
	return count;
}
static BUS_ATTR(rcrescan, (S_IWUSR|S_IWGRP), NULL, qcom_bus_rescan_store);

static ssize_t qcom_bus_remove_store(struct bus_type *bus, const char *buf,
					size_t count)
{
	unsigned long val;

	if (kstrtoul(buf, 0, &val) < 0)
		return -EINVAL;

	if (val) {
		pci_lock_rescan_remove();
		qcom_pcie_remove_bus();
		pci_unlock_rescan_remove();
	}
	return count;
}
static BUS_ATTR(rcremove, (S_IWUSR|S_IWGRP), NULL, qcom_bus_remove_store);

static ssize_t qcom_slot_rescan_store(struct bus_type *bus, const char *buf,
		size_t count)
{
	unsigned long val;
	struct pcie_port *pp;

	if (kstrtoul(buf, 0, &val) < 0)
		return -EINVAL;

	pci_lock_rescan_remove();

	if (val < MAX_RC_NUM) {
		if (qcom_pcie_dev[val]) {
			if (qcom_pcie_dev[val]->enumerated) {
				return 0;
			} else {
				pp = &qcom_pcie_dev[val]->pp;
				dw_pcie_host_init_pm(pp);
				qcom_pcie_dev[val]->enumerated = true;
			}
		}
	}
	pci_unlock_rescan_remove();

	return count;
}
static BUS_ATTR(slot_rescan, (S_IWUSR|S_IWGRP), NULL, qcom_slot_rescan_store);

static ssize_t qcom_slot_remove_store(struct bus_type *bus, const char *buf,
		size_t count)
{
	unsigned long val;
	struct pcie_port *pp;

	if (kstrtoul(buf, 0, &val) < 0)
		return -EINVAL;

	pci_lock_rescan_remove();

	if (val < MAX_RC_NUM) {
		if (qcom_pcie_dev[val]) {
			if (!qcom_pcie_dev[val]->enumerated) {
				return 0;
			}
			else {
				pr_notice("---> Removing %ld", val);
				pp = &qcom_pcie_dev[val]->pp;
				qcom_pcie_dev[val]->ops->deinit(qcom_pcie_dev[val]);
				pci_stop_root_bus(pp->pci_bus);
				pci_remove_root_bus(pp->pci_bus);
				pp->pci_bus = NULL;
				qcom_pcie_dev[val]->enumerated = false;
				pr_notice(" ... done<---\n");
			}
		}
	}
	pci_unlock_rescan_remove();

	return count;
}
static BUS_ATTR(slot_remove, (S_IWUSR|S_IWGRP), NULL, qcom_slot_remove_store);

int qcom_pcie_register_event(struct qcom_pcie_register_event *reg)
{
	int ret = 0;
	struct pci_dev *pci_dev;
	struct pcie_port *pp;
	struct qcom_pcie *qcom_pcie;

	if (!reg) {
		pr_err("PCIe: Event registration is NULL\n");
		return -ENODEV;
	}

	if (!reg->user) {
		pr_err("PCIe: User of event registration is NULL\n");
		return -ENODEV;
	}
	pci_dev = (struct pci_dev *)reg->user;
	pp = pci_dev->bus->sysdata;
	qcom_pcie = to_qcom_pcie(pp);

	if (qcom_pcie) {
		qcom_pcie->event_reg = reg;
		pr_info("Event 0x%x is registered for RC %d\n", reg->events,
				qcom_pcie->rc_idx);
	} else {
		pr_err("PCIe: did not find RC for pci endpoint device %p\n",
				reg->user);
		ret = -ENODEV;
	}

	return ret;
}
EXPORT_SYMBOL(qcom_pcie_register_event);

int qcom_pcie_deregister_event(struct qcom_pcie_register_event *reg)
{
	int ret = 0;
	struct pci_dev *pci_dev;
	struct pcie_port *pp;
	struct qcom_pcie *qcom_pcie;

	if (!reg) {
		pr_err("PCIe: Event deregistration is NULL\n");
		return -ENODEV;
	}

	if (!reg->user) {
		pr_err("PCIe: User of event deregistration is NULL\n");
		return -ENODEV;
	}
	pci_dev = (struct pci_dev *)reg->user;
	pp = pci_dev->bus->sysdata;
	qcom_pcie = to_qcom_pcie(pp);

	if (qcom_pcie) {
		qcom_pcie->event_reg = NULL;
		pr_info("Event is deregistered for RC %d\n",
				qcom_pcie->rc_idx);
	} else {
		pr_err("PCIe: did not find RC for pci endpoint device %p\n",
				reg->user);
		ret = -ENODEV;
	}

	return ret;
}
EXPORT_SYMBOL(qcom_pcie_deregister_event);

static int pci_reboot_handler(struct notifier_block *this,
			     unsigned long event, void *ptr)
{
	pci_lock_rescan_remove();
	qcom_pcie_remove_bus();
	pci_unlock_rescan_remove();

	return 0;
}

static int qcom_pcie_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct resource *res;
	struct qcom_pcie *pcie;
	struct pcie_port *pp;
	int ret;
	uint32_t force_gen1 = 0;
	uint32_t force_gen2 = 0;
	struct device_node *np = pdev->dev.of_node;
	u32 is_emulation = 0;
	u32 use_delay = 0;
	u32 link_retries_count = 0;
	u32 compliance = 0;
	static int rc_idx;
	int i;
	char irq_name[20];
	const int *soc_version_major;
	int index = 0;

	pcie = devm_kzalloc(dev, sizeof(*pcie), GFP_KERNEL);
	if (!pcie)
		return -ENOMEM;

	pcie->ops = (struct qcom_pcie_ops *)of_device_get_match_data(dev);
	pcie->dev = dev;

	of_property_read_u32(np, "compliance", &compliance);
	pcie->compliance = compliance;

	of_property_read_u32(np, "is_emulation", &is_emulation);
	pcie->is_emulation = is_emulation;

	of_property_read_u32(np, "use_delay", &use_delay);
        pcie->use_delay = use_delay;

	of_property_read_u32(np, "link_retries_count", &link_retries_count);
	pcie->link_retries_count = link_retries_count;

	of_property_read_u32(np, "pcie-cap-active-state-link-pm",
			     &pcie->cap_active_state_link_pm);

	pcie->reset = devm_gpiod_get_optional(dev, "perst", GPIOD_OUT_HIGH);
	if (IS_ERR(pcie->reset))
		return PTR_ERR(pcie->reset);

	of_property_read_u32(np, "force_gen1", &force_gen1);
	pcie->force_gen1 = force_gen1;

	of_property_read_u32(np, "force_gen2", &force_gen2);
	pcie->force_gen2 = force_gen2;

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "dbi");
	pcie->dbi = devm_ioremap_resource(dev, res);
	if (IS_ERR(pcie->dbi))
		return PTR_ERR(pcie->dbi);

	res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "elbi");
	pcie->elbi = devm_ioremap_resource(dev, res);
	if (IS_ERR(pcie->elbi))
		return PTR_ERR(pcie->elbi);

	pcie->is_gen3 = 0;
	if (of_device_is_compatible(pdev->dev.of_node, "qcom,pcie-ipq807x")) {
		soc_version_major = read_ipq_soc_version_major();
		BUG_ON(!soc_version_major);
		index = of_property_match_string(dev->of_node,  "phy-names",
				"pciephy");
		if (index < 0) {
			if (*soc_version_major == 1) {
				pcie->phy = devm_phy_optional_get(dev, "pciephy-gen2");
				if (IS_ERR(pcie->phy))
					return PTR_ERR(pcie->phy);
				pcie->is_gen3 = 0;
			} else if (*soc_version_major == 2){
				pcie->phy = devm_phy_optional_get(dev, "pciephy-gen3");
				if (IS_ERR(pcie->phy))
					return PTR_ERR(pcie->phy);
				pcie->is_gen3 = 1;
			} else {
				dev_err(dev, "missing phy-names\n");
				return index;
			}
		} else {
			pcie->phy = devm_phy_optional_get(dev, "pciephy");
			if (IS_ERR(pcie->phy))
				return PTR_ERR(pcie->phy);
			pcie->is_gen3 = 0;
		}
	} else if (of_device_is_compatible(pdev->dev.of_node, "qcom,pcie-ipq6018")) {
		if (!pcie->is_emulation) {
			pcie->phy = devm_phy_optional_get(dev, "pciephy");
			if (IS_ERR(pcie->phy))
				return PTR_ERR(pcie->phy);
		}
		pcie->is_gen3 = 1;
	} else if (of_device_is_compatible(pdev->dev.of_node,
					   "qcom,pcie-ipq5018")) {
		if (!pcie->is_emulation) {
			pcie->phy = devm_phy_optional_get(dev, "pciephy");
			if (IS_ERR(pcie->phy))
				return PTR_ERR(pcie->phy);
		}
		pcie->is_gen3 = 1;
	}

	if (pcie->is_gen3) {
		res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "dm_iatu");
		pcie->dm_iatu = devm_ioremap_resource(dev, res);
		if (IS_ERR(pcie->dm_iatu))
			return PTR_ERR(pcie->dm_iatu);

		res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "parf");
		if (res)
			res->end += PCIE_V2_PARF_SIZE;
		pcie->parf = devm_ioremap_resource(dev, res);
		if (IS_ERR(pcie->parf))
			return PTR_ERR(pcie->parf);
	} else {
		res = platform_get_resource_byname(pdev, IORESOURCE_MEM, "parf");
		pcie->parf = devm_ioremap_resource(dev, res);
		if (IS_ERR(pcie->parf))
			return PTR_ERR(pcie->parf);
	}

	ret = pcie->ops->get_resources(pcie);
	if (ret)
		return ret;

	pp = &pcie->pp;
	pp->dev = dev;
	pp->dbi_base = pcie->dbi;
	pp->dm_iatu = pcie->dm_iatu;
	pp->is_gen3 = pcie->is_gen3;
        pp->use_delay = pcie->use_delay;
	pp->link_retries_count = pcie->link_retries_count;
	pp->root_bus_nr = -1;
	pp->ops = &qcom_pcie_dw_ops;

	pcie->mdm2ap_e911_irq = platform_get_irq_byname(pdev,
					"mdm2ap_e911");
	if (pcie->mdm2ap_e911_irq >= 0) {
		mdm2ap_e911 = devm_gpiod_get_optional(&pdev->dev, "e911",
						      GPIOD_IN);

		if (IS_ERR(mdm2ap_e911)) {
			pr_err("requesting for e911 gpio failed %ld\n",
					PTR_ERR(mdm2ap_e911));
			return PTR_ERR(mdm2ap_e911);
		}

		INIT_WORK(&pcie->handle_e911_work, handle_e911_func);

		ret = devm_request_irq(&pdev->dev, pcie->mdm2ap_e911_irq,
				handle_mdm2ap_e911_irq,
				IRQ_TYPE_EDGE_BOTH, "mdm2ap_e911",
				pcie);

		if (ret) {
			dev_err(&pdev->dev, "Unable to request mdm2ap_e911 irq\n");
			return ret;
		}

		pcie->pci_reboot_notifier.notifier_call = pci_reboot_handler;
		ret = register_reboot_notifier(&pcie->pci_reboot_notifier);
		if (ret) {
			pr_warn("%s: Failed to register notifier (%d)\n",
					__func__, ret);
			return ret;
		}
	}

	pcie->link_down_irq = platform_get_irq_byname(pdev,
					"int_link_down");
	if (pcie->link_down_irq >= 0) {
		ret = devm_request_irq(&pdev->dev, pcie->link_down_irq,
				handle_link_down_irq,
				IRQF_TRIGGER_RISING, "pci_link_down",
				pcie);
	}

	pcie->link_up_irq = platform_get_irq_byname(pdev, "int_link_up");
	if (pcie->link_up_irq >= 0) {
		ret = devm_request_irq(&pdev->dev, pcie->link_up_irq,
				handle_link_up_irq,
				IRQF_TRIGGER_RISING, "pci_link_up",
				pcie);
	}

	pcie->global_irq = platform_get_irq_byname(pdev, "global");
	if (pcie->global_irq >= 0) {
		ret = devm_request_irq(&pdev->dev, pcie->global_irq,
				qcom_pcie_global_irq_handler,
				IRQF_TRIGGER_RISING, "qcom-pcie-global", pcie);
		if (ret) {
			dev_err(&pdev->dev, "cannot request global irq\n");
			return ret;
		}
	}

	pp->msi_gicm_addr = 0;
	pp->msi_gicm_base = 0;
	of_property_read_u32(np, "qcom,msi-gicm-addr", &pp->msi_gicm_addr);
	of_property_read_u32(np, "qcom,msi-gicm-base", &pp->msi_gicm_base);

	if (IS_ENABLED(CONFIG_PCI_MSI)) {
		pp->msi_irq = platform_get_irq_byname(pdev, "msi");
		if (pp->msi_irq < 0)
			return pp->msi_irq;

		ret = devm_request_irq(dev, pp->msi_irq,
				       qcom_pcie_msi_irq_handler,
				       IRQF_SHARED, "qcom-pcie-msi", pp);
		if (ret) {
			dev_err(dev, "cannot request msi irq\n");
			return ret;
		}
		for (i = 0; i < MAX_MSI_IRQS; i++) {
			snprintf(irq_name, sizeof(irq_name), "msi_%d", i);
			pp->msi[i] = platform_get_irq_byname(pdev, irq_name);
			if (pp->msi[i] < 0)
				break;
		}
	}

	ret = phy_init(pcie->phy);
	if (ret)
		return ret;

	pcie->wake_irq = platform_get_irq_byname(pdev, "wake_gpio");

	ret = dw_pcie_host_init(pp);

	if (ret) {
		if (pcie->wake_irq < 0) {
			dev_err(dev, "cannot initialize host\n");
			return ret;
		}
		pr_info("PCIe: RC%d is not enabled during bootup;it will be enumerated upon client request\n",
			rc_idx);
	} else {
		pcie->enumerated = true;
		pr_info("PCIe: RC%d enabled during bootup\n", rc_idx);
	}

	if (pcie->wake_irq >= 0) {
		INIT_WORK(&pcie->handle_wake_work, handle_wake_func);

		ret = devm_request_irq(&pdev->dev, pcie->wake_irq,
				qcom_pcie_wake_irq_handler,
				IRQF_TRIGGER_FALLING, "qcom-pcie-wake", pcie);
		if (ret) {
			dev_err(&pdev->dev, "Unable to request wake irq\n");
			return ret;
		}
	}

	platform_set_drvdata(pdev, pcie);

	if (!rc_idx) {
		ret = bus_create_file(&pci_bus_type, &bus_attr_rcrescan);
		if (ret != 0) {
			dev_err(&pdev->dev,
				"Failed to create sysfs rcrescan file\n");
			return ret;
		}

		ret = bus_create_file(&pci_bus_type, &bus_attr_rcremove);
		if (ret != 0) {
			dev_err(&pdev->dev,
				"Failed to create sysfs rcremove file\n");
			return ret;
		}
	}

	/* create sysfs files to support slot rescan and remove*/
	if (!rc_idx) {
		ret = bus_create_file(&pci_bus_type, &bus_attr_slot_rescan);
		if (ret != 0) {
			dev_err(&pdev->dev,
					"Failed to create sysfs rcrescan file\n");
			return ret;
		}

		ret = bus_create_file(&pci_bus_type, &bus_attr_slot_remove);
		if (ret != 0) {
			dev_err(&pdev->dev,
					"Failed to create sysfs rcremove file\n");
			return ret;
		}
	}

	pcie->rc_idx = rc_idx;
	qcom_pcie_dev[rc_idx++] = pcie;

	return 0;
}

static int qcom_pcie_remove(struct platform_device *pdev)
{
	struct qcom_pcie *pcie = platform_get_drvdata(pdev);

	if (!pcie->is_emulation)
		qcom_ep_reset_assert(pcie);

	phy_power_off(pcie->phy);
	phy_exit(pcie->phy);
	pcie->ops->deinit(pcie);

	return 0;
}


static inline void pci_select_window(void *bar, u32 offset)
{
        writel(WINDOW_SELECT, bar + WINDOW_REG_ADDRESS);
	mdelay(20);
}

static inline void pci_write32(void *bar, u32 offset, u32 value)
{
        u32 start = WINDOW_START;

        pci_select_window(bar, offset);

        writel(value, bar + start + (offset & WINDOW_RANGE_MASK));
}

static inline u32 pci_read32(void *bar, u32 offset)
{
        u32 start = WINDOW_START;

        pci_select_window(bar, offset);

        return readl(bar + start  + (offset & WINDOW_RANGE_MASK));
}

static void qcom_pcie_fixup_final(struct pci_dev *dev)
{
	int cap, err;
	u16 ctl, reg_val;

	cap = pci_pcie_cap(dev);
	if (!cap)
		return;

	err = pci_read_config_word(dev, cap + PCI_EXP_DEVCTL, &ctl);

	if (err)
		return;

	reg_val = ctl;

	if (((reg_val & PCIE20_MRRS_MASK) >> 12) > 1)
		reg_val = (reg_val & ~(PCIE20_MRRS_MASK)) | PCIE20_MRRS(0x1);

	if (((ctl & PCIE20_MPS_MASK) >> 5) > 1)
		reg_val = (reg_val & ~(PCIE20_MPS_MASK)) | PCIE20_MPS(0x1);

	err = pci_write_config_word(dev, cap + PCI_EXP_DEVCTL, reg_val);

	if (err)
		pr_err("pcie config write failed %d\n", err);
}
DECLARE_PCI_FIXUP_FINAL(PCI_ANY_ID, PCI_ANY_ID, qcom_pcie_fixup_final);

void qcom_ipq5018_fixup_lane(struct pci_dev *dev)
{
	int err;
	u16 ctl, reg_val;
        int jtagid1, jtagid2, override, lanes;
	void __iomem *gcc_link_down_bcr;
	int val;
	int i;
	u32 bar_reg[6];
	u16 device_id, vendor_id;
	int timedout = 0;
	struct qcom_pcie *pcie;
        struct pcie_port *pp;
	u32 cmd_status;

        pp = dev->bus->sysdata;
        pcie = to_qcom_pcie(pp);

	printk("%s vendor %d device %d\n", __func__, dev->vendor, dev->device);

	if ((dev->vendor != 0x17cb) || (dev->device != 0x1104))
		return;
 
	pcie_dev1 = dev;

        err = pci_read_config_word(dev, PCI_COMMAND, &ctl);
        if (err)
               pr_err("pcie COMMAND config read failed %d\n", err);

       reg_val = ctl;

       reg_val |= 0x6;

       err = pci_write_config_word(dev, PCI_COMMAND, reg_val);
       if (err)
               pr_err("pcie COMMAND config write failed %d\n", err);

        bar = pci_iomap(dev, 0, 0);

        jtagid1 = pci_read32(bar, PCIE_PINE_JTAG_ID);
        jtagid2 = pci_read32(bar, PCIE_PINE_JTAG_ID2);
	override = pci_read32(bar, PCIE_PINE_OTP_OVERRIDE) & PCIE_PINE_OVERRIDE_MASK;

	err = pci_read_config_word(dev, 0x82, &ctl);

	ctl &= 0x3F0;
	ctl >>= 4;

	lanes = ctl;

	printk("%s jtag_id1 = %x jtag_id2 = %x override = %x lanes = %x\n", __func__, jtagid1, jtagid2, override, lanes);

	gcc_link_down_bcr = ioremap(0x18750A8, 0x4);

	writel(0x4003FE7C, bar + 0x310c);
	mdelay(20);

	for (i = 0; i < 4; i++)
		printk("%s CODE[%d] = %x\n", __func__, i, readl(bar + 0x80000 + 0xB230 + i * 4));
	
        if (((jtagid1 == 0x1018f0e1) || (jtagid2 == 0x1018F)) && (override == 0x8) && (lanes == 0x1)) {
	
		disable_irq(pcie->global_irq);
	
		writel(0x4003FE7C, bar + 0x310c);

		mdelay(20);

		writel(0x1, bar + 0x100000 + 0x39030); 
		printk("39030 = %x\n", readl(bar + 0x100000 + 0x39030));

		writel(0x101, bar + 0x100000 + 0x3902c); 
		printk("3902c = %x\n", readl(bar + 0x100000 + 0x3902c));

                writel(0x40000039, bar + 0x310c);
		mdelay(20);

		timedout = 1;

		for (i = 0; i < 1000; i++) {
			if (readl(bar + 0x80000 + 0x39000) & BIT(8)) {
				timedout = 0;
				break;
			}

			msleep(1);
		}

		if (timedout)
			goto out;

                /*while(!(readl(bar + 0x80000 + 0x39000) & BIT(8)));*/

                writel(0x4003FE7C, bar + 0x310c);
		mdelay(20);
		
		pci_write32(bar, PCIE_LANE_OVERRIDE_REG, PCIE_LANE_OVERRIDE_VAL);

		writel(0x6421, bar + 0x80000 + 0x40110);
		printk("GCC_PCIE_MSTR_AHB_PCIE_CBCR %x \n", readl(bar + 0x80000 + 0x40110));

		writel(0x6421, bar + 0x80000 + 0x4011C);
		printk("GCC_PCIE_PIPE_CBCR %x \n", readl(bar + 0x80000 + 0x4011C));

		writel(0x6421, bar + 0x80000 + 0x40104);
		printk("GCC_PCIE_AXI_CBCR %x \n", readl(bar + 0x80000 + 0x40104));

		timedout = 2;
		for (i = 0; i < 1000; i++) {
			if ((pci_read32(bar, PCIE_LANE_OVERRIDE_REG) & 0x1)) {
				timedout = 0;
				break;
			}

			msleep(1);
		}

		if (timedout)
			goto out;

		//while(!(pci_read32(bar, PCIE_LANE_OVERRIDE_REG) & 0x1));

                printk("%s BHIEOFF before done = %x\n", __func__, readl(bar + 0x80000 + 0xB12c));

		for (i = 0; i < 6; i++) {
			err = pci_read_config_dword(dev, 0x10 + (i * 4), &bar_reg[i]);
			if (err)
				printk("Error reading BAR\n");
			printk(" BAR [%d] = %x\n", i, bar_reg[i]);
		}

		cmd_status = readl(pcie->dbi + PCIE20_COMMAND_STATUS);
		printk("PCIE20_COMMAND_STATUS %x\n", cmd_status);

		err =  readl(pcie->dbi + 0x3c);
		err |= BIT(22);
		writel(err, pcie->dbi + 0x3c);

                /* to check delay value, --> change to 100us */
		udelay(100);

		err &= ~BIT(22);
		writel(err, pcie->dbi + 0x3c);
		printk("pp->dbi_base + 0x3c = %x \n", err);

		/* Wait for interrupt and clear status */
		timedout = 3;
		for (i = 0; i < 1000; i++) {
			if ((readl_relaxed(pcie->parf + PCIE20_INT_ALL_STATUS) & PCIE_LINK_DOWN)) {
				timedout = 0;
				break;
			}

			msleep(1);
		}

		if (timedout)
			goto out;


		/* Wait for interrupt and clear status */
		//while (!(readl_relaxed(pcie->parf + PCIE20_INT_ALL_STATUS) & PCIE_LINK_DOWN));

		/* Clear PARF status register */
		writel_relaxed(0x2, pcie->parf + PCIE20_INT_ALL_CLEAR);

		/* ensure data is written to hw register */
		wmb();

		/* WAR TIME remaining steps */
		/* Wait till CFG status bit is set */
		/* 3. SW can validate that data doesn鈥檛 exists in the core by reading the following indication: PCIE20_STATUS. FLUSH_COMPLETED should be set to 鈥?鈥? */
		timedout = 4;
		for (i = 0; i < 1000; i++) {
			if ((readl_relaxed(pcie->parf + PCIE20_INT_ALL_CFG_STATUS) & BIT(8))) {
				timedout = 0;
				break;
			}

			msleep(1);
		}

		if (timedout)
			goto out;


		//while(!(readl_relaxed(pcie->parf + PCIE20_INT_ALL_CFG_STATUS) & BIT(8)));

		/* Write Flushing state to Reset state */
		/* Clear the internal 鈥渇lushing state鈥?so the HW鈥檚 state machine can go to 鈥渞eset state鈥? Write 鈥?鈥?to PCIE20_PARF_LTSSM.SW_CLR_FLUSH_MODE. */
		val = readl(pcie->parf + PCIE20_PARF_LTSSM);
		val |= 0x400;
		writel(val, pcie->parf + PCIE20_PARF_LTSSM);

		printk("PCIE20_COMMAND_STATUS %x\n", readl(pcie->dbi + PCIE20_COMMAND_STATUS));

		/* write gcc_link_down_bcr, assert non-sticky pcie controller reset */
		writel(0x1, gcc_link_down_bcr);
		mdelay(1);
		writel(0x0, gcc_link_down_bcr);
		mdelay(1);

		printk("PCIE20_COMMAND_STATUS %x\n", readl(pcie->dbi + PCIE20_COMMAND_STATUS));

		/* Program LTSSM EN */
		qcom_pcie_init_v3_war(pcie, pp);

		/* Change this to wait for link up and also check vendor and device ID, then proceed */
		timedout = 5;
		for (i = 0; i < 1000; i++) {
			if ((readl_relaxed(pcie->parf + PCIE20_INT_ALL_STATUS) & PCIE_LINK_UP)) {
				timedout = 0;
				break;
			}

			msleep(1);
		}

		if (timedout)
			goto out;

		  writel(cmd_status, pcie->dbi + PCIE20_COMMAND_STATUS);
		  wmb();
		  printk("PCIE20_COMMAND_STATUS %x\n", readl(pcie->dbi + PCIE20_COMMAND_STATUS));

		/* Restore all the bars */
		for (i = 0; i < 6; i++) {
			err = pci_write_config_dword(dev, 0x10 + (i * 4), bar_reg[i]);
			if (err)
				printk("Error writing BAR\n");
	
			err = pci_read_config_dword(dev, 0x10 + (i * 4), &bar_reg[i]);
			if (err)
				printk("Error reading BAR\n");
			printk(" BAR [%d] = %x\n", i, bar_reg[i]);
		}

		err = pci_read_config_word(dev, PCI_DEVICE_ID, &device_id);
		if (err)
			printk("device config word read failed");

		err = pci_read_config_word(dev, PCI_VENDOR_ID, &vendor_id);
		if (err)
			printk("vendor config word read failed");

		if ((vendor_id != 0x17cb) || (device_id != 0x1104))
			printk("vendor/device id wrong \n");
	
	        err = pci_read_config_word(dev, PCI_COMMAND, &ctl);
	        if (err)
	               pr_err("pcie COMMAND config read failed %d\n", err);

	       reg_val = ctl;

	       reg_val |= 0x6;

	       err = pci_write_config_word(dev, PCI_COMMAND, reg_val);
	       if (err)
	               pr_err("pcie COMMAND config write failed %d\n", err);

		writel(0x100, bar + 0x80000 + 0x81b0);  
		printk("LTSSM %x\n", readl(bar + 0x80000 + 0x81b0));

                writel(0x4003FE7C, bar + 0x310c);
		mdelay(20);

                writel(0x102, bar + 0x100000 + 0x3902c); 
                printk("3902c  = %x\n", readl(bar + 0x100000 + 0x3902c));

                writel(0x0, bar + 0x100000 + 0x39030); 
                printk("39030 = %x\n", readl(bar + 0x100000 + 0x39030));

		/* Wait for resume bit to be set */
                writel(0x40000039, bar + 0x310c);
		mdelay(20);
                while((readl(bar +0x80000+0x39000) & BIT(8)));
		writel(0x4003FE7C, bar + 0x310c);
		mdelay(20);

		/* Sequence ends here, rest is sanity reads */

		err = pci_read_config_word(pcie_dev1, 0x82, &ctl);

		ctl &= 0x3F0;
		ctl >>= 4;

		lanes = ctl;

		printk("%s lanes after  = %x\n", __func__, lanes);
		pci_read_config_word(pcie_dev1, 0x4, &ctl);
		printk("%s CONFIG + 0x4 after done = %x\n", __func__, ctl);
		printk("%s MHIVER after done = %x\n", __func__, readl(bar + 0x80000 + 0xB108));
		printk("%s BHIEOFF after done = %x\n", __func__, readl(bar + 0x80000 + 0xB12c));

		for (i = 0; i < 4; i++)
			printk("%s CODE[%d] = %x\n", __func__, i, readl(bar + 0x80000 + 0xB230 + i * 4));
	
		enable_irq(pcie->global_irq);
	}

	return;

out:
	printk("%s WAR timed out from %d \n", __func__, timedout);
	__invoke_psci_fn_smc(PSCI_0_2_FN_SYSTEM_RESET, 0, 0, 0);
}
//DECLARE_PCI_FIXUP_FINAL(0x17cb, 0x1104, qcom_ipq5018_fixup_lane);

static const struct of_device_id qcom_pcie_match[] = {
	{ .compatible = "qcom,pcie-ipq8064", .data = &ops_v0 },
	{ .compatible = "qcom,pcie-apq8064", .data = &ops_v0 },
	{ .compatible = "qcom,pcie-apq8084", .data = &ops_v1 },
	{ .compatible = "qcom,pcie-ipq4019", .data = &ops_v2 },
	{ .compatible = "qcom,pcie-ipq807x", .data = &ops_v3 },
	{ .compatible = "qcom,pcie-ipq6018", .data = &ops_v3 },
	{ .compatible = "qcom,pcie-ipq5018", .data = &ops_v3 },
	{ }
};
MODULE_DEVICE_TABLE(of, qcom_pcie_match);

static struct platform_driver qcom_pcie_driver = {
	.probe = qcom_pcie_probe,
	.remove = qcom_pcie_remove,
	.driver = {
		.name = "qcom-pcie",
		.of_match_table = qcom_pcie_match,
	},
};

module_platform_driver(qcom_pcie_driver);

MODULE_AUTHOR("Stanimir Varbanov <svarbanov@mm-sol.com>");
MODULE_DESCRIPTION("Qualcomm PCIe root complex driver");
MODULE_LICENSE("GPL v2");