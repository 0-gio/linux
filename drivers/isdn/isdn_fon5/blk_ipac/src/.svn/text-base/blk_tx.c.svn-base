/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_tx.c 1.6 2004/03/16 14:35:02Z strevisany Exp $
 *
 * $Log: blk_tx.c $
 * Revision 1.6  2004/03/16 14:35:02Z  strevisany
 * Revision 1.5  2004/02/23 11:18:09Z  NPansch
 * - NP: Makro SET_DEVICE_WINDOW() entfernt
 * Revision 1.4  2004/02/23 09:45:25Z  strevisany
 * Revision 1.3  2004/02/20 10:42:46Z  strevisany
 * Revision 1.2  2004/02/12 10:57:35Z  NPansch
 * - NP: Umstellung auf ISAC-SX Blockebene
 * Revision 1.5  2000/08/04 09:25:41Z  NPansch
 * - NP: Definition von assert() jetzt in basetype.h;
 *       Umbau / Ergänzungen für F!C PCI II
 * Revision 1.4  2000/04/06 08:01:21Z  NPansch
 * - NP: Einführung der Port-IO-Schnittstelle
 * Revision 1.3  2000/01/20 14:08:05Z  NPansch
 * - NP: Korrektur D-Kanal-Deaktivierung (Timer T3)
 * Revision 1.2  1999/11/25 08:14:33Z  NPansch
 * - NP: mehrfaches Öffnen im B-Kanal ermöglicht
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
#include "critical.h"
#include "debug.h"
#include "echo.h"
#if defined(NT_MODE)
#include "spi_ebene2.h"
#endif
#include "capi20.h"
#include "manufx.h"
#include "../../isdn_ab/src/capidef.h"

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void inline_OutpByteBlock (unsigned port, unsigned char * buffer, unsigned length) {
	
	for (; length > 0; length--) {
		inline_OutpByte (port, *buffer++);
	}
} /* OutpByteBlock */

/*---------------------------------------------------------------------------*\
 * Sendevorgang anstoßen
\*---------------------------------------------------------------------------*/
void BLK_TxStart(BCHAN BChan)
{
    unsigned int Chan;

    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN)
        return;

    /* Im D-Kanal während State F7-Pending noch kein TxStart durchführen!!  */
    /* Der Tx-Trigger wird bei Übergang zum stabilen Zustand F7 nachgeholt. */
    if (Chan == CHAN_D && L1State == L1STATE_F7_PEND)
        return;

    EnterCritical();
	if (Block_TxBusy[Chan] == FALSE)
    {
        Block_TxBusy[Chan] = TRUE;
        if (Chan == CHAN_D)
        {
#if defined(FSK_WORKAROUND_D)
    		if (IPAC_V23_Mode != IPAC_V23_MODE_D)
#endif /*--- #if defined(FSK_WORKAROUND_D) ---*/
            	Block_DTx(Chan);
        }
#if defined(NT_MODE)
        else if (Chan == CHAN_DNT)
        {
            Spi2_TxStart();
        }
#endif
        else
            Block_BTx(Chan);
    }
    LeaveCritical();
}

/*---------------------------------------------------------------------------*\
 * Daten senden (D-Kanal)
\*---------------------------------------------------------------------------*/
void Block_DTx(unsigned int Chan)
{
    unsigned int   TxCount;    /* Anzahl in XFIFO geschriebener Zeichen */
    unsigned char* Buffer;
    unsigned int   FifoPort;

    if (Block_Active[Chan] == FALSE)
        return;

    if (Block_TxLength[Chan] == 0)    /* neue Tx-Daten von E1 holen ? */
    {
        if (E1_TxFunc != NULL)
        {
#if defined(NT_MODE)
            if (Chan == CHAN_DNT)
            {
    	        E1_TxFunc(ChanToBChan(Chan), &Block_TxBuffer[Chan], &Block_TxLength[Chan]);
            } else
#endif
            {
                E1_TxFunc(BCHAN_D + 1, &Block_TxBuffer[CHAN_D], &Block_TxLength[CHAN_D]); /*--- 2. Controller ---*/
        		if (Block_TxLength[Chan] == 0) {   /* neue Tx-Daten von E1 1. Controller holen ? */
    	            E1_TxFunc(ChanToBChan(Chan), &Block_TxBuffer[Chan], &Block_TxLength[Chan]);
			    }
			}
        }
        Block_TxReadCount[Chan] = 0;

        if (Block_TxLength[Chan] == 0)    /* nichts da zum Senden */
        {
            Block_TxBusy[Chan] = FALSE;
            if (Block_ClosePending[Chan] == TRUE)
            {
                /* Wenn letzte Daten gesendet sind: D-Kanal-Abbau im ISAC */
                /* starten.                                               */
                Block_ISACDeactivate(Chan);
                Block_Deactivate(Chan, TRUE);
            }
            return;
        }
    }

    /* Daten in XFIFO schreiben */
    TxCount = Block_TxLength[Chan];
    if (TxCount > Block_FifoSize[Chan])
    {
        TxCount = Block_FifoSize[Chan];
    }
    Block_TxLength[Chan] -= TxCount;
    Buffer = &Block_TxBuffer[Chan][Block_TxReadCount[Chan]];
    FifoPort = Block_FifoBase[Chan];
    inline_OutpByteBlock(FifoPort, Buffer, TxCount);    /* für FCPCI I oder FCPNP */

    Block_TxReadCount[Chan] += TxCount;

    /* Tx-Kommando schreiben */
    if (Block_Proto[Chan] == BLK_PROTO_HDLC && Block_TxLength[Chan] == 0)
    {
        /* XFIFO senden, Ende des HDLC-Rahmens */
        DHW_SendFifoFrameEnd(Chan);
    }
    else
    {
        /* XFIFO senden (kein Rahmenende) */
        DHW_SendFifo(Chan);
    }

    return;
}

#define SEND_TON_ON_ICx
#if defined(SEND_TON_ON_ICx)
/*--- #define SinPCM10Hz ---*/
#define SinPCM25Hz
/*--- #define SinPCM50Hz ---*/
/*-------------------------------------------------------------------------------------*\
    sinus - Tabelle 50 Hz Traeger bei 8000 Hz Abtastrate
    PCM codiert
    Generierung von Toenen nur in 50Hz Schritten!
\*-------------------------------------------------------------------------------------*/
#if defined(SinPCM50Hz)
static unsigned char SinPCMtab[160] = {
    0xaa, 0x62, 0x6e, 0x1e, 0x66, 0xb6, 0x16, 0x28, 0x68, 0x08,
    0xb8, 0xf8, 0x98, 0xd8, 0xa0, 0x20, 0xe0, 0x60, 0x80, 0x00,
    0xc0, 0x40, 0xb0, 0xb0, 0x30, 0xf0, 0xf0, 0x70, 0x90, 0x90,
    0x10, 0x10, 0xd0, 0xd0, 0xd0, 0xd0, 0x50, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0xd0, 0xd0, 0xd0, 0xd0, 0x10,
    0x10, 0x90, 0x90, 0x70, 0xf0, 0xf0, 0x30, 0xb0, 0xb0, 0x40,
    0xc0, 0x00, 0x80, 0x60, 0xe0, 0x20, 0xa0, 0xd8, 0x98, 0xf8,
    0xb8, 0x08, 0x68, 0x28, 0x16, 0xb6, 0x66, 0x1e, 0x6e, 0x62,
    0xaa, 0x63, 0x6f, 0x1f, 0x67, 0xb7, 0x17, 0x29, 0x69, 0x09,
    0xb9, 0xf9, 0x99, 0xd9, 0xa1, 0x21, 0xe1, 0x61, 0x81, 0x01,
    0xc1, 0x41, 0xb1, 0xb1, 0x31, 0xf1, 0xf1, 0x71, 0x91, 0x91,
    0x11, 0x11, 0xd1, 0xd1, 0xd1, 0xd1, 0x51, 0x51, 0x51, 0x51,
    0x51, 0x51, 0x51, 0x51, 0x51, 0xd1, 0xd1, 0xd1, 0xd1, 0x11,
    0x11, 0x91, 0x91, 0x71, 0xf1, 0xf1, 0x31, 0xb1, 0xb1, 0x41,
    0xc1, 0x01, 0x81, 0x61, 0xe1, 0x21, 0xa1, 0xd9, 0x99, 0xf9,
    0xb9, 0x09, 0x69, 0x29, 0x17, 0xb7, 0x67, 0x1f, 0x6f, 0x63
};
#endif
/*-------------------------------------------------------------------------------------*\
    sinus - Tabelle 25 Hz Traeger bei 8000 Hz Abtastrate
    PCM codiert
    Generierung von Toenen nur in 25Hz Schritten!
\*-------------------------------------------------------------------------------------*/
#if defined(SinPCM25Hz)
static unsigned char SinPCMtab[320] = {
         0xaa,  0xda,  0x92,  0x0e,  0x9e,  0x26,  0x06,  0xb6,
         0x76,  0x56,  0x28,  0x68,  0x88,  0xc8,  0xb8,  0x38,
         0x78,  0x18,  0xd8,  0xa0,  0x20,  0x20,  0xe0,  0x60,
         0x80,  0x00,  0x00,  0xc0,  0x40,  0xb0,  0xb0,  0x30,
         0xf0,  0xf0,  0x70,  0x90,  0x10,  0x10,  0xd0,  0xd0,
         0x50,  0xac,  0xac,  0xac,  0xac,  0x2c,  0x2c,  0x2c,
         0xec,  0xec,  0xec,  0xec,  0x6c,  0x6c,  0x6c,  0x6c,
         0x6c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x0c,
         0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,
         0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,
         0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,  0xcc,
         0xcc,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,  0x0c,
         0x0c,  0x0c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,  0x8c,
         0x6c,  0x6c,  0x6c,  0x6c,  0x6c,  0xec,  0xec,  0xec,
         0xec,  0x2c,  0x2c,  0x2c,  0xac,  0xac,  0xac,  0xac,
         0x50,  0xd0,  0xd0,  0x10,  0x10,  0x90,  0x70,  0xf0,
         0xf0,  0x30,  0xb0,  0xb0,  0x40,  0xc0,  0x00,  0x00,
         0x80,  0x60,  0xe0,  0x20,  0x20,  0xa0,  0xd8,  0x18,
         0x78,  0x38,  0xb8,  0xc8,  0x88,  0x68,  0x28,  0x56,
         0x76,  0xb6,  0x06,  0x26,  0x9e,  0x0e,  0x92,  0xda,
         0xaa,  0xdb,  0x93,  0x0f,  0x9f,  0x27,  0x07,  0xb7,
         0x77,  0x57,  0x29,  0x69,  0x89,  0xc9,  0xb9,  0x39,
         0x79,  0x19,  0xd9,  0xa1,  0x21,  0x21,  0xe1,  0x61,
         0x81,  0x01,  0x01,  0xc1,  0x41,  0xb1,  0xb1,  0x31,
         0xf1,  0xf1,  0x71,  0x91,  0x11,  0x11,  0xd1,  0xd1,
         0x51,  0xad,  0xad,  0xad,  0xad,  0x2d,  0x2d,  0x2d,
         0xed,  0xed,  0xed,  0xed,  0x6d,  0x6d,  0x6d,  0x6d,
         0x6d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x0d,
         0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,
         0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,
         0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,  0xcd,
         0xcd,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,  0x0d,
         0x0d,  0x0d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,  0x8d,
         0x6d,  0x6d,  0x6d,  0x6d,  0x6d,  0xed,  0xed,  0xed,
         0xed,  0x2d,  0x2d,  0x2d,  0xad,  0xad,  0xad,  0xad,
         0x51,  0xd1,  0xd1,  0x11,  0x11,  0x91,  0x71,  0xf1,
         0xf1,  0x31,  0xb1,  0xb1,  0x41,  0xc1,  0x01,  0x01,
         0x81,  0x61,  0xe1,  0x21,  0x21,  0xa1,  0xd9,  0x19,
         0x79,  0x39,  0xb9,  0xc9,  0x89,  0x69,  0x29,  0x57,
         0x77,  0xb7,  0x07,  0x27,  0x9f,  0x0f,  0x93,  0xdb
};
#endif
#if defined(SinPCM10Hz)
unsigned char SinPCMtab[800] = {
    0xaa, 0x6a, 0x4a, 0x7a, 0x5a, 0x62, 0x42, 0x72, 0x52, 0x2e,
    0x6e, 0x0e, 0x4e, 0x3e, 0x7e, 0x1e, 0x5e, 0xa6, 0x26, 0xe6,
    0x66, 0x86, 0x06, 0xc6, 0x46, 0xb6, 0x36, 0xf6, 0x76, 0x96,
    0x16, 0xd6, 0x56, 0xa8, 0xa8, 0x28, 0x28, 0xe8, 0xe8, 0x68,
    0x68, 0x68, 0x88, 0x88, 0x08, 0x08, 0xc8, 0xc8, 0x48, 0x48,
    0xb8, 0xb8, 0x38, 0x38, 0x38, 0xf8, 0xf8, 0x78, 0x78, 0x98,
    0x98, 0x18, 0x18, 0x18, 0xd8, 0xd8, 0x58, 0x58, 0xa0, 0xa0,
    0xa0, 0xa0, 0xa0, 0x20, 0x20, 0x20, 0x20, 0x20, 0xe0, 0xe0,
    0xe0, 0xe0, 0xe0, 0x60, 0x60, 0x60, 0x60, 0x60, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc0,
    0xc0, 0xc0, 0xc0, 0xc0, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40,
    0xb0, 0xb0, 0xb0, 0xb0, 0xb0, 0xb0, 0xb0, 0x30, 0x30, 0x30,
    0x30, 0x30, 0x30, 0x30, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0,
    0xf0, 0x70, 0x70, 0x70, 0x70, 0x70, 0x70, 0x70, 0x70, 0x90,
    0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x10,
    0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0,
    0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0x50, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50, 0x50,
    0x50, 0x50, 0x50, 0x50, 0x50, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0,
    0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0, 0xd0,
    0xd0, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x10,
    0x10, 0x10, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90,
    0x90, 0x90, 0x70, 0x70, 0x70, 0x70, 0x70, 0x70, 0x70, 0x70,
    0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0xf0, 0x30, 0x30, 0x30,
    0x30, 0x30, 0x30, 0x30, 0xb0, 0xb0, 0xb0, 0xb0, 0xb0, 0xb0,
    0xb0, 0x40, 0x40, 0x40, 0x40, 0x40, 0x40, 0xc0, 0xc0, 0xc0,
    0xc0, 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x60, 0x60, 0x60, 0x60, 0x60, 0xe0, 0xe0,
    0xe0, 0xe0, 0xe0, 0x20, 0x20, 0x20, 0x20, 0x20, 0xa0, 0xa0,
    0xa0, 0xa0, 0xa0, 0x58, 0x58, 0xd8, 0xd8, 0x18, 0x18, 0x18,
    0x98, 0x98, 0x78, 0x78, 0xf8, 0xf8, 0x38, 0x38, 0x38, 0xb8,
    0xb8, 0x48, 0x48, 0xc8, 0xc8, 0x08, 0x08, 0x88, 0x88, 0x68,
    0x68, 0x68, 0xe8, 0xe8, 0x28, 0x28, 0xa8, 0xa8, 0x56, 0xd6,
    0x16, 0x96, 0x76, 0xf6, 0x36, 0xb6, 0x46, 0xc6, 0x06, 0x86,
    0x66, 0xe6, 0x26, 0xa6, 0x5e, 0x1e, 0x7e, 0x3e, 0x4e, 0x0e,
    0x6e, 0x2e, 0x52, 0x72, 0x42, 0x62, 0x5a, 0x7a, 0x4a, 0x6a,
    0xaa, 0x6b, 0x4b, 0x7b, 0x5b, 0x63, 0x43, 0x73, 0x53, 0x2f,
    0x6f, 0x0f, 0x4f, 0x3f, 0x7f, 0x1f, 0x5f, 0xa7, 0x27, 0xe7,
    0x67, 0x87, 0x07, 0xc7, 0x47, 0xb7, 0x37, 0xf7, 0x77, 0x97,
    0x17, 0xd7, 0x57, 0xa9, 0xa9, 0x29, 0x29, 0xe9, 0xe9, 0x69,
    0x69, 0x69, 0x89, 0x89, 0x09, 0x09, 0xc9, 0xc9, 0x49, 0x49,
    0xb9, 0xb9, 0x39, 0x39, 0x39, 0xf9, 0xf9, 0x79, 0x79, 0x99,
    0x99, 0x19, 0x19, 0x19, 0xd9, 0xd9, 0x59, 0x59, 0xa1, 0xa1,
    0xa1, 0xa1, 0xa1, 0x21, 0x21, 0x21, 0x21, 0x21, 0xe1, 0xe1,
    0xe1, 0xe1, 0xe1, 0x61, 0x61, 0x61, 0x61, 0x61, 0x81, 0x81,
    0x81, 0x81, 0x81, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0xc1,
    0xc1, 0xc1, 0xc1, 0xc1, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41,
    0xb1, 0xb1, 0xb1, 0xb1, 0xb1, 0xb1, 0xb1, 0x31, 0x31, 0x31,
    0x31, 0x31, 0x31, 0x31, 0xf1, 0xf1, 0xf1, 0xf1, 0xf1, 0xf1,
    0xf1, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x91,
    0x91, 0x91, 0x91, 0x91, 0x91, 0x91, 0x91, 0x91, 0x91, 0x11,
    0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
    0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1,
    0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0x51, 0x51, 0x51, 0x51,
    0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51,
    0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51,
    0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51,
    0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51, 0x51,
    0x51, 0x51, 0x51, 0x51, 0x51, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1,
    0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1, 0xd1,
    0xd1, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11,
    0x11, 0x11, 0x91, 0x91, 0x91, 0x91, 0x91, 0x91, 0x91, 0x91,
    0x91, 0x91, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71, 0x71,
    0xf1, 0xf1, 0xf1, 0xf1, 0xf1, 0xf1, 0xf1, 0x31, 0x31, 0x31,
    0x31, 0x31, 0x31, 0x31, 0xb1, 0xb1, 0xb1, 0xb1, 0xb1, 0xb1,
    0xb1, 0x41, 0x41, 0x41, 0x41, 0x41, 0x41, 0xc1, 0xc1, 0xc1,
    0xc1, 0xc1, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x81, 0x81,
    0x81, 0x81, 0x81, 0x61, 0x61, 0x61, 0x61, 0x61, 0xe1, 0xe1,
    0xe1, 0xe1, 0xe1, 0x21, 0x21, 0x21, 0x21, 0x21, 0xa1, 0xa1,
    0xa1, 0xa1, 0xa1, 0x59, 0x59, 0xd9, 0xd9, 0x19, 0x19, 0x19,
    0x99, 0x99, 0x79, 0x79, 0xf9, 0xf9, 0x39, 0x39, 0x39, 0xb9,
    0xb9, 0x49, 0x49, 0xc9, 0xc9, 0x09, 0x09, 0x89, 0x89, 0x69,
    0x69, 0x69, 0xe9, 0xe9, 0x29, 0x29, 0xa9, 0xa9, 0x57, 0xd7,
    0x17, 0x97, 0x77, 0xf7, 0x37, 0xb7, 0x47, 0xc7, 0x07, 0x87,
    0x67, 0xe7, 0x27, 0xa7, 0x5f, 0x1f, 0x7f, 0x3f, 0x4f, 0x0f,
    0x6f, 0x2f, 0x53, 0x73, 0x43, 0x63, 0x5b, 0x7b, 0x4b, 0x6b
};
#endif

static unsigned int SetToneOnBuffer(unsigned int Tonefreq, unsigned int Startfreq,
                             unsigned char *Buffer, unsigned int Length) {
    unsigned int i;
    for (i=0;i<Length; i++) {
        Startfreq += Tonefreq;
        if (Startfreq >= sizeof(SinPCMtab)) Startfreq -= sizeof(SinPCMtab);
        Buffer[i] = SinPCMtab[Startfreq];
    }
    return Startfreq; /* for next call */
}

#define Freq_Hz_2_Step_For_SinPCMtab(freq) ((freq + ((8000/sizeof(SinPCMtab)) / 2)) / \
                                            (8000/sizeof(SinPCMtab)))

#endif /*--- #if defined(SEND_TON_ON_ICx) ---*/

unsigned char MOH_BUFFER[MOH_BUFFER_SIZE];

/*---------------------------------------------------------------------------*\
 * Daten senden (B-Kanal)
\*---------------------------------------------------------------------------*/
void Block_BTx(unsigned int Chan)
{
    unsigned int   TxCount;    /* Anzahl in XFIFO geschriebener Zeichen */
    unsigned char* Buffer;
    unsigned int   FifoPort;

    if (Block_Active[Chan] == FALSE)
        return;

#if defined(SEND_TON_ON_ICx)
	if (Block_ClosePending[Chan] == FALSE) {
		static unsigned char tmpbuf[ISACSX_BFIFO_SIZE];
		static unsigned int StartFreq[2];
		switch (Block_Proto[Chan]) {
		case BLK_PROTO_CLIP_DETECT:
			if (Block_TxLength[Chan] == 0) {
				Block_TxLength[Chan] = 2 * sizeof(tmpbuf);
				memset(&tmpbuf, 0xFF, sizeof(tmpbuf));
			}
			Block_TxBuffer[Chan] = tmpbuf;
        	Block_TxReadCount[Chan] = 0;
			break;
		case BLK_PROTO_DIALTONE:
		case BLK_PROTO_SPECDIALTONE:
			if (Troja_Country == _COUNTRY_IT_) {
            	if (Block_TxLength[Chan] == 0) {
            	    Block_TxLength[Chan] = (2000 * 8);
	                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            	} else if ((Block_TxLength[Chan] > (1800 * 8)) ||
            			   ((Block_TxLength[Chan] > (1000 * 8)) && (Block_TxLength[Chan] <= (1600 * 8)))) {
                	StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            	} else {
                	memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
	            }
	            Block_TxBuffer[Chan] = tmpbuf;
	            Block_TxReadCount[Chan] = 0;
				break;
			}
			Block_TxLength[Chan] = sizeof(tmpbuf);
			StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
			Block_TxBuffer[Chan] = tmpbuf;
        	Block_TxReadCount[Chan] = 0;
        	break;
		case BLK_PROTO_HOLD_ALERT_TONE:
			if (E1_TxFunc != NULL)
			{ /* Damit die Daten bei Anwendung nicht überlaufen */
				static unsigned int tBlock_TxLength[CHAN_MAX];
				unsigned char *tBlock_TxBuffer;
				if (tBlock_TxLength[Chan] <= Block_FifoSize[Chan])
				{
        			BCHAN BChan = ChanToBChan(Chan);
					if (BChan != NO_CHAN) {
						E1_TxFunc(BChan, &tBlock_TxBuffer, &tBlock_TxLength[Chan]);
					}
				} else {
					tBlock_TxLength[Chan] -= Block_FifoSize[Chan];
				}
			}
		case BLK_PROTO_ALERT_TONE:
			if (Block_TxLength[Chan] == 0) {
				Block_TxLength[Chan] = (5000 * 8);
				StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
			} else if (Block_TxLength[Chan] > (4000 * 8)) {
				StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
			} else {
				memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
			}
			Block_TxBuffer[Chan] = tmpbuf;
        	Block_TxReadCount[Chan] = 0;
        	break;
		case BLK_PROTO_FALLBACK_BUSY_TONE:
			if (Block_TxLength[Chan] == 0) {
                Block_TxLength[Chan] = (5000 * 8);
#if 0 /* Telekom default */
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4650 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4200 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(1400), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (3850 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(1800), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
#else
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4900 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4850 * 8)) {
                memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4750 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(700), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4700 * 8)) {
                memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
            } else if (Block_TxLength[Chan] > (4600 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
#endif
            } else if (Block_TxLength[Chan] > (500 * 8)) {
                memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
            } else {
				Block_Proto[Chan] = BLK_PROTO_BUSY_TONE;
                memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
            }
            Block_TxBuffer[Chan] = tmpbuf;
            Block_TxReadCount[Chan] = 0;
            break;
		case BLK_PROTO_BUSY_TONE:
			if (Block_TxLength[Chan] == 0) {
				Block_TxLength[Chan] = (1000 * 8);
				memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
			} else if (Block_TxLength[Chan] > (500 * 8)) {
				memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
			} else {
				StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
			}
			Block_TxBuffer[Chan] = tmpbuf;
        	Block_TxReadCount[Chan] = 0;
        	break;
		case BLK_PROTO_HOLDTONE:
			if (E1_TxFunc != NULL)
			{ /* Damit die Daten bei Anwendung nicht überlaufen */
				static unsigned int tBlock_TxLength[CHAN_MAX];
				unsigned char *tBlock_TxBuffer;
				if (tBlock_TxLength[Chan] <= Block_FifoSize[Chan])
				{
        			BCHAN BChan = ChanToBChan(Chan);
					if (BChan != NO_CHAN) {
						E1_TxFunc(BChan, &tBlock_TxBuffer, &tBlock_TxLength[Chan]);
					}
				} else {
					tBlock_TxLength[Chan] -= Block_FifoSize[Chan];
				}
			}
			switch (*((unsigned long *)MOH_BUFFER)) {
			case 0xAAAAABAB: /*--- 8kHz MOH data ---*/
				if (Block_TxLength[Chan] == 0) {
					Block_TxLength[Chan] = MOH_BUFFER_SIZE;
					Block_TxBuffer[Chan] = MOH_BUFFER;
        			Block_TxReadCount[Chan] = 0;
				}
				break;
			case 0xAAAAABAA: /*--- 8kHz MOH data with Pause ---*/
				if (Block_TxLength[Chan] > MOH_BUFFER_SIZE) {
					memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
					Block_TxBuffer[Chan] = tmpbuf;
        			Block_TxReadCount[Chan] = 0;
				} else if (Block_TxLength[Chan] == 0) {
					Block_TxLength[Chan] = MOH_BUFFER_SIZE + (1024 * 8);
					memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
					Block_TxBuffer[Chan] = tmpbuf;
        			Block_TxReadCount[Chan] = 0;
				} else if (Block_TxLength[Chan] == MOH_BUFFER_SIZE) {
					Block_TxBuffer[Chan] = MOH_BUFFER;
					Block_TxReadCount[Chan] = 0;
				}
				break;
			case 0xAAAAAAAB: /*--- 4kHz MOH data ---*/
				if (Block_TxLength[Chan] == 0) {
					Block_TxLength[Chan] = (MOH_BUFFER_SIZE * 2);
				}
				goto DO_4_KHz;
			case 0xAAAAAAAA: /*--- 4kHz MOH data with Pause ---*/
				if (Block_TxLength[Chan] > (MOH_BUFFER_SIZE * 2)) {
					memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
					Block_TxBuffer[Chan] = tmpbuf;
					Block_TxReadCount[Chan] = 0;
					break;
				} else if (Block_TxLength[Chan] == 0) {
					Block_TxLength[Chan] = (MOH_BUFFER_SIZE * 2) + (1024 * 8);
					memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
					Block_TxBuffer[Chan] = tmpbuf;
					Block_TxReadCount[Chan] = 0;
					break;
				}
DO_4_KHz:
				{
					unsigned int i, j, k;
					j = (((MOH_BUFFER_SIZE * 2) - Block_TxLength[Chan]) >> 1);
					for (i = 0; i<sizeof(tmpbuf);) {
						k = MOH_BUFFER[j++];
						tmpbuf[i++] = (unsigned char)k;
						tmpbuf[i++] = (unsigned char)k;
					}
				}
				Block_TxBuffer[Chan] = tmpbuf;
				Block_TxReadCount[Chan] = 0;
				break;
			default:
				if (Block_TxLength[Chan] == 0) {
					Block_TxLength[Chan] = (2560 * 8);
					StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(450), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
				} else if (Block_TxLength[Chan] > (1024 * 8)) {
					StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab((Block_TxLength[Chan] & (256*8)) ? 450 : 400), StartFreq[Chan], tmpbuf, sizeof(tmpbuf));
				} else { /* ~1s Ruhe */
					memset(&tmpbuf, 0xAA, sizeof(tmpbuf));
				}
				Block_TxBuffer[Chan] = tmpbuf;
        		Block_TxReadCount[Chan] = 0;
        	}
        	break;
		default:
        	break;
		}
	} else if ((Block_Proto[Chan] != BLK_PROTO_TRANSP) && (Block_Proto[Chan] != BLK_PROTO_HDLC)){
		Block_TxLength[Chan] = 0;
	}
#endif /*--- #if defined(SEND_TON_ON_ICx) ---*/
    if (Block_TxLength[Chan] == 0)    /* neue Tx-Daten von E1 holen ? */
    {
        BCHAN BChan = ChanToBChan(Chan);

		if (BChan != NO_CHAN) {
			if (E1_TxFunc != NULL)
			{
				E1_TxFunc(BChan, &Block_TxBuffer[Chan], &Block_TxLength[Chan]);
			}
			if ((Block_TxLength[Chan] == 0) &&
				(Block_ClosePending[Chan] == FALSE) && (Block_Proto[Chan] != BLK_PROTO_HDLC)) {
				if (IC_TxFunc != NULL)
					IC_TxFunc(BChan, &Block_TxBuffer[Chan], &Block_TxLength[Chan]);
			}
		} else {
			Block_ClosePending[Chan] = TRUE;
		}
        Block_TxReadCount[Chan] = 0;

        if (Block_TxLength[Chan] == 0)    /* nichts da zum Senden */
        {
            Block_TxBusy[Chan] = FALSE;
            if (Block_ClosePending[Chan] == TRUE)
            {
                /* Wenn letzte Daten gesendet sind: B-Kanal-Abbau im ISAC */
                /* starten.                                               */
                Block_Deactivate(Chan, TRUE);
            }
            return;
        }
    }

    /* Daten in XFIFO schreiben */
    TxCount = Block_TxLength[Chan];
    if (TxCount > Block_FifoSize[Chan])
    {
        TxCount = Block_FifoSize[Chan];
    }
    Block_TxLength[Chan] -= TxCount;
    Buffer = &Block_TxBuffer[Chan][Block_TxReadCount[Chan]];
    FifoPort = Block_FifoBase[Chan];
    inline_OutpByteBlock(FifoPort, Buffer, TxCount);    /* für FCPCI I oder FCPNP */
    Block_TxReadCount[Chan] += TxCount;

    /* Tx-Kommando schreiben */
    if (Block_Proto[Chan] == BLK_PROTO_HDLC && Block_TxLength[Chan] == 0)
    {
        /* XFIFO senden, Ende des HDLC-Rahmens */
        DHW_SendFifoFrameEnd(Chan);
        if (Block_SIPLoopBChan[Chan] != NO_CHAN) {
            if (E1_RxFunc != NULL)
                E1_RxFunc(Block_SIPLoopBChan[Chan], Buffer, TxCount, BLK_BS_END);
        }
    }
    else
    {
        /* XFIFO senden (kein Rahmenende) */
        DHW_SendFifo(Chan);
#ifdef ECHO_CANCEL
        if ((Block_Proto[Chan] == BLK_PROTO_TRANSP) && (Block_EC[Chan])) {
		    Echo_DataToAnalog(Chan,Buffer,TxCount);
        }
#endif
		if (Block_Proto[Chan] >= BLK_PROTO_HOLDTONE) {
			BCHAN BChan = ChanToBChan(Chan);

			if (BChan != NO_CHAN) {
				if (IC_RxFunc != NULL)
					IC_RxFunc(BChan, Buffer, TxCount);
				if (E1_RxFunc != NULL)
					E1_RxFunc(BChan, Buffer, TxCount, BLK_BS_CONT);
			}
		}
    	/* SIP_LOOP */
        if (Block_SIPLoopBChan[Chan] != NO_CHAN) {
            if (E1_RxFunc != NULL)
                E1_RxFunc(Block_SIPLoopBChan[Chan], Buffer, TxCount, BLK_BS_CONT);
        }
    }

    return;
}

#if defined(NT_MODE)
/*---------------------------------------------------------------------------*\
 * Sendedaten für DNT-Kanal holen (Weiterleitung an E1)
\*---------------------------------------------------------------------------*/
void BLK_NTTx(unsigned char* Buffer, unsigned int* Length)
{
    unsigned char* E1TxBuffer;

    E1_TxFunc(BCHAN_DNT, &E1TxBuffer, Length);
    if (*Length == 0)
    {
        Block_TxBusy[CHAN_DNT] = FALSE;
        return;
    }
    /* ToDo: Umkopieren sparen, erfordert Umbau der Ebene 1 */
    memcpy(Buffer, E1TxBuffer, *Length);
}
#endif

/*---------------------------------------------------------------------------*\
 * Datenpfade (Rx,Tx) neu initialisieren
 * EINGABE - Abort == TRUE  Flush mit Hardware-Tx-Reset
 *                 == FALSE nur BLK-interne Rx/Tx-Verwaltung zurücksetzen
\*---------------------------------------------------------------------------*/
void BLK_Flush(BCHAN BChan, unsigned int Abort)
{
    unsigned int Chan;

    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN)
        return;

	if (Block_Proto[Chan] >= BLK_PROTO_HOLDTONE)        /* nicht bei Holdtone !! */
		return;

#if !defined(NO_BLK_DEBUG)
    CA_PRINTF("[%x]BLK: flush (abort=%d)\n", BChan, Abort);
#endif

    if (Block_RxLength[Chan] != 0 && Block_Proto[Chan] == BLK_PROTO_HDLC)
    {
        /* Bei HDLC: aktueller Rx-Block wird ungültig, also alle Rx-Daten */
        /* bis zum nächsten Blockanfang wegwerfen */
        Block_RxFlush[Chan] = TRUE;
    }
    Block_RxLength[Chan] = 0;
    Block_TxLength[Chan] = 0;
    Block_TxBuffer[Chan] = NULL;

    if (Abort == TRUE)    /* Tx-Pfad im Chip neu initialisieren? */
	{
#ifdef ECHO_CANCEL
        if (Block_Proto[Chan] == BLK_PROTO_TRANSP) {
			Echo_RestartChannel(Chan,2,20);
		}
#endif
        DHW_ResetTransmitter(Chan);
    }
}
