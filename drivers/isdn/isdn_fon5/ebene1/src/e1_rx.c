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
#include "cache.h"

#if defined(NT_MODE)
#include "e1_wrap.h"
#include "d2l_d1.h"
#endif

#if defined(ATM)
#include "atm.h"
#endif

#if defined(__BIG_ENDIAN)
extern void le_be_cpy(unsigned char *dest, unsigned char *src, unsigned int len);

/*--------------------------------------------------------------------------------*\
 * Abfrage ob Lineardaten vom PCM-Router kommen, die im bei BE-Machines im BE-Format sind
\*--------------------------------------------------------------------------------*/
static inline unsigned int check_hostbe(unsigned int e1_proto) {
    switch(e1_proto) {
        /*--- ALLE Special-Tones linear vom PCM-Router erzeugt: ---*/
        case BLK_PROTO_DIALTONE:
        case BLK_PROTO_SPECDIALTONE:
        case BLK_PROTO_ALERT_TONE:
        case BLK_PROTO_BUSY_TONE:
        case BLK_PROTO_FALLBACK_BUSY_TONE:
        case BLK_PROTO_FAST_BUSY_TONE:
        case BLK_PROTO_SITONE:
        case BLK_PROTO_HOLD_ALERT_TONE:
        case BLK_PROTO_HOLDTONE:

        case BLK_PROTO_TRANSP_LINEAR:  
        case BLK_PROTO_TRANSP_LINEAR16KHZ:  
            return 1;
        default:
            break;
    }
    return 0;
}
#endif/*--- #if defined(__BIG_ENDIAN) ---*/

/*---------------------------------------------------------------------------*\
 * Kopierfunktion für Empfang
\*---------------------------------------------------------------------------*/
static int CopyMoreRxData(BCHAN BChan, BYTE* Buffer, unsigned int Size)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(BChan);

    if (E1_TotalRxLength != NULL)        /* Zahl der tatsächlich empfangenen */
        *E1_TotalRxLength += Size;       /*   Bytes aktualisieren            */
    if (Size > E1_RestByteLimitRx)       /* Anzahl zu kopierender Bytes an   */
        Size = E1_RestByteLimitRx;       /*   vorhandem Platz anpassen       */
    if (!Size)
        return 0;                        /* kein Platz mehr übrig            */
    E1_RestByteLimitRx -= Size;          /* restlichen Platz neu ermitteln   */

    assert(E1_NextRxAddress != NULL);            /* Pointer prüfen           */

#if defined(__BIG_ENDIAN)
    if(check_hostbe(E1_BLKProto)) {
        le_be_cpy(E1_NextRxAddress, Buffer, Size);
    } else 
#endif/*--- #if defined(__BIG_ENDIAN) ---*/
            {
        _fmemcpy(E1_NextRxAddress, Buffer, Size);    /* Daten kopieren           */
    }
    E1_NextRxAddress += Size;                    /* Zeiger weiterstellen     */
    if (E1_RealRxLength != NULL)                 /* Zahl der kopierten Bytes */
        *E1_RealRxLength += Size;                /*   aktualisieren          */

    return Size;
}

/*---------------------------------------------------------------------------*\
 * empfangene Daten an Ebene 2 übergeben (kopieren in E2-Datenbereich)
 * EINGABE - Datenpuffer mit den an E2 zu übergebenen Daten
 *         - Größe des Puffers
\*---------------------------------------------------------------------------*/
static void DataToUpperLayer(BCHAN BChan, BYTE* Buffer, unsigned int CopyCnt,
                            BOOL SendDataInd)
{
    E1_DATA*     E1DataPtr;
    unsigned int Cnt = 0;      /* Anzahl der bearbeiteten Zeichen */

    E1_ACCESS(BChan);

    if ((CopyCnt > 0) && (E1_B2RxDataHandle != UNDEF_B2DATA))
    {
        Cnt = CopyMoreRxData(BChan, Buffer, CopyCnt);    /* B2-Ber.vorhanden */
        Buffer += Cnt;
        CopyCnt -= Cnt;

        /*----- Wenn noch Daten übrig bleiben, bedeutet dies, daß der   -----*/
        /*----- B2-Datenbereich voll belegt ist und nach oben gemeldet  -----*/
        /*----- werden muß.                                             -----*/
        if (CopyCnt > 0)
        {
            E2_ENQUEUE32(PH_DATA_IND, E1_B2RxDataHandle, 0, BChan);
            E1_B2RxDataHandle = UNDEF_B2DATA;
        }
    }

    if (CopyCnt > 0)
    {
        memset(&E1_RxInfo, 0, sizeof(E1_RxInfo));

#if defined(__BIG_ENDIAN)
        if(check_hostbe(E1_BLKProto)) {
            le_be_cpy(Buffer, Buffer, CopyCnt);
        } 
#endif/*--- #if defined(__BIG_ENDIAN) ---*/
        E1_B2RxDataHandle = B2Rx_IrqHandler(BChan, Buffer, CopyCnt,
                                            &E1_RxInfo);
        if (E1_B2RxDataHandle != UNDEF_B2DATA)
            CopyCnt = 0;             

#if defined(E1_DEBUG) & 0
        if (E1_B2RxDataHandle == UNDEF_B2DATA && ChM_IsBChan(BChan)
#if defined(ATM)
            && BChan != ChM_CreateChanId(ChC_BChanId, 2)
#endif
           )
        {
        	CA_PRINTF("[%x]E1: no B2-buffer available (%d bytes)\n", 
                      BChan, CopyCnt);
        }
#endif
    }

    /*----- falls gefordert: B2-Datenbreich freigeben                   -----*/

    if ((SendDataInd == TRUE) && (E1_B2RxDataHandle != UNDEF_B2DATA))
    {
        E2_ENQUEUE32(PH_DATA_IND, E1_B2RxDataHandle, 0, BChan);
        E1_B2RxDataHandle = UNDEF_B2DATA;
    }
}

/*---------------------------------------------------------------------------*\
 * Callback-Funktion für Empfang
\*---------------------------------------------------------------------------*/
void E1_RxData(BCHAN BChan, BYTE* Buffer, unsigned int Size,
               unsigned int Status)
{
    E1_DATA*       E1DataPtr;
    unsigned int   SendDataInd;
#if defined(GSM)
    unsigned int   Message;
    unsigned int   BuffSize;
    unsigned int   V110Size;
    unsigned int   Converted;
    unsigned int   CopyCount;
#endif

    E1_ACCESS(BChan);
    if (E1_InitStatus != INIT_ACTIVE ||
        (E1_Active == FALSE
#if defined(ATM) && defined(WAZ_ON)
         && (E1_ATMControlChannelState == ATM_CCSTATE_CLOSED || 
             BChan != E1_ATMControlChannel)
#endif
        ))    
    {
        return;    /* Empfang ignorieren, wenn Kanal nicht aktiv */
    }

#if defined(E1_DEBUG) && 0
    if ((Size % 32) && ChM_IsBChan(BChan) && (GET_MODE_BASE(E1_Mode) == MODE_BASE_TRANSP)) 
        CA_PRINTF("R!%d", Size);
#endif
#if defined(E1_DEBUG) && 0
    CA_PRINTF("[%x]E1: RxData called [SIZE:%d, STAT:%d]\n", BChan, Size, Status);
#endif

    if (Status == BLK_BS_ERROR)              /* fehlerhafte Daten empfangen  */
    {
        if (E1_B2RxDataHandle != UNDEF_B2DATA)   /* belegtes Handle als ung. */
        {                                        /*   erklären und freigeben */
            E2_ENQUEUE32(PH_INVAL_DATA_IND, E1_B2RxDataHandle, 0, BChan);
            E1_B2RxDataHandle = UNDEF_B2DATA;
        }
        return;
    }

#if defined(NT_MODE)
    if (IsDChanNT(BChan))
    {
        d2l_ph_data_ind( BChan, Buffer, Size );
        return;
    }
#endif

    E1_CurrentBlkSize = Size;                  /* aktuelle Blockgröße merken */

#if defined(DTMF)
    if (GET_MODE_DTMF(E1_Mode))                           /* DTMF-Auswertung */
        DTMF_RxHandler(BChan, Buffer, Size);
#endif

    SendDataInd = FALSE;
    switch(GET_MODE_MAIN(E1_Mode))
    {
    case MODE_MAIN_HDLC:
        /* bei HDLC DataInd immer nach jedem Block! */  
        DataToUpperLayer(BChan, Buffer, Size, TRUE);
        return;

#if defined(ATM)
    case MODE_MAIN_ATM:
        ATM_RxIrqHandler(Buffer);       /* ATM-Block-Len immer genau 53 Byte */
        return;
#endif

#if defined(V110)
    case MODE_MAIN_V110:
        E1_RxTimeoutCnt += Size;
        if (E1_RxTimeoutCnt >= DATAIND_CNT_V110) 
        {
            SendDataInd = TRUE;
            E1_RxTimeoutCnt = 0;
        }
        V110_RxHandler(BChan, Buffer, E1_RxDecodeBuff, &Size);
        DataToUpperLayer(BChan, E1_RxDecodeBuff, Size, SendDataInd);
        return;
#endif

#if defined(M3)
    case MODE_MAIN_ISO3309:
#if defined(E1_DEBUG) &&  0
		CA_PRINTF("\nE1: ISO3309 wie HDLC Block (Len=%d): ",Size);
		{
			int i;
			for (i=0;i<10;i++)
				CA_PRINTF(" %x",Buffer[i]);
			
		}
#endif
    /*--- Wie bei HDLC: wir haben die Roh-Daten hier! RNS 18.3.2001---*/
        DataToUpperLayer(BChan, Buffer, Size, TRUE);
        return;
#endif 

#if defined(GSM) 
    case MODE_MAIN_ISO3309:
        if (!(E1_RemoteProtocol & (1 << CAP20_B1_ISO3309))) 
        {
            /* V.110 Dekodierung nur dann, wenn es nicht in der BLK-Ebene */
            /* gemacht wurde (Remote-ISO = V.110 in BLK-Ebene)            */
            V110_RxHandler(BChan, Buffer, E1_RxDecodeBuff, &Size);
            Buffer = E1_RxDecodeBuff;
        }

        V110Size = Size;
        BuffSize = TRANSP_MAX_BLKSIZE;
        while (V110Size > 0) 
        {
            SendDataInd = FALSE;
            Message = I33_Deformat(BChan, Buffer, &Size, Buffer, BuffSize,
                                   &Converted);
            switch (Message)
            {
            case PH_INVAL_DATA_IND:
                if (E1_B2RxDataHandle != UNDEF_B2DATA)
                {
                    E2_ENQUEUE32(PH_INVAL_DATA_IND, E1_B2RxDataHandle, 0,
                                 BChan);
                    E1_B2RxDataHandle = UNDEF_B2DATA;
                }
                E1_RxI33BuffCnt = 0;       /* neuer ISO-Block beginnt */
                E1_RxI33B2Fail = FALSE;
                break;

            case PH_DATA_IND:
                SendDataInd = TRUE;
                /*--- kein break ---*/

            default:
                if ((Size == 0) && (SendDataInd == FALSE))
                    break;

                if (E1_B2RxDataHandle != UNDEF_B2DATA)
                {
                    /* Wenn B2-Datenbereich schon vorliegt: */
                    /* alles hineinkopieren, egal wieviel   */
                    DataToUpperLayer(BChan, Buffer, Size, SendDataInd);
                }
                else
                {
                    /* Wenn kein Handle vorliegt, weil letzte B2-Anforderung */ 
                    /* gescheitert ist: Daten verwerfen (bis zum nächsten    */
                    /* Block-Anfang)                                         */
                    if (E1_RxI33B2Fail == TRUE)
                        break;

                    /* Wenn neuer B2-Datenbereich geholt werden muß:     */
                    /* Die ersten Zeichen zunächst sammeln, um für den   */
                    /* 1. Aufruf des B2_IrqHandlers ausreichend Daten zu */
                    /* haben (Mindestmenge erforderlich!).               */
                    CopyCount = (E1_RxI33BuffCnt + Size <= I33_BUFF_SIZE)
                                ? Size
                                : I33_BUFF_SIZE - E1_RxI33BuffCnt;

                    memcpy(E1_RxI33Buffer + E1_RxI33BuffCnt, Buffer, CopyCount);
                    E1_RxI33BuffCnt += CopyCount;
                    Size -= CopyCount;
                    if ((E1_RxI33BuffCnt >= I33_BUFF_SIZE) ||
                        (SendDataInd == TRUE))
                    {
                        DataToUpperLayer(BChan, E1_RxI33Buffer, E1_RxI33BuffCnt,
                                         (Size == 0) && (SendDataInd == TRUE));
                        if (Size > 0)
                        {
                            DataToUpperLayer(BChan, Buffer + CopyCount, Size,
                                             SendDataInd);
                        }

                        if (SendDataInd == FALSE)
                        {
                            /* Hier muß ein gültiger B2-Handle vorliegen,    */
                            /* ansonsten ist B2Rx_IrqHandler gescheitert und */
                            /* der gesamte Block muß verworfen werden, weil  */
                            /* bereits der Anfang verloren ging.             */
                            if (E1_B2RxDataHandle == UNDEF_B2DATA)
                                E1_RxI33B2Fail = TRUE;
                        }
                    }
                }
                break;
            }

            if (SendDataInd == TRUE)       /* B2-Datenbereich bestätigt:  */
            {
                E1_RxI33BuffCnt = 0;       /* neuer ISO-Block beginnt        */
                E1_RxI33B2Fail = FALSE;   
            }

            V110Size -= Converted;
            Buffer += Converted;
            Size = V110Size;
        } 
        return;
#endif

#if defined(FAX)
    case MODE_MAIN_FAX:
        EnterCacheSensitiveCode();
        FAX_RxIrqHandler(BChan, Buffer, Size);
        LeaveCacheSensitiveCode();
        return;
#endif

#if defined(MODEM)
    case MODE_MAIN_MODEM:         /* DataInd regelmäßig nach einigen Blöcken */
        E1_RxTimeoutCnt += Size;
        if (E1_RxTimeoutCnt >= DATAIND_CNT_MODEM) 
        {
            SendDataInd = TRUE;
            E1_RxTimeoutCnt = 0;
        }
        MODEM_RxHandler(BChan, Buffer, E1_RxDecodeBuff, &Size);
        DataToUpperLayer(BChan, E1_RxDecodeBuff, Size, SendDataInd);
        return;
#endif

    default:                                             /* bittransparent ! */
        DataToUpperLayer(BChan, Buffer, Size, SendDataInd);
        return;
    }
}

/*---------------------------------------------------------------------------*\
 * ATM-Callback für fertigen Block von E2-Daten
\*---------------------------------------------------------------------------*/
#if defined(ATM) 
void E1_ATMDataInd(ATM_VCC* Vcc, BYTE* Buffer, unsigned int Size)
{
    E1_DATA* E1DataPtr;

    E1_ACCESS(ATM_BCHAN);
    assert(E1_Active == TRUE);

    PARAM_NOT_USED(Vcc);
    /* Daten wie bei HDLC nach oben geben, mit sofortiger PH_DATA_IND */
    DataToUpperLayer(ATM_BCHAN, Buffer, Size, TRUE);
}
#endif

