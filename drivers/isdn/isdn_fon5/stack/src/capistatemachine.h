/*---------------------------------------------------------------------------*\
 *
 * $Id: capistatemachine.h 1.1 2004/09/14 10:05:12Z NPansch Exp $
 *
 * $Log: capistatemachine.h $
 * Revision 1.1  2004/09/14 10:05:12Z  NPansch
 * Initial revision
 * 
\*---------------------------------------------------------------------------*/
#ifndef _capistatemachine_h_
#define _capistatemachine_h_
/*---------------------------------------------------------------------------*/

#include "a_msgapi.h"
#include "a_msgmgr.h"

/*---------------------------------------------------------------------------*\
 * Initialisierung bei Treiberstart
\*---------------------------------------------------------------------------*/
void CACA_Init(void);

/*---------------------------------------------------------------------------*\
 * Deinitialisierung bei Entladen des Treibers
\*---------------------------------------------------------------------------*/
void CACA_Exit(void);

/*---------------------------------------------------------------------------*\
 * Neues AMA-Interface vorhanden
 *   (hier sollte ein Register an dem neuen Interface erfolgen)
\*---------------------------------------------------------------------------*/
unsigned int CACA_AddDevice(AMA_HANDLE AMA_Interface);

/*---------------------------------------------------------------------------*\
 * AMA-Interface nach diesem Aufruf nicht mehr zur Verfügung
 *   (falls registriert, sollte hier das Release erfolgen)
\*---------------------------------------------------------------------------*/
void CACA_RemoveDevice(AMA_HANDLE AMA_Interface);

/*---------------------------------------------------------------------------*\
 * Poll-Trigger, aufgerufen durch den Scheduler
 *   Rückgabe: != 0: Handler ist "busy", muss regelmäßig gepollt werden
\*---------------------------------------------------------------------------*/
unsigned int CACA_Handler(void);

/*---------------------------------------------------------------------------*\
 * Activate
 *  Baut eine Verbindung vollstanding auf, muß mit Callback
 *  BLK_Activate_Complete() abgeschlossen werden.
\*---------------------------------------------------------------------------*/
void CACA_Activate(BCHAN          BChan,
                   unsigned int   Protocol,
                   unsigned char* ChannelMask);

/*---------------------------------------------------------------------------*\
 * Deactivate
 *   Baut eine Verbindung vollständig ab, muß mit Callback
 *   BLK_Deactivate_Complete() abgeschlossen werden.
\*---------------------------------------------------------------------------*/
void CACA_Deactivate(BCHAN BChan);

/*---------------------------------------------------------------------------*\
 * TxTrigger
 *   Anstoßen des Tx-Callbacks
\*---------------------------------------------------------------------------*/
void CACA_TxTrigger(BCHAN BChan);

/*--------------------------------------------------------------------------*/
#endif	/* _capistatemachine_h_ */
