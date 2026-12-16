/*--------------------------------------------------------------------------*\
 
    $Id: manudeup.c 1.2 2006/03/15 10:27:54Z strevisany Exp $

    $Log: manudeup.c $
    Revision 1.2  2006/03/15 10:27:54Z  strevisany
    Revision 1.1  2006/02/24 12:15:06Z  strevisany
    Initial revision

\*--------------------------------------------------------------------------*/
#ifndef _manudeup_c_
#define _manudeup_c_

#include "blk.h"

_cword DECTApplId;
_cword DECTController;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_DECTUpdate(void)
{
    DECTApplId = NO_APPLID;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_DECTUpdate(_cword ApplId)
{
    if (DECTApplId == ApplId)
    {
        DECTApplId = NO_APPLID;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int ManuREQHandler_DECTUpdate(_cmsg *cmsg)
{
    _cstruct Data;
    _cword   Len;
    _cword   SubFunction;

    /* Die Anwendung, die den letzten Request geschickt hat, */
    /* bekommt alle folgenden Indications.                   */
    DECTController = (_cword)(cmsg->adr.adrController & 0x7F);
    DECTApplId = cmsg->ApplId;

    Data = cmsg->ManuData;
    ManuDebugPrintf(("ManuREQHandler_DECTUpdate: "));
    printstruct(Data);
    Len = StructLen(&Data);    /* setzt Data hinter die Länge */
    if (Len == 0)
    {
        info(0);
        return 3;
    }
    /* Inhalt: cword, cstruct */
    SubFunction = extract_le_unaligned_word(Data); Data += sizeof(short);
    switch (SubFunction)
    {
#if defined(DECT)
        case 1:    /* Start Update */
            BLK_DECTUpdateStart();
            return 0;
        case 2:    /* Data */
            Len = StructLen(&Data);    /* Struct auswerten */
            return BLK_DECTUpdateStoreTx(Data, Len);
        case 3:    /* Stop Update */
            BLK_DECTUpdateFinish();
            return 0;
        case 4:    /* Get DECT Firmware Version */
            BLK_DECTGetFirmwareVersion();
            return 0;
#endif/*--- #if defined(DECT) ---*/
        default:
            ManuDebugPrintf(("ManuREQHandler_DECTUpdate: unknown subfunction: %d", SubFunction));
            return 3;
    }
}

/*-------------------------------------------------------------------------------------*\
 * Indication nach oben schicken
\*-------------------------------------------------------------------------------------*/
void ManuINDHandler_DECTUpdate(unsigned char* ConfigData)
{
    _cmsg         cmsg;

    if (DECTApplId == NO_APPLID)
    {
        return;
    }
    MANUFACTURER_IND_HEADER(&cmsg, DECTApplId, 0, DECTController);
    MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
    MANUFACTURER_IND_CLASS(&cmsg) = 0;
    MANUFACTURER_IND_FUNCTION(&cmsg) = 15;
    MANUFACTURER_IND_MANUDATA(&cmsg) = ConfigData;
    CAPI_PUT_CMSG (&cmsg);
}

#endif /* _manudeup_c_*/
