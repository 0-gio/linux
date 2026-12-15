/*---------------------------------------------------------------------------*\

 * $Id: b2.h 1.30 2006/10/16 17:09:28Z strevisany Exp $

 * $Log: b2.h $
 * Revision 1.30  2006/10/16 17:09:28Z  strevisany
 * Revision 1.29  2006/02/16 18:00:10Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.28  2004/06/02 08:01:17Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.27  2003/11/03 10:17:20Z  Mplein
 * -MP: Parameter kommentiert
 * Revision 1.26  2001/11/26 14:09:35Z  mplein
 * -MP: PH_DEAKT_IND mit (Param1, Param2)
 * Revision 1.25  2001/06/11 10:01:31Z  NPansch
 * - NP/MP: B2_PPPoEMacAdrCallback() ˆffentlich deklariert
 * Revision 1.24  2001/06/08 13:46:49Z  mplein
 * -MP: MacAdr ab jetzt von der Karte - Kein Patchen mehr mˆglich
 * Revision 1.23  2001/05/08 15:36:34Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.22  2001/04/03 07:19:47Z  mplein
 * -MP: B2M_CompileForK1197 als Ein/Ausschalter (ohne Warnings)
 * Revision 1.21  2001/04/02 14:45:47Z  HJOrtmann
 * - NP: #undef f¸r ReleaseVersion, #define f¸r Zulassung
 * Revision 1.20  2001/03/30 10:37:05Z  mplein
 * -MP: Abnahmetest K1197 braucht Schedule der D2 nach D3 um
 *      die erwarteten Frames zu generieren.
 * Revision 1.19  2000/12/13 10:15:56Z  Strevisany
 * - ST: FRITZX define Syntax berichtigt
 * Revision 1.18  2000/09/29 11:18:39Z  HJOrtmann
 * - HJO/ST: bei PowerUp AKT_IND nicht mehr notwendig (w‰re falsch)
 * Revision 1.17  2000/07/21 10:04:26Z  HJOrtmann
 * - HJO: ScheduleControl/Powermanagement
 * Revision 1.16  2000/07/13 13:23:42Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.15  1999/09/10 14:11:47Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.14  1999/09/06 13:10:34Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.13  1999/06/11 09:20:56  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.12  1999/04/20 08:56:05  HJOrtmann
 * - HJO/MP: D2_State umfassend (wg. VCOMM)
 * Revision 1.11  1998/11/11 16:13:59  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.10  1998/03/02 17:15:10  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.9  1998/01/16 15:23:12  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.8  1997/12/18 15:55:16  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.7  1997/05/05 11:16:46  HJORTMANN
 * - HJO: Erweiterte Informationen ueber Kanalzustand
 * Revision 1.6  1997/02/12 16:30:43  HJORTMANN
 * - HJO/JOSH: Integration T1 (Optimierung, neue CompilerWarnungen)
 * Revision 1.5  1996/11/22 13:20:46  HJORTMANN
 * - HJO: X.75 Parameter abhÑngig von der Ebene1 patchbar setzen (wg. GSM)
 * Revision 1.4  1996/11/01 12:31:34  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.3  1996/10/24 12:24:20  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.2  1996/07/25 22:22:58  DFRIEDEL
 * - Diego: Integration USA, Deklaration D2_SingleHandler
 * Revision 1.1  1996/03/08 16:21:18  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _B2_H
#define _B2_H

#include "basetype.h"
#include "b2_irq.h"
#include "cap20_pr.h"
#include "channel.h"
/*-------------------------------------------------------------------------*\
 * Soll die D2 fÅr den Abnahmetest auf K1197 Åbersetzt werden (default = 0)
\*-------------------------------------------------------------------------*/
#define B2M_CompileForK1197  0
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void D2_Init(void);
/*-------------------------------------------------------------------------*\
 * Initialisiert die B2-Schicht
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
extern void B2Co_Configure(void);
#define B2_Init() \
        B2Co_Configure()
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*\
 * Aufruf vom Queue-Manager wenn Queue-Element fÅr B2 anliegt.
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
extern void B2_Handler(void);
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
extern void D2_Handler(void);
extern void D2_SingleHandler
            ( ChT_Channel    ChanId,
              USHORT         Message,
              USHORT         Param,
              int32          Param2
            );
/*-------------------------------------------------------------------------*\
 * Abfrage des Zustandes der D2 (aktiv ja/nein)
\*-------------------------------------------------------------------------*/
extern int D2_GetState
       (int                   Interface);
/*-------------------------------------------------------------------------*\
 * Setzen in definierten Ebene1 Zustand (nur bei Powerup vor IRQs)
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (! defined(FRITZX)) || defined(__linux__)
void D2_PowerUp(void);
#endif /* defined(C_PASSIV) && (! defined(FRITZX)) */
/*-------------------------------------------------------------------------*\
 * Einstellung des Protokolls X75, Transparent,...
\*-------------------------------------------------------------------------*/
typedef BYTE                  B2T_Sapi;
typedef BYTE                  B2T_Tei;

#if defined(FRITZX) && defined(__linux__)
extern void B2Co_ChangeTEI (int Interface, B2T_Tei Tei);
#endif /*--- #if defined(FRITZX) && defined(__linux__) ---*/
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL))
#if defined(V120)
extern USHORT B2Rx_V120GetBDataFlags
        ( ChT_Channel        ChanId,
          int                Handle
        );
#define B2_V120GetBDataFlags(ChanId, Handle) \
        B2Rx_V120GetBDataFlags(ChanId, Handle)
#else /* definded(V120) */
#define B2_V120GetBDataFlags(ChanId, Handle) 0
#endif /* definded(V120) */
#endif /* (! defined(NO_BCHANNEL)) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
extern USHORT B2Co_SetProtocol
       ( BCHAN                ChanId,
         _cap20_B2Protocol    B2Proto,
         _cap20_protoB2Params *B2Values,
         int                  Blocksize,
         BOOL                 Initiator,
         BOOL                 Gsm,
         BOOL                 B3IsX25
       );
/*-------------------------------------------------------------------------*/
#define B2_ProtocolTest(Proto, Param, BlockSize, Initiator) \
        B2Co_SetProtocol( UNDEF_BCHAN, Proto, Param, BlockSize, Initiator, \
                          0, 0 \
                        )
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */
/*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
extern void B2Co_ResetAllRessourcen(void);
#define B2_ResetAllRessourcen() B2Co_ResetAllRessourcen()
#endif /* defined(C_PASSIV) */
/*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
extern BYTE *B2_PPPoEGetLastRemoteNcpi
       ( BCHAN               BChan,
         BOOL                Destroy
       );
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
extern USHORT B2_PPPoESetNcpi
       ( BCHAN               BChan,
         PBYTE               Ncpi,
         USHORT              Reason
       );
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
extern void B2_SetPPPoEMacAdrCallback
       ( USHORT              Interface,
         BYTE                *MacAdresse
       );
#endif /* defined(PPPoEther) */
/*-------------------------------------------------------------------------*\
 * <void *Etherdevice> ist ein transparenter 32-Bitwert und keine Adresse!!
 * Dem PPPoE-Modul wurde beim PPPoEConnect die B2Vc_ChanId als (void *)
 * ¸bergeben. PPPoE verwendet dieses als 32-Bit-Etherdevice-Kennung.
\*-------------------------------------------------------------------------*/
#if defined(PPPoEther)
#define B2C_PPPoEMacAdrSize        6
extern void B2_PPPoEGetMacAddrCallback
       ( void                *Etherdevice,
         unsigned char       MacAdresse[B2C_PPPoEMacAdrSize]
       );
#endif /* defined(PPPoEther) */

#endif /* _B2_H */
