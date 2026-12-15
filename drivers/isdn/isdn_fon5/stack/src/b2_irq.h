/*---------------------------------------------------------------------------*\

 * $Id: b2_irq.h 1.3 1996/10/07 12:16:31Z HJORTMANN Rel $

 * $Log: b2_irq.h $
 * Revision 1.3  1996/10/07 12:16:31Z  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.2  1996/09/27 10:44:18  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.1  1996/03/08 16:21:21  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_IRQ_H
#define _B2_IRQ_H

#include "basetype.h"
#include "e1.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2_CHANID_B0         0
#define B2_CHANID_B1         1
#define B2_CHANID_D          0x80
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define UNDEF_B2DATA	     ((B2DATA) 0)
#define UNDEF_D2DATA         UNDEF_B2DATA
typedef int32                B2DATA;
typedef B2DATA               D2DATA;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern B2DATA B2Tx_IrqHandler
       ( USHORT              ChanId,
         E1_TXDATA           IrqTxInfo
       );
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern B2DATA B2Rx_IrqHandler
       ( USHORT              ChanId,
         BYTE                *Buffer,
         USHORT              Count,
         E1_RX_INFO          *RxInfo
       );

#endif /* _B2_IRQ_H */
