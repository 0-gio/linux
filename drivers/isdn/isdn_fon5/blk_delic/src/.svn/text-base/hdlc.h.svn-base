/*-------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/Entwicklung/basis/Generierung/ISDN Protokollstacks/e1/blk_rapt/src/rcs/hdlc.h 1.1 2003/02/12 10:11:46Z NPansch Exp $

    $Id: hdlc.h 1.1 2003/02/12 10:11:46Z NPansch Exp $

    $Log: hdlc.h $
    Revision 1.1  2003/02/12 10:11:46Z  NPansch
    Initial revision
    Revision 1.2  2003/02/04 12:32:50Z  blabitzke
     - HDLC-Modul von den in IOM verwendeten Datenstrukturen abstrahiert
    Revision 1.1  2002/11/21 12:46:05Z  blabitzke
    Initial revision
    Revision 1.3  2002/11/18 15:07:46Z  blabitzke
    Check in vorm Cleanup
    Revision 1.2  2002/11/15 12:22:04Z  blabitzke
    Integration beendet
    Revision 1.11  2002/11/11 15:40:07Z  blabitzke
    Anpassung fuer Treiber-Integration
    Revision 1.1  2002/11/07 12:36:55Z  blabitzke
    Initial revision
    Revision 1.10  2002/11/07 11:15:49Z  blabitzke
    Cleanup
    Revision 1.9  2002/11/07 09:59:03Z  blabitzke
    Cleanup
    Revision 1.8  2002/11/05 16:23:42Z  blabitzke
    Stand vor dem Code-Cleanup
    Revision 1.7  2002/10/31 09:50:41Z  blabitzke
    - Lauffähige Version vor der Umstrukturierung sichern
    Revision 1.6  2002/10/25 16:14:02Z  blabitzke
    octett -> octet
    Revision 1.5  2002/10/17 14:28:15Z  blabitzke
    Abschliessende Korrekturen
    Revision 1.4  2002/10/15 18:16:35Z  blabitzke
    Puffergroesse muss die FCS beruecksichtigen!
    Revision 1.3  2002/10/15 15:13:46Z  blabitzke
    Zustand vom 14.10. bzgl. der Lauffaehigkeit erreicht
    Revision 1.2  2002/10/15 13:43:50Z  blabitzke
    - Neue Arbeitsumgebung
    - uebersetzbar
    Revision 1.1  2002/10/15 11:43:20Z  blabitzke
    Initial revision
    Revision 1.1  2002/10/15 11:11:18Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * Dieses Modul bietet Funktionen zur Behandlung von HDLC an.                          *
 *                                                                                     *
 * Nach der Initialisierung durch init() koennen durch Aufruf von activate() ein oder  *
 * mehrere Protokoll-Interpreter-Instanzen erzeugt werden. Entsprechend geben          *
 * deactivate() und deinit() die entsprechenden Resourcen wieder frei.                 *
 *                                                                                     *
 * Mit hdlc_write() werden Daten zur Aufbereitung nach HDLC zur Verfuegung gestellt.   *
 * Ueber eine vorher beim hdlc_activate() angegebene Callback-Funktion (im Diagramm    *
 * zur Verdeutlichung als hdlc_write_callback bezeichnet) kann zu einem spaeteren      *
 * Zeitpunkt mitgeteilt werden, dass der Puffer abgearbeitet wurde und daher wieder    *
 * zur Verfügung steht. Der Aufruf von hdlc_tx() veranlasst das Generieren der         *
 * gewuenschten Datenmenge im HDLC-Format aus vorliegenden Puffern bzw. durch das      *
 * Erzeugen von Fuellmustern.                                                          *
 *                                                                                     *
 * Das Modul bekommt per hdlc_rx() HDLC-Daten geliefert, die nach ihrer Verarbeitung   *
 * direkt an die darueber liegende Schicht ueber eine ebenfalls vorher mitgeteilte     *
 * Funktion gesandt werden. Der nach oben gelieferte Puffer wird ueber                 *
 * hdlc_read_callback() als wieder verfuegbar bekannt gegeben.                         *
 *                                                                                     *
 * Bei allen uebergebenen Puffern wird angenommen, dass die Daten Byte fuer Byte       *
 * verarbeitet werden, d.h. das erste Byte ist das erste Datenbyte. Zu beachten ist    *
 * das insbesondere deshalb, dass die einzelnen Bits in den Bytes vom niederwertigsten *
 * zum hoechstwertigen Bit gelesen werden und diese Leserichtung entgegen der          *
 * Leserichtung der Bytes ist! (Das ist ueblich fuer HDLC, sollte aber kurz dokumen-   *
 * tiert sein, um Missverstaendnissen vorzubeugen.)                                    *
 *                                                                                     *
 *            hdlc_write_callback    hdlc_read                                         *
 *                              ^    ^                                                 *
 *           hdlc_write() -+    |    |    +- hdlc_read_callback()                      *
 *                         V    |    |    V                                            *
 *                        +----------------+                                           *
 *   hdlc_init()       -> |                | -> malloc                                 *
 *   hdlc_activate()   -> |                | -> free                                   *
 *                        |   HDLC-Modul   |                                           *
 *   hdlc_deactivate() -> |                |                                           *
 *   hdlc_deinit()     -> |                |                                           *
 *                        +----------------+                                           *
 *                          |            ^                                             *
 *                          v            |                                             *
 *                      hdlc_tx()     hdlc_rx()                                        *
 *                                                                                     *
 * (Legende: Im Modul definierte Funktionen enden auf (), alle anderen werden durch    *
 * aufrufende Programme vorgegeben.)                                                   *
\*-------------------------------------------------------------------------------------*/
#ifndef __HDLC_H__
#define __HDLC_H__

/* Optionen fuer eine HDLC-Instanz */
#define HDLC_INTERFRAME_ONES 0x01
#define HDLC_SEND_TRANSPARENT 0x02
#define HDLC_RECV_TRANSPARENT 0x04

/* Anzahl der Flags, die erzeugt werden, wenn keine Daten vorhanden sind */
#define HDLC_FILL_FLAGS 32

/* Fehlerwert, der bei Funktionsaufrufen vorkommen kann */
#define HDLC_ERROR 0x01

/* Sofern beim Generieren von Daten die Nicht-Daten-Bits der Bytes erhalten bleiben    *\
\* sollen, muss dieses Define gesetzt werden.                                          */
/*--- #define HDLC_PRESERVE_BUFFER ---*/

/*-------------------------------------------------------------------------------------*\
 * Initialisiert die Modul-spezifischen Daten                                          *
 *                                                                                     *
 * Return: 0 bei Erfolg                                                                *
\*-------------------------------------------------------------------------------------*/
unsigned int hdlc_init(void);

/*-------------------------------------------------------------------------------------*\
 * Freigabe aller mit dem Modul verbundenen Resourcen                                  *
 *                                                                                     *
 * Return: 0 bei Erfolg                                                                *
\*-------------------------------------------------------------------------------------*/
void hdlc_deinit(void);

/*-------------------------------------------------------------------------------------*\
 * Erstelle eine Instanz des Moduls                                                    *
 * Parameter: channel - Kanalidentifikation                                            *
 *                                                                                     *
 *            get_txbuf - Anfordern des naechsten Sendepuffers                         *
 *                        Argumente: Kanalidentifikation und Zeiger auf den erwarteten *
 *                                   Pufferzeiger                                      *
 *                        Ergebnis: Anzahl der Datenbytes im Puffer bzw. 0, wenn keine *
 *                                  Daten verfuegbar sind.                             *
 *                                                                                     *
 *            read - Uebergabe der gelesenen Daten                                     *
 *                   Argumente: Kanalidentifikation, Zeiger auf die Daten, Laenge der  *
 *                              Daten, Flags, ob ein FrameError und/oder CRCError      *
 *                              aufgetreten ist                                        *
 *                                                                                     *
 *            flags - s. HDLC_reset                                                    *
 *                                                                                     *
 *            bits_per_byte - Anzahl der Nutzbits pro Datenbyte                        *
 *                                                                                     *
 *            buffer_size - Groesse der Datenpuffer                                    *
 *                                                                                     *
 * Return: NULL bei Fehler, ein Handle bei Erfolg                                      *
\*-------------------------------------------------------------------------------------*/
/*@null@*/
void *hdlc_activate(unsigned int channel,
                    unsigned int (*get_txbuf_func)(unsigned int, unsigned char **),
                    unsigned int (*get_idletxbuf_func)(unsigned int, unsigned char **),
                    void (*read_func)(unsigned int, unsigned char *,
                                 unsigned int, unsigned int, unsigned int),
                    unsigned int flags, unsigned char bits_per_byte, 
                    unsigned int buffer_size);

/*-------------------------------------------------------------------------------------*\
 * Reset der HDLC-Instanz                                                              *
 * Parameter: instance - Zeiger auf die HDLC-Instanz                                   *
 *                                                                                     *
 *            flags - 0 fuer default-Werte                                             *
 *                  - HDLC_INTERFRAME_ONES, um Einsen statt Flags zwischen Frames      *
 *                    zu verwenden                                                     *
 *                  - HDLC_SEND_TRANSPARENT, um gesendete Daten nicht gemaess HDLC,    *
 *                    sondern transparent zu behandeln                                 *
 *                  - HDLC_RECV_TRANSPARENT, um empfangene Daten nicht gemaess HDLC,   *
 *                    sondern transparent zu behandeln                                 *
 *                                                                                     *
 *            bits_per_byte - Anzahl der Nutzbits pro Datenbyte                        *
\*-------------------------------------------------------------------------------------*/
void hdlc_reset(void *handle, unsigned int flags, unsigned char bits_per_byte);

/*-------------------------------------------------------------------------------------*\
 * Gib mit der Modulinstanz verbundene Resourcen frei                                  *
 *                                                                                     *
 * Parameter: Instanzhandle                                                            *
 *                                                                                     *
 * Return: 0 bei Erfolg                                                                *
 *                                                                                     *
 * Hinweise: Noch vorhandene Puffer der uebergeordneten Schicht werden nicht freige-   *
 *           geben. Alle Puffer der Instanz (auch die, die auf ein Callback warten     *
 *           muessten!) werden freigegeben.                                            *
\*-------------------------------------------------------------------------------------*/
void hdlc_deactivate(/*@notnull@*/void *handle);

/*-------------------------------------------------------------------------------------*\
 * Anforderung von HDLC-Daten                                                          *
 *                                                                                     *
 * Parameter: handle      - Instanz des Moduls                                         *
 *            txdata      - Zeiger auf das erste zu schreibende Element                *
 *            sample_size - Groesse eines Datenelements, also das zum Durchlaufen der  *
 *                          Elementliste noetige Inkrement                             *
 *            length      - Laenge des zu fuellenden Puffers                           *
\*-------------------------------------------------------------------------------------*/
void hdlc_tx(void *handle,
             unsigned char *txdata,
             unsigned int sample_size,
             unsigned int length);

/*-------------------------------------------------------------------------------------*\
 * HDLC-Daten werden von unten eingespeist                                             *
 *                                                                                     *
 * Parameter: handle      - Instanz des Moduls                                         *
 *            rxdata      - Zeiger auf das erste zu lesende Element                    *
 *            sample_size - Groesse eines Datenelements, also das zum Durchlaufen der  *
 *                          Elementliste noetige Inkrement                             *
 *            length      - Laenge des Datenpuffers                                    *
 *                                                                                     *
 * Hinweis: Die Daten werden aus den HDLC-Frames ausgepackt und nach oben ueber die    *
 *          beim activate() bekannt gegebene Funktion weitergesandt. Der dafuer        *
 *          verwendete Puffer kann erst nach dem hdlc_read_callback() freigegeben      *
 *          werden, waehrend die untere Schicht bereits durch das Zurueckkehren dieser *
 *          Funktion den urspruenglichen Datenpuffer weiterverwenden kann. Die nach    *
 *          oben meldende Funktion hat das folgende Interface:                         *
 *          unsigned int hdlc_read(void *handle, char *buf, unsigned int length);      *
 *                                                                                     *
 *          Achtung: Es wird angenommen, dass die Daten in Oktetts uebertragen werden! *
\*-------------------------------------------------------------------------------------*/
void hdlc_rx(void *handle,
             unsigned char *rxdata,
             unsigned int sample_size,
             unsigned int length);

/*-------------------------------------------------------------------------------------*\
 * Weise auf einen Transferstop auf dem D-Kanal hin bzw. berichte dessen Ende          *
 * Parameter: handle - Instanzhandle                                                   *
 *                                                                                     *
 *            Stop - TRUE gibt an, dass derzeit keine Daten uebertragen werden koennen *
 *                   FALSE erlaubt das Fortsetzen der Uebertragung                     *
\*-------------------------------------------------------------------------------------*/
void HDLC_Tx_DChannel_StopGo(void *handle, unsigned int Stop);
#endif
