/*-------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/Entwicklung/basis/Generierung/ISDN Protokollstacks/e1/blk_rapt/src/rcs/hdlc_decode.c 1.2 2003/06/11 11:31:05Z blabitzke Exp $

    $Id: hdlc_decode.c 1.2 2003/06/11 11:31:05Z blabitzke Exp $

    $Log: hdlc_decode.c $
    Revision 1.2  2003/06/11 11:31:05Z  blabitzke
    Entfernen ueberfluessiger Includes
    Revision 1.4  2003/06/11 11:25:06Z  blabitzke
    Ueberfluessige Includes entfernt
    Revision 1.3  2003/02/04 12:32:51Z  blabitzke
     - HDLC-Modul von den in IOM verwendeten Datenstrukturen abstrahiert
    Revision 1.2  2002/11/19 12:24:41Z  blabitzke
    - BL: Update der HDLC-Routinen
    Revision 1.3  2002/11/18 15:07:46Z  blabitzke
    Check in vorm Cleanup
    Revision 1.2  2002/11/15 12:22:12Z  blabitzke
    Integration beendet
    Revision 1.10  2002/11/11 15:40:09Z  blabitzke
    Anpassung fuer Treiber-Integration
    Revision 1.9  2002/11/07 11:16:20Z  blabitzke
    Cleanup
    Revision 1.8  2002/11/07 09:58:45Z  blabitzke
    - Cleanup
    - mit Variablen fuer HDLC-Testlaeufe versehen
    Revision 1.7  2002/11/05 16:23:44Z  blabitzke
    Stand vor dem Code-Cleanup
    Revision 1.6  2002/11/04 10:03:39Z  blabitzke
    Ueberfluessige Abfrage entfernt
    Revision 1.5  2002/10/31 17:27:47Z  blabitzke
    - Laufzeitoptimierungen
    Revision 1.4  2002/10/31 09:50:42Z  blabitzke
    - Lauffähige Version vor der Umstrukturierung sichern
    Revision 1.3  2002/10/25 16:14:03Z  blabitzke
    octett -> octet
    Revision 1.2  2002/10/25 13:29:47Z  blabitzke
    - An die Abteilungsvorgaben fuer Module angepasst
    Revision 1.1  2002/10/24 17:08:27Z  blabitzke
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

#include "hdlc_intern.h"

/*-------------------------------------------------------------------------------------*\
 * Umkehrung des Bitstuffings                                                          *
 * Parameter: instance - Protokollinstanz                                              *
 *            data - Zeiger auf die Rohdaten                                           *
 *            data_length - deren Laenge in Bits                                       *
 * Return: Anzahl der verarbeiteten Bytes                                              *
\*-------------------------------------------------------------------------------------*/
static unsigned int debitstuff(struct hdlc_instance *instance,
                               unsigned char *data, 
                               unsigned int sample_size,
                               unsigned int data_length)
{
    unsigned int buf_length, buf_ptr, buf_bits_left, buf_temp, 
                 data_bits_left, data_temp, 
                 one_bits, data_ptr,
                 bpb, shift = 0;
    unsigned char *buf, bitmask;

    buf_ptr = instance->read_buf_length;
    buf_length = instance->buffer_size;

    /* Zu grosser Datenblock, vermutlich gab es irgendwo einen Fehler */
    if(buf_ptr == buf_length)
    {
#ifndef NO_HDLC_DEBUG
        CA_PRINTF("[%u]HDLC: Frame too long.\n", instance->channel);
#endif
        instance->read_frame_error = 1;
        instance->read_status = HDLC_STATUS_FILL;
        return 0;
    }

    buf = instance->read_buf;
    data_ptr = 0;

    bpb = (unsigned int) instance->bits_per_byte;
    bitmask = (unsigned char) (0xFF >> (8 - bpb));
    buf_bits_left = instance->read_buf_bits_left;
    buf_temp = instance->read_buf_temp;
    data_bits_left = instance->read_data_bits_left;
    data_temp = instance->read_data_temp;

    while((buf_ptr != buf_length) && ((data_ptr != data_length) || (data_bits_left >= 8)))
    {
        /* Zuerst Daten zu mindestens einem Oktett sammeln */
        while((data_bits_left < 8) && (data_ptr != data_length))
        {
            data_temp |= (*data & bitmask) << data_bits_left;
            data += sample_size;
            data_ptr++;
            data_bits_left += bpb;
        }

        /* Konnten genug Daten bereit gestellt werden? */
        if(data_bits_left < 8)
            break;
        
        one_bits = (unsigned int) HDLC_sequence[data_temp & 0xFF].right;
        if(one_bits < 5)
        {
            /* Keine 11111-Folge am Anfang */
            shift = (unsigned int) HDLC_sequence[data_temp & 0xFF].last0 + 1;
            buf_temp |= (data_temp & (0xFF >> (8 - shift))) << buf_bits_left;
            buf_bits_left += shift;
        }
        else if(one_bits == 5)
        {
            /* 11111-Folge gefunden */
            shift = 6;
            buf_temp |= 0x1F << buf_bits_left;
            buf_bits_left += 5;
        }
        else if(one_bits == 6)
        {
            /* Flag gefunden */
            if((buf_bits_left % 8) != 1)
            {
                /* Daten koennen nur ganze Oktetts sein. Also gab es einen Fehler */
                instance->read_frame_error = 1;
                instance->read_status = HDLC_STATUS_FILL;
                goto return_label;
            }
            else
            {
                buf_bits_left--;
                data_bits_left++;
                data_temp <<= 1;
                instance->read_status = HDLC_STATUS_FCS;
                goto return_label;
            }
        }
        else
        {
            /* Abort gefunden */
            instance->read_frame_error = 1;
            instance->read_status = HDLC_STATUS_FILL;
            goto return_label;
        }

        data_temp >>= shift;
        data_bits_left -= shift;

        /* Bits in den Puffer kopieren */
        if(buf_bits_left >= 8)
        {
            buf[buf_ptr++] = (unsigned char) (buf_temp & 0xFF);
            buf_temp >>= 8;
            buf_bits_left -= 8;
        }
    }
return_label:
    while((buf_bits_left >= 8) && (buf_ptr != buf_length))
    {
        buf[buf_ptr++] = (unsigned char) (buf_temp & 0xFF);
        buf_temp >>= 8;
        buf_bits_left -= 8;
    }

    instance->read_buf_length = buf_ptr;
    instance->read_buf_bits_left = buf_bits_left;
    instance->read_buf_temp = buf_temp;
    instance->read_data_bits_left = data_bits_left;
    instance->read_data_temp = data_temp;

    return data_ptr;
}

/*-------------------------------------------------------------------------------------*\
 * Transparenter Datenempfang                                                          *
 * Parameter: instance - Protokollinstanz                                              *
 *            data - Zeiger auf die Rohdaten                                           *
 *            data_length - deren Laenge in Bits                                       *
 * Return: Anzahl der verarbeiteten Bytes                                              *
\*-------------------------------------------------------------------------------------*/
static unsigned int recv_transparent(struct hdlc_instance *instance,
                                     unsigned char *data, 
                                     unsigned int sample_size,
                                     unsigned int data_length)
{
    unsigned int buf_ptr, buf_size, bpb, data_bits_left, data_ptr, data_temp;
    unsigned char bitmask, *buf;

    buf = instance->read_buf;
    
    buf_ptr = instance->read_buf_length;
    buf_size = instance->buffer_size;

    bpb = (unsigned int) instance->bits_per_byte;
    bitmask = (unsigned char) (0xFF >> (8 - bpb));
    data_bits_left = instance->read_data_bits_left;
    data_temp = instance->read_data_temp;

    data_ptr = 0;

    while((buf_ptr != buf_size) && (data_ptr != data_length))
    {
        /* Zuerst Daten zu mindestens einem Oktett sammeln */
        while((data_bits_left < 8) && (data_ptr != data_length))
        {
            data_temp |= ((*data) & bitmask) << data_bits_left;
            data += sample_size;
            data_ptr++;
            data_bits_left += bpb;
        }

        /* Konnten genug Daten bereit gestellt werden? */
        if(data_bits_left < 8)
            break;
        
        /* Bits in den Puffer kopieren */
        buf[buf_ptr++] = (unsigned char) (data_temp & 0xFF);
        data_temp >>= 8;
        data_bits_left -= 8;
    }
    instance->read_buf_length = buf_ptr;
    instance->read_data_bits_left = data_bits_left;
    instance->read_data_temp = data_temp;

    return data_ptr;
}

/*-------------------------------------------------------------------------------------*\
 * Hinweis: Hoerensagen zufolge sollen einige Implementierungen/Hardware Null-Bits     *
 *          "wiederverwenden", d.h. sie generieren Daten wie z.B. 011111101111110 und  *
 *          verstehen darunter zwei Flags. Dieser Fall wird zwar unterstuetzt, doch    *
 *          ist die Routine fuer mit der Spezifikation konformes Verhalten optimiert.  *
\*-------------------------------------------------------------------------------------*/
void  hdlc_rx(void *handle,
              unsigned char *data,
              unsigned int sample_size,
              unsigned int data_length)
{
    struct hdlc_instance *instance = (struct hdlc_instance *) handle;
    unsigned int data_ptr, data_temp, data_bits_left,
                 bpb, FCS, one_bits, shift, temp;
    unsigned char bitmask;

    if(data_length == 0)
        return;

    data_ptr = 0;

    /* Empfang bittransparenter Daten */
    if(instance->flags & HDLC_RECV_TRANSPARENT)
    {
        while(data_ptr != data_length)
        {
            temp = recv_transparent(instance, data, sample_size, data_length - data_ptr);
            data_ptr += temp;
            data += temp * sample_size;
            instance->read(instance->channel, instance->read_buf, 
                           instance->read_buf_length, 0, 0);
            instance->read_buf_length = 0;
        }
        return;
    }

    data_bits_left = instance->read_data_bits_left;
    data_temp = instance->read_data_temp;
    bpb = (unsigned int) instance->bits_per_byte;
    bitmask = (unsigned char) (0xFF >> (8 - bpb));

    while(data_ptr != data_length)
    {
        /* Zuerst Daten zu mindestens einem Oktett sammeln */
        while((data_bits_left < 8) && (data_ptr != data_length))
        {
            data_temp |= (*data & bitmask) << data_bits_left;
            data += sample_size;
            data_ptr++;
            data_bits_left += bpb;
        }
                
        /* Konnten genug Daten bereit gestellt werden? */
        if(data_bits_left < 8)
            break;
        
        switch(instance->read_status)
        {
            case HDLC_STATUS_FILL:
                while(data_bits_left >= 8)
                {
                    one_bits = (unsigned int) HDLC_sequence[data_temp & 0xFF].right;
                    if((one_bits < 6) || (one_bits == 7))
                    {
                        /* Keine 11111-Folge am Anfang */
                        shift = (unsigned int) HDLC_sequence[data_temp & 0xFF].last0 + 1;
                        data_temp >>= shift;
                        data_bits_left -= shift;
                    }
                    else if(one_bits == 6)
                    {
                        /* Flag gefunden */
                        data_temp >>= 7;
                        data_bits_left -= 7;
                        instance->read_status = HDLC_STATUS_START;
                        break;
                    }
                    else
                    {
                        /* 11111111-Folge */
                        data_temp >>= 1;
                        data_bits_left--;
                        /*--- data_temp >>= 8; ---*/
                        /*--- data_bits_left -= 8; ---*/
                    }
                }
                continue;

            case HDLC_STATUS_INTERFRAME:
                if((data_temp & 0xFF) == 0xFF)
                {
                    data_temp >>= 8;
                    data_bits_left -= 8;
                }
                else
                    instance->read_status = HDLC_STATUS_FILL;
                continue;
                
            case HDLC_STATUS_START:
                if((data_temp & 0xFF) == 0x7E)
                {
                    data_temp >>= 8;
                    data_bits_left -= 8;
                }
                else
                {
                    instance->read_buf_bits_left = 0;
                    instance->read_buf_temp = 0;
                    instance->read_frame_error = 0;
                    instance->read_buf_length = 0;
                    instance->read_status = HDLC_STATUS_DATA;
                }
                continue;

            case HDLC_STATUS_DATA:
                instance->read_data_bits_left = data_bits_left;
                instance->read_data_temp = data_temp;
                temp = debitstuff(handle, data, sample_size, data_length - data_ptr);
                data_ptr += temp;
                data += temp * sample_size;
                data_bits_left = instance->read_data_bits_left;
                data_temp = instance->read_data_temp;
                if(instance->read_frame_error)
                {
                    /* Sonderfall: Wenn zwischen den Frames mit 0xFF gefuellt wird,   *\
                     * ist dieser Abort nicht korrekt, da nur eins dieser 0xFF        *
                    \* gefunden wurde.                                                */
                    if(!(instance->flags & HDLC_INTERFRAME_ONES) 
                            || (instance->read_buf_length > 0))
                    {
#ifndef NO_HDLC_DEBUG
                        CA_PRINTF("[%u]HDLC: Frameabort\n", instance->channel);
#endif
                        if((instance->read_buf_bits_left > 0) 
                            && (instance->read_buf_length != instance->buffer_size))
                        {
                            instance->read_buf[instance->read_buf_length++] 
                                = (unsigned char) (instance->read_buf_temp & 0xFF);
                        }
                        instance->read(instance->channel, instance->read_buf, 
                                       instance->read_buf_length, 1, 0);
                    }
                    else
                        instance->read_status = HDLC_STATUS_INTERFRAME;

                    instance->read_buf_temp = 0;
                    instance->read_buf_bits_left = 0;
                }
                continue;
                
            case HDLC_STATUS_FCS:
                if(instance->read_buf_length >= 2)
                {
                    FCS = (unsigned int) 
                          instance->read_buf[instance->read_buf_length - 2]
                        | (instance->read_buf[instance->read_buf_length - 1] << 8);
                    if(FCS != hdlc_calculate_FCS(instance->read_buf, 
                              instance->read_buf_length - 2))
                    {
                        instance->read(instance->channel, instance->read_buf, 
                                       instance->read_buf_length - 2, 
                                       instance->read_frame_error, 1);
                        instance->read_status = HDLC_STATUS_START;
#ifndef NO_HDLC_DEBUG
                        CA_PRINTF("[%u]HDLC: CRC-Error.\n", instance->channel);
#endif
                        continue;
                    }

                    instance->read(instance->channel, instance->read_buf, 
                                   instance->read_buf_length - 2,
                                   instance->read_frame_error, 0);
                    instance->read_status = HDLC_STATUS_START;
                    continue;
                }
                else
                {
                    instance->read(instance->channel, instance->read_buf, 
                                   instance->read_buf_length, 1, 0);
                    instance->read_status = HDLC_STATUS_START;
                }
                continue;
            default:
                break;   /* Das sollte unmoeglich sein! */
        }
    }
    instance->read_data_bits_left = data_bits_left;
    instance->read_data_temp = data_temp;
    return;
}
