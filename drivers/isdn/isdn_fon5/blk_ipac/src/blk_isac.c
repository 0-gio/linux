/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_isac.c 1.6 2004/03/16 14:35:01Z strevisany Exp $
 *
 * $Log: blk_isac.c $
 * Revision 1.6  2004/03/16 14:35:01Z  strevisany
 * Revision 1.5  2004/02/24 11:46:54Z  NPansch
 * - NP: überflüssige ISAC_-Konstanten entfernt
 * Revision 1.4  2004/02/23 11:18:08Z  NPansch
 * - NP: Makro SET_DEVICE_WINDOW() entfernt
 * Revision 1.3  2004/02/20 10:42:45Z  strevisany
 * Revision 1.2  2004/02/12 10:57:33Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.9  2003/06/18 09:45:58Z  NPansch
 * - NP: Bugfix: initiales Tx-FIFO-Reset im D-Kanal bei ISAC-S
 * Revision 1.8  2001/02/01 14:23:36Z  NPansch
 * - NP: ISAC-SX workaround für Synchronisierung
 * Revision 1.7  2000/09/19 10:59:08Z  NPansch
 * - NP: SBC-Indication 0x05 (DR6_IND) wie DR_IND behandeln
 * Revision 1.6  2000/08/25 10:51:15Z  NPansch
 * - NP: Bugfix ISAC-SX: SBC-Indications 0x05 und 0x09 mit
 *       Reset-Kommando behandlen
 * Revision 1.5  2000/08/04 09:20:38Z  NPansch
 * - NP: Umbau / Ergänzungen für F!C PCI II
 * Revision 1.4  2000/01/20 14:08:05Z  NPansch
 * - NP: Korrektur D-Kanal-Deaktivierung (Timer T3)
 * Revision 1.3  1999/11/25 08:14:32Z  NPansch
 * - NP: mehrfaches Öffnen im B-Kanal ermöglicht
 * Revision 1.2  1999/09/10 11:03:52Z  NPansch
 * - NP: Layer1 error indication / reset state ergänzt
 *       D1GetState() aus BLK-Ebene entfernt
 * Revision 1.1  1999/08/06 13:31:54Z  NPansch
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
#include "critical.h"
#include "lower.h"
#include "channel.h"
#include "debug.h"
#include "schedule.h"

#if !defined(NO_BLK_DEBUG)
/*--- #define BLK_L1_DEBUG ---*/
#endif

#define TIMEOUT_ACT_PEND     (unsigned int)((55l * MSEC_PER_SEC) / 1000)
#define TIMEOUT_UNSYNCH_PEND (unsigned int)((55l * MSEC_PER_SEC) / 1000)
#define TIMEOUT_DEACT_PEND   (unsigned int)((700l * MSEC_PER_SEC) / 1000)

unsigned int         L1State;

static unsigned int  TimerActive;
static unsigned int  DelayDeact;

void CM_CheckedTriggerTimerIrq(void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B)
#include "ab_cpu.h"
#include "v23pcm.h"
volatile unsigned int IPAC_V23_Mode;
#endif /*--- #if defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B) ---*/
#if defined(_USE_DUSLIC_)
unsigned int         LastSBC_Indication;
#endif /*--- #if defined(_USE_DUSLIC_) ---*/

/*---------------------------------------------------------------------------*\
 * Behandlung des D1-Stack-Timer-Timeouts
\*---------------------------------------------------------------------------*/
void BLK_HandleTimer(void)
{
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: HandleTimer(Act:%d, State:%d\n", TimerActive, L1State);
#endif
    if (TimerActive == TRUE)     /* Ebene1-Timeout für Block-Ebene? */
    {
        switch (L1State)
        {
            case L1STATE_F3_PEND:
                L1State = L1STATE_F3;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F3\n");
#endif
                Block_Deactivate(CHAN_D, TRUE);
                break;

            case L1STATE_F5F8_PEND:
                L1State = L1STATE_F5F8;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F5/F8\n");
#endif
                break;

            case L1STATE_F7_PEND:
                L1State = L1STATE_F7;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F7\n");
#endif
                /* eventuell unterdrücktes TxStart jetzt nachholen */
                BLK_TxStart(ChC_DChanId);
                break;
        }
    }
}

/*---------------------------------------------------------------------------*\
 * Aktivierung
\*---------------------------------------------------------------------------*/
void Block_ISACActivate(unsigned int Chan)
{
    EnterCritical();
    if (L1State == L1STATE_F7)
    {
        /* Layer 1 aktiv, Aktivierung kann sofort abgeschlossen werden */
        DHW_SendCICommand(DHW_CICommand[CIC_AR10_CMD]); /* kann nie schaden */
        LeaveCritical();
        Block_Activate(Chan);
    }
    else
    {
        DHW_SendCICommand(DHW_CICommand[CIC_AR10_CMD]);
        LeaveCritical();
    }
}

/*---------------------------------------------------------------------------*\
 * Deaktivierung
\*---------------------------------------------------------------------------*/
void Block_ISACDeactivate(unsigned int Chan)
{
    if (L1State != L1STATE_F6)
    {
        if (E1_StopTimerFunc != NULL)
        {
            E1_StopTimerFunc(0);
            TimerActive = FALSE;
        }
        DelayDeact = FALSE;
        EnterCritical();
        DHW_SendCICommand(DHW_CICommand[CIC_RS_CMD]);
        LeaveCritical();
    }
}

/*---------------------------------------------------------------------------*\
 * Debug-Ausgabe der Layer-1-Indications
\*---------------------------------------------------------------------------*/
#if !defined(NO_BLK_DEBUG)
char* DebugPrintL1Ind(unsigned int Ind)
{
    switch(Ind)
    {
        case CIC_DR_IND:
            return "DR_IND";
        case CIC_RES_IND:
            return "RES_IND";
        case CIC_SD_IND:
            return "SD_IND";
        case CIC_DIS_IND:
            return "DIS_IND";
        case CIC_RSY_IND:
            return "RSY_IND";
        case CIC_DR6_IND:
            return "DR6_IND";
        case CIC_EI_IND:
            return "EI_IND";
        case CIC_PU_IND:
            return "PU_IND";
        case CIC_AR_IND:
            return "AR_IND";
        case CIC_UNKNOWN9_IND:
            return "UNKNOWN9_IND";
        case CIC_TI_IND:
            return "TI_IND";
        case CIC_ATI_IND:
            return "ATI_IND";
        case CIC_AI8_IND:
            return "AI8_IND";
        case CIC_AI10_IND:
            return "AI10_IND";
        case CIC_DID_IND:
            return "DID_IND";
        default:
            return "UNKNOWN";
    }
}
#endif

/*---------------------------------------------------------------------------*\
 * Behandlung Layer1-indications
 * - muß geschützt aufgerufen werden
\*---------------------------------------------------------------------------*/
void Block_ISACState(unsigned char Indication)
{
#if defined(BLK_L1_DEBUG)
    CA_PRINTF("BLK: layer 1 indication: %s\n", DebugPrintL1Ind(Indication));
#endif

    if (E1_StopTimerFunc != NULL)
    {
        E1_StopTimerFunc(0);
    }
    TimerActive = FALSE;

#if defined(_USE_DUSLIC_)
	LastSBC_Indication = CA_MSEC();
#endif /*--- #if defined(_USE_DUSLIC_) ---*/

    switch (Indication)
    {
        case CIC_RES_IND:
            L1State = L1STATE_RS;
            DHW_SendCICommand(DHW_CICommand[CIC_DIU_CMD]);
            return;

        case CIC_DR_IND:
        case CIC_DR6_IND:
            DelayDeact = !(L1State & L1STATE_PEND_MASK);
            L1State = L1STATE_F3_PEND;
#if defined(BLK_L1_DEBUG)
            CA_PRINTF("BLK: layer 1 state -> F3 (pending)\n");
#endif
            DHW_SendCICommand(DHW_CICommand[CIC_DIU_CMD]);
            return;

        case CIC_DID_IND:
#if defined(ISACSX_SYNC_WORKAROUND)
            ISACSX_EnableLevelDetect();    /* workaround starten */
#endif
            if (L1State == L1STATE_RS)
            {
                /* Wenn vom RES kommend, nur den State umsetzen */
                L1State = L1STATE_F3;
                return;
            }
            if (DelayDeact == TRUE)
            {
                DelayDeact = FALSE;
                L1State = L1STATE_F3_PEND;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F3 (pending)\n");
#endif

                TimerActive = TRUE;
                if (E1_SetTimerFunc != NULL)
                {
                    /* kurze Unterbrechung ignorieren  */
                    E1_SetTimerFunc(0, TIMEOUT_DEACT_PEND);
                }
                else
                {
                    /* keine Verzögerung möglich, sofort deaktivieren */
                    BLK_HandleTimer();
                    TimerActive = FALSE;
                }
            }
            else
            {
                L1State = L1STATE_F3;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F3\n");
#endif
                Block_Deactivate(CHAN_D, TRUE);
            }
            return;

        case CIC_RSY_IND:
#if defined(ISACSX_SYNC_WORKAROUND)
            ISACSX_EnableLevelDetect();    /* workaround starten */
#endif
            if (L1State == L1STATE_F6 && E1_SetTimerFunc != NULL)
            {
                L1State = L1STATE_F5F8_PEND;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F5/F8 (pending)\n");
#endif
                TimerActive = TRUE;
                E1_SetTimerFunc(0, TIMEOUT_UNSYNCH_PEND);
            }
            else
            {
                L1State = L1STATE_F5F8;
#if defined(BLK_L1_DEBUG)
                CA_PRINTF("BLK: layer 1 state -> F5/F8\n");
#endif
            }
            return;

        case CIC_EI_IND:
            L1State = L1STATE_RS;
            DHW_SendCICommand(DHW_CICommand[CIC_TIM_CMD]);
            return;

        case CIC_AR_IND:
            L1State = L1STATE_F6;
#if defined(BLK_L1_DEBUG)
            CA_PRINTF("BLK: layer 1 state -> F6\n");
#endif
            return;

        case CIC_AI8_IND:
            DHW_SendCICommand(DHW_CICommand[CIC_AR10_CMD]);
            return;

        /* ISAC:    - workaround nötig: F7 erst stabil nach 55 ms          */
        /*          - Aufbauphase geht IMMER über AR_IND (L1STATE_F6)      */
        /* ISAC-SX: - kein workaround nötig                                */
        case CIC_AI10_IND:
            DHW_SendCICommand(DHW_CICommand[CIC_AR10_CMD]);
            L1State = L1STATE_F7;
#if defined(BLK_L1_DEBUG)
            CA_PRINTF("BLK: layer 1 state -> F7 \n");
#endif
       	    CM_CheckedTriggerTimerIrq();    /* nur für passive Karten */
            if (Block_Active[CHAN_D] == FALSE)
            {
               Block_Activate(CHAN_D);
            }
            return;

        case CIC_UNKNOWN9_IND:
            /* ISAC-SX-Bugfix: nur mit einem Reset-Kommando zu beseitigen */
            L1State = L1STATE_RS;
            DHW_SendCICommand(DHW_CICommand[CIC_RS_CMD]);
#if defined(BLK_L1_DEBUG)
            CA_PRINTF("BLK: illegal layer 1 indication (0x%x) !!!\n", Indication);
#endif
            return;

#if defined(BLK_L1_DEBUG)
        default:
            CA_PRINTF("BLK: layer 1 indication (0x%x) ignored !!!\n", Indication);
            return;
#endif
    }
}

/*---------------------------------------------------------------------------*\
 * ISACSX-Routinen
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * Indirekter Zugriff auf die ISAC-SX-Register
\*---------------------------------------------------------------------------*/
unsigned char Block_ReadISACSX(unsigned int Reg)
{
    return (unsigned char)(READ_REG(Block_RegBase[CHAN_D] + Reg));
}

void Block_WriteISACSX(unsigned int Reg, unsigned int Data)
{
    WRITE_REG(Block_RegBase[CHAN_D] + Reg, Data);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_SelectSlot(unsigned int Chan, unsigned int Slot) {
    Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(Chan), Slot);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_Setmode(unsigned int Chan, unsigned int Protocol, unsigned int IdleFlags) {
    switch(Protocol) {
		case BLK_PROTO_CLIP_DETECT:
			Block_InitCLIP(Chan);
        case BLK_PROTO_TRANSP:
        case BLK_PROTO_DIALTONE:
		case BLK_PROTO_SPECDIALTONE:
        case BLK_PROTO_ALERT_TONE:
		case BLK_PROTO_BUSY_TONE:
		case BLK_PROTO_FALLBACK_BUSY_TONE:
		case BLK_PROTO_HOLDTONE:
		case BLK_PROTO_HOLD_ALERT_TONE:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("BLK: BKanal%d_SetMode: BitTransp(%d)\n",Chan,Protocol);
#endif
            WRITE_REG(Block_RegBase[Chan] + ISACSX_MODED, (ISACSX_MODED_MDS2 | ((Protocol >= BLK_PROTO_HOLDTONE) ? 0 : ISACSX_MODED_RAC)) );
            WRITE_REG(Block_RegBase[Chan] + ISACSX_EXMD1, 0);
            WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_RRES);
            WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_XRES);
            Block_WriteISACSX(ISACSX_BCHx_CR(Chan), BCHx_CR_EN_BC1);
            WRITE_REG(Block_RegBase[Chan] + ISACSX_MASKD, (unsigned char)~(ISACSX_MASKD_RME | ISACSX_MASKD_RPF | ISACSX_MASKD_RFO | ISACSX_MASKD_XPR | ISACSX_MASKD_XDU));
            break;

        case BLK_PROTO_HDLC:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("BLK: BKanal%d_SetMode: %s\n",Chan, IdleFlags ? "HDLC with idle flags" : "OFF");
#endif
            if(IdleFlags == TRUE) {
                /*--- wird bei open aufgerufen ---*/
                WRITE_REG(Block_RegBase[Chan] + ISACSX_MODED, ISACSX_MODED_MDS2 | ISACSX_MODED_MDS1 | ISACSX_MODED_RAC);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_EXMD1, ISACSX_EXMD1_ITF);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_RRES);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_XRES);
                Block_WriteISACSX(ISACSX_BCHx_CR(Chan), BCHx_CR_EN_BC1);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_MASKD, (unsigned char)~(ISACSX_MASKD_RME | ISACSX_MASKD_RPF | ISACSX_MASKD_RFO | ISACSX_MASKD_XPR | ISACSX_MASKD_XDU));
            } else {
				Block_WriteISACSX(ISACSX_TMBx(Chan), 0);
                Block_WriteISACSX(ISACSX_BCHx_CR(Chan), 0);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_MASKD, 0xFF);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_MODED, ISACSX_MODED_MDS2 | ISACSX_MODED_MDS1);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_EXMD1, 0);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_RRES);
                WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_XRES);
            }
            break;
        default:
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("BLK: BKanal%d_SetMode: unknown protocoll %x\n",Chan, Protocol);
#endif
            return;
    }

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_Init(void)
{
    L1State = L1STATE_F3;
#if defined(_USE_DUSLIC_)
	LastSBC_Indication = 0;
#endif /*--- #if defined(_USE_DUSLIC_) ---*/
    TimerActive = FALSE;
    DelayDeact = FALSE;

    EnterCritical();

    Block_WriteISACSX(ISACSX_MASKBA, 0xFF);
    Block_WriteISACSX(ISACSX_MASKBB, 0xFF);

    Block_WriteISACSX(ISACSX_AOE, 0xFE);        /* AUX pins: 0 output (DECT Reset), 1-7 input */
    Block_WriteISACSX(ISACSX_ATX, 0x00);
    Block_WriteISACSX(ISACSX_ACFG1, 0xFF);
    Block_WriteISACSX(ISACSX_ACFG2, 0x00);
    Block_WriteISACSX(ISACSX_TRCONF0, 0x00);    /* enable layer 1     */
    Block_WriteISACSX(ISACSX_TRCONF2, 0x00);    /* enable transmitter */
    Block_WriteISACSX(ISACSX_MODE2, 0x08);      /* enable transmitter */
    Block_WriteISACSX(ISACSX_TIMR1, 0xFF);      /* Timer 1 off        */
    Block_WriteISACSX(ISACSX_TIMR2, 0x00);      /* Timer 2 off        */
    Block_WriteISACSX(ISACSX_MODED, ISACSX_MODED_MDS1 | ISACSX_MODED_MDS2 | ISACSX_MODED_RAC | ISACSX_MODED_DIM0);

	Block_WriteISACSX(ISACSX_MON_CR, 0x47); /* set MON to TS 30, disable MON0, lieber nicht, wegen IPAC-Fehler */
	Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(CHAN_B1), 28); /* auf Slot 28 wegen CDA_Loops */
	Block_WriteISACSX(ISACSX_BCHx_TSDP_BC1(CHAN_B2), 29); /* auf Slot 29 wegen CDA_Loops */
	ISACSX_Setmode(CHAN_B1, BLK_PROTO_HDLC, FALSE);
	ISACSX_Setmode(CHAN_B2, BLK_PROTO_HDLC, FALSE);
#if defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B)
    IPAC_V23_Mode = IPAC_V23_MODE_OFF;
#endif /*--- #if defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B) ---*/

    Block_WriteISACSX(ISACSX_MASKD, (unsigned char)~(ISACSX_MASKD_RME | ISACSX_MASKD_RPF | ISACSX_MASKD_RFO | ISACSX_MASKD_XPR | ISACSX_MASKD_XMR | ISACSX_MASKD_XDU));
    Block_WriteISACSX(ISACSX_AUXM, (unsigned char)~(ISACSX_AUXM_TIN2));
#if defined(ISACSX_SYNC_WORKAROUND)
    Block_WriteISACSX(ISACSX_MASK, (unsigned char)~(ISACSX_MASK_ICA | ISACSX_MASK_ICB | ISACSX_MASK_CIC | ISACSX_MASK_AUX | ISACSX_MASK_ICD | ISACSX_MASK_TRAN));
    Block_WriteISACSX(ISACSX_MASKTR, 0xFF);    /* alles aus */
#else
    Block_WriteISACSX(ISACSX_MASK, (unsigned char)~(ISACSX_MASK_ICA | ISACSX_MASK_ICB | ISACSX_MASK_CIC | ISACSX_MASK_AUX | ISACSX_MASK_ICD));
#endif
#if defined(NT_MODE)
/*--- Block_WriteISACSX(ISACSX_IOM_CR, 0x55); ---*/  /* !DIS_OD & DIS_IOM & Rest wie nach Reset */
    /*--- Block_WriteISACSX(ISACSX_SDS2_CR, 0xC4); ---*/     /* ENS_TSS, ENS_TSS+1, TSS=4 */ 
    Block_WriteISACSX(ISACSX_SDS2_CR, 0x00);     /* FSC für DECT aus (erst nach der STARTUP-Meldung einschalten) */ 
    Block_WriteISACSX(ISACSX_SDS_CONF, 0x00);    /* DECT liegt an SDS2 */
#endif

    LeaveCritical();

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: ISAC-SX init done\n");
#endif
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Write_V23Byte(unsigned char pcm) {
#if defined(FSK_WORKAROUND_B)
#elif defined(FSK_WORKAROUND_D)/*--- #if defined(FSK_WORKAROUND_B) ---*/
	WRITE_REG(Block_FifoBase[CHAN_D], pcm);
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#if (defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B))
void SwitchIPAC_toV23(unsigned int V23_Mode) {
    if (V23_Mode != IPAC_V23_MODE_OFF) {
        if (IPAC_V23_Mode != IPAC_V23_MODE_OFF) SwitchIPAC_toV23(IPAC_V23_MODE_OFF);
        IPAC_V23_Mode = V23_Mode;
        switch(V23_Mode) {
        case IPAC_V23_MODE_D:
            {
			unsigned char reg = 0;

			BLK_Flush(BCHAN_D, 0);
    		EnterCritical();
    		Block_WriteISACSX(ISACSX_MASKD, (unsigned char)(-1));
            /*--- mode transparent: MDS1 | MDS2 ---*/
            Block_WriteISACSX(ISACSX_MODED, ISACSX_MODED_MDS2 | ISACSX_MODED_DIM1); /* full transparent, RX disabled, No Stop/Go, TIC disabled */
            Block_WriteISACSX(ISACSX_DCI_CR, ISACSX_DCI_CR_DPS_CI1 | ISACSX_DCI_CR_EN_B2 | ISACSX_DCI_CR_CS1); /* D-Kanal Controller ab Slot 9, CI0 leider auch */
            Block_WriteISACSX(ISACSX_IOM_CR, (unsigned char) (ISACSX_IOM_CR_EN_BCL | ISACSX_IOM_CR_CI_CS));
            Block_WriteISACSX(ISACSX_DCI_CR, 0); /* CI0 auf Slot 3 lassen */
            Block_WriteISACSX(ISACSX_IOM_CR, (unsigned char) (ISACSX_IOM_CR_EN_BCL));
            Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_RRES);
            Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_XRES);
            while ((Block_ReadISACSX(ISACSX_STAR) & ISACSX_STARD_XFW) == 0);
			while(reg < ISACSX_DFIFO_SIZE) {
				reg++;
				WRITE_REG(Block_FifoBase[CHAN_D], (unsigned char)0xAA);
			}
            Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_XTF);
            /*--- XPR Irq wiederan  ---*/
    		Block_WriteISACSX(ISACSX_MASKD, (unsigned char)~(ISACSX_MASKD_XPR | ISACSX_MASKD_XDU));

			reg = Block_ReadISACSX(ISACSX_CDA2_CR);
        	Block_WriteISACSX(ISACSX_CDA2_CR, 0);
            Block_WriteISACSX(ISACSX_CDA_TSDP21, 0x09); /* auf 0x89 sendet der D-Kanal-Controller -> loop nach 0x09 _V23_CLIP_SLOT_ */
			Block_WriteISACSX(ISACSX_CDA2_CR, (unsigned char)((reg & ~(ISACSX_CDA2_CR_SWAP)) | (ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_EN_O1)));
    		LeaveCritical();
#if !defined(NO_BLK_DEBUG)
		    CA_PRINTF("BLK: SwitchIPAC_toV23 Mode_D\n");
#endif
            }
            break;
        }
    } else {
		Block_WriteISACSX(ISACSX_CDA2_CR, (unsigned char)((Block_ReadISACSX(ISACSX_CDA2_CR) & ~(ISACSX_CDA2_CR_EN_I1 | ISACSX_CDA2_CR_SWAP)) | ISACSX_CDA2_CR_EN_O1));
        Block_WriteISACSX(ISACSX_CDA21, (unsigned char)0x55); /* Bitinvertiertes 0xAA wird auf _V23_CLIP_SLOT_ gesendet */
        switch(IPAC_V23_Mode) {
        case IPAC_V23_MODE_D:
    		EnterCritical();
    		Block_WriteISACSX(ISACSX_MASKD, (unsigned char)(-1));
            Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_XRES);
            Block_WriteISACSX(ISACSX_DCI_CR, ISACSX_DCI_CR_DPS_CI1 | ISACSX_DCI_CR_EN_D); /* D-Kanal Controller wieder ab Slot 0 */
            Block_WriteISACSX(ISACSX_MODED, ISACSX_MODED_MDS1 | ISACSX_MODED_MDS2 | ISACSX_MODED_RAC | ISACSX_MODED_DIM0);
            Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_RRES);
            Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_XRES);
    		Block_WriteISACSX(ISACSX_MASKD, (unsigned char)~(ISACSX_MASKD_RME | ISACSX_MASKD_RPF | ISACSX_MASKD_RFO | ISACSX_MASKD_XPR | ISACSX_MASKD_XMR | ISACSX_MASKD_XDU));
    		LeaveCritical();
#if !defined(NO_BLK_DEBUG)
		    CA_PRINTF("BLK: SwitchIPAC_toV23 Mode_D Off\n");
#endif
            break;
        }
        IPAC_V23_Mode = IPAC_V23_MODE_OFF;
    }
}
#endif /*--- #if (defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B))---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_ResetTransmitter(unsigned int Chan)
{
#if defined(FSK_WORKAROUND_D)
    if ((Chan != CHAN_D) || (IPAC_V23_Mode != IPAC_V23_MODE_D))
#endif /*--- defined(FSK_WORKAROUND_D) ---*/
    WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_XRES);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_ResetReceiver(unsigned int Chan)
{
    WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_RRES);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_SendFifo(unsigned int Chan)
{
    WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_XTF);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_SendFifoFrameEnd(unsigned int Chan)
{
    WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, (ISACSX_CMDRD_XTF | ISACSX_CMDRD_XME));
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_ReleaseRFifo(unsigned int Chan)
{
    WRITE_REG(Block_RegBase[Chan] + ISACSX_CMDRD, ISACSX_CMDRD_RMC);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_SendCICommand(unsigned int Cmd)
{
    Block_WriteISACSX(ISACSX_CIX0, Cmd);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char ISACSX_GetCIIndication(void)
{
    return (unsigned char)((Block_ReadISACSX(ISACSX_CIR0) >> 4) & 0x0F);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int ISACSX_RxCount(unsigned int Chan)
{
    unsigned int Cnt;

    Cnt = (READ_REG(Block_RegBase[Chan] + ISACSX_RBCLD) & (Block_FifoSize[Chan] - 1));
    return (Cnt == 0) ? Block_FifoSize[Chan] : Cnt;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int ISACSX_FrameValid(unsigned char RxStatus)
{
    return ((RxStatus & (ISACSX_RSTAD_RDO | ISACSX_RSTAD_CRC | ISACSX_RSTAD_RAB)) == ISACSX_RSTAD_CRC);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char ISACSX_IRStatus(unsigned int Chan)
{
    unsigned char Reg;
    unsigned char IRStatus = 0;
    switch (Chan) {
    case CHAN_B1:
        Reg = Block_ReadISACSX(ISACSX_ISTAB_A);
        if (Reg & ISACSX_ISTAD_RME)
            IRStatus |= IRQ_STATUS_RME;
        if (Reg & ISACSX_ISTAD_RPF)
            IRStatus |= IRQ_STATUS_RPF;
        if (Reg & ISACSX_ISTAD_XPR)
            IRStatus |= IRQ_STATUS_XPR;
        if (Reg & ISACSX_ISTAD_XDU)
            IRStatus |= IRQ_STATUS_XDU;
        if (Reg & ISACSX_ISTAD_RFO)
            IRStatus |= IRQ_STATUS_RFO;
        break;
    case CHAN_B2:
        Reg = Block_ReadISACSX(ISACSX_ISTAB_B);
        if (Reg & ISACSX_ISTAD_RME)
            IRStatus |= IRQ_STATUS_RME;
        if (Reg & ISACSX_ISTAD_RPF)
            IRStatus |= IRQ_STATUS_RPF;
        if (Reg & ISACSX_ISTAD_XPR)
            IRStatus |= IRQ_STATUS_XPR;
        if (Reg & ISACSX_ISTAD_XDU)
            IRStatus |= IRQ_STATUS_XDU;
        if (Reg & ISACSX_ISTAD_RFO)
            IRStatus |= IRQ_STATUS_RFO;
        break;
#if defined(NT_MODE)
    case CHAN_DNT:
#endif
    case CHAN_D:
        Reg = Block_ReadISACSX(ISACSX_ISTA);
        if (Reg & ISACSX_ISTA_CIC)
        {
            IRStatus |= IRQ_STATUS_CIC;
        }

        if (Reg & ISACSX_ISTA_AUX)
        {
            if (Block_ReadISACSX(ISACSX_AUXI) & ISACSX_AUXI_TIN2)
            {
                IRStatus |= IRQ_STATUS_TIM;
#if defined(ISACSX_SYNC_WORKAROUND)
                ISACSX_HandleTrStatus();
#endif
            }
        }

        if (Reg & ISACSX_ISTA_ICD)
        {
            Reg = Block_ReadISACSX(ISACSX_ISTAD);
#if defined(FSK_WORKAROUND_D)
			if (IPAC_V23_Mode == IPAC_V23_MODE_D) {
				if(Reg & ISACSX_ISTAD_XDU) {
					if (V23sendFSK() == _NOTEND_V23_) {
            			Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_XRES);/*--- reset transmitter ---*/
#if !defined(NO_BLK_DEBUG)
					    CA_PRINTF("BLK: V23_XDU ERROR!\n");
#endif
						V23SendstopAll();
					}
				} else if (Reg & ISACSX_ISTAD_XPR) {
					unsigned int i = ISACSX_DFIFO_SIZE;
					while(i) {
						if (V23sendFSK() == _NOTEND_V23_) {
							i--;
						} else {
							while(i) {
								i--;
								WRITE_REG(Block_FifoBase[CHAN_D], (unsigned char)0xAA);
							}
    						Block_WriteISACSX(ISACSX_MASKD, (unsigned char)~(ISACSX_MASKD_XDU));
							break;
						}
					}
					Block_WriteISACSX(ISACSX_CMDRD, ISACSX_CMDRD_XTF);
				}
			} else
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
			{
				if (Reg & ISACSX_ISTAD_RME)
					IRStatus |= IRQ_STATUS_RME;
				if (Reg & ISACSX_ISTAD_RPF)
					IRStatus |= IRQ_STATUS_RPF;
				if (Reg & ISACSX_ISTAD_XPR)
					IRStatus |= IRQ_STATUS_XPR;
				if (Reg & ISACSX_ISTAD_XMR)
					IRStatus |= IRQ_STATUS_XMR;
				if (Reg & ISACSX_ISTAD_XDU)
					IRStatus |= IRQ_STATUS_XDU;
				if (Reg & ISACSX_ISTAD_RFO)
					IRStatus |= IRQ_STATUS_RFO;
			}
        }

#if defined(ISACSX_SYNC_WORKAROUND)
        if (Reg & ISACSX_ISTA_TRAN)
        {
            if (Block_ReadISACSX(ISACSX_ISTATR) & ISACSX_ISTATR_LD)
            {
                if ((Block_ReadISACSX(ISACSX_TR_STA) & (ISACSX_TR_STA_RINF | ISACSX_TR_STA_FSYN)) == 0x40)
                {
#if !defined(NO_BLK_DEBUG)
                    CA_PRINTF("INFOX ");
#endif
                }
                ISACSX_DisableLevelDetect();
                Block_ISACSXBugDetect = 0x02;
                Block_WriteISACSX(ISACSX_TIMR2, ISACSX_TIMR2_TMD | 4);
            }
        }
#endif
        break;
    }

    return IRStatus;
}

#if defined(ISACSX_SYNC_WORKAROUND)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_EnableLevelDetect(void)
{
    Block_WriteISACSX(ISACSX_MASKTR, (unsigned char)~(ISACSX_MASKTR_LD));
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_DisableLevelDetect(void)
{
    Block_WriteISACSX(ISACSX_MASKTR, 0xFF);    /* alles aus */
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void ISACSX_HandleTrStatus(void)
{
    if (Block_ISACSXBugDetect != 0)
    {
        if (Block_ReadISACSX(ISACSX_TR_STA) & ISACSX_TR_STA_FSYN)
        {
            /* Syncron: Timer nicht neu starten, Workaround ausschalten */
            Block_ISACSXBugDetect = 0;
            if (Block_TimerActive == FALSE)
                Block_WriteISACSX(ISACSX_TIMR2, 0);    /* 0 = abschalten */
            Block_WriteISACSX(ISACSX_AOE, 0xFF);    /* AUX pins: input (abschalten) */
#if !defined(NO_BLK_DEBUG)
            CA_PRINTF("Sync ");
#endif
        }
        else
        {
            if ((Block_ReadISACSX(ISACSX_TR_STA) & (ISACSX_TR_STA_RINF | ISACSX_TR_STA_FSYN)) == 0x40) /* INFOX und nicht Syncron */
            {
                Block_WriteISACSX(ISACSX_ATX, (unsigned char)Block_ISACSXBugDetect);
                Block_WriteISACSX(ISACSX_AOE, 0xFC);    /*--- AUX pins festlegen: AUX0,1 Output, other Input ---*/
#if !defined(NO_BLK_DEBUG)
                CA_PRINTF("W%x ", Block_ISACSXBugDetect);
#endif
                Block_ISACSXBugDetect ^= 0x03;
            }
            else if ((Block_ReadISACSX(ISACSX_TR_STA) & (ISACSX_TR_STA_RINF | ISACSX_TR_STA_FSYN)) == 0x00) /* INFO0 und nicht Syncron */
            {
                ISACSX_EnableLevelDetect();
                Block_ISACSXBugDetect = 0;
                if (Block_TimerActive == FALSE)
                    Block_WriteISACSX(ISACSX_TIMR2, 0);    /* 0 = abschalten */
            }
            else
            { /* INFO2,INFO4 oder Syncron*/
#if !defined(NO_BLK_DEBUG)
                CA_PRINTF("I24N ");
#endif
            }
        }
    }
}
#endif /* ISACSX_SYNC_WORKAROUND */

/*---------------------------------------------------------------------------*\
 * DECT-Routinen
 * FSC-Start für DECT-Modul: das DECT Modul untersucht bei Starten, ob das
 * FSC-Signal aktiv ist oder nicht und fährt dann im normal- bzw. wait-mode
 * fort. Daher muß zum Umschalten vom wait- zum normal-mode das DECT-Modul
 * resetet werden. 
 *   -  DECT-Modul ins Reset bringen
 *   -  FSC einschalten
 *   -  DECT-Modul wieder aus dem Reset herausholen
\*---------------------------------------------------------------------------*/
#if defined(NT_MODE)
void ISACSX_SetDataStrobe(void)
{
    Block_WriteISACSX(ISACSX_ATX, 0x00);        /* AUX0 = 0: DECT-Reset an */
    Block_WriteISACSX(ISACSX_SDS2_CR, 0xC4);    /* ENS_TSS, ENS_TSS+1, TSS=4 */ 
    Block_WriteISACSX(ISACSX_SDS_CONF, 0x00);   /* DECT liegt an SDS2 */
    Block_Wait(100);                             /* kurz Warten, damit RESET von DECT-Modul erkannt wird */
    Block_WriteISACSX(ISACSX_ATX, 0x01);        /* AUX0 = 1: DECT-Reset aus */
#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("BLK: init DECT SDS\n");
#endif
}
#endif

