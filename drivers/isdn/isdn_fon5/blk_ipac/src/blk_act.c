/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_act.c 1.4 2004/04/05 15:18:53Z strevisany Exp $
 *
 * $Log: blk_act.c $
 * Revision 1.4  2004/04/05 15:18:53Z  strevisany
 * Revision 1.3  2004/02/20 10:42:44Z  strevisany
 * Revision 1.2  2004/02/12 10:57:32Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.12  2003/07/24 13:26:06Z  NPansch
 * - NP: Loopback-Steuerung ergänzt
 * Revision 1.11  2003/04/22 08:59:30Z  NPansch
 * - NP: für ISAC-SX: D-Kanal-TxFIFO beim Öffnen sauber zurücksetzen
 * Revision 1.10  2002/05/29 11:03:10Z  NPansch
 * - NP: B-Kanal frame error flag beim Öffnen des Kanals initialisieren
 *       (Bugfix DATEV)
 * Revision 1.9  2000/08/04 09:14:36Z  NPansch
 * - NP: Umbau / Ergänzungen für F!C PCI II
 * Revision 1.8  2000/07/05 13:28:08Z  NPansch
 * - NP: Korrektur channel allocation: nur für B-Kanäle
 * Revision 1.7  2000/06/30 07:32:06Z  NPansch
 * - NP: channel allocation (Festverbindung) vollständig implementiert
 * Revision 1.6  2000/01/20 14:08:04Z  NPansch
 * - NP: Korrektur D-Kanal-Deaktivierung (Timer T3)
 * Revision 1.5  1999/11/25 08:14:32Z  NPansch
 * - NP: mehrfaches Öffnen im B-Kanal ermöglicht
 * Revision 1.4  1999/10/28 12:14:07Z  NPansch
 * - NP: kein E1_CloseReady im Interrupt-Kontext
 * Revision 1.3  1999/09/16 15:54:07Z  NPansch
 * - NP: Initialisierung überarbeitet
 * Revision 1.2  1999/09/10 10:58:40Z  NPansch
 * - NP: RemoteProtocol korrigiert
 * Revision 1.1  1999/08/06 13:31:51Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include "blk_isac.h"
#include "e1.h"
#include "critical.h"
#include "debug.h"
#include "echo.h"

/*---------------------------------------------------------------------------*\
 * Kanal öffnen
\*---------------------------------------------------------------------------*/
void BLK_Activate(BCHAN          BChan,
                  unsigned int   Protocol,
                  BYTE*          ChannelAlloc,
                  unsigned int   RxBlockSize,
                  unsigned int   TxBlockSize,
                  unsigned long* RemoteProtocol)
{
    unsigned int Chan;

    PARAM_NOT_USED(RxBlockSize);
    PARAM_NOT_USED(TxBlockSize);
    *RemoteProtocol = 0;           /* keine Protokolle unterstützt */

	if (ChannelAlloc == NULL) {    /* close von PH_EARLYB3_REQ */	
		Chan = BChanToChan(BChan);
        if ((Chan < CHAN_MAX) &&
        	(Block_Proto[Chan] >= BLK_PROTO_HOLDTONE)) Block_Proto[Chan] = Protocol;
		BLK_Deactivate(BChan);
        return;
    }

	Chan = SelectChan(BChan, ChannelAlloc); /* Zuordnung BChan<->Chan festlegen */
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
    
    if (Block_Active[Chan] == TRUE)    /* bereits offen? */
    {
        if (Chan == CHAN_D
#if defined(NT_MODE)
            || Chan == CHAN_DNT
#endif
           )            /* kein erneutes Öffnen im D-Kanal */
        {
            Block_EventHandler(BChan, EVENT_ALREADY_OPEN);
            return;
        }

        /* Kanal bereits offen: erst lokal schließen und anschließend   */
        /* neu öffnen                                                   */
        Block_Deactivate(Chan, FALSE);
    }

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("[%x]BLK: activate %d\n", BChan, Protocol);
#endif

    Block_Proto[Chan] = Protocol;

	Block_EC[Chan] = FALSE;

    switch(Chan)
    {
        case CHAN_B1:
        case CHAN_B2:
#if defined(NT_MODE)
        case CHAN_B1NT:
        case CHAN_B2NT:
        case CHAN_DNT:     /* DECT: Layer1 ist immer offen */
#endif
            Block_Activate(Chan);
            break;

        case CHAN_D:
            Block_ISACActivate(Chan);
            break;
    }
}

/*---------------------------------------------------------------------------*\
 * Aktivierungs-Prozedur abschließen, Kanal ist erfolgreich geöffnet
\*---------------------------------------------------------------------------*/
void Block_Activate(unsigned int Chan)
{
    Block_RxLength[Chan] = 0;
    Block_RxFlush[Chan] = FALSE;
    Block_RxError[Chan] = FALSE;
    Block_TxLength[Chan] = 0;
    Block_TxBuffer[Chan] = NULL;
    Block_TxBusy[Chan] = FALSE;
    Block_ClosePending[Chan] = FALSE;

    Block_Active[Chan] = TRUE;    /* ab hier ist Tx/Rx initialisiert */

    switch (Chan)
    {
        case CHAN_B1:
        case CHAN_B2:
#if defined(NT_MODE)
        case CHAN_B1NT:
        case CHAN_B2NT:
#endif
#ifdef ECHO_CANCEL
			Echo_RestartChannel(Chan,1,20);
#endif
#if !defined(NT_MODE)
            BHW_Activate(Chan, Block_Proto[Chan]);
#endif
			if (Block_Proto[Chan] != BLK_PROTO_HDLC)
			{
				BLK_TxStart(ChanToBChan(Chan)); /* BChan brauchen wir nicht pruefen, da gerade zugewiesen */
			}
	        break;

        case CHAN_D:
/*--- #if defined(NT_MODE) ---*/
        /*--- case CHAN_DNT: ---*/
/*--- #endif ---*/
            DHW_ResetTransmitter(Chan);
            break;

    }

    Block_EventHandler(ChanToBChan(Chan), EVENT_OPEN_SUCCESS); /* BChan brauchen wir nicht pruefen, da gerade zugewiesen */
}

/*---------------------------------------------------------------------------*\
 * Kanal schließen
\*---------------------------------------------------------------------------*/
void BLK_Deactivate(BCHAN BChan)
{
    unsigned int Chan;

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("[%x]BLK: deactivate\n", BChan);
#endif

    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN) 
    {
        Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS);    /* bereits zu !! */
        return;
    }

    if (Chan == CHAN_D)
    {
        /* D-Kanal-Abbau im ISAC anstoßen */
        Block_ISACDeactivate(Chan);
        Block_Deactivate(Chan, TRUE);
        return;
    }
#if defined(NT_MODE)
    if (Chan == CHAN_DNT)
    {
        /* DECT: Layer1 ist immer offen, aber wir tun mal so, als ob */
        /* wir schließen (kann sofort wieder geöffnet werden)        */
        Block_Deactivate(Chan, TRUE);
        return;
    }
#endif

    if (Block_Active[Chan] == FALSE)    			  /* bereits zu !! */
    {
        Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS);
        return;
    }

	if (Block_Proto[Chan] >= BLK_PROTO_HOLDTONE)      /* oder Holdtone !! */
	{
		if (E1_CloseReadyFunc != NULL)
			E1_CloseReadyFunc(BChan); 				  /* nur Close Succes nach oben */
#if !defined(NO_BLK_DEBUG)
		    CA_PRINTF("[%x]BLK: Holdtone\n", BChan);
#endif
        return;
	}

    EnterCritical();
    if (Block_TxBusy[Chan] == FALSE)
    {
        /* Wenn nichts mehr zu senden ist, sofort schließen,              */
        /* sonst erst alles senden (Deaktivierung dann im Tx-Callback).   */
        LeaveCritical();
        Block_Deactivate(Chan, TRUE);
        return;
    }
    Block_ClosePending[Chan] = TRUE;
    LeaveCritical();

    return;
}

/*---------------------------------------------------------------------------*\
 * interne Schließaktionen
\*---------------------------------------------------------------------------*/
void Block_Deactivate(unsigned int Chan, unsigned int E1Ind)
{
    Block_Active[Chan] = FALSE;
    Block_RxLength[Chan] = 0;
    Block_TxLength[Chan] = 0;
    Block_TxBuffer[Chan] = NULL;
    Block_TxBusy[Chan] = FALSE;

    if (Chan == CHAN_D
#if defined(NT_MODE)
        || Chan == CHAN_DNT
#endif
       ) 
    {
    	if (E1Ind == TRUE)
    	    Block_EventHandler(ChanToBChan(Chan), EVENT_CLOSE_SUCCESS);
    } 
    else
    {
        if (Chan == CHAN_B1 || Chan == CHAN_B2)
        {
		    BHW_Deactivate(Chan);
        }
		if (E1Ind == TRUE)
        {
			BCHAN BChan = ChanToBChan(Chan);
			if (BChan != NO_CHAN)
            {
   		 	    Block_EventHandler(BChan, EVENT_CLOSE_SUCCESS);
			}
		}
    }
    Block_ClosePending[Chan] = FALSE;
}

/*---------------------------------------------------------------------------*\
 * Meldungen an E1
\*---------------------------------------------------------------------------*/
void Block_EventHandler(BCHAN BChan, unsigned int Event)
{
	switch (Event)
    {
        case EVENT_OPEN_SUCCESS:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("[%x]BLK: activation successfully finished! \n", BChan);
#endif
            if (E1_OpenReadyFunc != NULL)
                E1_OpenReadyFunc(BChan);
            break;

        case EVENT_ALREADY_OPEN:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("[%x]BLK: already open! \n", BChan);
#endif
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_ERR_ALREADY_OPEN);
            return; /* return, da nicht auf anderem D-Kanal signalisiert werden muss */

        case EVENT_CLOSE_SUCCESS:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("[%x]BLK: deactivation successfully finished! \n", BChan);
#endif
            if ((BChanToChan(BChan) != NO_CHAN) && (Block_ClosePending[BChanToChan(BChan)] == TRUE))
            {
                /* kein Aufruf von E1_CloseReady() im Interrupt-Kontext */
				SelectChan(BChan, NULL);
                if (E1_ErrFunc != NULL)
                    E1_ErrFunc(BChan, E1_ERR_CLOSE_ILVL);
                break;
            }
			SelectChan(BChan, NULL);
            if (E1_CloseReadyFunc != NULL)
                E1_CloseReadyFunc(BChan);
            break;

        case EVENT_DATA_OVERFLOW_UNDERRUN:
            if (E1_ErrFunc != NULL)
                E1_ErrFunc(BChan, E1_ERR_DATA);
            break;

        default:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("[%x]BLK: unknown event?! \n", BChan);
#endif
            return;
    }    
	if (BChan == BCHAN_D) Block_EventHandler(BChan + 1, Event);
}

/*---------------------------------------------------------------------------*\
 * Loopback-Steuerung
\*---------------------------------------------------------------------------*/
void BLK_HardwareLoopback(unsigned int Activate)
{
    unsigned long RemoteProtocol = 0;
    BYTE          ChannelAlloc   = 0;

    /* Aktivieren */
    if (Activate == TRUE)
    {
#if !defined(NO_BLK_DEBUG)
        CA_PRINTF("BLK: loopback aktiviert \n");
#endif
        Block_WriteISACSX(ISACSX_CDA_TSDP20, 0x80);
        Block_WriteISACSX(ISACSX_CDA_TSDP21, 0x81);
        Block_WriteISACSX(ISACSX_CDA2_CR, ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_EN_I0 | ISACSX_CDA2_CR_EN_O1 | ISACSX_CDA2_CR_EN_O0);
        BLK_Activate(BCHAN_D, BLK_PROTO_HDLC, &ChannelAlloc, 0, 0, &RemoteProtocol);
        return;
    }
    
    /* Deaktivieren */
    Block_WriteISACSX(ISACSX_CDA2_CR, 0);
    BLK_Deactivate(BCHAN_D);
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: loopback deaktiviert \n");
#endif
    return;
}
