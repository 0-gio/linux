#include "pal.h"
#include <linux/module.h>
#include <linux/spinlock.h>

/* Reset API */
/* bk: die Reset API werden in pal_sysResetCtrl.c exportiert */ 
/* EXPORT_SYMBOL(PAL_sysResetCtrl);
EXPORT_SYMBOL(PAL_sysGetResetStatus);
EXPORT_SYMBOL(PAL_sysSystemReset);
EXPORT_SYMBOL(PAL_sysGetSysLastResetStatus);
*/

/* Power API */
/*
EXPORT_SYMBOL(PAL_sysPowerCtrl);
EXPORT_SYMBOL(PAL_sysGetPowerStatus);
EXPORT_SYMBOL(PAL_sysSetGlobalPowerMode);
EXPORT_SYMBOL(PAL_sysGetGlobalPowerMode);
*/

/* Clock API */
/*
EXPORT_SYMBOL(PAL_sysClkcSetFreq);
EXPORT_SYMBOL(PAL_sysClkcGetFreq);
*/

/* Cache API */
/*
EXPORT_SYMBOL(PAL_sysCacheInvalidate);
EXPORT_SYMBOL(PAL_sysCacheFlush);
EXPORT_SYMBOL(PAL_sysCacheFlushAndInvalidate);
*/

/* Wakeup API */
/*
EXPORT_SYMBOL(PAL_sysWakeupCtrl);
*/
