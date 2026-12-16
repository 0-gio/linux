/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifndef MANUDETS_H
#define MANUDETS_H
#include "manuint.h"

#if ((CONFIG_FBOX_UBIK2 == 3) || (CONFIG_FBOX_UBIK2 == 4)) && !defined(KILL_NT_MODE)
void CAP_MInit_DECTTAMStatus(void);
void CAP_MRelease_DECTTAMStatus(_cword ApplId);
unsigned int ManuREQHandler_DECTTAMStatus(_cmsg *cmsg);
void ManuINDHandler_DECTTAMStatus(unsigned char *Data);
#else
#define CAP_MInit_DECTTAMStatus()
#define CAP_MRelease_DECTTAMStatus(ApplId)
#define ManuREQHandler_DECTTAMStatus(cmsg, Controller)
#define ManuINDHandler_DECTTAMStatus(Data)
#endif

#endif /*--- #ifndef MANUDETS_H ---*/
