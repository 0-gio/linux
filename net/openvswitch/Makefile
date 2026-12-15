# SPDX-License-Identifier: GPL-2.0
#
# Makefile for Open vSwitch.
#
# Includes Inango Systems Ltd’s changes/modifications dated: 2022.
# Changed/modified portions - Copyright (c) 2022 , Inango Systems Ltd.
#
# Includes MaxLinear's changes dated: 2022, 2023.
# Changed portions - Copyright 2022-2023, MaxLinear, Inc.

obj-$(CONFIG_OPENVSWITCH) += openvswitch.o

openvswitch-y := \
	actions.o \
	datapath.o \
	dp_notify.o \
	flow.o \
	flow_netlink.o \
	flow_table.o \
	meter.o \
	openvswitch_trace.o \
	vport.o \
	vport-internal_dev.o \
	vport-netdev.o \
	am_pp.o

openvswitch-$(CONFIG_OPENVSWITCH_BRCOMPAT) += \
	dp_sysfs_dp.o \
	dp_sysfs_if.o

ifneq ($(CONFIG_NF_CONNTRACK),)
openvswitch-y += conntrack.o
endif

obj-$(CONFIG_OPENVSWITCH_VXLAN)+= vport-vxlan.o
obj-$(CONFIG_OPENVSWITCH_GENEVE)+= vport-geneve.o
obj-$(CONFIG_OPENVSWITCH_GRE)	+= vport-gre.o

CFLAGS_openvswitch_trace.o = -I$(src)
