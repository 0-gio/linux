/*---------------------------------------------------------------------------*\

 * $Id: d3_bch.c 1.38 2005/09/01 08:32:13Z strevisany Exp $

 * $Log: d3_bch.c $
 * Revision 1.38  2005/09/01 08:32:13Z  strevisany
 * - Bkanal bei incomming calls fest erst beim Connect reservieren
 * Revision 1.37  2005/02/10 13:11:34Z  MPlein
 * Warnings
 * Revision 1.36  2005/02/03 15:00:18Z  MPlein
 * -MP: Pots/Sip getrennt
 * Revision 1.35  2005/02/02 15:39:14Z  strevisany
 * - Hold/Retrieve f¸r SIP-NT-Seite jetzt richtig
 * Revision 1.34  2005/01/28 13:16:19Z  strevisany
 * - Pots-Controller und 2. ISDN-Controller brauchen nicht unbedingt HW-Resource
 * Revision 1.33  2004/12/02 14:47:37Z  strevisany
 * Revision 1.32  2004/08/06 13:43:40Z  strevisany
 * Revision 1.31  2004/07/14 16:37:15Z  strevisany
 * - Progresstoene jetzt bei SIP von Blockebene generiert
 * - NL_Establish_Ind an Caufbauende Seite bei SIP erst nach NL_Establish_Resp von anderer seite
 * Revision 1.30  2004/06/17 07:56:20Z  strevisany
 * Defines bereinigt
 * Revision 1.29  2004/05/27 09:02:28Z  ugillieron
 * Revision 1.28  2004/05/17 14:54:18Z  strevisany
 * Revision 1.27  2004/05/14 15:19:44Z  strevisany
 * Revision 1.26  2004/05/10 10:09:44Z  strevisany
 * Revision 1.25  2004/03/18 16:51:41Z  strevisany
 * Revision 1.24  2004/03/16 14:35:59Z  strevisany
 * - SIP mit B-Kanalnutzung ¸ber 2. Controller
 * Revision 1.23  2002/09/04 15:49:03Z  klinde
 * - KL: D3_BGetCHIFromBCh lieferte nur f¸r das erste Interface g¸ltige Werte
 * Revision 1.22  2000/07/10 14:22:47Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.21  2000/03/22 11:45:10Z  MPommerenke
 * - MaPom: syntax
 * Revision 1.20  2000/03/22 11:36:04Z  HJOrtmann
 * - HJO/Mapom: bei Close nur bei Bedarf Status setzen
 * Revision 1.19  2000/03/20 13:50:58Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.18  1999/11/08 16:36:03Z  HJOrtmann
 * - HJO: EarlyB3
 * Revision 1.17  1999/09/10 14:11:57Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.16  1999/08/18 15:00:58Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface ber¸cksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.15  1999/05/04 14:08:09  HJOrtmann
 * - HJO/MP: Testausgaben entfernt
 * Revision 1.14  1999/05/04 13:20:01  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.13  1997/05/05 11:16:49  HJORTMANN
 * - HJO: Erweiterte Informationen ueber Kanalzustand
 * Revision 1.12  1997/03/14 14:48:40  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.11  1997/02/14 11:55:01  HJORTMANN
 * - HJO: CallWaiting Feature f¸r Stocki patchbar (solange nicht ok)
 * Revision 1.10  1997/01/30 14:59:55  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.9  1996/11/07 17:47:45  HJORTMANN
 * - HJO: D3_BOpen mu· auch beliebigen Kanal verkraften
 * Revision 1.8  1996/10/30 18:45:12  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.7  1996/10/17 18:25:53  HJORTMANN
 * - HJO: Messages DL_(DE)AKT_REQ erhalten BChan als zusÑtzlichen Parameter
 * Revision 1.6  1996/10/04 10:57:04  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.5  1996/09/27 12:31:57  HJORTMANN
 * - HJO/JOSH: D3_BCH als 'öbergabeparameter' an CAP_D (besonders fÅr T1)
 * Revision 1.4  1996/09/27 10:44:24  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.3  1996/09/24 11:35:17  HJORTMANN
 * - HJO/JOSH: T1 énderungen
 * Revision 1.2  1996/07/12 10:05:08  HJORTMANN
 * - HJO: Call Waiting ist noch nicht implmentiert
 * Revision 1.1  1996/03/08 16:21:44  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"

#include "capi20.h"
#include "cap20d.h"
#include "bconsts.h"
#include "queues.h"
#include "d3data.h"
#include "d3_data.h"
#include "d3_bch.h"
#include "mytimer.h"
#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
#include "b3_data.h"
#endif
#include "patch.h"
#include "channel.h"

#define B_Kanal(x)              ( (x) & 0x03 )
#define KanalAuswahl(x)         ( (x) & 0x08 )

static int D3_CheckCHI(int);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_BGetCHIFromBCh(int BCh) {
    assert ((unsigned)D3_Interface < D_MAXCHANNEL);
    BCh -= (D3_Interface * D_MAX_CHANs);
    assert (BCh >= 0);
#   if defined(T1) && !defined(TR6)
    if (BCh > 14) return BCh + 2;
#   endif
    return BCh + 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_BGetBChFromCHI(int c) {
#   if defined(T1) && !defined(TR6)
    if (c > 15)
	c-=2;
    else
	c--;
#   else
    c--;
#   endif
    if ((unsigned)c >= D_MAX_CHANs) return D3_MAX_BCHAN;
    assert ((unsigned)D3_Interface < D_MAXCHANNEL);
    return c + D3_Interface*D_MAX_CHANs;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(T1)
static PLCI     BChanReservedByPLCI[D3_MAX_BCHAN];
static int      ReservedBCHannelInitMissing = 1;

static void InitReservedBChannels() {
    int i;
    if (ReservedBCHannelInitMissing) {
        for (i = 0; i < D3_MAX_BCHAN; i++) BChanReservedByPLCI[i] = NO_PLCI;
        ReservedBCHannelInitMissing = 0;
    }
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(T1)
static BOOL IsBChannelFreeAndNotReserved(int BChannel, int MyPLCI) {
    if (D3Data.BChannelUsedByPLCI[BChannel] == NO_PLCI) {
        /*----- freier Kanal ev. reserviert? -----*/
        return BChanReservedByPLCI[BChannel] == MyPLCI ||
               BChanReservedByPLCI[BChannel] == NO_PLCI;
    }
    return FALSE;
}
#else
#define IsBChannelFreeAndNotReserved(B,P) \
     (D3Data.BChannelUsedByPLCI[B] == NO_PLCI)
#endif

/*---------------------------------------------------------------------------*\
 * Alloziiert einen neuen B-Kanal
 * Returnwerte wie bei D3_CheckCHI:
 *              0 : ok
 *              -1: B-Kanal schon in Benutzung, ...
 *              -2: kein freier B-Kanal
\*---------------------------------------------------------------------------*/
#if defined(SIP) || defined(POTS_D_CHANNEL)
extern unsigned int BLK_TestForFreeHWChannel(unsigned int BChan);
#endif /* defined(SIP) || defined(POTS_D_CHANNEL) */
int D3_BAlloc(int CHI, BOOL Forced) {

    int BChannel;

#   if defined(T1)
    if (ReservedBCHannelInitMissing) InitReservedBChannels();
#   endif

    if (D3Data.plci == NO_PLCI) return -2;
    if (D3_BCh != -1) {
    	/* es gibt TK-Anlagen die den B-Chanel nochmal wechseln mit dem Connect_Ack */
    	/* daher wenn noch nicht wirklich zugewiesen kˆnnen wir nocmal wechseln */
		if (!IsBChannelFreeAndNotReserved(D3_BCh, D3Data.plci))
    		return D3_CheckCHI(CHI);
	}

    if (CHI == 0) {
        return *GET_PATCH_VALUE(D3_Interface, PATCH_CWENABLE_INDEX) ? 0 : -3;
    }

    BChannel = D3_BGetBChFromCHI(CHI);
    if ((unsigned)BChannel >= D3_MAX_BCHAN) {
        if (Forced) return -1;
        BChannel = 0;
    }

    if (!Forced) {
        if (!IsBChannelFreeAndNotReserved(BChannel, D3Data.plci)) {
            /*----- freien Kanal suchen -----*/
            for (BChannel = 0; BChannel < D3_MAX_BCHAN; BChannel++)
                if (IsBChannelFreeAndNotReserved(BChannel, D3Data.plci)) break;
        }
    }

    if (((unsigned)BChannel >= D3_MAX_BCHAN) ||
    	(D3Data.BChannelUsedByPLCI[BChannel] != NO_PLCI)) {
        return Forced ? -1 : -2;
    }
#if defined(SIP) || defined(POTS_D_CHANNEL)
	if (BLK_TestForFreeHWChannel(BChannel) == 0) {
		if (D3_Interface == 0) /* machen wir erst mal nur bei Controller 0, dann geht eben spaeter kein MOH bei den Telefonen */
			return -2;
	}
#endif

    /*----- Kanal belegen -----*/
    /*--- D3Data.BChannelUsedByPLCI[BChannel] = D3Data.plci; ---*/ /* wird jetzt bei nicht T1 in D3_BOpen gemacht */
    D3_BCh = BChannel;
    D3_BKanal = BCH_ALLOCATED;

#   if defined(T1)
    D3Data.BChannelUsedByPLCI[BChannel] = D3Data.plci;
    BChanReservedByPLCI[BChannel] = NO_PLCI;
    for (BChannel = 0; BChannel < D3_MAX_BCHAN; BChannel++) {
        if (BChanReservedByPLCI[BChannel] == D3Data.plci) {
            BChanReservedByPLCI[BChannel] = NO_PLCI;
        }
    }
#   endif

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_BOpen (int EarlyB3) {
    if (D3Data.plci == NO_PLCI) return -1;
    if (D3_BCh == -1) return 0;

#   if !defined(T1)
    if (D3Data.BChannelUsedByPLCI[D3_BCh] == NO_PLCI) {
		/* ab jetzt kein anderer mehr */
		D3Data.BChannelUsedByPLCI[D3_BCh] = D3Data.plci;
	} else if (D3Data.BChannelUsedByPLCI[D3_BCh] != D3Data.plci) {
		return -2;
	}
#   endif
    if (EarlyB3) {
        if (D3_BKanal == BCH_ALLOCATED) {
            CAPI_DEnqueue32 (DL_EARLYB3_REQ, D3Data.plci, D3_BCh, D3_ChanId);
            D3_BKanal = BCH_EARLY_B3;
		}
		return 0;
    }

    if ((D3_BKanal == BCH_ALLOCATED) || (D3_BKanal == BCH_EARLY_B3) ||
    	(D3_BKanal == BCH_EARLY_B3_PROGRESS)) {
        CAPI_DEnqueue32 (DL_AKT_REQ, D3Data.plci, D3_BCh, D3_ChanId);
        D3_BKanal = BCH_ACTIVATED;
        return 0;
    }

    return -1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_BClose () {
    if (D3Data.plci == NO_PLCI) return;
    if ( (D3_BKanal == BCH_ACTIVATED) || (D3_BKanal == BCH_EARLY_B3)) {
        assert (D3_BCh != -1);
        CAPI_DEnqueue32 (DL_DEAKT_REQ, D3Data.plci, D3_BCh, D3_ChanId);
        D3_BKanal = BCH_DEACTIVATED;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_BFree() {
    if (D3Data.plci == NO_PLCI) return;
    if (D3_BKanal == BCH_FREE) return;
    assert (D3_BCh != -1);
#   if defined(SIP) || defined(POTS_D_CHANNEL)
	if ( (D3_BKanal == BCH_DEACTIVATED) || (D3_BKanal == BCH_EARLY_B3_PROGRESS) ) {
		B1_Enqueue32(PH_EARLYB3_REQ, 0, 0, D3_BCh); /* ggf. Holdtone oder early B3 Progress auschalten */
	}
#   endif
#   if defined(T1)
    BChanReservedByPLCI[D3_BCh] = NO_PLCI;
    for (BChannel = 0; BChannel < D3_MAX_BCHAN; BChannel++) {
        if (BChanReservedByPLCI[BChannel] == D3Data.plci) {
            BChanReservedByPLCI[BChannel] = NO_PLCI;
        }
    }
#   endif
	if (D3Data.BChannelUsedByPLCI[D3_BCh] == D3Data.plci) D3Data.BChannelUsedByPLCI[D3_BCh] = NO_PLCI;
    D3_BKanal = BCH_FREE;
    D3_BCh = -1;
}

/*---------------------------------------------------------------------------*\
 * prÅft, ob CHI mit schon vergebenen B-Kanal-Informationen Åbereinstimmt.
 * Returnwerte wie bei D3_BAlloc() :
 *              0 : ok
 *              // 1 : es wurde ein anderer Kanal zugeteilt
 *              // 2 : ist (von diesem PLCI) schon alloziiert, --> ignore
 *              -1: B-Kanal schon in Benutzung, ...
 *              -2: kein freier B-Kanal
\*---------------------------------------------------------------------------*/
static int D3_CheckCHI(int CHI) {
    if (CHI == 0) return 0;
    if (D3_BGetBChFromCHI(CHI) != D3_BCh) return -1;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_BGetState(int BKanal) {
    PLCI plci;
    D3CALL	*pD3Call;
    if (BKanal < 0) return 0;
    if (BKanal >= D3_MAX_BCHAN) return 0;
    plci = D3Data.BChannelUsedByPLCI[BKanal];
    if (plci == NO_PLCI) return 0;
    pD3Call = D3_GetTransAction(plci);
    return pD3Call->State == 10 ? 1 : 0;
}

#if defined(T1)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BCHAN D3_BReserveChannel() {
    BCHAN   BChannel;

#   if defined(T1)
    if (ReservedBCHannelInitMissing) InitReservedBChannels();
#   endif

    assert (D3Data.plci != NO_PLCI);
    if (D3Data.plci == NO_PLCI) return 99;   /*----- ????? -----*/

    /*----- hat der plci schon eine Reservierung ? -----*/
    for (BChannel = 0; BChannel < D3_MAX_BCHAN; BChannel++) {
        if (BChanReservedByPLCI[BChannel] == D3Data.plci) return BChannel;
    }

    /*----- nein, also: ist noch ein Kanal frei ? -----*/
    for (BChannel = 0; BChannel < D3_MAX_BCHAN; BChannel++) {
        if (D3Data.BChannelUsedByPLCI[BChannel] == NO_PLCI) {
            if (BChanReservedByPLCI[BChannel] == NO_PLCI) {
                BChanReservedByPLCI[BChannel] = D3Data.plci;
                return BChannel;
            }
        }
    }
    return UNDEF_BCHAN;
}
#endif
