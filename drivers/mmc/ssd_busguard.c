#include <linux/kernel.h>
#include <linux/module.h>
#include "ssd_debug.h"


int ssd_busSeize(int ClientID)
{
	PDEBUG("entering %s()\n" , __FUNCTION__ );
	PDEBUG("exiting %s\n",__FUNCTION__);
	return 0;
}


int ssd_busReSeize(int ClientID)
{
	PDEBUG("entering %s()\n" , __FUNCTION__ );
	PDEBUG("exiting %s\n",__FUNCTION__);
	return 0;
}


int ssd_busRelease(int ClientID)
{
	PDEBUG("entering %s()\n" , __FUNCTION__ );
	PDEBUG("exiting %s\n",__FUNCTION__);
	return 0;
}

EXPORT_SYMBOL(ssd_busSeize);
EXPORT_SYMBOL(ssd_busReSeize);
EXPORT_SYMBOL(ssd_busRelease);

