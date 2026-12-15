/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manumain.c 1.44 2006/07/21 16:15:42Z strevisany Exp $

    $Id: manumain.c 1.44 2006/07/21 16:15:42Z strevisany Exp $

    $Log: manumain.c $
    Revision 1.44  2006/07/21 16:15:42Z  strevisany
    Revision 1.43  2006/07/20 10:37:49Z  strevisany
    Revision 1.42  2006/07/20 07:51:29Z  strevisany
    - GetBchannelinfo fuer POTS und SIP korrigiert
    Revision 1.41  2006/03/15 10:27:54Z  strevisany
    Revision 1.40  2006/02/24 12:18:41Z  strevisany
    Revision 1.39  2006/02/16 18:00:29Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.38  2005/08/25 08:43:23Z  strevisany
    - Troja jetzt auch mit Nachfrage
    Revision 1.37  2005/03/16 11:32:56Z  strevisany
    Revision 1.36  2005/03/12 19:37:09Z  strevisany
    Revision 1.35  2005/03/03 10:56:41Z  klinde
    NT-Mode Weiterentwicklung
    Revision 1.34  2005/02/28 09:04:55Z  MPlein
    -MP: Zwei Parameter statt Bit-Oder
    Revision 1.33  2005/02/28 08:51:35Z  MPlein
    -MP: Korrekte Erzeugung der ChanId
    Revision 1.32  2005/02/24 13:50:26Z  strevisany
    - neue Codec-Schnittstelle für POTS und Ubik2
    Revision 1.31  2005/02/16 14:39:56Z  broesicke
    D2L repariert für ALADIN4
    Revision 1.30  2005/02/14 10:00:30Z  strevisany
    Revision 1.29  2005/02/14 09:43:58Z  MPlein
    -MP: Linkkomfliklte mit NT-MODE beseitigt
    Revision 1.28  2005/02/10 10:13:22Z  MPlein
    -MP: D2L_GetSate()
    Revision 1.27  2005/02/09 15:54:04Z  MPlein
    D2_GetState()
    Revision 1.26  2005/02/09 10:24:54Z  MPlein
    -KL/MP: NT_MODE
    Revision 1.25  2004/08/06 10:57:39Z  MPlein
    -MP: Plattform 64 Bit
    Revision 1.24  2004/06/17 08:28:49Z  broesicke
    Revision 1.23  2004/06/17 07:56:22Z  strevisany
    Defines bereinigt
    Revision 1.22  2004/05/26 08:13:52Z  broesicke
    Revision 1.21  2004/04/21 12:46:38Z  strevisany
    Revision 1.20  2004/03/08 17:16:57Z  strevisany
    Revision 1.19  2004/02/10 12:28:38Z  NPansch
    - NP/ST: für AR7: Teile trotz gesetztem FRITZX reinnehmen
    Revision 1.18  2004/02/06 12:59:24Z  klinde
    printstruct wurde fehlerhafterweise in Revision 1.8 entfernt
    Revision 1.17  2003/10/20 10:53:51Z  mbahr
    Revision 1.16  2003/10/20 10:51:15Z  strevisany
    ST: Bugfix bei traceausgabe.
    Revision 1.15  2003/10/09 10:48:52Z  strevisany
    Revision 1.14  2003/09/19 16:00:24Z  strevisany
    Revision 1.13.1.1  2003/10/09 10:21:10Z  Mplein
    -MP: Hfiles für B1 nicht vorhanden
    Revision 1.13  2003/08/12 10:07:14Z  NPansch
    - NP: BT AP DSL: CAPI_REMOTE_RELEASE_REQ schicken bei Release einer Anwendung
    Revision 1.12  2003/08/06 09:02:14Z  strevisany
    Revision 1.11  2003/08/06 08:18:16Z  NPansch
    - NP: Manu #12/#13: nach Standby/Hibernate die vorher registrierten ApplIds
          automatisch neu am AP registrieren
    Revision 1.10  2003/07/30 09:43:02Z  mpommerenke
    Revision 1.9  2003/07/29 12:35:08Z  NPansch
    - NP: basetype.h (in manuint.h) muss immer als erstes angezogen werden
    Revision 1.8  2003/07/29 11:28:43Z  mpommerenke
    Revision 1.7  2003/07/28 09:02:37Z  NPansch
    - NP: für AP DSL: MANU #11 (Hardware) an den AP weiterleiten
    Revision 1.6  2003/07/09 10:35:54Z  NPansch
    - NP: Release der Anwendung wird berücksichtigt
    Revision 1.5  2003/07/01 10:37:17Z  NPansch
    - NP: Manufacturer #12 und #13 implementiert
    Revision 1.4  2003/05/27 08:22:02Z  NPansch
    - NP: neues Manu-Modul für Hardware-Funktionen;
          E1-CAPI-Message-Kanal für Manu-ATM/ADSL
    Revision 1.3  2003/02/14 16:15:03Z  strevisany
    Revision 1.2  2003/02/14 15:52:15Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:05Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUMAIN_C
#define MANUMAIN_C

#include "manuint.h"
#include "debug.h"
#include "manuatm.h"
#include "manusup.h"
#include "manutro.h"
#include "manuusa.h"
#include "manuvcom.h"
#include "manufx.h"
#include "manuhard.h"
#include "manu12.h"
#include "manu13.h"
#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
#include "manudect.h"
#include "manudeup.h"
#include "manudepb.h"
#include "manudets.h"
#endif /*--- #if CONFIG_FBOX_UBIK2 == 3 ---*/
#if !defined(_transputer)
#include "zugriff.h"
#endif

#if defined(D2L)
#include "ext.h"
#include "d2l.h"
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(DEB)
#undef DEB
#endif /*--- #if defined(DEB) ---*/
#include "manu.h"
#if !defined(DSL_2AB) || !defined(BT_ACCESS)
/* Deklaration von Name__manu_function() für PC-Treiber sicherstellen */
#define GENERATE_Name__manu_function
#endif/*--- #if !defined(DSL_2AB) || !defined(BT_ACCESS) ---*/
#if !defined(_transputer)
#include "manu_debug.h"
#endif

#define ERR DEBUG_LEVEL_ERROR
#undef WARN
#define WARN DEBUG_LEVEL_WARNING
#define INFO DEBUG_LEVEL_INFO
#define TRC DEBUG_LEVEL_TRACE
#define DEB(a,b,c)                      D_PRINTF_MANU(a, b, c);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static _cstruct GetBChannelInfo(unsigned Controller, _cstruct Data);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) || defined(BT_APDSL)
void ForwardToDevice(_cmsg *cmsg)
{
    static unsigned char msg[2048];
    cmsg->Subcommand = CAPI_REQ;      /* REQ->CONF-Umschaltung rückgängig machen */
    CAPI_CMSG_2_MESSAGE(cmsg, msg);
    E1_CAPI_Message_Send(msg);
}
#endif /*--- #if (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) || defined(BT_APDSL) ---*/

#if defined(DEBUG)
void printstruct(unsigned char *p)
{                 
#define buflen 256    
    char buf[buflen];
    char *b = buf;
    unsigned u, len;
    
    if (p == 0) return;
    if (*p == 0xFF)
        len = EXTRACT_WORD(p + 1) + 3;
    else
        len = *p + 1;
        
    for (u = 0; u < len; u++) {
        sprintf(b, "%02x ", *p);
        p++;
        b += 3;
        if (b >= (buf + buflen - 3)) {
            b = buf + buflen - 3;     
            break;
        }
    }
    *(b++) = '\n';
    *b = '\0';
    CA_PRINTF(buf);
}
#endif /* #if defined(DEBUG) */
/*-------------------------------------------------------------------------------------*\
 *                                                                                     *
 * Aufbau eines MANUFACTURER_REQ (AVM, Class 0)                                        *
 * ============================================                                        *
 *                                                                                     *
 * MANUFACTURER_REQ (_cdword ManuID, _cdword class, _cdword function, ...)             *
 *                                                                                     *
 *  class:  0 fuer alle AVM ManuReqs                                                   *
 *  class   256 fuer FRITZ!X                                                           *
 *  function    1: TraceTool                                                           *
 *  function    2: SPID Query Status                                                   *
 *  function    3: SPID Change                                                         *
 *  function    4: GetBChannelInfo                                                     *
 *  function    5: ATM Statistic                                                       *
 *  function    6: CAPIDebugger                                                        *
 *  function    7: ADSL Line Management                                                *
 *  function    8: reserviert für Stocki (Abraxas)                                     *
 *  function    9: Bluetooth                                                           *
 *  function   10: IWATCH TraceTool (obsolet ab 4.12.2002!) TODO!                      *
 *  function   11: Hardwareansteuerungen                                               *
 *  function   12: DSL/ATM (Status, Line Management, Statistic)                        *
 *  function   13: DSL Configuration                                                   *
 *  function   14: DECT Configuration                                                  *
 *  function   15: DECT Update                                                         *
 *  function   16: DECT PhoneBook                                                      *
 *  function   17: DECT TAM Status                                                     *
 *  function   97: VCOMM Control                                                       *
 *  function   98: VCOMM Enable/Disable                                                *
 *  function   99: TROJA                                                               *
 *                                                                                     *
 * Aufbau einer MANUFACTURER_CONF (AVM, Class 0)                                       *
 * =============================================                                       *
 *                                                                                     *
 * MANUFACTURER_CONF (_cdword ManuID, _cdword error, _cdword function, ...)            *
 *                                                                                     *
 *  error   0 : no processing error                                                    *
 *      1 : unknown class                                                              *
 *      2 : unknown function                                                           *
 *      3 : unknown bt-function                                                        *
 *      4 : function is busy                                                           *
 *     -1 : error at analogfunction                                                    *
 *    256 : false AnalogApplID                                                         *
 *  function    same as request                                                        *
 *                                                                                     *
\*-------------------------------------------------------------------------------------*/
void ManuREQHandler(_cmsg *cmsg)
{
    unsigned Controller;
    enum _manu_function Function;
    if (MANUFACTURER_REQ_MANUID(cmsg) != AVM_ID)
        return;

    Controller = (unsigned) ((cmsg->adr.adrController & 0x7F) - 1);
    Controller -= CAPI_INDEX;

    switch (MANUFACTURER_REQ_CLASS(cmsg))
    {
#       if defined(FRITZX)
        case CLASSab: /* FIXME: Kann auf 256 gesetzt werden */
			/* bei TRUE sendet die Funktion die Antwort selber */
            if (ManuREQHandler_FRITZX(cmsg)) return;
            break;
#       endif /*--- #if defined(FRITZX) ---*/
        case 0:
            Function = (enum _manu_function)MANUFACTURER_REQ_FUNCTION(cmsg);
            DEB(DEBUG_SUBID_MANU_MAIN, TRC, ("ManuREQHandler: Class 0, Function %s (%x)\n", Name__manu_function(Function), Function));
            switch(Function) {
#           if defined (TRACE)
            case 1:
            /* TODO: Case 10 ist obsolet! Sollte demnaechst entfernt werden. (vom 4.12.2002) */
            case 10:
                MANUFACTURER_REQ_MANUDATA(cmsg) = _TraceInit(Controller, cmsg->ApplId, MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
#           endif /*--- #if defined (TRACE) ---*/
#           if defined (USA)
#           if D_MAXCHANNEL > 1
#               error not yet implemented
#           endif /*--- #if D_MAXCHANNEL > 1 ---*/
            case 2: /*----- SPID Query Status -----*/
                MANUFACTURER_REQ_MANUDATA(cmsg) = SpidQueryState (MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
            case 3: /*----- SPID Change -----*/
                MANUFACTURER_REQ_MANUDATA(cmsg) = SpidChange (cmsg->ApplId, MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
#           endif /*--- #if defined (USA) ---*/
            case 4:
                MANUFACTURER_REQ_MANUDATA(cmsg) = GetBChannelInfo(Controller, MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
#           if defined(ATM)
            case 5:
                /* ATM-Geräte: Manu #5 wird im Treiber behandelt */
                MANUFACTURER_REQ_MANUDATA(cmsg) = ATM_ManuRequest(MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
#           elif defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)  /*--- #if defined(ATM) ---*/
            case 5:
                /* USB-Geräte (F!X USB): Manu #5 CAPI-Message wird komplett an den AP-X */
                /*                       weitergeschickt und dort behandelt/beantwortet */
                ForwardToDevice(cmsg);
                return;
#           endif /*--- #if defined(ATM) ---*/

#           if defined(CAPIDEBUGGER) && !defined(C_PASSIV)
            case 6:
                /* die Funktion sendet die Antwort selber, da Speicher gemalloct/freigegeben wird */
                CAPIDebugger(cmsg);
                return;
#           endif /*--- #if defined(CAPIDEBUGGER) && !defined(C_PASSIV) ---*/
#           if defined(ATM)
            case 7:
                /* ATM-Geräte: Manu #7 wird im Treiber behandelt */
                ManuREQHandler_ATM(cmsg, Controller);
                break;
#           elif defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)  /*--- #if defined(ATM) ---*/
            case 7:
                /* USB-Geräte (F!X USB): Manu #7 CAPI-Message wird komplett an den AP-X */
                /*                       weitergeschickt und dort behandelt/beantwortet */
                ForwardToDevice(cmsg);
                return;
#           elif (defined(DSL_2AB) && defined(BT_ACCESS))
            case 7:
                {
                    extern void BLK_DSLTestRequest(_cstruct RequestData);
                    BLK_DSLTestRequest(MANUFACTURER_REQ_MANUDATA(cmsg));
                    /*--- MANUFACTURER_REQ_MANUDATA(cmsg) = "\4\1\0\0\0"; ---*/
                }
                break;
#           endif /*--- #if defined(ATM) ---*/
#           if defined(VCOMM) || defined(BLUETOOTH)
            case 9:
                /* die Funktion sendet die Antwort selber, da Speicher gemalloct/freigegeben wird */
                if (BluetoothReqDispatcher(MANUFACTURER_REQ_MANUDATA(cmsg), cmsg))
                    return;
                break;
#           endif /*--- #if defined(VCOMM) || defined(BLUETOOTH) ---*/
#           if defined(BT_APDSL)
            case 11:
                /* für BT AP(-X) DSL: Manu #11 CAPI-Message wird komplett an den AP-X */
                /*                    weitergeschickt und dort behandelt/beantwortet */
                ForwardToDevice(cmsg);
                return;
#           else /*--- #if defined(BT_APDSL) ---*/
            case 11:
                ManuREQHandler_HARDWARE(cmsg);
                return;
#           endif /*--- #if defined(BT_APDSL) ---*/
#           if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))
            /* Anlage BT AP-X DSL: Manu #12 und #13 werden behandelt und confirmiert */
            /* oder:                                                                 */
            /* F!X-USB-Treiber: Manu #12 und #13 werden an den AP-X weitergereicht   */
            /*                  und dort behandelt/beantwortet (hier keine CONF!)    */
            /*                  (hier wird nur Zustand von Register und Listen für   */
            /*                  Powermanagement mitprotokolliert)                    */
            case 12:
                /* DSL/ATM */
                ManuREQHandler_DSLATM(cmsg);
#               if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
                MANUFACTURER_REQ_CLASS(cmsg) = 0;    /* event. Fehlerwerte ignorieren */
                ForwardToDevice(cmsg);
                return;
#               else
                break;
#               endif
            case 13:
                /* DSL Configuration */
                ManuREQHandler_DSLConfig(cmsg);
#               if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
                MANUFACTURER_REQ_CLASS(cmsg) = 0;    /* event. Fehlerwerte ignorieren */
                ForwardToDevice(cmsg);
                return;
#               else
                break;
#               endif
#           endif /*--- #if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) ---*/
#           if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
            case 14:
                /* DECT Configuration */
                MANUFACTURER_REQ_CLASS(cmsg) = ManuREQHandler_DECT(cmsg);
                break;
            case 15:
                /* DECT Update */
                MANUFACTURER_REQ_CLASS(cmsg) = ManuREQHandler_DECTUpdate(cmsg);
                break;
            case 16:
                /* DECT PhoneBook */
                MANUFACTURER_REQ_CLASS(cmsg) = ManuREQHandler_DECTPhoneBook(cmsg);
                break;
            case 17:
                /* DECT TAM Status */
                MANUFACTURER_REQ_CLASS(cmsg) = ManuREQHandler_DECTTAMStatus(cmsg);
                break;
            case 18:
                /* DECT Control */
                if (ManuREQHandler_DECTControl(cmsg) == FALSE)
                {
                    MANUFACTURER_REQ_CLASS(cmsg) = 3;
                }
                break;

#           endif /*--- #if CONFIG_FBOX_UBIK2 == 3 ---*/
#           if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__))
#           if D_MAXCHANNEL > 1
/*--- #               error not yet implemented ---*/
#           endif /*--- #if D_MAXCHANNEL > 1 ---*/
            case 97:
                MANUFACTURER_REQ_MANUDATA(cmsg) = VCommCtrl(cmsg->ApplId, MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
            case 98:
                MANUFACTURER_REQ_MANUDATA(cmsg) = VCommInit(cmsg->ApplId, MANUFACTURER_REQ_MANUDATA(cmsg));
                break;
#           endif /*--- #if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) ---*/
#           if defined (TROJA)
            case 99:
                /* bei TRUE sendet die Funktion die Antwort selber */
                if (TrojaReqDispatcher(MANUFACTURER_REQ_MANUDATA(cmsg), cmsg))
                    return;
                break;
#           endif /*--- #if defined (TROJA) ---*/
            case 512: /* reserved for NetOp Applikation an NDC */
            default:
                MANUFACTURER_REQ_CLASS(cmsg) = 2;
            }
            break;
        default:
            MANUFACTURER_REQ_CLASS(cmsg) = 1;
    };
    DEB(DEBUG_SUBID_MANU_MAIN, TRC, ("ManuREQHandler: %s conf: ManuData(%u) [%*B] \n",
        Name__manu_function((enum _manu_function)MANUFACTURER_REQ_FUNCTION(cmsg)),
        min(32, (cmsg->ManuData[0] == 0xFF ? (cmsg->ManuData[1] | (cmsg->ManuData[2] << 8)) + 3 : cmsg->ManuData[0] + 1)),
        min(32, (cmsg->ManuData[0] == 0xFF ? (cmsg->ManuData[1] | (cmsg->ManuData[2] << 8)) + 3 : cmsg->ManuData[0] + 1)),
        cmsg->ManuData));
    CAPI_CMSG_ANSWER (cmsg);
    CAPI_PUT_CMSG (cmsg);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ManuRESPHandler(_cmsg *cmsg)
{
    if (MANUFACTURER_RESP_MANUID(cmsg) != AVM_ID) return;

    switch (MANUFACTURER_RESP_CLASS(cmsg))
    {
        case 0:
            switch (MANUFACTURER_RESP_FUNCTION(cmsg))
            {
#           if defined (TROJA)
            case 99:
                ManuRESPHandler_TROJA(cmsg);
                break;
#           endif /*--- #if defined (TROJA) ---*/
            case 11:
                ManuRESPHandler_HARDWARE(cmsg);
                return;
            }
            break;
    }
}

/*-------------------------------------------------------------------------------------*\
 * AP DSL: CONFs vom Geräte für lokal vom PC-Treiber-Stack erzeugte Request abfangen
 * msg: vollständige CAPI-Message
 * RÜCKGABE: 0 = Message wurde abgefangen, darf NICHT weiter verwendet werden
 *           1 = Message uninteressant, soll anschließend normal weiterverarbeitet werden
\*-------------------------------------------------------------------------------------*/
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
unsigned int ManuCONFScanner(unsigned char *msg, unsigned int len)
{
    _cmsg          cmsg;
    unsigned char *p;
    unsigned int   Length;
    _cword         Service;

    if (len < (8 + 4 * sizeof(_cdword) +   /* CAPI-Header,Controller,ID,Class,Function */
               1 + sizeof(_cword)))        /* Data-struct-länge(min.),Service          */
    {
        return 1;
    }
    CAPI_MESSAGE_2_CMSG(&cmsg, msg);
    if (cmsg.Command == 0xFF &&
        cmsg.Subcommand == CAPI_CONF)
    {
CA_PRINTF("MANU: Conf-Scanner");
CA_PRINTF(", CONF: %*B\n", len, msg);
        switch (MANUFACTURER_CONF_FUNCTION(&cmsg))
        {
            case 12:
                p = extract_length(MANUFACTURER_CONF_MANUDATA(&cmsg), &Length);
                Service = extract_le_unaligned_word(p); p += sizeof(short);
                if (Service == 0 || Service == 2)    /* Register oder Listen? */
                {
                    return DSLATM_ConfCheck(&cmsg, Service);
                }
                return 1;

            case 13:
                p = extract_length(MANUFACTURER_CONF_MANUDATA(&cmsg), &Length);
                Service = extract_le_unaligned_word(p); p += sizeof(short);
                if (Service == manu_13_register)
                {
                    return DSLCFG_ConfCheck(&cmsg);
                }
                return 1;
        }
    }
    return 1;
}
#endif /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) ---*/

/*-------------------------------------------------------------------------------------*\
 * Aufbau eines GetBChannelInfo MANUFACTURER_REQ (AVM, Class 0, Function 4)            *
 *  _cstruct    Buffer  (Len >= 5+B_MAXHCHANNEL && Len < 254)                          *
 *                                                                                     *
 * Aufbau eines GetBChannelInfo MANUFACTURER_CONF (AVM, Class 0, Function 4)           *
 *  _cstruct    Data                                                                   *
 *            Octet 0:    Verbindung zum NTBA                                          *
 *            Octet 1:    Verbindung zur VsT                                           *
 *            Octet 2:    Verbindung zur VsT (SPID2, USA only! )                       *
 *            Octet 3..n: B-Kanal durchgeschaltet                                      *
 *  _cword      Anzahl der angemeldeten Anwendungen                                    *
 *                                                                                     *
\*-------------------------------------------------------------------------------------*/
static int GetAnzAppls(void)
{
    __ApplsFirstNext    ActAppl[1];
    _cap20_appl     *pAppl;
    int         Num = 0;

    CA_APPLDATA_FIRST(ActAppl);
    for (;;)
    {
        pAppl = (_cap20_appl *)ActAppl->Buffer;
        if (pAppl->inuse) Num++;
        if (CA_APPLDATA_NEXT(ActAppl) == NULL)
            break;
    }
    return Num;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static _cstruct GetBChannelInfo(unsigned Controller, _cstruct Data)
{
    int i;
    if (Data[0] < (3 + sizeof(_cword)+D_MAX_CHANs) )
    {
        Data[0] = 0;
        return Data;
    }
    i = GetAnzAppls();
    SET_WORD (&Data[1], (_cword)i);
#	if defined(D2L) && !defined(D2L_NT) /* ALADIN4 und Co. */
    Data[3] = ( BYTE ) d2l_get_d1_state( );
#   else
	Data[3] = (BYTE) D1_GetState(ChM_CreateChanId(ChC_DChanId, Controller));
#   endif /*--- #if defined(D2L) && !defined(D2L_NT) ---*/
#   if defined(NT_D_CHANNEL)
    if ((Controller >= NT_D_CHANNEL) && (Controller <= NT_D_CHANNEL_MAX))
    	Data[4] = ( BYTE ) Data[3]; /* Not supported at this time, immer so wie E1 */
    else
#   endif /*--- #if defined(NT_D_CHANNEL) ---*/
		Data[4] = (BYTE) D2_GetState(Controller);
    Data[5] = (BYTE) 0;
    for (i = 0; i < D_MAX_CHANs; i++)
    {
#		if defined (POTS_D_CHANNEL)
    	if (Controller == POTS_D_CHANNEL) {
    		if (i == 0) {
            	Data[6+i] = (BYTE) D3_BGetState(i + Controller * D_MAX_CHANs);
				if (Data[6+i] != 0) { 
					Data[3] = (BYTE)1; /* wir behaupten D1 und D2 sind immer aktiv, wenn B1 belegt */ 
					Data[4] = (BYTE)1; 
#if ((CONFIG_FBOX_UBIK2 != 1) && (CONFIG_FBOX_UBIK2 != 2))
				} else {
                    BYTE activ;
                    /*--- im Idle-Fall den POTS-Zustand ermitteln ---*/
                    extern unsigned int POTS_E1_ActiveState(void);
                    activ = (BYTE)POTS_E1_ActiveState();
					Data[3] = activ;
					Data[4] = activ; 
#endif
                }
			} else {
				Data[6+i] = 0; /* POTS hat nur einen B-Kanal */
			}
    	} else
#		endif
#		if defined (NT_D_CHANNEL)
    	if ((Controller >= NT_D_CHANNEL) && (Controller <= NT_D_CHANNEL_MAX))
        {
            Data[6+i] = (BYTE) D3N_BGetState(i + Controller * D_MAX_CHANs);
        }
        else
#		endif
        {
            Data[6+i] = (BYTE) D3_BGetState(i + Controller * D_MAX_CHANs);
        }
    }
#	if defined (SIP_D_CHANNEL)
    if (Controller == SIP_D_CHANNEL) {
		Data[3] = (BYTE)1; /* wir behaupten D1 und D2 sind immer aktiv */ 
		Data[4] = (BYTE)1; 
#		if (ADD_SIP_BCHANNEL > 0)
    	for (i = D_MAX_CHANs; i < (D_MAX_CHANs+ ADD_SIP_BCHANNEL); i++) {
    		if (Data[0] < (3 + sizeof(_cword)+ i)) break;
            Data[6+i] = (BYTE) D3_BGetState(i + SIP_D_CHANNEL * D_MAX_CHANs);
		}
#		elif defined (NT_D_CHANNEL) && defined(POTS_D_CHANNEL)/* 3*SIP mit 3. B-Kanal von POTS*/
		if (Data[0] >= (3 + sizeof(_cword)+ D_MAX_CHANs + 1)) {
            Data[6+D_MAX_CHANs] = (BYTE) D3_BGetState((POTS_D_CHANNEL * D_MAX_CHANs) + 1);
			Data[0] = (BYTE)(3 + sizeof(_cword) + D_MAX_CHANs + 1);
			return Data;
		}
#		endif
		Data[0] = (BYTE)(3 + sizeof(_cword) + i);
		return Data;
	}
#	endif
    Data[0] = (BYTE)(3 + sizeof(_cword) + D_MAX_CHANs);
    return Data;
}

/*-------------------------------------------------------------------------------------*\
 *                                                                                     *
 *                                                                                     *
 *     Bluetooth Manufacturer Schnittstelle (Class 0, Function 9)                      *
 *                                                                                     *
 *                                                                                     *
\*-------------------------------------------------------------------------------------*/
extern void MANU_Ind(BYTE __far *buf)
{
    CA_PUT_MESSAGE(buf);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void CAP_MRelease(_cword ApplId)
{
#if defined(BT_APDSL)
    unsigned char Msg[8];
    unsigned char *p;
#endif

    CAP_MRelease_TRACE(ApplId);
    CAP_MRelease_ATM(ApplId);
    CAP_MRelease_TROJA(ApplId);
    CAP_MRelease_BLUETOOTH(ApplId);
    CAP_MRelease_VCOMM_USB(ApplId);
#   if !defined(TRACE) && !defined(ATM) && !defined(BLUETOOTH)
    NOT_USED(ApplId);
#   endif /*--- #if !defined(TRACE) && !defined(ATM) && !defined(BLUETOOTH) ---*/
#   if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))
    CAP_MRelease_DSLATM(ApplId);
    CAP_MRelease_DSLCFG(ApplId);
#   endif /*--- #if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) ---*/
#if defined(BT_APDSL)
    p = add_word(Msg, 0x0008);
    p = add_word(p, ApplId);
    p = add_byte(p, CAPI_REMOTE_RELEASE);
    p = add_byte(p, CAPI_REQ);
    p = add_word(p, 0);
    E1_CAPI_Message_Send(Msg);
#endif
#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
    CAP_MRelease_DECT(ApplId);
    CAP_MRelease_DECTUpdate(ApplId);
    CAP_MRelease_DECTPhoneBook(ApplId);
    CAP_MRelease_DECTTAMStatus(ApplId);
#endif /*--- #if CONFIG_FBOX_UBIK2 == 3 ---*/
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void CAP_MInit(void)
{
    CAP_MInit_TRACE();
    CAP_MInit_VCOMM();
    CAP_MInit_USA();
    CAP_MInit_TROJA();
    CAP_MInit_ATM();
    CAP_MInit_VCOMM_USB();
#   if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2))
    CAP_MInit_DSLATM();
    CAP_MInit_DSLCFG();
#   endif /*--- #if (defined(DSL_2AB) && defined(BT_ACCESS)) || (defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)) ---*/
#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
    CAP_MInit_DECT();
    CAP_MInit_DECTUpdate();
    CAP_MInit_DECTPhoneBook();
    CAP_MInit_DECTTAMStatus();
#endif /*--- #if CONFIG_FBOX_UBIK2 == 3 ---*/
}

#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MPowerUpTrigger(void)
{
    /* AP-PC-Treiber: registrierte Appl. bei PowerUp erneut im AP registrieren lassen */
CA_PRINTF("MANU: Trigger is called!\n");
    CAP_MPowerUp_DSLATM();
    CAP_MPowerUp_DSLCFG();
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void CAP_MPowerUp(void)
{
    /* AP-PC-Treiber: Callback anmelden für Senden über den CAPI-Message-Kanal */
CA_PRINTF("MANU: now setting callback function\n");
    Transparent_CAPI_Message_PowerUpTrigger(&CAP_MPowerUpTrigger);
}
#endif  /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
extern void CAP_MInitResetAllRessourcen(void)
{
#   if defined(TRACE)
    Trace_ResetAllRessourcen();
#   endif /*--- #if defined(TRACE) ---*/
    TrojaResetAll();
    CAP_MInit();
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__)) */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern unsigned Manu_SaveData(unsigned char *Dest, unsigned MaxLen)
{
    unsigned char *p;
    unsigned len;

    p = Dest;

    len = Manu_SaveData_TROJA(Dest, MaxLen);
    p += len;
    MaxLen -= len;

    len = Manu_SaveData_TRACE(Dest, MaxLen);
    p += len;
    MaxLen -= len;

    return (unsigned) (p - Dest);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void Manu_RestoreData(unsigned char *Source, unsigned DataLen)
{
#   if !defined(TRACE) && !defined(TROJA)
    NOT_USED(DataLen);
#   endif /*--- #if !defined(TRACE) && !defined(TROJA) ---*/
    Source += Manu_RestoreData_TROJA(Source, DataLen);
    Source += Manu_RestoreData_TRACE(Source, DataLen);
}
#endif /*--- #ifndef MANUMAIN_C ---*/

