/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 *
 * Info:
 * AP Driver statistics for fusiv
 */


# ifndef __FUSIV_AP_DRV_STATS_H__
# define __FUSIV_AP_DRV_STATS_H__

# define FUSIV_AP_DRV_STATS 0

#if defined(FUSIV_AP_DRV_STATS) && (FUSIV_AP_DRV_STATS)

typedef  struct {
        unsigned int ap2drvRcvCnt;
        unsigned int ap2drvRcvErrCnt;
        unsigned int drv2apTxCnt;
        unsigned int drv2apTxErrCnt;
        unsigned int drv2IpCnt;
        unsigned int Ip2drvCnt;
        unsigned int skb2apTrasFailCnt;
        unsigned int skb2apTrasSuceCnt;
        unsigned int ap2skbTrasFailCnt;
        unsigned int ap2skbTrasSuceCnt;
        unsigned int unknownEncap;
} fusiv_ap_drv_stats_t;

#endif

#endif // __FUSIV_AP_DRV_STATS_H__
