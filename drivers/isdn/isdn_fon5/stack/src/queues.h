/*---------------------------------------------------------------------------*\

 * $Id: queues.h 1.21 2006/02/16 18:00:41Z strevisany Exp $

 * $Log: queues.h $
 * Revision 1.21  2006/02/16 18:00:41Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.20  2005/08/25 16:33:59Z  strevisany
 * Revision 1.19  2005/08/25 08:43:27Z  strevisany
 * - Troja jetzt auch mit Nachfrage
 * Revision 1.18  2005/02/18 12:05:57Z  broesicke
 * Anpassung f¸r D2L-Integration in FritzBox
 * Revision 1.17  2005/02/16 14:39:58Z  broesicke
 * D2L repariert f¸r ALADIN4
 * Revision 1.16  2005/02/08 16:29:03Z  MPlein
 * -MP: D2L raus, da neues Modell
 * Revision 1.15  2004/09/09 14:24:54Z  JGlagau
 * - NP/JG: 64Bit Bugfix typecasting f¸r Channel.
 * Revision 1.14  2004/06/02 08:13:53Z  broesicke
 * keine Queues f¸r D2L
 * Revision 1.13  2004/06/02 07:49:25Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.12  2004/05/27 06:34:16Z  broesicke
 * Revision 1.11  1999/08/17 10:08:42Z  HJOrtmann
 * Revision 1.10  1999/06/11 09:21:14  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.9  1998/11/11 16:14:21  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.8  1997/03/06 14:56:26  HJORTMANN
 * - HJO/MP: Integration MobileISDN
 * Revision 1.7  1997/01/30 15:00:01  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.6  1996/10/04 10:57:06  HJORTMANN
 * - HJO/MP: 32bit QueueOps von E1 bis CAPI - Step 1
 * Revision 1.5  1996/09/27 10:44:26  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.4  1996/07/24 16:04:44  DFRIEDEL
 * - Diego/MP: MULTI_D2 D2/D3_ChanEnqueue
 * Revision 1.3  1996/07/18 16:39:58  HJORTMANN
 * - MP: V.120 asynchron und bit transparent mode
 *       dabei erste 32-bit Queue eingefÅhrt
 * Revision 1.2  1996/06/10 10:26:18  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Fax-Queues gelîscht
 * Revision 1.1  1996/03/08 16:22:07  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _QUEUES_H
#define _QUEUES_H


#ifdef __cplusplus
extern "C" {
#endif

#include "channel.h"

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(C_PASSIV) && !defined(FRITZX) || defined(__linux__)
extern void QUEUE_ResetAllRessourcen(void);
#endif /* defined(C_PASSIV) && !defined(FRITZX) */
extern void QUEUE_Init(void);
#define D1_Enqueue32(M,P1,P2,C)      _D1_Enqueue32(M,P1,P2,C)
#if defined(D2L) && !defined(D2L_NT)  
#define D2_Enqueue32(M,P1,P2,C)      d2l_hdlr(M,P1,P2,C)
#else
#define D2_Enqueue32(M,P1,P2,C)      _D2_Enqueue32(M,P1,P2,C)
#endif
#if defined(D2L) && !defined(D2L_NT)  
#define D3_Enqueue32(M,P1,P2,C)      _D3_Handler(M,P1,P2,C)
#else
#define D3_Enqueue32(M,P1,P2,C)      _D3_Enqueue32(M,P1,P2,C)
#endif

#define D3_LocalEnqueue32(M,P1,P2,C) _D3_LocalEnqueue32(M,P1,P2,C)
#define D3_TmpEnqueue32(M,P1,P2,C)   _D3_TmpEnqueue32(M,P1,P2,C)
extern BOOL _D1_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern BOOL _D2_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern BOOL _D3_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern BOOL _D3_LocalEnqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern BOOL _D3_TmpEnqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern BOOL CAPI_DEnqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);

#if !defined(NO_BCHANNEL)
extern BOOL B1_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
#endif
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
extern BOOL B2_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern BOOL B3_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
#endif
extern BOOL CAPI_BEnqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);

#define D1_Dequeue32(P1,P2,C)	_D1_Dequeue32(P1,P2,C)
#define D2_Dequeue32(P1,P2,C)	_D2_Dequeue32(P1,P2,C)
#define D3_Dequeue32(P1,P2,C)	_D3_Dequeue32(P1,P2,C)
#define D3_LocalDequeue32(P1,P2,C)   _D3_LocalDequeue32(P1,P2,C)
#define D3_TmpDequeue32(P1,P2,C)   _D3_TmpDequeue32(P1,P2,C)
extern USHORT _D1_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern USHORT _D2_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern USHORT _D3_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern USHORT _D3_LocalDequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern USHORT _D3_TmpDequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
#if !defined(NO_BCHANNEL)
extern USHORT B1_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
#endif
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
extern USHORT B2_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern USHORT B3_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
#endif
extern USHORT CAPI_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);

extern BOOL   D1_MsgAvail (void);
extern BOOL   D2_MsgAvail (void);
extern BOOL   D3_MsgAvail (void);
extern BOOL   D3_LocalMsgAvail (void);
extern BOOL   D3_TmpMsgAvail (void);
#if !defined(NO_BCHANNEL)
extern BOOL   B1_MsgAvail (void);
#endif
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
extern BOOL   B2_MsgAvail (void);
extern BOOL   B3_MsgAvail (void);
#endif
extern BOOL   CAPI_MsgAvail (void);

#if defined(MOBILE)
extern BOOL M1_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern USHORT M1_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern BOOL   M1_MsgAvail (void);
#endif  

#if defined(TROJA)
extern BOOL TROJA_Enqueue32(USHORT M, int32 P1, int32 P2, BCHAN C);
extern USHORT TROJA_Dequeue32(int32 *Param1, int32 *Param2, BCHAN *BChan);
extern BOOL   TROJA_MsgAvail (void);
#endif /* #if defined(TROJA) */

#ifdef __cplusplus
}
#endif


#endif
