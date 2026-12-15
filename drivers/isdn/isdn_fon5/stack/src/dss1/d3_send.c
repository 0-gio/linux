/*---------------------------------------------------------------------------*\

 * $Id: d3_send.c 1.54 2006/07/18 10:35:44Z strevisany Exp $

 * $Log: d3_send.c $
 * Revision 1.54  2006/07/18 10:35:44Z  strevisany
 * - Zusatzfunktionen f¸r SIP-DTrace
 * Revision 1.53  2005/03/17 12:04:15Z  broesicke
 * Revision 1.52  2005/03/02 14:14:51Z  MPlein
 * -MP: dss1\d3n_etsi.h nach d3_etsi.h
 * Revision 1.51  2005/03/02 13:50:54Z  MPlein
 * -MP: statt _d3_scan.h nun d3n_etsi.h
 * Revision 1.50  2005/02/18 12:05:56Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.49  2005/02/16 14:39:56Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.48  2005/02/14 13:39:38Z  MPlein
 * -MP: Messagekodierung mit Etsi-Namen
 * Revision 1.47  2005/02/09 14:19:24Z  MPlein
 * -KL/MP: Messages und Info-Elemente nach Etsi benannt
 * Revision 1.46  2005/02/08 16:17:17Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.45  2005/02/08 16:12:26Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.44  2004/12/10 11:46:04Z  broesicke
 * ƒnderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
 * Revision 1.43  2004/12/02 13:57:38Z  broesicke
 * d3_intf.h nicht notwendig
 * Revision 1.42  2004/11/18 07:46:43Z  broesicke
 * Header d3_d2l_intf.h -> d3_intf.h
 * Revision 1.41  2004/08/06 10:48:29Z  MPlein
 * -MP: Plattform 64-Bit
 * Revision 1.40  2004/06/17 07:56:21Z  strevisany
 * Defines bereinigt
 * Revision 1.39  2004/06/07 11:23:47Z  broesicke
 * Revision 1.38  2004/06/01 11:49:37Z  broesicke
 * DEFINES f¸r Schnittstellenimplementierung entfernt
 * Revision 1.37  2004/05/28 13:24:37Z  broesicke
 * Revision 1.36  2004/05/26 08:14:09Z  broesicke
 * Revision 1.35  2001/02/01 12:19:12Z  HJOrtmann
 * - Sven/HJO
 * Revision 1.34  2000/08/16 11:41:59Z  HJOrtmann
 * - Sven: NI1
 * Revision 1.33  2000/07/10 14:23:04Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.32  2000/05/26 13:59:55Z  HJOrtmann
 * - HJO/KL: SendingComplete Unterst¸tzung
 * Revision 1.31  2000/03/10 13:46:12Z  HJOrtmann
 * - HJO: VN3 entf‰llt in Zukunft
 * Revision 1.30  1999/09/10 14:12:00Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.29  1999/08/18 15:01:01Z  HJOrtmann
 * - HJO: RESTART_Message mit Channels bearbeiten
 *        D3_Interface ber¸cksichtigen bei Konvertierung BCh<-->CHI
 * Revision 1.28  1999/06/11 11:52:52Z  MPommerenke
 * - Sven/MaPom: initialisierung f¸r korrigiert
 * Revision 1.27  1999/06/11 09:21:17  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.26  1999/06/09 12:02:06  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.25  1999/05/31 12:40:36  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.24  1999/05/04 13:20:09  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.23  1999/03/02 13:02:17  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.22  1999/02/25 13:49:32  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.21  1998/11/19 12:07:05  HJOrtmann
 * - HJO: Mapping State25<-->State6 nur bei P2P wg. SetupAck
 * Revision 1.20  1998/10/06 13:54:02  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.19  1998/09/24 11:46:38  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.18  1998/08/14 14:53:57  HJOrtmann
 * - HJO: DKanalRnR ‹berwachung raus, daf¸r bei ev. DDATA
 *        Resourceproblemen Abbau innerhalb D3
 * Revision 1.17  1998/07/24 11:59:30  HJOrtmann
 * - HJO: BChannelInformation bearbeiten
 * Revision 1.16  1998/03/03 13:11:17  HJOrtmann
 * - HJO: ƒnderungen FRITZX: Tx CallProc ermˆglicht
 * Revision 1.15  1998/02/10 14:48:05  HJOrtmann
 * - HJO: RelCause doch drin lassen
 * Revision 1.14  1998/02/10 13:49:15  HJOrtmann
 * - HJO: REL nur mit einem CAUSE Parameter (wg. Zulassung Italien)
 * Revision 1.13  1998/01/14 16:31:10  HJOrtmann
 * - HJO/KL: FAC mit richtiger CR senden
 * Revision 1.12  1998/01/13 09:01:25  HJOrtmann
 * - HJO/KL: FAC senden auch f¸r PLCI orientierte Verbindungen
 * Revision 1.11  1997/10/16 13:39:21  hjortmann
 * - KL: COLP
 * Revision 1.10  1997/10/01 16:38:06  hjortmann
 * - HJO/KL: Suspend ok, SupplServ f¸r alle Karten
 * Revision 1.9  1997/05/05 14:42:53  HJORTMANN
 * - HJO/KL: Hold/Retrieve first step: D3 und CAPI Interface
 * Revision 1.8  1997/01/31 10:19:11  DFRIEDEL
 * - Diego: D3-Trace nach D2 verlagert, damit USA D3-Trace mîglich wird
 * Revision 1.7  1996/10/31 12:19:35  DFRIEDEL
 * - Diego: énderung fÅr USA/NI-1 Channel-Info bei der ersten Antwort nach
 *          dem Incomming-Setup mitsenden
 * Revision 1.6  1996/10/04 10:57:09  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.5  1996/09/24 18:21:02  HJORTMANN
 * - HJO/JOSH: wg. T1 Call Reference auf 16 bit, D3_KnowntoAppl nach D3
 * Revision 1.4  1996/09/24 15:16:56  HJORTMANN
 * - HJO: d3_bch fÅr T1 includen
 * Revision 1.3  1996/09/24 11:36:39  HJORTMANN
 * - HJO/JOSH: T1 énderungen
 * Revision 1.2  1996/09/17 12:28:08  HJORTMANN
 * - HJO: Festverbindungen mit D-Kanal: ConnectAck senden und BKanal aushandeln
 * Revision 1.1  1996/08/19 17:40:40  HJORTMANN
 * Initial revision
 * Revision 1.13  1996/07/29 13:33:42  HJORTMANN
 * - HJO: Information Element Reiehenfolfe fÅr VN3 geÑndert
 * Revision 1.12  1996/07/25 22:18:49  DFRIEDEL
 * - Diego: Integration USA, SPID-Funktionen nicht mehr notwendig
 * Revision 1.11  1996/07/22 09:52:15  HJORTMANN
 * - HJO: fÅr NeuKaledonien/VN3 SendingComplete mandatory
 * Revision 1.10  1996/07/18 15:22:12  HJORTMANN
 * - HJO: INFO_REQ/IND auf Controller mit Dummy CR
 * Revision 1.9  1996/07/12 13:19:08  HJORTMANN
 * - HJO: :-(
 * Revision 1.8  1996/07/12 09:44:00  HJORTMANN
 * - HJO: CHI prinzipiell nie bestÑtigen, da Kanal immer Åbernommen wird.
 *        Achtung: Falls Behandlung von Call Waiting (ETS 300058, incomming
 *        Call ohne zugewiesenen CHI), mu· CHI gesendet werden (toDo!)
 * Revision 1.7  1996/07/09 18:35:37  HJORTMANN
 * - HJO: fÅr Neukaledonien (VN3): CHI Element nicht als Antwort senden
 *        (da immer der Kanal der VsT akzeptiert wird)
 * Revision 1.6  1996/06/11 12:08:32  HJORTMANN
 * - HJO: D3_State==6 ist ETSI konform 25
 * Revision 1.5  1996/06/11 09:09:53  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.4  1996/05/29 16:13:36  HJORTMANN
 * - HJO: 5ESS: Acknowledge USID-TID richtig codieren
 * Revision 1.3  1996/04/19 12:15:53  HJORTMANN
 * -HJO: Trace fÅr D3 eingebaut
 * Revision 1.2  1996/04/17 11:10:55  HJORTMANN
 * -HJO: bei VN3 im ALERT kein CHI senden
 * Revision 1.1  1996/03/08 16:22:34  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include <stddef.h>
#include "queues.h"
#if !defined(D2L) || defined(D2L_NT)
#include "ddata.h"
#endif
#include "d3_hndlr.h"
#include "d3_scan.h"
#include "d3_data.h"
#include "d3_cause.h"
#include "d3_bch.h"
#include "d3_send.h"
#include "patch.h"
#include "d3_etsi.h"

#if defined(T1)
#include "d3_bch.h"
#endif
#if defined(SIP) || defined(POTS_D_CHANNEL)
#include "bconsts.h"
#include "trace.h"
#endif

#if defined(D2L) && !defined(D2L_NT)
#include "d3_d2l.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void *InitMessage ( int CallReference, BYTE MessageTyp, BOOL DummyCR )
{
    struct _kanal_transfer *p_transf;

    p_transf = Transfer_Alloc( &DKanalTransferPool, NU_SUSPEND );
    assert( p_transf != NULL );
    if ( p_transf == NULL )
    {
        return 0;
    }
    p_transf->Header.Kanal      = DKANAL_KENN;
#if !defined(ALADIN4)
    p_transf->Header.Kontroller = 0;
#endif

    p_transf->Data[0] = D3N_PROTOCOL_N1;

    if ( DummyCR )
    {
        p_transf->Data[1] = 0;
        p_transf->Data[2] = MessageTyp;
        p_transf->Header.DataLength = 3;
    }
    else
    {
        p_transf->Data[1] = 0x01;
        p_transf->Data[2] = (BYTE) (CallReference ^ D3_DIRECTION);
        p_transf->Data[3] = MessageTyp;
        p_transf->Header.DataLength = 4;
    }

    return p_transf;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int SendMessage ( void *p_transf, BOOL DummyCR )
{
    int res;

    assert( p_transf != NULL );
    res = d2l_hdlr( DL_DATA_REQ, ( int32 ) p_transf, 0, D3_ChanId );
    Transfer_Unlink(( struct _kanal_transfer * ) p_transf );

    if ( res )
        return 0;
    else
        return -1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void *AppendSTATUS( void *p_transf, BYTE CallState)
{
    BYTE *s;

    assert( p_transf != NULL );
    s = (( struct _kanal_transfer * ) p_transf)->Data +
            (( struct _kanal_transfer * ) p_transf)->Header.DataLength;

    *s++        = IET_CALL_STATE;
    *s++        = 1;
    *s++        = (BYTE) (CallState & 0x3F);

    (( struct _kanal_transfer * ) p_transf)->Header.DataLength += 3;

    return p_transf;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void *AppendIE(void *p_transf, BYTE IE, BYTE *pIE)
{
    BYTE *s;

    assert( p_transf != NULL );
    s = (( struct _kanal_transfer * ) p_transf)->Data +
            (( struct _kanal_transfer * ) p_transf)->Header.DataLength;

    if ( pIE[0] )
    {
        *s++  = IE;
        memcpy( s, pIE, pIE[0] + 1 );
        s += pIE[0] + 1;
        (( struct _kanal_transfer * ) p_transf)->Header.DataLength += 1 + pIE[0] + 1;
    }

    return p_transf;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void *AppendData(void *p_transf, BYTE *pIEs)
{
    BYTE *s;

    assert( p_transf != NULL );
    s = (( struct _kanal_transfer * ) p_transf)->Data +
            (( struct _kanal_transfer * ) p_transf)->Header.DataLength;

    if ( pIEs[0] )
    {
        memcpy( s, pIEs+1, pIEs[0] );
        s += pIEs[0];
        (( struct _kanal_transfer * ) p_transf)->Header.DataLength += pIEs[0];
    }
    return p_transf;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void *AppendCHI( void *p_transf, int BCh, D3USAGE usage, BOOL Force )
{
    BYTE *s;

    assert( p_transf != NULL );
    s = (( struct _kanal_transfer * ) p_transf)->Data +
            (( struct _kanal_transfer * ) p_transf)->Header.DataLength;

    *s++ = IET_CHANNEL_IDENTIFICATION;
    *s++ = 1;

    switch ( usage )
    {
    case cu_UseNoChannel:
        *s++ = 0x80;
        break;
    case cu_UseDChannel:
        *s++ = 0x84;
        break;
    default:
        if ( Force )
        {
            *s++ = (BYTE) (0x88 | D3_BGetCHIFromBCh(BCh));
        }
        else
        {
            *s++ = 0x83;
        }
        break;
    }
    (( struct _kanal_transfer * ) p_transf)->Header.DataLength += 3;

    return p_transf;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void *AppendCAU( void *p_transf, unsigned Cause )
{
    BYTE *s;

    assert( p_transf != NULL );
    s = (( struct _kanal_transfer * ) p_transf)->Data +
            (( struct _kanal_transfer * ) p_transf)->Header.DataLength;

    *s++        = IET_CAUSE;
    if ( Cause == 0 )
        Cause = D3_NormalCallClearung;
    *s++        = 2;
    *s++        = (BYTE) 0x80;
    *s++        = (BYTE) (0x80 | Cause);
    (( struct _kanal_transfer * ) p_transf)->Header.DataLength += 4;

    return p_transf;
}

#else /* defined(D2L) */


static BYTE     MESSAGE[512];
static BYTE     MESSAGE_DUMMY_CR[512];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *InitMessage (int CallReference, BYTE MessageTyp, BOOL DummyCR)  {

    MESSAGE[0] = D3N_PROTOCOL_N1;

#   if defined(T1)
    assert (DummyCR == FALSE);
    MESSAGE[1] = 0x02;
    MESSAGE[2] = (BYTE)((CallReference & 0xff)) ^ D3_DIRECTION;
    MESSAGE[3] = (BYTE)((CallReference >> 8) & 0xff);
    MESSAGE[4] = MessageTyp;
    return &MESSAGE[5];
#   else /*--- #if defined(T1) ---*/
    if (DummyCR) {
        MESSAGE_DUMMY_CR[0] = D3N_PROTOCOL_N1;
        MESSAGE_DUMMY_CR[1] = 0;
        MESSAGE_DUMMY_CR[2] = MessageTyp;
        return &MESSAGE_DUMMY_CR[3];
    }
    MESSAGE[1] = 0x01;
    MESSAGE[2] = (BYTE) (CallReference ^ D3_DIRECTION);
    MESSAGE[3] = MessageTyp;
    return &MESSAGE[4];
#endif /*--- #else ---*//*--- #if defined(T1) ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int SendMessage (BYTE *MsgEnde, BOOL DummyCR) {
    BYTE    *Msg = (BYTE *) (DummyCR ? MESSAGE_DUMMY_CR : MESSAGE);
    DDATA hSlot;
	#if defined(SIP)
	if (D3_Interface == SIP_D_CHANNEL) {
		if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
			TraceD3Tx(D3_ChanId,Msg,(USHORT)(MsgEnde - Msg));
		} else {
			TraceD3Rx(D3_ChanId,Msg,(USHORT)(MsgEnde - Msg));
		}
    	return -1;
	}
	#endif

    hSlot = DDATA_TxAlloc(Msg, (USHORT)(MsgEnde - Msg));
    if (hSlot) {
        D2_Enqueue32(DL_DATA_REQ, hSlot, 0, D3_ChanId);
        return 0;
    }
    return -1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendSTATUS(BYTE *s, BYTE CallState) {
    *s++        = IET_CALL_STATE;
    *s++        = 1;
    *s++        = (BYTE) (CallState & 0x3F);
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendIE(BYTE *s, BYTE IE, BYTE *pIE) {
    if (pIE[0])  {
        *s++  = IE;
        memcpy (s, pIE, pIE[0] + 1);
        s += pIE[0] + 1;
    }
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendData(BYTE *s, BYTE *pIEs) {
    if (pIEs[0])  {
        memcpy (s, pIEs+1, pIEs[0]);
        s += pIEs[0];
    }
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendCHI(BYTE *s, int BCh, D3USAGE usage, BOOL Force) {
#   if defined(T1)
    assert (usage == cu_UseBChannel);
    *s++ = IET_CHANNEL_IDENTIFICATION;
    *s++ = 3;
    *s++ = (BYTE) (Force ? 0xA9 : 0xA1);
    *s++ = 0x83;
    *s++ = (BYTE) (0x80 | D3_BGetCHIFromBCh(BCh));
#   else
	#if defined(SIP)
	if (D3_Interface == SIP_D_CHANNEL) {
		if (D3_BCh != UNDEF_BCHAN) {
			*s++ = IET_CHANNEL_IDENTIFICATION;
	    	*s++ = 3;
			if ((unsigned int)D3_BCh >= (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
				*s++ = (BYTE) (Force ? 0xA9 : 0xA1);
				*s++ = 0x83;
				*s++ = (BYTE) (0x80 | (D3_BCh - VIRTUAL_SIP_BCHANNEL));
			} else {
				*s++ = (BYTE) 0xA9;
				*s++ = 0x83;
				*s++ = (BYTE) (0x80 | D3_BCh);
			}
		}
    	return s;
	}
	#endif
    *s++ = IET_CHANNEL_IDENTIFICATION;
    *s++ = 1;
    switch (usage) {
    case cu_UseNoChannel:
        *s++ = 0x80;
        break;
    case cu_UseDChannel:
        *s++ = 0x84;
        break;
    default:
        if (Force) {
            *s++ = (BYTE) (0x88 | D3_BGetCHIFromBCh(BCh));
        }
        else {
            *s++ = 0x83;
        }
        break;
    }
#   endif
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE *AppendCAU(BYTE *s, unsigned Cause) {
    *s++        = IET_CAUSE;
    if (Cause == 0) Cause = D3_NormalCallClearung;
    *s++        = 2;
	#if defined(SIP)
	if ((D3_Interface == SIP_D_CHANNEL) &&
		((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL))) { /* nur NT Seite hat echten Bkanal allociert */
    	*s++        = (BYTE) 0x81;
	} else
	#endif
	{
    	*s++        = (BYTE) 0x80;
	}
    *s++        = (BYTE) (0x80 | Cause);
    return s;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SIP)
static BYTE *AppendPRO(BYTE *s, unsigned Location, unsigned Description) {
    *s++        = IET_PROGRESS_INDICATOR;
    *s++        = 2;
    *s++        = (BYTE) (0x80 | Location);
    *s++        = (BYTE) (0x80 | Description);
    return s;
}
#endif

#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Alert () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_ALERTING, FALSE);

#   if defined (USA)
    if (*PROTOCOL == NI1Protocol) {
        if (D3_State == 6) {
            /*----- hier bei der ersten Antwort auf ein icomming Setup -----*/
            /*----- BChannel Info aber nur fÅr NI-1 -----*/
            Msg = AppendCHI (Msg, D3_BCh, cu_UseBChannel, TRUE);
        }
    }
#   endif

    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    Msg = AppendIE(Msg, IET_USER_USER, D3_CAPIParam.UserUserData);

    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_CallSent () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_CALL_PROCEEDING, FALSE);

#   if defined (USA)
    if (*PROTOCOL[D3_Interface] == NI1Protocol) {
        /*----- hier bei der ersten Antwort auf ein icomming Setup -----*/
        /*----- BChannel Info aber nur fÅr NI-1 -----*/
        Msg = AppendCHI (Msg, D3_BCh, cu_UseBChannel, TRUE);
    }
#   endif

    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Conn () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_CONNECT, FALSE);

#   if defined (USA)
    if (*PROTOCOL[D3_Interface] == NI1Protocol) {
        /*----- direkte Annahme kein Alert -----*/
        if (D3_State == 6) {
            /*----- hier bei der ersten Antwort auf ein icomming Setup -----*/
            /*----- BChannel Info aber nur fÅr NI-1 -----*/
            Msg = AppendCHI (Msg, D3_BCh, cu_UseBChannel, TRUE);
        }
    }
#   endif

    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    Msg = AppendIE(Msg, IET_CONNECTED_NUMBER, D3_CAPIParam.ConnectedPartyNumber);
    Msg = AppendIE(Msg, IET_CONNECTED_SUBADDRESS, D3_CAPIParam.ConnectedPartySubaddress);
    Msg = AppendIE(Msg, IET_LOW_LAYER_COMPATIBILITY, D3_CAPIParam.LLC);
    Msg = AppendIE(Msg, IET_USER_USER, D3_CAPIParam.UserUserData);

    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_ConnAck () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_CONNECT_ACKNOWLEDGE, FALSE);
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Disc (unsigned Cause) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_DISCONNECT, FALSE);
    Msg = AppendCAU (Msg, Cause);
    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    Msg = AppendIE(Msg, IET_USER_USER, D3_CAPIParam.UserUserData);
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SIP)
int D3_Send_Progress(unsigned Cause, unsigned Location, unsigned Description) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_PROGRESS, FALSE);
    Msg = AppendCAU (Msg, Cause);
    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    Msg = AppendPRO (Msg, Location, Description);
    Msg = AppendIE(Msg, IET_USER_USER, D3_CAPIParam.UserUserData);
    return SendMessage (Msg, FALSE);
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_SuppServ(BYTE *FacilityDataArray) {
    BYTE		*Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    if (FacilityDataArray[0]) {
		if (D3Data.plci >= D3_MAX_PLCI) {
		    Msg = InitMessage (D3_DIRECTION, MT_FACILITY, TRUE);
		} else {
		    Msg = InitMessage (D3_CallReference, MT_FACILITY, FALSE);
		}
        Msg = AppendData(Msg, FacilityDataArray);
        return SendMessage (Msg, D3Data.plci >= D3_MAX_PLCI);
    }
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Fac() {
    return D3_Send_SuppServ(D3_CAPIParam.FacilityDataArray);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_GlobalStatus (unsigned CallReference, unsigned State, unsigned Cause) {
    BYTE                *Msg;
    Msg = InitMessage (CallReference, MT_STATUS, FALSE);
    Msg = AppendCAU (Msg, (BYTE)Cause);
    Msg = AppendSTATUS (Msg, (BYTE)State);
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Info () {
    BYTE                *Msg, *MsgStart;

    if (D3Data.plci == NO_PLCI)
        return -1;

#if defined(SIP)
	if (D3Data.plci >= D3_MAX_PLCI) {
    	Msg = InitMessage (D3_DIRECTION, MT_INFORMATION, TRUE);
	} else
#endif
    	Msg = InitMessage (D3_CallReference, MT_INFORMATION, FALSE);
 	MsgStart = Msg;
#if defined(SIP)
    if (D3_Interface == SIP_D_CHANNEL) {
	    if (D3Data.plci >= D3_MAX_PLCI) {
        	Msg = AppendIE(Msg, IET_DISPLAY /*IET_USER_USER*/, D3_CAPIParam.UserUserData);
	    }
    }
#endif
    Msg = AppendIE(Msg, IET_KEYPAD_FACILITY, D3_CAPIParam.KeypadFacility);
    Msg = AppendIE(Msg, IET_CALLED_PARTY_NUMBER, D3_CAPIParam.CalledPartyNumber);
#if defined(SIP)
	if (D3_Interface == SIP_D_CHANNEL) {
		if ((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL)) { /* nur NT Seite hat echten Bkanal allociert */
    		Msg = AppendIE(Msg, IET_CALLED_PARTY_NUMBER/*IET_CALLED_PARTY_SUBADDRESS*/, D3_CAPIParam.CalledPartySubaddress);
    		Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
		}
	}
#endif
    if (D3_CAPIParam.SendingComplete) *Msg++ = IET_SENDING_COMPLETE;
#if !defined(D2L) || defined(D2L_NT)
    if (MsgStart == Msg) return 0;
#endif
#if defined(SIP)
	return SendMessage (Msg, D3Data.plci >= D3_MAX_PLCI);
#else
    return SendMessage (Msg, FALSE);
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Rel (unsigned Cause, unsigned Cause2) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_RELEASE, FALSE);
    Msg = AppendCAU (Msg, Cause);
    if (Cause2) Msg = AppendCAU (Msg, Cause2);

    /* KEIN FacilityData bzw UUData, da nicht von der Anwendung initiiert */
    return SendMessage (Msg, FALSE);
}


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_RelAck (unsigned Cause)  {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_RELEASE_COMPLETE, FALSE);
    Msg = AppendCAU (Msg, Cause);
    /* KEIN FacilityData bzw UUData, da nicht von der Anwendung initiiert */
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_RestartAck(unsigned c, unsigned BCh) {
    BYTE            *Msg, s[2];
    s[0] = 1;
    s[1] = (BYTE) c;
    Msg = InitMessage (0, MT_RESTART_ACKNOWLEDGE, FALSE);
    Msg = AppendIE(Msg, IET_RESTART_INDICATOR, s);
    if (c == 0x80) {
	Msg = AppendCHI(Msg, BCh, cu_UseBChannel, TRUE);
    }
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Setup () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_SETUP, FALSE);
    Msg = AppendIE(Msg, IET_BEARER_CAPABILITY, D3_CAPIParam.BC);
#   if defined(T1)
    Msg = AppendCHI(Msg, D3_BReserveChannel(), D3_CAPIParam.ChannelUsage, FALSE);
#   else
    if (D3_CAPIParam.ChannelInformation[0])
        Msg = AppendIE(Msg, IET_CHANNEL_IDENTIFICATION, D3_CAPIParam.ChannelInformation);
    else
        Msg = AppendCHI(Msg, UNDEF_BCHAN, D3_CAPIParam.ChannelUsage, FALSE);
#   endif

    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);

    if (D3_CAPIParam.KeypadFacility[0] == 0) {
#       if defined (USA)
        switch (*PROTOCOL[D3_Interface]) {
        case NI1Protocol:
        case ESSProtocol:
            /*----- fÅr USA: Wahlinformationen im Keypad -----*/
            if (D3_CAPIParam.CalledPartyNumber[0]) {
                D3_CAPIParam.CalledPartyNumber[1] = (BYTE)(D3_CAPIParam.CalledPartyNumber[0] - 1);
                Msg = AppendIE(Msg, IET_KEYPAD_FACILITY, &D3_CAPIParam.CalledPartyNumber[1]);
                D3_CAPIParam.CalledPartyNumber[0] = 0;
                D3_CAPIParam.CalledPartySubaddress[0] = 0;
            }
            break;
        }
#       endif
    }
    Msg = AppendIE(Msg, IET_KEYPAD_FACILITY, D3_CAPIParam.KeypadFacility);
    Msg = AppendIE(Msg, IET_CALLING_PARTY_NUMBER, D3_CAPIParam.CallingPartyNumber);
#if defined(SIP)
	if (D3_Interface == SIP_D_CHANNEL) {
		Msg = AppendIE(Msg, IET_CALLING_PARTY_NUMBER, D3_CAPIParam.ConnectedPartyNumber);
		Msg = AppendIE(Msg, IET_CALLING_PARTY_SUBADDRESS, D3_CAPIParam.CallingPartySubaddress);
		Msg = AppendIE(Msg, IET_CONNECTED_SUBADDRESS, D3_CAPIParam.ConnectedPartySubaddress);
	} else
#endif
		Msg = AppendIE(Msg, IET_CALLING_PARTY_SUBADDRESS, D3_CAPIParam.CallingPartySubaddress);

    if (D3_CAPIParam.SendingComplete) {
        *Msg++ = IET_SENDING_COMPLETE;
    }

    if ((D3_CAPIParam.CalledPartyNumber[0] > 21) 
#if defined(SIP)
        && (D3_Interface != SIP_D_CHANNEL)
#endif
        ) {
        D3_NNP_CPN[0] = (BYTE) min(
                        D3_CAPIParam.CalledPartyNumber[0] - 20,
                        (int)sizeof (D3_NNP_CPN) - 1
                        );
        D3_NNP_CPN[1] = D3_CAPIParam.CalledPartyNumber[1];
        memcpy (&D3_NNP_CPN[2], &D3_CAPIParam.CalledPartyNumber[22], D3_NNP_CPN[0]-1);
        D3_CAPIParam.CalledPartyNumber[0] = 21;
    }

    Msg = AppendIE(Msg, IET_CALLED_PARTY_NUMBER, D3_CAPIParam.CalledPartyNumber);
    Msg = AppendIE(Msg, IET_CALLED_PARTY_SUBADDRESS, D3_CAPIParam.CalledPartySubaddress);
    Msg = AppendIE(Msg, IET_LOW_LAYER_COMPATIBILITY, D3_CAPIParam.LLC);
    Msg = AppendIE(Msg, IET_HIGH_LAYER_COMPATIBILITY, D3_CAPIParam.HLC);
    Msg = AppendIE(Msg, IET_USER_USER, D3_CAPIParam.UserUserData);

    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_SetupAck() {
    BYTE                *Msg;
    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_SETUP_ACKNOWLEDGE, FALSE);
    if (FV2[D3_Interface]) {
        Msg = AppendCHI(Msg, D3_BCh, cu_UseBChannel, TRUE);
    }
#if defined(SIP)
	if (D3_Interface == SIP_D_CHANNEL) {
		if ((FV2[D3_Interface] == 0) &&
			((unsigned int)D3_BCh < (unsigned int)(B_MAXCHANNEL - VIRTUAL_SIP_BCHANNEL))) { /* nur NT Seite hat echten Bkanal allociert */
        	Msg = AppendCHI(Msg, D3_BCh, cu_UseBChannel, TRUE);
		}
	    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
	}
#endif
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Status (unsigned Cause) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_STATUS, FALSE);
    Msg = AppendCAU (Msg, Cause);
    Msg = AppendSTATUS (Msg, (BYTE) ((P2P[D3_Interface] && (D3_State == 6)) ? 25 : D3_State) );
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_UserInformation () {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    if (D3_CAPIParam.UserUserData[0] == 0) return 0;

#if defined(SIP)
	if (D3Data.plci >= D3_MAX_PLCI) {
    	Msg = InitMessage (D3_DIRECTION, MT_USER_INFORMATION, TRUE);
	} else
#endif
	    Msg = InitMessage (D3_CallReference, MT_USER_INFORMATION, FALSE);
    Msg = AppendIE(Msg, IET_USER_USER, D3_CAPIParam.UserUserData);
#if defined(SIP)
	return SendMessage (Msg, D3Data.plci >= D3_MAX_PLCI);
#else
    return SendMessage (Msg, FALSE);
#endif
}


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
#if defined(SIP)
int D3_Send_Notify(BYTE *FacilityDataArray) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;

    Msg = InitMessage (D3_CallReference, MT_NOTIFY, FALSE);
    Msg = AppendData(Msg, FacilityDataArray);
    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    return SendMessage (Msg, FALSE);
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int D3_Send_Hold (void) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_HOLD, FALSE);
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SIP)
int D3_Send_Hold_Ack (void) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_HOLD_ACKNOWLEDGE, FALSE);
    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    return SendMessage (Msg, FALSE);
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int D3_Send_Retrieve (void) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_RETRIEVE, FALSE);
    return SendMessage (Msg, FALSE);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(SIP)
int D3_Send_Retrieve_Ack (void) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_RETRIEVE_ACKNOWLEDGE, FALSE);
	Msg = AppendCHI(Msg, D3_BCh, cu_UseBChannel, TRUE);
    Msg = AppendData(Msg, D3_CAPIParam.FacilityDataArray);
    return SendMessage (Msg, FALSE);
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int D3_Send_Suspend (void) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_SUSPEND, FALSE);
    Msg = AppendIE(Msg, IET_CALL_IDENTITY, D3_CAPIParam.CallIdentity);
    return SendMessage (Msg, FALSE);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int D3_Send_Resume (void) {
    BYTE                *Msg;

    if (D3Data.plci == NO_PLCI) return -1;
    Msg = InitMessage (D3_CallReference, MT_RESUME, FALSE);
    Msg = AppendIE(Msg, IET_CALL_IDENTITY, D3_CAPIParam.CallIdentity);
    return SendMessage (Msg, FALSE);
}

