/*
 *
 * avmcfg_mrpc.h
 * Description:
 * AVM config over MRPC
 *
 *
 * GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2017 AVM GmbH.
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
 *  AVM GmbH
 *  Alt-Moabit 95
 *  10559 Berlin
 *  Germany
 */

#ifndef __AVMCFG_MRPC_H__
#define __AVMCFG_MRPC_H__
#include <linux/types.h>

#define CONFIG_CHUNK_MAX    128
struct avmcfg_reply {
    uint32_t status;
    uint32_t type;
    uint32_t offset;
    uint32_t chunk_len;
    uint32_t remain;
    char data[CONFIG_CHUNK_MAX];
};

struct avmcfg_request {
    uint32_t type;
    uint32_t offset;
    uint32_t maxlen;
};

struct avmcfg_funcs {
	int(*avmcfg_read)(struct avmcfg_request *);
};

int mrpc_config_server_register(struct avmcfg_funcs *callbacks);
void mrpc_config_server_unregister(void);

#endif /* __AVMCFG_MRPC_H__ */

