/*-------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/Entwicklung/basis/Generierung/ISDN Protokollstacks/e1/blk_rapt/src/rcs/hdlc_intern.h 1.2 2003/06/11 11:31:06Z blabitzke Exp $

    $Id: hdlc_intern.h 1.2 2003/06/11 11:31:06Z blabitzke Exp $

    $Log: hdlc_intern.h $
    Revision 1.2  2003/06/11 11:31:06Z  blabitzke
    Entfernen ueberfluessiger Includes
    Revision 1.3  2003/06/11 11:25:10Z  blabitzke
    Ueberfluessige Includes entfernt
    Revision 1.2  2002/12/11 14:35:02Z  blabitzke
    - Dateinamen fuer Includes klein schreiben
    Revision 1.1  2002/11/21 12:47:16Z  blabitzke
    Initial revision
    Revision 1.3  2002/11/18 15:07:47Z  blabitzke
    Check in vorm Cleanup
    Revision 1.2  2002/11/15 12:22:31Z  blabitzke
    Integration beendet
    Revision 1.14  2002/11/11 15:40:10Z  blabitzke
    Anpassung fuer Treiber-Integration
    Revision 1.1  2002/11/07 12:36:53Z  blabitzke
    Initial revision
    Revision 1.13  2002/11/07 11:16:39Z  blabitzke
    Cleanup
    Revision 1.12  2002/11/07 09:54:31Z  blabitzke
    calculate_FCS -> hdlc_calculate_FCS
    Revision 1.11  2002/11/05 16:23:45Z  blabitzke
    Stand vor dem Code-Cleanup
    Revision 1.10  2002/10/31 09:50:43Z  blabitzke
    - Lauffähige Version vor der Umstrukturierung sichern
    Revision 1.9  2002/10/29 14:04:54Z  blabitzke
    - Anpassung an neue Codevarianten
    Revision 1.8  2002/10/25 16:14:04Z  blabitzke
    octett -> octet
    Revision 1.7  2002/10/25 13:29:48Z  blabitzke
    - An die Abteilungsvorgaben fuer Module angepasst
    Revision 1.6  2002/10/17 14:28:16Z  blabitzke
    Abschliessende Korrekturen
    Revision 1.5  2002/10/17 12:37:37Z  blabitzke
    HDLC_STATUS_RESTART ergaenzt
    Revision 1.4  2002/10/15 18:16:05Z  blabitzke
    Zum schnelleren Testen NDEBUG definiert
    Revision 1.3  2002/10/15 15:13:47Z  blabitzke
    Zustand vom 14.10. bzgl. der Lauffaehigkeit erreicht
    Revision 1.2  2002/10/15 13:43:55Z  blabitzke
    - Neue Arbeitsumgebung
    - uebersetzbar
    Revision 1.1  2002/10/15 11:43:22Z  blabitzke
    Initial revision
    Revision 1.1  2002/10/15 11:11:20Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef HDLC_INTERN_H
#define HDLC_INTERN_H

#ifdef NDEBUG
#define NO_HDLC_DEBUG
#endif

#include "hdlc.h"
#include "crc16.h"

/* für CA_PRINTF */
#include "basetype.h"
#include "debug.h"
#include "lower.h"

#define HDLC_MALLOC(x) CA_MALLOC(x)
#define HDLC_FREE(x) CA_FREE(x)

/*-------------------------------------------------------------------------------------*\
 * Struktur fuer die Instanzen-Verwaltung                                              *
\*-------------------------------------------------------------------------------------*/
struct hdlc_module {
    /*@null@*/ struct hdlc_instance *first; 
    /*@null@*/ struct hdlc_instance *last;
};

/*-------------------------------------------------------------------------------------*\
 * Moegliche Zustaende bei der HDLC-Bearbeitung                                        *
 * INTERFRAME - Zustand zwischen zwei Frames, wenn mit 1-Bits aufgefuellt wird         *
 * FILL       - Zustand zwischen zwei Frames, wenn mit Flags aufgefuellt bzw. ein Flag *
 *              in Kuerze erwartet wird                                                *
 * START      - Potentielles Startflag gefunden. Sofern kein weiteres Flag folgt, hat  *
 *              ein Frame begonnen                                                     *
 * FCS        - Die Daten sind codiert, als naechstes ist die FCS dran                 *
 * END        - Das Frame ist komplett und muss nur noch mit dem Endflag abgeschlossen *
 *              werden                                                                 *
 * ABORT      - Ein Abort soll ausgeloest werden                                       *
\*-------------------------------------------------------------------------------------*/
enum hdlc_status {HDLC_STATUS_INTERFRAME, HDLC_STATUS_FILL, HDLC_STATUS_STOPFILL, 
                  HDLC_STATUS_START, HDLC_STATUS_DATA, HDLC_STATUS_FCS, HDLC_STATUS_END, 
                  HDLC_STATUS_ABORT};

/*-------------------------------------------------------------------------------------*\
 * Verwaltungsstruktur einer Protokollinstanz                                          *
\*-------------------------------------------------------------------------------------*/
struct hdlc_instance {
           struct hdlc_module *module; 
           unsigned int (*get_txbuf)(unsigned int, unsigned char **);
           unsigned int (*get_idletxbuf)(unsigned int, unsigned char **);
           void (*read)(unsigned int, unsigned char *, unsigned int, unsigned int, unsigned int);
           unsigned int channel;
           unsigned int flags;
           unsigned char bits_per_byte;
           unsigned int  buffer_size;
/*@null@*/ struct hdlc_instance *next;
           unsigned int  read_buf_bits_left;
           unsigned int  read_buf_temp;
           unsigned char *read_buf;
           unsigned int  read_buf_length;
           unsigned int  read_data_bits_left;
           unsigned int  read_data_temp;
           unsigned int  read_frame_error;
           unsigned int  read_status;
           unsigned int  write_buf_bits_left;
           unsigned int  write_buf_shift;
           unsigned long write_buf_temp;
           unsigned int  write_data_bits_left;
           unsigned int  write_data_ptr;
           unsigned int  write_data_temp;
           unsigned int  write_FCS;
           unsigned int  write_status;
/*@null@*/ unsigned char *write_txbuf;
           unsigned int  write_txbuf_length;
};

/*-------------------------------------------------------------------------------------*\
 * In der Struktur hdlc_struct_sequence_info ist vermerkt, wieviele Einsen von der     *
 * niederwertigen Seite aus gerechnet vorhanden sind. Zudem wird angegeben, wo die     *
 * letzte Null vor einer potentiellen 11111-Folge vorhanden ist. Dabei steht der Wert  *
 * acht für die Abwesenheit einer Null in der Bitfolge.                                *
\*-------------------------------------------------------------------------------------*/
#ifndef __linux__
#pragma warning(disable : 4214)
#endif/*--- #ifndef __linux__ ---*/
struct hdlc_struct_sequence_info {
    unsigned short right : 4; /* Anzahl der 1-Bits auf der niederwertigen Seite */
    unsigned short last0 : 4; /* Letzte Null vor einer evtl. 11111-Folge */
};
#ifndef __linux__
#pragma warning(default : 4214)
#endif/*--- #ifndef __linux__ ---*/

extern struct hdlc_struct_sequence_info HDLC_sequence[];

/*-------------------------------------------------------------------------------------*\
 * Berechnung einer Frame Check Sequence (FCS)                                         *
 * Parameter: buf - Zeiger auf die Daten                                               *
 *            length - Laenge der Daten                                                *
 * Return: FCS                                                                         *
\*-------------------------------------------------------------------------------------*/
unsigned int hdlc_calculate_FCS(unsigned char *buf, unsigned int length);

#endif /* ifndef HDLC_INTERN_H */
