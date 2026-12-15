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
#include "blk_priv.h"
#include "blk.h"
#include "e1.h"
#include "critical.h"
#include <linux/ubik2_ul.h>
#include "ubik2_lmp.h"
#include "debug.h"
static unsigned char Block_RxSlot[CHAN_MAX];
static unsigned char Block_TxSlot[CHAN_MAX];
/*--- #undef D_PRINTF_BLK ---*/
/*--- #define D_PRINTF_BLK(a,b,c) printk c ---*/
/*-------------------------------------------------------------------------------------------------------------------*\
 * Prüfen, ob alle B-Kanäle deaktiviert sind
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned int NoBChanActive(void)
{
    unsigned int ChanCnt;

    for (ChanCnt = CHAN_B1; ChanCnt <= CHAN_B3; ChanCnt++)
    {
        if (Block_Active[ChanCnt] == TRUE)
        {
            return FALSE;
        }
    }
    return TRUE;
}

#if !defined(NDEBUG)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
static char *Name_BlkProto(unsigned int Block_Proto) {

    switch(Block_Proto) {
        case BLK_PROTO_HDLC:                 	 return "HDLC";
        case BLK_PROTO_TRANSP_LINEAR:        	 return "TRANSP_LINEAR";
        case BLK_PROTO_TRANSP_LINEAR16KHZ:   	 return "TRANSP_LINEAR16KHZ";
        case BLK_PROTO_TRANSP:               	 return "TRANSP";
        case BLK_PROTO_DIALTONE:             	 return "DIALTONE";
		case BLK_PROTO_SPECDIALTONE:			 return "SPECDIALTONE";
        case BLK_PROTO_ALERT_TONE:           	 return "ALERT_TONE";
        case BLK_PROTO_BUSY_TONE:            	 return "BUSY_TONE";
        case BLK_PROTO_FALLBACK_BUSY_TONE:   	 return "FALLBACK_BUSY_TONE";
        case BLK_PROTO_CLIP_DETECT:			     return "CLIP_DETECT";
        case BLK_PROTO_HOLDTONE:             	 return "HOLDTONE";
        case BLK_PROTO_HOLD_ALERT_TONE:      	 return "HOLD_ALERT_TONE";
    }                                        
    return "?BLKPROTO?";
}
#endif/*--- #if !defined(NDEBUG) ---*/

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
    unsigned char Message[sizeof(struct _ar7ubik2_link_message_toubik2) + 2 + 3];
    unsigned char RxSlot = 0;
    unsigned char TxSlot = 0;

    PARAM_NOT_USED(RxBlockSize);
    PARAM_NOT_USED(TxBlockSize);
    *RemoteProtocol = 0;           /* keine Protokolle unterstützt */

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
    	Block_EventHandler(BChan, EVENT_OPEN_SUCCESS);
        return;
    }
    
    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: activate (Proto: %s(%d); Rx: %02x; Tx: %02x)\n", BChan, Name_BlkProto(Protocol), Protocol, RxSlot, TxSlot));

    if (Block_Active[Chan] == TRUE)    /* bereits offen? */
    {
        if (Chan == CHAN_D || Chan == CHAN_DNT)    /* kein erneutes Öffnen im D-Kanal */
        {
            Block_EventHandler(BChan, EVENT_ALREADY_OPEN);
            return;
        }
        
        if ((Block_Proto[Chan] != BLK_PROTO_HDLC) && (Protocol != BLK_PROTO_HDLC)) {
            Block_Proto[Chan] = Protocol;
			if (Block_ClosePending[Chan] != FALSE) {
				Block_ClosePending[Chan] = 2; /* sorgt fuer Reopen, falls Close nocht nicht durch ist */
    			Block_RxSlot[Chan] = RxSlot;
    			Block_TxSlot[Chan] = TxSlot;
			}
            Block_TxLength[Chan] = 0;
            Block_EventHandler(BChan, EVENT_OPEN_SUCCESS);
    		D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: activate deferred\n", BChan));
            return; /* Ubik2 hat Bittransparent schon offen */
        }
        /* Kanal bereits offen: erst lokal schließen und anschließend neu öffnen */
        Block_Deactivate(Chan, FALSE);
    }

    Block_Proto[Chan] = Protocol;

    /* Powerdown sperren, falls bisher alle B-Kanäle deaktivert waren */
    if ((Chan == CHAN_B1 || Chan == CHAN_B2 || Chan == CHAN_B3) && NoBChanActive())
    {
        ubik2_ul_powerdown(logic_chan_ubik2_through_data, 0);
    }

    assert(ChanToLChan(Chan) != NO_CHAN);
    ((struct _ar7ubik2_link_message_toubik2*)Message)->Channel = ChanToLChan(Chan);
    ((struct _ar7ubik2_link_message_toubik2*)Message)->Command = link_command_open;
    ((struct _ar7ubik2_link_message_toubik2*)Message)->Param = link_param_extended;
    Message[3] = 3;    /* len low byte */
    Message[4] = 0;    /* len high byte */
    Message[5] = (Block_Proto[Chan] == BLK_PROTO_HDLC) ? link_param_proto_hdlc : link_param_proto_transp;
    Message[6] = RxSlot;
    Message[7] = TxSlot;
    Block_SendMessage((unsigned char*)&Message, sizeof(Message));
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
        struct _ar7ubik2_link_message_toubik2 Message;
        D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_ERROR, ("Error: Block_Activate illegal Chan %d=============> send close down\n", Chan));
        Message.Channel = ChanToLChan(Chan);
        Message.Command = link_command_close;
        Message.Param = link_param_none;
        Block_SendMessage((unsigned char*)&Message, sizeof(Message));
        return;
    }

    /* Powerdown sperren, falls bisher alle B-Kanäle deaktivert waren */
    if ((Chan == CHAN_B1 || Chan == CHAN_B2 || Chan == CHAN_B3) && NoBChanActive())
    {
        ubik2_ul_powerdown(logic_chan_ubik2_through_data, 0);
    }
    Block_Active[Chan] = TRUE;    /* ab hier ist Tx/Rx initialisiert */

    switch (Chan)
    {
        case CHAN_B1:
        case CHAN_B2:
        case CHAN_B3:
			if (Block_Proto[Chan] != BLK_PROTO_HDLC)
			{
				BLK_TxStart(BChan);
			}
            break;

        case CHAN_D:
            break;
    }

    Block_EventHandler(BChan, EVENT_OPEN_SUCCESS); /* BChan brauchen wir nicht pruefen, da gerade zugewiesen */
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Kanal schließen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Deactivate(BCHAN BChan)
{
    unsigned int                          Chan;
    struct _ar7ubik2_link_message_toubik2 Message;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: deactivate\n", BChan));

    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN) 
    {
        Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        return;
    }

    if (Chan == CHAN_D || Chan == CHAN_DNT)
    {
        /* D-Kanal-Abbau im ISAC anstoßen */
        Message.Channel = ChanToLChan(Chan);
        Message.Command = link_command_close;
        Message.Param = link_param_none;
        Block_SendMessage((unsigned char*)&Message, sizeof(Message));
        Block_Deactivate(Chan, TRUE);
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
    Message.Channel = ChanToLChan(Chan);
    Message.Command = link_command_close;
    Message.Param = link_param_none;
    Block_SendMessage((unsigned char*)&Message, sizeof(Message));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * interne Schließaktionen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Deactivate(unsigned int Chan, unsigned int E1Ind)
{
    Block_Active[Chan] = FALSE;
    Block_RxLength[Chan] = 0;
    Block_TxBusy[Chan] = FALSE;

    /* Powerdown zulassen, falls alle B-Kanäle deaktivert sind */
    if (NoBChanActive())
    {
        ubik2_ul_powerdown(logic_chan_ubik2_through_data, 1);
    }

    if (Block_ClosePending[Chan] == 2) {
    	unsigned char Message[sizeof(struct _ar7ubik2_link_message_toubik2) + 2 + 3];
		if ((E1Ind == TRUE) && (Block_Proto[Chan] > BLK_PROTO_TRANSP)) {
        	BCHAN BChan = ChanToBChan(Chan);
        	if (BChan != NO_CHAN)
        	{
        	    /*--- nicht Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS); aufrufen, würde Chan freigeben!!! ---*/
				if (E1_CloseReadyFunc != NULL)
					E1_CloseReadyFunc(BChan);
        	}
		}

    	D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_INFO, ("[%x]BLK: delayed activate (Proto: %d; Rx: %02x; Tx: %02x)\n",
    														  ChanToBChan(Chan), Block_Proto[Chan], Block_RxSlot[Chan], Block_TxSlot[Chan]));
    	assert(ChanToLChan(Chan) != NO_CHAN);
    	((struct _ar7ubik2_link_message_toubik2*)Message)->Channel = ChanToLChan(Chan);
    	((struct _ar7ubik2_link_message_toubik2*)Message)->Command = link_command_open;
    	((struct _ar7ubik2_link_message_toubik2*)Message)->Param = link_param_extended;
    	Message[3] = 3;    /* len low byte */
    	Message[4] = 0;    /* len high byte */
    	Message[5] = (Block_Proto[Chan] == BLK_PROTO_HDLC) ? link_param_proto_hdlc : link_param_proto_transp;
    	Message[6] = Block_RxSlot[Chan];
    	Message[7] = Block_TxSlot[Chan];
    	Block_SendMessage((unsigned char*)&Message, sizeof(Message));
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
            BLK_TxStart(BChan); /*--- retrigger, falls tx underrun (ul) durch Proto-Switch (ohne (Re-)Open ---*/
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
    if (BChan == BCHAN_D)
        Block_EventHandler(BChan + 1, Event);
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
