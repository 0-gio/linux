// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright 2025 AVM GmbH <fritzbox_info@avm.de>
 */

#define pr_fmt(fmt) "i2c-avalanche: " fmt

#include <linux/platform_device.h>
#include <linux/i2c.h>
#include <linux/regmap.h>
#include <linux/delay.h>
#include <linux/units.h>
#include <linux/bitfield.h>

#ifdef CONFIG_NET_SUBSYSTEM
#include <linux/netip_subsystem.h>
#include <linux/netip_mem_util.h>
#include <linux/avalanche/generic/pal_sys.h>
#else
#include <asm-arm/arch-avalanche/generic/pal_sys.h>
#endif

/* VBUS clock on Puma, as inferred by testing with the i2c controller */
#define AVALANCHE_I2C_VBUS_CLK    (25 * HZ_PER_MHZ)
#define AVALANCHE_I2C_CLK         (400 * HZ_PER_KHZ)
#define AVALANCHE_I2C_XFER_TIMEOUT_MSECS 2

/*
 * We have no working interrupt on puma (or at least we don't know it),
 * so we need to poll.
 *
 * For this, estimate xfer time: 20 i2c clock cycles per one-byte xfer
 * take 50us.  This holds up pretty well in practice.
 */
#define AVALANCHE_I2C_XFER_USECS 50
/* Polling interval once estimated xfer time has passed */
#define AVALANCHE_I2C_XFER_POLL_USECS 4

#define AVALANCHE_I2C_REG_XFER        0x00 /* "Data Reg High" in the datasheet */
#define AVALANCHE_I2C_REG_DATA_WRITE  0x04 /* "Data Reg Low" */
#define AVALANCHE_I2C_REG_CONFIG      0x08 /* "Configuration" */
#define AVALANCHE_I2C_REG_DATA_READ   0x0c /* "Read Data" */
#define AVALANCHE_I2C_REG_VBUS_CLKDIV 0x10 /* "Clock divider" */
#define AVALANCHE_I2C_REGS_SIZE       0x14

/* Xfer bits */
#define AVALANCHE_I2C_XFER_WRITE     0x0200
#define AVALANCHE_I2C_XFER_READ      0x0300
#define AVALANCHE_I2C_XFER_END_BURST 0x0400

/* Configuration bits */
#define AVALANCHE_I2C_CFG_SPIKE_FILTR_MASK 0x7000
#define AVALANCHE_I2C_CFG_INT_EN           0x0001

/* Data-read bits */
#define AVALANCHE_I2C_ERR            0x8000
#define AVALANCHE_I2C_XFER_COMPLETE  0x4000 /* "interrupt bit" */
#define AVALANCHE_I2C_BUSY           0x2000 /* "write allowed" */
#define AVALANCHE_I2C_DATA_READ_MASK 0x00ff

struct avalanche_i2c {
	struct i2c_adapter adap;
	struct regmap *regs;
};

static u32 avalanche_i2c_func(struct i2c_adapter *adap)
{
	return I2C_FUNC_I2C | (I2C_FUNC_SMBUS_EMUL & ~I2C_FUNC_SMBUS_QUICK);
}

static int avalanche_i2c_reg_not_busy(u32 data)
{
	if (data & AVALANCHE_I2C_BUSY)
		return -EBUSY;
	return 0;
}

static int avalanche_i2c_reg_xfer_complete(u32 data)
{
	if (data & AVALANCHE_I2C_BUSY)
		return -EBUSY;
	if (data & AVALANCHE_I2C_ERR)
		return -ENXIO;
	if (data & AVALANCHE_I2C_XFER_COMPLETE)
		return 0;
	pr_debug("Unexpected xfer status: 0x%08x\n", data);
	return -EIO;
}

static int avalanche_i2c_poll(struct avalanche_i2c *i2c,
			      int (*testdata)(u32))
{
	unsigned int timeout_usec;
	u32 regdata;
	int err;

	timeout_usec = AVALANCHE_I2C_XFER_TIMEOUT_MSECS * USEC_PER_MSEC;
	err = regmap_read_poll_timeout(i2c->regs, AVALANCHE_I2C_REG_DATA_READ,
				       regdata,
				       testdata(regdata) != -EBUSY,
				       AVALANCHE_I2C_XFER_POLL_USECS,
				       timeout_usec);
	err = err ?: testdata(regdata);
	if (err) {
		struct device *dev = &i2c->adap.dev;

		dev_err(dev, "Error polling for data: %d\n", err);
		return err;
	}
	return FIELD_GET(AVALANCHE_I2C_DATA_READ_MASK, regdata);
}

static int avalanche_i2c_xfer(struct i2c_adapter *adap, struct i2c_msg *msgs, int nmsgs)
{
	struct avalanche_i2c *i2c = i2c_get_adapdata(adap);
	unsigned int xfer_wait_us;
	int data = 0, msgnum;

	/*
	 * For some reason, when passing 50us to usleep_range, on atomp7
	 * typical delays are around 100us. Less than 60us is doable, but
	 * requires specifying a max delay of 20us.
	 *
	 * Let's be generous and not attempt to hack around this; i2c is slow
	 * anyway.
	 */
	xfer_wait_us = AVALANCHE_I2C_XFER_USECS + AVALANCHE_I2C_XFER_POLL_USECS;
	for (msgnum = 0; msgnum < nmsgs; msgnum++) {
		struct i2c_msg *msg = &msgs[msgnum];
		int bytenum, rwmode;
		const __u8 *send;
		__u8 *recv;

		if (msg->flags & I2C_M_TEN)
			return -EINVAL;

		if (msg->flags & I2C_M_RD) {
			rwmode = AVALANCHE_I2C_XFER_READ;
			send = NULL;
			recv = msg->buf;
		} else {
			rwmode = AVALANCHE_I2C_XFER_WRITE;
			send = msg->buf;
			recv = NULL;
		}

		data = avalanche_i2c_poll(i2c, avalanche_i2c_reg_not_busy);
		if (data < 0)
			break;

		regmap_write(i2c->regs, AVALANCHE_I2C_REG_XFER,
			     (msg->addr & 0x7f) | rwmode);

		data = avalanche_i2c_poll(i2c, avalanche_i2c_reg_not_busy);
		if (data < 0)
			break;

		for (bytenum = 0; bytenum < msg->len; bytenum++) {
			data = send ? *send++ : 0xff;
			regmap_write(i2c->regs, AVALANCHE_I2C_REG_DATA_WRITE, data);

			usleep_range(xfer_wait_us, xfer_wait_us + 10);
			data = avalanche_i2c_poll(i2c,
						  avalanche_i2c_reg_xfer_complete);
			/*
			 * If the slave didn't ACK, the master has already
			 * stopped the transfer, and there's no point in
			 * signalling end-of-burst.
			 */
			if (data == -ENXIO)
				return data;
			if (data < 0)
				break;
			if (recv)
				*recv++ = data;
		}
		regmap_write(i2c->regs, AVALANCHE_I2C_REG_XFER,
			     (msg->addr & 0x7f) | rwmode |
			     AVALANCHE_I2C_XFER_END_BURST);
	}
	return data < 0 ? data : msgnum;
}

static const struct i2c_algorithm avalanche_i2c_algo = {
	.master_xfer   = avalanche_i2c_xfer,
	.functionality = avalanche_i2c_func,
};

#ifdef CONFIG_NET_SUBSYSTEM
static void __iomem *avalanche_i2c_get_base(struct device *dev)
{
	netss_dev_info_t mem;
	void __iomem *base;
	int err;

	/*
	 * i2c iomem is part of the NetIP pci device (and the BBU sub-device
	 * thereof), but not already mapped by the NetIP mem driver.
	 */
	err = netss_device_get_info(NETSS_DEV_I2C, &mem);
	if (err)
		return ERR_PTR(-ENODEV);

	base = devm_ioremap(dev, mem.base, mem.size);
	if (!base) {
		dev_err(dev, "Error mapping i2c registers\n");
		return ERR_PTR(-ENOMEM);
	}

	return base;
}
#else
static void __iomem *avalanche_i2c_get_base(struct device *dev)
{
	if (!devm_request_mem_region(dev, IO_VIRT2PHY(AVALANCHE_IIC_REGS_BASE),
				AVALANCHE_I2C_REGS_SIZE, "avalanche-i2c"))
		dev_err(dev, "Error reserving memory\n");
	return (void *)AVALANCHE_IIC_REGS_BASE;
}
#endif

static int __init avalanche_i2c_probe(struct platform_device *pdev)
{
	const struct regmap_config regmap_config = {
		.reg_bits = 8,
		.reg_stride = 4,
		.val_bits = 32,
		.val_format_endian = REGMAP_ENDIAN_BIG,
		.max_register = AVALANCHE_I2C_REG_VBUS_CLKDIV,
	};
	struct avalanche_i2c *i2c;
	struct i2c_adapter *adap;
	int err __maybe_unused;
	void __iomem *base;
	struct regmap *regs;

	i2c = devm_kzalloc(&pdev->dev, sizeof(*i2c), GFP_KERNEL);
	if (!i2c) {
		dev_err(&pdev->dev, "Out of memory\n");
		return -ENOMEM;
	}

#ifdef CONFIG_NET_SUBSYSTEM
	err = netip_memmap_init();
	if (err) {
		dev_err(&pdev->dev, "Error initializing NetIP memory map: %d\n", err);
		return err;
	}
#endif
	PAL_sysBootCfgCtrl_BBU_EnableAccess(BOOTCFG_BBU_ACCESCTRL_EN);
	PAL_sysResetCtrl(CRU_NUM_BBU, OUT_OF_RESET);
	PAL_sysResetCtrl(CRU_NUM_I2C, OUT_OF_RESET);

	base = avalanche_i2c_get_base(&pdev->dev);
	if (IS_ERR(base))
		return PTR_ERR(base);

	i2c->regs = regs = devm_regmap_init_mmio(&pdev->dev, base, &regmap_config);
	if (IS_ERR(regs))
		return PTR_ERR(regs);

	regmap_write(regs, AVALANCHE_I2C_REG_VBUS_CLKDIV,
		     AVALANCHE_I2C_VBUS_CLK / AVALANCHE_I2C_CLK);

	/*
	 * Although we have no usable interrupt, we need to enable interrupts
	 * for data bursting to work.
	 */
	regmap_write(regs, AVALANCHE_I2C_REG_CONFIG,
		     AVALANCHE_I2C_CFG_INT_EN |
		     FIELD_PREP(AVALANCHE_I2C_CFG_SPIKE_FILTR_MASK, 0));

	adap = &i2c->adap;
	*adap = (struct i2c_adapter) {
		.owner = THIS_MODULE,
		.class = I2C_CLASS_DEPRECATED,
		.algo  = &avalanche_i2c_algo,
		.dev   = {
			.of_node = pdev->dev.of_node,
			.parent  = &pdev->dev,
		},
	};
	snprintf(adap->name, sizeof(adap->name), "avalanche i2c");

	i2c_set_adapdata(adap, i2c);
	platform_set_drvdata(pdev, i2c);
	return i2c_add_adapter(adap);
}

static int __exit avalanche_i2c_remove(struct platform_device *pdev)
{
	struct avalanche_i2c *i2c = platform_get_drvdata(pdev);

	i2c_del_adapter(&i2c->adap);
	return 0;
}

#ifdef CONFIG_OF
static const struct of_device_id avalanche_i2c_of_match[] = {
	{
		.compatible = "avm,i2c-avalanche",
	},
	{ }
};
#endif

static struct platform_driver avalanche_i2c_driver = {
	.driver = {
		.name = "i2c-avalanche",
		.of_match_table = of_match_ptr(avalanche_i2c_of_match),
	},
	.remove = __exit_p(avalanche_i2c_remove),
};
module_platform_driver_probe(avalanche_i2c_driver, avalanche_i2c_probe);
MODULE_LICENSE("GPL v2");
