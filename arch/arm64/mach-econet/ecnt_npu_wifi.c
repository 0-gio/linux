// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

/************************************************************************
 *                  I N C L U D E S
 *************************************************************************
 */
#include <linux/module.h>
#include <linux/types.h>
#include <linux/of_platform.h>
#include <linux/platform_device.h>

#include <asm/io.h>

#include <linux/delay.h>
#include <linux/io.h>
#include <linux/of_address.h>
#include <linux/fs.h>
#include <asm/tc3162/tc3162.h>
#include <linux/interrupt.h>
#include <linux/sched.h>
#include <modules/npu/npuMboxAPI.h>
#include <modules/npu/wifi_mail.h>
#include <modules/npu/npu_test_common.h>
#include <linux/dma-mapping.h>
#include <linux/spinlock_types.h>
#include <linux/memblock.h>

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

#define NPU_TDMA_TX_PKT_BUF_SIZE (0x40000) // 4M for TDMA ring desc for text only.
#endif

/************************************************************************
 *                  D E F I N E S   &   C O N S T A N T S
 *************************************************************************
 */
#if defined(NPU_BMGR_TEST) && (!IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD))
u32 npu_pkt_buf_addr;
u32 npu_ba_node_addr;
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD)
u32 npu_pkt_buf_addr;
u32 npu_ba_node_addr;
// u32 npu_tdma_tx_pkt_buf_addr; //when TDMA tx is used with DRAM, need this var
#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
u32 npu_tx_pkt_buf_addr;
#endif
#endif

/************************************************************************
 *                  M A C R O S
 *************************************************************************
 */

/************************************************************************
 *                  D A T A   T Y P E S
 *************************************************************************
 */

/************************************************************************
 *                  STATIC VARIABLE DECLARATIONS
 *************************************************************************
 */
extern struct ecnt_npu *ecnt_npu;

/************************************************************************
 *                  E X T E R N A L   D A T A   D E C L A R A T I O N S
 *************************************************************************
 */

/************************************************************************
 *                  F U N C T I O N   D E C L A R A T I O N S
 *************************************************************************
 */

#if defined(NPU_BMGR_TEST) && (!IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD))
void npu_wifi_offload_set_pkt_buf_addr(u32 pkt_buf_addr)
{
	npu_pkt_buf_addr = pkt_buf_addr;
	printk("[%s]npu_pkt_buf_addr=%x:%x\n", __func__, npu_pkt_buf_addr, pkt_buf_addr);
	return;
}
u32 npu_wifi_offload_get_pkt_buf_addr(void)
{
	printk("[%s]npu_pkt_buf_addr=%x\n", __func__, npu_pkt_buf_addr);
	return npu_pkt_buf_addr;
}
EXPORT_SYMBOL(npu_wifi_offload_get_pkt_buf_addr);
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD)
// Reserve 16M block to save packet, and the address will be got after npu bring up.
void npu_wifi_offload_set_pkt_buf_addr(u32 pkt_buf_addr)
{
	npu_pkt_buf_addr = pkt_buf_addr;
	printk("[%s]npu_pkt_buf_addr=%x:%x\n", __func__, npu_pkt_buf_addr, pkt_buf_addr);
	return;
}
u32 npu_wifi_offload_get_pkt_buf_addr(void)
{
	printk("[%s]npu_pkt_buf_addr=%x\n", __func__, npu_pkt_buf_addr);
	return npu_pkt_buf_addr;
}
EXPORT_SYMBOL(npu_wifi_offload_get_pkt_buf_addr);

void npu_wifi_offload_set_ba_node_addr(u32 ba_node_addr)
{
	npu_ba_node_addr = ba_node_addr;
	// printk("[%s]npu_ba_node_addr=%x:%x\n", __func__, npu_ba_node_addr, ba_node_addr);
	return;
}
u32 npu_wifi_offload_get_ba_node_addr(void)
{
	// printk("[%s]npu_ba_node_addr=%x\n", __func__, npu_ba_node_addr);
	return npu_ba_node_addr;
}
EXPORT_SYMBOL(npu_wifi_offload_get_ba_node_addr);
/* when TDMA tx is used with DRAM, need these func
#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TDMA_OFFLOAD)
void npu_wifi_offload_set_tdma_tx_pkt_buf_addr(u32 pkt_buf_addr)
{
    npu_tdma_tx_pkt_buf_addr = pkt_buf_addr;
    printk("[%s]npu_tdma_tx_pkt_buf_addr=%x:%x\n", __func__, npu_tdma_tx_pkt_buf_addr, pkt_buf_addr);
    return;
}
u32 npu_wifi_offload_get_tdma_tx_pkt_buf_addr(void)
{
    printk("[%s]npu_tdma_tx_pkt_buf_addr=%x\n", __func__, npu_tdma_tx_pkt_buf_addr);
    return npu_tdma_tx_pkt_buf_addr;
}
EXPORT_SYMBOL(npu_wifi_offload_get_tdma_tx_pkt_buf_addr);
#endif
*/

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
void npu_wifi_offload_set_tx_pkt_buf_addr(u32 pkt_buf_addr)
{
	npu_tx_pkt_buf_addr = pkt_buf_addr;
	printk("[%s]npu_tx_pkt_buf_addr=%x:%x\n", __func__, npu_tx_pkt_buf_addr, pkt_buf_addr);
	return;
}
u32 npu_wifi_offload_get_tx_pkt_buf_addr(void)
{
	printk("[%s]npu_tx_pkt_buf_addr=%x\n", __func__, npu_tx_pkt_buf_addr);
	return npu_tx_pkt_buf_addr;
}
EXPORT_SYMBOL(npu_wifi_offload_get_tx_pkt_buf_addr);
#endif
#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD)
static unsigned int ecnt_npu_get_rx_buffer_size(void)
{
	unsigned int buffer_size = 0;
	buffer_size = NPU_PKT_BUF_SIZE;

	return buffer_size;
}

static unsigned int ecnt_npu_get_other_buffer_size(void)
{
	unsigned int buffer_size = 0;
	buffer_size = NPU_BA_NODE_SIZE;

	return buffer_size;
}
#else
static unsigned int ecnt_npu_get_rx_buffer_size(void)
{
	return 0;
}

static unsigned int ecnt_npu_get_other_buffer_size(void)
{
	return 0;
}

#endif

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
static unsigned int ecnt_npu_get_tx_buffer_size(void)
{
	unsigned int buffer_size = 0;
	buffer_size = NPU_TX_PKT_BUF_SIZE;

	return buffer_size;
}
/*
static unsigned int ecnt_npu_get_tx_dram_buffer_size(void)
{
	unsigned int buffer_size = 0;
	buffer_size = NPU_TDMA_TX_PKT_BUF_SIZE;

	return buffer_size;

}*/

#else
static unsigned int ecnt_npu_get_tx_buffer_size(void)
{
	return 0;
}
static unsigned int ecnt_npu_get_tx_dram_buffer_size(void)
{
	return 0;
}

#endif

void ecnt_npu_wifi_early_init(void)
{
#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	phys_addr_t npu_tx_pkt_buf_phy_addr = 0;
#endif
#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_OFFLOAD)
	phys_addr_t buffer_size = 0;
#if IS_ENABLED(CONFIG_TCSUPPORT_CPU_EN7581)
	phys_addr_t npu_pkt_buf_phy_addr = 0;
	phys_addr_t npu_ba_node_phy_addr = 0;
	buffer_size = ecnt_npu_get_rx_buffer_size();

	if (buffer_size) {
		npu_pkt_buf_phy_addr = memblock_phys_alloc_range(buffer_size, 64, 0x80000000, 0xbfffffff); // npu support phy address range ~0xbfffffff
		if (npu_pkt_buf_phy_addr) {
			memblock_reserve(npu_pkt_buf_phy_addr, buffer_size);
			npu_wifi_offload_set_pkt_buf_addr(npu_pkt_buf_phy_addr);
			printk("npu_pkt_buffer memblock_alloc:%llx,buf_size=%llx\n\r", npu_pkt_buf_phy_addr, buffer_size);
		} else {
			printk("\r\n npu_pkt_buffer memblock_alloc fail \n\r");
		}
	}

	buffer_size = ecnt_npu_get_other_buffer_size();
	if (buffer_size) {
		npu_ba_node_phy_addr = memblock_phys_alloc_range(buffer_size, 64, 0x80000000, 0xbfffffff); // npu support phy address range ~0xbfffffff
		if (npu_ba_node_phy_addr) {
			memblock_reserve(npu_ba_node_phy_addr, buffer_size);
			npu_wifi_offload_set_ba_node_addr(npu_ba_node_phy_addr);
			printk("npu_ba_node memblock_alloc:%llx,buf_size=%llx\n\r", npu_ba_node_phy_addr, buffer_size);
		} else {
			printk("\r\n npu_ba_node memblock_alloc fail \n\r");
		}
	}

	/* when TDMA tx is used with DRAM, need these func
		phys_addr_t npu_tdma_tx_pkt_buf_phy_addr = 0;
		buffer_size = 	ecnt_npu_get_tx_dram_buffer_size();
		if(buffer_size)
		{
	#if (LINUX_VERSION_CODE >= KERNEL_VERSION(5, 4, 55))
			npu_tdma_tx_pkt_buf_phy_addr = memblock_phys_alloc_range(buffer_size, 64, 0x80000000, 0xbfffffff);
	#else
			npu_tdma_tx_pkt_buf_phy_addr = memblock_alloc(buffer_size, 4);
	#endif

			if(npu_tdma_tx_pkt_buf_phy_addr)
			{
				memblock_reserve(npu_tdma_tx_pkt_buf_phy_addr, buffer_size);
				npu_wifi_offload_set_tdma_tx_pkt_buf_addr(npu_tdma_tx_pkt_buf_phy_addr);
				//printk("npu_tdma_tx_pkt_buffer 7581 memblock_alloc:%x, buf_size=%x\n\r", npu_tdma_tx_pkt_buf_phy_addr, NPU_TDMA_TX_PKT_BUF_SIZE);
			}
			else
			{
				printk("\r\n npu_tx_pkt_buffer memblock_alloc fail \n\r");
			}
		}
	*/

#if IS_ENABLED(CONFIG_TCSUPPORT_NPU_WIFI_TX)
	// printk("try alloc for tx pkt buf\n");
	buffer_size = ecnt_npu_get_tx_buffer_size();
	if (buffer_size) {
		npu_tx_pkt_buf_phy_addr = memblock_phys_alloc_range(buffer_size, 64, 0x80000000, 0xbfffffff);

		if (npu_tx_pkt_buf_phy_addr) {
			memblock_reserve(npu_tx_pkt_buf_phy_addr, buffer_size);
			npu_wifi_offload_set_tx_pkt_buf_addr(npu_tx_pkt_buf_phy_addr);
			printk("npu_tx_pkt_buffer 7581 memblock_alloc:%llx, buf_size=%llx\n\r", npu_tx_pkt_buf_phy_addr, buffer_size);
		} else {
			printk("\r\n npu_tx_pkt_buffer memblock_alloc fail \n\r");
		}
	}

#endif
#endif
#endif
	return;
}
// EXPORT_SYMBOL(ecnt_npu_get_other_buffer_size);
// EXPORT_SYMBOL(ecnt_npu_get_rx_buffer_size);
// EXPORT_SYMBOL(ecnt_npu_get_tx_buffer_size);
// EXPORT_SYMBOL(ecnt_npu_get_tx_dram_buffer_size);
EXPORT_SYMBOL(ecnt_npu_wifi_early_init);
