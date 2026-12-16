/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manudect.h 1.1 2006/02/16 17:59:47Z strevisany Exp $

    $Id: manudect.h 1.1 2006/02/16 17:59:47Z strevisany Exp $

    $Log: manudect.h $
    Revision 1.1  2006/02/16 17:59:47Z  strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUDECT_H
#define MANUDECT_H
#include "manuint.h"

#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
void CAP_MInit_DECT(void);
void CAP_MRelease_DECT(_cword ApplId);
unsigned int ManuREQHandler_DECT(_cmsg *cmsg);
void ManuINDHandler_DECT(unsigned char *ConfigData);
unsigned int ManuREQHandler_DECTControl(_cmsg *cmsg);
#else
#define CAP_MInit_DECT()
#define CAP_MRelease_DECT(ApplId)
#define ManuREQHandler_DECT(cmsg, Controller)
#define ManuINDHandler_DECT(ConfigData)
#define ManuREQHandler_DECTControl(cmsg, Controller)
#endif

#endif /*--- #ifndef MANUDECT_H ---*/
