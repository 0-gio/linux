/*---------------------------------------------------------------------------*\
 *
 * $Id: blk_hscx.c 1.1 1999/08/06 13:27:24Z NPansch Exp $
 *
 * $Log: blk_hscx.c $
 * Revision 1.1  1999/08/06 13:27:24Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*\
 * include
\*---------------------------------------------------------------------------*/
#include "blk_priv.h"
#include "blk.h"
#include "blk_hi.h"
#include "blk_hscx.h"
#include "critical.h"

/*---------------------------------------------------------------------------*\
 * Betriebsart (transparent, HDLC) einstellen
\*---------------------------------------------------------------------------*/
static void SetMode(unsigned int Chan,
                    unsigned int Protocol,
                    unsigned int IdleFlags)
{
    HSCX_WRITE_REG(Chan, HSCX_TIMR, 0x00);    /* kein Timer */
    HSCX_WRITE_REG(Chan, HSCX_BGR, 0x00);     /* kein Baudraten-Generator */
    HSCX_WRITE_REG(Chan, HSCX_RLCR, 0x00);    /* kein receive-check */
    switch(Protocol)
    {
        case BLK_PROTO_TRANSP:
            /* Betriebsmodus: bittransparent */
            HSCX_WRITE_REG(Chan, HSCX_MODE, HSCX_MODE_MDS1 | HSCX_MODE_MDS0 | HSCX_MODE_ADM);
            /* clock mode 5 */
            HSCX_WRITE_REG(Chan, HSCX_CCR1, CCR1_PU | CCR1_CM5);
            HSCX_WRITE_REG(Chan, HSCX_XAD1, 0xFF);    
            HSCX_WRITE_REG(Chan, HSCX_XAD2, 0xFF);    
            HSCX_WRITE_REG(Chan, HSCX_RAH2, 0xFF);    
            break;

        case BLK_PROTO_HDLC:
            /* Betriebsmodus: transparent mit HDLC-Rahmen */
            HSCX_WRITE_REG(Chan, HSCX_MODE, HSCX_MODE_MDS1 | HSCX_MODE_RAC);
            /* clock mode 5, flags im idle-Zustand senden */
            if (IdleFlags == TRUE)
            {
                HSCX_WRITE_REG(Chan, HSCX_CCR1, CCR1_PU | CCR1_CM5 | CCR1_ITF);
            }
            else
            {
                HSCX_WRITE_REG(Chan, HSCX_CCR1, CCR1_PU | CCR1_CM5);
            }
            break;

        default:
            break;
    }
}

/*---------------------------------------------------------------------------*\
 * IOM-Bus konfigurieren
\*---------------------------------------------------------------------------*/
static void SetChannel(unsigned int Chan,
                       unsigned int IOM2, 
                       unsigned int ChannelAlloc)
{
    unsigned int  Delay;    /* Startposition des Timeslots */
    unsigned char TSN;      /* time-slot number            */
    unsigned char CS;       /* clock-shift                 */
    unsigned char Width;    /* Bitbreite des Timeslots     */

    /* DELAY = TSN? * 8 + CS + 1                                           */ 
    /* CS    = ?CS2 * 4 + ?CS1 * 2 + ?CS0           ? = [X|R]              */ 
    if (IOM2 == TRUE)
    {
        Delay = 0;
        while (((ChannelAlloc & (1 << Delay)) == 0) && Delay < 16)
            Delay++;
        ChannelAlloc >>= Delay;

        /* Ein Delay von 0 l‰ﬂt sich nicht programmieren, Mindestwert ist 1. */
        /* Daher wird bei Delay=0 die gesamte IOM2-Rahmenl‰nge zwischen zwei */
        /* FCS-Synchronisations-Signalen angegeben (96 Bit), so daﬂ          */
        /* Position 0 des n‰chsten Rahmens erreicht wird. */
        Delay = (Delay == 0 ? 96 : Delay) - 1;
        TSN = (unsigned char)(Delay / 8);
        CS =  (unsigned char)(Delay % 8);

        Width = 0;
        while (((ChannelAlloc & (1 << Width)) != 0) && Width < 16)
           Width++;
    }
    else    /* IOM1 */
    {
        /* Mapping: */
        /* B-Kanal #1 <-> HSCX-Kanal A <-> time-slot number 0 */
        /* B-Kanal #2 <-> HSCX-Kanal B <-> time-slot number 1 */
        TSN = (unsigned char)((Chan == CHAN_B1) ? 0 : 1);
        CS = 7;
        Width = (unsigned char)(((Chan == CHAN_B1 && ChannelAlloc == 0x7f) ||
                                 (Chan == CHAN_B2 && ChannelAlloc == 0x7f00)  )
                                ? 7     /* 56 kBit/s           */
                                : 8);   /* 64 kBit/s (default) */
    }
 
    HSCX_WRITE_REG(Chan, HSCX_TSAR, (TSN << 2) | ((CS & 4) ? TSAR_RCS2 : 0) | ((CS & 2) ? TSAR_RCS1 : 0));
    HSCX_WRITE_REG(Chan, HSCX_TSAX, (TSN << 2) | ((CS & 4) ? TSAX_XCS2 : 0) | ((CS & 2) ? TSAX_XCS1 : 0));
    HSCX_WRITE_REG(Chan, HSCX_CCR2, HSCX_READ_REG(Chan, HSCX_CCR2) | ((CS & 1) ? (CCR2_RCS0 | CCR2_XCS0) : 0));
    HSCX_WRITE_REG(Chan, HSCX_RCCR, Width - 1);   
    HSCX_WRITE_REG(Chan, HSCX_XCCR, Width - 1);  
}

/*---------------------------------------------------------------------------*\
 * Initialisierung des HSCX-Chips
\*---------------------------------------------------------------------------*/
void Block_HSCXInit(void)
{
    unsigned int ChanCnt;

    for(ChanCnt = 0; ChanCnt < 2; ChanCnt++)         /* Kanal A und Kanal B */
    {
        HSCX_WRITE_REG(ChanCnt, HSCX_MASK, 0xFF);    /* alle IRQs aus */
        HSCX_WRITE_REG(ChanCnt, HSCX_TIMR, 0x00);   
        HSCX_WRITE_REG(ChanCnt, HSCX_BGR, 0x00);     
        HSCX_WRITE_REG(ChanCnt, HSCX_RLCR, 0x00);    
        HSCX_WRITE_REG(ChanCnt, HSCX_XAD1, 0xFF);    
        HSCX_WRITE_REG(ChanCnt, HSCX_XAD2, 0xFF);    
        HSCX_WRITE_REG(ChanCnt, HSCX_RAH2, 0xFF);    
    }
}

/*---------------------------------------------------------------------------*\
 * Sender / Empf‰nger eines Kanals zur¸cksetzen
\*---------------------------------------------------------------------------*/
void Block_HSCXReset(unsigned int Chan)
{
    HSCX_WRITE_CMD(Chan, CMDR_RRES | CMDR_XRES);    /* Sender/Empf. initial. */    
}

/*---------------------------------------------------------------------------*\
 * ÷ffnen eines Kanals
\*---------------------------------------------------------------------------*/
void Block_HSCXActivate(unsigned int Chan, unsigned int ChannelAlloc)
{
    EnterCritical();
    SetMode(Chan, Block_Proto[Chan], TRUE);

    SetChannel(Chan, Block_Iom2, ChannelAlloc);

    HSCX_WRITE_REG(CHAN_B1, HSCX_MASK, 0);  
    HSCX_WRITE_REG(CHAN_B2, HSCX_MASK, 0);  
    LeaveCritical();
}

/*---------------------------------------------------------------------------*\
 * Schlieﬂen eines Kanals
\*---------------------------------------------------------------------------*/
void Block_HSCXDeactivate(unsigned int Chan)
{
    EnterCritical();
    SetMode(Chan, Block_Proto[Chan], FALSE);
    Block_HSCXReset(Chan);
    LeaveCritical();
}

