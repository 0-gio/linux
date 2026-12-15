/*---------------------------------------------------------------------------*\

 * $Id: x25_queu.h 1.4 1999/09/06 13:10:53Z HJOrtmann Exp $

 * $Log: x25_queu.h $
 * Revision 1.4  1999/09/06 13:10:53Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI), 
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.3  1999/06/09 14:35:36  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.2  1996/09/27 10:44:29  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.1  1996/03/08 16:22:16  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef X25_QUEU_H_
#define X25_QUEU_H_

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#include "messages.h"
#include "b3_data.h"
#include "queues.h"
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern void X25Qu_ToCapi
       ( USHORT              Message,
         int32               Param1,
         int32               Param2
       );
/*-------------------------------------------------------------------------*/
extern void X25Qu_ToLayerDl
       ( USHORT              Message,
         int32               Param1,
         int32               Param2
       );

#endif /* X25 */
#endif /* ifndef X25_QUEU_H_ */
