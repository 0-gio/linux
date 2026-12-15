/*---------------------------------------------------------------------------*\

 * $Id: bdata.h 1.13 2004/10/15 08:46:13Z JGlagau Exp $

 * $Log: bdata.h $
 * Revision 1.13  2004/10/15 08:46:13Z  JGlagau
 * -MP/JG: 64-Bit-Umgebung
 * Revision 1.12  2004/06/02 07:55:26Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.11  1999/06/11 09:21:05Z  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.10  1998/11/11 16:14:06  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.9  1998/01/16 15:25:22  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.8  1997/03/14 14:48:33  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.7  1996/10/25 13:14:53  HJORTMANN
 * - HJO: NIE MEHR EINCHECKEN OHNE SYTAXCHECK !!! :-(((
 * Revision 1.6  1996/10/25 13:01:06  HJORTMANN
 * - HJO/JOSH: capi20 fr T1 includen
 * Revision 1.5  1996/10/25 12:50:02  HJORTMANN
 * - HJO/JOSH: fr T1_T zus„tzliche Parameterbergabe
 * Revision 1.4  1996/09/09 10:48:34  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.3  1996/09/05 17:53:32  HJORTMANN
 * capi20.h unn”tig
 * Revision 1.2  1996/09/05 16:17:18  HJORTMANN
 * - HJO/JOSH: BDATA dem B-Kanal zugeschlagen, CA_* nach CAPI
 * Revision 1.1  1996/03/08 16:21:36  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _BDATA_H
#define _BDATA_H

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))

#if defined(T1_T)
# include "capi20.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#include "e1.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define BDATA_GetHandle_Rx(ncci,Index)          MAKEUSHORT(Index, ncci )
#define BDATA_GetHandle_Tx(ncci,Index)          MAKEUSHORT(Index, (ncci) | 0x80)
#define BDATA_GetNCCI(hSlot)                    ( (NCCI) (HIBYTE(hSlot) & ~0x80) )
#define BDATA_IsTxHandle(hSlot)                 ( HIBYTE(hSlot) & 0x80 )
#define BDATA_GetIndex(hSlot)                   ( LOBYTE(hSlot) )
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
extern void BDATA_Init(void);
#if defined(C_PASSIV)
extern void BDATA_InitResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
/*---------------------------------------------------------------------------*\
 * Initialisieren fr einen NCCI
\*---------------------------------------------------------------------------*/
BOOL BDATA_InitNCCI (NCCI ncci,
                     USHORT ApplBlkSize,
                     USHORT ApplWindowSize,
                     PBYTE pB3RxApplDataArray[8]
);

/*---------------------------------------------------------------------------*\
 * BDATA_Alloc (usChannel, pbBuf, usLen)
 *      Alloziiert einen freien Slot und kopiert usLen Zeichen aus pbBuf
 *      Einschr„nkung : max. 255 Kan„le a 254 Slots
 *      return : (BDATA) NULL fr Fehler
\*---------------------------------------------------------------------------*/
extern BDATA BDATA_Alloc (NCCI, BYTE *, USHORT, E1_RX_INFO *RxInfo);
extern void  BDATA_EnqueueFromBuffer(BDATA hSlot, char *pbBuf, USHORT usLen);
extern USHORT BDATA_SetFlags (BDATA hSlot, USHORT Flags);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern int BDATA_FreeHandle (BDATA hBData);
extern int BDATA_Free (NCCI ncci, USHORT number);


/*---------------------------------------------------------------------------*\
 * USHORT BDATA_GetActLength (hSlot, pusActLen)
 * return : die Anzahl der vorhandenen Bytes
 * in *pusActLen die eigentliche L„nge des Frames
 * (also ev.:   *pusActLen > retunwert)
\*---------------------------------------------------------------------------*/
extern USHORT BDATA_GetActLength (BDATA, USHORT *);
/*---------------------------------------------------------------------------*\
    Die Funktion liefert die Anzahl der freien Slots.
\*---------------------------------------------------------------------------*/
extern USHORT BDATA_AvailDataSlots(NCCI ncci);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void BDATA_GetDataB3IndParams (BDATA  hSlot,
                                    int32    B3Handle,
#if defined(T1_T)
                                    _cword  ApplId,
                                    _cdword ncci,
#endif
                                    PBYTE  *pData,
                                    USHORT *pDataLength,
                                    USHORT *pDataHandle,
                                    USHORT *pFlags
);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void BDATA_GetDataB3ConfParams(BDATA hSlot,
                          PBYTE  *pData,
                          USHORT *pMessagenumber,
                          USHORT *pDataHandle
);

extern BDATA    BDATA_AllocTx(NCCI ncci, PBYTE pbBuffer, USHORT usLen, USHORT Number, USHORT Flags, USHORT MsgNr);
extern USHORT   BDATA_GetFlagsTx (BDATA hSlot);
extern int      BDATA_FreeTx (BDATA hSlot);
extern PBYTE    BDATA_GetBlockTx (BDATA hSlot, USHORT *usLen);
extern USHORT   BDATA_AvailSlotsTx(void);
extern int32 BDATA_GetB3Handle(BDATA hSlot);

#ifdef __cplusplus
}
#endif

#endif
#endif
