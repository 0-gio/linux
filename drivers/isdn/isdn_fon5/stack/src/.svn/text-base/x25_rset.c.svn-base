/*---------------------------------------------------------------------------*\

 * $Id: x25_rset.c 1.15 2000/03/10 13:38:22Z HJOrtmann Exp $

 * $Log: x25_rset.c $
 * Revision 1.15  2000/03/10 13:38:22Z  HJOrtmann
 * - MP: X.25 mit Unterst¸tzung Kanalnummern 0..4095 incl. PVC
 * Revision 1.14  1999/03/11 09:50:38Z  HJOrtmann
 * - MPLEIN: B_MAXX31CHANNEL ber¸cksichtigen
 * Revision 1.13  1998/11/20 13:26:12  HJOrtmann
 * - MP: Behandlung neues B3Protokoll FritzServer (X.25/Nul)
 * Revision 1.12  1998/11/11 16:14:24  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.11  1998/04/28 08:48:44  HJOrtmann
 * - HJO/MP: X25_TestProtocol keine Zuweisung (wg. BCHAN==-1)
 * Revision 1.10  1998/03/02 17:15:29  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.9  1998/01/16 15:26:19  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.8  1997/06/03 14:25:11  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.7  1997/04/24 12:45:36  JSCHIEBERLEIN
 * - JOCHEN/MICHAEL: X.25 fÅr T1 (30-KanÑle)
 * Revision 1.6  1997/03/14 14:49:06  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.5  1997/01/30 15:00:07  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.4  1996/10/24 12:24:28  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.3  1996/09/05 17:54:18  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.2  1996/06/03 16:11:51  DFRIEDEL
 * - Diego: X25Rm_ProtocolActivate braucht nicht die Blockgrî·e zu prÅfen
 * Revision 1.1  1996/03/08 16:22:19  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"

#ifdef X25

#include <memory.h>
#include "x25.h"
#include "x25_rmac.h"
#include "err20.h"
#include "bdata.h"
#include "channel.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static X25TRm_ChanInfo       *X25Rm_ChanInfoAnker = NULL;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
X25TRm_ChanInfo *X25Rm_SelectRMachine
                (BCHAN       ChanId)
{
    X25TRm_ChanInfo          *X25Rm_Current;

    /* Selectiere erste X25Machine */
    X25Rm_Current = Liste_SelectFirst(X25Rm_ChanInfoAnker);
    while (X25Rm_Current != NULL)
    {
        if (X25VRm_ChanId == ChanId)
        {
            return X25Rm_Current;
        }
        /* Selektiere nÑchste X25-RMachine */
        X25Rm_Current = Liste_SelectNext(X25Rm_Current);
    }
    return NULL;
}
/*-------------------------------------------------------------------------*\
 * Eine existierende B3-RMachine soll mit neuen ?ic, ?tc, ?oc-Informationen
 * versehen werden. Aufruf "beliebig" oft  n a c h  X25Rm_Init mîglich
 * Ncpd steht fÅr NetworkControlProtocolDescriptor
\*-------------------------------------------------------------------------*/
static USHORT X25Rm_SetNcpd
       ( BCHAN               BChan,
         _cap20_B3ParamsX25  *Params
       )
{
    X25TRm_ChanInfo          *X25Rm_Current;
    USHORT                   AnzahlMoeglicherChannelNumber;

    /* Es wird zur Zeit nur Mod 8 unterstÅtzt. => Die HighWert dÅrfen nicht */
    /* grî·er 255 sein. */
    if ( (Params->X25_HIC > 0xfff) || (Params->X25_HOC > 0xfff)
         || (Params->X25_HTC > 0xfff) || (Params->X25_ModuloMode != 8)
       )
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    /* Kein LowRange darf grî·er sein als der HighRange */
    if ( (Params->X25_LIC > Params->X25_HIC)
         || (Params->X25_LTC > Params->X25_HTC)
         || (Params->X25_LOC > Params->X25_HOC)
       )
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    /* Wenn einer der Ranges 0 ist, dann darf der andere nicht <> 0 sein */
    if ( ( ((Params->X25_LIC == 0) || (Params->X25_HIC == 0))
           && (Params->X25_LIC != Params->X25_HIC)
         )
         || ( ((Params->X25_LTC == 0) || (Params->X25_HTC == 0))
              && (Params->X25_LTC != Params->X25_HTC)
            )
         || ( ((Params->X25_LOC == 0) || (Params->X25_HOC == 0))
              && (Params->X25_LOC != Params->X25_HOC)
            )
       )
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    /* LowRange (!= 0) mÅ· grî·er HighRange(vorherige Intervalle) sein. */
    if ( (Params->X25_LTC != 0) && (Params->X25_HIC >= Params->X25_LTC)
         || ( (Params->X25_LOC != 0)
              && ( (Params->X25_HTC >= Params->X25_LOC)
                   || (Params->X25_HIC >= Params->X25_LOC)
                 )
            )
       )
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    /* Summe aller mîglichen ChannelNumber's zÑhlen */
    AnzahlMoeglicherChannelNumber = 0;
    if (Params->X25_LIC != 0)
    {
        AnzahlMoeglicherChannelNumber += ( Params->X25_HIC - Params->X25_LIC
                                           + 1
                                         );
    }
    if (Params->X25_LTC != 0)
    {
        AnzahlMoeglicherChannelNumber += ( Params->X25_HTC - Params->X25_LTC
                                           + 1
                                         );
    }
    if (Params->X25_LOC != 0)
    {
        AnzahlMoeglicherChannelNumber += ( Params->X25_HOC - Params->X25_LOC
                                           + 1
                                         );
    }
    /* Summe aller mîglichen ChannelNumber darf nicht mehr als erlaubt sein */
    if ( (AnzahlMoeglicherChannelNumber > B3_MAXLCHANNEL)
         || (AnzahlMoeglicherChannelNumber == 0)
       )
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    /* Handelt es sich um einen echten Bchan oder sollten die Werte nur */
    /* getestet werden ? */
    if (BChan != UNDEF_BCHAN)
    {
        /* Selektiere die RMachine */
        X25Rm_Current = X25Rm_SelectRMachine(BChan);
        X25VRm_Lic = Params->X25_LIC;
        X25VRm_Hic = Params->X25_HIC;
        X25VRm_Ltc = Params->X25_LTC;
        X25VRm_Htc = Params->X25_HTC;
        X25VRm_Loc = Params->X25_LOC;
        X25VRm_Hoc = Params->X25_HOC;
    }
    return INF_NoError;
}
/*-------------------------------------------------------------------------*\
 * Definition der maximalen WindowSize und maximalen PaketSize
\*-------------------------------------------------------------------------*/
extern USHORT X25Rm_ProtocolActivate
       ( BCHAN                BChan,
         _cap20_B3Protocol    B3Proto,
         _cap20_B3ParamsX25   *B3Params,
         int                  MaxBlkSize
       )
{
    X25TRm_ChanInfo          *X25Rm_Current;

    if (B3Params->X25_WindowSize > X25C_MaxWindowSize)
    {
        return ERR_B3ProtocolParameterNotSupported;
    }
    /* Handelt es sich um einen echten Bchan oder sollten die Werte nur */
    /* getestet werden ? */
    if (BChan != UNDEF_BCHAN)
    {
        /* Selektiere die RMachine */
        X25Rm_Current = X25Rm_SelectRMachine(BChan);
        switch (B3Proto)
        {
            case CAP20_B3_X25 :
            case CAP20_B3_X25DCE :
                X25VRm_Protokoll = X25CRm_X25;
                break;
        case CAP20_B3_AVMFRITZSERVER :
                X25VRm_Protokoll = X25CRm_AvmFritzServer;
                break;
#           if defined(T90)
            case CAP20_B3_T90 :
                X25VRm_Protokoll = X25CRm_T90;
                break;
#           endif
            default :
                return ERR_B3ProtocolNotSupported;
        }
        /* DefaultWindowSize ist kleinste WindowSize */
        X25VRm_DefWindowSize = (BYTE) ( ( B3Params->X25_WindowSize
                                          < X25C_DefaultWindowSize
                                        ) ? X25C_DefaultWindowSize
                                          : B3Params->X25_WindowSize
                                      );
        X25VRm_DefPaketSize = (MaxBlkSize < X25C_DefaultPaketSize)
                              ? X25C_DefaultPaketSize : MaxBlkSize;
    }
    return X25Rm_SetNcpd(BChan, B3Params);
}
/*-------------------------------------------------------------------------*\
 * Initialisiert fÅr einen B3-Kanal alle Daten, die zurÅckgesetzt werden
 * sollen. DefaultDaten, die von Capi geÑndert werden kînenn (LIC, ...)
 * behalten ihren alten Wert
\*-------------------------------------------------------------------------*/
void X25Rm_InitRxListAndState
     (BCHAN                  BChan)
{
    /* Selektiere die RMachine */
    X25Rm_Current = X25Rm_SelectRMachine(BChan);
    X25VRm_DceDte = X25CRm_IsDte;
    X25VRm_State = X25CRm_StateB2Dead;
    X25VRm_ChannelIsPvc = FALSE;
    X25VRm_RxList = NULL;
    X25VRm_TxList = NULL;
    X25VRm_TxWaitConfList = NULL;
}
/*-------------------------------------------------------------------------*\
 * Initialisiert alle B3-KanÑle der X25.
 * Nur aufrufen, wenn X25 im undefinierten Zustand ist.
 * Es kînnen sonst allozierte Ressourcen nicht mehr freigegeben werden.
\*-------------------------------------------------------------------------*/
static void X25Rm_CreateRMachinen
         (BCHAN              BChan)
{
    X25TRm_ChanInfo          *X25Rm_Current;
    _cap20_B3ParamsX25       B3Params;

    /* Hole Speicher zur Ablage der X25-RMachine */
    X25Rm_Current = MEM_SubAlloc(NULL, sizeof(X25TRm_ChanInfo));
    /* Neu Machine an die existierenden Machinen */
    Liste_Append(&X25Rm_ChanInfoAnker, X25Rm_Current);
    /* Jede Variable auf 0 setzen. Erspart viele Initialisierungen */
    memset(&X25VRm_CurrentMachine, 0x00, sizeof(X25TRm_MachineInfo));
    /**********************************************************************
     * Durch
     * memset(&X25VRm_CurrentMachine, 0x00, sizeof(X25TRm_MachineInfo))
     * implizit initialisierte Variablen :
     * X25VRm_PMachine, X25VRm_PendingNcpis,
     * X25Rm_FreeFrame, X25VRm_ChannelIsPvc
     **********************************************************************/
    /* Ablage des BChan */
    X25VRm_ChanId = BChan;
    /* Initialisiere den Teil der RMachine der X25 lokal ist */
    X25Rm_InitRxListAndState(BChan);
    /* Initialisiere den Teil der RMachine der X25 der von Capi */
    /* modifiziert werden kann */
    B3Params.X25_WindowSize = X25C_DefaultWindowSize;
    B3Params.X25_LIC = X25CRm_ChannelNumber;
    B3Params.X25_HIC = X25CRm_ChannelNumber;
    B3Params.X25_LTC = 1;
    B3Params.X25_HTC = 1;
    B3Params.X25_LOC = X25CRm_ChannelNumber;
    B3Params.X25_HOC = X25CRm_ChannelNumber;
    B3Params.X25_ModuloMode = 8;
    /* Initialisiere WindowSize und PaketSize */
    X25Rm_ProtocolActivate( BChan, CAP20_B3_X25, &B3Params,
                            X25C_DefaultPaketSize
                          );
    /* Keine Pending Events mehr in der Liste */
    Liste_Init(X25VRm_PendingEvents);
}
/*-------------------------------------------------------------------------*\
 * Initialisiert alle B3-KanÑle der X25.
 * Nur aufrufen, wenn X25 im undefinierten Zustand ist.
 * Es kînnen sonst allozierte Ressourcen nicht mehr freigegeben werden.
\*-------------------------------------------------------------------------*/
void X25Rm_CreateAllRMachinen(void)
{
    USHORT                   ChannelId;

    if (X25Rm_ChanInfoAnker != NULL)
    {
        /* Nur die erste Initalisierung ist erlaubt */
        return;
    }
    for (ChannelId = 0; ChannelId < B_MAXCHANNEL; ChannelId++)
    {
        X25Rm_CreateRMachinen(ChM_CreateChanId(ChC_BChanId, ChannelId));
    }
#   if defined(X31)
    for (ChannelId = 0; ChannelId < B_MAXX31CHANNEL; ChannelId++)
    {
        X25Rm_CreateRMachinen(ChM_CreateChanId(ChC_MixChanId, ChannelId));
    }
#   endif /* defined(X31) */
}
/*-------------------------------------------------------------------------*\
 * Voraussetzung :
 *   - Kein Irq-Verhalten mehr.
 *   - Mem_Sub()-Modul gibt ALLE Buffer selbststÑndig frei.
 *   - Timer-Modul stoppt sich selbst.
 *   - Queues werden automatisch geflusht.
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void X25Rm_ResetAllRessourcen(void)
{
    X25Rm_ChanInfoAnker = NULL;
}
#endif /* defined(C_PASSIV) */

#else /* X25 */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern int                   X25RSet_NurWegenDemCompiler;
int                          X25RSet_NurWegenDemCompiler = 0;

#endif /* X25 */
