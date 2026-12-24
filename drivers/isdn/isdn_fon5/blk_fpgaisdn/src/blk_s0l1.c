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
#include <linux/string.h>
#include "blk_priv.h"
#include "blk.h"
#include "blk_s0l1.h"
#include "lower.h"
#include "debug.h"
#include "critical.h"
#include "trace.h"

#define TIMEOUT_TE_DEACT_PEND (unsigned int)((700l * MSEC_PER_SEC) / 1000) 
#define TIMEOUT_NT_ACT_PEND   (unsigned int)((500l * MSEC_PER_SEC) / 1000) 
#define TIMEOUT_NT_DEACT_PEND (unsigned int)((30000l * MSEC_PER_SEC) / 1000) 
#define TIMEOUT_NT_G4         (unsigned int)((2000l * MSEC_PER_SEC) / 1000) 

#define S0TIMER_TE_DEACT 0
#define S0TIMER_NT_ACT   1
#define S0TIMER_NT_DEACT 2
#define S0TIMER_MAX      3

unsigned int TEL1State;
unsigned int TEDelayDeact;
unsigned int NTL1State;
unsigned int NTDelayAct;
struct _S0Timer {
    unsigned int Active;
    unsigned int Timeout;
    unsigned int Overflow;
} S0Timer[S0TIMER_MAX];
unsigned int CurrentMSec;

/*-------------------------------------------------------------------------------------------------------------------*\
 * Timer starten
\*-------------------------------------------------------------------------------------------------------------------*/
void StartS0Timer(struct _S0Timer* Timer, unsigned int Duration)
{
    Timer->Timeout = CurrentMSec + Duration;
    Timer->Overflow = (Timer->Timeout < CurrentMSec) ? TRUE : FALSE;
    Timer->Active = TRUE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Timer stoppen
\*-------------------------------------------------------------------------------------------------------------------*/
void StopS0Timer(struct _S0Timer* Timer)
{
    Timer->Active = FALSE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * TE get CI-Status
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned char Block_S0TECIIndication(void)
{
    return (unsigned char)((fpga_read(S0REG_TE_COMMAND_STATUS) >> S0_L1_STATE_POS) & 0x0000000F);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * NT get CI-Status
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned char Block_S0NTCIIndication(void)
{
    return (unsigned char)((fpga_read(S0REG_NT_COMMAND_STATUS) >> S0_L1_STATE_POS) & 0x0000000F);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialization
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0Init(void)
{
    unsigned int Cnt;

    fpga_write(S0REG_NT_TRANSMIT_CTRL, (S0_FSC | S0_NT_MODE), (S0_FSC | S0_NT_MODE)); /*--- externe 8kHz-FSC !!! ---*/  

    /* S0 initialisieren, Register-Werte lesen */
    TEL1State = L1STATE_UNKNOWN;
    TEDelayDeact = TRUE;
    NTL1State = Block_S0NTCIIndication();  /* State sofort ermitteln (Poll kommt zu spät für initialen TEI-Remove) */
    NTDelayAct = FALSE;
    CurrentMSec = CA_MSEC(  );
    for (Cnt = 0; Cnt < S0TIMER_MAX; Cnt++)
    {
        S0Timer[Cnt].Active = FALSE;
    }
    D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: S0 init done\n"));
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * TE/NT aktivieren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0Activate(struct _blockchan_inst *pchan_inst)
{
    if (pchan_inst->BChan == BCHAN_D)
    {
        TEDelayDeact = TRUE;
        EnterCritical();
        if (TEL1State == L1STATE_F7)
        {
            /* Layer 1 aktiv, Aktivierung kann sofort abgeschlossen werden */
            LeaveCritical();
            Block_Activate(pchan_inst);
            return;
        }
        /* Layer 1 aktivieren */
        fpga_write(S0REG_TE_COMMAND_STATUS, S0_L1_ACT_REQ, S0_L1_ACT_REQ);
        LeaveCritical();
        TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:AR_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:AR_REQ"));
        return;
    }
    if (pchan_inst->BChan == BCHAN_DNT)
    {
        NTDelayAct = TRUE;
        EnterCritical();
        switch (NTL1State)
        {
            case L1STATE_G1:
                /* Layer 1 aktivieren */
                fpga_write(S0REG_NT_COMMAND_STATUS, S0_L1_ACT_REQ, S0_L1_ACT_REQ);
                LeaveCritical();
                TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:AR_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:AR_REQ"));
                return;
            case L1STATE_G2:
                LeaveCritical();
                return;
            case L1STATE_G3:
                /* Layer 1 aktiv, Aktivierung kann sofort abgeschlossen werden */
                LeaveCritical();
                Block_Activate(pchan_inst);
                return;
            case L1STATE_G4:
                fpga_write(S0REG_NT_COMMAND_STATUS, S0_L1_TIMEOUT_REQ, S0_L1_TIMEOUT_REQ);
                LeaveCritical();
                TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:DC_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:DC_REQ"));
                if (Block_DECTExists == FALSE)
                {
                    Block_Deactivate(pchan_inst, TRUE, FALSE);
                }
                return;
            default:
                LeaveCritical();
                D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: activate, unkown NT-State: no NT-hardware existing\n"));
                TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:NO_NT"), TRACE_SPEC_D2_MSGSIZE("SBC:NO_NT"));
                if (Block_DECTExists == FALSE)
                {
                    Block_Deactivate(pchan_inst, TRUE, FALSE);
                }
                return;
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * TE/NT deaktivieren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0Deactivate(struct _blockchan_inst *pchan_inst)
{
    if (pchan_inst->BChan == BCHAN_D)
    {
        StopS0Timer(&S0Timer[S0TIMER_TE_DEACT]);
        TEDelayDeact = FALSE;    /* sofort Abbau ohne Verzögerung im F3-State */
    } else if (pchan_inst->BChan == BCHAN_DNT)
    {
        NTDelayAct = FALSE;
    }
    TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:DR_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:DR_REQ"));
    fpga_write((pchan_inst->BChan == BCHAN_D) ? S0REG_TE_COMMAND_STATUS : S0REG_NT_COMMAND_STATUS, S0_L1_DEACT_REQ, S0_L1_DEACT_REQ);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * 30s watchdog für NT neustarten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_RestartNTDeactTimer(void)
{
    if (NTL1State != L1STATE_G1)
    {
        /*--- D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: Block_RestartNTDeactTime\n")); ---*/
        StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_DEACT_PEND);
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * TE L1 Statusänderung bearbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0TEState(void)
{
    unsigned char State    = Block_S0TECIIndication();
    unsigned int  OldState = TEL1State;

    if (TEL1State == State)
    {
        return;
    }
    TraceRxIRQ(BCHAN_D, (State == L1STATE_F0) ? TRACE_SPEC_D2_MSG("L1STATE_F0") :
                                    (State == L1STATE_F2) ? TRACE_SPEC_D2_MSG("L1STATE_F2") :
                                    (State == L1STATE_F3) ? TRACE_SPEC_D2_MSG("L1STATE_F3") :
                                    (State == L1STATE_F4) ? TRACE_SPEC_D2_MSG("L1STATE_F4") :
                                    (State == L1STATE_F5) ? TRACE_SPEC_D2_MSG("L1STATE_F5") :
                                    (State == L1STATE_F6) ? TRACE_SPEC_D2_MSG("L1STATE_F6") :
                                    (State == L1STATE_F7) ? TRACE_SPEC_D2_MSG("L1STATE_F7") :
                                    (State == L1STATE_F8) ? TRACE_SPEC_D2_MSG("L1STATE_F8") : 
                                                            TRACE_SPEC_D2_MSG("UNKNOWN   ") , TRACE_SPEC_D2_MSGSIZE("UNKNOWN   "));
    D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO,
                 ("BLK: layer 1 TE state: %02x=%s\n",
                  State,
                  (State == L1STATE_F0) ? "L1STATE_F0" :
                  (State == L1STATE_F2) ? "L1STATE_F2" :
                  (State == L1STATE_F3) ? "L1STATE_F3" :
                  (State == L1STATE_F4) ? "L1STATE_F4" :
                  (State == L1STATE_F5) ? "L1STATE_F5" :
                  (State == L1STATE_F6) ? "L1STATE_F6" :
                  (State == L1STATE_F7) ? "L1STATE_F7" :
                  (State == L1STATE_F8) ? "L1STATE_F8" : "UNKNOWN"));
    TEL1State = State;
    StopS0Timer(&S0Timer[S0TIMER_TE_DEACT]);
    switch (State)
    {
        case L1STATE_F0:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE reset\n"));
            return;

        case L1STATE_F3:
            if (TEDelayDeact == TRUE)
            {
                /*--- kurze Unterbrechungen ignorieren ---*/
                D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE deactivation delay ...\n"));
                StartS0Timer(&S0Timer[S0TIMER_TE_DEACT], TIMEOUT_TE_DEACT_PEND);
                return;
            }
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE deactivated\n"));
            if (OldState != L1STATE_F0 && OldState != L1STATE_F2)
            {
                Block_Deactivate(getchan_inst(BCHAN_D), TRUE, FALSE);
            }
            TEDelayDeact = TRUE;
            return;

        case L1STATE_F5:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE unsynchronized (!i0 detected)\n"));
            return;

        case L1STATE_F6:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE synchronized (i2 detected)\n"));
            return;

        case L1STATE_F7:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE activated \n"));
            if (getchan_inst(BCHAN_D)->Active == 0)
            {
               Block_Activate(getchan_inst(BCHAN_D));
            }
            return;

        case L1STATE_F2:
        case L1STATE_F8:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE: state unused\n"));
            return;

        default:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO,
                         ("BLK: layer 1 TE state change (0x%x) ignored !!!\n", TEL1State));
            return;
    }
}


/*-------------------------------------------------------------------------------------------------------------------*\
 * NT L1 Statusänderung bearbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0NTState(void)
{
    unsigned char State = Block_S0NTCIIndication();

    if (NTL1State == State)
    {
        return;
    }
    TraceRxIRQ(BCHAN_DNT, (State == L1STATE_G1) ? TRACE_SPEC_D2_MSG("L1STATE_G1") :
                                      (State == L1STATE_G2) ? TRACE_SPEC_D2_MSG("L1STATE_G2") :
                                      (State == L1STATE_G3) ? TRACE_SPEC_D2_MSG("L1STATE_G3") :
                                      (State == L1STATE_G4) ? TRACE_SPEC_D2_MSG("L1STATE_G4") : 
                                                              TRACE_SPEC_D2_MSG("UNKNOWN   "), TRACE_SPEC_D2_MSGSIZE("UNKNOWN   "));
    D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO,
                 ("BLK: layer 1 NT state: %02x=%s\n",
                  State,
                  (State == L1STATE_G1) ? "L1STATE_G1" :
                  (State == L1STATE_G2) ? "L1STATE_G2" :
                  (State == L1STATE_G3) ? "L1STATE_G3" :
                  (State == L1STATE_G4) ? "L1STATE_G4" : "UNKNOWN"));
    NTL1State = State;
    StopS0Timer(&S0Timer[S0TIMER_NT_ACT]);
    StopS0Timer(&S0Timer[S0TIMER_NT_DEACT]);
    switch (State)
    {
        case L1STATE_G1:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 NT deactivated\n"));
            if (Block_DECTExists == TRUE)
            {
                fpga_write(S0REG_NT_COMMAND_STATUS, S0_L1_ACT_REQ, S0_L1_ACT_REQ);
                TraceRxIRQ(BCHAN_DNT, TRACE_SPEC_D2_MSG("SBC:AR_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:AR_REQ"));
            }
            else
            {
                Block_Deactivate(getchan_inst(BCHAN_DNT), TRUE, FALSE); 
            }
            return;

        case L1STATE_G2:
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 NT pending activation / lost framing\n"));
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_DEACT_PEND);
            return;

        case L1STATE_G3:
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_DEACT_PEND);
            if (NTDelayAct == TRUE)
            {
                D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 NT activation delay ...\n"));
                StartS0Timer(&S0Timer[S0TIMER_NT_ACT], TIMEOUT_NT_ACT_PEND);
                return;
            }
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 NT activated\n"));
            Block_Activate(getchan_inst(BCHAN_DNT));
            return;

        case L1STATE_G4:
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_G4);
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 NT pending deactivation\n"));
            return;

        default:
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_G4);
            D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO,
                         ("BLK: layer 1 NT state change (0x%x) ignored !!!\n", NTL1State));
            return;
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Timeouts prüfen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_Timer(void)
{
    unsigned int OldMSec = CurrentMSec;
    unsigned int Cnt;

    /* Zeit aktualisieren */
    CurrentMSec = CA_MSEC();
    if (CurrentMSec < OldMSec)
    {
        /* Wrap-Around: alle Overflow-Zustände löschen */
        for (Cnt = 0; Cnt < S0TIMER_MAX; Cnt++)
        {
            S0Timer[Cnt].Overflow = FALSE;
        }
    }
    /* Timeouts prüfen und behandeln */
    for (Cnt = 0; Cnt < S0TIMER_MAX; Cnt++)
    {
        if (S0Timer[Cnt].Active == TRUE && 
            CurrentMSec > S0Timer[Cnt].Timeout && 
            S0Timer[Cnt].Overflow == FALSE)
        {
            StopS0Timer(&S0Timer[Cnt]);
            switch (Cnt)
            {
                case S0TIMER_TE_DEACT:
                    D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 TE deactivated\n"));
                    Block_Deactivate(getchan_inst(BCHAN_D), TRUE, FALSE);
                    break;

                case S0TIMER_NT_ACT:
                    D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO, ("BLK: layer 1 NT activated\n"));
                    NTDelayAct = FALSE;
                    Block_Activate(getchan_inst(BCHAN_DNT));
                    break;

                case S0TIMER_NT_DEACT:
                    D_PRINTF_BLK(DEBUG_SUBID_BLK_LAYER1, DEBUG_LEVEL_INFO,
                                 ("BLK: layer 1 NT deactivated (30s watchdog)\n"));
                    if (NTL1State == L1STATE_G4)
                    {
                        fpga_write(S0REG_NT_COMMAND_STATUS, S0_L1_TIMEOUT_REQ, S0_L1_TIMEOUT_REQ);
                        TraceRxIRQ(BCHAN_DNT, TRACE_SPEC_D2_MSG("SBC:DC_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:DC_REQ"));
                    } else if (Block_DECTExists == FALSE)
                    {
                        Block_S0Deactivate(getchan_inst(BCHAN_DNT));
                    }
                    NTDelayAct = FALSE;
                    break;
            }
        }
    }
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Handler fuer State-Änderungen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0CheckStates(void)
{
    Block_S0TEState();
    Block_S0NTState();
    Block_Timer();
}

