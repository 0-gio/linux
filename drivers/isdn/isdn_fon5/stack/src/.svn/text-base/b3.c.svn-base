/*---------------------------------------------------------------------------*\

 * $Id: b3.c 1.13 2004/06/02 07:57:58Z MPlein Exp $

 * $Log: b3.c $
 * Revision 1.13  2004/06/02 07:57:58Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.12  2001/08/30 16:17:10Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.11  2000/08/24 08:09:41Z  HJOrtmann
 * - HJO/MP: Bugfix B3 verzˆgertes Aktivieren
 * Revision 1.10  2000/07/10 14:22:37Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.9  2000/03/13 09:25:22Z  HJOrtmann
 * - HJO: no warnings
 * Revision 1.8  2000/02/02 14:48:50Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.7  1999/03/02 13:02:02  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.6  1998/11/11 16:14:05  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.5  1997/03/14 14:48:30  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.4  1997/03/11 14:16:22  HJORTMANN
 * - HJO/JOSH: B3Header RoundRobin vergeben, damit bei NCCIFree/Alloc nicht
 *             dieselben Handles vergeben werden (ev. sind noch Messages in
 *             den Queues)
 * Revision 1.3  1996/10/18 14:31:50  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.2  1996/10/11 10:45:22  HJORTMANN
 * - HJO: im !NDEBUG Fall Fehlermeldung bei fehlenden Ressourcen
 * Revision 1.1  1996/03/08 16:21:30  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "capi20.h"
#include "b3_data.h"
#include "b3_mgt.h"
#include "critical.h"
#include "channel.h"

#include "utils/lower.h"

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
B3_NCCI         _B3_NCCI[B3_MAX_NCCI];
B3_DATA         _B3_Data[B_MAXCHANNEL];
#if defined(X31)
B3_DATA         _B3_DataX31[B_MAXX31CHANNEL];
#endif
#if defined(DTRANSP_OVER_B)
B3_DATA         _B3_DataDOverB[B_MAX_DTRANSP_CHANNEL];
#endif
static int LastAllocated[B_MAXCHANNEL];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_Init() {
    register int i;

    memset (LastAllocated, 0, sizeof(LastAllocated));
    memset (_B3_NCCI, 0, sizeof(_B3_NCCI));
    memset (_B3_Data, 0, sizeof(_B3_Data));
    #if defined(X31)
    memset (_B3_DataX31, 0, sizeof(_B3_DataX31));
    #endif
    #if defined(DTRANSP_OVER_B)
    memset (_B3_DataDOverB, 0, sizeof(_B3_DataDOverB));
    #endif /* defined(DTRANSP_OVER_B) */

    for (i = 0; i < B_MAXCHANNEL; i++) {
        _B3_Data[i].Protokoll = CAP20_B3_Nul;
        _B3_Data[i].BChan = (BCHAN)i;
    }
    #if defined(X31)
    for (i = 0; i < B_MAXX31CHANNEL; i++) {
        _B3_DataX31[i].Protokoll = CAP20_B3_X25;
        _B3_DataX31[i].BChan = ChM_CreateChanId(ChC_MixChanId, i);
    }
    #endif
    #if defined(DTRANSP_OVER_B)
    for (i = 0; i < B_MAX_DTRANSP_CHANNEL; i++) {
        _B3_DataDOverB[i].Protokoll = CAP20_B3_Nul;
        _B3_DataDOverB[i].BChan = ChM_CreateChanId(ChC_IsDOverBChan, i);
    }
    #endif /* defined(DTRANSP_OVER_B) */
    for (i = 0; i < B3_MAX_NCCI; i++) {
        _B3_NCCI[i].BChan = UNDEF_BCHAN;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
B3DATA B3_MgtAllocEntry (BCHAN BChan, NCCI ncci) {
    register B3_MSGDATA     *pB3MSGDATA;
    register int        i;
    B3_DATA     *pB3DATA;

    B3_ACCESS (BChan);

    EnterCritical();
    i = LastAllocated[BChan] + 1;
    for (;;) {
        if (i > B3_MAXHEADER) i = 1;
        if (i == LastAllocated[BChan]) break;
        B3_MSGACCESS (i);
        if (!B3_MsgInUse) {
            B3_MsgNcci = ncci;
            B3_MsgInUse = TRUE;
            LastAllocated[BChan] = i;
            LeaveCritical();
            return (B3DATA) i;
        }
        i++;
    }
    LeaveCritical();
#   if !defined(NDEBUG)
    CA_PRINTF ("\n[%x]B3_MgtAllocEntry: UNDEF_B3DATA ", BChan);
#   endif
    return UNDEF_B3DATA;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_MgtFreeEntry (BCHAN BChan, B3DATA B3Data) {
    B3_DATA     *pB3DATA;
    B3_MSGDATA  *pB3MSGDATA;

    B3_ACCESS (BChan);
    B3_MSGACCESS (B3Data);
    B3_MsgInUse = FALSE;
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_MgtFreeEntries (BCHAN BChan, NCCI ncci) {
    B3_DATA     *pB3DATA;
    B3_MSGDATA  *pB3MSGDATA;
    int         i;

    B3_ACCESS (BChan);

    EnterCritical();
    for (i = 1; i <= B3_MAXHEADER; i++) {
        B3_MSGACCESS (i);
        if (! B3_MsgInUse) continue;
        if (B3_MsgNcci != ncci) continue;
        B3_MsgInUse = FALSE;
    }
    LeaveCritical();
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

