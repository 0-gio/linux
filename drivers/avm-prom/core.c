#include <linux/module.h>
#include <linux/env.h>

size_t wlan_dect_config_get_len(struct wlan_dect_config * const c)
{
	return c ? be16_to_cpu(c->Len) : 0;
}

MODULE_AUTHOR("AVM GmbH");
MODULE_DESCRIPTION("AVM PROM access");
MODULE_LICENSE("GPL");
