/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */

#ifndef _ADIATM_H
#define _ADIATM_H

#define ADIATM_DEV(d)          ((struct adiatm*)((d)->dev_data))

/*
 * for time being - need to decide later
 */
struct adiatm 
{
    struct atm_dev* atm_dev;     
    char*           name;
};

#if (defined(ATM_UPSTREAM_THRU_HOST_NETFILTER_BYPASS) && (ATM_UPSTREAM_THRU_HOST_NETFILTER_BYPASS)) || (defined(ATM_UPSTREAM_FOR_AP_FRAGMENTATION) && (ATM_UPSTREAM_FOR_AP_FRAGMENTATION))
typedef void (*atm_tx_cb)(void *,void *);

struct atm_txinfo{
        struct net_device *dev;
        void              *neigh;
        atm_tx_cb         *fp;
        struct net_device *rt_dev;
};
#endif

#endif
