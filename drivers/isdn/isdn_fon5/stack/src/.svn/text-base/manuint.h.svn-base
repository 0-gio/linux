/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuint.h 1.7 2005/02/18 12:05:56Z broesicke Draft $

    $Id: manuint.h 1.7 2005/02/18 12:05:56Z broesicke Draft $

    $Log: manuint.h $
    Revision 1.7  2005/02/18 12:05:56Z  broesicke
    Anpassung für D2L-Integration in FritzBox
    Revision 1.6  2005/02/16 14:39:56Z  broesicke
    D2L repariert für ALADIN4
    Revision 1.5  2005/02/08 15:55:13Z  MPlein
    -MP: D2L raus, da neues Modell
    Revision 1.4  2004/06/17 07:56:22Z  strevisany
    Defines bereinigt
    Revision 1.1  2003/01/29 08:25:05Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUINT_H
#define MANUINT_H

#include "basetype.h"
#include "manu.h"
#include "cap20d.h"
#include "cap20.h"
#include "li.h"
#include "lower.h"
#include "messages.h"
#include "queues.h"
#include "e1.h"
#if defined (USA)
#include "d2_multi.h"
#endif /*--- #if defined (USA) ---*/
#if !defined(D2L) || defined(D2L_NT)  
#include "b2.h"
#endif
#include "d3_bch.h"
#include "bconsts.h"
#include "channel.h"

#if defined(FRITZX)
#include "capidef.h"
#endif /*--- #if defined(FRITZX) ---*/

#define AVM_ID 0x214D5641
#if defined(AT_C) || defined(M3)
#define VCOMM1
#endif /*--- #if defined(AT_C) || defined(M3) ---*/

#if defined (ATM)
/*--- static _cword ADSLLM_ReqCount; ---*/
_cstruct ATM_ManuRequest(_cstruct RequestData);
_cstruct E1_ADSLManuRequest(_cstruct RequestData);
#endif /*--- #if defined (ATM) ---*/

#if defined(BLUETOOTH)
#if !defined(PC_CLIENT) && !defined(BT_ACCESS)
#error define  BT_ACCESS oder PC_CLIENT fehlt
#endif /*--- #if !defined(PC_CLIENT) && !defined(BT_ACCESS) ---*/
#include "manu_bt.h"
#endif /*--- #if defined(BLUETOOTH) ---*/

/*--- #include "manuatm.h" ---*/
/*--- #include "manufx.h" ---*/
/*--- #include "manusup.h" ---*/
/*--- #include "manutro.h" ---*/
/*--- #include "manuusa.h" ---*/
/*--- #include "manuvcom.h" ---*/

#endif /*--- #ifndef MANUINT_H ---*/
