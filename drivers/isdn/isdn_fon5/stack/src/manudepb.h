/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manudepb.h 1.1 2006/02/24 12:15:05Z strevisany Exp $

    $Id: manudepb.h 1.1 2006/02/24 12:15:05Z strevisany Exp $

    $Log: manudepb.h $
    Revision 1.1  2006/02/24 12:15:05Z  strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUDEPB_H
#define MANUDEPB_H
#include "manuint.h"

#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
void CAP_MInit_DECTPhoneBook(void);
void CAP_MRelease_DECTPhoneBook(_cword ApplId);
unsigned int ManuREQHandler_DECTPhoneBook(_cmsg *cmsg);
void ManuINDHandler_DECTPhoneBook(unsigned char *Data);
#else
#define CAP_MInit_DECTPhoneBook()
#define CAP_MRelease_DECTPhoneBook(ApplId)
#define ManuREQHandler_DECTPhoneBook(cmsg, Controller)
#define ManuINDHandler_DECTPhoneBook(Data)
#endif

#endif /*--- #ifndef MANUDEPB_H ---*/
