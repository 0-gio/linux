/*
 * driver.c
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

#include <asm/io.h>
#include <asm/irq.h>
#include <asm/atomic.h>
#include <asm/system.h>
#include <linux/version.h>
#include <linux/ioport.h>
#include <linux/sched.h>
#include <linux/interrupt.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include <linux/tqueue.h>
#endif
#include <linux/skbuff.h>
#include <linux/kernel.h>
#include <linux/smp.h>
#include <linux/ctype.h>
#include <linux/capi.h>
#include <linux/kernelcapi.h>
#include <linux/timer.h>
#include <linux/string.h>
#include <stdarg.h>
#include "ca.h"
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include "capilli.h"
#else
#include <linux/isdn/capilli.h>
#endif
#include <linux/isdn/capiutil.h>
#include <linux/isdn/capicmd.h>
#include "main.h"
#include "tables.h"
#include "queue.h"
#include "tools.h"
#include "defs.h"
#include "lib.h"
#include "driver.h"

#if (CONFIG_FBOX_UBIK2 != 0)
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/interrupt.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/config.h>
#include <linux/slab.h>
#include <asm/fcntl.h>
#include <asm/ioctl.h>
#include <linux/devfs_fs_kernel.h>
#include <linux/fs.h>
#include <asm/semaphore.h>
#include <asm/errno.h>
#include <linux/wait.h>
#include <linux/vmalloc.h>
#include <linux/poll.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include <asm/smplock.h>
#endif
#include <linux/ubik2_interface.h>
#endif /*--- #if (CONFIG_FBOX_UBIK2 != 0) ---*/

#if (CONFIG_FBOX_UBIK2 == 5)
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
#include <asm/mips-boards/ohioint.h>
#endif
#endif

#if defined (LOG_MESSAGES)
# define mlog		log
#else
# define mlog(f, a...)
#endif

#define	__entry

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,4,0)
#error This module depends on tasklets (introduced with kernel 2.4)!
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__AR7__)
# define	IO_RANGE		256
#elif defined (__fcclassic__)
# define	IO_RANGE		32
#elif defined (__fcpcmcia__)
# define	CARD_ID			1
# define	ID_OFFSET		6
# define	IO_RANGE		8
#elif defined (__fcpnp__)
# include <linux/isapnp.h>

# define	AVM_VENDOR_ID		ISAPNP_VENDOR('A','V','M')
# define	AVM_DEVICE_ID		ISAPNP_DEVICE(0x0900)
# define	PNP_NO_CARD		2
# define	PNP_ERROR		1
# define	PNP_OK			0
# define	CARD_ID			9
# define	ID_OFFSET		0
# define	IO_RANGE		32
#elif defined (__fcpci__)
# include <linux/pci.h>

# define	AVM_VENDOR_ID		0x1244
# define	AVM_DEVICE_ID		0x0A00
# define	AVM_DEVICE_ID2		0x0E00
# define	PCI_NO_PCI_KERN		3
# define	PCI_NO_CARD		2
# define	PCI_NO_PCI		1
# define	PCI_OK			0
# define	CARD_ID			10
# define	CARD_ID2		14
# define	ID_OFFSET		0
# define	IO_RANGE		32
#else
# error You must define a card identifier...
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
card_t *			capi_card		= NULL;
lib_callback_t *		capi_lib		= NULL;
#if defined (__AR7__) && defined (__AR7_VCTRLS__)
struct capi_ctr *		capi_controller[NVCTRL] = { NULL, };
#else
struct capi_ctr *		capi_controller		= NULL;
#endif
#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5)
static int			irq;
/* #else */
#endif
#if (CONFIG_FBOX_UBIK2 != 0 )
/*--- static unsigned long    crit_flags; ---*/
/*--- static spinlock_t        crit_lock            = SPIN_LOCK_UNLOCKED; ---*/
static struct timer_list scheduler_timer;
#endif
static atomic_t			crit_level		= ATOMIC_INIT (0);
static atomic_t			scheduler_enabled	= ATOMIC_INIT (0);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
struct capi_driver_interface *	capi_driver		= NULL;
#endif/*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0) ---*/
static spinlock_t		qt_lock			= SPIN_LOCK_UNLOCKED;
static unsigned long		qt_flags;
#if !defined (__fcclassic__) && !defined (__AR7__)
static int			card_id			= 0;
#endif

#if defined (LOG_TIMER_DELAYTEST)
#define	REQ_TIMEOUT		10000	/* 10 msec */
#define	REQ_COUNT		200
#define	SCHED_COUNT		10000

static dbg_timer		sched_timer;
static dbg_timer		req_timer;
static unsigned			req_samples[TIMER_BUFFER_SIZE] = { 0, };
static unsigned			sched_samples[TIMER_BUFFER_SIZE] = { 0, };
#endif
#if defined (DATA_B3_COUNTING)
static unsigned			data_b3_req		= 0;
#endif

#if (CONFIG_FBOX_UBIK2 == 5)
void delic_enable_irq( void );
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if ( CONFIG_FBOX_UBIK2 == 5 )
void delic_tasklet_func (unsigned long data);
#endif

static void scheduler (unsigned long data);
static void scheduler_control (unsigned);
#if ( CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5 )
static irqreturn_t irq_handler (int irq, void * args, struct pt_regs * regs);
#else
/* #endif */
/* #if ( CONFIG_FBOX_UBIK2 != 0 ) */
static void scheduler_timer_init(void);
static void scheduler_timer_stop(void);
#endif
static DECLARE_TASKLET_DISABLED (scheduler_tasklet, scheduler, 0);
#if ( CONFIG_FBOX_UBIK2 == 5 )
static DECLARE_TASKLET_DISABLED (delic_tasklet, delic_tasklet_func, 0);
#endif


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_LOG_SYSTEM_TIMES)
void dummy_delete_thread(void *dummy);
void dummy_update_one_process(void *dummy, unsigned int entry);
void *dummy_create_thread(char *name);
void *dummy_thread_handle;
#endif /*--- #if defined(CONFIG_LOG_SYSTEM_TIMES) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct capi_driver		capi_interface		= {

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	TARGET,
	REV_DEFAULT,
	load_ware,
	reset_ctrl,
	remove_ctrl,
	register_appl,
	release_appl,
	send_msg,
	proc_info,
	ctr_info,
	drv_info,
	add_card,
	NULL,
	NULL,
	0,
	NULL,
	""
#else
	TARGET,
	REV_DEFAULT,
	add_card,
	{NULL, NULL}
#endif
} ;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *	invalid_msg   = "Invalid application id #%d.\n";

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static functions_t	cafuncs = {

	1,
	scheduler_control,
	NULL
} ;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static inline unsigned long atomic_xchg (
	volatile atomic_t *	v,
	unsigned		value
) {
	return __xchg (value, &v->counter, sizeof (unsigned));
} /* atomic_xchg */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__AR7_VCTRLS__)
static inline int card_offset_by_ctrl (struct capi_ctr * ctrl) {
	int	i;
	for (i = 0; i < NVCTRL; i++) {
		if (capi_controller[i] == ctrl) {
			return i;
		}
	}
	return 0;
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__AR7_VCTRLS__)
static inline struct capi_ctr * ctrl_by_number (unsigned capi_cnr) {
# if defined (__AR7_VCTRL_LINEAR__)

	/* Save some time, if it is known for sure, that a CAPI controller
	 * with CAPI number N in the CAPI controller number domain exactly
	 * matches index (N-1) in the driver's controller array index do-
	 * main. Add assert() statements for NVCTRL > 3 ...
	 */
	assert (capi_controller[0]->cnr == 1);
#  if NVCTRL > 1
	assert (capi_controller[1]->cnr == 2);
#   if NVCTRL > 2
	assert (capi_controller[2]->cnr == 3);
#   endif
#  endif
	return capi_controller[cnr - 1];
# else
	int	i;

	for (i = 0; i < NVCTRL; i++) {
		if (capi_controller[i]->cnr == capi_cnr) {
			return capi_controller[i];
		}
	}
	return NULL;
# endif
} /* ctrl_by_number */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int nbchans (struct capi_ctr * ctrl) {
	card_t *	card;
	unsigned char *	prf;
	int		temp = 2;

	assert (ctrl);
	card = (card_t *) ctrl->driverdata;
# if defined (__AR7_VCTRLS__)
	prf = (unsigned char *) card->string[card_offset_by_ctrl(ctrl)][6];
# else
	prf = (unsigned char *) card->string[6];
# endif
	if (prf != NULL) {
		temp = prf[2] + 256 * prf[3];
	}
	return temp;
} /* nbchans */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static struct sk_buff * make_0xfe_request (unsigned appl) {
	unsigned char    request[8];
	struct sk_buff * skb;

	if (NULL == (skb = alloc_skb (8, GFP_ATOMIC))) {
		lprintf (KERN_ERR, "Unable to allocate message buffer.\n");
	} else {
		request[0] = 8;
		request[1] = 0;
		request[2] = appl & 0xFF;
		request[3] = (appl >> 8) & 0xFF;
		request[4] = 0xFE;
		request[5] = 0x80;
		memcpy (skb_put (skb, 8), &request, 8);
	}
	return skb;
} /* make_0xfe_request */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void scan_version (card_t * card, const char * ver) {
	char *	vstr;

# if defined (__AR7_VCTRLS__)
	int	i,j;
	for (j = 0; j < NVCTRL; j++) {
		vstr = (char*)&(ver[j * 256]);
		if (vstr[0] == 0) vstr = (char*)ver;
		vstr ++; /* geasmtlaenge ueberspringen */
		for (i = 0; i < 8; i++) {
			card->string[j][i] = vstr + 1;
			vstr += 1 + *vstr;
		}
	}
#ifdef NDEBUG
	lprintf (KERN_INFO, "Stack version %s\n", card->string[0][0]);
	for (j = 0; j < NVCTRL; j++) {
		lprintf (KERN_INFO, "D-channel %d: %s\n", j, card->string[j][5]);
	}
#endif
	log ("Library version:    %s\n", card->string[0][0]);
	log ("Card type:          %s\n", card->string[0][1]);
	log ("Capabilities:       %s\n", card->string[0][4]);
	for (j = 0; j < NVCTRL; j++) {
		log ("D-channel protocol %d: %s\n", j, card->string[j][5]);
	}
# else
	int	vlen, i;

	vlen = (unsigned int)((unsigned char) ver[0]);
	card->version = vstr = (char *) hmalloc (vlen);
	if (NULL == card->version) {
		log ("Could not allocate version buffer.\n");
		return;
	}
	memcpy (card->version, ver + 1, vlen);
	for (i = 0; i < 8; i++) {
		card->string[i] = vstr + 1;
		vstr += 1 + *vstr;
	}
#ifdef NDEBUG
	lprintf (KERN_INFO, "Stack version %s\n", card->string[0]);
#endif
	log ("Library version:    %s\n", card->string[0]);
	log ("Card type:          %s\n", card->string[1]);
	log ("Capabilities:       %s\n", card->string[4]);
	log ("D-channel protocol: %s\n", card->string[5]);
# endif
} /* scan_version */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void copy_version (struct capi_ctr * ctrl) {
	char *		tmp;
	card_t *	card;

	assert (ctrl);
	card = (card_t *) ctrl->driverdata;
# if defined (__AR7_VCTRLS__)
	if (NULL == (tmp = card->string[card_offset_by_ctrl(ctrl)][3])) 
# else
	if (NULL == (tmp = card->string[3])) 
# endif
	{
		lprintf (KERN_ERR, "Do not have version information...\n");
		return;
	}
	strncpy (ctrl->serial, tmp, CAPI_SERIAL_LEN);
# if defined (__AR7_VCTRLS__)
	memcpy (&ctrl->profile, card->string[card_offset_by_ctrl(ctrl)][6], sizeof (capi_profile));
# else
	memcpy (&ctrl->profile, card->string[6], sizeof (capi_profile));
# endif
	strncpy (ctrl->manu, "AVM GmbH", CAPI_MANUFACTURER_LEN);
	ctrl->version.majorversion = 2;
	ctrl->version.minorversion = 0;
# if defined (__AR7_VCTRLS__)
	tmp = card->string[card_offset_by_ctrl(ctrl)][0];
# else
	tmp = card->string[0];
# endif
	ctrl->version.majormanuversion = (((tmp[0] - '0') & 15) << 4)
					+ ((tmp[2] - '0') & 15);
	ctrl->version.minormanuversion = ((tmp[3] - '0') << 4)
					+ (tmp[5] - '0') * 10
					+ ((tmp[6] - '0') & 15);
} /* copy_version */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void kill_version (card_t * card) {
	int	i;

# if defined (__AR7_VCTRLS__)
	int j;
	for (j = 0; j < NVCTRL; j++) {
		for (i = 0; i < 8; i++) {
			card->string[j][i] = NULL;
		}
	}
# else
	for (i = 0; i < 8; i++) {
		card->string[i] = NULL;
	}
	if (card->version != NULL) {
		hfree (card->version);
		card->version = NULL;
	}
# endif
} /* kill_version */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void pprintf (char * page, int * len, const char * fmt, ...) {
	va_list args;

	va_start (args, fmt);
	*len += vsprintf (page + *len, fmt, args);
	va_end (args);
} /* pprintf */

/*---------------------------------------------------------------------------*\
\*-L-------------------------------------------------------------------------*/
void lock (void) {
	unsigned long	local_flags;

	spin_lock_irqsave (&qt_lock, local_flags);
	qt_flags = local_flags;
} /* lock */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void unlock (void) {

	spin_unlock_irqrestore (&qt_lock, qt_flags);
} /* unlock */

/*---------------------------------------------------------------------------*\
\*-C-------------------------------------------------------------------------*/
void enter_critical (void) {

#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5)
	disable_irq (capi_card->irq);
/* #else */
#endif
#if ( CONFIG_FBOX_UBIK2 == 5)
    tasklet_disable (&delic_tasklet);
#endif
#if (CONFIG_FBOX_UBIK2 != 0 )
    /*--- unsigned long    local_flags; ---*/
    /*--- spin_lock_irqsave (&crit_lock, local_flags); ---*/
    /*--- if (atomic_read (&crit_level) == 0) crit_flags = local_flags; ---*/

    ubik2_rx_tasklet_control(ubik2_tasklet_control_enter_critical);
#endif
	atomic_inc (&crit_level);

} /* enter_critical */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void leave_critical (void) {

	assert (0 < atomic_read (&crit_level));
	atomic_dec (&crit_level);
#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5)
	enable_irq (capi_card->irq);
/* #else */
#endif
#if (CONFIG_FBOX_UBIK2 == 5)
    tasklet_enable (&delic_tasklet);
#endif
#if (CONFIG_FBOX_UBIK2 != 0 )
    ubik2_rx_tasklet_control(ubik2_tasklet_control_leave_critical);
    /*--- if (atomic_read (&crit_level) == 0) spin_unlock_irqrestore (&crit_lock, crit_flags); ---*/
#endif
} /* leave_critical */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int read_critical (void) {
	return atomic_read (&crit_level);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__fcpci__)
static int find_card (unsigned * base, unsigned * irq) {
# ifndef CONFIG_PCI
	return PCI_NO_PCI_KERN;
# else
	struct pci_dev * dev = NULL;
	if (!pci_present ()) {
		return PCI_NO_PCI;
	}
	dev = pci_find_device (AVM_VENDOR_ID, AVM_DEVICE_ID, dev);
	if (NULL == dev) {
		dev = pci_find_device (AVM_VENDOR_ID, AVM_DEVICE_ID2, dev);
		if (NULL == dev) {
			return PCI_NO_CARD;
		}
	}
# if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 3, 0)
	if (0 != pci_enable_device (dev)) {
		return PCI_NO_CARD;
	}
# endif
	*irq  = dev->irq;
	*base = GET_PCI_BASE (dev, 1) & PCI_BASE_ADDRESS_IO_MASK;
	log ("PCI: dev %04x, irq %d, base %04x\n", dev->device, *irq, *base);
	return PCI_OK;
# endif
} /* find_card */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__fcpnp__) && defined (CONFIG_ISAPNP)
static int find_card (unsigned * base, unsigned * irq, struct pci_dev ** d) {
	struct pci_dev * dev = NULL;

	dev = isapnp_find_dev (NULL, AVM_VENDOR_ID, AVM_DEVICE_ID, dev);
	if (NULL == dev) {
		return PNP_NO_CARD;
	} else {
		if (dev->active) {
			lprintf (KERN_ERR, "PnP device is already in use.\n");
			return PNP_ERROR;
		}
		if ((*dev->prepare) (dev) < 0) {
			lprintf (KERN_ERR, "PnP device preparation failed.\n");
			return PNP_ERROR;
		}
		if ((*dev->activate) (dev) < 0) {
			lprintf (KERN_ERR, "PnP device activation failed.\n");
			return PNP_ERROR;
		}
		*base = dev->resource[0].start;
		*irq  = dev->irq_resource[0].start;
 		*d    = dev;
		return PNP_OK;
	}
} /* find_card */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static inline void enable_scheduler (void) {

	log ("Enabling scheduler...\n");
	tasklet_enable (&scheduler_tasklet);
	atomic_set (&scheduler_enabled, 1);
} /* enable_scheduler */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static inline void disable_scheduler (void) {

	log ("Disabling scheduler...\n");
	atomic_set (&scheduler_enabled, 0);
	tasklet_disable (&scheduler_tasklet);
} /* disable_scheduler */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int install_card (card_t * card) {
#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5 )
	int result = 4711;
#endif

	assert (card != NULL);
#if ( CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5 )
#if !defined (__fcpcmcia__)
#if defined (__AR7__)
	request_mem_region (card->base, IO_RANGE, TARGET);
	log (
		"I/O memory range 0x%08x-0x%08x assigned to " TARGET " driver.\n",
		card->base,
		card->base + IO_RANGE - 1
	);
#else
	request_region (card->base, IO_RANGE, TARGET);
	log (
		"I/O range 0x%04x-0x%04x assigned to " TARGET " driver.\n",
		card->base,
		card->base + IO_RANGE - 1
	);
#endif
#endif

#if !defined (__fcclassic__) && !defined (__AR7__)
	card_id = inb (card->base + ID_OFFSET);
#if defined (__fcpci__)
	if ((CARD_ID != card_id) && (CARD_ID2 != card_id))
#else
	if (CARD_ID != card_id)
#endif
	{
		release_region (card->base, IO_RANGE);
		lprintf (KERN_ERR, "Card identification test failed.\n");
		return FALSE;
	}
#endif
	card->data = (unsigned) &irq_handler;
#if !defined (__AR7__)
	irq = card->irq;
#else
#if ( CONFIG_FBOX_UBIK2 == 5 )
    irq = card->irq;
#else
    card->irq0 = card->irq;
    irq = card->irq = LNXINTNUM(card->irq0);
#endif
#endif
#endif
	tasklet_init (&scheduler_tasklet, scheduler, 0);
	disable_scheduler ();
#if ( CONFIG_FBOX_UBIK2 == 5 )
	tasklet_init (&delic_tasklet, delic_tasklet_func, 0);
	tasklet_disable (&delic_tasklet);
#endif

#if defined(CONFIG_LOG_SYSTEM_TIMES)
    dummy_thread_handle = dummy_create_thread("capi_tasklet");
#endif /*--- #if defined(CONFIG_LOG_SYSTEM_TIMES) ---*/

#if ( CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5 )
	result = request_irq (
			card->irq,
			&irq_handler,
#if defined (__fcpci__) && defined (SHARED_IRQ)
			SA_INTERRUPT | SA_SHIRQ,
#else
			SA_INTERRUPT,
#endif
			TARGET,
			card
			);
	if (result) {
#if defined (__AR7__)
		release_mem_region (card->base, IO_RANGE);
#else
		release_region (card->base, IO_RANGE);
#endif
		lprintf (KERN_ERR, "Could not install irq handler.\n");
        printk( "[DELIC-IRQ] irq: %d registration failed\n", irq );
		return FALSE;
	} else {
        printk( "[DELIC-IRQ] irq: %d successfully registred\n", irq );
		log ("IRQ #%d assigned to " TARGET " driver.\n", card->irq);
	}
#else    
/* #endif */
/* #if ( CONFIG_FBOX_UBIK2 != 0 ) */
	scheduler_timer_init();
#endif
	return TRUE;
} /* install_card */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void remove_card (card_t * card) {

#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5)
	log ("Releasing IRQ #%d...\n", card->irq);
	free_irq (card->irq, card);
#if !defined (__fcpcmcia__)
#if defined (__AR7__)
	log (
		"Releasing I/O memory range 0x%08x-0x%08x...\n",
		card->base,
		card->base + IO_RANGE - 1
	);
	release_mem_region (card->base, IO_RANGE);
#else
	log (
		"Releasing I/O range 0x%04x-0x%04x...\n",
		card->base,
		card->base + IO_RANGE - 1
	);
	release_region (card->base, IO_RANGE);
#endif
#endif
#else
/* #endif */
/* #if ( CONFIG_FBOX_UBIK2 != 0 ) */
	scheduler_timer_stop();
#endif
#if defined (__fcpnp__) && defined (CONFIG_ISAPNP)
	(*card->dev->deactivate) (card->dev);
#endif
} /* remove_card */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int start (card_t * card) {
	char * version;

	card->count = 0;
	table_init (&card->appls);
	queue_init (&card->queue);
	(*capi_lib->cm_register_ca_functions) (&cafuncs);
	(*capi_lib->cm_start) ();
	version = (*capi_lib->cm_init) (card->base, card->irq);
    if(version == NULL) {
        return FALSE;
    }
	scan_version (card, version);
	if (!install_card (card)) {
		(*capi_lib->cm_exit) ();
		return FALSE;
	}
#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5)
	disable_irq (card->irq);
#endif
    if ((*capi_lib->cm_activate) ()) {
        log ("Activate failed.\n");
        remove_card (card);
        return FALSE;
    }
	(*capi_lib->cm_handle_events) ();
#if (CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5)
    enable_irq (card->irq);
#endif
#if (CONFIG_FBOX_UBIK2 == 5)
    delic_enable_irq(  );
#endif
    enable_scheduler ();
#if (CONFIG_FBOX_UBIK2 == 5)
    tasklet_enable (&delic_tasklet);
#endif
	return TRUE;
} /* start */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void stop (card_t * card) {

	disable_scheduler ();
	log ("Killing scheduler...\n");
    /* tasklet_force_enable sorgt dafuer, dass das Tasklet in jedem Fall    *\
     * loslaufen kann, selbst, wenn es den Status bereits hatte. Danach     *
     * kann das Tasklet gekillt werden.                                     *
    \* Achtung! tasklet_kill auf Tasklets im disabled-Zustand kann haengen! */
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	tasklet_force_enable (&scheduler_tasklet);
#endif
#if defined(CONFIG_LOG_SYSTEM_TIMES)
    dummy_delete_thread(dummy_thread_handle);
#endif /*--- #if defined(CONFIG_LOG_SYSTEM_TIMES) ---*/
	tasklet_kill (&scheduler_tasklet);
#if ( CONFIG_FBOX_UBIK2 == 5 )
	tasklet_kill(&delic_tasklet);
#endif
	(*capi_lib->cm_exit) ();
	remove_card (card);
	queue_exit (&card->queue);
	table_exit (&card->appls);
	kill_version (card);
} /* stop */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int __entry load_ware (struct capi_ctr * ctrl, capiloaddata * ware) {

	UNUSED_ARG (ctrl);
	UNUSED_ARG (ware);
	lprintf (KERN_ERR, "No firmware required!\n");
	return -EIO;
} /* load_ware */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void __entry reset_ctrl (struct capi_ctr * ctrl) {
	card_t *	card;
	appl_t *	appp;
#if defined (__AR7_VCTRLS__)
	int		cix;
#endif

	assert (ctrl);
	card = (card_t *) ctrl->driverdata;
	if (0 != card->count) {
		lprintf (KERN_INFO, "Removing registered applications!\n");
		info (card->appls);
		if (card->appls != NULL) {
			appp = first_appl (card->appls);
			while (appp != NULL) {
				free_ncci (appp->id, (unsigned) -1);
				appp = next_appl (card->appls, appp);
			}
		}
	}
	stop (card);
#if !defined (__AR7_VCTRLS__)
	(*ctrl->reseted) (ctrl);
#else
	for (cix = 0; cix < NVCTRL; cix++) {
		log ("Resetting controller #%d\n", cix);
		assert (capi_controller[cix] != NULL);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		(*capi_controller[cix]->reseted) (capi_controller[cix]);
#else
	    capi_ctr_reseted (capi_controller[cix]);
#endif
	}
#endif
} /* reset_ctrl */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int __entry add_card (struct capi_driver * drv, capicardparams * args) {
	card_t *		card;
#if defined (__AR7_VCTRLS__)
	struct capi_ctr *	ctr;
	int			cix;

	if (NULL != capi_controller[VCTRL_MUSTHAVE]) {
#else
	if (NULL != capi_controller) {
#endif
		lprintf (KERN_ERR, "Cannot handle two controllers!\n");
 		return -EBUSY;
	}
	if (NULL == (card = (card_t *) hmalloc (sizeof (card_t)))) {
		lprintf (KERN_ERR, "Card object allocation failed.\n");
		return -EIO;
	}
	capi_card = card;
	UNUSED_ARG (drv);

	/*-------------------------------------------------------------------*\
	 * Card-dependent handling of I/O and IRQ values...
	\*-------------------------------------------------------------------*/

#if defined (__fcclassic__) || defined (__fcpcmcia__) || defined (__AR7__)
	card->base = args->port;
	card->irq  = args->irq;
#elif defined (__fcpnp__)
# if !defined (CONFIG_ISAPNP)
	card->base = args->port;
	card->irq  = args->irq;
# else
	UNUSED_ARG (args);
	switch (find_card (&card->base, &card->irq, &card->dev)) {

	case PNP_OK:
		break;
	case PNP_ERROR:
		return -ESRCH;
	case PNP_NO_CARD:
		lprintf (KERN_ERR, "Could not locate any FRITZ!Card PnP.\n");
		return -ESRCH;
	default:
		lprintf (KERN_ERR, "Unknown PnP related problem...\n");
		return -EINVAL;
	}
# endif
#else
	UNUSED_ARG (args);
	switch (find_card (&card->base, &card->irq)) {

	case PCI_OK:
		break;
        case PCI_NO_PCI_KERN:
		lprintf (KERN_ERR, "No PCI kernel support available.\n");
		return -ESRCH;
        case PCI_NO_CARD:
		lprintf (KERN_ERR, "Could not locate any FRITZ!Card PCI.\n");
		return -ESRCH;
        case PCI_NO_PCI:
		lprintf (KERN_ERR, "No PCI busses available.\n");
		return -ESRCH;
        default:
		lprintf (KERN_ERR, "Unknown PCI related problem...\n");
		return -EINVAL;
	}
#endif

	if (!params_ok (card)) {
		lprintf (
			KERN_INFO,
			"Error: Invalid parameters (base=0x%04x, irq=%d)\n",
			card->base,
			card->irq
		);
		return -EINVAL;
	}
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	inc_use_count ();
#endif
	if (!start (card)) {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		dec_use_count ();
#endif
		lprintf (KERN_INFO, "Error: Initialization failed.\n");
		return -EIO;
	}
#if defined (__AR7_VCTRLS__)
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	for (cix = 0; cix < NVCTRL; cix++) {
		ctr = (*capi_driver->attach_ctr) (&capi_interface, SHORT_LOGO, NULL);
		info (ctr != NULL);
		if (ctr == NULL) {
			lprintf (KERN_ERR, "Failed to attach ctr #%d!\n", cix);
			for (--cix; cix >= 0; cix--) {
				(*capi_driver->detach_ctr) (ctr);
			}
			dec_use_count ();
			stop (card);
			return -EBUSY;
		}
#if defined (__AR7_VCTRL_LINEAR__)
		assert (ctr->cnr == (cix + 1));
#endif
		capi_controller[cix] = ctr;
	}
	for (cix = 0; cix < NVCTRL; cix++) {
		ctr = capi_controller[cix];
		assert (ctr != NULL);
		ctr->driverdata = (void *) card;
		copy_version (ctr);
		(*ctr->ready) (ctr);
	}
#else
	for (cix = 0; cix < NVCTRL; cix++) {
		capi_controller[cix] = ctr = &card->ctrl[cix];
    	ctr->driver_name = TARGET;
    	ctr->driverdata = (void *) card;
    	ctr->owner = THIS_MODULE;
    	snprintf (ctr->name, 32, "%s-%04x-%02u", TARGET, card->base, card->irq);
    	ctr->load_firmware = load_ware;
    	ctr->reset_ctr = reset_ctrl;
    	ctr->register_appl = register_appl;
    	ctr->release_appl = release_appl;
    	ctr->send_message = send_msg;
    	ctr->procinfo = proc_info;
    	ctr->ctr_read_proc = ctr_info;
		copy_version (ctr);
    	if (0 != attach_capi_ctr (ctr)) {
    		stop (card);
			lprintf (KERN_ERR, "Failed to attach ctr #%d!\n", cix);
    		hfree (card);
    		capi_card = NULL;
    		return -EBUSY;
    	}
#if defined (__AR7_VCTRL_LINEAR__)
		assert (ctr->cnr == (cix + 1));
#endif
    	capi_ctr_ready (ctr);
	}
#endif
#else
	capi_controller = (*capi_driver->attach_ctr)
					(&capi_interface, SHORT_LOGO, NULL);
	if (NULL == capi_controller) {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		dec_use_count ();
#endif
		stop (card);
		lprintf (KERN_INFO, "Error: Could not attach controller.\n");
		return -EBUSY;
	}
	capi_controller->driverdata = (void *) card;
	copy_version (capi_controller);
	(*capi_controller->ready) (capi_controller);
#endif

#if defined (__AR7__)
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	dec_use_count ();   /*--- bei AR7 zusaetzlicher inc nicht notwendig ---*/
#endif
#endif
	return 0;
} /* add_card */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void __entry remove_ctrl (struct capi_ctr * ctrl) {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#if defined (__AR7_VCTRLS__)
	struct capi_ctr *	ctr;
	int			cix;

	UNUSED_ARG (ctrl);
	for (cix = 0; cix < NVCTRL; cix++) {
		ctr = capi_controller[cix];
		assert (ctr != NULL);
		ctr->driverdata = NULL;
		(*capi_driver->detach_ctr) (ctr);
		capi_controller[cix] = NULL;
	}
#else
	assert (ctrl != NULL);
	ctrl->driverdata = NULL;
	(*capi_driver->detach_ctr) (ctrl);
	capi_controller = NULL;
#endif
	dec_use_count ();
#else
	UNUSED_ARG (ctrl);
#endif
	hfree (capi_card);
	capi_card = NULL;
} /* remove_ctrl */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void __entry register_appl (
	struct capi_ctr *	ctrl,
	u16			appl,
	capi_register_params *	args
) {
	card_t *		card;
	appl_t *		appp;
	void *			ptr;
	unsigned		nc;

	mlog ("REGISTER(appl:%u)\n", appl);
	assert (ctrl != NULL);
	assert (args != NULL);

#if defined (__AR7_VCTRLS__)
	if (ctrl != capi_controller[VCTRL_MUSTHAVE]) {
		mlog ("CAPI_REGISTER rejected for CAPI ctrl #%d!\n", ctrl->cnr);
		/* assert (ctrl->appl_registered != NULL); */
		/* (*ctrl->appl_registered) (ctrl, appl);  */
		return;
	}
#endif
	card = (card_t *) ctrl->driverdata;
	if ((int) args->level3cnt < 0) {
		nc = nbchans (ctrl) * -((int) args->level3cnt);
	} else {
		nc = args->level3cnt;
	}
	if (0 == nc) {
		nc = nbchans (ctrl);
	}
	appp = create_appl (
			card->appls,
			appl,
			nc,
			args->datablkcnt,
			args->datablklen
			);
	if (NULL == appp) {
		log ("Unable to create application record.\n");
		return;
	}
	ptr = hcalloc (card->length);
	if (NULL == ptr) {
		lprintf (KERN_ERR, "Not enough memory for application data.\n");
		remove_appl (card->appls, appp);
	} else {
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		inc_use_count ();
#endif
		lock ();
		card->count++;
		appp->data = ptr;
		appp->ctrl = ctrl;
		unlock ();
		(*card->reg_func) (ptr, appl);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		(*ctrl->appl_registered) (ctrl, appl);
#endif
	}
} /* register_appl */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void __entry release_appl (struct capi_ctr * ctrl, u16 appl) {
	card_t *		card;
	struct sk_buff *	skb;
	appl_t *		appp;

	mlog ("RELEASE(appl:%u)\n", appl);
	assert (ctrl != NULL);

#if defined (__AR7_VCTRLS__)
	if (ctrl != capi_controller[VCTRL_MUSTHAVE]) {
		mlog ("CAPI_RELEASE rejected for CAPI ctrl #%d!\n", ctrl->cnr);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		assert (ctrl->appl_released != NULL);
		(*ctrl->appl_released) (ctrl, appl);
#endif
		return;
	}
#endif
	card = (card_t *) ctrl->driverdata;
	if (NULL == (appp = search_appl (card->appls, appl))) {
		log ("Attempt to release unknown application (id #%u)\n", appl);
		return;
	}
	
	info (capi_card->rel_func != NULL);
	if (capi_card->rel_func != NULL) {
		(*capi_card->rel_func) (appp->data);
	}

	skb = make_0xfe_request (appl);
	handle_message (card->appls, appp, skb);
	appp->dying = TRUE;
	scheduler (0xCAFEBABE);
} /* release_appl */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
void __entry send_msg (struct capi_ctr * ctrl, struct sk_buff * skb) {
#else
u16 __entry send_msg (struct capi_ctr * ctrl, struct sk_buff * skb) {
#endif
	card_t *	card;
	unsigned char *	byte;
	unsigned	appl;
	appl_t *	appp;

	assert (ctrl != NULL);
	assert (skb != NULL);
	card = (card_t *) ctrl->driverdata;
	byte = skb->data;
	appl = byte[2] + 256 * byte[3];
	appp = search_appl (card->appls, appl);
	if ((NULL == appp) || appp->dying) {
		log ("Message for unknown application (id %u).\n", appl);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		return;
#else
		return 0;
#endif
	}
	handle_message (card->appls, appp, skb);
	scheduler (0xCAFEBABE);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
    return 0;
#endif
} /* send_msg */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
char * __entry proc_info (struct capi_ctr * ctrl) {
	card_t *	card;
	static char	text[80];

	assert (ctrl);
	card = (card_t *) ctrl->driverdata;
	SNPRINTF (
		text,
		sizeof (text),
		"%s %s 0x%04x %u",
# if defined (__AR7_VCTRLS__)
		card->string[0][1],
		card->string[0][0],
# else
		card->version ? card->string[1] : "A1",
		card->version ? card->string[0] : "-",
# endif
		card->base, card->irq
	);
	return text;
} /* proc_info */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int __entry ctr_info (
	char *			page,
	char **			start,
	off_t			ofs,
	int			count,
	int *			eof,
	struct capi_ctr *	ctrl
) {
	card_t *		card;
	char *			temp;
	unsigned char		flag;
	int			len = 0;

	assert (ctrl);
	card = (card_t *) ctrl->driverdata;
	pprintf (page, &len, "%-16s %s\n", "name", SHORT_LOGO);
	pprintf (page, &len, "%-16s 0x%04x\n", "io", card->base);
	pprintf (page, &len, "%-16s %d\n", "irq", card->irq);
# if defined (__AR7_VCTRLS__)
	temp = card->string[0][1];
# else
	temp = card->version ? card->string[1] : "A1";
# endif
	pprintf (page, &len, "%-16s %s\n", "type", temp);
# if defined (__AR7_VCTRLS__)
	temp = card->string[0][0];
# else
	temp = card->version ? card->string[0] : "-";
# endif
#if defined (__fcclassic__) || defined (__fcpcmcia__) || defined (__AR7__)
	pprintf (page, &len, "%-16s 0x%04x\n", "revision", card->info);
#elif defined (__fcpci__)
	pprintf (page, &len, "%-16s %d\n", "class", card_id);
#endif
	pprintf (page, &len, "%-16s %s\n", "ver_driver", temp);
	pprintf (page, &len, "%-16s %s\n", "ver_cardtype", SHORT_LOGO);

	flag = ((unsigned char *) (ctrl->profile.manu))[3];
	if (flag) {
		pprintf(page, &len, "%-16s%s%s%s%s%s%s%s\n", "protocol",
			(flag & 0x01) ? " DSS1" : "",
			(flag & 0x02) ? " CT1" : "",
			(flag & 0x04) ? " VN3" : "",
			(flag & 0x08) ? " NI1" : "",
			(flag & 0x10) ? " AUSTEL" : "",
			(flag & 0x20) ? " ESS" : "",
			(flag & 0x40) ? " 1TR6" : ""
		);
	}
	flag = ((unsigned char *) (ctrl->profile.manu))[5];
	if (flag) {
		pprintf(page, &len, "%-16s%s%s%s%s\n", "linetype",
			(flag & 0x01) ? " point to point" : "",
			(flag & 0x02) ? " point to multipoint" : "",
			(flag & 0x08) ? " leased line without D-channel" : "",
			(flag & 0x04) ? " leased line with D-channel" : ""
		);
	}
	if (len < ofs) {
		return 0;
	}
	*eof = 1;
	*start = page - ofs;
	return ((count < len - ofs) ? count : len - ofs);
} /* ctr_info */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int __entry drv_info (
	char *			page,
	char **			start,
	off_t			ofs,
	int			count,
	int *			eof,
	struct capi_driver *	drv
) {
	int			len = 0;

	UNUSED_ARG (drv);
#if defined (__AR7_VCTRLS__)
	pprintf (page, &len, "%-16s %s(%d)\n", "name", TARGET, NVCTRL);
#else
	pprintf (page, &len, "%-16s %s\n", "name", TARGET);
#endif
	pprintf (page, &len, "%-16s %s\n", "revision", capi_interface.revision);
	if (len < ofs) {
		return 0;
	}
	*eof = 1;
	*start = page - ofs;
	return ((count < len - ofs) ? count : len - ofs);
} /* drv_info */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * data_by_id (unsigned appl_id) {
	appl_t * appp;

	appp = search_appl (capi_card->appls, appl_id);
	return (appp != NULL) ? appp->data : NULL;
} /* data_by_id */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * first_data (int * res) {
	appl_t * appp;

	assert (res);
	appp = first_appl (capi_card->appls);
	*res = (appp != NULL) ? 0 : -1;
	return (appp != NULL) ? appp->data  : NULL;
} /* first_data */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void * next_data (int * res) {
	appl_t * appp;

	assert (res);
	if (NULL != (appp = get_appl (capi_card->appls, *res))) {
		appp = next_appl (capi_card->appls, appp);
	}
	*res = (appp != NULL) ? 1 + *res : -1;
	return (appp != NULL) ? appp->data  : NULL;
} /* next_data */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int appl_profile (unsigned appl_id, unsigned * bs, unsigned * bc) {
	appl_t * appp;

	appp = search_appl (capi_card->appls, appl_id);
	if (NULL == appp) {
		return 0;
	}
	if (bs) {
		*bs = appp->blk_size;
	}
	if (bc) {
		*bc = appp->blk_count;
	}
	return 1;
} /* appl_profile */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int msg2stack (unsigned char * msg) {
	unsigned		mlen;
	unsigned		appl;
	__u32			ncci;
	unsigned		hand;
	unsigned char *		mptr;
	unsigned char *		dptr;
	struct sk_buff *	skb;
	unsigned		temp;
	int			res = 0;
#if defined (LOG_TIMER_DELAYTEST)
	static int		n = 0;
#endif

	assert (msg);
	if (!queue_is_empty (capi_card->queue)) {
		res = 1;
		skb = queue_peek (capi_card->queue);
		assert (skb);
		mptr = (unsigned char *) skb->data;
		mlen = mptr[0] + 256 * mptr[1];
		appl = mptr[2] + 256 * mptr[3];

		mlog (
			"PUT_MESSAGE(appl:%u,cmd:0x%02X,subcmd:0x%02X)\n",
			appl,
			mptr[4],
			mptr[5]
		);

		if ((0x86 == mptr[4]) && (0x80 == mptr[5])) { /* DATA_B3_REQ */
#if defined (DATA_B3_COUNTING)
			if (0 == data_b3_req++) {
				lprintf (KERN_INFO, "DATA_B3-Queue war leer!\n");
			}
#endif
#if defined (LOG_TIMER_DELAYTEST)
			check_timer (&req_timer);
			if (++n == REQ_COUNT) {
				lprintf (KERN_INFO, "dlen = %u\n", mptr[17] * 256 + mptr[16]);
				timers_print (&req_timer, 1);
				n = 0;
			}
#endif
			ncci = mptr[8]
				+ 256 * (mptr[9]
					+ 256 * (mptr[10]
						+ 256 * mptr[11]
					)	);
			hand = mptr[18] + 256 * mptr[19];
			temp = (unsigned) (mptr + mlen);
			dptr = mptr + 12;
			*dptr++ = temp & 0xFF;	temp >>= 8;
			*dptr++ = temp & 0xFF;	temp >>= 8;
			*dptr++ = temp & 0xFF;	temp >>= 8;
			*dptr++ = temp & 0xFF;
			memcpy (msg, mptr, mlen);
			queue_park (capi_card->queue, appl, ncci, hand);
		} else {
			memcpy (msg, mptr, mlen);
			queue_drop (capi_card->queue);
		}
	}
	return res;
} /* msg2stack */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void msg2capi (unsigned char * msg) {
	unsigned		mlen;
	unsigned		appl;
	__u32			ncci;
	/*--- unsigned		hand; ---*/
	unsigned		dlen;
	unsigned char *		dptr;
	unsigned		temp;
	struct sk_buff *	skb;
	unsigned		nctr;
#if defined (__AR7_VCTRLS__)
	struct capi_ctr *	ctr;
#endif

	assert (msg);
	mlen = CAPIMSG_LEN(msg); 
	appl = CAPIMSG_APPID(msg);
	if (CAPIMSG_CMD(msg) == CAPI_DATA_B3_CONF) {
#if defined (DATA_B3_COUNTING)
		data_b3_req--;
#endif
#if defined (LOG_TIMER_DELAYTEST)
		touch_timer (&req_timer);
#endif
		handle_data_conf (capi_card->appls, capi_card->queue, msg);
	} 
    if (CAPIMSG_CMD(msg) == CAPI_DATA_B3_IND) {
		dlen = CAPIMSG_DATALEN(msg);
		skb = alloc_skb (
				mlen + dlen + ((mlen < 30) ? (30 - mlen) : 0),
				GFP_ATOMIC
				);
		if (NULL == skb) {
			lprintf ( KERN_ERR, "Unable to build CAPI message skb." " Message lost.\n");
			return;
		}
		/* Messages are expected to come with 32 bit data pointers.
		 * The kernel CAPI works with extended (64 bit ready) message
		 * formats so that the incoming message needs to be fixed,
		 * i.e. the length gets adjusted and the required 64 bit data
		 * pointer is added.
		 */
        temp = CAPIMSG_U32(msg, 12);

		dptr = (unsigned char *) temp;
		if (mlen < 30) {
			msg[0] = 30;
			ncci   = 0;
			memcpy (skb_put (skb, mlen), msg, mlen);
			memcpy (skb_put (skb, 4), &ncci, 4);
			memcpy (skb_put (skb, 4), &ncci, 4);
		} else {
			memcpy (skb_put (skb, mlen), msg, mlen);
        	}
		memcpy (skb_put (skb, dlen), dptr, dlen);
	} else {
        skb = alloc_skb (mlen, GFP_ATOMIC);
		if (NULL == skb) {
			lprintf ( KERN_ERR, "Unable to build CAPI message skb." " Message lost.\n");
			return;
		}
		memcpy (skb_put (skb, mlen), msg, mlen);
	}
	mlog (
		"GET_MESSAGE(appl:%d,cmd:0x%02X,subcmd:0x%02X)\n",
		appl,
		msg[4],
		msg[5]
	);
	nctr = CAPIMSG_CONTROLLER(msg);
#if defined (__AR7_VCTRLS__)
	ctr = ctrl_by_number (nctr);
	if (ctr == NULL) {
		log ("Illegal CAPI controller #%u! Message sent to controller 1...\n", nctr);
		ctr = capi_controller [0];
	}
	assert (ctr != NULL);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	(*ctr->handle_capimsg) (ctr, appl, skb);
#else
	capi_ctr_handle_message (ctr, appl, skb);
#endif
#else
	if (nctr != 1) {
		log ("Illegal CAPI controller #%u! Message sent to controller 1...\n", nctr);
	}
	assert (capi_controller != NULL)
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
	(*capi_controller->handle_capimsg) (capi_controller, appl, skb);
#else
	capi_ctr_handle_message (capi_controller, appl, skb);
#endif
#endif
} /* msg2capi */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void new_ncci (
	unsigned		appl_id,
	__u32			ncci,
	unsigned		winsize,
	unsigned		blksize
) {
	appl_t *		appp;
	ncci_t *		nccip;
#if (LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)) && defined (__AR7_VCTRLS__)
	struct capi_ctr *	ctr;
#endif
#if defined (DATA_B3_COUNTING)
	data_b3_req = 0;
#endif
	mlog ("NEW NCCI(appl:%u,ncci:0x%08X)\n", appl_id, ncci);
	if (NULL == (appp = search_appl (capi_card->appls, appl_id))) {
		lprintf (KERN_ERR, invalid_msg, appl_id);
		return;
	}
	nccip = create_ncci (
			capi_card->appls,
			appp,
			(NCCI_t) ncci,
			winsize,
			blksize
			);
	if (NULL == nccip) {
		log ("Cannot handle new NCCI...\n");
		return;
	}
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#if defined (__AR7_VCTRLS__)
	ctr = ctrl_by_number (ncci & 127);
	if (ctr != NULL) {
		assert (ctr->new_ncci != NULL);
		(*ctr->new_ncci) (ctr, appl_id, ncci, winsize);
	} else {
		log ("New NCCI on unknown CAPI ctrl #%u???\n", ncci & 127);
	}
#else
	assert (capi_controller != NULL);
	assert (capi_controller->new_ncci != NULL);
	(*capi_controller->new_ncci) (capi_controller, appl_id, ncci, winsize);
#endif
/* no #else (nothing to do for Kernel-Version >= 2.6.0) */
#endif
} /* new_ncci */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void free_ncci (unsigned appl_id, __u32 ncci) {
	appl_t *		appp;
	ncci_t *		nccip;
#if defined (__AR7_VCTRLS__)
	struct capi_ctr *	ctr;
#endif

	appp = search_appl (capi_card->appls, appl_id);
	if (NULL == appp) {
		lprintf (KERN_ERR, invalid_msg, appl_id);
		return;
	}

	if (0xFFFFFFFF == ncci) {		/* 2nd phase RELEASE */
#if defined (LOG_TIMER_NOPRINT)
		timers_stop ();			/* Print statistics */
#endif
		assert (appp->dying);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		dec_use_count ();
#endif
		capi_card->count--;
		mlog ("FREE APPL(appl:%u)\n", appl_id);
		
#if defined (__AR7_VCTRLS__)
		ctr = capi_controller[VCTRL_MUSTHAVE];
		assert (ctr != NULL);

#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		assert (ctr->appl_released != NULL);
		(*ctr->appl_released) (ctr, appl_id);
#endif
#else
		assert (capi_controller->appl_released != NULL);
		(*capi_controller->appl_released) (appp->ctrl, appl_id);
#endif
		
		remove_appl (capi_card->appls, appp);
	} else if (NULL != (nccip = locate_ncci (appp, ncci))) {
		mlog ("FREE NCCI(appl:%u,ncci:0x%08X)\n", appl_id, ncci);
		if (NULL == (ctr = ctrl_by_number (ncci & 127))) {
			log ("Attempt to free NCCI with unknown CAPI ctrl #%u!\n", ncci & 127);
			return;	
		}
		
#if defined (__AR7_VCTRLS__)
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		assert (ctr->free_ncci != NULL);
		(*ctr->free_ncci) (ctr, appl_id, ncci);
#endif
#else
		assert (capi_controller != NULL);
		assert (capi_controller->free_ncci != NULL);
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
		(*capi_controller->free_ncci) (appp->ctrl, appl_id, ncci);
#endif
#endif

		remove_ncci (capi_card->appls, appp, nccip);
	} else {
		lprintf (KERN_ERR, "Attempt to free unknown NCCI.\n");
	}
} /* free_ncci */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char * data_block (unsigned appl_id, __u32 ncci, unsigned handle) {
	appl_t * appp;

	appp = search_appl (capi_card->appls, appl_id);
	if (NULL == appp) {
		lprintf (KERN_ERR, invalid_msg, appl_id);
		return NULL;
	}
	return ncci_data_buffer (capi_card->appls, appp, ncci, handle);
} /* data_block */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int params_ok (card_t * card) {
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
	UNUSED_ARG (card);
    return TRUE;
#else
	int  chk;

	assert (card);
#if (CONFIG_FBOX_UBIK2 == 0)
#if !defined (__AR7__)
	if (0 == card->irq) {
		lprintf (
			KERN_ERR,
			"IRQ not assigned by BIOS. Please check BIOS"
			"settings/manual for a proper PnP/PCI-Support.\n"
		);
		return FALSE;
	}
#endif
	if (0 == card->base) {
		lprintf (KERN_ERR, "Base address has not been set.\n");
		return FALSE;
	}
#if defined (__AR7__)
	if ((card->irq != 1) && (card->irq != 2)) {
		log ("Invalid irq\n");
		return FALSE;
	}
	switch (card->base) {
	case 0xbc000000: case 0xbe000000:
		log ("Base address valid.\n");
		break;
	default:
		log ("Invalid base address.\n");
		return FALSE;
	}
#endif
#if defined (__fcclassic__)
	switch (card->base) {

	case 0x200: case 0x240: case 0x300: case 0x340:
		log ("Base address valid.\n");
		break;
	default:
		log ("Invalid base address.\n");
		return FALSE;
	}
#endif

#if !defined (__fcpcmcia__)
#if defined (__AR7__)
	if ((chk = check_mem_region (card->base, IO_RANGE)) < 0) {
		log (
			"I/O memory range 0x%08x-0x%08x busy. [%d]\n",
			card->base,
			card->base + IO_RANGE - 1,
			chk
		);
		return FALSE;
	}
#else
	if ((chk = check_region (card->base, IO_RANGE)) < 0) {
		log (
			"I/O range 0x%04x-0x%04x busy. [%d]\n",
			card->base,
			card->base + IO_RANGE - 1,
			chk
		);
		return FALSE;
	}
#endif
#endif
#endif
	if (!(chk = (*capi_lib->check_controller) (card->base, &card->info))) {
		return TRUE;
	} else {
		log ("Controller check failed.\n");
		return FALSE;
	}
#endif
} /* params_ok */

/*---------------------------------------------------------------------------*\
\*-S-------------------------------------------------------------------------*/
static void scheduler_control (unsigned ena) {

	/* NOP */
} /* scheduler_control */


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void scheduler (unsigned long data) {
	static atomic_t		running = ATOMIC_INIT (0);
#if defined (LOG_TIMER_DELAYTEST)
	static int		n = 0;
#endif
	UNUSED_ARG (data);


    /*--- printk("S"); ---*/
#if defined (LOG_TIMER_DELAYTEST)
	check_timer (&sched_timer);
	if (++n == SCHED_COUNT) {
		timers_print (&sched_timer, 1);
		n = 0;
	}
#endif
	if (!atomic_xchg (&running, 1)) {
        /*--- printk("s"); ---*/
#if defined(CONFIG_LOG_SYSTEM_TIMES)
        dummy_update_one_process(dummy_thread_handle, 1);
#endif /*--- #if defined(CONFIG_LOG_SYSTEM_TIMES) ---*/
		os_timer_poll ();
		(void) (*capi_lib->cm_schedule) ();
#if defined(CONFIG_LOG_SYSTEM_TIMES)
        dummy_update_one_process(dummy_thread_handle, 0);
#endif /*--- #if defined(CONFIG_LOG_SYSTEM_TIMES) ---*/
		atomic_set (&running, 0);
	/*--- } else { ---*/
        /*--- printk("!s"); ---*/
    }
} /* scheduler */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if ( CONFIG_FBOX_UBIK2 == 0 || CONFIG_FBOX_UBIK2 == 5 )
static irqreturn_t irq_handler (int irq, void * args, struct pt_regs * regs) {

	UNUSED_ARG (irq);
	UNUSED_ARG (regs);

	if (args != NULL) {
		if ((*capi_lib->cm_handle_events) ()) 
        {
			if (atomic_read (&scheduler_enabled)) {
#if defined (LOG_TIMER_DELAYTEST)
				touch_timer (&sched_timer);
#endif
				tasklet_schedule (&scheduler_tasklet);
			}
#if ( CONFIG_FBOX_UBIK2 == 5 )
            tasklet_schedule(&delic_tasklet);
#endif
            return IRQ_HANDLED;
		}
	}
    return IRQ_NONE;
} /* irq_handler */
/* #else */
#endif
#if ( CONFIG_FBOX_UBIK2 != 0 )
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void os_trigger_scheduler(void) {
	if (atomic_read (&scheduler_enabled)) {
        /*--- printk("[t %lu]", atomic_read(&(scheduler_tasklet.count))); ---*/

#if defined (LOG_TIMER_DELAYTEST)
		touch_timer (&sched_timer);
#endif
        tasklet_schedule (&scheduler_tasklet);
	/*--- } else { ---*/
        /*--- printk("[no trigger]"); ---*/
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void os_enable_scheduler(void) {
	if (atomic_read (&scheduler_enabled)) {
// MPom/MP - ToDo: Warum kommen diese Asserts ?
//		assert (0 == atomic_read (&crit_level));
		/*--- if(0 != atomic_read (&crit_level)) printk("[C %s]", ubik2_get_call_context()); ---*/
        /*--- printk("[E]"); ---*/
        tasklet_enable (&scheduler_tasklet);
	}
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void os_disable_scheduler(void) {
	if (atomic_read (&scheduler_enabled)) {
// MPom/MP - ToDo: Warum kommen diese Asserts ?
// MPom/MP - ToDo: Warum kommen diese Asserts ?
//		assert (0 == atomic_read (&crit_level));
        /*--- printk("[D]"); ---*/
		tasklet_disable (&scheduler_tasklet);
	}
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void scheduler_timer_stop(void) {
    del_timer(&scheduler_timer);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void scheduler_timer_start(void) {
    scheduler_timer.data = 0;
    scheduler_timer.expires = jiffies + (HZ / 100); /*--- 10 ms ---*/
    add_timer(&scheduler_timer);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void scheduler_timer_handler(unsigned long nr) {
	scheduler_timer_stop();
	scheduler_timer_start();
	os_trigger_scheduler();
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void scheduler_timer_init(void) {
	init_timer(&scheduler_timer);
	scheduler_timer.expires = 0;
	scheduler_timer.data = 0;
	scheduler_timer.function = scheduler_timer_handler;
	scheduler_timer_start();
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void init (
	unsigned len,
	void  (* reg) (void *, unsigned),
	void  (* rel) (void *),
	void  (* dwn) (void))
{
	assert (reg);
	assert (rel);
	assert (dwn);

	capi_card->length   = len;
	capi_card->reg_func = reg;
	capi_card->rel_func = rel;
	capi_card->dwn_func = dwn;
} /* init */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (__fcpcmcia__)
int avm_a1pcmcia_addcard (unsigned int port, unsigned irq) {
	capicardparams args;

	args.port = port;
	args.irq  = irq;
	return add_card (&capi_interface, &args);
} /* avm_a1pcmcia_addcard */

int avm_a1pcmcia_delcard (unsigned int port, unsigned irq) {

	UNUSED_ARG (port);
	UNUSED_ARG (irq);
	if (NULL != capi_controller) {
		reset_ctrl (capi_controller);
		remove_ctrl (capi_controller);
	}
	return 0;
} /* avm_a1pcmcia_delcard */
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int driver_init (void) {

#if defined (LOG_TIMER)
	timers_start ();
#if defined (LOG_TIMER_DELAYTEST)
	setup_timer (&req_timer, 0, REQ_TIMEOUT, req_samples, "conf->req");
	setup_timer (&sched_timer, 0, 0, sched_samples, "sched");
	touch_timer (&req_timer);
#endif
#endif
	strncpy (capi_interface.revision, REVISION,
					sizeof (capi_interface.revision));
	return (NULL != (capi_lib = link_library ()));
} /* driver_init */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void driver_exit (void) {

	assert (capi_lib);
	free_library ();
	capi_lib = NULL;
#if defined (LOG_TIMER)
	timers_stop ();
#endif
} /* driver_exit */
