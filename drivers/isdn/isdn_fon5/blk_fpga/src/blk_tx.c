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
#include <linux/ubik2_ul.h>
#include "blk_priv.h"
#include "blk_pcm.h"
#include "blk.h"
#include "critical.h"
#include "debug.h"
#include "capi20.h"
#include "manufx.h"
#include "../../isdn_ab/src/capidef.h"

unsigned char MOH_BUFFER[MOH_BUFFER_SIZE];

/*--- #define SinPCM10Hz ---*/
#define SinPCM25Hz
/*--- #define SinPCM50Hz ---*/
/*-------------------------------------------------------------------------------------------------------------------*\
    sinus - Tabelle 50 Hz Traeger bei 8000 Hz Abtastrate
    PCM codiert
    Generierung von Toenen nur in 50Hz Schritten!
\*-------------------------------------------------------------------------------------------------------------------*/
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
/*-------------------------------------------------------------------------------------------------------------------*\
    sinus - Tabelle 25 Hz Traeger bei 8000 Hz Abtastrate
    PCM codiert
    Generierung von Toenen nur in 25Hz Schritten!
\*-------------------------------------------------------------------------------------------------------------------*/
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

static unsigned int SetToneOnBuffer(unsigned int   Tonefreq,
                                    unsigned int   Startfreq,
                                    unsigned char* Buffer,
                                    unsigned int   Length)
{
    unsigned int i;
    for (i = 0; i < Length; i++)
    {
        Startfreq += Tonefreq;
        if (Startfreq >= sizeof(SinPCMtab)) Startfreq -= sizeof(SinPCMtab);
        Buffer[i] = SinPCMtab[Startfreq];
    }
    return Startfreq; /* for next call */
}

#define Freq_Hz_2_Step_For_SinPCMtab(freq) ((freq + ((8000/sizeof(SinPCMtab)) / 2)) / \
                                            (8000/sizeof(SinPCMtab)))

/*-------------------------------------------------------------------------------------------------------------------*\
 * Sendevorgang anstoßen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_TxStart(BCHAN BChan)
{
    unsigned int Chan;

    /* D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: TxStart", BChan)); */

    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN)
        return;

    EnterCritical();
	if ((Block_TxBusy[Chan] == FALSE)&& (Block_ClosePending[Chan] == FALSE))
    {
        Block_TxBusy[Chan] = TRUE;
        LeaveCritical();
        return;
    }
    LeaveCritical();
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Daten senden
\*-------------------------------------------------------------------------------------------------------------------*/
int Block_Tx(unsigned int Chan, char** TxBuffer, unsigned int* Flags)
{
    unsigned int TxCount = 0;
    unsigned int FrameFlags = FRAME_PCM;
    unsigned int LimitBlockSize = PCM_TRANSFER_SIZE;
    char PCMLoopBuf[UL_VOIP_TRANSFERSIZE];
    unsigned int PCMLoopLength;

    *TxBuffer = NULL;
    if (Block_Active[Chan] == FALSE)
        return 0;

    if (Block_ClosePending[Chan] == FALSE)
    {
        /*--- Buffer muss doppelt so gross sein wegen 8 Bit PCM -> 16 Bit auf gleichen Buffer! ---*/
        static unsigned char tmpbuf[UL_VOIP_TRANSFERSIZE]; 
        static unsigned int StartFreq[CHAN_MAX];
        switch (Block_Proto[Chan]) {
        case BLK_PROTO_DIALTONE:
		case BLK_PROTO_SPECDIALTONE:
			if (Troja_Country == _COUNTRY_IT_) {
            	if (Block_TxLength[Chan] == 0) {
            	    Block_TxLength[Chan] = (2000 * 8);
            	    StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            	} else if ((Block_TxLength[Chan] > (1800 * 8)) ||
            			   ((Block_TxLength[Chan] > (1000 * 8)) && (Block_TxLength[Chan] <= (1600 * 8)))) {
            	    StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            	} else {
            	    memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
	            }
	            Block_TxBuffer[Chan] = tmpbuf;
	            Block_TxReadCount[Chan] = 0;
				break;
			}
            Block_TxLength[Chan] = PCM_TRANSFER_SIZE;
            StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            Block_TxBuffer[Chan] = tmpbuf;
            Block_TxReadCount[Chan] = 0;
            break;
		case BLK_PROTO_HOLD_ALERT_TONE_LINEAR: 
    		LimitBlockSize = UL_VOIP_TRANSFERSIZE;
		case BLK_PROTO_HOLD_ALERT_TONE:
            if (E1_TxFunc != NULL)
            { /* Damit die Daten bei Anwendung nicht überlaufen */
                static unsigned int tBlock_TxLength[CHAN_MAX];
                unsigned char *tBlock_TxBuffer;
                if (tBlock_TxLength[Chan] <= LimitBlockSize)
                {
                    BCHAN BChan = ChanToBChan(Chan);
                    if (BChan != NO_CHAN) {
                        E1_TxFunc(BChan, &tBlock_TxBuffer, &tBlock_TxLength[Chan]);
                    }
                } else {
                    tBlock_TxLength[Chan] -= LimitBlockSize;
                }
            }
        case BLK_PROTO_ALERT_TONE:
            if (Block_TxLength[Chan] == 0) {
                Block_TxLength[Chan] = (5000 * 8);
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4000 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else {
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            }
            Block_TxBuffer[Chan] = tmpbuf;
            Block_TxReadCount[Chan] = 0;
            break;
		case BLK_PROTO_FALLBACK_BUSY_TONE:
			if (Block_TxLength[Chan] == 0) {
                Block_TxLength[Chan] = (5000 * 8);
#if 0 /* Telekom default */
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4650 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4200 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(1400), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (3850 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(1800), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
#else
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4900 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4850 * 8)) {
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4750 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(700), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4700 * 8)) {
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (4600 * 8)) {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(950), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
#endif
            } else if (Block_TxLength[Chan] > (500 * 8)) {
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            } else {
				Block_Proto[Chan] = BLK_PROTO_BUSY_TONE;
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            }
            Block_TxBuffer[Chan] = tmpbuf;
            Block_TxReadCount[Chan] = 0;
            break;
        case BLK_PROTO_BUSY_TONE:
            if (Block_TxLength[Chan] == 0) {
                Block_TxLength[Chan] = (1000 * 8);
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            } else if (Block_TxLength[Chan] > (500 * 8)) {
                memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
            } else {
                StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(425), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
            }
            Block_TxBuffer[Chan] = tmpbuf;
            Block_TxReadCount[Chan] = 0;
            break;
		case BLK_PROTO_HOLDTONE_LINEAR:
    		LimitBlockSize = UL_VOIP_TRANSFERSIZE;
        case BLK_PROTO_HOLDTONE:
            if (E1_TxFunc != NULL)
            { /* Damit die Daten bei Anwendung nicht überlaufen */
                static unsigned int tBlock_TxLength[CHAN_MAX];
                unsigned char *tBlock_TxBuffer;
                if (tBlock_TxLength[Chan] <= LimitBlockSize)
                {
                    BCHAN BChan = ChanToBChan(Chan);
                    if (BChan != NO_CHAN) {
                        E1_TxFunc(BChan, &tBlock_TxBuffer, &tBlock_TxLength[Chan]);
                    }
                } else {
                    tBlock_TxLength[Chan] -= LimitBlockSize;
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
                    memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
                    Block_TxBuffer[Chan] = tmpbuf;
                    Block_TxReadCount[Chan] = 0;
                } else if (Block_TxLength[Chan] == 0) {
                    Block_TxLength[Chan] = MOH_BUFFER_SIZE + (1024 * 8);
                    memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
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
                    memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
                    Block_TxBuffer[Chan] = tmpbuf;
                    Block_TxReadCount[Chan] = 0;
                    break;
                } else if (Block_TxLength[Chan] == 0) {
                    Block_TxLength[Chan] = (MOH_BUFFER_SIZE * 2) + (1024 * 8);
                    memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
                    Block_TxBuffer[Chan] = tmpbuf;
                    Block_TxReadCount[Chan] = 0;
                    break;
                }
DO_4_KHz:
                {
                    unsigned int i, j, k;
                    j = (((MOH_BUFFER_SIZE * 2) - Block_TxLength[Chan]) >> 1);
                    for (i = 0; i<PCM_TRANSFER_SIZE;) {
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
                    StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab(450), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
                } else if (Block_TxLength[Chan] > (1024 * 8)) {
                    StartFreq[Chan] = SetToneOnBuffer(Freq_Hz_2_Step_For_SinPCMtab((Block_TxLength[Chan] & (256*8)) ? 450 : 400), StartFreq[Chan], tmpbuf, PCM_TRANSFER_SIZE);
                } else { /* ~1s Ruhe */
                    memset(&tmpbuf, 0xAA, PCM_TRANSFER_SIZE);
                }
                Block_TxBuffer[Chan] = tmpbuf;
                Block_TxReadCount[Chan] = 0;
            }
            break;
        default:
            break;
        }
    } else if ((Block_Proto[Chan] != BLK_PROTO_TRANSP) && (Block_Proto[Chan] != BLK_PROTO_TRANSP_LINEAR16KHZ) && (Block_Proto[Chan] != BLK_PROTO_TRANSP_LINEAR) && (Block_Proto[Chan] != BLK_PROTO_HDLC)){
        Block_TxLength[Chan] = 0;
    }

    if (Block_TxLength[Chan] == 0) {
        /* neuen Block aus E1 holen */
        Block_TxReadCount[Chan] = 0;
        if (Block_Proto[Chan] == BLK_PROTO_HDLC) {
            FrameFlags |= FRAME_START;
        }
        if (E1_TxFunc != NULL) {
			if(Block_Proto[Chan] == BLK_PROTO_TRANSP_LINEAR || Block_Proto[Chan] == BLK_PROTO_TRANSP_LINEAR16KHZ
				/*--- wir bekommen schon Linear-Daten ---*/
#if defined(PLC)
                    /*--- wenn PLC gemacht wird, so sind die Zieldaten bereits 16 Bit ---*/
                    || Block_Proto[Chan] == BLK_PROTO_TRANSP
#endif/*--- #if defined(PLC) ---*/
            ) {
				FrameFlags &= ~FRAME_PCM;
			}
			E1_TxFunc(ChanToBChan(Chan), &Block_TxBuffer[Chan], &Block_TxLength[Chan]);
        }
    }

    if (Block_TxLength[Chan] == 0) {
        /* nichts da zum Senden */
        Block_TxBusy[Chan] = FALSE;
        return 0;
    }

    LimitBlockSize = (FrameFlags & FRAME_PCM) ? PCM_TRANSFER_SIZE : UL_VOIP_TRANSFERSIZE;
    TxCount = Block_TxLength[Chan];
    if (TxCount > LimitBlockSize) {
        TxCount = LimitBlockSize;
    }
    *TxBuffer                = &Block_TxBuffer[Chan][Block_TxReadCount[Chan]];
    Block_TxLength[Chan]    -= TxCount;
    Block_TxReadCount[Chan] += TxCount;
    /* Tx-Kommando schreiben */
    if (Block_Proto[Chan] == BLK_PROTO_HDLC) {
        if (Block_TxLength[Chan] == 0) {
            FrameFlags |= FRAME_END;
        }
        if (Block_SIPLoopBChan[Chan] != NO_CHAN) {
            if (E1_RxFunc != NULL) {
                E1_RxFunc(Block_SIPLoopBChan[Chan], (unsigned char*)(*TxBuffer), TxCount, (FrameFlags & FRAME_END) ? BLK_BS_END : BLK_BS_CONT);
            }
        }
    } else {
		if (Block_Proto[Chan] >= BLK_PROTO_HOLDTONE) {
			BCHAN BChan = ChanToBChan(Chan);

			if (BChan != NO_CHAN) {
				if (E1_RxFunc != NULL) {
					if (Block_Proto[Chan] >= BLK_PROTO_HOLDTONE_LINEAR) {
						PCMLoopLength = Block_PCM8to16((signed short *)PCMLoopBuf, (unsigned char*)(*TxBuffer), TxCount);
						E1_RxFunc(BChan, PCMLoopBuf, PCMLoopLength, BLK_BS_CONT);
					} else {
						E1_RxFunc(BChan, (unsigned char*)(*TxBuffer), TxCount, BLK_BS_CONT);
					}
                }
			}
		}
    	/* SIP_LOOP */
        if (Block_SIPLoopBChan[Chan] != NO_CHAN) {
            if (E1_RxFunc != NULL) {
                if(FrameFlags & FRAME_PCM) {
                	if (Block_SIPLoop_Proto[Block_SIPLoopBChan[Chan]] == BLK_PROTO_TRANSP_LINEAR) {
						PCMLoopLength = Block_PCM8to16((signed short *)PCMLoopBuf, (unsigned char*)(*TxBuffer), TxCount);
                	    E1_RxFunc(Block_SIPLoopBChan[Chan], PCMLoopBuf, PCMLoopLength, BLK_BS_CONT);
                	} else {
                	    /*--- Telefonie will Daten immer als PCM ---*/
                    	E1_RxFunc(Block_SIPLoopBChan[Chan], (unsigned char*)(*TxBuffer), TxCount, BLK_BS_CONT);
					}
                 } else {
                	if (Block_SIPLoop_Proto[Block_SIPLoopBChan[Chan]] == BLK_PROTO_TRANSP_LINEAR) {
                    	E1_RxFunc(Block_SIPLoopBChan[Chan], (unsigned char*)(*TxBuffer), TxCount, BLK_BS_CONT);
                	} else {
                	    /*--- Telefonie will Daten immer als PCM ---*/
                	    PCMLoopLength = Block_PCM16to8(PCMLoopBuf,(signed short *)(*TxBuffer), TxCount);
                	    E1_RxFunc(Block_SIPLoopBChan[Chan], PCMLoopBuf, PCMLoopLength, BLK_BS_CONT);
					}
                }
            }
        }
    }

    *Flags = FrameFlags;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: tx[%d, left:%d], START=%d END=%d ERROR=%d \n",
                 ChanToBChan(Chan), TxCount, Block_TxLength[Chan], (FrameFlags & FRAME_START) ? 1 : 0,
                                                                   (FrameFlags & FRAME_END) ? 1 : 0,
                                                                   (FrameFlags & FRAME_ERROR) ? 1 : 0));
    return TxCount;
}

/*-------------------------------------------------------------------------------------------------------------------*\
 * Datenpfade (Rx,Tx) neu initialisieren
 * EINGABE - Abort == TRUE  Flush mit Hardware-Tx-Reset
 *                 == FALSE nur BLK-interne Rx/Tx-Verwaltung zurücksetzen
\*-------------------------------------------------------------------------------------------------------------------*/
void BLK_Flush(BCHAN BChan, unsigned int Abort)
{
    unsigned int Chan;

    D_PRINTF_BLK(DEBUG_SUBID_BLK_MAIN, DEBUG_LEVEL_TRACE, ("[%x]BLK: flush (abort=%d)", BChan, Abort));

    Chan = BChanToChan(BChan);
    if (Chan == NO_CHAN)
        return;

    if (Block_RxLength[Chan] != 0 && Block_Proto[Chan] == BLK_PROTO_HDLC)
    {
        /* Bei HDLC: aktueller Rx-Block wird ungültig, also alle Rx-Daten */
        /* bis zum nächsten Blockanfang wegwerfen */
        Block_RxFlush[Chan] = TRUE;
    }
    Block_RxLength[Chan] = 0;

    /*--- if (Abort == TRUE) ---*/    /* Tx-Pfad im Chip neu initialisieren? */
	/*--- { ---*/
    /*--- } ---*/
}
