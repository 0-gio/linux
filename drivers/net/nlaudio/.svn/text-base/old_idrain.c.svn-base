#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/init.h>
#include <linux/jiffies.h>

#include <net/sock.h>
#include <net/netlink.h>

#define NOTRACE

#include "old_nlaudio_i.h"
#include "old_logging.h"
#include "old_convenience.h"

static void nla_idrain(unsigned long arg);

#define MSG_EACH 10
#define NSLOTS 1
#define SLOTLEN 80
/*----------------------------------------------------------------------------*\
\*----------------------------------------------------------------------------*/
struct nla_idrain {
	struct kobject kobj;
	struct list_head list;

	unsigned long handle;
	unsigned long slothandle;
	unsigned long ref;

	void (*cb)(long unsigned ref, short nslots,
		   unsigned char* rxslots[], unsigned char* txslots[], size_t slotlen);

	unsigned char rx[NSLOTS][SLOTLEN];
	unsigned char tx[NSLOTS][SLOTLEN];

};
#define to_nla_idrain(x) container_of((x), struct nla_idrain, kobj)

struct nla_idrains {
	struct timer_list timer;

	struct semaphore lock;		/* protects drains-list */
	struct list_head drains;	/* active idrains */
	unsigned long next_handle;	/* next handle to use */

	unsigned nruns;

	unsigned dn_cnt;	/* total number of drains, the pool ever had */
	unsigned dn_act_cnt;	/* number of drains active, decremented by kobj->release */

};
static struct nla_idrains *idrains;

/*----------------------------------------------------------------------------*\
 * Timer stuff
\*----------------------------------------------------------------------------*/
static unsigned long nla_idrain_nexttick(void)
{
	return jiffies + ((nla_getparam_internal_drain()*HZ)/1000);

}

static void nla_idrain_schedule(struct timer_list* t)
{
	t->function = nla_idrain;
	t->data = 0;
	t->expires = nla_idrain_nexttick();
	add_timer(t);
}

/* Main timer callback */
static void nla_idrain(unsigned long arg)
{
	struct nla_idrains *nlid = NULL;
	struct nla_idrain *pos = NULL;
	struct nla_idrain *tmp = NULL;

	unsigned char *prx[NSLOTS];
	unsigned char *ptx[NSLOTS];
	int i = 0;

	nlid = idrains;
	if (!nlid) {
		print_error("no idrains ? Huh ?");
		return;
	}

	if (++nlid->nruns % MSG_EACH == 0)
		print_debug("running: %lu (%d)", jiffies, MSG_EACH);

	if (down_trylock(&nlid->lock)) {
		print_warn("unable to lock idrains-list! Timer skipped.");
		goto out;
	}

	list_for_each_entry(pos, &nlid->drains, list) {

		print_trace("do cb for handle %lu, slothandle %lu", pos->handle, pos->slothandle);

		for(i = 0; i<NSLOTS; i++) {
			memset(pos->tx[i], 0x42, SLOTLEN);
			memset(pos->rx[i], 0x42, SLOTLEN);
			prx[i] = pos->rx[i];
			ptx[i] = pos->tx[i];
		}
		if (!pos->cb) {
			print_error("cb NULL for handle: %lu", pos->handle);
			continue;
		}
		pos->cb(pos->ref, NSLOTS, prx, ptx, SLOTLEN);
	}
	up(&nlid->lock);
out:
	nla_idrain_schedule(&nlid->timer);
}


/*----------------------------------------------------------------------------*\
 * Helper functions
\*----------------------------------------------------------------------------*/
static int is_open(long unsigned handle)
{
	struct nla_idrain *pos;
	int found = 0;
	down(&idrains->lock);
	list_for_each_entry(pos, &idrains->drains, list) {
		if (pos->handle == handle) {
			found = 1;
			break;
		}
	}
	up(&idrains->lock);
	return found;
}

static long unsigned __get_slothandle(void)
{
	/* 0 is not a valid handle. care for it */
	long unsigned rc = 0;
	while (!rc) {
		rc = idrains->next_handle++;
	}
	return rc;
}

/*----------------------------------------------------------------------------*\
 * Kobject refcounting
\*----------------------------------------------------------------------------*/
static void nla_idrain_release(struct kobject *kobj)
{
	struct nla_idrain *entry = to_nla_idrain(kobj);
	print_debug("releasing idrain: %p", entry);

	if (idrains) {
		idrains->dn_act_cnt--;
		print_debug("new active drains count: %u", idrains->dn_act_cnt);
	}
	kfree(entry);
}

static struct kobj_type nla_idrain_type = {
	.sysfs_ops = NULL,
	.release = nla_idrain_release,
	.default_attrs = NULL,
};

static void nla_idrain_get(struct nla_idrain* id)
{
	kobject_get(&id->kobj);
}
static void nla_idrain_put(struct nla_idrain* id)
{
	kobject_put(&id->kobj);
}

/*----------------------------------------------------------------------------*\
 * Open/Close
\*----------------------------------------------------------------------------*/
long unsigned nla_idrain_open(long unsigned handle, long unsigned ref,
			      void (*cb)(long unsigned ref, short nslots,
					 unsigned char* rxslots[], unsigned char* txslots[],
					 size_t slotlen),
                              unsigned int transp_flag)
{
	struct nla_idrain *entry = NULL;
	long unsigned rc = 0;

	//BUG_TRAP(cb != NULL);

	if (is_open(handle)) {
		print_info("handle already open %lu", handle);
		goto error;
	}

	entry = kzalloc(sizeof(*entry), GFP_KERNEL);
	if (!entry) {
		print_warn("unable to alloc new idrain");
		goto error;
	}
	INIT_LIST_HEAD(&entry->list);
	entry->handle = handle;
	entry->ref = ref;
	entry->cb = cb;

	/* kobject */
	kobject_set_name(&entry->kobj, "idrain_kobject_%04lu", entry->handle);
#if LINUX_VERSION_CODE <= KERNEL_VERSION(2, 6, 19)
    entry->kobj.ktype = &nla_idrain_type;
    kobject_init(&entry->kobj);
#else
    kobject_init(&entry->kobj, &nla_idrain_type);
#endif

	/* grab extra-ref for printk */
	nla_idrain_get(entry);

	/* insert in list */
	down(&idrains->lock);
	entry->slothandle = __get_slothandle();
	rc = entry->slothandle;
	list_add_tail(&entry->list, &idrains->drains);
	up(&idrains->lock);

	/* print and release xtra-handle */
	print_info("opened idrain: slothandle %lu, handle %lu, ref %lu",
		   entry->slothandle, entry->handle, entry->ref);
	nla_idrain_put(entry);

	idrains->dn_cnt++;
	idrains->dn_act_cnt++;

	return rc;

error:
	if (entry)
		kfree(entry);
	return 0;
}

void nla_idrain_close(long unsigned slothandle)
{
	struct nla_idrain *pos = NULL;
	struct nla_idrain *entry = NULL;

	down(&idrains->lock);
	list_for_each_entry(pos, &idrains->drains, list) {
		if (pos->slothandle == slothandle) {
			entry = pos;
			list_del(&pos->list);
			break;
		}
	}
	up(&idrains->lock);

	if (!entry) {
		print_warn("unable to close slothandle: %lu - NOT FOUND", slothandle);
		return;
	}

	print_info("closing idrain: slothandle %lu, handle %lu, ref %lu",
		   entry->slothandle, entry->handle, entry->ref);
	nla_idrain_put(entry);
}


/*----------------------------------------------------------------------------*\
 * Global init / deinit
\*----------------------------------------------------------------------------*/
int nla_idrain_init(void)
{

	print_info("using internal drain: %d", nla_getparam_internal_drain());

	idrains = kzalloc(sizeof(*idrains), GFP_KERNEL);
	if (!idrains) {
		print_warn("unable to alloc idrains!");
		return -ENOMEM;
	}

	init_timer(&idrains->timer);
	INIT_LIST_HEAD(&idrains->drains);
	init_MUTEX(&idrains->lock);
	idrains->next_handle = nla_getid();

	nla_idrain_schedule(&idrains->timer);
	return 0;
}

void nla_idrain_deinit(void)
{
	struct nla_idrain *pos, *next;
	if (idrains) {
		del_timer_sync(&idrains->timer);
		down(&idrains->lock);
		list_for_each_entry_safe(pos, next, &idrains->drains, list) {
			print_warn("warning: open idrain: handle %lu, slothandle %lu",
				   pos->handle, pos->slothandle);
			list_del(&pos->list);
			nla_idrain_put(pos);
			pos = NULL;
		}
		up(&idrains->lock);

		print_debug("idrains: total seen %u, still active %u",
			    idrains->dn_cnt, idrains->dn_act_cnt);

		kfree(idrains);
		idrains = NULL;
	}
}
