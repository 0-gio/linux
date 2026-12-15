/*-------------------------------------------------------------------------------------------------------------------*\
 *
 * $Id$
 *
 * $Log$
 *
\*-------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------------------------------------*\
 * Register-Offsets
\*-------------------------------------------------------------------------------------------------------------------*/
#define S0REG_BASE                 0xBE000000

#define S0REG_TE_REVISION          0x00000000
#define S0REG_TE_FRAME_SAMPLE_CTRL 0x00000004
#define S0REG_TE_TRANSMIT_CTRL     0x00000008
#define S0REG_TE_COMMAND_STATUS    0x0000000C
#define S0REG_NT_REVISION          0x00000010
#define S0REG_NT_FRAME_SAMPLE_CTRL 0x00000014
#define S0REG_NT_TRANSMIT_CTRL     0x00000018
#define S0REG_NT_COMMAND_STATUS    0x0000001C
#define S0REG_PCM_TE_CTRL          0x00000020
#define S0REG_PCM_NT_CTRL          0x00000024
#define S0REG_DECT_CONFIG          0x00000028
#define S0REG_POTS_CONFIG          0x00000054

/*-------------------------------------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------------------------------------*/
#define L1STATE_F0             0x00
#define L1STATE_F2             0x02
#define L1STATE_F3             0x03
#define L1STATE_F4             0x04
#define L1STATE_F5             0x05
#define L1STATE_F6             0x06
#define L1STATE_F7             0x07
#define L1STATE_F8             0x08

#define L1STATE_G1             0x09
#define L1STATE_G2             0x0A
#define L1STATE_G3             0x0B
#define L1STATE_G4             0x0C

#define L1STATE_UNKNOWN        0xFF

/* Frame-Sample-Control-Register: (rw) */
#define S0_SAMPL_INFO_MASK     0x0000000F  /* Abtastwert fuer Info2/4 */
#define S0_SAMPL_ANYSIG_MASK   0x000000F0  /* Abtastwert fuer AnySignal */
#define S0_GOOD_FRAME_MASK     0x00000F00  /* Framesanzahl zum Sync. */
#define S0_BAD_FRAME_MASK      0x0000F000  /* Framesanzahl zum Verlieren der Sync. */
#define S0_LOST_FRAME_MASK     0x003F0000  /* Framesanzahl zum Resynchr. */
#define S0_SAMPL_INFO_POS      0           /* Bit position */
#define S0_SAMPL_ANYSIG_POS    4
#define S0_GOOD_FRAME_POS      8
#define S0_BAD_FRAME_POS       12
#define S0_LOST_FRAME_POS      16

/* Transmit-Control-Register: (rw) */
#define S0_LOOP_BACK           0x00000001  /* 1: Loopback-Modus fuer B- und D-Kanal */
#define S0_PRIO_CLASS          0x00000002  /* 0/1: high/low Priotitaet */
#define S0_NT_MODE             0x00000004  /* 0: TE-Mode / 1: NT-Mode */
#define S0_PCM_FSC             0x00000008  /* 0: sync auf externen S0Takt / 1: kein Sync auf externen S0-Takt */
#define S0_INT_EXT_FSC         0x00000010  /* 0: lokaler Takt / 1: extern 8kHz-FSC */
#define S0_LOOP_BACK_POS       0           /* Bit position */
#define S0_PRIO_CLASS_POS      1

/* Command-Status-Register: (rw) */
#define S0_L1_ACT_REQ          0x00000001  /* 1: Anforderung zum D-Kanalaufbau */
#define S0_L1_DEACT_REQ        0x00000002  /* 1: Anforderung zum D-Kanalabbau */
#define S0_L1_TIMEOUT_REQ      0x00000004  /* 1: Timeout-Übergang G4 -> G1 anfordern */
#define S0_L1_INT              0x08000000  /* 1: L1-Interrupt gesetzt, autom. zueckgesetzt */
#define S0_L1_STATE_MASK       0xF0000000  /* L1 Status */
#define S0_L1_ACT_REQ_POS      0
#define S0_L1_DEACT_REQ_POS    1
#define S0_L1_INT_POS          27
#define S0_L1_STATE_POS        28

/* DECT-Config-Register: (rw) */
#define S0_DECT_FSC            0x01        /* 1: FCS zum DECT-Modul durchschalten */
#define S0_DECT_RESET          0x02        /* 1: DECT-Modul aktivieren */
#define S0_DCM_RESET           0x04        /* 1: DCM-Modul aktivieren */
#define S0_DCM_LOCKED          0x08        /* read only, 1: DCM ist korrekt initialisiert */

