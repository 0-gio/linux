/*---------------------------------------------------------------------------*\

 * $Id: x25.h 1.11 1999/09/06 13:10:52Z HJOrtmann Exp $

 * $Log: x25.h $
 * Revision 1.11  1999/09/06 13:10:52Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI), 
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.10  1999/06/11 09:21:15  MPommerenke
 * - Sven/MaPom: ƒnderung f¸r Fritz!X  / no bchan
 * Revision 1.9  1999/05/04 13:20:07  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.8  1999/03/01 16:36:55  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.7  1998/11/11 16:14:22  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.6  1998/03/02 17:15:21  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.5  1997/01/30 15:00:02  HJORTMANN
 * - HJO: énderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.4  1996/10/24 12:24:27  HJORTMANN
 * - HJO: AKT_REQ im B-Kanal mit ParameterÅbergabe
 * Revision 1.3  1996/09/05 17:54:17  HJORTMANN
 * - HJO/JOSH: ApplId in B3 nicht benîtigt
 * Revision 1.2  1996/07/25 17:10:41  HJORTMANN
 * - HJO: ncpi handling unter CAPI Kontrolle
 * Revision 1.1  1996/03/08 16:22:09  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _X25_H
#define _X25_H

/*-------------------------------------------------------------------------*\
 * X25 wird in basetype.h definiert
\*-------------------------------------------------------------------------*/
#include "basetype.h"
#ifdef X25

#include "bdata.h"
#include "e1.h"
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern void X25Rm_CreateAllRMachinen(void);
#define X25_Init() X25Rm_CreateAllRMachinen()
/*-------------------------------------------------------------------------*/
extern USHORT X25Rm_ProtocolActivate
       ( BCHAN                BChan,
         _cap20_B3Protocol    B3Proto,
         _cap20_B3ParamsX25   *B3Params,
         int                  MaxBlkSize
       );
#define X25_ProtocolActivate(BChan, B3Proto, B3Params, MaxBlkSize) \
        X25Rm_ProtocolActivate(BChan, B3Proto, B3Params, MaxBlkSize)
/*-------------------------------------------------------------------------*/
extern void X25Rm_Handler(void);
#define X25_Handler()       X25Rm_Handler()
/*-------------------------------------------------------------------------*/
extern BYTE *X25Rm_GetLastRemoteNcpi
       ( BCHAN               BChan,
         NCCI                Ncci,
         BOOL                DestroyIt
       );
/*-------------------------------------------------------------------------*/
extern USHORT X25Rm_SetNcpi
       ( BCHAN               BChan,
         NCCI                Ncci,
         PBYTE               Ncpi,
         USHORT              Reason
       );
#define X25_SetNcpi(BChan, Ncci, Ncpi, Reason) \
        X25Rm_SetNcpi(BChan, Ncci, Ncpi, Reason)
/*-------------------------------------------------------------------------*/
extern B3DATA X25Ir_Rx
       ( BCHAN               BChan,
         BYTE                *Received,
         USHORT              ReceivedLen,
         BDATA               *CapiHandle,
         BOOL                *HeaderStoredInLayer3,
         struct _E1_RX_INFO  *RxInfo
       );
/*-------------------------------------------------------------------------*/
extern void X25Ir_Tx
       ( BCHAN               BChan,
         B3DATA              X25_Handle,
         E1_TXBUFF           *IrqTxInfo
       );
/*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
extern void X25Rm_ResetAllRessourcen(void);
#define X25_ResetAllRessourcen() X25Rm_ResetAllRessourcen()
#endif /* defined(C_PASSIV) */

#endif /* _X25 */

#endif /* X25_H */

