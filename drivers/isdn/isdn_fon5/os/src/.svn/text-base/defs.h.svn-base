/* 
 * defs.h
 * Copyright (C) 2002, AVM GmbH. All rights reserved.
 * 
 * This Software is  free software. You can redistribute and/or
 * modify such free software under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 * 
 * The free software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 * Lesser General Public License for more details.
 * 
 * You should have received a copy of the GNU Lesser General Public
 * License along with this Software; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA, or see
 * http://www.opensource.org/licenses/lgpl-license.html
 * 
 * Contact: AVM GmbH, Alt-Moabit 95, 10559 Berlin, Germany, email: info@avm.de
 */

#ifndef __have_defs_h__
#define __have_defs_h__

#ifndef LINUX_VERSION_CODE
# include <linux/version.h>
#endif

#ifndef TRUE
# define TRUE		(1==1)
# define FALSE		(1==0)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__AR7__)
# define PRODUCT_LOGO	"AVM F!Box"
# define INTERFACE	"ar7"
#elif defined (__fcclassic__)
# define PRODUCT_LOGO	"AVM FRITZ!Card Classic"
# define INTERFACE	"isa"
#elif defined (__fcpnp__)
# define PRODUCT_LOGO	"AVM FRITZ!Card PnP"
# define INTERFACE	"pnp"
#elif defined (__fcpcmcia__)
# define PRODUCT_LOGO	"AVM FRITZ!Card PCMCIA"
# define INTERFACE	"pcmcia"
#elif defined (__fcpci__)
# define PRODUCT_LOGO	"AVM FRITZ!Card PCI"
# define INTERFACE	"pci"
#endif
#define DRIVER_LOGO	PRODUCT_LOGO " driver"
#define SHORT_LOGO	"fritz-" INTERFACE

#define	REV_DEFAULT	"0.5.3"

/* Virtual controllers... */
/*--- #define    __AR7_VCTRLS__ ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__AR7_VCTRLS__) && !defined (__AR7__)
# undef __AR7_VCTRLS__
#endif

#if defined (__AR7_VCTRLS__)
/*
 * Configure N virtual controllers to kcapi, allow only one of them to accept 
 * CAPI_REGISTER/CAPI_RELEASE (the so-called "leading controller" which is 
 * expected to exist always). Controllers are stored in an array which is then 
 * iterated by function ctrl_by_number, parameter: CAPI controller number. For 
 * an optimization and its prerequisites, look into driver.c and search for 
 * #define symbol __AR7_LINEAR__ ...
 */
# define	NVCTRL			CONFIG_VCTRLS_NUMBER	/* Number of virtual controllers */
# define	VCTRL_MUSTHAVE		0	/* Index of "leading controller" */

# if VCTRL_MUSTHAVE >= NVCTRL
#  error MUSTHAVE controller out of range!
# endif
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
// #define	LOG_MESSAGE_TIMING

#if defined (LOG_MESSAGE_TIMING)
/*
 * #define LOG_MESSAGE_TIMING to activate...
 *
 * - Simple DATA_B3_REQ-Queue-Monitoring: "Queue empty" detection...
 * - Timing for DATA_B3_REQ --> DATA_B3_CONF (paired)
 * - Timing for DATA_B3_CONF --> next DATA_B3_REQ (NOT paired)
 * - Latency IRQ --> Scheduler run
 */
#if !defined (OSDEBUG)
#define	OSDEBUG
#endif

#define LOG_TIMER
#define	LOG_TIMER_NOPRINT
#define LOG_TIMER_DELAYTEST
#endif

#if defined (OSDEBUG) && defined (NDEBUG)
# undef NDEBUG
#endif

#define	UNUSED_ARG(x)		(x)=(x)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined (CONFIG_FBOX_FAX)
#define	MIN_LIB_HEAP_SIZE	0
#define	MAX_LIB_HEAP_SIZE	0
#else
#define	KB			1024
#define	MIN_LIB_HEAP_SIZE	(64 * KB)
#define	MAX_LIB_HEAP_SIZE	(600 * KB)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 3, 13)
# define GET_PCI_BASE(d, r)	(d)->base_address[r]
#else
# define GET_PCI_BASE(d, r)	(d)->resource[r].start
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 3, 43)
# define KFREE_SKB(x)	dev_kfree_skb(x)
#else
# include <linux/netdevice.h>
# define KFREE_SKB(x)	dev_kfree_skb_any(x)
#endif

#if defined (CONFIG_ISAPNP_MODULE) && !defined (CONFIG_ISAPNP)
#define CONFIG_ISAPNP
#endif

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 5, 0)
typedef void irqreturn_t;

#define IRQ_NONE
#define IRQ_HANDLED
#define IRQ_RETVAL(x)
#endif

#endif

