/*---------------------------------------------------------------------------*\
 * $Id: b2_pppoe.h 1.8 2002/10/30 15:35:25Z Mplein Exp $

 * $Log: b2_pppoe.h $
 * Revision 1.8  2002/10/30 15:35:25Z  Mplein
 * -MP: PPPoE-ƒnderung ¸berarbeitet
 * Revision 1.7  2002/01/18 09:33:19Z  mplein
 * -MP: Semikolon vergessen
 * Revision 1.6  2002/01/18 09:27:14Z  mplein
 * -MP: PPPoEExit() vo timercb_exit()
 * Revision 1.5  2001/08/30 16:17:08Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.4  2001/06/11 10:01:32Z  NPansch
 * - NP/MP: B2_PPPoEMacAdrCallback() ˆffentlich deklariert
 * Revision 1.3  2001/05/09 13:23:47Z  mplein
 * -MP: Variablenumbenennung und kleine Korrektur
 * Revision 1.2  2001/05/09 13:12:20Z  mplein
 * -MP: PPPoEInit()/PPPoEExit() ¸berarbeitet.
 *      Jetzt BChanId statt fixed 0.  PPPoEInit() nur bei AktInd
 *      ‹berfl¸ssige Parameter weg bei MBuf
 * Revision 1.1  2001/05/08 15:40:00Z  mplein
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef _B2_PPPOE_H_
#define _B2_PPPOE_H_

#include "basetype.h"
#include "pppoe.h"
#include "b2.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if (! defined(B2_PPPOE_H)) && defined(PPPoEther)
#define _B2_PPPOE_H
/*-------------------------------------------------------------------------*\
 * WillkÅrliche Festlegung eines B2-PPPoE-Handle, da nur eine Verbindung
\*-------------------------------------------------------------------------*/
#define B2C_PPPoENotDefined  ((void *) 0)
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2C_PPPoEServiceNameSize   256
#define B2C_PPPoEAcNameSize        256
#define B2C_PPPoEProduktIdNameSize 8
#define B2C_PPPoEDefaultProduktId  "Capi2.0 "
#define B2C_PPPoEDefaultNcpiSize   4
#define B2C_PPPoEDefaultNcpi       "\x03\x00\x00\x00"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
typedef struct
{
    int                      ConnectHandle;
    char                     MacAdr[B2C_PPPoEMacAdrSize];
    char                     ServiceName[B2C_PPPoEServiceNameSize];
    char                     AcName[B2C_PPPoEAcNameSize];
    char                     ProduktId[B2C_PPPoEProduktIdNameSize];
    /* Ist PPPoEInit() ausgefÅhrt worden ? */
    BOOL                     InitDone;
    struct timercb_context   *TimerContext;
    BYTE                     *DisconnectMessage;
} B2T_PPPoEConfigPart;
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define B2Vc_PPPoEConfigPart        B2Vc_ConfigPart.PPPoEConfigPart
#define B2Vc_PPPoEConnectHandle     B2Vc_PPPoEConfigPart.ConnectHandle
#define B2Vc_PPPoEMacAdr            B2Vc_PPPoEConfigPart.MacAdr
#define B2Vc_PPPoEServiceName       B2Vc_PPPoEConfigPart.ServiceName
#define B2Vc_PPPoEAcName            B2Vc_PPPoEConfigPart.AcName
#define B2Vc_PPPoEInitDone          B2Vc_PPPoEConfigPart.InitDone
#define B2Vc_PPPoETimerContext      B2Vc_PPPoEConfigPart.TimerContext
#define B2Vc_PPPoEProduktId         B2Vc_PPPoEConfigPart.ProduktId
#define B2Vc_PPPoeDisconnectMessage B2Vc_PPPoEConfigPart.DisconnectMessage
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_PPPoEExit(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_PPPoEForceExit(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_PPPoETimerPolling(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern BOOL B2_PPPoETimerIsActive(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#endif /* (! defined(B2_PPPOE_H)) && defined(PPPoEther) */

#endif

