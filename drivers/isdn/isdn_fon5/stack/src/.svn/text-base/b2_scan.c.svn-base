/*---------------------------------------------------------------------------*\

 * $Id: b2_scan.c 1.25 2004/06/02 07:59:58Z MPlein Exp $

 * $Log: b2_scan.c $
 * Revision 1.25  2004/06/02 07:59:58Z  MPlein
 * -MP: Kosmetik
 * Revision 1.24  2004/04/27 12:38:35Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.23  2002/01/17 12:13:20Z  mplein
 * -MP: Kosmetik
 * Revision 1.22  2001/10/24 12:06:44Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.21  2001/07/18 09:40:51Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.20  2001/01/23 10:18:06Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.19  2000/07/10 14:22:31Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.18  1999/11/22 16:33:26Z  HJOrtmann
 * - MP: Kosmetik
 * Revision 1.17  1999/09/10 14:11:48Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.16  1999/09/06 13:10:39Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.15  1999/06/11 09:21:00  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.14  1998/11/11 16:14:03  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.13  1998/01/16 15:24:08  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.12  1998/01/07 12:40:54  HJOrtmann
 * - HJO: falsche L‰ngenberechnung (cut&paste)
 * Revision 1.11  1997/12/19 11:41:10  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.10  1997/01/30 14:59:47  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.9  1996/11/04 09:53:19  HJORTMANN
 * - HJO/MP: énderungen fÅr Datev (3.04-05)
 * Revision 1.8  1996/10/29 18:11:03  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.7  1996/07/24 18:37:02  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.6  1996/07/18 16:39:53  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.5  1996/06/17 17:39:09  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.4  1996/05/23 08:57:39  HJORTMANN
 * - HJO: Festverbindung ohne D-Kanal bedeutet, beide Seiten spielen DTE
 *        deswegen modifizieren von C/R auch im B-Kanal notwendig
 * Revision 1.3  1996/03/12 10:59:55  HJORTMANN
 * - MP: Syntaxfehler :-(
 * Revision 1.2  1996/03/12 08:09:14  HJORTMANN
 * - MP: falsche Bitmaske
 * Revision 1.1  1996/03/08 16:21:25  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bitmacro.h"
#include "b2_scan.h"
#include "b2_send.h"
#include "mdebug.h"
#include "ddata.h"
#include "bdata.h"
#include "debug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2M_CalculateSIHeaderLength() \
        ( B2M_IsModulo128 ? B2CCo_X75SizeOfSIHeader128 \
                          : B2CCo_X75SizeOfSIUHeaderNonFrmr8 \
        )
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static USHORT B2Sc_CalculateHeaderLength
       ( USHORT              FrameTyp,
         USHORT              UFrameCommand
       )
{
    if (FrameTyp == B2BSc_Uframe)
    {
        if (UFrameCommand == B2BSc_Frmr)
        {
            return (USHORT) ( (B2M_IsModulo128)
                              ? B2CCo_X75SizeOfUHeaderFrmr128
                              : B2CCo_X75SizeOfUHeaderFrmr8
                            );
        }
        return (USHORT) ( (B2M_IsModulo128) ?
                          B2CCo_X75SizeOfUHeaderNonFrmr128 :
                          B2CCo_X75SizeOfSIUHeaderNonFrmr8
                        );
    }
    return B2M_CalculateSIHeaderLength();
}
/*-------------------------------------------------------------------------*\
 * Annahme: Der Header wurde komplett empfangen.
 * Best-Case
 *   Wenn Incoming-Buffer den Header komplett gespeichert hat, dann ist
 *   Kommandobyte mit gÅltigem Byte gespeichert. Scanner kann korrekte LÑnge
 *   anhand des Bytes ermitteln. Min() wÑre ÅberflÅ·ig.
 * Worst-Case
 *   Wenn Header ist nicht komplett empfangen, enthÑlt Kommandobyte
 *   IRGENDWAS.
 *   o Im Kommandobyte steht irgendwas X75-GÅltiges. Es wird daraufhin eine
 *     falsche LÑnge ermittelt. Durch min() wird dann Fehler "korrigiert".
 *     Irq-Handler kann empfangenen Header erstmal speichern bis Scanner
 *     Frame verwirft.
 *   o Im Kommandobyte steht irgendwas X75-UngÅltiges. Dann wird FrameTyp
 *     auf <B2BSc_Sframe> gesetzt. Weiter mit vorheriger Alternative.
\*-------------------------------------------------------------------------*/
USHORT B2Sc_IrqGetFrameLen
       ( BYTE                *IncomingBuffer,
         BYTE                FrameTypIndex,
         USHORT              ReceivedLength
       )
{
    USHORT                   FrameTyp;
    USHORT                   SollLaenge;
    BYTE                     CommandByte;
                             /* !! "MSC: <UframeCommand> uninitialisiert" */
                             /* !! Grund: Fastscan analysiert S/I-Frame. */
    USHORT                   UFrameCommand;

    CommandByte = IncomingBuffer[FrameTypIndex];
    if (AreAllBits1(CommandByte, B2BSc_X75UFrameBits))
    {
        FrameTyp = B2BSc_Uframe;
        /* Kommando nach Frmr/Rest trennen. */
        UFrameCommand = (B2MSc_GetUFrame(CommandByte) == B2BSc_X75Frmr)
                        ? B2BSc_Frmr : B2BSc_Sabm;
        SollLaenge = B2Sc_CalculateHeaderLength(B2BSc_Uframe, UFrameCommand);
    }
    else
    {
        /* <UFrameCommand> bleibt uninitialisiert. !! IRQ-Zeit !! */
        if ((CommandByte & B2BSc_X75SframeMaske) == B2BSc_X75SframeBits)
        {
            FrameTyp = B2BSc_Sframe;
        }
        else
        {
            FrameTyp = B2BSc_Iframe;
        }
        SollLaenge = B2M_CalculateSIHeaderLength();
    }
#   if defined(V120)
    if (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
    {
        /* Noch Annahme, Frame komplett empfangen */
        if (FrameTyp == B2BSc_Iframe)
        {
            if ( AreAllBits0( IncomingBuffer[SollLaenge],
                              B2BSc_V120ExtensionBit
                            )
               )
            {
                /* V120-CS-Byte gehîrt dazu */
                SollLaenge++;
            }
            /* V120-Headerbyte gehîrt in jedem Fall dazu */
            SollLaenge++;
        }
    }
#   endif /* definded(V120) */
    /* Das Ergebnis wird mit schon emfangener LÑnge verglichen. */
    /* Wurde der Header nicht komplett empfangen, bekommt Ebene1 keine */
    /* Chance fÅr ein gÅltiges "Append". */
    return min(SollLaenge, ReceivedLength);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Sc_ScanUiFeld(void)
{
    BYTE                     *UiData;
    USHORT                   UiTotalLength;
    USHORT                   UiLength;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    UiData = DDATA_GetBlock((DDATA)B2VcRx_CurrBufferB3Handle);
    if (UiData == NULL)
    {
        /* B2VSc_Message ist per Default B2CSc_Q921TeiInfoInvalid */
        return;
    }
    UiLength = DDATA_GetActLength
               ((DDATA) B2VcRx_CurrBufferB3Handle, &UiTotalLength);
    if ( (UiLength != B2CSc_Q921TeiManagementLength)
         || (UiData[0] != B2CSc_Q921TeiLayerManagementId)
       )
    {
        /* B2VSc_Message ist per Default B2CSc_Q921TeiInfoInvalid */
        return;
    }
    B2VSc_ReferenceNumber = (UiData[1] << 8) | UiData[2];
    switch (UiData[3])
    {
        case B2CSc_Q921TeiIdAssigned :
        case B2CSc_Q921TeiIdDenied :
        case B2CSc_Q921TeiIdRemove :
        case B2CSc_Q921TeiCheckRequest :
        case B2CSc_Q921TeiIdRequest :
        case B2CSc_Q921TeiCheckResponse :
        case B2CSc_Q921TeiIdVerify :
            B2VSc_Message = (B2T_TeiMessageTyp) UiData[3];
            /* Extentionbit im Ai wird ignoriert. */
            B2VSc_ActionIndicator = (BYTE) (UiData[4] >> 1);
            return;
    }
    /* B2VSc_Message ist per Default B2CSc_Q921TeiInfoInvalid */
}
/*-------------------------------------------------------------------------*\
 * Sucht den Xid-Info-Part eines Xid-Frames. Wird Åber den aktuellen
 * B2Vc_Handle gefunden, der in den Xid-Info-Frame-Parts abgespeichert wird.
\*-------------------------------------------------------------------------*/
#if defined(COMPRESSION) || defined(B2V42LAPM)
B2T_XidRxInfoPart *B2Sc_GetXidInfoFieldStruktur(void)
{
    B2T_XidRxInfoPart        *B2Rx_RxXidInfo;

    B2Rx_RxXidInfo = Liste_SelectFirst(B2Vc_RxXidInfoPartList);
    while (B2Rx_RxXidInfo != NULL)
    {
        if (B2V_XidB2Handle == B2Vc_Handle)
        {
            Liste_Remove(&B2Vc_RxXidInfoPartList, B2Rx_RxXidInfo);
            return B2Rx_RxXidInfo;
        }
        B2Rx_RxXidInfo = Liste_SelectNext(B2Rx_RxXidInfo);
    }
    return NULL;
}
#endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Sc_ScanUframe
       ( BYTE                *Header,
         BYTE                FrameTypIndex
       )
{
    /* Es handelt sich um ein UFrame */
    B2VSc_FrameTyp = B2BSc_Uframe;
    if (B2M_IsModulo8)
    {
        /* Beim Frmr mu· der U-Frameteil auf 16bit (Unuses = 0) */
        /* in der Diagnose-Antwort aufgefÅllt werden. */
        B2Vc_LastScanHeader[FrameTypIndex + 1] = 0x00;
    }
    /* Extrahiere das Kommando des U-Frames */
    switch (B2MSc_GetUFrame(Header[FrameTypIndex]))
    {
        case B2BSc_X75Disc :
            if (B2VSc_CrBit == B2BSc_CBit)
            {
                B2VSc_FrameCommand = B2BSc_Disc;
                return;
            }
            break;
        case B2BSc_X75Ua :
            if (B2VSc_CrBit == B2BSc_RBit)
            {
                B2VSc_FrameCommand = B2BSc_Ua;
                return;
            }
            break;
        case B2BSc_X75Frmr :
            if (ChM_IsBChan(B2Vc_ChanId))
            {
                B2VSc_FrameCommand = B2BSc_Frmr;
                return;
            }
            break;
        case B2BSc_X75Xid :
            /* BKanal testet Command-Bit spÑter. D/X31-Kanal: Nicht */
            /* unterstÅtzte Frames dÅrfen nicht zum Reestablish fÅhren. */
            /* Also erkennen und wegwerfen. ETS 300 125:1991 Seite 42 3.6.1 */
            B2VSc_FrameCommand = B2BSc_Xid;
            return;
        case B2BSc_X75Dm :
            if (B2VSc_CrBit == B2BSc_RBit)
            {
                B2VSc_FrameCommand = B2BSc_Dm;
                return;
            }
            break;
        case B2BSc_X75SabmeLapD :
            if (B2VSc_CrBit == B2BSc_CBit)
            {
                if ( (! ChM_IsBChan(B2Vc_ChanId))
#                    if defined(V120)
                     /* Bei <B2C_ServiceX75WithV120...> --> BChan  */
                     || (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
                     || (B2Vc_Service == B2C_ServiceX75WithV120Transparent)
#                    endif /* defined(V120) */
#                    if defined(B2V42LAPM)
#                    if defined(COMPRESSION)
                     /* Bei <B2C_ServiceX75+V42LapM...> --> BChan  */
                     || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#                    endif /* defined(COMPRESSION) */
                     || (B2Vc_Service == B2C_ServiceX75WithV42LapM)
#                    endif /* defined(B2V42LAPM) */
                   )
                {
                    B2VSc_FrameCommand = B2BSc_Sabm;
                    return;
                }
            }
            break;
        case B2BSc_X75SabmLapB :
#           if ! defined(NO_BCHANNEL)
            if ((B2VSc_CrBit == B2BSc_CBit) && ChM_IsBChan(B2Vc_ChanId))
            {
                B2VSc_FrameCommand = B2BSc_Sabm;
                return;
            }
#           endif /* ! defined(NO_BCHANNEL) */
            break;
        case B2BSc_Q921Ui :
            /* ETS 300 125:1991: (Q921) Seite 55:5a) und Seite 56:5.2.2 */
            /* dritter Absatz sowie 5.2.3 "Ui ist immer ein Kommando" */
            if (B2M_IsModulo128 && (B2VSc_CrBit == B2BSc_CBit))
            {
                B2VSc_FrameCommand = B2BSc_Ui;
                #if defined(X31)
                if (ChM_IsDChan(B2Vc_ChanId))
                #endif /* defined(X31) */
                {
                    B2Sc_ScanUiFeld();
                }
                return;
            }
            break;
#       if defined(B2V42LAPM)
        case B2BSc_X75Test :
            if ( B2Vc_Service == B2C_ServiceX75WithV42LapM
#                if defined(COMPRESSION)
                 || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#                endif /* defined(COMPRESSION) */
               )
            {
                if (B2VSc_CrBit == B2BSc_CBit)
                {
                    B2VSc_FrameCommand = B2BSc_Test;
                    return;
                }
            }
            break;
#       endif /* defined(B2V42LAPM) */
    }
#   if MDebug_SourcePosition || MDebug_HistoryAfterLoading
    MMd_SourcePosition(B2Vc_ChanId);
#   endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
    B2VSc_FrameCommand = B2BSc_Undef;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static void B2Sc_ScanSIframe
       ( BYTE                *Header,
         BYTE                FrameTypIndex
       )
{
    if (B2M_IsModulo8)
    {
        /* N(R) ermitteln */
        B2VSc_NrNumber = (BYTE) B2MSc_X75GetNr(Header[FrameTypIndex]);
    }
    else
    {
        /* N(R) ermitteln */
        B2VSc_NrNumber = (BYTE) B2MSc_X75GetNr128(Header[FrameTypIndex + 1]);
    }
    /* Ist es ein SFrame ? */
    if ((Header[FrameTypIndex] & B2BSc_X75SframeMaske) == B2BSc_X75SframeBits)
    {
        if (B2M_IsModulo128)
        {
            if ( (Header[FrameTypIndex] & (~B2BSc_X75SCommand))
                 != B2BSc_Q921HighByteSframe
               )
            {
#               if MDebug_SourcePosition || MDebug_HistoryAfterLoading
                MMd_SourcePosition(B2Vc_ChanId);
#               endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
                B2VSc_FrameCommand = B2BSc_Undef;
                return;
            }
        }
        /* Es handelt sich um ein SFrame */
        B2VSc_FrameTyp = B2BSc_Sframe;
        /* Extrahiere das Kommando des S-Frames */
        B2VSc_FrameCommand = Header[FrameTypIndex] & B2BSc_X75SCommand;
        /* Extrahiere das Kommando des S-Frames */
        switch (B2VSc_FrameCommand)
        {
            case B2BSc_X75Rr :
                B2VSc_FrameCommand = B2BSc_Rr;
                return;
            case B2BSc_X75Rnr :
                B2VSc_FrameCommand = B2BSc_Rnr;
                return;
            case B2BSc_X75Rej :
                B2VSc_FrameCommand = B2BSc_Rej;
                return;
#           if defined(B2V42LAPM)
            case B2BSc_X75SRej :
                if ( ( (B2Vc_Service == B2C_ServiceX75WithV42LapM)
#                      if defined(COMPRESSION)
                       || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#                      endif /* defined(COMPRESSION) */
                     ) && B2Vc_WithSRej && (B2VSc_PfBit == B2BSc_FBitZero)
                       && (B2VSc_CrBit == B2BSc_RBit)
                   )
                {
                    B2VSc_FrameCommand = B2BSc_SRej;
                    return;
                }
#           endif /* defined(B2V42LAPM) */
        }
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        B2VSc_FrameCommand = B2BSc_Undef;
        return;
    }
    if (B2M_IsModulo8)
    {
        /* N(S) ermitteln */
        B2VSc_NsNumber = (BYTE) B2MSc_X75GetNs(Header[FrameTypIndex]);
    }
    else
    {
        /* N(S) ermitteln */
        B2VSc_NsNumber = (BYTE) B2MSc_X75GetNs128(Header[FrameTypIndex]);
    }
    /* Es handelt sich um ein IFrame */
    B2VSc_FrameTyp = B2BSc_Iframe;
    /* Bei 'echten' Iframes alles nur nicht B2BSc_Undef */
    B2VSc_FrameCommand = B2BSc_Rr;
#   if defined(V120)
    if ( (B2Vc_Service == B2C_ServiceX75WithV120Transparent)
         || (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
       )
    {
        /* Bluebook V120 S.461 2.4 : Iframes kînnen auch Responses sein. */
        /* Also kein Test. */
        return;
    }
#   endif /* defined(V120) */
    /* Bluebook-X75 S.163 2.3.4.1 und ETS 300 125 S.43 3.6.2: Iframes sind */
    /* als <Command> zu senden. */
    if (B2VSc_CrBit != B2BSc_CBit)
    {
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        B2VSc_FrameCommand = B2BSc_Undef;
    }
}
/*-------------------------------------------------------------------------*\
 * Achtung: Mîglicherweise sind die Bytes rottig. Die LÑnge wird erst
 *          NACH dem Splitting ÅberprÅft.
 * Best-Case
 *   Der Header ist komplett gespeichert.
 *   o GÅltiger Kopf. Alles geht seinen Gang
 *   o Bei ungÅltigem Kopf irgendwann <B2VSc_FrameCommand = B2BSc_Undef>.
 * Worst-Case
 *   Wenn Header ist nicht komplett empfangen, CommandByte enthÑlt
 *   IRGENDWAS.
 *   o In Header steht irgendwas X75-UngÅltiges. Irgendwann und irgendwo
 *     wird <B2VSc_FrameCommand = B2BSc_Undef> gesetzt. LÑngencheck wird
 *     unnîtig.
 *   o In Header steht zufÑllig X75-GÅltiges, da LÑnge zu kurz.
 *     Es wird daraufhin die Scannerstruktur mit irgendwas gefÅllt. Zum
 *     Schlu· wird der LÑngencheck AUFGRUND der zufÑlligen
 *     Scannerstruktur scheitern.
\*-------------------------------------------------------------------------*/
static void B2Sc_X75SplittFrame
         (BYTE               *Header)
{
    BYTE                     FrameTypIndex;

    /* Wo kein Ui, da auch kein gÅltiges Tei-Infofeld */
    B2VSc_Message = B2CSc_Q921TeiInfoInvalid;
    if (B2M_IsModulo8)
    {
        if ( ChM_IsBChan(B2Vc_ChanId)
             && (FV2[ChM_GetChannelInterface(B2Vc_ChanId)] > 1)
           )
        {
            /* Festverbindung ohne D-Kanal: beide EndgerÑte spielen DTE */
            /* Deswegen C/R invertieren, dann wird Remote als DCE gesehen */
            Header[0] ^= 0x02;
        }
        /* Wenn die empfangene Adresse eigener Kommando-Adresse */
        /* entspricht, dann, hat der Remote eine Response gesendet. */
        B2VSc_CrBit = (Header[0] == B2Vc_CommandAdresse)
                      ? B2BSc_RBit : B2BSc_CBit;
        /* Frametyp im Byte 2 (Index 1) */
        FrameTypIndex = B2BSc_X75CommandByte;
    }
    else
    {
#       if defined(B2V42LAPM)
        if ( (B2Vc_Service == B2C_ServiceX75WithV42LapM)
#            if defined(COMPRESSION)
             || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#            endif /* defined(COMPRESSION) */
           )
        {
            /* Fehler wenn: Dlci/Cr-Byte(Ea-Bit=0) oder Dlci(Ea-Bit=1) */
            if ( AreAllBits1(Header[B2CSc_Q921SapiByte], B2BSc_Q921EaBit)
                 || AreAllBits0(Header[B2CSc_Q921TeiByte], B2BSc_Q921EaBit)
               )
            {
#               if MDebug_SourcePosition || MDebug_HistoryAfterLoading
                MMd_SourcePosition(B2Vc_ChanId);
#               endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
                B2VSc_FrameCommand = B2BSc_Undef;
                return;
            }
            /* Dlci wie im D-Kanal das Sapi Byte extrahieren */
            B2VSc_Dlci = B2MSc_GetMod128Address(Header);
            if (B2MSc_Q921GetCrBit(Header[B2CSc_Q921SapiByte]))
            {
                B2VSc_CrBit = (B2Vc_Initiator) ? B2BSc_RBit : B2BSc_CBit;
            }
            else
            {
                B2VSc_CrBit = (B2Vc_Initiator) ? B2BSc_CBit : B2BSc_RBit;
            }
        }
        else
#       endif /* defined(B2V42LAPM) */
        {
            /* Fehler wenn: Sapibyte(Ea-Bit=0) oder Tei-Byte(Ea-Bit=1) */
            if ( AreAllBits1(Header[B2CSc_Q921SapiByte], B2BSc_Q921EaBit)
                 || AreAllBits0(Header[B2CSc_Q921TeiByte], B2BSc_Q921EaBit)
               )
            {
#               if MDebug_SourcePosition || MDebug_HistoryAfterLoading
                MMd_SourcePosition(B2Vc_ChanId);
#               endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
                B2VSc_FrameCommand = B2BSc_Undef;
                return;
            }
            if ( ChM_IsDChan(B2Vc_ChanId)
                 && FV2[ChM_GetChannelInterface(B2Vc_ChanId)]
               )
            {
                /* Festverbindung ohne D-Kanal. Beide EndgerÑte spielen */
                /* DTE. Deswegen C/R invertieren, dann wird Remote als DCE */
                /* gesehen */
                Header[B2CSc_Q921SapiByte] ^= 0x02;
            }
#           if defined(V120)
            if ( (B2Vc_Service == B2C_ServiceX75WithV120Transparent)
                 || (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
               )
            {
                B2VSc_V120Lli = B2MSc_GetMod128Address(Header);
                B2VSc_CrBit = (B2MSc_Q921GetCrBit(Header[B2CSc_Q921SapiByte]))
                              ? B2BSc_RBit : B2BSc_CBit;
            }
            else
#           endif /* defined(V120) */
            {
                B2VSc_Sapi = B2MSc_Q921GetSapi(Header[B2CSc_Q921SapiByte]);
                B2VSc_Tei = B2MSc_Q921GetTei(Header[B2CSc_Q921TeiByte]);
                B2VSc_CrBit = (B2MSc_Q921GetCrBit(Header[B2CSc_Q921SapiByte]))
                              ? B2BSc_CBit : B2BSc_RBit;
            }
        }
        /* Frametyp im Byte 2 (Index 1) */
        FrameTypIndex = B2CSc_Q921FirstCommandByte;
    }
    if ( B2M_IsModulo8
         || AreAllBits1(Header[FrameTypIndex], B2BSc_X75UFrameBits)
       )
    {
        /* Frage P/F-Bit ab */
        B2VSc_PfBit = (AreAllBits1(Header[FrameTypIndex], B2BSc_X75PfBit))
                      ? B2BSc_FBitSet : B2BSc_FBitZero;
    }
    else
    {
        B2VSc_PfBit = ( AreAllBits1( Header[FrameTypIndex + 1],
                                     B2BSc_X75PfBit128
                                   )
                      ) ? B2BSc_FBitSet : B2BSc_FBitZero;
    }
    /* Ist es ein UFrame ? */
    if (AreAllBits1(Header[FrameTypIndex], B2BSc_X75UFrameBits))
    {
        B2Sc_ScanUframe(Header, FrameTypIndex);
        return;
    }
    B2Sc_ScanSIframe(Header, FrameTypIndex);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static int B2Sc_X75PruefeLaengen
       (B2TRx_X75Buffer      *B2Rx_CurrentBuffer)
{
    USHORT                   CheckLaenge;
#   if ! defined(NO_BCHANNEL)
    USHORT                   BDataLength;
#   endif /* ! defined(NO_BCHANNEL) */

    if (B2VSc_FrameTyp == B2BSc_Iframe)
    {
        if (ChM_IsDChan(B2Vc_ChanId))
        {
            assert(B2VcRx_CurrBufferCapiHandle == UNDEF_BDATA);
            DDATA_GetActLength
            ((DDATA) B2VcRx_CurrBufferB3Handle, &CheckLaenge);
            if (CheckLaenge > B2CCo_LapDMaxIframeSizeN201)
            {
#               if MDebug_SourcePosition || MDebug_HistoryAfterLoading
                MMd_SourcePosition(B2Vc_ChanId);
#               endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
                return B2CSc_FrmrInfoFieldToLong;
            }
        }
#       if ! defined(NO_BCHANNEL)
        else
        {
            if ( (B2VcRx_CurrBufferCapiHandle != UNDEF_BDATA)
#                if defined(COMPRESSION)
                 /* Bei B2C_ServiceX75WithV42Bis und bei */
                 /* B2C_ServiceX75WithV42BisLapM ist Ebene3 + BData noch */
                 /* komprimiert. Ausserdem CapiHandle unbekannt. */
                 && (B2Vc_Service != B2C_ServiceX75WithV42Bis)
#                if defined(B2V42LAPM)
                 && (B2Vc_Service != B2C_ServiceX75WithV42BisLapM)
#                endif /* defined(B2V42LAPM) */
#                endif /* defined(COMPRESSION) */
               )
            {
                /* Hole tatsÑchliche empfangenen Anzahl Bytes */
                CheckLaenge = BDATA_GetActLength( B2VcRx_CurrBufferCapiHandle,
                                                  &BDataLength
                                                );
                B2VcRx_CurrBufferCapiHandle = UNDEF_BDATA;
                if (BDataLength > CheckLaenge)
                {
#                   if MDebug_SourcePosition || MDebug_HistoryAfterLoading
                    MMd_SourcePosition(B2Vc_ChanId);
#                   endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
                    return B2CSc_FrmrInfoFieldToLong;
                }
            }
        }
#       endif /* ! defined(NO_BCHANNEL) */
    }
    CheckLaenge = B2Sc_CalculateHeaderLength
                  (B2VSc_FrameTyp, B2VSc_FrameCommand);
    /* Ist der X75-Kopf Åberhaupt empfangen worden ? */
    if (B2VcRx_CurrBufferStoredLength < CheckLaenge)
    {
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        return B2CSc_FrmrIgnoreFrame;
    }
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    /* ﬁﬂﬂﬂ SonderfÑlle bei Compression / bzw. Ignorierung (X75 Only) ﬂﬂﬂ› */
    switch (B2VSc_FrameCommand)
    {
#       if defined(COMPRESSION)
        case B2BSc_Ua :
            /* X31/D-Kanal-Ua-Frame darf kein Xid-Infopart haben. Deshalb */
            /* Standart-LÑngenprÅfung */
            if (! ChM_IsBChan(B2Vc_ChanId))
            {
                break;
            }
            /* Ua ohne Xid-Infopart ? */
            if (B2VcRx_CurrBufferStoredLength == CheckLaenge)
            {
                return B2CSc_FrmrNoReason;
            }
            /* Ua mit Xid-Infopart aber Service != */
            /* <B2C_ServiceX75WithV42Bis, B2C_ServiceX75WithV42BisLapM> ? */
            if ( ( B2VcRx_CurrBufferStoredLength
                   == (CheckLaenge + B2C_X75XidInfoSize)
                 ) && (B2Vc_Service != B2C_ServiceX75WithV42Bis)
#                if defined(B2V42LAPM)
                 && (B2Vc_Service != B2C_ServiceX75WithV42BisLapM)
#                endif /* defined(B2V42LAPM) */
               )
            {
                return B2CSc_FrmrNoReason;
            }
            /* Weiter wie <B2BSc_Xid> */
#       endif /* defined(COMPRESSION) */
        case B2BSc_Xid :
            /* Habe entweder Xid oder Ua mit Xid-Anteil. Pures Ua kommt */
            /* hier nicht an. */
            switch (B2Vc_Service)
            {
#               if defined(COMPRESSION)
                case B2C_ServiceX75WithV42Bis :
#               if defined(B2V42LAPM)
                case B2C_ServiceX75WithV42BisLapM :
#               endif /* defined(B2V42LAPM) */
                    break;
#               endif /* defined(COMPRESSION) */
#               if defined(B2V42LAPM)
                case B2C_ServiceX75WithV42LapM :
                    break;
#               endif /* defined(B2V42LAPM) */
                default :
#                   if MDebug_SourcePosition || MDebug_HistoryAfterLoading
                    MMd_SourcePosition(B2Vc_ChanId);
#                   endif /* MDebug_SourcePosition */
                          /* || MDebug_HistoryAfterLoading */
                    /* XidPart ohne V42Bis/LapM-Service ignorieren */
                    return B2CSc_FrmrIgnoreFrame;
            }
            /* Der Irq-Handler addiert die HeaderlÑnge & InfolÑnge */
            /* gemeinsam als wenn sie hintereinander abgelegt worden wÑren. */
            /* Deshalb die Headergrî·e abziehen. */
            B2VcRx_CurrBufferStoredLength -= CheckLaenge;
            B2VcRx_CurrBufferTotalLength -= CheckLaenge;
#           if defined(B2V42LAPM)
            if ( ( (B2Vc_Service == B2C_ServiceX75WithV42LapM)
#                  if defined(COMPRESSION)
                   || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#                  endif /* defined(COMPRESSION) */
                 ) && (B2VSc_FrameCommand == B2BSc_Xid)
               )
            {
                /* Der Nutzteil wird spÑter getestet */
                return B2CSc_FrmrNoReason;
            }
#           endif /* defined(B2V42LAPM) */
            /* Jetzt mu· Grî·e dem Xid-Infofeld entsprechen */
#           if MDebug_SourcePosition || MDebug_HistoryAfterLoading
            if (B2VcRx_CurrBufferTotalLength != B2C_X75XidInfoSize)
            {
                MMd_SourcePosition(B2Vc_ChanId);
            }
#           endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
            return (B2VcRx_CurrBufferTotalLength != B2C_X75XidInfoSize)
                   ? B2CSc_FrmrIgnoreFrame : B2CSc_FrmrNoReason;
    }
#   else /* COMPRESSION || defined(B2V42LAPM) */
    if (B2VSc_FrameCommand == B2BSc_Xid)
    {
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        return B2CSc_FrmrIgnoreFrame;
    }
#   endif /* COMPRESSION || defined(B2V42LAPM) */
#   if MDebug_SourcePosition || MDebug_HistoryAfterLoading
    if (B2VcRx_CurrBufferStoredLength > CheckLaenge)
    {
        MMd_SourcePosition(B2Vc_ChanId);
    }
#   endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
    /* Jedes X75_Frame ungleich Frmr hat LÑnge = Min */
    return (BYTE) ((B2VcRx_CurrBufferStoredLength > CheckLaenge)
                  ? B2CSc_FrmrInvalidLength : B2CSc_FrmrNoReason);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(V120)
static void B2V_V120HeaderExtrahieren(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    BYTE                     *Header;

    /* Selektiere das Frame */
    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    /* Wo steht der Kopf des V120-Frameteil. AbhÑngig vom Frametyp. */
    if (B2VSc_FrameTyp != B2BSc_Iframe)
    {
        /* Uframes und Sframes dÅrfen nach unserem jetzigen Kenntnissstand */
        /* keinen V120-Header haben ? Also durch die normale PrÅfroutine */
        /* schicken */
        return;
    }
    /* Gibt es keinen V120-Header ? */
    if (B2VcRx_CurrBufferStoredLength <= B2CCo_X75SizeOfSIHeader128)
    {
        /* Bei Iframes ist das ein echter Fehler. */
#       if (! defined(NDEBUG))
        CA_PRINTF("V120:H-Byte bei IFrame fehlt");
#       endif /* (! defined(NDEBUG)) */
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        B2VSc_FrameCommand = B2BSc_Undef;
        return;
    }
    Header = &B2VcRx_CurrBufferFrame[B2CCo_X75SizeOfSIHeader128];
    B2VSc_V120ExtensionBit = IsAnyBit1(*Header, B2BSc_V120ExtensionBit);
    B2VSc_V120CsByteFollow = (! B2VSc_V120ExtensionBit)
                             && ( B2VcRx_CurrBufferStoredLength
                                  > B2CCo_X75SizeOfSIHeader128
                                );
    B2VSc_V120BreakBit = IsAnyBit1(*Header, B2BSc_V120BreakBit);
    B2VSc_V120C12Bits = (BYTE) B2MSc_GetV120C12Bits(*Header);
    B2VSc_V120FrameBeginBit = IsAnyBit1(*Header, B2BSc_V120FrameBeginBit);
    B2VSc_V120FrameEndBit = IsAnyBit1(*Header, B2BSc_V120FrameEndBit);
    if (B2VSc_V120CsByteFollow)
    {
        Header++;
#       if (! defined(NDEBUG))
        CA_PRINTF("V120:CS-Byte received(%x)", *Header);
#       endif /* (! defined(NDEBUG)) */
        B2VSc_V120DataReadyBit = IsAnyBit1(*Header, B2BSc_V120DataReadyBit);
        B2VSc_V120ReadyToSendBit
                               = IsAnyBit1(*Header, B2BSc_V120ReadyToSendBit);
        B2VSc_V120ReadyToReceiveBit
                            = IsAnyBit1(*Header, B2BSc_V120ReadyToReceiveBit);
    }
    /* Dem PrÅflÑngen-Scanner den V120-Header vorenthalten. */
    B2VcRx_CurrBufferStoredLength -= ( (B2VSc_V120CsByteFollow)
                                       ? B2CCo_V120MaxHeaderSize
                                       : B2CCo_V120MinHeaderSize
                                     );
}
#endif /* definded(V120) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
int B2Sc_X75ScanFrame(void)
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    B2MRx_SelectCurrBuffer(B2Vc_Handle);
    /* Merke den letzten Header (z.B. fÅr Frmr) */
    memcpy( B2Vc_LastScanHeader, B2VcRx_CurrBufferFrame,
            min(sizeof(B2Vc_LastScanHeader), B2VcRx_CurrBufferStoredLength)
          );
    B2Sc_X75SplittFrame(B2VcRx_CurrBufferFrame);
    /* B2BSc_FBitSet == B2BSc_PBitSet*/
    B2VSc_IsPFBitSet = B2VSc_PfBit == B2BSc_FBitSet;
    B2VSc_IsCommand = B2VSc_CrBit == B2BSc_CBit;
    B2VSc_IsFBitSet = B2VSc_IsPFBitSet && (! B2VSc_IsCommand);
    B2VSc_IsPBitSet = B2VSc_IsPFBitSet && B2VSc_IsCommand;
#   if MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxFrame
    MMd_E2X75ScanRxFrame();
#   endif /* MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxFrame */
    /* BZGL. EBENE2: Hat der Irq-Handler Bytes verworfen wegen Overrun */
    /* oder sind zuviel Bytes empfangen worden ? */
    /* Erst nach Splitting Overrun prÅfen. -> Falls wenigstens Kopf */
    /* kann dieser analysiert werden um C/R und P/F zu erhalten. */
    if ( (B2VcRx_CurrBufferTotalLength != B2VcRx_CurrBufferStoredLength)
#        if (! defined(COMPRESSION)) && (! defined(B2V42LAPM))
         && (B2VSc_FrameCommand != B2BSc_Xid)
#        endif /* (! defined(COMPRESSION)) && (! defined(B2V42LAPM)) */
       )
    {
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        return B2CSc_FrmrInvalidLength;
    }
    /* Ist das Controlfeld unbekannt. */
    if (B2VSc_FrameCommand == B2BSc_Undef)
    {
#       if MDebug_SourcePosition || MDebug_HistoryAfterLoading
        MMd_SourcePosition(B2Vc_ChanId);
#       endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
        return B2CSc_FrmrUndefControlField;
    }
#   if defined(V120)
    if (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
    {
        B2V_V120HeaderExtrahieren();
        /* Hatte V120-Header ein Fehler ? */
        if (B2VSc_FrameCommand == B2BSc_Undef)
        {
#           if MDebug_SourcePosition || MDebug_HistoryAfterLoading
            MMd_SourcePosition(B2Vc_ChanId);
#           endif /* MDebug_SourcePosition || MDebug_HistoryAfterLoading */
            return B2CSc_FrmrInvalidLength;
        }
    }
#   endif /* definded(V120) */
    return B2Sc_X75PruefeLaengen(B2Rx_CurrentBuffer);
}
