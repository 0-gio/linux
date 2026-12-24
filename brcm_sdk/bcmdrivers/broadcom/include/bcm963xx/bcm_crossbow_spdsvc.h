/*
    Copyright (c) 2025 Broadcom
    All Rights Reserved

    <:label-BRCM:2025:DUAL/GPL:standard
    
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

/*
*******************************************************************************
* File Name  : bcm_crossbow_spdsvc.h
*
* Description: Crossbow Speed Service Header File
*
*******************************************************************************
*/

#ifndef __BCM_CROSSBOW_SPDSVC_H__
#define __BCM_CROSSBOW_SPDSVC_H__

/*
*****************************************
* Interface for Crosssbow Speed Service
*****************************************
*/

#include "spdsvc_defs.h"

#define CROSSBOW_TR471_MAX_NUM_OF_HW_STREAMS 8

/** TR-471 Speed Service transmit.\n
 * Contains the configuration parameters \n
 */
typedef struct {
    uint32_t total_burst_size;       /**< number of packets to send */
    uint32_t full_length_burst_size; /**< number of full length packets to send */
    uint32_t payload_length;         /**< UDP payload length w/o header */
    uint32_t addon_length;           /**< UDP payload length of runt packets w/o header */
    uint32_t packet_length;          /**< packet length */
    uint8_t  is_first_burst;         /**< indicates first burst */
    uint8_t  hw_stream_idx;          /**< stream index */
    void     *packet_ptr;                /**< pointer to packet data starting at IP header */
    int      is_v6;
} crossbow_spdsvc_tx_start_t;

typedef void (*spdsvc_tr471_burst_cmpl_func_t)(unsigned long param);
void spdsvc_hw_tx_complete_callback(unsigned long param);

extern int  crossbow_spdsvc_construct(void);
extern int  crossbow_spdsvc_destruct(void);
extern int  crossbow_spdsvc_tr471_generator_enable(crossbow_spdsvc_tx_start_t *crossbow_tr471_tx_params_p);
extern void crossbow_spdsvc_tr471_tx_complete_cb_set(int hw_stream_idx, spdsvc_tr471_burst_cmpl_func_t);

#endif /* __BCM_CROSSBOW_SPDSVC_H__ */
