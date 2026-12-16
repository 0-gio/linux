/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_isac.h 1.5 2004/04/01 10:52:25Z strevisany Exp $
 *
 * $Log: blk_isac.h $
 * Revision 1.5  2004/04/01 10:52:25Z  strevisany
 * Revision 1.4  2004/02/24 11:46:54Z  NPansch
 * - NP: überflüssige ISAC_-Konstanten entfernt
 * Revision 1.3  2004/02/20 10:42:45Z  strevisany
 * Revision 1.2  2004/02/12 10:57:34Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.7  2003/06/16 10:09:40Z  NPansch
 * - NP: Hardware-Loopback-Steuerung (über Manufacturer) ergänzt
 * Revision 1.6  2001/02/01 14:21:52Z  NPansch
 * - NP: ISAC-SX workaround Synchronisierung
 * Revision 1.5  2000/09/19 10:59:08Z  NPansch
 * - NP: SBC-Indication 0x05 (DR6_IND) wie DR_IND behandeln
 * Revision 1.4  2000/08/25 10:51:15Z  NPansch
 * - NP: Bugfix ISAC-SX: SBC-Indications 0x05 und 0x09 mit
 *       Reset-Kommando behandlen
 * Revision 1.3  2000/08/04 09:21:43Z  NPansch
 * - NP: Umbau / Ergänzungen für F!C PCI II
 * Revision 1.2  1999/09/10 11:04:27Z  NPansch
 * - NP: Layer1 reset state ergänzt
 * Revision 1.1  1999/08/06 13:31:53Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

#ifndef _BLK_ISAC_H
#define _BLK_ISAC_H

extern unsigned int L1State;

/*---------------------------------------------------------------------------*\
 * Prototypen für D-Kanal-Hardware-Abstraktionsschicht
\*---------------------------------------------------------------------------*/ 
void          ISACSX_Init(void);
void          ISACSX_ResetTransmitter(unsigned int);
void          ISACSX_ResetReceiver(unsigned int);
void          ISACSX_SendFifo(unsigned int);
void          ISACSX_SendFifoFrameEnd(unsigned int);
void          ISACSX_ReleaseRFifo(unsigned int);
void          ISACSX_SendCICommand(unsigned int Cmd);
unsigned char ISACSX_GetCIIndication(void);
unsigned int  ISACSX_RxCount(unsigned int);
unsigned int  ISACSX_FrameValid(unsigned char RxStatus);
unsigned char ISACSX_IRStatus(unsigned int Chan);

void ISACSX_SelectSlot(unsigned int Chan, unsigned int Slot);
void ISACSX_Setmode(unsigned int Chan, unsigned int Protocol, unsigned int IdleFlags);

#if defined(NT_MODE)
void ISACSX_SetDataStrobe(void);
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define FSK_WORKAROUND_D
#if defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B) 
#define IPAC_V23_MODE_OFF   0
#define IPAC_V23_MODE_D     1
#define IPAC_V23_MODE_B     2
extern volatile unsigned int IPAC_V23_Mode; 
void Write_V23Byte(unsigned char pcm);
void SwitchIPAC_toV23(unsigned int V23_Mode);
#endif /*--- #if defined(FSK_WORKAROUND_D) || defined(FSK_WORKAROUND_B) ---*/ 

/*---------------------------------------------------------------------------*\
 * Register-Zugriff
\*---------------------------------------------------------------------------*/

#define ISACSX_DFIFO_SIZE      32
#define ISACSX_BFIFO_SIZE      64

unsigned char Block_ReadISACSX(unsigned int Reg);
void          Block_WriteISACSX(unsigned int Reg, unsigned int Data);

/*---------------------------------------------------------------------------*\
 * Register
\*---------------------------------------------------------------------------*/
                                           /* ISAC-SX */
#define ISACSX_DFIFO      0x00
#define ISACSX_ISTAD      0x20
#define ISACSX_MASKD      0x20
#define ISACSX_CMDRD      0x21
#define ISACSX_STAR       0x21
#define ISACSX_MODED      0x22
#define ISACSX_EXMD1      0x23
#define ISACSX_TIMR1      0x24
#define ISACSX_RBCLD      0x26
#define ISACSX_RBCHD      0x27
#define ISACSX_TMD        0x29
#define ISACSX_CIR0       0x2E
#define ISACSX_CIX0       0x2E
#define ISACSX_TRCONF0    0x30
#define ISACSX_TRCONF2    0x32
#define ISACSX_TR_STA     0x33
#define ISACSX_ISTATR     0x38
#define ISACSX_MASKTR     0x39
#define ISACSX_TRMODE     0x3A
#define ISACSX_ACFG1      0x3C
#define ISACSX_ACFG2      0x3D
#define ISACSX_AOE        0x3E
#define ISACSX_ATX        0x3F
#define ISACSX_CDA10      0x40
#define ISACSX_CDA11      0x41
#define ISACSX_CDA20      0x42
#define ISACSX_CDA21      0x43
#define ISACSX_CDA_TSDP10 0x44
#define ISACSX_CDA_TSDP11 0x45
#define ISACSX_CDA_TSDP20 0x46
#define ISACSX_CDA_TSDP21 0x47
#define ISACSX_BCHA_TSDP_BC1 0x48
#define ISACSX_BCHA_TSDP_BC2 0x49
#define ISACSX_BCHB_TSDP_BC1 0x4A
#define ISACSX_BCHB_TSDP_BC2 0x4B
#define ISACSX_BCHx_TSDP_BC1(Chan) ((Chan == 0) ?  ISACSX_BCHA_TSDP_BC1 : ISACSX_BCHB_TSDP_BC1)
#define ISACSX_TR_TSDP_BC1   0x4C
#define ISACSX_TR_TSDP_BC2   0x4D
#define ISACSX_CDA1_CR    0x4E
#define ISACSX_CDA2_CR    0x4F
#define ISACSX_TR_CR      0x50
#define ISACSX_BCHx_CR(Chan)  ((Chan == 0) ?  0x51 : 0x52)
#define ISACSX_DCI_CR     0x53
#define ISACSX_MON_CR     0x54
#define ISACSX_SDS1_CR    0x55
#define ISACSX_SDS2_CR    0x56
#define ISACSX_IOM_CR     0x57
#define ISACSX_SDS_CONF   0x5A
#define ISACSX_ISTA       0x60
#define ISACSX_MASK       0x60
#define ISACSX_AUXI       0x61
#define ISACSX_AUXM       0x61
#define ISACSX_MODE2      0x63
#define ISACSX_SRES       0x64
#define ISACSX_TIMR2      0x65
#define ISACSX_ISTAB_A    0x70
#define ISACSX_MASKBA     0x70
#define ISACSX_ISTAB_B    0x80
#define ISACSX_MASKBB     0x80
#define ISACSX_TMB_A      0x79
#define ISACSX_TMB_B      0x89
#define ISACSX_TMBx(Chan) ((Chan == 0) ?  0x79 : 0x89)
#define ISACSX_BFIFO_A    0x7A
#define ISACSX_BFIFO_B    0x8A


/*-------------------------------------------------------------------------------------*\
    IOM Handler (Timeslots, Data Prot Selection ) 
\*-------------------------------------------------------------------------------------*/

#define CDA_TSDP10_DPS      0x80
#define CDA_TSDP10_TSS      0x1F

#define CDA_TSDP11_DPS      0x80
#define CDA_TSDP11_TSS      0x1F

#define CDA_TSDP20_DPS      0x80
#define CDA_TSDP20_TSS      0x1F

#define CDA_TSDP21_DPS      0x80
#define CDA_TSDP21_TSS      0x1F

#define BCHA_TSDP_BC1_DPS   0x80
#define BCHA_TSDP_BC1_TSS   0x1F

#define BCHA_TSDP_BC2_DPS   0x80
#define BCHA_TSDP_BC2_TSS   0x1F

#define BCHB_TSDP_BC1_DPS   0x80
#define BCHB_TSDP_BC1_TSS   0x1F

#define BCHB_TSDP_BC2_DPS   0x80
#define BCHB_TSDP_BC2_TSS   0x1F

#define TR_TSDP_BC1_DPS   0x80
#define TR_TSDP_BC1_TSS   0x1F

#define TR_TSDP_BC2_DPS   0x80
#define TR_TSDP_BC2_TSS   0x1F

/*-------------------------------------------------------------------------------------*\
    IOM-Handler (Control Registers, Synchronus Transfer, Interrupt Control), 
    MONITOR Handler
\*-------------------------------------------------------------------------------------*/
#define CDA1_CR_EN_TBM  0x20
#define CDA1_CR_EN_I1   0x10
#define CDA1_CR_EN_I0   0x08
#define CDA1_CR_EN_O1   0x04
#define CDA1_CR_EN_O0   0x02
#define CDA1_CR_EN_SWAP 0x01

#define CDA2_CR_EN_TBM  0x20
#define CDA2_CR_EN_I1   0x10
#define CDA2_CR_EN_I0   0x08
#define CDA2_CR_EN_O1   0x04
#define CDA2_CR_EN_O0   0x02
#define CDA2_CR_EN_SWAP 0x01

#define TR_CR_EN_D    0x80
#define TR_CR_EN_B2R  0x40
#define TR_CR_EN_B1R  0x20
#define TR_CR_EN_B2X  0x10
#define TR_CR_EN_B1X  0x08
#define TR_CR_CS2     0x04
#define TR_CR_CS1     0x02
#define TR_CR_CS0     0x01

#define BCHx_CR_DPS_D   0x80
#define BCHx_CR_EN_D    0x20
#define BCHx_CR_EN_BC2  0x10
#define BCHx_CR_EN_BC1  0x08
#define BCHx_CR_CS2     0x04
#define BCHx_CR_CS1     0x02
#define BCHx_CR_CS0     0x01

/*--- command/indication channel ---*/
#define CIX0_RSS               0x80
#define CIX0_BAC               0x40

#define CIC_DR_IND             0x00
#define CIC_RES_IND            0x01
#define CIC_SD_IND             0x02
#define CIC_DIS_IND            0x03
#define CIC_RSY_IND            0x04
#define CIC_DR6_IND            0x05
#define CIC_EI_IND             0x06
#define CIC_PU_IND             0x07
#define CIC_AR_IND             0x08
#define CIC_UNKNOWN9_IND       0x09
#define CIC_TI_IND             0x0a
#define CIC_ATI_IND            0x0b
#define CIC_AI8_IND            0x0c
#define CIC_AI10_IND           0x0d
#define CIC_DID_IND            0x0f

#define CIC_TIM_CMD            0x00
#define CIC_RS_CMD             0x01
#define CIC_SSZ_CMD            0x02
#define CIC_SCZ_CMD            0x04
#define CIC_AR8_CMD            0x08
#define CIC_AR10_CMD           0x09
#define CIC_ARL_CMD            0x0a
#define CIC_DIU_CMD            0x0f

/* aliases for NT-mode */
#define CIC_TIM_IND            CIC_DR_IND 
#define CIC_AI_IND             CIC_AI8_IND
#define CIC_DI_IND             CIC_DID_IND
#define CIC_DR_CMD             CIC_TIM_CMD
#define CIC_AR_CMD             CIC_AR8_CMD
#define CIC_DC_CMD             CIC_DIU_CMD

#ifdef WATCHDOG
  #define CIX0_TIM             ((CIC_TIM_CMD << 2) | CIX0_RSS | CIX0_BAC)
  #define CIX0_RS              ((CIC_RS_CMD << 2)  | CIX0_RSS | CIX0_BAC)
  #define CIX0_SSZ             ((CIC_SSZ_CMD << 2) | CIX0_RSS | CIX0_BAC)
  #define CIX0_SCZ             ((CIC_SCZ_CMD << 2) | CIX0_RSS | CIX0_BAC)
  #define CIX0_AR8             ((CIC_AR8_CMD << 2) | CIX0_RSS | CIX0_BAC)
  #define CIX0_AR10            ((CIC_AR10_CMD << 2)| CIX0_RSS | CIX0_BAC)
  #define CIX0_ARL             ((CIC_ARL_CMD << 2) | CIX0_RSS | CIX0_BAC)
  #define CIX0_DIU             ((CIC_DIU_CMD << 2) | CIX0_RSS | CIX0_BAC)
#else
  #define CIX0_TIM             ((CIC_TIM_CMD << 2) | CIX0_BAC)
  #define CIX0_RS              ((CIC_RS_CMD << 2)  | CIX0_BAC)
  #define CIX0_SSZ             ((CIC_SSZ_CMD << 2) | CIX0_BAC)
  #define CIX0_SCZ             ((CIC_SCZ_CMD << 2) | CIX0_BAC)
  #define CIX0_AR8             ((CIC_AR8_CMD << 2) | CIX0_BAC)
  #define CIX0_AR10            ((CIC_AR10_CMD << 2)| CIX0_BAC)
  #define CIX0_ARL             ((CIC_ARL_CMD << 2) | CIX0_BAC)
  #define CIX0_DIU             ((CIC_DIU_CMD << 2) | CIX0_BAC)
#endif

/*---------------------------------------------------------------------------*\
 * Register-Flags (ISAC-SX)
\*---------------------------------------------------------------------------*/

/*--- interrupt d-status register (r) ---*/
#define ISACSX_ISTAD_RME       0x80
#define ISACSX_ISTAD_RPF       0x40
#define ISACSX_ISTAD_RFO       0x20
#define ISACSX_ISTAD_XPR       0x10
#define ISACSX_ISTAD_XMR       0x08
#define ISACSX_ISTAD_XDU       0x04

/*--- interrupt d-mask register (w) ---*/
#define ISACSX_MASKD_RME       0x80
#define ISACSX_MASKD_RPF       0x40
#define ISACSX_MASKD_RFO       0x20
#define ISACSX_MASKD_XPR       0x10
#define ISACSX_MASKD_XMR       0x08
#define ISACSX_MASKD_XDU       0x04

/*--- command register (rw) ---*/
#define ISACSX_STARD_XFW       0x40

/*--- command register (rw) ---*/
#define ISACSX_CMDRD_RMC       0x80
#define ISACSX_CMDRD_RRES      0x40
#define ISACSX_CMDRD_STI       0x10
#define ISACSX_CMDRD_XTF       0x08
#define ISACSX_CMDRD_XME       0x02
#define ISACSX_CMDRD_XRES      0x01

/*--- mode register (rw) ---*/
#define ISACSX_MODED_MDS2      0x80
#define ISACSX_MODED_MDS1      0x40
#define ISACSX_MODED_MDS0      0x20
#define ISACSX_MODED_RAC       0x08
#define ISACSX_MODED_DIM2      0x04
#define ISACSX_MODED_DIM1      0x02
#define ISACSX_MODED_DIM0      0x01

#define ISACSX_EXMD1_ITF       0x01

/*---  receive status register (rw) ---*/
#define ISACSX_RSTAD_VFR       0x80
#define ISACSX_RSTAD_RDO       0x40
#define ISACSX_RSTAD_CRC       0x20
#define ISACSX_RSTAD_RAB       0x10
#define ISACSX_RSTAD_SA1       0x08
#define ISACSX_RSTAD_SA0       0x04
#define ISACSX_RSTAD_CR        0x02
#define ISACSX_RSTAD_TEI       0x01

/*---  command/indication channel (w) ---*/
#define ISACSX_CIX0_TBA2       0x08
#define ISACSX_CIX0_TBA1       0x04
#define ISACSX_CIX0_TBA0       0x02
#define ISACSX_CIX0_BAC        0x01

#define ISACSX_CIX0_TIM        ((CIC_TIM_CMD << 4) | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_RS         ((CIC_RS_CMD << 4)  | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_SSZ        ((CIC_SSZ_CMD << 4) | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_SCZ        ((CIC_SCZ_CMD << 4) | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_AR8        ((CIC_AR8_CMD << 4) | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_AR10       ((CIC_AR10_CMD << 4)| ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_ARL        ((CIC_ARL_CMD << 4) | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)
#define ISACSX_CIX0_DIU        ((CIC_DIU_CMD << 4) | ISACSX_CIX0_TBA2 | ISACSX_CIX0_TBA1 | ISACSX_CIX0_TBA0 | ISACSX_CIX0_BAC)

/*--- control register control data access (rw) ---*/
#define ISACSX_CDA1_CR_EN_TBM  0x20
#define ISACSX_CDA1_CR_EN_I1   0x10
#define ISACSX_CDA1_CR_EN_I0   0x08
#define ISACSX_CDA1_CR_EN_O1   0x04
#define ISACSX_CDA1_CR_EN_O0   0x02
#define ISACSX_CDA1_CR_SWAP    0x01

#define ISACSX_CDA2_CR_EN_TBM  0x20
#define ISACSX_CDA2_CR_EN_I1   0x10
#define ISACSX_CDA2_CR_EN_I0   0x08
#define ISACSX_CDA2_CR_EN_O1   0x04
#define ISACSX_CDA2_CR_EN_O0   0x02
#define ISACSX_CDA2_CR_SWAP    0x01

/*--- control register DCI (rw) ---*/
#define ISACSX_DCI_CR_DPS_CI1  0x80
#define ISACSX_DCI_CR_EN_CI1   0x40
#define ISACSX_DCI_CR_EN_D     0x20
#define ISACSX_DCI_CR_EN_B2    0x10
#define ISACSX_DCI_CR_EN_B1    0x08
#define ISACSX_DCI_CR_CS2      0x04
#define ISACSX_DCI_CR_CS1      0x02
#define ISACSX_DCI_CR_CS0      0x01

/*--- control register IOM (rw) ---*/
#define ISACSX_IOM_CR_CI_CS    0x20
#define ISACSX_IOM_CR_EN_BCL   0x08
#define ISACSX_IOM_CR_DIS_OD   0x02
#define ISACSX_IOM_CR_DIS_IOM  0x01

/*--- control register IOM (rw) ---*/
#define ISACSX_SDS_CONF_DIOM_SDS 0x04
#define ISACSX_SDS_CONF_SDS2_BCL 0x02
#define ISACSX_SDS_CONF_SDS1_BCL 0x01

/*--- general interrupt status register (r) ---*/
#define ISACSX_ISTA_ICA        0x80
#define ISACSX_ISTA_ICB        0x40
#define ISACSX_ISTA_CIC        0x10
#define ISACSX_ISTA_AUX        0x08
#define ISACSX_ISTA_TRAN       0x04
#define ISACSX_ISTA_ICD        0x01

/*--- general interrupt mask register (w) ---*/
#define ISACSX_MASK_ICA        0x80
#define ISACSX_MASK_ICB        0x40
#define ISACSX_MASK_CIC        0x10
#define ISACSX_MASK_AUX        0x08
#define ISACSX_MASK_TRAN       0x04
#define ISACSX_MASK_ICD        0x01

/*--- transceiver status register ---*/
#define ISACSX_TR_STA_RINF     0xC0
#define ISACSX_TR_STA_FSYN     0x04
#define ISACSX_TR_STA_LD       0x01

/*--- transceiver interrupt status register (r) ---*/
#define ISACSX_ISTATR_LD       0x08

/*--- transceiver interrupt mask register (w) ---*/
#define ISACSX_MASKTR_LD       0x08

/*--- transceiver mode register (w) ---*/
#define ISACSX_TRMODE_MODE2       0x04
#define ISACSX_TRMODE_MODE1       0x02
#define ISACSX_TRMODE_MODE0       0x01

/*--- aux interrupt status register (r) ---*/
#define ISACSX_AUXI_TIN2       0x08

/*--- aux interrupt mask register (w) ---*/
#define ISACSX_AUXM_TIN2       0x08

/*--- timer 2 register (rw) ---*/
#define ISACSX_SRES_RES_CI     0x80
#define ISACSX_SRES_RES_DCH    0x08
#define ISACSX_SRES_RES_IOM    0x04
#define ISACSX_SRES_RES_TR     0x02

/*--- timer 2 register (rw) ---*/
#define ISACSX_TIMR2_TMD       0x80

/*---------------------------------------------------------------------------*\
 * layer 1 states
\*---------------------------------------------------------------------------*/ 
#define L1STATE_RS             0x00
#define L1STATE_F3             0x01
#define L1STATE_F3_PEND        0x81
#define L1STATE_F5F8           0x02
#define L1STATE_F5F8_PEND      0x82
#define L1STATE_F6             0x03
#define L1STATE_F7             0x04
#define L1STATE_F7_PEND        0x84

#define L1STATE_G1             0x05
#define L1STATE_G2             0x06
#define L1STATE_G2_LOST        0x07
#define L1STATE_G3             0x08
#define L1STATE_G4             0x09
#define L1STATE_G4_PEND        0x89

#define L1STATE_PEND_MASK      0x80    /* ausmaskieren aller pending-states */

#endif /* _BLK_ISAC_H */
