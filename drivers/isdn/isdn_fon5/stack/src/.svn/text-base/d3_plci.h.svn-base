/*---------------------------------------------------------------------------*\
 * $Id: d3_plci.h 1.3 2005/02/28 13:14:04Z MPlein Exp $
 * $Log: d3_plci.h $
 * Revision 1.3  2005/02/28 13:14:04Z  MPlein
 * -MP: Plci-Überwachung, ob alles freigeben wurde
 * Revision 1.2  2005/02/22 09:27:08Z  MPlein
 * -HJO/MP: Plci-Vergabe round-robin, wegen Probleme mit
 * -HJO/MP: NT-Mode und TE-Mode bei CrFreeFrom(D3)Capi.
 * -HJO/MP: Hier wird NACH der Freigabe noch kurzfristig auf
 * -HJO/MP: plci zugegriffen --- um festzustellen, dass nicht mehr
 * -HJO/MP: belegt!
 * Revision 1.1  2005/02/11 15:34:34Z  klinde
 * Initial revision
 * Revision 1.1  2005/02/11 14:44:04Z  MPlein
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef D3_PLCI_H_
#define D3_PLCI_H_


#ifdef __cplusplus
extern "C" {
#endif

#include "basetype.h"
#include "dconsts.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
//#define PLCI_ALLOC_FREE_DEBUG
//#define PLCI_CHECK
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef struct
{
    BOOL                             InUse;
    int                              Interface;
} TPlci_Interface;
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern TPlci_Interface               Plci_Interface[D3_MAX_PLCI];
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PLCI_ALLOC_FREE_DEBUG)
 extern PLCI _Plci_Alloc(int Interface, char *file, int line);
 #define Plci_Alloc(p) _Plci_Alloc(p, __FILE__, __LINE__)
#else /* defined(PLCI_ALLOC_FREE_DEBUG) */
 extern PLCI Plci_Alloc(int Interface);
#endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PLCI_ALLOC_FREE_DEBUG)
 extern void _Plci_Free(PLCI plci, char *file, int line);
 #define Plci_Free(p) _Plci_Free(p, __FILE__, __LINE__)
#else /* defined(PLCI_ALLOC_FREE_DEBUG) */
 extern void Plci_Free(PLCI plci);
#endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PLCI_ALLOC_FREE_DEBUG)
 extern int _Plci_GetInterface(PLCI plci, char *file, int line);
 #define Plci_GetInterface(p) _Plci_GetInterface(p, __FILE__, __LINE__)
#else /* defined(PLCI_ALLOC_FREE_DEBUG) */
 extern int Plci_GetInterface(PLCI plc);
#endif /* defined(PLCI_ALLOC_FREE_DEBUG) */

#ifdef __cplusplus
}
#endif
#endif /* #ifndef D3_PLCI_H_ */
