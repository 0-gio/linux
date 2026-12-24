/*---------------------------------------------------------------------------*\

 * $Id: trace.c 1.21 2005/04/25 07:16:14Z strevisany Exp $

 * $Log: trace.c $
 * Revision 1.21  2005/04/25 07:16:14Z  strevisany
 * Revision 1.20  2005/02/22 12:36:26Z  MPlein
 * -MP: Traces via printk. Alternative zu D2/D3-Traces
 * Revision 1.19  2005/02/17 12:39:27Z  MPlein
 * -MP: __OUTPUT nach Queues.C verschoben
 * Revision 1.18  2005/02/14 15:07:12Z  strevisany
 * Revision 1.17  2005/02/08 15:59:45Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.16  2004/12/10 11:46:06Z  broesicke
 * Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.15  2004/07/21 13:09:47Z  klinde
 * Trace: gleichzeitige Aktivierung von D3 und anderen Layern möglich
 * Revision 1.14  2004/06/02 07:52:34Z  MPlein
 * -MP: Kosmetik
 * Revision 1.13  2004/05/26 08:13:54Z  broesicke
 * Revision 1.12  2000/08/24 08:13:43Z  HJOrtmann
 * - HJO: Queueoutput patchbar via CAPI messages
 * Revision 1.10  2000/03/16 14:21:23Z  HJOrtmann
 * - HJO/MP: Trace modifiziert wg. T1
 * Revision 1.9  2000/03/13 09:25:23Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.8  2000/03/10 09:45:52Z  HJOrtmann
 * Revision 1.7  2000/03/07 15:49:26Z  HJOrtmann
 * - HJO: Init und ResetRessources für manu und trace
 * Revision 1.6  2000/02/17 15:56:13Z  HJOrtmann
 * - HJO/KL: Trace für unterschiedliche Controller
 * Revision 1.5  1999/03/02 13:02:13Z  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.4  1998/11/11 16:14:22  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.3  1998/02/23 10:28:53  HJOrtmann
 * - HJO: Syntax T1
 * Revision 1.2  1997/12/11 15:34:17  HJOrtmann
 * - HJO/KL: trace D2/B2/X.31 neu
 * Revision 1.1  1997/10/09 14:18:13  hjortmann
 * Erste Revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "trace.h"
#include "manu.h"
#include "mem_sub.h"
#include "messages.h"
#include "queues.h"
#include "e1.h"
#include "channel.h"


#ifdef TRACE

unsigned TraceLayer[D_MAXCHANNEL];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Trace_Init(void)
{
    unsigned x;
    for (x=0; x<D_MAXCHANNEL; x++)
    {
        TraceLayer[x] = 0;
    }
}

#if defined(C_PASSIV)
void Trace_ResetAllRessourcen(void) {
    Trace_Init();
}
#endif


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TraceInit(unsigned controller, unsigned layer) {
    TraceLayer[controller] = layer;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Trace(unsigned controller, unsigned layer, const BYTE *buf, int len) {
    if ((TraceLayer[controller] & layer) == layer) {
        CAP_MTraceInd(controller, layer,buf,len);
    }
    else {
        /* D3 passt auch auf Maske 0x0300 ohne das untere 0x02 Byte bei Aktivierung mehrerer Layer */
        if (((layer == 0x0102) || (layer == 0x0202)) &&
                ((TraceLayer[controller] & (layer & 0x0300)) == (layer & 0x0300)))
        {
            CAP_MTraceInd(controller, layer,buf,len);
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TraceD3Rx(unsigned ChanId, const BYTE *buf, int len) {
    Trace(ChM_GetChannelInterface(ChanId), 0x0102, buf, len);
    NOT_USED(ChanId);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TraceD3Tx(unsigned ChanId, const BYTE *buf, int len) {
    Trace(ChM_GetChannelInterface(ChanId), 0x0202, buf, len);
    NOT_USED(ChanId);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TraceLayer2(BCHAN BCh, const BYTE *buf, int len, unsigned mask) {
    unsigned layer;
    unsigned controller;

    controller = ChM_GetChannelInterface(BCh);
    if (TraceLayer[controller] == 0) return;

    switch (ChM_GetChannelTyp(BCh)) {
    case ChC_BChanId:
        layer = (mask | BCh);
	break;
    case ChC_DChanId:
        layer = (mask | ChC_DChanId);
	break;
#   if defined(X31)
    case ChC_MixChanId:
        layer = (mask | ChC_MixChanId);
	break;
#   endif
    default:
        layer = 0xffffffff;
    }

    Trace(controller, layer, buf, len);
    MEM_SubFree(NULL, buf);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TraceTxIRQ(BCHAN BCh, void *Info) {
    E1_TXBUFF *IrqTxInfo = (E1_TXBUFF *)Info;
    BYTE *pData, *pb;
    int len, BytesLeft, i, toCopy;
    unsigned controller;

    controller = ChM_GetChannelInterface(BCh);
    if ( ! (TraceLayer[controller] & 0x0800)) return;

    if (ChM_IsBChan(BCh) && ((TraceLayer[controller] & 0x3F)==0)) return;
    if (ChM_IsDChan(BCh) && ((TraceLayer[controller] & 0x80)==0)) return;
#   if defined(X31)
    if (ChM_IsMixChan(BCh) && ((TraceLayer[controller] & 0x40)==0)) return;
#   endif

    len = IrqTxInfo[0].Bufferlen +
          IrqTxInfo[1].Bufferlen +
          IrqTxInfo[2].Bufferlen;
    if (!ChM_IsDChan(BCh) && (len > 32)) len = 32;

    pData = MEM_SubAlloc(NULL, len);
    if (!pData) return;
    pb = pData;
    BytesLeft = len;
    for (i = 0; i < 3; i++) {
        toCopy = min (IrqTxInfo[i].Bufferlen, (unsigned)BytesLeft);
        if (toCopy) {
            _fmemcpy (pb, IrqTxInfo[i].pBuffer, toCopy);
            pb += toCopy;
            BytesLeft -= toCopy;
        }
    }
    B2_Enqueue32 (TRACE_IND, QUEUE_Ptr2Param(pData), len | 0x8000 , BCh);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void TraceRxIRQ(BCHAN BCh, const BYTE *buf, USHORT l) {
    BYTE *pData;
    unsigned controller;

    controller = ChM_GetChannelInterface(BCh);
    if ( ! (TraceLayer[controller] & 0x0400)) return;

    if (ChM_IsBChan(BCh) && ((TraceLayer[controller] & 0x3F)==0)) return;
    if (ChM_IsDChan(BCh) && ((TraceLayer[controller] & 0x80)==0)) return;
#   if defined(X31)
    if (ChM_IsMixChan(BCh) && ((TraceLayer[controller] & 0x40)==0)) return;
#   endif

    if (!ChM_IsDChan(BCh) && (l > 32)) l = 32;

    pData = MEM_SubAlloc(NULL, l);
    if (!pData) return;
    memcpy (pData, buf, l);
    B2_Enqueue32 (TRACE_IND, QUEUE_Ptr2Param(pData), l, BCh);
}

#else
static int  TRACE_NURWEGENDEMCOMPILER;
#endif  /*----- TRACE -----*/
