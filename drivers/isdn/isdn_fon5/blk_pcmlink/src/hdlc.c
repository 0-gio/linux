/*-------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/Entwicklung/basis/Generierung/ISDN Protokollstacks/e1/blk_rapt/src/rcs/hdlc.c 1.2 2003/06/11 11:31:04Z blabitzke Exp $

    $Id: hdlc.c 1.2 2003/06/11 11:31:04Z blabitzke Exp $

    $Log: hdlc.c $
    Revision 1.2  2003/06/11 11:31:04Z  blabitzke
    Entfernen ueberfluessiger Includes
    Revision 1.2  2003/06/11 11:25:05Z  blabitzke
    Ueberfluessige Includes entfernt
    Revision 1.1  2002/11/21 12:47:10Z  blabitzke
    Initial revision
    Revision 1.3  2002/11/18 15:07:45Z  blabitzke
    Check in vorm Cleanup
    Revision 1.2  2002/11/15 12:22:04Z  blabitzke
    Integration beendet
    Revision 1.19  2002/11/11 15:40:03Z  blabitzke
    Anpassung fuer Treiber-Integration
    Revision 1.1  2002/11/07 12:36:54Z  blabitzke
    Initial revision
    Revision 1.18  2002/11/07 11:15:44Z  blabitzke
    Cleanup
    Revision 1.17  2002/11/07 09:59:27Z  blabitzke
    calculate_FCS -> hdlc_calculate_FCS
    Revision 1.16  2002/11/05 16:23:38Z  blabitzke
    Stand vor dem Code-Cleanup
    Revision 1.15  2002/10/31 09:50:40Z  blabitzke
    - Lauffähige Version vor der Umstrukturierung sichern
    Revision 1.14  2002/10/29 14:04:05Z  blabitzke
    - Anpassung an neue Codevariante
    - Bugfixing
    Revision 1.13  2002/10/25 16:14:02Z  blabitzke
    octett -> octet
    Revision 1.12  2002/10/25 13:29:45Z  blabitzke
    - An die Abteilungsvorgaben fuer Module angepasst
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

/*-------------------------------------------------------------------------------------*\
 * Dieses Modul bietet Funktionen zur Behandlung von HDLC an.                          *
 *                                                                                     *
 * Ihre Funktion ist in hdlc.h dokumentiert.                                           *
\*-------------------------------------------------------------------------------------*/

#include "hdlc.h"
#include "hdlc_intern.h"
#include "hdlc_data.h"

static struct hdlc_module module = {(struct hdlc_instance *) NULL,
                                    (struct hdlc_instance *) NULL,
};

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int hdlc_init(void)
{
#ifdef HDLC_ASSERT
    (void) BL_debug_init();
#endif

    return 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hdlc_deinit(void)
{
    while(module.first != NULL)
        hdlc_deactivate(module.first);

#ifdef HDLC_ASSERT
    BL_debug_deinit();
#endif

    return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
/*@null@*/ 
void *hdlc_activate(unsigned int channel,
                    unsigned int (*get_txbuf_func)(unsigned int, unsigned char **),
                    unsigned int (*get_idletxbuf_func)(unsigned int, unsigned char **),
                    void (*read_func)(unsigned int, unsigned char *,
                                 unsigned int, unsigned int, unsigned int),
                    unsigned int flags, unsigned char bits_per_byte, 
                    unsigned int buffer_size)
{
    struct hdlc_instance *instance;

    instance = HDLC_MALLOC(sizeof(struct hdlc_instance));
    if(!instance)
        return (void *) NULL;

    instance->module = &module;
    instance->get_txbuf = get_txbuf_func;
    instance->get_idletxbuf = get_idletxbuf_func;
    instance->read = read_func;
    instance->channel = channel;

    instance->buffer_size = buffer_size + 2;

    instance->read_buf = HDLC_MALLOC((buffer_size + 2) * sizeof(unsigned char));
    if(!instance->read_buf)
    {
        HDLC_FREE(instance);
        return NULL;
    }

    instance->next = (struct hdlc_instance *) NULL;
    
    if(module.first == NULL)
        module.first = instance;

    if(module.last != NULL)
        module.last->next = instance;

    module.last = instance;

    hdlc_reset(instance, flags, bits_per_byte);

    return (void *) instance;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hdlc_reset(void *handle, unsigned int flags, unsigned char bits_per_byte)
{
    struct hdlc_instance *instance = (struct hdlc_instance *) handle;

    instance->bits_per_byte = bits_per_byte;
    instance->flags = flags;

    instance->read_buf_bits_left = 0;
    instance->read_buf_length = 0;
    instance->read_buf_temp = 0;
    instance->read_data_bits_left = 0;
    instance->read_data_temp = 0;
    instance->read_status = HDLC_STATUS_FILL;
    instance->write_buf_bits_left = 0;
    instance->write_buf_shift = 0;
    instance->write_buf_temp = 0;
    instance->write_data_bits_left = 0;
    instance->write_data_ptr = 0;
    instance->write_data_temp = 0;
    instance->write_status = HDLC_STATUS_FILL;
    instance->write_txbuf_length = 0;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void hdlc_deactivate(/*@notnull@*/ void *handle)
{
    struct hdlc_instance *instance, *ptr;
    if(handle == NULL) 
    {  
        return;
    }
    
    if(module.first == (struct hdlc_instance *) handle)
    {
        instance = module.first;
        module.first = instance->next;

        if(module.first == (struct hdlc_instance *) NULL)
            module.last = (struct hdlc_instance *) NULL;
    }
    else
    {
        ptr = module.first;

        if(ptr != NULL)
        {
            while((ptr->next != handle) && (ptr->next != NULL))
                ptr = ptr->next;

            if(ptr->next == handle)
            {
                instance = ptr->next;
                ptr->next = instance->next;
                if(ptr->next == NULL)
                    module.last = ptr;
            }
            else 
                return;
        }
        else
            return;
    }

    HDLC_FREE(instance->read_buf);

    HDLC_FREE(instance);

    return;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int hdlc_calculate_FCS(unsigned char *buf, unsigned int length)
{
    unsigned int FCS, i;

    FCS = (unsigned int) InitCrc16();

    for(i=0; i < length; i++)
        FCS = DoCrc16(FCS, buf[i]);
    FCS = FinishCrc16(FCS);

    return FCS;
}
