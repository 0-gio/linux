/*---------------------------------------------------------------------------*\
 * Modul : cache.h created at Tue 12-Jan-1999 15:49:07 by RStange
 *
 * $Id: cache.h 1.1 2004/01/26 12:22:30Z mpommerenke Exp $
 *
 * $Log: cache.h $
 * Revision 1.1  2004/01/26 12:22:30Z  mpommerenke
 * Initial revision
 * Revision 1.2  1999/08/06 13:38:12Z  NPansch
 * - NP: neue Schnittstellenspec (to do: usb/v24)
 * Revision 1.1  1999/04/06 11:42:18Z  NPANSCH
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef _cache_h
#define _cache_h

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
 * Die Performance des nachfolgenden Codes ist stark von der Nutzung des
 * CPU-Caches abhaengig. Bis LeaveCacheSensitiveCode() sollte deshalb kein
 * Interrupt etc. auftreten (darf nicht geschachtelt verwendet werden).
\*---------------------------------------------------------------------------*/
#if defined(C4)
#define EnterCacheSensitiveCode()
#define LeaveCacheSensitiveCode()
#else
void EnterCacheSensitiveCode (void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void LeaveCacheSensitiveCode (void);
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif
