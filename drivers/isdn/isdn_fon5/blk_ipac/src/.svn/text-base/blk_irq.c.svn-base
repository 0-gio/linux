/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_irq.c 1.6 2004/04/01 09:13:24Z strevisany Exp $
 *
 * $Log: blk_irq.c $
 * Revision 1.6  2004/04/01 09:13:24Z  strevisany
 * Revision 1.5  2004/02/23 11:18:07Z  NPansch
 * - NP: Makro SET_DEVICE_WINDOW() entfernt
 * Revision 1.4  2004/02/20 10:42:45Z  strevisany
 * Revision 1.3  2004/02/12 10:57:33Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.5  2000/08/04 09:19:25Z  NPansch
 * - NP: Umbau / Ergänzungen für F!C PCI II
 * Revision 1.4  2000/04/06 08:01:19Z  NPansch
 * - NP: Einführung der Port-IO-Schnittstelle
 * Revision 1.3  1999/11/17 11:02:09Z  NPansch
 * - NP: EndOfFrame und FrameValid nur bei HDLC auswerten
 * Revision 1.2  1999/11/08 10:15:05Z  NPansch
 * - NP: "invalid frame" nach RDO nur im HDLC-Betrieb
 * Revision 1.1  1999/08/06 13:31:52Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include <linux/string.h>

#include "blk_priv.h"
#include "blk.h"
#include "blk_isac.h"
#include "echo.h"
#include "debug.h"

/*---------------------------------------------------------------------------*\
 * ISAC-Interrupt behandeln
\*---------------------------------------------------------------------------*/
static void DIrqHandler(unsigned int Chan)
{
    unsigned char IRStatus = DHW_IRStatus(Chan);

    /*--- extended IRs (Fehler) ---------------------------------------------*/
    if (IRStatus & IRQ_STATUS_XMR)          /* transmit message repeat */
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("<XMR>");
#endif
        DHW_ResetTransmitter(Chan);               /* Sender initial. */
        IRStatus &= ~IRQ_STATUS_XPR;
    }
    if (IRStatus & IRQ_STATUS_XDU)          /* transmit data underrun */
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("<XDU>");
#endif
        DHW_ResetTransmitter(Chan);               /* Sender initial. */
        IRStatus &= ~IRQ_STATUS_XPR;
    }
    if (IRStatus & IRQ_STATUS_RFO)          /* receive frame overflow */
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("<RFO>");
#endif
        DHW_ResetReceiver(Chan);                  /* Empfänger initalisieren */
        IRStatus &= ~(IRQ_STATUS_RPF | IRQ_STATUS_RME);
        Block_RxError[Chan] = TRUE;
        Block_DRx(Chan, 0, TRUE);
    }

    /*--- L1-Indication (C/I-Kanal) -----------------------------------------*/
    if (IRStatus & IRQ_STATUS_CIC)
    {
        Block_ISACState(DHW_GetCIIndication());
    }

    /*--- reguläre Rx/Tx-IRs ------------------------------------------------*/
    if (IRStatus & IRQ_STATUS_RME)    /* receive message end */
    {
        Block_DRx(Chan, DHW_RxCount(Chan), TRUE);
    }
    else
    {
        if (IRStatus & IRQ_STATUS_RPF)    /* receive pool full */
        {
            Block_DRx(Chan, Block_FifoSize[Chan], FALSE);
        }
    }
    if (IRStatus & IRQ_STATUS_XPR)    /* transmit pool ready */
    {
        if (Block_TxBusy[Chan] == TRUE)
        {
            Block_DTx(Chan);
        }
    }

    /*--- Timer (nur FCPCI II) ----------------------------------------------*/
    if (IRStatus & IRQ_STATUS_TIM)
    {
        E1_TimeBase++;
    }
}

/*---------------------------------------------------------------------------*\
 * Manhattan-Interrupts behandeln
\*---------------------------------------------------------------------------*/
static void BIrqHandler(unsigned int Chan)
{
    unsigned char IRStatus = DHW_IRStatus(Chan);

    /*--- extended IRs (Fehler) ---------------------------------------------*/
    if (IRStatus & IRQ_STATUS_XDU)          /* transmit data underrun */
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("<XDU%d>",Chan);
#endif
        if (Block_Proto[Chan] == BLK_PROTO_HDLC) {
			Block_TxLength[Chan] = 0;
        	DHW_ResetTransmitter(Chan);               /* Sender initial. */
        	IRStatus &= ~IRQ_STATUS_XPR;
		}
#ifdef ECHO_CANCEL
		else if (Block_Proto[Chan] == BLK_PROTO_TRANSP) {
			Echo_RestartChannel(Chan,2,20);
		}
#endif
    }
    if (IRStatus & IRQ_STATUS_RFO)          /* receive frame overflow */
    {
		if (Block_RxError[Chan] == FALSE) {
#if !defined(NO_BLK_DEBUG)
        	CA_PRINTF("<RFO%d>",Chan);
#endif
        	Block_RxError[Chan] = TRUE;
		}
        if (Block_Proto[Chan] == BLK_PROTO_HDLC) {
        	DHW_ResetReceiver(Chan);                  /* Empfänger initalisieren */
        	Block_BRx(Chan, 0, TRUE);
			IRStatus &= ~(IRQ_STATUS_RPF | IRQ_STATUS_RME);
      	} else {
#ifdef ECHO_CANCEL
			if (Block_Proto[Chan] == BLK_PROTO_TRANSP) {
				Echo_RestartChannel(Chan,2,20);
			}
#endif
            Block_BRx(Chan, Block_FifoSize[Chan], FALSE); /* 2* auslesen, da RFO */
      	}
    }

    /*--- reguläre Rx/Tx-IRs ------------------------------------------------*/
    if (IRStatus & IRQ_STATUS_RME)    /* receive message end */
    {
        Block_BRx(Chan, DHW_RxCount(Chan), TRUE);
    }
    else
    {
        if (IRStatus & IRQ_STATUS_RPF)    /* receive pool full */
        {
            Block_BRx(Chan, Block_FifoSize[Chan], FALSE);
        }
    }
    if (IRStatus & IRQ_STATUS_XPR)    /* transmit pool ready */
    {
        if (Block_TxBusy[Chan] == TRUE)
        {
            Block_BTx(Chan);
        }
    }

    if (IRStatus & (IRQ_STATUS_XDU | IRQ_STATUS_RFO)) {
		BCHAN BChan = ChanToBChan(Chan);
 		if (BChan != NO_CHAN) {
        	Block_EventHandler(BChan, EVENT_DATA_OVERFLOW_UNDERRUN);
		}
    }
}

/*---------------------------------------------------------------------------*\
 * Callback für Interrupts
 * RÜCKGABE - RETURN: Anzahl der behandelten Interrupts
\*---------------------------------------------------------------------------*/
unsigned int _cdecl CM_HandleEvents(void)
{
    unsigned int Status;
    unsigned int EventCount = 0;

    while ((Status = Block_ReadISACSX(ISACSX_ISTA)) != 0)
    {
        if (Status & ISACSX_ISTA_ICA) {
            BIrqHandler(CHAN_B1);
            EventCount++;
        }
        if (Status & ISACSX_ISTA_ICB) {
            BIrqHandler(CHAN_B2);
            EventCount++;
        }
        if (Status & (ISACSX_ISTA_CIC | ISACSX_ISTA_AUX | ISACSX_ISTA_TRAN | ISACSX_ISTA_ICD)) {
            DIrqHandler(CHAN_D);
            EventCount++;
        }
    }
    return EventCount;
}

