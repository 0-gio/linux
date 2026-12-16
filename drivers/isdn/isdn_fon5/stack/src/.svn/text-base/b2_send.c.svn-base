/*---------------------------------------------------------------------------*\

 * $Id: b2_send.c 1.12 2001/07/18 09:40:52Z mplein Exp $

 * $Log: b2_send.c $
 * Revision 1.12  2001/07/18 09:40:52Z  mplein
 * -MP: V42LapM ist neu
 * Revision 1.11  2000/07/10 14:22:32Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.10  1999/09/06 14:26:22Z  MPommerenke
 * - MaPom: + basetype.h
 * Revision 1.9  1999/09/06 13:10:40Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.8  1999/06/11 09:21:01  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.7  1998/01/16 15:24:34  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.6  1997/04/09 10:45:41  HJORTMANN
 * - HJO: Žnderung nur, wenn COMPRESSION gesetzt ist
 * Revision 1.5  1997/04/07 14:43:33  HJORTMANN
 * - HJO/MP: B2V_DataReqToLayer1 jetzt Z„hler der Sendewnsche
 * Revision 1.4  1996/07/18 16:39:54  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefhrt
 * Revision 1.3  1996/06/21 15:57:59  HJORTMANN
 * - HJO: V.42bis neue Schnittstelle
 * Revision 1.2  1996/06/17 17:39:10  HJORTMANN
 * - HJO/MP: D2 Abnahme gem„á CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bitmacro.h"
#include "critical.h"
#include "b2_scan.h"
#include "b2_timer.h"
#include "b2_send.h"
#include "mem_sub.h"
#include "mdebug.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_DmUaTest
     ( B2TTx_Uframes         Command,
       B2TTx_UFramesHandles  Handle
     )
{
    EnterCritical();
    SetBits(B2VrTx_UFramesBitMap, Command);
    B2MTx_UframePfCr(Handle) = B2VSc_PfBit | B2BSc_RBit;
    LeaveCritical();
    /* Veranlasse Ebene1 zu senden */
    B2Vc_DataReqToLayer1++;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_SwitchCrPfBits
     ( B2T_Header            NewCommand,
       B2T_Header            CrPfBits,
       BOOL                  IsRrRnrOrUndef
     )
{
    EnterCritical();
    /* Die Kommandos Rr, Rnr oder keine-Kommando„nderungen werden */
    /* akzeptiert. Rej darf auch nur einmal gesendet werden. */
    if (IsRrRnrOrUndef || B2MRx_IsNoRejOutstanding())
    {
        /* Handelt es sich um das Kommando REJ ? */
        if (! IsRrRnrOrUndef)
        {
            /* Merke N(R) als Outstanding */
            B2VrRx_LastRejectedNr = B2VrRx_SendNrAckByB3;
        }
        /* Ist zur Zeit kein Piggyback definiert ? */
        if (B2VrTx_SframeToSend == B2BSc_Undef)
        {
            /* Dann speicher das Frame so wie es ist ab ? */
            B2VrTx_SframeToSend = NewCommand | CrPfBits;
        }
        else
        {
            /* Muá in dem SFrame das Responsebit kodiert werden. */
            if (AreAllBits0(CrPfBits, B2BSc_CBit))
            {
                /* Responses sind die Negation der Commands */
                ClearBits(B2VrTx_SframeToSend, B2BSc_CBit);
            }
            /* Muá in das SFrame ein Finalbit kodiert werden */
            SetBits(B2VrTx_SframeToSend, CrPfBits & B2BSc_FBitSet);
            /* Ist auch ein Kommando angegeben ? */
            if (NewCommand != B2BSc_Undef)
            {
                /* L”sche altes Kommando */
                ClearBits(B2VrTx_SframeToSend, B2BSc_CommandPart);
                /* Setze neues Kommando */
                SetBits(B2VrTx_SframeToSend, NewCommand);
            }
        }
    }
    LeaveCritical();
    /* Veranlasse Ebene1 zu senden */
    B2Vc_DataReqToLayer1++;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_RrFrame
     (B2T_Header             PfBits)
{
    B2T_Header               Kommando;

    /* Wartet bereits ein Rej ? */
    if ((B2VrTx_SframeToSend & B2BSc_CommandPart) != B2BSc_Rej)
    {
        Kommando = (B2VrRx_ToDoAfterB3Ack != B2CRx_IncSendNr)
                   ? B2BSc_Rnr : B2BSc_Rr;
    }
    else
    {
        /* Behandle C-R-Bit und P-F-Bit */
        Kommando = B2BSc_Undef;
    }
    B2Sd_SwitchCrPfBits(Kommando, B2BSc_RBit | PfBits, TRUE);
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_SabmDiscXid
     (B2T_Header             Command)
{
    EnterCritical();
    SetBits(B2VrTx_UFramesBitMap, Command);
    LeaveCritical();
    /* Veranlasse Ebene1 zu senden */
    B2Vc_DataReqToLayer1++;
#   if defined(COMPRESSION)
    if (AreAllBits1(Command, B2BTx_SendXid))
    {
        /* Sende ZWEI Frames: XID und SABME. Deshalb: */
        B2Vc_DataReqToLayer1++;
    }
#   endif /* defined(COMPRESSION) */
#   if defined(B2V42LAPM)
    if (AreAllBits1(Command, B2BTx_SendXidV42Command))
    {
        /* Sende weiteres Frames: XIDV42 und SABME. Deshalb: */
        B2Vc_DataReqToLayer1++;
    }
    if (AreAllBits1(Command, B2BTx_SendXidV42Response))
    {
        /* Sende weiteres Frames: XIDV42 und SABME. Deshalb: */
        B2Vc_DataReqToLayer1++;
    }
#   endif /* defined(B2V42LAPM) */
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_SabmStartTimerSwitchState(void)
{
    /* Sende Xid (falls n”tig) und Sabm */
    B2MSd_XidAndSabm();
    /* Timer auf Sabm starten */
    B2Ti_SetTimer(B2CTx_SpecialHandleSabmT200);
    /* Dann sollen Daten folgen */
    B2Vc_State = B2C_State5_AwaitingEstablishUa;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_DiscStartTimerSwitchState(void)
{
    /* Sende Disconnect */
    B2MSd_Disc();
    /* Starte Timer fr Disconnect */
    B2Ti_SetTimer(B2CTx_SpecialHandleDiscT200);
    /* Warten auf Disc-Ua */
    B2Vc_State = B2C_State6_AwaitingReleaseUa;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if ! defined(NO_BCHANNEL)
void B2Sd_FrmrSwitchState
     (BYTE                   Reason)
{
    BYTE                     TransmitNs;

    /* Ist schon ein Frmr veranlasst und noch nicht gesendet ? */
    if (IsAnyBit1(B2VrTx_UFramesBitMap, B2BTx_SendFrmr))
    {
        return;
    }
    B2Vc_FrmrReason = Reason;
    memcpy( B2Vc_FrmrFrameHeader, B2Vc_LastScanHeader,
            sizeof(B2Vc_LastScanHeader)
          );
    TransmitNs = B2Tx_GetNextSendingNs_Vs();
    if (B2M_IsModulo8)
    {
        B2Vc_FrmrOwnValues = (BYTE) ( ( (B2VSc_IsCommand)
                                        ? B2CSc_FrmrFaultyWasCommand
                                        : B2CSc_FrmrFaultyWasResponse
                                      ) | B2MSc_X75ConvertNs(TransmitNs)
                                        | B2MSc_X75MakeNr()
                                    );
    }
    else
    {
        B2Vc_FrmrOwnValues = (BYTE) (B2MSc_X75ConvertNs128(TransmitNs));
        B2Vc_FrmrOwnValues128 = (BYTE) ( ( (B2VSc_IsCommand)
                                           ? B2CSc_FrmrFaultyWasCommand
                                           : B2CSc_FrmrFaultyWasResponse128
                                         ) | B2MSc_X75MakeNr128()
                                       );
    }
    EnterCritical();
    SetBits(B2VrTx_UFramesBitMap, B2BTx_SendFrmr);
    if (B2VSc_IsPBitSet)
    {
        B2MTx_UframePfCr(B2CTx_FrmrHandle) = B2BSc_FBitSet | B2BSc_RBit;
    }
    else
    {
        B2MTx_UframePfCr(B2CTx_FrmrHandle) = B2BSc_FBitZero | B2BSc_RBit;
    }
    B2Vc_State = B2C_State108_B2WaitFrmrResp;
    LeaveCritical();
    /* Veranlasse Ebene1 zu senden */
    B2Vc_DataReqToLayer1++;
}
#endif /* ! defined(NO_BCHANNEL) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_UiTei
     ( USHORT                ReferenceNumber,
       B2T_TeiMessageTyp     Message,
       BYTE                  ActionIndicator
     )
{
    B2Vc_UiData[0] = (BYTE) B2CSc_Q921TeiLayerManagementId;
    B2Vc_UiData[1] = (BYTE) (ReferenceNumber >> 8);
    B2Vc_UiData[2] = (BYTE) (ReferenceNumber & 0x00ff);
    B2Vc_UiData[3] = (BYTE) Message;
    B2Vc_UiData[4] = (BYTE) ((ActionIndicator << 1) | B2BSc_Q921EaBit);
    EnterCritical();
    SetBits(B2VrTx_UFramesBitMap, B2BTx_SendUi);
    LeaveCritical();
    /* Veranlasse Ebene1 zu senden */
    B2Vc_DataReqToLayer1++;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2Sd_SabmAndXidIfNecessary(void)
{
    switch (B2Vc_Service)
    {
        #if defined(COMPRESSION)
        case B2C_ServiceX75WithV42Bis :
            B2Sd_SabmDiscXid(B2BTx_SendXid | B2BTx_SendSabm);
            break;
        #endif /* defined(COMPRESSION) */
        #if defined(COMPRESSION) && defined(B2V42LAPM)
        case B2C_ServiceX75WithV42BisLapM :
            B2Sd_SabmDiscXid( B2BTx_SendXid | B2BTx_SendXidV42Command
                              | B2BTx_SendSabm
                            );
            break;
        #endif /* defined(COMPRESSION) &&ÿdefined(B2V42LAPM) */
        #if defined(B2V42LAPM)
        case B2C_ServiceX75WithV42LapM :
            B2Sd_SabmDiscXid(B2BTx_SendXidV42Command | B2BTx_SendSabm);
            break;
        #endif /* defined(B2V42LAPM) */
        default :
            B2Sd_SabmDiscXid(B2BTx_SendSabm);
            break;
    }
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(B2V42LAPM)
void B2Sd_SRej
     (BYTE                    SeqNo)
{
    B2T_SRejQueue             *B2_SRejInfo;

    B2_SRejInfo = MEM_SubAlloc(NULL, sizeof(B2T_SRejQueue));
    if (B2_SRejInfo == NULL)
    {
        return;
    }
    /* Veranlasse Ebene1 zu senden */
    B2Vc_DataReqToLayer1++;
    B2_SRejInfo->Nr = SeqNo;
    Liste_Append(&B2Vc_TxSRejQueue, B2_SRejInfo);
}
#endif /* defined(B2V42LAPM) */
