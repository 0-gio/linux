#ifndef __IFX_PPA_API_PWM_LOGIC_H__20101014_1952__
#define __IFX_PPA_API_PWM_LOGIC_H__20101014_1952__
/*******************************************************************************
**
** FILE NAME    : ifx_ppa_api_pwm_logic.h
** PROJECT      : PPA
** MODULES      : PPA API ( Power Management logic APIs)
**
** DATE         : 14 Jan 2010
** AUTHOR       : Shao Guohua
** DESCRIPTION  : PPA Power Management Logic API
**                File
** COPYRIGHT    :   Copyright (c) 2006
**          Infineon Technologies AG
**          Am Campeon 1-12, 85579 Neubiberg, Germany
**
**   Any use of this software is subject to the conclusion of a respective
**   License agreement. Without such a License agreement no rights to the
**   software are granted
**
** HISTORY
** $Date                $Author         $Comment
** 14 Jan 2010  Shao Guohua             Initiate Version
*******************************************************************************/
/*! \file ifx_ppa_api_pwm_logic.h
    \brief This file contains es.
           provide PPA power management API.
*/

/** \addtogroup PPA_PWM_API PPA Power Management API
    \brief  PPA Power Management  API provide PPA Power Management and IOCTL API
            The API is defined in the following two source files
            - ifx_ppa_api_pwm.h: Header file for PPA API
            - ifx_ppa_api_pwm_logic.h: Header file for PPA API
            - ifx_ppa_api_pwm.c: C Implementation file for PPA Power management API
            - ifx_ppa_api_pwm_logic.c: C impelementation file for Powr management Logic and interface with PPE driver
*/
/* @{ */


/*
 * ####################################
 *              Definition
 * ####################################
 */





/*
 * ####################################
 *              Data Type
 * ####################################
 */


/*
 * ####################################
 *             Declaration
 * ####################################
*/
/*! 
   \brief init ppa pwm logic
   \return IFX_SUCESS or IFX_FAILURE
   \ingroup IFX_PPA_API_PWM
*/ 
extern int32_t ppa_pwm_logic_init(void);

/*! 
   \brief get current ppa pwm state
   \param[in] flag future usage only
   \return current status: from IFX_PMCU_STATE_D0 to IFX_PMCU_STATE_D4
   \ingroup IFX_PPA_API_PWM
*/ 
extern PPA_PWM_STATE_t ppa_pwm_get_current_status(int32_t flag);

/*! 
   \brief set current ppa pwm state
   \param[in] e_state new state to set. Its value range: from IFX_PMCU_STATE_D0 to IFX_PMCU_STATE_D4
   \param[in] flag future usage only
   \return current status: IFX_SUCESS or IFX_FAILURE
   \ingroup IFX_PPA_API_PWM
*/ 
extern int32_t ppa_pwm_set_current_state(PPA_PWM_STATE_t e_state, int32_t flag);
/* @} */


#endif  //  __IFX_PPA_API_PWM_H__20091216_1952__
