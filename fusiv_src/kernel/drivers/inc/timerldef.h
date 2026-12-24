/**
 * Copyright (C) 2006-2014 Ikanos Communications.
 * 
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * version 2 as published by the Free Software Foundation.
 */


# ifndef _TIMERLDEF_H
# define _TIMERLDEF_H

# include <linux/timer.h>
# include <linux/sched.h>

# define FREE 	    (BOOL)1
# define ALLOC 	    (BOOL)2
# define MAX_TIMERS     100

typedef struct timer
{
    BOOL bMode;                   /* indicates if the entry is free or not */
    INT32 lTimerId;               /* unique timer id returned by
                                     timerStart fn */
    INT32 lTimeVal;               /* incremental time (wrt the previous entry)
                                     to fire */
    VOID (*timerHandler)(VOID *); /* fn to fire */
    VOID *timerArg;               /* argument to handler fn */
    struct timer *timerNext;      /* to next entry in runq or freeq */

} phTimer_t;

extern void aditimerInit(void);

# define PH_TICK_PER_SEC HZ

#endif /* _TIMERLDEF_H */

