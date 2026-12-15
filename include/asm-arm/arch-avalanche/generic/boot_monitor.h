/*

  This file is provided under a dual BSD/GPLv2 license.  When using or
  redistributing this file, you may do so under either license.

  GPL LICENSE SUMMARY

  Copyright(c) 2014-2019 Intel Corporation.

  This program is free software; you can redistribute it and/or modify
  it under the terms of version 2 of the GNU General Public License as
  published by the Free Software Foundation.

  This program is distributed in the hope that it will be useful, but
  WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
  General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
  The full GNU General Public License is included in this distribution
  in the file called LICENSE.GPL.


  Contact Information:
  Intel Corporation
  2200 Mission College Blvd.
  Santa Clara, CA  97052

  BSD LICENSE

  Copyright(c) 2014-2019 Intel Corporation. All rights reserved.

  Redistribution and use in source and binary forms, with or without
  modification, are permitted provided that the following conditions
  are met:

    * Redistributions of source code must retain the above copyright
      notice, this list of conditions and the following disclaimer.

    * Redistributions in binary form must reproduce the above copyright
      notice, this list of conditions and the following disclaimer in
      the documentation and/or other materials provided with the
      distribution.

    * Neither the name of Intel Corporation nor the names of its
      contributors may be used to endorse or promote products derived
      from this software without specific prior written permission.

  THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
  "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
  LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
  A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
  OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
  LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
  DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
  THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
  (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
  OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
*/

/*-----------------------------------------------------------------------------
* File Name: boot_monitor.h
*------------------------------------------------------------------------------
*/
#ifndef  _BOOT_MONITOR_H_
#define  _BOOT_MONITOR_H_
#ifdef __KERNEL__
#include <_tistdtypes.h>
#include <linux/fs.h>
#include <linux/time.h>
#endif

#ifdef CONFIG_INTEL_BOOT_MONITOR

#define BOOT_MONITOR_DEV_NAME "boot_monitor"
#define BOOT_MONITOR_INTERFACE_DRIVER_DEV "/dev/" BOOT_MONITOR_DEV_NAME

#endif /* CONFIG_INTEL_BOOT_MONITOR */

/* ******************************************************************** */
/*                                                                      */
/*                                                                      */
/*                   Boot Monitor Kernel module header                  */
/*                                                                      */
/*                                                                      */
/* ******************************************************************** */

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE

#define BOOT_MONITOR_TIME_CAPTURE_PROC_NAME "time_capture"
#define BOOT_MONITOR_TIME_CAPTURE_PROC "/proc/" BOOT_MONITOR_TIME_CAPTURE_PROC_NAME

/*-------------------------------------------------------------------------------------------
*
* Boot monitor
*
* This module is used for measuring the boot time of events in the system.
* In order to add a new event one must insert a new time capturing enum
* and a title to the BOOT_MONITOR_EVENT_e enum and the eventsToString[] array below
* respectively, both on the same index, while incrementing BOOT_MONITOR_EVENTS_COUNT by one.
*
* Afterwards one needs to insert a line in the code where the time capturing
* would be done.
*
* For user space applications one should use the time_capture lib (part of ticc)
* include "time_capture_api.h" header and use the following:
* BM_TimeCapture(BOOT_MONITOR_EVENT_e event) command in the place measure is required.
*
* For kernel space time measuring one should use the
* BM_setEventTime(BOOT_MONITOR_EVENT_e event) command in the place measure is required.
*
* If CONFIG_AVAILABLE_MEM_MONITOR is enabled this module will also poll current free available
* memory at regular time intervals and store min/avg/max values. On incoming boot event
* module will save currently stored min/avg/max values as statistic for this evend and clear
* its temporary buffers so already gathered data wont affect statistic for next boot event.
*
* Memory polling is configured by next kernel configs:
* CONFIG_AVAILABLE_MEM_MONITOR_START_EVENT - Event ID number on which polling will start.
* CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT - Event ID number on which polling should stop.
* CONFIG_AVAILABLE_MEM_MONITOR_TIMEOUT_SEC - time in sec after which polling should stop.
* CONFIG_AVAILABLE_MEM_MONITOR_RES_TIME_MSEC - time in msec between memory measurements.
*--------------------------------------------------------------------------------------------
*/

/*! \def BOOT_MONITOR_EVENTS(__MOD, SEPARATOR)
    \brief X-MACRO hardcoded table for IDs and titles of Boot Monitor events.
    \note Each event represents a line in the code where a time and memory 
          captures are being sampled.
    \attention If you change amount of events you might also need to update 
               start and stop event configs(CONFIG_AVAILABLE_MEM_MONITOR_START_EVENT,
               CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT) in Kconfig.
*/
#define BOOT_MONITOR_EVENTS(__MOD, SEPARATOR) \
    __MOD(BOOT_MONITOR_EVENT_RCS, "RCS script start") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_PCD, "PCD Start") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_DOCSIS_SCAN, "Docsis Scan start") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_DOCSIS_PROV, "Docsis IP provisioning start") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_CONF_FILE, "Docsis Config file downloaded") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_IP_PROV, "Docsis IP provisioning successful") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_DOCSIS_OP, "Docsis Operational") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_VOICE, "Voice Provisioned") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_DIAL_TONE, "Dial tone gained") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_GW_IPV4, "GW got IPv4 address") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_GW_IPV6, "GW got IPv6 address") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_WIFI, "WiFi initialized") SEPARATOR \
    __MOD(BOOT_MONITOR_EVENT_VFE_VMA, "VFE_VMA ready")

#define COMMA ,

/* Mod that extracts event names from BOOT_MONITOR_EVENTS define */
#define NAME_MOD(a, b) a

/* Mod that extracts string literals from BOOT_MONITOR_EVENTS define */
#define STRING_LITERAL_MOD(a, b) b

#define LAST_ARGUMENT(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, ...) a19
#define COUNT_ARGUMENTS(...) LAST_ARGUMENT(__VA_ARGS__, 19, 18, 17, 16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1, 0)
#define APPLY_MACRO(MACRO, ARG)  MACRO(ARG)

#define BOOT_MONITOR_EVENTS_COUNT (APPLY_MACRO(COUNT_ARGUMENTS, BOOT_MONITOR_EVENTS(STRING_LITERAL_MOD, COMMA)))

#define BOOT_MONITOR_EVENT_UNDEFINED 100

#if BOOT_MONITOR_EVENT_UNDEFINED < BOOT_MONITOR_EVENTS_COUNT
#error "Wrong value of BOOT_MONITOR_EVENT_UNDEFINED: it should be greater or equal to BOOT_MONITOR_EVENTS_COUNT so it won't overlap with value of some event."
#error "If value of the last event in BOOT_MONITOR_EVENTS become greater or equal to BOOT_MONITOR_EVENT_UNDEFINED after you have inserted additional events"
#error "into this macro, you should update value of BOOT_MONITOR_EVENT_UNDEFINED and all configs that have used old value of BOOT_MONITOR_EVENT_UNDEFINED"
#endif

#ifdef CONFIG_AVAILABLE_MEM_MONITOR
#if CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT >= BOOT_MONITOR_EVENTS_COUNT && CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT != BOOT_MONITOR_EVENT_UNDEFINED
# error "Wrong value of CONFIG_AVAILABLE_MEM_MONITOR_STOP_EVENT: it should be smaller than BOOT_MONITOR_EVENTS_COUNT or equal to BOOT_MONITOR_EVENT_UNDEFINED."
#endif
#if CONFIG_AVAILABLE_MEM_MONITOR_START_EVENT >= BOOT_MONITOR_EVENTS_COUNT && CONFIG_AVAILABLE_MEM_MONITOR_START_EVENT != BOOT_MONITOR_EVENT_UNDEFINED
# error "Wrong value of CONFIG_AVAILABLE_MEM_MONITOR_START_EVENT: it should be smaller than BOOT_MONITOR_EVENTS_COUNT or equal to BOOT_MONITOR_EVENT_UNDEFINED."
#endif
#endif

/*! \enum BOOT_MONITOR_EVENT_e
    \brief Boot Monitor events listing */
typedef enum
{
    BOOT_MONITOR_EVENTS(NAME_MOD, COMMA)
} BOOT_MONITOR_EVENT_e;

#endif /* CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE */

/* ******************************************************************** */
/*                                                                      */
/*                                                                      */
/*           Mem capture userspace interface                            */
/*                                                                      */
/*                                                                      */
/* ******************************************************************** */

#ifdef CONFIG_AVAILABLE_MEM_MONITOR

#define BOOT_MONITOR_PROC_NAME "boot_monitor"
#define BOOT_MONITOR_PROC "/proc/" BOOT_MONITOR_PROC_NAME

/* procfs entry for memcapture debugging */
#define MEM_CAPTURE_DEBUG_PROC_NAME "mem_capture"

/*
** This struct hold memory stat for specific time interval.
*/
typedef struct
{
    Uint64    min_val;
    Uint64    max_val;
    Uint64    sum;
    Uint64    amount_of_samples;
} MEM_CAPTURE_EVENT_STAT_t;

/*
** This struct holds all data gathered by available memory monitor.
*/

typedef struct
{
#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
    MEM_CAPTURE_EVENT_STAT_t    boot[BOOT_MONITOR_EVENTS_COUNT];
#endif
    MEM_CAPTURE_EVENT_STAT_t    post_boot;
} MEM_CAPTURE_STAT_t;

#endif /* CONFIG_AVAILABLE_MEM_MONITOR */

/* ******************************************************************** */
/*                                                                      */
/*                                                                      */
/*           Boot Monitor kernel interface                              */
/*                                                                      */
/*                                                                      */
/* ******************************************************************** */

#ifdef __KERNEL__

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE

/**************************************************************************/
/*! \fn int BM_setEventTime(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  Takes a time stamp measurement and adds it to TIME CAPTURE times db.
 *          If CONFIG_AVAILABLE_MEM_MONITOR is enabled it also starts
 *          free available memory polling timer (if received event
 *          is mem_capture start event) and saves boot step mem statistic.
 *  \param [in] event - enum value of time event in the system
 *  \return 0 if ok -1 if error
 **************************************************************************/
int BM_setEventTime(BOOT_MONITOR_EVENT_e event);

#endif /* CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE */

#endif /* __KERNEL__ */

/* IOCTL commands:

   If you are adding new ioctl's to the kernel, you should use the _IO
   macros defined in <linux/ioctl.h> _IO macros are used to create ioctl numbers:

    _IO(type, nr)         - an ioctl with no parameter.
   _IOW(type, nr, size)  - an ioctl with write parameters (copy_from_user), kernel would actually read data from user space
   _IOR(type, nr, size)  - an ioctl with read parameters (copy_to_user), kernel would actually write data to user space
   _IOWR(type, nr, size) - an ioctl with both write and read parameters

   'Write' and 'read' are from the user's point of view, just like the
    system calls 'write' and 'read'.  For example, a SET_FOO ioctl would
    be _IOW, although the kernel would actually read data from user space;
    a GET_FOO ioctl would be _IOR, although the kernel would actually write
    data to user space.

    The first argument to _IO, _IOW, _IOR, or _IOWR is an identifying letter
    or number from the SoC_ModuleIds_e enum located in this file.

    The second argument to _IO, _IOW, _IOR, or _IOWR is a sequence number
    to distinguish ioctls from each other.

   The third argument to _IOW, _IOR, or _IOWR is the type of the data going
   into the kernel or coming out of the kernel (e.g.  'int' or 'struct foo').

   NOTE!  Do NOT use sizeof(arg) as the third argument as this results in
   your ioctl thinking it passes an argument of type size_t.

*/

#define BOOT_MONITOR_MODULE_ID                          (0x87)

/* ******************************************************************** */
/*                                                                      */
/*                                                                      */
/*           Time capture IOCTL interface                               */
/*                                                                      */
/*                                                                      */
/* ******************************************************************** */

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE

#define BOOT_MONITOR_EVENT_CMD                          _IOW(BOOT_MONITOR_MODULE_ID, 1, unsigned long)

#endif /* CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE */

/* ******************************************************************** */
/*                                                                      */
/*                                                                      */
/*           Mem capture IOCTL interface                                */
/*                                                                      */
/*                                                                      */
/* ******************************************************************** */

#ifdef CONFIG_AVAILABLE_MEM_MONITOR

/*! \def BOOT_MONITOR_SET_MEM_CAPTURE_STOP_EVENT_CMD
 **************************************************************************
 *  \brief  This command sets an event that will stop mem capture.
 *          Arg should resemble a time event listed in BOOT_MONITOR_EVENT_e enum.
 *          If stop event value equals value of BOOT_MONITOR_EVENTS_COUNT
 *          mem capture wont stop by stop event.
 *  \note   Receives an unsigned long that corresponds to one of the
 *          BOOT_MONITOR_EVENTS defined in this file.
 *  \note   The following is an IOCTL Write command.
 **************************************************************************/
#define BOOT_MONITOR_SET_MEM_CAPTURE_STOP_EVENT_CMD     _IOW(BOOT_MONITOR_MODULE_ID, 2, unsigned long)

/*! \def BOOT_MONITOR_SET_MEM_CAPTURE_TIMEOUT_CMD
 **************************************************************************
 *  \brief  This command sets mem capture maximum work time.
 *          Arg should resemble a time value measured in seconds.
 *          If timeout value is 0 mem capture wont stop by timeout.
 *  \note   Receives an unsigned long, a mem capture timeout in seconds.
 *  \note   The following is an IOCTL Write command.
 **************************************************************************/
#define BOOT_MONITOR_SET_MEM_CAPTURE_TIMEOUT_CMD        _IOW(BOOT_MONITOR_MODULE_ID, 3, unsigned long)

/*! \def BOOT_MONITOR_SET_MEM_CAPTURE_RES_TIME_CMD
 **************************************************************************
 *  \brief  This command sets time between memory measurements.
 *          Arg should resemble a time value measured in msec.
 *  \note   Receives an unsigned long, a mem capture resolution time in msec.
 *  \note   The following is an IOCTL Write command.
 **************************************************************************/
#define BOOT_MONITOR_SET_MEM_CAPTURE_RES_TIME_CMD       _IOW(BOOT_MONITOR_MODULE_ID, 4, unsigned long)

/*! \def BOOT_MONITOR_SET_MEM_CAPTURE_ACTIVE_CMD
 **************************************************************************
 *  \brief  This command starts/stops mem capture.
 *  \note   Receives an unsigned long, a mem capture active boolean
 *          1 - start monitor, 0 - stop monitor.
 *  \note   The following is an IOCTL Write command.
 **************************************************************************/
#define BOOT_MONITOR_SET_MEM_CAPTURE_ACTIVE_CMD         _IOW(BOOT_MONITOR_MODULE_ID, 5, unsigned long)

/*! \def BOOT_MONITOR_SET_MEM_CAPTURE_ACTIVE_CMD
 **************************************************************************
 *  \brief  This command writes all statistics gathered by the monitor
 *          into a buffer pointed by argument.
 *  \note   Receives a buffer pointer the corresponds to MEM_CAPTURE_STAT_t objet.
 *  \note   The following is an IOCTL Read command.
 **************************************************************************/
#define BOOT_MONITOR_GET_MEM_STAT_CMD                   _IOR(BOOT_MONITOR_MODULE_ID, 6, MEM_CAPTURE_STAT_t*)

#endif /* CONFIG_AVAILABLE_MEM_MONITOR */

#endif /* _BOOT_MONITOR_H_ */

