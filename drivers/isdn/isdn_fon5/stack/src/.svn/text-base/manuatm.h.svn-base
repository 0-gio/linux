/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuatm.h 1.1 2003/01/29 08:25:02Z blabitzke Exp $

    $Id: manuatm.h 1.1 2003/01/29 08:25:02Z blabitzke Exp $

    $Log: manuatm.h $
    Revision 1.1  2003/01/29 08:25:02Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUATM_H
#define MANUATM_H
#include "manuint.h"

#if defined (ATM)
extern void MANU_ADSL_LM_IND(unsigned char *ManuData);
void ManuREQHandler_ATM(_cmsg *cmsg, unsigned Controller);
void CAP_MRelease_ATM(_cword ApplId);
void CAP_MInit_ATM(void);
#else /*--- #if defined (ATM) ---*/
#define ManuREQHandler_ATM(cmsg, Controller)
#define CAP_MRelease_ATM(ApplId)
#define CAP_MInit_ATM()
#endif /*--- #else ---*/ /*--- #if defined (ATM) ---*/

#endif /*--- #ifndef MANUATM_H ---*/
