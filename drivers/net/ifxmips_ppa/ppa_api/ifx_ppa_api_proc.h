#ifndef __IFX_PPA_API_PROC_H__20081103_2009__
#define __IFX_PPA_API_PROC_H__20081103_2009__



/*******************************************************************************
**
** FILE NAME    : ifx_ppa_api_proc.h
** PROJECT      : PPA
** MODULES      : PPA API (Routing/Bridging Acceleration APIs)
**
** DATE         : 3 NOV 2008
** AUTHOR       : Xu Liang
** DESCRIPTION  : PPA Protocol Stack Hook API Proc Filesystem Functions Header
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
** $Date        $Author         $Comment
** 03 NOV 2008  Xu Liang        Initiate Version
*******************************************************************************/
/*! \file ifx_ppa_api_proc.h
    \brief This file contains all proc api.
*/

/** \defgroup PPA_PROC_API PPA Proc API
    \brief  PPA Proc API provide a ppa configure command to let user comfigure PPA
            - ifx_ppa_api_proc.h: Header file for PPA PROC API
            - ifx_ppa_api_proc.c: C Implementation file for PPA API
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

/*
 *  Init/Uninit Functions
 */
/*! \fn ppa_api_proc_file_create
    \brief This function to create ppa proc 
*/
void ppa_api_proc_file_create(void);

/*! \fn ppa_api_proc_file_destroy
    \brief This function to destroy ppa proc 
*/

void ppa_api_proc_file_destroy(void);



/* @} */
#endif  //  __IFX_PPA_API_PROC_H__20081103_2009__
