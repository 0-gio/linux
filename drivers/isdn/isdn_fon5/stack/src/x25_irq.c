/*---------------------------------------------------------------------------*\

 * $Id: x25_irq.c 1.16 2006/02/16 18:00:44Z strevisany Exp $

 * $Log: x25_irq.c $
 * Revision 1.16  2006/02/16 18:00:44Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.15  2004/04/27 12:38:26Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.14  2001/01/23 10:18:12Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.13  2000/07/10 14:22:56Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.12  2000/03/10 13:38:20Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.11  1998/03/02 17:15:21Z  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.10  1998/01/16 15:25:56  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.9  1997/06/03 14:25:02  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.8  1997/04/24 12:45:29  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.7  1997/03/14 14:49:01  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.6  1997/01/30 15:00:05  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.5  1997/01/28 15:15:29  HJORTMANN
 * - HJO: NULL richtig casten
 * Revision 1.4  1996/09/27 10:44:27  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.3  1996/07/26 09:40:02  HJORTMANN
 * - HJO/MP: Tx Irq anders strukturiert
 * Revision 1.2  1996/07/18 16:40:00  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.1  1996/03/08 16:22:13  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*\
 * Globale Includes
\*-------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "x25.h"

#if defined(X25)

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "bitmacro.h"
#include "x25_rmac.h"
#include "e1.h"
#include "bdata.h"
/*-------------------------------------------------------------------------*\
 * Aufruf von IRQ-Handler, wenn ein neues Frame emfangen werden soll.
 * InputParameter :
 *  <BChan>                 B3-Kanalnummer
 *  <IncomingBuffer>        Adresse des ersten X25-Bytes
 *  <CountByteInBuffer>     LÑnge bisher empfangener Bytes (ohne Ebene 2).
 * Returnwert               Handle unter dem die X25 das Paket verwaltet.
 *                          Dieser Wert wird spÑter als B3_Param1 an die
 *                          Ebene 3 als Handle zurÅckgeliefert.
 * OutputParameter :
 *  <CapiHandle>            Handle unter dem das BDATA-Modul die ggf,
 *                          vorhandenen Capi-Daten verwaltet.
 *  <HeaderStoredInLayer3>  Ist die Message gespeichert worden ?
 *  <IrqRxInfo>             Info, wo Irq-Handler die nÑchsten Bytes ablegen
 *                          soll und wie die LÑngenrestriktionen sind.
\*-------------------------------------------------------------------------*/
static B3DATA X25Ir_RxMachineSaved
       ( BCHAN               BChan,
         BYTE                *IncomingBuffer,
         USHORT              CountByteInBuffer,
         BDATA               *CapiHandle,
         BOOL                *HeaderStoredInLayer3,
         E1_RX_INFO          *IrqRxInfo
       )
{
    USHORT                   X25HeaderLaenge;
    X25TBu_Buffer            *X25Bu_Buffer;

    /* Selektiere aktuelle Ebene 3 */
    B3_ACCESS(BChan);
    /* Noch kein CapiHandle vorhanden */
    *CapiHandle = UNDEF_BDATA;
    /* Selektiere X25-RMachine(BChan) */
    X25Rm_Current = X25Rm_SelectRMachine(BChan);
    /* Falls irgendwo ein Fehler ist, kein Angabe, wo die LaengenVariable */
    /* steht */
    IrqRxInfo->RealRxLength = (USHORT *) NULL;
    IrqRxInfo->TotalRxLength = (USHORT *) NULL;
    /* Falls irgendwo ein Fehler ist, kein weiteres Byte mehr aufnehmen  */
    IrqRxInfo->RestByteLimitRx = 0;
    /* Falls irgendwo ein Fehler ist, keine Adresse liefern */
    IrqRxInfo->NextRxAddress = NULL;
    /* Der Fast-Scanner soll schnell den notwendigen X25Platz berechnen */
    X25HeaderLaenge = X25Sc_GetHeaderLen(IncomingBuffer, CountByteInBuffer);
    /* Reserviere Speicher fÅr den X25-FrameKopf */
    X25Bu_Buffer = X25MBu_Malloc(X25HeaderLaenge);
    /* Sind noch Ressourcen da ? */
    if (X25Bu_Buffer == NULL)
    {
        /* Die Ebene 2 soll das Frame nochmals (z.B. Rej) anfordern. */
        *HeaderStoredInLayer3 = FALSE;
        /* Interrupthandler soll alle folgenden Daten wegwerfen, da kein */
        /* Ressourcen mehr da.  */
        return UNDEF_B3DATA;
    }
    /* Message kann mindestens als Header gespeichert werden */
    *HeaderStoredInLayer3 = TRUE;
    /* Frame in die Empfangsliste der aktuellen RMachine einqueuen */
    Liste_Append(&X25VRm_RxList, X25Bu_Buffer);
    /* IRQ mitteilen wohin er die GesamtLÑnge akkumulieren soll */
    IrqRxInfo->RealRxLength = &X25VBu_MsgLength;
    /* LÑngenanteil des X25Frames, der bis jetzt empfangen */
    X25VBu_MsgLength = min(X25HeaderLaenge, CountByteInBuffer);
    /* Kopiere Header (soweit vorhanden) in den Buffer */
    memcpy(X25VBu_Msg, IncomingBuffer, X25VBu_MsgLength);
    /* Erstmal keine Daten fÅr Capi */
    X25VBu_BDataHandle = UNDEF_BDATA;
    /* Frame kleiner als das kleinste Frame ? */
    if (X25VBu_MsgLength < X25CSc_MinPaketSize)
    {
        /* X25 wird beim Scannen mitbekommen, da· exsistenzielle Bytes */
        /* fehlen. Ebene 2 kann Frame als Åbertragen betrachten (No Rej). */
        return (B3DATA) (void __far *) X25Bu_Buffer;
    }
    /* Ist Frame ein reines X25-Frame (kein DATA) */
    if (X25MSc_NoDataFrame(IncomingBuffer))
    {
        /* Anzahl Bytes, die der IRQ-Handler noch empfangenen darf. */
        IrqRxInfo->RestByteLimitRx = X25HeaderLaenge - X25VBu_MsgLength;
        /* Adresse wo IRQ ggf. noch folgende Bytes der X25 ablegen darf */
        IrqRxInfo->NextRxAddress = X25VBu_Msg + X25VBu_MsgLength;
        return (B3DATA) (void __far *) X25Bu_Buffer;
    }
    /* Bei Datenframes wird NCCI benîtigt. Frame hat MindestlÑnge */
    /* => LCN-Byte ist im Frame enthalten (ggf. aber rottig) */
    /* Versuche eine PMachine zu finden, in der der Lcn steht. */
    /* Dabei wird eine Kopie der CurrentPMachine angelegt. */
    X25Pm_Current = X25Pm_FindMachineWithChannelNumber
                    ( X25MSc_KonvertToChannelNumber
                      ( X25MSc_LcnFromBuffer(IncomingBuffer),
                        X25MSc_LgcnFromBuffer(IncomingBuffer)
                      )
                    );
    if (X25Pm_Current == NULL)
    {
        /* Es gibt keine PMachine mit dem angegebenen ChannelNumber. */
        /* Also Framedaten wegwerfen. RMachine wird spÑter Fehler bemerken. */
        /* Der X25Frame-Kopf bleibt erhalten */
        return (B3DATA) (void __far *) X25Bu_Buffer;
    }
    /* Korrigiere die empfangene LÑnge um den fÅr X25 bestimmten Teil */
    CountByteInBuffer -= X25CSc_MinPaketSize;
    /* Bufferstartadresse auf Capi-Datenbereich setzen */
    IncomingBuffer += X25CSc_MinPaketSize;
    /* Capi soll Buffer rausrÅcken. öbergeben werden der potentiellen */
    /* CapiBuffer mit bereits empfangener LÑnge. Capi liefert dann */
    /* GesamtlÑnge, den Handle und die Bufferstartadresse der Capidaten */
    X25VBu_BDataHandle = BDATA_Alloc( X25VPm_Ncci, IncomingBuffer,
                                      CountByteInBuffer, IrqRxInfo
                                    );
    *CapiHandle = X25VBu_BDataHandle;
    return (B3DATA) (void __far *) X25Bu_Buffer;
}
/*-------------------------------------------------------------------------*\
 * Aufruf von IRQ-Handler, wenn ein neues Frame emfangen werden soll.
 * InputParameter :
 *  <BChan>                 B3-Kanalnummer
 *  <IncomingBuffer>        Adresse des ersten X25-Bytes
 *  <CountByteInBuffer>     LÑnge bisher empfangener Bytes (ohne Ebene 2).
 * Returnwert               Handle unter dem die X25 das Paket verwaltet.
 *                          Dieser Wert wird spÑter als B3_Param1 an die
 *                          Ebene 3 als Handle zurÅckgeliefert.
 * OutputParameter :
 *  <CapiHandle>            Handle unter dem das BDATA-Modul die ggf,
 *                          vorhandenen Capi-Daten verwaltet.
 *  <HeaderStoredInLayer3>  Ist die Message gespeichert worden ?
 *  <IrqRxInfo>             Info, wo Irq-Handler die nÑchsten Bytes ablegen
 *                          soll und wie die LÑngenrestriktionen sind.
\*-------------------------------------------------------------------------*/
B3DATA X25Ir_Rx
       ( BCHAN               BChan,
         BYTE                *IncomingBuffer,
         USHORT              CountByteInBuffer,
         BDATA               *CapiHandle,
         BOOL                *HeaderStoredInLayer3,
         E1_RX_INFO          *IrqRxInfo
       )
{
    B3DATA                   X25Handle;
    X25TRm_ChanInfo          *X25Rm_OldCurrent;
    B3_DATA                  *OldpB3DATA;
    X25TPm_Machine           *X25Pm_OldCurrent;

    /* Merken den alten ACCESS() */
    OldpB3DATA = pB3DATA;
    /* Merken der alten aktuellen RMachine. Danach neue ggf. RMachine */
    /* zur aktuellen RMachine machen. -- Funktionen arbeiten auf aktueller */
    /* RMachine */
    X25Rm_OldCurrent = X25Rm_Current;
    /* Zugriff auf Routinen der PMachine erfordern die Rettung der ggf. */
    /* unterbrochenen PMachine */
    X25Pm_OldCurrent = X25Pm_Current;
    /* Jetzt kann Rx-Irq ungestîrt arbeiten */
    X25Handle = X25Ir_RxMachineSaved( BChan, IncomingBuffer,
                                      CountByteInBuffer, CapiHandle,
                                      HeaderStoredInLayer3, IrqRxInfo
                                    );
    /* IRQ-Spuren verwischen */
    X25Pm_Current = X25Pm_OldCurrent;
    /* IRQ-Spuren verwischen */
    pB3DATA = OldpB3DATA;
    /* IRQ-Spuren verwischen */
    X25Rm_Current = X25Rm_OldCurrent;
    return X25Handle;
}
/*-------------------------------------------------------------------------*\
 * Aufruf von IRQ-Handler, wenn ein Frame gesendet werden soll.
 * InputParameter :
 *  <BChan>                 B3-Kanalnummer
 *  <X25Handle>             Handle unter dem die X25 das Paket verwaltet.
 *                          War Parameter beim B2_Enqueue
 * OutputParameter :
 *  <IrqTxInfo>             Startaddressen und LÑngen aus den Ebenen 2 und 3
\*-------------------------------------------------------------------------*/
static void X25Ir_TxMachineSaved
       ( BCHAN               BChan,
         X25TBu_Buffer       *X25Bu_Buffer,
         E1_TXBUFF           *IrqTxInfo
       )
{
    X25TPm_Machine           *X25Pm_Current;

    /* Selektiere aktuelle Machine */
    B3_ACCESS(BChan);
    /* SendelÑnge fÅr X25_Header */
    IrqTxInfo[0].Bufferlen = X25VBu_MsgLength;
    /* X25_Header-Anfangsadresse ablegen */
    IrqTxInfo[0].pBuffer = X25VBu_Msg;
    /* Falls kein X25C_Data */
    IrqTxInfo[1].Bufferlen = 0;
    /* Falls kein X25C_Data */
    IrqTxInfo[1].pBuffer = NULL;
    /* Selektiere X25-RMachine(BChan) */
    X25Rm_Current = X25Rm_SelectRMachine(BChan);
    /* FÅr I Frames und Rr, Rnr, Rej : PR einfÅgen, fÅr I Frames zusÑtzlich */
    /* BData und anderes. Der Rest ist schon fertig zum Senden. */
    /* Rr, Rnr, Rej werden Åber static-Bit erkannt, allerdings mu· */
    /* ResetConf (ebenfalls Static) dann ausgefiltert werden */
    if ( (X25VBu_MsgTyp == X25C_Data)
         || ( (AreAllBits1(X25VBu_MsgInfo, X25BBu_DmStatic))
              && (X25VBu_MsgTyp != X25C_ResetConf)
            )
       )
    {
        /* Alles, was noch nicht fertig ist: */
        /* Selektiere PMachine um an den aktuellen P(r)-Wert zu kommen */
        X25Pm_Current = X25Pm_FindMachineWithChannelNumber
                        ( X25MSc_KonvertToChannelNumber
                          ( X25MSc_LcnFromBuffer(X25VBu_Msg),
                            X25MSc_LgcnFromBuffer(X25VBu_Msg)
                          )
                        );
        if (X25Pm_Current == NULL)
        {
            /* Dicker Hund!!! Wer hat den die PMachine geklaut ? */
            /* Kann passieren bei parallelen DISCONNECT, ... */
            return;
        }
        /* Iframes brauchen noch die Adressen der Ebene 3, Capi, ... und */
        /* aktuelles P(R). */
        if (X25VBu_MsgTyp != X25C_Data)
        {
            /* Aktuellstes P(r) aus DMachine(PMachine) und Kommando */
            X25MBu_Pr_ToRrRnrRej();
#           if defined(T1_B)
            /* Munich erzeugt Descriptor fÅr dieses Sframe (wird !igendwann */
            /* gesendet. Problem: Jetzt Tx(Iframe) mit selber N(R) wie in */
            /* diesem Sframe. Dann Rx(Iframe) und N(R)++ ÅberbÅgelt altes */
            /* Sframe (was noch nicht auf Leitung). -> Protokollverletzung: */
            /* Soll: S(Nr=3), I(Nr=3), S(Nr=4) */
            /* Ist : S(Nr=4), I(Nr=3), S(Nr=4) */
            assert(IrqTxInfo[0].Bufferlen <= X25CRm_SframeIrqBufferSize);
            memcpy( X25VRm_T1SFrameIrqBuffer[X25VRm_NextT1SFrameIrqBuffer],
                    IrqTxInfo[0].pBuffer, IrqTxInfo[0].Bufferlen
                  );
            IrqTxInfo[0].pBuffer = X25VRm_T1SFrameIrqBuffer
                                   [X25VRm_NextT1SFrameIrqBuffer];
            X25VRm_NextT1SFrameIrqBuffer = (X25VRm_NextT1SFrameIrqBuffer + 1)
                                           & X25BRm_CountSframeIrqBufferMask;
            return;
#           endif /* defined(T1_B) */
        }
        /* Handelt es sich bei dem Frame um den letzten an die B2 */
        /* Åbergebenen Buffer. */
        if (X25Bu_Buffer == X25VDm_LastDataFrame)
        {
            /* Mitteilung an die X25, das alle Datenframes auf der */
            /* Leitung sind. Rr kann jetzt nicht mehr in Dataframe */
            /* gepackt werden. */
            X25VDm_LastDataFrame = NULL;
        }
        /* Aktuellstes P(r) aus DMachine(PMachine) installieren */
        X25MBu_UpdateDataPr();
        /* Hole Werte fÅr CapiBuffer */
        IrqTxInfo[1].pBuffer = BDATA_GetBlockTx( X25VBu_BDataHandle,
                                                 &IrqTxInfo[1].Bufferlen
                                               );
    }
}
/*-------------------------------------------------------------------------*\
 * Aufruf von IRQ-Handler, wenn ein Frame gesendet werden soll.
 * InputParameter :
 *  <BChan>                 B3-Kanalnummer
 *  <X25Handle>             Handle unter dem die X25 das Paket verwaltet.
 *                          War Parameter beim B2_Enqueue
 * OutputParameter :
 *  <IrqTxInfo>             Startaddressen und LÑngen aus den Ebenen 2 und 3
\*-------------------------------------------------------------------------*/
void X25Ir_Tx
     ( BCHAN                 BChan,
       B3DATA                X25Handle,
       E1_TXBUFF             *IrqTxInfo
     )
{
    B3_DATA                  *OldpB3DATA;
    X25TRm_ChanInfo          *X25Rm_SaveCurrent;
#   if ! defined(NDEBUG)
    /* PMachine wird nicht gewechselt. Wissen das alle Komponenten !! */
    /* Alos Test fÅr Assert */
    X25TPm_Machine           *X25Pm_OldCurrent;
#   endif /* ! defined(NDEBUG) */

    /* Merken den alten ACCESS() */
    OldpB3DATA = pB3DATA;
    /* Rette alte RMachine */
    X25Rm_SaveCurrent = X25Rm_Current;
#   if ! defined(NDEBUG)
    /* FÅr das assert am Ende speichern. (Darf nicht modifiziert sein). */
    X25Pm_OldCurrent = X25Pm_Current;
#   endif /* ! defined(NDEBUG) */
    /* Jetzt kann Tx-Irq ungestîrt arbeiten */
    X25Ir_TxMachineSaved( BChan, (X25TBu_Buffer *) QUEUE_Param2Ptr(X25Handle),
                          IrqTxInfo
                        );
    /* Restauriere alte RMachine */
    X25Rm_Current = X25Rm_SaveCurrent;
    /* IRQ-Spuren verwischen */
    pB3DATA = OldpB3DATA;
    assert(X25Pm_OldCurrent == X25Pm_Current);
}

#else /* defined(X25) */
#if !defined(__linux__)
static int                   X25IRQ_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* defined(X25) */
