/*---------------------------------------------------------------------------*\

 * $Id: bdata.c 1.23 2004/10/15 08:46:31Z JGlagau Exp $

 * $Log: bdata.c $
 * Revision 1.23  2004/10/15 08:46:31Z  JGlagau
 * -MP/JG: 64-Bit-Umgebung
 * Revision 1.22  2004/08/06 10:22:06Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.21  2004/06/02 07:55:26Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.20  2001/08/30 15:58:02Z  Strevisany
 * - ST: Anpassung an ARM/Aladin3
 * Revision 1.19  2000/07/10 14:22:39Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.18  1999/10/22 14:12:09Z  HJOrtmann
 * - HJO/DF: bei ca. 512 byte pro Kanal: einfach fest anlegen.
 * Revision 1.17  1999/10/22 10:40:49Z  HJOrtmann
 * - HJO: Freigabe Ressourcen
 * Revision 1.16  1999/06/04 10:21:04Z  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.15  1999/03/02 13:02:03  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.14  1998/11/11 16:14:06  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.13  1998/02/05 14:28:05  DFriedel
 * - Diego: string.h auch fÅr !transputer dazu
 * Revision 1.12  1998/01/22 15:09:23  HJOrtmann
 * - HJO: #include string.h f¸r _transputer
 * Revision 1.11  1998/01/16 15:25:21  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.10  1997/12/19 11:41:13  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.9  1997/01/30 14:59:51  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.8  1996/10/04 10:57:00  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.7  1996/09/11 17:20:26  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.6  1996/09/09 15:09:06  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.5  1996/09/09 10:48:34  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.4  1996/09/05 17:54:16  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.3  1996/09/05 16:41:31  HJORTMANN
 * - HJO: öberflÅssige include-Files (CAPI) raus
 * Revision 1.2  1996/09/05 16:17:17  HJORTMANN
 * - HJO/JOSH: BDATA dem B-Kanal zugeschlagen, CA_* nach CAPI
 * Revision 1.1  1996/03/08 16:21:35  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "bchannel.h"
#include "bconsts.h"
#include "bdata.h"
#include "critical.h"
#include "d3_data.h"
#include "b3_data.h"
#include "b3_mgt.h"

#include "utils/lower.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct {
    PBYTE       abData;
    int32       B3Handle;
    USHORT      usFill;
    USHORT      usFrameLen;
    BOOL        fInUse;
    BCHAN       BChan;
    USHORT      Flags;
} APPLBUF;

typedef struct {
    APPLBUF     	Blks[8+1];
    PBYTE               BlkData[8];
    USHORT              BlkFree;        /*----- Anzahl der im Moment freien Bloecke -----*/
    USHORT              BlkSize;        /*----- Blockgroesse der Applikation -----*/
    USHORT              BlkAnz;         /*----- Anzahl der Bloecke der Applikation -----*/
} BDATA_RX;

#define SLOTSIZE(n)     SLOTS[n].BlkSize

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct {
    PBYTE       pbData;
    USHORT      usLen;
    USHORT      Number;
    BOOL        fInUse;
    BCHAN       BChan;
    USHORT      MsgNr;
    USHORT      Flags;
} APPLBUF_TX;

typedef struct {
    APPLBUF_TX  	Blks[8+1];
    USHORT              BlkSize;        /*----- Blockgroesse der Applikation -----*/
} BDATA_TX;

#define SLOTSIZE_TX(n)  SLOTS_TX[n].BlkSize

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BDATA_RX         SLOTS[B3_MAX_NCCI];
static BDATA_TX         SLOTS_TX[B3_MAX_NCCI];

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
void BDATA_Init(void) {
    memset(&SLOTS, 0, sizeof(SLOTS));
    memset(&SLOTS_TX, 0, sizeof(SLOTS_TX));
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void BDATA_InitResetAllRessourcen(void)
{
    BDATA_Init();
}
#endif /* defined(C_PASSIV) */

/*---------------------------------------------------------------------------*\
 * BOOL BDATA_InitNCCI ()
 *      initialisieren der Daten pro NCCI bei Anlegen eines neuen NCCI
\*---------------------------------------------------------------------------*/
BOOL BDATA_InitNCCI (NCCI ncci,
                     USHORT ApplBlkSize,
                     USHORT ApplWindowSize,
                     PBYTE pB3RxApplDataArray[8]
) {

    int i;

    assert (ApplWindowSize <= 8);

    memset (SLOTS[ncci].Blks, 0, sizeof (SLOTS[ncci].Blks) );
    memset (SLOTS_TX[ncci].Blks, 0, sizeof (SLOTS_TX[ncci].Blks) );

    for (i = 8; i > (int)ApplWindowSize; i--)
	SLOTS[ncci].Blks[i].fInUse = TRUE;

    for (i = 0; i < 8; i++)
      SLOTS[ncci].BlkData[i] = pB3RxApplDataArray[i];

    SLOTS[ncci].BlkFree = ApplWindowSize;
    SLOTS[ncci].BlkAnz = ApplWindowSize;
    SLOTS[ncci].BlkSize = ApplBlkSize;
    SLOTS_TX[ncci].BlkSize = ApplBlkSize;

    return TRUE;
}

/*----------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BDATA_GetDataB3IndParams (BDATA  hSlot,
                             int32    B3Handle,
                             PBYTE  *pData,
                             USHORT *pDataLength,
                             USHORT *pDataHandle,
                             USHORT *pFlags
) {
    NCCI ncci;
    APPLBUF *pSlot;
    USHORT  Index;

    assert (hSlot != 0);
    if ( ! hSlot) {
        *pDataLength = 0;
        return;
    }

    ncci = BDATA_GetNCCI(hSlot);
    Index = BDATA_GetIndex(hSlot);
    pSlot = & SLOTS[ncci].Blks[Index];
    pSlot->B3Handle = B3Handle;

    *pDataHandle = Index - 1;
    *pData = pSlot->abData;
    *pDataLength = pSlot->usFill;
    *pFlags = pSlot->Flags;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
int32 BDATA_GetB3Handle(BDATA hSlot)
{
    NCCI ncci;
    USHORT  Index;

    assert (hSlot != 0);
    if ( ! hSlot)
    {
        return UNDEF_B3DATA;
    }
    ncci = BDATA_GetNCCI(hSlot);
    Index = BDATA_GetIndex(hSlot);
    return SLOTS[ncci].Blks[Index].B3Handle;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int BDATA_Free (NCCI ncci, USHORT number) {
    USHORT  iSlot;
    BDATA   hSlot;

    hSlot = BDATA_GetHandle_Rx(ncci, number + 1);
    if ( ! hSlot) return 2;

    ncci  = BDATA_GetNCCI(hSlot);
    iSlot = BDATA_GetIndex(hSlot);

    if (!SLOTS[ncci].Blks[iSlot].fInUse) return 1;

    EnterCritical();
    SLOTS[ncci].Blks[iSlot].fInUse = FALSE;
    SLOTS[ncci].BlkFree++;
    LeaveCritical();

    return 0;
}

/*---------------------------------------------------------------------------*\
 * wird (NUR) vom Daten-Interrupt-Handler aufgerufen !!!
\*---------------------------------------------------------------------------*/
BDATA BDATA_Alloc(NCCI ncci, BYTE *pbBuf, USHORT usLen, E1_RX_INFO *RxInfo) {
    APPLBUF    *pSlot;
    USHORT     i;

    RxInfo->RestByteLimitRx =  0;
    RxInfo->NextRxAddress = NULL;
    RxInfo->RealRxLength = NULL;
    RxInfo->TotalRxLength = NULL;
    for ( i = 1, pSlot = &SLOTS[ncci].Blks[1]; i <= SLOTS[ncci].BlkAnz;
           i++, pSlot++)
    {
        if (!pSlot->fInUse) {
            pSlot->fInUse = TRUE;
            SLOTS[ncci].BlkFree--;
            pSlot->BChan = B3_NCCI_BChan(ncci);
            pSlot->Flags = 0;

            /*----- und nun Daten kopieren ... -----*/
            pSlot->usFrameLen = usLen;
            if (usLen > SLOTSIZE(ncci)) usLen = SLOTSIZE(ncci);
            pSlot->usFill = usLen;
            pSlot->abData = SLOTS[ncci].BlkData[i-1];
            if (usLen) _fmemcpy (pSlot->abData, pbBuf, usLen);

            if (RxInfo) {
                RxInfo->RestByteLimitRx =  SLOTSIZE(ncci) - usLen;
                RxInfo->NextRxAddress = pSlot->abData + usLen;
                RxInfo->RealRxLength = &pSlot->usFill;
                RxInfo->TotalRxLength = &pSlot->usFrameLen;
            }
            return BDATA_GetHandle_Rx(ncci, i);
        }
    }
    return UNDEF_BDATA;
}


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void BDATA_EnqueueFromBuffer(BDATA hSlot, char *pbBuf, USHORT usLen) {
    APPLBUF    *pSlot;
    NCCI        ncci;
    USHORT      i;

    if ( ! hSlot) return;
    ncci = BDATA_GetNCCI(hSlot);
    i = BDATA_GetIndex(hSlot);

    pSlot = & SLOTS[ncci].Blks[i];
    assert (pSlot->fInUse != FALSE);

    /*----- und nun Daten kopieren ... -----*/
    pSlot->usFrameLen += usLen;
    if ( (usLen+pSlot->usFill) > SLOTSIZE(ncci)) usLen = SLOTSIZE(ncci)-pSlot->usFill;
    _fmemcpy (&pSlot->abData[pSlot->usFill], pbBuf, usLen);
    pSlot->usFill += usLen;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USHORT BDATA_SetFlags (BDATA hSlot, USHORT Flags) {
    NCCI        ncci;
    USHORT      i;

    if ( ! hSlot) return 0;
    ncci = BDATA_GetNCCI(hSlot);
    i = BDATA_GetIndex(hSlot);
    SLOTS[ncci].Blks[i].Flags |= Flags;
    return 1;
}

/*---------------------------------------------------------------------------*\
 * USHORT BDATA_GetActLength (hSlot, pusActLen)
 * return : die Anzahl der vorhandenen Bytes
 * in *pusActLen die eigentliche LÑnge des Frames
 * (also ev.:   *pusActLen > retunwert)
\*---------------------------------------------------------------------------*/
USHORT BDATA_GetActLength (BDATA hSlot, USHORT *pusActLen) {
    APPLBUF     *pSlot;
    NCCI        ncci;
    USHORT      i;

    if (!hSlot) {
        *pusActLen = 0;
        return 0;
    }
    ncci = BDATA_GetNCCI(hSlot);
    i = BDATA_GetIndex(hSlot);
    pSlot = & SLOTS[ncci].Blks[i];
    *pusActLen = pSlot->usFrameLen;
    return pSlot->usFill;
}
/*---------------------------------------------------------------------------*\
 * Ab hier die Funktionen zum SENDEN(!) von Daten (aus der Applikation)
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * BDATA_AllocTx ()
 *      Alloziiert einen freien Slot
 *      return : (BDATA) NULL fÅr Fehler
\*---------------------------------------------------------------------------*/
BDATA BDATA_AllocTx(NCCI ncci, PBYTE pbBuffer, USHORT usLen, USHORT Number, USHORT Flags, USHORT MsgNr) {
    register APPLBUF_TX            *pSlot;
    register USHORT i;

	assert (pbBuffer != 0);

    pSlot = &SLOTS_TX[ncci].Blks[1];
    for (i = 1; i <= 8; i++, pSlot++) {
        if (!pSlot->fInUse) {
            pSlot->fInUse = TRUE;
            pSlot->pbData = pbBuffer;
            pSlot->usLen = usLen;
            pSlot->Number = Number;
            pSlot->BChan = B3_NCCI_BChan(ncci);
            pSlot->MsgNr = MsgNr;
            pSlot->Flags = Flags;

            return BDATA_GetHandle_Tx(ncci, i);
        }
    }
    return UNDEF_BDATA;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
USHORT BDATA_GetFlagsTx (BDATA hSlot) {
    NCCI        ncci;
    USHORT      i;
    if (! hSlot) return 0;

    ncci = BDATA_GetNCCI(hSlot);
    i = BDATA_GetIndex(hSlot);
    return SLOTS_TX[ncci].Blks[i].Flags;
}

/*---------------------------------------------------------------------------*\
 * BYTE *BDATA_GetBlockTx (hSlot) vom Tx-IRQ-Handler aufgerufen
 * liefert die Adresse, in der die relevanten Daten eines Frames stehen
 * !!! der Datenbereich ist READ-ONLY !!!
\*---------------------------------------------------------------------------*/
BYTE _far *BDATA_GetBlockTx (BDATA hSlot, USHORT *pusLen) {
    APPLBUF_TX         *pSlot;
    NCCI                ncci;
    USHORT              i;

    *pusLen = 0;
    if (! hSlot) return NULL;
    ncci = BDATA_GetNCCI(hSlot);
    i = BDATA_GetIndex(hSlot);
    pSlot = & SLOTS_TX[ncci].Blks[i];
    if (!pSlot->fInUse) {
        return NULL;
    }
    *pusLen = pSlot->usLen;
    return pSlot->pbData;
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BDATA_GetDataB3ConfParams(BDATA hSlot,
                          PBYTE  *pData,
                          USHORT *pMessagenumber,
                          USHORT *pDataHandle
) {
    NCCI        ncci;
    USHORT      iSlot;
    APPLBUF_TX  *pSlot;

    assert (hSlot != 0);
    if (!hSlot) return;

    ncci                = BDATA_GetNCCI(hSlot);
    iSlot               = BDATA_GetIndex(hSlot);
    pSlot               = & SLOTS_TX[ncci].Blks[iSlot];

    assert (pSlot->fInUse);
    if (!pSlot->fInUse) return;

    *pMessagenumber = pSlot->MsgNr;
    *pDataHandle = pSlot->Number;
    *pData = pSlot->pbData;

    return;
}

/*---------------------------------------------------------------------------*\
 * USHORT BDATA_FreeTx (hData)
 * gibt den mit hData spezifizierten Slot frei.
 * return : 0: kein Fehler, 1: Slot war nicht belegt, 2: falscher Parameter
\*---------------------------------------------------------------------------*/
int BDATA_FreeTx (BDATA hSlot) {
    NCCI        ncci;
    USHORT      iSlot;
    APPLBUF_TX  *pSlot;

    assert (hSlot != 0);
    if ( ! hSlot) return 2;
    ncci                = BDATA_GetNCCI(hSlot);
    iSlot               = BDATA_GetIndex(hSlot);
    pSlot               = & SLOTS_TX[ncci].Blks[iSlot];

    assert (pSlot->fInUse);
    if (!pSlot->fInUse) return 1;

    EnterCritical();
    pSlot->fInUse = FALSE;
    LeaveCritical();

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int BDATA_FreeHandle (BDATA Param) {
    if (!Param) return 2;
    assert (BDATA_IsTxHandle(Param) == FALSE);
    /*----- DATA_B3_CONF vergessen ?! -----*/
    if (BDATA_IsTxHandle(Param)) {
        return BDATA_FreeTx (Param);
    } else {
        NCCI    n = BDATA_GetNCCI(Param);
        USHORT  i = BDATA_GetIndex(Param) - 1;

        return BDATA_Free (n, i);
    }
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

