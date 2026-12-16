/*---------------------------------------------------------------------------*\

 * $Id: x25_pfac.c 1.4 2006/02/16 18:00:44Z strevisany Exp $

 * $Log: x25_pfac.c $
 * Revision 1.4  2006/02/16 18:00:44Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.3  2004/04/27 12:38:25Z  klinde
 * ƒnderungen f¸r Linux-Umgebung
 * Revision 1.2  1998/01/16 15:26:03Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.1  1996/03/08 16:22:14  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(X25)

#include "bitmacro.h"
#include "x25_rmac.h"
#include "critical.h"
#include "err20.h"
/*-------------------------------------------------------------------------*\
 * Liefert INF_NoError oder INF_NCPINotSupported
\*-------------------------------------------------------------------------*/
USHORT X25Pm_CheckFacilityToMaxValues
       ( X25T_Facility       *X25_Facility,
         X25T_NcpiTestMode   NcpiTestMode
       )
{
    #define X25MPm_IsWrong(TestWert, MaxWert, DefaultWert) \
            ( ((TestWert > MaxWert) || (TestWert == 0)) \
              && (TestWert != DefaultWert) \
            )
    BYTE                     MaxRxWinSize;
    BYTE                     MaxTxWinSize;
    USHORT                   MaxRxPaketSize;
    USHORT                   MaxTxPaketSize;

    if (NcpiTestMode == X25C_TestWithCapiNcpi)
    {
        MaxRxWinSize = X25VPm_RxWinSize;
        MaxTxWinSize = X25VPm_TxWinSize;
        MaxRxPaketSize = X25VPm_RxPaketSize;
        MaxTxPaketSize = X25VPm_TxPaketSize;
    }
    else
    {
        MaxRxWinSize = X25C_MaxWindowSize;
        MaxTxWinSize = X25C_MaxWindowSize;
        MaxRxPaketSize = X25C_MaxPaketSize;
        MaxTxPaketSize = X25C_MaxPaketSize;
    }
    /* Sind Window-Facilitys im NCPI enthalten ? */
    if (AreAllBits1(X25V_FacIndication, X25B_FacilityWindowSize))
    {
        /* NCPI(Rx/TxWinSize) darf nicht 0 und nicht grî·er als */
        /* Maximalwerte sein. Aber die WindowSize 2 wird in jedem Fall */
        /* zugelassen (Pflichtwert aus X25) */
        if ( X25MPm_IsWrong( X25V_TxWinSize, MaxTxWinSize,
                             X25C_DefaultWindowSize
                           )
             || X25MPm_IsWrong( X25V_RxWinSize, MaxRxWinSize,
                                X25C_DefaultWindowSize
                              )
           )
        {
            return INF_NCPINotSupported;
        }
    }
    if (AreAllBits1(X25V_FacIndication, X25B_FacilityPaketSize))
    {
        /* NCPI(Rx/TxPaketSize) darf nicht 0 und nicht grî·er als */
        /* Maximalwerte sein. Aber die Grî·e 128  wird in jedem Fall */
        /* zugelassen (Pflichtwert der X25) */
        if ( X25MPm_IsWrong( X25V_TxPaketSize, MaxTxPaketSize,
                             X25C_DefaultPaketSize
                           )
             || X25MPm_IsWrong( X25V_RxPaketSize, MaxRxPaketSize,
                                X25C_DefaultPaketSize
                              )
           )
        {
            return INF_NCPINotSupported;
        }
    }
    return INF_NoError;
    #undef X25MPm_IsWrong
}
/*-------------------------------------------------------------------------*\
 * Gnadenlos die WindowSize und PaketSize der aktuellen PMachine
 * Åberschreiben und hoffen, es hat vorher jemand den Inhalt geprÅft
\*-------------------------------------------------------------------------*/
void X25Pm_OverwritePmLocalFacilitys
     (X25T_Facility          *X25_Facility)
{
    EnterCritical();
    if (AreAllBits1(X25V_FacIndication, X25B_FacilityPaketSize))
    {
        /* FÅr die PMachine die Paket-Maximalwerte speichern */
        X25VPm_TxPaketSize = X25V_TxPaketSize;
        X25VPm_RxPaketSize = X25V_RxPaketSize;
    }
    if (AreAllBits1(X25V_FacIndication, X25B_FacilityWindowSize))
    {
        /* FÅr die PMachine die Window-Maximalwerte speichern */
        X25VPm_TxWinSize = X25V_TxWinSize;
        X25VPm_RxWinSize = X25V_RxWinSize;
    }
    LeaveCritical();
}

#else /* X25 */
#if !defined(__linux__)
static int                   X25PFAC_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/
#endif /* X25 */
