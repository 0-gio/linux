/*---------------------------------------------------------------------------*\

 * $Id: d3_scan.c 1.42 2006/10/16 17:09:37Z strevisany Exp $

 * $Log: d3_scan.c $
 * Revision 1.42  2006/10/16 17:09:37Z  strevisany
 * Revision 1.41  2006/03/29 13:04:56Z  strevisany
 * - Notify-IE's hoch reichen
 * Revision 1.40  2006/02/16 18:00:22Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.39  2005/03/02 14:14:46Z  MPlein
 * -MP: dss1\d3n_etsi.h nach d3_etsi.h
 * Revision 1.38  2005/03/02 13:50:45Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.37  2005/02/14 13:39:29Z  MPlein
 * -MP: Messagekodierung mit Etsi-Namen
 * Revision 1.36  2005/02/09 14:19:18Z  MPlein
 * -KL/MP: Messages und Info-Elemente nach Etsi benannt
 * Revision 1.35  2004/10/28 11:04:58Z  klinde
 * Fix: UseDChannel war nicht mˆglich
 * Revision 1.34  2004/08/06 10:48:29Z  MPlein
 * -MP: Plattform 64-Bit
 * Revision 1.33  2004/04/27 12:38:23Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.32  2002/11/15 12:17:36Z  mpommerenke
 * - MaPom: Anpassungen f¸r DSL_2AB
 * Revision 1.31  2000/07/10 14:23:03Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.30  2000/05/26 13:59:54Z  HJOrtmann
 * - HJO/KL: SendingComplete Unterst¸tzung
 * Revision 1.29  2000/03/10 13:46:12Z  HJOrtmann
 * - HJO: VN3 entf‰llt in Zukunft
 * Revision 1.28  1999/11/08 09:27:58Z  HJOrtmann
 * - HJO: bei RESTART_IND IEs beachten
 * Revision 1.27  1999/09/10 14:12:00Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.26  1999/08/18 15:01:00Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface ber¸cksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.25  1999/06/11 09:04:28Z  MPommerenke
 * -MaPom: keine releativen include pfade
 * Revision 1.24  1999/06/09 12:02:05  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.23  1999/06/07 16:34:11  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.22  1999/06/04 10:21:08  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.21  1999/02/08 09:16:53  HJOrtmann
 * - HJO: Unterst¸tzung SecondCallingPartyNumber
 * Revision 1.20  1998/10/06 13:54:01  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.19  1998/09/24 11:46:38  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.18  1998/07/20 10:40:16  HJOrtmann
 * - HJO: Redirection IE Unterst¸tzung
 * Revision 1.17  1998/02/12 15:08:31  HJOrtmann
 * - HJO: UserUser auch f¸r Service I und II
 * Revision 1.16  1998/01/16 15:37:27  HJOrtmann
 * - HJO: USHORT32, damit bei 32-bit Compilern keine Warnungen entstehen
 * Revision 1.15  1998/01/16 11:00:37  HJOrtmann
 * - HJO: auch f¸r 16bit Compiler ( 1L << )
 * Revision 1.14  1998/01/09 16:03:16  HJOrtmann
 * - HJO: FACILITY und NOTIFY auf dummy CR richtig behandeln
 *       (Fehler seit Rev 1.12)
 * Revision 1.13  1997/10/01 16:38:02  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.12  1997/07/16 14:36:36  HJOrtmann
 * - HJO: dummy CR ignorieren
 * Revision 1.11  1997/05/06 16:13:46  HJORTMANN
 * - HJO/KL: Hold/Retrieve als Initiator integriert
 * Revision 1.10  1997/05/05 14:42:53  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.9  1997/03/14 14:48:24  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.8  1997/01/31 10:19:09  DFRIEDEL
 * - Diego: D3-Trace nach D2 verlagert, damit USA D3-Trace mîglich wird
 * Revision 1.7  1997/01/30 15:00:09  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.6  1997/01/28 13:13:09  HJORTMANN
 * - HJO: RESTRICTED entfernt; gleiche Protokollbehandlung erwÅnscht
 * Revision 1.5  1996/09/24 11:36:38  HJORTMANN
 * - HJO/JOSH: T1 énderungen
 * Revision 1.4  1996/09/09 15:10:08  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.3  1996/09/09 10:52:53  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.2  1996/08/27 13:37:37  HJORTMANN
 * - HJO: nach der Umstellung c++ --> c : pIE mu· zuerst gesetzt werden
 * Revision 1.1  1996/08/19 17:40:39  HJORTMANN
 * Initial revision
 * Revision 1.14  1996/07/25 22:19:55  DFRIEDEL
 * - Diego: Integration USA
 *          Behandlung der SPID-Messages jetzt in d2_links/d2_multi
 * Revision 1.13  1996/07/23 10:33:16  HJORTMANN
 * - HJO: Syntax (const keyword...)
 * Revision 1.12  1996/07/19 14:22:01  HJORTMANN
 * - HJO: User Signalling Bearer Service: UserUser mit CHI D-Kanal, dann
 *        CHI als Antwort nicht mandatory
 * Revision 1.11  1996/07/18 15:22:10  HJORTMANN
 * - HJO: INFO_REQ/IND auf Controller mit Dummy CR
 * Revision 1.10  1996/07/15 13:37:41  HJORTMANN
 * - HJO: Anzeige CHI als INFO_IND
 * Revision 1.9  1996/07/03 13:43:07  HJORTMANN
 * - HJO/Diego: CHI abhÑngig vom D3_State mandatory im Scanner prÅfen
 * Revision 1.8  1996/06/17 17:39:24  HJORTMANN
 * - HJO/MP: D2 Abnahme gemÑ· CTS2
 *           V.42 bis Vorarbeiten
 * Revision 1.7  1996/06/11 09:09:52  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.6  1996/05/29 16:13:38  HJORTMANN
 * - HJO: 5ESS: Acknowledge USID-TID richtig codieren
 * Revision 1.5  1996/05/03 12:45:26  HJORTMANN
 * -HJO: Calling/Connected Party Number mu· fÅr die Anwendung bei Bedarf
 *       erweitert werden (CAPI 2.0)
 * Revision 1.4  1996/04/19 12:16:08  HJORTMANN
 * -HJO: Trace fÅr D3 eingebaut
 * Revision 1.3  1996/03/13 16:10:40  Diego
 * - Diego: min jetzt in basetype.h
 * Revision 1.2  1996/03/13 15:02:13  Diego
 * - Diego: min als Makro aufgenommen
 * Revision 1.1  1996/03/08 16:22:32  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

/*--- #include <memory.h> ---*/

#include "basetype.h"
#include "d3data.h"
#include "d3_send.h"
#include "d3_scan.h"
#include "d3_cause.h"
#include "cip.h"

#include "d3data.h"
#include "d3_data.h"
#include "d3_cr.h"
#include "d3_etsi.h"

D3_MSGDATA      D3_MsgData;
D3_INFO         D3_MsgDataCAPIINFO;

static int  NOCHECK		(BYTE *WElem) { NOT_USED(WElem); return 0; }
static int  CheckDAD		(BYTE *WElem);
static int  CheckOAD		(BYTE *WElem);
static int  CheckADSub		(BYTE *WElem);
static int  CheckCAU		(BYTE *WElem);
static int  CheckCHI		(BYTE *WElem);
static int  CheckBC		(BYTE *WElem);
#define     CheckCOMPLETE	NOCHECK
#define     CheckLLC		NOCHECK
#define     CheckHLC		NOCHECK
#define     CheckREDIRECTING	NOCHECK
#define     CheckREDIRECTION	NOCHECK
#define     CheckRESTART_IND	NOCHECK
#define	    CheckDPLAY		NOCHECK
static BOOL IgnoreWElem (BYTE WElem);



#ifndef NDEBUG
/*----- #define DEBUG -----*/
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef DEBUG
#include "lower.h"

static char *MSGNAME(int elem) {
    switch (elem) {
    case D3_MSG_ALERT		     : return "D3_MSG_ALERT ";
    case D3_MSG_CALL_SENT	     : return "D3_MSG_CALL_SENT ";
    case D3_MSG_CONN		     : return "D3_MSG_CONN ";
    case D3_MSG_CONN_ACK	     : return "D3_MSG_CONN_ACK ";
    case D3_MSG_DISC		     : return "D3_MSG_DISC ";
    case D3_MSG_REL		     : return "D3_MSG_REL ";
    case D3_MSG_REL_ACK 	     : return "D3_MSG_REL_ACK ";
    case D3_MSG_SETUP		     : return "D3_MSG_SETUP ";
    case D3_MSG_SETUP_ACK	     : return "D3_MSG_SETUP_ACK ";
    case D3_MSG_INFO		     : return "D3_MSG_INFO ";
    case D3_MSG_FAC		     : return "D3_MSG_FAC ";
    case D3_MSG_RESTART 	     : return "D3_MSG_RESTART ";
    case D3_MSG_RESTART_ACK	     : return "D3_MSG_RESTART_ACK ";
    case D3_MSG_HOLD                 : return "D3_MSG_HOLD ";
    case D3_MSG_HOLD_ACK             : return "D3_MSG_HOLD_ACK ";
    case D3_MSG_HOLD_REJECT          : return "D3_MSG_HOLD_REJECT ";
    case D3_MSG_RETRIEVE             : return "D3_MSG_RETRIEVE ";
    case D3_MSG_RETRIEVE_ACK         : return "D3_MSG_RETRIEVE_ACK ";
    case D3_MSG_RETRIEVE_REJECT      : return "D3_MSG_RETRIEVE_REJECT ";
    case D3_MSG_SUSPEND              : return "D3_MSG_SUSPEND ";
    case D3_MSG_SUSPEND_ACK          : return "D3_MSG_SUSPEND_ACK ";
    case D3_MSG_SUSPEND_REJECT       : return "D3_MSG_SUSPEND_REJECT ";
    case D3_MSG_RESUME               : return "D3_MSG_RESUME ";
    case D3_MSG_RESUME_ACK           : return "D3_MSG_RESUME_ACK ";
    case D3_MSG_RESUME_REJECT        : return "D3_MSG_RESUME_REJECT ";
    }
    return ("UNKNOWN MESSAGE !?");
}

static char *SCANRESULT(int ret) {
    switch (ret) {
    case     D3_MSG_MANDATMISSING:     return "D3_MSG_MANDATMISSING";
    case     D3_MSG_MANDATCODING:      return "D3_MSG_MANDATCODING";
    case     D3_MSG_ELEMUNKNOWN:       return "D3_MSG_ELEMUNKNOWN";
    case     D3_MSG_ELEMCODING:        return "D3_MSG_ELEMCODING";
    case     D3_MSG_OK: 	       return "D3_MSG_OK";
    }
    return ("UNKNOWN SCANRESULT !? ");
}

#endif	    /*----- DEBUG -----*/


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckFAC(BYTE *WElem) {
    BYTE    *dest;
    USHORT  len;

    len = W_LEN(WElem) + 2;

    if (len  > sizeof(D3_MsgData.FAC) ) return 1;

    if ((len + D3_MsgDataCAPIINFO.FacilityDataArray[0]) >= sizeof(D3_MsgDataCAPIINFO.FacilityDataArray))
        return 1;

    dest = D3_MsgDataCAPIINFO.FacilityDataArray + D3_MsgDataCAPIINFO.FacilityDataArray[0] + 1;
    memcpy (dest, D3_MsgData.FAC, len);
    D3_MsgDataCAPIINFO.FacilityDataArray[0] =
	(BYTE)(D3_MsgDataCAPIINFO.FacilityDataArray[0] + len);

    return 1;
}

static int CheckDATE(BYTE *WElem) {
    if ((W_LEN(WElem) < 5) ) return -1;
    return 0;
}
static int CheckNOTIFY(BYTE *WElem) {
    if ((W_LEN(WElem) < 1) ) return -1;
    return 0;
}
static int CheckSTATUS(BYTE *WElem) {
    if (W_LEN(WElem) != 1) return -1;
    return 0;
}
static int CheckPRO(BYTE *WElem) {
    if (W_LEN(WElem) < 2) return -1;
    return 0;
}
static int CheckUU(BYTE *WElem __attribute__((unused))) {
    /*--- if (W_LEN(WElem) > 255) return -1; ---*/
    return 0;
}
static int CheckKEYPAD(BYTE *WElem) {
    if (W_LEN(WElem) > 34) return -1;
    return 0;
}
static int CheckCALLID(BYTE *WElem) {
    if (W_LEN(WElem) > 10) return -1;
    return 0;
}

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

#if defined(TARGET_32BIT) || defined (C_PLATFORM_64)
typedef unsigned	    USHORT32;
#else
typedef unsigned long   USHORT32;
#endif

struct D3MSGINFO {
    BYTE	Coding;
    BYTE	Msg;
    USHORT32  MandantoryElements;
    USHORT32  UsedElements;
};

#define 	MANDATORY_RESERVED ((USHORT32)1 << 31)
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
struct WELEMINFO {
    BYTE	Coding;
    BYTE	Msg;
};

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
struct WELEMPOS {
    size_t	Size;
    BYTE	*Pos;
    int 	(*Check)(BYTE *);
    size_t	SizeC;
    BYTE	*PosC;
};

/*---------------------------------------------------------------------------*\
 *In den Msg-Typen vorkommende Elemente, Codierung fÅr Bitmasken
\*---------------------------------------------------------------------------*/
#define __W_ELEM(x)		( ((USHORT32)1) << (x) )
#define __W_CAU 		( ((USHORT32)1) << W_CAU )
#define __W_CHI 		( ((USHORT32)1) << W_CHI )
#define __W_STATUS		( ((USHORT32)1) << W_STATUS )
#define __W_DAD 		( ((USHORT32)1) << W_DAD )
#define __W_OAD 		( ((USHORT32)1) << W_OAD )
#define __W_DADSub		( ((USHORT32)1) << W_DADSub )
#define __W_OADSub		( ((USHORT32)1) << W_OADSub )
#define __W_PRO 		( ((USHORT32)1) << W_PRO)
#define __W_BC			( ((USHORT32)1) << W_BC)
#define __W_LLC 		( ((USHORT32)1) << W_LLC)
#define __W_HLC 		( ((USHORT32)1) << W_HLC)
#define __W_COMPLETE		( ((USHORT32)1) << W_COMPLETE)
#define __W_NOTIFY		( ((USHORT32)1) << W_NOTIFY )
#define __W_DATE		( ((USHORT32)1) << W_DATE )
#define __W_FAC 		( ((USHORT32)1) << W_FAC )
#define __W_CNI 		( ((USHORT32)1) << W_CNI )
#define __W_CNISub		( ((USHORT32)1) << W_CNISub )
#define __W_DPLAY		( ((USHORT32)1) << W_DPLAY)
#define __W_UU			( ((USHORT32)1) << W_UU)
#define __W_KEYPAD              ( ((USHORT32)1) << W_KEYPAD)
#define __W_CALLID              ( ((USHORT32)1) << W_CALLID)
#define __W_REDIRECTING         ( ((USHORT32)1) << W_REDIRECTING)
#define __W_REDIRECTION         ( ((USHORT32)1) << W_REDIRECTION)
#define __W_RESTART_IND         ( ((USHORT32)1) << W_RESTART_IND)


/*---------------------------------------------------------------------------*\
 *interne Abbildungen der Codesets auf Tabellen
\*---------------------------------------------------------------------------*/
#define CODESET_IGNORE	(-1)
#define CODESET_UNKNOWN (-2)
static int CODESET[8] =
{
    0, CODESET_UNKNOWN, CODESET_UNKNOWN, CODESET_UNKNOWN,
    CODESET_UNKNOWN, CODESET_UNKNOWN, CODESET_UNKNOWN, CODESET_UNKNOWN
};

/*---------------------------------------------------------------------------*\
 * Beschreibung der relevanten MsgTypes mit mandant/opt. W-Elementen
\*---------------------------------------------------------------------------*/
static struct D3MSGINFO D3MsgInfo[D3_MSG_ANZAHL+1] =	 {
    { 0, 0, 0, 0 },
    { MT_ALERTING, D3_MSG_ALERT, 0, __W_CHI | __W_PRO | __W_FAC | __W_NOTIFY | __W_DPLAY | __W_UU | __W_REDIRECTION },
    { MT_CALL_PROCEEDING, D3_MSG_CALL_SENT, 0 , __W_CHI | __W_PRO | __W_FAC | __W_NOTIFY | __W_DPLAY | __W_REDIRECTION },
    { MT_CONNECT, D3_MSG_CONN, 0, __W_LLC | __W_PRO | __W_DATE | __W_CNI | __W_CNISub | __W_FAC | __W_DPLAY| __W_UU | __W_REDIRECTION },
    { MT_CONNECT_ACKNOWLEDGE, D3_MSG_CONN_ACK, 0, __W_CHI | __W_PRO | __W_FAC | __W_DPLAY },
    { MT_DISCONNECT, D3_MSG_DISC, __W_CAU, __W_CAU | __W_PRO | __W_FAC | __W_DPLAY | __W_UU },
    { MT_RELEASE, D3_MSG_REL, 0, __W_CAU | __W_FAC | __W_DPLAY | __W_UU },
    { MT_RELEASE_COMPLETE, D3_MSG_REL_ACK, 0, __W_CAU | __W_FAC | __W_DPLAY },
    { MT_SETUP, D3_MSG_SETUP, __W_BC | __W_CHI, __W_BC | __W_CHI | __W_PRO | __W_DAD | __W_DADSub | __W_OAD | __W_OADSub | __W_LLC | __W_HLC | __W_COMPLETE | __W_FAC | __W_DPLAY | __W_KEYPAD | __W_UU | __W_REDIRECTING },
    { MT_SETUP_ACKNOWLEDGE, D3_MSG_SETUP_ACK, 0, __W_CHI | __W_PRO | __W_FAC | __W_NOTIFY | __W_DPLAY },
    { MT_INFORMATION, D3_MSG_INFO, 0, __W_CAU | __W_DAD | __W_COMPLETE | __W_FAC | __W_NOTIFY | __W_DPLAY | __W_KEYPAD | __W_REDIRECTION },
    { MT_STATUS_ENQUIRY, D3_MSG_STATUS_ENQ, 0, __W_DPLAY },
    { MT_STATUS, D3_MSG_STATUS, __W_CAU | __W_STATUS, __W_CAU | __W_STATUS | __W_DPLAY },
    { MT_PROGRESS, D3_MSG_PROGRESS, __W_PRO, __W_CAU | __W_PRO | __W_FAC | __W_DPLAY | __W_UU },
    { MT_NOTIFY, D3_MSG_NOTIFY, __W_NOTIFY, __W_NOTIFY | __W_DPLAY },
    { MT_FACILITY, D3_MSG_FAC, __W_FAC, __W_FAC | __W_DAD | __W_DADSub | __W_DPLAY },
    { MT_USER_INFORMATION, D3_MSG_USER_USER, __W_UU, __W_UU },
    { MT_RESTART, D3_MSG_RESTART, __W_RESTART_IND, __W_RESTART_IND | __W_CHI} ,
    { MT_RESTART_ACKNOWLEDGE, D3_MSG_RESTART_ACK, 0, 0 } ,
    { MT_HOLD, D3_MSG_HOLD, 0, __W_DPLAY } ,
    { MT_HOLD_ACKNOWLEDGE, D3_MSG_HOLD_ACK, 0, __W_DPLAY } ,
    { MT_HOLD_REJECT, D3_MSG_HOLD_REJECT, __W_CAU, __W_CAU | __W_DPLAY } ,
    { MT_RETRIEVE, D3_MSG_RETRIEVE, 0, __W_CHI | __W_DPLAY } ,
    { MT_RETRIEVE_ACKNOWLEDGE, D3_MSG_RETRIEVE_ACK, 0, __W_CHI | __W_DPLAY } ,
    { MT_RETRIEVE_REJECT, D3_MSG_RETRIEVE_REJECT, __W_CAU, __W_CAU | __W_DPLAY } ,
    { MT_SUSPEND, D3_MSG_SUSPEND, 0, __W_CALLID } ,
    { MT_SUSPEND_ACKNOWLEDGE, D3_MSG_SUSPEND_ACK, 0, __W_DPLAY } ,
    { MT_SUSPEND_REJECT, D3_MSG_SUSPEND_REJECT, __W_CAU, __W_CAU | __W_DPLAY } ,
    { MT_RESUME, D3_MSG_RESUME, 0, __W_CALLID } ,
    { MT_RESUME_ACKNOWLEDGE, D3_MSG_RESUME_ACK, __W_CHI, __W_CHI | __W_DPLAY } ,
    { MT_RESUME_REJECT, D3_MSG_RESUME_REJECT, __W_CAU, __W_CAU | __W_DPLAY } ,
    { 0, 0, 0, 0 }
};


/*---------------------------------------------------------------------------*\
 * Mappen der W-Elemente ETS <--> intern
\*---------------------------------------------------------------------------*/
static const struct WELEMINFO WElemInfo[1][W_ANZAHL+1] = {
    {
	{ IET_CAUSE, W_CAU },
	{ IET_CHANNEL_IDENTIFICATION, W_CHI },
	{ IET_CALL_STATE, W_STATUS },
	{ IET_CALLED_PARTY_NUMBER, W_DAD },
	{ IET_CALLING_PARTY_NUMBER, W_OAD },
	{ IET_CALLED_PARTY_SUBADDRESS,W_DADSub },
	{ IET_CALLING_PARTY_SUBADDRESS,W_OADSub },
	{ IET_PROGRESS_INDICATOR, W_PRO },
	{ IET_BEARER_CAPABILITY,  W_BC },
	{ IET_LOW_LAYER_COMPATIBILITY, W_LLC },
	{ IET_HIGH_LAYER_COMPATIBILITY, W_HLC },
	{ IET_SENDING_COMPLETE, W_COMPLETE },
	{ IET_NOTIFICATION_INDICATOR, W_NOTIFY },
	{ IET_DATE_TIME, W_DATE },
	{ IET_FACILITY, W_FAC },
	{ IET_CONNECTED_NUMBER, W_CNI },
	{ IET_CONNECTED_SUBADDRESS, W_CNISub },
	{ IET_DISPLAY, W_DPLAY },
	{ IET_USER_USER, W_UU },
	{ IET_KEYPAD_FACILITY, W_KEYPAD },
        { IET_CALL_IDENTITY, W_CALLID },
        { IET_REDIRECTING_NUMBER, W_REDIRECTING },
        { IET_REDIRECTION_NUMBER, W_REDIRECTION },
        { IET_RESTART_INDICATOR, W_RESTART_IND },
	{ 0, 0 }
    }
};


/*---------------------------------------------------------------------------*\
 * Beschreibung der relevanten W-Elemente, Datenraum
\*---------------------------------------------------------------------------*/
static const struct WELEMPOS WElemPos[W_ANZAHL] = {
    {  sizeof(D3_MsgData.CAU), D3_MsgData.CAU, CheckCAU , sizeof(D3_MsgDataCAPIINFO.Cause), D3_MsgDataCAPIINFO.Cause },
    {  sizeof(D3_MsgData.CHI), D3_MsgData.CHI, CheckCHI , sizeof(D3_MsgDataCAPIINFO.ChannelInformation), D3_MsgDataCAPIINFO.ChannelInformation },
    {  sizeof(D3_MsgData.STATUS), D3_MsgData.STATUS, CheckSTATUS , 0, 0 },
    {  sizeof(D3_MsgData.DAD), D3_MsgData.DAD, CheckDAD , sizeof(D3_MsgDataCAPIINFO.CalledPartyNumber), D3_MsgDataCAPIINFO.CalledPartyNumber },
    {  sizeof(D3_MsgData.OAD), D3_MsgData.OAD, CheckOAD , sizeof(D3_MsgDataCAPIINFO.SecondCallingPartyNumber), D3_MsgDataCAPIINFO.SecondCallingPartyNumber },
    {  sizeof(D3_MsgData.DADSub), D3_MsgData.DADSub, CheckADSub , sizeof(D3_MsgDataCAPIINFO.CalledPartySubaddress), D3_MsgDataCAPIINFO.CalledPartySubaddress },
    {  sizeof(D3_MsgData.OADSub), D3_MsgData.OADSub, CheckADSub , sizeof(D3_MsgDataCAPIINFO.CallingPartySubaddress), D3_MsgDataCAPIINFO.CallingPartySubaddress },
    {  sizeof(D3_MsgData.PRO), D3_MsgData.PRO, CheckPRO , sizeof(D3_MsgDataCAPIINFO.Progress), D3_MsgDataCAPIINFO.Progress },
    {  sizeof(D3_MsgData.BC), D3_MsgData.BC, CheckBC , sizeof(D3_MsgDataCAPIINFO.BC), D3_MsgDataCAPIINFO.BC },
    {  sizeof(D3_MsgData.LLC), D3_MsgData.LLC, CheckLLC , sizeof(D3_MsgDataCAPIINFO.LLC), D3_MsgDataCAPIINFO.LLC },
    {  sizeof(D3_MsgData.HLC), D3_MsgData.HLC, CheckHLC , sizeof(D3_MsgDataCAPIINFO.HLC), D3_MsgDataCAPIINFO.HLC },
    {  sizeof(D3_MsgData.COMPLETE), D3_MsgData.COMPLETE,CheckCOMPLETE, sizeof(D3_MsgDataCAPIINFO.SendingComplete), D3_MsgDataCAPIINFO.SendingComplete },
    {  sizeof(D3_MsgData.NOTIFY), D3_MsgData.NOTIFY, CheckNOTIFY , sizeof(D3_MsgDataCAPIINFO.Notify), D3_MsgDataCAPIINFO.Notify},
    {  sizeof(D3_MsgData.DATE), D3_MsgData.DATE, CheckDATE , sizeof(D3_MsgDataCAPIINFO.Date), D3_MsgDataCAPIINFO.Date },
    {  sizeof(D3_MsgData.FAC), D3_MsgData.FAC, CheckFAC , 0, 0 },   /*----- wird von Hand kopiert -----*/
    {  sizeof(D3_MsgData.CNI), D3_MsgData.CNI, CheckOAD , sizeof(D3_MsgDataCAPIINFO.ConnectedPartyNumber), D3_MsgDataCAPIINFO.ConnectedPartyNumber },
    {  sizeof(D3_MsgData.CNISub), D3_MsgData.CNISub, CheckADSub , sizeof(D3_MsgDataCAPIINFO.ConnectedPartySubaddress), D3_MsgDataCAPIINFO.ConnectedPartySubaddress },
    {  sizeof(D3_MsgData.DPLAY), D3_MsgData.DPLAY, CheckDPLAY , sizeof(D3_MsgDataCAPIINFO.Display), D3_MsgDataCAPIINFO.Display },
    {  sizeof(D3_MsgData.UU), D3_MsgData.UU, CheckUU , sizeof(D3_MsgDataCAPIINFO.UserUserData), D3_MsgDataCAPIINFO.UserUserData },
    {  sizeof(D3_MsgData.KEYPAD), D3_MsgData.KEYPAD, CheckKEYPAD , sizeof(D3_MsgDataCAPIINFO.KeypadFacility), D3_MsgDataCAPIINFO.KeypadFacility },
    {  sizeof(D3_MsgData.CALLID), D3_MsgData.CALLID, CheckCALLID , 0, 0},
    {  sizeof(D3_MsgData.REDIRECTING), D3_MsgData.REDIRECTING, CheckREDIRECTING , sizeof(D3_MsgDataCAPIINFO.Redirecting), D3_MsgDataCAPIINFO.Redirecting },
    {  sizeof(D3_MsgData.REDIRECTION), D3_MsgData.REDIRECTION, CheckREDIRECTION , sizeof(D3_MsgDataCAPIINFO.Redirection), D3_MsgDataCAPIINFO.Redirection },
    {  sizeof(D3_MsgData.RESTART_IND), D3_MsgData.RESTART_IND, CheckRESTART_IND , 0, 0 }
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void moveleft (BYTE *src, BYTE *dest, int len) {
    while (len--) *dest++ = *src++;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int SkiptoNextParameter (BYTE *b, int len) {
    int i;
    ++b;
    for (i = 1; i <= len; i++) {
	if (b[i-1] & 0x80) {
	    moveleft (b+i, b, len - i);
	    return len - i;
	}
    }
    return -1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckDAD (BYTE *WElem) {
    int i;
    int Len;

    if (W_LEN(WElem) < 1) return -1;

    /*----- check for following extendet octets -----*/
    if ( ! (W_DAD_Kind(WElem) & 0x80)) {
	W_DAD_Kind(WElem) |= 0x80;
	Len = SkiptoNextParameter (&W_DAD_Kind(WElem), W_LEN(WElem) - 1);
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) (Len + 1);
    }

    for (i = 0; i < W_LEN(WElem)-2; i++) {
        if ( W_DAD_Info(WElem)[i] & 0x80) return -1;
        if ((W_DAD_Info(WElem)[i] & 0x60) == 0) return -1;
    }

    WElem[2+W_LEN(WElem)] = '\0';

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckOAD (BYTE *WElem) {
    int i;
    int Len;

    if (W_LEN(WElem) < 1) return -1;

    if ( W_OAD_Kind(WElem) & 0x80) {
	/*----- insert octet 3a -----*/
	W_OAD_Kind(WElem) &= ~0x80;
	for (i = W_LEN(WElem)-1; i > 0; i--) WElem[3+i] = WElem[2+i];
	W_OAD_Pres(WElem) = 0x80;
	/*----- adjust frame len -----*/
	++W_LEN(WElem);
    }

    /*----- check for following extendet octets -----*/
    if ( ! (W_OAD_Pres(WElem) & 0x80)) {
	W_OAD_Pres(WElem) |= 0x80;
	Len = SkiptoNextParameter (&W_OAD_Pres(WElem), W_LEN(WElem) - 2);
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) (Len + 2);
    }

    if (W_LEN(WElem) < 2) return -1;

    for (i = 0; i < W_LEN(WElem)-2; i++) {
        if ( W_OAD_Info(WElem)[i] & 0x80) return -1;
        if ((W_OAD_Info(WElem)[i] & 0x60) == 0) return -1;
    }

    WElem[2+W_LEN(WElem)] = '\0';

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckADSub (BYTE *WElem)	   {
    int Len;

    /*----- check for following extendet octets -----*/
    if ( ! (W_ADSub_Kind(WElem) & 0x80)) {
	W_ADSub_Kind(WElem) |= 0x80;
	Len = SkiptoNextParameter (&W_ADSub_Kind(WElem), W_LEN(WElem) - 1);
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) (Len + 1);
    }

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckCAU (BYTE *WElem)	{
    int Len;

    if (W_LEN(WElem) < 2) return -1;

    if (W_CAU_Coding(WElem) & 0x80) {
	/*----- insert octet 3a -----*/
	W_CAU_Coding(WElem) &= ~0x80;
	W_CAU_Cause(WElem) = W_CAU_Recomm(WElem);
	W_CAU_Recomm(WElem) = 0x80;
	W_LEN(WElem)++;
    }

    /*----- check for following extendet octets -----*/
    if ( ! (W_CAU_Recomm(WElem) & 0x80)) {
	W_CAU_Recomm(WElem) |= 0x80;
	Len = SkiptoNextParameter (&W_CAU_Recomm(WElem), W_LEN(WElem) - 2);
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) (Len + 2);
    }
    /*----- check for following extendet octets -----*/
    if ( ! (W_CAU_Cause(WElem) & 0x80)) {
	W_CAU_Cause(WElem) |= 0x80;
	Len = SkiptoNextParameter (&W_CAU_Cause(WElem), W_LEN(WElem) - 3);
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) (Len + 3);
    }

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckCHI (BYTE *WElem)	{
    int Len;

#   if defined(T1)
    if (W_LEN(WElem) != 3) return -1;
    if ((W_CHI_Ident(WElem) & 0xf0) != 0xA0) return -1;
    if ((WElem[3] != 0x83)) return -1;
    if ( ! (WElem[4] & 0x80)) return -1;
    if (WElem[4] == 0x80) return -1;
    if (WElem[4] == 0x90) return -1;

    if (W_CHI_Ident(WElem) & 0x04) {
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseDChannel;
        W_CHI_Ident(WElem) &= 0xfc; /* 'Info channel selection' Bits loeschen */
    }
    else if ( (W_CHI_Ident(WElem) & 0x03) == 0)
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseNoChannel;
    else
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseBChannel;
    return 0;
#   endif   /*----- defined(T1) -----*/

    if (W_LEN(WElem) == 0) return -1;

    /*----- check for following extendet octets -----*/
    if ( ! (W_CHI_Ident(WElem) & 0x80)) {
	    W_CHI_Ident(WElem) |= 0x80;
	    Len = SkiptoNextParameter (&W_CHI_Ident(WElem), W_LEN(WElem));
	    if (Len == -1) return -1;
	    W_LEN(WElem) = (BYTE) Len;
    }

    if ((W_CHI_Ident(WElem) & 0xf0) != 0x80) return -1;

    if (W_CHI_Ident(WElem) & 0x04) {
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseDChannel;
        W_CHI_Ident(WElem) &= 0xfc; /* 'Info channel selection' Bits loeschen */
    }
    else if ( (W_CHI_Ident(WElem) & 0x03) == 0)
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseNoChannel;
    else
	    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseBChannel;

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static int CheckBC(BYTE *WElem) {
    int Len;

    if (W_LEN(WElem) < 2) return -1;

    /*----- check for following extendet octets -----*/
    if ( ! (WElem[2] & 0x80)) {
	WElem[2] |= 0x80;
	Len = SkiptoNextParameter (&WElem[2], W_LEN(WElem));
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) Len;
    }

    /*----- check for following extendet octets -----*/
    if ( ! (WElem[3] & 0x80)) {
	WElem[3] |= 0x80;
	Len = SkiptoNextParameter (&WElem[3], W_LEN(WElem) - 1);
	if (Len == -1) return -1;
	W_LEN(WElem) = (BYTE) (Len + 1);
    }

    return 0;
}

/*---------------------------------------------------------------------------*\
 * D3MsgType liefert den Typ der Message bzw. 0 fÅr unbekannte Message
 * der Returnwert kann Åber das Macro D3GetMessage(x) in einen Pointer auf
 * die Datenbasis verwendet werden
\*---------------------------------------------------------------------------*/
static int D3MsgType (BYTE Msg) {
    const struct D3MSGINFO	 *p;
    for ( p = &D3MsgInfo[1]; p->Coding != 0; p++) {
	if (p->Coding == Msg) return p->Msg;
    }
    return 0;
}


/*---------------------------------------------------------------------------*\
 * GetElement
\*---------------------------------------------------------------------------*/
static int GetElement (int Codeset, BYTE Elem) {
    const struct WELEMINFO	*p;

    if ( (Elem & IET_SHIFT) == IET_SHIFT)
	return (Elem & IET_CAUSE) ? W_SINGLESHIFT : W_SHIFT;

    if (Codeset == CODESET_UNKNOWN)
	return W_IGNORE_COMPLETE;

    for (p = &WElemInfo[Codeset][0]; p->Coding != 0; p++)
	if (p->Coding == Elem) return p->Msg;

    return W_IGNORE;
}


/*---------------------------------------------------------------------------*\
 * fÅllt D3MsgInfo, so da· kein (!) Element vorbelegt ist
\*---------------------------------------------------------------------------*/
static void InitMsgData(void) {
    memset (&D3_MsgData, 0, sizeof (D3_MsgData));
    memset (&D3_MsgDataCAPIINFO, 0, sizeof (D3_MsgDataCAPIINFO));
    D3_MsgDataCAPIINFO.ChannelUsage = cu_UseNoChannel;

}

/*---------------------------------------------------------------------------*\
 *Untersuchen der W-Elemente einer Message, fÅllen des globalen Datenraumes
\*---------------------------------------------------------------------------*/
static int ScanElements (const BYTE *Msg, int MsgLen, PLCI plci) {

    USHORT32	MandatoryElems;
    USHORT32	RelevantElems;
    int 	Elem;
    int 	CodeSet;
    int 	SingleShift;
    BOOL	WElemMandatoryError;
    BOOL	WElemError;
    BOOL	WElemUnknown;

    MandatoryElems = D3MsgInfo[D3_MsgData.MessageTyp].MandantoryElements;
    if (*PROTOCOL[D3_Interface] == DSS1Protocol) {
		/*----- CHI mandatory ? -----*/
		switch (D3_MsgData.MessageTyp) {
		case D3_MSG_ALERT:
		case D3_MSG_CALL_SENT:
		case D3_MSG_CONN:
		case D3_MSG_SETUP_ACK:
			if (plci != NO_PLCI) {
				assert ((unsigned)plci < D3_MAXX_PLCI);
				D3_SetTransAction(plci);
				if (D3_State == 1 && !D3_DChannelOnly) {
					MandatoryElems |= __W_CHI;
				}
			}
		}
    }
    RelevantElems = D3MsgInfo[D3_MsgData.MessageTyp].UsedElements;
    CodeSet = CODESET[0];
    SingleShift = CODESET_IGNORE;
    WElemMandatoryError = FALSE;
    WElemError = FALSE;
    WElemUnknown = FALSE;

    while (MsgLen > 0) {

		if (SingleShift == CODESET_IGNORE) {
			Elem = GetElement (CodeSet, Msg[0]);
		}
		else {
			Elem = GetElement (SingleShift, Msg[0]);
			SingleShift = CODESET_IGNORE;
		}

		if (Elem & W_SPECIAL) {
			switch (Elem) {
			case W_SHIFT:
			CodeSet = CODESET[Msg[0] & 0x07];
			break;
			case W_SINGLESHIFT:
			SingleShift = CODESET[Msg[0] & 0x07];
			break;
			case W_IGNORE_COMPLETE:
			break;
			case W_IGNORE:
			/*----- unknown W-Element -----*/
			if ( (W_KENNUNG(Msg) & 0xF0) == 0) {
				/*----- comprehension required, so -----*/
				/*----- be shure to return mantatory missing -----*/
				MandatoryElems |= MANDATORY_RESERVED;
			}
			else {
				if (!IgnoreWElem (Msg[0]) ) WElemUnknown = TRUE;
			}
			break;
			}
		} else if (RelevantElems & __W_ELEM(Elem)) {
			size_t size;
			const struct WELEMPOS *pIE;
			pIE = &WElemPos[Elem];
			size = min(pIE->Size, (unsigned)MsgLen);
			memcpy( pIE->Pos, Msg, size);
			if (pIE->PosC) {
				if (Elem == W_COMPLETE) {
					pIE->PosC[0] = TRUE;
				} else {
					size = min(pIE->SizeC, (unsigned)(MsgLen-1));
					memcpy( pIE->PosC, Msg+1, size);
				}
			}
			switch ((*pIE->Check)(pIE->Pos)) {
				case 0: /*----- everything ok -----*/
					MandatoryElems &= ~__W_ELEM(Elem);
					RelevantElems &= ~__W_ELEM(Elem);
					if (W_LEN(pIE->Pos) == 0) break;
					/*----- Spezialbehandlungen: -----*/
					if (Elem == W_OAD || Elem == W_CNI) {
						/*----- normierte CAPI 2.0 Adresse -----*/
						assert (pIE->PosC != 0);
						size = min(pIE->SizeC, (unsigned)(1+W_LEN(pIE->Pos)));
						memcpy (pIE->PosC, pIE->Pos + 1, size);
						if (Elem == W_CNI) break;
						/*--- CalledPartyNumber(2) Behandlung ---*/
						assert (Elem == W_OAD);
						assert (pIE->PosC == D3_MsgDataCAPIINFO.SecondCallingPartyNumber);
						/*----- Daten wurden in CPN2 gespeichert. Wenn dies -----*/
						/*----- die erste CPN war, umkopieren -----*/
						if (D3_MsgDataCAPIINFO.CallingPartyNumber[0] == 0) {
							/*--- von CPN2 nach CPN kopieren ---*/
							size = min ( (int)sizeof(D3_MsgDataCAPIINFO.CallingPartyNumber),
								D3_MsgDataCAPIINFO.SecondCallingPartyNumber[0]+1);
							memcpy (D3_MsgDataCAPIINFO.CallingPartyNumber,
							   D3_MsgDataCAPIINFO.SecondCallingPartyNumber,
							   size);
							/*--- CPN2 lˆschen ---*/
							D3_MsgDataCAPIINFO.SecondCallingPartyNumber[0] = 0;
							/*--- OAD ev. nochmals bearbeiten ---*/
							RelevantElems |= __W_ELEM(Elem);
							W_LEN (pIE->Pos) = 0;
						}
					}
					break;
				case 1: /*----- continue interpreting (FAC) ----*/
					MandatoryElems &= ~__W_ELEM(Elem);
					W_LEN (pIE->Pos) = 0;
					break;
				default:/*----- error ----*/
					/*----- remove CAPI information -----*/
					if (pIE->PosC) pIE->PosC[0] = 0;
					/*----- remember W-Element Error -----*/
					W_LEN (pIE->Pos) = 0;
					if (MandatoryElems & __W_ELEM(Elem))
						WElemMandatoryError = TRUE;
					else
						WElemError = TRUE;
					MandatoryElems &= ~__W_ELEM(Elem);
					RelevantElems &= ~__W_ELEM(Elem);
				break;
			}
		}

		if (W_KENNUNG(Msg) & 0x80) {
			MsgLen--;
			Msg++;
		}
		else {
			MsgLen -= (W_LEN(Msg) + W_HEADERLEN);
			Msg += (W_LEN(Msg) + W_HEADERLEN);
		}
    }

    if (MandatoryElems) {
		return D3_MSG_MANDATMISSING;
    }

    if (WElemMandatoryError)
		return D3_MSG_MANDATCODING;

    if (WElemUnknown)
		return D3_MSG_ELEMUNKNOWN;

    if (WElemError)
		return D3_MSG_ELEMCODING;

    return D3_MSG_OK;
}

/*---------------------------------------------------------------------------*\
 *Untersuchen einer Message, FehlerprÅfung, fÅllen des globalen Datenraumes
\*---------------------------------------------------------------------------*/
int D3_MsgScan (const BYTE *Msg, USHORT MsgLen, PLCI *plci) {

#if defined(T1)
# define MIN_MESSAGE_LEN	5
# define CR_LEN 		2
#else
# define MIN_MESSAGE_LEN	4
# define CR_LEN 		1
#endif

    InitMsgData();

    *plci = NO_PLCI;

    /*----- PrÅfen des Protokoll-Discriminator -----*/
    if (Msg[0] != D3N_PROTOCOL_N1) {
#	ifdef DEBUG
	CA_PRINTF ("PD != N1 ");
#	endif
	return D3_MSG_IGNORE;
    }

    /*----- PrÅfen der LÑnge einer Nachricht -----*/
    if (MsgLen < MIN_MESSAGE_LEN) {
#	ifdef DEBUG
	CA_PRINTF ("Len < MIN_MESSAGE_LEN ");
#	endif
	return D3_MSG_IGNORE;
    }

    /*----- PrÅfen des Call Reference Formates -----*/
    switch (Msg[1]) {
    case CR_LEN:
	break;
    default:
#	ifdef DEBUG
	CA_PRINTF ("CR > 1 !");
#	endif
	return D3_MSG_IGNORE;
#   if !defined(T1)
    case 0:
	/*----- dummy call reference -----*/
	D3_MsgData.MessageTyp = D3MsgType(Msg[2]);
	switch (D3_MsgData.MessageTyp) {
	/*----- ETS 300 196 11.1.3 -----*/
	case D3_MSG_FAC:
	case D3_MSG_NOTIFY:
	    D3_MsgData.ProtocollDiscriminator = (int)Msg[0];
	    D3_MsgData.CallReference = 0;
	    D3_MsgDataCAPIINFO.MessageTyp = Msg[2];
	    *plci = D3_MAX_PLCI;
	    return ScanElements (&Msg[3], MsgLen - 3, *plci);
	default:
	    return D3_MSG_IGNORE;
	}
#   endif   /*----- !defined(T1) -----*/
    }

#   if defined(T1)
    D3_MsgData.ProtocollDiscriminator = (int)Msg[0];
    D3_MsgData.CallReference = (int)Msg[2] | ((int)Msg[3]<<8);
    D3_MsgData.MessageTyp = D3MsgType (Msg[4]);
    D3_MsgDataCAPIINFO.MessageTyp = Msg[4];
#else	 /*----- !defined(T1) -----*/
    D3_MsgData.ProtocollDiscriminator = (int)Msg[0];
    D3_MsgData.CallReference = (int)Msg[2];
    D3_MsgData.MessageTyp = D3MsgType (Msg[3]);
    D3_MsgDataCAPIINFO.MessageTyp = Msg[3];
#endif	 /*----- !defined(T1) -----*/

    *plci = D3_CRGet(D3_MsgData.CallReference);

    /*----- prÅfen des Message Types -----*/
    if ( ! D3_MsgData.MessageTyp) {
#	ifdef DEBUG
	CA_PRINTF ("unknown Message %x ", Msg[3] );
#	endif
	return D3_MSG_MSGTYP;
    }

#   ifdef DEBUG
    {
    int ret = ScanElements (&Msg[MIN_MESSAGE_LEN], MsgLen - MIN_MESSAGE_LEN, *plci);
    CA_PRINTF ("\nD3-Rx[%x]: %s ", D3_MsgData.CallReference, MSGNAME(D3_MsgData.MessageTyp));
    if (ret != D3_MSG_OK) {
	CA_PRINTF ("-->%s ! ", SCANRESULT(ret));
    }
    return ret;
    }
#   else
    return ScanElements (&Msg[MIN_MESSAGE_LEN], MsgLen - MIN_MESSAGE_LEN, *plci);
#   endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

BYTE D3_CAU_DEFAULT[W_CAU_LEN] = { IET_CAUSE, 0x02, 0x80, 0x80 | D3_NormalCallClearung};

static BYTE _W_UNUSED[] = {
    IET_NETWORK_SPECIFIC_FACILITIES,
    IET_KEYPAD_FACILITY,
    IET_SIGNAL,
    IET_INFORMATION_RATE,
    IET_END_TO_END_TRANSIT_DELAY,
    IET_TRANSIT_DELAY_SELECTION_AND_INDICATION,
    IET_PACKET_LAYER_BINARY_PARAMETERS,
    IET_PACKET_LAYER_WINDOW_SIZE,
    IET_PACKET_SIZE,
    IET_TRANSIT_DELAY_SELECTION_AND_INDICATION,
    IET_TRANSIT_DELAY_SELECTION_AND_INDICATION,
    IET_REDIRECTING_NUMBER,
    IET_TRANSIT_NETWORK_SELECTION,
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

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3_ScanInit() {
    CIP_Init();
}
