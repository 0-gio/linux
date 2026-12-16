#ifndef __TI_GPL_WRAPPER_H__
#define __TI_GPL_WRAPPER_H__

#include <linux/config.h>
#include <linux/module.h>

#include <asm/mach-avalanche/generic/soc.h>

extern int fastcall ti_queue_work(struct workqueue_struct *, struct work_struct *);
extern void ti_destroy_workqueue(struct workqueue_struct *);
extern struct workqueue_struct *__ti_create_workqueue(const char *, int);

#endif
