/*---------------------------------------------------------------------------*\
 * $Id: d3n_cr.h 1.3 2005/03/03 10:56:40Z klinde Exp $
 * $Log: d3n_cr.h $
 * Revision 1.3  2005/03/03 10:56:40Z  klinde
 * NT-Mode Weiterentwicklung
 * Revision 1.2  2005/02/09 11:08:37Z  MPlein
 * -KL/MP: Neue Namen zwecks NT_MODE Integration
 * Revision 1.1  2005/02/09 11:02:06Z  MPlein
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef D3N_CR_INC
#define D3N_CR_INC

#ifdef __cplusplus
extern "C" {
#endif


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_CrInit(void);
/*---------------------------------------------------------------------------*\
 *
 * int D3N_CRAlloc (int NewCR)
 *
 *      versucht, einen freien Eintrag in die CR-Tabelle zu alloziieren
 *      liefert den dazugehîrigen PLCI ( == Index in CR-Tabelle), oder
 *      -1 falls kein PLCI mehr frei ist
 *      fÅr NewCR == -1 wird eine eigene (neue, eindeutige) Callreference erzeugt.
 *
\*---------------------------------------------------------------------------*/
extern PLCI D3N_CRAlloc (unsigned NewCR);
extern PLCI D3N_CRAllocFromCapi (PLCI plci, int Interface);

/*---------------------------------------------------------------------------*\
 *
 * void D3N_CRFree ();
 *      arbeitet auf dem aktuellen PLCI,
 *
 *      gibt den entsprechenden Eintrag der CR-Tabelle wieder frei. D.h., da·
 *      danach diese Call Reference wieder frei ist, da· kein PLCI mehr exi-
 *      stiert, ...  Deswegen wird hier auch ein ev. benutzer B-Kanal mit
 *      freigegeben.
\*---------------------------------------------------------------------------*/
extern void D3N_CRFree (PLCI plci);
extern void D3N_CRFreeFromCapi (PLCI plci, BOOL FreeCr);
extern void D3N_CRFreeD3FromCapi (PLCI plci);

/*---------------------------------------------------------------------------*\
 *
 * PLCI D3_FindPlciByCallHandle (int CR)
 *
 *      versucht, den passenden Eintrag in der CR-Tabelle zu finden, und
 *      liefert den dazugehîrigen PLCI ( == Index in CR-Tabelle), oder
 *      -1 falls zu dieser Call Reference kein Eintrag vorhanden ist
\*---------------------------------------------------------------------------*/
extern PLCI D3N_FindPlciByCallHandle (unsigned CR);
extern unsigned D3N_FindCallHandleByPlci (PLCI plci);



#ifdef __cplusplus
}
#endif

#endif /* D3N_CR_INC */

