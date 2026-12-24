/*---------------------------------------------------------------------------*\
 *
 * Defaultwerte fuer PEB3265 SOP_Register
 *
 * $Id: peb3265s.h 1.5 2004/05/07 11:30:17Z strevisany Exp $
 *
 * $Log: peb3265s.h $
 * Revision 1.5  2004/05/07 11:30:17Z  strevisany
 * Revision 1.4  2004/02/26 10:58:19Z  strevisany
 * Revision 1.3  2001/09/25 10:13:57Z  strevisany
 * Revision 1.2  2000/11/27 09:31:48Z  Strevisany
 * Revision 1.1  2000/11/07 13:37:45Z  Strevisany
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef PEB3265S_H 
#define PEB3265S_H 
{
     0x00,                            /*--- 0x00 REVISION Revision Number (read-only) ---*/
     0x00,                            /*--- 0x01 CHIPID 1 Chip Identification 1 (read-only) ---*/
     0x00,                            /*--- 0x02 CHIPID 2 Chip Identification 2 (read-only) ---*/
     0x00,                            /*--- 0x03 CHIPID 3 Chip Identification 3 (read-only) ---*/
     0x00,                            /*--- 0x04 FUSE1 Fuse Register 1 ---*/
    {0x00},                           /*--- 0x05 PCMC1 PCM Configuration Register 1 ---*/
    {0x80}, /*EDSP-EN*/               /*--- 0x06 XCR Extended Configuration Register ---*/
    {0x00},                           /*--- 0x07 INTREG1 Interrupt Register 1 (read-only) ---*/
    {0x00},                           /*--- 0x08 INTREG2 Interrupt Register 2 (read-only) ---*/
    {0x00},                           /*--- 0x09 INTREG3 Interrupt Register 3 (read-only) ---*/
    {0x00},                           /*--- 0x0A INTREG4 Interrupt Register 4 (read-only) ---*/
    {0x00},                           /*--- 0x0B CHKR1 Checksum Register 1 (High Byte) (read-only) ---*/
    0x00,                             /*--- 0x0C CHKR2 Checksum Register 2 (Low Byte) (read-only) ---*/
    0x00,                             /*--- 0x0D LMRES1 Level Metering Result 1 (High Byte) (read-only) ---*/
    0x00,                             /*--- 0x0E LMRES2 Level Metering Result 2 (Low Byte) (read-only) ---*/
    0x00,                             /*--- 0x0F FUSE2 Fuse Register 2 ---*/
    0x00,                             /*--- 0x10 FUSE3 Fuse Register 3 ---*/
    {0xbd}, /* enable: HOOK, OTEMP */ /*--- 0x11 MASK Mask Register ---*/
    {0x0f}, /* mask IO Ints */        /*--- 0x12 IOCTL1 IO Control Register 1 ---*/
    {0x00},                           /*--- 0x13 IOCTL2 IO Control Register 2 ---*/
    {0x00}, /* 1 / 0,5ms debounce */  /*--- 0x14 IOCTL3 IO Control Register 3 ---*/
    {0x04}, /* ACTL(Active w/ VBAT2)*//*--- 0x15 BCR1 Basic Configuration Register 1 ---*/
    {0x60}, /* Hard Reversal, TTX Disable */
                                      /*--- 0x16 BCR2 Basic Configuration Register 2 ---*/
    {0x13}, /* (A-Law -> !(u-Law)), PCMX_EN, LPRX_CR, CRAM_EN */
                                      /*--- 0x17 BCR3 Basic Configuration Register 3 ---*/
    {0x00},                           /*--- 0x18 BCR4 Basic Configuration Register 4 ---*/
    {0x00},                           /*--- 0x19 BCR5 Basic Configuration Register 5 ---*/
    {0x00}, /* no Tone-Generation */  /*--- 0x1A DSCR DTMF Sender Configuration Register ---*/
     0x00,  /* Reserved */            /*--- 0x1B reserved ---*/
    {0x22}, /* LM_THM, LM_MASK */     /*--- 0x1C LMCR1 Level Metering Configuration Register 1 ---*/
    {0x00},                           /*--- 0x1D LMCR2 Level Metering Configuration Register 2 ---*/
    {0x00},                           /*--- 0x1E LMCR3 Level Metering Configuration Register 3 ---*/
     0x00,                            /*--- 0x1F OFR1 Offset Register 1 (High Byte) ---*/
     0x00,                            /*--- 0x20 OFR2 Offset Register 2 (Low Byte) ---*/
    {OFFTIMESLOT},                    /*--- 0x21 PCMR1 PCM Receive Register 1 ---*/
    {OFFTIMESLOT},                    /*--- 0x22 PCMR2 PCM Receive Register 2 ---*/
    {OFFTIMESLOT},                    /*--- 0x23 PCMR3 PCM Receive Register 3 ---*/
    {OFFTIMESLOT},                    /*--- 0x24 PCMR4 PCM Receive Register 4 ---*/
    {0xff}, /* HW_B max. TimeSlot*/   /*--- 0x25 PCMX1 PCM Transmit Register 1 ---*/
    {0xff}, /* HW_B max. TimeSlot*/   /*--- 0x26 PCMX2 PCM Transmit Register 2 ---*/
    {0xff}, /* HW_B max. TimeSlot*/   /*--- 0x27 PCMX3 PCM Transmit Register 3 ---*/
    {0xff}, /* HW_B max. TimeSlot*/   /*--- 0x28 PCMX4 PCM Transmit Register 4 ---*/
    {0x00},                           /*--- 0x29 TSTR1 Test Register 1 ---*/
    {0x00},                           /*--- 0x2A TSTR2 Test Register 2 ---*/
    {0x00},                           /*--- 0x2B TSTR3 Test Register 3 ---*/
    {0x00},                           /*--- 0x2C TSTR4 Test Register 4 ---*/
    {0x00}                            /*--- 0x2D TSTR5 Test Register 5 ---*/
}
#endif

