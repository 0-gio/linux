/*---------------------------------------------------------------------------*\

 * $Id: x25_dmac.c 1.10 2006/02/16 18:00:44Z strevisany Exp $

 * $Log: x25_dmac.c $
 * Revision 1.10  2006/02/16 18:00:44Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.9  2001/01/23 10:18:12Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.8  2000/02/02 14:47:42Z  HJOrtmann
 * - HJO/MP: system includes via '<>'
 * Revision 1.7  1998/12/09 15:39:19  HJOrtmann
 * - HJO/MP: RESET_IND jetzt zum richtigem Zeitpunkt
 * Revision 1.6  1998/01/16 15:25:54  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.5  1997/05/07 12:25:52  HJORTMANN
 * - HJO/MP: memset gegen IRQ schÅtzen!
 * Revision 1.4  1997/04/24 12:45:26  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.3  1996/10/29 18:11:05  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.2  1996/09/27 10:44:27  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.1  1996/03/08 16:22:12  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*\
 * Globale Includes
\*-------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "x25_send.h"
#include "x25_rmac.h"
#include "x25_queu.h"
#include "bitmacro.h"
#include <memory.h>
#include "critical.h"
/*-------------------------------------------------------------------------*\
 * Neue DMachine erzeugen.
 * DMachine darf noch nicht existieren (Ressourcen wÅrden sonst nicht frei)
\*-------------------------------------------------------------------------*/
void X25Dm_InitMachine(void)
{
    /* ev. schreibt IrqHandler noch in Dm_Current, deswegen: */
    EnterCritical();
    memset(&X25VDm_Current, 0x00, sizeof(X25TDm_Machine));
    LeaveCritical();
    /**********************************************************************
     * Durch memset(X25Dm_Current, 0, sizeof(X25TDm_Machine)) implizit
     * initialisierte Variablen :
     * X25VDm_PrSeqNo, X25VDm_PsSeqNo, X25VDm_TxCount, X25VDm_RxCount
     * X25VDm_TxList, X25VDm_RxList, X25VDm_LastDataFrame, X25VDm_RrRnrRej,
     * X25VDm_ResetConf, X25VDm_TxWaitConfList
     * X25VDm_RejOrRxrBusy -> lîscht alle Busy-Condition, und alle Rej, Rr,
     *                        Rnr-WÅnsche
     **********************************************************************/
    X25VDm_State = X25CDm_StateDataTransfer;
    X25MBu_InitRrRnrRej();
    X25MBu_ResetConfirmation();
}
/*-------------------------------------------------------------------------*\
 * Aus Rx-Liste austragen. Braucht X25Bu_Buffer initialisiert.
 * RxCounter wird decrementiert.
\*-------------------------------------------------------------------------*/
void X25Dm_RemoveBuffer(void)
{
    /* Entfernt Frame aus Queue und gibt Speicher frei. */
    Liste_Remove(&X25VDm_RxList, X25Bu_Buffer);
    /* Liste enthÑlt ein Paket weniger */
    X25VDm_RxCount--;
    /* Buffer freigeben */
    MEM_SubFree(NULL, X25Bu_Buffer);
}
/*-------------------------------------------------------------------------*\
 * Eine Tx-List freigeben. Noch nicht von B2 bestÑtigte Frames (fÅr die
 * schon ein DataReq nach B2 ging) werden in die gro·e Pm/Dm-Sammelliste
 * der RMachine geschoben. Eingehende Confs bestÑtigen dann in dieser Liste
 * OHNE Conf an Ebene Capi.
\*-------------------------------------------------------------------------*/
static void X25Dm_EraseTxListe
       (X25TBu_Buffer        *(*X25DmListe))
{
    X25TBu_Buffer            *X25Bu_Buffer;

    for (;;)
    {
        /* Erstes TxFrame extrahieren */
        X25Bu_Buffer = X25MBu_ListeRemoveFirst(X25DmListe);
        if (X25Bu_Buffer == NULL)
        {
            break;
        }
        if (X25VBu_MsgTyp == X25C_Data)
        {
           /* Sende Response fÅr Ressourcenfreigabe */
            X25Qu_ToCapi(NL_DATA_CONF, X25VBu_BDataHandle, 0);
        }
        if ( (AreAllBits0(X25VBu_MsgInfo, X25BBu_Gesendet))
             || (X25VBu_PmDmConfState == X25CBu_B2ConfirmationReceived)
           )
        {
            /* Eigene Ressourcen freigeben */
            MEM_SubFree(NULL, X25Bu_Buffer);
        }
        else
        {
            X25VBu_PmDmConfState = X25CBu_FindInRMachine;
            Liste_Append(&X25VRm_TxWaitConfList, X25Bu_Buffer);
        }
    }
}
/*-------------------------------------------------------------------------*\
 * Rx-List und Tx-List freigeben
\*-------------------------------------------------------------------------*/
static void X25Dm_EraseRxTxListe(void)
{
    X25TBu_Buffer            *X25Bu_Buffer;

    X25Dm_EraseTxListe(&X25VDm_TxList);
    X25Dm_EraseTxListe(&X25VDm_TxWaitConfList);
    for (;;)
    {
        /* Erstes RxFrame extrahieren */
        X25Bu_Buffer = X25MBu_ListeRemoveFirst(&X25VDm_RxList);
        if (X25Bu_Buffer == NULL)
        {
            return;
        }
        /* Wenn CapiRessourcen, dann Capi informieren. */
        if (X25VBu_BDataHandle != UNDEF_BDATA)
        {
            /* Capi kann freigeben. */
            X25Qu_ToCapi(NL_READY_IND, X25VBu_BDataHandle, 0);
        }
        /* Freigeben des Buffers */
        MEM_SubFree(NULL, X25Bu_Buffer);
    }
}
/*-------------------------------------------------------------------------*\
 * Alle Ressourcen freigeben und DMachine zerstîren
\*-------------------------------------------------------------------------*/
void X25Dm_DestroyMachine(void)
{
    if (X25VDm_State != X25CDm_StateDestroy)
    {
        /* Freigeben aller Ressourcen (incl. Message an Capi, B2) */
        X25Dm_EraseRxTxListe();
        /* Kennzeichnen DMachine zerstîrt */
        X25VDm_State = X25CDm_StateDestroy;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Dm_NlInvalToCapiIfData(void)
{
    /* Nur DataFrames haben bei Capi Speicher angefordert */
    if (X25VSc_PaketTyp == X25C_Data)
    {
        if (X25VBu_BDataHandle != UNDEF_BDATA)
        {
            /* Capi informieren, das Buffer alloziert wurde, der nicht */
            /* mehr gebraucht wird (z.B. Schrottdaten) */
            X25Qu_ToCapi(NL_INVAL_DATA_IND, X25VBu_BDataHandle, 0);
        }
    }
}
/*-------------------------------------------------------------------------*\
 * Durchsucht die Rx-List nach dem Capi-Handle und liefert den X25-Handle
\*-------------------------------------------------------------------------*/
X25TBu_Buffer *X25Dm_FindIframeFromListByHandle(void)
{
    /* Mache erste Buffer zum aktuellen Buffer */
    X25Bu_Buffer = Liste_SelectFirst(X25VDm_RxList);
    while (X25Bu_Buffer != NULL)
    {
        /* enthÑlt aktueller Buffer den gesuchten CapiHandle */
        if (X25Bu_Buffer == ((X25TBu_Buffer *) B3_Param1))
        {
            /* Buffer gefunden. */
            return X25Bu_Buffer;
        }
        /* NÑchsten Buffer selektieren */
        X25Bu_Buffer = (X25TBu_Buffer *) Liste_SelectNext(X25Bu_Buffer);
    }
    /* Buffer nicht gefunden */
    return NULL;
}
/*-------------------------------------------------------------------------*\
 * Reset_IND emfangen.
\*-------------------------------------------------------------------------*/
void X25Dm_ResetReceived(void)
{
    /* Zerstîre DMachine (Freigabe der Ressourcen). */
    X25Dm_DestroyMachine();
    /* Erzeuge neue DMachine -> D1 */
    X25Dm_InitMachine();
    X25Qu_ToCapi(NL_RESET_IND, X25VPm_Ncci, 0);
    if (X25VSc_PaketTyp == X25C_ResetReqInd)
    {
        /* Sendet ResetConf. Ergebnis egal, da DMachine-Reset */
        X25MSd_ResetConf(X25VSc_DiagField);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Dm_NlReadyReq(void)
{
    switch (X25VDm_State)
    {
        case X25CDm_StateDataTransfer :
            X25Dm_State1FlowControlNlReadyReq();
            return;
        case X25CDm_StateWaitResetConf :
            /* Suche zum Capi-Handle den X25-Handle */
            X25Bu_Buffer = X25Dm_FindIframeFromListByHandle();
            if (X25Bu_Buffer != NULL)
            {
                /* Aus Rx-Liste austragen */
                X25Dm_RemoveBuffer();
            }
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Dm_NlResetReq(void)
{
    if (X25VDm_State == X25CDm_StateDataTransfer)
    {
        X25Dm_ResetMachineByError(X25CBu_InternMsg_UseNcpi);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Dm_NlDataReq(void)
{
    if (X25VDm_State == X25CDm_StateDataTransfer)
    {
        X25Dm_State1FlowControlNlDataReq();
        return;
    }
    X25Rm_SendResponse();
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Dm_DlDataInd(void)
{
    switch (X25VDm_State)
    {
        case X25CDm_StateDataTransfer :
            X25Dm_State1FlowControlDlDataInd();
            return;
        case X25CDm_StateWaitResetConf :
            /* Reset-Paket beantwortet vorher gesendetes ResetReq. */
            /* Reset_IND fÅhrt zur Kollision, aber Remote wird den */
            /* parallel ResetReq erhalten -> wie Conf behandeln. */
            if ( (X25VSc_PaketTyp == X25C_ResetReqInd)
                 || (X25VSc_PaketTyp == X25C_ResetConf)
               )
            {
                X25Dm_ResetReceived();
            }
            /* Kein Break */
        default :
            /* Capi-Buffer und eigene Buffer freigeben */
            X25Dm_NlInvalToCapiIfData();
            return;
    }
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25DMAC_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
