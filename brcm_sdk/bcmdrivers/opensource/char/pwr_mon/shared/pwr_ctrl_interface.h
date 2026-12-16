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
 * @file pwr_ctrl_interface.h
 * @brief Virtual power control interface definition interface file
 * @date 2025-04-27
 */
#ifndef __PWR_CTRL_INTERFACE_H__
#define __PWR_CTRL_INTERFACE_H__

/**************** T Y P E S  &  D E F I N I T I O N S *************/
#ifdef DEBUG_PWR_MON
#ifdef BDMF_TRACE_DBG
#undef BDMF_TRACE_DBG
#endif /*BDMF_TRACE_DBG*/
#define BDMF_TRACE_DBG printk
#endif /* DEBUG_PWR_MON */

#define CS_ON  0
#define CS_OFF 1

/**
 * @brief Core DVFS Performance States
 */
typedef enum
{ 
    _PS_IDLE = 0,
    _PS_ACTIVE,
    /* TODO: Add new states here*/
    _PS_SIZE /* End sentinel */
} pwr_states_t;
/**/
typedef void (*switch_state_handler_fp_t)(bdmf_boolean);
/**
 * @brief shared controls container
 */
typedef struct 
{
    /* Runner object handler */
    bdmf_object_handle rdpa_sys_obj;
    /* Pwr state switch handler */
    switch_state_handler_fp_t switch_state_handler;
} pwr_ctrl_shared_prms_t;

/******************************** A P I ***************************/
/**
 * @brief Synchronize with the real hw module power state
 * @param pwr_state get binarized power state {_PS_IDLE, _PS_ACTIVE}
 * @return int 0 ok, error otherwise
 */
int pwr_ctrl_state_sync(pwr_states_t *pwr_state);
/**
 * @brief get binarized power state 
 * @return pwr_states_t {_PS_IDLE, _PS_ACTIVE}
 */
pwr_states_t pwr_ctrl_state_get(void);
/**
 * @brief Hw module power control initialization
 * @param container shared controls container
 * @return int 0 ok, error otherwise 
 */
int pwr_ctrl_init (const pwr_ctrl_shared_prms_t *container);
/**
 * @brief Launch switch power state 
 * @note can be either syncronous or asynchronous
 */
void pwr_ctrl_switch_state(void);
/**
 * @brief Set hw module's default power state
 * @return int 
 */
int pwr_ctrl_default_state_set(void);
/**
 * @brief destructor
 */
void pwr_ctrl_remove(void);
/**
 * @brief 
 * @param cfg 
 * @return int 
 */
int pwr_ctrl_dft_cfg_get(pwr_mon_cfg_t *cfg);

#endif /* __PWR_CTRL_INTERFACE_H__ */