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

#ifndef ___SCORE_HW_H___
#define ___SCORE_HW_H___


typedef struct _score_channel {
    int rx_q; /* Mapping to HW queue id */
    wait_queue_head_t rxq_wqh; /*event queue for thread*/
    volatile unsigned long rxq_cond;
    struct task_struct *rx_thread;
} score_channel;

/* round results for fixed point operation */
#define US1024_TO_MS(v)                 ((((v)*1024)+500)/1000)
#define US128_TO_MS(v)                  ((((v)*128)+500)/1000)
#define US_TO_MS(v)                     ((v)/1000)
#define MS_TO_US128(v)                  (((v)*1000)>>7)
#define US100_TO_MS(v)                  ((v)/10)

#if IS_ENABLED(CONFIG_BCM_RDPA)
#include "score_runner.h"
#define MSEC_UNIT_ADJUST_WIRED(v)       US1024_TO_MS(v)
#define MSEC_UNIT_ADJUST_WLAN_DHD(v)    US128_TO_MS(v)
#define MSEC_UNIT_ADJUST_WLAN_NIC(v)    US128_TO_MS(v)
#elif IS_ENABLED(CONFIG_BCM_ARCHER)
#include "score_archer.h"
#include "archer_gpl_hooks.h"
#define MSEC_UNIT_ADJUST_WIRED(v)       (v)
#define MSEC_UNIT_ADJUST_WLAN_DHD(v)    ARCHER_TIMESTAMP_2_MSEC(v)
#define MSEC_UNIT_ADJUST_WLAN_NIC(v)    ARCHER_TIMESTAMP_2_MSEC(v)
#else
#error "SCORE not supported"
#endif

//Note: RDPA based jitter records are collected thru QSTAT_TYPE_INGRESS_TS_INFO, and QSTAT_TYPE_EGRESS_TS_INFO.
//      Archer based jitter records are collected like latency thru QSTAT_TYPE_WLAN_DHD_INFO, QSTAT_TYPE_WLAN_NIC_INFO.
//      Following macros reflect different collection methods.

#if IS_ENABLED(CONFIG_BCM_RDPA)

#define WLAN_JITTER_INFO_SETUP(entry_p, rec_p)
#define WLAN_JITTER_INVALIDATE_PREV(stream_key)
#define WLAN_JITTER_INFO_PROC(info)

#define JITTER_INFO_CALC(dcp_id, stat_p, qstat_info_p)                                                   \
{                                                                                                        \
    uint32_t packet_jitter;                                                                              \
    qstat_jitter_info_t *info_p = &stat_p->ingress_ts_info;                                              \
    if ((info_p->last_ts == 0) || (qstat_info_p->packets_dropped))                                       \
        info_p->last_ts = qstat_info_p->timestamp;                                                       \
    else if (qstat_info_p->timestamp >= info_p->last_ts)                                                 \
    {                                                                                                    \
        packet_jitter = US_TO_MS(qstat_info_p->timestamp - info_p->last_ts);                             \
        info_p->last_ts = qstat_info_p->timestamp;                                                       \
        qstat_update_telemetry_data(&info_p->pkt_jitter, packet_jitter, 1);                              \
        qstat_update_histogram_data(&info_p->pkt_jitter_hist, packet_jitter, 1, stat_p->jitter_cfg_id);  \
    }                                                                                                    \
}

#elif IS_ENABLED(CONFIG_BCM_ARCHER)

// archer ts_ingress, ts_egress lower 16bit is from crossbow hw,  upper 16bit is last 16bit of jiffies
#define WLAN_JITTER_INFO_SETUP(entry_p, rec_p)                                  \
{                                                                               \
    uint32_t ts_jiffy = (uint32_t) (jiffies<<16);                               \
    entry_p->ts_ingress = rec_p->ingress_ts | ts_jiffy;                         \
    entry_p->ts_egress  = rec_p->egress_ts  | ts_jiffy;                         \
}

#define WLAN_JITTER_INVALIDATE_PREV(key)        qstat_invalidate_stats_jitter_prev(key)

#define WLAN_JITTER_INFO_PROC(info)             qstat_process_jitter_ts(info)

// maximum elpase time recorded is 6.552sec (fff0 @100us)
#define J16_DELTA(n,o)      ((uint16_t)(n>>16) - (uint16_t)(o>>16))
#define J16_TO_100U(j)      (((uint32_t)(j))*MSEC_PER_SEC*10/HZ)
#define ELAPSED_IN_RANGE(new_ts, old_ts)    (J16_TO_100U(J16_DELTA(new_ts,old_ts)) < 0xfff0)

#define JITTER_INFO_CALC(dcp_id, stat_p, qstat_info_p)                                                      \
{                                                                                                           \
    uint32_t packet_jitter;                                                                                 \
    qstat_jitter_info_t *jitter_p;                                                                          \
    uint16_t elapsed;                                                                                       \
                                                                                                            \
    if (!dcp_db[dcp_id].collect.ingress_ts_disable)                                                         \
    {                                                                                                       \
        jitter_p = &stat_p->ingress_ts_info;                                                                \
        if (jitter_p->last_ts && ELAPSED_IN_RANGE(qstat_info_p->ts_ingress, jitter_p->last_ts))             \
        {                                                                                                   \
            elapsed = (uint16_t)qstat_info_p->ts_ingress - (uint16_t)(jitter_p->last_ts);                   \
            if (~elapsed < 4) elapsed = 0;                                                                  \
            packet_jitter = US100_TO_MS(elapsed);                                                           \
            qstat_update_telemetry_data(&jitter_p->pkt_jitter, packet_jitter, 1);                           \
            qstat_update_histogram_data(&jitter_p->pkt_jitter_hist, packet_jitter, 1, stat_p->jitter_cfg_id);  \
        }                                                                                                   \
        jitter_p->last_ts = qstat_info_p->ts_ingress;                                                       \
    }                                                                                                       \
    if (!dcp_db[dcp_id].collect.egress_ts_disable)                                                          \
    {                                                                                                       \
        jitter_p = &stat_p->egress_ts_info;                                                                 \
        if (jitter_p->last_ts && ELAPSED_IN_RANGE(qstat_info_p->ts_egress, jitter_p->last_ts))              \
        {                                                                                                   \
            elapsed = (uint16_t)qstat_info_p->ts_egress - (uint16_t)(jitter_p->last_ts);                    \
            if (~elapsed < 4) elapsed = 0;                                                                  \
            packet_jitter = US100_TO_MS(elapsed);                                                           \
            qstat_update_telemetry_data(&jitter_p->pkt_jitter, packet_jitter, 1);                           \
            qstat_update_histogram_data(&jitter_p->pkt_jitter_hist, packet_jitter, 1, stat_p->jitter_cfg_id);  \
        }                                                                                                   \
        jitter_p->last_ts = qstat_info_p->ts_egress;                                                        \
    }                                                                                                       \
}

#endif


#endif /* ___SCORE_HW_H___ */
