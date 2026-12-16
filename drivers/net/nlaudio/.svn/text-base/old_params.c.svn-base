#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>

#define NOTRACE
#include "old_nlaudio_i.h"

static int internal_drain = 0;
static int random_sid = 0;
static int testmode = 0;
/*-----------------------------------------------------------------------------* \
 * Access to module parameter
\*-----------------------------------------------------------------------------*/
int nla_getparam_internal_drain(void)
{
	return internal_drain;
}

int nla_getparam_testmode(void)
{
	return testmode;
}

int nla_getparam_random_sid(void)
{
	return random_sid;
}

module_param(internal_drain, int, S_IRUGO | S_IWUSR);
module_param(random_sid, bool, S_IRUGO | S_IWUSR);
module_param(testmode, int, S_IRUGO | S_IWUSR);
