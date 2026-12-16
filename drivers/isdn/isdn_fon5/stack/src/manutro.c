/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manutro.c 1.14 2006/10/16 17:09:38Z strevisany Exp $

    $Id: manutro.c 1.14 2006/10/16 17:09:38Z strevisany Exp $

    $Log: manutro.c $
    Revision 1.14  2006/10/16 17:09:38Z  strevisany
    Revision 1.13  2006/07/21 16:15:43Z  strevisany
    Revision 1.12  2006/02/16 18:00:30Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.11  2006/01/30 16:20:08Z  strevisany
    - Calllog wenn Troja aktiviert
    Revision 1.10  2005/09/06 13:57:22Z  strevisany
    - Traja betrachtet nicht mehr Controllerbeogenen INFO_Request bis auf Keypad und Facilitydata
    Revision 1.9  2005/08/25 16:33:59Z  strevisany
    Revision 1.8  2005/08/25 08:43:23Z  strevisany
    - Troja jetzt auch mit Nachfrage
    Revision 1.7  2005/08/19 07:32:53Z  strevisany
    Revision 1.6  2004/08/06 10:57:39Z  MPlein
    -MP: Plattform 64 Bit
    Revision 1.5  2004/02/10 12:28:38Z  NPansch
    - NP/ST: für AR7: Teile trotz gesetztem FRITZX reinnehmen
    Revision 1.4  2004/02/10 11:52:17Z  klinde
    ausführlichere Debugausgabe
    Revision 1.3  2003/05/27 08:20:59Z  NPansch
    - NP/KL: ManuDebugPrintf()
    Revision 1.2  2003/02/14 15:52:15Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:09Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUTRO_C
#define MANUTRO_C

#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif
#include "manutroi.h"
#include "d3_data.h"
#include "d3data.h"
#include "queues.h"
#include "err20.h"
#if defined(NT_D_CHANNEL)
#include "d3n_capiinterface.h"
#endif

#if defined(TROJA)

#if defined(FRITZX)
#include "manufx.h"
#include "capidef.h"
#endif                 

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined (DEBUG)
#define TROJA_DIRECTION_STRING(a)   (a == TROJA_DIRECTION_ABGEHEND ? "TROJA_DIRECTION_ABGEHEND" :       \
                                     a == TROJA_DIRECTION_ANKOMMEND ? "TROJA_DIRECTION_ANKOMMEND" :      \
                                     a == TROJA_DIRECTION_CALLFORWARDING ? "TROJA_DIRECTION_CALLFORWARDING" : \
                                     "Error: unknown TROJA_DIRECTION")
#else /*--- #if defined (DEBUG) ---*/
#define TROJA_DIRECTION_STRING(a)
#endif /*--- #else ---*/ /*--- #if defined (DEBUG) ---*/
#define TROJA_MODE_ALLES_VERBOTEN_AUSSER    0
#define TROJA_MODE_ALLES_ERLAUBT_AUSSER     1

extern void SendDisconnectToAppls (_cmsg *msg, PLCI plci, _cword reason);

#define GetInterface(cmsg)  (((_cword)(cmsg)->adr.adrController & 0x7F) - 1 - CAPI_INDEX)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_TROJA(void)
{
    memset(&TrojaData, 0, sizeof(TrojaData));
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_TROJA(_cword ApplId)
{      
    USHORT  Msg;
    int32   plci, pInfo;
    BCHAN   BChan;    
    
    if (ApplId == TrojaData.ApplId) {
        TrojaData.ApplId = 0;
        while (TROJA_MsgAvail()) {
            Msg = TROJA_Dequeue32(&plci, &pInfo, &BChan);
            if (pInfo != 0)
                MEM_SubFree(NULL, (void*)pInfo);
        }
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ManuRESPHandler_TROJA(_cmsg *cmsg)
{
    TrojaRespDispatcher(MANUFACTURER_RESP_MANUDATA(cmsg), cmsg);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void TrojaResetParam(TrojaParam_t *TP)
{
    unsigned u;

    TP->Mode = TROJA_MODE_ALLES_ERLAUBT_AUSSER;
    for (u = 0; u < 3; u++)
    {
        if (TP->Liste[u] != NULL)
        {
            MEM_SubFree(NULL, TP->Liste[u]);
            TP->Liste[u] = NULL;
        }
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void TrojaReset(TrojaData_t *TD)
{
    USHORT  Msg;
    int32   plci, pInfo;
    BCHAN   BChan;

    TrojaResetParam( &(TD->TP[0]) );
    TrojaResetParam( &(TD->TP[1]) );

    TrojaData.Enabled = 0;
    TrojaData.ApplId = 0;
    TrojaData.AnonymeRufe = 0;
    while (TROJA_MsgAvail()) {
        Msg = TROJA_Dequeue32(&plci, &pInfo, &BChan);
        if (pInfo != 0)
            MEM_SubFree(NULL, (void*)pInfo);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))
void TrojaResetAll(void)
{
    TrojaReset(&TrojaData);
}
#endif /* defined(C_PASSIV) && (!defined(FRITZX) || defined(__linux__))*/

/*-------------------------------------------------------------------------------------*\
 * Pruefmakros fuer Troja Funktion 0x0003 (Einstellungen schreiben)
\*-------------------------------------------------------------------------------------*/
#define CheckLen(a)     if (Data >= Ende) { \
                            SET_WORD(&answer[4], a); \
                            goto ReturnError; \
                        }

#define ReturnError(b)  {SET_WORD(&answer[4], b); \
                        goto ReturnError;}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int TrojaReqDispatcher(_cstruct ManuData, _cmsg *cmsg)
{
    unsigned char *Data;
    unsigned ManuParamLen, len;
    unsigned TrojaFunction;

    Data = ManuData;
    ManuDebugPrintf( ("TrojaReqDispatcher: ") );
    /* printstruct(Data); */
    ManuParamLen = StructLen(&Data); /* setzt Data hinter die Länge */
    if (ManuParamLen < 3)
    {
        MANUFACTURER_REQ_MANUDATA(cmsg) = (_cstruct)"\x00";
        MANUFACTURER_REQ_CLASS(cmsg) = 2; /*--- unknown function ---*/
        info(0);
        return FALSE;
    }
    TrojaFunction = EXTRACT_WORD(Data);
    Data += sizeof(_cword);
    len = StructLen(&Data);
    /* Data zeigt jetzt auf das erste Byte im Troja Function Specific Parameter */
    switch (TrojaFunction) {

    case 0x0000: { /* Anmeldung */
        static unsigned char answer[6] = {'\x05','\x00','\x00','\x02','\x00','\x00'};
        static unsigned char auth_ind[8] = {'\x07','\x01','\x00','\x04','\x01','\x02','\x03','\x04'};
        /* unsigned Error; */

        ManuDebugPrintf( ("TrojaFkt 0x0000: Anmeldung\n") );
        /* nicht autorisierter Zugriff */
        if (TrojaData.ApplId != 0) {
			MANUFACTURER_REQ_CLASS(cmsg) = 2; /*--- unknown function ---*/
            break;
        }
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_WORD(&answer[4], 0); /* Fehlerwert nullen */
#if 0  /* TODO */
        Error = TrojaAnmeldung();
        if (Error != 0) {
            /*--- ManuDebugPrintf( ("TrojaAnmeldung fehlgeschlagen(%u)\n", Error) ); ---*/
            SET_WORD(&answer[4], (_cword)Error);
            break;
        }
#endif
        cmsg->Subcommand = CAPI_IND;
        MANUFACTURER_IND_MANUDATA(cmsg) = auth_ind;
        ManuDebugPrintf( ("Sende AuthenticationInd\n") );
        CAPI_PUT_CMSG (cmsg);
        return TRUE;
    }
    case 0x0002: { /* Abmeldung */
        static unsigned char answer[6] = {'\x05','\x02','\x00','\x02','\x00','\x00'};
        /* unsigned Error; */

        ManuDebugPrintf( ("TrojaFkt 0x0002: Abmeldung\n") );
        /* nicht autorisierter Zugriff */
        if (TrojaData.ApplId != cmsg->ApplId) {
			MANUFACTURER_REQ_CLASS(cmsg) = 2; /*--- unknown function ---*/
            break;
        }
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_WORD(&answer[4], 0); /* Fehlerwert nullen */
#if 0  /* TODO */
        Error = TrojaAbmeldung();
        if (Error != 0) {
            /*--- ManuDebugPrintf( ("TrojaAbmeldung fehlgeschlagen(%u)\n", Error) ); ---*/
            SET_WORD(&answer[4], (_cword)Error);
            break;
        }
#endif
        TrojaData.ApplId = 0;
        break;
    }
    case 0x0003: { /* Einstellungen schreiben */
        static unsigned char answer[6] = {'\x05','\x03','\x00','\x02','\x00','\x00'};
        TrojaData_t TrojaNeu;
        unsigned char *Liste;
        unsigned char *Ende;
        unsigned u, v;

        ManuDebugPrintf( ("TrojaFkt 0x0003: Einstellungen schreiben\n") );
        /* nicht autorisierter Zugriff */
        if (TrojaData.ApplId != cmsg->ApplId) {
			MANUFACTURER_REQ_CLASS(cmsg) = 2; /*--- unknown function ---*/
            break;
        }
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_WORD(&answer[4], 0); /* Fehlerwert nullen */
        memset(&TrojaNeu, 0, sizeof(TrojaNeu));

        if (len < 24) ReturnError(1); /* Minimallänge prüfen */

        Ende = Data + len;
        /* für ankommend / abgehend je ein mal */
        for (u = 0; u < 2; u++) {
            /*----- Data zeigt auf Mode -----*/
            TrojaNeu.TP[u].Mode = EXTRACT_WORD(Data);
            ManuDebugPrintf( ("%s: Mode(%d)\n",
                    TROJA_DIRECTION_STRING(u),
                    TrojaNeu.TP[u].Mode) );
            if (TrojaNeu.TP[u].Mode > 1) ReturnError(2); /* Wertebereich für Mode */

            Data += sizeof(_cword);
            CheckLen(3);
            /*----- pro Nummernliste (3) je einmal -----*/
            for (v = 0; v < 3; v++) {
                Liste = Data;
                len = StructLen(&Data);
                if (len < 2) ReturnError(4);
                len += (unsigned)(Data - Liste); /* die Structlänge mitrechnen */
                TrojaNeu.TP[u].Liste[v] = MEM_SubAlloc (NULL, len);
                if (TrojaNeu.TP[u].Liste[v] == 0) ReturnError(5);
                if ((Liste[len - 2] != 0) || (Liste[len - 1] != 0)) ReturnError(6);
                memcpy(TrojaNeu.TP[u].Liste[v], Liste, len);
#               if defined(DEBUG)
                {
                    unsigned char *p = Data;
                    for (;;) {
                        if (*p == 0) {
                            if (*(p+1) == 0) break;
                            *p = ';';
                        }
                        p++;
                    }
                }
#               endif
                ManuDebugPrintf( ("Liste[%d]:(%s)\n", v, Data) );
                Data = Liste + len;
                CheckLen(7);
            }
        }
        TrojaNeu.AnonymeRufe = EXTRACT_WORD(Data);
        ManuDebugPrintf( ("AnonymeRufe(%d)\n", TrojaNeu.AnonymeRufe) );
        if (TrojaNeu.AnonymeRufe > 2) ReturnError(8); /* Wertebereich für Anonyme Rufe */

        /* ApplId retten */
        TrojaNeu.ApplId = TrojaData.ApplId;
        TrojaReset(&TrojaData);
        TrojaData = TrojaNeu;
        TrojaData.Enabled = TRUE;
        ManuDebugPrintf( ("Einstellungen schreiben erfolgreich\n") );
        break;

ReturnError:
        ManuDebugPrintf( ("Einstellungen schreiben fehlgeschlagen(%d)\n", EXTRACT_WORD(&answer[4])) );
        TrojaReset(&TrojaNeu);
        break;

    }
    case 0x0004: { /* Einstellungen lesen */
        static unsigned char answer[4] = {'\x03','\x04','\x00','\x00'};
        unsigned char *TD;
        unsigned char *dummy;
        unsigned char *data;
        unsigned len;
        unsigned u,v;

        ManuDebugPrintf( ("TrojaFkt 0x0004: Einstellungen lesen\n") );
        /* nicht autorisierter Zugriff */
        if (TrojaData.ApplId != cmsg->ApplId) {
			MANUFACTURER_REQ_CLASS(cmsg) = 2; /*--- unknown function ---*/
            break;
        }
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        if (!TrojaData.Enabled) {
            return FALSE;
        }
        /* zuerst die benötigte Länge feststellen */
        len = 0;
        for (u = 0; u < 2; u++) {
            for (v = 0; v < 3; v++) {
                dummy = TrojaData.TP[u].Liste[v];
                if (*dummy == 0xff)
                    len += EXTRACT_WORD(dummy + 1) + 3;
                else
                    len += *dummy + 1;
            }
        }
        len += 4 * sizeof(_cword) + 3 + 3;

        /* Speicher holen */
        TD = (unsigned char *)MEM_SubAlloc(NULL, len);
        if (TD == 0) break;
        assert(TD != 0);

        /* Message erstellen */
        data = TD + 1; /* Platz für Structlen vorsehen */
        SET_WORD(data, 0x0003); /* Troja Function */
        data += 2 + 1; /* word + noch ne Structlen */
        for (u = 0; u < 2; u++) {
            SET_WORD(data, TrojaData.TP[u].Mode);
            data += 2;
            for (v = 0; v < 3; v++) {
                dummy = TrojaData.TP[u].Liste[v];
                if (*dummy == 0xff)
                    len = EXTRACT_WORD(dummy + 1) + 3;
                else
                    len = *dummy + 1;
                memcpy(data, dummy, len);
                data += len;
            }
        }
        SET_WORD(data, TrojaData.AnonymeRufe);
        data += 2;

        len = (unsigned) (data - (TD + 4));
        len += SetStructLen(TD + 3, len) + 2;
        SetStructLen(TD, len);

        MANUFACTURER_REQ_MANUDATA(cmsg) = TD;
        CAPI_CMSG_ANSWER (cmsg);
        CAPI_PUT_CMSG (cmsg);
        MEM_SubFree(NULL, TD);
        return TRUE;
    }
    default:
        ManuDebugPrintf( ("TrojaResp 0x%04x: unbekannter TrojaReq\n", TrojaFunction) );
		MANUFACTURER_REQ_CLASS(cmsg) = 2; /*--- unknown function ---*/
    }
    return FALSE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void TrojaRespDispatcher(_cstruct ManuData, _cmsg *cmsg)
{
    unsigned char *Data;
    unsigned ManuParamLen, len;
    unsigned TrojaFunction;

    Data = ManuData;
    ManuDebugPrintf( ("TrojaRespDispatcher: ") );
    printstruct(Data);
    ManuParamLen = StructLen(&Data); /* setzt Data hinter die Länge */
    if (ManuParamLen < 3) {
        info(0);
        return;
    }
    TrojaFunction = EXTRACT_WORD(Data);
    Data += sizeof(_cword);
    len = StructLen(&Data);
    switch (TrojaFunction) {

    case 0x0001: { /* Authentifizierung */
        static unsigned char anmeld_conf[6] = {'\x05','\x00','\x00','\x02','\x00','\x00'};
        /* unsigned Error; */

        ManuDebugPrintf( ("TrojaResp 0x0001: Authentifizierung\n") );
        /* nicht autorisierter Zugriff */
        if (TrojaData.ApplId != 0) {
            break;
        }
        if (len < 1) {
            SET_WORD(&anmeld_conf[4], 1);
            goto SendConf;
        }
#if 0  /* TODO: Authentifizierung testen */
        Error = TrojaAuthenticate(Data, len);
        if (Error != 0) {
            /*--- ManuDebugPrintf( ("TrojaAnmeldung fehlgeschlagen(%u)\n", Error) ); ---*/
            SET_WORD(&anmeld_conf[4], (_cword)Error);
            goto SendConf;
        }
#endif
        /* Nur wenn alles gut geht wird die ApplID gemerkt */
        TrojaData.ApplId = cmsg->ApplId;

SendConf:
        MANUFACTURER_RESP_MANUDATA(cmsg) = anmeld_conf;
        cmsg->Subcommand = CAPI_CONF;
        ManuDebugPrintf( ("send AnmeldeConf\n") );
        CAPI_PUT_CMSG (cmsg);
        break;
    }
    case 0x0005: { /* Intruder Alert */
        unsigned Accept;
        unsigned Handle;
        int32   plci;
        int32   pInfo;
        BCHAN   BChan;    
        USHORT  Msg;
        _cmsg   cmsg_out;
                
        ManuDebugPrintf( ("TrojaResp 0x0005: Intruder Alert\n") );
        /* nicht autorisierter Zugriff */
        if (TrojaData.ApplId != cmsg->ApplId) {
            break;
		}
        if (len < 4) {
            ManuDebugPrintf( ("Intruder Alert Resp fehlerhaft, Länge < 4\n") );
            break;
        }
        Accept = EXTRACT_WORD(Data);
        Data += sizeof(_cword);
        Handle = EXTRACT_WORD(Data);
        
        ManuDebugPrintf( ("Intruder Alert Resp: Accept(%u) Handle(0x%04x)\n", Accept, Handle) );
                    
        if (! (Handle & 0x8000)) break; /* keine Rückfrage, nix eingequeued */
        Handle &= 0x7FFF;
        if (Accept) {
            switch (Handle) {
            case TROJA_DIRECTION_ANKOMMEND: /* 1 */
                ManuDebugPrintf( ("Intruder Alert Resp: erlaubt, ankommend\n") );
                /* bei ankommender Richtung wird nichts eingequeued */
                return;
                
            case TROJA_DIRECTION_ABGEHEND:  /* 0 */
                /* SETUP oder INFO */
                if (!TROJA_MsgAvail()) break;
                Msg = TROJA_Dequeue32(&plci, &pInfo, &BChan);
                if (Msg == NL_ESTABLISH_REQ) {
                    CAP_PLCIState(plci) = CAP_PLCI_STATE_1;
                    ManuDebugPrintf( ("Intruder Alert Resp: erlaubt, abgehend SETUP\n") );
                } 
                else {
                    ManuDebugPrintf( ("Intruder Alert Resp: erlaubt, abgehend INFO\n") );
                }
                printstruct( ((D3_SETUP_INFO *)pInfo)->CalledPartyNumber );
                D3_Enqueue32 (Msg, plci, pInfo, BChan);
                break;
                
            case TROJA_DIRECTION_CALLFORWARDING: {/* 2 */
                /* Call Forwarding oder Call Deflection */
                static BYTE Conf[6] = { 5, 0, 0, 2, 0x00, 0x00 };   /*----- return value -----*/
                
                ManuDebugPrintf( ("Intruder Alert Resp: erlaubt, Call Forwarding\n") );
                if (!TROJA_MsgAvail()) break;
                Msg = TROJA_Dequeue32(&plci, &pInfo, &BChan);
                assert(Msg == SUPPLSERVICE_REQ);
                if (Msg != SUPPLSERVICE_REQ) return;
                D3_Enqueue32 (Msg, plci, pInfo, BChan);
                if ( ((D3_CFSETUPINFO*)pInfo)->Operation == CFCallDeflection) {
                    /*----- damit wird diese Applikation die aktive -----*/
                    CAP_PLCIActAppl(plci)   = CAP_PLCIpApplbyI(plci, ((D3_CFSETUPINFO*)pInfo)->ApplId);
                    CAP_PLCIActState(plci)  = &(CAP_PLCIStatebyI(plci, ((D3_CFSETUPINFO*)pInfo)->ApplId));
                    CAP_PLCIState(plci)     = CAP_PLCI_STATE_5;
                    /*----- jetzt die eventuell anderen Disconnect'en -----*/
                    SendDisconnectToAppls(&cmsg_out, plci, ERR_AnotherApplicationGotCall);
                }         
                FACILITY_CONF_HEADER(&cmsg_out, ((D3_CFSETUPINFO*)pInfo)->ApplId, ((D3_CFSETUPINFO*)pInfo)->MsgNumber, 
                                    ((D3_CFSETUPINFO*)pInfo)->Controller);
                FACILITY_CONF_INFO(&cmsg_out) = 0;
                FACILITY_CONF_FACILITYSELECTOR(&cmsg_out) = 0x0003;
                FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(&cmsg_out) = (_cstruct) Conf;
                if (((D3_CFSETUPINFO*)pInfo)->Operation == CFCallDeflection)
                    SET_WORD (&Conf[1], 0x000D);
                else
                    SET_WORD (&Conf[1], 0x0009);

                CAPI_PUT_CMSG (&cmsg_out);
                break;
            }
            }
        }
        else { /* abgelehnt */
            switch (Handle) {
            case TROJA_DIRECTION_ANKOMMEND: /* 1 */
                ManuDebugPrintf( ("Intruder Alert Resp: verboten, ankommend\n") );
                /* nichts machen, die Anwendung kann den Ruf per CONNECT_RESP einfach ablehnen */
                return;
                
            case TROJA_DIRECTION_ABGEHEND: /* 0 */
                /* SETUP oder INFO */
                if (!TROJA_MsgAvail()) break;
                Msg = TROJA_Dequeue32(&plci, &pInfo, &BChan);
                if (Msg == NL_ESTABLISH_REQ) {
                    CAP_PLCIState(plci) = CAP_PLCI_STATE_1;
                    ManuDebugPrintf( ("Intruder Alert Resp: verboten, abgehend SETUP\n") );
#if defined(NT_D_CHANNEL)
        			if ((GetInterface(cmsg) >= NT_D_CHANNEL) && (GetInterface(cmsg) <= NT_D_CHANNEL_MAX)) {
                        ManuDebugPrintf( ("Intruder Alert Resp: verboten, abgehend SETUP, Interface == NT_D_CHANNEL\n") );
                        //D3N_ForceLocalReleaseInd (plci, D3_REASON_CALLCONTROLSUPERVISION, 0, (ChT_ChannelId)CAP_PLCIDChan(plci));
                    }
                    else
#endif
                    {
                        ManuDebugPrintf( ("Intruder Alert Resp: verboten, abgehend SETUP, Interface != NT_D_CHANNEL\n") );
                        D3_ForceLocalReleaseInd (plci, D3_REASON_CALLCONTROLSUPERVISION, 0, (ChT_ChannelId)CAP_PLCIDChan(plci));
                    }
                    MEM_SubFree(NULL, (void*)pInfo);
                }
                else { /* NL_INFO_REQ */
                    ManuDebugPrintf( ("Intruder Alert Resp: verboten, abgehend INFO\n") );
                    ((D3_SETUP_INFO *)pInfo)->RejCause = rj_CallControlSupervision;
                    D3_Enqueue32 (NL_RELEASE_REQ, plci, QUEUE_Ptr2Param(pInfo), CAP_PLCIDChan(plci));
                }
                break;
                
            case TROJA_DIRECTION_CALLFORWARDING: { /* 2 */
                static BYTE Conf[6] = { 5, 0, 0, 2, 0x05, 0x33 };   /*----- return value ! -----*/
                
                ManuDebugPrintf( ("Intruder Alert Resp: verboten, Call Forwarding\n") );
                if (!TROJA_MsgAvail()) break;
                Msg = TROJA_Dequeue32(&plci, &pInfo, &BChan);
                FACILITY_CONF_HEADER(&cmsg_out, ((D3_CFSETUPINFO*)pInfo)->ApplId, ((D3_CFSETUPINFO*)pInfo)->MsgNumber, 
                                    ((D3_CFSETUPINFO*)pInfo)->Controller);
                FACILITY_CONF_INFO(&cmsg_out) = 0;
                FACILITY_CONF_FACILITYSELECTOR(&cmsg_out) = 0x0003;
                FACILITY_CONF_FACILITYCONFIRMATIONPARAMETER(&cmsg_out) = (_cstruct) Conf;
                if (((D3_CFSETUPINFO*)pInfo)->Operation == CFCallDeflection)
                    SET_WORD (&Conf[1], 0x000D);
                else
                    SET_WORD (&Conf[1], 0x0009);

                CAPI_PUT_CMSG (&cmsg_out);
                MEM_SubFree (NULL, (void*)pInfo);
                break;
            }
            }

        }
        break;
    }
    case 0x0006: /* Log */
        break;
    default:
        ManuDebugPrintf( ("TrojaResp 0x%04x: unbekannte TrojaResp\n", TrojaFunction) );
        break;
    }
    //MEM_SubPrintUsed(NULL, __FILE__, __LINE__);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static int patcmp(char *pattern, char *str) {
    unsigned l1, l2, x;
    int result = 0;

    l1 = (unsigned)strlen(pattern);
    l2 = (unsigned)strlen(str);
    for (x=0; x<l1; x++) {
        if (pattern[x] == '*') break;
    }
    if (x == l1) {
        return strcmp(pattern, str);
    }
    /*----- es ist ein Stern im Pattern vorhanden -----*/
    if (x > 0) {
        /*----- es ist Text vor dem Stern vorhanden -----*/
        result = strncmp(pattern, str, x);
        if (result != 0) return result;
    }
    if (x == (l1 - 1)) {
        /*----- Stern ist letztes Zeichen -----*/
        return result;
    }
    /*----- es ist Text nach dem Stern vorhanden -----*/
    if ((l1 - 1 - x) > (l2 - x)) {
        /*----- Pattern ist laenger als String -----*/
        return 1;
    }
    /*----- String ist mindestens so lang wie pattern -----*/
    return strcmp(pattern + x + 1, str + l2 - (l1 - x - 1));
}

/*-------------------------------------------------------------------------------------*\
 * Liste: Struct
 * TRUE: Nummer in Liste gefunden
 * FALSE: Nummer nicht gefunden
\*-------------------------------------------------------------------------------------*/
static BOOL FindNumberInList(unsigned char *Liste, char *TelNr)
{
    assert(Liste != 0);
    assert(TelNr != 0);
    if (*Liste == 0xff) Liste +=3;
    else Liste++;

    ManuDebugPrintf( ("Nummer(%s) wird verglichen mit\n", TelNr) );
    while (*Liste != 0) {
        ManuDebugPrintf( ("-- (%s)\n", (char *)Liste) );
        if (patcmp((char *)Liste, TelNr) == 0) {
            /* Treffer */
            return TRUE;
        }
        /* zu nächster Nummer springen */
        while (*Liste != 0) Liste++;  /* Null suchen */
        Liste++;     /* zeigt jetzt auf erstes Byte hinter der Null */
    }
    return FALSE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static void SendIntruderAlert(_cword Richtung,
                                  _cword Rueckfrage,
                                  _cword ApplID,
                                  _cword CIPValue,
                                  _cword Handle,
                                  char *RufNr)
{
    _cmsg cmsg;
    unsigned len, slen;
    unsigned char *buf;
    unsigned char *data;

    assert(RufNr != 0);
    ManuDebugPrintf( ("SendIntruderAlert: Richtung(%s) Rueckfrage(%d) ApplID(%d) CIPValue(%d) Handle(0x%04x) RufNr(%s)  TrojaData.ApplId(%d)\n",
                TROJA_DIRECTION_STRING(Richtung),
                Rueckfrage, ApplID, CIPValue, Handle, RufNr, TrojaData.ApplId) );
    if (TrojaData.ApplId == 0) return;
    slen = (unsigned)strlen(RufNr) + 1;

    len = slen + 3 + 6 * sizeof(_cword) + 3 + 3;

    buf = (unsigned char *)MEM_SubAlloc(NULL, len);
    if (buf == 0) return;
    data = buf + 1;
    SET_WORD(data, 0x0005); /* Troja function */
    data += 2 + 1;
    SET_WORD(data, Richtung);
    data += 2;
    SET_WORD(data, Rueckfrage);
    data += 2;
    SET_WORD(data, ApplID);
    data += 2;
    SET_WORD(data, CIPValue);
    data += 2;
    SET_WORD(data, Handle);
    data += 2;
    if (slen < 0xff) {
        *(data++) = (unsigned char)slen;
    }
    else {
        *(data++) = 0xFF;
        SET_WORD(data, (unsigned short)slen);
        data += 2;
    }
    memcpy(data, RufNr, slen);
    data += slen;

    len = (unsigned) (data - (buf + 4));
    len += SetStructLen(buf + 3, len) + 2;
    SetStructLen(buf, len);
    MANUFACTURER_IND_HEADER(&cmsg, TrojaData.ApplId, 0, (_cword)(CAPI_INDEX + 1));
    MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
    MANUFACTURER_IND_CLASS(&cmsg) = 0;
    MANUFACTURER_IND_FUNCTION(&cmsg) = 99; /* Troja */
    MANUFACTURER_IND_MANUDATA(&cmsg) = buf;
    CAPI_PUT_CMSG (&cmsg);
    MEM_SubFree(NULL, buf);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void FilterNumberString(char *Number);
void FilterNumberString(char *Number)
{
    char *Src, *Dest;

    assert(Number);
    Src = Number;
    for (;;) {
        if (*Src == '\0') return;
        if (*Src == '#') break;
        Src++;
    }
    /* # gefunden, ab hier umkopieren nötig */
    Dest = Src;
    Src++;
    while (*Src != 0) {
        if (*Src == '#') {
            Src++;
            continue;
        }
        *(Dest++) = *(Src++);
    }
    *Dest = 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(FRITZX)
unsigned TrojaCheckApplIDisMaster(unsigned ApplID) {
    if (!TrojaData.Enabled) return 1;

	if (TrojaData.ApplId > ApplID) return 2;
	return 0;
}
#endif /*--- #if defined(FRITZX) ---*/

/*-------------------------------------------------------------------------------------*\
 * #define TROJA_DIRECTION_ABGEHEND         0
 * #define TROJA_DIRECTION_ANKOMMEND        1
 * #define TROJA_DIRECTION_CALLFORWARDING   2
 * #define TROJA_RUF_AKZEPTIEREN            0
 * #define TROJA_RUF_ABLEHNEN               1
 * #define TROJA_RUF_RUECKFRAGE             2
\*-------------------------------------------------------------------------------------*/
unsigned TrojaCheckCall(BYTE *Number, unsigned Direction, unsigned ApplID, unsigned CIPValue, PLCI plci __attribute__((unused)))
{
    char        TelNr[TROJA_MAX_NUM_LENGTH];
    unsigned    len;
    unsigned    Header;
    BOOL        Match;
    char        *dest;
    unsigned    Rueckfrage;
    unsigned    TypeOfNumber;
    unsigned    ListToCheck = Direction;

    ManuDebugPrintf( ("TrojaCheckCall: Richtung(%d=%s) ApplId(%d) CIPValue(%d) plci(%u)\n",
            Direction, Direction == TROJA_DIRECTION_ABGEHEND ? "abgehend":"ankommend",
            ApplID, CIPValue, plci) );
    ManuDebugPrintf( ("Number: ") );
    printstruct(Number);

    if (!TrojaData.Enabled) return TROJA_RUF_AKZEPTIEREN;

#if defined(FRITZX) /* Telefon Appl macht Check selbst und diese braucht kein TROJA */
	if (TrojaData.ApplId > ApplID) return TROJA_RUF_AKZEPTIEREN;
#endif /*--- #if defined(FRITZX) ---*/

    if (Direction >= TROJA_DIRECTION_FACILITY) return TROJA_RUF_ABLEHNEN; /* fehlerhafter Parameter */
    switch (Direction) {
    case TROJA_DIRECTION_ANKOMMEND:
        if ((Number == NULL) || (Number[0] <= 2)) {
        ManuDebugPrintf( ("anonymer Ruf\n") );
            if (!TrojaData.AnonymeRufe) {
            ManuDebugPrintf( ("Ruf wird abgelehnt\n") );
            return TROJA_RUF_ABLEHNEN;
        }
        ManuDebugPrintf( ("Ruf wird angenommen\n") );
        return TROJA_RUF_AKZEPTIEREN;
    }
        Header = 2;
        TypeOfNumber = Number[1];
        break;
    case TROJA_DIRECTION_ABGEHEND:
        /* abgehend */
        if ((Number == NULL) || (Number[0] <= 1)) {
            ManuDebugPrintf( ("keine Rufnummer\n") );
            return TROJA_RUF_AKZEPTIEREN;
        }
        Header = 1;
        TypeOfNumber = Number[1];
        break;
    case TROJA_DIRECTION_CALLFORWARDING:
        if ((Number == NULL) || (Number[0] <= 3)) {
            ManuDebugPrintf( ("keine Rufnummer\n") );
            return TROJA_RUF_AKZEPTIEREN;
        }
        Header = 3;
        if (Number[1] == 0x01 /* == Public Party Number */)
            TypeOfNumber = Number[2];
        else
            TypeOfNumber = 0;
        /* für CF gilt die Liste mit abgehenden Nummern */
        ListToCheck = TROJA_DIRECTION_ABGEHEND;
        break;
    default:
        /* darf nicht passieren */
        return TROJA_RUF_ABLEHNEN;
    }
    /* Achtung, für die weitere Verarbeitung darf ListToCheck nur Ankommend oder Abgehend sein */
    assert(ListToCheck <= 1);
    len = Number[0] - Header;
    if (len >= TROJA_MAX_NUM_LENGTH - 3) {
        ManuDebugPrintf( ("Ruf wird abgelehnt, Rufnummer zu lang\n") );
        return TROJA_RUF_ABLEHNEN;
    }
    dest = TelNr;
    switch (TypeOfNumber & 0x70) {
    case 0x10:  /*----- international number, add '00' -----*/
        len++;
        *dest++ = '0';
        len++;
        *dest++ = '0';
        break;
        
    case 0x20:  /*----- national number, add '0' -----*/                            
#if defined(FRITZX)        
        if ((Troja_Country != _COUNTRY_ESPAN_) && (Troja_Country != _COUNTRY_DK_) &&
        	(Troja_Country != _COUNTRY_LET_))
#endif        	
        {
            len++;
            *dest++ = '0';
        }
    }
    memcpy(dest, &Number[Header + 1], Number[0] - Header);
    TelNr[len] = 0;
    ManuDebugPrintf( ("Rufnummer(%s)\n", TelNr) );
    FilterNumberString(TelNr);
    ManuDebugPrintf( ("Rufnummer gefiltert(%s)\n", TelNr) );

    Rueckfrage = 0;
    /* erste Liste prüfen */
    Match = FindNumberInList(TrojaData.TP[ListToCheck].Liste[0], TelNr);
#   if defined(DEBUG)
    if (Match) ManuDebugPrintf( ("Treffer in Liste[0]\n") );
#   endif /*--- #if defined(DEBUG) ---*/
    if (!Match) {
        /* wenn in der ersten Liste nicht gefunden, dann zweite Liste prüfen */
        Match = FindNumberInList(TrojaData.TP[ListToCheck].Liste[1], TelNr);
#       if defined(DEBUG)
        if (Match) ManuDebugPrintf( ("Treffer in Liste[1]\n") );
#       endif /*--- #if defined(DEBUG) ---*/
        /* bei Treffer Rückfrage Flag setzen */
        if (Match) Rueckfrage = 1;
    }
    if (Match) {
        /* die letzte Liste enthaelt die Ausnahmen zu Liste eins und zwei */
        /* also nur pruefen wenn Treffer in Liste eins oder zwei */
        /* ein Treffer in Liste drei negiert das Ergebnis wieder */
        Match = !FindNumberInList(TrojaData.TP[ListToCheck].Liste[2], TelNr);
#       if defined(DEBUG)
        if (!Match) ManuDebugPrintf( ("Treffer in Liste[2]\n") );
#       endif /*--- #if defined(DEBUG) ---*/
    }
    if (( (TrojaData.TP[ListToCheck].Mode == TROJA_MODE_ALLES_ERLAUBT_AUSSER)  &&  Match) ||
        ( (TrojaData.TP[ListToCheck].Mode == TROJA_MODE_ALLES_VERBOTEN_AUSSER) && !Match)) {

        SendIntruderAlert((_cword)Direction,
                          (_cword)Rueckfrage,
                          (_cword)ApplID,
                          (_cword)CIPValue,
                          (_cword)((Rueckfrage << 15) | Direction), /* Handle:  */
                          TelNr);                                               
        if (Rueckfrage) {
            if (Direction == TROJA_DIRECTION_ANKOMMEND) {
                ManuDebugPrintf( ("Ankommender Ruf in der Rückfrageliste -> erlaubt\n") );
                return TROJA_RUF_AKZEPTIEREN;
            }                
            if (TrojaData.ApplId == 0) {
                ManuDebugPrintf( ("Rückfrage aber keine Troja Appl angemeldet -> Ruf wird abgelehnt\n") );
                return TROJA_RUF_ABLEHNEN;
            }                
            ManuDebugPrintf( ("abgehender Ruf in der Rückfrageliste\n") );
            return TROJA_RUF_RUECKFRAGE;
        }
        else {
            ManuDebugPrintf( ("Ruf wird abgelehnt\n") );
            return TROJA_RUF_ABLEHNEN;
        }
    }
    else {
        ManuDebugPrintf( ("Ruf wird angenommen\n") );
        return TROJA_RUF_AKZEPTIEREN;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned TrojaLogCall(BYTE *CalledPartyNumber, BYTE *CallingPartyNumber, unsigned Direction,
					  unsigned ApplID, unsigned CIPValue, unsigned long Duration, int Interface)
{
    _cmsg cmsg;
    unsigned len, slen;
    unsigned char *buf;
    unsigned char *data;

    ManuDebugPrintf( ("TrojaLogCall: Richtung(%d=%s) Dauer(%dms) ApplId(%d) CIPValue(%d) plci(%u)\n",
            Direction, Direction == TROJA_DIRECTION_ABGEHEND ? "abgehend":"ankommend",
            Duration, ApplID, CIPValue, Interface) );
    ManuDebugPrintf( ("CalledNumber: ") );
    printstruct(CalledPartyNumber);
    ManuDebugPrintf( ("CallingNumber: ") );
    printstruct(CalledPartyNumber);

    if (!TrojaData.Enabled) return 0;

    if (TrojaData.ApplId == 0) return 0;
#if defined(FRITZX) /* Telefon Appl macht Log selbst und diese braucht kein TROJA */
	if (TrojaData.ApplId > ApplID) return 0;
#endif /*--- #if defined(FRITZX) ---*/

    len = CalledPartyNumber[0] + CallingPartyNumber[0] + 2 + 5 * sizeof(_cword) + sizeof(_cdword) + 3 + 3;

    buf = (unsigned char *)MEM_SubAlloc(NULL, len);
    if (buf == 0) return 0;
    data = buf + 1;
    SET_WORD(data, 0x0006); /* Troja function */
    data += 2 + 1;
    SET_WORD(data, Direction);
    data += 2;
    SET_WORD(data, (_cword)(CAPI_INDEX + 1 + Interface));
    data += 2;
    SET_WORD(data, ApplID);
    data += 2;
    SET_WORD(data, CIPValue);
    data += 2;
    SET_DWORD(data, Duration);
    data += 4;
	slen = CalledPartyNumber[0] + 1;
    memcpy(data, CalledPartyNumber, slen);
    data += slen;
	slen = CallingPartyNumber[0] + 1;
    memcpy(data, CallingPartyNumber, slen);
    data += slen;

    len = (unsigned) (data - (buf + 4));
    len += SetStructLen(buf + 3, len) + 2;
    SetStructLen(buf, len);
    MANUFACTURER_IND_HEADER(&cmsg, TrojaData.ApplId, 0, (_cword)(CAPI_INDEX + 1));
    MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
    MANUFACTURER_IND_CLASS(&cmsg) = 0;
    MANUFACTURER_IND_FUNCTION(&cmsg) = 99; /* Troja */
    MANUFACTURER_IND_MANUDATA(&cmsg) = buf;
    CAPI_PUT_CMSG (&cmsg);
    MEM_SubFree(NULL, buf);
	return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned StructSize(unsigned char *p)
{
    assert(p != 0);
    if(p == 0)
        return 0;
    else if(*p != 0xff)
        return *p + 1;
    else
        return EXTRACT_WORD(p + 1) + 3;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern unsigned Manu_SaveData_TROJA(unsigned char *Dest, unsigned MaxLen)
{
    unsigned char *p;
    unsigned len, u, v;

    p = Dest;
    
    len = sizeof(TrojaData);
    assert(MaxLen >= len);
    if(MaxLen < len)
        return 0;
    
    memcpy(p, &TrojaData, sizeof(TrojaData));
    p += len;
    MaxLen -= len;

    for(u = 0; u < 2; u++)
    {
        for (v = 0; v < 3; v++)
        {
            len = StructSize(TrojaData.TP[u].Liste[v]);
            assert(MaxLen >= len);
            if(MaxLen < len)
                return 0;
            memcpy(p, TrojaData.TP[u].Liste[v], len);
            p += len;
            MaxLen -= len;
        }
    }
    return (unsigned) (p - Dest);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern unsigned Manu_RestoreData_TROJA(unsigned char *Source, unsigned DataLen)
{
    unsigned char *p;
    unsigned len, u, v;

    NOT_USED(DataLen);
    p = Source;
    /* Wiederherstellen genau in umgekehrter Reihenfolge als beim Speichern */
    
    memcpy(&TrojaData, p, sizeof(TrojaData));
    p += sizeof(TrojaData);
    for(u = 0; u < 2; u++)
    {
        for (v = 0; v < 3; v++)
        {
            len = StructSize(p);
            TrojaData.TP[u].Liste[v] = MEM_SubAlloc (NULL, len);
            assert (TrojaData.TP[u].Liste[v] != 0);
            memcpy(TrojaData.TP[u].Liste[v], p, len);
            p += len;
        }
    }
    return (unsigned)(p - Source);
}

#endif /*--- #if defined(TROJA) ---*/
#endif /*--- #ifndef MANUTRO_C ---*/

