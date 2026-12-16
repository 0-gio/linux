/*--------------------------------------------------------------------------*\
 
    $Id: manudepb.c 1.1 2006/02/24 12:15:05Z strevisany Exp $

    $Log: manudepb.c $
    Revision 1.1  2006/02/24 12:15:05Z  strevisany
    Initial revision

\*--------------------------------------------------------------------------*/
#ifndef _manudepb_c_
#define _manudepb_c_

#include "blk.h"

_cword DECTApplId;
_cword DECTController;

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_DECTPhoneBook(void)
{
    DECTApplId = NO_APPLID;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MRelease_DECTPhoneBook(_cword ApplId)
{
    if (DECTApplId == ApplId)
    {
        DECTApplId = NO_APPLID;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int ManuREQHandler_DECTPhoneBook(_cmsg *cmsg)
{
    _cstruct Data;
    _cword   Len;

    /* Die Anwendung, die den letzten Request geschickt hat, */
    /* bekommt alle folgenden Indications.                   */
    DECTController = (_cword)(cmsg->adr.adrController & 0x7F);
    DECTApplId = cmsg->ApplId;

    Data = cmsg->ManuData;
    ManuDebugPrintf(("ManuREQHandler_DECTPhoneBook: "));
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
    return BLK_DECTPhoneBookTx(Data, Len);
#else/*--- #if defined(DECT) ---*/
    return 3;
#endif/*--- #else ---*//*--- #if defined(DECT) ---*/
}

/*-------------------------------------------------------------------------------------*\
 * Indication nach oben schicken
\*-------------------------------------------------------------------------------------*/
void ManuINDHandler_DECTPhoneBook(unsigned char* Data)
{
    _cmsg         cmsg;
    static unsigned char Buf[2048]; // hbl: frame exceed warning
    unsigned int  Len;

    if (DECTApplId == NO_APPLID)
    {
        return;
    }

    /* struct einpacken */
    Len = (Data[0] == 0xFF) ? (Data[1] + (Data[2] << 8) + 3) : (Data[0] + 1);
    if (Len < 255)
    {
        Buf[0] = (unsigned char)Len;
        memcpy(&Buf[1], Data, Len);
    }
    else
    {
        Buf[0] = 0xFF;
        Buf[1] = (unsigned char)(Len & 0xFF);
        Buf[2] = (unsigned char)((Len >> 8) & 0xFF);
        memcpy(&Buf[3], Data, Len);
    }

    MANUFACTURER_IND_HEADER(&cmsg, DECTApplId, 0, DECTController);
    MANUFACTURER_IND_MANUID(&cmsg) = AVM_ID;
    MANUFACTURER_IND_CLASS(&cmsg) = 0;
    MANUFACTURER_IND_FUNCTION(&cmsg) = 14;
    MANUFACTURER_IND_MANUDATA(&cmsg) = Buf;
    CAPI_PUT_CMSG (&cmsg);
}

#endif /* _manudepb_c_*/
