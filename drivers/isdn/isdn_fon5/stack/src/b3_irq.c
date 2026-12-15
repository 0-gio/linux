/*---------------------------------------------------------------------------*\

 * $Id: b3_irq.c 1.17 2004/06/02 07:57:28Z MPlein Exp $

 * $Log: b3_irq.c $
 * Revision 1.17  2004/06/02 07:57:28Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.16  2004/04/27 12:38:34Z  klinde
 * Änderungen für Linux-Umgebung
 * Revision 1.15  2001/08/30 16:17:11Z  Strevisany
 * - ST: Anpassung ARM/Aladin3
 * Revision 1.14  2001/05/08 15:36:54Z  mplein
 * -MP/HJO: PPPoE auf Kanal 0
 * Revision 1.13  2001/01/23 10:18:08Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.12  2000/07/10 14:22:38Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.11  2000/02/02 14:48:51Z  HJOrtmann
 * - HJO/MP: ncci im B3_Msgpool merken (wg. T1)
 * Revision 1.10  1999/10/21 11:55:14Z  HJOrtmann
 * - HJO/NP: B3-IRQ wg. transparenten Protokollen (Fax)
 * Revision 1.9  1999/09/06 13:10:45Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (für NCCI/später PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.8  1999/01/21 14:07:28  HJOrtmann
 * - HJO: PICO Übersetzung ermöglicht
 * Revision 1.7  1998/11/20 13:19:41  HJOrtmann
 * - MP: Berücksichtigung neues B3 Protokoll FritzServer
 * Revision 1.6  1998/03/02 17:15:17  HJOrtmann
 * - MP: neue T.90 Behandlung
 * Revision 1.5  1998/01/16 15:25:08  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.4  1996/09/27 10:44:21  HJORTMANN
 * - HJO/MP: Umstellen auf 32bit Queue Operationen
 * Revision 1.3  1996/09/09 15:09:02  HJORTMANN
 *  -HJO: Warninglevel auch fr DEBUG Version
 * Revision 1.2  1996/04/16 17:13:25  HJORTMANN
 * -HJO: PICO bersetzbar (weniger Code)
 * Revision 1.1  1996/03/08 16:21:32  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"

#include "messages.h"
#include "bdata.h"
#include "b3_data.h"
#include "b3_mgt.h"
#include "e1.h"
#include "b3_irq.h"
#include "b3_hdl.h"
#include "b3_queue.h"
#include "x25.h"
#include "x25_scan.h"
#include "listen.h"
#include "mem_sub.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
B3DATA B3_RxIrqHandler
       ( BCHAN               BChan,
         BYTE                *IncomingBuffer,
         USHORT              Count,
         BDATA               *BDataHandle,
         BOOL                *HeaderStoredInLayer3,
         E1_RX_INFO          *IrqRxInfo,
         NCCI                ncci
       )
{
    B3DATA      B3DataHandle;
    B3_DATA     *pB3DATA;
    B3_MSGDATA  *pB3MSGDATA;
#   if defined(X25)
    X25TSc_Paket        X25Pm_ScanPaket;
#   endif

    B3_ACCESS (BChan);

    *HeaderStoredInLayer3 = FALSE;
    IrqRxInfo->RestByteLimitRx = 0;
    IrqRxInfo->NextRxAddress = NULL;
#   if defined(X25)
    if (B3_Protokoll == CAP20_B3_X25)
    {
        return X25Ir_Rx( BChan, IncomingBuffer, Count, BDataHandle,
                         HeaderStoredInLayer3, IrqRxInfo
                       );
    }
#   endif
    /*----- ab hier nur 1 logischer Kanal pro B2-Kanal -----*/
    if (ncci == NO_NCCI)
    {
       return UNDEF_B3DATA;
    }
    B3DataHandle = B3_MgtAllocEntry(BChan, ncci);
    if (B3DataHandle == UNDEF_B3DATA)
    {
       return UNDEF_B3DATA;
    }
    B3_MSGACCESS(B3DataHandle);

    switch (B3_Protokoll)
    {
#       if defined(T90)
        case CAP20_B3_T90 :
        case CAP20_B3_T70NL :
            if (Count < 2)
            {
               B3_MgtFreeEntry(BChan, B3DataHandle);
               return UNDEF_B3DATA;
            }
            B3_MsgHeaderLen = 2;
            B3_MsgHeader[0] = *IncomingBuffer++;
            B3_MsgHeader[1] = *IncomingBuffer++;
            Count -= 2;
            break;
#       endif /* defined(T90) */
#       if defined(X25)
        case CAP20_B3_AVMFRITZSERVER :
            /* M”glicher X25-Header ? */
            if (Count >= X25CSc_MinPaketSize)
            {
                X25MSc_ScanPaket(&X25Pm_ScanPaket, IncomingBuffer, Count);
                if (X25VSc_ScanError == X25CSc_Okay)
                {
                    /* šberl„nge signalisiert, das X25 korrekt erkannt */
                    B3_MsgHeaderLen = B3_MAXHEADERLEN + 1;
                    memcpy(B3_MsgHeader, IncomingBuffer, B3_MAXHEADERLEN);
                    Count -= B3_MAXHEADERLEN;
                    IncomingBuffer += B3_MAXHEADERLEN;
                }
                break;
            }
            /* Kein Break. Weiter mit <default> */
#       endif
#       if defined (PPPoEther)
        case CAP20_B3_PPPOE:
#       endif
        default :
            B3_MsgHeaderLen = 0;
            B3_MsgHeader[0] = 0;
            break;
    }
    B3_MsgBData = BDATA_Alloc(ncci, IncomingBuffer, Count, IrqRxInfo);
    *BDataHandle = B3_MsgBData;
    if (B3_MsgBData != UNDEF_BDATA)
    {
        *HeaderStoredInLayer3 = TRUE;
    }
    else switch (B3_Protokoll) {
        /*--- alle transparenten Protokolle: ---*/
#       if defined(FAX) || defined(PCMROUTER_FAX)
        case CAP20_B3_T30:
        case CAP20_B3_T30Ext:
#       endif
#       if defined (MODEM) || defined(PCMROUTER_CLEARCHANNEL)
        case CAP20_B3_MODEM:
#       endif
#       if defined (PPPoEther)
        case CAP20_B3_PPPOE:
#       endif
        case CAP20_B3_Nul:
           B3_MgtFreeEntry (BChan, B3DataHandle);
           return UNDEF_B3DATA;
    }
    return B3DataHandle;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void B3_TxIrqHandler
     ( BCHAN                 BChan,
       B3DATA                B3Handle,
       E1_TXBUFF             *IrqTxInfo
     )
{
    B3_DATA                  *pB3DATA;
    B3_MSGDATA               *pB3MSGDATA;

    if (B3Handle == UNDEF_B3DATA)
    {
        return;
    }
    B3_ACCESS (BChan);
#   if defined(X25)
    if (B3_Protokoll == CAP20_B3_X25)
    {
        X25Ir_Tx(BChan, B3Handle, IrqTxInfo);
        return;
    }
#   endif
    B3_MSGACCESS(B3Handle);
    IrqTxInfo->pBuffer = B3_MsgHeader;
    IrqTxInfo->Bufferlen = B3_MsgHeaderLen;
    if (B3_MsgBData == UNDEF_BDATA)
    {
        IrqTxInfo[1].pBuffer = 0;
        IrqTxInfo[1].Bufferlen = 0;
    }
    else
    {
        IrqTxInfo[1].pBuffer = BDATA_GetBlockTx
                               (B3_MsgBData, &IrqTxInfo[1].Bufferlen);
    }
}
#endif /* (! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B) */

