/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manusup.h 1.4 2003/06/20 09:11:44Z NPansch Exp $

    $Id: manusup.h 1.4 2003/06/20 09:11:44Z NPansch Exp $

    $Log: manusup.h $
    Revision 1.4  2003/06/20 09:11:44Z  NPansch
    - NP: StructLen() wird in manuhard.c immer benötigt
    Revision 1.3  2003/05/27 10:05:49Z  strevisany
    - 16 Bit angepasst (Es gibt sie noch die I186-er Fritz-X-en!)
    Revision 1.2  2003/02/28 14:58:16Z  mpommerenke
    Revision 1.1  2003/01/29 08:25:07Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUSUP_H
#define MANUSUP_H
#include "manuint.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
_cword StructLen (_cstruct *Source);

/*---------------------------------------------------------------------------*\
 Randbedingungen: SetStructLen geht davon aus, das an der Stelle p schon ein
 Byte Platz für die Länge vorhanden ist. Sollte die Länge in ein Byte passen
 wird sie dort eingetragen und als Returnwert 1 zurückgegeben. Sollte die
 Längenerweiterung notwendig sein, wird der Bereich ab p + 1 um zwei Byte nach
 hinten verschoben, die Länge erweitert eingetragen und als Returnwert 3
 zurückgegeben.
\*---------------------------------------------------------------------------*/
#if defined(BLUETOOTH) || defined(TROJA)
unsigned SetStructLen(unsigned char *p, unsigned len);
#endif /* #if defined(BLUETOOTH) || defined(TROJA) */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(B1)
#define CAPIDEBUGGER
#endif /*--- #if defined(B1) ---*/

#if defined(CAPIDEBUGGER) && !defined(C_PASSIV)
void CAPIDebugger(_cmsg *cmsg);
#endif /*--- #if defined(CAPIDEBUGGER) && !defined(C_PASSIV) ---*/

#if defined(TRACE)
#include "trace.h"
_cstruct _TraceInit(unsigned Controller, _cword ApplId, _cstruct Data);
void CAP_MInit_TRACE(void);
void CAP_MRelease_TRACE(_cword ApplId);

#define TraceMaxSize    512
#define TRACE_MAX_APPLIDS 25

/*-------------------------------------------------------------------------------------*\
 * Sichern der beim Suspend verloren gehenden Daten                                    *
 * Parameter: Dest - Zeiger auf den Zielpuffer zur Datensicherung                      *
 *            MaxLen - Groesse des zur Verfuegung stehenden Puffers                    *
\*-------------------------------------------------------------------------------------*/
unsigned Manu_SaveData_TRACE(unsigned char *Dest, unsigned MaxLen);

/*-------------------------------------------------------------------------------------*\
 * Wiederherstellen der beim Suspend verloren gegangenen Daten                         *
 * Parameter: Source - Zeiger auf den Sicherungspuffer                                 *
 *            DataLen - Laenge der gesicherten Daten                                   *
\*-------------------------------------------------------------------------------------*/
unsigned Manu_RestoreData_TRACE(unsigned char *Source, unsigned DataLen);

#else /*--- #if defined(TRACE) ---*/
#define CAP_MInit_TRACE()
#define CAP_MRelease_TRACE(ApplId)
#define Manu_SaveData_TRACE(Dest, MaxLen) 0
#define Manu_RestoreData_TRACE(Source, DataLen) 0
#endif /*--- #else ---*/ /*--- #if defined(TRACE) ---*/

#endif /*--- #ifndef MANUSUP_H ---*/
