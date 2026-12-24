/*---------------------------------------------------------------------------*\

 * $Id: d3_cr.h 1.7 2004/04/21 12:42:23Z strevisany Exp $

 * $Log: d3_cr.h $
 * Revision 1.7  2004/04/21 12:42:23Z  strevisany
 * Revision 1.6  1999/06/09 14:35:33Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.5  1999/05/04 13:20:02  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.4  1999/03/01 16:36:53  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.3  1996/10/10 18:22:06  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.2  1996/09/24 18:21:01  HJORTMANN
 * - HJO/JOSH: wg. T1 Call Reference auf 16 bit, D3_KnowntoAppl nach D3
 * Revision 1.1  1996/03/08 16:21:45  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef D3_CR_INC
#define D3_CR_INC

#ifdef __cplusplus
extern "C" {
#endif


/*---------------------------------------------------------------------------*\
 *
 * int D3_CRAlloc (int NewCR)
 *
 *      versucht, einen freien Eintrag in die CR-Tabelle zu alloziieren
 *      liefert den dazugehîrigen PLCI ( == Index in CR-Tabelle), oder
 *      -1 falls kein PLCI mehr frei ist
 *      fÅr NewCR == -1 wird eine eigene (neue, eindeutige) Callreference erzeugt.
 *
\*---------------------------------------------------------------------------*/
extern int D3_GetNewCallReference(void);
extern PLCI D3_CRAlloc (int NewCR);
extern PLCI D3_CRAllocFromCapi (PLCI plci, int Interface);

/*---------------------------------------------------------------------------*\
 *
 * void D3_CRFree ();
 *      arbeitet auf dem aktuellen PLCI,
 *
 *      gibt den entsprechenden Eintrag der CR-Tabelle wieder frei. D.h., da·
 *      danach diese Call Reference wieder frei ist, da· kein PLCI mehr exi-
 *      stiert, ...  Deswegen wird hier auch ein ev. benutzer B-Kanal mit
 *      freigegeben.
\*---------------------------------------------------------------------------*/
extern void D3_CRFree (void);
extern void D3_CRFreeFromCapi (PLCI plci, BOOL FreeCr);
extern void D3_CRFreeD3FromCapi (PLCI plci);

/*---------------------------------------------------------------------------*\
 *
 * int D3_CRGet (int CR)
 *
 *      versucht, den passenden Eintrag in der CR-Tabelle zu finden, und
 *      liefert den dazugehîrigen PLCI ( == Index in CR-Tabelle), oder
 *      -1 falls zu dieser Call Reference kein Eintrag vorhanden ist
\*---------------------------------------------------------------------------*/
extern PLCI D3_CRGet (int CR);

/*---------------------------------------------------------------------------*\
 *
 * void D3_CheckReleaseD2(void)
 *
\*---------------------------------------------------------------------------*/
extern BOOL D3_CheckReleaseD2(void);


#ifdef __cplusplus
}
#endif

#endif /* D3_CR_INC */

