/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_rx.c 1.6 2004/04/01 09:13:25Z strevisany Exp $
 *
 * $Log: blk_rx.c $
 * Revision 1.6  2004/04/01 09:13:25Z  strevisany
 * Revision 1.5  2004/03/16 14:35:01Z  strevisany
 * Revision 1.4  2004/02/23 11:18:09Z  NPansch
 * - NP: Makro SET_DEVICE_WINDOW() entfernt
 * Revision 1.3  2004/02/20 10:42:46Z  strevisany
 * Revision 1.2  2004/02/12 10:57:34Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.5  2000/08/04 09:24:48Z  NPansch
 * - NP: Definition von assert() jetzt in basetype.h;
 *       Umbau / Ergänzungen für F!C PCI II
 * Revision 1.4  2000/04/06 08:01:21Z  NPansch
 * - NP: Einführung der Port-IO-Schnittstelle
 * Revision 1.3  1999/10/08 14:17:10Z  NPansch
 * - NP: Rahmenprüfung korrigiert
 * Revision 1.2  1999/09/16 15:54:07Z  NPansch
 * - NP: Initialisierung überarbeitet
 * Revision 1.1  1999/08/06 13:31:56Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include "blk_isac.h"
#include "clip_rx.h"
#include "debug.h"
#include "echo.h"
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void inline inline_InpByteBlock (unsigned port, unsigned char * buffer, unsigned length) {
	
	for (; length > 0; length--) {
		*buffer++ = inline_InpByte (port);
	}
} /* InpByteBlock */

/*---------------------------------------------------------------------------*\
 * empfangene Daten verarbeiten
\*---------------------------------------------------------------------------*/
void Block_DRx(unsigned int Chan, unsigned int RxCount, unsigned int EndOfFrame)
{
    unsigned char* Buffer;
    unsigned int   FifoPort;

#if !defined(NO_BLK_DEBUG) && 0
    CA_PRINTF("[%x]BLK: Rx %d bytes\n", ChanToBChan(Chan), RxCount);
#endif

    if (Block_InitStatus != INIT_OK ||
        Block_Active[Chan] == FALSE)
    {
        /* Rx-Interrupt möglich, bevor Block-Ebene aktiv (z.B. bei bit-      */
        /* transparent): Interrupt bedienen, Daten aber wegwerfen            */
        /* (ebenso, wenn BLK-Initialisierung gescheitert -> RxBuffer undef.) */
        DHW_ReleaseRFifo(Chan);                               /* RFIFO freigeben */
        return;
    }

    if (RxCount > 0)
    {
        if (RxCount > Block_BuffSize - Block_RxLength[Chan]) /* Puffer zu klein? */
        {
            RxCount = Block_BuffSize - Block_RxLength[Chan];
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("[%x]BLK: RxBuffer overflow", ChanToBChan(Chan));
#endif
            Block_RxError[Chan] = TRUE;
        }

        /* RFIFO auslesen */
        Buffer = &Block_RxBuffer[Chan][Block_RxLength[Chan]];
        FifoPort = Block_FifoBase[Chan];
        inline_InpByteBlock(FifoPort, Buffer, RxCount);   /* für FCPCI 1 oder FCPNP */
    	DHW_ReleaseRFifo(Chan);                  /* RFIFO freigeben */

        /* Rx-Status als letztes Byte im RFIFO */
        if (EndOfFrame == TRUE)
        {
            RxCount--;
        }

        Block_RxLength[Chan] += RxCount;
    }

    /* ISAC: Fehlerwerte liegen im Register RSTA                      */
    if ((Block_RxError[Chan] != FALSE) ||
    	(EndOfFrame == TRUE &&
         !DHW_FrameValid(Block_RxBuffer[Chan][Block_RxLength[Chan]])))
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("[%x]BLK: frame error", ChanToBChan(Chan));
#endif
        Block_RxError[Chan] = TRUE;
    }

    if (EndOfFrame == TRUE || Block_Proto[Chan] != BLK_PROTO_HDLC)
    {
        if (E1_RxFunc != NULL && Block_RxFlush[Chan] == FALSE)
        {
            E1_RxFunc(ChanToBChan(Chan),
                      Block_RxBuffer[Chan],
                      Block_RxLength[Chan],
                      (Block_RxError[Chan] == TRUE) ? BLK_BS_ERROR :
                      (EndOfFrame == TRUE) ? BLK_BS_END : BLK_BS_CONT);
#if defined(NT_MODE)
            if (Chan == CHAN_D)
#endif
            E1_RxFunc(BCHAN_D+1,
                      Block_RxBuffer[CHAN_D],
                      Block_RxLength[CHAN_D],
                      (Block_RxError[CHAN_D] == TRUE) ? BLK_BS_ERROR :
                      (EndOfFrame == TRUE) ? BLK_BS_END : BLK_BS_CONT);
        }
#if !defined(NO_BLK_DEBUG)
        else
        {
            CA_PRINTF("[%x]BLK: RxFlush, %d bytes dropped", ChanToBChan(Chan),
                      Block_RxLength[Chan]);
        }
#endif

        Block_RxLength[Chan] = 0;     /* Empfangspuffer neu initialisieren */
        Block_RxError[Chan] = FALSE;  /* Fehler löschen (wurde gemeldet)   */
        Block_RxFlush[Chan] = FALSE;  /* neuer HDLC-Frame: Flush beendet   */
    }
}

/*---------------------------------------------------------------------------*\
 * empfangene Daten verarbeiten
\*---------------------------------------------------------------------------*/
void Block_BRx(unsigned int Chan,
               unsigned int RxCount,
               unsigned int EndOfFrame)
{
    unsigned char* Buffer;
    unsigned int   FifoPort;

#if !defined(NO_BLK_DEBUG) && 0
    CA_PRINTF("[%x]BLK: Rx %d bytes\n", ChanToBChan(Chan), RxCount);
#endif

    if (Block_InitStatus != INIT_OK ||
        Block_Active[Chan] == FALSE)
    {
        /* Rx-Interrupt möglich, bevor Block-Ebene aktiv (z.B. bei bit-      */
        /* transparent): Interrupt bedienen, Daten aber wegwerfen            */
        /* (ebenso, wenn BLK-Initialisierung gescheitert -> RxBuffer undef.) */
        DHW_ReleaseRFifo(Chan);                               /* RFIFO freigeben */
        return;
    }

    if (RxCount > 0)
    {
        if (RxCount > Block_BuffSize - Block_RxLength[Chan]) /* Puffer zu klein? */
        {
            RxCount = Block_BuffSize - Block_RxLength[Chan];
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("[%x]BLK: RxBuffer overflow", ChanToBChan(Chan));
#endif
            Block_RxError[Chan] = TRUE;
        }

        /* RFIFO auslesen */
        Buffer = &Block_RxBuffer[Chan][Block_RxLength[Chan]];
        FifoPort = Block_FifoBase[Chan];
        inline_InpByteBlock(FifoPort, Buffer, RxCount);   /* für FCPCI 1 oder FCPNP */
    	DHW_ReleaseRFifo(Chan);                    /* RFIFO freigeben */
#ifdef ECHO_CANCEL
        if ((Block_Proto[Chan] == BLK_PROTO_TRANSP) && (Block_EC[Chan])) {
        	Echo_DataFromAnalog(Chan,Buffer,RxCount);
		}
#endif	
        /* Rx-Status als letztes Byte im RFIFO */
        if (EndOfFrame == TRUE)
        {
            RxCount--;
        }

        Block_RxLength[Chan] += RxCount;
    }

    /* ISAC: Fehlerwerte liegen im Register RSTA                      */
    if (/*--- (Block_RxError[Chan] != FALSE) || ---*/
    	(EndOfFrame == TRUE &&
         !DHW_FrameValid(Block_RxBuffer[Chan][Block_RxLength[Chan]])))
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("[%x]BLK: frame error", ChanToBChan(Chan));
#endif
        Block_RxError[Chan] = TRUE;
    }

    if (EndOfFrame == TRUE || Block_Proto[Chan] != BLK_PROTO_HDLC)
    {
        if (Block_RxFlush[Chan] == FALSE)
        {
            BCHAN BChan = ChanToBChan(Chan);
			if (BChan != NO_CHAN) {
    			/* SIP_LOOP */
            	if (Block_SIPLoopBChan[Chan] != NO_CHAN) {
        			unsigned int SIP_ANDCount = 0;
        			while (SIP_ANDCount < Block_RxLength[Chan]) {
						if (Block_SIPLoopTxLength[Chan] == 0) {
							if (E1_TxFunc != NULL)
								E1_TxFunc(Block_SIPLoopBChan[Chan], &Block_SIPLoopTxBuffer[Chan], &Block_SIPLoopTxLength[Chan]);
							if (Block_SIPLoopTxLength[Chan] == 0) break;
						}
						Block_RxBuffer[Chan][SIP_ANDCount] &= Block_SIPLoopTxBuffer[Chan][0];
						SIP_ANDCount++;
						Block_SIPLoopTxBuffer[Chan]++;
						Block_SIPLoopTxLength[Chan]--;
					}
				}

				if (Block_Proto[Chan] == BLK_PROTO_CLIP_DETECT) {
					char *Number;
					Number = Block_RxCLIP(Chan, Block_RxBuffer[Chan], Block_RxLength[Chan]);
					if (Number != NULL) {
						extern unsigned POTS_IncomingCLID(BCHAN BChan, char *Rufnummer);
						if (POTS_IncomingCLID(BChan, Number) != 0) {
            	    		Block_Deactivate(Chan, TRUE);
						}
					}
				} else if (Block_Proto[Chan] < BLK_PROTO_HOLDTONE) {
					if (IC_RxFunc != NULL)
						IC_RxFunc(BChan, Block_RxBuffer[Chan], Block_RxLength[Chan]);
					if (E1_RxFunc != NULL)
						E1_RxFunc(BChan,
								  Block_RxBuffer[Chan],
								  Block_RxLength[Chan],
								  (Block_RxError[Chan] == TRUE) ? BLK_BS_ERROR :
								  (EndOfFrame == TRUE) ? BLK_BS_END : BLK_BS_CONT);
				}
			}
        }
#if !defined(NO_BLK_DEBUG)
        else
        {
            CA_PRINTF("[%x]BLK: RxFlush, %d bytes dropped", ChanToBChan(Chan),
                      Block_RxLength[Chan]);
        }
#endif

        Block_RxLength[Chan] = 0;     /* Empfangspuffer neu initialisieren */
        Block_RxError[Chan] = FALSE;  /* Fehler löschen (wurde gemeldet)   */
        Block_RxFlush[Chan] = FALSE;  /* neuer HDLC-Frame: Flush beendet   */
    }
}

#if defined(NT_MODE)
/*---------------------------------------------------------------------------*\
 * Emfangsdaten vom DNT-Kanal weiterleiten
\*---------------------------------------------------------------------------*/
void BLK_NTRx(unsigned char* Buffer, unsigned int Length)
{
    if (E1_RxFunc != NULL)
    {
        E1_RxFunc(BCHAN_DNT, Buffer, Length, BLK_BS_END);
    }
}
#endif


