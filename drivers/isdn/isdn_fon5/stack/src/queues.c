/*---------------------------------------------------------------------------*\

 * $Id: queues.c 1.52 2006/10/16 17:09:52Z strevisany Exp $

 * $Log: queues.c $
 * Revision 1.52  2006/10/16 17:09:52Z  strevisany
 * Revision 1.51  2005/08/25 08:43:26Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.50  2005/03/03 07:30:34Z  strevisany
 * Revision 1.49  2005/03/02 13:48:57Z  MPlein
 * -MP: trace_mode bei linux schaltet __OUTPUT auf 0x3f
 * Revision 1.48  2005/02/28 09:59:55Z  ugillieron
 * Revision 1.47  2005/02/23 07:33:02Z  MPlein
 * -ST/MP: Verschiedene OS-Libs beachten
 * Revision 1.46  2005/02/22 16:38:27Z  strevisany
 * Revision 1.45  2005/02/22 09:34:13Z  MPlein
 * -MP: _OUTPUT per Schalter ein/aus
 * Revision 1.44  2005/02/18 12:44:46Z  strevisany
 * - printk nur bei F!Box
 * Revision 1.43  2005/02/18 12:05:57Z  broesicke
 * Anpassung für D2L-Integration in FritzBox
 * Revision 1.42  2005/02/17 13:21:32Z  MPlein
 * -MP: __OUTPUT lokal
 * Revision 1.41  2005/02/08 15:49:54Z  MPlein
 * -MP: D2L raus, Integration mit neuer D2l
 * Revision 1.40  2004/12/10 11:46:05Z  broesicke
 * Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.39  2004/09/28 11:04:20Z  broesicke
 * Revision 1.38  2004/09/10 11:57:05Z  strevisany
 * - Warnings bei ARM raus
 * Revision 1.37  2004/09/09 14:24:54Z  JGlagau
 * - NP/JG: 64Bit Bugfix typecasting für Channel.
 * Revision 1.36  2004/07/27 13:54:37Z  ugillieron
 * Weniger Queuespeicher fuer ALADIN4 Umgebung (NO_BCHANNEL, D2L)
 * Revision 1.35  2004/06/10 08:25:29Z  ugillieron
 * Revision 1.34  2004/06/02 08:13:53Z  broesicke
 * keine Queues für D2L
 * Revision 1.33  2004/06/02 07:49:08Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.32  2004/05/27 06:33:03Z  broesicke
 * Revision 1.31  2004/02/10 12:28:40Z  NPansch
 * - NP/ST: für AR7: Teile trotz gesetztem FRITZX reinnehmen
 * Revision 1.30  2000/08/24 08:10:59Z  HJOrtmann
 * - HJO: QUEUE_OUTPUT extern modifizierbar (z.B. in Trace)
 * Revision 1.29  2000/07/10 14:22:55Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.28  1999/09/10 14:12:02Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.27  1999/08/17 10:08:40Z  HJOrtmann
 * - HJO: D3LocalQueue Änderungen wg. C4
 * Revision 1.26  1999/06/11 09:21:14  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.25  1998/11/11 16:14:21  HJOrtmann
 * - HJO/MP: Debugausgaben über MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.24  1997/03/07 09:03:49  HJORTMANN
 * - HJO: Sytaxfehler MOBILE
 * Revision 1.23  1997/03/06 14:56:25  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.22  1997/01/28 17:39:15  HJORTMANN
 * - HJO: #define DYN_MEM hinzugefgt, _MSDOS entfernt, C_PASSIV reduziert
 * Revision 1.21  1996/10/09 12:51:27  HJORTMANN
 * - HJO/JOSH: Testausgaben hexadezimal
 * Revision 1.20  1996/10/04 10:57:06  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.19  1996/10/01 17:08:27  HJORTMANN
 * - HJO: Parameter vergessen
 * Revision 1.18  1996/10/01 15:24:06  HJORTMANN
 * - HJO: BChan als Parameter in die Queue, nicht ber Bitoperationen
 * Revision 1.17  1996/09/27 16:40:01  HJORTMANN
 * - HJO: Daten nur mit __OUTPUT maske 0x80
 * Revision 1.16  1996/09/27 10:49:50  HJORTMANN
 * - HJO: Debug Outputmasken berichtigt
 * Revision 1.15  1996/09/27 10:44:26  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.14  1996/09/11 17:20:28  HJORTMANN
 * - HJO/JOSH: wg. T1
 * Revision 1.13  1996/09/09 15:58:59  HJORTMANN
 * - HJO/JOSH: Vorbereitung fr T1
 * Revision 1.12  1996/09/09 15:09:35  HJORTMANN
 *  -HJO: Warninglevel auch fr DEBUG Version
 * Revision 1.11  1996/07/24 16:04:28  DFRIEDEL
 * - Diego/MP: MULTI_D2 D2/D3_ChanEnqueue
 * Revision 1.10  1996/07/23 16:38:51  HJORTMANN
 * - HJO: :-(((
 * Revision 1.9  1996/07/23 16:36:22  HJORTMANN
 * - HJO: :-(
 * Revision 1.8  1996/07/23 16:21:46  HJORTMANN
 * -HJO: Integration DOS Treiber (Arrays statt Speicher)
 * Revision 1.7  1996/07/18 16:39:58  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefhrt
 * Revision 1.6  1996/06/17 17:39:15  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.5  1996/06/10 10:25:54  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Fax-Queues gel”scht
 * Revision 1.4  1996/04/29 14:51:36  HJORTMANN
 * -HJO: Queuedebug patchbar in !NDEBUG Version
 * Revision 1.3  1996/04/22 10:21:26  HJORTMANN
 * Initiale FreeList kleiner, MODEM_* auskommentiert
 * Revision 1.2  1996/03/26 11:17:57  Diego
 * - Diego: Debug-Ausgaben fr !defined _transputer
 * Revision 1.1  1996/03/08 16:22:06  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "messages.h"
#include "queues.h"
#include "li.h"
#include "_nqueue.h"
#include "mem_sub.h"
#include "lower.h"
#include "bconsts.h"
#include "debug.h"
#include "mdebug.h"

/*---------------------------------------------------------------------------*\
 * Queues, die auch von IRQ-Handlern genutzt werden: D1, D2, B2
 * Queues, die nie  von IRQ-Handlern genutzt werden: B1, D3, B3, CAPI, D3Local
\*---------------------------------------------------------------------------*/
typedef struct {
    QU queue;
    USHORT msg;
    BCHAN BCh;
    int32 param1;
    int32 param2;
} _Queue;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define AddElement(Q,E)     _LI_AddTop ((LI**)(&(Q)), (LI*)(E))
#define SubElement(Q)       _LI_RemoveFirst ((LI**)(&(Q)))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
    static _Queue *_FreeList;
#if !defined(T1) || defined(T1_D)
    static _Queue *_Q_D1;
    static _Queue *_Q_D2;
    static _Queue *_Q_D3;
    static _Queue *_Q_D3Local;
#   if (D_MAXCHANNEL > 1)
    static _Queue *_Q_D3Tmp;
#   endif
#endif
#if (!defined(T1) || defined(T1_B)) && !defined(NO_BCHANNEL)
    static _Queue *_Q_B1;
#endif
#if (!defined(T1) || defined(T1_B)) && ((! defined(NO_BCHANNEL) || defined(DTRANSP_OVER_B))) || defined(TRACE)
    static _Queue *_Q_B2;
    static _Queue *_Q_B3;
#endif
#if !defined(T1) || defined(T1_T)
    static _Queue *_Q_CAPI;
#endif
#if defined(MOBILE)
    static _Queue *_Q_M1;
#endif

#if defined(TROJA)
    static _Queue *_Q_TROJA;
#endif /* #if defined(TROJA) */


#define         QUEUE_ELEMS         64 * (B_MAXCHANNEL+B_MAXX31CHANNEL)

#if (!defined(NDEBUG))
#include "patch.h"
/* darf nicht static sein, da auch im monitor des AP verwendet */
unsigned __OUTPUT[D_MAXCHANNEL];
#endif

static void *QUEUE_Base = NULL;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FRITZX) && defined(__linux__)
extern int capi_oslib_trace_mode;
extern int capi_oslib_debug_mode;
#endif /* defined(FRITZX) && defined(__linux__) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void QUEUE_Init() {
    int i;
    _Queue * p;

#   if !defined(T1) || defined(T1_D)
    _Q_D1 = NULL;
    _Q_D2 = NULL;
    _Q_D3 = NULL;
    _Q_D3Local = NULL;
#   if (D_MAXCHANNEL > 1)
    _Q_D3Tmp = NULL;
#   endif
#   endif
#   if (!defined(T1) || defined(T1_B)) && !defined(NO_BCHANNEL)
    _Q_B1 = NULL;
#endif
#if (!defined(T1) || defined(T1_B)) && ((! defined(NO_BCHANNEL) || defined(DTRANSP_OVER_B)))
    _Q_B2 = NULL;
    _Q_B3 = NULL;
#   endif
#   if !defined(T1) || defined(T1_T)
    _Q_CAPI = NULL;
#   endif
#   if defined(MOBILE)
    _Q_M1 = NULL;
#   endif 
#if defined(TROJA)
    _Q_TROJA = NULL;
#endif /* #if defined(TROJA) */


#   if MDebug_HistoryAfterLoading
    {
        static BOOL          First = TRUE;
        if (First)
        {
            First = FALSE;
            Md_Init();
        }
    }
#   endif /* MDebug_HistoryAfterLoading */

#   if !defined(NDEBUG)
    for(i = 0 ; i < D_MAXCHANNEL ; i++)
    {
        __OUTPUT[i] = (unsigned)*GET_PATCH_VALUE(i, PATCH_QUEUE_OUTPUT_INDEX);
        #if defined(FRITZX) && defined(__linux__)
        if ((capi_oslib_trace_mode & 0x01) == 0x01)
        {
            __OUTPUT[i] = 0x3f;
        }
        #endif /* defined(FRITZX) && defined(__linux__) */
    }
#   endif

#   if !defined(DYN_MEM)
    {
        static char qs[QUEUE_ELEMS * sizeof(_Queue)];
        QUEUE_Base = (_Queue *)qs;
        memset(QUEUE_Base, 0, QUEUE_ELEMS * sizeof(_Queue));
    }
#   else
    QUEUE_Base = CA_MALLOC (QUEUE_ELEMS * sizeof(_Queue));
    assert (QUEUE_Base != NULL);
#   endif

    for (i=0, p=QUEUE_Base; i < QUEUE_ELEMS; i++, p++) {
        AddElement (_FreeList, p);
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL _Q_Enqueue(_Queue **ppQ, USHORT msg, BCHAN BCh, int32 param1, int32 param2) {
    _Queue * p;

    p = (_Queue *) SubElement (_FreeList);
    if (!p) {
#       if !defined(NDEBUG)
        CA_PRINTF ("_Q_Enqueue: empty Freelist bei %s!!!", MSGTYPE(msg));
#       endif
        p = (_Queue *) MEM_SubAlloc (NULL, sizeof(_Queue));
    }
    if (!p) {
#       if !defined(NDEBUG)
        CA_PRINTF ("_Q_Enqueue: no memory bei %s(%x,%x)!!!", MSGTYPE(msg), param1, param2);
#       endif
        return FALSE;
    }
    p->msg = msg;
    p->BCh = BCh;
    p->param1 = param1;
    p->param2 = param2;
    QU_Enqueue(*ppQ, p);
    return TRUE;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static USHORT _Q_Dequeue(_Queue **ppQ, BCHAN *BCh, int32 * param1, int32 * param2) {
    _Queue * p;
    USHORT msg;

    assert (ppQ != NULL);
    p = (_Queue *) QU_Dequeue(*ppQ);
    if (!p) {
        if (param1) *param1 = 0;
        if (param2) *param2 = 0;
        return 0;
    }
    msg                 = p->msg;
    if (BCh)    *BCh    = p->BCh;
    if (param1) *param1 = p->param1;
    if (param2) *param2 = p->param2;
    AddElement (_FreeList, p);
    return msg;
}

/*-------------------------------------------------------------------------*\
 * Definition der Queue Trace Operationen
\*-------------------------------------------------------------------------*/
#if defined (NDEBUG)
#   define TraceQueue32(Mask, ShortName, M, P1, P2, C)
#else

static void __TraceQueue32( char *ShortName, USHORT M, int32 P1, int32 P2,
                            BCHAN C
                          )
{

    switch(((MSG*)(&M))->Bits.FunctionID) {
    case MSG_FKT_DATA:
    case MSG_FKT_UNITDATA:
    case MSG_FKT_READY:
        if ( !(__OUTPUT[ChM_GetChannelInterface(C)] & 0x80)) return;
    }
#   if defined(_transputer)
    CA_PRINTF ("\n[%x]:%s: %s(%x,%x) ", C, ShortName, MSGTYPE(M), P1, P2);
#elif defined(FRITZX) && defined(__linux__)
    printk ("[%x]:%s: %s(%x,%x)\n", C, ShortName, MSGTYPE(M), P1, P2);
#else
    CA_PRINTF("[%x]:%s: %s(%x,%x) ", C, ShortName, MSGTYPE(M), P1, P2);
#endif
}
#   define TraceQueue32(Mask, ShortName, M, P1, P2, C) \
        if ((__OUTPUT[ChM_GetChannelInterface(C)] & Mask) == Mask) \
            { __TraceQueue32(ShortName, M, P1, P2, C); }

#endif

/*---------------------------------------------------------------------------*\
 * Definition der Queue Enqueue Operationen
\*---------------------------------------------------------------------------*/
#define Define_Enqueue32(Name, ShortName, Mask, Queue)          \
        BOOL Name(USHORT M, int32 P1, int32 P2, BCHAN C)        \
        {                                                       \
            TraceQueue32(Mask, ShortName, M, P1, P2, C);        \
            return _Q_Enqueue(&Queue, M, C, P1, P2);            \
        }

/*-------------------------------------------------------------------------*\
 * Definition der Queue Dequeue/MsgAvail Operationen
\*-------------------------------------------------------------------------*/
#define Define_Dequeue32(Name, Queue)                           \
        USHORT Name(int32 *Param1, int32 *Param2, BCHAN *BChan) \
        {                                                       \
            return _Q_Dequeue(&Queue, BChan, Param1, Param2);   \
        }

#define Define_MsgAvail(Name, Queue)                            \
        BOOL Name()                                             \
        {                                                       \
             return(! QU_IsEmpty(Queue));                       \
        }

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
void QUEUE_ResetAllRessourcen(void)
{
    _FreeList = NULL;
    _Q_D1 = NULL;
    _Q_D2 = NULL;
    _Q_D3 = NULL;
    _Q_B1 = NULL;
    _Q_B2 = NULL;
    _Q_B3 = NULL;
    _Q_CAPI = NULL;
    _Q_D3Local = NULL;
#if (D_MAXCHANNEL > 1)
    _Q_D3Tmp = NULL;
#endif
#   if defined(MOBILE)
    _Q_M1 = NULL;
#   endif /* defined(MOBILE) */
#if defined(TROJA)
    _Q_TROJA = NULL;
#endif /* #if defined(TROJA) */
#   if defined(DYN_MEM)
    if (QUEUE_Base != NULL)
    {
        CA_FREE(QUEUE_Base);
        QUEUE_Base = NULL;
    }
#   endif /* defined(DYN_MEM) */
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__)) */

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(T1) || defined(T1_D)
Define_Enqueue32(_D1_Enqueue32, "D1Enq", 0x11, _Q_D1)
Define_Enqueue32(_D2_Enqueue32, "D2Enq", 0x12, _Q_D2)
Define_Enqueue32(_D3_Enqueue32, "D3Enq", 0x14, _Q_D3)
Define_Enqueue32(_D3_LocalEnqueue32, "D3LocalEnq", 0x14, _Q_D3Local)

Define_Dequeue32(_D1_Dequeue32, _Q_D1)
Define_Dequeue32(_D2_Dequeue32, _Q_D2)
Define_Dequeue32(_D3_Dequeue32, _Q_D3)
Define_Dequeue32(_D3_LocalDequeue32, _Q_D3Local)

Define_MsgAvail(D1_MsgAvail, _Q_D1)
Define_MsgAvail(D2_MsgAvail, _Q_D2)
Define_MsgAvail(D3_MsgAvail, _Q_D3)
Define_MsgAvail(D3_LocalMsgAvail, _Q_D3Local)

#if (D_MAXCHANNEL > 1)
Define_Enqueue32(_D3_TmpEnqueue32, "D3TmpEnq", 0x14, _Q_D3Tmp)
Define_Dequeue32(_D3_TmpDequeue32, _Q_D3Tmp)
Define_MsgAvail(D3_TmpMsgAvail, _Q_D3Tmp)
#endif

#endif

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if (!defined(T1) || defined(T1_B)) && !defined(NO_BCHANNEL)
Define_Enqueue32(B1_Enqueue32, "B1_Enq32", 0x21, _Q_B1)
Define_Dequeue32(B1_Dequeue32, _Q_B1)
Define_MsgAvail(B1_MsgAvail, _Q_B1)
#endif
#if (!defined(T1) || defined(T1_B)) && ((! defined(NO_BCHANNEL) || defined(DTRANSP_OVER_B))) || defined(TRACE)
Define_Enqueue32(B2_Enqueue32, "B2_Enq32", 0x22, _Q_B2)
Define_Enqueue32(B3_Enqueue32, "B3_Enq32", 0x24, _Q_B3)
Define_Dequeue32(B2_Dequeue32, _Q_B2)
Define_Dequeue32(B3_Dequeue32, _Q_B3)
Define_MsgAvail(B2_MsgAvail, _Q_B2)
Define_MsgAvail(B3_MsgAvail, _Q_B3)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if !defined(T1) || defined(T1_T)
Define_Enqueue32(CAPI_DEnqueue32, "CAP_DEnq32", 0x18, _Q_CAPI)
#if (! defined(NO_BCHANNEL) || defined(DTRANSP_OVER_B))
Define_Enqueue32(CAPI_BEnqueue32, "CAP_BEnq32", 0x28, _Q_CAPI)
#endif
Define_Dequeue32(CAPI_Dequeue32, _Q_CAPI)
Define_MsgAvail(CAPI_MsgAvail, _Q_CAPI)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(MOBILE)
Define_Enqueue32(M1_Enqueue32, "M1_Enq32", 0x41, _Q_M1)
Define_Dequeue32(M1_Dequeue32, _Q_M1)
Define_MsgAvail(M1_MsgAvail, _Q_M1)
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(TROJA) 
/* Als Maske für die Traceausgaben wird die von der Ebene D3 verwendet */
Define_Enqueue32(TROJA_Enqueue32, "Troja_Enq32", 0x14, _Q_TROJA)
Define_Dequeue32(TROJA_Dequeue32, _Q_TROJA)
Define_MsgAvail(TROJA_MsgAvail, _Q_TROJA)
#endif

