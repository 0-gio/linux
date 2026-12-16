/*
 *
 * File Name: boot_monitor_internal.h
 * Description:
 * Functions and typedefs for internal use by Boot monitor
 *
 *  GPL LICENSE SUMMARY
 *
 *  Copyright(c) 2019 Intel Corporation. All rights reserved.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of version 2 of the GNU General Public License as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope that it will be useful, but
 *  WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program; if not, write to the Free Software
 *  Foundation, Inc., 51 Franklin St - Fifth Floor, Boston, MA 02110-1301 USA.
 *  The full GNU General Public License is included in this distribution
 *  in the file called LICENSE.GPL.
 *
 *  Contact Information:
 *    Intel Corporation
 *    2200 Mission College Blvd.
 *    Santa Clara, CA  97052
 *
 */

/*-----------------------------------------------------------------------------
* File Name: boot_monitor_internal.h
*------------------------------------------------------------------------------
*/
#ifndef  _BOOT_MONITOR_INTERNAL_H_
#define  _BOOT_MONITOR_INTERNAL_H_
#define  NSEC_PER_CENTISEC 10000000UL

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

/**************************************************************************/
/*! \fn int boot_monitor_time_capture_get_time_stamp(BOOT_MONITOR_EVENT_e event, struct timespec *res)
 **************************************************************************
 *  \brief Returns timestamp of specified event.
 *  \param [in] event - enum of time event in the system.
 *  \param [out] res - pointer to buffer which will hold the timestamp of the specified event.
 *  \return 0 if ok -1 if fail
 **************************************************************************/
int boot_monitor_time_capture_get_timestamp(BOOT_MONITOR_EVENT_e event, struct timespec *res);

/**************************************************************************/
/*! \fn int time_capture_init(void)
 **************************************************************************
 *  \brief  Initialize Boot Monitor time capture functionality.
 *  \return 0 if ok -1 if error
 **************************************************************************/
int time_capture_init(void);

/**************************************************************************/
/*! \fn void time_capture_exit(void)
 **************************************************************************
 *  \brief  Exit Boot Monitor time capture functionality.
 *  \return VOID
 **************************************************************************/
void time_capture_exit(void);

#endif

#ifdef CONFIG_AVAILABLE_MEM_MONITOR

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/**************************************************************************/
/*! \fn long set_mem_capture_stop_event(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief This function sets mem_capture_stop_event to given event.
 *  \param [in] event - event to set.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long set_mem_capture_stop_event(BOOT_MONITOR_EVENT_e event);
#endif

/**************************************************************************/
/*! \fn void set_mem_capture_timeout(unsigned long time_in_sec)
 **************************************************************************
 *  \brief This function sets mem_capture_timeout to given value in seconds.
 *  \param [in] time_in_sec - time to set.
 *  \return VOID
 **************************************************************************/
void set_mem_capture_timeout(unsigned long time_in_sec);

/**************************************************************************/
/*! \fn long set_mem_capture_resolution_time(unsigned long res_time)
 **************************************************************************
 *  \brief This function sets mem_capture_resolution_time to given 
 *         time value in msec.
 *  \param [in] res_time - resolution time to set.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long set_mem_capture_resolution_time(unsigned long res_time);

/**************************************************************************/
/*! \fn long set_mem_capture_active(unsigned long set_active)
 **************************************************************************
 *  \brief  This function starts or stop available memory monitor.
 *  \param [in] set_active - 1 to start monitor, 0 to stop.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long set_mem_capture_active(unsigned long set_active);

/**************************************************************************/
/*! \fn long get_mem_capture_stat(MEM_CAPTURE_STAT_t* memStat)
 **************************************************************************
 *  \brief  This function copies mem capture stat to userspace buffer
 *          pointed by memStat.
 *  \param [out] memStat - pointer to a buffer that will contain mem capture stat.
 *  \return 0 if ok -1 if error
 **************************************************************************/
long get_mem_capture_stat(MEM_CAPTURE_STAT_t* memStat);

#ifdef CONFIG_INTEL_BOOT_MONITOR_TIME_CAPTURE
/**************************************************************************/
/*! \fn int mem_capture_handle_event(BOOT_MONITOR_EVENT_e event)
 **************************************************************************
 *  \brief  Handling of occured event: it includes saving event stat(if 
 *          necessary) and polling start(if necessary)
 *  \param [in] event - enum of time event in the system
 *  \return 0 if ok -1 if error
 **************************************************************************/
int mem_capture_handle_event(BOOT_MONITOR_EVENT_e event);
#endif

/**************************************************************************/
/*! \fn int mem_capture_init(void)
 **************************************************************************
 *  \brief  mem capture initialization.
 *
 *  \return 0 if ok -1 if error
 **************************************************************************/
int mem_capture_init(void);

/**************************************************************************/
/*! \fn void mem_capture_exit(void)
 **************************************************************************
 *  \brief  mem capture exit.
 *
 *  \return VOID
 **************************************************************************/
void mem_capture_exit(void);

#endif /* CONFIG_AVAILABLE_MEMORY_MONITOR */

#endif /* _BOOT_MONITOR_INTERNAL_H_ */

