/*
 *
 * pformCfg.h
 * Description:
 * platform configuration file
 *
 *
 * Copyright (C) 2008, Texas Instruments, Incorporated
 *
 *  This program is free software; you can distribute it and/or modify it
 *  under the terms of the GNU General Public License (Version 2) as
 *  published by the Free Software Foundation.
 *
 *  This program is distributed in the hope it will be useful, but WITHOUT
 *  ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 *  FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
 *  for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with this program; if not, write to the Free Software Foundation, Inc.,
 *  59 Temple Place - Suite 330, Boston MA 02111-1307, USA.
 *
 */

#ifndef __PFORM_CFG_H__
#define __PFORM_CFG_H__

#include <linux/module.h>

#include <mach/generic/soc.h>
#include <mach/generic/ti_gpl_wrapper.h>
#include <mach/generic/ramtest.h>

//#if defined(CONFIG_MACH_PUMA5)
#include <mach/puma5.h>
#include <mach/puma5_clk_cntl.h>
#include <mach/puma5_boards.h>
#include <mach/generic/avalanche_io_power_cntl.h>
#if defined(CONFIG_ARM_AVALANCHE_INTC)
#include <mach/puma5_intc.h>
#endif
#include <mach/puma5_cppi.h>
#include <mach/generic/pal_cppi41.h>
#include <mach/puma5_spi.h>
//#endif


#if defined(CONFIG_ARM_AVALANCHE_INTC)
#include <mach/generic/avalanche_intc.h>
#include <mach/generic/avalanche_intd.h>
#endif

#if defined(CONFIG_ARM_AVALANCHE_PCI)
#include <mach/generic/avalanche_pci.h>
#endif

#if defined(CONFIG_ARM_AVALANCHE_QUICK_IIC)
#include <mach/generic/avalanche_i2c.h>
#endif

#include <mach/generic/haltypes.h>

#if defined(CONFIG_ARM_AVALANCHE_LED)
#include <mach/generic/led_ioctl.h>
#include <mach/generic/led_config.h>
#include <mach/generic/led_hal.h>
#endif

#if defined(CONFIG_ARM_AVALANCHE_COLORED_LED)
#include <mach/generic/led_hal.h>
#endif

#if defined(CONFIG_DMA_NONCOHERENT)
#ifdef CONFIG_K0_COHERENCY_ALGO_WT_WA
#define MIPS_4KC
#else
#define MIPS_4KEC
#endif
#endif

#if defined(CONFIG_CPU_BIG_ENDIAN)
#define PAL_NATIVE_ENDIAN_BIG
#endif


#if !defined(CONFIG_DMA_NONCOHERENT) && !defined(CONFIG_MIPS_UNCACHED)
#error "Error in MIPS cache configuration. PAL SYS cache APIs will not work."
#endif

#endif /* __PFORM_CFG_H__ */
