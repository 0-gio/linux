/*---------------------------------------------------------------------------*\

 * $Id: d2_init.c 1.14 2004/07/29 13:37:54Z MPlein Exp $

 * $Log: d2_init.c $
 * Revision 1.14  2004/07/29 13:37:54Z  MPlein
 * -MP: Konstantenumbenennung
 * Revision 1.13  2004/06/02 07:52:10Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.12  2000/07/10 14:22:45Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.11  2000/02/02 14:47:41Z  HJOrtmann
 * - HJO/MP: system includes via '<>'
 * Revision 1.10  1999/09/10 14:11:56Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.9  1999/05/04 13:20:00  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.8  1997/09/23 08:33:43  hjortmann
 * - HJO/MP: X.31 initial auf broadcast TEI --> keine Antwort auf TEI Check
 * Revision 1.7  1997/09/23 07:48:57  hjortmann
 * - HJO: DefaultTei X.31 auf Wert ungleich 1 setzen ...
 * Revision 1.6  1997/03/27 09:35:20  HJORTMANN
 * - HJO: Erzeugen der B-Kanal-Maschinen als Array; damit Selektion Åber Index
 *        mîglich; kein lineares Suchen mehr
 * Revision 1.5  1996/07/24 18:43:32  DFRIEDEL
 * - Diego/MP: Integration MULTI_D2, D2/D3ChanEnqueue, Timer, Konfiguration
 * Revision 1.4  1996/07/18 16:39:58  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.3  1996/06/17 19:59:15  DFRIEDEL
 * - Diego/MP: erster Ansatz MULTI_D2 (define eingefÅhrt)
 *             offene Punkte: mehrere D2-Timer, Kanalselektion fÅr
 *             D3-Messages
 * Revision 1.2  1996/06/17 17:39:14  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.1  1996/03/08 16:21:44  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"

#include "b2_irq.h"
#include "b2_base.h"
#include "d2_base.h"
#include "ddata.h"
#include "channel.h"
#include "bconsts.h"
#include "dconsts.h"
#if defined (MULTI_D2)
#include "d2_multi.h"
#endif
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void D2_Init(void) {
    USHORT                   DChansRequired;

    DDATA_Init();

#   if defined (MULTI_D2)
    DChansRequired = D2_MultiInit();
#   else
    DChansRequired = D_MAXCHANNEL;
#   endif

    assert(DChansRequired <= ChC_MaxChannelNumber);

    /* Erzeuge DKanal */
    B2Co_CreateKanalMachinen( ChC_DChanId,
                              0, DChansRequired - 1,
                              B2CCo_X75Modulo128,
                              B2CCo_X75SizeOfUHeaderFrmr128,
                              0, D2C_SapiForCallControl
                            );

#   if defined(X31)
    B2Co_CreateKanalMachinen( ChC_MixChanId,
                              0, B_MAXX31CHANNEL - 1,
                              B2CCo_X75Modulo128,
                              B2CCo_X75SizeOfUHeaderFrmr128,
                              D2C_TeiBroadcast, D2C_SapiForX31
                            );
#   endif /* defined(X31) */
#   if defined(DTRANSP_OVER_B)
    B2Co_CreateKanalMachinen( ChC_DOverBId,
                              0, B_MAX_DTRANSP_CHANNEL - 1,
                              B2CCo_X75Modulo128,
                              B2CCo_X75SizeOfUHeaderFrmr128,
                              0, 0
                            );

#   endif /* defined(DTRANSP_OVER_B) */
}
