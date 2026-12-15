/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manufxi.h 1.6 2005/03/01 11:37:01Z strevisany Exp $

    $Id: manufxi.h 1.6 2005/03/01 11:37:01Z strevisany Exp $

    $Log: manufxi.h $
    Revision 1.6  2005/03/01 11:37:01Z  strevisany
    Revision 1.5  2005/02/24 19:10:07Z  strevisany
    - Analog_ab_Ind _Handler verschoben
    Revision 1.4  2005/02/24 13:50:26Z  strevisany
    - neue Codec-Schnittstelle für POTS und Ubik2
    Revision 1.3  2004/05/26 08:13:52Z  broesicke
    Revision 1.2  2004/05/14 15:08:30Z  strevisany
    Revision 1.1  2003/01/29 08:25:04Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef MANUFXI_H
#define MANUFXI_H

#if defined(FRITZX)
#include "manuint.h"
#include "manufx.h"
#include "capidef.h"
#include "analogab.h"
#if defined(POTS_D_CHANNEL)
#include "pots.h"
#endif
#ifndef CONFIG_FBOX_UBIK2
#define CONFIG_FBOX_UBIK2 0
#endif
static _cword AnalogApplID __attribute__((unused)) = 0xffff;
static _cdword AnalogController __attribute__((unused));
#endif /*--- #if defined(FRITZX) ---*/
#endif /*--- #ifndef MANUFXI_H ---*/
