/*---------------------------------------------------------------------------*\

 * $Id: b2_v42.h 1.15 2001/10/22 09:41:56Z strevisany Exp $

 * $Log: b2_v42.h $
 * Revision 1.15  2001/10/22 09:41:56Z  strevisany
 * - ST: Includeprotection Arm-Compiler 'tauglich'
 * Revision 1.14  2001/01/23 10:18:07Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.13  1999/07/02 13:42:20Z  HJOrtmann
 * - HJO: ResetRessources
 * Revision 1.12  1999/06/09 14:35:31  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.11  1999/05/04 13:19:55  HJOrtmann
 * - HJO/MP: - C4 ƒnderungen, d.h. Unterst¸tzung mehrerer
 *             Interfaces (D_MAX_CHANNEL)
 *           - D2_NO_LAPD f¸r GSM Unterst¸tzung
 * Revision 1.10  1999/03/01 16:36:52  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.9  1998/11/11 16:14:05  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.8  1997/12/18 15:56:29  HJOrtmann
 * - HJO/MP: V.42bis f¸r X.25 mehr als f¸r X.75 alloziieren
 * Revision 1.7  1997/09/25 13:19:40  hjortmann
 * - HJO/MP: V.42bis Unterst¸tzung f¸r X.25; Fehler in V42bisInterface
 * Revision 1.6  1997/04/02 10:59:25  HJORTMANN
 * - HJO: V.42bis neu (Open sofort, Aushandlung)
 * Revision 1.5  1996/11/01 12:32:26  HJORTMANN
 * - HJO/MP: V.42bis Speicheroptimierung Åber Blocksize der Anwendung
 * Revision 1.4  1996/10/28 11:27:34  HJORTMANN
 * - HJO/MP: int --> unsigned
 * Revision 1.3  1996/09/27 10:44:20  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.2  1996/07/10 11:51:29  HJORTMANN
 * - HJO: V.42bis Decompress mu· kompletten Buffer erhalten
 * Revision 1.1  1996/06/21 16:06:27  HJORTMANN
 * Initial revision
 * Revision 1.2  1996/06/20 14:05:16  HJORTMANN
 * - HJO/MP: V.42bis Mechanismen erfolgreich integriert
 * Revision 1.1  1996/06/17 17:39:16  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#ifndef B2_V42_INC
#define B2_V42_INC

#include "basetype.h"
#include "e1.h"

#if defined(COMPRESSION)
/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
typedef B3DATA               V42TBis_Handle;

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
extern void B2_V42bisInit(void);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
extern void B2_V42bisResetAllRessourcen(void);
#endif /* defined(C_PASSIV) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern BOOL B2_V42bisSetParams
       ( BCHAN               ChanId,
         int                 Blocksize,
         unsigned            *Direction,
         unsigned            *ParameterP1,
         unsigned            *ParameterP2
       );
#define B2_V42bisTestParams(Blocksize, Direction, ParamP1, ParamP2) \
        B2_V42bisSetParams( UNDEF_BCHAN, Blocksize, \
                            Direction, ParamP1, ParamP2 \
                          )
/*-------------------------------------------------------------------------*\
 * Eine B2_V42bisEstablish wird mit der folgenden Funktion terminiert/
 * bzw. widerrufen.
\*-------------------------------------------------------------------------*/
extern void B2_V42bisClose
       (BCHAN                ChanId);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern BOOL B2_V42bisOpen
       ( BCHAN               ChanId,
         int                 *Direction,
         int                 *ParameterP1,
         int                 *ParameterP2,
         int                 Mode,
                             /* 0 : Initial, get Params from last SetParams */
                             /* 1 : XID received, negotiate and set params */
                             /* 2 : UA  received, check and set params */
         BOOL                B3IsX25
       );
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern V42TBis_Handle B2_V42bisTxCompression
       ( BCHAN               ChanId,
         E1_TXBUFF           *IrqTxInfo
       );
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_V42bisTxFree
       ( BCHAN               ChanId,
         V42TBis_Handle      B2_V42bisHandle
       );
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
extern void B2_V42bisTxIrqHandler
       ( BCHAN               ChanId,
         V42TBis_Handle      V42bisHandle,
         E1_TXBUFF           *IrqTxInfo
       );


/*-------------------------------------------------------------------------*\
 *
 * V42TBis_Handle V42Bis_RxIrqHandler
 *
 * Alloziiert zur Interrupt-Zeit einen Speicherbereich, kopiert die
 * Åbergebenen Daten und liefert an den IRQ-HÑndler eine IrqRxInfo zurÅck.
 *
 * nachdem alle zeichen in den Buffer kopiert wurden, wird spÑter
 * mehrmals die Funktion V42Bis_RxDecompress aufgerufen, um die Daten zu
 * dekomprimieren
 *
 * return: Handle zur Identifizierung des Buffers
\*-------------------------------------------------------------------------*/
extern V42TBis_Handle B2_V42bisRxIrqHandler
       ( BCHAN               ChanId,
         BYTE                *IncomingBuffer,
         USHORT              Count,
         BOOL                *HeaderStoredInLayer3,
         struct _E1_RX_INFO  *IrqRxInfo
       );

/*-------------------------------------------------------------------------*\
 *
 * BOOL B2_V42bisRxDecompress
 *
 * dekomprimiert die Daten und stellt dafÅr einen Speicherbereich
 * zur VerfÅgung, der nur temporÑr gÅltig ist, d.h. beim nÑchsten Aufruf
 * der Funktion B2_V42bisRxDecompress wird der Buffer gnadenlos Åberschrieben
 *
 * return: Buffer und Anzahl der jeweils dekomprimierten Zeichen im Buffer
 *         < 0: Fehler
 *
\*-------------------------------------------------------------------------*/
extern int B2_V42bisRxDecompress
       ( BCHAN               ChanId,
         V42TBis_Handle      V42Bis_Handle,
         BYTE                **pBuffer
       );

/*-------------------------------------------------------------------------*\
 *
 * BOOL B2_V42bisRxFree()
 * Freigabe des alloziierten V.42bis-Buffers
 *
\*-------------------------------------------------------------------------*/
extern void B2_V42bisRxFree (BCHAN ChanId, V42TBis_Handle V42Bis_Handle);
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void B2_V42bisClearMempool
     (BCHAN                  ChanId);

#endif /* defined(COMPRESSION) */

#endif /* ! defined(B2_V42_INC) */
