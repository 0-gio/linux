/*-------------------------------------------------------------------------*\

 * $Id: timercb.h 1.5 2003/04/02 13:05:31Z mpommerenke Exp $

 * $Log: timercb.h $
 * Revision 1.5  2003/04/02 13:05:31Z  mpommerenke
 * Revision 1.4  2002/10/24 12:23:15Z  NPansch
 * - NP/RR: PPPoE 1.00.09: Ergänzung: Abfrage, ob Timer läuft
 * Revision 1.3  2001/10/22 09:41:57Z  strevisany
 * - ST: Includeprotection Arm-Compiler 'tauglich'
 * Revision 1.2  2001/05/08 15:50:09Z  mplein
 * -MP: Nur bei PPPoEther übersetzen
 * Revision 1.1  2001/05/08 15:40:17Z  mplein
 * Initial revision

\*-------------------------------------------------------------------------*/
/* RCS-Version bei šbernahme aus der Stocki-Abteilung war 1.4 */
/*-------------------------------------------------------------------------*/
#ifndef __TIMERCB_H__
#define __TIMERCB_H__
#include "basetype.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS) && !defined(STACK))

#ifndef IMPORT
#define IMPORT extern
#endif

#if defined(__cplusplus)
extern "C" {
#endif

#if !defined(_WINSOCKAPI_) && !defined(_STRUCT_TIMEVAL)
struct timeval {
        long    tv_sec;         /* seconds */
        long    tv_usec;        /* and microseconds */
};
#endif

struct timercb_statistic {
   long nqueue;                 /* # timeouts waiting */
   long nfree;          /* # free entries */
   long ncanceled;  /* # periodic timers canceled */
   long nnotcalled; /* # non periodic timers callbacks not called */
};

struct timercb_context;

/*
 * liefert (eventuell mit wraparound) die vergangene Zeit
 * seit dem ersten Aufruf einer "timercb"-Funktion.
 * in der gewuenschten Aufloeung.
 */
IMPORT unsigned long timercb_elapsed(unsigned long res);

/*
 * Liefert die vergangen Zeit als struct timeval.
 */
IMPORT void timercb_elapsedtval(struct timeval *tval);

/*
 * Werte fuer den Parameter "res"
 */
#define TIMERCB_SEC             1                       /* Sekunden */
#define TIMERCB_DSEC    10                      /* Zentelsekunden */
#define TIMERCB_CSEC    100                     /* Hundertstelsekunden */
#define TIMERCB_MSEC    1000            /* Millisekunden */


/*
 * Die meisten Funktion bekommen als erstes Argument
 * einen Zeiger auf einen Kontext.
 * Der Pointer kann NULL sein, dann wird der default context
 * benutzt.
 * Der context dient dazu die timercb-Funktionen auch
 * in verschiedenen Threads benutzen zu koennen.
 */

/*
 * timercb_init
 *   Erzeugen eines contextes.
 */
IMPORT struct timercb_context *timercb_init
              ( void *(*malloc_func_arg)(size_t size),
                void (*free_func_arg)(void *ptr),
                ULONG (*mstime_func_arg) (void) );

/*
 * timercb_exit
 *     Freigabe aller handles eines Kontextes.
 *
 */
IMPORT int timercb_exit(struct timercb_context *dp);


/*
 * timercb_add
 *   handler: Funktion die nach "tval" "res"-Sekunden mit den Argumenten
 *            "arg1", "arg2" und "arg3" aufgerufen wird.
 *   tval: Zeit in der Einheit "res".
 *   res: Aufloesung von tval
 *   flags: wenn TIMERCB_WAIT_PERIODIC gesetzt ist, wird nach Aufruf von
 *          "handler" timercb_add erneut aufgerufen.
 *   returns:
 *     -1: kein freies handle verfuegbar
 *     handle: handle ist > 0
 */
#define TIMERCB_WAIT_PERIODIC     0x0001

IMPORT int timercb_add(struct timercb_context *dp,
                       void (*handler)(void *, void *, void *),
                                       unsigned long tval, unsigned long res,
                                       void * arg1, void *arg2, void *arg3,
                                       int flags);

/*
 * timercb_del
 *   Loeschen eines mit timercb_add eingetragenen timeouts
 *   oder aller timeouts wenn handle == 0
 *   Die Funktion kann auch innerhalb des "handler" aufgerufen
 *   werden, um einen einem "peridoc" Timer zu loeschen.
 * returncode:
 *   Anzahl der geloeschte Eintraege.
 */
IMPORT int timercb_del(struct timercb_context *dp, int handle);

/*
 * timercb_restart
 *   Neu aufsetzen eines mit timercb_add eingetragenen timeouts.
 *   Im Gegensatz zu timercb_del kann handle  nicht 0 sein.
 *   Wenn "res" 0 ist, wird der alte Wert des Timers benutzt.
 *   Die Funktion kann auch innerhalb des "handler" aufgerufen
 *   werden, um einen abgelaufenen Timer neuzustarten.
 * returncode:
 *   0 : Neuaufsetzen erfolgreich.
 *  -1 : Fehler
 */
IMPORT int timercb_restart(struct timercb_context *dp,
                                                     int handle,
                                                         unsigned long tval,
                                                         unsigned long res);

/*
 * timercb_calc
 *    Berechnet wie lange gewartet werden muss, bis der naechste
 *    Timeouthandler aufgerufen werden muss und fuellt "tp" entsprechend.
 * returncode:
 *      -1: keine timeouts registriert.
 *       0: timeout abgelaufen, muss ausgefuehrt werden.
 *       1: timeout laeuft in "tp" ab.
 */
IMPORT int timercb_calc(struct timercb_context *dp, struct timeval *tp);

/*
 * timercb_pending
 *    Liefert, die Zeit in "res" bis zum naechsten timeout
 */
IMPORT long timercb_pending(struct timercb_context *dp, unsigned long res);

/*
 * Ausfuehren der ausstehenden timeouts.
 * returncode: Anzahl der abgelaufenen Timer.
 */
IMPORT int timercb_docallouts(struct timercb_context *dp);

/*
 * timercb_getstaticstic
 */
IMPORT void timercb_getstatistic(struct timercb_context *dp,
                                                                 struct timercb_statistic *statbuffer);

/*
 * timercb_isrunning
 */
long timercb_isrunning(struct timercb_context *dp);

#if defined(__cplusplus)
}
#endif

#endif /*--- #if defined(PPPoEther) || (defined(BLKFN) && defined(BT_ACCESS) && !defined(STACK)) ---*/
#endif /* (! defined(__TIMERCB_H__)) */
