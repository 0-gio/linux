/*---------------------------------------------------------------------------*\
 *
 *  $Id: i33_rx.c 1.1 2004/01/26 12:23:11Z mpommerenke Exp $
 * 
 *  $Log: i33_rx.c $
 *  Revision 1.1  2004/01/26 12:23:11Z  mpommerenke
 *  Initial revision
 *  Revision 1.7  2000/01/25 15:14:35Z  NPansch
 *  - NP: ISO 3309 vollständig eingebaut
 *  Revision 1.6  1999/08/06 13:38:16Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.5  1999/03/10 12:50:15  NPANSCH
 *  - NP: Fehler in CRC-Behandlung korrigiert; Tx-Limit für V.110
 *  Revision 1.4  1999/01/22 12:05:58  NPANSCH
 *  - NP: zusätzliche Variante der CRC-Prüfsumme (low-byte first)
 *  Revision 1.3  1998/12/22 13:03:24  HJOrtmann
 *  - NP: Bugs fixed
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#define _I33_H_PRIVATE
#include "i33.h"
#include "messages.h"
#include "lower.h"
#include "debug.h"
#include "gsm.h"

/*---------------------------------------------------------------------------*\
 * umgewandeltes Zeichen in Rückgabepuffer ablegen
 * EINGABE - Kanal-Kennung
 *         - Zeichen, das zurückgegeben werden soll
 *         - ISO-Ausgangspuffer, in den das Zeichen abgeleget werden soll
 *         - Ablageposition im Ausgangspuffer
 *         - Ausgangspuffergröße
 * AUSGABE - RETURN == TRUE: Zeichen erfolgreich abgelegt
 *                  == FALSE: Fehler, Ausgangspuffer voll !
\*---------------------------------------------------------------------------*/
static BOOL StoreData(BCHAN         BChan,
                      BYTE          Data,
                      BYTE**        OutBuffer,
                      unsigned int* Count,
                      unsigned int  OutBuffSize)
{
    I33_DATA* I33Data;

    I33Data = I33Access(BChan);

    I33Data->RxPipe[2] = I33Data->RxPipe[1];        /* Zeichen übernehmen    */
    I33Data->RxPipe[1] = I33Data->RxPipe[0];
    I33Data->RxPipe[0] = Data;                      /* invertieren wegen ESC */ 
    I33Data->RxCnt++;
    if (I33Data->RxCnt <= 2)                        /* Pipe noch nicht voll  */
        return TRUE;
         
    Data = I33Data->RxPipe[2];                     /* Zeichen aus Pipe holen */
    I33_DoNewCRC(&I33Data->RxNewCrc, Data);
    I33_DoOldCRC(&I33Data->RxOldCrc, Data);

    if(*Count >= OutBuffSize)  /* Ausgangsgabepuffer ist zu klein:           */
    {                          /*   Rahmen verwerfen und Fehler zurückmelden */
        I33Data->RxState = I33_STATE_IDLE;
        return FALSE;
    }

    *((*OutBuffer)++) = Data;           /* Zeichen in Ausgangspuffer ablegen */
    (*Count)++;
    return TRUE;
}

/*---------------------------------------------------------------------------*\
 * Deformatierung von ISO3309-Daten 
\*---------------------------------------------------------------------------*/
unsigned int I33_Deformat(BCHAN         BChan,
                          BYTE*         InBuffer,
                          unsigned int* Count,
                          BYTE*         OutBuffer,
                          unsigned int  OutBuffSize,
                          unsigned int* ReadCnt)
{
    I33_DATA*    I33Data;
    BYTE         Input;           /* aktuelles Zeichen aus Eingangspuffer    */
    unsigned int V110Cnt;         /* Größe Eingangsp. (Ausgang V110-Deform.) */
    unsigned int Message;         /* zurückzugebende Nachricht               */
    unsigned int OriginalCrc;     /* empfangene (nicht berechnete) CRC       */
    BOOL         CrcCorrect;      /* berechnete == empfangene Prüfsumme      */

    I33Data = I33Access(BChan);

    if (I33Data->Active == FALSE)         /* nur Senden, falls auch geöffnet */
    {
        *Count = 0;
        return 0;
    }

    Message = 0;                /* im Normalfall Message == 0 zurückgeben    */
    V110Cnt = *Count;           /* Anzahl Zeichen des Eingangspuffers merken */
    *Count = 0;                 /* zählt ab hier die zurückgegebenen Zeichen */

    for (*ReadCnt = 0; *ReadCnt < V110Cnt; (*ReadCnt)++)
    {
        Input = InBuffer[*ReadCnt];                   /* nächstes Zeichen    */

        switch(I33Data->RxState)
        {    
        /*-------------------------------------------------------------------*/
        case I33_STATE_IDLE:
            if (Input == I33_CHAR_FLAG)               /* Start-Flag abwarten */
            {
                I33Data->RxFlag = TRUE;
                I33Data->RxState = I33_STATE_BEGIN;
            }
            break;

        /*-------------------------------------------------------------------*/
        case I33_STATE_BEGIN:
            if (Input == I33_CHAR_FLAG)       /* warten, bis kein Flag kommt */
            {
                I33Data->RxFlag = TRUE;
                break;
            }

            if (I33Data->RxFlag == FALSE)
            {
                I33Data->RxState = I33_STATE_IDLE;
                break;
            }
            I33Data->RxFlag = FALSE;
            
            I33_InitCRC(&I33Data->RxNewCrc);     /* CRC vorbereiten          */
            I33_InitCRC(&I33Data->RxOldCrc);
         
            I33Data->RxCnt = 0;                  /* Rahmen beginnen          */   
            if (Input == I33_CHAR_CTRL)          /* Escape-Zeichen empfangen */
            {
                I33Data->RxState = I33_STATE_ESC;  
                break;                           /* nichts zurückgeben       */
            }

            I33Data->RxState = I33_STATE_DATA;       /* auf Empfang gehen    */
            I33Data->RxPipe[2] = I33Data->RxPipe[1]; /* Zeichen übernehmen   */
            I33Data->RxPipe[1] = I33Data->RxPipe[0];
            I33Data->RxPipe[0] = Input; 
            I33Data->RxCnt = 1;

            break;              /* kein Zeichen zurück, Pipe noch nicht voll */

        /*-------------------------------------------------------------------*/
        case I33_STATE_DATA:
            if (Input == I33_CHAR_FLAG)               /* Behandlung End-Flag */
            {
                CrcCorrect = FALSE;
                if ((I33Data->CrcMode == CRCMODE_MODE1) ||
                    (I33Data->CrcMode & ISO3309_MODE_TEST_BIT))
                {
                    OriginalCrc = ((I33Data->RxPipe[1] & 0xFF) << 8) |
                                  (I33Data->RxPipe[0] & 0xFF);
                    I33_FinishCRC(&I33Data->RxOldCrc);
                    if (OriginalCrc == I33Data->RxOldCrc) 
                    {
                        I33Data->CrcMode = CRCMODE_MODE1;
                        CrcCorrect = TRUE;
                    }
                }

                I33_FinishCRC(&I33Data->RxNewCrc);

                if ((I33Data->CrcMode == CRCMODE_MODE2) ||
                    (I33Data->CrcMode & ISO3309_MODE_TEST_BIT))
                {
                    OriginalCrc = ((I33Data->RxPipe[1] & 0xFF) << 8) |
                                  (I33Data->RxPipe[0] & 0xFF);
                    if (OriginalCrc == I33Data->RxNewCrc) 
                    {
                        I33Data->CrcMode = CRCMODE_MODE2;
                        CrcCorrect = TRUE;
                    }
                }

                if ((I33Data->CrcMode == CRCMODE_MODE3) ||
                    (I33Data->CrcMode & ISO3309_MODE_TEST_BIT))
                {
                    OriginalCrc = ((I33Data->RxPipe[0] & 0xFF) << 8) |
                                  (I33Data->RxPipe[1] & 0xFF);
                    if (OriginalCrc == I33Data->RxNewCrc) 
                    {
                        I33Data->CrcMode = CRCMODE_MODE3;
                        CrcCorrect = TRUE;
                    }
                }

                if (CrcCorrect == TRUE)
                { 
                    Message = PH_DATA_IND;    /* CRC stimmt, Frame komplett! */
                }
                else
                {
#if defined(E1_DEBUG)
                    CA_PRINTF("[%x]E1: ISO3309 -> CRC-Fehler!\n", BChan);
#endif
                    Message = PH_INVAL_DATA_IND;               /* CRC falsch */
                }

                 /* restliche Daten bis zum nächsten Aufruf speichern !!!    */

                (*ReadCnt)++;         /* Flag-Zeichen ist hiermit behandelt! */
                I33Data->RxFlag = TRUE;             /* Flag wurde empfangen! */
                I33Data->RxState = I33_STATE_BEGIN;
                return Message;  
            }

            if (Input == I33_CHAR_CTRL)            /* Behandlung Escape-Fall */
            {
                I33Data->RxState = I33_STATE_ESC;
                break;
            }

            if (StoreData(BChan, Input, &OutBuffer, Count, OutBuffSize)
                == FALSE)
                return PH_INVAL_DATA_IND;
            break;

        /*-------------------------------------------------------------------*/
        case I33_STATE_ESC:
            I33Data->RxState = I33_STATE_DATA;     /* zurück in DATA-Zustand */

            if (StoreData(BChan, (BYTE)I33_INVERT(Input), &OutBuffer, Count,
                          OutBuffSize) == FALSE)
                return PH_INVAL_DATA_IND;
            break;

        /*-------------------------------------------------------------------*/
        default:                                /* States _CRC1, _CRC2, _END */
            I33Data->RxState = I33_STATE_IDLE;  /* sollten nie auftreten !   */
            return 0;                        
        }
    }

    return Message;
}

