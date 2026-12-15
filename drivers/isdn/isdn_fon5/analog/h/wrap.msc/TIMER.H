/*-------------------------------------------------##########################*\
 * Modul : thread.h  created at  Fri  24-May-1996  10:54:10 by jochen
 * $Id$
 * $Log$
\*---------------------------------------------------------------------------*/
#ifndef TIMER_h
#define TIMER_h
#ifdef __cplusplus
extern "C" {
#endif

extern	unsigned long GetRealTime( void );
extern	unsigned long CA_MSEC( void );
#ifdef GSM
#define timer_now()	CA_MSEC()
#else
#define timer_now()	CA_MSEC()
#endif
#define timer_delay(a)

#ifdef __cplusplus
}
#endif
#endif
