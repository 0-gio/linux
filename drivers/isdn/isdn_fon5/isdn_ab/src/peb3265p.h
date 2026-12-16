/*---------------------------------------------------------------------------*\
 *
 * Defaultwerte fuer PEB3265 POP_Register
 *
 * $Id: peb3265p.h 1.8 2004/06/30 16:09:23Z strevisany Exp $
 *
 * $Log: peb3265p.h $
 * Revision 1.8  2004/06/30 16:09:23Z  strevisany
 * Revision 1.7  2004/06/23 09:50:50Z  strevisany
 * Revision 1.6  2004/06/22 15:40:56Z  strevisany
 * - LEC bei linux mit 2100Hz detector 8ms aktiviert
 * Revision 1.5  2004/06/22 07:37:44Z  strevisany
 * Revision 1.4  2004/02/26 10:57:59Z  strevisany
 * Revision 1.3  2002/08/01 08:16:59Z  strevisany
 * Revision 1.2  2001/09/25 10:13:56Z  strevisany
 * Revision 1.1  2000/11/07 13:37:45Z  Strevisany
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef PEB3265P_H 
#define PEB3265P_H 
{
    /*--- 0x00 POP_CIS_DAT Caller ID Sender Data Buffer (write-only) ---*/
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
     0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    },
    /* DTMF Reciever Coefficients */
    {0x09}, /*0x09 -34dBm0: -34dBm at Tx, -31dBm at Rx */
                                  /*--- 0x30 POP_DTMF_LEV DTMF Receiver Level Byte ---*/
     0x10, /* 8dB */              /*--- 0x31 POP_DTMF_TWI DTMF Receiver Twist Byte ---*/
     0x79, /*400Hz */             /*--- 0x32 POP_DTMF_NCF_H DTMF Receiver Notch Filter Center Frequency High Byte ---*/
     0xbc,                        /*--- 0x33 POP_DTMF_NCF_L DTMF Receiver Notch Filter Center Frequency Low Byte ---*/
     0x09, /* 100Hz */            /*--- 0x34 POP_DTMF_NBW_H DTMF Receiver Notch Filter Bandwidth High Byte ---*/
     0xad,                        /*--- 0x35 POP_DTMF_NBW_L DTMF Receiver Notch Filter Bandwidth Low Byte ---*/
    {0x60}, /* 0dB */             /*--- 0x36 POP_DTMF_GAIN Gain Stage Control for DTMF Input Signal ---*/
     0x00,                        /*--- 0x37 POP_DTMF_RES1 DTMF Receiver Reserved Byte 1 ---*/
     0x00,                        /*--- 0x38 POP_DTMF_RES2 DTMF Receiver Reserved Byte 2 ---*/
     0x00,                        /*--- 0x39 POP_DTMF_RES3 DTMF Receiver Reserved Byte 3 ---*/
    /* Line Echo Canceller Coefficients */
#if defined(__linux__)
     0x40, /* 8ms */              /*--- 0x3A POP_LEC_EN Line Echo Canceller Delay Length ---*/
#else /*--- #if defined(__linux__) ---*/
     0x20, /* 4ms */              /*--- 0x3A POP_LEC_EN Line Echo Canceller Delay Length ---*/
#endif /*--- #if defined(__linux__) ---*/
     0x30, /* >-60dB: >-37dBm0 */ /*--- 0x3B POP_LEC_POWR Line Echo Canceller Power Detection Level ---*/
     /*--- 0x0F, ---*/ /* 11dB: 21dB SR-SX */ /*--- 0x3C POP_LEC_DELP Line Echo Canceller Delta Power ---*/
     0x04, /* 3dB: 13dB SR-SX */  /*--- 0x3C POP_LEC_DELP Line Echo Canceller Delta Power ---*/
     /*--- 0x08, ---*/ /* 6dB: 16dB SR-SX */  /*--- 0x3C POP_LEC_DELP Line Echo Canceller Delta Power ---*/
     0x04, /* 3dB */              /*--- 0x3D POP_LEC_DELQ Line Echo Canceller Delta Quality ---*/
    {0x80}, /* -6dB */            /*--- 0x3E POP_LEC_GAIN_XI Line Echo Canceller Input Gain Transmit ---*/
    {0x80}, /* -6dB */            /*--- 0x3F POP_LEC_GAIN_RI Line Echo Canceller Input Gain Receive ---*/
    {0x40}, /*  6dB */            /*--- 0x40 POP_LEC_GAIN_XO Line Echo Canceller Output Gain Transmit ---*/
     0x00,                        /*--- 0x41 POP_LEC_RES1 Line Echo Canceller Reserved Byte 1 ---*/
     0x00,                        /*--- 0x42 POP_LEC_RES2 Line Echo Canceller Reserved Byte 2 ---*/
    /* Caller ID Coefficients */
     0x16, /* -15dB: optimal fuer Philips Onis */
                                  /*--- 0x43 POP_CIS_LEV_H Caller ID Sender Level High Byte ---*/
     0xc3,                        /*--- 0x44 POP_CIS_LEV_L Caller ID Sender Level Low Byte ---*/
     0x00, /* immer vor CIS setzen auf (data-2) */
                                  /*--- 0x45 POP_CIS_BRS Caller ID Sender Buffer Request Size ---*/
     0x01, /* 300 */              /*--- 0x46 POP_CIS_SEIZ_H Caller ID Sender Number of Seizure Bits High Byte ---*/
     0x2c,                        /*--- 0x47 POP_CIS_SEIZ_L Caller ID Sender Number of Seizure Bits Low Byte ---*/
     0x00, /* 180 */              /*--- 0x48 POP_CIS_MARK_H Caller ID Sender Number of Mark Bits High Byte ---*/
     0xb4,                        /*--- 0x49 POP_CIS_MARK_L Caller ID Sender Number of Mark Bits Low Byte ---*/
    {0x23}, /* V.23 mode, High-level framing, UTDR rx no sum, UTDX tx w/ LEC and rx sum, no LEC_FREZE, LEC init with 0 */
                                  /*--- 0x4A POP_CIS_LEC_MODE CIS/LEC Mode Setting ---*/
    /* Universal Tone Detector Coefficients */
     0xf6, /* 2100Hz */           /*--- 0x4B POP_UTD_CF_H Universal Tone Detection Center Frequency High Byte ---*/
     0x69,                        /*--- 0x4C POP_UTD_CF_L Universal Tone Detection Center Frequency Low Byte ---*/
     0x0F, /* 158Hz */            /*--- 0x4D POP_UTD_BW_H Universal Tone Detection Bandwidth High Byte ---*/
     0x00,                        /*--- 0x4E POP_UTD_BW_L Universal Tone Detection Bandwidth Low Byte ---*/
     0x03, /* -80dB */            /*--- 0x4F POP_UTD_NLEV Universal Tone Detection Noise Level ---*/
     0x00, /* -52dB: -40 dBm at Tx, -33dBm at Rx */
                                  /*--- 0x50 POP_UTD_SLEV_H Universal Tone Detection Signal Level High Byte ---*/
     0x57,                        /*--- 0x51 POP_UTD_SLEV_L Universal Tone Detection Signal Level Low Byte ---*/
     0x41, /* 6dB */              /*--- 0x52 POP_UTD_DELT Universal Tone Detection Delta ---*/
     0x0D, /* 52ms */             /*--- 0x53 POP_UTD_RBRK Universal Tone Detection Receive Gap Time ---*/
     0x7D, /* 2000ms */           /*--- 0x54 POP_UTD_RTIME Universal Tone Detection Receive Time ---*/
     0x64, /* 100ms */            /*--- 0x55 POP_UTD_EBRK Universal Tone Detection End Gap ---*/
     0x7D  /* 500ms */            /*--- 0x56 POP_UTD_ETIME TimeUniversal Tone Detection End Time ---*/
}
#endif

