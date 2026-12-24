/******************************************************************************
**
** FILE NAME    : ifxmips_pmcu.h
** PROJECT      : IFX UEIP
** MODULES      : PMCU header file
**
** DATE         : 30 NOV 2009
** AUTHOR       : Lin Mars
** DESCRIPTION  : Power management control unit driver
** COPYRIGHT    :   Copyright (c) 2006
**      Infineon Technologies AG
**      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 30 NOV 2009  Lin Mars        The first UEIP release
*******************************************************************************/
#ifndef _IFXMIPS_PMCU_H_
#define _IFXMIPS_PMCU_H_

#include "ifx_pmcu.h"

typedef struct state_list_t
{
	IFX_PMCU_MODULE_STATE_t state;
	struct state_list_t* next;
}STATE_LIST_t;

typedef struct
{
	STATE_LIST_t* req;
	STATE_LIST_t* nallow;
}STATE_PREREQ_t;

typedef struct
{
	IFX_PMCU_REGISTER_t	*pmcuRegister[MAX_PMCU_SUB_MODULE];
	IFX_PMCU_STATE_t	pmcuState[MAX_PMCU_SUB_MODULE];
	IFX_PMCU_STATE_t	pmcuOldState[MAX_PMCU_SUB_MODULE];
	IFX_uint32_t		dbgFlag;
	IFX_char_t		*pmcuModuleName;
} IFX_PMCU_MAP_t;

typedef struct
{
	IFX_PMCU_MODULE_STATE_t Target;
	IFX_PMCU_MODULE_STATE_t Req;
} STATE_TRANSITION_MAP_t;

/**
 * \fn IFX_return_t ifx_pmcu_prechange (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t pmcuState)
 * \brief Apply all callbacks registered to be executed before a state change for pmcuModule
 * 
 * \param   pmcuModule      Module
 * \param   newState        New state
 * \param   oldState        Old state
 * \return  IFX_SUCCESS     successful
 * \return  IFX_ERROR       error
 * \ingroup IFX_PMCU_KERNEL
 */
IFX_PMCU_RETURN_t ifx_pmcu_prechange (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t newState, IFX_PMCU_STATE_t oldState);

/**
 * \fn IFX_return_t ifx_pmcu_postchange (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t pmcuState)
 * \brief Apply all callbacks registered to be executed before a state change for pmcuModule
 * 
 * \param   pmcuModule      Module
 * \param   newState        New state
 * \param   oldState        Old state
 * \return  IFX_SUCCESS     successful
 * \return  IFX_ERROR       error
 * \ingroup IFX_PMCU_KERNEL
 */
IFX_PMCU_RETURN_t ifx_pmcu_postchange (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t newState, IFX_PMCU_STATE_t oldState);

#endif	/* _IFXMIPS_PMCU_H_ */

