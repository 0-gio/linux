/*---------------------------------------------------------------------------*\

 * $Id: b2_v42.c 1.32 2002/11/27 11:50:55Z strevisany Exp $

 * $Log: b2_v42.c $
 * Revision 1.32  2002/11/27 11:50:55Z  strevisany
 * ST: Warning entfernt.
 * Revision 1.31  2002/11/20 14:41:35Z  Mplein
 * -MP: 2 Kanal + EFT + V42bis keine Speicherprobleme,
 * kleinerer Mempool
 * Revision 1.30  2001/01/23 10:18:06Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.29  2000/07/13 14:30:57Z  MPommerenke
 * - MaPom: assert->info
 * Revision 1.28  2000/07/10 14:22:35Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.27  2000/02/16 11:01:17Z  HJOrtmann
 * - HJO/NP: Speicher sofort freigeben, falls Open() scheitert
 * Revision 1.26  2000/02/02 14:47:41Z  HJOrtmann
 * - HJO/MP: system includes via '<>'
 * Revision 1.25  1999/07/02 13:42:20  HJOrtmann
 * - HJO: ResetRessources
 * Revision 1.24  1999/06/07 16:34:08  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.23  1998/11/11 16:14:05  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.22  1998/08/17 11:53:03  HJOrtmann
 * - HJO: asserts hinzugef¸gt
 * Revision 1.21  1998/02/11 10:56:53  HJOrtmann
 * - HJO/MP: falsches assert entfernt
 * Revision 1.20  1998/01/16 15:24:58  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.19  1997/12/19 11:41:12  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.18  1997/12/18 15:56:15  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.17  1997/11/26 16:06:24  DFriedel
 * - Diego/HJO: AllocMEMPOOL jetzt mit 18 anstatt 8 Blîcke wg. einer eventuell
 *              vorhandenen X.25 darÅber, die neben Daten-Blîcken noch RR und
 *              Ñhnliche Frames sendet
 * Revision 1.16  1997/11/07 08:49:18  hjortmann
 * - HJO/MP: falls noch nicht alles freigegeben, neu initialisieren
 * Revision 1.15  1997/09/25 13:19:38  hjortmann
 * - HJO/MP: V.42bis Unterst¸tzung f¸r X.25; Fehler in V42bisInterface
 * Revision 1.14  1997/08/05 13:53:10  HJOrtmann
 * - HJO: kein fixed Buffer f¸r V.42bis
 * Revision 1.13  1997/04/02 10:59:24  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.12  1997/03/14 14:48:28  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.11  1997/03/12 21:39:50  HJORTMANN
 * - HJO: V42bis_BlkSize nicht zweimal einflie·en lassen
 * Revision 1.10  1997/03/08 00:56:01  HJORTMANN
 * - HJO: MEMPOOL schon bei SetParams anlegen, da bei Empfang eines UA schon
 *        vor(!) dessen Bearbeitung der XID der nÑchste RX-Irq kommen kann
 * Revision 1.9  1997/01/15 12:48:39  HJORTMANN
 * - HJO/MP: max. 8 outstanding DATA_B3_REQs
 * Revision 1.8  1996/11/01 12:32:25  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.7  1996/10/28 11:27:28  HJORTMANN
 * - HJO/MP: int --> unsigned
 * Revision 1.6  1996/09/27 10:44:20  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.5  1996/09/11 17:20:26  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.4  1996/07/10 11:51:27  HJORTMANN
 * - HJO: V.42bis Decompress mu· kompletten Buffer erhalten
 * Revision 1.3  1996/07/03 15:50:33  DFRIEDEL
 * - Diego: nur fÅr B1
 * Revision 1.2  1996/06/27 08:50:43  HJORTMANN
 * - HJO/MP: Freigabe V.42bis Schnittstelle
 * Revision 1.1  1996/06/21 16:06:17  HJORTMANN
 * Initial revision
 * Revision 1.2  1996/06/20 14:05:15  HJORTMANN
 * - HJO/MP: V.42bis Mechanismen erfolgreich integriert
 * Revision 1.1  1996/06/17 18:17:14  DFRIEDEL
 * Initial revision
 * Revision 1.1  1996/06/17 18:13:48  DFRIEDEL
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#if defined(COMPRESSION)
#include "channel.h"
#include "bconsts.h"
#include "li.h"
#include "mem_sub.h"
#include "b2_v42.h"
#include "b2_rx.h"
#include "v42bis.h"
#include <memory.h>
#include "utils/lower.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define CV42Bis_IFramePool       0
#define CV42Bis_SUFramePool      (CV42Bis_IFramePool + 1)
#define CV42Bis_CountMemoryPools (CV42Bis_SUFramePool + 1)
/*-------------------------------------------------------------------------*\
 * Max 32 Byte zur Ablage fÅr vollstÑndige IRQ-Frames. Ab 32 Byte ist
 * die VollstÑndigkeit nicht gewÑhrleistet.
\*-------------------------------------------------------------------------*/
#define CV42Bis_SUFrameSize      32
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct  {
    LI          Liste;
    unsigned    RealLen;
    unsigned    TotalLen;
    unsigned    Offset;
    USHORT      PoolIndex;
    BOOL        Rx;
    BYTE        Buf[4]; /* Anfang des Daten-Arrays */
} V42TBis_Liste;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct  {
    V42TBis_Liste       *pLi;
    USHORT              Blocksize;
    USHORT              V42bisBlocksize;
    BOOL                Opened;
    void                *MEMPOOL_RX[CV42Bis_CountMemoryPools];
    void                *MEMPOOL_TX[CV42Bis_CountMemoryPools];
    BYTE                *DecompBuf;
} V42TBis_Data;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static V42TBis_Data     *pData;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define OutOfRange(Lo, Value, Hi) ( ((Value) < (Lo)) || ((Value) > (Hi)) )
#define V42Bis_BLOCKSIZE(x) ( 2 * (x) )
#define MEMPOOL_SIZE(blocksize,windowsize,headersize) \
                    ((blocksize)*(windowsize)+(headersize))
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2_V42RxMempool(PoolIndex) \
        pData[ChanId].MEMPOOL_RX[PoolIndex]
#define B2_V42TxMempool(PoolIndex) \
        pData[ChanId].MEMPOOL_TX[PoolIndex]
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B2_V42bisClearMempool(BCHAN ChanId)
{
    USHORT                   PoolIndex;

    for (PoolIndex = 0; PoolIndex < CV42Bis_CountMemoryPools; PoolIndex++)
    {
       if (B2_V42RxMempool(PoolIndex))
       {
          CA_FREE(B2_V42RxMempool(PoolIndex));
       }
       B2_V42RxMempool(PoolIndex) = NULL;
       if (B2_V42TxMempool(PoolIndex))
       {
          CA_FREE(B2_V42TxMempool(PoolIndex));
       }
       B2_V42TxMempool(PoolIndex) = NULL;
    }
    if (pData[ChanId].DecompBuf)
    {
       CA_FREE(pData[ChanId].DecompBuf);
    }
    pData[ChanId].DecompBuf = NULL;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL B2_V42bisGetMempool
       ( BCHAN               ChanId,
         USHORT              PoolIndex,
         int                 Size
       )
{
    B2_V42RxMempool(PoolIndex) = CA_MALLOC(Size);
    B2_V42TxMempool(PoolIndex) = CA_MALLOC(Size);
    if ( (B2_V42RxMempool(PoolIndex) == NULL)
         || (B2_V42TxMempool(PoolIndex) == NULL)
       )
    {
        B2_V42bisClearMempool(ChanId);
        return TRUE;
    }
    memset(B2_V42RxMempool(PoolIndex), 0, Size);
    memset(B2_V42TxMempool(PoolIndex), 0, Size);
    B2_V42RxMempool(PoolIndex) = MEM_SubInit
                                 (B2_V42RxMempool(PoolIndex), Size, TRUE);
    B2_V42TxMempool(PoolIndex) = MEM_SubInit
                                 (B2_V42TxMempool(PoolIndex), Size, TRUE);
    return FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL AllocMempool
       ( BCHAN               ChanId,
         BOOL                B3IsX25
       )
{
    B2_V42bisClearMempool(ChanId);
    if ( B2_V42bisGetMempool
         ( ChanId, CV42Bis_IFramePool,
           MEMPOOL_SIZE(pData[ChanId].V42bisBlocksize, 8, 500)
         )
       )
    {
        B2_V42bisClearMempool(ChanId);
        return TRUE;
    }
    if (B3IsX25)
    {
        if ( B2_V42bisGetMempool
             ( ChanId, CV42Bis_SUFramePool,
               MEMPOOL_SIZE(CV42Bis_SUFrameSize, 10, 500)
             )
           )
        {
            B2_V42bisClearMempool(ChanId);
            return TRUE;
        }
    }
#   if !defined(NDEBUG)
    if (pData[ChanId].pLi)
        CA_PRINTF ("V.42bis: nicht freigegebener Speicher recovered");
#   endif
    pData[ChanId].pLi = NULL;
    pData[ChanId].DecompBuf = CA_MALLOC(pData[ChanId].Blocksize);
    if (pData[ChanId].DecompBuf == NULL)
    {
        B2_V42bisClearMempool(ChanId);
        return TRUE;
    }
    return FALSE;
}

/*---------------------------------------------------------------------------*\
 * Vorher wurden alle V42bis-KanÑle mit B2_V42bisClose() geschlossen !!
\*---------------------------------------------------------------------------*/
void B2_V42bisInit(void)
{
    int     len;

    len = sizeof(V42TBis_Data) * B_MAXCHANNEL;
    pData = CA_MALLOC(len);
    assert (pData != NULL);
    memset (pData, 0, len);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void B2_V42bisResetAllRessourcen(void)
{
    if (pData != NULL)
    {
        CA_FREE(pData);
        pData = NULL;
    }
}
#endif /* defined(C_PASSIV) */
/*-------------------------------------------------------------------------*\
 * Test/Set Parameter
\*-------------------------------------------------------------------------*/
BOOL B2_V42bisSetParams
       ( BCHAN               ChanId,
         int                 Blocksize,
         unsigned            *Direction,
         unsigned            *ParameterP1,
         unsigned            *ParameterP2
       )
{
    if ( (*Direction > 0x02) || OutOfRange(6, *ParameterP2, 250)
             || (*ParameterP1 > 2048)
       )
    {
        return TRUE;
    }
    if (ChanId != UNDEF_BCHAN)
    {
        /* ZusÑtzlich X.25 Header mit MindestlÑnge berÅcksichtigen. */
        if (Blocksize < 128)
        {
            Blocksize = 128;
        }
        Blocksize += 4;
        assert (!pData[ChanId].Opened);
        pData[ChanId].Blocksize = Blocksize;
        pData[ChanId].V42bisBlocksize = V42Bis_BLOCKSIZE(Blocksize);
    }
    return V42bis_SetParams( ChanId, (int *) Direction, (int *) ParameterP1,
                             (int *) ParameterP2
                           );
}

/*-------------------------------------------------------------------------*\
 * FALSE: Success
 * TRUE:  not acceptable
\*-------------------------------------------------------------------------*/
BOOL B2_V42bisOpen
       ( BCHAN               ChanId,
         int                 *Direction,
         int                 *ParameterP1,
         int                 *ParameterP2,
         int                 Mode,
         BOOL                B3IsX25
       )
{
    BOOL                     error;

    assert(ChM_IsBChan(ChanId));

    if (Mode != 2)
    {
        if (AllocMempool(ChanId, B3IsX25))
        {
            return TRUE;
        }
    }
    assert (B2_V42RxMempool(CV42Bis_IFramePool) != NULL);
    assert (B2_V42TxMempool(CV42Bis_IFramePool) != NULL);
    error = V42bis_Open(ChanId, Direction, ParameterP1, ParameterP2, Mode);
    if (error)
    {
        if (Mode != 2) B2_V42bisClearMempool(ChanId);
    }
    pData[ChanId].Opened = ! error;
    return error;
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
void B2_V42bisClose(BCHAN ChanId)
{
    BOOL Opened;


    assert(ChM_IsBChan(ChanId));
    Opened = pData[ChanId].Opened;
    pData[ChanId].Opened = FALSE;
    B2_V42bisClearMempool(ChanId);
    if (Opened)
       V42bis_Close(ChanId);
    /* Sollte alles freigegeben sein */
    info(pData[ChanId].pLi == NULL);
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
V42TBis_Handle B2_V42bisTxCompression
       ( BCHAN               ChanId,
         E1_TXBUFF           *IrqTxInfo
       )
{
    V42TBis_Liste   *pLi;
    V42TBis_Liste   *pLiShort;
    int             i;

    assert(ChM_IsBChan(ChanId));
    assert (pData[ChanId].Opened);
    assert (B2_V42TxMempool(CV42Bis_IFramePool) != NULL);
    pLi = MEM_SubAlloc
          ( B2_V42TxMempool(CV42Bis_IFramePool),
            sizeof(V42TBis_Liste) + pData[ChanId].V42bisBlocksize
          );
    if (! pLi)
    {
        assert (pLi != NULL);
        return UNDEF_B3DATA;
    }
    memset (pLi, 0, sizeof(V42TBis_Liste)+pData[ChanId].V42bisBlocksize);
    /*----- Compression -----*/
    for (i = 0; i < (E1_MAX_BUFF - 1); i++)
    {
        if (IrqTxInfo[i].Bufferlen)
        {
            assert (IrqTxInfo[i].pBuffer != NULL);

            pLi->RealLen += V42bis_Compress
                            ( ChanId, IrqTxInfo[i].pBuffer,
                              IrqTxInfo[i].Bufferlen, &pLi->Buf[pLi->RealLen],
                              pData[ChanId].V42bisBlocksize - pLi->RealLen
                            );
        }

    }
    /*----- Compression finished -----*/
    i = V42bis_Compress( ChanId, NULL, 0, &pLi->Buf[pLi->RealLen],
                         pData[ChanId].V42bisBlocksize - pLi->RealLen
                       );
    if (i == -1)
    {
        /*----- !!!FATAL!!! -----*/
        assert(FALSE);
        MEM_SubFree (B2_V42TxMempool(CV42Bis_IFramePool), pLi);
        return UNDEF_B3DATA;
    }
    pLi->RealLen += i;
    pLi->PoolIndex = CV42Bis_IFramePool;
    /* Platzverschwendung bei Frames bis zu 31 Byte korrigieren */
    if ( (pLi->RealLen < CV42Bis_SUFrameSize)
         && (B2_V42TxMempool(CV42Bis_SUFramePool) != NULL)
       )
    {
        /* Keine Fragementierung. Konstante Grî·e */
        pLiShort = MEM_SubAlloc
                   ( B2_V42TxMempool(CV42Bis_SUFramePool),
                     sizeof(V42TBis_Liste) + CV42Bis_SUFrameSize
                   );
        /* Gab es Buffer zum umkopieren ? */
        if (pLiShort != NULL)
        {
            memset(pLiShort, 0, sizeof(V42TBis_Liste));
            memcpy(pLiShort->Buf, pLi->Buf, pLi->RealLen);
            pLiShort->RealLen = pLi->RealLen;
            pLiShort->PoolIndex = CV42Bis_SUFramePool;
            /* Freigabe des gro·en Buffers */
            MEM_SubFree(B2_V42TxMempool(CV42Bis_IFramePool), pLi);
            pLi = pLiShort;
        }
    }
    LI_Append (&pData[ChanId].pLi, pLi);
    return (V42TBis_Handle) pLi;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int B2_V42bisRxDecompress
       ( BCHAN               ChanId,
         V42TBis_Handle      B2_V42bisHandle,
         BYTE                **pBuffer
       )
{
    V42TBis_Liste   *pLi;

    assert (ChM_IsBChan(ChanId));
    assert (pData[ChanId].Opened);
    assert (pData[ChanId].DecompBuf);
    *pBuffer = pData[ChanId].DecompBuf;
    pLi = (V42TBis_Liste *) B2_V42bisHandle;
    return V42bis_Decompress
           ( ChanId, pLi->Buf, pLi->RealLen, pData[ChanId].DecompBuf,
             pData[ChanId].Blocksize
           );

}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
void B2_V42bisTxFree
       ( BCHAN               ChanId,
         V42TBis_Handle      B2_V42bisHandle
       )
{
    V42TBis_Liste   *pLi;

    assert(ChM_IsBChan(ChanId));
    assert (B2_V42TxMempool(CV42Bis_IFramePool) != NULL);
    if (pData[ChanId].Opened)
    {
        pLi = (V42TBis_Liste *) B2_V42bisHandle;
        LI_Remove (&pData[ChanId].pLi, pLi);
        MEM_SubFree (B2_V42TxMempool(pLi->PoolIndex), pLi);
    }
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
void B2_V42bisRxFree
       ( BCHAN               ChanId,
         V42TBis_Handle      B2_V42bisHandle
       )
{
    V42TBis_Liste   *pLi;

    assert(ChM_IsBChan(ChanId));
    assert (pData[ChanId].Opened);
    assert (B2_V42RxMempool(CV42Bis_IFramePool) != NULL);
    pLi = (V42TBis_Liste *) B2_V42bisHandle;
    LI_Remove (&pData[ChanId].pLi, pLi);
    MEM_SubFree(B2_V42RxMempool(pLi->PoolIndex), pLi);
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
void B2_V42bisTxIrqHandler
       ( BCHAN               ChanId,
         V42TBis_Handle      B2_V42bisHandle,
         E1_TXBUFF           *IrqTxInfo
       )
{
    V42TBis_Liste   *pLi;

#   if defined(NDEBUG)
    NOT_USED(ChanId);
#   else /* defined(NDEBUG) */
    assert(ChM_IsBChan(ChanId));
#   endif /* defined(NDEBUG) */
    pLi = (V42TBis_Liste *) B2_V42bisHandle;
    IrqTxInfo->Bufferlen = pLi->RealLen;
    IrqTxInfo->pBuffer = pLi->Buf;
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
V42TBis_Handle B2_V42bisRxIrqHandler
       ( BCHAN               ChanId,
         BYTE                *IncomingBuffer,
         USHORT              Count,
         BOOL                *HeaderStoredInLayer3,
         struct _E1_RX_INFO  *IrqRxInfo
       )
{
    V42TBis_Liste   *pLi;
    USHORT          BufferSize = 0;
    USHORT          PoolIndex = 0;

    assert(ChM_IsBChan(ChanId));
    assert(B2_V42RxMempool(CV42Bis_IFramePool) != NULL);

    *HeaderStoredInLayer3 = TRUE;

    pLi = NULL;
    /* Nur 100% vollstÑndig empfangene Frames (< CV42Bis_SUFrameSize Byte) */
    /* kînnen in den schmalen Buffer rein. */
    if ( (Count < CV42Bis_SUFrameSize)
         && (B2_V42RxMempool(CV42Bis_SUFramePool) != NULL)
       )
    {
        /* Keine Fragementierung. Konstante Grî·e */
        BufferSize = CV42Bis_SUFrameSize;
        pLi = MEM_SubAlloc
              ( B2_V42RxMempool(CV42Bis_SUFramePool),
                sizeof(V42TBis_Liste) + BufferSize
              );
        PoolIndex = CV42Bis_SUFramePool;
    }
    /* Mehr als 31 Byte oder kein Memory im schmalen Buffer ? */
    if (pLi == NULL)
    {
        BufferSize = pData[ChanId].V42bisBlocksize;
        pLi = MEM_SubAlloc
              ( B2_V42RxMempool(CV42Bis_IFramePool),
                sizeof(V42TBis_Liste) + BufferSize
              );
        PoolIndex = CV42Bis_IFramePool;
    }
    if (! pLi)
    {
        assert (pLi != NULL);
        return UNDEF_B3DATA;
    }
    memset (pLi, 0, sizeof(V42TBis_Liste) + BufferSize);
    pLi->PoolIndex = PoolIndex;
    pLi->Rx = 1;
    IrqRxInfo->RealRxLength = &pLi->RealLen;
    IrqRxInfo->TotalRxLength = &pLi->TotalLen;
    pLi->TotalLen = Count;
    if (Count > BufferSize)
    {
        Count = BufferSize;
    }
    _fmemcpy (pLi->Buf, IncomingBuffer, Count);
    IrqRxInfo->RestByteLimitRx = BufferSize - Count;
    IrqRxInfo->NextRxAddress = pLi->Buf + Count;
    pLi->RealLen = Count;
    LI_Append (&pData[ChanId].pLi, pLi);
    return (V42TBis_Handle) pLi;
}

#else  /* defined(COMPRESSION) */
extern int B2V42bis_NurFuerDenCompiler;
int B2V42bis_NurFuerDenCompiler = 1;
#endif /* defined(COMPRESSION) */
