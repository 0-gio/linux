#if defined(CONFIG_BCM_KF_MMC_OOPS)
// SPDX-License-Identifier: GPL-2.0
/*
 * MMC Oops/Panic Looger
 *
 * Author: Carlos Soto <carlos.soto@broadcom.com>
 *
 * Copyright 2023 (c) Broadcom Corporation
 */


#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/kmsg_dump.h>
#include <linux/slab.h>
#include <linux/mmc/mmc.h>
#include <linux/mmc/host.h>
#include <linux/mmc/card.h>
#include <linux/scatterlist.h>
#include <linux/platform_device.h>
#include <linux/mmc/core.h>
#include <linux/slab.h>
#include <linux/moduleparam.h>
#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/errno.h>
#include <linux/hdreg.h>
#include <linux/kdev_t.h>
#include <linux/blkdev.h>
#include <linux/mutex.h>
#include <linux/scatterlist.h>
#include <linux/string_helpers.h>
#include <linux/delay.h>
#include <linux/capability.h>
#include <linux/compat.h>
#include <linux/pm_runtime.h>
#include <linux/mmc/ioctl.h>
#include <linux/mmc/sd.h>
#include <linux/uaccess.h>
#include <linux/file.h>
#include "core.h"
#include "host.h"


/* TODO Unify the oops header, mmtoops, ramoops, mmcoops */
#define OOPS_MMC_DUMP_SIGNATURE "BRCM-OOPS-DUMP-MMC"
#define OOPS_MMC_DUMP_HDR_LENGTH \
	((sizeof(OOPS_MMC_DUMP_SIGNATURE))-1+(sizeof(unsigned long)))
static char *dump_mark =
	"================================";
static char *dump_start_str =
	"PREVIOUS_KERNEL_OOPS_DUMP_START";
static char *dump_end_str =
	"PREVIOUS_KERNEL_OOPS_DUMP_END";

/* At a time how many blocks we read or write */
#define OOPS_MMC_NUM_RW_BLOCKS   128
#define OOPS_MMC_INVALID 0xFFFFFFFF

/* Since kmsgs oops segments are dumped in reverse chronolgical order everytime
 * kmsg_dump_get_buffer is called, we need to write oops records backwards starting
 * from end of kmsg buffer to the start. This define controls whether the oops
 * dump is stored in correct chronological order. Disable this define if we need
 * fastest possible panic write and bootup performance.
 */
#define OOPS_MMC_ALIGN_CHRONO		1
#if OOPS_MMC_ALIGN_CHRONO
/* This define controls whether the chronologically correct final oops trace in flash
 * will be aligned to the START of the oops partition. Enabling this define will result
 * in extra processing in the panic write where we determine beforehand how much space is
 * needed in flash for the full trace. Disabling this define would result in a
 * chronologically correct oops trace in flash that is aligned to the END of the oops
 * partition, this may resuilt in increased boot times as the code will need to
 * traverse more of the oops partition to reach the start of the trace
 */
#define OOPS_MMC_ALIGN_CHRONO_SOP	1
#endif

/* Enable debug logs */
#define OOPS_MMC_DEBUG		0

static struct platform_device *dummy;
static struct oops_mmc_platform_data *dummy_data;

static char mmcdev[80];
module_param_string(mmcdev, mmcdev, 80, 0400);
MODULE_PARM_DESC(mmcdev,
		"Name or path of the MMC block device to use");

static unsigned long partition_start_block = OOPS_MMC_INVALID;
module_param(partition_start_block, ulong, 0400);
MODULE_PARM_DESC(partition_start_block,
		"partition start block to dump the panic");

static unsigned long partition_size = OOPS_MMC_INVALID;
module_param(partition_size, ulong, 0400);
MODULE_PARM_DESC(partition_size,
		"size of the partition to dump the panic");

static unsigned long mmc_blksz = OOPS_MMC_INVALID;
module_param(mmc_blksz, ulong, 0400);
MODULE_PARM_DESC(mmc_blksz,
		"each block size of MMC, usually 512");

static char *dump_file_path;
module_param(dump_file_path, charp, 0400);
MODULE_PARM_DESC(dump_file_path,
		"Dump the panics to file instead of console");

static char *dump_to_console;
module_param(dump_to_console, charp, 0400);
MODULE_PARM_DESC(dump_to_console,
		"Specify whether to dump to console or not");

static unsigned long rw_blocks = OOPS_MMC_NUM_RW_BLOCKS;
module_param(rw_blocks, ulong, 0400);
MODULE_PARM_DESC(rw_blocks,
		"record size for MMC OOPS in blocks (default 128)");

static struct oops_mmc_context {
	struct kmsg_dumper	dump;
	struct mmc_card		*card;
	/* start block address to dump*/
	unsigned long		start_block_addr;
	/* max blocks available to dump */
	unsigned long		max_block_count;
	/* each MMC block size */
	unsigned long		mmc_blksz;
	/* Total bytes that we write or read each time */
	unsigned long		num_rw_bytes;
	char				*buff;
} mmc_oops_context;


struct oops_mmc_platform_data {
	struct platform_device	*pdev;
	char			*mmcdev;
	unsigned long		partition_start_block;
	unsigned long		partition_size;
	unsigned long		mmc_blksz;
	char			*dump_file_path;
	char			*dump_to_console;
};

enum oops_mmc_op {
	OOPS_MMC_READ = 0,
	OOPS_MMC_WRITE,
	OOPS_MMC_PANIC_WRITE,
};

static inline bool is_mmc_ongoing_tfr(struct mmc_host *host)
{
	struct mmc_request *ongoing_mrq = READ_ONCE(host->ongoing_mrq);

	/*
	 * If there is an ongoing transfer, wait for the command line to become
	 * available.
	 */
	if (ongoing_mrq && !completion_done(&ongoing_mrq->cmd_completion))
		return true;

	return false;
}

static void oops_mmc_panic_read_write(struct oops_mmc_context *cxt,
	char *buf, unsigned long start, int num_blocks, enum oops_mmc_op op)
{
	struct mmc_card *card = cxt->card;
	struct mmc_host *host = card->host;
	struct mmc_request mrq;
	struct mmc_command cmd;
	struct mmc_command stop;
	struct mmc_command sbc;
	struct mmc_data data;
	struct scatterlist sg;
	atomic_t oops_thread_lock_abort;
	int ret;
	int blks_left, num_blocks_tx, max_single_trans_blks;
	char *buf_ptr;
	static int host_claimed;

	memset(&mrq, 0, sizeof(struct mmc_request));
	memset(&cmd, 0, sizeof(struct mmc_command));
	memset(&stop, 0, sizeof(struct mmc_command));
	memset(&sbc, 0, sizeof(struct mmc_command));
	memset(&data, 0, sizeof(struct mmc_data));

	mrq.cmd = &cmd;
	mrq.data = &data;
	mrq.stop = &stop;

	/* If in panic write, force mmc core to NOT wait for completion
	 * by using the cap_cmd_during_tfr to basically trick the
	 * core into thinking that we are sending a simple CAP command
	 * which doesn't require any waiting for completion
	 */
	if (op == OOPS_MMC_PANIC_WRITE)
		mrq.cap_cmd_during_tfr = true;
	else
		mrq.cap_cmd_during_tfr = false;

	max_single_trans_blks = host->max_req_size / cxt->mmc_blksz;
	blks_left = num_blocks;
	buf_ptr = buf;

	/* If host has been claimed by anyone, we want to skip the lock aqcuiring
	 * code when claiming the host. This avoids a deadlock if the host was claimed
	 * by a process which crashed and we end up calling schedule to wait for it
	 */
	if (op == OOPS_MMC_PANIC_WRITE  && !host_claimed) {
		atomic_set(&oops_thread_lock_abort, host->claimed);
		ret = __mmc_claim_host(host, NULL, &oops_thread_lock_abort);
		host_claimed = 1;
	} else {
		ret = __mmc_claim_host(host, NULL, NULL);
	}
#if OOPS_MMC_DEBUG
	pr_info("%s: op:%d bytes:%d @ addr:0x%08x\n", __func__,
		(int)op, num_blocks, (unsigned int)start);
#endif

	while (blks_left) {
		/* Do not exceed linux's maximum single transaction limit */
		if (blks_left > max_single_trans_blks)
			num_blocks_tx = max_single_trans_blks;
		else
			num_blocks_tx = blks_left;

#if OOPS_MMC_DEBUG
		pr_info("%s: max %d blks_left %d blks_tx %d bufp:%p\n", __func__,
			max_single_trans_blks, blks_left, num_blocks_tx, buf_ptr);
#endif

		data.blksz = cxt->mmc_blksz;
		data.blocks = num_blocks_tx;
		data.sg = &sg;
		data.sg_len = 1;

		data.sg_count = 0;
		data.host_cookie = 0;
		data.bytes_xfered = 0;
		data.error = 0;

		sg_init_one(&sg, buf_ptr, (cxt->mmc_blksz * num_blocks_tx));

		if (op == OOPS_MMC_READ) {
			if (data.blocks == 1)
				cmd.opcode = MMC_READ_SINGLE_BLOCK;
			else
				cmd.opcode = MMC_READ_MULTIPLE_BLOCK;
			data.flags = MMC_DATA_READ;
		} else {
			if (data.blocks == 1)
				cmd.opcode = MMC_WRITE_BLOCK;
			else
				cmd.opcode = MMC_WRITE_MULTIPLE_BLOCK;
			data.flags = MMC_DATA_WRITE;
		}

		cmd.arg = start;
		cmd.flags = MMC_RSP_R1 | MMC_CMD_ADTC;

		if (data.blocks == 1) {
			mrq.stop = NULL;
		} else {
			stop.opcode = MMC_STOP_TRANSMISSION;
			stop.arg = 0;
			stop.flags = MMC_RSP_R1B | MMC_CMD_AC;
		}

		/* Add SBC for panic write */
		if (op == OOPS_MMC_PANIC_WRITE) {
			/* Prepare SBC (CMD23) Set block count with forced programming (24) bit set
			 * Note that this will not work if AUTOCMD23 is not enabled, which happens
			 * when SDMA is enabled.In that case we will need to manually issue a WRITE
			 * after the SBC, and this will need to be done in the sdhci layer
			 */
			sbc.opcode = MMC_SET_BLOCK_COUNT;
			sbc.arg = data.blocks | (1 << 24);
			sbc.flags = MMC_RSP_R1 | MMC_CMD_AC;
			mrq.sbc = &sbc;
		}

		/* If in panic write, make sure no other transaction is going on */
		if (op == OOPS_MMC_PANIC_WRITE && is_mmc_ongoing_tfr(host)) {
			pr_err("oops_mmc_panic_write[%d] not possible due to ongoing tfr!\n",
			       __LINE__);
		} else {
			mmc_wait_for_req(host, &mrq);

			if (cmd.error || data.error) {
				pr_err("oops_mmc_panic_%s[%d] %s error %d\n",
				       (op == OOPS_MMC_READ) ? "read" : "write", __LINE__,
				       cmd.error ? "cmd" : "data",
				       cmd.error ? cmd.error : data.error);
			}

			/* Manually complete the request when in panic */
			if (op == OOPS_MMC_PANIC_WRITE)
				mmc_request_done(host, &mrq);
		}

		/* Reduce our remaining blocks, increment address */
		blks_left -= num_blocks_tx;
		start += num_blocks_tx;
		buf_ptr += cxt->mmc_blksz * num_blocks_tx;

		/* a delay to ensure command finishes */
		mdelay(10);
	}

	if (!ret)
		mmc_release_host(host);
}

static void oops_mmc_do_dump(struct kmsg_dumper *dumper,
			enum kmsg_dump_reason reason)
{
	struct oops_mmc_context *cxt =
		container_of(dumper, struct oops_mmc_context, dump);
	char *buff = cxt->buff;
	bool rc = true;
	size_t header_size, text_length = 0;
	int read_cnt = 0, blks_avail = 1, i = 0;
	struct kmsg_dump_iter iter;
	unsigned long block_addr, total_bytes = 0;
	unsigned int text_length_hdr;

	if (preemptible()) {
		pr_info("%s: called from non-atomic context!...\n", __func__);
		return;
	}

	kmsg_dump_rewind(&iter);

	/* Add Dump signature and
	 * block size before kernel log
	 */
	memset(buff, '\0', cxt->num_rw_bytes);

	/* Write dump signature */
	memcpy(buff, OOPS_MMC_DUMP_SIGNATURE, strlen(OOPS_MMC_DUMP_SIGNATURE));
	header_size = strlen(OOPS_MMC_DUMP_SIGNATURE) + sizeof(int);

	buff = (char *)cxt->buff + header_size;
	read_cnt = cxt->num_rw_bytes - header_size;

#if OOPS_MMC_ALIGN_CHRONO
#if OOPS_MMC_ALIGN_CHRONO_SOP
	/* Determine how many rw_blocks sets will be needed to hold the entire oops trace */
	rc = kmsg_dump_get_buffer(&iter, false, buff, read_cnt, &text_length);
	while (rc && i < cxt->max_block_count / rw_blocks) {
		rc = kmsg_dump_get_buffer(&iter, false, buff, read_cnt, &text_length);
		if (text_length)
			i++;
	}

	/* Set the start address towards the end of the required space. The oops trace
	 * will then be assembled in reverse with the NEWEST trace data being placed
	 * at the end of the required storage space, resulting in a final trace that
	 * is chronologically correct and ALIGNED with the START of the oops partition
	 */
	block_addr = cxt->start_block_addr + (i * rw_blocks);
	kmsg_dump_rewind(&iter);
#else
	/* Set start address to END of oops partition. Final trace will be in proper
	 * chronoligical order, but NOT ALIGNED with START of partition.
	 */
	block_addr = cxt->start_block_addr + cxt->max_block_count - rw_blocks;
#endif
#else
	/* Start writing to flash from the start of oops partition. This will result
	 * in a reversed log, with the NEWEST rw_blocks sized oops trace being written
	 * before the OLDEST rw_blocks sized oops trace. Trace will be aligned to START
	 * of oops partition
	 */
	block_addr = cxt->start_block_addr;
#endif

	/* Start fetching kmsgs */
	for (i = 0; i < cxt->max_block_count && blks_avail &&
	     block_addr >= cxt->start_block_addr; i += rw_blocks) {
		rc = kmsg_dump_get_buffer(&iter, false, buff, read_cnt, &text_length);
		if (!rc)
			blks_avail = 0;

		total_bytes += (unsigned long)text_length;
		if (text_length) {
#if OOPS_MMC_DEBUG
			pr_info("%s: writing to MMC = %lu bytes\n", __func__,
				(unsigned long)text_length);
#endif
			/* Write the segment length */
			text_length_hdr = (unsigned int)text_length;
			memcpy((char *)cxt->buff + strlen(OOPS_MMC_DUMP_SIGNATURE),
			       &text_length_hdr, sizeof(int));

			/* Write segment to flash */
			oops_mmc_panic_read_write(cxt, cxt->buff, block_addr,
						  rw_blocks, OOPS_MMC_PANIC_WRITE);
		}
#if OOPS_MMC_ALIGN_CHRONO
		block_addr -= rw_blocks;
#else
		block_addr += rw_blocks;
#endif
	}
	pr_err("%s: read %lu bytes from the kmsg dump\n", __func__, total_bytes);
}

static int oops_mmc_probe(struct platform_device *pdev)
{
	struct oops_mmc_platform_data *pdata = pdev->dev.platform_data;
	struct oops_mmc_context *context = &mmc_oops_context;
	int err = -EINVAL;
	int i;
	char *buf;
	int text_len = 0;
	loff_t pos = 0;
	struct file *file = NULL;
	char marker_string[200] = "";
	int found_hdr = 0;
	unsigned long total_bytes = 0;

	if (!pdata) {
		pr_err("%s: No platform data. Error!\n", __func__);
		return -EINVAL;
	}

	if (pdata->mmcdev == NULL) {
		pr_err("%s: mmcdev is NULL\n", __func__);
		return err;
	}

	context->mmc_blksz = pdata->mmc_blksz;
	context->start_block_addr = pdata->partition_start_block;
	context->max_block_count = (pdata->partition_size)/(pdata->mmc_blksz);
	context->num_rw_bytes = (rw_blocks * context->mmc_blksz);
	context->card = mmc_blk_dev_to_card(pdata->mmcdev);

	if (context->card == NULL) {
		pr_err("%s: card is NULL\n", __func__);
		return err;
	}

	/* Check for host support of SBC cmd (CMD23) */
	if (!mmc_host_cmd23(context->card->host)) {
		pr_err("%s: Host doesn't support CMD23! return error!\n", __func__);
		return err;
	}

	if (mmc_card_mmc(context->card))
		pr_info("%s: enabling for MMC..\n", __func__);
	else if (mmc_card_sd(context->card)) {
		/* Check for sd card support of SBC cmd (CMD23) */
		if (context->card->scr.cmds & SD_SCR_CMD23_SUPPORT) {
			pr_info("%s: enabling for SD card..\n", __func__);
		} else {
			pr_err("%s: SD card doesn't support CMD23! return error!\n", __func__);
			return err;
		}
	} else {
		pr_err("%s: Not and SD or MMC! return error!\n", __func__);
		return err;
	}

	pr_info("%s: partition_start_block=0x%lx, mmc_blksz=0x%lx, max_blocks=%lu\n",
		__func__, context->start_block_addr,
		context->mmc_blksz, context->max_block_count);

	/* Allocate min io size buffer to be used in do_dump */
	context->buff = kmalloc(context->num_rw_bytes, GFP_KERNEL);
	if (context->buff == NULL) {
		err = -EINVAL;
		goto kmalloc_failed;
	}

	context->dump.dump = oops_mmc_do_dump;
	err = kmsg_dump_register(&context->dump);
	if (err) {
		pr_err("%s: registering kmsg dumper failed\n", __func__);
		goto kmsg_dump_register_failed;
	}

	if (pdata->dump_file_path) {
		pr_info("%s: dump_file_path = %s\n", __func__,
			pdata->dump_file_path);
	} else if ((pdata->dump_to_console) &&
			((!strcmp(pdata->dump_to_console, "n")) ||
			(!strcmp(pdata->dump_to_console, "no"))))
		pr_info("%s: dump_to_console=no,OEM has own script", __func__);
	else
		pr_info("%s: If any panic, it will be dumped to console\n",
			__func__);

	buf = (char *)context->buff;

	/* Search for first log segment */
	for (i = 0; i < context->max_block_count; i += rw_blocks) {
		oops_mmc_panic_read_write(context, buf, context->start_block_addr + i,
					  1, OOPS_MMC_READ);
		if (!strncmp(OOPS_MMC_DUMP_SIGNATURE, buf, strlen(OOPS_MMC_DUMP_SIGNATURE))) {
			found_hdr = 1;
			break;
		}
	}

	/* We found a log segment */
	if (found_hdr) {
		sprintf(marker_string, "\n%s%s%s\n", dump_mark, dump_start_str,
			dump_mark);
		pr_err("%s", marker_string);

		if (pdata->dump_file_path) {
			file = filp_open(pdata->dump_file_path, O_WRONLY | O_CREAT, 0644);
			if (IS_ERR(file)) {
				pr_err("%s: cannot open %s, dump to console only\n",
				       __func__, pdata->dump_file_path);
				file = NULL;
			} else {
				kernel_write(file, marker_string,
					     strlen(marker_string), &pos);
				pos = pos + strlen(marker_string);
			}
		} else if ((pdata->dump_to_console) &&
			((!strcmp(pdata->dump_to_console, "n")) ||
			(!strcmp(pdata->dump_to_console, "no")))) {
			pr_info("%s:OEM has own script to read!\n",
				__func__);
			pr_err("\n%s%s%s\n", dump_mark,
				dump_end_str, dump_mark);
			return 0;
		}

		/* Process log contents */
		for (; i < context->max_block_count; i += rw_blocks) {
			oops_mmc_panic_read_write(context, buf,
				(context->start_block_addr+i),
				rw_blocks, OOPS_MMC_READ);
			if (strncmp(OOPS_MMC_DUMP_SIGNATURE, buf,
				    strlen(OOPS_MMC_DUMP_SIGNATURE))) {
				break;
			}
			memcpy(&text_len, &buf[strlen(OOPS_MMC_DUMP_SIGNATURE)],
						sizeof(int));
			buf = buf+strlen(OOPS_MMC_DUMP_SIGNATURE)+sizeof(int);

			if ((text_len == 0) || (text_len > context->num_rw_bytes)) {
				pr_info("%s:Invalid text length[%d]\n",
					__func__, text_len);
				break;
			}
#if OOPS_MMC_DEBUG
			pr_info("%s: printing text length = %d\n",
				__func__, text_len);
#endif

			if (file) {
				kernel_write(file, buf, text_len, &pos);
				pos = pos+text_len;
				total_bytes += text_len;
			} else {
				char *ptr = buf;
				char *line;

				while ((line = strsep(&ptr, "\n")) != NULL)
					pr_info("%s\n", line);
			}
			buf = (char *)context->buff;
		}
		sprintf(marker_string, "\n%s%s%s\n", dump_mark, dump_end_str,
			dump_mark);

		if (file) {
			kernel_write(file, marker_string,
				strlen(marker_string), &pos);
			pos = pos+strlen(marker_string);
			pr_info("%s: %lu bytes of panic data dumped to the file [%s]\n",
				__func__, total_bytes, pdata->dump_file_path);
		}
		pr_err("%s", marker_string);

		/* Clear log from flash */
		buf = (char *)context->buff;
		memset(buf, '\0', context->num_rw_bytes);
		for (i = 0; i < context->max_block_count; i += rw_blocks) {
			oops_mmc_panic_read_write(context, buf,
				(context->start_block_addr+i),
				rw_blocks, OOPS_MMC_WRITE);
		}

		if (file)
			filp_close(file, NULL);
	}

	return 0;

kmsg_dump_register_failed:
	kfree(context->buff);
	context->buff = NULL;
kmalloc_failed:
	return err;

}

static int oops_mmc_remove(struct platform_device *pdev)
{
	struct oops_mmc_context *cxt = &mmc_oops_context;

	if (kmsg_dump_unregister(&cxt->dump) < 0)
		pr_err("%s: could not unregister kmsg dumper\n", __func__);
	kfree(cxt->buff);
	cxt->buff = NULL;
	return 0;
}

static struct platform_driver oops_mmc_driver = {
	.remove			= __exit_p(oops_mmc_remove),
	.probe                  = oops_mmc_probe,
	.driver			= {
		.name		= "oops_mmc",
		.owner		= THIS_MODULE,
	},
};

static int __init oops_mmc_init(void)
{
	int ret;

	ret = platform_driver_probe(&oops_mmc_driver, oops_mmc_probe);
	if (ret == -ENODEV) {
		/*
		 * If we didn't find a platform device, we use module parameters
		 * building platform data on the fly.
		 */
		pr_info("platform device not found, using module parameters\n");

		if (strlen(mmcdev) == 0) {
			pr_err("%s: mmc device (mmcdev=name) must be supplied\n",
			      __func__);
			return -EINVAL;
		}

		if (partition_start_block == OOPS_MMC_INVALID ||
				partition_size == OOPS_MMC_INVALID ||
				mmc_blksz == OOPS_MMC_INVALID){
			pr_err("%s : Invalid module params\n", __func__);
			return -EINVAL;
		}

		dummy_data = kzalloc(sizeof(struct oops_mmc_platform_data),
					GFP_KERNEL);
		if (!dummy_data)
			return -ENOMEM;

		dummy_data->mmcdev = mmcdev;
		dummy_data->partition_start_block = partition_start_block;
		dummy_data->partition_size = partition_size;
		dummy_data->mmc_blksz = mmc_blksz;
		dummy_data->dump_file_path = dump_file_path;
		dummy_data->dump_to_console = dump_to_console;
		dummy = platform_create_bundle(&oops_mmc_driver, oops_mmc_probe,
			NULL, 0, dummy_data,
			sizeof(struct oops_mmc_platform_data));
		if (IS_ERR(dummy)) {
			ret = PTR_ERR(dummy);
			kfree(dummy_data);
		} else
			ret = 0;
	}
	return ret;

}
static void __exit oops_mmc_exit(void)
{
	kfree(dummy_data);
	dummy_data = NULL;
	platform_device_unregister(dummy);
	platform_driver_unregister(&oops_mmc_driver);
	dummy = NULL;
}

MODULE_IMPORT_NS(VFS_internal_I_am_really_a_filesystem_and_am_NOT_a_driver);
module_init(oops_mmc_init);
module_exit(oops_mmc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("BROADCOM");
MODULE_DESCRIPTION("MMC Oops/Panic Looger");

#endif /* CONFIG_BCM_KF_MMC_OOPS */
