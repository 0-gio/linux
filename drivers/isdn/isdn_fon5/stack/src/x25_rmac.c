/*---------------------------------------------------------------------------*\

 * $Id: x25_rmac.c 1.39 2006/02/16 18:00:46Z strevisany Exp $

 * $Log: x25_rmac.c $
 * Revision 1.39  2006/02/16 18:00:46Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.38  2004/10/21 14:16:40Z  strevisany
 * - Warning beseitigt -> int32 sollte bei 64Bit auch unsigned sein!
 * Revision 1.37  2004/10/15 08:25:15Z  JGlagau
 * -MP: assert bei 64-Bit Umgebung
 * Revision 1.36  2003/03/18 14:58:22Z  Mplein
 * -MP: DLDeaktReq in B3 mit aktuellen Ncci (B3_GetNcci)
 *      B2 setzt Ncci=NO_NCCI bei DlAktReq. (Betrifft: jede Karte)
 *      Problem war: T1, passiv (Mail mit Hr. Klein/Syborg.de)
 *      Aufbau 30 Kan‰le
 *      Abbau 30 Kan‰le
 *         bevor ConnectB3ActiveResp mit DlEstablishReq(Ncci) in B2
 *      Noch kein Ncci in B2 bekannt, aber ReleaseInd(BadNcci)->B3
 * Revision 1.35  2002/06/11 09:57:15Z  hjortmann
 *
 * --- Added comments ---  hjortmann [2002/06/11 09:59:05Z]
 * - MP/HJO: NCCIAlloc Kollision behandeln
 * Revision 1.34  2001/01/23 10:18:30Z  HJOrtmann
 * - MP: T.90 Bugfix, textueller Rundumschlag
 * Revision 1.33  2000/07/10 14:22:58Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.32  2000/03/13 09:25:23Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.31  2000/03/10 13:38:21Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.30  1999/11/30 13:42:28Z  HJOrtmann
 * - MP: DataConf Ressourcen freigeben, auch wenn B2 schon tot
 * Revision 1.29  1999/09/06 13:10:53Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.28  1998/11/20 13:26:11  HJOrtmann
 * - MP: Behandlung neues B3Protokoll FritzServer (X.25/Nul)
 * Revision 1.27  1998/11/11 16:14:23  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.26  1998/05/15 07:27:10  HJOrtmann
 * - HJO: #defined(X31) vergessen
 * Revision 1.25  1998/05/14 08:47:53  HJOrtmann
 * - HJO/MP: erweiterte MDebugMˆglichkeiten (X.31/X.25)
 * Revision 1.24  1998/05/14 07:30:42  HJOrtmann
 * - HJO/MP: X.31 Problem DEAKT entsch‰rft (sendet DISC)
 * Revision 1.23  1998/05/06 10:12:36  HJOrtmann
 * - MP: X.25 ¸berlappender Aufbau (Anwendung / X.75) gefixed
 * Revision 1.22  1998/03/02 17:15:24  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.21  1998/02/23 09:08:01  HJOrtmann
 * - HJO/MP: X.25/T.90 Resourcenverwaltung bei Abbau
 * Revision 1.20  1998/02/02 14:41:15  HJOrtmann
 * - MP: mal wieder editorisch rumgequast...
 * Revision 1.19  1998/01/16 15:26:11  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.18  1997/11/24 08:50:40  HJOrtmann
 * - HJO/MP: T70/T90 Fehler behoben
 * Revision 1.17  1997/06/03 14:25:08  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.16  1997/04/24 12:45:33  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.15  1997/03/14 14:49:03  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.14  1997/01/30 17:42:32  HJORTMANN
 * - HJO: second try...
 * Revision 1.13  1997/01/30 15:00:06  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.12  1996/12/20 11:19:28  HJORTMANN
 * - HJO: T.90 Fehler (NCCI Zustand) beseitigt
 * Revision 1.11  1996/12/12 12:55:19  HJORTMANN
 * - HJO: NCCI mit States versehen (fÅr Auf/Abbau), damit B-Kanal-Zuordnung
 *        eindeutig bleibt
 * Revision 1.10  1996/10/29 18:11:06  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.9  1996/10/18 14:31:53  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.8  1996/10/10 18:22:12  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.7  1996/09/30 10:14:55  HJORTMANN
 * - HJO: INVAL_DATA_CONFs bis zum CAPI, aber nicht zur Anwendung!
 * Revision 1.6  1996/09/27 10:44:29  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.5  1996/09/05 12:06:52  HJORTMANN
 * - HJO/JOSH: Parameter ApplId wurde bei NCCIAlloc nicht benutzt
 * Revision 1.4  1996/07/18 16:40:01  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.3  1996/05/21 18:59:15  HJORTMANN
 * - HJO: UnterstÅtzung von Reason(B3) nach CAPI 2.0
 * Revision 1.2  1996/04/29 14:51:15  HJORTMANN
 * -HJO: Testausgaben an Standard angepasst
 * Revision 1.1  1996/03/08 16:22:17  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#if defined(X25)

/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#include "x25.h"
#include "x25_rmac.h"
#include "x25_send.h"
#include "x25_queu.h"
#include "bitmacro.h"
#include "bdata.h"
#include "b3_mgt.h"
#include "debug.h"
#include "mdebug.h"
#include "b3_hdl.h"
/*-------------------------------------------------------------------------*\
 * Zeiger auf die aktuelle/erste X25-RMachine (falls selektiert)
\*-------------------------------------------------------------------------*/
X25TRm_ChanInfo              *X25Rm_Current;
/*-------------------------------------------------------------------------*\
 * NOTWENDIGE FORWARD-REFERENZEN
\*-------------------------------------------------------------------------*/
static void X25Rm_MessageVerteiler(void);
/*-------------------------------------------------------------------------*\
 * Auf die CapiMessages NL_ESTABLISH_REQ, NL_RELEASE_REQ NL_DATA_REQ und
 * NL_DATA_CONF wird die entsprechende BestÑtigung (mit Cause) gesendet.
\*-------------------------------------------------------------------------*/
void X25Rm_SendResponse(void)
{
    switch (B3_Msg.Msg)
    {
        case NL_ESTABLISH_REQ :
        case NL_RELEASE_REQ :
            B3_NCCISetInRelease((NCCI) B3_Param1);
            X25Qu_ToCapi(NL_RELEASE_IND, B3_Param1, 3);
            return;
        case NL_DATA_REQ :
            X25Qu_ToCapi(NL_DATA_CONF, B3_Param1, 0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * Freigabe aller vom IRQ allozierten Frames, die noch nicht verarbeitet
 * sind.
\*-------------------------------------------------------------------------*/
static void X25Rm_ClearRxList(void)
{
    for (;;)  /* EndlosLoop */
    {
        /* Erstes Frame aus der Empfangsliste der RMachine */
        X25Bu_Buffer = X25MBu_ListeRemoveFirst(&X25VRm_RxList);
        if (X25Bu_Buffer == NULL)
        {
            return;
        }
        /* Senden entsprechender Response fÅr Ressourcenfreigabe */
        X25Qu_ToLayerDl(DL_READY_REQ, (B3DATA) (void __far *)X25Bu_Buffer, 0);
        if ( (X25VBu_MsgLength >= X25CSc_MinPaketSize)
             && (! X25MSc_NoDataFrame(X25VBu_Msg))
           )
        {
            /* Senden entsprechender Response fÅr Ressourcenfreigabe */
            X25Qu_ToCapi(NL_INVAL_DATA_IND, X25VBu_BDataHandle, 0);
        }
        MEM_SubFree(NULL, X25Bu_Buffer);
    }
}
/*-------------------------------------------------------------------------*\
 * Freigabe der SendeFrames, die noch nicht bestÑtigt sind
\*-------------------------------------------------------------------------*/
static void X25Rm_ClearTxList(void)
{
    /* Jeweils erstes Frame aus der <X25VRm_TxWaitConfList>-Liste. */
    while ( (X25Bu_Buffer = X25MBu_ListeRemoveFirst(&X25VRm_TxWaitConfList))
            != NULL
          )
    {
       /* Speicherfreigabe. <Conf> erfolgte schon an Capi bzw. unnîtig. */
       MEM_SubFree(NULL, X25Bu_Buffer);
    }
    /* Jeweils erstes Frame aus der Sendeliste der RMachine. */
    while ((X25Bu_Buffer = X25MBu_ListeRemoveFirst(&X25VRm_TxList)) != NULL)
    {
        /* Speicherfreigabe */
        MEM_SubFree(NULL, X25Bu_Buffer);
    }
}
/*-------------------------------------------------------------------------*\
 * Reinitialisiert aktuellen B3-Kanal
 * Nur nach X25Rm_Init aufrufen. Es werden alle X25-Ressourcen
 * (D, P, R-Machinen) freigegeben und ein X25Rm_InitRxListAndState
 * ausgefÅhrt
\*-------------------------------------------------------------------------*/
static void X25Rm_ReInit(void)
{
    /* Freigabe aller vom IRQ allozierten Frames, die noch nicht */
    /* verarbeitet sind. */
    X25Rm_ClearRxList();
    /* Freigabe der SendeFrames, die noch nicht bestÑtigt sind */
    X25Rm_ClearTxList();
    /* PMachine soll Ressourcen freigeben und sich zerstîren */
    X25Pm_DestroyAllMachines();
    /* Ressourcenfreigabe und Capi-Informieren Åber alle Pending Events */
    X25Ev_ClearPendingEvents(&X25VRm_PendingEvents);
    /* Initialisiere den Teil der RMachine der X25 lokal ist */
    X25Rm_InitRxListAndState(X25VRm_ChanId);
    /* Pending Ncpis freigeben */
    X25Rm_ClearAllPendingNcpi();
}
/*-------------------------------------------------------------------------*\
 * Den zuletzt empfangenen Ncpi zurÅckliefern oder lîschen.
 * Liefert "", wenn kein Ncpi empfangen oder Ncci/Bchan nicht existiert.
 * Liefert NULL, wenn gelîscht wurde.
 * Liefert Adresse auf DEFAULT-PASCAL-String, der dann dem Ncpi entspricht.
\*-------------------------------------------------------------------------*/
BYTE *X25Rm_GetLastRemoteNcpi
     ( BCHAN                 BChan,
       NCCI                  Ncci,
       BOOL                  Destroy
     )
{
    /* Selektiere die RMachine */
    X25Rm_Current = X25Rm_SelectRMachine(BChan);
    /* Suche die PMachine, die den Ncci enthÑlt */
    if (! X25Pm_SelectMachineWithNcci(Ncci))
    {
        /* Signalisiere, kein Ncpi */
        return (BYTE *) "";
    }
    if (Destroy)
    {
        /* MEM_SubFree wird auch mit (X25VPm_RemoteNcpi == NULL) fertig */
        MEM_SubFree(NULL, X25VPm_RemoteNcpi);
        /* Lîsche Pointer */
        X25VPm_RemoteNcpi = NULL;
    }
    if (X25VPm_RemoteNcpi == NULL)
    {
        /* Signalisiere, kein Ncpi empfangen*/
        return (BYTE *) "";
    }
    X25VPm_RemoteNcpi[X25CSc_NcpiOffsetDBitUsage] = X25VRm_DBitUsage;
    X25VPm_RemoteNcpi[X25CSc_NcpiOffsetLgcn] = (BYTE)
                                               (X25VRm_ChannelNumber >> 8);
    X25VPm_RemoteNcpi[X25CSc_NcpiOffsetLcnNr] = (BYTE)
                                                X25VRm_ChannelNumber;
    /* Adresse auf DEFAULT-PASCAL-String, mit dem Ncpi */
    return (BYTE *) X25VPm_RemoteNcpi;
}
/*-------------------------------------------------------------------------*\
 * Freigabe eines Frames auf Capi und X25-Ebene
\*-------------------------------------------------------------------------*/
static void X25Rm_DlInvalDataInd(void)
{
    /* B3_Param1 in Adresse umwandeln */
    X25Bu_Buffer = (X25TBu_Buffer *) QUEUE_Param2Ptr(B3_Param1);
    /* Aus der Empfangsqueue entfernen */
    if (X25MBu_ListeRemove(&X25VRm_RxList, X25Bu_Buffer) == X25Bu_Buffer)
    {
        if (X25VBu_BDataHandle != UNDEF_BDATA)
        {
            /* Capi informieren, das Buffer alloziert wurde, der nicht */
            /* mehr gebraucht wird (z.B. Schrottdaten) */
            X25Qu_ToCapi(NL_INVAL_DATA_IND, X25VBu_BDataHandle, 0);
        }
        /* Ressource nicht mehr benîtigt */
        MEM_SubFree(NULL, X25Bu_Buffer);
        /* Da DL_INVAL_DATA_IND, braucht Ebene 2 nicht informiert zu werden */
    }
}
/*-------------------------------------------------------------------------*\
 * Es erfolgt eine öberprÅfung, ob der Åbergebene ChannelNumber ausserhalb
 * der durch Lic, Hic, Ltc, Htc, Loc, Hoc definierten Wertebereiche liegt.
 * Bei dem ChannelNumber handelt es sich um einen empfangenen Lcn/Lgcn.
 * Es wird davon ausgegangen, das nicht alle Ranges den Wert 0 haben.
 * Es wird nicht ÅberprÅft, ob Lcn/Lgcn bereits vergeben.
 * Es werden auch Lcn aus dem Intervall [Loc, Hoc] als korrekt akzeptiert.
\*-------------------------------------------------------------------------*/
static BOOL X25Rm_IncomingChannelNumberOutOfRange
       (X25TBu_ChannelNumber ChannelNumber)
{
    /* Ist der empfangene ChannelNumber im Intervall [LIC, HIC] ? */
    if ((X25VRm_Lic <= ChannelNumber) && (ChannelNumber <= X25VRm_Hic))
    {
        /* Dann ChannelNumber nicht ausserhalb des erlaubten Intervalles. */
        return FALSE;
    }
    /* ChannelNumber nicht im Intervall [LIC, HIC]. Teste ob im */
    /* Interval [LTC, HTC] */
    if ((X25VRm_Ltc <= ChannelNumber) && (ChannelNumber <= X25VRm_Htc))
    {
        /* ChannelNumber nicht ausserhalb des erlaubten Intervalles. */
        return FALSE;
    }
    /* Die folgende Abfrage ist gegen das X25-Protokoll. Aber in dieser */
    /* Implementierung wird auch dann ein ankommender ChannelNumber als */
    /* gÅltig befunden, wenn er im Intervall [LOC, HOC] ist. */
    return (ChannelNumber < X25VRm_Loc) || (ChannelNumber > X25VRm_Hoc);
}
/*-------------------------------------------------------------------------*\
 * Test ob PMachine mit ChannelNumber existiert mu· vorher geschehen sein.
\*-------------------------------------------------------------------------*/
static void X25Rm_TryToCreateNewPMachine(void)
{
    NCCI                     Ncci;

    /* Darf ChannelNumber eine neue PMachinen erzeugen ? Befindet er sich */
    /* innerhalb der Lic,Hic,....-Breiche. */
    if (X25Rm_IncomingChannelNumberOutOfRange(X25VSc_ChannelNumber))
    {
        /* ChannelNumber bei bestem willen nicht zu verarbeiten. Capi hat */
        /* diesen ChannelNumber komplett ausgeschlossen */
        X25MSd_Diagnostic(X25CBu_NoMoreLcnDiag);
        return;
    }
    if ( (X25VRm_Protokoll == X25CRm_AvmFritzServer)
#        if defined(T90)
         || (X25VRm_Protokoll == X25CRm_T90)
#        endif /* defined(T90) */
       )
    {
        Ncci = B3_NCCIGet(X25VRm_ChanId);
    }
    else
    {
        /* Von Capi ein NCCI fÅr den Incoming ChannelNumber anfordern. */
        Ncci = B3_NCCIAlloc(X25VRm_ChanId, TRUE);
    }
    if (Ncci == NO_NCCI)
    {
        /* ChannelNumber bei Erzeugen einer PMachine reserviert -> */
        /* Freigabe entfÑllt */
        X25MSd_Diagnostic(X25CBu_NoMoreLcnDiag);
        return;
    }
    /* PMachine erzeugen */
    if (X25Pm_CreateMachine(X25VSc_ChannelNumber, Ncci))
    {
        /* PMachine soll Frame verarbeiten */
        X25Pm_DlDataInd();
        return;
    }
    /* NCCI wieder freigeben */
    B3_NCCIFree(Ncci);
    /* Diagnosepaket an Remote */
    X25MSd_Diagnostic(X25CBu_NoMoreLcnDiag);
    return;
}
/*-------------------------------------------------------------------------*\
 * Establish in B2 erfolgt  u n d  Restart-Phase abgeschlossen
 * Jetzt kînnen P-Machinen erzeugt werden bzw. vorhanden/sein
 * Hier werden nur DL_DataInd behandelt.
\*-------------------------------------------------------------------------*/
static void X25Rm_ConnectedState1Data(void)
{
    switch (X25VSc_PaketTyp)
    {
        case X25C_RestartReqInd :
            /* Reinitialisiert die RMachine. (Ressourcen von Rm, Pm, Dm */
            /* freigeben) */
            X25Rm_ReInit();
            /* Sind sofort im Zustand Ready (ReInit Åberschreibt State) */
            X25VRm_State = X25CRm_StateRestarted;
            /* Ergebnis ob Restart-Conf gesendet wurde, ist egal */
            X25MSd_RestartConf(X25VSc_DiagField);
            return;
        case X25C_RestartConf :
            /* RestartConf abfangen, damit nicht default-switch. */
        case X25C_Diagnostic :
        case X25C_RegistrationReq :
        case X25C_RegistrationConf :
            /* Not supported */
            return;
    }
    /* PMachine selektieren */
    if (X25Pm_SelectMachineWithChannelNumber(X25VSc_ChannelNumber))
    {
        /* Wenn PMachine existiert, dann darf es kein Incoming Call sein. */
        if (X25VSc_PaketTyp == X25C_CallReq_IncomingCall)
        {
            X25MSd_Diagnostic(X25CBu_PaketNotAllowedDiag);
            return;
        }
        /* PMachine soll Frame verarbeiten */
        X25Pm_DlDataInd();
        return;
    }
    switch (X25VSc_PaketTyp)
    {
        case X25C_CallReq_IncomingCall :
        case X25C_CallConnectedAccepted :
        case X25C_ClearReqInd :
        case X25C_ClearConf :
            X25Rm_TryToCreateNewPMachine();
            return;
    }
}
/*-------------------------------------------------------------------------*\
 * WÑhrend des Wartens auf die Restart-Confirmation wurde ein DL_DATA_IND
 * empfangen.
 * Durch den "quasi rekursiven" Aufruf der RMachine ist der
 * EintrittsZustand dieser ELOP ggf. ungleich dem Austrittszustand. Folglich
 * sollte der Caller danach nicht mehr von der GÅltigkeit seiner temporÑren
 * Daten ausgehen und die aktuelle RMachine verlassen
 * Im State X25CRm_StateWaitB2Activ darf diese Funktion NICHT aufgerufen
 * werden
\*-------------------------------------------------------------------------*/
static void X25Rm_WaitRestartReqConfData(void)
{
    switch (X25VSc_PaketTyp)
    {
        case X25C_RestartReqInd :
            /* Bei Kollision erhÑlt Remote eigene RestartReq. Das Remote- */
            /* RestartReq wird als Antwort auf eigenes Req gewertet. */
            if (X25VRm_State == X25CRm_StateB2Dead)
            {
                X25MSd_RestartConf(0);
                /* Damit <case X25C_RestartConf> nicht sofort returned, */
                /* den State auf etwas ungleich <X25CRm_StateB2Dead>. */
                X25VRm_State = X25CRm_StateWaitRestartConf;
            }
            /* Weiter mit <X25C_RestartConf> */
        case X25C_RestartConf :
            if (X25VRm_State == X25CRm_StateB2Dead)
            {
                return;
            }
            /* Das war die BestÑtigung, auf die gewartet . */
            /* Wechsel Zustand Verbindung B3 aufgebaut */
            X25VRm_State = X25CRm_StateRestarted;
            /* Alle Pending Events verarbeiten */
            while (Liste_IsNotEmpty(X25VRm_PendingEvents))
            {
                /* Ersten PendingEvent restaurieren und Memory freigeben. */
                X25Ev_DeQueueEvent(&X25VRm_PendingEvents);
                /* Die aktuelle RMachine mit dem ersten Event aufrufen. */
                X25Rm_MessageVerteiler();
                /* Mîglicherweise hat der vorherige Aufruf der RMachine */
                /* einige Message aus der Liste extrahiert. Dann ist die */
                /* Liste etwas leerer. */
            }
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_NlResetReq(void)
{
    if (X25VRm_State == X25CRm_StateRestarted)
    {
        /* Ermittle die PMachine anhand des Ncci = B3_Param1. */
        if (X25Pm_SelectMachineWithNcci((NCCI) B3_Param1))
        {
            /* PMachine gefunden. Soll Message weiterverarbeiten */
            X25Pm_NlResetReq();
            return;
        }
    }
    /* Capi soll seine Ressourcen freigeben kînnen. */
    X25Qu_ToCapi(NL_RESET_IND, B3_Param1, 3);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlEstablishInd(void)
{
    if (X25VRm_State != X25CRm_StateWaitB2Activ)
    {
        return;
    }
    X25MSd_RestartReq(0);
    if (X25VSd_Success)
    {
        /* Warten, das die B2-Verbindung zustande kommt. */
        X25VRm_State = X25CRm_StateWaitRestartConf;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_NlEstablishReq(void)
{
    X25TBu_ChannelNumber     ChannelNumber;

    switch (X25VRm_State)
    {
        case X25CRm_StateRestarted :
            /* PMachine mit Capi-Ncci(B3_Param1) darf noch nicht existieren */
            if (X25Pm_SelectMachineWithNcci((NCCI) B3_Param1))
            {
                /* PMachine mit NCCI existiert schon */
                X25Rm_SendResponse();
                return;
            }
            if (X25VRm_ChannelIsPvc)
            {
                ChannelNumber = X25VRm_ChannelNumber;
            }
            else
            {
                /* Freier ChannelNumber suchen (noch nicht reservieren) */
                ChannelNumber = X25Pm_FindFreeChannelNumber();
                if (ChannelNumber == X25CRm_ChannelNumber)
                {
                    /* KEIN ChannelNumber mehr frei */
                    X25Rm_SendResponse();
                    return;
                }
            }
            /* Erzeugen neue PMachine (ChannelNumber bekannt, */
            /* Ncci = B3_Param1) */
            if (X25Pm_CreateMachine(ChannelNumber, (NCCI) B3_Param1))
            {
                /* Neue PMachine existiert. Jetzt ChannelNumber reserviert */
                /* PMachine soll EstablishReq bearbeiten und Capi */
                /* zur gegebenen Zeit informieren. */
                X25Pm_NlEstablishReq();
                return;
            }
            /* Ressourcen fÅr neue PMachine fehlen. ChannelNumber nicht */
            /* reserviert, braucht nicht freigegeben zu werden */
            X25Rm_SendResponse();
            return;
       default :
            if (! X25Ev_QueueEvent(&X25VRm_PendingEvents))
            {
                /* Capi soll seine Ressourcen freigeben kînnen. */
                X25Rm_SendResponse();
                return;
            }
            if (X25VRm_State == X25CRm_StateB2Dead)
            {
                /* RMachine ist DTE, da sie die aufbauende ist */
                X25VRm_DceDte = X25CRm_IsDte;
                /* Zustand : Warten auf B2-Activierung */
                X25VRm_State = X25CRm_StateWaitB2Activ;
#               if defined(T90)
                if (X25VRm_Protokoll == X25CRm_T90)
                {
                    /* Simulation des bereits erfolgten Aufbaus */
                    X25Rm_DlEstablishInd();
                    return;
                }
#               endif
                /* B2-Verbindung herstellen */
                X25Qu_ToLayerDl(DL_ESTABLISH_REQ, 0, 0);
            }
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_NlEstablishResp(void)
{
    switch (X25VRm_State)
    {
        case X25CRm_StateRestarted :
            /* Ermittle die PMachine anhand des Ncci = B3_Param1. */
            if (X25Pm_SelectMachineWithNcci((NCCI) B3_Param1))
            {
                /* PMachine gefunden. Soll Message weiterverarbeiten */
                X25Pm_NlEstablishResp();
            }
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_NlReleaseReq(void)
{
    switch (X25VRm_State)
    {
        case X25CRm_StateRestarted :
            /* Ermittle die PMachine anhand des Ncci = B3_Param1. */
            if (X25Pm_SelectMachineWithNcci((NCCI) B3_Param1))
            {
                /* PMachine gefunden. Soll Message weiterverarbeiten */
                X25Pm_NlReleaseReq();
                return;
            }
            /* Kein Break, weiter <X25CRm_StateB2Dead> */
        case X25CRm_StateB2Dead :
            break;
        case X25CRm_StateWaitRestartConf :
        case X25CRm_StateWaitB2Activ :
            if (X25Ev_QueueEvent(&X25VRm_PendingEvents))
            {
                return;
            }
            break;
    }
    /* Capi soll seine Ressourcen freigeben kînnen. */
    X25Rm_SendResponse();
}
/*-------------------------------------------------------------------------*\
 * Confirmation ausserhalb R1 empfangen. Freigabe der RMachine - Ressource.
 * PMachine + DMachine wird ignoriert, da noch nicht erzeugt.
 * Ggf. ist der Handle nicht mehr okay. Z.B. wenn B2 einen Handle
 * liefert, der durch ein Init bereits unwirksam ist.
\*-------------------------------------------------------------------------*/
static BOOL X25Rm_HandleDataConf(void)
{
    /* B3_Param1 in Adresse umwandeln */
    X25Bu_Buffer = (X25TBu_Buffer *) QUEUE_Param2Ptr(B3_Param1);
    /* Nur Conf der RMachine bearbeiten. P und D Machine existieren */
    /* noch nicht. */
    if (X25MBu_GetMachine() == X25BBu_RMachine)
    {
        /* Entferne Data-Paket aus der Sendequeue, falls vorhanden */
        if (Liste_Remove(&X25VRm_TxList, X25Bu_Buffer) != NULL)
        {
            /* Ressource nicht mehr benîtigt */
            MEM_SubFree(NULL, X25Bu_Buffer);
        }
        return TRUE;
    }
    /* Keine DataConf fÅr ein RMachinen-DataReq. Ist dieses Frame in der */
    /* <X25VRm_TxWaitConfList>-Liste ? Dann existiert die entsprechende */
    /* PMachine/DMachine nicht mehr. Also aus Liste entfernen ! */
    if (X25VBu_PmDmConfState == X25CBu_FindInRMachine)
    {
        if (Liste_Remove(&X25VRm_TxWaitConfList, X25Bu_Buffer) != NULL)
        {
            /* Ressource nicht mehr benîtigt */
            MEM_SubFree(NULL, X25Bu_Buffer);
            /* Keine Info an Capi, da dieses schon geschehen. */
        }
        return TRUE;
    }
    /* DataConf fÅr ein PMachinen/DMachinen-DataReq UND das Machine */
    /* existiert noch in der Machine. Indikation, da· keine RMACHINE-Conf. */
    return FALSE;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_NlDataReq(void)
{
    switch (X25VRm_State)
    {
        case X25CRm_StateRestarted :
            if (X25Pm_SelectMachineWithNcci(BDATA_GetNCCI(B3_Param1)))
            {
                /* PMachine gefunden. Soll Message weiterverarbeiten */
                X25Pm_NlDataReq();
                return;
            }
            break;
         case X25CRm_StateWaitRestartConf :
         case X25CRm_StateWaitB2Activ :
#           if defined(T90)
            if (X25VRm_Protokoll == X25CRm_T90)
            {
                B3_RememberT90PendingReq(B3_Param1, B3_Param2);
            }
            return;
#           endif /* defined(T90) */
            /* Kein break. Weiter mit <default> */
         case X25CRm_StateB2Dead :
         default :
            X25Qu_ToCapi(NL_INVAL_DATA_CONF, B3_Param1, 0);
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlDataConf(void)
{
    if (B3_Param2 != B3M_ConnectionIdentifier)
    {
        return;
    }
    /* Darf kein Handle aus der T70NL/T90-Machine sein. */
    /* Also nicht 0..B3_MAXHEADER. */
    assert ( ((int32) B3_Param1) > B3_MAXHEADER) ;
    
    switch (X25VRm_State)
    {
        case X25CRm_StateRestarted :
            /* Wenn RMachine-Ressource, dann freigeben */
            if (X25Rm_HandleDataConf())
            {
                return;
            }
            /* War keine RMachine-Confirmation. X25Bu_Buffer ist aktuell. */
            if ( X25Pm_SelectMachineWithChannelNumber
                 ( X25MSc_KonvertToChannelNumber
                   ( X25MSc_LcnFromBuffer(X25VBu_Msg),
                     X25MSc_LgcnFromBuffer(X25VBu_Msg)
                   )
                 )
               )
            {
                /* PMachine soll Conf bearbeiten */
                X25Pm_DlDataConf();
            }
            return;
        case X25CRm_StateWaitRestartConf :
        case X25CRm_StateWaitB2Activ :
        case X25CRm_StateB2Dead :
            /* Wenn RMachine-Ressource, dann freigeben */
            (void) X25Rm_HandleDataConf();
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlDataInd(void)
{
    /* Handle zur Adresse machen und das Paket scannen. Bei Fehler, */
    /* Diagnose senden. */
    X25Pm_ScanHandle();
#   if MDebug_X25X31RmDataInd || MDebug_HistoryAfterLoading
    MMd_X25X31RmDataInd();
#   endif /* MDebug_X25X31RmDataInd || MDebug_HistoryAfterLoading */
    /* B2 kann Ressourcen freigeben */
    X25Qu_ToLayerDl(DL_READY_REQ, B3_Param2, 0);
    /* Frame aus der Empfangsliste der RMachine extrahieren */
    if (X25MBu_ListeRemove(&X25VRm_RxList, X25Bu_Buffer) != X25Bu_Buffer)
    {
        return;
    }
    /* Annahme, das Frame soll nach Verarbeitung freigegeben werden. */
    X25Rm_FreeFrame = X25Bu_Buffer;
    /* Lieferte der Scanner Error */
    if (X25VSc_ScanError == X25CSc_Okay)
    {
        /* MP: QUICK HACK wg. overlapping Aufbau */
        if (X25VRm_State == X25CRm_StateWaitB2Activ)
        {
            X25VRm_State = X25CRm_StateB2Dead;
        }
        /* MP: QUICK HACK wg. overlapping Aufbau ENDE */
        switch (X25VRm_State)
        {
            case X25CRm_StateRestarted :
                X25Rm_ConnectedState1Data();
                break;
            case X25CRm_StateB2Dead :
            case X25CRm_StateWaitRestartConf :
                X25Rm_WaitRestartReqConfData();
                break;
        }
    }
    if (X25Rm_FreeFrame != NULL)
    {
        /* Buffer freigeben */
        MEM_SubFree(NULL, X25Rm_FreeFrame);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlAktInd(void)
{
    if (X25VRm_State != X25CRm_StateB2Dead)
    {
        return;
    }
    /* RMachine ist DCE, da Remote aufbaut (ggf. Kollison) */
    X25VRm_DceDte = X25CRm_IsDce;
    /* B2 hat Remote-B2-Verbindungsaufbauwunsch empfangen */
    /* B2-Verbindung herstellen */
    X25Qu_ToLayerDl(DL_ESTABLISH_REQ, 0, 0);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlAktReq(void)
{
    if (X25VRm_State != X25CRm_StateB2Dead)
    {
        /* Ressourcen freigeben und R-Machine reseten */
        X25Rm_ReInit();
    }
    /* Messages von D3 (Management-Funktionen des D-Kanals) */
    X25Qu_ToLayerDl(DL_AKT_REQ, B3_Param1, 0);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlReleaseInd(void)
{
#   if defined(T90)
    if (X25VRm_Protokoll == X25CRm_T90)
    {
        B3_FreeT90PendingDataReqs
        (&B3_T90PendingConf, NL_INVAL_DATA_CONF, FALSE);
        B3_FreeT90PendingDataReqs
        (&B3_T90PendingReq, NL_INVAL_DATA_CONF, FALSE);
    }
#   endif /* defined(T90) */
    if (X25VRm_State != X25CRm_StateB2Dead)
    {
        /* Ressourcen freigeben und R-Machine reseten */
        X25Rm_ReInit();
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_NlReadyReq(void)
{
    if (X25VRm_State == X25CRm_StateRestarted)
    {
        X25Bu_Buffer = (X25TBu_Buffer *) QUEUE_Param2Ptr(B3_Param1);
        if (X25Pm_SelectMachineWithNcci(X25VBu_Ncci))
        {
            /* PMachine gefunden. Soll Message weiterverarbeiten */
            X25Pm_NlReadyReq();
        }
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlDeaktReq(void)
{
    NCCI                     Ncci;

#   if defined(T90)
    if (X25VRm_Protokoll == X25CRm_T90)
    {
        B3_FreeT90PendingDataReqs
        (&B3_T90PendingConf, NL_INVAL_DATA_CONF, FALSE);
        B3_FreeT90PendingDataReqs
        (&B3_T90PendingReq, NL_INVAL_DATA_CONF, FALSE);
    }
#   endif /* defined(T90) */
    /* Von Ebene 2 wird im Zustand <X25CRm_StateRestarted> und */
    /* <X25CRm_StateWaitRestartConf> ein <DL_RELEASE_IND> erwartet. */
    if (X25VRm_State == X25CRm_StateWaitB2Activ)
    {
        /* Ressourcen freigeben und R-Machine reseten */
        X25Rm_ReInit();
    }
    /* Messages von D3 (Management-Funktionen des D-Kanals) */
#   if defined(X31)
    if ( (X25VRm_State != X25CRm_StateB2Dead)
         && (ChM_IsMixChan(X25VRm_ChanId))
       )
    {
        X25Qu_ToLayerDl(DL_RELEASE_REQ, 0, 0);
    }
#   endif /* defined(X31) */
    Ncci = B3_NCCIGet(B3_BChan);
    if (Ncci == NO_NCCI)
    {
        Ncci = B3_NCCI_NOT_ALLOCATED;
    }
    X25Qu_ToLayerDl(DL_DEAKT_REQ, Ncci, 0);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_CRFreeReq(void)
{
    /* Messages von CAPI (NCCI Freigabe) werden Åber B2 geschleusst */
    X25Qu_ToLayerDl(DL_CR_FREE_REQ, B3_Param1, 0);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_CRFreeInd(void)
{
    /* Messages von B2 (NCCI Freigabe) werden nach CAPI geschleusst */
    X25Qu_ToCapi(NL_CR_FREE_IND, B3_Param1, 0);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_DlResetInd(void)
{
    if (X25VRm_State != X25CRm_StateB2Dead)
    {
        /* B2 soll Reset durch Release ausfÅhren */
        X25Qu_ToLayerDl(DL_RELEASE_REQ, 0, 0);
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void X25Rm_MessageVerteiler(void)
{
    static X25TRm_Dispatcher DispatcherTable[]
                             = {
                                {NL_DATA_REQ, X25Rm_NlDataReq},
                                {NL_READY_REQ, X25Rm_NlReadyReq},
                                {DL_DATA_IND, X25Rm_DlDataInd},
                                {DL_DATA_CONF, X25Rm_DlDataConf},
                                {DL_INVAL_DATA_CONF, X25Rm_DlDataConf},
                                {DL_INVAL_DATA_IND, X25Rm_DlInvalDataInd},
                                {DL_ESTABLISH_IND, X25Rm_DlEstablishInd},
                                {NL_RESET_REQ, X25Rm_NlResetReq},
                                {NL_ESTABLISH_RESP, X25Rm_NlEstablishResp},
                                {NL_ESTABLISH_REQ, X25Rm_NlEstablishReq},
                                {NL_RELEASE_REQ, X25Rm_NlReleaseReq},
                                {DL_AKT_REQ, X25Rm_DlAktReq},
                                {DL_RELEASE_IND, X25Rm_DlReleaseInd},
                                {DL_DEAKT_REQ, X25Rm_DlDeaktReq},
                                {DL_RESET_IND, X25Rm_DlResetInd},
                                {DL_AKT_IND, X25Rm_DlAktInd},
                                {NL_CR_FREE_REQ, X25Rm_CRFreeReq},
                                {DL_CR_FREE_IND, X25Rm_CRFreeInd}
                               };
    #define X25CRm_DispatcherItems ( sizeof(DispatcherTable) \
                                     / sizeof(X25TRm_Dispatcher) \
                                   )
    BYTE                     Index;

#   if MDebug_X25X31IncomingMessages || MDebug_HistoryAfterLoading
    MMd_X25X31IncomingMessages();
#   endif /* MDebug_X25X31IncomingMessages || MDebug_HistoryAfterLoading */
    for (Index = 0; Index < X25CRm_DispatcherItems; Index++)
    {
        if (B3_Msg.Msg == DispatcherTable[Index].Message)
        {
            (*DispatcherTable[Index].Callback)();
            return;
        }
    }
    #undef X25CRm_DispatcherItems
}
/*-------------------------------------------------------------------------*\
 * Messages von Capi oder B2 fÅr eine RMachine empfangen.
 * B3Zugriff auf aktuelle RMachine ist bereits ausgefÅhrt (B3_ACCESS(BChan))
 * => BKanal Åber B3_BChan verfÅgbar
\*-------------------------------------------------------------------------*/
void X25Rm_Handler(void)
{
    /* Selektiere die RMachine */
    X25Rm_Current = X25Rm_SelectRMachine(B3_BChan);
    X25Rm_MessageVerteiler();
}

#else /* defined(X25) */
#if !defined(__linux__)
static int                   X25RMAC_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* defined(X25) */
