/*---------------------------------------------------------------------------*\

 * $Id: x25_d1.c 1.12 2006/02/16 18:00:43Z strevisany Exp $

 * $Log: x25_d1.c $
 * Revision 1.12  2006/02/16 18:00:43Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.11  2004/08/20 09:56:25Z  MPlein
 * -MP: 64-Bit Umgebung
 * Revision 1.10  2002/01/17 12:14:34Z  mplein
 * -MP: Kosmetik
 * Revision 1.9  2002/01/11 13:16:02Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.8  2001/01/23 10:18:12Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.7  1999/06/07 16:34:10Z  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.6  1998/12/09 15:39:18  HJOrtmann
 * - HJO/MP: RESET_IND jetzt zum richtigem Zeitpunkt
 * Revision 1.5  1998/01/16 15:25:53  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1997/04/24 12:45:20  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.3  1996/09/27 10:44:27  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.2  1996/07/24 17:41:58  DFRIEDEL
 * - Diego/MP: ErklÑrung fÅr MSVC-warnings (nur Kommentare)
 * Revision 1.1  1996/03/08 16:22:11  HJORTMANN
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
#include "bitmacro.h"
#include "x25_queu.h"
#include "x25_send.h"
#include "x25_rmac.h"
#include "bdata.h"
/*-------------------------------------------------------------------------*\
 * öberlegung:
 * - NEUES Frame MU· innerhalb aktuellen Windows sein UND darf noch nicht
 *   empfangen worden sein.
 * Beachte: Intervall [X,Y] = X, ..., Y         ]X,Y[ = 0..X, Y..Ï
 *          Intervall (X,Y) = X+1, ..., Y-1     )X,Y( = 0..X-1, Y+1..Ï
 *          Intervall [X,Y) = X, ..., Y-1       ]X,Y( = 0..X, Y+1..Ï
 *          Intervall (X,Y] = X+1, ..., Y       )X,Y[ = 0..X-1, Y+1..Ï
\*-------------------------------------------------------------------------*/
static X25TDm_Answer X25Dm_ScanPs_InWindowAndNew(void)
{
    register USHORT          LastPs;
    register USHORT          FirstPs;

    /* Sind WindowSize Pakete empfangen? Dann darf Remote kein weiteres */
    /* Paket senden. */
    /* (X25VDm_RxCount <= X25VPm_RxWinSize <= X25CDm_MaxSeqNo) */
    if (X25VDm_RxCount == X25VPm_RxWinSize)
    {
        /* Versto· => Reset DMachine dem Caller mitteilen. */
        return X25CDm_Error;
    }
    /* X25VDm_PrSeqNo = SeqNo des nÑchsten Frames, das noch nicht von Capi */
    /* bestÑtigt. => vor X25VDm_PrSeqNo nichts mehr in Queues. */
    /* X25VDm_RxCount = Anzahl in Capi-Liste stehende Frames die in */
    /* gÅltiger Reihenfolge empfangen, noch nicht von Capi Åbernommen und */
    /* noch nicht an Remote bestÑtigt. */
    /* => Erstes GöLTIGE P(S) = X25VDm_PrSeqNo */
    /* => FirstPs: Erstes NEUES P(S) = X25VDm_PrSeqNo + X25VDm_RxCount */
    /* => LastPs: Letzte GöLTIGE P(S) = */
    /*            X25VDm_PrSeqNo + X25VPm_SendWinSize - 1 */
    FirstPs = X25MDm_SeqNo(X25VDm_PrSeqNo + X25VDm_RxCount);
    LastPs = X25MDm_SeqNo(X25VDm_PrSeqNo + X25VPm_RxWinSize - 1);
    /* Frage die diese Funktion beantworten soll: */
    /* NEUE P(S) <= X25MSc_PsSeqNo <= Letzte GöLTIGE P(S) unter Beachtung*/
    /* des Bufferoverflows */
    if (FirstPs <= LastPs)
    {
        /* NEUE P(S) <= Letzte GöLTIGE P(S) bedeutet, das KEIN öberlauf der */
        /* Sequenznummer (Succ(7) = 0) im gÅltigen Intervall. */
        /* => X25MSc_PsSeqNo Ó [NEUE P(S), Letzte GöLTIGE P(S)] */
        return (X25TDm_Answer)
               ( X25MDm_InRange(FirstPs, X25VSc_PsSeqNo, LastPs)
                 ? X25CDm_Yes : X25CDm_No
               );
    }
    /* NEUE P(S) > Letzte GöLTIGE P(S) bedeutet, das öberlauf der */
    /* Sequenznummer im gÅltigen Intervall. */
    /* => X25VSc_PsSeqNo not Ó (Letzte GöLTIGE P(S), NEUE P(S)) */
    return (X25TDm_Answer)
           ( X25MDm_InRange(LastPs + 1, X25VSc_PsSeqNo, FirstPs - 1)
             ? X25CDm_No : X25CDm_Yes
           );
}
/*-------------------------------------------------------------------------*\
 * -Die Funktion bekommt P(R) des empfangenen Paketes in X25VSc_PrSeqNo.
 * Beachte: Intervall [X,Y] = X, ..., Y         ]X,Y[ = 0..X, Y..Ï
 *          Intervall (X,Y) = X+1, ..., Y-1     )X,Y( = 0..X-1, Y+1..Ï
 *          Intervall [X,Y) = X, ..., Y-1       ]X,Y( = 0..X, Y+1..Ï
 *          Intervall (X,Y] = X+1, ..., Y       )X,Y[ = 0..X-1, Y+1..Ï
 * FirstPs  : P(S) des ersten Frames, das bei eintreffen der P(R) unbestÑtigt
 *            in den Queues lag.
 * IframePs : P(S) des zu testenden Iframes.
 * LastPs   : letzte erlaubte P(S). Wird ermittelt aus FirstPs, der
 *            WindowSize UND der Anzahl zur Zeit gesendeter Iframes.
\*-------------------------------------------------------------------------*/
static X25TDm_Answer X25Dm_PaketPsByScanPrConf
       ( USHORT              FirstPs,
         USHORT              IframePs,
         USHORT              LastPs
       )
{
    USHORT                   PrSeqNo;

    /* X25VSc_PrSeqNo kann nicht grî·er X25CDm_MaxSeqNo sein, da der */
    /* Scanner nur die drei Bits auswertet. -> kein Test */
    PrSeqNo = X25VSc_PrSeqNo;
    if (PrSeqNo == FirstPs)
    {
        /* P(R) zum zweitenmal empfangen. z.B. RNR(Pr=4), RR(Pr=4) */
        return X25CDm_No;
    }
    /* P(R) bestÑtigt Frames in einem Ring, deren P(S) "vor" P(R) liegen; */
    /* bzw. deren P(S) "vor oder gleich" P(R) - 1. Durch Ringsubtraktion um */
    /* eine Position wird im folgenden auf "vor oder gleich" getestet. */
    X25MDm_DecSeqNo(PrSeqNo, 1);
    /* Liegt die untere Grenze vor der Oberen Grenze? */
    /* Beispiel: 01 [2345] 67   ja, da 2 kleiner 5 */
    /*           hier werden Frames bestÑtigt, deren P(s) in [2345] liegen */
    /*           01] 2345 [67   nein, da 6 grî·er 1 */
    /*           hier werden Frames bestÑtigt, deren P(s) in [0167] liegen */
    if (FirstPs <= LastPs)
    {
        /* RingOverflow ist hier nicht zu beachten. */
        /* Test ob empfangenes decrementiertes P(R) gÅltig */
        /* (also decrementiertes P(R) Ó [FirstPs, LastPs]). */
        /* Sonst Reset da decrementiertes P(R) ausserhalb Window */
        if ((PrSeqNo < FirstPs) || (PrSeqNo > LastPs))
        {
            return X25CDm_Error;
        }
        /* Alle Paket bestÑtigen, fÅr die (mit decrementiertem P(R)) gilt: */
        /* IframePs Ó [FirstPs, P(R)] */
        return (X25TDm_Answer)
               ( X25MDm_InRange(FirstPs, IframePs, PrSeqNo)
                 ? X25CDm_Yes : X25CDm_No
               );
    }
    /* Mu· RingOverflow beachten. */
    /* Theorie: Pr Ó 01]2345[78 <=> Pr not Ó 01[2345]78*/
    /* Test : decrementiertes P(R) Ó )LastPs, FirstPs( */
    if (X25MDm_InRange(LastPs + 1, PrSeqNo, FirstPs - 1))
    {
        /* decrementiertes P(R) Ó ]LastPs, FirstPs[) */
        return X25CDm_Error;
    }
    if (PrSeqNo >= FirstPs)
    {
        /* IframePs mu· Ó [FirstPs, PrSeqNo] sein */
        return (X25TDm_Answer)
               ( ((IframePs <= PrSeqNo) && (IframePs >= FirstPs))
                 ? X25CDm_Yes : X25CDm_No
               );
    }
    /* IFramePs Ó [0, PrSeqNo] oder IframePs >= FirstPs */
    return (X25TDm_Answer)
           ( (IframePs <= PrSeqNo) || (IframePs >= FirstPs)
             ? X25CDm_Yes : X25CDm_No
           );
}
/*-------------------------------------------------------------------------*\
 * Sendet an Remote ein ResetReq
\*-------------------------------------------------------------------------*/
void X25Dm_ResetMachineByError
     (BYTE                   Diagnose)
{
    X25MSd_ResetReq(Diagnose);
    if (X25VSd_Success)
    {
        X25VDm_State = X25CDm_StateWaitResetConf;
        /* Lîscht alle Busy-Condition, und alle Rej, Rr, Rnr-WÅnsche. */
        X25VDm_RejOrRxrBusy = 0;
    }
}
/*-------------------------------------------------------------------------*\
 * Anhand empfangenen P(R) alle IFrames aus TransmitListe entfernen und Capi
 * von der erfolgreichen öbertragung informieren. Danach bis maximal
 * Windowsize neue Frames senden. Return X25CDm_Done wenn kein Fehler
\*-------------------------------------------------------------------------*/
static X25TDm_Answer X25Dm_AllPaketsConf(void)
{
    register X25TBu_Buffer   *X25Bu_Buffer;
    USHORT                   IframePs;
    BOOL                     FirstDataFrame;
                             /* !! "MSC: <FirstValidPs> uninitialisiert" */
                             /* !! "MSC: <LastValidPs> uninitialisiert" */
                             /* !! Grund: Initialisierung am Anfang bleibt */
                             /*           immer gÅltig. */
    USHORT                   FirstValidPs = 0;
    USHORT                   LastValidPs = 0;

    /* Selectiere erstes Frames aus Tx-Liste */
    X25Bu_Buffer = Liste_SelectFirst(X25VDm_TxList);
    /* Suchen des ersten X25C_Data-Frames. Liste enthÑlt mehr als nur Data- */
    /* Frames. */
    FirstDataFrame = TRUE;
    while (X25Bu_Buffer != NULL)
    {
        /* Ist es ein Data-Frame ? */
        if (X25VBu_MsgTyp != X25C_Data)
        {
            /* => nur Data-Frames interressant, nÑchste Frame */
            X25Bu_Buffer = X25MBu_ListeSelectNext(X25Bu_Buffer);
            continue;
        }
        /* P(S) aus dem aktuellen Iframe das ggf. bestÑtigt werden kann */
        IframePs = X25MSc_GetPsSeqNo(X25VBu_Msg);
        if (FirstDataFrame)
        {
            /* Wenn es ein X25C_Data Frame ist, dann braucht der */
            /* "Confirmator" das P(S) des ersten IFrames. */
            FirstValidPs = IframePs;
            /* Berechnet mîgliche Acknowledgegrenzen. LastPs = P(s) des */
            /* letzten gesendet Frames */
            LastValidPs = X25MDm_SeqNo(FirstValidPs + X25VDm_TxCount - 1);
            /* Jetzt nicht mehr neu berechnen. Werte fÅr dieses P(R) */
            /* immer gÅltig. */
            FirstDataFrame = FALSE;
        }
        /* Teste ob P(S) des selektiertes Frame (X25Bu_Buffer) durch das */
        /* Scan-P(R) bestÑtigt wird. */
        switch ( X25Dm_PaketPsByScanPrConf( FirstValidPs, IframePs,
                                            LastValidPs
                                          )
               )
        {
            case X25CDm_No :
                /* => P(S) nicht durch P(R) bestÑtigt. */
                return X25CDm_Done;
            case X25CDm_Error :
                /* ResetReq senden, State = X25CRm_StateWaitResetConf und */
                /* Abbruch. Wenn keine Ressourcen -> Abbruch */
                /* Das nÑchsten ErrorFrame kommt bestimmt. */
                X25Dm_ResetMachineByError(X25CBu_InvalidPrDiag);
                return X25CDm_Error;
            case X25CDm_Yes :
                /* Capi vom Erfolg unterrichten. */
                X25Qu_ToCapi(NL_DATA_CONF, X25VBu_BDataHandle, 0);
                /* IFrame aus Liste entfernen. */
                (void) Liste_Remove(&X25VDm_TxList, X25Bu_Buffer);
                /* Frame aus Freispeicherverwaltung entfernen. */
                if (X25VBu_PmDmConfState == X25CBu_B2ConfirmationReceived)
                {
                    MEM_SubFree(NULL, X25Bu_Buffer);
                }
                else
                {
                    Liste_Append(&X25VDm_TxWaitConfList, X25Bu_Buffer);
                    X25VBu_PmDmConfState
                                 = X25CBu_AckByDMachine_WaitForB2Confirmation;
                }
                /* Erstes Frame selektieren und neu beginnen. (Nachfolger */
                /* u.U. nicht mehr zu ermitteln, da Datenstruktur nicht mehr */
                /* vorhanden). */
                X25Bu_Buffer = Liste_SelectFirst(X25VDm_TxList);
                /* TxCount fÅr gesendete unbestÑtigte Frames anpassen */
                X25VDm_TxCount--;
                continue;
        }
    }
    return X25CDm_Done;
}
/*-------------------------------------------------------------------------*\
 * Erinnerung :
 * - X25Bu_Buffer zeigt auf Iframe das noch nicht eingequeut ist.
 * ReturnWerte:
 * - X25CDm_Error => Freigabe X25Bu_Buffer aus Freispeicherverwaltung.
 * Beachte: Intervall [X,Y] = X, ..., Y         ]X,Y[ = 0..X, Y..Ï
 *          Intervall (X,Y) = X+1, ..., Y-1     )X,Y( = 0..X-1, Y+1..Ï
 *          Intervall [X,Y) = X, ..., Y-1       ]X,Y( = 0..X, Y+1..Ï
 *          Intervall (X,Y] = X+1, ..., Y       )X,Y[ = 0..X-1, Y+1..Ï
\*-------------------------------------------------------------------------*/
static X25TDm_Answer X25Dm_DataToCapi(void)
{
    /* Windowsize OHNE dieses Paket bereits ausgeschîft (RxBusy) ? Ja->Rnr */
    if (IsAnyBit1(X25VDm_RejOrRxrBusy, X25BDm_RxBusy))
    {
        X25MSd_ReceiveNotReady();
        return X25CDm_Error;
    }
    /* Empfangene P(S) gÅltig, wenn P(S) Ó [0, X25CDm_MaxSeqNo] ? */
    /* Nein => Reset der DMachine */
    /* Ist Seqno innerhalb zulÑssigen Windows  U N D  noch nicht */
    /* empfangen. Nein -> doppelt Empfangenes wegwerfen. */
    switch (X25Dm_ScanPs_InWindowAndNew())
    {
        case X25CDm_Error :
            X25Dm_ResetMachineByError(X25CBu_InvalidPsDiag);
            /* Kein Break. Selbe Antwort wie bei X25CDm_No */
        case X25CDm_No :
            /* Ressourcenfreigabe beim Caller */
            return X25CDm_Error;
    }
    /* Gap vorhanden? P(R) des 1.ten in der Frameliste gespeicherten Frames */
    /* zeigt auf das nÑchste von CAPI erwartete Frame. */
    /* Dazu die Anzahl in richtiger Reihenfolge empfangener Frames ergibt */
    /* das eigentliche P(R) bezÅgliche des FlowControls */
    if (X25VSc_PsSeqNo != X25MDm_SeqNo(X25VDm_PrSeqNo + X25VDm_RxCount))
    {
        /* Wenn noch Frames von Capi unbestÑtigt sind, dann ist die */
        /* aktuelle P(R) bezÅgliche des FlowControls noch nicht an */
        /* den Remote zu senden. Dieser wÅrde sonst doppelt senden, was */
        /* verboten wÑre. Die eigentliche P(R) darf auch noch nicht */
        /* gesendet werden, da sonst Remote die nÑchsten WindowSize-Frames */
        /* sendet. */
        if (X25VDm_RxCount != 0)
        {
            /* Indication, das ein Reject zu senden ist. Da die richtige */
            /* P(R)-Sequenznummer noch nicht bekannt ist, mu· gewartet */
            /* bis alle Pakete von Capi bestÑtigt sind */
            SetBits(X25VDm_RejOrRxrBusy, X25BDm_SendReject);
        }
        else
        {
            X25MSd_Reject();
        }
        /* Ressourcenfreigabe beim Caller */
        return X25CDm_Error;
    }
    /* Dieses Frame darf nicht mehr zur Freispeicherverwaltung zurÅck. */
    X25Rm_FreeFrame = NULL;
    /* Merken der P(S) des Frames im Kopf */
    X25MBu_SetPs(X25VSc_PsSeqNo);
    /* Frame noch nicht von Capi bestÑtigt */
    ClearBits(X25VBu_MsgInfo, X25BBu_CapiResponsed);
    /* Paket in die X25VDm_RxList eingequeuen. */
    Liste_Append(&X25VDm_RxList, X25Bu_Buffer);
    /* Das Q-Bit und D-Bit an Capi signalisieren */
    BDATA_SetFlags(X25VBu_BDataHandle, X25Bu_ConvertScannedToCapiFlags());
    /* Nachricht an Capi senden. */
    X25Qu_ToCapi(NL_DATA_IND, X25VBu_BDataHandle, (int32) X25Bu_Buffer);
    /* Merke im Buffer den Ncci. Damit kann bei NL_READY_REQ die Pm/Dm- */
    /* Machine selektiert werden. */
    X25VBu_Ncci = X25VPm_Ncci;
    X25VBu_BDataHandle = UNDEF_BDATA;
    /* Anzahl an Capi gesendeter Pakete erhîhen */
    X25VDm_RxCount++;
    return X25CDm_Done;
}
/*-------------------------------------------------------------------------*\
 * Im Zustand Flow-Control von Remote ein Data-Frame erhalten
\*-------------------------------------------------------------------------*/
void X25Dm_State1FlowControlDlDataInd(void)
{
    if (X25VSc_PaketTyp == X25C_Data)
    {
        /* Der OVERRUN wurde durch Layer2 abgefangen. Test entfÑllt hier.*/
        if (X25VBu_BDataHandle == UNDEF_BDATA)
        {
            return;
        }
        /* Zustand von Remote nicht Ñndern (TxBusy); kann senden */
        /* ohne empfangen zu kînnen. */
        /* Alle IFrames bestÑtigen (Ressourcenfreigabe, CapiInfo, ...) */
        /* soweit empfangene P(R) erlaubt. */
        if (X25Dm_AllPaketsConf() == X25CDm_Done)
        {
            /* Bis maximal Windowsize neue Frames senden */
            X25Sd_SendNextIFrames(FALSE);
            /* Nur wenn DONE, Daten einqueuen und an Capi senden */
            /* sonst ist Reset eingeleitet */
            if (X25Dm_DataToCapi() == X25CDm_Done)
            {
                /* Kein Protokollfehler, keine Ressourcenfreigabe(Gap) */
                return;
            }
            /* ERROR -> Protokollfehler ODER Ressourcenfreigabe */
            /* z.B. Gap-Frame, Doppelte Frames,... -> wird verworfen*/
        }
        /* Capi-Buffer freigeben */
        X25Dm_NlInvalToCapiIfData();
        return;
    }
    switch (X25VSc_PaketTyp)
    {
        case X25C_ResetReqInd :
            /* Bearbeite ResetInd */
            X25Dm_ResetReceived();
            return;
        case X25C_Rej :
            /* Remote nicht Busy. (Wer Daten anfordert, kann empfangen). */
            ClearBits(X25VDm_RejOrRxrBusy, X25BDm_TxBusy);
            /* Alle IFrames bestÑtigen (Ressourcenfreigabe, CapiInfo, ...) */
            /* soweit empfangene P(R) erlaubt. */
            if (X25Dm_AllPaketsConf() == X25CDm_Done)
            {
                /* Alle Frames die nach BestÑtigung in der Queue, senden. */
                X25Sd_SendIFramesAgain();
            }
            return;
        case X25C_Rr :
            /* Alle IFrames bestÑtigen (Ressourcenfreigabe, CapiInfo, ...) */
            /* soweit empfangene P(R) erlaubt. */
            /* Nur wenn DONE, Busy-Behandlung, sonst ist Reset eingeleitet */
            if (X25Dm_AllPaketsConf() == X25CDm_Done)
            {
                /* Wer Rr sendet, ist nicht mehr TxBusy. */
                ClearBits(X25VDm_RejOrRxrBusy, X25BDm_TxBusy);
                /* Bis maximal Windowsize neue Frames senden */
                X25Sd_SendNextIFrames(FALSE);
            }
            return;
        case X25C_Rnr :
            /* Remote Busy -> keine IFrames mehr senden */
            SetBits(X25VDm_RejOrRxrBusy, X25BDm_TxBusy);
            /* Alle IFrames bestÑtigen (Ressourcenfreigabe, CapiInfo, ...) */
            /* soweit empfangene P(R) erlaubt. */
            if (X25Dm_AllPaketsConf() == X25CDm_Done)
            {
               /* Bis maximal Windowsize neue Frames senden */
               X25Sd_SendNextIFrames(FALSE);
            }
            return;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void X25Dm_DlDataConf(void)
{
    /* Ist Machine noch gÅltig ? */
    if (X25VDm_State == X25CDm_StateDestroy)
    {
        return;
    }
    /* Beachte nur dynamische Frames ungleich Data. Statische Frames werden */
    /* nicht freigegeben. Data's werden von Capi bestÑtigt */
    if ( (AreAllBits0(X25VBu_MsgInfo, X25BBu_DmStatic))
         && (X25VBu_MsgTyp != X25C_Data)
       )
    {
        /* Kein Statisches Frame und kein Data-Frame */
        /* Aus TxList entfernen */
        if (Liste_Remove(&X25VDm_TxList, X25Bu_Buffer) != NULL)
        {
            /* Allozierte Speicher freigeben (kann entfallen, wenn Frame */
            /* schon bestÑtigt war - Zweimal mit selbem Handle gesendet) */
            MEM_SubFree(NULL, X25Bu_Buffer);
        }
    }
    if (X25VBu_MsgTyp == X25C_Data)
    {
        if ( X25VBu_PmDmConfState
             == X25CBu_AckByDMachine_WaitForB2Confirmation
           )
        {
            Liste_Remove(&X25VDm_TxWaitConfList, X25Bu_Buffer);
            MEM_SubFree(NULL, X25Bu_Buffer);
            return;
        }
        else
        {
            X25VBu_PmDmConfState = X25CBu_B2ConfirmationReceived;
        }
    }
}
/*-------------------------------------------------------------------------*\
 * Von Capi wurde ein DataReq zum senden an Remote empfangen
\*-------------------------------------------------------------------------*/
void X25Dm_State1FlowControlNlDataReq(void)
{
    /* Paket senden. (Reserviert HeaderStrukt, HÑngt in Queues ein erhîht */
    /* TxCount (falls an DL Åbergeben) */
    X25MSd_Data(B3_Param1);
    if (X25VSd_Success)
    {
        /* neues P(S) errechnen */
        X25MDm_IncSeqNo(X25VDm_PsSeqNo, 1);
        return;
    }
    /* Anzeige, das kein Platz, also irgendwo BUSY (z.B. Infofeld) */
    X25Qu_ToCapi(NL_DATA_CONF, B3_Param1, 0);
}
/*-------------------------------------------------------------------------*\
 * Voraussetzung:
 * - Paket in X25VDm_RxList abgelegt
\*-------------------------------------------------------------------------*/
void X25Dm_State1FlowControlNlReadyReq(void)
{
    /* Suche zum Capi-Handle den X25-Handle */
    X25Bu_Buffer = X25Dm_FindIframeFromListByHandle();
    if (X25Bu_Buffer == NULL)
    {
        return;
    }
    /* Markiere Frame als von Capi bestÑtigt. */
    SetBits(X25VBu_MsgInfo, X25BBu_CapiResponsed);
    /* Selektiere erstes Frames aus der Rx-Liste */
    X25Bu_Buffer = Liste_SelectFirst(X25VDm_RxList);
    /* Erste Paket mu· ein Capi-Responsepaket sein. Capi kann auch erst */
    /* zweites Paket freigeben. => kein RR, ... */
    if (AreAllBits0(X25VBu_MsgInfo, X25BBu_CapiResponsed))
    {
        return;
    }
    while (X25Bu_Buffer != NULL)
    {
        /* Stimmt die Frame-P(S) mit P(R), und ist das Frame von Capi */
        /* als Verarbeitet bestÑtigt */
        if ( (X25MBu_GetPs() == X25VDm_PrSeqNo)
             && IsAnyBit1(X25VBu_MsgInfo, X25BBu_CapiResponsed)
           )
        {
            /* Aus Rx-Liste austragen */
            X25Dm_RemoveBuffer();
            /* P(R)++, da jetzt das nÑchste erwartet wird */
            X25MDm_IncSeqNo(X25VDm_PrSeqNo, 1);
            /* wo gelîscht, da wieder Platz */
            ClearBits(X25VDm_RejOrRxrBusy, X25BDm_RxBusy);
            /* Wieder erstes Frame selektieren */
            X25Bu_Buffer = Liste_SelectFirst(X25VDm_RxList);
            continue;
        }
        break;
    }
    /* Gibt es ein ausstehendes Rej, da· nicht gesendet werden konnte, weil */
    /* die P(R) nicht bekannt war ? */
    if (IsAnyBit1(X25VDm_RejOrRxrBusy, X25BDm_SendReject))
    {
        /* Es soll zwar ein Rej gesendet werden, aber mit welchem P(R) ? */
        /* Wird die richtige GapNummer genommen, kînnen Frames doppelt */
        /* kommen -> Verboten. Also warten bis alle Frames von Capi */
        /* bestÑtigt und dann Reject */
        if (X25VDm_RxCount == 0)
        {
            ClearBits(X25VDm_RejOrRxrBusy, X25BDm_SendReject);
            X25MSd_Reject();
        }
    }
    else
    {
        /* Sende aktuelles P(R) und zeige AufnahmefÑhigkeit an */
        X25MSd_ReceiveReady();
    }
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25D1_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
