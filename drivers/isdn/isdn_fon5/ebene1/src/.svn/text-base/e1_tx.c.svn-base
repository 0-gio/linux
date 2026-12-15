/*---------------------------------------------------------------------------*\
 *
 *  $Id: e1_tx.c 1.1 2004/01/26 12:22:58Z mpommerenke Exp $
 * 
 *  $Log: e1_tx.c $
 *  Revision 1.1  2004/01/26 12:22:58Z  mpommerenke
 *  Initial revision
 *  Revision 1.21  2003/02/13 15:06:00Z  NPansch
 *  - NP: neues Fax-Modell: Daten hoch-/runterreichen innerhalb der Fax-Lib
 *  Revision 1.20  2003/01/17 10:09:00Z  NPansch
 *  - NP: ATM: Tx-Encode-Buffer vom Stack in den Heap verlagert
 *  Revision 1.19  2002/12/20 12:28:51Z  NPansch
 *  - NP: Bugfix ATM: illegale Wiederverwendung des Tx-Buffers beseitigt
 *  Revision 1.18  2002/10/15 14:19:17Z  NPansch
 *  - NP: ATM für USB-Controller integriert (F!C DSL USB)
 *  Revision 1.17  2001/11/19 14:51:47Z  NPansch
 *  - NP: ATM: lästige Debugmeldung entfernt
 *  Revision 1.16  2001/06/01 11:40:51Z  NPansch
 *  - NP/MB/RS: Ergänzung für M3
 *  Revision 1.15  2001/05/31 13:53:50Z  NPansch
 *  - NP: ATM: "WAZ control channel" eingeführt;
 *        ADSL/ATM auf den zweiten Controller verschoben
 *  Revision 1.14  2001/05/11 08:54:14Z  NPansch
 *  - NP: Korrektur Debug-Ausgabe
 *  Revision 1.13  2001/04/05 14:49:33Z  NPansch
 *  - NP: ATM: Entfernung der Manufacturer-Infos aus dem ATM-Datenpfad
 *  Revision 1.12  2001/03/14 15:17:46Z  NPansch
 *  - NP: Integration des ATM-Protokolls
 *  Revision 1.11  2000/07/31 08:31:47Z  NPansch
 *  - NP: Definition von assert() jetzt in basetype.h
 *  Revision 1.10  2000/02/08 09:31:46Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert;
 *        Behandlung von ISO 3309 als "Remote"-Protokoll geändert
 *  Revision 1.9  2000/01/25 15:14:33Z  NPansch
 *  - NP: ISO 3309 vollständig eingebaut
 *  Revision 1.8  1999/12/14 15:35:40Z  NPansch
 *  - NP: warning beseitigt
 *  Revision 1.7  1999/09/16 15:54:40Z  NPansch
 *  - NP: Initialisierung überarbeitet
 *  Revision 1.6  1999/08/06 13:38:15Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.5  1999/04/06 12:14:33  NPANSCH
 *  - NP: Schutz für Fax-Cache
 *  Revision 1.4  1999/01/22 12:20:30  NPANSCH
 *  - NP: Aufteilung E1-Header
 *  Revision 1.3  1998/12/22 13:03:53  HJOrtmann
 *  - NP: vollduplex, neue BLK-Schnittstelle
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "basetype.h"
#include "e1_priv.h"
#include "messages.h"
#include "debug.h"
#include "blk.h"
#include "analog.h"
#include "i33.h"

#if defined(FAX)
#include "cache.h"
#endif

#if defined(ATM)
#include "atm.h"
#endif

#if defined(NT_MODE)
#include "e1_wrap.h"
#include "e1_d2l.h"
#include "ext.h"
#include "d2l_sysi.h"
#endif

#if CONFIG_FBOX_UBIK2 == 1
#define TRANSPARENT_BLOCK_SIZE      128
#endif /*--- #if CONFIG_FBOX_UBIK2 == 1 ---*/

#if defined(__BIG_ENDIAN)
/*--------------------------------------------------------------------------------*\
 * dest kann auch src sein
\*--------------------------------------------------------------------------------*/
void le_be_cpy(unsigned char *dest, unsigned char *src, unsigned int len) {
    unsigned int i;
    for(i = 0; i  < len/2; i++) {
        register unsigned char v1, v2;
        v1 = *src++;
        v2 = *src++;
        *dest++ = v2;
        *dest++ = v1;
    }
}
#endif/*--- #if defined(__BIG_ENDIAN) ---*/

/*---------------------------------------------------------------------------*\
 * HDLC-Datenblock erzeugen und Größe zurückgeben
\*---------------------------------------------------------------------------*/
static unsigned int EncodeHDLCData(E1_TXDATA TxInfo, BYTE* OutBuff)
{
    unsigned int BuffCnt;
    unsigned int Size = 0;

    for(BuffCnt = 0; BuffCnt < E1_MAX_BUFF; BuffCnt++)    /* alle Teilblöcke */
    {
        if (TxInfo[BuffCnt].Bufferlen > 0)
        {
            _fmemcpy(OutBuff + Size, TxInfo[BuffCnt].pBuffer,
                     TxInfo[BuffCnt].Bufferlen);
            Size += TxInfo[BuffCnt].Bufferlen;
        }
    }
    return Size;               /* Größe des gesamten Datenblocks zurückgeben */
}

#if defined(PLC)
/*---------------------------------------------------------------------------*\
 * Format-Funktion für direkt bittransparente PLC-Daten 
 * Mode 0: Linaer -> Linaer
 * Mode 1: 8 Bit PCM -> Linear
 * Mode 2: 8 Bit PCM  -> 8 Bit PCM 
\*---------------------------------------------------------------------------*/
static BOOL EncodeTranspDataPLC(struct SPLCState *plc, E1_TXDATA TxInfo, BYTE **OutBuff, unsigned int *FillCnt, unsigned int Mode) {
    unsigned int BuffCnt, tail;
    unsigned char *Buffer = *OutBuff;

#if defined(E1_DEBUG)
    CA_PRINTF("E1: EncodeTranspDataPLC[SIZE:%d]\n", *FillCnt);
#endif

    for (BuffCnt = 0; BuffCnt < E1_MAX_BUFF; BuffCnt++) {/* B2-Daten kopieren */
        switch(Mode) {
            case 0:
                /*--- Mode 0: Linaer -> Linaer ---*/
                tail = min(TxInfo[BuffCnt].Bufferlen, *FillCnt);
                if (tail == 0) break;
                PLCProcessReceivedSamples(plc, TxInfo[BuffCnt].pBuffer, (short *)Buffer, tail / sizeof(short));
                *FillCnt -= tail, Buffer += tail;
                TxInfo[BuffCnt].pBuffer += tail, TxInfo[BuffCnt].Bufferlen -= tail; 
                break;
            case 1:
                /*--- Mode 1: 8 Bit PCM -> Linear ---*/
                tail = min(TxInfo[BuffCnt].Bufferlen, *FillCnt / sizeof(short));
                if (tail == 0) break;
                PLCProcessReceivedSamples(plc, TxInfo[BuffCnt].pBuffer, (short *)Buffer, tail);
                *FillCnt -= tail * sizeof(short), Buffer += tail * sizeof(short);
                TxInfo[BuffCnt].pBuffer += tail, TxInfo[BuffCnt].Bufferlen -= tail; 
                break;
            case 2:
                /*--- Mode 2: 8 Bit PCM  -> 8 Bit PCM ---*/ 
                tail = min(TxInfo[BuffCnt].Bufferlen, *FillCnt);
                if (tail == 0) break;
                PLCProcessReceivedSamples(plc, TxInfo[BuffCnt].pBuffer, (short *)Buffer, tail);
                *FillCnt -= tail, Buffer += tail;
                TxInfo[BuffCnt].pBuffer += tail, TxInfo[BuffCnt].Bufferlen -= tail; 
                break;
        }
        if(*FillCnt == 0) {
            *OutBuff = Buffer;
             return (TxInfo[E1_MAX_BUFF - 1].Bufferlen == 0)  /* alles  ? */
                       ? TRUE                                    /*   ja     */
                       : FALSE;                                  /*   nein   */

        }
    }
    *OutBuff = Buffer;
    return TRUE;                                   /* alle B2-Daten gesendet */
}
#else/*--- #if defined(PLC) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static BOOL EncodeTranspData(unsigned int B1_Proto, E1_TXDATA TxInfo, BYTE **OutBuff, unsigned int *FillCnt) {
    unsigned int BuffCnt, tail;
    unsigned char *Buffer = *OutBuff;

#if defined(E1_DEBUG) && 0
    CA_PRINTF("E1: EncodeTranspData[SIZE:%d]\n", *FillCnt);
#endif

    for (BuffCnt = 0; BuffCnt < E1_MAX_BUFF; BuffCnt++) {/* B2-Daten kopieren */
        tail = min(TxInfo[BuffCnt].Bufferlen, *FillCnt);
        if(tail) {
            switch(B1_Proto) {
#if defined(__BIG_ENDIAN)
                case BLK_PROTO_TRANSP_LINEAR:  
                case BLK_PROTO_TRANSP_LINEAR16KHZ:  
                    le_be_cpy(Buffer, TxInfo[BuffCnt].pBuffer, tail);
                    break;
#endif/*--- #if defined(__BIG_ENDIAN) ---*/
                default:
                    memcpy(Buffer, TxInfo[BuffCnt].pBuffer, tail);
                    break;
            }
            *FillCnt -= tail, Buffer += tail;
            TxInfo[BuffCnt].pBuffer += tail, TxInfo[BuffCnt].Bufferlen -= tail; 
        }
        if(*FillCnt == 0) {
            *OutBuff = Buffer;
             return (TxInfo[E1_MAX_BUFF - 1].Bufferlen == 0)  /* alles  ? */
                       ? TRUE                                    /*   ja     */
                       : FALSE;                                  /*   nein   */

        }
    }
    *OutBuff = Buffer;
    return TRUE;                                   /* alle B2-Daten gesendet */
}
#endif/*--- #if defined(PLC) ---*/

/*---------------------------------------------------------------------------*\
 * Erstellen eines zu sendenden Blocks
 * EINGABE - Kanal-Kennung
 * AUSGABE - Anzahl Zeichen des erstellten Blocks
 * GLOBAL  - Der Block wird in E1_TxFormatBuff eingetragen.
\*---------------------------------------------------------------------------*/
static unsigned int BuildBlock(BCHAN BChan)
{
    E1_DATA* E1DataPtr;
    unsigned int BlockSize;   /* Größe des zu sendenden Blocks in Bytes      */
    unsigned int FillCnt;     /* Anzahl noch in den Puffer zu schreib. Bytes */
    BYTE*    Buffer;
    unsigned int GetNewE2Data;  
    unsigned int Finished;    /* TRUE: B2-Datenbereich vollständig gesendet  */
#if defined(ATM)
    int          ValidCell;
#endif
#if defined(DTMF)
	static BYTE dummyBuffer[MAX_BLOCK_SIZE];
	unsigned int DTMF_Data = FALSE;
#endif

    E1_ACCESS(BChan);

#if CONFIG_FBOX_UBIK2 == 1
    if(GET_MODE_MAIN(E1_Mode) == MODE_MAIN_TRANSP) {
        BlockSize = TRANSPARENT_BLOCK_SIZE;
    } else {
        BlockSize = E1_CurrentBlkSize; /* Durchsatzregulierung Senden <> Empfang */
    }
#else /*--- #if CONFIG_FBOX_UBIK2 == 1 ---*/
#if defined(PLC)
    if(E1_plcmode == 1) {
        /*--- Blockebene erwartet Linear-Daten schickt aber weiterhin 8 Bit nach oben also Balance-Mechanismus überlisten ---*/ 
        BlockSize = E1_CurrentBlkSize * sizeof(short); /* Durchsatzregulierung Senden <> Empfang */
    } else 
#endif/*--- #else ---*//*--- #if defined(PLC) ---*/
        BlockSize    = E1_CurrentBlkSize; /* Durchsatzregulierung Senden <> Empfang */
#endif /*--- #else ---*/ /*--- #if CONFIG_FBOX_UBIK2 == 1 ---*/
    FillCnt = BlockSize;           /* gesamter Puffer noch zu füllen         */
    Buffer = E1_TxFormatBuff;
#if defined(DTMF)
    if (GET_MODE_DTMF(E1_Mode))          /* prüfen, ob DTMF-Daten vorhanden  */
    {
#if defined(PLC)
	    if(E1_plcmode == 1) {
       		unsigned int DTMFBlockSize = BlockSize / sizeof(short);
        	if (DTMF_TxHandler(BChan, &(dummyBuffer[0]), DTMFBlockSize) > 0) { /* Daten holen    */
				Block_PCM8to16((signed short *)(Buffer),
							   (unsigned char*)&(dummyBuffer[0]), DTMFBlockSize);
    			Buffer = dummyBuffer; /* unten die DTMF-Daten nicht wieder ueberschreiben!!! */
				DTMF_Data = TRUE;
		    }
		} else
#endif/*--- #if defined(PLC) ---*/
        if (DTMF_TxHandler(BChan, Buffer, BlockSize) > 0) { /* Daten holen    */
    		Buffer = dummyBuffer; /* unten die DTMF-Daten nicht wieder ueberschreiben!!! */
			DTMF_Data = TRUE;
		}
    }
#endif

#if defined(ATM)
    if (GET_MODE_MAIN(E1_Mode) == MODE_MAIN_ATM)
    {
        BlockSize = 0;
        FillCnt = BLK_GetTxSize();      /* maximale Sendegröße holen */
        assert(FillCnt <= E1_MaxBlockSize);
    }
#endif
    GetNewE2Data = FALSE;
    do
    {
        if (E1_B2TxDataHandle == UNDEF_B2DATA &&
            GET_MODE_MAIN(E1_Mode) != MODE_MAIN_FAX)       /* neue B2-Daten holen  */
        {
            memset(&E1_TxInfo, 0, sizeof(E1_TxInfo));    /* Tx-Info init.    */
#if defined(NT_MODE)
            /* ToDo: ISDN-NT-B-Kanäle ? */
            if (IsDChanNT(BChan))
            {
                E1_B2TxDataHandle = D1_GetTxData(BChan, E1_TxInfo);
            }
            else
#endif
            {
                E1_B2TxDataHandle = (*E1_TxIrqHandler)(BChan, E1_TxInfo);
            }

#if defined(E1_DEBUG) && 0
            CA_PRINTF("[%x]E1: B2Tx_IrqHandler -> %x\n", BChan,
                       E1_B2TxDataHandle);
            if (E1_B2TxDataHandle != UNDEF_B2DATA)
            	CA_PRINTF("[%x]E1: BuffLen[%d %d %d]\n", BChan,
                          E1_TxInfo[0].Bufferlen,
                          E1_TxInfo[1].Bufferlen,
                          E1_TxInfo[2].Bufferlen);
#endif

#if defined(ATM)
            if (GET_MODE_MAIN(E1_Mode) == MODE_MAIN_ATM)
            {
                if (E1_B2TxDataHandle != UNDEF_B2DATA)
                {
                    unsigned int l;
                    int          er;
                    l = EncodeHDLCData(E1_TxInfo, E1_ATMEncodeBuffer);
                    if ((er = ATM_TxDataReq(E1_ATMVcc, E1_ATMEncodeBuffer, l)) != 0)
                    {
#if defined(E1_DEBUG) 
CA_PRINTF("E1: ATM_TxDataReq() failed(%d): Tx-Confirmation(%p)\n", er, (void*)E1_B2TxDataHandle);
#endif
                        E2_ENQUEUE32(PH_DATA_CONF, E1_B2TxDataHandle, 0, BChan);
                        E1_B2TxDataHandle = UNDEF_B2DATA;
                        continue;
                    }
                }
                else if (GetNewE2Data == TRUE)
                {
                    return BlockSize;
                }
            }
#endif
        }

        Finished = FALSE;
        GetNewE2Data = FALSE;
        switch (GET_MODE_MAIN(E1_Mode))
        {
        case MODE_MAIN_HDLC:
            /* Bei HDLC wird die Blocklänge auf die Länge des von E2         */
            /* übergebenen Blocks angepaßt, so daß genau ein HDLC_Block nach */
            /* unten gegeben wird.                                           */
            /* bei leerem E1_TxInfo -> BlockSize = 0                         */
            BlockSize = EncodeHDLCData(E1_TxInfo, Buffer);
            FillCnt = 0;
            Finished = TRUE;
            break;

#if defined(ATM)
        case MODE_MAIN_ATM:
            do 
            {
                /* Return atm_get_cell(): 0 = OK, mehr verfügbar          */
                /*                        1 = OK, dies ist letzte Zelle   */
                /*                       -1 = leer, keine Daten verfügbar */
                ValidCell = ATM_TxIrqHandler(Buffer);
                if (ValidCell == -1)
                {
                    break;
                }

                Buffer += ATM_BLOCKSIZE_ALIGNED;
                BlockSize += ATM_BLOCKSIZE_ALIGNED;
            } while (FillCnt - BlockSize >= ATM_BLOCKSIZE_ALIGNED);
    
            if (ValidCell == -1)
            {
                /* Nichts mehr da: */
                Finished = TRUE;
                GetNewE2Data = TRUE;
            }
            break;
#endif

        case MODE_MAIN_TRANSP:
            {
                if (E1_B2TxDataHandle == UNDEF_B2DATA)
                {
#if CONFIG_FBOX_UBIK2 == 1
#if !defined(PLC)
					/*--- CA_PRINTF("SoftXDU"); ---*/
#if defined(DTMF)
					if (DTMF_Data == TRUE) {
    					break; /* DTMF-Daten!!! */
					}
#endif /*--- #if defined(DTMF) ---*/
                    return TRANSPARENT_BLOCK_SIZE - FillCnt;
#endif/*--- #if !defined(PLC) ---*/
#endif /*--- #else ---*/ /*--- #if CONFIG_FBOX_UBIK2 == 1 ---*/
#if defined(PLC)
                    switch(E1_plcmode) {
                        case 0:
                        case 1:
                            /*--- 8/16 Bit -> 16 Bit ---*/
                            PLCSynthesizeSamples(&E1_plc, (short *)Buffer, FillCnt / sizeof(short));
                            break;
                        case 2:
                            /*--- 8 Bit -> 8 Bit ---*/
                            PLCSynthesizeSamples(&E1_plc, (short *)Buffer, FillCnt / sizeof(char));
                            break;
                    }
#else/*--- #if defined(PLC) ---*/
#if defined(DTMF)
					if (DTMF_Data == TRUE) {
    					break; /* DTMF-Daten!!! */
					}
#endif /*--- #if defined(DTMF) ---*/
/*--- PCM-Router-Modell: PLC wird im Router gemacht, weniger Daten geben erlaubt! ---*/
                    BlockSize = BlockSize - FillCnt;
#endif/*--- #if defined(PLC) ---*/
                    break;
                }
            }
#if defined(PLC)
            Finished = EncodeTranspDataPLC(&E1_plc, E1_TxInfo, &Buffer, &FillCnt, E1_plcmode);
#else/*--- #if defined(PLC) ---*/
            Finished = EncodeTranspData(E1_BLKProto, E1_TxInfo, &Buffer, &FillCnt);
#endif/*--- #else ---*//*--- #if defined(PLC) ---*/
            if (FillCnt > 0)
            {
                /* wenn Block nicht voll -> weitere Daten von oben holen */
                GetNewE2Data = TRUE;
            }
            break;

#if defined(GSM) || defined(M3)
        case MODE_MAIN_ISO3309:
            if (E1_RemoteProtocol & (1 << CAP20_B1_ISO3309)) 
            {
                /* Remote-ISO -> V.110 wird in BLK-Ebene kodiert. Der ISO-   */
                /* Block wird komplett in einem Stück nach unten gegeben.    */
                BlockSize = EncodeHDLCData(E1_TxInfo, Buffer);
                FillCnt = 0;
                Finished = TRUE;
                break;
            }
            /* im Normalfall V.110-Kodierung durchführen, KEIN break */
#endif

#if defined(V110)
        case MODE_MAIN_V110:
            Finished = (V110_TxHandler(BChan, E1_TxInfo, Buffer, FillCnt) == 1) ? TRUE : FALSE;
            break;
#endif

#if defined(FAX)
        case MODE_MAIN_FAX:
            EnterCacheSensitiveCode();
            FAX_TxIrqHandler(BChan, Buffer, FillCnt); 
            LeaveCacheSensitiveCode();
            break;
#endif

#if defined(MODEM)
        case MODE_MAIN_MODEM:
            Finished = (MODEM_TxHandler(BChan, E1_TxInfo, Buffer, FillCnt) == 1) ? TRUE : FALSE;
            break;
#endif

        default:
            assert(0);
            break;
        }

        /* vollständig gesendeten B2-Handle freigeben */
        if ((Finished == TRUE) && (E1_B2TxDataHandle != UNDEF_B2DATA))
        {
#if defined(GSM) || defined(M3)
            if (GET_MODE_MAIN(E1_Mode) == MODE_MAIN_ISO3309)
                I33_IrqConf(BChan);
#endif
            E2_ENQUEUE32(PH_DATA_CONF, E1_B2TxDataHandle, 0, BChan);
            E1_B2TxDataHandle = UNDEF_B2DATA;
        }
    } while (GetNewE2Data);
                   

    return BlockSize;
}

/*---------------------------------------------------------------------------*\
 * Callback-Funktion für Sendebereitschaft
\*---------------------------------------------------------------------------*/
#if defined(C4) || (defined(ATM) && !defined(ATM_USB))
unsigned int E1_TxData(BCHAN BChan, BYTE* Buffer)
{
    unsigned int Size;
    E1_DATA* E1DataPtr;


    E1_ACCESS(BChan);
                               /* Anforderung ignorieren, wenn Kanal inaktiv */
    if (E1_InitStatus != INIT_ACTIVE ||
        (E1_WaitForBLKClose == TRUE) ||
        (E1_Active == FALSE && E1_WaitForBLKOpen == FALSE
#if defined(ATM) && defined(WAZ_ON)
         && (E1_ATMControlChannelState == ATM_CCSTATE_CLOSED || 
             BChan != E1_ATMControlChannel)
#endif
        ))
    {
        return 0;
    }

    E1_TxFormatBuff = Buffer;
    Size = BuildBlock(BChan);                 /* Übergabe des Datenbereichs */

#if defined(E1_DEBUG) && 0
    if (Size > 0)
        CA_PRINTF("[%x]E1: TxData called [SIZE:%d]\n", BChan, Size);
#endif

    return Size;
}

#else /* defined(C4) || (defined(ATM) && !defined(ATM_USB)) */
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int E1_TxData(BCHAN BChan, BYTE** Buffer, unsigned int* Size)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);

                               /* Anforderung ignorieren, wenn Kanal inaktiv */
    if (E1_InitStatus != INIT_ACTIVE ||
        (E1_Active == FALSE && E1_WaitForBLKOpen == FALSE))    
    {
        *Size = 0;                               /* leeren Block zurückgeben */
        *Buffer = NULL;                              
        return 0;
    }

    *Size = BuildBlock(BChan);                 /* Übergabe des Datenbereichs */
    *Buffer = E1_TxFormatBuff;                   

#if defined(E1_DEBUG) && 0
    CA_PRINTF("[%x]E1: TxData called [SIZE:%d]\n", BChan, *Size);
#endif

    return (*Size == 0 ? 0 : 1);
}
#endif /* defined(C4) || (defined(ATM) && !defined(ATM_USB)) */

#if defined(ATM)
/*-------------------------------------------------------------------------------------*\
 * TxStart für ATM: 
 *   Wenn das ATM-Modul selbständig Tx generiert, kann es hiermit den
 *   Tx-Callback-Mechanismus starten.
\*-------------------------------------------------------------------------------------*/
void E1_ATMTxStart(void)
{
#if defined(E1_DEBUG) && 0
CA_PRINTF("E1: ATM tx start at %d\n", CA_MSEC());
#endif
    BLK_TxStart(ATM_BCHAN);
}
#endif

