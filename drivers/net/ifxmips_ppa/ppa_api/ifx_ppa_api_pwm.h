#ifndef __IFX_PPA_API_PWM_H__20091216_1952__
#define __IFX_PPA_API_PWM_H__20091216_1952__
/*******************************************************************************
**
** FILE NAME    : ifx_ppa_api_pwm.h
** PROJECT      : PPA
** MODULES      : PPA API ( Power Management APIs)
**
** DATE         : 16 DEC 2009
** AUTHOR       : Shao Guohua
** DESCRIPTION  : PPA Protocol Stack Hook API Power Management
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
** 16 Dec 2009  Shao Guohua             Initiate Version
*******************************************************************************/

/*! \file ifx_ppa_api_pwm.h
    \brief This file contains es.
           provide PPA power management API.
*/

/** \addtogroup  PPA_PWM_API */
/*@{*/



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
   \brief Initialize ppa pwm 
   \return 
*/ 
void ifx_ppa_pwm_init(void);

/*! 
   \brief exit ppa pwm 
   \return 
*/ 
void ifx_ppa_pwm_exit(void);

 /*! 
   \brief Get current ppa power state.
   \param[in] flag future usage only
   \return current state: From IFX_PMCU_STATE_D0 to IFX_PMCU_STATE_D3
*/ 
PPA_PWM_STATE_t ppa_pwm_get_current_status(int32_t flag);

 /*! 
   \brief Set  ppa power state.
   \param[in] e_state new ppa pwm status. its value is from from IFX_PMCU_STATE_D0 to IFX_PMCU_STATE_D3
   \param[in] flag future usage only
   \return returns 
			- IFX_SUCCESS 
			- IFX_FAILURE 
*/ 
int32_t ppa_pwm_set_current_state(PPA_PWM_STATE_t e_state, int32_t flag);

/* @} */


#endif  //  __IFX_PPA_API_PWM_H__20091216_1952__
