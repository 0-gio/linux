#include <linux/kernel.h>
#include <linux/avm_hw_config.h>

static struct _avm_hw_config hw_config_empty[] = {
	/* GPIO Configuration */

	/* … DECT */

	/* … FPGA */

	/* … TDM */

	/* … USB */

	/* … WLAN */

	{ }
};

struct _avm_hw_config_table avm_hw_config_tables[] = {
	{
		/* FRITZ!Box 6591, Puma 7, HW233a */
		.hwrev = 233,
		.table = hw_config_empty,
	},
	{
		/* FRITZ!Box 6660, Puma 7, HW252a */
		.hwrev = 252,
		.table = hw_config_empty,
	},
	{
		/* FRITZ!Box 6690, Puma 7, HW267a */
		.hwrev = 267,
		.table = hw_config_empty,
	},
	{ }
};
EXPORT_SYMBOL(avm_hw_config_tables);
