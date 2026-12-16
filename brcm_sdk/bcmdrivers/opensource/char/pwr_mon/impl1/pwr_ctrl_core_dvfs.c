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
 * @file dvfs_core_exec.c
 * @brief 
 * @date 2025-04-20
 */
#include <linux/kernel.h> 
#include <linux/workqueue.h>

#include "rdpa_api.h"

#include "avs_svc.h"

#include "pwr_mon.h"
#include "pwr_ctrl_interface.h"

/**************** T Y P E S  &  D E F I N I T I O N S *************/
#define CORE_DVFS_DOMAIN                                3

/** D E F A U L T  M O N I T O R I N G  P A R A M S **/
#define DFT_PWR_MON_CORE_DVFS_LOW_THRESHOLD_PPS         (7000000) 
#define DFT_PWR_MON_CORE_DVFS_HIGH_THRESHOLD_PPS        (10000000) 
#define DFT_PWR_MON_CORE_DVFS_INTERVAL_USEC             (500)
#define DFT_PWR_MON_CORE_DVFS_TTM_USEC                  (500000)
#define DFT_PWR_MON_CORE_DVFS_BUFF_AVAIL_MIN_THRESHOLD  (350)

/**
 * @brief Core DVFS Performance States
 */
typedef enum
{ 
    _RMPS_AVS_FULL = 0,
    _RMPS_AVS_BASELINE,
    /* TODO: Add new P-states here*/
    _RMPS_SIZE /* End sentinel */
} pwr_mon_pstates_t;
/**/
typedef struct 
{
    /* P-State switch work struct */
    struct work_struct pstate_work;
    /* P-State switch workqueue struct */
    struct workqueue_struct *pstate_wq;
} local_pwr_ctrl_t;
/**
 * @brief Power operations sync & control block
 */
typedef struct 
{
    /* Current P-State */
    pwr_mon_pstates_t pstate;
    /* pwr_mon_pstates_t default_pstate; */
    pwr_ctrl_shared_prms_t shared_ctrl;
    local_pwr_ctrl_t  ctrl;
} core_dvfs_pwr_ctrl_t;

/************* F O R W A R D  D E C L A R A T I O N S *************/
static int update_rnr_ubus_freq(void);
/***** C A L L B A C K S ******/
static void pstate_switch_work_fn(struct work_struct *work);

/**************** I N L I N E  F U N C T I O N S ******************/
/**
 * @brief Get the nxt pstate object
 * @param pstate 
 * @return pwr_mon_pstates_t 
 */
static inline pwr_mon_pstates_t get_nxt_pstate(const pwr_mon_pstates_t pstate)
{
    return (_RMPS_AVS_FULL == pstate) ? _RMPS_AVS_BASELINE : _RMPS_AVS_FULL;
}
/********************** S T A T I C  D A T A **********************/
/**/
static core_dvfs_pwr_ctrl_t cdpc_g =
{
    .pstate = _RMPS_AVS_FULL,
    .shared_ctrl = {0},
    .ctrl = 
    {
        .pstate_wq = NULL,
    }
};

/******************************** A P I ***************************/
/**
 * @brief 
 * @param pwr_state 
 * @return int 
 */
int pwr_ctrl_state_sync(pwr_states_t *pwr_state)
{
    int rc;

    if (0 == (rc = bcm68xx_get_pstate(CORE_DVFS_DOMAIN, (uint32_t*)&(cdpc_g.pstate), NULL, NULL)))
    {
        *pwr_state = (_RMPS_AVS_FULL == cdpc_g.pstate) ? _PS_ACTIVE : _PS_IDLE;
    }

    return rc;
}
/**
 * @brief 
 * @return pwr_states_t 
 */
pwr_states_t pwr_ctrl_state_get(void)
{
    return (_RMPS_AVS_FULL == cdpc_g.pstate) ? _PS_ACTIVE : _PS_IDLE;
}
/**
 * @brief 
 * @param fun_set 
 * @return int 
 */
int pwr_ctrl_init (const pwr_ctrl_shared_prms_t *container)
{
    int rc = 0;

    /* Read initial Core DVFS P-State */
    if (0 != pwr_ctrl_state_sync(&(uint32_t){}))
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to read initial Pwr-State");
        rc = -ENODEV;
    }
    else if (likely(!cdpc_g.ctrl.pstate_wq))
    {
        cdpc_g.ctrl.pstate_wq = create_workqueue("pstate_queue");
        if (unlikely(!cdpc_g.ctrl.pstate_wq))
        {
            BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to allocate the pstate workqueue");
            rc = -EFAULT;
        }
        else
        {
            INIT_WORK(&cdpc_g.ctrl.pstate_work, pstate_switch_work_fn);
            cdpc_g.shared_ctrl.rdpa_sys_obj = container->rdpa_sys_obj;
            cdpc_g.shared_ctrl.switch_state_handler = container->switch_state_handler;
        }
    }

    return rc;
}
/**
 * @brief 
 */
void pwr_ctrl_switch_state(void)
{
    /* From now on we're in the new state until the rpc is complete*/
    cdpc_g.pstate = get_nxt_pstate(cdpc_g.pstate);
    queue_work(cdpc_g.ctrl.pstate_wq, &cdpc_g.ctrl.pstate_work);
}
/**
 * @brief
 */
int pwr_ctrl_default_state_set(void)
{
    int rc = -1;
    if (_RMPS_AVS_BASELINE == cdpc_g.pstate)
    {
        BDMF_TRACE_DBG("Switching to FULL\n");
        cdpc_g.pstate = get_nxt_pstate(cdpc_g.pstate);
        queue_work(cdpc_g.ctrl.pstate_wq, &cdpc_g.ctrl.pstate_work);
        rc = 0;
    }

    return rc;
}
/**
 * @brief 
 */
void pwr_ctrl_remove(void)
{
    flush_work(&cdpc_g.ctrl.pstate_work);
}
/**
 * @brief 
 * @param cfg 
 * @return int 
 */
int pwr_ctrl_dft_cfg_get(pwr_mon_cfg_t *cfg)
{
    cfg->samp_int_usec = DFT_PWR_MON_CORE_DVFS_INTERVAL_USEC;
    cfg->high_threshold_pps = DFT_PWR_MON_CORE_DVFS_HIGH_THRESHOLD_PPS;
    cfg->low_threshold_pps = DFT_PWR_MON_CORE_DVFS_LOW_THRESHOLD_PPS;
    cfg->buffavail_min_threshold = DFT_PWR_MON_CORE_DVFS_BUFF_AVAIL_MIN_THRESHOLD;
    cfg->ttm_usec = DFT_PWR_MON_CORE_DVFS_TTM_USEC;
    return 0;
}
/*******/
/**
 * @brief Triggers rdpa to update rnr & ubus frequencies
 * @return int 
 */
static int update_rnr_ubus_freq(void)
{
    int rc;
    
    if (BDMF_ERR_OK != (rc = rdpa_system_power_mode_set(cdpc_g.shared_ctrl.rdpa_sys_obj, BDMF_TRUE)))
    {
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to rdpa_system_power_mode_set");
    }

    return rc;
}
/************************* C A L L B A C K S **********************/
/**
 * @brief queued task controlling DVFS Core P-States
 * @param work 
 */
static void pstate_switch_work_fn(struct work_struct *work)
{
    /* uint64_t ts = ktime_to_ns(ktime_get()); */
    int rc = 0;

    if (0 != (rc = bcm68xx_set_pstate(cdpc_g.pstate, CORE_DVFS_DOMAIN, NULL)))
    {
        /* Failed, rollback P-State */
        cdpc_g.pstate = get_nxt_pstate(cdpc_g.pstate);
        BDMF_TRACE_ERR(PWR_MONITOR_DEVNAME ": Failed to set %s P-State", _RMPS_AVS_FULL == cdpc_g.pstate ? "BASELINE" : "FULL");
    }
    else
    {
        update_rnr_ubus_freq();
        /* printk("[%llu]switched to %s P-State\n", (ktime_to_ns(ktime_get()) - ts) / NSEC_PER_USEC,
                                                  (_RMPS_AVS_FULL == cdpc_g.pstate) ? "Full" : "Base"); */
    }
    /* Exit CS - enable monitoring again*/
    cdpc_g.shared_ctrl.switch_state_handler(0 == rc);
}