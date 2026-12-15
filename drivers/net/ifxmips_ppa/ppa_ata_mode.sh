#!/bin/sh

export datapath_param="ethwan=2"
modprobe ifxmips_ppa_datapath_vr9_e5 $datapath_param
modprobe ifxmips_ppa_hal_vr9_e5

modprobe ifx_ppa_api.ko
modprobe ifx_ppa_api_proc.ko

major_ppa=`cat /proc/devices | grep "ifx_ppa" | tr -d "ifx_ppa"`
mknod /dev/ifx_ppa c ${major_ppa} 0

# init enable-lan addlan u. addwan wird nicht mehr benoetigt

# WAN DEVICE -> MAC4
switch_utility RegisterSet 0xCCD 0x10

