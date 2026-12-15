// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */
#ifndef _LINUX_ECNT_ARCH_ARM64_MM_H
#define _LINUX_ECNT_ARCH_ARM64_MM_H

#include "scu/ecnt_npu.h"
extern unsigned int ecnt_qdma_lan_get_buffer_size(void);
extern unsigned int ecnt_qdma_wan_get_buffer_size(void);
extern void ecnt_qdma_lan_set_buffer_base(phys_addr_t buffer_base);
extern void ecnt_qdma_wan_set_buffer_base(phys_addr_t buffer_base);
extern void ecnt_ppe_set_buffer_base(phys_addr_t buffer_base);

static inline void __init ecnt_arm_memblock_init_inline_hook(void)
{
	phys_addr_t buffer_size = 0;
	phys_addr_t qdma_res_phy_addr = 0;
	phys_addr_t ppe_res_phy_addr = 0;

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	/* Reserve QDMA LAN buffer */
	buffer_size = ecnt_qdma_lan_get_buffer_size();
	printk("QDMA LAN buffer_size = 0x%llx\n", buffer_size);
	if (buffer_size) {
		/* Fix alloc memory in 0x80000000 ~ 0xffffffff because
		    1. DMA only recognize phy addr 0x00000000 ~ 0xffffffff.
		    2. DRAM start at 0x80000000.
		*/
		qdma_res_phy_addr = memblock_phys_alloc_range(buffer_size, (64 << 10), 0x80000000, 0xffffffff);
		printk("qdma_lan_res_phy_addr = 0x%llx\n", qdma_res_phy_addr);
		if (qdma_res_phy_addr) {
			memblock_reserve(qdma_res_phy_addr, buffer_size);
			ecnt_qdma_lan_set_buffer_base(qdma_res_phy_addr);
		} else {
			printk("\r\n qdma_lan_buffer memblock_alloc fail \n\r");
		}
	} else {
		printk("\r\n qdma_lan_buffer_size get fail \n\r");
	}
	/* Reserve QDMA WAN buffer */
	buffer_size = ecnt_qdma_wan_get_buffer_size();
	printk("QDMA WAN buffer_size = 0x%llx\n", buffer_size);
	if (buffer_size) {
		/* Fix alloc memory in 0x80000000 ~ 0xffffffff because
		    1. DMA only recognize phy addr 0x00000000 ~ 0xffffffff.
		    2. DRAM start at 0x80000000.
		*/

		qdma_res_phy_addr = memblock_phys_alloc_range(buffer_size, (64 << 10), 0x80000000, 0xffffffff);
		printk("qdma_wan_res_phy_addr = 0x%llx\n", qdma_res_phy_addr);
		if (qdma_res_phy_addr) {
			memblock_reserve(qdma_res_phy_addr, buffer_size);
			ecnt_qdma_wan_set_buffer_base(qdma_res_phy_addr);
		} else {
			printk("\r\n qdma_wan_buffer memblock_alloc fail \n\r");
		}
	} else {
		printk("\r\n qdma_wan_buffer_size get fail \n\r");
	}
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	/* Reserve PPE buffer */
	buffer_size = 64 * 1024 * 80;
	if (buffer_size) {
		/* Fix alloc memory in 0x80000000 ~ 0xffffffff because
		    1. DMA only recognize phy addr 0x00000000 ~ 0xffffffff.
		    2. DRAM start at 0x80000000.
		*/
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
		ppe_res_phy_addr = memblock_phys_alloc_range(buffer_size, 64, 0x80000000, 0xffffffff);
#else
		ppe_res_phy_addr = memblock_phys_alloc(buffer_size, (64 << 10));
#endif
		printk("ppe_res_phy_addr = 0x%llx\n", ppe_res_phy_addr);
		if (ppe_res_phy_addr) {
			memblock_reserve(ppe_res_phy_addr, buffer_size);
			ecnt_ppe_set_buffer_base(ppe_res_phy_addr);
		} else {
			printk("\r\n ppe_buffer memblock_alloc fail \n\r");
		}
	} else {
		printk("\r\n ppe_buffer_size get fail \n\r");
	}
#endif

#if defined(NPU_BMGR_TEST) && (!IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD))
#define TEST_NPU_PKT_BUF_SIZE (0X1600000)
	phys_addr_t test_npu_pkt_buf_phy_addr = 0;
	phys_addr_t test_npu_pkt_buf_phy_addr_1 = 0;
	test_npu_pkt_buf_phy_addr = memblock_phys_alloc_range(TEST_NPU_PKT_BUF_SIZE, 64, 0x80000000, 0xbfffffff); // npu support phy address range ~0xbfffffff
	test_npu_pkt_buf_phy_addr_1 = memblock_phys_alloc_range(TEST_NPU_PKT_BUF_SIZE, 64, 0x80000000, 0xbfffffff); // npu support phy address range ~0xbfffffff
	if (test_npu_pkt_buf_phy_addr) {
		memblock_reserve(test_npu_pkt_buf_phy_addr, TEST_NPU_PKT_BUF_SIZE);
		npu_wifi_offload_set_pkt_buf_addr(test_npu_pkt_buf_phy_addr);
		printk(" [NPU_BMGR_TEST] test_npu_pkt_buffer memblock_alloc:%x,buf_size=%x\n\r", test_npu_pkt_buf_phy_addr, TEST_NPU_PKT_BUF_SIZE);
	} else {
		printk("\r\n[NPU_BMGR_TEST] test_npu_pkt_buffer memblock_alloc fail \n\r");
	}

	if (test_npu_pkt_buf_phy_addr_1) {
		memblock_reserve(test_npu_pkt_buf_phy_addr_1, TEST_NPU_PKT_BUF_SIZE);
		npu_wifi_offload_set_pkt_buf_addr(test_npu_pkt_buf_phy_addr_1);
		printk(" [NPU_BMGR_TEST] test_npu_pkt_buffer_1 memblock_alloc:%x,buf_size=%x\n\r", test_npu_pkt_buf_phy_addr_1, TEST_NPU_PKT_BUF_SIZE);
	} else {
		printk("\r\n[NPU_BMGR_TEST] test_npu_pkt_buffer_1 memblock_alloc fail \n\r");
	}
#endif
	ecnt_npu_wifi_early_init();
}

#endif
