/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * include
\*-------------------------------------------------------------------------------------------------------------------*/
#include <linux/ubik2_ul.h>
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"
#include "debug.h"
static unsigned char Block_RxSlot[CHAN_MAX];
static unsigned char Block_TxSlot[CHAN_MAX];

/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal öffnen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Activate(BCHAN          BChan,
                  unsigned int   Protocol,
                  BYTE*          ChannelAlloc,
                  unsigned int   TxBlockSize,
                  unsigned int   RxBlockSize,
                  unsigned long* RemoteProtocol)
{
    unsigned int  Chan;
    /*--- struct _chan_message_voip Message; ---*/
    unsigned char RxSlot = 0;
    unsigned char TxSlot = 0;

    PARAM_NOT_USED(TxBlockSize);
    PARAM_NOT_USED(RxBlockSize);
    *RemoteProtocol = 0;           /* keine Protokolle unterstützt */

    /*--- if(Protocol == BLK_PROTO_TRANSP) { ---*/
        /*--- Protocol = BLK_PROTO_TRANSP_LINEAR; ---*/
    /*--- } ---*/

	if (Protocol == BLK_PROTO_CLIP_DETECT) return; /* macht schon der Ubik2, aufruf von Close nicht noetig */

	if (ChannelAlloc == NULL) {    /* close von PH_EARLYB3_REQ */	
		Chan = BChanToChan(BChan);
        if ((Chan < CHAN_MAX) &&
        	(Block_Proto[Chan] >= BLK_PROTO_HOLDTONE)) Block_Proto[Chan] = Protocol;
		BLK_Deactivate(BChan);
        return;
    }

    Chan = SelectChan(BChan, ChannelAlloc, &RxSlot, &TxSlot);    /* Zuordnung BChan<->Chan festlegen */
    if (Chan == NO_CHAN) 
    {
		BLK_Deactivate(BChan);
        return;
	}
    if (Chan == CHAN_MAX) 
    {
		/* SIP_LOOP */
		Block_SIPLoop_Proto[BChan] = Protocol;
    	Block_EventHandler(BChan, EVENT_OPEN_SUCCESS);
        return;
    }
    
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: activate\n", BChan));

    if (Block_Active[Chan] == TRUE)    /* bereits offen? */
    {
       
        if ((Block_Proto[Chan] != BLK_PROTO_HDLC) && (Protocol != BLK_PROTO_HDLC)) {
            Block_Proto[Chan] = Protocol;
			if (Block_ClosePending[Chan] != FALSE) {
				Block_ClosePending[Chan] = 2; /* sorgt fuer Reopen, falls Close nocht nicht durch ist */
    			Block_RxSlot[Chan] = RxSlot;
    			Block_TxSlot[Chan] = TxSlot;
			}
            Block_TxLength[Chan] = 0;
            Block_EventHandler(BChan, EVENT_OPEN_SUCCESS);
            return; /* Ubik2 hat Bittransparent schon offen */
        }
        /* Kanal bereits offen: erst lokal schließen und anschließend neu öffnen */
        Block_Deactivate(Chan, FALSE);
    }

    Block_Proto[Chan] = Protocol;

    Block_Activate(Chan);    /* Aufbau lokal bestätigen, es gibt keine Message von unten */
    BLK_TO_ISDN_Open(Chan, RxSlot, TxSlot,  (Protocol != BLK_PROTO_HDLC));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Aktivierungs-Prozedur abschließen, Kanal ist erfolgreich geöffnet
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Activate(unsigned int Chan)
{
    BCHAN          BChan;
    Block_ClosePending[Chan] = FALSE;
    Block_RxLength[Chan] = 0;
    Block_RxFlush[Chan] = FALSE;
    Block_RxError[Chan] = FALSE;
    Block_TxLength[Chan] = 0;
    Block_TxBusy[Chan] = FALSE;


    BChan = ChanToBChan(Chan);
    if (BChan == NO_CHAN) {
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR, ("Error: Block_Activate illegal Chan %d=============> send close down\n", Chan));
        return;
    }
    Block_Active[Chan] = TRUE;    /* ab hier ist Tx/Rx initialisiert */

    switch (Chan)
    {
        case CHAN_B1:
        case CHAN_B2:
			if (Block_Proto[Chan] != BLK_PROTO_HDLC)
			{
				BLK_TxStart(BChan);
			}
            break;
    }

    Block_EventHandler(BChan, EVENT_OPEN_SUCCESS); /* BChan brauchen wir nicht pruefen, da gerade zugewiesen */
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal schließen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deactivate(BCHAN BChan)
{
    unsigned int              Chan;
    /*--- struct _chan_message_voip Message; ---*/

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: deactivate\n", BChan));


    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN) 
    {
        Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        return;
    }

	if (Block_Proto[Chan] >= BLK_PROTO_HOLDTONE)      /* oder Holdtone !! */
	{
		if (E1_CloseReadyFunc != NULL)
			E1_CloseReadyFunc(BChan); 				  /* nur Close Succes nach oben */
		D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,("[%x]BLK: Holdtone\n", BChan));
        return;
	}
    /* Wenn nichts mehr zu senden ist, sofort schließen,              */
    /* sonst erst alles senden (Deaktivierung dann im Tx-Callback).   */
    Block_ClosePending[Chan] = TRUE;
    BLK_TO_ISDN_Close(Chan);
    Block_Deactivate(Chan, TRUE);    /* Abbau lokal bestätigen, es gibt keine Message von unten */
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * interne Schließaktionen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Deactivate(unsigned int Chan, unsigned int E1Ind)
{
    Block_Active[Chan] = FALSE;
    Block_RxLength[Chan] = 0;
    Block_TxBusy[Chan] = FALSE;

    if (Block_ClosePending[Chan] == 2) {
        /*--- struct _chan_message_voip Message; ---*/
		if (E1Ind == TRUE) {
        	BCHAN BChan = ChanToBChan(Chan);
        	if (BChan != NO_CHAN)
        	{
        	    /*--- nicht Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS); aufrufen, würde Chan freigeben!!! ---*/
				if (E1_CloseReadyFunc != NULL)
					E1_CloseReadyFunc(BChan);
        	}
		}
        BLK_TO_ISDN_Close(Chan);
	} else if (E1Ind == TRUE)
    {
        BCHAN BChan = ChanToBChan(Chan);
        if (BChan != NO_CHAN)
        {
            Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS);
        }
    }
    Block_ClosePending[Chan] = FALSE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Meldungen an E1
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_EventHandler(BCHAN BChan, unsigned int Event)
{
	switch (Event)
    {
        case EVENT_OPEN_SUCCESS:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                         ("[%x]BLK: activation successfully finished! \n", BChan));
            if (E1_OpenReadyFunc != NULL)
                E1_OpenReadyFunc(BChan);
            break;

        case EVENT_ALREADY_OPEN:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                         ("[%x]BLK: already open! \n", BChan));
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_ERR_ALREADY_OPEN);
            return; /* return, da nicht auf anderem D-Kanal signalisiert werden muss */

        case EVENT_CLOSE_SUCCESS:
        {
            unsigned char DummySlot;
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                         ("[%x]BLK: deactivation successfully finished! \n", BChan));
			SelectChan(BChan, NULL, &DummySlot, &DummySlot);
            if (E1_CloseReadyFunc != NULL)
                E1_CloseReadyFunc(BChan);
            break;
        }

        case EVENT_DATA_OVERFLOW_UNDERRUN:
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_ERR_DATA);
            break;

        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR,
                         ("[%x]BLK: unknown event?! \n", BChan));
            return;
    }    
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Loopback-Steuerung
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_HardwareLoopback(unsigned int Activate)
{
    PARAM_NOT_USED(Activate);

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO,
                 ("BLK: BLK_HardwareLoopback() not supported!\n"));
}
