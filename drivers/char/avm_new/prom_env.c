// SPDX-License-Identifier: GPL-2.0-only

#define pr_fmt(fmt) "[prom_env] " fmt

#include <avm/enh/prom_env.h>

#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/printk.h>

/*
 *  Retrieves the AVM Environment Variables from the Device Tree
 */
const char *prom_getenv(const char *envname)
{
	struct device_node *node;
	const char *string;

	/* Check if we have a device tree */
	if (!of_have_populated_dt()) {
		pr_err("Device Tree not populated\n");
		return NULL;
	}

	/* Go to the chosen node where the environment is stored */
	node = of_find_node_by_path("/chosen");
	if (!node) {
		pr_err("Chosen node not found\n");
		return NULL;
	}

	/* Check if the node has a property with the name specified by
	 * envname
	 */
	if (of_property_read_string(node, envname, &string)) {
		pr_err("Could not find Env '%s' in the device tree\n", envname);
		return NULL;
	}

	pr_debug("Found env %s\n", string);
	return string;

}
EXPORT_SYMBOL(prom_getenv);

