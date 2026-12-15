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

#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD)
// Reserve 16M block to save packet, and NPU will get the address after npu bring up
#if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_INODE)
#define NPU_PKT_BUF_SIZE (0x2e00000)
#else
#if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_MT7990)
#define NPU_PKT_BUF_SIZE (0x2c00000)
#elif IS_ENABLED(CONFIG_TCSUPPORT_WLAN_MT7992) || IS_ENABLED(CONFIG_TCSUPPORT_WLAN_MT7993)
#if IS_ENABLED(CONFIG_TCSUPPORT_MEMORY_SHRINK_V2)
#define NPU_PKT_BUF_SIZE (0x1964000) // 13000 skb node
#else
#define NPU_PKT_BUF_SIZE (0x2c00000)
#endif
#else
#define NPU_PKT_BUF_SIZE (0x1600000)
#endif
#endif
#define NPU_BA_NODE_SIZE (0x200000)
	phys_addr_t npu_pkt_buf_phy_addr = 0;
	phys_addr_t npu_ba_node_phy_addr = 0;
	npu_pkt_buf_phy_addr = memblock_phys_alloc_range(NPU_PKT_BUF_SIZE, 64, 0x80000000, 0xbfffffff); // npu support phy address range ~0xbfffffff
	if (npu_pkt_buf_phy_addr) {
		memblock_reserve(npu_pkt_buf_phy_addr, NPU_PKT_BUF_SIZE);
		npu_wifi_offload_set_pkt_buf_addr(npu_pkt_buf_phy_addr);
		printk("npu_pkt_buffer memblock_alloc:%x,buf_size=%x\n\r", npu_pkt_buf_phy_addr, NPU_PKT_BUF_SIZE);
	} else {
		printk("\r\n npu_pkt_buffer memblock_alloc fail \n\r");
	}
	npu_ba_node_phy_addr = memblock_phys_alloc_range(NPU_BA_NODE_SIZE, 64, 0x80000000, 0xbfffffff); // npu support phy address range ~0xbfffffff
	if (npu_ba_node_phy_addr) {
		memblock_reserve(npu_ba_node_phy_addr, NPU_BA_NODE_SIZE);
		npu_wifi_offload_set_ba_node_addr(npu_ba_node_phy_addr);
		printk("npu_ba_node memblock_alloc:%x,buf_size=%x\n\r", npu_ba_node_phy_addr, NPU_BA_NODE_SIZE);
	} else {
		printk("\r\n npu_ba_node memblock_alloc fail \n\r");
	}

/* when TDMA tx is used with DRAM, need these func
#define NPU_TDMA_TX_PKT_BUF_SIZE (0x40000) //4M for TDMA ring desc for text only.
	phys_addr_t npu_tdma_tx_pkt_buf_phy_addr = 0;

	npu_tdma_tx_pkt_buf_phy_addr = memblock_phys_alloc_range(NPU_TDMA_TX_PKT_BUF_SIZE, 64, 0x80000000, 0xbfffffff);

	if(npu_tdma_tx_pkt_buf_phy_addr)
	{
		memblock_reserve(npu_tdma_tx_pkt_buf_phy_addr, NPU_TDMA_TX_PKT_BUF_SIZE);
		npu_wifi_offload_set_tdma_tx_pkt_buf_addr(npu_tdma_tx_pkt_buf_phy_addr);
		//printk("npu_tdma_tx_pkt_buffer 7581 memblock_alloc:%x, buf_size=%x\n\r", npu_tdma_tx_pkt_buf_phy_addr, NPU_TDMA_TX_PKT_BUF_SIZE);
	}
	else
	{
		printk("\r\n npu_tx_pkt_buffer memblock_alloc fail \n\r");
	}
*/
#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
// for eagle project -- Geo Yang
#if IS_ENABLED(CONFIG_TCSUPPORT_WLAN_MT7990)
#define NPU_TX_PKT_BUF_SIZE (0x3a00000) // 58M(2048*(16384+8192+4096) due to token queue mechanism)
#else
#if IS_ENABLED(CONFIG_TCSUPPORT_MEMORY_SHRINK_V2)
#define NPU_TX_PKT_BUF_SIZE (0x1a2c000) // 26M(> 2048*(4096+2048+512)*2 due to token queue mechanism)
#else
#define NPU_TX_PKT_BUF_SIZE (0x3a00000) // 58M(2048*(16384+8192+4096) due to token queue mechanism)
#endif
#endif
	// #define NPU_TX_PKT_BUF_SIZE (0x3000000)
	//  4096 : tdma rx ring desc num
	//  2048 : buffer for tdma rx
	//  1024 : tx slow path buffer
	//  *2   : since there are 2 rings
	//  2048 : pkt size
	phys_addr_t npu_tx_pkt_buf_phy_addr = 0;
	// printk("try alloc for tx pkt buf\n");
	npu_tx_pkt_buf_phy_addr = memblock_phys_alloc_range(NPU_TX_PKT_BUF_SIZE, 64, 0x80000000, 0xbfffffff);

	if (npu_tx_pkt_buf_phy_addr) {
		memblock_reserve(npu_tx_pkt_buf_phy_addr, NPU_TX_PKT_BUF_SIZE);
		npu_wifi_offload_set_tx_pkt_buf_addr(npu_tx_pkt_buf_phy_addr);
		printk("npu_tx_pkt_buffer 7581 memblock_alloc:%x, buf_size=%x\n\r", npu_tx_pkt_buf_phy_addr, NPU_TX_PKT_BUF_SIZE);
	} else {
		printk("\r\n npu_tx_pkt_buffer memblock_alloc fail \n\r");
	}
#endif
#endif
#endif
}

#endif
