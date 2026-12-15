/*---------------------------------------------------------------------------*\
 *
 *  $Id: i33_tx.c 1.1 2004/01/26 12:23:14Z mpommerenke Exp $
 * 
 *  $Log: i33_tx.c $
 *  Revision 1.1  2004/01/26 12:23:14Z  mpommerenke
 *  Initial revision
 *  Revision 1.10  2001/06/01 11:41:32Z  NPansch
 *  - NP/MB/RS: Ergänzung für M3
 *  Revision 1.9  2000/02/15 15:47:55Z  NPansch
 *  - NP: Warnings beseitigt
 *  Revision 1.8  2000/02/08 09:10:30Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert
 *  Revision 1.7  2000/01/25 15:14:35Z  NPansch
 *  - NP: ISO 3309 vollständig eingebaut
 *  Revision 1.6  1999/08/06 13:38:16Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.5  1999/03/10 12:50:16  NPANSCH
 *  - NP: Fehler in CRC-Behandlung korrigiert; Tx-Limit für V.110
 *  Revision 1.4  1999/01/22 12:05:59  NPANSCH
 *  - NP: zusätzliche Variante der CRC-Prüfsumme (low-byte first)
 *  Revision 1.3  1998/12/22 13:03:24  HJOrtmann
 *  - NP: Bugs fixed
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/ 
#include "e1_priv.h"
#define _I33_H_PRIVATE
#include "i33.h"
#include "critical.h"
#include "messages.h"

/*---------------------------------------------------------------------------*\
 * ISO3309-Formatierung
\*---------------------------------------------------------------------------*/
unsigned int I33_Format(unsigned int BChan) 
{
    I33_DATA*      I33Data; 
    unsigned int   TxHandle;
    E1_TXDATA      TxInfo;         /* Aufnahme von B2-Datenbl.   */
    unsigned char* Data;
    unsigned int   BuffCnt;
#if !defined(M3)
    unsigned int   Crc;
    unsigned char  ch;
    unsigned int   Count;
#endif    

    I33Data = I33Access(BChan);

    /* wenn bereits ein Block in Bearbeitung ist -> raus */
    if (I33Data->TxHandle != UNDEF_B2DATA) 
        return FALSE;

    /* nächsten Block aus E2 holen */
    Data = I33Data->TxBuffer;
    memset(&TxInfo, 0, sizeof(TxInfo));    /* Tx-Info init.    */
    EnterCritical();
    TxHandle = B2Tx_IrqHandler(BChan, TxInfo); 
    LeaveCritical();

    /* wenn keine E2-Tx-Daten mehr da sind -> raus */
    if (TxHandle == UNDEF_B2DATA) 
        return FALSE;

#if defined(M3)
    for(BuffCnt = 0; BuffCnt < E1_MAX_BUFF; BuffCnt++) {
		memcpy(Data,TxInfo[BuffCnt].pBuffer, TxInfo[BuffCnt].Bufferlen);
		Data+=TxInfo[BuffCnt].Bufferlen;
	}
#else
    /* Block vollständig nach ISO 3309 kodieren */
    Crc     = (unsigned short)-1;
    *Data++ = I33_CHAR_FLAG;

    for(BuffCnt = 0; BuffCnt < E1_MAX_BUFF; BuffCnt++) {
        for(Count = 0 ; Count < TxInfo[BuffCnt].Bufferlen ; Count++) {
            ch = TxInfo[BuffCnt].pBuffer[Count];
            if (I33Data->CrcMode & CRCMODE_NEW_CRC)
                I33_DoNewCRC(&Crc, ch);
            else
                I33_DoOldCRC(&Crc, ch);
            if(ch == I33_CHAR_FLAG || ch == I33_CHAR_CTRL) {
                *Data++ = I33_CHAR_CTRL;
                ch     ^= (1 << 5);
            }
            *Data++ = ch;
        }
    }
    I33_FinishCRC(&Crc); 
    if (I33Data->CrcMode & CRCMODE_HIGH_BYTE_FIRST) {
        ch = (BYTE)((Crc & 0xFF00) >> 8); /* Crc-HighByte */
        if(ch == I33_CHAR_FLAG || ch == I33_CHAR_CTRL) {
            *Data++ = I33_CHAR_CTRL;
            ch     ^= (1 << 5);
        }
        *Data++ = ch;
        ch = (BYTE)(Crc & 0xFF);          /* Crc-LowByte  */
        if(ch == I33_CHAR_FLAG || ch == I33_CHAR_CTRL) {
            *Data++ = I33_CHAR_CTRL;
            ch     ^= (1 << 5);
        }
        *Data++ = ch;
    } else {
        ch = (BYTE)(Crc & 0xFF);          /* Crc-LowByte  */
        if(ch == I33_CHAR_FLAG || ch == I33_CHAR_CTRL) {
            *Data++ = I33_CHAR_CTRL;
            ch     ^= (1 << 5);
        }
        *Data++ = ch;
        ch = (BYTE)((Crc & 0xFF00) >> 8); /* Crc-HighByte */
        if(ch == I33_CHAR_FLAG || ch == I33_CHAR_CTRL) {
            *Data++ = I33_CHAR_CTRL;
            ch     ^= (1 << 5);
        }
        *Data++ = ch;
    }
    *Data++ = I33_CHAR_FLAG;
#endif /*--- #else defined(M3) ---*/

    I33Data->TxLength = (unsigned int)Data - (unsigned int)I33Data->TxBuffer;
    /* Handle erst setzen, wenn der Block vollständig zum Senden bereit ist. */
    /* Der gesetzte Handle bedeutet Freigabe zum Senden !!!                  */
    I33Data->TxHandle = TxHandle; 
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 * spezieller ISO3309-IRQ-Handler, (formatierte ISO3309 Tx-Daten holen)
\*---------------------------------------------------------------------------*/
unsigned int I33_IrqHandler(unsigned int BChan, E1_TXDATA TxInfo) 
{
    I33_DATA* I33Data; 

    I33Data = I33Access(BChan);

    if (I33Data->TxHandle == UNDEF_B2DATA) 
        return UNDEF_B2DATA;

    TxInfo[0].Bufferlen = I33Data->TxLength;
    TxInfo[0].pBuffer   = I33Data->TxBuffer;
    return I33Data->TxHandle;
}

/*---------------------------------------------------------------------------*\
 * Abschluß des vollständig gesendeten ISO3309-Block
\*---------------------------------------------------------------------------*/
void I33_IrqConf(unsigned int BChan) 
{
    I33_DATA* I33Data; 

    I33Data = I33Access(BChan);

    assert(I33Data->TxHandle != UNDEF_B2DATA);
    I33Data->TxHandle = UNDEF_B2DATA;

    E1_ENQUEUE32(PH_DATA_REQ, 0, 0, BChan);
}
