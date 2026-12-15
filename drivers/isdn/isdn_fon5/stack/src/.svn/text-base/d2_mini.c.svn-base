/*-------------------------------------------------------------------------*\
 * $Id: d2_mini.c 1.7 2005/02/10 13:11:16Z MPlein Exp $
 * $Log: d2_mini.c $
 * Revision 1.7  2005/02/10 13:11:16Z  MPlein
 * Warnings
 * Revision 1.6  2004/02/09 13:55:00Z  NPansch
 * Revision 1.5  2003/12/19 15:36:51Z  strevisany
 * Revision 1.4  2003/10/21 09:26:04Z  Mplein
 * -MP: Kosmetik
 * Revision 1.3  2003/10/21 09:13:45Z  Mplein
 * -MP: Kosmetik
 * Revision 1.2  2003/10/13 11:04:10Z  strevisany
 * - ST: jetzt laeuft es
 * Revision 1.1  2003/10/09 10:03:41Z  Mplein
 * Initial revision
\*-------------------------------------------------------------------------*/
#include "basetype.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FRITZX)
#include "d2_mini.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
static unsigned char         D2_BootloaderTei = 0xff;
static unsigned char         D2_BootloaderNr = 0;
#if defined(BOOT)
static unsigned char         D2_BootloaderNs = 0;
#endif /* defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
void D2_BootloaderSaveFrameInfo
     ( unsigned char         TeiValue,
       unsigned char         NrValue
     )
{
    D2_BootloaderTei = TeiValue;
    D2_BootloaderNr = NrValue;
}
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
unsigned int D2_BootloaderGetFrameInfo(void)
{
    return (unsigned int) ( (((unsigned int) D2_BootloaderTei) << 8)
                            | (unsigned int) D2_BootloaderNr
                          );
}
/*-------------------------------------------------------------------------*\
 * werden extern bereitgestellt
\*-------------------------------------------------------------------------*/
#if defined(BOOT)
extern void D1_SendDChan_Data(unsigned char *Buffer, unsigned int Count);
extern void B3_Disconnect(void);
#endif /* defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(BOOT)
void D2_BootloaderSendDisc(void)
{
    unsigned char            SendBufferDisc[3];

    /* Sapi=0, C/R=Command von Userside=0 Ea=0 */
    SendBufferDisc[0] = (unsigned char) 0x00;
    /* Die gemerkte Tei, Ea=1 */
    SendBufferDisc[1] = (D2_BootloaderTei << 1) | 0x01;
    /* Disc-Kommando & Finalbit */
    SendBufferDisc[2] = 0x43 | 0x10;
    /* Auf die Leitung schicken. */
    D1_SendDChan_Data(SendBufferDisc, 3);
    D2_BootloaderTei = 0xff;
}
#endif /* defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(BOOT)
static void D3_Scan
       ( unsigned char       *IncomingBuffer,
         unsigned int        Count
       )
{
    unsigned int len;

    if (Count < (4 /* d2 */ + 4 /* min d3 */)) return;
    if (IncomingBuffer[4] != 0x08) return; /* DSS1 Protokoll */
    len = IncomingBuffer[5] + (4 /* d2 */ + 2); /* cr überspringen */
    if (Count <= len) return; /* da fehlt wohl was */
    switch (IncomingBuffer[len]) {
    case 0x45: /* Disconnect D3 */
        IncomingBuffer[len] = 0x4D; /* Release d3 */
        B3_Disconnect();
        break;
    case 0x4D: /* Release d3 */
        IncomingBuffer[len] = 0x5A; /* Release Complete d3 */
        B3_Disconnect();
        break;
    case 0x5A: /* Release Complete d3 */
        B3_Disconnect();
        return;
    default:
        return;
    }
    IncomingBuffer[6] |= 0x80; /* cr flag auf 1 */
    len++;
    /* Sapi=0, C/R=Command von Userside=0 Ea=0 */
    IncomingBuffer[0] = (unsigned char) 0x00;
    IncomingBuffer[1] = (D2_BootloaderTei << 1) | 0x01;
    /* Die gemerkte Ns */
    IncomingBuffer[2] = (D2_BootloaderNs << 1);
    /* Die gemerkte Nr, P-Bit=0  */
    IncomingBuffer[3] = (D2_BootloaderNr << 1);
    D1_SendDChan_Data(IncomingBuffer, len);
}
#endif /* defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(BOOT)
static void D2_BootloaderSendUa(void)
{
    unsigned char            SendBufferUa[3];

    /* Sapi=0, C/R=Response von Userside=1 Ea=0 */
    SendBufferUa[0] = (unsigned char)((0x00 << 2) | (0x01 << 1));
    /* Die gemerkte Tei, Ea=1 */
    SendBufferUa[1] = (D2_BootloaderTei << 1) | 0x01;
    /* Disc-Kommando & Finalbit */
    SendBufferUa[2] = 0x63 | 0x10;
    /* Auf die Leitung schicken. */
    D1_SendDChan_Data(SendBufferUa, 3);
    D2_BootloaderTei = 0xff;
}
#endif /* defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(BOOT)
static void D2_BootloaderSendReceiveReadyWithPollbit(void)
{
    unsigned char            SendBufferRr[4];

    /* Sapi=0, C/R=Response von Userside=1 Ea=0 */
    SendBufferRr[0] = (unsigned char)((0 << 2) | (0x01 << 1));
    /* Die gemerkte Tei, Ea=1 */
    SendBufferRr[1] = (D2_BootloaderTei << 1) | 0x01;
    /* Rr-Kommando */
    SendBufferRr[2] = 0x01;
    /* Die gemerkte Nr, P/F-Bit=Final=1  */
    SendBufferRr[3] = (D2_BootloaderNr << 1) | 0x01;
    /* Auf die Leitung schicken. */
    D1_SendDChan_Data(SendBufferRr, 4);
}
#endif /* defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(BOOT)
void D2_BootloaderRxHandler
     ( unsigned char         *IncomingBuffer,
       unsigned int          Count
     )
{
    #define MD2_BootloaderSeqNo(SeqNo) \
            ((BYTE) (((128) + (SeqNo)) % (128)))
    unsigned char            Tei;
    unsigned char            Sapi;
    unsigned char            CommandTyp;
    BOOL                     IsCommand;
    BOOL                     PfBitSet;

    /* Sapi und Tei muá mindestens vorhanden sein */
    if (Count < 2)
    {
        return;
    }
    Sapi = IncomingBuffer[0];
    Tei = IncomingBuffer[1];
    /* TeiEa=0 verboten oder nicht fr uns. Auch Broadcasts wegwerfen. */
    if (((Tei & 0x01) == 0x00) || ((Tei >> 1) != D2_BootloaderTei))
    {
        return;
    }
    /* Prfe Headerkorrektheit. */
    if (Sapi & 0x01)
    {
        /* SapiEa=1 verboten */
        return;
    }
    IsCommand = (Sapi & 0x02) == 0x02;
    if (! IsCommand)
    {
        /* Responses interessieren uns nicht mehr, bzw. sind bei Iframe */
        /* fehlerhaft. */
        return;
    }
    if ((Sapi >> 2) != 0)
    {
        /* D3 benutzt nur Sapi 0 */
        return;
    }
    CommandTyp = IncomingBuffer[2];
    /* Ist es ein IFrame ? */
    if ((CommandTyp & 0x01) == 0x00)
    {
        if (Count < 4)
        {
            /* Frame zu klein. Wurde dann eben nicht empfangen. */
            return;
        }
        /* Annahme, haben nichts verloren. Und wenn doch.. wird eh nicht */
        /* verarbeitet. */
        D2_BootloaderNr = MD2_BootloaderSeqNo
                          (((IncomingBuffer[2] >> 1) & 0xff) + 1);
        D2_BootloaderNs = (IncomingBuffer[3] >> 1);
        PfBitSet = (IncomingBuffer[3] & 0x01) == 0x01;
        /* PfBitSet!!! -> Wie SFrame! */
        D3_Scan(IncomingBuffer, Count);
        if (PfBitSet)
        {
            D2_BootloaderSendReceiveReadyWithPollbit();
        }
        return;
    }
    /* Ist es ein SFrame ? */
    if ((CommandTyp & 0x03) == 0x01)
    {
        if (Count != 4)
        {
            /* Frame zu klein. Wurde dann eben nicht empfangen. */
            return;
        }
        D2_BootloaderNs = (IncomingBuffer[3] >> 1);
        PfBitSet = (IncomingBuffer[3] & 0x01) == 0x01;
        if (PfBitSet)
        {
            D2_BootloaderSendReceiveReadyWithPollbit();
        }
        return;
    }
    /* Disc empfangen */
    if ((CommandTyp & 0xef) == 0x43)
    {
        D2_BootloaderSendUa();
        return;
    }
    /* Es ist ein UFrame ! Wird komplett ignoriert. */
    /* - Frame hatte falsche L„nge. Wurde dann eben nicht empfangen. */
    /* - Sabm nicht mehr annehmen. */
    /* - Ui wegwerfen  */
    /* - Disc ignorieren. Kein Ua oder Dm senden.  */
    /* - Responses nun uninteressant. */
    #undef MD2_BootloaderSeqNo
}
#endif /* defined(BOOT) */

#endif /* defined(FRITZX) */
