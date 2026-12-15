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
 * @file pwr_ctrl_general.c
 * @brief 
 * @date 2025-04-27
 */
#include <linux/kernel.h> 
#include "bdmf_system_common.h"
#include "rdpa_api.h"
#include "pwr_mon.h"
#include "pwr_ctrl_interface.h"

/**************** T Y P E S  &  D E F I N I T I O N S *************/
/** D E F A U L T  M O N I T O R I N G  P A R A M S **/
#define DFT_PWR_MON_GENERAL_LOW_THRESHOLD_PPS         (7000000) 
#define DFT_PWR_MON_GENERAL_HIGH_THRESHOLD_PPS        (10000000) 
#define DFT_PWR_MON_GENERAL_INTERVAL_USEC             (500)
#define DFT_PWR_MON_GENERAL_TTM_USEC                  (500000)
#define DFT_PWR_MON_GENERAL_BUFF_AVAIL_MIN_THRESHOLD  (350)

/**/
typedef struct 
{
    pwr_states_t pstate;
    pwr_ctrl_shared_prms_t shared_ctrl;
} pwr_ctrl_general_gd_t;

/************* F O R W A R D  D E C L A R A T I O N S *************/
/**************** I N L I N E  F U N C T I O N S ******************/
/**
 * @brief Get the nxt pstate object
 * @param pstate 
 * @return pwr_mon_pstates_t 
 */
static inline pwr_states_t get_nxt_pstate(const pwr_states_t pstate)
{
    return (_PS_ACTIVE == pstate) ? _PS_IDLE : _PS_ACTIVE;
}

/********************** S T A T I C  D A T A **********************/
/**/
static pwr_ctrl_general_gd_t pcg_g = 
{
    .pstate = _PS_ACTIVE,
};

/******************************** A P I ***************************/
/**
 * @brief 
 * @note dummy
 * @param pwr_state 
 * @return int 
 */
int pwr_ctrl_state_sync(pwr_states_t *pwr_state)
{
    *pwr_state = pcg_g.pstate;
    return 0;
}
/**/
pwr_states_t pwr_ctrl_state_get(void)
{
    return pcg_g.pstate;
}
/**/
int pwr_ctrl_init (const pwr_ctrl_shared_prms_t *container)
{
    pwr_ctrl_state_sync(&(uint32_t){});
    pcg_g.shared_ctrl.switch_state_handler = container->switch_state_handler;
    return 0;
}
/**/
void pwr_ctrl_switch_state(void)
{
    pcg_g.pstate = get_nxt_pstate(pcg_g.pstate);
    BDMF_TRACE_DBG("%s|%d|switching to %s\n", __func__, __LINE__, (_PS_ACTIVE == pcg_g.pstate) ? "ACTIVE" : "IDLE");
    pcg_g.shared_ctrl.switch_state_handler(BDMF_TRUE);
}
/**/
int pwr_ctrl_default_state_set(void)
{
    int rc = -1;

    if (_PS_IDLE == pcg_g.pstate)
    {
        pwr_ctrl_switch_state();
        rc = 0;
    }
    return rc;
}
/**/
void pwr_ctrl_remove(void)
{
    return;
}
/**
 * @brief 
 * @param cfg 
 * @return int 
 */
int pwr_ctrl_dft_cfg_get(pwr_mon_cfg_t *cfg)
{
    cfg->samp_int_usec = DFT_PWR_MON_GENERAL_INTERVAL_USEC;
    cfg->high_threshold_pps = DFT_PWR_MON_GENERAL_HIGH_THRESHOLD_PPS;
    cfg->low_threshold_pps = DFT_PWR_MON_GENERAL_LOW_THRESHOLD_PPS;
    cfg->buffavail_min_threshold = DFT_PWR_MON_GENERAL_BUFF_AVAIL_MIN_THRESHOLD;
    cfg->ttm_usec = DFT_PWR_MON_GENERAL_TTM_USEC;
    return 0;
}