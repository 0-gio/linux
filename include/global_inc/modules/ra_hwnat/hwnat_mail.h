// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2024 AIROHA Inc
 */

#ifndef HWNAT_MAIL_H_
#define HWNAT_MAIL_H_

#include <modules/npu/wifi_mail_type.h>
#include <modules/npu/npuMboxAPI.h>
#include <linux/dma-mapping.h>
#include <linux/netdevice.h>
#include "hwnat_mail_type.h"

extern struct device *get_ecnt_npu_dev(void);
extern int host_notify_npuMbox(npuMboxInfo_t *mboxInfo);
extern unsigned long int hwnat_mailbox_vir_addr, hwnat_mailbox_phy_addr;

#define HWNAT_MAILBOX_DEBUG_MODE 0
#if HWNAT_MAILBOX_DEBUG_MODE
#define HWNAT_MAILBOX_DBG_PRINT(fmt, ...) printk("[DBG] " fmt, ##__VA_ARGS__)
#else
#define HWNAT_MAILBOX_DBG_PRINT(fmt, ...)
#endif

static inline int HWNAT_MAIL_API_SET_WAIT_HWNAT_INIT(hwnat_init_variable_t hwnat_init_arg)
{
	npuMboxInfo_t mboxInfo;
	struct device *dev = NULL;
	HWNAT_MAIL_Data_t *in_data;
	unsigned long int pa = 0, va = 0;
	int ret = 0;

	HWNAT_MAILBOX_DBG_PRINT("%s start\n", __func__);
	/*just only get vaild dev*/
	if ((dev = (struct device *)get_ecnt_npu_dev()) == NULL) {
		printk("\nget_ecnt_npu_dev failed\n");
		return ret;
	}
	va = (unsigned long int)dma_alloc_coherent(dev, sizeof(HWNAT_MAIL_Data_t), (void *)&pa, (GFP_ATOMIC | __GFP_NOWARN | GFP_DMA));
	if (!va) {
		printk("%s [ERROR] dma allocate failed\n", __func__);
		return ret;
	}
	in_data = (HWNAT_MAIL_Data_t *)va;
	memset(&mboxInfo, 0, sizeof(npuMboxInfo_t));
	memset(in_data, 0, sizeof(HWNAT_MAIL_Data_t));
	in_data->funcType = SET_WAIT;
	in_data->funcId = HWNAT_MAIL_FUNCTION_SET_WAIT_HWNAT_INIT;
	in_data->hwnat_mail_private.hwnat_init_var.tcsupport_cds_val = hwnat_init_arg.tcsupport_cds_val;
	in_data->hwnat_mail_private.hwnat_init_var.tcsupport_xpon_hal_api_ng_val = hwnat_init_arg.tcsupport_xpon_hal_api_ng_val;
	in_data->hwnat_mail_private.hwnat_init_var.tcsupport_wan_xsi_val = hwnat_init_arg.tcsupport_wan_xsi_val;
	in_data->hwnat_mail_private.hwnat_init_var.tcsupport_ct_joyme4_val = hwnat_init_arg.tcsupport_ct_joyme4_val;
	in_data->hwnat_mail_private.hwnat_init_var.gPpeType = hwnat_init_arg.gPpeType;
	in_data->hwnat_mail_private.hwnat_init_var.g_wan_mode = hwnat_init_arg.g_wan_mode;
	in_data->hwnat_mail_private.hwnat_init_var.ae_wan_sel = hwnat_init_arg.ae_wan_sel;
	in_data->hwnat_mail_private.hwnat_init_var.tcsupport_max_packet_2000_val = hwnat_init_arg.tcsupport_max_packet_2000_val;

	mboxInfo.core_id = CORE0;
	mboxInfo.func_id = MFUNC_HWNAT;
	mboxInfo.virtAddr = va;
	mboxInfo.physAddr = pa & 0xffffffff;
	mboxInfo.len = sizeof(HWNAT_MAIL_Data_t);
	mboxInfo.flags.isBlockingMode = 1;
	mboxInfo.blockTimeout = 10000; /* 100ms */
	mboxInfo.cb = NULL;

	ret = host_notify_npuMbox(&mboxInfo);

	if (va) {
		dma_free_coherent(dev, sizeof(HWNAT_MAIL_Data_t), (void *)va, pa);
	}
	if (ret != 1) {
		printk("%s fail! \n", __func__);
		return ret;
	}

	HWNAT_MAILBOX_DBG_PRINT("%s end\n", __func__);
	return ret;
}
static inline int HWNAT_MAIL_API_SET_WAIT_HWNAT_DEINIT(void)
{
	npuMboxInfo_t mboxInfo;
	struct device *dev = NULL;
	HWNAT_MAIL_Data_t *in_data;
	unsigned long int pa = 0, va = 0;
	int ret = 0;

	HWNAT_MAILBOX_DBG_PRINT("%s start\n", __func__);
	/*just only get vaild dev*/
	if ((dev = (struct device *)get_ecnt_npu_dev()) == NULL) {
		printk("\nget_ecnt_npu_dev failed\n");
		return ret;
	}
	va = (unsigned long int)dma_alloc_coherent(dev, sizeof(HWNAT_MAIL_Data_t), (void *)&pa, (GFP_ATOMIC | __GFP_NOWARN | GFP_DMA));
	if (!va) {
		printk("%s [ERROR] dma allocate failed\n", __func__);
		return ret;
	}
	in_data = (HWNAT_MAIL_Data_t *)va;
	memset(&mboxInfo, 0, sizeof(npuMboxInfo_t));
	memset(in_data, 0, sizeof(HWNAT_MAIL_Data_t));
	in_data->funcType = SET_WAIT;
	in_data->funcId = HWNAT_MAIL_FUNCTION_SET_WAIT_HWNAT_DEINIT;

	mboxInfo.core_id = CORE0;
	mboxInfo.func_id = MFUNC_HWNAT;
	mboxInfo.virtAddr = va;
	mboxInfo.physAddr = pa & 0xffffffff;
	mboxInfo.len = sizeof(HWNAT_MAIL_Data_t);
	mboxInfo.flags.isBlockingMode = 1;
	mboxInfo.blockTimeout = 10000; /* 100ms */
	mboxInfo.cb = NULL;

	ret = host_notify_npuMbox(&mboxInfo);

	if (va) {
		dma_free_coherent(dev, sizeof(HWNAT_MAIL_Data_t), (void *)va, pa);
	}
	if (ret != 1) {
		printk("%s fail! \n", __func__);
		return ret;
	}

	HWNAT_MAILBOX_DBG_PRINT("%s end\n", __func__);
	return ret;
}

static inline int HWNAT_MAIL_API_SET_WAIT_HWNAT_API(_hwnat_set_func_id func_id, unsigned long int mailbox_data, unsigned long int data_size)
{
	npuMboxInfo_t mboxInfo;
	HWNAT_MAIL_Data_t *in_data;
	int ret = 0;

	HWNAT_MAILBOX_DBG_PRINT("%s start\n", __func__);
	if (!hwnat_mailbox_vir_addr || !hwnat_mailbox_phy_addr) {
		printk("[FAIL] NULL Address\n");
		return ret;
	}

	in_data = (HWNAT_MAIL_Data_t *)hwnat_mailbox_vir_addr;
	memset(&mboxInfo, 0, sizeof(npuMboxInfo_t));
	memset(in_data, 0, sizeof(HWNAT_MAIL_Data_t));

	in_data->funcType = SET_WAIT;
	in_data->funcId = HWNAT_MAIL_FUNCTION_SET_WAIT_API;
	in_data->hwnat_mail_private.hwnat_set_api.func_id = func_id;
	in_data->hwnat_mail_private.hwnat_set_api.data_size = data_size;
	HWNAT_MAILBOX_DBG_PRINT("%s mailbox_data is %x\n", __func__, mailbox_data);
	in_data->hwnat_mail_private.hwnat_set_api.hwnat_mailbox_data = (unsigned int)mailbox_data;
	HWNAT_MAILBOX_DBG_PRINT("%s mailbox_data in structure is %x\n", __func__, in_data->hwnat_mail_private.hwnat_get_api.hwnat_mailbox_data);

	mboxInfo.core_id = CORE0;
	mboxInfo.func_id = MFUNC_HWNAT;
	mboxInfo.virtAddr = hwnat_mailbox_vir_addr;
	mboxInfo.physAddr = (unsigned int)hwnat_mailbox_phy_addr;
	mboxInfo.len = sizeof(HWNAT_MAIL_Data_t);
	mboxInfo.flags.isBlockingMode = 1;
	mboxInfo.blockTimeout = 10000; /* 100ms */
	mboxInfo.cb = NULL;

	ret = host_notify_npuMbox(&mboxInfo);

	HWNAT_MAILBOX_DBG_PRINT("%s end\n", __func__);

	if (ret != 1) {
		printk("%s fail! \n", __func__);
		return ret;
	}

	HWNAT_MAILBOX_DBG_PRINT("%s end\n", __func__);
	return ret;
}

#endif
