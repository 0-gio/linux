/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * Info:
 * synchronized SWITCH_UP/DOWN with ICPLUS_SWITCH_UP/DOWN
 * ethernet driver implementation made it to generic 
 */
#ifndef __SWITCHVLAN_H__
#define __SWITCHVLAN_H__

#define SWITCH_UP     1
#define SWITCH_DOWN   2
#define ADD_VLAN      3
#define DEL_VLAN      4
#define TAG_ENABLE    5
#define TAG_DISABLE   6
#define UNTAG_ENABLE  7
#define UNTAG_DISABLE 8
#define VLAN_ENABLE   9
#define VLAN_DISABLE  10
#define SWITCH_QOS_ENABLE    11
#define SWITCH_QOS_DISABLE   12


typedef struct switch_vlan_s
{
   unsigned char ports;
   unsigned char cmd;
   unsigned char vlanid;
}switch_vlan_t;

#endif //__SWITCHVLAN_H__
