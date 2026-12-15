/*---------------------------------------------------------------------------*\

 * $Id: b2_tx.c 1.46 2004/08/18 10:03:52Z NPansch Exp $

 * $Log: b2_tx.c $
 * Revision 1.46  2004/08/18 10:03:52Z  NPansch
 * -MP: Fehlerhafte ChanIds
 * Revision 1.45  2004/07/28 14:45:07Z  NPansch
 * -NP/MP: Debug && SelectNonBMachine wegen Assert ge‰ndert
 * Revision 1.44  2004/07/14 17:52:34Z  NPansch
 * - MP: D-X75 nach B-Transparent
 * Revision 1.43  2004/06/02 08:00:25Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.42  2004/02/09 13:54:41Z  NPansch
 * Revision 1.41  2003/10/21 09:13:29Z  Mplein
 * -MP: Kosmetik
 * Revision 1.40  2003/10/14 07:01:22Z  strevisany
 * Revision 1.39  2003/10/09 10:22:51Z  Mplein
 * -MP: Bootloader h‰lt D2 k¸nstlich am Leben (D2_Mini.*)
 * Revision 1.38  2002/01/17 12:13:50Z  mplein
 * -MP: Kosmetik
 * Revision 1.37  2002/01/11 13:16:02Z  strevisany
 * -ST: Warnings entfernt
 * Revision 1.36  2001/10/24 12:06:44Z  strevisany
 * - ST: Arm Compiler Warnings beseitigt
 * Revision 1.35  2001/07/18 09:40:52Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.34  2001/05/10 11:12:13Z  mplein
 * -MP: Wenn FRMR gesendet, darf kein S/I-Frame mehr auf die Leitung.
 *      Also auch keine Iframe-Timer gesetzt werden.
 * Revision 1.33  2001/05/08 15:36:48Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.32  2000/08/24 11:13:52Z  HJOrtmann
 * - MP: mdebug
 * Revision 1.31  2000/07/10 14:22:34Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.30  1999/09/06 13:10:42Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.29  1999/06/11 09:21:02  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.28  1999/05/04 13:19:54  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.27  1998/11/11 16:14:04  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.26  1998/05/20 08:07:02  HJOrtmann
 * - MP: Fehler im DEBUGFall verhindert
 * Revision 1.25  1998/04/20 12:07:00  HJOrtmann
 * - MP: Anpassung f¸r MULTI_D2 durchgef¸hrt
 * Revision 1.24  1998/03/09 10:47:01  HJOrtmann
 * - HJO/MP: T1 ƒnderungen (Speichern der B2 Header)
 * Revision 1.23  1998/01/16 15:24:50  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.22  1997/05/29 10:15:04  HJOrtmann
 * - HJO/MP: IFrameT200 Behandlung BugFixed
 * Revision 1.21  1997/04/22 12:46:35  HJORTMANN
 * - HJO: Trace B2/d2...
 * Revision 1.20  1997/04/22 07:44:21  HJORTMANN
 * - HJO: TraceD2/B2 mit B-Kanal Information
 * Revision 1.19  1997/04/11 15:52:39  JSCHIEBERLEIN
 * - JOSH & MP: Kommentar T1_B
 * Revision 1.18  1997/03/05 10:37:12  HJORTMANN
 * - HJO: B2/3 Trace ermîglichen
 * Revision 1.17  1997/01/30 14:59:48  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.16  1996/12/11 13:36:22  HJORTMANN
 * - HJO: CHECK_X75 als option eingebaut
 * Revision 1.15  1996/11/07 17:59:20  HJORTMANN
 * - HJO: CheckConfirmation nicht mehr benîtigt
 * Revision 1.14  1996/11/04 12:53:45  HJORTMANN
 * - HJO: CheckConfirmation wg. StarvationProblem
 * Revision 1.13  1996/11/04 09:53:53  HJORTMANN
 * - HJO/MP: énderungen fÅr Datev (3.04-05)
 * Revision 1.12  1996/10/28 15:58:52  HJORTMANN
 * - HJO: Testausgaben verfeinert
 * Revision 1.11  1996/10/24 12:24:23  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.10  1996/10/07 12:16:33  HJORTMANN
 * - HJO/MP: B1/2 32bit Handles==Adressen, kein MEM_SubOffset...
 * Revision 1.9  1996/09/23 12:47:25  HJORTMANN
 * - HJO/MP: fÅr T1 (MUNICH) SFrames kopieren (T1_B)
 * Revision 1.8  1996/09/09 15:08:56  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.7  1996/07/24 18:37:08  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.6  1996/07/18 16:39:55  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.5  1996/06/21 15:57:59  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.4  1996/06/17 19:59:13  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.3  1996/06/17 17:39:11  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.2  1996/03/28 09:40:47  HJORTMANN
 * - HJO: ReqtoE1Sent Behandlung leichter, weniger fehleranfÑllig
 * (ReqtoE1Sent wird nur noch fÅr X.31/D-Kanal genutzt)
 * Revision 1.1  1996/03/08 16:21:29  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bitmacro.h"
#include "b2_timer.h"
#include "b2_reset.h"
#include "b2_build.h"
#include "b3_irq.h"
#include "b2_irq.h"
#include "messages.h"
#include "queues.h"
#include "ddata.h"
#include "d2_base.h"
#include "b2_scan.h"
#include "trace.h"
#include "mdebug.h"
#include "dconsts.h"
#if defined(B2V42LAPM)
#include "mem_sub.h"
#endif /* defined(B2V42LAPM) */
#if defined(FRITZX)
#include "d2_mini.h"
#endif /* defined(FRITZX) */
/*-------------------------------------------------------------------------*\
 * Welches UFrame soll gesendet werden
\*-------------------------------------------------------------------------*/
static B2DATA B2Tx_IrqGetUFrameHandle
       (E1_TXDATA            IrqTxInfo)
{
    /* Ist irgendein Bit gesetzt ? */
    if (B2VrTx_UFramesBitMap != 0)
    {
#       if defined(B2V42LAPM)
        /* Soll ein Xid (V42) gesandt werden ? XID mu· VOR SABM kommen. */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendXidV42Command))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendXidV42Command);
            /* Erzeuge Xid-Frame */
            IrqTxInfo[0].Bufferlen = B2Bu_UFrame
                                     ( B2CTx_XidV42Handle, B2BSc_Xid,
                                       B2BSc_CBit | B2BSc_PBitZero
                                     );
            /* Header bereits erzeugt */
            return B2CTx_XidV42Handle;
        }
        /* Soll ein Xid (V42) gesandt werden ? XID mu· VOR SABM kommen. */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendXidV42Response))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendXidV42Response);
            /* Erzeuge Xid-Frame */
            IrqTxInfo[0].Bufferlen = B2Bu_UFrame
                                     ( B2CTx_XidV42Handle, B2BSc_Xid,
                                       B2BSc_RBit | B2BSc_PBitZero
                                     );
            /* Header bereits erzeugt */
            return B2CTx_XidV42Handle;
        }
#       endif /* defined(B2V42LAPM) */
#       if defined(COMPRESSION)
        /* Soll ein Xid gesandt werden ? XID mu· VOR SABM kommen. */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendXid))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendXid);
            /* Erzeuge Xid-Frame */
            IrqTxInfo[0].Bufferlen = B2Bu_UFrame
                                     ( B2CTx_XidHandle, B2BSc_Xid,
                                       B2BSc_CBit | B2BSc_PBitSet
                                     );
            /* Header bereits erzeugt */
            return B2CTx_XidHandle;
        }
#       endif /* defined(COMPRESSION) */
        /* Soll ein Ui gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendUi))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendUi);
            B2MTx_UFrames(B2CTx_UiHandle)[0]
                         = (BYTE) B2MSc_Q921MakeSapi(D2C_SapiForDLManagement);
            B2MTx_UFrames(B2CTx_UiHandle)[1]
                                 = (BYTE) B2MSc_Q921MakeTei(D2C_TeiBroadcast);
            B2MTx_UFrames(B2CTx_UiHandle)[2] = (BYTE) B2BSc_Q921Ui;
            /* Erzeuge den Header */
            IrqTxInfo[0].Bufferlen = B2CCo_X75SizeOfUHeaderNonFrmr128;
            return B2CTx_UiHandle;
        }
        /* Soll ein Sabm gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendSabm))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendSabm);
            /* Erzeuge Sabm-Frame */
            IrqTxInfo[0].Bufferlen = B2Bu_UFrame( B2CTx_SabmHandle,
                                                  B2BSc_Sabm,
                                                  B2BSc_CBit | B2BSc_PBitSet
                                                );
#           if defined(FRITZX)
            if (ChM_IsDChan(B2Vc_ChanId))
            {
                D2_BootloaderSaveFrameInfo(B2Vc_Tei, 0);
            }
#           endif /* defined(FRITZX) */
            /* Header bereits erzeugt */
            return B2CTx_SabmHandle;
        }
        /* Soll ein Disc gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendDisc))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendDisc);
            /* Erzeuge Disc-Frame */
            IrqTxInfo[0].Bufferlen = B2Bu_UFrame( B2CTx_DiscHandle,
                                                  B2BSc_Disc,
                                                  B2BSc_CBit | B2BSc_PBitSet
                                                );
            /* Header bereits erzeugt */
            return B2CTx_DiscHandle;
        }
        /* Soll ein Ua gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendUa))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendUa);
            /* Erzeuge den Header */
            IrqTxInfo[0].Bufferlen
                  = B2Bu_UFrame( B2CTx_UaHandle, B2BSc_Ua,
                                 B2BSc_RBit | B2MTx_UframePfCr(B2CTx_UaHandle)
                               );
#           if defined(FRITZX)
            if (ChM_IsDChan(B2Vc_ChanId))
            {
                D2_BootloaderSaveFrameInfo(B2Vc_Tei, 0);
            }
#           endif /* defined(FRITZX) */
            return B2CTx_UaHandle;
        }
        /* Soll ein Dm gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendDm))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendDm);
            /* Erzeuge den Header */
            IrqTxInfo[0].Bufferlen
                  = B2Bu_UFrame( B2CTx_DmHandle, B2BSc_Dm,
                                 B2BSc_RBit | B2MTx_UframePfCr(B2CTx_DmHandle)
                               );
            return B2CTx_DmHandle;
        }
#       if defined(B2V42LAPM)
        /* Soll ein Test gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendTest))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendTest);
            /* Erzeuge den Header */
            IrqTxInfo[0].Bufferlen
                      = B2Bu_UFrame(B2CTx_TestHandle, B2BSc_Test, B2BSc_CBit);
            return B2CTx_TestHandle;
        }
#       endif /* defined(B2V42LAPM) */
        /* Soll ein Frmr gesandt werden ? */
        if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendFrmr))
        {
            /* Da Frame gesandt, in Zukunft nicht mehr senden */
            ClearBits(B2VrTx_UFramesBitMap, B2BTx_SendFrmr);
            /* Erzeuge den Header */
            IrqTxInfo[0].Bufferlen
                = B2Bu_UFrame( B2CTx_FrmrHandle, B2BSc_Frmr,
                               B2MTx_UframePfCr(B2CTx_FrmrHandle)
                             );
            #define FrmrUframe B2MTx_UFrames(B2CTx_FrmrHandle)
            if (B2M_IsModulo8)
            {
                FrmrUframe[2] = (BYTE) B2Vc_FrmrFrameHeader[1];
                FrmrUframe[3] = (BYTE) B2Vc_FrmrOwnValues;
                FrmrUframe[4] = (BYTE) B2Vc_FrmrReason;
            }
            else
            {
                FrmrUframe[3] = (BYTE) B2Vc_FrmrFrameHeader[1];
                FrmrUframe[4] = (BYTE) B2Vc_FrmrFrameHeader[2];
                FrmrUframe[5] = (BYTE) B2Vc_FrmrOwnValues;
                FrmrUframe[6] = (BYTE) B2Vc_FrmrOwnValues128;
                FrmrUframe[7] = (BYTE) B2Vc_FrmrReason;
            }
            #undef FrmrUframe
            /* Timer fÅr Frmr. Remote mu· mit Sabm oder Disc antworten */
            B2Ti_SetTimer(B2CTx_SpecialHandleFrmrT200);
            return B2CTx_FrmrHandle;
        }
    }
    return B2CTx_NoHandle;
}
/*-------------------------------------------------------------------------*\
 * Holt das nÑchste IFrames. Der Caller hat sich davon Åberzeugt, das ein
 * Iframe vorhanden ist.
\*-------------------------------------------------------------------------*/
static void B2Tx_IrqGetBufferIframes
       (E1_TXDATA            IrqTxInfo)
{
    B2TTx_IframeBuffer       *B2Tx_IFrame;
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
    USHORT                   TotalLaenge;
#   if defined(B2V42LAPM)
    B2TTx_SRejectIframesQueue *B2_SRejectedIframe;

    if (Liste_IsNotEmpty(B2VrTx_SRejectedIframeQueue))
    {
        B2_SRejectedIframe = (B2TTx_SRejectIframesQueue *)
                             Liste_RemoveFirst(&B2VrTx_SRejectedIframeQueue);
        assert(B2_SRejectedIframe != NULL);
        /* Selektiere die IframeVerwaltungsstruktur zum SRej-Handle. */
        B2MTx_SelectIframe(B2_SRejectedIframe->Handle);
        MEM_SubFree(NULL, B2_SRejectedIframe);
    }
    else
#   endif /* defined(B2V42LAPM) */
    {
        /* Ein weiteres IFrame an die E1 Åbergeben */
        B2VrTx_CountWaitAck++;
        /* Erhîhe Handle */
        B2VrTx_LastE1Handle = B2MTx_Handle(B2VrTx_LastE1Handle + 1);
        /* Selektiere die IframeVerwaltungsstruktur zum Handle der an die */
        /* E1 gesandt werden soll. */
        B2MTx_SelectIframe(B2VrTx_LastE1Handle);
        /* Die B2 soll jetzt ev. den Timer aufsetzen. */
        if (! B2M_IsIframeTimerRunning())
        {
            B2Ti_SetTimer(B2CTx_SpecialHandleIFrameT200);
        }
    }
    /* Erzeuge IframeHeader */
    if (B2M_IsModulo8)
    {
        B2VTx_IframeHeader[0] = B2Vc_CommandAdresse;
        /* Pollbit immer 0 */
        B2VTx_IframeHeader[1] = (BYTE)
                                (B2MSc_X75MakeNs() | B2MSc_X75MakeNr());
        IrqTxInfo[0].Bufferlen = B2CCo_X75SizeOfSIUHeaderNonFrmr8;
    }
    else
    {
#       if defined(B2V42LAPM)
        /* Dieses Frame darf mit SREJ angefordert werden */
        B2VTx_SRejPossible = B2CTx_SRejPossible;
#       endif /* defined(B2V42LAPM) */
        B2Bu_Q921SapiTeiHeader(B2VTx_IframeHeader, B2Vc_CommandAdresse);
        B2VTx_IframeHeader[2] = B2MSc_X75MakeNs128();
        /* Pollbit immer 0 */
        B2VTx_IframeHeader[3] = B2MSc_X75MakeNr128();
        IrqTxInfo[0].Bufferlen = B2CCo_X75SizeOfSIHeader128;
#       if defined(V120)
        if (B2Vc_Service == B2C_ServiceX75WithV120Asynchron)
        {
            IrqTxInfo[0].Bufferlen += B2Bu_V120HCsByte
                                      (&B2VTx_IframeHeader[4]);
        }
#       endif /* definded(V120) */
    }
    /* Startadresse dem Irq mitteilen */
    IrqTxInfo[0].pBuffer = B2VTx_IframeHeader;
    B2Tx_FrameInfo = B2VTx_IframePending;
    if (ChM_IsDChan(B2Vc_ChanId))
    {
        IrqTxInfo[1].pBuffer = DDATA_GetBlock((DDATA)B2VTx_UpLayerHandle);
        IrqTxInfo[1].Bufferlen = DDATA_GetActLength
                                 ((DDATA)B2VTx_UpLayerHandle, &TotalLaenge);
#       if defined(FRITZX)
        D2_BootloaderSaveFrameInfo
        ((unsigned char) B2Vc_Tei, (unsigned char) B2MSc_X75GetRealNr());
#       endif /* defined(FRITZX) */
        return;
    }
#   if (! defined(NO_BCHANNEL))
#   if defined(COMPRESSION)
    if ( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
#        if defined(B2V42LAPM)
         || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
#        endif /* defined(B2V42LAPM) */
       )
    {
        B2_V42bisTxIrqHandler
        (B2Vc_ChanId, B2VTx_V42BisHandle, &IrqTxInfo[1]);
    }
    else
#   endif /* defined(COMPRESSION) */
    {
        /* Jetzt hole die Information von der B3 und der Applikation */
        B3_TxIrqHandler(B2Vc_ChanId, B2VTx_UpLayerHandle, &IrqTxInfo[1]);
    }
#   else /* (! defined(NO_BCHANNEL)) */
    assert(0);
#   endif /* (! defined(NO_BCHANNEL)) */
}
/*-------------------------------------------------------------------------*\
 * Entweder nichts oder reine SFrame falls notwendig senden
\*-------------------------------------------------------------------------*/
static B2DATA B2Tx_IrqSendSFramesIfNecessary
       (E1_TXDATA            IrqTxInfo)
{
#   if defined(B2V42LAPM)
    B2T_SRejQueue            *B2_SRejInfo;
#   endif /* defined(B2V42LAPM) */

    /* Wenn Sframe erzeugt werden soll, dann unter dieser Adresse */
    IrqTxInfo[0].pBuffer = B2VcTx_SFrame;
    /* Soll Sframe mit Pollbit = 1 gesendet werden ? */
    if (B2VrTx_PollSframeFirst)
    {
        /* Das nÑchste Mal kein TimerRecovering */
        B2VrTx_PollSframeFirst = FALSE;
        /* Erzeuge das Sframe mit Command und Pollbit gesetzt */
        IrqTxInfo[0].Bufferlen = B2Bu_SFrame
                                 ( B2BSc_CBit | B2BSc_PBitSet
                                   | ( (B2VrTx_LastSendingSframe == B2BSc_Rnr)
                                       ? B2BSc_Rnr : B2BSc_Rr
                                     )
                                 );
#       if defined(FRITZX)
        D2_BootloaderSaveFrameInfo
        ((unsigned char) B2Vc_Tei, (unsigned char) B2MSc_X75GetRealNr());
#       endif /* defined(FRITZX) */
        /* Es gibt was zu senden. */
        return B2CTx_SframeHandle;
    }
#   if defined(B2V42LAPM)
    if (Liste_IsNotEmpty(B2Vc_TxSRejQueue))
    {
        B2_SRejInfo = (B2T_SRejQueue *) Liste_RemoveFirst(&B2Vc_TxSRejQueue);
        assert(B2_SRejInfo != NULL);
        IrqTxInfo[0].Bufferlen = B2Bu_SFrameSpecialNr
                                 (B2BSc_SRej | B2BSc_RBit, B2_SRejInfo->Nr);
        MEM_SubFree(NULL, B2_SRejInfo);
        return B2CTx_SframeHandle;
    }
#   endif /* defined(B2V42LAPM) */
    /* Caller hat entschieden, da· kein Iframe zu senden ist. Gibt es ein */
    /* Sframe, da· zu senden ist ? */
    if (B2VrTx_SframeToSend == B2BSc_Undef)
    {
        /* Es gibt nichts zu senden. */
        return B2CTx_NoHandle;
    }
    /* Merke was zuletzt gesendet */
    B2VrTx_LastSendingSframe = B2VrTx_SframeToSend & B2BSc_CommandPart;
    /* Erzeuge das SFrame */
    IrqTxInfo[0].Bufferlen = B2Bu_SFrame(B2VrTx_SframeToSend);
#   if defined(FRITZX)
    D2_BootloaderSaveFrameInfo
    ((unsigned char) B2Vc_Tei, (unsigned char) B2MSc_X75GetRealNr());
#   endif /* defined(FRITZX) */
    /* Da Frame gesandt, in Zukunft nicht mehr senden */
    B2VrTx_SframeToSend = B2BSc_Undef;
    /* Es gibt was zu senden. */
    return B2CTx_SframeHandle;
}
/*-------------------------------------------------------------------------*\
 * PrÅft ob Sframes gesendet werden sollen.
\*-------------------------------------------------------------------------*/
static BOOL B2Tx_IsSframeToSend(void)
{
    B2T_Header               SframeToSend;

    /* Was ist das aktuelle SframeKommando */
    SframeToSend = B2VrTx_SframeToSend & B2BSc_CommandPart;
    /* Aufgrund der KomplexitÑt der nÑchsten Abfrage, wird jede Bedingung */
    /* gesondert dokumentiert. */
           /* Pollbit(Finalbit) = 1 wird als Sframe gesandt. */
    return AreAllBits1(B2VrTx_SframeToSend, B2BSc_PBitSet)
           /* Soll ein TimerRecovering eingeleitet werden? Dazu */
           /* mu· EINMAL ein besonderes Sframe erzeugt werden. */
           || B2VrTx_PollSframeFirst
           /* solange <B2C_State8_TimerRecovery> hat Remote auf Poll nicht */
           /* geantwortet. Deshalb darf kein Iframe gesendet werden. */
           || (B2Vc_State == B2C_State8_TimerRecovery)
#          if defined(B2V42LAPM)
           /* Sollen SRej(s) gesendet werden ? */
           || Liste_IsNotEmpty(B2Vc_TxSRejQueue)
#          endif /* defined(B2V42LAPM) */
           /* Rej und Rnr sofort raus */
           || (SframeToSend == B2BSc_Rej) || (SframeToSend == B2BSc_Rnr);
}
/*-------------------------------------------------------------------------*\
 * PrÅft ob Sframes oder IFrames gesendet werden sollen. Uframes werden
 * nicht mehr geprÅft.
\*-------------------------------------------------------------------------*/
static BOOL B2Tx_IrqGetBufferSIframes
       (E1_TXDATA            IrqTxInfo)
{
    B2DATA                   SframeHandle;

    if (B2M_IsFrmrTimerRunning())
    {
        assert(ChM_IsBChan(B2Vc_ChanId));
        return FALSE;
    }
    /* Kein Iframe zu senden, Rnr oder Windowsize ausgeschîft und kein */
    /* Sframe */
    if ((! B2Tx_IframeToSend()) || B2Tx_IsSframeToSend())
    {
        /* Reines SFrame erzeugen */
        SframeHandle = B2Tx_IrqSendSFramesIfNecessary(IrqTxInfo);
        return (SframeHandle != B2CTx_NoHandle);
    }
    /* Ein Iframe ist definitiv zu senden. Also ermittle die Adressen. */
    B2Tx_IrqGetBufferIframes(IrqTxInfo);
    return TRUE;
}
/*-------------------------------------------------------------------------*\
 * Zur ErlÑuterung fÅr Ausnahme T1 bzgl. umkopieren der S/I-Frameheader:::
 * Munich erzeugt Descriptor fÅr dieses Sframe (wird !igendwann! gesendet).
 * Problem: Jetzt Tx(Iframe) mit selber N(R) wie in diesem Sframe. Dann
 *          Rx(Iframe) und N(R)++ ÅberbÅgelt altes Sframe (was noch nicht
 *          auf Leitung). -> Protokollverletzung:
 *          Soll: S(Nr=3), I(Nr=3), S(Nr=4)
 *          Ist : S(Nr=4), I(Nr=3), S(Nr=4)
 * Bei Iframes Problem schlimmer.
 *     n * Header an Munich Åbergeben. Dann REJ empfangen. Jetzt hat Munich
 *     nur n-1 neue Descriporen frei.
 * Folge n-1 Header erhalten vom Irq-Handler neue N(R). Die restlichen
 * behalten den alten Header mit alter N(R). Bei starker Last kînnen diese
 * gesendet werden bevor IRQ-Handler erneut aufgerufen wird. (Queue-Model
 * im B1-Eventhandler()).
\*------------------------------------------------------------------------*/
static BOOL B2Tx_IrqGetHandle
       (E1_TXDATA            IrqTxInfo)
{
    B2DATA                   Handle;

    /* Soll ein Sframe mit speziellem N(R) gesendet werden ? */
    if (B2Vc_TxFinalSframeTyp != B2C_NoFinalTxSframe)
    {
        /* F-Bit in <B2V_TxFinalSframeTyp> kodiert. */
        IrqTxInfo[0].Bufferlen = B2Bu_SFrameSpecialNr
                                 ( B2BSc_RBit | B2Vc_TxFinalSframeTyp,
                                   B2Vc_TxFinalSframeNr
                                 );
        IrqTxInfo[0].pBuffer = B2VcTx_SFrame;
        B2Vc_TxFinalSframeTyp = B2C_NoFinalTxSframe;
        return TRUE;
    }
    /* Gibt es ein UFrame ? */
    Handle = B2Tx_IrqGetUFrameHandle(IrqTxInfo);
    /* Uframe gefunden ? */
    if (Handle != B2CTx_NoHandle)
    {
        IrqTxInfo[0].pBuffer = B2MTx_UFrames(Handle);
        switch (Handle)
        {
            case B2CTx_UiHandle :
                /* Erzeuge den Header */
                IrqTxInfo[1].Bufferlen = B2CSc_Q921TeiManagementLength;
                IrqTxInfo[1].pBuffer =  B2Vc_UiData;
                break;
#           if defined(COMPRESSION)
            case B2CTx_UaHandle :
                /* X75-Ua ohne Xid soll gesendet werden, wenn : */
                /*   o  B2VTx_SendUaWithXid = FALSE */
                /*   o  In jedem State != B2C_State7_Data */
                /*                        && B2C_State8_TimerRecovery */
                /* Ein Ua im Zustand <B2C_State7_Data> bedeutet, da· ein */
                /* Sabm empfangen wurde. Die Machine verzweigte vor senden */
                /* des <Ua> in diesen State. */
                if ( ( (B2Vc_State != B2C_State7_Data)
                       && (B2Vc_State != B2C_State8_TimerRecovery)
                     ) || (! B2VrTx_SendUaWithXid)
                   )
                {
                    break;
                }
                /* Nur bei V42Bis darf Xid-Part vorhanden sein. */
#               if defined(B2V42LAPM)
                assert( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
                        || (B2Vc_Service == B2C_ServiceX75WithV42BisLapM)
                        || (B2Vc_TxXidV42bisPart == NULL)
                      );
#               else /* defined(B2V42LAPM) */
                assert( (B2Vc_Service == B2C_ServiceX75WithV42Bis)
                        || (B2Vc_TxXidV42bisPart == NULL)
                      );
#               endif /* defined(B2V42LAPM) */
                /* Weiter mit <B2CTx_XidHandle> */
            case B2CTx_XidHandle :
                assert( (B2Vc_TxXidV42bisPart != NULL)
                        || (Handle == B2CTx_UaHandle)
                      );
                /* Soll ein XID mit Info-Field gesendet werden */
                if (B2Vc_TxXidV42bisPart != NULL)
                {
                    /* Erzeuge den Header */
                    IrqTxInfo[1].Bufferlen = B2C_X75XidInfoSize;
                    IrqTxInfo[1].pBuffer = B2Vc_TxXidV42bisPart;
                }
                break;
#           endif /* defined(COMPRESSION) */
#           if defined(B2V42LAPM)
            case B2CTx_XidV42Handle :
                assert(B2Vc_TxXidV42Part != NULL);
                /* Soll ein XID mit Info-Field gesendet werden */
                if (B2Vc_TxXidV42Part != NULL)
                {
                    /* Erzeuge den Header */
                    IrqTxInfo[1].Bufferlen = B2CSc_V42XidFrameLength;
                    IrqTxInfo[1].pBuffer = B2Vc_TxXidV42Part;
                }
                break;
#           endif /* defined(B2V42LAPM) */
        }
        return TRUE;
    }
    /* Wenn kein Uframe, dann hole die Adresse von der Sframe/Iframe- */
    /* Verwaltung. */
    if (B2Tx_IrqGetBufferSIframes(&IrqTxInfo[0]))
    {
#       if defined(T1_B)
        memcpy( B2VcTx_T1SIFrameIrqBuffer[B2VcTx_NextT1SIFrameIrqBuffer],
                IrqTxInfo[0].pBuffer, IrqTxInfo[0].Bufferlen
              );
        IrqTxInfo[0].pBuffer = B2VcTx_T1SIFrameIrqBuffer
                               [B2VcTx_NextT1SIFrameIrqBuffer];
        B2VcTx_NextT1SIFrameIrqBuffer = (B2VcTx_NextT1SIFrameIrqBuffer + 1)
                                        & B2CTx_CountSIframeIrqBufferMask;
#       endif /* defined(T1_B) */
        return TRUE;
    }
    return FALSE;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
B2DATA B2Tx_IrqHandler
       ( USHORT              ChanId,
         E1_TXDATA           IrqTxInfo
       )
{
    B2T_Machine              *B2_OldMachine;
#   if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
    B2TTx_PendingFrames      *B2Tx_FrameInfo;
#   endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
    B2DATA                   Handle;
#   if defined(D2_NO_LAPD)
    USHORT                   TotalLaenge;
#   endif /* defined(D2_NO_LAPD) */
#   if defined(X31) || defined(MULTI_D2)
    ChT_Channel              AlteChanId;
#   if ! defined(NDEBUG)
    int                      NeverEndingLoopCounter = 0;
#   endif /* ! defined(NDEBUG) */
#   endif /* defined(X31) || defined(MULTI_D2) */

    /* vorerst gibt es kein Handle. */
    Handle = UNDEF_B2DATA;
    /* Vorerst keine Daten der Ebene 2 */
    IrqTxInfo[0].Bufferlen = 0;
    /* Vorerst keine Daten der Ebene 3 */
    IrqTxInfo[1].Bufferlen = 0;
    /* Vorerst keine Daten der Application */
    IrqTxInfo[2].Bufferlen = 0;
    /* Merke die alte Machine (evtl. gerade unterbrochen) */
    B2M_SaveOldMachine();
#   if defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B)
    if (! ChM_IsBChan(ChanId))
    {
        B2Co_TxIrqSelectNextNonBMachine((ChT_Channel) ChanId);
    }
    else
#   endif /* defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B) */
    {
        /* Welcher BKanal/DKanal(falls nicht MULTI_D2) ist gemeint ? */
        B2Co_SelectChanInfo((ChT_Channel) ChanId);
    }
    switch (B2Vc_Service)
    {
#       if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
        case B2C_ServiceTransparent :
            /* Selektiere das erste zu sendene Frame */
            B2Tx_FrameInfo = (B2TTx_PendingFrames *)
                             Liste_RemoveFirst(&B2VrTx_PendingFrames);
            if (B2Tx_FrameInfo != NULL)
            {
                /* Merke Frame in der Tx-PendingConfirmation-Liste */
                Liste_Append(&B2VrTx_PendingConf, B2Tx_FrameInfo);
                /* Erzeuge einen B2-Handle. */
                Handle = (B2DATA) QUEUE_Ptr2Param(B2Tx_FrameInfo);
                /* Hole die Information von der B3 und der Applikation */
#               if defined(D2_NO_LAPD)
                if ( (! ChM_IsBChan(ChanId))
#                    if defined(DTRANSP_OVER_B)
                     && (! ChM_IsDOverBChan(B2Vc_ChanId))
#                    endif /* defined(DTRANSP_OVER_B) */
                   )
                {
                    IrqTxInfo[1].pBuffer = DDATA_GetBlock
                                           ((DDATA)B2VTx_UpLayerHandle);
                    IrqTxInfo[1].Bufferlen = DDATA_GetActLength
                                             ( (DDATA) B2VTx_UpLayerHandle,
                                               &TotalLaenge
                                             );
                }
                else
#               endif /* defined(D2_NO_LAPD) */
                {
                    B3_TxIrqHandler( B2Vc_ChanId, B2VTx_UpLayerHandle,
                                     &IrqTxInfo[1]
                                   );
                }
#               if defined(TRACE)
#               if defined(DTRANSP_OVER_B)
                if (ChM_IsDOverBChan(B2Vc_ChanId))
                {
                    TraceTxIRQ(ChanId, IrqTxInfo);
                }
                else
#               endif /* defined(DTRANSP_OVER_B) */
                {
                    TraceTxIRQ(B2Vc_ChanId, IrqTxInfo);
                }
#               endif /* defined(TRACE) */
            }
            break;
#           endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
#       if defined(PPPoEther)
        case B2C_ServicePPPoE :
            /* Selektiere das erste zu sendene Frame */
            B2Tx_FrameInfo = (B2TTx_PendingFrames *)
                             Liste_RemoveFirst(&B2VrTx_PendingFrames);
            if (B2Tx_FrameInfo != NULL)
            {
                /* Merke Frame in der Tx-PendingConfirmation-Liste */
                Liste_Append(&B2VrTx_PendingConf, B2Tx_FrameInfo);
                /* Erzeuge einen B2-Handle. */
                Handle = (B2DATA) QUEUE_Ptr2Param(B2Tx_FrameInfo);
                /* Hole die Information von der B3 und der Applikation */
                IrqTxInfo[0].pBuffer = Mbuf_CPTR(B2VTx_PPPoEPaket, 0);
                IrqTxInfo[0].Bufferlen = Mbuf_CLEN(B2VTx_PPPoEPaket);
                TraceTxIRQ(B2Vc_ChanId, IrqTxInfo);
            }
            break;
#       endif /* defined(PPPoEther) */
        case B2C_ServiceX75 :
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42Bis :
#       endif /* defined(COMPRESSION) */
#       if defined(V120)
        case B2C_ServiceX75WithV120Asynchron :
        case B2C_ServiceX75WithV120Transparent :
#       endif /* definded(V120) */
#       if defined(B2V42LAPM)
#       if defined(COMPRESSION)
        case B2C_ServiceX75WithV42BisLapM :
#       endif /* defined(COMPRESSION) */
        case B2C_ServiceX75WithV42LapM :
#       endif /* defined(B2V42LAPM) */
#           if defined(X31) || defined(MULTI_D2)
            NeuerSendeWilligerDKanal : /* Ist ein Label */
#           endif /* defined(X31) || defined(MULTI_D2) */
            /*  Gibt es noch irgendetwas zu senden ? */
            B2VrTx_ReqToE1Send = B2Tx_IrqGetHandle(IrqTxInfo);
            /* Adresse zu Handle machen, bzw. signalisieren, da· nichts */
            /* mehr zu senden ist. */
            if (B2VrTx_ReqToE1Send)
            {
                Handle = (B2DATA) IrqTxInfo[0].pBuffer;
                TraceTxIRQ(B2Vc_ChanId, IrqTxInfo);
            }
            break;
    }
#   if defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B)
    if ((Handle == UNDEF_B2DATA) && (! ChM_IsBChan(ChanId)))
    {
        /* Falls D/X31-Kanal selektiert und nicht sendewillig : */
        /* prÅfen ob es einen anderen D/X31-Kanal gibt, der Senden will. */
        AlteChanId = B2Vc_ChanId;
        B2Co_TxIrqSelectNextNonBMachine(B2Vc_ChanId);
        if (AlteChanId != B2Vc_ChanId)
        {
#           if ! defined(NDEBUG)
            if ( NeverEndingLoopCounter
                 >= (D_MAXCHANNEL + B_MAXX31CHANNEL)
               )
            {
                CA_PRINTF("NeverEndingLoopCounter exceeds !");
                B2M_RestoreOldMachine();
                return UNDEF_B2DATA;
            }
#           endif /* ! defined(NDEBUG) */
            goto NeuerSendeWilligerDKanal;
        }
    }
#   endif /* defined(X31) || defined(MULTI_D2) || defined(DTRANSP_OVER_B) */
#   if MDebug_HistoryAfterLoading || MDebug_E2X75ScanTxIrqFrame
#   if defined(DTRANSP_OVER_B)
    if (ChM_IsDOverBChan(B2Vc_ChanId))
    {
        MMd_E2X75ScanTxIrqFrame(1);
    }
    else
#   endif /* defined(DTRANSP_OVER_B) */
    {
        MMd_E2X75ScanTxIrqFrame(0);
    }
#   endif /* MDebug_HistoryAfterLoading || MDebug_E2X75ScanTxIrqFrame */
    /* Switch Back zur alten Machine */
    B2M_RestoreOldMachine();
    return Handle;
}
