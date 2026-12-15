/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manutroi.h 1.1 2003/01/29 08:25:10Z blabitzke Exp $

    $Id: manutroi.h 1.1 2003/01/29 08:25:10Z blabitzke Exp $

    $Log: manutroi.h $
    Revision 1.1  2003/01/29 08:25:10Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef MANUTROI_H
#define MANUTROI_H

#include "manuint.h"
#include "manutro.h"

#if defined(TROJA)
#include "mem_sub.h"
typedef struct TrojaParam_t_ {
    _cword        Mode;
    /* in den Listen werden die kompletten CAPI structs incl Länge abgelegt */
    unsigned char *Liste[3]; /* 0: ohne Rückfrage; 1: mit Rückfrage; 2: Ausnahmen */
} TrojaParam_t;

typedef struct TrojaData_t_ {
    BOOL          Enabled;
    _cword        ApplId;
    TrojaParam_t  TP[2];   /*----- TP[0] abgehend  TP[1] ankommend -----*/
    _cword        AnonymeRufe;    /* 0: nicht zulassen; 1: zulassen */
} TrojaData_t;

static TrojaData_t TrojaData;
#endif /*--- #if defined(TROJA) ---*/

#endif /*--- #ifndef MANUTROI_H ---*/
