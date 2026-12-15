/* Nota bene: avm-prom/prom-getenv-tffs.c is only for early development, as
 * it uses the TFFS function avm_urlader_env_get_value() which does not work
 * properly before mtd and TFFS initialisation is complete.
 */
#include <linux/module.h>
#include <linux/slab.h>
#include <avm/tffs/tffs.h>

#warning prom_getenv() is using TFFS to access urlader environment; \
	PLEASE PROVIDE A DIFFERENT prom_getenv() IMPLEMENTATION!

char *prom_getenv(char *var)
{
	static char value[URLADER_ENV_VALUE_MAX];
	int ret;

	if (!var)
		return NULL;

	ret = avm_urlader_getenv(var, value, sizeof(value));
	if (ret)
		return NULL;

	return value;
}
EXPORT_SYMBOL(prom_getenv);

MODULE_AUTHOR("AVM GmbH");
MODULE_DESCRIPTION("AVM prom_getenv() via TFFS (for development only)");
MODULE_LICENSE("GPL");
