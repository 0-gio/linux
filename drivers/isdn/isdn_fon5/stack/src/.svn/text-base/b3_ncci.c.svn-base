/*---------------------------------------------------------------------------*\

 * $Id: b3_ncci.c 1.22 2004/08/18 13:25:34Z NPansch Exp $

 * $Log: b3_ncci.c $
 * Revision 1.22  2004/08/18 13:25:34Z  NPansch
 * -MP: Debug
 * Revision 1.21  2004/08/05 15:42:47Z  MPlein
 * -MP: Debugfehler
 * Revision 1.20  2004/08/04 13:12:48Z  MPlein
 * -MP: Debugmeldungen(Default=Deaktiviert), da immer wieder mal
 * -MP: gebraucht
 * Revision 1.19  2004/06/02 07:57:29Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.18  2003/02/14 15:36:34Z  strevisany
 * - strevisany: vergessenes define
 * Revision 1.17  2003/02/13 14:50:53Z  Mplein
 * -MP: Neue Faxschnittstelle Irq/Scheduler-Trennung
 * Revision 1.16  2002/06/11 09:57:06Z  hjortmann
 *
 * --- Added comments ---  hjortmann [2002/06/11 09:58:36Z]
 * - MP/HJO: NCCIAlloc Kollision behandeln
 * Revision 1.15  2001/08/30 16:17:12Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.14  2001/02/08 13:06:04Z  mplein
 * -MP: B3_NCCI_Used(ncci) = NCCI_InRelease nur wenn
 *      != NCCI_NotAllocated
 * Revision 1.13  2000/07/10 14:22:38Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.12  2000/02/02 14:48:52Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.11  1999/09/06 13:10:46Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.10  1998/11/20 13:19:41  HJOrtmann
 * - MP: Ber¸cksichtigung neues B3 Protokoll FritzServer
 * Revision 1.9  1997/10/28 17:18:20  hjortmann
 * - HJO: Support of B3 Protocol MODEM
 * Revision 1.8  1996/12/12 12:55:15  HJORTMANN
 * - HJO: NCCI mit States versehen (fÅr Auf/Abbau), damit B-Kanal-Zuordnung
 *        eindeutig bleibt
 * Revision 1.7  1996/10/18 14:31:50  HJORTMANN
 * - HJO/MP: Messages Åberarbeitet
 * Revision 1.6  1996/09/09 15:58:59  HJORTMANN
 * - HJO/JOSH: Vorbereitung fÅr T1
 * Revision 1.5  1996/09/05 12:06:52  HJORTMANN
 * - HJO/JOSH: Parameter ApplId wurde bei NCCIAlloc nicht benutzt
 * Revision 1.4  1996/07/24 16:33:00  HJORTMANN
 * - HJO: Support von T30Ext. und 'neue' T30 B3 Schnittstelle
 * Revision 1.3  1996/04/16 17:13:27  HJORTMANN
 * -HJO: PICO Åbersetzbar (weniger Code)
 * Revision 1.2  1996/03/12 16:52:58  Diego
 * - Diego: !defined (FAX) angepa·t
 * Revision 1.1  1996/03/08 16:21:33  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "bconsts.h"
#include "b3_data.h"
#include "capi20.h"
#include "b3_mgt.h"
#include "x25.h"
#include "debug.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define B3_NCCI_DEBUGGING     (0 && (! defined(NDEBUG)))
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
NCCI B3_NCCIAlloc (BCHAN BCh, int MultiplexBChanAllowed) {
    int                   i;

    if (!MultiplexBChanAllowed)
    for (i = 0; i < B3_MAX_NCCI; i++)
    {
        if (B3_NCCI_Used(i) == NCCI_Connected)
        {
            if (B3_NCCI_BChan(i) == BCh)
                return NO_NCCI;
        }
    }

    for (i = 0; i < B3_MAX_NCCI; i++)
    {
        if (B3_NCCI_Used(i) == NCCI_NotAllocated) {
            B3_NCCI_BChan(i) = BCh;
            /*----- erst CA_ Schnittstelle informieren ! -----*/
            B3_NCCI_Used(i) = NCCI_InEstablish;
            #if B3_NCCI_DEBUGGING
            CA_PRINTF("[%x]B3_NCCIAlloc(->Ncci=%x)", BCh, i);
            #endif /* B3_NCCI_DEBUGGING */
            return (NCCI) i;
        }
    }
    #if B3_NCCI_DEBUGGING
    CA_PRINTF("[%x]B3_NCCIAlloc(->Ncci=NO_NCCI)", BCh);
    #endif /* B3_NCCI_DEBUGGING */
    return NO_NCCI;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_NCCIFree (NCCI ncci) {
    #if B3_NCCI_DEBUGGING
    CA_PRINTF("[%x]B3_NCCIFree(Ncci=%x)", B3_NCCI_BChan(ncci), ncci);
    #endif /* B3_NCCI_DEBUGGING */
    assert ( (ncci >= 0) && (ncci <B3_MAX_NCCI));
    if ((ncci < 0) || (ncci >= B3_MAX_NCCI))
       return;
    #if defined(FAX)
    B3_FaxFreePendingFrames(B3_NCCI_BChan(ncci));
    #endif /* defined(FAX) */
    B3_MgtFreeEntries (B3_NCCI_BChan(ncci), ncci);
    B3_NCCI_Used(ncci) = NCCI_NotAllocated;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_NCCISetInRelease(NCCI ncci) {
    #if B3_NCCI_DEBUGGING
    CA_PRINTF("[%x]B3_NCCISetInRelease(Ncci=%x)", B3_NCCI_BChan(ncci), ncci);
    #endif /* B3_NCCI_DEBUGGING */
    assert ( (ncci >= 0) && (ncci <B3_MAX_NCCI));
    if (B3_NCCI_Used(ncci) != NCCI_NotAllocated)
    {
        B3_NCCI_Used(ncci) = NCCI_InRelease;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_NCCISetInUse(NCCI ncci) {
    #if B3_NCCI_DEBUGGING
    CA_PRINTF("[%x]B3_NCCISetInUse(Ncci=%x)", B3_NCCI_BChan(ncci), ncci);
    #endif /* B3_NCCI_DEBUGGING */
    assert ( (ncci >= 0) && (ncci <B3_MAX_NCCI));
    B3_NCCI_Used(ncci) = NCCI_Connected;
}


/*---------------------------------------------------------------------------*\
 * auch zur INTERRUPT-ZEIT aufgerufen !!!
\*---------------------------------------------------------------------------*/
NCCI B3_NCCIGet (BCHAN BCh) {
    USHORT      ncci;

    for (ncci = 0; ncci < B3_MAX_NCCI; ncci++)
    {
        if ( (B3_NCCI_Used(ncci) == NCCI_Connected) &&
             (B3_NCCI_BChan(ncci) == BCh)
           )
        {
            #if B3_NCCI_DEBUGGING
            CA_PRINTF("[%x]B3_NCCIget(->Ncci=%x)", BCh, ncci);
            #endif /* B3_NCCI_DEBUGGING */
            return ncci;
        }
    }
    #if B3_NCCI_DEBUGGING
    CA_PRINTF("[%x]B3_NCCIget(->Ncci=NO_NCCI)", BCh);
    #endif /* B3_NCCI_DEBUGGING */
    return NO_NCCI;
}
#endif /* ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)) */

