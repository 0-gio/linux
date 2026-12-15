/* 
 * queue.c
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

#include "defs.h"
#include "driver.h"
#include "tools.h"
#include "tables.h"
#include "queue.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define MAKE_KEY(a,n,h)         (((tag_t)(a)<<48)+((tag_t)(n)<<16)+((tag_t)(h)))
#define MAKE_KEY_NO_HANDLE(a,n) (((tag_t)(a)<<48)+((tag_t)(n)<<16))
#define KEY_2_KEY_NO_HANDLE(k)  (k & ~0xFFFF)

#if defined (LOG_TIMER_NOPRINT)
static unsigned		samples[TIMER_BUFFER_SIZE];

#define	MSG_COUNT	200
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static qitem_t *	free_list = NULL;

static inline qitem_t * alloc_item (void) {
	qitem_t *	item;
	
	if (free_list != NULL) {
		item = free_list;
		free_list = item->succ;
	} else {
		item = (qitem_t *) hmalloc (sizeof (qitem_t));
	}
	info (item);
	return item;
} /* alloc_item */

static inline void free_item (qitem_t * item) {
	
	assert (item);
	item->succ = free_list;
	free_list = item;
} /* free_item */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void queue_init (queue_t ** q) { 
    
	if (NULL == (*q = (queue_t *) hmalloc (sizeof (queue_t)))) {
		lprintf (KERN_ERR, "Not enough memory for queue struct.\n");
	} else {
		(*q)->noconf = (*q)->put = (*q)->get = NULL;
		(*q)->num = 0;
	}
	assert (free_list == NULL);
} /* queue_init */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void queue_exit (queue_t ** q) { 
	qitem_t * item;
    
	assert (q != NULL);
	assert (*q != NULL);
	while ((*q)->get != NULL) {
		item = (*q)->get->succ;
		KFREE_SKB ((*q)->get->msg);
		hfree ((*q)->get);
		(*q)->get = item;
	}
	while ((*q)->noconf != NULL) {
		item = (*q)->noconf->succ;
		KFREE_SKB ((*q)->noconf->msg);
		hfree ((*q)->noconf);
		(*q)->noconf = item;
	}
	while (free_list != NULL) {
		item = free_list->succ;
		hfree (free_list);
		free_list = item;
	}
	hfree (*q);
	*q = NULL;
} /* queue_exit */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int enqueue (queue_t * q, struct sk_buff * msg) {
	qitem_t * item;

	if (NULL == (item = alloc_item ())) {
		lprintf (KERN_ERR, "Not enough memory for queue item.\n");
		lprintf (KERN_ERR, "Message lost.\n");
		return 0;
	}
	item->succ = NULL;
	item->msg  = msg;
	item->key  = 0;
#if defined (LOG_TIMER)
#if defined (LOG_TIMER_NOPRINT)
	setup_timer (&item->timer, 0, 10000, samples, "msg");	/* 10 msec */
#else
	setup_timer (&item->timer, 0, 10000);			/* 10 msec */
#endif
	touch_timer (&item->timer);
#endif
	assert (q != NULL);
	if (q->num != 0) {
		q->put->succ = item;
	} else {
		q->get = item;
	}
	q->put = item;
	q->num++;
	return 1;
} /* enqueue */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static struct sk_buff * dequeue (queue_t * q) {
	struct sk_buff * res;
	qitem_t *        item;
	qitem_t *        tmp;

	assert (q != NULL);
	assert (q->get != NULL);
	res = q->get->msg;
	item = q->get->succ;
	tmp = q->get;
	q->get = item;
	q->num--;
	free_item (tmp);
	return res;
} /* dequeue */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int queue_put (queue_t * q, struct sk_buff * msg) {
	int res;
	
	assert (q != NULL);
	lock ();
	res = enqueue (q, msg);
	unlock ();
	return res;
} /* queue_put */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct sk_buff * queue_peek (queue_t * q) {
	struct sk_buff * tmp = NULL;

	assert (q != NULL);
	lock ();
	if (!queue_is_empty (q)) {
		assert (q->get != NULL);
		tmp = q->get->msg;
	} else {
		lprintf (KERN_ERR, "Queue underflow.\n");
	}
	unlock ();
	return tmp;
} /* queue_peek */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
struct sk_buff * queue_get (queue_t * q) {
	struct sk_buff * tmp = NULL;

	assert (q != NULL);
	lock ();
	if (!queue_is_empty (q)) {
		tmp = dequeue (q);
	} else {
		lprintf (KERN_ERR, "Cannot read empty queue.\n");
	}
	unlock ();
	return tmp;
} /* queue_get */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void queue_drop (queue_t * q) {
	struct sk_buff * tmp;

	assert (q != NULL);
	lock ();
	if (!queue_is_empty (q)) {
		tmp = dequeue (q);
		KFREE_SKB (tmp);
	} else {
		lprintf (KERN_ERR, "Cannot read empty queue.\n");
	}
	unlock ();
} /* queue_drop */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int queue_size (queue_t * q) { 

	assert (q != NULL);
	return (int) q->num; 
} /* queue_size */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int queue_is_empty (queue_t * q) { 

	assert (q != NULL);
	return (q->num == 0) ? TRUE : FALSE; 
} /* queue_is_empty */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void queue_park (queue_t * q, unsigned appl, NCCI_t ncci, unsigned hand) {
	struct sk_buff * eoq;
	qitem_t *        item;

	assert (q != NULL);
	if (NULL == (eoq = queue_get (q))) {
		lprintf (KERN_ERR, "Cannot park from empty queue.\n");
		return;
	}
	if (NULL == (item = alloc_item ())) {
		lprintf (KERN_ERR, "Not enough memory for queue item.\n");
		return;
	}
	item->key  = MAKE_KEY (appl, ncci, hand);
	item->msg  = eoq;
	item->pred = NULL;
	lock ();
	item->succ = q->noconf;
	if (q->noconf != NULL) {
		q->noconf->pred = item;
	}
	q->noconf = item;
	unlock ();
} /* queue_park */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void queue_conf (queue_t * q, unsigned appl, NCCI_t ncci, unsigned hand) {
	qitem_t *	item;
	tag_t		key = MAKE_KEY (appl, ncci, hand);
#if defined (LOG_TIMER_NOPRINT)
	qitem_t *	item2;
	static unsigned	n = 0;
#endif
	
	assert (q != NULL);
	lock ();
	item = q->noconf;
	while ((item != NULL) && (item->key != key)) {
		item = item->succ;
	}
	if (item != NULL) {
#if defined (LOG_TIMER)
		check_timer (&item->timer);

		item2 = q->get;
		while (item2 != NULL) {
			touch_timer (&item2->timer);
			item2 = item2->succ;
		}

		item2 = q->noconf;
		while (item2 != NULL) {
			touch_timer (&item2->timer);
			item2 = item2->succ;
		}
#if defined (LOG_TIMER_NOPRINT)
		if (++n == MSG_COUNT) {
			timers_print (&item->timer, 1);
			n = 0;
		}
#endif
#endif
		if (item->succ != NULL) {
			item->succ->pred = item->pred;
		}
		if (item->pred != NULL) {
			item->pred->succ = item->succ;
		} else {
			q->noconf = item->succ;
		}
		assert (item->msg);
		KFREE_SKB (item->msg);
		free_item (item);
	} else {
		log ("Tried to confirm unknown data b3 message.\n");
	}
	unlock ();
} /* queue_conf */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void queue_delete_parked (queue_t * q, unsigned appl, NCCI_t ncci) {

       qitem_t         *item, *item2;
       tag_t           key = MAKE_KEY_NO_HANDLE (appl, ncci);

       assert (q != NULL);
       lock ();
       item = q->noconf;
       while (item != NULL) {
               if ((KEY_2_KEY_NO_HANDLE (item->key) == key)) {
                       if (item->succ != NULL) {
                               item->succ->pred = item->pred;
                       }
                       if (item->pred != NULL) {
                               item->pred->succ = item->succ;
                       } else {
                               q->noconf = item->succ;
                       }
                       assert (item->msg);
                       KFREE_SKB (item->msg);
                       item2 = item;
                       item = item->succ;
                       free_item (item2);
               } else {
                       item = item->succ;
               }
       }
       unlock ();

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
