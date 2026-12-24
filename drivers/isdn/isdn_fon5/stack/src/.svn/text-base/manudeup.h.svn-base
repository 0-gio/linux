/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manudeup.h 1.1 2006/02/24 12:15:04Z strevisany Exp $

    $Id: manudeup.h 1.1 2006/02/24 12:15:04Z strevisany Exp $

    $Log: manudeup.h $
    Revision 1.1  2006/02/24 12:15:04Z  strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUDEUP_H
#define MANUDEUP_H
#include "manuint.h"

#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
void CAP_MInit_DECTUpdate(void);
void CAP_MRelease_DECTUpdate(_cword ApplId);
unsigned int ManuREQHandler_DECTUpdate(_cmsg *cmsg);
void ManuINDHandler_DECTUpdate(unsigned char *ConfigData);
#else
#define CAP_MInit_DECTUpdate()
#define CAP_MRelease_DECTUpdate(ApplId)
#define ManuREQHandler_DECTUpdate(cmsg, Controller)
#define ManuINDHandler_DECTUpdate(ConfigData)
#endif

#endif /*--- #ifndef MANUDEUP_H ---*/
