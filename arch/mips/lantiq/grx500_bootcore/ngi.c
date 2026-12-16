/*
 *  This program is free software; you can redistribute it and/or modify it
 *  under the terms of the GNU General Public License version 2 as published
 *  by the Free Software Foundation.
 *
 *  Copyright (C) 2014 Nagaraj Suresh<suresh.nagaraj@lantiq.com>
 */

#define pr_fmt(fmt) "ngi: " fmt

#include <linux/types.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/delay.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/clk.h>
#include <linux/of_platform.h>
#include <linux/proc_fs.h>
#include <linux/interrupt.h>
#include <linux/of_irq.h>
#include <linux/irq.h>

#include <asm/addrspace.h>

#include <lantiq.h>
#include <lantiq_soc.h>
#include <lantiq_irq.h>

#include "ngi_reg.h"
#include "ngi.h"
#include "ngi_map.h"

#define NGI_MAX_TA 25
#define NGI_MAX_IA 25
#define NGI_MAX_GROUP_VALUE 64
#define NGI_DEF_WAIT_CYCLES 100000
#define NGI_REGION_SIZE 0x20
#define NGI_COMPONENT_SIZE 0x400
#define NGI_REGION(x) ((x) * NGI_REGION_SIZE)

#define NGI_F_IA 1
#define NGI_F_TA 2
#define NGI_F_CORE 4

/* Helper macros to build permission register values */
#define PM_FROM_KB(x)			((x) << 10)
#define PM_TO_KB(x)			((x) >> 10)
#define PM_SIZE_TO_KB(x)		(x == 0 ? 0 : ilog2(PM_TO_KB(x)) + 1)
#define PM_SIZE_FROM_KB(x)		(x == 0 ? 0 : PM_FROM_KB(1 << ((x) - 1)))
#define PM_MASK(x)			((1 << (x)) - 1)
#define PM_SHIFT_MATCH_ADDR_SPACE	0
#define PM_SIZE_MATCH_ADDR_SPACE	3
#define PM_MASK_MATCH_ADDR_SPACE	(PM_MASK(PM_SIZE_MATCH_ADDR_SPACE))
#define PM_SHIFT_MATCH_SIZE		3
#define PM_SIZE_MATCH_SIZE		5
#define PM_MASK_MATCH_SIZE		(PM_MASK(PM_SIZE_MATCH_SIZE))
#define PM_SHIFT_MATCH_LEVEL		9
#define PM_SIZE_MATCH_LEVEL		1
#define PM_MASK_MATCH_LEVEL		(PM_MASK(PM_SIZE_MATCH_LEVEL))
#define PM_SHIFT_MATCH_BASE_ADDR	10

static struct proc_dir_entry *g_ngi_root_proc;
static int g_ngi_root_proc_once;

/* Error handling */
struct ngi_err_info {
	char *agent_name;
	u32 offset;
};

static const char *const ngi_name[LTQ_NUM_NGI_INSTANCES] = {
	"SSX0",
	"SSX1",
	"SSX2",
	"SSX3",
	"SSX4",
	"SSX5",
	"SSX6",
	"SSX7",
	"SSX8",
};

/* Initiator Agent */
struct ngi_ia {
	char *name;
	u32 offset;
	unsigned short rev_code;
	unsigned short core_code;
	unsigned short vendor_code;
	struct proc_dir_entry *proc;
};

struct ngi_inst;

/* Target Agent */
struct ngi_ta {
	struct ngi_inst *pinst; /* Back pointer to the instance */
	u32 offset;
	u32 pm_match_offset;
	u32 pm_read_offset;
	u32 pm_write_offset;
	char *name;
	unsigned short rev_code;
	unsigned short core_code;
	unsigned short vendor_code;
	u32 num_pr;
	struct ngi_acl_pr acl_pr[LTQ_NGI_MAX_PR_REGIONS];
	struct proc_dir_entry *proc;
};

/* Register Target*/
struct ngi_rt {
	struct ngi_inst *pinst; /* Back pointer to the instance */
	u32 pm_read_offset;
	u32 pm_write_offset;
	char *name;
	u32 num_pr;
	struct ngi_acl_pr rt_pr[LTQ_NGI_MAX_RT_PR_REGIONS];
	struct proc_dir_entry *proc;
};

/* Generic stuff for all the Instances */
struct ngi_props {
	u32 network_rev;
	u32 network_id;
	u8 initid;
	u8 timeout_base;
	u8 clk_gate_disable;
	u8 si_ctrl_clk_gate_disable;
	u32 num_ta;
	u32 num_ia;
	struct ngi_ta target_agents[NGI_MAX_TA];
	struct ngi_ia init_agents[NGI_MAX_IA];
	struct ngi_rt rt_agent;
};

struct ngi_inst {
	int inst_id;
	const char *name;
	struct device *dev;
	void __iomem *membase;
	struct proc_dir_entry *proc;
	struct proc_dir_entry *ta_proc;
	struct proc_dir_entry *ia_proc;
	struct proc_dir_entry *rt_proc;
	struct ngi_props  props;
};

struct ngi_agent_core {
	u32 ngi_inst_id;
	u32 core_code;
};

struct ngi_addr_match {
	u32 low;
	u32 high;
};

static struct ngi_inst ltq_ngi_instance[LTQ_NUM_NGI_INSTANCES];

#define LTQ_NGI_MAX_ERROR_BITS 34

/* Error handling table */
static struct ngi_err_info ngi_error_info_flag_status_0_table[LTQ_NUM_NGI_INSTANCES][LTQ_NGI_MAX_ERROR_BITS] = {
	/* SSX0 */
{{"IA_DMA0", -1},
{"IA_DMA3", -1},
{"IA_DMA4", -1},
{"IA_E123W", -1},
{"IA_E123R", -1},
{"IA_E97W", -1},
{"IA_E97R", -1},
{"IA_EX50", -1},
{"IA_LN10", -1},
{"IA_LN20", -1},
{"IA_LN30", -1},
{"IA_LN60", -1},
{"TA_CBM1", -1},
{"TA_CBM2", -1},
{"TA_LN06", -1},
{"TA_SSB", -1},
{"TA_DMA3", -1},
{"TA_DMA4", -1},
{"TA_EIP123", -1},
{"TA_EIP97", -1},
{"TA_EX04", -1},
{"TA_EX05", -1},
{"TA_LN01", -1},
{"TA_LN02", -1},
{"TA_LN03", -1},
{"TA_OTP", -1},
{"TA_ROM", -1},
{"TA_DMA3", -1},
{"TA_DMA4", -1},
{"TA_EX04", -1},
{"TA_EX05", -1},
{"TA_LN01", -1},
{"TA_LN02", -1},
{"TA_LN03", -1} },

	/* SSX1 */
{{"IA_IXCM2", -1},
{"IA_IXCM3", -1},
{"IA_IXCM4", -1},
{"IA_IXCM5", -1},
{"IA_DMA2R", -1},
{"IA_DMA2T", -1},
{"IA_LN01", -1},
{"TA_DMA2R", -1},
{"NULL", -1},
{"TA_DMA2T", -1},
{"NULL", -1},
{"TA_GSWIP_L", -1},
{"NULL", -1},
{"TA_LN10", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1}, },

	/* SSX2 */
{{"TA_DMA1R", -1},
{"TA_DMA1T", -1},
{"TA_GSWIP_R", -1},
{"TA_USB0", -1},
{"TA_USB0C", -1},
{"TA_USB1", -1},
{"TA_USB1C", -1},
{"IA_DMA1_R", -1},
{"IA_DMA1_T", -1},
{"IA_LN02", -1},
{"IA_USB0_R", -1},
{"IA_USB0_W", -1},
{"IA_USB1_R", -1},
{"IA_USB1_W", -1},
{"IA_XCMF", -1},
{"TA_LN20", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX3 */
{{"TA_PCIE3FPI", -1},
{"TA_PCIE3CR", -1},
{"TA_PCIE1FPI", -1},
{"TA_PCIE1CR", -1},
{"TA_PCIE2FPI", -1},
{"TA_PCIE2CR", -1},
{"IA_LN03", -1},
{"IA_PCIE3R", -1},
{"IA_PCIE3W", -1},
{"IA_PCIE1R", -1},
{"IA_PCIE1W", -1},
{"IA_PCIE2R", -1},
{"IA_PCIE2W", -1},
{"TA_LN30", -1},
{"TA_MSI3", -1},
{"TA_MSI1", -1},
{"TA_MSI2", -1},
{"TA_PCI3", -1},
{"TA_PCIE1", -1},
{"TA_PCIE2", -1},
{"TA_PCIE3", -1},
{"TA_PCIE3_A", -1},
{"TA_PCIE1", -1},
{"TA_PCIE1_A", -1},
{"TA_PCIE2", -1},
{"TA_PCIE2_A", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX4 */
{{"IA_EX04", -1},
{"TA_CGU", -1},
{"TA_GPIO", -1},
{"TA_LEDC", -1},
{"TA_PCM", -1},
{"TA_PMU", -1},
{"TA_RCU", -1},
{"TA_ASC0", -1},
{"TA_ASC1", -1},
{"TA_DMA0", -1},
{"TA_EBU", -1},
{"TA_GPT0", -1},
{"TA_I2C", -1},
{"TA_SSC0", -1},
{"TA_SSC1", -1},
{"TA_ASC0", -1},
{"TA_ASC1", -1},
{"TA_DMA0", -1},
{"TA_EBU", -1},
{"TA_GPT0", -1},
{"TA_SSC0", -1},
{"TA_SSC1", -1},
{"TA_GPT1", -1},
{"TA_GPT2", -1},
{"TA_GPT1", -1},
{"TA_GPT2", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1}, },

	/* SSX5 */
{{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX6 */
	{{"IA_L2", -1},
	{"IA_LN06", -1},
	{"TA_DDR", -1},
	{"TA_IC", -1},
	{"TA_LN60", -1},
	{"TA_PCTL", -1},
	{"TA_PUB", -1},
	{"TA_LN60", -1},
	{"IA_TEP", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1}, },

	/* SSX7 */
	{{"IA_MO2", -1},
{"IA_MPE", -1},
{"TA_MI2", -1},
{"TA_MPE", -1},
{"TA_TOE", -1},
{"TA_MI2", -1},
{"TA_TOE", -1},
{"TA_MPE", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1}, },

	/* SSX8 */
{{"IA_SSX7", -1},
{"TA_MCPY", -1},
{"TA_MPEC", -1},
{"TA_MTR", -1},
{"TA_SE", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1}, }
};

static struct ngi_err_info ngi_error_info_flag_status_1_table[LTQ_NUM_NGI_INSTANCES][LTQ_NGI_MAX_ERROR_BITS] = {
/* SSX0 */
{ {"TA_REG0", -1},
{"TA_CBM1", -1},
{"TA_CBM2", -1},
{"TA_LN06", -1},
{"TA_SSB", -1},
{"TA_DMA3", -1},
{"TA_DMA4", -1},
{"TA_EIP123", -1},
{"TA_EIP97", -1},
{"TA_EX04", -1},
{"TA_EX05", -1},
{"TA_LN01", -1},
{"TA_LN02", -1},
{"TA_LN03", -1},
{"TA_OTP", -1},
{"TA_ROM", -1},
{"TA_EX04", -1},
{"TA_EX05", -1},
{"TA_LN01", -1},
{"TA_LN02", -1},
{"TA_LN03", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX1 */
{ {"IA_DMA2R", -1},
{"IA_DMA2T", -1},
{"TA_GSWIP_L", -1},
{"TA_LN10", -1},
{"TA_REG1", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX2 */
{ {"TA_DMA1R", -1},
{"TA_DMA1T", -1},
{"TA_GSWIP_R", -1},
{"TA_USB0", -1},
{"TA_USB0C", -1},
{"TA_USB1", -1},
{"TA_USB1C", -1},
{"TA_LN20", -1},
{"TA_REG2", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX3 */
{ {"TA_REG3", -1},
{"TA_PCIE3_A", -1},
{"TA_PCIE3_C", -1},
{"TA_PCIE1_A", -1},
{"TA_PCIE1_C", -1},
{"TA_PCIE2_A", -1},
{"TA_PCIE2_C", -1},
{"TA_LN30", -1},
{"TA_MSI3", -1},
{"TA_MSI1", -1},
{"TA_MSI2", -1},
{"TA_PCIE3", -1},
{"TA_PCIE1", -1},
{"TA_PCIE2", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX4 */
{{"TA_CGU", -1},
{"TA_GPIO", -1},
{"TA_LEDC", -1},
{"TA_PCM", -1},
{"TA_PMU", -1},
{"TA_RCU", -1},
{"TA_REG4", -1},
{"TA_ASC0", -1},
{"TA_ASC1", -1},
{"TA_DMA0", -1},
{"TA_EBU", -1},
{"TA_GPT0", -1},
{"TA_SSC0", -1},
{"TA_SSC1", -1},
{"TA_I2C", -1},
{"TA_GPT1", -1},
{"TA_GPT2", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX5 */
{{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX6 */
	{{"TA_DDR", -1},
{"TA_IC", -1},
{"TA_LN60", -1},
{"TA_PCTL", -1},
{"TA_PUB", -1},
{"TA_REG6", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX7 */
	{{"TA_MI2", -1},
{"TA_MPE", -1},
{"TA_TOE", -1},
{"TA_MI2", -1},
{"TA_TOE", -1},
{"TA_MPE", -1},
{"TA_REG7", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1} },

	/* SSX8 */
{{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1},
{"NULL", -1}, }
};

/*
 * handy ngi register accessor
 */
static inline unsigned int ltq_ngi_r32(struct ngi_inst *pinst, u32 offset)
{
	return ltq_r32(pinst->membase + offset);
}

static inline void ltq_ngi_w32(struct ngi_inst *pinst, u32 value, u32 offset)
{
	return ltq_w32(value, pinst->membase + offset);
}

static inline void  ltq_ngi_w32_mask(struct ngi_inst *pinst, u32 clear, u32 set, u32 offset)
{
	return ltq_w32_mask(clear, set, pinst->membase + (offset));
}

static char *ltq_lookup_ia_code(u32 core_code)
{
	int i;

	for (i = 0; i < LTQ_NUM_INIT_AGENTS; i++) {
		if (ngi_ia_core_table[i].core_code == core_code)
			break;
	}

	if (i < LTQ_NUM_INIT_AGENTS)
		return ngi_ia_core_table[i].core_name;
	else
		return NULL;
}

static int ltq_lookup_ta_index(u32 core_code)
{
	int i;

	for (i = 0; i < LTQ_NUM_TARGET_AGENTS; i++) {
		if (ngi_ta_core_table[i].core_code == core_code)
			break;
	}

	if (i < LTQ_NUM_TARGET_AGENTS)
		return i;
	else
		return -1;
}

static int ltq_lookup_rt_index(u32 inst_id)
{
	int i;

	for (i = 0; i < LTQ_NUM_NGI_INSTANCES; i++) {
		if (ngi_rt_core_table[i].inst_id == inst_id)
			break;
	}

	if (i < LTQ_NUM_NGI_INSTANCES)
		return i;
	else
		return -1;
}

static struct ngi_addr_match ngi_build_match_value(const struct ngi_acl_pr *pr)
{
	u64 tmp;
	struct ngi_addr_match result;

	if (pr->pr_id == 0)
		panic("Region 0 has no match register\n");
	if (pr->base & (~PAGE_MASK))
		panic("Matching base addresses must be page aligned\n");
	if (pr->size != 0 && !is_power_of_2(pr->size))
		panic("Matching region size must be zero or power of 2");
	if (PM_SIZE_TO_KB(pr->size) > PM_MASK_MATCH_SIZE)
		panic("Matching region size is too large");
	if (pr->level > PM_MASK_MATCH_LEVEL)
		panic("Matching region level is too large");

	/* addr space must be 1. We do not know why. */
	tmp = (((u64)(PM_TO_KB(pr->base))) << PM_SHIFT_MATCH_BASE_ADDR) |
		(PM_SIZE_TO_KB(pr->size) << PM_SHIFT_MATCH_SIZE) |
		(pr->level << PM_SHIFT_MATCH_LEVEL) |
		(1 << PM_SHIFT_MATCH_ADDR_SPACE);

	result.low = (u32)tmp;
	result.high = (u32)(tmp >> 32);
	return result;
}

static void ngi_print_protection_regions(struct seq_file *s,
				        const struct ngi_acl_pr* acl_list,
				        unsigned int num,
				        bool is_reg)
{
	int i;

	for (i = 0; i < num; ++i) {
		const struct ngi_acl_pr *acl = &acl_list[i];

		seq_printf(s, "\nProtection Region: %s (%u)\n", acl->pr_name, acl->pr_id);
		seq_puts  (s, "-----------------------------------------\n");

		if (!is_reg && acl->pr_id > 0) {
			seq_printf(s, "Match      = [0x%08x, 0x%08x)\n", acl->base, acl->base + acl->size);
			seq_printf(s, "Match Size =  0x%08x (%u KiB = %u MiB)\n", acl->size, acl->size >> 10, acl->size >> 20);
			seq_printf(s, "Level      = %u\n", acl->level);
		}

		seq_printf(s, "Readers    = 0x%08x\n", acl->group_read_pr);
		seq_printf(s, "Writers    = 0x%08x\n", acl->group_write_pr);
		seq_puts  (s, "-----------------------------------------\n");
	}
}

static int ngi_inst_enum_read_proc(struct seq_file *s, void *v)
{
	struct ngi_inst *pinst = s->private;
	struct ngi_props *pprops = &(pinst->props);

	seq_puts(s, "\nEnumeration Info\n");
	seq_puts(s, "-----------------------------------------\n");
	seq_printf(s, "Instance ID                 = %d\n", pinst->inst_id);
	seq_printf(s, "Name                        = %s\n", pinst->name);
	seq_printf(s, "Memory base                 = 0x%08x\n", (unsigned int)(pinst->membase));
	seq_printf(s, "Number or TAs               = %d\n", pprops->num_ta);
	seq_printf(s, "Number of IAs               = %d\n", pprops->num_ia);
	seq_printf(s, "Network Rev                 = 0x%08x\n", pprops->network_rev);
	seq_printf(s, "Network Id                  = 0x%08x\n", pprops->network_id);
	seq_printf(s, "InitId                      = 0x%08x\n", pprops->initid);
	seq_printf(s, "Timeout Base                = 0x%08x\n", pprops->timeout_base);
	seq_printf(s, "Clk Gate Disable            = 0x%08x\n", pprops->clk_gate_disable);
	seq_printf(s, "SI Control clk gate disable = 0x%08x\n", pprops->si_ctrl_clk_gate_disable);
	seq_puts(s, "-----------------------------------------\n");

	return 0;
}

static int ngi_inst_enum_read_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, ngi_inst_enum_read_proc, PDE_DATA(inode));
}

static const struct file_operations ngi_inst_enum_proc_fops = {
	.open           = ngi_inst_enum_read_proc_open,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/* Target Agent related info proc fs */
static int ngi_ta_info_read_proc(struct seq_file *s, void *v)
{
	struct ngi_ta *pta = s->private;

	seq_puts(s, "\nTransfer Agent Info\n");
	seq_puts(s, "-----------------------------------------\n");
	seq_printf(s, "Name                         = %s\n", pta->name);
	seq_printf(s, "Rev code                     = 0x%08x\n", (unsigned int)(pta->rev_code));
	seq_printf(s, "Core code                    = 0x%08x\n", (unsigned int) (pta->core_code));
	seq_printf(s, "Vendor code                  = 0x%08x\n", (unsigned int) (pta->vendor_code));
	seq_printf(s, "Reg. Offset                  = 0x%08x\n", (unsigned int) (pta->offset));
	seq_printf(s, "Number of Protection Regions = 0x%d\n", pta->num_pr);
	seq_puts(s, "-----------------------------------------\n");
	return 0;
}

static int ngi_ta_info_read_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, ngi_ta_info_read_proc, PDE_DATA(inode));
}

static const struct file_operations ngi_ta_info_proc_fops = {
	.open           = ngi_ta_info_read_proc_open,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

/* Init Agent related info proc fs */
static int ngi_ia_info_read_proc(struct seq_file *s, void *v)
{
	struct ngi_ia *pia = s->private;


	seq_puts(s, "\nInitiator Agent Info\n");
	seq_puts(s, "-----------------------------------------\n");
	seq_printf(s, "Name                         = %s\n", pia->name);
	seq_printf(s, "Rev code                     = 0x%08x\n", (unsigned int)(pia->rev_code));
	seq_printf(s, "Core code                    = 0x%08x\n", (unsigned int) (pia->core_code));
	seq_printf(s, "Vendor code                  = 0x%08x\n", (unsigned int) (pia->vendor_code));
	seq_printf(s, "Reg. Offset                  = 0x%08x\n", (unsigned int) (pia->offset));
	seq_puts(s, "-----------------------------------------\n");

	return 0;
}

static int ngi_ia_info_read_proc_open(struct inode *inode, struct file *file)
{
	return single_open(file, ngi_ia_info_read_proc, PDE_DATA(inode));
}

static const struct file_operations ngi_ia_info_proc_fops = {
	.open           = ngi_ia_info_read_proc_open,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release,
};

static int ngi_ta_pm_info_proc_read (struct seq_file *s, void *v)
{
	struct ngi_ta *pta = s->private;

	ngi_print_protection_regions(s, pta->acl_pr, pta->num_pr, false);
	return 0;
}

static int ngi_ta_pm_info_proc_open (struct inode *inode, struct file *file)
{
	return single_open(file, ngi_ta_pm_info_proc_read, PDE_DATA(inode));
}

static const struct file_operations ngi_ta_pm_info_proc_fops = {
	.open           = ngi_ta_pm_info_proc_open,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release
};

static int ngi_rt_pm_info_proc_read(struct seq_file *s, void *v)
{
	struct ngi_rt *prt = s->private;

	ngi_print_protection_regions(s, prt->rt_pr, prt->num_pr, true);
	return 0;
}

static int ngi_rt_pm_info_proc_open (struct inode *inode, struct file *file)
{
	return single_open(file, ngi_rt_pm_info_proc_read, PDE_DATA(inode));
}

static const struct file_operations ngi_rt_pm_info_proc_fops = {
	.open           = ngi_rt_pm_info_proc_open,
	.read           = seq_read,
	.llseek         = seq_lseek,
	.release        = single_release
};

static int ngi_proc_init(struct ngi_inst *pinst)
{
	char proc_name[64] = {0};
	struct proc_dir_entry *entry;
	struct ngi_props *pprops = &pinst->props;
	struct ngi_ta *pta;
	struct ngi_ia *pia;
	struct ngi_rt *prt;
	int i;

	if (!g_ngi_root_proc_once) {
		strcpy(proc_name, "driver/ngi");
		g_ngi_root_proc = proc_mkdir(proc_name, NULL);
		if (!g_ngi_root_proc)
			return -ENOMEM;
		g_ngi_root_proc_once++;
	}

	strcpy(proc_name, pinst->name);
	pinst->proc = proc_mkdir(proc_name, g_ngi_root_proc);
	if (!pinst->proc)
		return -ENOMEM;

	entry = proc_create_data("enumeration_info", 0, pinst->proc,
		&ngi_inst_enum_proc_fops, pinst);
	if (!entry)
		goto err1;

	strcpy(proc_name, "target_agents");
	pinst->ta_proc = proc_mkdir(proc_name, pinst->proc);
	if (!pinst->ta_proc)
		return -ENOMEM;


	/* Create the Target Agents proc */
	for(i = 0; i < pprops->num_ta; i++) {

		pta = &(pprops->target_agents[i]);

		strcpy(proc_name, pta->name);
		pta->proc = proc_mkdir(proc_name, pinst->ta_proc);
		if (!pta->proc)
			return -ENOMEM;

		entry = proc_create_data("info", 0, pta->proc,
				&ngi_ta_info_proc_fops, pta);
		if (!entry)
			goto err1;

		entry = proc_create_data("protection_info", 0, pta->proc,
				&ngi_ta_pm_info_proc_fops, pta);
		if (!entry)
			goto err1;
	}

	pr_debug("created ngi ta proc success .. \n");
	
	/* Create the Init Agents related proc */
	strcpy(proc_name, "init_agents");
	pinst->ia_proc = proc_mkdir(proc_name, pinst->proc);
	if (!pinst->ia_proc)
		return -ENOMEM;

	for(i = 0; i < pinst->props.num_ia; i++) {
		pia = &(pprops->init_agents[i]);

		strcpy(proc_name, pia->name);
		pia->proc = proc_mkdir(proc_name, pinst->ia_proc);
		if (!pia->proc)
			return -ENOMEM;

		entry = proc_create_data("info", 0, pia->proc,
				&ngi_ia_info_proc_fops, pia);
		if (!entry)
			goto err1;
	}
	pr_debug("created ngi ia proc success .. \n");

	/* Create the Register Target related proc */
	strcpy(proc_name, "reg_target");
	pinst->rt_proc = proc_mkdir(proc_name, pinst->proc);
	if (!pinst->rt_proc)
		return -ENOMEM;

	prt = &(pprops->rt_agent);

	strcpy(proc_name, prt->name);
	prt->proc = proc_mkdir(proc_name, pinst->rt_proc);
	if (!prt->proc)
		return -ENOMEM;

	entry = proc_create_data("protection_info", 0, prt->proc,
				&ngi_rt_pm_info_proc_fops, prt);
	if (!entry)
		goto err1;

	return 0;
err1:
	remove_proc_entry(proc_name, NULL);
	return -ENOMEM;
}

static int ltq_ngi_enumerate(struct ngi_inst *pinst)
{
	int ia_count = 0, ta_count = 0, ngi_ta_count = 0, ngi_ia_count = 0;
	u32 initial_comp_addr;
	u32 initial_read_pm_addr;
	u32 initial_write_pm_addr;
	u32 initial_addr_match_addr;
	u32 initial_rt_read_pm_addr;
	u32 initial_rt_write_pm_addr;
	u32 comp_code;
	int i, table_index, rt_table_index;
	const struct ngi_rt_core *rt_table = NULL;
	int temp_count;

	pr_debug("%s called..\n", __func__);

	/* Read the RT.component register */
	if (((ltq_ngi_r32(pinst, TREG0_RT_COMPONENT) & TREG0_RT_COMPONENT_CODE_MASK) >> TREG0_RT_COMPONENT_CODE_POS) != 0x6200)
		panic ("not an NGI segment !!\n");

	/* Read the Network, Initid, Network Control */
	pinst->props.network_rev = ltq_ngi_r32(pinst, TREG0_RT_NETWORK + 4) & 0xFFFF; /* upper 32-bits (bit 32~63) */
	pinst->props.network_id = (ltq_ngi_r32(pinst, TREG0_RT_NETWORK + 4) >> 16) & 0xFFFF; /* upper 32-bits (bit 32~63) */

	pinst->props.initid = ltq_ngi_r32(pinst, TREG0_RT_INITID_READBACK) & TREG0_RT_INITID_READBACK_INITID_MASK;
	pinst->props.timeout_base = (ltq_ngi_r32(pinst, TREG0_RT_NETWORK_CONTROL) & TREG0_RT_NETWORK_CONTROL_TIMEOUT_BASE_MASK) >> TREG0_RT_NETWORK_CONTROL_TIMEOUT_BASE_POS;
	pinst->props.clk_gate_disable = (ltq_ngi_r32(pinst, TREG0_RT_NETWORK_CONTROL + 4) & (TREG0_RT_NETWORK_CONTROL_CLOCK_GATE_DISABLE_MASK >> 32) >> (TREG0_RT_NETWORK_CONTROL_CLOCK_GATE_DISABLE_POS - 32)); /* upper 32-bits (bit 32~63) */
	pinst->props.si_ctrl_clk_gate_disable = (ltq_ngi_r32(pinst, TREG0_SI_CONTROL + 4) & (TREG0_SI_CONTROL_CLOCK_GATE_DISABLE_MASK >> 32) >> (TREG0_SI_CONTROL_CLOCK_GATE_DISABLE_POS - 32)); /* upper 32-bits (bit 32~63) */

	
	/*--------------------------------------------------------------------*/
	/* Enumerate the Target Agents */
	/*--------------------------------------------------------------------*/
	initial_comp_addr = TSSB_TA_COMPONENT;
	initial_read_pm_addr = TSSB_PM_READ_PERMISSION_0;
	initial_write_pm_addr = TSSB_PM_WRITE_PERMISSION_0;
	initial_addr_match_addr = TSSB_PM_ADDR_MATCH_1 - NGI_REGION_SIZE;

	if (pinst->inst_id == 0)
		ngi_ta_count = 15;
	else if (pinst->inst_id == 1)
		ngi_ta_count = 4;
	else if (pinst->inst_id == 2)
		ngi_ta_count = 8;
	else if (pinst->inst_id == 3)
		ngi_ta_count = 13;
	else if (pinst->inst_id == 4)
		ngi_ta_count = 16;
	else if (pinst->inst_id == 6)
		ngi_ta_count = 5;
	
	for (temp_count = 0; temp_count < ngi_ta_count; temp_count++)
	{
		pr_debug ("reading from offset: %x \n", (unsigned int) initial_comp_addr);
		/* Read the component register */
		comp_code = (ltq_ngi_r32(pinst, initial_comp_addr) & TSSB_TA_COMPONENT_CODE_MASK) >> TSSB_TA_COMPONENT_CODE_POS;
		if (comp_code == 0x6020) {
			struct ngi_ta *ta = &pinst->props.target_agents[ta_count];
			const struct ngi_ta_core *table = NULL;

			/* Read the TA.Core */
			ta->rev_code = ltq_ngi_r32(pinst, initial_comp_addr + 0x18) & TSSB_TA_CORE_REV_CODE_MASK;
			ta->core_code = (ltq_ngi_r32(pinst, initial_comp_addr + 0x18) & TSSB_TA_CORE_CORE_CODE_MASK) >> TSSB_TA_CORE_CORE_CODE_POS;
			ta->vendor_code = ltq_ngi_r32(pinst, initial_comp_addr + 0x18 + 4) & (TSSB_TA_CORE_VENDOR_CODE_MASK >> 32); /* upper 32-bits (bit 32~63) */
			
			/* Get the default table index based on the vendor code */
			table_index = ltq_lookup_ta_index(ta->core_code);
			table = &ngi_ta_core_table[table_index];
			pr_debug ("table_index = %d and core_code = %x \n", table_index, (unsigned int) (ta->core_code));

			if (table_index < 0) {
				pr_err("%s: couldn't find the TA info from the table \n", __func__);
				continue;
			}

			/* Store the name and other info */
			ta->name = table->core_name;
			ta->offset = initial_comp_addr;
			ta->pm_match_offset = initial_addr_match_addr;
			ta->pm_read_offset = initial_read_pm_addr;
			ta->pm_write_offset = initial_write_pm_addr;
			ta->pinst = pinst;

			/* Initialise the Error table based on the name */
			for (i = 0; i < LTQ_NGI_MAX_ERROR_BITS; i++) {
				if (strcmp(ngi_error_info_flag_status_0_table[pinst->inst_id][i].agent_name, ta->name) == 0)
				ngi_error_info_flag_status_0_table[pinst->inst_id][i].offset = initial_comp_addr;
			}

			for (i = 0; i < LTQ_NGI_MAX_ERROR_BITS; i++) {
				if (strcmp(ngi_error_info_flag_status_1_table[pinst->inst_id][i].agent_name, ta->name) == 0)
				ngi_error_info_flag_status_1_table[pinst->inst_id][i].offset = (initial_read_pm_addr - 0x30);
			}

			/* Store all the properties of Protection Region from the table */
			ta->num_pr = table->num_pr;
			for (i = 0; i < ta->num_pr; i++) {
				struct ngi_acl_pr *acl = &ta->acl_pr[i];
				const struct ngi_acl_pr *acl_table = &table->acl_pr[i];

				memcpy(acl, acl_table, sizeof(*acl));
				acl->pr_id = i;

				/* Program the registers with the above values */
				ltq_ngi_w32(pinst, acl->group_read_pr, (initial_read_pm_addr + NGI_REGION(i)));
				ltq_ngi_w32(pinst, acl->group_write_pr, (initial_write_pm_addr + NGI_REGION(i)));

				/* Region 0 has no match register */
				if (acl->pr_id > 0) {
					struct ngi_addr_match reg_val = ngi_build_match_value(acl);
					u32 reg_addr = initial_addr_match_addr + NGI_REGION(i);

					ltq_ngi_w32(pinst, reg_val.low, reg_addr);
					ltq_ngi_w32(pinst, reg_val.high, reg_addr + 4);
				}
			}

			/* Set the default REQ_TIMEOUT to be 4 */
			pr_debug("request timeout for TA: %s BEFORE is : %x \n", 
				 ta->name, ltq_ngi_r32(pinst, initial_comp_addr + NGI_REGION_SIZE));
			ltq_ngi_w32_mask(pinst, 0, 4 << TSSB_TA_AGENT_CONTROL_REQ_TIMEOUT_POS, (initial_comp_addr + NGI_REGION_SIZE));
			pr_debug("request timeout for TA: %s AFTER is : %x \n", 
				 ta->name, ltq_ngi_r32(pinst, initial_comp_addr + NGI_REGION_SIZE));
			ta_count++;
		}
		initial_comp_addr += NGI_COMPONENT_SIZE;
		initial_read_pm_addr += NGI_COMPONENT_SIZE;
		initial_write_pm_addr += NGI_COMPONENT_SIZE;
		initial_addr_match_addr += NGI_COMPONENT_SIZE;
	}

	pinst->props.num_ta = ta_count;

	/*--------------------------------------------------------------------*/
	/* Enumerate the Initiator Agents */
	/*--------------------------------------------------------------------*/
	initial_comp_addr = IE97W_IA_COMPONENT;
	if (pinst->inst_id == 0)
		ngi_ia_count = 13;
	else if (pinst->inst_id == 1)
		ngi_ia_count = 7;
	else if (pinst->inst_id == 2)
		ngi_ia_count = 8;
	else if (pinst->inst_id == 3)
		ngi_ia_count = 7;
	else if (pinst->inst_id == 4)
		ngi_ia_count = 1;
	else if (pinst->inst_id == 6)
		ngi_ia_count = 3;

	for (temp_count = 0; temp_count < ngi_ia_count; temp_count++) {

		/* Read the component register */
		comp_code = (ltq_ngi_r32(pinst, initial_comp_addr) & IE97W_IA_COMPONENT_CODE_MASK) >> IE97W_IA_COMPONENT_CODE_POS;
		if (comp_code == 0x6010) {
			struct ngi_ia *ia = &pinst->props.init_agents[ia_count];

			/* Read the IA.Core */
			ia->rev_code = ltq_ngi_r32(pinst, initial_comp_addr + 0x18) & IE97W_IA_CORE_REV_CODE_MASK;
			ia->core_code = (ltq_ngi_r32(pinst, initial_comp_addr + 0x18) & IE97W_IA_CORE_CORE_CODE_MASK) >> IE97W_IA_CORE_CORE_CODE_POS;
			ia->vendor_code = ltq_ngi_r32(pinst, initial_comp_addr + 0x18 + 4) & (IE97W_IA_CORE_VENDOR_CODE_MASK >> 32); /* upper 32-bits (bit 32~63) */

			/* Lookup the core code and get the name and store */
			ia->name = ltq_lookup_ia_code(ia->core_code);
			ia->offset = initial_comp_addr;
			pr_debug ("core name = %s and core_code = %x \n", ia->name, (unsigned int) (ia->core_code));

			/* Initialise the Error table based on the name */
			for (i = 0; i < LTQ_NGI_MAX_ERROR_BITS; i++) {
				if (strcmp(ngi_error_info_flag_status_0_table[pinst->inst_id][i].agent_name, ia->name) == 0)
				ngi_error_info_flag_status_0_table[pinst->inst_id][i].offset = initial_comp_addr;
			}

			for (i = 0; i < LTQ_NGI_MAX_ERROR_BITS; i++) {
				if (strcmp(ngi_error_info_flag_status_1_table[pinst->inst_id][i].agent_name, ia->name) == 0)
				ngi_error_info_flag_status_1_table[pinst->inst_id][i].offset = initial_comp_addr;
			}

			ia_count++;
			initial_comp_addr += NGI_COMPONENT_SIZE;
		}
	}

	pinst->props.num_ia = ia_count; 

	/*--------------------------------------------------------------------*/
	/* Enumerate the Register Target protection region */
	/*--------------------------------------------------------------------*/
	initial_rt_read_pm_addr  = TREG0_PM_READ_PERMISSION_0;
	initial_rt_write_pm_addr = TREG0_PM_WRITE_PERMISSION_0;

	/* Register target related stuff */
	rt_table_index = ltq_lookup_rt_index(pinst->inst_id);
	rt_table = &ngi_rt_core_table[rt_table_index];
	pr_debug ("table_index of RT = %d\n", rt_table_index);

	if (rt_table_index < 0) {
		pr_err("%s: couldn't find the RT info from the table \n", __func__);
		return -ENODEV;
	}

	/* Change the RT NETWORK Control timeout base to 4 */
	pr_debug("timeout base for TREG: %s BEFORE is : %x \n", pinst->props.rt_agent.name, ltq_ngi_r32(pinst, TREG0_RT_NETWORK_CONTROL));
	ltq_ngi_w32_mask(pinst, 0, 4 << TREG0_RT_NETWORK_CONTROL_TIMEOUT_BASE_POS, TREG0_RT_NETWORK_CONTROL);
	pr_debug("timeout base for TREG: %s AFTER is : %x \n", pinst->props.rt_agent.name, ltq_ngi_r32(pinst, TREG0_RT_NETWORK_CONTROL));

	/* Store the name and other info */
	pinst->props.rt_agent.name		= rt_table->name;
	pinst->props.rt_agent.pm_read_offset	= initial_rt_read_pm_addr;
	pinst->props.rt_agent.pm_write_offset	= initial_rt_write_pm_addr;
	pinst->props.rt_agent.pinst		= pinst;
	pinst->props.rt_agent.num_pr		= rt_table->num_pr;

	/* Save the offset in the error info table */
	for (i = 0; i < LTQ_NGI_MAX_ERROR_BITS; i++) {
		if (strcmp(ngi_error_info_flag_status_1_table[pinst->inst_id][i].agent_name, pinst->props.rt_agent.name) == 0)
		ngi_error_info_flag_status_1_table[pinst->inst_id][i].offset = (initial_rt_read_pm_addr - 0x30);
	}

	for (i = 0; i < pinst->props.rt_agent.num_pr; i++)
	{
		struct ngi_acl_pr *acl = &pinst->props.rt_agent.rt_pr[i];
		const struct ngi_acl_pr *acl_table = &rt_table->rt_pr[i];

		memcpy(acl, acl_table, sizeof(*acl));

		/* Program the registers with the above values */
		ltq_ngi_w32(pinst, acl->group_read_pr, (initial_rt_read_pm_addr + NGI_REGION(i)));
		ltq_ngi_w32(pinst, acl->group_write_pr, (initial_rt_write_pm_addr + NGI_REGION(i)));
	}

	return 0;
}

static int ltq_ngi_probe(struct platform_device *pdev)
{
	struct device_node *node = pdev->dev.of_node;
	struct resource *memres;
	static int inst_id;
	struct ngi_inst *pinstance;
	pr_debug("%s called..\n", __func__);

	/* DMA controller idx */
	if (!of_property_read_u32(node, "lantiq,ngi-inst-id", &inst_id))
		pdev->id = inst_id;
	else
		panic("Failed to get NGI instance id\n");

	if (pdev->id < 0 || pdev->id >= LTQ_NUM_NGI_INSTANCES)
		return -EINVAL;

	pinstance = &ltq_ngi_instance[pdev->id];

	memset(pinstance, 0, sizeof(*pinstance));

	pinstance->inst_id = pdev->id;
	pinstance->name = ngi_name[pinstance->inst_id];

	/* Link controller to platform device */
	pinstance->dev = &pdev->dev;
	memres = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (!memres)
		panic("Failed to get NGI resource");

	/* remap dma register range */
	pinstance->membase = devm_ioremap_resource(&pdev->dev, memres);

	if (IS_ERR(pinstance->membase))
		panic("Failed to remap NGI resource");

	pr_debug("NGI membase: %x \n", (unsigned int) (pinstance->membase));

	/* Enumerate the bus */
	ltq_ngi_enumerate(pinstance);

	/* Init the procfs for this instance */
	ngi_proc_init(pinstance);

	return 0;
}

static const struct of_device_id ltq_ngi_match[] = {
	{ .compatible = "lantiq,ngi-xrx500" },
	{},
};
MODULE_DEVICE_TABLE(of, ltq_xrx500_match);

static struct platform_driver ltq_ngi_driver = {
	.probe = ltq_ngi_probe,
	.driver = {
		.name = "ngi-xrx500",
		.owner = THIS_MODULE,
		.of_match_table = ltq_ngi_match,
	},
};

static uint32_t __init find_maximum_ram(void)
{
	struct device_node *node;
	struct property *prop;
	int prop_len;
	const __be32 *iter;
	u32 ram_size;

	node = of_find_node_by_path("/avm,ngi-protection");
	if (!node)
		goto out;

	prop = of_find_property(node, "ram-size", &prop_len);
	if (!prop)
		goto put_node;

	iter = of_prop_next_u32(prop, NULL, &ram_size);
	if (!iter)
		goto put_node;

	return ram_size;

put_node:
	of_node_put(node);
out:
	return 0;
}

static struct ngi_acl_pr* __init find_256mb_acl(void)
{
	unsigned int i,j;

	for (i = 0; i < LTQ_NUM_TARGET_AGENTS; ++i) {
		struct ngi_ta_core *core = &ngi_ta_core_table[i];

		if (core->core_code != TA_DDR_CORE_CODE)
			continue;

		for (j = 0; j < core->num_pr; ++j) {
			struct ngi_acl_pr *acl = &core->acl_pr[j];

			if (strcmp(acl->pr_name, UNATTACHED_MEMORY_256) != 0)
				continue;

			return acl;
		}
	}
	return 0;
}

static int __init ltq_ngi_add_unattached_memory_protection(void)
{
	uint32_t ram_size = find_maximum_ram();
	struct ngi_acl_pr* acl_256mb;

	pr_info("%uMB RAM attached\n", ram_size);

	switch (ram_size) {
	case 256:
		acl_256mb = find_256mb_acl();
		if (!acl_256mb) {
			pr_err("ngi: Cannot find %s\n", UNATTACHED_MEMORY_256);
			return -1;
		}
		acl_256mb->group_read_pr = PM_DDR_GROUP_NONE;
		acl_256mb->group_write_pr = PM_DDR_GROUP_NONE;
		return 0;
		break;
	case 512:
		/* Every address larger than 512MB is protected by default */
		return 0;
		break;
	default:
		pr_err("Encountered unsupported ram-size in device tree: %d\n", ram_size);
		return -1;
	}
}

static int __init ltq_ngi_init(void)
{
	int ret;

	if(ltq_ngi_add_unattached_memory_protection())
		panic("ngi: Cannot protect unattached memory\n");

	pr_debug("%s: called..\n", __func__);
	ret = platform_driver_register(&ltq_ngi_driver);
	if (ret)
		panic("ngi-xrx500: Error registering platform driver!\n");
	return ret;
}

core_initcall(ltq_ngi_init);
