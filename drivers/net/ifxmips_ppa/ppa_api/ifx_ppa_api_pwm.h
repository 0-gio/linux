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
** COPYRIGHT    :              Copyright (c) 2009
**                          Lantiq Deutschland GmbH
**                   Am Campeon 3; 85579 Neubiberg, Germany
**
**   For licensing information, see the file 'LICENSE' in the root folder of
**   this software module.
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
extern void ifx_ppa_pwm_init(void);

/*! 
   \brief exit ppa pwm 
   \return 
*/ 
extern void ifx_ppa_pwm_exit(void);

 /*! 
   \brief Get current ppa power state.
   \param[in] flag future usage only
   \return current state: From IFX_PMCU_STATE_D0 to IFX_PMCU_STATE_D3
*/ 
extern IFX_PMCU_STATE_t ppa_pwm_get_current_status(int32_t flag);

 /*! 
   \brief Set  ppa power state.
   \param[in] e_state new ppa pwm status. its value is from from IFX_PMCU_STATE_D0 to IFX_PMCU_STATE_D3
   \param[in] flag future usage only
   \return returns 
			- IFX_SUCCESS 
			- IFX_FAILURE 
*/ 
extern int32_t ppa_pwm_set_current_state(IFX_PMCU_STATE_t e_state, int32_t flag);

extern void ifx_ppa_pwm_init(void);
extern void ifx_ppa_pwm_exit(void);

/* @} */


#endif  //  __IFX_PPA_API_PWM_H__20091216_1952__
