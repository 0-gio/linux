/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * Info : Driver-specific declarations of the IDT77105 driver (for
 * 		  use by driver-specific utilities
 */

/**
 *  Written 1999 by Greg Banks <gnb@linuxfan.com>. Copied from atm_suni.h. 
 */


#ifndef LINUX_ATM_ADI_H
#define LINUX_ATM_ADI_H

#include <asm/types.h>
#include <linux/types.h>
#include <linux/atmioc.h>
#include <linux/atmdev.h>
#include <linux/autoconf.h>
typedef struct
{
   int  vpi;
   int  vci;
   struct atm_qos atmap_qos;
}atm_change_qos_t;

#define NETPRO_IDMA	_IOW('a',ATMIOC_PHYPRV+2,struct atmif_sioc)	/* get stats */
#define SIOCGETATMCONN	_IOW('a',ATMIOC_PHYPRV+3,struct atmif_sioc)	/* get stats */
#define ATM_GET_ADSLLINKSTATE	_IOW('a',ATMIOC_PHYPRV+4,struct atmif_sioc)	/* get stats */
#define ATM_OAM_LOOPBACK	_IOW('a',ATMIOC_PHYPRV+5,struct atmif_sioc)	/* get stats */
#define ADSL_MON	_IOW('a',ATMIOC_PHYPRV+6,struct atmif_sioc)	/* get stats and zero */
#define ATM_STATS	_IOW('a',ATMIOC_PHYPRV+7,struct atmif_sioc)	/* get stats and zero */
#define ADSL_CMVHEX	_IOW('a',ATMIOC_PHYPRV+8,struct atmif_sioc)	/* get stats and zero */
#define ADSL_CMVS	_IOW('a',ATMIOC_PHYPRV+9,struct atmif_sioc)	/* get stats and zero */
#define ADSL_FPGAS	_IOW('a',ATMIOC_PHYPRV+10,struct atmif_sioc)	/* get stats and zero */
#define ADSL_SELECT_MODEM	_IOW('a',ATMIOC_PHYPRV+11,struct atmif_sioc)	/* get stats and zero */
#define ATM_OAM_SETLLID	_IOW('a',ATMIOC_PHYPRV+12,struct atmif_sioc)	/* get stats and zero */
#define ATM_OAM_SHOWLLID	_IOW('a',ATMIOC_PHYPRV+13,struct atmif_sioc)	/* get stats and zero */
#ifndef CONFIG_FUSIV_KERNEL_VX180_AVDSL_MODULE
#define SET_XDSL_RLY_TO_ADSL    _IOW('a',ATMIOC_PHYPRV+14,struct atmif_sioc)    /* set GPIO to connect XDSL Relay Switch to ADSL circuit */
#else
#define AVDSL_ADSL_CMDS    _IOW('a',ATMIOC_PHYPRV+14,struct atmif_sioc)    /* VX180/IFE6: All AVDSL commands like read link params, update ADSL Link status */
#endif
#define ATMAP_CHANGE_QOS        _IOW('a',ATMIOC_PHYPRV+15,struct atmif_sioc) /*To change qos parameters dynamically */
#define SET_ATM_FRAME_READ_CNT  _IOW('a',ATMIOC_PHYPRV+16,struct atmif_sioc)
#define ATM_CONFIG_FRAMELENGTH      ADSL_FPGAS

#endif
