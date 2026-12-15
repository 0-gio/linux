// SPDX-License-Identifier: GPL-2.0+
/* Copyright (c) 2025 AVM GmbH <fritzbox_info@avm.de> */

#define pr_fmt(fmt) "[qcom_wdt] " fmt

#include <linux/io.h>
#include <linux/module.h>
#include <linux/notifier.h>
#include <linux/of.h>
#include <linux/of_device.h>
#include <linux/printk.h>
#include <linux/reboot.h>
#include <linux/version.h>
#if __has_include("linux/firmware/qcom/qcom_scm.h")
#include <linux/firmware/qcom/qcom_scm.h>
#else
#include <linux/qcom_scm.h>
#endif

#include "ar7wdt_private.h"
#include "hw_fiq_generic.h"

#if (LINUX_VERSION_CODE < KERNEL_VERSION(5, 4, 0))
#define qti_scm_regsave qcom_scm_regsave
#endif

#define PSHOLD_REGISTER     0x004AB000
/* these are necessary to disable Secure Debug Image (SDI) and enable ps_hold reset */
#define QTI_SIP_SVC_RESET_DEBUG_ID       0x02000109
#define QTI_SIP_SVC_RESET_DEBUG_PARAM_ID 0x2

struct qcom_wdt {
	void __iomem *base;
	void __iomem *wdt_reset;
	void __iomem *wdt_enable;
	void __iomem *wdt_bark_time;
	void __iomem *wdt_bite_time;
};

static struct qcom_wdt wdt;

static void __iomem *ps_hold_register;
static struct notifier_block early_restart_nb;

/**
 * This is the restart handler that gets used before the qcom watchdog
 * is initialized. Therefore it gets registered in early_initcall and
 * unregistered when the watchdog is ready (see 'ar7wdt_hw_init').
 */
static int qcom_early_restart(struct notifier_block *nb,
			      unsigned long action, void *data)
{
	/* Restart message will not be displayed since its cut off by the system
	 * restart. To print this message during restart put in a sleep or wait
	 * between the printout and the writing to the PSHOLD-Register.
	 */
	pr_info("restart via ps hold\n");

	/* Writing 0 to the PSHOLD-Register triggers a restart. */
	iowrite32(0, ps_hold_register);

	return NOTIFY_DONE;
}

static int __init qcom_early_init(void)
{
	int ret;

	ps_hold_register = ioremap(PSHOLD_REGISTER, 4);

	if (!ps_hold_register) {
		pr_err("ERROR: failed mapping of ps hold register\n");
		return -ENODEV;
	}

	early_restart_nb.notifier_call = qcom_early_restart;
	ret = register_restart_handler(&early_restart_nb);

	if (ret)
		pr_err("ERROR: failed to register early restart handler\n");

	return 0;
}
early_initcall(qcom_early_init);

/**
 */
static long qcom_wdt_configure_bark_dump(void *arg)
{
	long ret = -ENOMEM;
	struct {
		unsigned int addr;
		int len;
	} cmd_buf;

	/* Area for context dump in secure mode */
	void *scm_regsave = (void *)__get_free_page(GFP_KERNEL);

	if (scm_regsave) {
		cmd_buf.addr = virt_to_phys(scm_regsave);
		cmd_buf.len = PAGE_SIZE;

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 6, 0))
		ret = qcom_scm_regsave(scm_regsave, PAGE_SIZE);
#else
		ret = qti_scm_regsave(SCM_SVC_UTIL, SCM_CMD_SET_REGSAVE,
				       scm_regsave, PAGE_SIZE);
#endif
	}

	if (ret)
		pr_err("Setting register save address failed.\n"
		       "Registers won't be dumped on a dog bite\n");
	return ret;
}

#if defined(CONFIG_ARCH_IPQ5018)
#if !defined(CONFIG_ARM64)
static __init int enable_ps_hold_reset(void)
{
	register u32 r0 asm("r0") = QTI_SIP_SVC_RESET_DEBUG_ID;
	register u32 r1 asm("r1") = QTI_SIP_SVC_RESET_DEBUG_PARAM_ID;
	register u32 r2 asm("r2") = 1; /* disable wdog debug */
	register u32 r3 asm("r3") = 0; /* disable Secure Debug Image */

	asm volatile(__asmeq("%0", "r0")
		     __asmeq("%1", "r1")
		     __asmeq("%2", "r2")
		     __asmeq("%3", "r3")
		     ".arch_extension sec\n"
		     "smc	#0	@ switch to secure world\n"
		     : "=r"(r0), "=r"(r1), "=r"(r2), "=r"(r3)
		     : "r"(r0), "r"(r1), "r"(r2), "r"(r3)
		     : "cc");

	return r0;
}
#else
static __init int enable_ps_hold_reset(void)
{
    int ret __attribute__ ((unused)) = 0;
	u64 x0 = QTI_SIP_SVC_RESET_DEBUG_ID;
	u64 x1 = QTI_SIP_SVC_RESET_DEBUG_PARAM_ID;
	u64 x2 = 1; /* disable wdog debug */
	u64 x3 = 0; /* disable Secure Debug Image */

	asm volatile(
            "add x0, xzr, %0\n"
            "add x1, xzr, %1\n"
            "add x2, xzr, %2\n"
            "add x3, xzr, %3\n"
		     "smc	#0\n"
             "add %0, xzr, x0\n"
		     : "=r"(x0), "=r"(x1), "=r"(x2), "=r"(x3)
		     : "r"(x0), "r"(x1), "r"(x2), "r"(x3)
		     : "cc");

	return (u32)x0;
}
#endif
early_initcall(enable_ps_hold_reset);
#endif

void nonsec_wdt_enable(bool enable)
{
	if (ar7wdt_hw_initialized()) {
		writel(enable, wdt.wdt_enable);
		dmb(0b1111);
	}
}

void nonsec_wdt_reset(void)
{
	if (ar7wdt_hw_initialized()) {
		writel(1, wdt.wdt_reset);
		dmb(0b1111);
	}
}

void nonsec_wdt_set_timeout(unsigned int timeout)
{
	if (ar7wdt_hw_initialized()) {
		writel_relaxed(timeout, wdt.wdt_bark_time);
		writel_relaxed(timeout * 2, wdt.wdt_bite_time);
		dmb(0b1111);
	}
}

/* MODULE INFRASTRUCTURE */
static const struct of_device_id wdt_ipq_match_table[] = {
	{ .compatible = "qcom,kpss-wdt-ipq40xx" },
	{ .compatible = "qcom,kpss-wdt-ipq807x" },
	{ .compatible = "qcom,kpss-wdt-ipq5018" },
	{ .compatible = "qcom,kpss-wdt" },
	{}
};
MODULE_DEVICE_TABLE(of, wdt_ipq_match_table);

enum wdt_reg {
	WDT_RST,
	WDT_EN,
	WDT_STS,
	WDT_BARK_TIME,
	WDT_BITE_TIME,
};

static const u32 reg_offset_data_kpss[] = {
	[WDT_RST] = 0x4,
	[WDT_EN] = 0x8,
	[WDT_STS] = 0xC,
	[WDT_BARK_TIME] = 0x10,
	[WDT_BITE_TIME] = 0x14,
};

static int wdt_ipq_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	const struct of_device_id *id;
	struct device_node *np = NULL;
	struct resource *mem;
	uint32_t val;

	id = of_match_device(wdt_ipq_match_table, dev);
	if (!id)
		goto err_out;


	np = of_find_compatible_node(NULL, NULL,
				     id->compatible);

	if (!np) {
		pr_err("[%s] ERROR dt-entry\n", __func__);
		goto err_out;
	}

	mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	wdt.base = devm_ioremap_resource(dev, mem);
	if (IS_ERR(wdt.base))
		goto err_out;


	if (!wdt.base) {
		pr_err("[%s] ERROR base\n", __func__);
		goto err_out;
	}

	if (of_property_read_u32(np, "wdt_res", &val)) {
		pr_info("[%s] using default value for wdt_res\n",
			__func__);
		wdt.wdt_reset = wdt.base + reg_offset_data_kpss[WDT_RST];
	} else {
		wdt.wdt_reset = wdt.base + val;
	}

	if (of_property_read_u32(np, "wdt_en", &val)) {
		pr_info("[%s] using default value for wdt_en\n",
			__func__);
		wdt.wdt_enable = wdt.base + reg_offset_data_kpss[WDT_EN];
	} else {
		wdt.wdt_enable = wdt.base + val;
	}

	if (of_property_read_u32(np, "wdt_bark_time", &val)) {
		pr_info("[%s] using default value for wdt_bark_time\n",
			__func__);
		wdt.wdt_bark_time = wdt.base + reg_offset_data_kpss[WDT_BARK_TIME];
	} else {
		wdt.wdt_bark_time = wdt.base + val;
	}

	if (of_property_read_u32(np, "wdt_bite_time", &val)) {
		pr_info("[%s] using default value for wdt_bite_time\n",
			__func__);
		wdt.wdt_bite_time = wdt.base + reg_offset_data_kpss[WDT_BITE_TIME];
	} else {
		wdt.wdt_bite_time = wdt.base + val;
	}

	pr_info("[%s] Wdt bark time: %d, bite time: %d\n", __func__,
		readl_relaxed(wdt.wdt_bark_time),
		readl_relaxed(wdt.wdt_bite_time));

	return generic_wdt_probe(np);

err_out:
	return -ENODEV;
}

void ar7wdt_hw_init(void)
{

	generic_ar7wdt_hw_init();

	/*--- enable watchdog dump ---*/
	work_on_cpu(0, qcom_wdt_configure_bark_dump, NULL);

}

void unregister_early_restart_nb(void)
{
	unregister_restart_handler(&early_restart_nb);
}

static int wdt_ipq_remove(struct platform_device *pdev)
{
	generic_wdt_remove();

	return 0;
}

static struct platform_driver wdt_ipq_driver = {
	.probe = wdt_ipq_probe,
	.remove = wdt_ipq_remove,
	.driver = {
		.name = "qcom,kpss-wdt-ipq",
		.of_match_table = wdt_ipq_match_table,
	},
};

static int __init wdt_ipq_init(void)
{
	return platform_driver_register(&wdt_ipq_driver);
}
core_initcall(wdt_ipq_init);

static void __exit wdt_ipq_exit(void)
{
	platform_driver_unregister(&wdt_ipq_driver);
}
module_exit(wdt_ipq_exit);
