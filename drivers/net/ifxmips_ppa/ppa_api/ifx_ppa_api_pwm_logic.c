/******************************************************************************
**
** FILE NAME    : ifx_ppa_api_pws.c
** PROJECT      : UEIP
** MODULES      : PPA API (Power Saving APIs)
**
** DATE         : 16 DEC 2009
** AUTHOR       : Shao Guohua
** DESCRIPTION  : PPA Protocol Stack Power Saving Logic API Implementation
** COPYRIGHT    : Copyright (c) 2006
**          Infineon Technologies AG
**          Am Campeon 1-12, 85579 Neubiberg, Germany
**
**   Any use of this software is subject to the conclusion of a respective
**   License agreement. Without such a License agreement no rights to the
**   software are granted
**
** HISTORY
** $Date        $Author            $Comment
** 16 DEC 2009  Shao Guohua        Initiate Version
*******************************************************************************/
#include <linux/autoconf.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>
#include <linux/types.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <asm/time.h>

/*
 *  PPA Specific Head File
 */
#include <net/ifx_ppa_api.h>
#include <net/ifx_ppa_ppe_hal.h>
#include "ifx_ppa_api_misc.h"
#include "ifx_ppa_api_netif.h"
#include "ifx_ppa_api_session.h"
#include "ifx_ppa_stack_al.h"
#include "ifx_ppa_api_pwm.h"
#include "ifx_ppa_api_pwm_logic.h"

static PPA_PWM_STATE_t ppa_psw_stat_curr = IFX_PMCU_STATE_D0;
static PPA_PWM_STATE_t ppa_psw_stat_pre = IFX_PMCU_STATE_D0;
static PPA_PWM_STATE_t ppa_psw_stat_new = IFX_PMCU_STATE_D0;

int32_t ppa_pwm_logic_init(void)
{
    ppa_psw_stat_pre = ppa_psw_stat_curr;
    ppa_psw_stat_new = ppa_psw_stat_curr;

    return IFX_SUCCESS;
}

PPA_PWM_STATE_t ppa_pwm_get_current_status(int32_t flag)
{
    return ppa_psw_stat_curr;
}

int32_t ppa_pwm_set_current_state(PPA_PWM_STATE_t e_state, int32_t flag)
{
    return IFX_SUCCESS;
}


