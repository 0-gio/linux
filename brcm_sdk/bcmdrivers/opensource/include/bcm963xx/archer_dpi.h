/*
* <:copyright-BRCM:2025:DUAL/GPL:standard
*
*    Copyright (c) 2025 Broadcom
*    All Rights Reserved
*
* Unless you and Broadcom execute a separate written software license
* agreement governing use of this software, this software is licensed
* to you under the terms of the GNU General Public License version 2
* (the "GPL"), available at http://www.broadcom.com/licenses/GPLv2.php,
* with the following added to such license:
*
*    As a special exception, the copyright holders of this software give
*    you permission to link this software with independent modules, and
*    to copy and distribute the resulting executable under terms of your
*    choice, provided that you also meet, for each linked independent
*    module, the terms and conditions of the license of that module.
*    An independent module is a module which is not derived from this
*    software.  The special exception does not apply to any modifications
*    of the software.
*
* Not withstanding the above, under no circumstances may you combine
* this software in any way with any other Broadcom software provided
* under a license other than the GPL, without Broadcom's express prior
* written consent.
*
* :>
*/

/*
*******************************************************************************
* File Name  : archer_dpi.h
*
* Description: Archer Header File
*
*******************************************************************************
*/

#ifndef __ARCHER_DPI_H__
#define __ARCHER_DPI_H__

/*
**********************************
* Interface for Archer DPI
**********************************
*/
typedef enum {
    ARCHER_DPI_MODE_DISABLE = 0,
    ARCHER_DPI_MODE_ENABLE,
    ARCHER_DPI_MODE_SERVICE_QUEUE,
    ARCHER_DPI_MODE_MAX
} archer_dpi_mode_t;

#if defined(HW_SVQ_SHAPER)
#define ARCHER_DPI_DS_QUEUE_MAX       16
#define ARCHER_DPI_US_QUEUE_MAX        4
#define ARCHER_DPI_BYPASS_QUEUE       20
#define ARCHER_DPI_BW_MIN_LIMIT       66
#else
#define ARCHER_DPI_BYPASS_QUEUE       31
#define ARCHER_DPI_DS_QUEUE_MAX       31
#define ARCHER_DPI_US_QUEUE_MAX       4
#define ARCHER_DPI_BW_MIN_LIMIT       40
#endif

int archer_gpl_dpi_mode_set(archer_dpi_mode_t mode);
int archer_gpl_dpi_ds_port_config(int kbps, int mbs);
int archer_gpl_dpi_ds_queue_config(unsigned int queue_index, int min_kbps, int min_mbs, int max_kbps, int max_mbs);
int archer_gpl_dpi_sq_is_enabled(unsigned int queue_index);

#endif /* __ARCHER_DPI_H__ */
