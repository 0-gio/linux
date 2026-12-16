/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuvcom.c 1.5 2004/04/21 12:46:39Z strevisany Exp $

    $Id: manuvcom.c 1.5 2004/04/21 12:46:39Z strevisany Exp $

    $Log: manuvcom.c $
    Revision 1.5  2004/04/21 12:46:39Z  strevisany
    Revision 1.4  2003/07/31 13:13:15Z  Mplein
    .MP: _transputer -> übersetzen für B1
    Revision 1.3  2003/07/28 08:59:29Z  NPansch
    - NP: Ergänzung für E1-Lib
    Revision 1.2  2003/02/14 15:52:16Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:13Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUVCOM_C
#define MANUVCOM_C

#include "manuvcoi.h"

#if defined(BLUETOOTH)

static _cword BT_ApplID = 0;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_BLUETOOTH(_cword ApplId)
{
    if (BT_ApplID == ApplId) {
        BT_ApplID = 0;
        BT_CloseTestHCI();
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static unsigned ConvertCsToCapi(struct BT_ConnectionStatistic *cs, unsigned char *target)
{
    unsigned char *p;
    unsigned length;

    /*CA_PRINTF("ConvertCsToCapi\n");*/
    p = target + 1; /* erst mal ein Byte Platz für die Länge vorsehen */
    memcpy(p, &cs->BDAddr[0], 6);
    p += 6;
    SET_WORD(p, (unsigned short)cs->Sendeleistung);
    p += 2;
    SET_WORD(p, (unsigned short)cs->Empfangsfeldstaerke);
    p += 2;
    SET_WORD(p, (unsigned short)cs->SignalRauschAbstand);
    p += 2;
    SET_WORD(p, (unsigned short)cs->QualitaetDerVerbindung);
    p += 2;
    SET_DWORD(p, cs->AnzahlRxFehler);
    p += 4;
    SET_DWORD(p, cs->AnzahlTxFehler);
    p += 4;
    SET_DWORD(p, cs->AnzahlRxPakete);
    p += 4;
    SET_DWORD(p, cs->AnzahlTxPakete);
    p += 4;
    SET_DWORD(p, cs->AnzahlRxBytes);
    p += 4;
    SET_DWORD(p, cs->AnzahlTxBytes);
    p += 4;
    SET_DWORD(p, cs->Verbindungszeit);
    p += 4;
    length = p - (target + 1); /* Länge des zusammengebauten structs ausrechnen */
    return length + SetStructLen(target, length);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtStatisticsInd(unsigned NumStatistics, struct BT_ConnectionStatistic *BT_ConnectionStatisticsBuffer) {
    unsigned char *OutBuf, *p;
    unsigned u, len;
    _cmsg cmsg;

    /*CA_PRINTF("MANU_BtStatisticsInd: NumStatistics(%d) ApplID(%d)\n",*/
                                                    /*NumStatistics, BT_ApplID);*/
    assert(NumStatistics <= BT_MAX_CONNECTION_STATISTICS);
    if (BT_ApplID == 0) {
        /*CA_PRINTF("MANU_BtStatisticsInd: BT_ApplID ist null\n");*/
        info(0);
        if (BT_ConnectionStatisticsBuffer) {
            CA_FREE(BT_ConnectionStatisticsBuffer);
            BT_ConnectionStatisticsBuffer = 0;
        }
        return;
    }
    OutBuf = 0;
    if  (BT_ConnectionStatisticsBuffer == 0) {
        /*CA_PRINTF("MANU_BtStatisticsInd: Pointer auf Statistics-Buffer ist null\n");*/
        return;
    }
    OutBuf = (unsigned char *)CA_MALLOC(3 + 2 + 3 + 295 * NumStatistics);
    if (OutBuf == 0) {
        CA_FREE(BT_ConnectionStatisticsBuffer);
        BT_ConnectionStatisticsBuffer = 0;
        /*CA_PRINTF("MANU_BtStatisticsInd: malloc fehlgeschlagen\n");*/
        return;
    }
    p = OutBuf + 1; /* ein Byte Länge vorsehen */
#   if defined(BT_ACCESS)
    SET_WORD(p, 0x0004); /* BTFunction 0x0004 */
#   elif defined(PC_CLIENT) /*--- #if defined(BT_ACCESS) ---*/
    SET_WORD(p, 0x0103); /* BTFunction 0x0103 */
#   endif /*--- #elif defined(PC_CLIENT) ---*/ /*--- #if defined(BT_ACCESS) ---*/
    p += 2 + 1; /* 2 Byte für das WORD und noch ein Byte für die Structlänge dahinter */
    for (u = 0; u < NumStatistics; u++) {
        p += ConvertCsToCapi(&BT_ConnectionStatisticsBuffer[u], p);
    }
    len = p - (OutBuf + 4);
    len += SetStructLen(&OutBuf[3], len) + 2;
    SetStructLen(&OutBuf[0], len);

    MANUFACTURER_IND(&cmsg, BT_ApplID, 0, (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        OutBuf);

    CA_FREE(BT_ConnectionStatisticsBuffer);
    BT_ConnectionStatisticsBuffer = 0;
    CA_FREE(OutBuf);
    return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtHciCommandInd(unsigned char *Cmd, unsigned CmdLength)
{
    unsigned char *OutBuf, *p;
    unsigned len;
    _cmsg cmsg;

    /*--- CA_PRINTF("MANU_BtHciCommandInd: Cmd(0x%08lx) CmdLength(%d) ApplID(%d)\n", ---*/
                                            /*--- Cmd, CmdLength, BT_ApplID); ---*/
    if (BT_ApplID == 0) return;
    OutBuf = (unsigned char *)CA_MALLOC(3 + 2 + 3 + 3 + CmdLength);
    if (OutBuf == 0) return;
    p = OutBuf + 1;
#   if defined (PC_CLIENT)
    SET_WORD(p, 0x0101);
#   elif defined (BT_ACCESS) /*--- #if defined (PC_CLIENT) ---*/
    SET_WORD(p, 0x0001);
#   endif /*--- #elif defined (BT_ACCESS) ---*/ /*--- #if defined (PC_CLIENT) ---*/
    p += 2 + 1;
    memcpy(p, Cmd, CmdLength);
    p += CmdLength;
    len = p - (OutBuf + 4);
    len += SetStructLen(&OutBuf[3], len) + 2;
    len += SetStructLen(&OutBuf[0], len);
    MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
        (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        OutBuf);
    CA_FREE(OutBuf);
}

#if defined(BT_ACCESS)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtAccessDeviceInfoInd(unsigned Result,
                                unsigned BTError,
                                struct DeviceInformation *DevInfo)
{
    unsigned char *OutBuf, *p;
    unsigned len, len_devicename, len_servicename;
    _cmsg cmsg;

    /*--- CA_PRINTF("MANU_BtAccessDeviceInfoInd: ApplID(%d)\n", BT_ApplID); ---*/
    if ( (BT_ApplID == 0) || (DevInfo == 0) ) return;
    /*--- CA_PRINTF("BDAddr(%02x:%02x:%02x:%02x:%02x:%02x) Geraetename(%s)\n",
                    DevInfo->BDAddr[5],DevInfo->BDAddr[4],DevInfo->BDAddr[3],
                    DevInfo->BDAddr[2],DevInfo->BDAddr[1],DevInfo->BDAddr[0],
                    DevInfo->Devicename); ---*/
    len_devicename = strlen(DevInfo->Devicename) + 1;
    len_servicename = strlen(DevInfo->CmtpServicename) + 1;
    OutBuf = (unsigned char *)CA_MALLOC(3+2+3+sizeof(struct DeviceInformation));
    if (OutBuf == 0) {
        /*--- CA_PRINTF("MANU_BtRemoteDeviceInfoInd: malloc fehlgeschlagen\n"); ---*/
        return;
    }
    p = OutBuf + 1;
    SET_WORD(p, 0x000A); /* Accesspoint get Deviceinfo */
    p += 2 + 1;
    SET_WORD(p, (unsigned short)Result);
    p += 2;
    SET_WORD(p, (unsigned short)BTError);
    p += 2;
    memcpy(p, DevInfo->BDAddr, sizeof(DevInfo->BDAddr));
    p += sizeof(DevInfo->BDAddr);
    *(p++) = (unsigned char)len_devicename;
    memcpy(p, DevInfo->Devicename, len_devicename);
    p += len_devicename;
    memcpy(p, DevInfo->LmpFeatures, sizeof(DevInfo->LmpFeatures));
    p += sizeof(DevInfo->LmpFeatures);
    SET_WORD(p, (unsigned short)DevInfo->LmpVersion);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->LmpSubversion);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->Manufacturer);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->CmtpPsm);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->CmtpVersion);
    p += 2;
    *(p++) = (unsigned char)len_servicename;
    memcpy(p, DevInfo->CmtpServicename, len_servicename);
    p += len_servicename;
    SET_WORD(p, (unsigned short)DevInfo->HciVersion);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->HciRevision);
    p += 2;
    /* Länge berechnen */
    len = p - (OutBuf + 4);
    len += SetStructLen(&OutBuf[3], len) + 2;
    SetStructLen(&OutBuf[0], len);

    MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
        (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        OutBuf);

    CA_FREE(OutBuf);
}
#endif /* defined(BT_ACCESS) */

#if defined (PC_CLIENT)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtConnectionCompleteInd(unsigned SimpleError, unsigned BTError)
{
    _cmsg cmsg;
    unsigned char answer[8] = {'\x07','\x06','\x01','\x04','\x00','\x00','\x00','\x00'};

    /*--- CA_PRINTF("MANU_BtConnectionCompleteInd: SimpleError(%u) Error(%u) ApplID(%u)\n", ---*/
                                                 /*--- SimpleError, BTError, BT_ApplID); ---*/
    if (BT_ApplID == 0) return;

    SET_WORD(&answer[4], (unsigned short)SimpleError);
    SET_WORD(&answer[6], (unsigned short)BTError);
    MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
        (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        answer);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtConnectionTerminatedInd(unsigned SimpleError, unsigned BTError)
{
    _cmsg cmsg;
    unsigned char answer[8] = {'\x07','\x08','\x01','\x04','\x00','\x00','\x00','\x00'};

    /*--- CA_PRINTF("MANU_BtConnectionTerminatedInd: SimpleError(%u) BTError(%d) ApplID(%d)\n", ---*/
                                                  /*--- SimpleError, BTError, BT_ApplID); ---*/
    if (BT_ApplID == 0) return;

    SET_WORD(&answer[4], (unsigned short)SimpleError);
    SET_WORD(&answer[6], (unsigned short)BTError);
    MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
        (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        answer);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtInquirySearchInd(unsigned char *BDAddr, unsigned long ClassOfDevice)
{
    unsigned char answer[14] = {'\x0d','\x04','\x01','\x0a',
                                          '\x00','\x00','\x00','\x00','\x00','\x00',
                                          '\x00','\x00','\x00','\x00'};
    _cmsg cmsg;

    /*--- CA_PRINTF("MANU_BtInquirySearchInd: ApplID(%d)\n", BT_ApplID); ---*/
    if (BT_ApplID == 0) return;
    if (BDAddr == 0) {
        /*--- CA_PRINTF("Inquiry Ind empty\n"); ---*/
        answer[0] = 3;
        answer[3] = 0;
    }
    else {
        /*--- CA_PRINTF("BDAddr(%02x:%02x:%02x:%02x:%02x:%02x) Class of Device(0x%08lx)\n", ---*/
                        /*--- BDAddr[0],BDAddr[1],BDAddr[2],BDAddr[3],BDAddr[4],BDAddr[5], ---*/
                        /*--- ClassOfDevice); ---*/
        memcpy(&answer[4], BDAddr, 6);
        SET_DWORD(&answer[10], ClassOfDevice);
    }
    MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
        (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        answer);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_BtDeviceInfoInd(unsigned IsLocal,
                          unsigned Result,
                          unsigned BTError,
                          struct DeviceInformation *DevInfo)
{
    static unsigned char answer[8] = {'\x07','\x09','\x01','\x04','\x00','\x00','\x00','\x00'};
    unsigned char *OutBuf, *p;
    unsigned len, len_devicename, len_servicename;
    _cmsg cmsg;

    /*--- if (IsLocal) ---*/
        /*--- CA_PRINTF("MANU_BtLocalDeviceInfoInd: ApplID(%d)\n", BT_ApplID); ---*/
    /*--- else ---*/
        /*--- CA_PRINTF("MANU_BtRemoteDeviceInfoInd: ApplID(%d)\n", BT_ApplID); ---*/

    if (BT_ApplID == 0) return;
    SET_WORD(&answer[4], (_cword)Result);
    SET_WORD(&answer[6], (_cword)BTError);
    if ((Result != 0) || (BTError != 0)) {
        MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
            (_cword)(CAPI_INDEX + 1),
            AVM_ID,
            0,
            9,
            answer);
        return;
    }
    if (DevInfo == 0) return;
    /* CA_PRINTF("BDAddr(%02x:%02x:%02x:%02x:%02x:%02x) Geraetename(%s)\n", */
    /*                 DevInfo->BDAddr[0],DevInfo->BDAddr[1],DevInfo->BDAddr[2], */
    /*                 DevInfo->BDAddr[3],DevInfo->BDAddr[4],DevInfo->BDAddr[5], */
    /*                 DevInfo->Devicename); */
    len_devicename = strlen(DevInfo->Devicename) + 1;
    len_servicename = strlen(DevInfo->CmtpServicename) + 1;
    OutBuf = (unsigned char *)CA_MALLOC(3+2+3+2+2+sizeof(struct DeviceInformation));
    if (OutBuf == 0) {
        /*--- CA_PRINTF("MANU_BtRemoteDeviceInfoInd: malloc fehlgeschlagen\n"); ---*/
        return;
    }
    p = OutBuf + 1;
    if (IsLocal)
        SET_WORD(p, 0x010A);
    else
        SET_WORD(p, 0x0109);
    p += 2 + 1;
    SET_WORD(p, (unsigned short)Result);
    p += 2;
    SET_WORD(p, (unsigned short)BTError);
    p += 2;
    memcpy(p, DevInfo->BDAddr, sizeof(DevInfo->BDAddr));
    p += sizeof(DevInfo->BDAddr);
    *(p++) = (unsigned char)len_devicename;
    memcpy(p, DevInfo->Devicename, len_devicename);
    p += len_devicename;
    memcpy(p, DevInfo->LmpFeatures, sizeof(DevInfo->LmpFeatures));
    p += sizeof(DevInfo->LmpFeatures);
    SET_WORD(p, (unsigned short)DevInfo->LmpVersion);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->LmpSubversion);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->Manufacturer);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->CmtpPsm);
    p += 2;
    SET_WORD(p, (unsigned short)DevInfo->CmtpVersion);
    p += 2;
    *(p++) = (unsigned char)len_servicename;
    memcpy(p, DevInfo->CmtpServicename, len_servicename);
    p += len_servicename;
    if (IsLocal) {
        /* Die HCI Informationen stehen nur lokal zur Verfügung */
        SET_WORD(p, (unsigned short)DevInfo->HciVersion);
        p += 2;
        SET_WORD(p, (unsigned short)DevInfo->HciRevision);
        p += 2;
    }
    /* Länge berechnen */
    len = p - (OutBuf + 4);
    len += SetStructLen(&OutBuf[3], len) + 2;
    SetStructLen(&OutBuf[0], len);

    MANUFACTURER_IND(&cmsg, BT_ApplID, 0,
        (_cword)(CAPI_INDEX + 1),
        AVM_ID,
        0,
        9,
        OutBuf);

    CA_FREE(OutBuf);
}

#endif /* defined (PC_CLIENT) */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
BOOL MANU_IsLocalBtMessage(unsigned char *msg)
{
    unsigned MsgLen;
    unsigned long ManuID;
    unsigned long ManuClass;
    unsigned long ManuFunction;
    unsigned BtFunction;
    unsigned char *p;

    /*CA_PRINTF("MANU_IsLocalBtMessage\n");*/
    if (msg[4]/*Command*/ != CAPI_MANUFACTURER) return 0;
    MsgLen = EXTRACT_WORD(msg);
    if (MsgLen < 25) return 0; /* Zu kurz für einen AVM Manufacturer Req */
    p = &msg[12];
    ManuID = EXTRACT_DWORD(p);
    if (ManuID != AVM_ID) return 0;
    p += 4;
    ManuClass = EXTRACT_DWORD(p);
    p += 4;
    ManuFunction = EXTRACT_DWORD(p);
    p += 4;
    if ( (ManuClass != 0) || (ManuFunction != 9) ) return 0;
    if (MsgLen < 28) return 0; /* Zu kurz für einen AVM Bluetooth Manufacturer Req */
    StructLen(&p); /* p hinter die Structlänge setzen */
    BtFunction = EXTRACT_WORD(p);
#   if defined (PC_CLIENT)
    if ( (BtFunction & 0xFF00) == 0x0100) {
        /*--- CA_PRINTF("Is really local Client Message\n"); ---*/
        return 1;
    }
#   elif defined (BT_ACCESS) /*--- #if defined (PC_CLIENT) ---*/
    if ( (BtFunction & 0xFF00) == 0x0000) {
        /*--- CA_PRINTF("Is really local Accesspoint Message\n"); ---*/
        return 1;
    }
#   endif /*--- #elif defined (BT_ACCESS) ---*/ /*--- #if defined (PC_CLIENT) ---*/
    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MANU_HandleLocalBtMessage(unsigned char *msg)
{
    _cmsg cmsg;

    /*CA_PRINTF("MANU_HandleLocalBtMessage\n");*/
    CAPI_MESSAGE_2_CMSG(&cmsg, msg);
    ManuREQHandler(&cmsg);
}

#endif /* defined(BLUETOOTH) */

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(VCOMM) || defined(BLUETOOTH)
int BluetoothReqDispatcher(_cstruct ManuData, _cmsg *cmsg)
{
    unsigned char *Data;
    unsigned ManuParamLen, len;
    unsigned BTFunction;

    Data = ManuData;
    ManuParamLen = StructLen(&Data); /* setzt Data hinter die Länge */
    if (ManuParamLen < 2) {
        MANUFACTURER_REQ_MANUDATA(cmsg) = (_cstruct)"\x00";
        MANUFACTURER_REQ_CLASS(cmsg) = 3; /*--- unknown bt-function ---*/
        info(0);
        return FALSE;
    }
#   if defined(BLUETOOTH)
    BT_ApplID = cmsg->ApplId;
#   endif /*--- #if defined(BLUETOOTH) ---*/
    BTFunction = EXTRACT_WORD(Data);
    Data += sizeof(_cword);
    len = StructLen(&Data);
    switch (BTFunction) {

#   if defined(BLUETOOTH)
#   if defined (BT_ACCESS)
    /* Accesspoint Funktionen */
    case 0x0000: { /* set HCI Kommandomodus */
        static unsigned char answer[8] = {'\x07','\x00','\x00','\x04','\x00','\x00','\x00','\x00'};
        unsigned HciMode, SimpleError;

        /*CA_PRINTF("Fkt 0x0000: set HCI Kommandomodus\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 5) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        HciMode = EXTRACT_WORD(Data);
        if (HciMode == 0) {
            BT_CloseTestHCI();
        }
        else {
            SimpleError = BT_OpenTestHCI();
            if (SimpleError != MBT_OKAY) {
                /*--- CA_PRINTF("BT_OpenTestHCI fehlgeschlagen(%u)\n", SimpleError); ---*/
                SET_WORD(&answer[4], (_cword)SimpleError);
                break;
            }
        }
        break;
    }
    case 0x0001: { /* senden / empfangen von HCI Kommandos */
        static unsigned char answer[8] = {'\x07','\x01','\x00','\x04','\x00','\x00','\x00','\x00'};

        /*CA_PRINTF("Fkt 0x0001: senden von HCI Kommandos\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (BT_WriteTestHCI(Data, len) != 0) {
            SET_WORD(&answer[4], MBT_NOT_ALLOWED_IN_CURRENT_STATE);
            break;
        }
        break;
    }
    case 0x0002: { /* set Devicename */
        static unsigned char answer[8] = {'\x07','\x02','\x00','\x04','\x00','\x00','\x00','\x00'};
        char    Name[250];

        /*CA_PRINTF("Fkt 0x0002: set Devicename\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 3) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        if (len > 249) len = 249;
        memcpy(Name, Data, len);
        Name[len] = 0;
        BT_WriteLocalDeviceName(Name);
        break;
    }
    case 0x0003: { /* set Connection Settings */
        static unsigned char answer[8] = {'\x07','\x03','\x00','\x04','\x00','\x00','\x00','\x00'};
        unsigned InquiryScanEnable;
        unsigned UnknownBtDeviceEnable;
        unsigned IsdnEnable;

        /*CA_PRINTF("Fkt 0x0003: set Connection Settings\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 9) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        InquiryScanEnable = EXTRACT_WORD(Data);
        Data += sizeof(_cword);
        UnknownBtDeviceEnable = EXTRACT_WORD(Data);
        Data += sizeof(_cword);
        IsdnEnable = EXTRACT_WORD(Data);
        if (BT_WriteConnectionSettings(InquiryScanEnable, UnknownBtDeviceEnable, IsdnEnable) != 0) {
            SET_WORD(&answer[4], MBT_UNKNOWN_ERROR);
            break;
        }
        break;
    }
    case 0x0004: { /* read aktuelle Verbindungsinformationen */
        static unsigned char answer[8] = {'\x07','\x04','\x00','\x04','\x00','\x00','\x00','\x00'};
        struct BT_ConnectionStatistic *BT_ConnectionStatisticsBuffer;

        /*CA_PRINTF("Fkt 0x0004: read Statistics\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        BT_ConnectionStatisticsBuffer = (struct BT_ConnectionStatistic *)CA_MALLOC(sizeof(struct BT_ConnectionStatistic) * BT_MAX_CONNECTION_STATISTICS);
        if (BT_ConnectionStatisticsBuffer == 0) {
            SET_WORD(&answer[4], MBT_RESOURCE_ERROR);
            break;
        }

        if (BT_ReadConnectionStatistics(BT_ConnectionStatisticsBuffer,
                                        BT_MAX_CONNECTION_STATISTICS,
                                        MANU_BtStatisticsInd) != 0) {
            SET_WORD(&answer[4], MBT_UNKNOWN_ERROR);
            /*CA_PRINTF("BT_ReadConnectionStatistics fehlgeschlagen\n");*/
            CA_FREE(BT_ConnectionStatisticsBuffer);
            BT_ConnectionStatisticsBuffer = 0;
            break;
        }
        break;
    }
    case 0x0005: { /* check PIN */
        static unsigned char answer[8] = {'\x07','\x05','\x00','\x04','\x00','\x00','\x00','\x00'};

        /*CA_PRINTF("Fkt 0x0005: check PIN\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 4) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        if ( (len > 16) || (len <= 1) ) {
            SET_WORD(&answer[4], MBT_INVALID_PIN);
            break;
        }
        if (BT_TestPIN(Data, len) != 0) {/* PIN falsch */
            SET_WORD(&answer[4], MBT_INVALID_PIN);
            break;
        }
        break;
    }
    case 0x0006: { /* set PIN */
        static unsigned char answer[8] = {'\x07','\x06','\x00','\x04','\x00','\x00','\x00','\x00'};

        /*CA_PRINTF("Fkt 0x0006: set PIN\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 4) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        if ( (len > 16) || (len <= 1) ) {
            SET_WORD(&answer[4], MBT_INVALID_PIN);
            break;
        }
        if (BT_WritePIN(Data, len) != 0) {/* Fehler */
            SET_WORD(&answer[4], MBT_INVALID_PIN);
            break;
        }
        break;
    }
    case 0x0007: { /* read BD Address Tabelle */
        static unsigned char answer[8] = {'\x07','\x07','\x00','\x04','\x00','\x00','\x00','\x00'};
        struct BT_AddressEntry *InBuf;
        unsigned char *OutBuf;
        unsigned char *p, *q;
        unsigned u, n;

        /*CA_PRINTF("Fkt 0x0008: read BD Address Table\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        InBuf = (struct BT_AddressEntry *)CA_MALLOC(sizeof(struct BT_AddressEntry) *
                                                 BT_MAX_ADDRESS_ENTRIES);
        if (InBuf == 0) {
            SET_WORD(&answer[4], MBT_RESOURCE_ERROR);
            break;
        }
        OutBuf = (unsigned char *)CA_MALLOC( 8 + (6 + 250) * BT_MAX_ADDRESS_ENTRIES );
        if (OutBuf == 0) {
            SET_WORD(&answer[4], MBT_RESOURCE_ERROR);
            CA_FREE(InBuf);
            break;
        }
        p = OutBuf + 1; /* ein Byte Länge vorsehen */
        SET_WORD(p, 7); /* BTFunction 7 */
        p += 2 + 1; /* 2 Byte für das WORD und noch ein Byte für die beiden Structlängen dahinter (struct in struct) */
        n = BT_ReadConnectionTable(InBuf, BT_MAX_ADDRESS_ENTRIES);
        assert(n <= BT_MAX_ADDRESS_ENTRIES);
        for (u = 0; u < n; u++) {
            q = p;
            p++; /* Structlänge des BDAddressEntry structs */
            memcpy(p, &InBuf[u].BDAddr, 6);
            p += 6;
            if(InBuf[u].Geraetename) {
                *p = strlen(InBuf[u].Geraetename) + 1; /* Null mitzählen */
                memcpy(p + 1, InBuf[u].Geraetename, *p);
                p += *p + 1;
            } else {
                *p++ = 0; /*--- leerer struct kein geraetename ---*/
            }
            if (SetStructLen(q, p - (q + 1)) == 3)
                p += 2;
        }
        len = p - (OutBuf + 4);
        len += SetStructLen(&OutBuf[3], len) + 2;
        len += SetStructLen(&OutBuf[0], len);

        MANUFACTURER_REQ_MANUDATA(cmsg) = OutBuf;
        CAPI_CMSG_ANSWER (cmsg);
        CAPI_PUT_CMSG (cmsg);
        CA_FREE(InBuf);
        CA_FREE(OutBuf);
        return TRUE;
    }
    case 0x0008: { /* write BD Address Tabelle */
        static unsigned char answer[8] = {'\x07','\x08','\x00','\x04','\x00','\x00','\x00','\x00'};
        struct BT_AddressEntry *OutBuf;
        unsigned n, totallen;
        unsigned char *p;

        /*CA_PRINTF("Fkt 0x0008: write BD Address Table\n");*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        OutBuf = (struct BT_AddressEntry *)CA_MALLOC(sizeof(struct BT_AddressEntry) *
                                                  BT_MAX_ADDRESS_ENTRIES);
        if (OutBuf == 0) {
            SET_WORD(&answer[4], MBT_RESOURCE_ERROR);
            break;
        }
        p = Data;
        n = 0;
        totallen = len;
        while ( (n < BT_MAX_ADDRESS_ENTRIES) && (p < (Data + totallen)) ) {
            /* Länge des BDAddressEntry structs überspringen */
            StructLen(&p);
            /* BD Adresse umkopieren */
            memcpy(&OutBuf[n].BDAddr, p, 6);
            p += 6;
            len = StructLen(&p);
            /* Pointer auf den String in der Zieltabelle setzen */
            OutBuf[n].Geraetename = (char *)p;
            /* Arbeitspointer weitersetzen */
            p += len;
            /* nächste Runde */
            n++;
        }
        if (BT_WriteConnectionTable(OutBuf, n) != 0) { /* Fehler */
            SET_WORD(&answer[4], MBT_UNKNOWN_ERROR);
            break;
        }
        CA_FREE(OutBuf);
        break;
    }
    case 0x0009: { /* get Connection Settings */
        static unsigned char answer[10] = {'\x09','\x09','\x00','\x06','\x00','\x00','\x00','\x00','\x00','\x00'};
        unsigned InquiryScanEnable;
        unsigned UnknownBtDeviceEnable;
        unsigned IsdnEnable;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0009 get Connection Settings\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        BT_ReadConnectionSettings(&InquiryScanEnable,
                                  &UnknownBtDeviceEnable,
                                  &IsdnEnable);
        SET_WORD(&answer[4], (_cword)InquiryScanEnable);
        SET_WORD(&answer[6], (_cword)UnknownBtDeviceEnable);
        SET_WORD(&answer[8], (_cword)IsdnEnable);
        break;
    }
    case 0x000A: { /* get Local Device Info */
        static unsigned char answer[8] = {'\x07','\x0a','\x00','\x04','\x00','\x00','\x00','\x00'};

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x000a get local deviceinfo\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (BT_AccessLocalDeviceInfo() != 0) {
            SET_WORD(&answer[4], MBT_NOT_ALLOWED_IN_CURRENT_STATE);
            break;
        }
        break;
    }
    case 0x000B: { /* write BD Address (Productiontest) */
        static unsigned char answer[8] = {'\x07','\x0b','\x00','\x04','\x00','\x00','\x00','\x00'};

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x000b write BD Address (Productiontest)\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 9) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        BT_Write_Temp_BD_ADDR(Data);
        break;
    }

#   endif /* defined (BT_ACCESS) */
#   if defined (PC_CLIENT)
    /* Client Funktionen */
    case 0x0100: { /* set HCI Kommandomodus */
        static unsigned char answer[8] = {'\x07','\x00','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned HciMode;
        unsigned SimpleError;

        /*--- CA_PRINTF("Fkt 0x0100: set HCI Kommandomodus\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 5) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        HciMode = EXTRACT_WORD(Data);
        if (HciMode == 0) {
            BT_CloseTestHCI();
            SimpleError = MBT_OKAY;
        }
        else {
            SimpleError = BT_OpenTestHCI();
        }
        if (SimpleError != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
    case 0x0101: { /* senden / empfangen von HCI Kommandos */
        static unsigned char answer[8] = {'\x07','\x01','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned SimpleError;

        /*--- CA_PRINTF("Fkt 0x0101: senden/empfangen von HCI Kommandos\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if ((SimpleError = BT_WriteTestHCI(Data, len)) != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
    case 0x0102: { /* set Devicename */
        static unsigned char answer[8] = {'\x07','\x02','\x01','\x04','\x00','\x00','\x00','\x00'};
        char    Name[250];
        unsigned SimpleError;

        /*--- CA_PRINTF("Fkt 0x0102: set Devicename\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 3) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        if (len > 249) len = 249;
        memcpy(Name, Data, len);
        Name[len] = 0;
        if ( (SimpleError = BT_WriteLocalDeviceName(Name)) != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
        }
        break;
    }
    case 0x0103: { /* read Statistics */
        static unsigned char answer[8] = {'\x07','\x03','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned SimpleError;
        struct BT_ConnectionStatistic *BT_ConnectionStatisticsBuffer;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0103 read Statistics\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        BT_ConnectionStatisticsBuffer = (struct BT_ConnectionStatistic *)CA_MALLOC(sizeof(struct BT_ConnectionStatistic) * BT_MAX_CONNECTION_STATISTICS);
        if (BT_ConnectionStatisticsBuffer == 0) {
            /*--- CA_PRINTF("malloc fehlgeschlagen\n"); ---*/
            SET_WORD(&answer[4], MBT_RESOURCE_ERROR);
            break;
        }
        SimpleError = BT_ReadConnectionStatistics(BT_ConnectionStatisticsBuffer,
                                                  1, MANU_BtStatisticsInd);
        if (SimpleError != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            /*--- CA_PRINTF("BT_ReadConnectionStatistics fehlgeschlagen\n"); ---*/
            CA_FREE(BT_ConnectionStatisticsBuffer);
            BT_ConnectionStatisticsBuffer = 0;
            break;
        }
        break;
    }
    case 0x0104: { /* BT Suche nach anderen Geräten */
        static unsigned char answer[8] = {'\x07','\x04','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned long Zeitlimit;
        unsigned SearchParam;
        unsigned SimpleError;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0104 Suche nach andren Geraeten\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 9) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        Zeitlimit = EXTRACT_DWORD(Data);
        Data += sizeof(_cdword);
        SearchParam = EXTRACT_WORD(Data);
        if ((SimpleError = BT_StartInquirySearch(Zeitlimit, SearchParam)) != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
    case 0x0105: { /* BT Suche stoppen */
        static unsigned char answer[8] = {'\x07','\x05','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned SimpleError;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0105 Suche stoppen\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if ((SimpleError = BT_StopInquirySearch()) != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
    case 0x0106: { /* BT Verbindungsaufbau */
        static unsigned char answer[8] = {'\x07','\x06','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned char *BDAddr;
        unsigned char *PIN;
        unsigned PINLength;
        unsigned SimpleError;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0106 Verbindungsaufbau\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 10) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        BDAddr = Data;
        Data += 6;
        PINLength = StructLen(&Data);
        PIN = Data;
        if ((SimpleError = BT_StartConnection(BDAddr, PIN, PINLength)) != MBT_OKAY) {
            /*--- CA_PRINTF("BT_StartConnection liefert Fehler(%d)\n", RetVal); ---*/
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
    case 0x0107: { /* BT Verbindungsabbau */
        static unsigned char answer[8] = {'\x07','\x07','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned SimpleError;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0107 Verbindungsabbau\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if ((SimpleError = BT_StopConnection()) != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
    /* 0x0108 ist für die Abbau Ind reserviert */
    case 0x0109: { /* get Remote Device Info */
        static unsigned char answer[8] = {'\x07','\x09','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned char *BDAddr;
        unsigned SimpleError;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x0109 get remote deviceinfo\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 9) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        BDAddr = Data;
        if ((SimpleError = BT_RemoteDeviceInfo(BDAddr)) != MBT_OKAY) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        /* ab jetzt doch eine Conf erzeugen */
        break;
    }
    case 0x010A: { /* get Local Device Info */
        static unsigned char answer[8] = {'\x07','\x0a','\x01','\x04','\x00','\x00','\x00','\x00'};
        unsigned char *BDAddr;
        unsigned SimpleError;

        /*--- CA_PRINTF("MANU.C: BT Funktion 0x010a get local deviceinfo\n"); ---*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = answer;
        SET_DWORD(&answer[4], 0); /* beide Fehlerwerte nullen */
        if (ManuParamLen < 3) {
            SET_WORD(&answer[4], MBT_INVALID_PARAMS);
            break;
        }
        BDAddr = Data;
        if ((SimpleError = BT_LocalDeviceInfo()) != 0) {
            SET_WORD(&answer[4], (_cword)SimpleError);
            break;
        }
        break;
    }
#   endif /* defined (PC_CLIENT) */
#   endif /* defined (BLUETOOTH) */
    default:
#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH)
        if(!(BTFunction & 0x0100) || (BTFunction == 0x010F)) {
            static unsigned char msg[2048];
            if (BTFunction == 0x010F) {
                if (Data[0] == 2) {    /* PAN Data Transfer Open */
                    info(BT_PAN_ApplId == NO_APPLID);
                    BT_PAN_ApplId = cmsg->ApplId;
                }
                if (Data[0] == 1) {    /* PAN Data Transfer Close */
                    BT_PAN_ApplId = NO_APPLID;
                }
            }
            cmsg->Subcommand = CAPI_REQ;
            CAPI_CMSG_2_MESSAGE(cmsg, msg);
            E1_CAPI_Message_Send(msg);
            return TRUE;
        }
#endif /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH) ---*/
        /*CA_PRINTF("unbekannter Bluetooth Manu Request(0x%x)\n", BTFunction);*/
        MANUFACTURER_REQ_MANUDATA(cmsg) = (_cstruct)"\x00";
        MANUFACTURER_REQ_CLASS(cmsg) = 3; /*--- unknown bt-function ---*/
        break;
    }
    return FALSE;
}
#endif /*--- #if defined(VCOMM) || defined(BLUETOOTH) ---*/

#if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__))
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_VCOMM(void)
{
    VCommCtrlApplId = NO_APPLID;
}

/*-------------------------------------------------------------------------------------*\
 * Aufbau eines VCommCtrl MANUFACTURER_REQ/IND (AVM, Class 0, Function 97)
 *      _cstruct parameter
 *          _cword   function
 *                      1: open
 *                      2: close
 *                      3: write
 *                      4: read (only _IND/_RESP)
 *          _cstruct functionsdata
 *
 * Aufbau eines VCommCtrl MANUFACTURER_CONF (AVM, Class 0, Function 97)
 *      _cstruct parameter
 *          _cword   Return
 *
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void VCommCtrlApplCleanup(_cword ApplId) {
    if(VCommCtrlApplId == ApplId) {
        VCommCtrlApplId = NO_APPLID;
        E1Tx_CloseTransparent();
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
_cstruct VCommCtrl(_cword ApplId, _cstruct _Data) {
    _cword   pfunc;
    _cword   pret;
    _cstruct pstr;

    /*----- Data zeigt auf L„nge von _Data -----*/
    if (*_Data < 0x02) return _Data;
    pfunc = EXTRACT_WORD(_Data + 1);
    pret  = 0;
    pstr  = (_Data + 3);

    switch (pfunc) {
    case 1:
        if (VCommCtrlApplId != NO_APPLID) {
            pret = 0xff;
        }
        else {
            pret = (_cword)E1Tx_OpenTransparent();
            if(pret == 0)
                VCommCtrlApplId = ApplId;
        }
        break;
    case 2:
        if (VCommCtrlApplId != ApplId) {
            pret = 0xff;
        }
        else {
            VCommCtrlApplId = NO_APPLID;
            pret = (_cword)E1Tx_CloseTransparent();
        }
        break;
    case 3:
        if (VCommCtrlApplId != ApplId) {
            pret = 0xff;
        }
        else {
            pret = (_cword) E1Tx_SendTransparent((unsigned char __far *)pstr+1,
                                                  (unsigned int)*pstr);
        }
        break;
    default:
        pret = 0xff;
    }
    _Data[0] = 2;
    SET_WORD(_Data + 1, pret);
    return _Data;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MVCommCtrlInd(const BYTE *buf, int len) {
    _cmsg    cmsg[1];
    BYTE     TraceBuffer[132];

    if (VCommCtrlApplId == NO_APPLID) {
        return;
    }
    if (len > 128) {
        return;
    }


    TraceBuffer[0] = (BYTE)(len + 3);
    SET_WORD(TraceBuffer + 1, 4);
    TraceBuffer[3] = (BYTE)len;
    memcpy (TraceBuffer+4, buf, len);
    MANUFACTURER_IND ( cmsg, VCommCtrlApplId, 0,
                (_cword)(CAPI_INDEX+1),
                AVM_ID,
                0,
                97,
                TraceBuffer);
}

/*-------------------------------------------------------------------------------------*\
 * Aufbau eines VCommInit MANUFACTURER_REQ (AVM, Class 0, Function 98)
 *
 *  _cstruct parameter
 *      _cword   Enable
 *
 * Aufbau eines VCommInit MANUFACTURER_CONF (AVM, Class 0, Function 98)
 *  _cstruct parameter
 *      _cword   Return
 *
\*-------------------------------------------------------------------------------------*/
_cstruct VCommInit(_cword ApplId __attribute__((unused)), _cstruct _Data) {
    _cword __far    *pData;
    /*----- Data zeigt auf L„nge von _Data -----*/
    if (*_Data != 0x02) return _Data;
    pData = (_cword __far *) (_Data + 1);

#   if defined(BT_ACCESS) || (defined(FRITZX) && defined(__linux__))
    *pData = 0;
#   else /*--- #if defined(BT_ACCESS) ---*/
    switch (*pData) {
        case 0: /*----- switch to SPC mode, release VCOMM if possible -----*/
            *pData = (_cword)(CAP_DIsAnyPLCIInUse() ? 2 : 0);
            if (*pData == 0) {
                *pData = (_cword)(V1_Activate(FALSE, FALSE, TRUE) ? 0 : 1);
            }
            break;
        case 1: /*----- switch to ISDNmode, access VCOMM, if nesseccary -----*/
            V1_Activate(TRUE, FALSE, TRUE);
            break;
        default:
            *pData = 0xff;
            NOT_USED(ApplId);
    }
#   endif /*--- #else ---*/ /*--- #if defined(BT_ACCESS) ---*/
    return _Data;
}
#else /*--- #if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__)) ---*/
/*-------------------------------------------------------------------------------------*\
 * Dummy für E1-Lib
\*-------------------------------------------------------------------------------------*/
#if (! defined(_transputer))
void CAP_MVCommCtrlInd(const BYTE *buf, int len) {
    NOT_USED(buf);
    NOT_USED(len);
}
#endif /* (! defined(_transputer)) */
#endif /*--- else ---*/ /*--- #if defined(VCOMM) || defined(BT_ACCESS) || defined(ATM) ---*/

#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_VCOMM_USB(_cword ApplId)
{
    if (BT_PAN_ApplId == ApplId)
    {
        _cmsg         cmsg;
        unsigned char msg[64];
        unsigned char ManuData[] = {0x0F, 0x01, 0x01, 0x01};
        cmsg.ApplId = BT_PAN_ApplId;
        cmsg.Command = CAPI_MANUFACTURER;
        cmsg.Subcommand = CAPI_REQ;
        cmsg.Messagenumber = 0;
        cmsg.ManuID = AVM_ID;
        cmsg.Class = 0;
        cmsg.Function = 9;
        cmsg.ManuData = &ManuData[0];
        CAPI_CMSG_2_MESSAGE(&cmsg, msg);
        E1_CAPI_Message_Send(msg);
        BT_PAN_ApplId = NO_APPLID;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_VCOMM_USB(void)
{
    BT_PAN_ApplId = NO_APPLID;
}
#endif /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH) ---*/
#endif /*--- #ifndef MANUVCOM_C ---*/

