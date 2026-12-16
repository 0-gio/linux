/* SPDX-License-Identifier: GPL-2.0+ */
#include <linux/arm-smccc.h>
#include <linux/module.h>

#include <avm/rte/avm_tz.h>
#include <avm/rte/avm_gic.h>
#include <avm/rte/avm_gic_fiq.h>

#ifndef __RTE_GIC__
#define __RTE_GIC__

#ifdef CONFIG_AVM_FASTIRQ_TZ
static inline uint32_t rte_gicc_read(uint32_t offset)
{
	struct arm_smccc_res res;

	arm_smccc_1_1_smc(AVM_SMC_GICC_READ, offset, &res);
	return res.a0;
}

static inline uint32_t rte_gicd_read(uint32_t offset)
{
	struct arm_smccc_res res;

	arm_smccc_1_1_smc(AVM_SMC_GICD_READ, offset, &res);
	return res.a0;

}

static inline void rte_gicc_write(uint32_t offset, uint32_t data)
{
	arm_smccc_1_1_smc(AVM_SMC_GICC_WRITE, offset, data, NULL);
}

static inline void rte_gicd_write(uint32_t offset, uint32_t data)
{
	arm_smccc_1_1_smc(AVM_SMC_GICD_WRITE, offset, data, NULL);
}

static inline void rte_init_gic_lower(void)
{
}

static inline bool rte_gic_lower_ready(void)
{
	return true;
}
#else
extern uint32_t rte_gicc_read(uint32_t offset);
extern uint32_t rte_gicd_read(uint32_t offset);

extern void rte_gicc_write(uint32_t offset, uint32_t data);
extern void rte_gicd_write(uint32_t offset, uint32_t data);

extern void rte_init_gic_lower(void);
extern bool rte_gic_lower_ready(void);
#endif

#endif
