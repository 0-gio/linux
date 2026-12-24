/*---------------------------------------------------------------------------*\

 * $Id: d3_scan.c 1.14 2004/07/14 15:08:19Z klinde Exp $

 * $Log: d3_scan.c $
 * Revision 1.14  2004/07/14 15:08:19Z  klinde
 * Fix: Channel Usage richtig gesetzt
 * Revision 1.13  2000/07/10 14:23:00Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.12  1999/09/10 14:11:46Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.11  1999/06/07 16:34:06  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.10  1999/06/04 10:21:08  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.9  1998/10/06 13:53:59  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.8  1997/02/12 17:45:18  DFRIEDEL
 * - Diego: Korrektur D3TraceRx wurde noch aufgerufen
 * Revision 1.7  1997/01/31 10:19:13  DFRIEDEL
 * - Diego: D3-Trace nach D2 verlagert, damit USA D3-Trace mîglich wird
 * Revision 1.6  1996/11/12 15:49:53  DFRIEDEL
 * - Diego: Nachwahlziffern jetzt auch fÅr 1TR6,
 *          D3_MSG_INFO um __W_DAD erweitert
 * Revision 1.5  1996/10/30 18:45:17  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.4  1996/10/04 12:22:20  HJORTMANN
 * - HJO: 32 bit Queues
 * Revision 1.3  1996/09/09 15:10:02  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.2  1996/08/23 13:08:48  DFRIEDEL
 * - Diego: CPP->C Debugs
 * Revision 1.1  1996/08/19 17:41:27  HJORTMANN
 * Initial revision
 * Revision 1.3  1996/07/09 18:09:07  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          UnterstÅtzung InfoIndications zusÑtzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.2  1996/04/19 12:15:47  HJORTMANN
 * -HJO: Trace fÅr D3
 * Revision 1.1  1996/03/08 16:22:26  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#include <stdlib.h>
#include <ctype.h>
#include <memory.h>

#include "basetype.h"
#include "d3data.h"
#include "d3_send.h"
#include "d3_scan.h"
#include "_d3_scan.h"
#include "d3_cause.h"
#include "cip.h"
#if defined(T1)
#include <timer.h>
#include "ddata.h"
#include "messages.h"
#include "queues.h"
#include "channel.h"
#endif

/*----- #define DEBUG -----*/


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3_MSGDATA  D3_MsgData;
D3_INFO     D3_MsgDataCAPIINFO;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckAD  (BYTE *WElem);
static int CheckCAU (BYTE *WElem);
static int CheckCHI (BYTE *WElem);
static int CheckCIF (BYTE *WElem);
static int CheckCLS (BYTE *WElem);
static int CheckDTE (BYTE *WElem);
static int CheckSIN (BYTE *WElem);
static int CheckNSF (BYTE *WElem);
static int CheckDSP (BYTE *WElem);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined (DEBUG)
#include "utils/lower.h"

static char *MSGNAME(int elem) {
    switch (elem) {
    case D3_MSG_UNKNOWN  : return "D3_MSG_UNKNOWN  ";
    case D3_MSG_ALERT    : return "D3_MSG_ALERT    ";
    case D3_MSG_CALL_SENT: return "D3_MSG_CALL_SENT";
    case D3_MSG_SETUP    : return "D3_MSG_SETUP    ";
    case D3_MSG_CONN     : return "D3_MSG_CONN     ";
    case D3_MSG_SETUP_ACK: return "D3_MSG_SETUP_ACK";
    case D3_MSG_CONN_ACK : return "D3_MSG_CONN_ACK ";
    case D3_MSG_DISC     : return "D3_MSG_DISC     ";
    case D3_MSG_REL      : return "D3_MSG_REL      ";
    case D3_MSG_REL_ACK  : return "D3_MSG_REL_ACK  ";
    case D3_MSG_INFO     : return "D3_MSG_INFO     ";
    case D3_MSG_ANZAHL   : return "D3_MSG_ANZAHL   ";
    default:               return "UNKNOWN MESSAGE!?";
    }
}

static char *SCANRESULT(int ret) {
    switch (ret) {
    case D3_MSG_MANDATMISSING:     return "D3_MSG_MANDATMISSING";
    case D3_MSG_MANDATCODING:      return "D3_MSG_MANDATCODING";
    case D3_MSG_ELEMUNKNOWN:       return "D3_MSG_ELEMUNKNOWN";
    case D3_MSG_ELEMCODING:        return "D3_MSG_ELEMCODING";
    case D3_MSG_OK:                return "D3_MSG_OK";
    }
    return ("UNKNOWN SCANRESULT !? ");
}
#endif


/*---------------------------------------------------------------------------*\
 *	Tabelle fÅr D3-Messages
 *
 *	VerknÅpfung von:
 *
 *	- Coding lt. ETS 300102-1
 *	- interner Abbildung (die dann als Index in diese(!) Tabellen gilt)
 *	- notwendiger Elemente (mandantory) (als Bitmaske der W-Elemente)
 *	- verarbeiteter Elemente (als Bitmaske der W-Elemente)
 *
\*---------------------------------------------------------------------------*/

#ifdef TARGET_32BIT
typedef unsigned	    USHORT32;
#else
typedef unsigned long	    USHORT32;
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct _D3MSGINFO {
    BYTE	Coding;
    BYTE	Msg;
    USHORT32    MandantoryElements;
    USHORT32    UsedElements;
} D3MSGINFO;

#define MANDATORY_RESERVED ((USHORT32)1 << 31)
#if (W_ANZAHL >= 31)
# error panic : Elements has to be changed to USHORT64 ???
#endif


/*---------------------------------------------------------------------------*\
 *	Tabelle fÅr D3-W-Elemente (Parameter der Messages)
 *
 *	VerknÅpfung von:
 *
 *	- Coding lt. ETS 300102-1
 *	- interner Abbildung (die dann als Index in die Tabelle WELEMPOS gilt)
 *
\*---------------------------------------------------------------------------*/
typedef struct _WELEMINFO {
    BYTE	Coding;
    BYTE	Msg;
} WELEMINFO;

/*---------------------------------------------------------------------------*\
 *	Tabelle fÅr D3-W-Elemente (Parameter der Messages)
 *
 *	VerknÅpfung von:
 *
 *	- interner Abbildung (als Index)
 *	- Position und Grî·e des dazugehîrigen Speicherraumes
 *	- PrÅffunktion fÅr W-Element
 *
\*---------------------------------------------------------------------------*/
typedef struct _WELEMPOS {
    size_t	Size;
    BYTE	*Pos;
    int 	(*Check)(BYTE *);
} WELEMPOS;

/*---------------------------------------------------------------------------*\
 *In den Msg-Typen vorkommende Elemente, Codierung fÅr Bitmasken
\*---------------------------------------------------------------------------*/
#define __W_ELEM(x)     (1 << (x))
#define __W_CAU         (1 << W_CAU)
#define __W_CHI         (1 << W_CHI)
#define __W_CAD         (1 << W_CAD)
#define __W_DAD         (1 << W_DAD)
#define __W_OAD         (1 << W_OAD)
#define __W_CIF         (1 << W_CIF)
#define __W_DTE         (1 << W_DTE)
#define __W_CLS         (1 << W_CLS)
#define __W_SIN         (1 << W_SIN)
#define __W_NSF         (1 << W_NSF)
#define __W_DSP         (1 << W_DSP)

/*---------------------------------------------------------------------------*\
 *interne Abbildungen der Codesets auf Tabellen
\*---------------------------------------------------------------------------*/
#define CODESET_IGNORE          (-1)
#define CODESET_0		0
#define CODESET_6		1
#define CODESET_7		CODESET_IGNORE

/*---------------------------------------------------------------------------*\
 * Beschreibung der relevanten MsgTypes mit mandant/opt. W-Elementen
\*---------------------------------------------------------------------------*/
static const D3MSGINFO D3MsgInfo[D3_MSG_ANZAHL+1] = {
    { 0, 0, 0, 0 } ,
    { _D3_MSG_ALERT, D3_MSG_ALERT, __W_CLS, __W_CLS | __W_DSP } ,
    { _D3_MSG_CALL_SENT, D3_MSG_CALL_SENT, __W_CHI, __W_CHI | __W_DSP } ,
    { _D3_MSG_SETUP, D3_MSG_SETUP, __W_CHI | __W_SIN, __W_CHI | __W_SIN | __W_DAD | __W_OAD  | __W_NSF  | __W_DSP  } ,
    { _D3_MSG_CONN, D3_MSG_CONN, __W_DTE, __W_DTE | __W_CAD | __W_SIN | __W_CIF | __W_NSF | __W_DSP } ,
    { _D3_MSG_SETUP_ACK, D3_MSG_SETUP_ACK, __W_CHI, __W_CHI | __W_DSP } ,
    { _D3_MSG_CONN_ACK, D3_MSG_CONN_ACK, __W_DTE, __W_DTE | __W_CIF | __W_DSP      } ,
    { _D3_MSG_DISC, D3_MSG_DISC, __W_CAU | __W_DTE, __W_CAU | __W_DTE | __W_CIF  | __W_NSF | __W_DSP   } ,
    { _D3_MSG_REL, D3_MSG_REL, __W_CAU | __W_DTE, __W_CAU | __W_DTE | __W_CAD | __W_CIF | __W_DSP  } ,
    { _D3_MSG_REL_ACK, D3_MSG_REL_ACK, 0, 0	  } ,
    { _D3_MSG_INFO, D3_MSG_INFO, 0, __W_CAU | __W_DAD | __W_CIF  | __W_NSF | __W_DSP } ,
    { 0, 0, 0, 0     }
};

/*---------------------------------------------------------------------------*\
 * Mappen der W-Elemente 1TR6 <--> intern
\*---------------------------------------------------------------------------*/
static const WELEMINFO WElemInfo[2][16] = {
    {	/*----- Codesatz 0 -----*/
	{ _W_CAU, W_CAU 		      } ,
	{ _W_CAD, W_CAD 		      } ,
	{ _W_CHI, W_CHI 		      } ,
        { _W_NSF, W_NSF                       } ,
        { _W_DSP, W_DSP                       } ,
	{ _W_OAD, W_OAD 		      } ,
        { _W_DAD, W_DAD                       } ,
        { _W_DSP, W_DSP                       } ,
        { 0, 0                                }
    },
    {	/*----- Codesatz 6 -----*/
	{ _W_CIF, W_CIF 		      } ,
	{ _W_DTE, W_DTE 		      } ,
	{ _W_SIN, W_SIN 		      } ,
	{ _W_CLS, W_CLS 		      } ,
	{ 0, 0	      }
    }
};


/*---------------------------------------------------------------------------*\
 * Beschreibung der relevanten W-Elemente, Datenraum
\*---------------------------------------------------------------------------*/
static const WELEMPOS WElemPos[W_ANZAHL] = {
    { sizeof(D3_MsgData.CAU), D3_MsgData.CAU, CheckCAU },
    { sizeof(D3_MsgData.CAD), D3_MsgData.CAD, CheckAD  },
    { sizeof(D3_MsgData.CHI), D3_MsgData.CHI, CheckCHI },
    { sizeof(D3_MsgData.NSF), D3_MsgData.NSF, CheckNSF },
    { sizeof(D3_MsgData.DSP), D3_MsgData.DSP, CheckDSP },
    { sizeof(D3_MsgData.OAD), D3_MsgData.OAD, CheckAD  },
    { sizeof(D3_MsgData.DAD), D3_MsgData.DAD, CheckAD  },
    { sizeof(D3_MsgData.CIF), D3_MsgData.CIF, CheckCIF },
    { sizeof(D3_MsgData.DTE), D3_MsgData.DTE, CheckDTE },
    { sizeof(D3_MsgData.SIN), D3_MsgData.SIN, CheckSIN },
    { sizeof(D3_MsgData.CLS), D3_MsgData.CLS, CheckCLS }
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckNSF (BYTE *WElem) {
    switch (W_NSF_FacCode(WElem)) {
    case 0x1d:
    case 0x1e:
    case 0x1f:
	break;
    }
    return 1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckAD (BYTE *WElem)	{
    int i;

    if (W_LEN(WElem) == 1) W_LEN(WElem) = 0;
    if (W_LEN(WElem) == 0) return 0;

    if ( ! (W_AD_Kind(WElem) & 0x80)) return -1;
    for (i = 0; i <= W_LEN(WElem) - 2; i++) {
       if ( W_AD_Info(WElem)[i] & 0x80) return -1;
       if ((W_AD_Info(WElem)[i] & 0x60) == 0) return -1;
    }

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckCAU (BYTE *WElem) {
    NOT_USED(WElem);
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckCHI (BYTE *WElem)	{
#   if defined(T1)
    if (W_LEN(WElem) != 3) return -1;
    if ((W_CHI_Ident(WElem) & 0xf4) != 0xA0) return -1;
    if (WElem[3] != 0xC3) return -1;
    if (WElem[4] == 0) return -1;
#   else
    if (W_LEN(WElem) != 1) return -1;
    if ((W_CHI_Ident(WElem) & 0xf4) != 0x80) return -1;
#   endif
    /* gilt fuer Basisanschluss und Primaermultiplex */
    if ( (W_CHI_Ident(WElem) & 0x03) == 0)
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseNoChannel;
    else
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseBChannel;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckCIF (BYTE *WElem)	{
    int i;
    if (W_LEN(WElem) < 2) return -1;
    if (W_CIF_Kind(WElem) != 1) return -1;
    for (i = 0; i < W_LEN(WElem) - 1; i++) {
	if (W_CIF_Info(WElem)[i] > '9') return -1;
	if (W_CIF_Info(WElem)[i] < '0') return -1;
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckCLS (BYTE *WElem)	{
    if (W_LEN(WElem) != 1) return -1;
    if ( (W_CLS_Status(WElem) != 1) && (W_CLS_Status(WElem) != 2))	{
	/*----- Fehler im Status des gerufenen Telefons ignorieren (K1195) -----*/
	W_LEN(WElem) = 0;
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckDTE (BYTE *WElem)	{
    if (W_LEN(WElem) == 0)
#   if 0
	return ( (D3_MsgData.MessageTyp==D3_MSG_DISC) || (D3_MsgData.MessageTyp==D3_MSG_REL)) ? 0 : (-1);
#   else
	return 0;
#   endif

    if (W_LEN(WElem) < 14) return -1;
    if (W_LEN(WElem) > 17) return -1;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckSIN (BYTE *WElem)	{
    if (W_LEN(WElem) < 2) return -1;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckDSP (BYTE *WElem)       {
    if (W_LEN(WElem) > 40) return -1;
    return 0;
}

/*---------------------------------------------------------------------------*\
 * D3MsgType liefert den Typ der Message bzw. 0 fÅr unbekannte Message
 * der Returnwert kann Åber das Macro D3GetMessage(x) in einen Pointer auf
 * die Datenbasis verwendet werden
\*---------------------------------------------------------------------------*/
static int D3MsgType (BYTE Msg) {
    const D3MSGINFO       *p;
    for ( p = &D3MsgInfo[1]; p->Coding != 0; p++) {
	if (p->Coding == Msg) return p->Msg;
    }
    return 0;
}


/*---------------------------------------------------------------------------*\
 * GetElement
\*---------------------------------------------------------------------------*/
static int GetElement (int Codeset, BYTE Elem) {
    const WELEMINFO *p;
    if ( (Elem & _WSHIFT) == _WSHIFT) {
        return W_SHIFT;
    }

    if (Codeset != CODESET_IGNORE) {
        for (p = &WElemInfo[Codeset][0]; p->Coding != 0; p++) {
            if (p->Coding == Elem) {
                return p->Msg;
            }
        }
    }
    return W_IGNORE;
}


/*---------------------------------------------------------------------------*\
 * fÅllt D3MsgInfo, so da· kein (!) Element vorbelegt ist
\*---------------------------------------------------------------------------*/
static void InitMsgData() {
    memset (&D3_MsgData, 0, sizeof (D3_MsgData));
    memset (&D3_MsgDataCAPIINFO, 0, sizeof (D3_MsgDataCAPIINFO));
    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseNoChannel;
}

/*---------------------------------------------------------------------------*\
 *Untersuchen der W-Elemente einer Message, fÅllen des globalen Datenraumes
\*---------------------------------------------------------------------------*/
static int ScanElements (const BYTE *Msg, int MsgLen) {

    USHORT		MandatoryElems;
    USHORT		RelevantElems;
    int 		Elem;
    int 		CodeSet;
    int 		SingleShift;
    BOOL		WElemError;

#   if (D_MAXCHANNEL > 1)
#   error not yet implemented
#   endif
    if (FV2[0]) { /*--- z.Z. nur Controller 0 ---*/
        MandatoryElems      = 0;
    } else {
        MandatoryElems      = D3MsgInfo[D3_MsgData.MessageTyp].MandantoryElements;
    }

    RelevantElems       = D3MsgInfo[D3_MsgData.MessageTyp].UsedElements;

    CodeSet             = CODESET_0;
    SingleShift 	= CODESET_IGNORE;
    WElemError		= FALSE;

    while (MsgLen > 0) {
	if (SingleShift == CODESET_IGNORE) {
	    Elem = GetElement (CodeSet, Msg[0]);
        } else {
	    Elem = GetElement (SingleShift, Msg[0]);
	    SingleShift = CODESET_IGNORE;
	}

	if (Elem & W_SPECIAL) {
	    if (Elem == W_SHIFT) {
		switch (Msg[0] & 0x0f) {
		case 0x00:
		    CodeSet = CODESET_0;
		    break;
		    case ( 0x08 | 0x00 ):
		    SingleShift = CODESET_0;
		    break;
		case 0x06:
		    CodeSet = CODESET_6;
		    break;
		    case ( 0x08 | 0x06 ):
		    SingleShift = CODESET_6;
		    break;
		case 0x07:
		    CodeSet = CODESET_7;
		    break;
		    case ( 0x08 | 0x07 ):
		    SingleShift = CODESET_7;
		    break;
		}
	    }
	}
	else if (RelevantElems & __W_ELEM(Elem)) {
	    memcpy (WElemPos[Elem].Pos, Msg, WElemPos[Elem].Size);
	    switch ((*WElemPos[Elem].Check)(WElemPos[Elem].Pos)) {
	    case 1:
		/*----- W-Element OK, can be repeated -----*/
		MandatoryElems &= ~__W_ELEM(Elem);
		break;
	    case 0:
		/*----- W-Element OK -----*/
		MandatoryElems &= ~__W_ELEM(Elem);
		RelevantElems &= ~__W_ELEM(Elem);
		break;
	    case -1:
#	    if defined(DEBUG)
	    {
		int i;
		CA_PRINTF ("\nSCAN_ERROR: ");
		for (i = 0; i < Msg[1]; i++)
		    CA_PRINTF ("%02x ", Msg[i]);
	    }
#	    endif
		W_LEN (WElemPos[Elem].Pos) = 0;
		if (MandatoryElems & __W_ELEM(Elem)) {
                    return D3_MSG_MANDATCODING;
		}
		WElemError = TRUE;
		break;
	    }
	}

	if (W_KENNUNG(Msg) & 0x80) {
	    MsgLen--;
	    Msg++;
	}
	else {
	    MsgLen	-= (W_LEN(Msg) + W_HEADERLEN);
	    Msg 	+= (W_LEN(Msg) + W_HEADERLEN);
	}
    }

    if (MandatoryElems) {
        return D3_MSG_MANDATMISSING;
    }
    if (WElemError) {
	/*----- ignore FRAME, for there is an wrong or unknown W-Elem-coding -----*/
        return D3_MSG_ELEMCODING;
    }
    return 0;
}

#if defined(T1)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void SendMessage (char PD, char CR, char CMD) {
    DDATA	    hSlot;
    char	    Msg[4];

    timer_delay (1500);

    Msg[0] = PD;
    Msg[1] = 1;
    Msg[2] = CR;
    Msg[3] = CMD;

    hSlot = DDATA_TxAlloc((BYTE *)Msg, 4);
    if (hSlot) {
	D2_Enqueue32(DL_DATA_REQ, hSlot, 0, ChC_IsDChan0);
    }
}
#endif

/*---------------------------------------------------------------------------*\
 *Untersuchen einer Message, FehlerprÅfung, fÅllen des globalen Datenraumes
\*---------------------------------------------------------------------------*/
int D3_MsgScan (const BYTE *Msg, USHORT MsgLen) {

    /*----- PrÅfen des Protokoll-Discriminator -----*/
#   if defined(T1)
    if (Msg[0] != _D3_PROTOCOLL_N1) {
	if (Msg[0] == 0x40)  {
	    if (Msg[1] != 0x01) return D3_MSG_IGNORE;
	    switch (Msg[3]) {
	    case 0x77:	    /*CLOSE ACK*/
		break;
	    case 0x75:	    /*CLOSE --> send CloseAck */
		SendMessage (0x40,Msg[2],0x77);
		break;
	    default:	    /* send Close */
		SendMessage(0x40,Msg[2],0x75);
		break;
	    }
	}
	return D3_MSG_IGNORE;
    }
#   else
    if (Msg[0] != _D3_PROTOCOLL_N1) return D3_MSG_IGNORE;
#   endif

    InitMsgData();
    D3_MsgData.ProtocollDiscriminator = (int)Msg[0];

    /*----- PrÅfen der LÑnge einer Nachricht -----*/
    if (MsgLen < 4) return D3_MSG_IGNORE;

    /*----- prÅfen der LÑnge der Call Reference -----*/
    if (Msg[1] != 0x01) return D3_MSG_IGNORE;
    D3_MsgData.CallReference = (int)Msg[2];

    /*----- prÅfen des Message Types -----*/
    D3_MsgData.MessageTyp = D3MsgType (Msg[3]);
    if (!D3_MsgData.MessageTyp) return D3_MSG_MSGTYP;
    D3_MsgDataCAPIINFO.MessageTyp = Msg[3];

#if defined (DEBUG)
    {
    int ret = ScanElements (&Msg[4], MsgLen - 4);
    char s[80];
    sprintf (s, "\nD3-Rx[%x]: %s ", D3_MsgData.CallReference, MSGNAME(D3_MsgData.MessageTyp));
    CA_PUTS(s);
    if (ret != D3_MSG_OK) {
	sprintf (s, "-->%s ! ", SCANRESULT(ret));
	CA_PUTS(s);
    }
    return ret;
    }
#else
    return ScanElements (&Msg[4], MsgLen - 4);
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

BYTE D3_CAU_DEFAULT[W_CAU_LEN] = { _W_CAU, 0x02, 0x80, 0x80 | D3_NormalCallClearung};

#if 0
static BYTE _W_UNUSED[] = {
    _W_CALLID,
    _W_NET_FAC,
    _W_KEYPAD,
    _W_SIGNAL,
    _W_INFRATE,
    _W_EndToEndDelay,
    _W_TRANSIT_DELAY,
    _W_PACKETBINPARAMS,
    _W_PACKETWS,
    _W_PACKETSIZE,
    _W_TRANSIT_DELAY,
    _W_TRANSIT_DELAY,
    _W_RAD,
    _W_TNS,
    _W_RESTART_IND,
    0
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BOOL IgnoreWElem (BYTE WElem) {
    int i;
    if (WElem & 0x80) {
	if (WElem == 0xA0 || WElem == 0xA1) return TRUE;
	if ( (WElem & 0xB0) == 0xB0) return TRUE;
	return FALSE;
    }
    for (i = 0; _W_UNUSED[i] != 0; i++) if (_W_UNUSED[i] == WElem) return TRUE;
    return FALSE;
}
#endif
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_ScanInit() {
    CIP_Init();
}
