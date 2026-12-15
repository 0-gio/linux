/*
 *
 * remote_config_server.h
 * Description:
 * remote config over MRPC
 *
 *
 * GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2017 Intel Corporation.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of version 2 of the GNU General Public License as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful, but
 *  WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 *  The full GNU General Public License is included in this distribution
 *  in the file called LICENSE.GPL.
 *
 *  Contact Information:
 *  Intel Corporation
 *  2200 Mission College Blvd.
 *  Santa Clara, CA  97052
 */

#ifndef __REMOTE_CONFIG_SERVER_H__
#define __REMOTE_CONFIG_SERVER_H__

#include <linux/avalanche/generic/avalanche_pp_api.h>

struct remote_config_funcs {
    AVALANCHE_PP_RET_e(*avalanche_pp_local_dev_addr)(avalanche_pp_local_dev_addr_ioctl_params_t *);
};

int mrpc_remote_config_server_register(struct remote_config_funcs *callbacks);
void mrpc_remote_config_server_unregister(void);

#endif /* __REMOTE_CONFIG_SERVER_H__ */

