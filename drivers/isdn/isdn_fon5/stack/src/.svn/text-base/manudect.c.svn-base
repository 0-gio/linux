/*--------------------------------------------------------------------------*\
    $Id: manudect.c 1.1 2006/02/16 17:59:46Z strevisany Exp $
    $Log: manudect.c $
    Revision 1.1  2006/02/16 17:59:46Z  strevisany
    Initial revision
\*--------------------------------------------------------------------------*/
#ifndef _manudect_c_
#define _manudect_c_

#include "blk.h"

_cword DECTApplId;
_cword DECTController;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_DECT(void)
{
    DECTApplId = NO_APPLID;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_DECT(_cword ApplId)
{
    if (DECTApplId == ApplId)
    {
        DECTApplId = NO_APPLID;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int ManuREQHandler_DECT(_cmsg *cmsg)
{
    _cstruct Data;
    _cword   Len;

    /* Die Anwendung, die den letzten Request geschickt hat, */
    /* bekommt alle folgenden Indications.                   */
    DECTController = (_cword)(cmsg->adr.adrController & 0x7F);
    DECTApplId = cmsg->ApplId;

    Data = cmsg->ManuData;
    ManuDebugPrintf(("ManuREQHandler_DECT: "));
    printstruct(Data);
    Len = StructLen(&Data);    /* setzt Data hinter die Länge */
    if (Len == 0)
    {
        info(0);
        return 3;
    }
    /* Inhalt ist ein struct */
    Len = StructLen(&Data);    /* setzt Data hinter die Länge */
#if defined(DECT)
    return BLK_DECTConfigTx(Data, Len);
#else/*--- #if defined(DECT) ---*/
    info(0);
    return 3;
#endif/*--- #else ---*//*--- #if defined(DECT) ---*/
}

/*-------------------------------------------------------------------------------------*\
 * Indication nach oben schicken
\*-------------------------------------------------------------------------------------*/
void ManuINDHandler_DECT(unsigned char* ConfigData)
{
    _cmsg         cmsg;
    static unsigned char Buf[2048]; // hbl: frame exceed warning
    unsigned int  Len;

    if (DECTApplId == NO_APPLID)
    {
        return;
    }

    /* struct einpacken */
    Len = (ConfigData[0] == 0xFF) ? (ConfigData[1] + (ConfigData[2] << 8) + 3) : (ConfigData[0] + 1);
    if (Len < 255)
    {
        Buf[0] = (unsigned char)Len;
        memcpy(&Buf[1], ConfigData, Len);
    }
    else
    {
        Buf[0] = 0xFF;
        Buf[1] = (unsigned char)(Len & 0xFF);
        Buf[2] = (unsigned char)((Len >> 8) & 0xFF);
        memcpy(&Buf[3], ConfigData, Len);
    }

    MANUFACTURER_IND_HEADER(&cmsg, DECTApplId, 0, DECTController);
    MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
    MANUFACTURER_IND_CLASS(&cmsg) = 0;
    MANUFACTURER_IND_FUNCTION(&cmsg) = 14;
    MANUFACTURER_IND_MANUDATA(&cmsg) = Buf;
    CAPI_PUT_CMSG (&cmsg);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int ManuREQHandler_DECTControl(_cmsg *cmsg)
{
    _cstruct Data;
    _cword   Len;
    _cword   SubFunction;

    Data = cmsg->ManuData;
    ManuDebugPrintf(("ManuREQHandler_DECTControl: "));
    printstruct(Data);
    Len = StructLen(&Data);    /* setzt Data hinter die Länge */
    if (Len == 0)
    {
        info(0);
        return FALSE;
    }
    /* Inhalt: cword  (subfunction) */
    SubFunction = extract_le_unaligned_word(Data); Data += sizeof(short);
    switch (SubFunction)
    {
#if defined(DECT)
        case 1:    /* DECT on */
            BLK_DECTControlActivate();
            return TRUE;
        case 2:    /* DECT off */
            BLK_DECTControlDeactivate();
            return TRUE;
#endif/*--- #if defined(DECT) ---*/
        default:
            ManuDebugPrintf(("ManuREQHandler_DECTControl: unknown subfunction: %d", SubFunction));
            return FALSE;
    }
}

#endif /* _manudect_c_*/
