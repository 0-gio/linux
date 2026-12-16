// SPDX-License-Identifier: GPL-2.0-only

#include <linux/etherdevice.h>
#include <linux/kernel.h>
#include <linux/of.h>
#include <linux/of_net.h>
#include <linux/version.h>

#include <avm/mac_address.h>

struct device_node *
avm_find_mac_address_node(struct device_node *from, u32 type)
{
	for (from = of_find_node_with_property(from, "avm,mac-name"); from;
	     from = of_find_node_with_property(from, "avm,mac-name")) {
		u32 dt_type;

		if (type == AVM_MAC_ADDR_TYPE_ANY)
			return from;
		if (of_property_read_u32(from, "avm,mac-type", &dt_type))
			continue;
		if (type == dt_type)
			return from;
	}

	return NULL;
}
EXPORT_SYMBOL(avm_find_mac_address_node);

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 13, 0)
#define compat_of_get_mac_address of_get_mac_address
#else
static inline int
compat_of_get_mac_address(struct device_node *np, u8 *mac)
{
	const void *mac_dt = of_get_mac_address(np);

	/* Return values of of_get_mac_address():
	 * - a potentially-null pointer before 5.2,
	 * - a valid pointer or ERR_PTR from 5.2 to 5.12,
	 * - an errno since 5.13.
	 */
	if (IS_ERR_OR_NULL(mac_dt))
		return -ENODEV;

	memcpy(mac, mac_dt, ETH_ALEN);
	return 0;
}
#endif

static int
chosen_get_mac_address(const char *name, u8 buf[ETH_ALEN])
{
	const char *c_tmpstr;
	struct device_node *np;

	np = of_find_node_by_path("/chosen");
	if (!np)
		return -ENODEV;

	if (of_property_read_string(np, name, &c_tmpstr))
		return -ENODEV;

	if (!mac_pton(c_tmpstr, buf))
		return -EINVAL;

	if (!is_valid_ether_addr(buf))
		return -EINVAL;

	return 0;
}

int
avm_get_mac_address(const char *name, u8 buf[ETH_ALEN])
{
	struct device_node *np;

	avm_for_each_mac_address_node (np, AVM_MAC_ADDR_TYPE_ANY) {
		const char *prop;

		prop = of_get_property(np, "avm,mac-name", NULL);
		if (!prop)
			continue;

		if (!strcmp(prop, name))
			return compat_of_get_mac_address(np, buf);
	}

	/* Fallback for the legacy scheme with MAC addr in urlader */
	if (of_find_node_with_property(NULL, "avm,mac-legacy"))
		return chosen_get_mac_address(name, buf);

	return -ENODEV;
}
EXPORT_SYMBOL(avm_get_mac_address);
