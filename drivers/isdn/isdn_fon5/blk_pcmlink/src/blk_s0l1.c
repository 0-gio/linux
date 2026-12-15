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
#ifdef CONFIG_AVM_POWER
#include <linux/avm_power.h>
#endif /*--- #ifdef CONFIG_AVM_POWER ---*/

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

/*--- #define DBG_ERR(x...)        CA_PRINTF(x) ---*/
#define DBG_ERR(x...)        
/*--- #define DBG_TRC(x...)        CA_PRINTF(x) ---*/
#define DBG_TRC(x...)       

/*-------------------------------------------------------------------------------------------------------------------*\
 * Timer starten
\*-------------------------------------------------------------------------------------------------------------------*/
void StartS0Timer(struct _S0Timer* Timer, unsigned int Duration) {
    Timer->Timeout = CurrentMSec + Duration;
    Timer->Overflow = (Timer->Timeout < CurrentMSec) ? TRUE : FALSE;
    Timer->Active = TRUE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Timer stoppen
\*-------------------------------------------------------------------------------------------------------------------*/
void StopS0Timer(struct _S0Timer* Timer) {
    Timer->Active = FALSE;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Register-Schreibzugriff
\*-------------------------------------------------------------------------------------------------------------------*/
#define ReadReg(Reg) pcmlink_ul_readregister(Reg)
/*-------------------------------------------------------------------------------------------------------------------*\
 * Register-Lesezugriff
\*-------------------------------------------------------------------------------------------------------------------*/
#define WriteRegWithMask(Reg, Data, Mask) pcmlink_ul_writeregister(Reg, Data, Mask)

/*-------------------------------------------------------------------------------------------------------------------*\
 * TE get CI-Status
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned char Block_S0TECIIndication(void) {
    return (unsigned char)((ReadReg(S0REG_TE_COMMAND_STATUS) >> S0_L1_STATE_POS) & 0x0000000F);
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * NT get CI-Status
\*-------------------------------------------------------------------------------------------------------------------*/
unsigned char Block_S0NTCIIndication(void) {
    return (unsigned char)((ReadReg(S0REG_NT_COMMAND_STATUS) >> S0_L1_STATE_POS) & 0x0000000F);
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Initialization
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0Init(void) {
    unsigned int Cnt;

    WriteRegWithMask(S0REG_NT_TRANSMIT_CTRL, (S0_INT_EXT_FSC|S0_NT_MODE), (S0_INT_EXT_FSC|S0_NT_MODE)); /*--- externe 8kHz-FSC !!! ---*/  
    WriteRegWithMask(S0REG_TE_TRANSMIT_CTRL, S0_PCM_FSC, S0_PCM_FSC); /*--- kein Sync auf externe 8kHz-FSC !!! ---*/  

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
    DBG_TRC("BLK: S0 init done\n");
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * TE/NT aktivieren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0Activate(struct _blockchan_inst *pchan_inst) {
    if (pchan_inst->BChan == BCHAN_D) {
        TEDelayDeact = TRUE;
        EnterCritical();
        if (TEL1State == L1STATE_F7) {
            /* Layer 1 aktiv, Aktivierung kann sofort abgeschlossen werden */
            LeaveCritical();
            Block_Activate(pchan_inst);
            return;
        }
        /* Layer 1 aktivieren */
        WriteRegWithMask(S0REG_TE_COMMAND_STATUS, S0_L1_ACT_REQ, S0_L1_ACT_REQ);
        LeaveCritical();
        TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:AR_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:AR_REQ"));
        return;
    }
    if (pchan_inst->BChan == BCHAN_DNT) {
        NTDelayAct = TRUE;
        EnterCritical();
        switch (NTL1State) {
            case L1STATE_G1:
                /* Layer 1 aktivieren */
                WriteRegWithMask(S0REG_NT_COMMAND_STATUS, S0_L1_ACT_REQ, S0_L1_ACT_REQ);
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
                WriteRegWithMask(S0REG_NT_COMMAND_STATUS, S0_L1_TIMEOUT_REQ, S0_L1_TIMEOUT_REQ);
                LeaveCritical();
                TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:DC_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:DC_REQ"));
                Block_Deactivate(pchan_inst, TRUE, FALSE);
                return;
            default:
                LeaveCritical();
                DBG_TRC ("BLK: activate, unkown NT-State: no NT-hardware existing\n");
                TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:NO_NT"), TRACE_SPEC_D2_MSGSIZE("SBC:NO_NT"));
                Block_Deactivate(pchan_inst, TRUE, FALSE);
                return;
        }
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * TE/NT deaktivieren
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0Deactivate(struct _blockchan_inst *pchan_inst) {
    if (pchan_inst->BChan == BCHAN_D) {
        StopS0Timer(&S0Timer[S0TIMER_TE_DEACT]);
        TEDelayDeact = FALSE;    /* sofort Abbau ohne Verzögerung im F3-State */
    } else if (pchan_inst->BChan == BCHAN_DNT) {
        NTDelayAct = FALSE;
    }
    TraceRxIRQ(pchan_inst->BChan, TRACE_SPEC_D2_MSG("SBC:DR_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:DR_REQ"));
    WriteRegWithMask((pchan_inst->BChan == BCHAN_D) ? S0REG_TE_COMMAND_STATUS : S0REG_NT_COMMAND_STATUS, S0_L1_DEACT_REQ, S0_L1_DEACT_REQ);
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * 30s watchdog für NT neustarten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_RestartNTDeactTimer(void) {
    if (NTL1State != L1STATE_G1) {
        /*--- DBG_TRC ("BLK: Block_RestartNTDeactTime\n"); ---*/
        StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_DEACT_PEND);
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * TE L1 Statusänderung bearbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0TEState(void) {
    unsigned char State    = Block_S0TECIIndication();
    unsigned int  OldState = TEL1State;

    if (TEL1State == State) {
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
    DBG_TRC("BLK: layer 1 TE state: %02x=%s\n",
                  State,
                  (State == L1STATE_F0) ? "L1STATE_F0" :
                  (State == L1STATE_F2) ? "L1STATE_F2" :
                  (State == L1STATE_F3) ? "L1STATE_F3" :
                  (State == L1STATE_F4) ? "L1STATE_F4" :
                  (State == L1STATE_F5) ? "L1STATE_F5" :
                  (State == L1STATE_F6) ? "L1STATE_F6" :
                  (State == L1STATE_F7) ? "L1STATE_F7" :
                  (State == L1STATE_F8) ? "L1STATE_F8" : "UNKNOWN");
    TEL1State = State;
    StopS0Timer(&S0Timer[S0TIMER_TE_DEACT]);
    switch (State) {
        case L1STATE_F0:
            DBG_TRC ("BLK: layer 1 TE reset\n");
            return;

        case L1STATE_F3:
            if (TEDelayDeact == TRUE)
            {
                /*--- kurze Unterbrechungen ignorieren ---*/
                DBG_TRC ("BLK: layer 1 TE deactivation delay ...\n");
                StartS0Timer(&S0Timer[S0TIMER_TE_DEACT], TIMEOUT_TE_DEACT_PEND);
                return;
            }
            DBG_TRC ("BLK: layer 1 TE deactivated\n");
            if (OldState != L1STATE_F0 && OldState != L1STATE_F2) {
                Block_Deactivate(getchan_inst(BCHAN_D), TRUE, FALSE);
            }
            TEDelayDeact = TRUE;
            return;

        case L1STATE_F5:
            DBG_TRC ("BLK: layer 1 TE unsynchronized (!i0 detected)\n");
            return;

        case L1STATE_F6:
            DBG_TRC ("BLK: layer 1 TE synchronized (i2 detected)\n");
            return;

        case L1STATE_F7:
            DBG_TRC ("BLK: layer 1 TE activated \n");
            if (getchan_inst(BCHAN_D)->Active == 0) {
               Block_Activate(getchan_inst(BCHAN_D));
            }
            return;

        case L1STATE_F2:
        case L1STATE_F8:
            DBG_TRC ("BLK: layer 1 TE: state unused\n");
            return;

        default:
            DBG_TRC("BLK: layer 1 TE state change (0x%x) ignored !!!\n", TEL1State);
            return;
    }
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * NT L1 Statusänderung bearbeiten
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0NTState(void) {
    unsigned char State = Block_S0NTCIIndication();

    if (NTL1State == State) {
        return;
    }
    TraceRxIRQ(BCHAN_DNT, (State == L1STATE_G1) ? TRACE_SPEC_D2_MSG("L1STATE_G1") :
                                      (State == L1STATE_G2) ? TRACE_SPEC_D2_MSG("L1STATE_G2") :
                                      (State == L1STATE_G3) ? TRACE_SPEC_D2_MSG("L1STATE_G3") :
                                      (State == L1STATE_G4) ? TRACE_SPEC_D2_MSG("L1STATE_G4") : 
                                                              TRACE_SPEC_D2_MSG("UNKNOWN   "), TRACE_SPEC_D2_MSGSIZE("UNKNOWN   "));
    DBG_TRC("BLK: layer 1 NT state: %02x=%s\n",
                  State,
                  (State == L1STATE_G1) ? "L1STATE_G1" :
                  (State == L1STATE_G2) ? "L1STATE_G2" :
                  (State == L1STATE_G3) ? "L1STATE_G3" :
                  (State == L1STATE_G4) ? "L1STATE_G4" : "UNKNOWN");
    NTL1State = State;
    StopS0Timer(&S0Timer[S0TIMER_NT_ACT]);
    StopS0Timer(&S0Timer[S0TIMER_NT_DEACT]);
    switch (State) {
        case L1STATE_G1:
            DBG_TRC("BLK: layer 1 NT deactivated\n");
            Block_Deactivate(getchan_inst(BCHAN_DNT), TRUE, FALSE);
            return;

        case L1STATE_G2:
            DBG_TRC ("BLK: layer 1 NT pending activation / lost framing\n");
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_DEACT_PEND);
            return;

        case L1STATE_G3:
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_DEACT_PEND);
            if (NTDelayAct == TRUE) {
                DBG_TRC("BLK: layer 1 NT activation delay ...\n");
                StartS0Timer(&S0Timer[S0TIMER_NT_ACT], TIMEOUT_NT_ACT_PEND);
                return;
            }
            DBG_TRC("BLK: layer 1 NT activated\n");
            Block_Activate(getchan_inst(BCHAN_DNT));
            return;

        case L1STATE_G4:
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_G4);
            DBG_TRC("BLK: layer 1 NT pending deactivation\n");
            return;

        default:
            StartS0Timer(&S0Timer[S0TIMER_NT_DEACT], TIMEOUT_NT_G4);
            DBG_TRC("BLK: layer 1 NT state change (0x%x) ignored !!!\n", NTL1State);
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
    if (CurrentMSec < OldMSec) {
        /* Wrap-Around: alle Overflow-Zustände löschen */
        for (Cnt = 0; Cnt < S0TIMER_MAX; Cnt++)
        {
            S0Timer[Cnt].Overflow = FALSE;
        }
    }
    /* Timeouts prüfen und behandeln */
    for (Cnt = 0; Cnt < S0TIMER_MAX; Cnt++) {
        if (S0Timer[Cnt].Active == TRUE && 
            CurrentMSec > S0Timer[Cnt].Timeout && 
            S0Timer[Cnt].Overflow == FALSE)
        {
            StopS0Timer(&S0Timer[Cnt]);
            switch (Cnt) {
                case S0TIMER_TE_DEACT:
                    DBG_TRC("BLK: layer 1 TE deactivated\n");
                    Block_Deactivate(getchan_inst(BCHAN_D), TRUE, FALSE);
                    break;

                case S0TIMER_NT_ACT:
                    DBG_TRC("BLK: layer 1 NT activated\n");
                    NTDelayAct = FALSE;
                    Block_Activate(getchan_inst(BCHAN_DNT));
                    break;

                case S0TIMER_NT_DEACT:
                    DBG_TRC("BLK: layer 1 NT deactivated (30s watchdog)\n");
                    if (NTL1State == L1STATE_G4) {
                        WriteRegWithMask(S0REG_NT_COMMAND_STATUS, S0_L1_TIMEOUT_REQ, S0_L1_TIMEOUT_REQ);
                        TraceRxIRQ(BCHAN_DNT, TRACE_SPEC_D2_MSG("SBC:DC_REQ"), TRACE_SPEC_D2_MSGSIZE("SBC:DC_REQ"));
                    } else {
                        Block_S0Deactivate(getchan_inst(BCHAN_DNT));
                    }
                    NTDelayAct = FALSE;
                    break;
            }
        }
    }
}
/*--------------------------------------------------------------------------------*\
  Hier die Loesung um einen Bitfileswitch durchzufuehren
  Im Autoerkennungs-Modus: im ISDN-Treiber wird der TE-Zustand ausgewertet.
  TE-Bitfile geladen:  Ist TE seit 3 Minuten nicht mehr aktiv, so wird auf POTS 
  umgeswitcht.
  POTS-Bitfile geladen: wenn TE aktiv und keine POTS-Line-Spannung registrierbar -> sofort auf TE wechseln
\*--------------------------------------------------------------------------------*/
void Block_BitfileDetection(void) {
#if defined(CONFIG_AVM_POWER)
    extern unsigned int POTS_E1_ActiveState(void);
    static unsigned int timeout_start;
    /*--- 0x80 2-BitFile-Mode, verodert mit 0x20, falls tefile geladen, 0x40 falls Auto-Mode aus  ---*/
    int bitfile_status = PowerManagmentActivatePowerMode("te_active");
    if(bitfile_status == 0) {
        /*--- kein "2-Bitfile-Mode" ---*/
        return;
    }
    if(bitfile_status & 0x40) {
        /*--- kein Auto-Mode ---*/
        timeout_start = CurrentMSec;
        return;
    }
    if(timeout_start == 0) {
        timeout_start = CurrentMSec;
    }
    if(bitfile_status & 0x20) {
        /*--- TE-Bitfile geladen ---*/
        if(TEL1State == L1STATE_F7) {
            /*--- TE aktiv ---*/
            timeout_start = CurrentMSec;
            return;
        }
        if((CurrentMSec - timeout_start) > 3 * 60 * 1000) {
            timeout_start = CurrentMSec;
            PowerManagmentActivatePowerMode("pots_load");
        }
        return;
    }
    /*--- POTS-Bitfile geladen ---*/
    if((TEL1State == L1STATE_F7) && !POTS_E1_ActiveState()){
        /*--- TE-aktiv und keine POTS-Linespannung ---*/
        if((CurrentMSec - timeout_start) > 5 * 1000) {
            timeout_start = CurrentMSec;
            PowerManagmentActivatePowerMode("te_load");
        }
    }
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
}
/*-------------------------------------------------------------------------------------------------------------------*\
 * Handler fuer State-Änderungen
\*-------------------------------------------------------------------------------------------------------------------*/
void Block_S0CheckStates(void) {
    Block_S0TEState();
    Block_S0NTState();
    Block_Timer();
    Block_BitfileDetection();
}

