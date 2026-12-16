/*---------------------------------------------------------------------------*\

 * $Id: b2_rx.c 1.49 2004/08/20 09:53:30Z MPlein Exp $

 * $Log: b2_rx.c $
 * Revision 1.49  2004/08/20 09:53:30Z  MPlein
 * -MP: Kosmetik
 * Revision 1.48  2004/08/20 09:02:22Z  NPansch
 * - NP: 64-Bit: Warnings beseitigt
 * Revision 1.47  2004/07/14 17:52:33Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.46  2004/07/14 11:35:51Z  NPansch
 * - NP/MP: if () (Klammern!)
 * Revision 1.45  2004/06/02 08:00:24Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.44  2004/04/27 12:38:36Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.43  2002/11/05 08:24:36Z  Mplein
 * -MP: Dtrace auch bei Invalid-D2-Frames
 * Revision 1.42  2002/01/17 12:13:09Z  mplein
 * -MP: Kosmetik
 * Revision 1.41  2002/01/11 13:16:02Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.40  2001/10/24 12:06:42Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.39  2001/07/18 09:40:49Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.38  2001/05/09 13:08:15Z  mplein
 * -MP: ‹berfl¸ssige Parameter weg bei MBuf
 * Revision 1.37  2001/05/08 15:36:44Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.36  2001/02/15 15:01:39Z  mplein
 * -MP: C4 + X.31: Incoming Call auf Controller 2..4 failed
 *      Machinenselektion war ¸ber Channeltyp und Tei:
 *      ChannelNr damit immer 0
 * Revision 1.35  2001/01/23 10:18:05Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.34  2000/09/12 11:37:13Z  HJOrtmann
 * - HJO/MP: DKanal first RxIRQ kann Daten vor AKT_IND alloziieren
 * Revision 1.33  2000/08/24 11:13:52Z  HJOrtmann
 * - MP: mdebug
 * Revision 1.32  2000/07/10 14:22:29Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.31  1999/09/06 13:10:37Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.30  1999/06/11 09:20:58  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.29  1999/05/04 13:19:51  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.28  1999/03/30 11:21:26  HJOrtmann
 * - HJO/MP: AutoFrame jetzt auch mit V.42bis Compression
 * Revision 1.27  1998/11/11 16:14:02  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.26  1998/01/16 15:23:37  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.25  1998/01/14 09:13:23  HJOrtmann
 * - HJO/MP: unbekannte XIDs ignorieren (Autoframe PrÅfung)
 * Revision 1.24  1998/01/13 14:53:05  HJOrtmann
 * - HJO/MP: Incomming XID bei Autoframe als X.75 Part betrachten (und ignorieren)
 * Revision 1.23  1997/12/19 11:40:56  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.22  1997/04/22 12:46:28  HJORTMANN
 * - HJO: Trace B2/d2...
 * Revision 1.21  1997/04/22 07:44:38  HJORTMANN
 * - HJO: TraceD2/B2 mit B-Kanal Information
 * Revision 1.20  1997/03/05 14:47:41  HJORTMANN
 * - HJO: B2Trace auch fÅr X.31
 * Revision 1.19  1997/03/04 22:43:02  HJORTMANN
 * - HJO: B2/3 Trace ermîglichen
 * Revision 1.18  1997/02/12 16:29:22  HJORTMANN
 * - HJO: Autoframe L¸cke (Abbau vor erstem Frame) geschlossen
 * Revision 1.17  1997/01/30 14:59:45  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.16  1997/01/28 15:23:44  HJORTMANN
 * - HJO: Dummy öbergabeparameter mi richtigem Typ anlegen
 * Revision 1.15  1996/12/12 10:48:13  HJORTMANN
 * - HJO/MP: bei zu kurzen Frames im D-Kanal sauberes Verlassen des IRQHandlers
 * Revision 1.14  1996/12/11 13:36:34  HJORTMANN
 * - HJO: CHECK_X75 als option eingebaut
 * Revision 1.13  1996/10/29 20:41:28  HJORTMANN
 * - HJO: assert unterschiedlich fÅr X.31/ohne X.31
 * Revision 1.12  1996/10/29 20:35:07  HJORTMANN
 * - HJO: channel.h includen
 * Revision 1.11  1996/10/29 18:11:02  HJORTMANN
 * - HJO/MP: D2/B2/X31 nach StateDiagramm neu
 * Revision 1.10  1996/10/07 12:16:31  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.9  1996/09/19 11:44:10  HJORTMANN
 * - HJO/MP: Autoframeerkennung - Klammern vergessen
 * Revision 1.8  1996/09/09 15:08:43  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.7  1996/07/24 18:36:53  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.6  1996/07/18 16:39:50  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.5  1996/06/21 15:57:57  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.4  1996/06/17 19:59:07  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.3  1996/06/17 17:39:08  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/04/23 16:50:19  HJORTMANN
 * -HJO/MP: AUTOFRAME eingebaut
 * Revision 1.1  1996/03/08 16:21:23  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "b3_irq.h"
#include "ddata.h"
#include "d2_base.h"
#include "b2_scan.h"
#include "mem_sub.h"
#include "channel.h"
#include "trace.h"
#include "mdebug.h"
#include "debug.h"
#if defined(B2V42LAPM) || defined(DTRANSP_OVER_B)
#include "queues.h"
#include "messages.h"
#endif /* defined(B2V42LAPM) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 * Ablage der Daten, die NICHT im X75/Q921-HEADER abgelegt werden. Das sind
 *   o  Iframes Ebene 3, ...
 *   o  Ua/Xid-Informations
\*-------------------------------------------------------------------------*/
static B2DATA B2Rx_IrqX75NonLayer2Handler
     ( BYTE                  *IncomingBuffer,
       USHORT                Count,
       E1_RX_INFO            *IrqRxInfo,
       B2DATA                Handle,
       BYTE                  FrameTypIndex
     )
{
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    B2T_XidRxInfoPart        *B2Rx_RxXidInfo;
    int                      ZuspeicherndeLaenge;
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */

    B2MRx_SelectCurrBuffer(Handle);
    assert(B2VcRx_CurrBufferHeaderAreStored);
    /* Unterscheide D-Kanal und X31/B-Kanal */
    if (ChM_IsDChan(B2Vc_ChanId))
    {
        /* Ui's werden nur im X75-Header gespeichert. */
        if ( B2MSc_IsIframe(B2VcRx_CurrBufferFrame[FrameTypIndex])
             || B2MSc_IsUiFrame(B2VcRx_CurrBufferFrame[FrameTypIndex])
           )
        {
            B2VcRx_CurrBufferB3Handle = (B3DATA) DDATA_RxAlloc
                                                 ( IncomingBuffer, Count,
                                                   IrqRxInfo
                                                 );
        }
        else
        {
            B2VcRx_CurrBufferTotalLength += Count;
        }
        return Handle;
    }
    /* X31/B-Kanal Behandlung */
#   if (! defined(NO_BCHANNEL))
    if (B2MSc_IsIframe(B2VcRx_CurrBufferFrame[FrameTypIndex]))
    {
#       if defined(COMPRESSION)
        if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#            if defined(B2V42LAPM)
             || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#            endif /* defined(B2V42LAPM) */
           )
        {
            B2VcRx_CurrBufferV42BisHandle
                              = B2_V42bisRxIrqHandler
                                ( B2Vc_ChanId, IncomingBuffer, Count,
                                  &B2VcRx_CurrBufferHeaderAreStored, IrqRxInfo
                                );
        }
        else
#       endif /* defined(COMPRESSION) */
        {
            B2VcRx_CurrBufferB3Handle = B3_RxIrqHandler
                                        ( B2Vc_ChanId, IncomingBuffer, Count,
                                          &B2VcRx_CurrBufferCapiHandle,
                                          &B2VcRx_CurrBufferHeaderAreStored,
                                          IrqRxInfo, (NCCI) B2Vc_Ncci
                                        );
        }
        return Handle;
    }
#   endif /* (! defined(NO_BCHANNEL)) */
    B2VcRx_CurrBufferTotalLength += Count;
#   if defined(COMPRESSION) || defined(B2V42LAPM)
    /* Ua/Xid im BKanal kînnen Xid-Infopart haben */
    /* Wenn Ua/Xid, dann ist LÑnge > 0, sonst vorher Return */
    if ( ( B2MSc_IsXidFrame(B2VcRx_CurrBufferFrame[FrameTypIndex])
#          if defined(COMPRESSION)
           || B2MSc_IsUaFrame(B2VcRx_CurrBufferFrame[FrameTypIndex])
#          endif /* defined(COMPRESSION) */
         ) && (ChM_IsBChan(B2Vc_ChanId))
       )
    {
        /* Gib freie Struktur */
        B2Rx_RxXidInfo = MEM_SubAlloc(NULL, sizeof(B2T_XidRxInfoPart));
        if (B2Rx_RxXidInfo == NULL)
        {
            /* Kein Speicher mehr frei. Frame ignorieren und auf */
            /* Retransmission warten */
            B2Rx_FreeBufferToIrqAccess(Handle);
            return UNDEF_B2DATA;
        }
        /* Merke Frame in der Rx-Xid-Liste */
        Liste_Append(&B2Vc_RxXidInfoPartList, B2Rx_RxXidInfo);
        /* Ablage des Xid-Infoparts */
        /* Damit spÑter Handle dem Infopart zugeordnet werden kann. */
        B2V_XidB2Handle = (USHORT) Handle;
        /* Nur das was unterstÅtzt wird abspeichern. */
        ZuspeicherndeLaenge = min(Count, B2C_X75XidInfoSize);
        /* Lege alles ab, was erlaubt und vorhanden. */
        memcpy(B2V_XidB2InfoFeld, IncomingBuffer, ZuspeicherndeLaenge);
        /* Akkumuliere die bereits empfangenen Bytes. */
        B2VcRx_CurrBufferStoredLength += ZuspeicherndeLaenge;
        /* Informationen fÅr die Ebene 1, wie es weitergeht */
        IrqRxInfo->TotalRxLength = &B2VcRx_CurrBufferTotalLength;
        IrqRxInfo->RealRxLength = &B2VcRx_CurrBufferStoredLength;
        /* Wenn Xid noch nicht komplett empfangen, Irq-Handler anweisen. */
        /* Anderfalls ist IrqRxInfo->RestByteLimitRx = 0 vorinitialisiert. */
        if (Count < B2C_X75XidInfoSize)
        {
            IrqRxInfo->RestByteLimitRx = B2C_X75XidInfoSize - Count;
            IrqRxInfo->NextRxAddress = &B2V_XidB2InfoFeld
                                        [ZuspeicherndeLaenge];
        }
        /* Irq-Handler addierte die HeaderlÑnge & InfolÑnge gemeinsam */
        /* als wenn sie hintereinander abgelegt worden wÑren. Mu· im */
        /* Scanner beachtet und korrigiert werden. */
    }
#   endif /* defined(COMPRESSION) || defined(B2V42LAPM) */
    return Handle;
}
/*-------------------------------------------------------------------------*\
 * Auf selektierter Machine den Irq-Request fÅr X75-Mode behandeln.
\*-------------------------------------------------------------------------*/
static B2DATA B2Rx_IrqX75HandlerCurrentMachine
     ( BYTE                  *IncomingBuffer,
       USHORT                Count,
       E1_RX_INFO            *IrqRxInfo
     )
{
    BYTE                     FrameTypIndex;
    B2DATA                   Handle;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;

    assert(Count > 0);
    /* Was nicht sein kann, da· nicht sein darf. Also testen. */
    if (Count == 0)
    {
        return UNDEF_B2DATA;
    }
    if ((B2Vc_State == B2C_State0_Initial) && (! ChM_IsDChan(B2Vc_ChanId)))
    {
        return UNDEF_B2DATA;
    }
#   if (! defined(NO_BCHANNEL))
    if (ChM_IsBChan(B2Vc_ChanId))
    {
        switch (B2Vc_Service)
        {
#           if defined(V120)
            case B2C_ServiceX75WithV120Asynchron :
            case B2C_ServiceX75WithV120Transparent :
                if ( ! B2MSc_CheckHighMod128Address
                       (IncomingBuffer, Count, B2Vc_Lli)
                   )
                {
                    return UNDEF_B2DATA;
                }
                /* Korrektur : Frametyp im Byte 3 (Index 2) */
                FrameTypIndex = B2CSc_Q921FirstCommandByte;
                break;
#           endif /* definded(V120) */
#           if defined(B2V42LAPM)
#           if defined(COMPRESSION)
            case B2C_ServiceX75WithV42BisLapM :
#           endif /* definded(COMPRESSION) */
            case B2C_ServiceX75WithV42LapM :
                if ( ! B2MSc_CheckHighMod128Address
                       (IncomingBuffer, Count, B2Vc_Dlci)
                   )
                {
                    return UNDEF_B2DATA;
                }
                /* Korrektur : Frametyp im Byte 3 (Index 2) */
                FrameTypIndex = B2CSc_Q921FirstCommandByte;
                break;
#           endif /* defined(B2V42LAPM) */
            default :
                if (B2MSc_ErrorInAddress(IncomingBuffer))
                {
#                   if defined(AUTOFRAME)
                    /* Das erste (nach SABM) empfangene Frame sollte nicht */
                    /* vom Interrupthandler verworfen werden, deswegen */
                    /* Signalisierung an den Scanner --> schneller Abbau */
                    if (B2Vc_AutoFrameToX75)
                    {
                        /* Zerstîre das Frame */
                        Count = 1;
                        /* Und weiter in die normale X.75 laufen lassen */
                    }
                    else
#                   endif /* defined(AUTOFRAME) */
                    {
                        return UNDEF_B2DATA;
                    }
                }
                /* Korrektur : Frametyp im Byte 2 (Index 1) */
                FrameTypIndex = B2BSc_X75CommandByte;
                break;
        }
    }
    else
#   endif /* (! defined(NO_BCHANNEL)) */
    {
        /* Byte 3 (Index 2) enthÑlt den Frametyp */
        FrameTypIndex = B2CSc_Q921FirstCommandByte;
    }
    /* B2-Struktur zur Aufnahme der Daten ermitteln */
    Handle = B2Rx_IrqGetFreeHandle();
    if (Handle == B2CRx_NoHandle)
    {
        return UNDEF_B2DATA;
    }
    B2MRx_SelectCurrBuffer(Handle);
    /* Jetzt Ablage der Daten fÅr die B2 */
    B2VcRx_CurrBufferHeaderAreStored = TRUE;
    B2VcRx_CurrBufferCapiHandle = UNDEF_BDATA;
    B2VcRx_CurrBufferB3Handle = UNDEF_B3DATA;
#   if defined(COMPRESSION)
    B2VcRx_CurrBufferV42BisHandle = UNDEF_B3DATA;
#   endif /* defined(COMPRESSION) */
    /* LÑnge des X75-Header ermitteln. Wenn Count < "erwarteter LÑnge" */
    /* dann <Count> ablegen. ACHTUNG: Sonderheader werden NICHT */
    /* berÅcksichtigt (z.B. V120) */
    B2VcRx_CurrBufferStoredLength
                 = B2Sc_IrqGetFrameLen(IncomingBuffer, FrameTypIndex, Count);
    B2VcRx_CurrBufferTotalLength = B2VcRx_CurrBufferStoredLength;
    memcpy( B2VcRx_CurrBufferFrame, IncomingBuffer,
            B2VcRx_CurrBufferStoredLength
          );
    Count -= B2VcRx_CurrBufferStoredLength;
    if (Count == 0)
    {
        /* Wo soll akkumliert werden */
        IrqRxInfo->TotalRxLength = &B2VcRx_CurrBufferTotalLength;
        return B2MRx_HandleForLayer1(Handle);
    }
    IncomingBuffer += B2VcRx_CurrBufferStoredLength;
    return B2MRx_HandleForLayer1( B2Rx_IrqX75NonLayer2Handler
                                  ( IncomingBuffer, Count, IrqRxInfo,
                                    Handle, FrameTypIndex
                                  )
                                );
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(AUTOFRAME)
static BOOL B2Rx_IsValidSabmOrXid
     ( BYTE                  *IncomingBuffer,
       USHORT                Count
     )
{
    #define B2MRx_GetNonFrmrSize \
            ( (B2M_IsModulo8) ? B2CCo_X75SizeOfSIUHeaderNonFrmr8 \
                              : B2CCo_X75SizeOfUHeaderNonFrmr128 \
            )
    if (B2MSc_ErrorInAddress(IncomingBuffer))
    {
        return FALSE;
    }
    if (IncomingBuffer[1] == (B2BSc_X75SabmLapB | B2BSc_X75PfBit))
    {
        return Count == ((USHORT) B2MRx_GetNonFrmrSize);
    }
    if (IncomingBuffer[1] == (B2BSc_X75Xid | B2BSc_X75PfBit))
    {
        return Count > ((USHORT) B2MRx_GetNonFrmrSize);
    }
    return FALSE;
    #undef B2MRx_GetNonFrmrSize
}
#endif /* defined(AUTOFRAME) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
static B2DATA B2Rx_IrqPPPoEHandlerCurrentMachine
      ( BYTE                 *IncomingBuffer,
        USHORT               Count
      )
{
    MBUF                     *Paket;
    B2TRx_X75Buffer          *B2Rx_CurrentBuffer;
    B2DATA                   Handle;

    switch (B2Vc_State)
    {
        case B2C_State6_AwaitingReleaseUa :
        case B2C_State7_Data :
        case B2C_State5_AwaitingEstablishUa :
            break;
        default :
            return UNDEF_B2DATA;
    }
    /* ﬁﬂﬂﬂ Zum aufrÑumen die PPPoE-Frame-Information speichern. ﬂﬂﬂ› */
    Handle = B2Rx_IrqGetFreeHandle();
    if (Handle == B2CRx_NoHandle)
    {
        return UNDEF_B2DATA;
    }
    B2MRx_SelectCurrBuffer(Handle);
    /* ﬁﬂﬂﬂ PPPoE-Frame erzeugen. ﬂﬂﬂ› */
    Paket = Mbuf_MALLOC(Count);
    if (Paket == NULL)
    {
        B2Rx_FreeBufferToIrqAccess(Handle);
        return UNDEF_B2DATA;
    }
    memcpy(Mbuf_CPTR(Paket, 0), IncomingBuffer, Count);
    if (PPPoEIsPPPoEFrame(Paket))
    {
        /* Jetzt Ablage der Daten fÅr die B2 */
        B2VcRx_CurrBufferHeaderAreStored = TRUE;
        /* Merke die PPPoE-Adresse */
        B2VcRx_CurrBufferFrame = (BYTE *) Paket;
        /* <B2VcRx_CurrBufferFrameState> alles ausser <B2CRx_AccessIrq> */
        B2VcRx_CurrBufferFrameState = B2CRx_WaitForConf;
        return B2MRx_HandleForLayer1(Handle);
    }
    Mbuf_FREE(Paket);
    B2Rx_FreeBufferToIrqAccess(Handle);
    return UNDEF_B2DATA;
}
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*\
 * Machine ist selektiert, bearbeite jetzt den Irq-Request
\*-------------------------------------------------------------------------*/
static B2DATA B2Rx_IrqHandlerCurrentMachine
     ( BYTE                  *IncomingBuffer,
       USHORT                Count,
       E1_RX_INFO            *IrqRxInfo
     )
{
#   if (! defined(NO_BCHANNEL))
    BDATA                    CapiHandle;
    BOOL                     HeaderStoredInLayer3;
#   endif /* (! defined(NO_BCHANNEL)) */

#   if defined(AUTOFRAME)
    /* Bei Autoframe, jetzt entscheiden, welches Protokoll gilt */
    if (B2Vc_Service == B2C_ServiceAutoFrame)
    {
        switch (B2Vc_State)
        {
            case B2C_State4_Disconnect :
            case B2C_State6_AwaitingReleaseUa :
            case B2C_State7_Data :
            case B2C_State8_TimerRecovery :
                break;
            default :
                return UNDEF_B2DATA;
        }
        /* GÅltiges X.75 Frame (Sabm/Xid) ? */
        if (! B2Rx_IsValidSabmOrXid(IncomingBuffer, Count))
        {
            B2Vc_Service = B2C_ServiceTransparent;
        }
        else
        {
#           if defined(COMPRESSION)
            B2Vc_Service = B2C_ServiceX75WithV42Bis;
#           else /* defined(COMPRESSION) */
            B2Vc_Service = B2C_ServiceX75;
#           endif /* defined(COMPRESSION) */
            B2Vc_AutoFrameToX75 = TRUE;
        }
    }
#   endif /* defined(AUTOFRAME) */
    switch (B2Vc_Service)
    {
#       if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
        case B2C_ServiceTransparent :
            switch (B2Vc_State)
            {
                case B2C_State7_Data :
                case B2C_State8_TimerRecovery :
#                   if defined(D2_NO_LAPD) && (! defined(NO_BCHANNEL))
                    if (ChM_IsDChan(B2Vc_ChanId))
                    {
                        if (Count == 0)
                        {
                            return UNDEF_B2DATA;
                        }
                        return (B3DATA) DDATA_RxAlloc
                                        ( IncomingBuffer, Count,
                                          IrqRxInfo
                                        );
                    }
#                   endif /* defined(D2_NO_LAPD) && (!defined(NO_BCHANNEL)) */
                    return B3_RxIrqHandler
                           ( B2Vc_ChanId, IncomingBuffer, Count, &CapiHandle,
                             &HeaderStoredInLayer3, IrqRxInfo,
                             (NCCI) B2Vc_Ncci
                           );
                default :
                    return UNDEF_B2DATA;
            }
#       endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
        case B2C_ServiceX75 :
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42Bis :
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(B2V42LAPM) */
#       endif /* defined(COMPRESSION) */
#       if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
#       endif /* defined(B2V42LAPM) */
#       if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
#       endif /* definded(V120) */
            return B2Rx_IrqX75HandlerCurrentMachine
                   (IncomingBuffer, Count, IrqRxInfo);
#       if defined(PPPoEther)
        case B2C_ServicePPPoE :
            /* <IrqRxInfo> wird nicht verwendet. */
            return B2Rx_IrqPPPoEHandlerCurrentMachine(IncomingBuffer, Count);
#       endif /* defined(PPPoEther) */
    }
    /* Unbekannter Service */
    return UNDEF_B2DATA;
}
/*-------------------------------------------------------------------------*\
 * Selektiere Machine und bearbeite den Irq-Request
\*-------------------------------------------------------------------------*/
B2DATA B2Rx_IrqHandler
       ( USHORT              ChanId,
         BYTE                *IncomingBuffer,
         USHORT              Count,
         E1_RX_INFO          *IrqRxInfo
       )
{
    B2DATA                   Handle;
    B2T_Machine              *B2_OldMachine;
#   if ! defined(D2_NO_LAPD)
    B2T_Tei                  Tei;
#   endif /* ! defined(D2_NO_LAPD) */
    BOOL                     AdressValid;

#   if MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxIrqFrame
    MMd_E2X75ScanRxIrqFrame();
#   endif /* MDebug_HistoryAfterLoading || MDebug_E2X75ScanRxIrqFrame */
    IrqRxInfo->RestByteLimitRx = 0;
    IrqRxInfo->NextRxAddress = NULL;
    IrqRxInfo->TotalRxLength = NULL;
    IrqRxInfo->RealRxLength = NULL;
    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
#   if defined(DTRANSP_OVER_B)
    if (ChM_IsDChan(ChanId))
    {
        /* Selektiere die Machine */
        B2Co_SelectChanInfo(ChC_IsDOverBChan);
        Handle = B2Rx_IrqHandler
                (ChC_IsDOverBChan, IncomingBuffer, Count, IrqRxInfo);
        if (Handle != UNDEF_B2DATA)
        {
            B2_Enqueue32(PH_DATA_IND, Handle, 0, ChC_IsDOverBChan);
        }
    }
#   endif /* defined(DTRANSP_OVER_B) */
    /* Selektiere die Machine */
    B2Co_SelectChanInfo((ChT_Channel) ChanId);
    /* Annahme : Adresse ist okay */
    AdressValid = TRUE;
#   if ! defined(D2_NO_LAPD)
    /* Haben wir "irgendein" DKANAL ? Ebene 1 kennt nur BKanal/DKanal */
    if (ChM_IsDChan(ChanId))
    {
        if (Count < 2)  /* Sapi und Tei mu· mindestens vorhanden sein */
        {
            TraceRxIRQ(ChanId, IncomingBuffer, Count);
            /* Switch Back zur alten Machine */
            B2M_RestoreOldMachine();
            return UNDEF_B2DATA;
        }
        Tei = B2MSc_Q921GetTei(IncomingBuffer[1]);
        switch (B2MSc_Q921GetSapi(IncomingBuffer[0]))
        {
#           if defined(X31)
            case D2C_SapiForX31 :
                if (D2M_IsBroadcastTei(Tei))
                {
                    AdressValid = FALSE;
                }
                else
                {
                    AdressValid = B2Co_SelectDMachinesByTeiAndChanId
                                  ( Tei, (ChT_Channel) ChM_CreateChanId
                                         ( ChM_GetChannelNr(ChanId),
                                           ChC_MixChanId
                                         )
                                  );
                    if (AdressValid)
                    {
                        ChanId = B2Vc_ChanId;
                    }
                }
                break;
#           endif /* defined(X31) */
            case D2C_SapiForCallControl :
            case D2C_SapiForDLManagement :
#               if defined(MULTI_D2)
                /* fÅr Broadcast-Frames wird immer DChanId0 benutzt */
                AdressValid = D2M_IsBroadcastTei(Tei)
                              || B2Co_SelectDMachinesByTeiAndChanId
                                 (Tei, ChanId);
                if (AdressValid)
                {
                    ChanId = B2Vc_ChanId;
                }
#               else
                AdressValid = D2M_IsBroadcastTei(Tei) || (Tei == B2Vc_Tei);
#               endif
                break;
            default :
                AdressValid = FALSE;
                break;
        }
    }
#   endif /* ! defined(D2_NO_LAPD) */
    TraceRxIRQ(ChanId, IncomingBuffer, Count);
    if (AdressValid)
    {
        /* Machine selektiert, verarbeite den Irq-Request */
        Handle = B2Rx_IrqHandlerCurrentMachine
                 (IncomingBuffer, Count, IrqRxInfo);
#       if (! defined(D2_NO_LAPD))
        if ( (Handle != UNDEF_B2DATA) && (! ChM_IsBChan(ChanId))
#            if defined(DTRANSP_OVER_B)
             && (! ChM_IsDOverBChan(ChanId))
#            endif /* defined(DTRANSP_OVER_B) */
           )
        {
            Handle |= (B2Vc_ChanId << 8);
        }
#       endif /* (! defined(D2_NO_LAPD)) */
    }
    else
    {
        /* Adresse nicht okay */
        Handle = UNDEF_B2DATA;
    }
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
    /* Das wars */
    return Handle;
}
