/*---------------------------------------------------------------------------*\
 *
 *  $Id: i33.c 1.1 2004/01/26 12:23:02Z mpommerenke Exp $
 *
 *  $Log: i33.c $
 *  Revision 1.1  2004/01/26 12:23:02Z  mpommerenke
 *  Initial revision
 *  Revision 1.8  2002/04/08 09:19:50Z  NPansch
 *  - NP: Bugfix: Tx-Buffer war im worst-case-Fall zu klein.
 *  Revision 1.7  2001/02/16 09:21:54Z  NPansch
 *  - NP/RS: Bugfix für mehrfachen Aufruf von I33_Close()
 *  Revision 1.6  2000/02/08 09:18:59Z  NPansch
 *  - NP: Implementierung von ISO 3309 Tx geändert;
 *        HSCSD-Mode eingeführt; DEFAULT-Mode geändert
 *  Revision 1.5  1999/08/06 13:38:15Z  NPansch
 *  - NP: neue Schnittstellenspec (to do: usb/v24)
 *  Revision 1.4  1999/03/10 12:50:15  NPANSCH
 *  - NP: Fehler in CRC-Behandlung korrigiert; Tx-Limit für V.110
 *  Revision 1.3  1999/01/22 12:05:58  NPANSCH
 *  - NP: zusätzliche Variante der CRC-Prüfsumme (low-byte first)
 *  Revision 1.2  1998/11/10 07:44:14  NPansch
 *  - NP: Id / Log in Dateikopf eingetragen
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/ 
#define _I33_H_PRIVATE
#include "i33.h"
#include "bconsts.h"
#include "debug.h"
#include "gsm.h"
#include "lower.h"
#include "e1_priv.h"

/*---------------------------------------------------------------------------*\
 * Kontrolldatenfeld
\*---------------------------------------------------------------------------*/
I33_DATA ISOData[B_MAXCHANNEL];

/*---------------------------------------------------------------------------*\
 * Zugriffsmechanismus auf die Kontrolldaten
\*---------------------------------------------------------------------------*/ 
I33_DATA* I33Access(BCHAN Chan)
{
    return &(ISOData[Chan]);
} 

/*---------------------------------------------------------------------------*\
 * ISO3309-Verarbeitung initialisieren
\*---------------------------------------------------------------------------*/ 
void I33_Init(void)
{

#if defined(I33_DEBUG)
    CA_PRINTF("\nI33: Init() ");
#endif

    memset(ISOData, 0, sizeof(ISOData));
}

/*---------------------------------------------------------------------------*\
 * Öffnen eines B-Kanals für ISO3309-Umwandlung
\*---------------------------------------------------------------------------*/ 
void I33_Open(BCHAN BChan, _cap20_protoB1Params* B1ProtoParams)
{
    I33_DATA* I33Data;

#if defined(I33_DEBUG)
    CA_PRINTF("[%x]I33: Open(Mode:%s) ", BChan,
              (B1ProtoParams == NULL) ? "<PARAM UNDEFINED>" :
              (B1ProtoParams->p_ISO3309.ISO3309_options == ISO3309_MODE_OLD_CRC_HIGH_BYTE_FIRST) ? "ISO3309_MODE_OLD_CRC_HIGH_BYTE_FIRST" :
              (B1ProtoParams->p_ISO3309.ISO3309_options == ISO3309_MODE_NEW_CRC_HIGH_BYTE_FIRST) ? "ISO3309_MODE_NEW_CRC_HIGH_BYTE_FIRST" :
              (B1ProtoParams->p_ISO3309.ISO3309_options == ISO3309_MODE_NEW_CRC_LOW_BYTE_FIRST) ? "ISO3309_MODE_NEW_CRC_LOW_BYTE_FIRST" : 
              (B1ProtoParams->p_ISO3309.ISO3309_options == ISO3309_MODE_PPP_CRC_HSCSD) ? "ISO3309_MODE_PPP_CRC_HSCSD" :
              (B1ProtoParams->p_ISO3309.ISO3309_options == ISO3309_MODE_DEFAULT) ? "ISO3309_MODE_DEFAULT" : "UNKNOWN");
#endif

    I33Data = I33Access(BChan);
    memset(I33Data, 0, sizeof(*I33Data));

    I33Data->TxBuffer = (unsigned char *)CA_MALLOC(MAX_BLOCK_SIZE);
    I33Data->RxState  = I33_STATE_IDLE;

    if (B1ProtoParams == NULL)
    {
        I33Data->CrcMode = CRCMODE_MODE3 | ISO3309_MODE_TEST_BIT;
    }    
    else
    {
        switch (B1ProtoParams->p_ISO3309.ISO3309_options)
        {
            case ISO3309_MODE_OLD_CRC_HIGH_BYTE_FIRST: 
                I33Data->CrcMode = CRCMODE_MODE1 | ISO3309_MODE_TEST_BIT;
                break;

            case ISO3309_MODE_NEW_CRC_LOW_BYTE_FIRST: 
            case ISO3309_MODE_PPP_CRC_HSCSD:
            case ISO3309_MODE_DEFAULT:
                I33Data->CrcMode = CRCMODE_MODE3 | ISO3309_MODE_TEST_BIT;
                break;

            case ISO3309_MODE_NEW_CRC_HIGH_BYTE_FIRST: 
                I33Data->CrcMode = CRCMODE_MODE2 | ISO3309_MODE_TEST_BIT;
                break;

            default:
                I33Data->CrcMode = 0;
        }
    }

    I33Data->Active = TRUE;                          /* Kanal ab jetzt offen */
}

/*---------------------------------------------------------------------------*\
 * Schließen der ISO3309-Umwandlung
\*---------------------------------------------------------------------------*/
void I33_Close(BCHAN BChan)
{
    I33_DATA* I33Data;

#if defined(I33_DEBUG)
    CA_PRINTF("\n[%x]I33: Close() ", BChan);
#endif
    
    I33Data = I33Access(BChan);
    I33Data->Active = FALSE;                             /* Kanal abschalten */
    if (I33Data->TxBuffer)
    {
        CA_FREE((void *)I33Data->TxBuffer);
        I33Data->TxBuffer = 0;
    }
}

