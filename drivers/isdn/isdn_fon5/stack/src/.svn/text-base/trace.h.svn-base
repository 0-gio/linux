/*---------------------------------------------------------------------------*\

 * $Id: trace.h 1.14 2005/11/09 10:25:49Z strevisany Exp $

 * $Log: trace.h $
 * Revision 1.14  2005/11/09 10:25:49Z  strevisany
 * Revision 1.13  2005/02/08 15:20:34Z  MPlein
 * -KL: Tracing
 * Revision 1.12  2000/03/16 14:21:23Z  HJOrtmann
 * - HJO/MP: Trace modifiziert wg. T1
 * Revision 1.11  2000/03/07 15:49:26Z  HJOrtmann
 * - HJO: Init und ResetRessources f¸r manu und trace
 * Revision 1.10  2000/02/17 15:56:13Z  HJOrtmann
 * - HJO/KL: Trace f¸r unterschiedliche Controller
 * Revision 1.9  1999/06/11 09:21:15Z  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.8  1999/06/09 14:35:36  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.7  1999/03/01 16:36:55  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.6  1998/11/11 16:14:22  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.5  1997/10/09 14:20:32  hjortmann
 * - HJO/Josch: Trennung von Trace Implementation/CAPI Funktionalit‰t
 * Revision 1.4  1997/04/22 12:46:37  HJORTMANN
 * - HJO: Trace B2/d2...
 * Revision 1.3  1997/03/04 22:43:06  HJORTMANN
 * - HJO: B2/3 Trace ermîglichen
 * Revision 1.2  1997/01/28 17:39:14  HJORTMANN
 * - HJO: #define DYN_MEM hinzugefÅgt, _MSDOS entfernt, C_PASSIV reduziert
 * Revision 1.1  1996/04/19 13:46:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef TRACE_INC
#define TRACE_INC

#ifdef __cplusplus
extern "C" {
#endif


#ifdef TRACE

#if defined(C_PASSIV)
extern void Trace_ResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
extern void Trace_Init(void);
extern void TraceInit(unsigned, unsigned);
extern void TraceD3Rx(unsigned ChanId, const BYTE *buf, int len);
extern void TraceD3Tx(unsigned ChanId, const BYTE *buf, int len);
extern void TraceRxIRQ(BCHAN BCh, const BYTE *buf, USHORT len);
extern void TraceTxIRQ(BCHAN BCh, void *IrqTxInfo);
extern void TraceLayer2(BCHAN BCh, const BYTE *buf, int len, unsigned mask);
#define     TraceE2Rx(BCh,buf,len) TraceLayer2(BCh, buf, len, 0x400)
#define     TraceE2Tx(BCh,buf,len) TraceLayer2(BCh, buf, len, 0x800)

#define     TRACE_SPEC_D2_MSG(a)     "\xFE\xFF\xFC"a
#define     TRACE_SPEC_D2_MSGSIZE(a) (sizeof(a) + 3)

extern unsigned TraceLayer[D_MAXCHANNEL];

#else /*--- #ifdef TRACE ---*/

#if defined(C_PASSIV)
#define Trace_ResetAllRessourcen()
#endif /* defined(C_PASSIV) */
#define Trace_Init()
#define TraceInit(u1,u2)
#define TraceD3Rx(c,b,l)
#define TraceD3Tx(c,b,l)
#define TraceE2Rx(a,b,l)
#define TraceE2Tx(a,b,l)
#define TraceRxIRQ(a,b,l)
#define TraceTxIRQ(a,b)

#define     TRACE_SPEC_D2_MSG(a)
#define     TRACE_SPEC_D2_MSGSIZE(a)

#endif /*--- #else ---*//*--- #ifdef TRACE ---*/

#ifdef __cplusplus
}
#endif

#endif /* TRACE_IND */
