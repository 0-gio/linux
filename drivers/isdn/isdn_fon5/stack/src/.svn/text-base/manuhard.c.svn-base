/*--------------------------------------------------------------------------*\
    Modul : manuhard.c  created at  Thu 17-Apr-2003 13:15:45 by klinde
    $Id: manuhard.c 1.8 2004/05/26 15:38:55Z ugillieron Exp $
    $Log: manuhard.c $
    Revision 1.8  2004/05/26 15:38:55Z  ugillieron
    Revision 1.7  2003/09/19 16:00:56Z  strevisany
    Revision 1.6  2003/08/26 11:21:27Z  blabitzke
    Prototype fuer BLK_HardwareLED korrigiert
    Revision 1.5  2003/08/06 16:05:06Z  mbahr
    Fix: kein Hardwareloop bei ATC
    Revision 1.4  2003/07/14 09:43:15Z  NPansch
    - NP: Prüfen, ob LED-Funktion unterstützt wird
    Revision 1.3  2003/06/02 10:31:15Z  NPansch
    - NP: LED-Ansteuerung für alle ATM-Stacks, nicht nur USB
          (Raptor-USB-Karte hat Nicht-USB Stack!)
    Revision 1.2  2003/05/27 10:05:48Z  strevisany
    - 16 Bit angepasst (Es gibt sie noch die I186-er Fritz-X-en!)
    Revision 1.1  2003/05/27 08:25:39Z  NPansch
    Initial revision
\*--------------------------------------------------------------------------*/
#ifndef _manuhard_c_
#define _manuhard_c_

#include "manuhard.h"
#if defined (ALADIN4)
#include "hw_isdn.h"
#endif
#if (CONFIG_FBOX_UBIK2 == 5 )
#include "d2l_d3.h"
extern void D2L_NT_TE_PassThru(unsigned int DChan, unsigned long Mode);
void blk_set_test_mode( int dchn, int test_mode );
#endif

/* Prototypes */
unsigned int BLK_HardwareLED(unsigned int LED_ID, unsigned int ON);
void BLK_HardwareDSLOpen(unsigned int Init, unsigned int Test);
void BLK_HardwareLoopback(unsigned int Activate);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ManuREQHandler_HARDWARE(_cmsg *cmsg)
{
    _cstruct Data, Ende;
    _cword Len;
    unsigned long HardwareFunction;
    unsigned char ManuRespData[9] = {0x08, 0x00,0x00,0x00,0x00, 0x00,0x00,0x00,0x00};

    Data = cmsg->ManuData;
    ManuDebugPrintf( ("ManuREQHandler_HARDWARE: ") );
    printstruct(Data);
    Len = StructLen(&Data); /* setzt Data hinter die Länge */
    if (Len < 4) {
        info(0);
        return;
    }
    Ende = Data + Len;
    HardwareFunction = EXTRACT_DWORD(Data);
    Data += sizeof(_cdword);
    switch (HardwareFunction) {
#if defined(ATM)
    case 0x0001: {/* LED */
        unsigned long LED_ID, ON;

        ManuDebugPrintf( ("HardwareReq 0x0001: LED\n") );
        if ((Ende - Data) < 8) {
            /* Fehler */
            break;
        }
        LED_ID = EXTRACT_DWORD(Data);
        Data += 4;
        ON = EXTRACT_DWORD(Data);
        Data += 4;
        if (BLK_HardwareLED(LED_ID, ON) == 0)
        {
            /* LED-Funktion wird von der BLK-Ebene nicht unterstützt. */
            MANUFACTURER_REQ_CLASS(cmsg) = 2;
        }
        break;
    }
#endif/*--- #if defined(ATM) ---*/
#if defined(ATM) || (defined(DSL_2AB) && defined(BT_ACCESS))
    case 0x0002: /*  */
        ManuDebugPrintf( ("HardwareReq 0x0002: DSL Init(test = false)\n") );
        BLK_HardwareDSLOpen(1/* Init */, 0/* Test */);
        break;
    case 0x0003: /*  */
        ManuDebugPrintf( ("HardwareReq 0x0003: DSL Init(test = true)\n") );
        BLK_HardwareDSLOpen(1/* Init */, 1/* Test */);
        break;
    case 0x0004: /* DSL Deinit */
        ManuDebugPrintf( ("HardwareReq 0x0004: DSL Deinit\n") );
        BLK_HardwareDSLOpen(0/* Init */, 0/* Test */);
        break;
#endif/*--- #if defined(ATM) || (defined(DSL_2AB) && defined(BT_ACCESS)) ---*/
    case 0x0005: {/* ISDN-Loopbackmode an/aus */
        unsigned long Mode =  EXTRACT_DWORD(Data); 
        ManuDebugPrintf( ("HardwareReq 0x0005: ISDN-Loopbackmode(%d)\n", Mode));
#if defined(AT_C)
        /* HardwareLoopback-Funktion wird von der FGSM nicht unterstützt. */
        MANUFACTURER_REQ_CLASS(cmsg) = 2;
#else /*--- #if defined(AT_C) ---*/
#if defined(ALADIN4)
        HW_ISDN_LoopBack ((unsigned int)Mode);
#else
        BLK_HardwareLoopback((unsigned int)Mode);
#endif
#endif /*--- #else ---*/ /*--- #if defined(AT_C) ---*/
        break;
    }
#if (CONFIG_FBOX_UBIK2 == 5 )
    case 0x0006: {/* ISDN-NT TEI-Remove Steuerung */
        unsigned long Mode =  EXTRACT_DWORD(Data); 
    	unsigned Controller;
		Controller = (unsigned) ((cmsg->adr.adrController & 0x7F) - 1);
		Controller -= CAPI_INDEX;
        D2L_NT_TEI_Remove(ChM_CreateChanId(ChC_DChanId, Controller));
        break;
    }
	case 0x0007: {/* ISDN-PassThru Steuerung */
        unsigned long Mode =  EXTRACT_DWORD(Data); 
    	unsigned Controller;
		Controller = (unsigned) ((cmsg->adr.adrController & 0x7F) - 1);
		Controller -= CAPI_INDEX;
        D2L_NT_TE_PassThru(ChM_CreateChanId(ChC_DChanId, Controller), Mode);
        break;
    }
	case 0x0008: {/* set S0-interface to testmodes */
        unsigned long Mode =  EXTRACT_DWORD(Data); 
    	unsigned Controller;
		Controller = (unsigned) ((cmsg->adr.adrController & 0x7F) - 1);
		Controller -= CAPI_INDEX;
        blk_set_test_mode( ChM_CreateChanId(ChC_DChanId, Controller), Mode );
        break;
    }
#endif /*--- #if (CONFIG_FBOX_UBIK2 == 5) ---*/
    default:
        ManuDebugPrintf( ("HardwareReq 0x%04x: unbekannt\n", HardwareFunction) );
        break;
    }
    /* Funktionsnummer eintragen */
    SET_DWORD(&ManuRespData[1], HardwareFunction);
    /* Result ist bisher immer NULL */
    /* SET_DWORD(&ManuRespData[5], Result); */
    cmsg->ManuData = ManuRespData;

    CAPI_CMSG_ANSWER (cmsg);
    CAPI_PUT_CMSG (cmsg);
}
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void ManuRESPHandler_HARDWARE(_cmsg *cmsg)
{
    _cstruct Data, Ende;
    _cword Len;
    unsigned long HardwareFunction;

    Data = cmsg->ManuData;
    ManuDebugPrintf( ("ManuRESPHandler_HARDWARE: ") );
    printstruct(Data);
    Len = StructLen(&Data); /* setzt Data hinter die Länge */
    if (Len < 4) {
        info(0);
        return;
    }
    Ende = Data + Len;
    HardwareFunction = EXTRACT_DWORD(Data);
    Data += sizeof(_cdword);
    switch (HardwareFunction) {
    default:
        ManuDebugPrintf( ("HardwareResp 0x%04x: unbekannt\n", HardwareFunction) );
        break;
    }
}

#endif /* _manuhard_c_*/
