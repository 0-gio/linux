/*---------------------------------------------------------------------------*\

 * $Id: b3_t30.h 1.4 1999/06/09 14:35:32Z MPommerenke Exp $

 * $Log: b3_t30.h $
 * Revision 1.4  1999/06/09 14:35:32Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.3  1998/05/13 14:29:22  HJOrtmann
 * - HJO/AKO: ﾄnderung Schnittstelle B3_T30GetNCPI
 * Revision 1.2  1996/07/25 17:10:25  HJORTMANN
 * - HJO: ncpi handling unter CAPI Kontrolle
 * Revision 1.1  1996/07/24 16:36:14  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _B3_T30_H_
#define _B3_T30_H_

#include "basetype.h"
#include "cap20_pr.h"

#if defined(FAX)

/*---------------------------------------------------------------------------*\
    BCHAN == -1 : nur Testen der Parameter, R…kgabewerte: entsprechend CAPI2.0
    BCHAN != -1 : R…kgabewert 0
\*---------------------------------------------------------------------------*/
extern USHORT B3_T30ProtocolActivate (
    BCHAN ChanId,
    _cap20_B3Protocol B3Proto,
    _cap20_B3ParamsT30 *T30Values
);

/*---------------------------------------------------------------------------*\
    R…kgabewerte: entsprechend CAPI2.0 ReasonB3 for T.30/T.30Ext
\*---------------------------------------------------------------------------*/
extern USHORT B3_T30GetNCPI (BCHAN ChanId, _cap20_B3_NCPI_T30 *T30ncpi,
			     BOOL Abbau);


/*---------------------------------------------------------------------------*\
    R…kgabewerte: entsprechend CAPI2.0 for T.30Ext
\*---------------------------------------------------------------------------*/
extern USHORT B3_T30SetNCPI(BCHAN BChan, BYTE __far *ncpi, USHORT func);

#endif
#endif /*--- #ifndef _B3_T30_H_ ---*/
