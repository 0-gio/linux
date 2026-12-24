/*
<:copyright-BRCM:2024:DUAL/GPL:standard

   Copyright (c) 2024 Broadcom
   All Rights Reserved

Unless you and Broadcom execute a separate written software license
agreement governing use of this software, this software is licensed
to you under the terms of the GNU General Public License version 2
(the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
with the following added to such license:

   As a special exception, the copyright holders of this software give
   you permission to link this software with independent modules, and
   to copy and distribute the resulting executable under terms of your
   choice, provided that you also meet, for each linked independent
   module, the terms and conditions of the license of that module.
   An independent module is a module which is not derived from this
   software.  The special exception does not apply to any modifications
   of the software.

Not withstanding the above, under no circumstances may you combine
this software in any way with any other Broadcom software provided
under a license other than the GPL, without Broadcom's express prior
written consent.

:>
*/
/****************************************************************************
 *
 * Author: Dima Mamut <dima.mamut@broadcom.com>
*****************************************************************************/

#include <linux/init.h>
#include <linux/kernel.h>
#include "power_rpc_svc.h"
#include "pmc_xphy.h"

static char *xphy_domain_name[] = {
	"xp0_1g", "xp0_2p5",
	"xp1_1g", "xp1_2p5",
	"xp2_1g", "xp2_2p5",
	"xp3_1g", "xp3_2p5",
	"xphy1g", "xphy10g"
};

int pmc_xphy_power_up(xphy_port_e xphy_num)
{
	int ret = 0;

	if ((xphy_num > XPHY_PORT4)  ||  (xphy_num < XPHY_PORT0))
		return -1; 

    ret = bcm_rpc_pwr_set_domain_state(xphy_domain_name[xphy_num * 2 + XPHY_HIGH_SPEED], PWR_DOMAIN_NAME_MAX_LEN, PWR_DOM_STATE_ON, PWR_DOM_RESET_DEASSERT);

	return ret;
}

int pmc_xphy_power_down(xphy_port_e xphy_num)
{
	int ret = 0;

	if ((xphy_num > XPHY_PORT4)  ||  (xphy_num < XPHY_PORT0))
		return -1;

	ret = bcm_rpc_pwr_set_domain_state(xphy_domain_name[xphy_num * 2 + XPHY_HIGH_SPEED], PWR_DOMAIN_NAME_MAX_LEN, PWR_DOM_STATE_OFF, PWR_DOM_RESET_ASSERT);
	if (ret)
    {
        printk("[%s:%d]ERROR\n", __FUNCTION__, __LINE__);
		return -1;
    }

	ret = bcm_rpc_pwr_set_domain_state(xphy_domain_name[xphy_num * 2], PWR_DOMAIN_NAME_MAX_LEN, PWR_DOM_STATE_OFF, PWR_DOM_RESET_ASSERT);

	return ret;
}
