/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuvcoi.h 1.3 2004/04/21 12:46:38Z strevisany Exp $

    $Id: manuvcoi.h 1.3 2004/04/21 12:46:38Z strevisany Exp $

    $Log: manuvcoi.h $
    Revision 1.3  2004/04/21 12:46:38Z  strevisany
    Revision 1.2  2003/05/27 08:20:27Z  NPansch
    - NP: E1-CAPI-Message-Kanal für  Manu-ATM/ADSL 
    Revision 1.1  2003/01/29 08:25:12Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUVCOI_H
#define MANUVCOI_H

#include "manuvcom.h"

#if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__))
#include "d3_data.h"
/* Extern definierte Funktionen */
extern unsigned int E1Tx_OpenTransparent(void);
extern unsigned int E1Tx_CloseTransparent(void);
extern unsigned int E1Tx_SendTransparent(unsigned char __far * , unsigned int);
extern int V1_Activate(unsigned int Activate, unsigned int defered, unsigned int CallFromSpc);
static _cword VCommCtrlApplId = NO_APPLID;
#endif /*--- #if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__)) ---*/

#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH)
static _cword BT_PAN_ApplId;    /* für BT-Function 0x010F PAN Data Transfer */
#endif /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH) ---*/

#endif /*--- #ifndef MANUVCOI_H ---*/

