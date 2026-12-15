/*---------------------------------------------------------------------------*\

 * $Id: x25_pmac.c 1.28 2006/02/16 18:00:45Z strevisany Exp $

 * $Log: x25_pmac.c $
 * Revision 1.28  2006/02/16 18:00:45Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.27  2004/04/27 12:38:25Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.26  2002/05/14 11:58:18Z  MPlein
 * -MP: Kommentar ge‰ndert
 * Revision 1.25  2002/01/17 12:14:47Z  mplein
 * -MP: Kosmetik
 * Revision 1.24  2001/11/29 11:37:19Z  strevisany
 * - ST: warming entfernt
 * Revision 1.23  2001/05/08 14:43:05Z  mplein
 * -MP: Kosmetik
 * Revision 1.22  2001/01/23 10:18:13Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.21  2000/07/10 14:22:57Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.20  2000/03/10 13:38:20Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.19  1999/09/06 13:10:52Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.18  1998/11/20 13:26:10  HJOrtmann
 * - MP: Behandlung neues B3Protokoll FritzServer (X.25/Nul)
 * Revision 1.17  1998/11/11 16:14:23  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.16  1998/05/14 08:47:52  HJOrtmann
 * - HJO/MP: erweiterte MDebugMˆglichkeiten (X.31/X.25)
 * Revision 1.15  1998/03/02 17:15:22  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.14  1998/01/16 15:26:03  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.13  1997/06/03 14:25:03  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.12  1997/04/24 12:45:30  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.11  1997/01/30 17:42:31  HJORTMANN
 * - HJO: second try...
 * Revision 1.10  1997/01/30 15:00:05  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.9  1997/01/28 16:23:12  HJORTMANN
 * - HJO: b3_mgt includen
 * Revision 1.8  1996/12/20 11:19:29  HJORTMANN
 * - HJO: T.90 Fehler (NCCI Zustand) beseitigt
 * Revision 1.7  1996/12/12 12:55:17  HJORTMANN
 * - HJO: NCCI mit States versehen (fÅr Auf/Abbau), damit B-Kanal-Zuordnung
 *        eindeutig bleibt
 * Revision 1.6  1996/10/29 18:11:05  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.5  1996/10/18 14:31:52  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.4  1996/09/27 10:44:28  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.3  1996/07/18 16:40:01  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/03/25 08:41:29  HJORTMANN
 * - MP: CAPI-NCPI Format unterstÅtzen (bisher 3 Bytes zuwenig alloziiert)
 * Revision 1.1  1996/03/08 16:22:14  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

/*--- #include <memory.h> ---*/
#include "bitmacro.h"
#include "x25_buil.h"
#include "cap20_pr.h"
#include "err20.h"
#include "x25_rmac.h"
#include "x25_send.h"
#include "x25_queu.h"
#include "b3_mgt.h"
#include "debug.h"
#include "mdebug.h"
#include "b3_hdl.h"
/*-------------------------------------------------------------------------*\
 * Zeiger auf die aktuelle X25-PMachine (falls selektiert)
\*-------------------------------------------------------------------------*/
X25TPm_Machine               *X25Pm_Current;
/*-------------------------------------------------------------------------*\
 * EnthÑlt das dekodierte Ergebnis des letzten Scanneraufrufes
\*-------------------------------------------------------------------------*/
X25TSc_Paket                 X25Pm_ScanPaket;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Pm_SendClearReqChangeState(void)
{
    /* Sende ClearReq an Remote */
    X25MSd_ClearReq(X25CBu_NoMoreInfoDiag);
    if (X25VSd_Success)
    {
        /* Zustand : Warte auf Clear-Conf */
        X25VPm_State = X25BPm_StateWaitClearConf;
    }
}
/*-------------------------------------------------------------------------*\
 * Die aktuelle PMachine soll den ggf. noch in der PendingQueue wartenden
 * Ncpi von Capi annehmen. Dabei soll (falls ein neuer Ncpi vorhanden ist),
 * der alte Ncpi gelîscht werden.
\*-------------------------------------------------------------------------*/
static void X25Pm_GetLocalNcpiFromCapi
       (NCCI                 Ncci)
{
    BYTE                     *OldNcpi;
    BYTE                     OldNcpiLen;
    BYTE                     OldFacIndication;
    X25T_Facility            *X25_Facility;

    /* Alte Buffer merken */
    OldNcpi = X25VPm_CapiNcpi;
    OldNcpiLen = X25VPm_CapiNcpiLen;
    OldFacIndication = (BYTE) X25VPm_FacIndication;
    /* Hole den Ncpi, der mit dem letzten X25Rm_SetNcpi() in die */
    /* RMachine kam */
    X25VPm_CapiNcpi = X25Rm_GetNcpiAndForget(Ncci, &X25VPm_CapiNcpiLen);
    /* Gibt es keinen Ncpi? -> Dann ist X25VPm_CapiNcpiLen == 0 */
    if (X25VPm_CapiNcpiLen == 0)
    {
        /* Kein neuer Ncpi vorhanden -> Alte Werte restaurieren */
        X25VPm_FacIndication = (X25T_FacilityIndication) OldFacIndication;
        X25VPm_CapiNcpi = OldNcpi;
        X25VPm_CapiNcpiLen = OldNcpiLen;
        return;
    }
    /* Falls es einen Ncpi bereits gab, Buffer freigeben. Wenn nicht, */
    /* war X25VPm_CapiNcpi == NULL und damit kommt MEM_SubFree klar. */
    MEM_SubFree(NULL, OldNcpi);
    /* Scanner aufrufen. wird immer okay liefern, da vorher geprÅft */
    X25MSc_ScanPaket
    ( &X25Pm_ScanPaket, X25VPm_CapiNcpi,
      X25VPm_CapiNcpiLen + X25CSc_MinPaketSize
    );
    X25_Facility = &X25VSc_Facility;
    /* Merke, welche Facilitys von Capi eingestellt worden sind */
    X25VPm_FacIndication = X25V_FacIndication;
    /* öberschreibe Defaultwerte mit den Ncpis */
    X25Pm_OverwritePmLocalFacilitys(X25_Facility);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Pm_ReleaseFromMemoryAndList
       (X25TPm_Machine       *X25Pm_Current)
{
    (void) Liste_Remove(&X25VRm_PMachine, X25Pm_Current);
    /* PMachine-Ressource freigeben */
    MEM_SubFree(NULL, X25Pm_Current);
    /* Pointer auf NULL */
    X25Pm_Current = NULL;
}
/*-------------------------------------------------------------------------*\
 * Eine PMachinen wird fÅr einen logischen Kanal erzeugt.
 * !Achtung!
 *  - Es wird nicht geprÅft, ob NCCI und ChannelNumber (in Kombination) schon
 *    vorhanden sind.
 *  - Exstierende PMachine mit ChannelNumber wird gelîscht
 *  - Sollte eine neue Machine entstanden sein, wird die neue
 *    PMachine zur aktuellen PMachine
 * Die Funktion liefert TRUE, wenn eine neue PMachine entstanden und
 * selektiert wurde.
\*-------------------------------------------------------------------------*/
BOOL X25Pm_CreateMachine
     ( X25TBu_ChannelNumber  ChannelNumber,
       NCCI                  Ncci
     )
{
    /* Existierte frÅher eine PMachine? */
    X25Pm_Current = X25Pm_FindMachineWithChannelNumber(ChannelNumber);
    /* Wenn PMachine != NULL, dann mu· Maschine zerstîrt werden */
    if (X25Pm_Current != NULL)
    {
        X25Pm_ReleaseFromMemoryAndList(X25Pm_Current);
    }
    /* Reservierung von Speicher fÅr eine PMachine */
    X25Pm_Current = MEM_SubAlloc(NULL, sizeof(X25TPm_Machine));
    if (X25Pm_Current == NULL)
    {
        return FALSE;
    }
    memset(X25Pm_Current, 0x00, sizeof(X25TPm_Machine));
    /**********************************************************************
     * Durch memset(X25Pm_Current, 0, sizeof(X25TPm_Machine)) implizit
     * initialisierte Variablen :
     * X25VPm_FacIndication, X25VPm_RemoteNcpi, X25VPm_TxList,
     * X25VPm_CapiNcpi, X25VPm_PendingData, X25VPm_CapiNcpiLen,
     * X25VPm_Facility
     **********************************************************************/
    X25VPm_State = X25BPm_StateUnknown;
    X25VPm_ChannelNumber = ChannelNumber;
    X25VPm_Ncci = Ncci;
    X25VPm_TxWinSize = X25VRm_DefWindowSize;
    X25VPm_TxPaketSize = X25VRm_DefPaketSize;
    X25VPm_RxWinSize = X25VRm_DefWindowSize;
    X25VPm_RxPaketSize = X25VRm_DefPaketSize;
    X25Pm_GetLocalNcpiFromCapi(Ncci);
    X25VDm_State = X25CDm_StateDestroy;
    Liste_Append(&X25VRm_PMachine, X25Pm_Current);
    return TRUE;
}
/*-------------------------------------------------------------------------*\
 * Gibt alle Ressourcen zur  a k t u e l l e n  P-Machine frei (incl. der
 * DMachinen). FÅr alle ausstehenden Messages werden die Confirmations
 * gesendet, damit Capi ihre Ressourcen freigeben kînnen.
 * Die PMachine existiert weiterhin.
\*-------------------------------------------------------------------------*/
static void X25Pm_FreeResource(void)
{
    X25TBu_Buffer            *X25Bu_Buffer;

#   if defined(T90)
    B3_FreeT90PendingDataReqs(&B3_T90PendingConf, NL_DATA_CONF, FALSE);
#   endif /* defined(T90) */
    X25Dm_DestroyMachine();
    for (;;)
    {
        /* Erstes Frame extrahieren */
        X25Bu_Buffer = X25MBu_ListeRemoveFirst(&X25VPm_TxList);
        if (X25Bu_Buffer == NULL)
        {
            break;
        }
        if (AreAllBits0(X25VBu_MsgInfo, X25BBu_Gesendet))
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
 * Alten Remote Ncpi lîschen und neuen Remote-Ncpi ablegen
\*-------------------------------------------------------------------------*/
static void X25Pm_StoreRemoteNcpi(void)
{
    BYTE                     Laenge;

    /* MEM_SubFree wird auch mit (X25VPm_RemoteNcpi == NULL) fertig */
    MEM_SubFree(NULL, X25VPm_RemoteNcpi);
    /* Die LÑnge ergibt sich aus der GesamtLÑnge abzÅglich dem X25-Kopf. */
    /* FÅr den internen Ncpi (Lgcn-Pvc, Lcn-Pvc,..) wird kÅnstlich Platz */
    /* benîtigt. MaximallÑnge (=Pascal-FormatString) nicht Åberschreiten */
    Laenge = (BYTE)
             min( X25VBu_MsgLength - X25CSc_MinPaketSize
                  + X25CSc_NcpiOffsetLcnNr, X25CSc_PascalStringLength
                );
    /* Brauche "Laenge"-Bytes plus ein Byte fÅr die LÑnge selbst, sowie */
    /* drei Bytes fÅr Capi 2.0 (D-Bit-Byte, LCGN/LCN von PVC's). Kurz: */
    /* Laenge-Bytes + dem Offset ab dem Ncpi aus Bytestrom transferiert */
    /* wird. */
    X25VPm_RemoteNcpi = (BYTE *) MEM_SubAlloc
                                 (NULL, Laenge + X25CSc_NcpiOffsetTransfer);
    if (X25VPm_RemoteNcpi == NULL)
    {
        return;
    }
    /* Am Anfang steht die LÑnge */
    X25VPm_RemoteNcpi[X25CSc_NcpiOffsetTotalLength] = Laenge;
    memcpy( &X25VPm_RemoteNcpi[X25CSc_NcpiOffsetTransfer],
            &X25VBu_Msg[X25CSc_MinPaketSize], Laenge
          );
}
/*-------------------------------------------------------------------------*\
 * Alle Ressourcen der Machine werden freigegeben. Die Machine selbst wird
 * nicht zerstîrt aber in den Zustand zerstîrt gesetzt. Es kînnten noch
 * SendeauftrÑge an die Ebene 2 existieren.
\*-------------------------------------------------------------------------*/
static void X25Pm_DestroyCurrentMachine
       (BOOL                 ForgetB2)
{
    /* Lîsche ggf. empfangene Ncpi-Daten. */
    /* MEM_SubFree wird auch mit (X25VPm_RemoteNcpi == NULL) fertig */
    MEM_SubFree(NULL, X25VPm_RemoteNcpi);
    /* Lîsche ggf. vorhandene eigene NCPI-Werte. (NULL ist kein Problem) */
    MEM_SubFree(NULL, X25VPm_CapiNcpi);
    /* da X25Pm_DestroyCurrentMachine mehrmals aufgerufen werden kann: */
    X25VPm_RemoteNcpi = NULL;
    X25VPm_CapiNcpi = NULL;
    /* Zerstîre DMachine. Ressourcenfreigabe(PMachine). Responses senden */
    X25Pm_FreeResource();
    /* Capi vom vollzogenen Clear informieren */
    if (X25VPm_State != X25BPm_StateUnknown)
    {
        /* Wenn es ausser dieser noch weitere PMachinen gibt oder die */
        /* B2 ignoriert werden soll (ForgetB2, z.B. X.31 bleibt offen), */
        /* dann Capi sofort informieren. */
        if ((X25Pm_GetCountLivingPMachine() > 1) || ForgetB2)
        {
            X25Qu_ToCapi(NL_RELEASE_IND, X25VPm_Ncci, 0);
        }
        else
        {
            /* Letzte PMachine. Deshalb Ebene 2 abbauen */
            X25Qu_ToLayerDl(DL_RELEASE_REQ, 0, 0);
            /*  */
            X25VPm_State = X25BPm_StateWaitDlReleaseInd;
            return;
        }
    }
    /* PMachine ist initialisiert */
    X25VPm_State = X25BPm_StateUnknown;
}
/*-------------------------------------------------------------------------*\
 * Gibt alle Ressourcen zu  a l l e n  P-Machine frei (incl. der DMachinen)
 * Anschliessend werden die PMachinen zerstîrt.
 * Nach Aufruf dieser Funktion darf kein Zugriff mehr auf eine PMachine
 * erfolgen. Auch die aktuelle PMachine existiert nicht mehr.
\*-------------------------------------------------------------------------*/
void X25Pm_DestroyAllMachines(void)
{
    while (Liste_IsNotEmpty(X25VRm_PMachine))
    {
        /* Jeweils erste PMachine extrahieren */
        X25Pm_Current = Liste_SelectFirst(X25VRm_PMachine);
        /* Freigabe Resourcen von Pm, Dm und Capi, B2 informieren */
        X25Pm_DestroyCurrentMachine(TRUE);
        /* PMachine und lîschen extrahieren */
        X25Pm_ReleaseFromMemoryAndList(X25Pm_Current);
    }
}
/*-------------------------------------------------------------------------*\
 * Den Handle in eine Adresse umwandeln und das Paket scannen.
 * Wenn ein Fehler beim Scannen festgestellt wurde, Diagnose senden und
 * NL_INVAL_DATA_IND nach Capi
\*-------------------------------------------------------------------------*/
void X25Pm_ScanHandle(void)
{
    /* B3_Param1 in Adresse umwandeln */
    X25Bu_Buffer = (X25TBu_Buffer *) QUEUE_Param2Ptr(B3_Param1);
    /* Was steht in dem Frame ? */
    X25MSc_ScanPaket(&X25Pm_ScanPaket, X25VBu_Msg, X25VBu_MsgLength);
    /* Hat der Scanner Fehler gefunden ? */
    if (X25VSc_ScanError != X25CSc_Okay)
    {
        if (X25VBu_BDataHandle != UNDEF_BDATA)
        {
            /* Capi informieren, das Buffer alloziert wurde, der nicht */
            /* mehr gebraucht wird (z.B. Schrottdaten) */
            X25Qu_ToCapi(NL_INVAL_DATA_IND, X25VBu_BDataHandle, 0);
        }
        /* Sende die Diagnose */
        #if defined(NUR_BEI_K1195_BCHAN_TEST)
        X25Qu_ToLayerDl(DL_RELEASE_REQ, 0, 0);
        #else /* defined(K1195_BCHAN_TEST) */
        X25MSd_Diagnostic(X25VSc_ScanError);
        #endif /* defined(K1195_BCHAN_TEST) */
    }
}
/*-------------------------------------------------------------------------*\
 * Behandle DL_DATA_CONF lokal, wenn PM-Frame sonst weiter an DMachine
\*-------------------------------------------------------------------------*/
void X25Pm_DlDataConf(void)
{
    /* B3_Param1 nach X25Bu_Buffer konvertieren */
    X25Bu_Buffer = (X25TBu_Buffer *) QUEUE_Param2Ptr(B3_Param1);
    /* Handelt es sich um ein Frame, das die DMachine erzeugt hat ? */
    if (X25MBu_GetMachine() == X25BBu_DMachine)
    {
        /* DMachine soll Frame bearbeiten */
        X25Dm_DlDataConf();
        return;
    }
    /* Das bestÑtigte Frame aus der SendeListe entfernen */
    /* Capi noch nicht informiert, da Remote bestÑtigen mu·. */
    MEM_SubFree(NULL, X25MBu_ListeRemove(&X25VPm_TxList, X25Bu_Buffer));
}
/*-------------------------------------------------------------------------*\
 * Sind im Zustand FlowControl. Haben CallReq/IncomingCall durch
 * CallAccept geschafft. Es existiert ein DMACHINE. Ausserdem wurde ein
 * DATA_IND empfangen.
\*-------------------------------------------------------------------------*/
static void X25Pm_TransferState4DataInd(void)
{
    switch (X25VSc_PaketTyp)
    {
        case X25C_ClearReqInd :
            if (X25VRm_ChannelIsPvc)
            {
                return;
            }
            /* Sende Conf. */
            X25MSd_ClearConf();
            if (X25VSd_Success)
            {
                /* Freigabe Resourcen von Pm, Dm und Capi, B2 informieren */
                X25Pm_DestroyCurrentMachine(TRUE);
            }
            return;
        case X25C_Data :
        case X25C_Rr :
        case X25C_Rnr :
        case X25C_Rej :
        case X25C_ResetConf :
        case X25C_ResetReqInd :
        case X25C_Interrupt :
        case X25C_InterruptConf :
            /* Aufgabe der DMachine. Sie soll die Ressourcen verwalten */
            X25Dm_DlDataInd();
            /* Mitteilung an Caller: KEINE B2-ANSWER */
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(T90)
static void X25Pm_PendingT90DataReqToDMachine
       (B3_T90PendingDataB3ReqParams *Anker)
{
    B3_T90PendingDataB3ReqParams  *T90Element;
    USHORT                        Message;
    int32                         Param1;
    int32                         Param2;

    Message = B3_Msg.Msg;
    Param1 = B3_Param1;
    Param2 = B3_Param2;
    for (;;)
    {
        T90Element = LI_RemoveFirst(Anker);
        if (T90Element == NULL)
        {
            B3_Param1 = Param1;
            B3_Param2 = Param2;
            B3_Msg.Msg = Message;
            return;
        }
        B3_Msg.Msg = NL_DATA_REQ;
        B3_Param1 = T90Element->P1;
        X25Dm_NlDataReq();
        MEM_SubFree(NULL, T90Element);
    }
}
#endif /* defined(T90) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Pm_DataIndEstablishCallInNonDMachine
       (X25T_NcpiTestMode    NcpiTestMode)
{

    assert(! X25VRm_ChannelIsPvc);
    if ( X25Pm_CheckFacilityToMaxValues(&X25VSc_Facility, NcpiTestMode)
         != INF_NoError
       )
    {
        X25Pm_SendClearReqChangeState();
        return;
    }
    /* Capi wird bald nach dem Ncpi fragen, deshalb Ablage */
    X25Pm_StoreRemoteNcpi();
    /* Setzte WindowSize und PaketSize */
    X25Pm_OverwritePmLocalFacilitys(&X25VSc_Facility);
    if (X25VPm_State == X25BPm_StateWaitCallAccept)
    {
        /* Remote akzeptierte den CallReq. Erzeuge DMachine */
        X25Dm_InitMachine();
        /* Zustand FlowControl */
        X25VPm_State = X25BPm_StateToDMachine;
#       if defined(T90)
        if (X25VRm_Protokoll == X25CRm_T90)
        {
            X25VRm_Protokoll = X25CRm_X25;
            X25Pm_PendingT90DataReqToDMachine(&B3_T90PendingConf);
            X25Pm_PendingT90DataReqToDMachine(&B3_T90PendingReq);
            return;
        }
#       endif
        /* Capi von der erfolgreichen Aktivierung informieren */
        X25Qu_ToCapi(NL_ESTABLISH_IND, X25VPm_Ncci, 0);
    }
    else
    {
        if (X25VRm_Protokoll == X25CRm_AvmFritzServer)
        {
            X25VPm_State = X25BPm_StateWaitCapiAccept;
            X25Qu_ToCapi(NL_T90SWITCH_IND, X25VPm_Ncci, 1);
            return;
        }
#       if defined(T90)
        if (X25VRm_Protokoll == X25CRm_T90)
        {
            X25VPm_State = X25BPm_StateWaitCapiAccept;
            X25Pm_NlEstablishResp();
            X25VRm_Protokoll = X25CRm_X25;
            X25Pm_PendingT90DataReqToDMachine(&B3_T90PendingConf);
            X25Pm_PendingT90DataReqToDMachine(&B3_T90PendingReq);
            return;
        }
#       endif
        /* Gehe in den Zustand X25BPm_StateWaitCallAccept */
        /* == Capi soll Okay geben */
        X25VPm_State = X25BPm_StateWaitCapiAccept;
        /* Capi die EstablishInd mitteilen. */
        X25Qu_ToCapi(NL_ACTIVATE_IND, X25VPm_Ncci, 0);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Pm_DataIndNonDMachine(void)
{
    if (X25VRm_ChannelIsPvc)
    {
        X25VPm_State = X25BPm_StateToDMachine;
        X25Pm_TransferState4DataInd();
        return;
    }
    switch (X25VSc_PaketTyp)
    {
        case X25C_CallConnectedAccepted :
            if (X25VPm_State == X25BPm_StateWaitCallAccept)
            {
                X25Pm_DataIndEstablishCallInNonDMachine
                (X25C_TestWithCapiNcpi);
                return;
            }
            /* Kein Break. Weiter mit <X25C_CallReq_IncomingCall>. */
        case X25C_CallReq_IncomingCall :
            if (X25VPm_State == X25BPm_StateWaitCapiAccept)
            {
                /* An Capi wurde schon der CallReq gesendet. Warten noch */
                /* immer auf Antwort */
                return;
            }
            X25Pm_DataIndEstablishCallInNonDMachine(X25C_TestWithMaxNcpi);
            return;
        case X25C_ClearConf :
            if (X25VPm_State != X25BPm_StateWaitClearConf)
            {
                return;
            }
            /* Kein Break. Wird jetzt behandelt wie X25C_ClearReqInd im */
            /* Zustand X25BPm_StateWaitClearConf */
        case X25C_ClearReqInd :
            /* State                          Action */
            /* X25BPm_StateUnknown          : Sende Conf. obwohl "CLEARED". */
            /* X25BPm_StateWaitDlReleaseInd : Sende Conf. obwohl "CLEARED". */
            /* X25BPm_StateWaitClearConf    : Kollision; PMachine zerstîren */
            /* X25BPm_StateWaitCallAccept   : Pm zerstîren, Cnf senden */
            if (X25VPm_State != X25BPm_StateWaitClearConf)
            {
                X25MSd_ClearConf();
                if ( (! X25VSd_Success)
                     || IsAnyBit1( X25VPm_State,
                                   X25BPm_StateUnknown
                                   | X25BPm_StateWaitDlReleaseInd
                                 )
                   )
                {
                    return;
                }
            }
            /* Freigabe Resourcen von Pm, Dm und Capi, informieren */
            X25Pm_DestroyCurrentMachine
            (X25VPm_State != X25BPm_StateWaitClearConf);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_NlEstablishResp(void)
{
    if (X25VPm_State != X25BPm_StateWaitCapiAccept)
    {
        return;
    }
    if (! X25VRm_ChannelIsPvc)
    {
        /* Es besteht die Mîglichkeit, das Capi jetzt ein Ncpi hat. */
        X25Pm_GetLocalNcpiFromCapi((NCCI) B3_Param1);
        /* Capi akzeptiert ein NL_ACTIVATE_IND. Sende CallAccept */
        X25MSd_CallAccept();
    }
    else
    {
        X25VSd_Success = TRUE;
    }
    if (X25VSd_Success)
    {
        X25VPm_State = X25BPm_StateToDMachine;
        X25Dm_InitMachine();
        if (X25VRm_Protokoll == X25CRm_AvmFritzServer)
        {
            X25VRm_Protokoll = X25CRm_X25;
            return;
        }
#       if defined(T90)
        if (X25VRm_Protokoll != X25CRm_T90)
#       endif /* defined(T90) */
        {
            X25Qu_ToCapi(NL_ESTABLISH_IND, X25VPm_Ncci, 0);
        }
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_NlReadyReq(void)
{
    if (X25VPm_State == X25BPm_StateToDMachine)
    {
        /* Aufgabe der DMachine */
        X25Dm_NlReadyReq();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_NlResetReq(void)
{
    if (X25VPm_State == X25BPm_StateToDMachine)
    {
        /* Aufgabe der DMachine */
        X25Dm_NlResetReq();
        return;
    }
    /* Capi soll Ressourcen freigeben. */
    X25Qu_ToCapi(NL_RESET_IND, B3_Param1, 3);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_DlDataInd(void)
{
    /* Handle zur Adresse machen und das Paket scannen. Bei Fehler, */
    /* Diagnose senden. */
    X25Pm_ScanHandle();
    /* Lieferte der Scanner Error */
    if (X25VSc_ScanError == X25CSc_Okay)
    {
#       if MDebug_X25X31PmDataInd || MDebug_HistoryAfterLoading
        MMd_X25X31PmDataInd();
#       endif /* MDebug_X25X31PmDataInd || MDebug_HistoryAfterLoading */
        if (X25VPm_State == X25BPm_StateToDMachine)
        {
            X25Pm_TransferState4DataInd();
        }
        else
        {
            X25Pm_DataIndNonDMachine();
        }
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_NlDataReq(void)
{
    switch (X25VPm_State)
    {
        case X25BPm_StateToDMachine :
            /* Aufgabe der DMachine */
            X25Dm_NlDataReq();
            return;
        case X25BPm_StateWaitCallAccept :
        case X25BPm_StateWaitCapiAccept :
#           if defined(T90)
            if (X25VRm_Protokoll == X25CRm_T90)
            {
                B3_RememberT90PendingReq(B3_Param1, B3_Param2);
            }
            return;
#           endif /* defined(T90) */
            /* Kein break. Weiter mit <default> */
        case X25BPm_StateUnknown :
        case X25BPm_StateWaitClearConf :
        case X25BPm_StateWaitDlReleaseInd :
        default :
            X25Qu_ToCapi(NL_INVAL_DATA_CONF, B3_Param1, 0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_NlReleaseReq(void)
{
    if (X25VRm_ChannelIsPvc)
    {
        X25Pm_DestroyCurrentMachine(TRUE);
        return;
    }
    if ( IsAnyBit1( X25VPm_State, X25BPm_StateWaitCapiAccept
                                  | X25BPm_StateWaitCallAccept
                                  | X25BPm_StateToDMachine
                  )
       )
    {
        X25Pm_SendClearReqChangeState();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Pm_NlEstablishReq(void)
{
    if (X25VRm_ChannelIsPvc)
    {
        X25Dm_InitMachine();
        X25VPm_State = X25BPm_StateToDMachine;
        X25Qu_ToCapi(NL_ESTABLISH_IND, X25VPm_Ncci, 0);
        return;
    }
    /* Sende Aufbauwunsch auf logischem Kanal */
    X25MSd_CallReq();
    if (X25VSd_Success)
    {
        /* Wunsch konnte gesendet werden -> Zustand */
        /* X25BPm_StateWaitCallAccept: Warte auf RemoteConf */
        X25VPm_State = X25BPm_StateWaitCallAccept;
    }
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25PMAC_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
