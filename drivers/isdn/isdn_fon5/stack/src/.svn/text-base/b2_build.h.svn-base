/*---------------------------------------------------------------------------*\

 * $Id: b2_build.h 1.5 2001/07/18 09:40:48Z mplein Exp $

 * $Log: b2_build.h $
 * Revision 1.5  2001/07/18 09:40:48Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.4  1996/07/24 18:36:46Z  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.3  1996/07/18 16:39:47  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/06/17 17:39:06  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:19  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_BUILD_H
#define _B2_BUILD_H

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "b2_irq.h"
#include "b2_tx.h"
#include "lower.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern USHORT B2Bu_UFrame
        ( B2DATA             Handle,
          USHORT             Command,
          USHORT             PfAdr
        );
/*-------------------------------------------------------------------------*/
extern USHORT B2Bu_SFrame
       (USHORT               BitMask);
/*-------------------------------------------------------------------------*/
extern USHORT B2Bu_SFrameSpecialNr
       ( USHORT              BitMask,
         BYTE                X75TxNr
       );
/*-------------------------------------------------------------------------*/
extern void B2Bu_Q921SapiTeiHeader
       ( BYTE                *Frame,
         USHORT              BitMask
       );
/*-------------------------------------------------------------------------*/
#if defined(V120)
extern USHORT B2Bu_V120HCsByte
       (BYTE                 *Adresse);
#endif /* definded(V120) */
/*-------------------------------------------------------------------------*\
 * Zufallszahlen erzeugen
\*-------------------------------------------------------------------------*/
#define B2MBu_RandomNumber() \
        ((USHORT) ((CA_MSEC() + B2Ti_Random++) & 0x0000ffffL))
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
extern BYTE *B2Bu_CreateCapiXidV42PlusParameter
       ( int                 BlockSize,
         int                 WindowSize
       );
#endif /* defined(B2V42LAPM) */

#endif /* _B2_BUILD_H */
