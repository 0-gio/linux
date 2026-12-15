/*---------------------------------------------------------------------------*\

 * $Id: b3_irq.h 1.8 2004/06/02 07:57:28Z MPlein Exp $

 * $Log: b3_irq.h $
 * Revision 1.8  2004/06/02 07:57:28Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.7  2003/11/10 14:00:54Z  Mplein
 * -MP: Toter Funktionsprototyp weg
 * Revision 1.6  2001/01/23 10:18:08Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.5  1999/09/06 13:10:45Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.4  1999/06/11 09:21:04  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.3  1999/06/09 14:35:31  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.2  1998/01/16 15:25:08  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.1  1996/03/08 16:21:32  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _B3_IRQ_H_
#define _B3_IRQ_H_

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))

#include "basetype.h"
#include "e1.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B3_TxIrqHandler
       ( BCHAN               BChan,
         B3DATA              B3Data,
         E1_TXBUFF           *IrqTxInfo
       );
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern B3DATA B3_RxIrqHandler
       ( BCHAN               BChan,
         BYTE                *IncomingBuffer,
         USHORT              Count,
         BDATA               *pBDataHandle,
         BOOL                *HeaderStoredInLayer2,
         struct _E1_RX_INFO  *RxInfo,
         NCCI                ncci
       );
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */
#endif /* _B3_IRQ_H_ */
