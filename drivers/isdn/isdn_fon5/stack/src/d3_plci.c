/*---------------------------------------------------------------------------*\
 * $Id: d3_plci.c 1.4 2005/02/28 13:14:04Z MPlein Exp $
 * $Log: d3_plci.c $
 * Revision 1.4  2005/02/28 13:14:04Z  MPlein
 * -MP: Plci-Überwachung, ob alles freigeben wurde
 * Revision 1.3  2005/02/22 09:27:06Z  MPlein
 * -HJO/MP: Plci-Vergabe round-robin, wegen Probleme mit
 * -HJO/MP: NT-Mode und TE-Mode bei CrFreeFrom(D3)Capi.
 * -HJO/MP: Hier wird NACH der Freigabe noch kurzfristig auf
 * -HJO/MP: plci zugegriffen --- um festzustellen, dass nicht mehr
 * -HJO/MP: belegt!
 * Revision 1.2  2005/02/14 10:29:42Z  MPlein
 * -MP: Plci_Inteface anlegen
 * Revision 1.1  2005/02/11 15:00:01Z  MPlein
 * Initial revision
 * Revision 1.1  2005/02/11 14:44:01Z  MPlein
 * Initial revision
\*---------------------------------------------------------------------------*/
#include "d3_plci.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
TPlci_Interface               Plci_Interface[D3_MAX_PLCI];
#if defined(PLCI_CHECK)
TPlci_Interface               Plci_InterfaceSave[D3_MAX_PLCI] = {0};
#endif /* defined(PLCI_CHECK) */
/*---------------------------------------------------------------------------*\
 *
\*---------------------------------------------------------------------------*/
#if defined(PLCI_CHECK)
static void Plci_ShowAlloced(void)
{
    static unsigned           Counter = 0;
    PLCI                      plci;
    BOOL                      Found = FALSE;

    /* Nur gelegentlicher Test */
    if (++Counter < 50)
    {
        return;
    }
    Counter = 0;
    for (plci = 0; plci < D3_MAX_PLCI; plci++)
    {
        /* In Benutzung und noch immer der unverändert !! */
        if ( (Plci_Interface[plci].InUse)
              && ( memcmp(&Plci_Interface[plci], &Plci_InterfaceSave[plci], sizeof(Plci_Interface[plci]))
                   == 0
                 )
           )
        {
            printk("Plci_ShowAlloced(Plci=%x Interface=%x) alloced\n", plci, Plci_Interface[plci]);
            Found = TRUE;
        }
        memcpy(&Plci_InterfaceSave[plci], &Plci_Interface[plci], sizeof(Plci_Interface[plci]));
    }
    if (Found)
    {
        printk("------End of List ----\n");
    }
}
#endif /* defined(PLCI_CHECK) */
/*---------------------------------------------------------------------------*\
 * Allocvergabe Round-Robin
\*---------------------------------------------------------------------------*/
#if defined(PLCI_ALLOC_FREE_DEBUG)
PLCI _Plci_Alloc(int Interface, char *file, int line)
#else /* defined(PLCI_ALLOC_FREE_DEBUG) */
PLCI Plci_Alloc(int Interface)
#endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
{
    PLCI plci;
    PLCI StartPlci;
    static PLCI NextPlci = 0;

    StartPlci = NextPlci;
    assert(Interface < D_MAXCHANNEL);
    for (;;)
    {
        plci = NextPlci++;
        if (NextPlci >= D3_MAX_PLCI)
        {
            NextPlci = 0;
        }
        if (StartPlci == NextPlci)
        {
            #if defined(PLCI_ALLOC_FREE_DEBUG)
            printk("Plci_Alloc(Interface=%x) returned plci=NO_PLCI %s@%d\n", Interface, file, line);
            #endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
            #if defined(PLCI_CHECK)
            Plci_ShowAlloced();
            #endif /* defined(PLCI_CHECK) */
            return NO_PLCI;
        }
        if (! Plci_Interface[plci].InUse)
        {
            Plci_Interface[plci].InUse = TRUE;
            Plci_Interface[plci].Interface = Interface;
            #if defined(PLCI_ALLOC_FREE_DEBUG)
            printk("Plci_Alloc(Interface=%x) returned plci=%x %s@%d\n", Interface, plci, file, line);
            #endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
            #if defined(PLCI_CHECK)
            Plci_ShowAlloced();
            #endif /* defined(PLCI_CHECK) */
            return plci;
        }
    }
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PLCI_ALLOC_FREE_DEBUG)
void _Plci_Free(PLCI plci, char *file, int line)
#else /* defined(PLCI_ALLOC_FREE_DEBUG) */
void Plci_Free(PLCI plci)
#endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
{
    assert(plci < D3_MAX_PLCI);
    assert(Plci_Interface[plci].InUse);
    #if defined(PLCI_ALLOC_FREE_DEBUG)
    printk("Plci_Free(Plci=%x) %s@%d\n", plci, file, line);
    #endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
    Plci_Interface[plci].InUse = FALSE;
    #if defined(PLCI_CHECK)
    Plci_ShowAlloced();
    #endif /* defined(PLCI_CHECK) */
}
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(PLCI_ALLOC_FREE_DEBUG)
int _Plci_GetInterface(PLCI plci, char *file, int line)
#else /* defined(PLCI_ALLOC_FREE_DEBUG) */
int Plci_GetInterface(PLCI plci)
#endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
{
    #if defined(PLCI_ALLOC_FREE_DEBUG)
    printk("Plci_GetInterface(Plci=%x) returned Interface=%x %s@%d\n", plci, Plci_Interface[plci].Interface, file, line);
    #endif /* defined(PLCI_ALLOC_FREE_DEBUG) */
    assert(plci < D3_MAX_PLCI);
    assert(Plci_Interface[plci].InUse);
    #if defined(PLCI_CHECK)
    Plci_ShowAlloced();
    #endif /* defined(PLCI_CHECK) */
    return Plci_Interface[plci].Interface;
}
