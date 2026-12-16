/*----------------------------------------------------------------------
 * File Name:      mem_utils.c
 *----------------------------------------------------------------------
 This file is provided under a dual BSD/GPLv2 license.  When using or
 redistributing this file, you may do so under either license.

 GPL LICENSE SUMMARY

 Copyright(c) 2005-2018 Intel Corporation. All rights reserved.

 This program is free software; you can redistribute it and/or modify
 it under the terms of version 2 of the GNU General Public License as
 published by the Free Software Foundation.

 This program is distributed in the hope that it will be useful, but
 WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with this program; if not, write to the Free Software
 Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 The full GNU General Public License is included in this distribution
 in the file called LICENSE.GPL.

 Contact Information:
 Intel Corporation

 2200 Mission College Blvd.
 Santa Clara, CA  97052

 BSD LICENSE

 Copyright(c) 2015-2018 Intel Corporation. All rights reserved.
 All rights reserved.

 Redistribution and use in source and binary forms, with or without
 modification, are permitted provided that the following conditions
 are met:

 * Redistributions of source code must retain the above copyright
 notice, this list of conditions and the following disclaimer.
 * Redistributions in binary form must reproduce the above copyright
 notice, this list of conditions and the following disclaimer in
 the documentation and/or other materials provided with the
 distribution.
 * Neither the name of Intel Corporation nor the names of its
 contributors may be used to endorse or promote products derived
 from this software without specific prior written permission.

 THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 */
#include <linux/kernel.h>
#include <asm/io.h>
#include <asm/cacheflush.h>
#include <linux/netip_mem_util.h>
#include <linux/netip_subsystem.h>
#include <linux/avalanche/generic/cppi41_hw_mbox_if.h>
#include <linux/avalanche/puma7/puma7_npcpu_appcpu_defs.h>
#include <linux/hw_mbox_defs.h>
#include <linux/hw_mailbox.h>
#include "netip_subsystem_config.h"

/*************************************************************************/
/*      Define                                                          */
/*************************************************************************/
#define CACHE_LINE_SIZE 64

/* following address are for debug use will be removed in final solution */
/* After final solution following address range will go in exact map for descriptors in shared memory */

/* MMIO information for Atom only configuration */
#define NPCPU_DESCRIPTOR_MEM_BASE (0xFC00000)
#define NPCPU_DESCRIPTOR_MEM_SIZE (0xBF00000 - 0x100000)

static unsigned long npcpu_descriptor_physical_mem_base;
static size_t npcpu_descriptor_physical_mem_size;
static void *npcpu_descriptor_virtual_mem_base;

#define NPCPU_DESCRIPTOR_MAX_PHYSICAL_MEM_SIZE  (0x10000000)

struct netip_mem_rgion_device {
    netss_dev_t subdevice;
    volatile void *virtual_base_address;
    volatile bool ioremapped;
    unsigned long arm_start_address;
    unsigned long arm_end_address;
    char* name;
};

struct netip_mem_rgion_cppi_bPool {
    void *virtual_base_address;
    bool ioremapped;
    size_t npcpu_pool_physical_mem_size;
    unsigned long npcpu_pool_physical_mem_base;
    char* name;
};

static struct netip_mem_rgion_cppi_bPool mem_util_cppi_bPool[] =
{
    {NULL, false, 0, 0, "PAL_CPPI_PP_SHARED_RX_LOW_2KB_0_BUFFER_POOL"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_SHARED_RX_LOW_2KB_1_BUFFER_POOL"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_SHARED_RX_LOW_2KB_2_BUFFER_POOL"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_WIFI_SHARED_RX_LOW_2KB_BUFFER_POOL"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_BUFFER_POOL4"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_BUFFER_POOL5"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_BUFFER_POOL6"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_BUFFER_POOL7"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_BUFFER_POOL8"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_SHARED_RX_LOW_4KB_BUFFER_POOL"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_SHARED_RX_HIGH_BUFFER_POOL"},
    {NULL, false, 0, 0, "PAL_CPPI_PP_VOICE_DSP_BUFFER_POOL"},
};

static struct netip_mem_rgion_device mem_util_dev[] =
{
    {NETSS_DEV_PACKET_PROCESSOR1, NULL, false, 0xF3000000, 0, "NETSS_DEV_PACKET_PROCESSOR1"},
    {NETSS_DEV_PACKET_PROCESSOR2, NULL, false, 0xF9000000, 0, "NETSS_DEV_PACKET_PROCESSOR2"},
    {NETSS_DEV_GBE, NULL, false, 0xF0318000, 0, "NETSS_DEV_GBE_GENERAL"},
    {NETSS_DEV_GBE5, NULL, false, 0xF0314000, 0, "NETSS_DEV_GBE5"},
    {NETSS_DEV_GBE4, NULL, false, 0xF0310000, 0, "NETSS_DEV_GBE4"},
    {NETSS_DEV_GBE3, NULL, false, 0xF030C000, 0, "NETSS_DEV_GBE3"},
    {NETSS_DEV_GBE2, NULL, false, 0xF0308000, 0, "NETSS_DEV_GBE2"},
    {NETSS_DEV_GBE1, NULL, false, 0xF0304000, 0, "NETSS_DEV_GBE1"},
    {NETSS_DEV_GBE0, NULL, false, 0xF0300000, 0, "NETSS_DEV_GBE0"},
    {NETSS_DEV_CLK, NULL, false, 0xF00D0000, 0, "NETSS_DEV_CLK"},
    {NETSS_DEV_BOOTCFG, NULL, false, 0xF00C0000, 0, "NETSS_DEV_BOOTCFG"},
    {NETSS_DEV_TDM, NULL, false, 0xF0100000, 0, "NETSS_DEV_TDM"},
    {NETSS_DEV_TIMER0, NULL, false, 0xF0030000, 0, "NETSS_DEV_TIMER0"},
    {NETSS_DEV_TIMER1, NULL, false, 0xF0110000, 0, "NETSS_DEV_TIMER1"},
    {NETSS_DEV_TDM1, NULL, false, 0xF0120000, 0, "NETSS_DEV_TDM1"},
    {NETSS_DEV_TIMER2, NULL, false, 0xF0130000, 0, "NETSS_DEV_TIMER2"},
    {NETSS_DEV_TDM2, NULL, false, 0xF0180000, 0, "NETSS_DEV_TDM2"},
    {NETSS_DEV_VCODEC, NULL, false, 0xF00F6000, 0, "NETSS_DEV_VCODEC"},
    {NETSS_DEV_BOOT_RAM, NULL, false, 0xFFFF0000, 0, "NETSS_DEV_BOOT_RAM"},
};

/**************** Local functions Declarations*****************/
static void _netip_memmap_cleanup_bPools(void);
/*************************************************************/

int netip_memmap_init(void)
{
	int i, ret = 0, hw_mbox_ret = 0;
	netss_dev_info_t mmio_dev_info;
	u64 npcpu_rpc_phys_addr = 0;
	u64 npcpu_rpc_mem_size = 0;
	phys_addr_t max_phys_addr = 0;

	Cppi41HwMboxOffChipMemInfoReplyMsg_t off_chip_reply;
	size_t dataLen = sizeof(Cppi41HwMboxOffChipMemInfoReplyMsg_t);

	if(!netss_driver_ready()) {
		pr_err("netss driver is not ready!\n");
		return -ENODEV;
	}

	for (i = 0; i < ARRAY_SIZE(mem_util_dev); i++) {
		if (mem_util_dev[i].ioremapped) {
			/* Already mapped */
			continue;
		}
		if (netss_device_get_info(mem_util_dev[i].subdevice,
					 &mmio_dev_info)) {
			pr_err("Get device info failed for region %s\n",
					 mem_util_dev[i].name);
			ret = -EINVAL;
			continue;
		}

		mem_util_dev[i].arm_end_address =
			mem_util_dev[i].arm_start_address + mmio_dev_info.size;
		mem_util_dev[i].virtual_base_address =
			ioremap_nocache(mmio_dev_info.base, mmio_dev_info.size);

		if (mem_util_dev[i].virtual_base_address) {
			mem_util_dev[i].ioremapped = true;
		} else {
			pr_err("ioremap failed for region %s\n",
					mem_util_dev[i].name);
			ret = -ENOMEM;
		}
	}

	if (npcpu_descriptor_virtual_mem_base != NULL)
	{
		pr_info("netip_memmap_init: npcpu_descriptor_virtual_mem_base already mapped\n");
		return 0;
	}

#ifdef CONFIG_NPCPU_HARDCODED_OFFCHIP_INFO
	npcpu_descriptor_physical_mem_base = NPCPU_DESCRIPTOR_MEM_BASE;
	npcpu_descriptor_physical_mem_size = NPCPU_DESCRIPTOR_MEM_SIZE;
#else
	pr_info("netip_memmap_init: Request offChip information from NPCPU\n");

	/* Request offChip information from NPCPU */
	off_chip_reply.cmd =
		cpu_to_be32(CPPI41_HWMBOX_CMD_GET_OFFCHIP_MEM_INFO_REPLY);
	off_chip_reply.length = 0;
	off_chip_reply.off_chip_phy_addr = 0;

	if(hwMbox_isReady()) {
		pr_err("HW mailbox isn't ready yet.");
		return -ENODEV;
	}

	hw_mbox_ret = hwMbox_sendOpcode(HW_MBOX_MASTER_NP_CPU,
			NPCPU_APPCPU_HW_MBOX_TAG_CPPI41_MBX,
			(uint8_t *)&off_chip_reply,
			dataLen,
			dataLen,
			&dataLen);
	if(hw_mbox_ret) {
		pr_err("HW mailbox hwMbox_sendOpcode failed (retCode =%d).",
			hw_mbox_ret);
		return -ECOMM;
	}

	npcpu_rpc_phys_addr = be32_to_cpu(off_chip_reply.off_chip_phy_addr);
	npcpu_rpc_mem_size = be32_to_cpu(off_chip_reply.length);

	max_phys_addr = sizeof(npcpu_descriptor_physical_mem_base) > 4 ?
		U64_MAX : U32_MAX;

	if (!npcpu_rpc_phys_addr || !npcpu_rpc_mem_size  ||
	    (npcpu_rpc_mem_size > NPCPU_DESCRIPTOR_MAX_PHYSICAL_MEM_SIZE) ||
	    (npcpu_rpc_phys_addr > (max_phys_addr - npcpu_rpc_mem_size))) {
		pr_err("Offchip info is out of bounds.");
		return -EINVAL;
	}
	/* We can now absorb these addresses in their correct types */
	npcpu_descriptor_physical_mem_base = npcpu_rpc_phys_addr;
	npcpu_descriptor_physical_mem_size = npcpu_rpc_mem_size;

	pr_info("netip_memmap_init: received offChip base addr %lx len 0x%zx\n",
			npcpu_descriptor_physical_mem_base,
			npcpu_descriptor_physical_mem_size);
#endif

	npcpu_descriptor_virtual_mem_base = ioremap_nocache(
			npcpu_descriptor_physical_mem_base,
			npcpu_descriptor_physical_mem_size);
	if(!npcpu_descriptor_virtual_mem_base) {
		pr_err("NPCPU_VIRTUAL_MEM_BASE IOREMAP error \n");
		return -ENOMEM;
	}

	netss_bootcfg_init();
#ifdef CONFIG_NET_SUBSYSTEM_SNOOPED_MODE
	netss_enable_snooped_mode();
#endif

	return ret;
}
EXPORT_SYMBOL(netip_memmap_init);

int netip_memmap_cppi_bPool(unsigned int pool)
{
    int ret = 0, hw_mbox_ret = 0;
    u64 npcpu_rpc_phys_addr = 0;
    u64 npcpu_rpc_mem_size = 0;

    Cppi41HwMboxCppiBpoolMemInfoGetMsg_t   off_chip_get;
    Cppi41HwMboxCppiBpoolMemInfoReplyMsg_t *off_chip_reply;

    size_t dataLen = sizeof(Cppi41HwMboxCppiBpoolMemInfoGetMsg_t); // Size should be the same as Cppi41HwMboxCppiBpoolMemInfoReplyMsg_t

    if (mem_util_cppi_bPool[pool].virtual_base_address != NULL)
    {
        pr_info("netip_memmap_cppi_bPool: virtual_mem_base of %s already mapped\n",
                mem_util_cppi_bPool[pool].name);
        return 0;
    }
    /* Un-map other pools if mapped */
    _netip_memmap_cleanup_bPools();

    pr_info("netip_memmap_cppi_bPool: Request offChip bPool information from NPCPU\n");

    /* Request offChip information from NPCPU */
    off_chip_get.cmd = cpu_to_be32(CPPI41_HWMBOX_CMD_GET_BPOOL_MEM_INFO_REPLY);
    off_chip_get.pool = cpu_to_be32(pool);

    if(hwMbox_isReady()) {
        pr_err("HW mailbox isn't ready yet.");
        return -ENODEV;
    }

    hw_mbox_ret = hwMbox_sendOpcode(HW_MBOX_MASTER_NP_CPU,
            NPCPU_APPCPU_HW_MBOX_TAG_CPPI41_MBX,
            (uint8_t *)&off_chip_get,
            dataLen,
            dataLen,
            &dataLen);
    if(hw_mbox_ret) {
        pr_err("HW mailbox hwMbox_sendOpcode failed (retCode =%d).",
            hw_mbox_ret);
        return -ECOMM;
    }

    off_chip_reply = (Cppi41HwMboxCppiBpoolMemInfoReplyMsg_t*)(&off_chip_get); // The reply is recieved from HW mailbox

    npcpu_rpc_phys_addr = be32_to_cpu(off_chip_reply->off_chip_phy_addr);
    npcpu_rpc_mem_size = be32_to_cpu(off_chip_reply->length);

    /* We can now absorb these addresses in their correct types */

    mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_base = npcpu_rpc_phys_addr;
    mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_size = npcpu_rpc_mem_size;

    pr_info("netip_memmap_cppi_bPool: received offChip base addr %lx len 0x%zx\n",
            mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_base,
            mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_size);
    printk("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    printk("!!!!!!!!!!!!! Mapping %010dB chunk of memory for buffer pool %02d !!!!!!!!!!!!!\n",
           mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_size, pool);
    printk("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
    mem_util_cppi_bPool[pool].virtual_base_address = ioremap_nocache(
            mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_base,
            mem_util_cppi_bPool[pool].npcpu_pool_physical_mem_size);
    if(!mem_util_cppi_bPool[pool].virtual_base_address) {
        pr_err("NPCPU_VIRTUAL_MEM_BASE IOREMAP error \n");
        return -ENOMEM;
    }
    mem_util_cppi_bPool[pool].ioremapped = true;
    return ret;
}
EXPORT_SYMBOL(netip_memmap_cppi_bPool);

void netip_memmap_cleanup(void)
{
    int i;

    pr_info("cleaningup mapped descriptor memory \n");

    if(npcpu_descriptor_virtual_mem_base)
    {
        iounmap(npcpu_descriptor_virtual_mem_base);
        npcpu_descriptor_virtual_mem_base = NULL;
    }
    for (i=0; i < ARRAY_SIZE(mem_util_dev); i++) {
        if(mem_util_dev[i].ioremapped) {
            iounmap(mem_util_dev[i].virtual_base_address);
            mem_util_dev[i].ioremapped = false;
            mem_util_dev[i].virtual_base_address = NULL;
        }
    }
    _netip_memmap_cleanup_bPools();

}
EXPORT_SYMBOL(netip_memmap_cleanup);

void netip_memmap_cleanup_bPools(void)
{
    _netip_memmap_cleanup_bPools();
}
EXPORT_SYMBOL(netip_memmap_cleanup_bPools);

void *netip_mmio_to_virtual(unsigned long netip_phys_addr)
{
	unsigned long offset = 0;
	int i;

	if((netip_phys_addr >= npcpu_descriptor_physical_mem_base) &&
	   (netip_phys_addr < (npcpu_descriptor_physical_mem_base +
			       npcpu_descriptor_physical_mem_size))) {
		offset = (netip_phys_addr - npcpu_descriptor_physical_mem_base);
		pr_debug("netip_phys_addr=%lx virt_addr=%p offset=%lx\n",
			netip_phys_addr,
			npcpu_descriptor_virtual_mem_base + offset,
			offset);
		return (void *)(npcpu_descriptor_virtual_mem_base + offset);
	}
    for (i=0; i < ARRAY_SIZE(mem_util_cppi_bPool); i++)
    {
        if (!mem_util_cppi_bPool[i].ioremapped)
            continue;

        if (netip_phys_addr > mem_util_cppi_bPool[i].npcpu_pool_physical_mem_base + mem_util_cppi_bPool[i].npcpu_pool_physical_mem_size)
            continue;

        if (netip_phys_addr < mem_util_cppi_bPool[i].npcpu_pool_physical_mem_base)
            continue;

        offset = netip_phys_addr - mem_util_cppi_bPool[i].npcpu_pool_physical_mem_base;

        pr_debug("Physical to virtual (buffer pool) called netip_phys_addr=%lx virt _addr=%p offset=%lx\n",
            netip_phys_addr, (mem_util_cppi_bPool[i].virtual_base_address + offset), offset);

        return (void *)(mem_util_cppi_bPool[i].virtual_base_address + offset);

    }
	for (i=0; i < ARRAY_SIZE(mem_util_dev); i++) {

		if (!mem_util_dev[i].ioremapped)
			continue;

		if (netip_phys_addr > mem_util_dev[i].arm_end_address)
			continue;

		if (netip_phys_addr < mem_util_dev[i].arm_start_address)
			continue;

		offset = netip_phys_addr - mem_util_dev[i].arm_start_address;
		pr_debug("Physical to virtual called netip_phys_addr=%lx virt _addr=%p offset=%lx\n",
			netip_phys_addr,
			(mem_util_dev[i].virtual_base_address + offset),
			offset);
		return (void *)(mem_util_dev[i].virtual_base_address + offset);
	}

	pr_debug("%s:%d: No region found for 0x%lx, return as Kernel map instead\n", __func__, __LINE__, netip_phys_addr);
	return (void *)phys_to_virt(netip_phys_addr);
}
EXPORT_SYMBOL(netip_mmio_to_virtual);

void *netip_mmio_to_physical(void* virt_addr)
{
    unsigned long offset = 0;
    int i;

    if( (virt_addr >= npcpu_descriptor_virtual_mem_base) &&
	(virt_addr < (npcpu_descriptor_virtual_mem_base +
		      npcpu_descriptor_physical_mem_size))) {
	offset = virt_addr - npcpu_descriptor_virtual_mem_base;
	pr_debug("virt_addr=%p phys_addr=0x%lx offset=%lx\n",
				virt_addr,
				npcpu_descriptor_physical_mem_base + offset,
				offset);
        return (void*)(npcpu_descriptor_physical_mem_base + offset);
    }
    for (i=0; i < ARRAY_SIZE(mem_util_cppi_bPool); i++)
    {
        if (!mem_util_cppi_bPool[i].ioremapped)
            continue;

        if (virt_addr > mem_util_cppi_bPool[i].virtual_base_address + mem_util_cppi_bPool[i].npcpu_pool_physical_mem_size)
            continue;

        if (virt_addr < mem_util_cppi_bPool[i].virtual_base_address)
            continue;

        offset = virt_addr - mem_util_cppi_bPool[i].virtual_base_address;
        pr_debug("Virtual to physical (buffer pool called virtual address=%p phy_addr=%lu  offset=%lx\n", virt_addr, (mem_util_cppi_bPool[i].npcpu_pool_physical_mem_base + offset), offset);
        return (void*)(mem_util_cppi_bPool[i].npcpu_pool_physical_mem_base + offset);
    }
    for (i=0; i < ARRAY_SIZE(mem_util_dev); i++) {

        if (!mem_util_dev[i].ioremapped)
            continue;

        if (virt_addr > mem_util_dev[i].virtual_base_address + (mem_util_dev[i].arm_end_address - mem_util_dev[i].arm_start_address))
            continue;

        if (virt_addr < mem_util_dev[i].virtual_base_address)
            continue;

        offset = virt_addr - mem_util_dev[i].virtual_base_address;
        pr_debug("Virtual to physical called virtual address=%p phy_addr=%lu  offset=%lx\n", virt_addr, (mem_util_dev[i].arm_start_address + offset) , offset);
        return (void*)(mem_util_dev[i].arm_start_address + offset);
    }

    pr_debug("%s:%d: No region found for 0x%p, return as Kernel map instead\n", __func__, __LINE__, virt_addr);
    return (void*)virt_to_phys(virt_addr);
}
EXPORT_SYMBOL(netip_mmio_to_physical);

void cache_flush_buffer(void *bufptr, int size)
{
	clflush_cache_range(bufptr, size);
}
EXPORT_SYMBOL(cache_flush_buffer);

/* Un-map regions which were mapped for CPPI buffer pools*/
static void _netip_memmap_cleanup_bPools(void)
{
    int i;

    pr_info("cleaningup mapped buffer pools memory \n");

    for (i=0; i < ARRAY_SIZE(mem_util_cppi_bPool); i++)
    {
        if(mem_util_cppi_bPool[i].ioremapped)
        {
            iounmap(mem_util_cppi_bPool[i].virtual_base_address);
            mem_util_cppi_bPool[i].ioremapped = false;
            mem_util_cppi_bPool[i].virtual_base_address = NULL;
        }
    }
}
