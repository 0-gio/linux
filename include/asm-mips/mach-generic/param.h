/*
 * This file is subject to the terms and conditions of the GNU General Public
 * License.  See the file "COPYING" in the main directory of this archive
 * for more details.
 *
 * Copyright (C) 2003 by Ralf Baechle
 */
#ifndef __ASM_MACH_GENERIC_PARAM_H
#define __ASM_MACH_GENERIC_PARAM_H

#if defined(CONFIG_AVM_MIPS_PROFILING) 
#if CONFIG_AVM_PROFILING_TRACE_MODE == 0 || CONFIG_AVM_PROFILING_TRACE_MODE == 10
#define HZ		100		/* Internal kernel timer frequency */
#elif CONFIG_AVM_PROFILING_TRACE_MODE == 1
#define HZ		250		/* Internal kernel timer frequency */
#elif CONFIG_AVM_PROFILING_TRACE_MODE == 2
#define HZ		1000		/* Internal kernel timer frequency */
#else 
#error "CONFIG_AVM_PROFILING_TRACE_MODE must be 0 | 1 | 2 | 10"
#endif
#else /*--- #if (defined(CONFIG_AVM_MIPS_PROFILING) ---*/
#define HZ		100		/* Internal kernel timer frequency */
#endif /*--- #else ---*/ /*--- #if (defined(CONFIG_AVM_MIPS_PROFILING) ---*/

#endif /* __ASM_MACH_GENERIC_PARAM_H */
