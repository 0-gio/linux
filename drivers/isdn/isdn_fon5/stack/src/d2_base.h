/*---------------------------------------------------------------------------*\

 * $Id: d2_base.h 1.2 1998/01/16 15:25:37Z HJOrtmann Rel $

 * $Log: d2_base.h $
 * Revision 1.2  1998/01/16 15:25:37Z  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.1  1996/03/08 16:21:43  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef _D2_BASE_H
#define _D2_BASE_H

/*-------------------------------------------------------------------------*\
 * Sapi-Values
\*-------------------------------------------------------------------------*/
#define D2C_SapiForCallControl  0   /* D3 */
#define D2C_SapiForX31          16  /* X31 */
#define D2C_SapiForDLManagement 63  /* D2 */
/*-------------------------------------------------------------------------*\
 * Tei-Values
\*-------------------------------------------------------------------------*/
#define D2C_TeiBroadcast        127
#define D2C_TeiFirstNonFixed    64
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define D2M_IsBroadcastTei(Tei) ((Tei) == D2C_TeiBroadcast)
#define D2M_IsFixedTei(Tei)     ((Tei) < D2C_TeiFirstNonFixed)
#define D2M_IsAutomaticTei(Tei) ( ((Tei) >= D2C_TeiFirstNonFixed) \
                                  && ((Tei) < D2C_TeiBroadcast) \
                                )
#endif /* _D2_BASE_H */
