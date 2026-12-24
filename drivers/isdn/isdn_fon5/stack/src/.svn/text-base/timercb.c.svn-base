/*-------------------------------------------------------------------------*\

 * $Id: timercb.c 1.6 2006/02/16 18:00:42Z strevisany Exp $

 * $Log: timercb.c $
 * Revision 1.6  2006/02/16 18:00:42Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.5  2005/08/18 15:29:26Z  JGlagau
 * - JGlagau: fix für Windows Vista: #undef WIN32.
 * Revision 1.4  2002/10/24 12:23:15Z  NPansch
 * - NP/RR: PPPoE 1.00.09: Ergänzung: Abfrage, ob Timer läuft
 * Revision 1.3  2002/02/27 11:46:07Z  mplein
 * -RR/OS/MP: Doppeldefinition für Linux entfernt
 * Revision 1.2  2002/01/18 09:04:25Z  mplein
 * -RR/MP: Freigabe eines allozierten Bereiches im Timermodul bei Exit
 * Revision 1.1  2001/05/08 15:40:17Z  mplein
 * Initial revision

\*-------------------------------------------------------------------------*/
/* RCS-Version bei šbernahme aus der Stocki-Abteilung war 1.13 */
/*-------------------------------------------------------------------------*/

#include "basetype.h"
#if defined(PPPoEther)

#ifdef NETWAYS
#define FILE_C
#define NEED_BYTE_USHORT_DWORD_ULONG
#include "global.h"
#include "addon/nmalloc.h"

#define malloc(x) nmalloc(x)
#define free(x) nfree(x)
#endif

#if defined (NOWIN32)
#undef WIN32
#endif

#if defined(WIN32) && !defined(NETWAYS)
#include "basewin.h"
#include <memory.h>
#include <malloc.h>
#endif

#ifdef __linux__
#include <malloc.h>
#include <sys/time.h>
#include <unistd.h>
#endif

#if !defined(WIN32) && !defined(NETWAYS) /* NOVELL */
#include <malloc.h>
#include <time.h>

#include "mbuf.h"
#include "pppoe.h" /* Capi */
#endif

#define EXPORT_MODULE
#include "timercb.h"
#undef EXPORT_MODULE

#define TIMEBASE           ((unsigned long)1000000)

#define TIME_DONE(t0,tt)   (   (t0)->tv_sec > (tt)->tv_sec \
                || (   (t0)->tv_sec == (tt)->tv_sec \
                    && (t0)->tv_usec >= (tt)->tv_usec \
                   ) \
               )


#define TIME_DIFF(t1,t2)   (  ((t2)->tv_sec  - (t1)->tv_sec) * TIMEBASE \
                            + ((t2)->tv_usec - (t1)->tv_usec) )


#define TIME_TO_DIFF(t)    ( (t)->tv_sec * TIMEBASE + (t)->tv_usec )

#define DIFF_TO_TIME(t,d)  (void)(((t)->tv_sec  = (d)/TIMEBASE), \
                                  ((t)->tv_usec = (d)%TIMEBASE))

static void *(*timercb_malloc_func)(size_t size);
static void (*timercb_free_func)(void *ptr);
static ULONG (*timercb_mstime_func)(void);
#ifdef NETWAYS
static unsigned long GetTickCount(void)
{
/* ACHTUNG:
 * W95: TickCount in msec (1000tel)
 * W98: TickCount in usec (1000+0000tel)
 * WNT: TickCount in usec (1000+0000tel)
 * W2K: TickCount in usec (1000+0000tel)
 */
#ifndef _W95_
    extern unsigned long MySystemTime(void);
    return MySystemTime(); /* /10000 */
#else
        extern unsigned long W95MySystemTime(void);
    return W95MySystemTime();
#endif
}
#endif

#if !defined(WIN32) && !defined(NETWAYS) /* NOVELL / Capi*/
#if 0
#define         GetTickCount()  (((unsigned long)clock())*10)
#else
#define GetTickCount()  ((*timercb_mstime_func)()) /* Capi */
#endif
#endif

#if (defined(WIN32) || defined(NETWAYS) || defined(GetTickCount)) && (! defined(__linux__))
#define GET_TIME(t)        getelapsedtime(t)

static void getelapsedtime(struct timeval *tp)
{
        static struct timeval acttime = { 0, 0 };
        static int first = 1;
        static unsigned long lasttick = 0;
        unsigned long acttick;
        unsigned long diff;

        acttick = GetTickCount();

        if (first) {
           first = 0;
        } else {
           diff = acttick - lasttick;
/* ACHTUNG:
 * W95: TickCount in msec (1000tel)
 * W98: TickCount in usec (1000+0000tel)
 * WNT: TickCount in usec (1000+0000tel)
 * W2K: TickCount in usec (1000+0000tel)
 */
/*#ifndef _W95_*/
#if 0
           acttime.tv_usec += (diff / 10);
           /* acttime.tv_usec += (diff * 1000)/10000; */
#else /* Capi*/
           acttime.tv_usec += diff * 1000;
#endif
           while (acttime.tv_usec > TIMEBASE) {
                   acttime.tv_usec -= TIMEBASE;
               acttime.tv_sec  += 1;
           }
        }
        lasttick = acttick;
        if (tp) *tp = acttime;
}
#endif

#ifdef __linux__

#define GET_TIME(t)        getelapsedtime(t)

static __inline__ void getelapsedtime(struct timeval *tp)
{
    struct timezone tz;
    gettimeofday(tp, &tz);
}
#endif

/* ------------------------------------------------------------------------ */

struct wait_entry {
   struct wait_entry *next;
   void             (*handler)(void *,void *,void *);
   struct timeval     tval;
   int                flags;
   struct timeval     delta; /* periodic */
   int                handle;
#ifdef __CBCONTEXT_H_
   struct cbcontext   cbcontext;
#endif
   void              *arg1;
   void              *arg2;
   void              *arg3;
};

#define TIMEOUT_ENTRY_INCR              (1024/sizeof(struct wait_entry))

struct wait_list {
   long                nqueue;
   struct wait_entry * wait_queue;
   long                nfree;
   struct wait_entry * wait_free;

   struct wait_entry * current;

   struct timeval      t0;
   struct timeval      tselect;

   long                ncanceled;
   long                nnotcalled;
};

struct timercb_context {
   struct timercb_statistic stat;
   struct wait_list           waitlist;
   int                        n;
};

/* ------------------------------------------------------------------------ */

/*  static int dh = -1; */
static struct timercb_context default_context;


/* ------------------------------------------------------------------------ */

static int nexthandle(struct timercb_context *dp)
{
   if (++dp->n <= 0) dp->n = 1;
   return dp->n;
}

static int new_wait_entries(struct timercb_context *dp, int n)
{
        struct wait_entry *e;
        int count = 0;
        int i;

        if (!timercb_malloc_func) return 0;

    if (!dp) dp = &default_context;

    for (i = 0; i < n; i++) {
           e = (struct wait_entry *)(*timercb_malloc_func)(sizeof(struct wait_entry));
           if (!e)
              break;
           memset(e, 0, sizeof(struct wait_entry));
           e->next = dp->waitlist.wait_free;
           dp->waitlist.wait_free = e;
           dp->waitlist.nfree++;
           count++;
        }
        /*  debugmsg(dh, "allocated %d new wait entries", count); */
        return count;
}

/* ------------------------------------------------------------------------ */

static void insert_callout(struct timercb_context *dp, struct wait_entry *e)
{
   struct wait_entry ** pp;

   if (!dp) dp = &default_context;

   GET_TIME(&e->tval);

   e->tval.tv_sec += e->delta.tv_sec;
   e->tval.tv_usec += e->delta.tv_usec;
   while (e->tval.tv_usec > TIMEBASE) {
      e->tval.tv_sec++;
      e->tval.tv_usec -= TIMEBASE;
   }

   for (pp = &dp->waitlist.wait_queue; *pp; pp = &(*pp)->next) {
      if (TIME_DONE(&(*pp)->tval, &e->tval))
         break;
   }
   e->next = *pp;
   *pp = e;
   dp->waitlist.nqueue++;
}

/* ------------------------------------------------------------------------ */

unsigned long timercb_elapsed(unsigned long res)
{
   struct timeval acttime;
   unsigned long div;

   if (!res)
      return 0;
   getelapsedtime(&acttime);
   div = TIMEBASE/res;
   return acttime.tv_sec*res + acttime.tv_usec/div;
}

void timercb_elapsedtval(struct timeval *tval)
{
   getelapsedtime(tval);
}

/* ------------------------------------------------------------------------ */

struct timercb_context *timercb_init
       ( void *(*malloc_func_arg)(size_t size),
         void (*free_func_arg)(void *ptr),
         ULONG (*mstime_func_arg) (void)
       )
{
   struct timercb_context *dp;
   /*  dh = debug_gethandle("timeout"); */

   if (!malloc_func_arg || !free_func_arg || !mstime_func_arg) return 0;
   timercb_malloc_func = malloc_func_arg;
   timercb_free_func = free_func_arg;
   timercb_mstime_func = mstime_func_arg;
   dp = (struct timercb_context *)(*timercb_malloc_func)(sizeof(struct timercb_context));
   if (!dp) return 0;
   memset(dp, 0, sizeof(struct timercb_context));
   getelapsedtime(0);

   (void)new_wait_entries(dp, TIMEOUT_ENTRY_INCR);
   return dp;
}

int timercb_exit(struct timercb_context *dp)
{
   struct wait_entry *next;
   struct wait_entry *e;
   int count = 0;

   if (!dp) dp = &default_context;

   for (e = dp->waitlist.wait_free; e; e = next) {
       next = e->next;
           /*free(e);*/
               if (timercb_free_func) (*timercb_free_func)(e);
           dp->waitlist.nfree--;
           count++;
   }
   dp->waitlist.wait_free = 0;
   for (e = dp->waitlist.wait_queue; e; e = next) {
#ifdef __CBCONTEXT_H__
       (void)cbcontext_unsetup(&e->cbcontext);
#endif
       next = e->next;
           /*free(e);*/
               if (timercb_free_func) (*timercb_free_func)(e);
           dp->waitlist.nqueue--;
           count++;
   }
   dp->waitlist.wait_queue = 0;

   if (dp != &default_context) {
           if (timercb_free_func) (*timercb_free_func)(dp);
   }

   /*  debugmsg(dh, "exit: %ld entries freed", count); */
   return count;
}

/* ------------------------------------------------------------------------ */

int timercb_add(struct timercb_context *dp,
                  void (*handler)(void *, void *, void *),
                                  unsigned long tval, unsigned long res,
                                  void * arg1, void *arg2, void *arg3,
                                  int flags)
{
   struct wait_entry * e;

   if (!res)
      return -1;

   if (!dp) dp = &default_context;

   if ((e = dp->waitlist.wait_free) == 0) {
      (void)new_wait_entries(dp, TIMEOUT_ENTRY_INCR);
      if ((e = dp->waitlist.wait_free) == 0) {
                 /* errmsg("wait_entry_overflow"); */
                 return -1;
          }
   }

#ifdef __CBCONTEXT_H_
   if (cbcontext_setup(&e->cbcontext, 0))
      return -1;
   if (arg1) {
      if (cbdata_lock(arg1)) {
         (void)cbcontext_unsetup(&e->cbcontext);
             return -1;
      }
   }
   if (arg2) {
      if (cbdata_lock(arg2)) {
         if (arg1) (void)cbdata_unlock(arg1);
         (void)cbcontext_unsetup(&e->cbcontext);
             return -1;
      }
   }
   if (arg3) {
      if (cbdata_lock(arg3)) {
         if (arg1) (void)cbdata_unlock(arg1);
         if (arg2) (void)cbdata_unlock(arg2);
         (void)cbcontext_unsetup(&e->cbcontext);
             return -1;
      }
   }
#endif

   dp->waitlist.wait_free = e->next;
   e->next = 0;
   e->handler = handler;
   e->flags = flags;
   e->delta.tv_sec = tval/res;
   e->delta.tv_usec = (tval%res) * (TIMEBASE/res);
   e->handle = nexthandle(dp);
   e->arg1 = arg1;
   e->arg2 = arg2;
   e->arg3 = arg3;

   /* debugmsg(dh, "add(%ldsec): handle %d created", sec, e->handle); */
   insert_callout(dp, e);
   return e->handle;
}

int timercb_del(struct timercb_context *dp, int handle)
{
   struct wait_entry **pp;
   struct wait_entry *e;
   int count = 0;

   if (!dp) dp = &default_context;

   if (dp->waitlist.current) {
      if (handle == 0 || dp->waitlist.current->handle == handle) {
                 e = dp->waitlist.current;
                 dp->waitlist.current = 0;
#ifdef __CBCONTEXT_H__
         if (e->arg1) (void)cbdata_unlock(e->arg1);
         if (e->arg2) (void)cbdata_unlock(e->arg2);
         if (e->arg3) (void)cbdata_unlock(e->arg3);
         (void)cbcontext_unsetup(&e->cbcontext);
#endif
         e->next = dp->waitlist.wait_free;
         dp->waitlist.wait_free = e;
         dp->waitlist.nfree++;
         count++;
          }
   }

   pp = &dp->waitlist.wait_queue;
   while (*pp) {
      e = *pp;
      if (handle == 0 || e->handle == handle) {
         *pp = (*pp)->next;
         /*  debugmsg(dh, "del(%d): handle %d deleted", handle, e->handle); */
         dp->waitlist.nqueue--;
#ifdef __CBCONTEXT_H__
         if (e->arg1) (void)cbdata_unlock(e->arg1);
         if (e->arg2) (void)cbdata_unlock(e->arg2);
         if (e->arg3) (void)cbdata_unlock(e->arg3);
         (void)cbcontext_unsetup(&e->cbcontext);
#endif
         e->next = dp->waitlist.wait_free;
         dp->waitlist.wait_free = e;
         dp->waitlist.nfree++;
         count++;
         if (*pp == 0) break;
      } else {
         pp = &(*pp)->next;
      }
   }
   return count;
}

int timercb_restart(struct timercb_context *dp,
                                    int handle,
                                        unsigned long tval,
                                        unsigned long res)
{
   struct wait_entry **pp;
   struct wait_entry *e;

   if (handle == 0) return -1;

   if (!dp) dp = &default_context;

   if (dp->waitlist.current && dp->waitlist.current->handle == handle) {
          e = dp->waitlist.current;
          dp->waitlist.current = 0;
          goto restart;
   }

   pp = &dp->waitlist.wait_queue;
   while (*pp) {
      e = *pp;
      if (e->handle == handle) {
         *pp = (*pp)->next;
         dp->waitlist.nqueue--;
                 goto restart;
      } else {
         pp = &(*pp)->next;
      }
   }
   return -1;
restart:
   /*  debugmsg(dh, "restart(%d): handle %d restarted", handle, e->handle); */
   if (res) {
          e->delta.tv_sec  =  tval/res;
          e->delta.tv_usec = (tval%res)*(TIMEBASE/res);
   }
   insert_callout(dp, e);
   return 0;

}


int timercb_calc(struct timercb_context *dp, struct timeval *tp)
{
   struct timeval * t;
   long x;

   if (!dp) dp = &default_context;

   if (dp->waitlist.wait_queue == 0) {
      tp->tv_sec = 1;
      tp->tv_usec = 0;
      return -1;
   }

   t = &dp->waitlist.wait_queue->tval;

   GET_TIME(&dp->waitlist.t0);

   if (TIME_DONE(&dp->waitlist.t0, t)) {
      tp->tv_sec = 0;
      tp->tv_usec = 0;
      return 0;
   }

   x = TIME_DIFF(&dp->waitlist.t0, t);

   DIFF_TO_TIME(tp, x);

   return 1;
}

long timercb_pending(struct timercb_context *dp, unsigned long res)
{
   struct timeval * t;
   unsigned long div;

   if (!dp) dp = &default_context;

   if (!res) return -1;

   if (dp->waitlist.wait_queue) {
      div = TIMEBASE/res;
      GET_TIME(&dp->waitlist.t0);
      t = &dp->waitlist.wait_queue->tval;
      if (TIME_DONE(&dp->waitlist.t0, t)) return 0;
      return (TIME_DIFF(&dp->waitlist.t0, t)+div-1)/div;
   }
   /*  one second */
   return res;
}

int timercb_docallouts(struct timercb_context *dp)
{
   struct wait_entry * e;
   int count = 0;

   if (!dp) dp = &default_context;

   GET_TIME(&dp->waitlist.t0);

   while ((e = dp->waitlist.wait_queue) != 0) {
      if (!TIME_DONE(&dp->waitlist.t0, &e->tval))
         break;
      dp->waitlist.wait_queue = e->next;
          dp->waitlist.nqueue--;
          e->next = 0;
          dp->waitlist.current = e;
      /*  debugmsg(dh, "docallouts: handle %d calling callback", e->handle); */
#ifdef __CBCONTEXT_H__
          if (cbcontext_set(&e->cbcontext)) {
             if (   (e->arg1 == 0 || cbdata_valid(e->arg1))
                 && (e->arg2 == 0 || cbdata_valid(e->arg2))
                 && (e->arg3 == 0 || cbdata_valid(e->arg3))
                        ) {
            (*e->handler)(e->arg1, e->arg2, e->arg3);
                 }
         cbcontext_restore(&e->cbcontext);
          } else {
             if (e->flags & TIMERCB_WAIT_PERIODIC)
                    dp->waitlist.ncanceled++;
                 else dp->waitlist.nnotcalled++;
             e->flags &= ~TIMERCB_WAIT_PERIODIC;
          }
#else
          (*e->handler)(e->arg1, e->arg2, e->arg3);
#endif
          if (dp->waitlist.current) {
             dp->waitlist.current = 0;
         if (e->flags & TIMERCB_WAIT_PERIODIC) {
            insert_callout(dp, e);
         } else {
#ifdef __CBCONTEXT_H__
            (void)cbcontext_unsetup(&e->cbcontext);
#endif
            e->next = dp->waitlist.wait_free;
            dp->waitlist.wait_free = e;
                dp->waitlist.nfree++;
         }
          }
          count++;
   }
   return count;
}

void timercb_getstatistic(struct timercb_context *dp,
                          struct timercb_statistic *statbuffer)
{
   if (!dp) dp = &default_context;
   *statbuffer = dp->stat;
}


long timercb_isrunning(struct timercb_context *dp)
{
   if (!dp) dp = &default_context;
   return dp->waitlist.nqueue;
}
#else /* defined(PPPoEther) */
extern int TimerCb_NurFuerDenCompiler;
int TimerCb_NurFuerDenCompiler = 0;
#endif /* defined(PPPoEther) */
