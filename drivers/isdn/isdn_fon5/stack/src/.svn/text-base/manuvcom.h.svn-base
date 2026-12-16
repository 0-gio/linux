/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuvcom.h 1.4 2004/04/21 12:46:39Z strevisany Exp $

    $Id: manuvcom.h 1.4 2004/04/21 12:46:39Z strevisany Exp $

    $Log: manuvcom.h $
    Revision 1.4  2004/04/21 12:46:39Z  strevisany
    Revision 1.3  2003/08/06 09:29:00Z  NPansch
    - NP: Manu #12/#13: Bugfix Standby/Hibernate
    Revision 1.2  2003/05/27 08:20:27Z  NPansch
    - NP: E1-CAPI-Message-Kanal für  Manu-ATM/ADSL 
    Revision 1.1  2003/01/29 08:25:01Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUVCOM_H
#define MANUVCOM_H

#include "manuint.h"

#if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__))
_cstruct VCommCtrl(_cword ApplId, _cstruct Data);
_cstruct VCommInit(_cword ApplId, _cstruct Data);
void CAP_MInit_VCOMM(void);
#else /*--- #if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) || (defined(FRITZX) && defined(__linux__)) ---*/
#define CAP_MInit_VCOMM()
#endif /*--- #else ---*/ /*--- #if defined (VCOMM) || defined(BT_ACCESS) || defined(ATM) ---*/

#if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH)
void CAP_MRelease_VCOMM_USB(_cword ApplId);
void CAP_MInit_VCOMM_USB(void);
void E1_CAPI_Message_Send(unsigned char *msg);
void Transparent_CAPI_Message_PowerUpTrigger(void (*OnPowerUp)(void));
#else /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH) ---*/
#define CAP_MRelease_VCOMM_USB(ApplId)
#define CAP_MInit_VCOMM_USB()
#endif /*--- #else ---*/ /*--- #if defined(VCOMM) && !defined(VCOMM1) && !defined(VCOMM2) && !defined(BLUETOOTH) ---*/

#if defined(VCOMM) || defined(BLUETOOTH)
int BluetoothReqDispatcher(_cstruct ManuData, _cmsg *cmsg);
#endif /*--- #if defined(VCOMM) || defined(BLUETOOTH) ---*/

#if defined(BLUETOOTH)
void CAP_MRelease_BLUETOOTH(_cword ApplId);
#else /*--- #if defined(BLUETOOTH) ---*/
#define CAP_MRelease_BLUETOOTH(ApplId)
#endif /*--- #else ---*/ /*--- #if defined(BLUETOOTH) ---*/

#endif /*--- #ifndef MANUVCOM_H ---*/
