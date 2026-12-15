/* 
 * driver.h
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

#ifndef __have_driver_h__
#define __have_driver_h__

#include <linux/config.h>
#include <linux/skbuff.h>
#include <linux/capi.h>
#include <linux/version.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
#include "capilli.h"
#include "defs.h"
#else
#include <linux/list.h>
#include <linux/isdn/capilli.h>
#endif
#include "tables.h"
#include "queue.h"
#include "libdefs.h"

#define	SHARED_IRQ		/* For PCI only... */

#if defined (CONFIG_ISAPNP)
# include <linux/isapnp.h>
#endif

typedef struct __irq {

	unsigned	id;
} irq_t;

typedef struct __card {

	unsigned		base;
	unsigned		irq;
	unsigned		info;
	unsigned		data;
	char *			version;
#if defined (__AR7_VCTRLS__)
	char *			string[NVCTRL][8];
#else
	char *			string[8];
#endif
	unsigned		count;
	appltab_t *		appls;
	queue_t *		queue;
	unsigned		length;
	void		     (* reg_func) (void *, unsigned);
	void		     (* rel_func) (void *);
	void		     (* dwn_func) (void);
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 0)
	int				running;
#if defined (__AR7_VCTRLS__)
    struct capi_ctr	 ctrl[NVCTRL];
#else
    struct capi_ctr	 ctrl;
#endif
#endif
#if defined (CONFIG_ISAPNP)
	struct pci_dev *	dev;
#endif
#if defined (__AR7__)
	unsigned		irq0;
#endif
} card_t;

extern card_t *				capi_card;
extern lib_callback_t *			capi_lib;
extern struct capi_driver_interface *	capi_driver;
extern struct capi_driver		capi_interface;
#if defined (__AR7_VCTRLS__)
extern struct capi_ctr *		capi_controller[];
#else
extern struct capi_ctr *		capi_controller;
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern int load_ware(struct capi_ctr * ctrl, capiloaddata * ware);
extern void reset_ctrl(struct capi_ctr * ctrl);
extern void remove_ctrl(struct capi_ctr * ctrl); 
extern void register_appl(struct capi_ctr * ctrl, __u16 appl, 
                                                  capi_register_params * args);
extern void release_appl(struct capi_ctr * ctrl, __u16 appl); 
#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 0)
extern void send_msg(struct capi_ctr * ctrl, struct sk_buff * skb); 
#else
extern u16 send_msg(struct capi_ctr * ctrl, struct sk_buff * skb); 
#endif
extern char * proc_info(struct capi_ctr * ctrl);
extern int ctr_info(char * page, char ** start, off_t ofs, int count, 
                                             int * eof, struct capi_ctr * ctr);
extern int drv_info(char * page, char ** start, off_t ofs, int count, 
                                          int * eof, struct capi_driver * drv); 
extern int add_card(struct capi_driver * drv, capicardparams *args); 

extern void * data_by_id (unsigned appl_id);
extern struct capi_ctr * card_by_id (unsigned appl_id);
extern void * first_data (int * res);
extern void * next_data (int * res);

extern int appl_profile (unsigned appl_id, unsigned * blksize, 
							unsigned * blkcount);

extern int msg2stack (unsigned char * msg);
extern void msg2capi (unsigned char * msg);

extern void new_ncci (unsigned appl_id, __u32 ncci, unsigned winsize, 
							unsigned blksize);
extern void free_ncci (unsigned appl_id, __u32 ncci);

extern unsigned char * data_block (unsigned appl_id, __u32 ncci, 
							unsigned handle);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void enter_critical (void);
extern void leave_critical (void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void lock (void);
extern void unlock (void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern int params_ok (card_t * card);

extern void stop (card_t * card);

extern int install_card (card_t * card);
extern void remove_card (card_t * card);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void init (unsigned len, 
		  void  (* reg) (void *, unsigned),
		  void  (* rel) (void *),
		  void  (* dwn) (void));

#if defined (__fcpcmcia__)
extern int avm_a1pcmcia_addcard (unsigned int port, unsigned irq);
extern int avm_a1pcmcia_delcard (unsigned int port, unsigned irq);
#endif

#if (CONFIG_FBOX_UBIK2 != 0) && (CONFIG_FBOX_UBIK2 != 4)
extern void os_trigger_scheduler(void);
extern void os_enable_scheduler(void);
extern void os_disable_scheduler(void);
#endif

extern int driver_init (void);
extern void driver_exit (void);


#endif

