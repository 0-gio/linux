/*
 * Copyright (c) 2007-2011 Nicira, Inc.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of version 2 of the GNU General Public
 * License as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA
 * 02110-1301, USA
 */

/*
 * Includes Inango Systems Ltd’s changes/modifications dated: 2021.
 * Changed/modified portions - Copyright (c) 2021 , Inango Systems Ltd.
 */

/*
  Includes MaxLinear's changes dated: 2021, 2022, 2023.
  Changed portions - Copyright 2021-2023 MaxLinear, Inc.
*/

#ifndef DP_SYSFS_H
#define DP_SYSFS_H 1

#define GET_PARAMETER 0
#define SET_PARAMETER 1

struct datapath;
struct vport;

/* dp_sysfs_dp.c */
int ovs_dp_sysfs_add_bridge(struct datapath *dp, struct vport *vport);
int ovs_dp_sysfs_del_bridge(struct vport *vport);

/* dp_sysfs_if.c */
int ovs_dp_sysfs_add_if(struct vport *p, struct vport *br);
int ovs_dp_sysfs_del_if(struct vport *p);

#ifdef CONFIG_SYSFS
extern struct sysfs_ops ovs_brport_sysfs_ops;
#endif

#endif /* dp_sysfs.h */

