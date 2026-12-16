/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manusupi.h 1.1 2003/01/29 08:25:08Z blabitzke Exp $

    $Id: manusupi.h 1.1 2003/01/29 08:25:08Z blabitzke Exp $

    $Log: manusupi.h $
    Revision 1.1  2003/01/29 08:25:08Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUSUPI_H
#define MANUSUPI_H
#include "manusup.h"

#if defined(TRACE)
#include "trace.h"
struct s_traceinfo {
    _cword         ApplId[TRACE_MAX_APPLIDS];
    unsigned int   Layer[TRACE_MAX_APPLIDS];
    unsigned short ApplIdNo;
};

static BYTE TraceBuffer[TraceMaxSize];
static struct s_traceinfo traceinfo[D_MAXCHANNEL];

/*-------------------------------------------------------------------------------------*\
 * Die drei folgenden #defines sind obsolet!                                           *
\*-------------------------------------------------------------------------------------*/
#define TRACE_INDIZES      2
#define TRACE_D3           0
#define TRACE_IWATCH       1
#else /*--- #if defined(TRACE) ---*/
#define CAP_MInit_TRACE()
#define CAP_MRelease_TRACE(ApplId)
#define Manu_SaveData_TRACE(Dest, MaxLen) 0
#define Manu_RestoreData_TRACE(Source, DataLen) 0
#endif /*--- #else ---*/ /*--- #if defined(TRACE) ---*/

#endif /*--- #ifndef MANUSUPI_H ---*/
