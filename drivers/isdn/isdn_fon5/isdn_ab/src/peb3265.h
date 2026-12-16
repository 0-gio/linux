/*---------------------------------------------------------------------------*\
 *
 * PEB3265 defines
 *
 * $Id: peb3265.h 1.21 2005/03/14 12:49:28Z strevisany Exp $
 *
 * $Log: peb3265.h $
 * Revision 1.21  2005/03/14 12:49:28Z  strevisany
 * Revision 1.20  2005/03/07 10:20:46Z  strevisany
 * Revision 1.19  2005/01/28 14:39:00Z  strevisany
 * Revision 1.18  2004/09/13 08:54:36Z  strevisany
 * Revision 1.17  2004/09/10 20:11:35Z  strevisany
 * - CLIP-Power-WA fuer Diskrete SLIC's nur bei ARM und Duslic
 * Revision 1.16  2004/08/20 11:12:30Z  strevisany
 * Revision 1.15  2004/06/22 15:40:55Z  strevisany
 * - LEC bei linux mit 2100Hz detector 8ms aktiviert
 * Revision 1.14  2004/05/14 14:35:43Z  strevisany
 * Revision 1.13  2004/05/07 11:30:17Z  strevisany
 * Revision 1.12  2004/05/03 14:17:15Z  strevisany
 * Revision 1.11  2004/04/28 09:58:52Z  strevisany
 * - POTS-Slic dazu
 * Revision 1.10  2004/02/12 11:11:40Z  strevisany
 * Revision 1.9  2004/02/10 16:04:04Z  strevisany
 * Revision 1.8  2003/06/30 12:47:09Z  strevisany
 * - CLIP Offhook nacht ETS 300659-2 implementiert
 * Revision 1.7  2003/04/25 10:29:00Z  strevisany
 * Revision 1.6  2002/11/15 12:18:30Z  strevisany
 * Revision 1.5  2001/09/25 10:18:22Z  strevisany
 * Revision 1.4  2001/08/15 11:42:35Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
 * Revision 1.3  2001/01/22 10:13:18Z  Strevisany
 * Levelmeter Funktion fuer Babyfone
 * Revision 1.1  2000/11/07 13:37:43Z  Strevisany
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef _PEB3265_H_
#define _PEB3265_H_

#if defined(_USE_DUSLIC_)
#if !defined(NO_PEB3265_STRUCT)
    #if defined(__linux__)
        #define __linux_packed__ __attribute__ ((packed))
    #else
        #define __linux_packed__
    #endif
    #if !defined(ARM)
        #if defined(_M_I86)
            #pragma warning(disable:4214)
        #endif
        #if !defined(__packed)
            #define __packed
        #endif
        #pragma pack(1)
    #endif /*--- #if !defined(ARM) ---*/
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define UNION_START(Name)   __packed union _##Name { \
                                unsigned char Reg; \
                                __packed struct _##Name##_Bits {
#define UNION_END(Name)         } Bits __linux_packed__; \
                            } Name __linux_packed__;


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define DUSLIC_ADR_SHIFT            3
#define DUSLIC_ADR_MASK             0x07
#define DUSLIC_ADR(Slot)            (((Slot) & DUSLIC_ADR_MASK) << DUSLIC_ADR_SHIFT)
#define DUSLIC_READ                 0x80
#define DUSLIC_RESET                0x40
#define DUSLIC_RESETx               0x41
#define DUSLIC_RESYNCPCM            0x42
#define DUSLIC_SOP                  0x44
#define DUSLIC_COP                  0x45
#define DUSLIC_POP                  0x46

#define DUSLIC_CIDD_PDH(Slot)       ((unsigned char)(0x00 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_RINGPAUSE(Slot) ((unsigned char)(0x01 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_ACTIVE(Slot)    ((unsigned char)(0x02 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_RESERVED(Slot)  ((unsigned char)(0x03 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_GND_START(Slot) ((unsigned char)(0x04 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_RING(Slot)      ((unsigned char)(0x05 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_ACT_METER(Slot) ((unsigned char)(0x06 | DUSLIC_ADR(Slot)))
#define DUSLIC_CIDD_PDRx(Slot)      ((unsigned char)(0x07 | DUSLIC_ADR(Slot)))

#define DUSLIC_CMD_RESET(Slot)      ((unsigned char)(DUSLIC_RESET | DUSLIC_ADR(Slot)))
#define DUSLIC_CMD_RESETx(Slot)     ((unsigned char)(DUSLIC_RESETx | DUSLIC_ADR(Slot)))
#define DUSLIC_CMD_RESYNCPCM(Slot)  ((unsigned char)(DUSLIC_RESYNCPCM | DUSLIC_ADR(Slot)))
#define DUSLIC_SOP_READ(Slot)       ((unsigned char)(DUSLIC_READ | DUSLIC_SOP | DUSLIC_ADR(Slot)))
#define DUSLIC_SOP_WRITE(Slot)      ((unsigned char)(DUSLIC_SOP | DUSLIC_ADR(Slot)))
#define DUSLIC_COP_READ(Slot)       ((unsigned char)(DUSLIC_READ | DUSLIC_COP | DUSLIC_ADR(Slot)))
#define DUSLIC_COP_WRITE(Slot)      ((unsigned char)(DUSLIC_COP | DUSLIC_ADR(Slot)))
#define DUSLIC_POP_READ(Slot)       ((unsigned char)(DUSLIC_READ | DUSLIC_POP | DUSLIC_ADR(Slot)))
#define DUSLIC_POP_WRITE(Slot)      ((unsigned char)(DUSLIC_POP | DUSLIC_ADR(Slot)))

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define COP_TH1         0x00 
#define COP_TH2         0x08 
#define COP_TH3         0x10 
#define COP_FRR         0x18 
#define COP_FRX         0x20 
#define COP_AR          0x28 
#define COP_AX          0x30 
#define COP_PTG1        0x38 
#define COP_PTG2        0x40 
#define COP_LPR         0x48 
#define COP_LPX         0x50 
#define COP_TTX         0x58 
#define COP_IM1         0x60 
#define COP_IM2         0x68 
#define COP_RINGF       0x70 
#define COP_RAMPF       0x78 
#define COP_DCF         0x80 
#define COP_HF          0x88 
#define COP_TPF         0x90 
#define COP_RESERVED    0x98 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define SOP_REVISION    0x00 
#define SOP_CHIPID1     0x01 
#define SOP_CHIPID2     0x02 
#define SOP_CHIPID3     0x03 
#define SOP_FUSE1       0x04 
#define SOP_PCMC1       0x05 
#define SOP_XCR         0x06 
#define SOP_INTREG1     0x07 
#define SOP_INTREG2     0x08 
#define SOP_INTREG3     0x09 
#define SOP_INTREG4     0x0A 
#define SOP_CHKR1       0x0B 
#define SOP_CHKR2       0x0C 
#define SOP_LMRES1      0x0D 
#define SOP_LMRES2      0x0E 
#define SOP_FUSE2       0x0F 
#define SOP_FUSE3       0x10 
#define SOP_MASK        0x11 
#define SOP_IOCTL1      0x12 
#define SOP_IOCTL2      0x13 
#define SOP_IOCTL3      0x14 
#define SOP_BCR1        0x15 
#define SOP_BCR2        0x16 
#define SOP_BCR3        0x17 
#define SOP_BCR4        0x18 
#define SOP_BCR5        0x19 
#define SOP_DSCR        0x1A 
#define SOP_RESERVED    0x1B 
#define SOP_LMCR1       0x1C 
#define SOP_LMCR2       0x1D 
#define SOP_LMCR3       0x1E 
#define SOP_OFR1        0x1F 
#define SOP_OFR2        0x20 
#define SOP_PCMR1       0x21 
#define SOP_PCMR2       0x22 
#define SOP_PCMR3       0x23 
#define SOP_PCMR4       0x24 
#define SOP_PCMX1       0x25 
#define SOP_PCMX2       0x26 
#define SOP_PCMX3       0x27 
#define SOP_PCMX4       0x28 
#define SOP_TSTR1       0x29 
#define SOP_TSTR2       0x2A 
#define SOP_TSTR3       0x2B 
#define SOP_TSTR4       0x2C 
#define SOP_TSTR5       0x2D 

#define SOP_INTREG1_SYNC_FAIL   0x01
#define SOP_INTREG1_OTEMP       0x02
#define SOP_INTREG1_VRTLIM      0x04
#define SOP_INTREG1_ICON        0x08
#define SOP_INTREG1_GNKP        0x10
#define SOP_INTREG1_GNDK        0x20
#define SOP_INTREG1_HOOK        0x40
#define SOP_INTREG1_INT_CH      0x80

#define SOP_INTREG2_IO_DU       0x0f
#define SOP_INTREG2_IO1         0x01
#define SOP_INTREG2_IO2         0x02
#define SOP_INTREG2_IO3         0x03
#define SOP_INTREG2_IO4         0x04
#define SOP_INTREG2_LM_OK       0x10
#define SOP_INTREG2_RSTAT       0x20
#define SOP_INTREG2_READY       0x40
#define SOP_INTREG2_LM_THRES    0x80

#define SOP_INTREG3_UTDX_OK     0x01
#define SOP_INTREG3_UTDR_OK     0x02
#define SOP_INTREG3_DTMF_KEY    0x7C
#define SOP_INTREG3_DTMF_OK     0x80

#define SOP_INTREG4_CIS_ACT     0x01
#define SOP_INTREG4_CIS_REQ     0x02
#define SOP_INTREG4_CIS_BUF     0x04
#define SOP_INTREG4_CIS_BOF     0x08
#define SOP_INTREG4_EDSP_FAIL   0x80

__packed struct _peb3265_sop {
    unsigned char Revision;   /*--- 0x00 REVISION Revision Number (read-only) ---*/
    unsigned char ChipID1;    /*--- 0x01 CHIPID 1 Chip Identification 1 (read-only) ---*/
    unsigned char ChipID2;    /*--- 0x02 CHIPID 2 Chip Identification 2 (read-only) ---*/
    unsigned char ChipID3;    /*--- 0x03 CHIPID 3 Chip Identification 3 (read-only) ---*/
    unsigned char Fuse1;      /*--- 0x04 FUSE1 Fuse Register 1 ---*/

    /*--- 0x05 PCMC1 PCM Configuration Register 1 ---*/
    UNION_START(PCMC1)
        unsigned char PCMO        : 3;
        unsigned char SHIFT       : 1;
        unsigned char NO_DRIVE_0  : 1;
        unsigned char R_SLOPE     : 1;
        unsigned char X_SLOPE     : 1;
        unsigned char DBL_CLK     : 1;
    UNION_END(PCMC1)

    /*--- 0x06 XCR Extended Configuration Register ---*/
    UNION_START(XCR)
        unsigned char Null        : 5;
        unsigned char PLL_LOOP    : 1;
        unsigned char ASYNCH_R    : 1;
        unsigned char EDSP_EN     : 1;
    UNION_END(XCR)

    /*--- 0x07 INTREG1 Interrupt Register 1 (read-only) ---*/
    UNION_START(INTREG1)
        unsigned char SYNC_FAIL   : 1;
        unsigned char OTEMP       : 1;
        unsigned char VRTLIM      : 1;
        unsigned char ICON        : 1;
        unsigned char GNKP        : 1;
        unsigned char GNDK        : 1;
        unsigned char HOOK        : 1;
        unsigned char INT_CH      : 1;
    UNION_END(INTREG1)

    /*--- 0x08 INTREG2 Interrupt Register 2 (read-only) ---*/
    UNION_START(INTREG2)
        unsigned char IO_DU       : 4;
        unsigned char LM_OK       : 1;
        unsigned char RSTAT       : 1;
        unsigned char READY       : 1;
        unsigned char LM_THRES    : 1;
    UNION_END(INTREG2)

    /*--- 0x09 INTREG3 Interrupt Register 3 (read-only) ---*/
    UNION_START(INTREG3)
        unsigned char UTDX_OK     : 1;
        unsigned char UTDR_OK     : 1;
        unsigned char DTMF_KEY    : 5;
        unsigned char DTMF_OK     : 1;
    UNION_END(INTREG3)

    /*--- 0x0A INTREG4 Interrupt Register 4 (read-only) ---*/
    UNION_START(INTREG4)
        unsigned char CIS_ACT     : 1;
        unsigned char CIS_REQ     : 1;
        unsigned char CIS_BUF     : 1;
        unsigned char CIS_BOF     : 1;
        unsigned char Null        : 3;
        unsigned char EDSP_FAIL   : 1;
    UNION_END(INTREG4)

    /*--- 0x0B CHKR1 Checksum Register 1 (High Byte) (read-only) ---*/
    UNION_START(CHKR1)
        unsigned char CHKSUM_H    : 7;
        unsigned char SUM_OK      : 1;
    UNION_END(CHKR1)

    unsigned char CHKR2;      /*--- 0x0C CHKR2 Checksum Register 2 (Low Byte) (read-only) ---*/
    unsigned char LMRES1;     /*--- 0x0D LMRES1 Level Metering Result 1 (High Byte) (read-only) ---*/
    unsigned char LMRES2;     /*--- 0x0E LMRES2 Level Metering Result 2 (Low Byte) (read-only) ---*/
    unsigned char FUSE2;      /*--- 0x0F FUSE2 Fuse Register 2 ---*/
    unsigned char FUSE3;      /*--- 0x10 FUSE3 Fuse Register 3 ---*/

    /*--- 0x11 MASK Mask Register ---*/
    UNION_START(MASK)
        unsigned char SYNC_M      : 1;
        unsigned char OTEMP_M     : 1;
        unsigned char VRTLIM_M    : 1;
        unsigned char ICON_M      : 1;
        unsigned char GNKP_M      : 1;
        unsigned char GNDK_M      : 1;
        unsigned char HOOK_M      : 1;
        unsigned char READY_M     : 1;
    UNION_END(MASK)


    /*--- 0x12 IOCTL1 IO Control Register 1 ---*/
    UNION_START(IOCTL1)
        unsigned char IO_M        : 4;
        unsigned char IO_INEN     : 4;
    UNION_END(IOCTL1)

    /*--- 0x13 IOCTL2 IO Control Register 2 ---*/
    UNION_START(IOCTL2)
        unsigned char IO_DD       : 4;
        unsigned char IO_OEN      : 4;
    UNION_END(IOCTL2)

    /*--- 0x14 IOCTL3 IO Control Register 3 ---*/
    UNION_START(IOCTL3)
        unsigned char DUP_IO      : 4;
        unsigned char DUP         : 4;
    UNION_END(IOCTL3)

    /*--- 0x15 BCR1 Basic Configuration Register 1 ---*/
    UNION_START(BCR1)
        unsigned char SEL_SLIC   : 2;
        unsigned char ACTL       : 1;
        unsigned char ACTR       : 1;
        unsigned char REVPOL     : 1;
        unsigned char SLEEP_EN   : 1;
        unsigned char HIT        : 1;
        unsigned char HIR        : 1;
    UNION_END(BCR1)

    /*--- 0x16 BCR2 Basic Configuration Register 2 ---*/
    UNION_START(BCR2)
        unsigned char PDOT_DIS   : 1;
        unsigned char UTDX_SRC   : 1;
        unsigned char AC_XGAIN   : 1;
        unsigned char HIM_AN     : 1;
        unsigned char TTX_12K    : 1;
        unsigned char TTX_DIS    : 1;
        unsigned char SOFT_DIS   : 1;
        unsigned char REXT_EN    : 1;
    UNION_END(BCR2)

    /*--- 0x17 BCR3 Basic Configuration Register 3 ---*/
    UNION_START(BCR3)
        unsigned char CRAM_EN    : 1;
        unsigned char LPRX_CR    : 1;
        unsigned char CONF_EN    : 1;
        unsigned char CONFX_EN   : 1;
        unsigned char PCMX_EN    : 1;
        unsigned char PCM16K     : 1;
        unsigned char LIN        : 1;
        unsigned char MU_LAW     : 1;
    UNION_END(BCR3)

    /*--- 0x18 BCR4 Basic Configuration Register 4 ---*/
    UNION_START(BCR4)
        unsigned char HPR_DIS    : 1;
        unsigned char HPX_DIS    : 1;
        unsigned char FRR_DIS    : 1;
        unsigned char FRX_DIS    : 1;
        unsigned char AR_DIS     : 1;
        unsigned char AX_DIS     : 1;
        unsigned char IM_DIS     : 1;
        unsigned char TH_DIS     : 1;
    UNION_END(BCR4)

    /*--- 0x19 BCR5 Basic Configuration Register 5 ---*/
    UNION_START(BCR5)
        unsigned char DTMF_EN    : 1;
        unsigned char DTMF_SRC   : 1;
        unsigned char LEC_EN     : 1;
        unsigned char LEC_OUT    : 1;
        unsigned char CIS_EN     : 1;
        unsigned char CIS_AUTO   : 1;
        unsigned char UTDX_EN    : 1;
        unsigned char UTDR_EN    : 1;
    UNION_END(BCR5)

    /*--- 0x1A DSCR DTMF Sender Configuration Register ---*/
    UNION_START(DSCR)
        unsigned char TG1_EN     : 1;
        unsigned char TG2_EN     : 1;
        unsigned char PTG        : 1;
        unsigned char COR8       : 1;
        unsigned char DG_KEY     : 4;
    UNION_END(DSCR)

    unsigned char Reserved; /*--- 0x1B reserved ---*/

    /*--- 0x1C LMCR1 Level Metering Configuration Register 1 ---*/
    UNION_START(LMCR1)
        unsigned char DC_AD16    : 1;
        unsigned char LM_MASK    : 1;
        unsigned char LM_ONCE    : 1;
        unsigned char LM2_PCM    : 1;
        unsigned char PCM2DC     : 1;
        unsigned char LM_THM     : 1;
        unsigned char LM_EN      : 1;
        unsigned char TEST_EN    : 1;
    UNION_END(LMCR1)


    /*--- 0x1D LMCR2 Level Metering Configuration Register 2 ---*/
    UNION_START(LMCR2)
        unsigned char LM_SEL     : 4;
        unsigned char RAMP_EN    : 1;
        unsigned char LM_RECT    : 1;
        unsigned char LM_FILT    : 1;
        unsigned char LM_NOTCH   : 1;
    UNION_END(LMCR2)

    /*--- 0x1E LMCR3 Level Metering Configuration Register 3 ---*/
    UNION_START(LMCR3)
        unsigned char RNG_OFFSET : 2;
        unsigned char LM_ITIME   : 4;
        unsigned char RTR_SEL    : 1;
        unsigned char AC_SHORT_EN : 1;
    UNION_END(LMCR3)

    unsigned char OFFSET_H; /*--- 0x1F OFR1 Offset Register 1 (High Byte) ---*/
    unsigned char OFFSET_L; /*--- 0x20 OFR2 Offset Register 2 (Low Byte) ---*/

    /*--- 0x21 PCMR1 PCM Receive Register 1 ---*/
    UNION_START(PCMR1)
        unsigned char R1_TS      : 7;
        unsigned char R1_HW      : 1;
    UNION_END(PCMR1)

    /*--- 0x22 PCMR2 PCM Receive Register 2 ---*/
    UNION_START(PCMR2)
        unsigned char R2_TS      : 7;
        unsigned char R2_HW      : 1;
    UNION_END(PCMR2)

    /*--- 0x23 PCMR3 PCM Receive Register 3 ---*/
    UNION_START(PCMR3)
        unsigned char R3_TS      : 7;
        unsigned char R3_HW      : 1;
    UNION_END(PCMR3)

    /*--- 0x24 PCMR4 PCM Receive Register 4 ---*/
    UNION_START(PCMR4)
        unsigned char R4_TS      : 7;
        unsigned char R4_HW      : 1;
    UNION_END(PCMR4)

    /*--- 0x25 PCMX1 PCM Transmit Register 1 ---*/
    UNION_START(PCMX1)
        unsigned char X1_TS      : 7;
        unsigned char X1_HW      : 1;
    UNION_END(PCMX1)


    /*--- 0x26 PCMX2 PCM Transmit Register 2 ---*/
    UNION_START(PCMX2)
        unsigned char X2_TS      : 7;
        unsigned char X2_HW      : 1;
    UNION_END(PCMX2)

    /*--- 0x27 PCMX3 PCM Transmit Register 3 ---*/
    UNION_START(PCMX3)
        unsigned char X3_TS      : 7;
        unsigned char X3_HW      : 1;
    UNION_END(PCMX3)

    /*--- 0x28 PCMX4 PCM Transmit Register 4 ---*/
    UNION_START(PCMX4)
        unsigned char X4_TS      : 7;
        unsigned char X4_HW      : 1;
    UNION_END(PCMX4)

    /*--- 0x29 TSTR1 Test Register 1 ---*/
    UNION_START(TSTR1)
        unsigned char PD_OVTC    : 1;
        unsigned char PD_OFHC    : 1;
        unsigned char PD_GNKC    : 1;
        unsigned char PD_AC_GN   : 1;
        unsigned char PD_AC_DA   : 1;
        unsigned char PD_AC_AD   : 1;
        unsigned char PD_AC_PO   : 1;
        unsigned char PD_AC_PR   : 1;
    UNION_END(TSTR1)

    /*--- 0x2A TSTR2 Test Register 2 ---*/
    UNION_START(TSTR2)
        unsigned char PD_HVI     : 1;
        unsigned char PD_TTX_A   : 1;
        unsigned char Null1      : 1;
        unsigned char PD_DCBUF   : 1;
        unsigned char PD_DC_DA   : 1;
        unsigned char PD_DC_AD   : 1;
        unsigned char Null2      : 1;
        unsigned char PD_DC_PR   : 1;
    UNION_END(TSTR2)

    /*--- 0x2B TSTR3 Test Register 3 ---*/
    UNION_START(TSTR3)
        unsigned char Null1      : 2;
        unsigned char AC_DLB_8K  : 1;
        unsigned char AC_DLB_32K : 1;
        unsigned char AC_DLB_128K : 1;
        unsigned char AC_DLB_4M  : 1;
        unsigned char Null2      : 2;
    UNION_END(TSTR3)

    /*--- 0x2C TSTR4 Test Register 4 ---*/
    UNION_START(TSTR4)
        unsigned char Null       : 4;
        unsigned char COX_16     : 1;
        unsigned char COR_64     : 1;
        unsigned char OPIM_4M    : 1;
        unsigned char OPIM_AN    : 1;
    UNION_END(TSTR4)

    /*--- 0x2D TSTR5 Test Register 5 ---*/
    UNION_START(TSTR5)
        unsigned char Null1       : 3;
        unsigned char DC_HOLD     : 1;
        unsigned char DC_POFI_HI  : 1;
        unsigned char Null2       : 3;
    UNION_END(TSTR5)
} __linux_packed__;



/*-------------------------------------------------------------------------------------*\
    POP-Register
\*-------------------------------------------------------------------------------------*/
#define POP_CIS_DAT         0x00
/* DTMF Reciever Coefficients */
#define POP_DTMF_LEV        0x30
#define POP_DTMF_TWI        0x31
#define POP_DTMF_NCF_H      0x32
#define POP_DTMF_NCF_L      0x33
#define POP_DTMF_NBW_H      0x34
#define POP_DTMF_NBW_L      0x35
#define POP_DTMF_GAIN       0x36
#define POP_DTMF_RES1       0x37
#define POP_DTMF_RES2       0x38
#define POP_DTMF_RES3       0x39
/* Line Echo Canceller Coefficients */
#define POP_LEC_LEN         0x3a
#define POP_LEC_POWR        0x3b
#define POP_LEC_DELP        0x3c
#define POP_LEC_DELQ        0x3d
#define POP_LEC_GAIN_XI     0x3e
#define POP_LEC_GAIN_RI     0x3f
#define POP_LEC_GAIN_XO     0x40
#define POP_LEC_RES1        0x41
#define POP_LEC_RES2        0x42
/* Caller ID Coefficients */
#define POP_CIS_LEV_H       0x43
#define POP_CIS_LEV_L       0x44
#define POP_CIS_BRS         0x45
#define POP_CIS_SEIZ_H      0x46
#define POP_CIS_SEIZ_L      0x47
#define POP_CIS_MARK_H      0x48
#define POP_CIS_MARK_L      0x49
#define POP_CIS_LEC_MODE    0x4a
/* Universal Tone Detector Coefficients */
#define POP_UTD_CF_H        0x4b
#define POP_UTD_CF_L        0x4c
#define POP_UTD_BW_H        0x4d
#define POP_UTD_BW_L        0x4e
#define POP_UTD_NLEV        0x4f
#define POP_UTD_SLEV_H      0x50
#define POP_UTD_SLEV_L      0x51
#define POP_UTD_DELT        0x52
#define POP_UTD_RBRK        0x53
#define POP_UTD_RTIME       0x54
#define POP_UTD_EBRK        0x55
#define POP_UTD_ETIME       0x56

__packed struct _peb3265_pop {
    unsigned char CIS_DAT[0x30]; /*--- 00 H CIS-DAT Caller ID Sender Data Buffer (write-only) ---*/

    /*--- 30 H DTMF-LEV DTMF Receiver Level Byte ---*/
    UNION_START(DTMF_LEV)
        unsigned char e            : 3;
        unsigned char b            : 2;
        unsigned char Null         : 3;
    UNION_END(DTMF_LEV)

    unsigned char DTMF_TWI;      /*--- 31 H DTMF-TWI DTMF Receiver Twist Byte ---*/
    unsigned char DTMF_NCF_H;    /*--- 32 H DTMF-NCF-H DTMF Receiver Notch Filter Center Frequency High Byte ---*/
    unsigned char DTMF_NCF_L;    /*--- 33 H DTMF-NCF-L DTMF Receiver Notch Filter Center Frequency Low Byte ---*/
    unsigned char DTMF_NBW_H;    /*--- 34 H DTMF-NBW-H DTMF Receiver Notch Filter Bandwidth High Byte ---*/
    unsigned char DTMF_NBW_L;    /*--- 35 H DTMF-NBW-L DTMF Receiver Notch Filter Bandwidth Low Byte ---*/

    /*--- 36 H DTMF-GAIN Gain Stage Control for DTMF Input Signal ---*/
    UNION_START(DTMF_GAIN)
        unsigned char m            : 5;
        unsigned char e            : 3;
    UNION_END(DTMF_GAIN)

    unsigned char DTMF_RES1;     /*--- 37 H DTMF-RES1 DTMF Receiver Reserved Byte 1 ---*/
    unsigned char DTMF_RES2;     /*--- 38 H DTMF-RES2 DTMF Receiver Reserved Byte 2 ---*/
    unsigned char DTMF_RES3;     /*--- 39 H DTMF-RES3 DTMF Receiver Reserved Byte 3 ---*/
    unsigned char LEC_LEN;       /*--- 3A H LEC-LEN Line Echo Canceller Delay Length ---*/
    unsigned char LEC_POWR;      /*--- 3B H LEC-POWR Line Echo Canceller Power Detection Level ---*/
    unsigned char LEC_DELP;      /*--- 3C H LEC-DELP Line Echo Canceller Delta Power ---*/
    unsigned char LEC_DELQ;      /*--- 3D H LEC-DELQ Line Echo Canceller Delta Quality ---*/

    /*--- 3E H LEC-GAIN-XI Line Echo Canceller Input Gain Transmit ---*/
    UNION_START(LEC_GAIN_XI)
        unsigned char m            : 5;
        unsigned char e            : 3;
    UNION_END(LEC_GAIN_XI)

    /*--- 3F H LEC-GAIN-RI Line Echo Canceller Input Gain Receive ---*/
    UNION_START(LEC_GAIN_RI)
        unsigned char m            : 5;
        unsigned char e            : 3;
    UNION_END(LEC_GAIN_RI)

    /*--- 40 H LEC-GAIN-XO Line Echo Canceller Output Gain Transmit ---*/
    UNION_START(LEC_GAIN_XO)
        unsigned char m            : 5;
        unsigned char e            : 3;
    UNION_END(LEC_GAIN_XO)

    unsigned char LEC_RES1;      /*--- 41 H LEC-RES1 Line Echo Canceller Reserved Byte 1 ---*/
    unsigned char LEC_RES2;      /*--- 42 H LEC-RES2 Line Echo Canceller Reserved Byte 2 ---*/
    unsigned char CIS_LEV_H;     /*--- 43 H CIS-LEV-H Caller ID Sender Level High Byte ---*/
    unsigned char CIS_LEV_L;     /*--- 44 H CIS-LEV-L Caller ID Sender Level Low Byte ---*/
    unsigned char CIS_BRS;       /*--- 45 H CIS-BRS Caller ID Sender Buffer Request Size ---*/
    unsigned char CIS_SEIZ_H;    /*--- 46 H CIS-SEIZ-H Caller ID Sender Number of Seizure Bits High Byte ---*/
    unsigned char CIS_SEIZ_L;    /*--- 47 H CIS-SEIZ-L Caller ID Sender Number of Seizure Bits Low Byte ---*/
    unsigned char CIS_MARK_H;    /*--- 48 H CIS-MARK-H Caller ID Sender Number of Mark Bits High Byte ---*/
    unsigned char CIS_MARK_L;    /*--- 49 H CIS-MARK-L Caller ID Sender Number of Mark Bits Low Byte ---*/

    /*--- 4A H CIS/LEC-MODE CIS/LEC Mode Setting ---*/
    UNION_START(CIS_LEC_MODE)
        unsigned char CIS_V23      : 1;
        unsigned char CIS_FRM      : 1;
        unsigned char Null         : 2;
        unsigned char UTDR_SUM     : 1;
        unsigned char UTDX_SUM     : 1;
        unsigned char LEC_FREZE    : 1;
        unsigned char LEC_ADAPT    : 1;
    UNION_END(CIS_LEC_MODE)

    unsigned char UTD_CF_H;      /*--- 4B H UTD-CF-H Universal Tone Detection Center Frequency High Byte ---*/
    unsigned char UTD_CF_L;      /*--- 4C H UTD-CF-L Universal Tone Detection Center Frequency Low Byte ---*/
    unsigned char UTD_BW_H;      /*--- 4D H UTD-BW-H Universal Tone Detection Bandwidth High Byte ---*/
    unsigned char UTD_BW_L;      /*--- 4E H UTD-BW-L Universal Tone Detection Bandwidth Low Byte ---*/
    unsigned char UTD_NLEV;      /*--- 4F H UTD-NLEV Universal Tone Detection Noise Level ---*/
    unsigned char UTD_SLEV_H;    /*--- 50 H UTD-SLEV-H Universal Tone Detection Signal Level High Byte ---*/
    unsigned char UTD_SLEV_L;    /*--- 51 H UTD-SLEV-L Universal Tone Detection Signal Level Low Byte ---*/
    unsigned char UTD_DELT_H;    /*--- 52 H UTD-DELT Universal Tone Detection Delta ---*/
    unsigned char UTD_RBRK;      /*--- 53 H UTD-RBRK Universal Tone Detection Receive Gap Time ---*/
    unsigned char UTD_RTIME;     /*--- 54 H UTD-RTIME Universal Tone Detection Receive Time ---*/
    unsigned char UTD_EBRK;      /*--- 55 H UTD-EBRK Universal Tone Detection End Gap ---*/
    unsigned char UTD_ETIME;     /*--- 56 H UTD-ETIME TimeUniversal Tone Detection End Time ---*/
} __linux_packed__;
#endif /*--- #if !defined(NO_PEB3265_STRUCT) ---*/

#if !defined(ARM)
#pragma pack()
#endif /*--- #if !defined(ARM) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(_USE_POTS_)
extern int Init_POTS_DUSLIC(void);
extern void Set_POTS_Line_DUSLIC(int Slot, int Linestate);
extern void Set_POTS_Timeslot_DUSLIC(int Slot, char R1_Timeslot, char X1_Timeslot);
extern unsigned int Get_POTS_LineState_DUSLIC(int Slot);
extern unsigned int GetLMR_POTS_DUSLIC(int Slot); 
extern int SetDTMF_TGS_POTS_DUSLIC(int Slot, char DTMFTone);
#endif /*--- #if defined(_USE_POTS_) ---*/
extern int Init_DUSLIC(void);
#if defined(_USE_DISCRET_SLIC_) && defined(ARM)
extern int CLIPPowerWA_DUSLIC(int Slot);
#endif /*--- #else ---*/ /*--- #if defined(_USE_DISCRET_SLIC_) && defined(ARM) ---*/
extern int Start_DUSLIC(void);
extern unsigned char __far*GetSlicError_DUSLIC(void);
extern void Reset_DUSLIC(void);
extern unsigned int Handle_Ints_DUSLIC(int PendingInt);
extern unsigned int GetLMR_DUSLIC(int Slot, int DetectLevel);
extern unsigned char GetDTMF_DUSLIC(int Slot);
extern int SetDTMF_TGS_DUSLIC(int Slot, char DTMFTone);
extern void ChangeState_DUSLIC(int Slot, unsigned int NewState);
extern void Set_Timeslot_DUSLIC(int Slot, char R1_Timeslot, char X1_Timeslot, char R2_Timeslot, char X2_Timeslot);

extern void SetStatusLED_DUSLIC(unsigned int StatusLED, char OnOff);

extern void V23Sendstart_DUSLIC(int Slot, unsigned char *data, int CLIP_OFFHOOK);
extern int V23Sendrunning_DUSLIC(int Slot);
extern void V23Sendstop_DUSLIC(int Slot);

#ifdef AnalogDEBUG
    extern char *ReadRegister_DUSLIC(void);
#endif

#endif /*--- #if defined(_USE_DUSLIC_) ---*/

#endif /*--- #ifndef _PED3265_H_ ---*/
