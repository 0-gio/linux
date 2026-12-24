/*
  <:copyright-BRCM:2025:DUAL/GPL:standard 

  Copyright (c) 2025 Broadcom 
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
/**
 * @file pwr_mon.h
 * @brief Generic RDPA Traffic Monitoring Interspace Type Definitions & API
 * @date 2024-12-18
 */
#ifndef __PWR_MON_H__
#define __PWR_MON_H__

#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

/**************** T Y P E S  &  D E F I N I T I O N S *************/
#define PWR_MONITOR_DEVNAME               "pwr_mon"
#define PWR_MON_DEV_PATH                  "/dev/" PWR_MONITOR_DEVNAME

/**
 * @brief reflects pwr_mon_cfg_t fields for sprintf and sscanf
 * @param %u   sampling interval (usec)
 * @param %llu Rdpa ingress packets high thresholder
 * @param %llu Rdpa ingress packets low thresholder
 * @param %llu minimum Rdpa buff available thresholder
 * @param %llu TTM (usec)
 */
#ifdef __KERNEL__
#define SET_PWR_MON_PARAMS_FORMAT         "%u %llu %llu %llu %llu"
#else
#define SET_PWR_MON_PARAMS_FORMAT         "%" PRIu32 " %" PRIu64 " %" PRIu64 " %" PRIu64 " %" PRIu64
#endif /* !__KERNEL__ */
#define PWR_MON_PARAMS_NUM                (5)

#define MIN_PWR_MON_LOW_THRESHOLD_PPS     (1000)
#define MAX_PWR_MON_LOW_THRESHOLD_PPS     (1400000)

#define MIN_PWR_MON_HIGH_THRESHOLD_PPS    (2 * MIN_PWR_MON_LOW_THRESHOLD_PPS)
#define MAX_PWR_MON_HIGH_THRESHOLD_PPS    (40953497)
    
#define MIN_PWR_MON_INTERVAL_USEC         (10)
#define MAX_PWR_MON_INTERVAL_USEC         (2500000)
    
#define MIN_PWR_MON_TTM_USEC              (100000)
#define MAX_PWR_MON_TTM_USEC              (5000000)

#define MIN_PWR_BUFF_AVAIL_MIN_THRESHOLD  (350) /* Placeholder for platforms to come */
#define MAX_PWR_BUFF_AVAIL_MIN_THRESHOLD  (350) /* Placeholder for platforms to come */

/* Interspace signals definition */
#define PWR_MON_POLL_IDLE_STATE           (POLLIN)
#define PWR_MON_POLL_ACTIVE_STATE         (POLLPRI)
#define PWR_MON_POLL_DATA_MASK            (POLLRDNORM | PWR_MON_POLL_IDLE_STATE | PWR_MON_POLL_ACTIVE_STATE)

/**
 * @brief Runner monitoring configuration
 */
typedef struct
{
    /* Interval between two consecutive rate samples in usec*/
    uint32_t samp_int_usec;
    /* Heavy load rate (packets per second) threshold*/
    uint64_t high_threshold_pps;
    /* Light load rate (packets per second) threshold*/
    uint64_t low_threshold_pps;
    /* Minimum RDPA availabale queue entries threshold */
    uint64_t buffavail_min_threshold;
    /* Time to Monitor in Power Active state*/
    uint64_t ttm_usec;
} pwr_mon_cfg_t;

/******************************** A P I ***************************/

#ifdef __cplusplus
}
#endif /* __cplusplus */
#endif /* __PWR_MON_H__ */
