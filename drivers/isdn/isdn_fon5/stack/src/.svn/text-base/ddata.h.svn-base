/*---------------------------------------------------------------------------*\

 * $Id: ddata.h 1.1 1996/03/08 16:21:49Z HJORTMANN Rel $

 * $Log: ddata.h $
 * Revision 1.1  1996/03/08 16:21:49Z  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _DDATA_H
#define _DDATA_H


#ifdef __cplusplus
extern "C" {
#endif

#include "basetype.h"
#include "e1.h"

/*---------------------------------------------------------------------------*\
 * void DDATA_Init (void)
\*---------------------------------------------------------------------------*/
extern void DDATA_Init(void);

/*---------------------------------------------------------------------------*\
 * DDATA_RxAlloc (void)
 *	Alloziiert einen freien Slot
 *	return : (DDATA) 0 fÅr Fehler
\*---------------------------------------------------------------------------*/
extern DDATA DDATA_RxAlloc (BYTE *pbBuf, USHORT usLen, E1_RX_INFO *RxInfo);
extern DDATA DDATA_TxAlloc(BYTE *pbBuf, USHORT usLen);

/*---------------------------------------------------------------------------*\
 * USHORT DDATA_Free (hData)
 * gibt den mit hData spezifizierten Slot frei.
 * return : 0: kein Fehler, 1: Slot war nicht belegt, 2: falscher Parameter
\*---------------------------------------------------------------------------*/
extern USHORT DDATA_Free (DDATA);

/*---------------------------------------------------------------------------*\
 * BYTE *DDATA_GetBlock (hSlot)
 * liefert die Adresse, in der die relevanten Daten eines Frames stehen
 * ( siehe auch DDATA_SetBlockOffset() )
\*---------------------------------------------------------------------------*/
extern BYTE *DDATA_GetBlock (DDATA);

/*---------------------------------------------------------------------------*\
 * USHORT DDATA_GetActLength (hSlot, pusFrameLen)
 * return : die Anzahl der vorhandenen Bytes
 * in *pusFrameLen die eigentliche LÑnge des Frames
\*---------------------------------------------------------------------------*/
extern USHORT DDATA_GetActLength (DDATA, USHORT *);

#ifdef __cplusplus
}
#endif

#endif	/* _DDATA_H */
