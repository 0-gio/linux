/*---------------------------------------------------------------------------*\

 * $Id: cap20.h 1.13 2002/04/30 12:21:46Z MPlein Exp $

 * $Log: cap20.h $
 * Revision 1.13  2002/04/30 12:21:46Z  MPlein
 * -MP/DDorau: Cap_IgnoreDataCrc. Wenn Inval-Crc, dann testet Funktion ob Crc notwendig
 * Revision 1.12  2000/07/28 12:00:52Z  HJOrtmann
 * - HJO: CA_WakeupControl nut bei LISTE_ƒnderung aufrufen )ScheduleKontext)
 * Revision 1.11  2000/07/13 14:31:13Z  MPommerenke
 * - MaPom: syntax
 * Revision 1.10  2000/07/13 13:23:43Z  HJOrtmann
 * - HJO: Vorbereitungen Powermanagement (C_PASSIV)
 * Revision 1.9  1999/09/10 14:11:50Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.8  1999/06/09 12:01:58  HJOrtmann
 * - HJO/MaPom: weiter f¸r C4
 * Revision 1.7  1999/06/08 16:05:25  HJOrtmann
 * - HJO: ListenReq Parameter f¸r mehrere Interfaces
 *        (to do: SupplServ !)
 * Revision 1.6  1998/11/11 16:14:08  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.5  1997/11/24 15:35:37  HJOrtmann
 * - HJO/MaPom: VCOMM Unterst¸tzung
 * Revision 1.4  1997/04/09 14:10:32  JSchieberlein.sw.avm
 * - JOSH: Schutz gegen wiederfolten includen eingefÅgt
 * Revision 1.3  1997/04/09 13:40:50  JSchieberlein.sw.avm
 * - JOSH: CheckNCCIStateIntern exportiert
 * Revision 1.2  1997/03/14 14:48:34  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen énderungen)
 * Revision 1.1  1996/03/08 16:21:38  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _cap20_h
#define _cap20_h
#ifdef __cplusplus
extern "C" {
#endif

#include "capi20.h"
#include "cap20b.h"

extern int  CAPI_Init(void);
#if defined(C_PASSIV)
extern void CAPI_InitResetAllRessourcen(void);
extern void CAPI_GetProfileResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
extern unsigned CAPI_RebuildD3Mask(int Interface, int CalledByListen);
extern void CAPI_SetB3Enqueue(PLCI);
extern void CAPI_SetBProtocol(PLCI);
extern void CAPI_Handler(void);
extern void CAPI_Add_GlobalOption(unsigned long Protokoll);
extern BYTE *CAPI_GetProfile(unsigned int);
extern void CAPI_AppHandler(_cmsg *cmsg);

extern _cword CheckNCCIStateIntern(NCCI ncci, CAP_NCCISTATE *state);
extern _cstruct SCopy (_cstruct Dest, _cstruct Scr, int maxlen);
extern unsigned int CAP_IgnoreDataCrc(unsigned char *MessageBuffer);

#if defined (FAX)
extern char AVMTime[80];
#endif

extern unsigned     CAPI_INDEX;
extern _cword       CAP_MessageNumber;

extern int          CAP_MAX_PLCI;
extern int          CAP_MAX_NCCI;

#define CAP_APPLID_KNOWN(x)     ( (x) )
#define CAP_ERROR(x)            ( (x) & 0xFF00 )

#ifdef __cplusplus
}
#endif
#endif
