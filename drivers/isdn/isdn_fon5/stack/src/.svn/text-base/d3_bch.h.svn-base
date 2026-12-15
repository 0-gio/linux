/*---------------------------------------------------------------------------*\

 * $Id: d3_bch.h 1.14 2005/03/03 10:56:40Z klinde Exp $

 * $Log: d3_bch.h $
 * Revision 1.14  2005/03/03 10:56:40Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.13  2005/02/14 10:01:09Z  strevisany
 * Revision 1.12  2005/02/14 09:43:51Z  MPlein
 * -MP: Linkkomfliklte mit NT-MODE beseitigt
 * Revision 1.11  2005/02/03 15:00:52Z  MPlein
 * -MP: Cip/Pots getrennt
 * Revision 1.10  2004/08/06 13:43:41Z  strevisany
 * Revision 1.9  2004/07/14 16:37:15Z  strevisany
 * - Progresstoene jetzt bei SIP von Blockebene generiert
 * - NL_Establish_Ind an Caufbauende Seite bei SIP erst nach NL_Establish_Resp von anderer seite
 * Revision 1.8  2004/03/16 14:36:00Z  strevisany
 * - SIP mit B-Kanalnutzung über 2. Controller
 * Revision 1.7  2000/03/20 13:50:58Z  HJOrtmann
 * - HJO: EarlyB3 Open nur bei entsprechender Anwendung
 * Revision 1.6  1999/06/09 14:35:33Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.5  1999/05/04 13:20:01  HJOrtmann
 * - HJO/MP: - C4 Änderungen, d.h. Unterstützung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD für GSM Unterstützung
 * Revision 1.4  1999/03/01 16:36:53  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.3  1997/05/05 11:16:50  HJORTMANN
 * - HJO: Erweiterte Informationen ueber Kanalzustand
 * Revision 1.2  1996/09/24 11:36:33  HJORTMANN
 * - HJO/JOSH: T1 Žnderungen
 * Revision 1.1  1996/03/08 16:21:44  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef D3_BCH_INC
#define D3_BCH_INC

#ifdef __cplusplus
extern "C" {
#endif

extern int D3_BAlloc (int BKanal, BOOL Forced);
extern int D3_BOpen (int EarlyB3);
extern void D3_BClose (void);
extern void D3_BFree (void);
extern int  D3_BGetState(int BKanal);
#if defined (NT_D_CHANNEL)
extern int  D3N_BGetState(int BKanal);
#endif
extern int D3_BGetCHIFromBCh(int BCh);
extern int D3_BGetBChFromCHI(int i);
#if defined(T1)
extern BCHAN D3_BReserveChannel (void);
#endif

#ifdef __cplusplus
}
#endif

#endif /* D3_BCH_INC */

