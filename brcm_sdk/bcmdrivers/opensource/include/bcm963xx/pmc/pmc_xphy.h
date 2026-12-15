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
 ****************************************************************************/

#ifndef _PMC_XPHY_H
#define _PMC_XPHY_H

typedef enum
{
    XPHY_LOW_SPEED,
    XPHY_HIGH_SPEED
} xphy_speed_e;

typedef enum
{
    XPHY_PORT0,  
    XPHY_PORT1,
    XPHY_PORT2,
    XPHY_PORT3,
    XPHY_PORT4,
    XPHY_MAX_NUM,
} xphy_port_e;

int pmc_xphy_power_up(xphy_port_e xphy_num);
int pmc_xphy_power_down(xphy_port_e xphy_num);

#endif /* _PMC_XPHY_H */
