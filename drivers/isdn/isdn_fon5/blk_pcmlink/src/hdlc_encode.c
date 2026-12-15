/*-------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/Entwicklung/basis/Generierung/ISDN Protokollstacks/e1/blk_rapt/src/rcs/hdlc_encode.c 1.1 2003/02/12 10:11:49Z NPansch Exp $

    $Id: hdlc_encode.c 1.1 2003/02/12 10:11:49Z NPansch Exp $

    $Log: hdlc_encode.c $
    Revision 1.1  2003/02/12 10:11:49Z  NPansch
    Initial revision
    Revision 1.3  2003/02/04 12:32:51Z  blabitzke
     - HDLC-Modul von den in IOM verwendeten Datenstrukturen abstrahiert
    Revision 1.2  2002/11/19 12:24:55Z  blabitzke
    - BL: Update der HDLC-Routinen
    Revision 1.3  2002/11/18 15:07:47Z  blabitzke
    Check in vorm Cleanup
    Revision 1.2  2002/11/15 12:22:26Z  blabitzke
    Integration beendet
    Revision 1.16  2002/11/11 15:40:09Z  blabitzke
    Anpassung fuer Treiber-Integration
    Revision 1.15  2002/11/08 13:09:04Z  blabitzke
    hdlc_tx ohne Rekursion
    Revision 1.14  2002/11/07 11:16:29Z  blabitzke
    Cleanup
    Revision 1.13  2002/11/07 09:55:17Z  blabitzke
    Cleanup und kommentiert
    Revision 1.12  2002/11/05 16:23:45Z  blabitzke
    Stand vor dem Code-Cleanup
    Revision 1.11  2002/11/04 13:46:06Z  blabitzke
    Revision 1.10  2002/11/04 10:05:33Z  blabitzke
    - Kleinere Aenderungen zur Uebersichtlichkeit
    - Optimierung der fill-Routine
    Revision 1.9  2002/11/01 14:31:57Z  blabitzke
    kleine Optimierungen
    Revision 1.8  2002/11/01 13:32:41Z  blabitzke
    Laufzeitoptimierungen
    Revision 1.7  2002/10/31 17:27:47Z  blabitzke
    - Laufzeitoptimierungen
    Revision 1.6  2002/10/31 09:50:43Z  blabitzke
    - Lauffähige Version vor der Umstrukturierung sichern
    Revision 1.5  2002/10/29 14:02:28Z  blabitzke
    - Alten Codeteilen eine 8 angehaengt, um sie als reine 8-Bit-Variante
      kenntlich zu machen
    - Variante geschrieben, die Daten mit 1-8 Bits generieren kann
    Revision 1.4  2002/10/28 15:39:05Z  blabitzke
    - bitstuff etwas uebersichtlicher gemacht
    - Erste Ansaetze fuer ein neues Bitstuff
    Revision 1.3  2002/10/25 16:14:04Z  blabitzke
    octett -> octet
    Revision 1.2  2002/10/25 13:29:47Z  blabitzke
    - An die Abteilungsvorgaben fuer Module angepasst
    Revision 1.1  2002/10/24 17:08:25Z  blabitzke
    Initial revision
    Revision 1.11  2002/10/22 11:51:29Z  blabitzke
    FCS-Handling korrigiert
    Revision 1.10  2002/10/17 14:28:13Z  blabitzke
    Abschliessende Korrekturen
    Revision 1.9  2002/10/17 12:39:30Z  blabitzke
    read_data_shift vor dem Aufruf der FCS-Berechnung korrigiert
    Revision 1.8  2002/10/16 12:11:06Z  blabitzke
    Bugfix: hdlc_rx - Vergleich des Oktetts mit 0x7E war falsch
    Revision 1.7  2002/10/16 11:58:48Z  blabitzke
    finished-Berechnung muss vor jedem neuen while()-Lauf stattfinden
    Revision 1.6  2002/10/15 18:18:38Z  blabitzke
    Ueberpruefen, ob Puffergroesse ueberschritten wird -> Abbruch
    Revision 1.5  2002/10/15 17:02:40Z  blabitzke
    - Falsche Speicheralloziierung aus hdlc_write korrigiert (Tipp von Karsten Linde)
    - Einige debug_asserts im Code verteilt
    Revision 1.4  2002/10/15 15:13:45Z  blabitzke
    Zustand vom 14.10. bzgl. der Lauffaehigkeit erreicht
    Revision 1.3  2002/10/15 14:16:54Z  blabitzke
    Entwicklung mit Cygwin und Studio moeglich gemacht
    Revision 1.2  2002/10/15 13:43:49Z  blabitzke
    - Neue Arbeitsumgebung
    - uebersetzbar
    Revision 1.1  2002/10/15 11:43:19Z  blabitzke
    Initial revision
    Revision 1.1  2002/10/15 11:11:18Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#define DEFINE_CRC16_TABLE
#include "hdlc_encode.h"

/*-------------------------------------------------------------------------------------*\
 * In dieser Funktion wird das Bitstuffing fuer 8-Bit-Daten durchgefuehrt.             *
 * Parameter: data - Zeiger auf die Rohdaten                                           *
 *            data_length - deren Laenge in Octets                                     *
 *            buf - Zeiger auf den Zielpuffer                                          *
 *            buf_length - dort verfuegbarer Platz in Octets                           *
 * Return: Laenge der generierten Daten in Oktetts oder 0 bei Auftreten eines Fehlers  *
\*-------------------------------------------------------------------------------------*/
static unsigned int bitstuff(struct hdlc_instance *instance,
                             unsigned char *buf, 
                             unsigned int sample_size,
                             unsigned int buf_length)
{
    unsigned int buf_bits_left, buf_ptr, buf_temp,
                 data_bits_left, data_ptr, data_length,
                 bpb, finished, shift;
    unsigned long int data_temp;
    unsigned char *data, bitmask;

    bpb = (unsigned int) instance->bits_per_byte;
    bitmask = (unsigned char) (0xFF >> (8 - bpb));
    buf_bits_left = instance->write_buf_bits_left;
    buf_ptr = 0;
    buf_temp = instance->write_buf_temp;
    data_bits_left = instance->write_data_bits_left;
    data_ptr = instance->write_data_ptr;
    data_temp = instance->write_data_temp;
 
    data = instance->write_txbuf;
    data_length = instance->write_txbuf_length;

    finished = 0;

    while(!finished)
    {
        /* Genuegend Daten vorhanden? */
        if(data_bits_left < 8)
        {
            if(data_ptr != data_length)
            {
                data_temp |= data[data_ptr] << data_bits_left;
                data_bits_left += 8;
                data_ptr++;
            }
            else
                finished = 1;
        }

        /* Sofern noch Daten im Zwischenpuffer sind, sollte das nicht der letzte *\
        \* Durchgang sein.                                                       */
        if(buf_bits_left >= 8)
            finished = 0;
        else
        {
            /* Bei mehr als vier Einsen muss eine Null eingefuegt werden. */
            if((unsigned int) HDLC_sequence[data_temp & 0xFF].right > 4)
            {
                buf_temp |= 0x1F << buf_bits_left;
                buf_bits_left += 6;
                data_temp >>= 5;
                data_bits_left -= 5;
                finished = 0;
            }
            else
            {
                /* Wenn noch genug Daten vorhanden sind, wird ermittelt, wieviele     *\
                 * geshiftet werden kann. Bei weniger Daten wird das Bitstuffing nur  *
                \* durchgefuehrt, wenn bereits die FCS codiert wird.                  */
                if(data_bits_left >= 8)
                    shift = (unsigned int) HDLC_sequence[data_temp & 0xFF].last0 + 1;
                else if(instance->write_status == HDLC_STATUS_FCS)
                {
                    shift = (unsigned int) HDLC_sequence[data_temp & 0xFF].last0 + 1;
                    shift = (shift < data_bits_left) ? shift : data_bits_left;
                    if(shift < data_bits_left)
                        finished = 0;
                }
                else
                    break;

                buf_temp |= (data_temp & (0xFF >> (8 - shift))) << buf_bits_left;
                buf_bits_left += shift;
                data_temp >>= shift;
                data_bits_left -= shift;
            }
        }

        /* Die Daten in der gewuenschten Stueckelung kopieren. */
        while((buf_bits_left >= bpb) && (buf_ptr != buf_length))
        {
            *buf = (unsigned char) (HDLC_COPY_BUFFER | (buf_temp & bitmask));
            buf += sample_size;
            buf_ptr++;
            buf_temp >>= bpb;
            buf_bits_left -= bpb;
        }

        finished |= (buf_ptr == buf_length);
    }
    /* Am Datenende ggf. den Datenpuffer an den Aufrufer zurueck geben und den        *\
    \* Datenzeiger zuruecksetzen.                                                     */
    if(data_ptr == data_length)
    {
        if(instance->write_status == HDLC_STATUS_DATA)
        {
            instance->write_txbuf_length = 0;
            instance->write_status = HDLC_STATUS_FCS;
            data_ptr = 0;
            data_temp |= instance->write_FCS << data_bits_left;
            data_bits_left += 16;
        }
        else if(buf_ptr != buf_length)
            instance->write_status = HDLC_STATUS_END;
    }

    /* Jetzt die Variablen sichern. */
    instance->write_buf_bits_left = buf_bits_left;
    instance->write_buf_temp = buf_temp;
    instance->write_data_bits_left = data_bits_left;
    instance->write_data_ptr = data_ptr;
    instance->write_data_temp = data_temp;

    return buf_ptr;
}

/*-------------------------------------------------------------------------------------*\
 * Zielpuffer mit Fuellmustern auffuellen                                              *
 * Parameter: instance - Aktuelle Protokollinstanz                                     *
 *            buf - Zeiger auf den Zielpuffer                                          *
 *            length - Laenge des Puffers                                              *
\*-------------------------------------------------------------------------------------*/
static void hdlc_write_fill(struct hdlc_instance *instance, 
                            unsigned char *buf, 
                            unsigned int sample_size,
                            unsigned int buf_length)
{
    unsigned int bpb = (unsigned int) instance->bits_per_byte;
    unsigned int buf_bits_left = instance->write_buf_bits_left;
    unsigned long int buf_temp = instance->write_buf_temp;
    unsigned int buf_ptr = 0;
    unsigned char bitmask = (unsigned char) (0xFF >> (8 - bpb));
    
    for(;;)
    {
        if(buf_bits_left < bpb)
        {
            if(instance->flags & HDLC_INTERFRAME_ONES)
                buf_temp |= 0xFF << buf_bits_left;
            else
                buf_temp |= 0x7E << buf_bits_left;
            buf_bits_left += 8;
        }

        while(buf_bits_left >= bpb)
        {
            *buf = (unsigned char) (HDLC_COPY_BUFFER | (buf_temp & bitmask));
            buf += sample_size;
            buf_ptr++;
            buf_temp >>= bpb;
            buf_bits_left -= bpb;
            if(buf_ptr == buf_length)
            {
                instance->write_buf_bits_left = buf_bits_left;
                instance->write_buf_temp = buf_temp;
                return;
            }
        }
    }
}

/*-------------------------------------------------------------------------------------*\
 * Daten transparent versenden                                                         *
 * Parameter: instance - Aktuelle Protokollinstanz                                     *
 *            buf - Zeiger auf den Zielpuffer                                          *
 *            length - Laenge des Puffers                                              *
\*-------------------------------------------------------------------------------------*/
static unsigned int send_transparent(struct hdlc_instance *instance, 
                                     unsigned char *buf, 
                                     unsigned int sample_size,
                                     unsigned int buf_length)
{
    unsigned int bpb = (unsigned int) instance->bits_per_byte;
    unsigned int buf_bits_left = instance->write_buf_bits_left;
    unsigned long int buf_temp = instance->write_buf_temp;
    unsigned int buf_ptr = 0;
    unsigned int data_ptr = instance->write_data_ptr;
    unsigned char bitmask = (unsigned char) (0xFF >> (8 - bpb));
    unsigned char *data = instance->write_txbuf;
    unsigned int data_length = instance->write_txbuf_length;
    
    while(data_ptr != data_length)
    {
        if(buf_bits_left < bpb)
        {
            buf_temp |= data[data_ptr++] << buf_bits_left;
            buf_bits_left += 8;
        }

        while(buf_bits_left >= bpb)
        {
            *buf = (unsigned char) (HDLC_COPY_BUFFER | (buf_temp & bitmask));
            buf += sample_size;
            buf_ptr++;
            buf_temp >>= bpb;
            buf_bits_left -= bpb;
            if(buf_ptr == buf_length)
                goto transparent_send_return;
        }
    }
    instance->write_txbuf_length = 0;
    data_ptr = 0;

transparent_send_return:
    instance->write_buf_bits_left = buf_bits_left;
    instance->write_buf_temp = buf_temp;
    instance->write_data_ptr = data_ptr;
    return buf_ptr;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hdlc_tx(void *handle,
             unsigned char *buf,
             unsigned int sample_size,
             unsigned int buf_length)
{
    struct hdlc_instance *instance = (struct hdlc_instance *) handle;
    unsigned int temp, length = 0;

    /* Versand bittransparenter Daten */
    if(instance->flags & HDLC_SEND_TRANSPARENT)
    {
        while(length != buf_length)
        {
            /* Sind noch Daten zum Versand vorhanden? Wenn nicht, dann fordere neue   *\
             * Daten an. Wenn keine verfuegbar sind, fordere einen Block mit Fuell-   *
            \* daten an und verwende diesen.                                          */
            if(instance->write_txbuf_length == 0)
            {
                instance->write_txbuf_length = instance->get_txbuf(instance->channel, 
                                                                &instance->write_txbuf);
                if(instance->write_txbuf_length == 0)
                {
                    instance->write_txbuf_length 
                        = instance->get_idletxbuf(instance->channel, 
                                                  &instance->write_txbuf);
                }
            }

            temp = send_transparent(instance, buf, sample_size, buf_length - length);
            length += temp;
            buf += temp * sample_size; 
        }
        return;
    }

    while(length < buf_length)
    {
        switch(instance->write_status)
        {
            case HDLC_STATUS_FILL:                  /* Fuellbits schreiben */
                if(instance->write_txbuf_length == 0)
                {
                    instance->write_txbuf_length 
                        = instance->get_txbuf(instance->channel, &instance->write_txbuf);

                    if(instance->write_txbuf_length == 0)
                    {
                        temp = (HDLC_FILL_FLAGS < (buf_length - length)) 
                              ? HDLC_FILL_FLAGS : (buf_length - length);
                        hdlc_write_fill(instance, buf, sample_size, temp);
                        buf += temp * sample_size;
                        length += temp;
                        continue;
                    }
                }
                instance->write_status = HDLC_STATUS_START;
                continue;

            case HDLC_STATUS_STOPFILL:              /* D-Kanal-Fuellbits schreiben */
                hdlc_write_fill(instance, buf, sample_size, buf_length);
                length = buf_length;
                continue;

            case HDLC_STATUS_START:                 /* Startflag schreiben */
                instance->write_FCS = hdlc_calculate_FCS(instance->write_txbuf,
                                                         instance->write_txbuf_length);

                instance->write_buf_temp |= 0x7E << instance->write_buf_bits_left;
                instance->write_buf_bits_left += 8;

                instance->write_status = HDLC_STATUS_DATA;
                continue;
            
            case HDLC_STATUS_DATA:                  /* Daten schreiben */
            case HDLC_STATUS_FCS:                   /* FCS schreiben */
                temp = bitstuff(instance, buf, sample_size, buf_length - length);
                buf += temp * sample_size;
                length += temp;
                continue;
            
            case HDLC_STATUS_END:                   /* End-Flag schreiben */
                instance->write_buf_temp |= 0x7E << instance->write_buf_bits_left;
                instance->write_buf_bits_left += 8;

                instance->write_status = HDLC_STATUS_FILL;
                continue;
            
            case HDLC_STATUS_ABORT:
#ifndef NO_HDLC_DEBUG
                CA_PRINTF("[%u]HDLC: ABORT generated\n", instance->channel);
#endif
                instance->write_buf_temp = 0xFF;
                instance->write_buf_bits_left = 8;
                instance->write_status = HDLC_STATUS_FILL;
                continue;
                
            default:                                 /* Darf nie auftreten! */
                return;
        }
    }        
    return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void HDLC_Tx_DChannel_StopGo(void *handle, unsigned int Stop) 
{
    struct hdlc_instance *instance = (struct hdlc_instance *) handle;

#ifndef NO_HDLC_DEBUG
    CA_PRINTF("[%u]HDLC: DChannel-StopGo\n", instance->channel);
#endif
    if(Stop)
    {
        /* Wenn Daten vorhanden, aber noch nicht bearbeitet wurden, koennen sie        *\
        \* erhalten bleiben und beim Fortsetzen des Sendens uebertragen werden.        */
        if((instance->write_status != HDLC_STATUS_START) 
            || ((instance->write_status == HDLC_STATUS_DATA) 
                && (instance->write_data_ptr != 0)))
            instance->write_txbuf_length = 0;
        instance->write_status = HDLC_STATUS_STOPFILL;
    }
    else
        if(instance->write_status == HDLC_STATUS_STOPFILL)
            instance->write_status = HDLC_STATUS_FILL;
}

