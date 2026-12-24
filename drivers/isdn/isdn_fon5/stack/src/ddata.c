/*---------------------------------------------------------------------------*\

 * $Id: ddata.c 1.4 1997/02/25 14:15:46Z HJORTMANN Rel $

 * $Log: ddata.c $
 * Revision 1.4  1997/02/25 14:15:46Z  HJORTMANN
 * - HJO: DDATA_TxAlloc falsche LÑngenÅberprÅfung !
 * Revision 1.3  1996/09/09 15:09:19  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.2  1996/09/09 10:48:39  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.1  1996/03/08 16:21:49  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*--- #include <memory.h> ---*/
#include "basetype.h"

#include "ddata.h"
#include "critical.h"
#include "dconsts.h"
#include "debug.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define DDATA_SLOTSIZE		264	/* incl adress-bytes + prot-header */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef ONE_BYTE_ADRESS_D
# define DDATA_RxHEADERLEN	2
# define DDATA_TxHEADERLEN	3
#else
# define DDATA_RxHEADERLEN	3	/* two adress bytes and one control field */
# define DDATA_TxHEADERLEN	4	/* two adress bytes and max. two control fields */
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct {
    BYTE	abData[DDATA_SLOTSIZE];
    BOOL	fInUse;
    USHORT	usFill;
    USHORT	usFrameLen;
}
_DDATA;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static _DDATA	SLOTS[DDATA_MAXSLOTS];
static USHORT	SLOTSIZE;
static USHORT	MAXSLOTS;
/*---------------------------------------------------------------------------*\
 * void DDATA_Init (void)
\*---------------------------------------------------------------------------*/
void DDATA_Init (void) {
    USHORT	i;

    SLOTSIZE = DDATA_SLOTSIZE;
    MAXSLOTS = DDATA_MAXSLOTS;

    for (i = 0; i < MAXSLOTS; i++)
     	SLOTS[i].fInUse = FALSE;
}

/*---------------------------------------------------------------------------*\
 * DDATA_RxAlloc ()
 *	Alloziiert einen freien Slot
 *	return : (DDATA) NULL fÅr Fehler
\*---------------------------------------------------------------------------*/
DDATA DDATA_RxAlloc (BYTE *pbBuf, USHORT usLen, E1_RX_INFO *RxInfo) {
    USHORT	i;

    RxInfo->RestByteLimitRx =  0;
    RxInfo->NextRxAddress = NULL;
    RxInfo->RealRxLength = NULL;
    RxInfo->TotalRxLength = NULL;
    for (i = 1; i < MAXSLOTS; i++) {
        if (!SLOTS[i].fInUse) {
            SLOTS[i].fInUse = TRUE;
            /*----- und nun Daten kopieren ... -----*/
            SLOTS[i].usFrameLen = usLen;
            if (usLen > DDATA_SLOTSIZE)
            usLen = DDATA_SLOTSIZE;
            SLOTS[i].usFill = (USHORT) usLen;
            if (usLen)
                memcpy (SLOTS[i].abData, pbBuf, usLen);
            if (RxInfo) {
                RxInfo->RestByteLimitRx =  DDATA_SLOTSIZE - usLen;
                RxInfo->NextRxAddress = SLOTS[i].abData + usLen;
                RxInfo->RealRxLength = &SLOTS[i].usFill;
                RxInfo->TotalRxLength = &SLOTS[i].usFrameLen;
            }
            return (DDATA)i;
        }
    }
    /*----- CA_PRINTF("DDATA_RxAlloc: no free Slot!\n"); -----*/
    return 0;
}

/*---------------------------------------------------------------------------*\
 * USHORT DDATA_Free (hData)
 * gibt den mit hData spezifizierten Slot frei.
 * return : 0: kein Fehler, 1: Slot war nicht belegt, 2: falscher Parameter
\*---------------------------------------------------------------------------*/
USHORT DDATA_Free (DDATA hSlot) {
    if (! hSlot) return 2;
    if (!SLOTS[hSlot].fInUse) return 1;
    SLOTS[hSlot].fInUse = FALSE;
    return 0;
}

/*---------------------------------------------------------------------------*\
 * BYTE *DDATA_GetBlock (hSlot)
 * liefert die Adresse, in der die relevanten Daten eines Frames stehen
 * ( siehe auch DDATA_SetBlockOffset() )
\*---------------------------------------------------------------------------*/
BYTE *DDATA_GetBlock (DDATA hSlot) {
    if (! hSlot) return NULL;
    return SLOTS[hSlot].abData;
}

/*---------------------------------------------------------------------------*\
 * DDATA_TxAlloc ()
 *	Alloziiert einen freien Slot
 *	return : (DDATA) NULL fÅr Fehler
\*---------------------------------------------------------------------------*/
DDATA DDATA_TxAlloc(BYTE *pbBuf, USHORT usLen) {
    USHORT	i;
    EnterCritical();
    for (i = 1; i < MAXSLOTS; i++) {
        if (!SLOTS[i].fInUse) {
	    SLOTS[i].fInUse = TRUE;
            LeaveCritical();
            SLOTS[i].usFrameLen = usLen;
	    if (usLen > SLOTSIZE) usLen = SLOTSIZE;
            memcpy (SLOTS[i].abData, pbBuf, usLen);
            SLOTS[i].usFill = usLen;
            return (DDATA)i;
        }
    }
    LeaveCritical();
#   if !defined(NDEBUG)
    CA_PRINTF("DDATA_TxAlloc: no free Slot!\n");
#   endif
    return 0;
}

/*---------------------------------------------------------------------------*\
 * USHORT DDATA_GetActLength (hSlot, pusFrameLen)
 * return : die Anzahl der vorhandenen Bytes
 * in *pusFrameLen die eigentliche LÑnge des Frames
\*---------------------------------------------------------------------------*/
USHORT DDATA_GetActLength (DDATA hSlot, USHORT *pusFrameLen) {
    if ( ! hSlot) {
	*pusFrameLen = 0;
	return 0;
    }

    *pusFrameLen = SLOTS[hSlot].usFrameLen;
    return SLOTS[hSlot].usFill;
}
