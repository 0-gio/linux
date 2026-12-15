/*
 * This file is subject to the terms and conditions of the GNU General Public
 * License.  See the file "COPYING" in the main directory of this archive
 * for more details.
 *
 * Copyright (C) 2003 by Ralf Baechle
 */
#ifndef __ASM_MACH_GENERIC_PARAM_H
#define __ASM_MACH_GENERIC_PARAM_H

#if defined(CONFIG_MIPS_OHIO_SIMPLE_PROFILING) && CONFIG_MIPS_OHIO_SIMPLE_PROFILING > 1
#define HZ		1000		/* Internal kernel timer frequency */
#else /*--- #if defined(CONFIG_MIPS_OHIO_SIMPLE_PROFILING) && CONFIG_MIPS_OHIO_SIMPLE_PROFILING > 0 ---*/
#define HZ		100		/* Internal kernel timer frequency */
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_MIPS_OHIO_SIMPLE_PROFILING) && CONFIG_MIPS_OHIO_SIMPLE_PROFILING > 0 ---*/

#endif /* __ASM_MACH_GENERIC_PARAM_H */
