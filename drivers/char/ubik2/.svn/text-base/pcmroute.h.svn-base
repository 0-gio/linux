/*--------------------------------------------------------------------------------*\
 * author: mbahr@avm.de
 * Mit Trigger: Daten stehen fuer ALLE (offenen) Kanäle zur Verfuegung
 * Daten werden mit diesem Trigger fuer alle bereitwilligen Senken zur Verfuegung gestellt (Listenstruktur)
 * Quelle wird ueber Callback angesprochen: rxget_slotdata(), Quelle darf Daten mit rxfree_slotdata() freigeben
 * Senke wird ueber Callback angesprochen: txalloc_slotdata() - anschliessend txput_slotdata()
 * Ob hinter der Callback lokaler Memory oder Shared-Memory steht, haengt von der jeweiligen Integration
 * des Modells ab (DSP-VOICE) und Slotart (Blockebene/ McSP-Schnittstelle)
 * Router ist "Master of all" - Callbacks gehen immer nur von hier aus !!
 *
 * Quelle(n)   Parameter je QuellSlot                           Parameter ZielSlot                       Senke(n)
 *             rx_getslotdata()                                 txalloc_slotdata(), tx_put_slotdata()   
 *  +---+ rxCodecParam                                                                     txCodecParam +---+  
 *  |   |     +------------------+              Slotlist-Zuordnung              +------------------+    |   |
 *  +---+     | Slot 0:          |  TRANSP, LIN  +----+     +------------+      | Slot 0:          |    +---+
 *  |   |  -> | Source-Operation | ------>       |    | --> | ADDER      |      | Senken-Operation | -> |   |
 *  +---+     |      Kette       |  PCM, G722    |    |     |            |      |    Kette         |    +---+
 *  |   |     +------------------+  ...          |    |     +------------+      +------------------+    |   |
 *  +---+     | Slot 1:          | ------>       |    |     | DTMF-Gen   |      | Slot 1           | -> +---+
 *  |   | ->  +------------------+               |    | --> +------------+  ->  +------------------+    |   | 
 *  +---+     | Slot 2:          | ------>       |    |     |  (transp)  |      | Slot 2           | -> +---+
 *  |   |     +------------------+               |    |     +------------+      +------------------+    |   |
 *  +---+     | Slot ...         | ------>       |    |     |CODEC-Enc   |      |                  |    +---+
 *  .   .     .                  .               .    .     .            .      .                  .    .   .         
 * 
 * Aufbau Source-Operation-Kette:
 * es werden natuerlich nur die Quellen vorbereitet, fuer die Senken, bzw. Filter/Scanner angeschaltet sind
 * Fuer alle Untermodule gilt, das diese explizit an/ausgeschaltet werden muessen.
 * Untermodule: 
 * DTMF-Scan+LMR-Scan: erfordert LIN, PCM, LIN16, PCM16-Daten  (d.h. z.B. fuer G722 NICHT verwenden)
 * UserScan:           Installierte Callback (wird nur fuer POTS benoetigt)
 * CODEC-Decoder:      CapiCodecs
 * PLC + EC-Rx:        erfordert LIN, PCM, LIN16, PCM16-Daten  (d.h. z.B. fuer G722 NICHT verwenden)
 *
 *    rxCodecParam:    +----------------------------------------------------------------------------+    
 *                     |  |RxOff == 0   |                                                           |          
 *   LIN, PCM, TRANSP  |  |   ODER      |                                                           |  LIN, PCM, TRANSP 
 *   LIN16, PCM16,     |  |TxOff == 0:  |                                                     TxOff |  LIN16, PCM16, G722
 *   G722, CODEC       |  +------+------+  +------+   +-------+  +-----+  +------+  +------+  /     |  CODEC
 *     --------------> |->| DTMF | LMR  |->| User |-->|CODEC  |->| PLC |->|EC-Rx |->|CED-  |-/  --> | ---> 
 *                     |  | Scan | Scan |  | Scan |   |Decoder|  |     |  |cancel|  | Det. |        |  
 *   rxget_slotdata()  |  +------+------+  +------+   +-------+  +-----+  +------+  +------+        |
 *                     |   DTMF-Scan: nur fuer Slics/POTS!                                          |
 *                     +----------------------------------------------------------------------------+ 
 *
 * Senkenliste abarbeiten:
 * TRANSP-Daten werden gleich an die Senke weitergereicht (keine Konvertierung/keine Adder, variable Laenge)
 * CODEC-Daten (FiltertoSink_InSlotParam) werden nach dem Durchlauf des CODEC-Encoders gleich an die Senke durchgereicht
 * DTMF-generierte (DTMF-Gen) Daten werden gleich zur Senke durchgereicht (RxOff wirkungslos!)
 * alle anderen: Adder oder gleich Senkenoperations-Kette
 *
 * Adder: 
 * Input:  PCM, PCM16, LIN, LIN16, G722, I722 (unter Zuhilfenahme der Samplekonvertierungsmatrix)
 * Output: LIN16 oder LIN (im Prinzip bestimmt durch txCodecParam
 * Das addierte Signal geht an die Senken-Operation-Kette
 *  
 * Aufbau Senken-Operation-Kette:
 * Hier duerfen RxCodecParam und TxCodecParam (FiltertoSink_InSlotParam)nur noch per 
 * Samplekonvertierungen-Matix handlebar sein.
 * CONV: aktuelles Format in Format durch txCodecParam (bzw. bei Codec: FiltertoSink_InSlotParam)
 * RxOff= 1: Silence statt aktuelle Daten (blockiert aber nicht DTMF-Generator!)
 *
 * Fuer alle Untermodule gilt, das diese explizit an/ausgeschaltet werden muessen.
 * Untermodule: 
 *
 * EC-Tx:              korrespondierend zu EC-Rx
 * CODEC-Decoder:      CapiCodecs (korrespondierend zum CODEC-Encoder)
 *                     +---------------------------------------------------+
 *   LIN, PCM,         |                                                   | LIN, PCM, LIN16, PCM16,
 *   LIN16, PCM16,     | RxOff +------+  +------+  +--------+  +---------+ | CODEC, G722, I722
 *   G722, I722        |  /    | DTMF |  |SAMPLE|  | EC-Tx  |  | CODEC   | |
 *     --------------> |-/  -->| SINK |->| CONV |->| (fill) |->|(Encoder)| |---->
 * txalloc_slotdata()  |       | SCAN |  |MATRIX|  |        |  |         | |    tx_put_slotdata()
 *                     |       +------+  +------+  +--------+  +---------+ |
 *                     |                                                   |         
 *                     +---------------------------------------------------+
 *
 * Samplekonvertierungsmatrix: 
 *                            +-------------+  
 *        rxCodecParam ->     | SAMPLE_CONV |  -> txCodecParam
 *     LIN, LIN16,            |   MATRIX    |     LIN, LIN16,      
 *     PCM, PCM16, G722, I722 +-------------+     PCM, PCM16, G722, I722
 * Bedeutung RxOff, TxOff: 
 * TxOff: Diese Quelle sendet Ruhe an all seine Senke(n)
 * RxOff: Diese Senke bekommt Ruhe (Scanfilter LMR, DTMF, Userfilter u.U. noch aktiv siehe u.)
 * Wenn RxOff UND TxOff an, dann wird in der Source-Operation-Kette gleich Ruhe eingespeist (Scanfilter aus)
 * Unbeeinfluszt von RxOff und TxOff sind generierte DTMF's
 * Optional ist hier ein Equalizer zuschaltbar
 * DTMF-SINK-SCAN: frueher DTMF-Scanner aus der Ebene1 - nun im PCM-Router notwendig, da Ebene-1-Scanner fuer Capi-Codecs unwirksam 
 * Quellen koennen sein: CLIP-Generator, MOH, Dialtones, POTS, Slics, NT/TE/B/D, DECT, SIP (BCHAN's)
 * Senken koennen sein:  POTS, Slics, NT/TE/B/D, DECT, SIP (BCHAN's) 
 *
 *  HDLC-Decoder/Encoder extra nicht in diesem Block, da diese auf einer Seite jeweils keinen kontinuierlichen Datenstrom liefern
 *  (-> weiter in der herkoemmlichen Blockebene)
 * 
 * Die Quellen/Senken werden einmalig registriert, d.h per Tabelle bereitgestellt.
 * Mittels SetTimeSlot(Slot Rx1, Tx1, Rx2) wird ein Listeneintrag zur Verschaltung angelegt/geloescht,
 * 
\*--------------------------------------------------------------------------------*/

#if !defined(__pcm_route_h__)
#define __pcm_route_h__

#if defined(__KERNEL__)
/*--- Hier die benoetigten Module anknipsen ---*/
#if !defined(CONFIG_FBOX_UBIK2) || (CONFIG_FBOX_UBIK2 != 5)
/*--- nicht notwendig bei PROFI-VOIP ---*/
#define PCMROUTE_SUPPORT_EC             5                      /*--- Anzahl der Instanzen ---*/
#define PCMROUTE_SUPPORT_LMR            4                      /*--- Anzahl der Instanzen ---*/
#define PCMROUTE_SUPPORT_DTMFSCAN       (3 + 2 + 2 + 5  + 5)   /*--- Anzahl der Instanzen SLIC's/POTS + NT + TE + VOIP + VOIP_ ---*/
#endif/*--- #if !defined(CONFIG_FBOX_UBIK2) || (CONFIG_FBOX_UBIK2 != 5) ---*/
#if defined(CONFIG_FBOX_UBIK2) && (CONFIG_FBOX_UBIK2 == 5)
#define PCMROUTE_SUPPORT_DTMFSCAN       24                     /*--- alle Channel !!! ---*/
#endif/*--- #if defined(CONFIG_FBOX_UBIK2) && (CONFIG_FBOX_UBIK2 == 5) ---*/
#define PCMROUTE_SUPPORT_DTMFGEN
#define PCMROUTE_SUPPORT_PLC            10       /*--- Anzahl der Instanzen ---*/

#if defined(CONFIG_MIPS_UR8)
#define PCMROUTE_SUPPORT_DECTFILTER      3       /*--- Filter fuer DECT: Anzahl der Instanzen ---*/
#endif /*--- #if defined(CONFIG_MIPS_UR8) ---*/

#define PCMROUTE_SUPPORT_CODECS         8        /*--- Anzahl der Instanzen ---*/
#define PCMROUTE_SUPPORT_G722_64        10       /*--- Anzahl der Instanzen ---*/
#define PCMROUTE_SUPPORT_16KHZ
#define PCMROUTE_SUPPORT_EQUALIZE       5        /*--- Anzahl der Instanzen ---*/
#endif/*--- #if defined(__KERNEL__) ---*/
#define PCMROUTE_FILTER_G722_MAX_NULL_BYTES       2        /*--- Anzahl der '0' Bytes die kontinuierlich in den decoder gesteckt werden, 8kHz- Ton vermeiden ---*/

#ifndef _TYPEDEF_UINT32_
#define _TYPEDEF_UINT32_
typedef unsigned int uint32;
typedef signed int sint32;
#endif /*--- #ifndef _TYPEDEF_UINT32_ ---*/

#if defined(__DSP__)
/*--- C6000: long: 40 Bit! ---*/
typedef signed long slong;
#else/*--- #if defined(__DSP__) ---*/
typedef signed long long slong;
#endif/*--- #else ---*//*--- #if defined(__DSP__) ---*/

#if defined(PCMROUTE_SUPPORT_CODECS)
#include <linux/capi_codec.h>                   /*--- benoetigt Codectreiber! ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

#if !defined(PCMROUTE_SUPPORT_16KHZ) && defined(PCMROUTE_SUPPORT_G722_64)
#error G722 only in combination with 16 KHz possible
#endif /*--- #if !defined(PCMROUTE_SUPPORT_16KHZ) && defined(PCMROUTE_SUPPORT_G722_64) ---*/

#define MAX_ROUTING_BUFFERSIZE          256 /*---- Routingbuffersize bei 16 KHz linear ---*/
#define LIN_TRANSFER_SIZE               (MAX_ROUTING_BUFFERSIZE / 2)
#define PCM_TRANSFER_SIZE               (MAX_ROUTING_BUFFERSIZE / 4)

#if defined(PCMROUTE_SUPPORT_16KHZ)
#define LIN16KHZ_TRANSFER_SIZE          (MAX_ROUTING_BUFFERSIZE / 1)
#define PCM16KHZ_TRANSFER_SIZE          (MAX_ROUTING_BUFFERSIZE / 2)
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
enum _slotparameter {
    SLOT_LIN              = 0x0,
    SLOT_PCM              = 0x1,
#if defined(PCMROUTE_SUPPORT_16KHZ)
    SLOT_LIN16            = 0x2,
    SLOT_PCM16            = 0x3,
#if defined(PCMROUTE_SUPPORT_G722_64)
    SLOT_G722             = 0x4,          /*--- G722 Spezialformat: jedes 16 Bit-Wort doppelt ---*/
    SLOT_I722             = 0x5,          /*--- G722 ueber ISDN: transparent   ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_G722_64) ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_16KHZ) ---*/
    SLOT_TRANSP           = 0x9,       /*--- Daten 1:1 durchreichen (z.B. fuer DKanal) (Laenge beachten!) ---*/
#if defined(PCMROUTE_SUPPORT_CODECS)
    SLOT_CODEC            = 0x10,       /*--- Daten sollen Codec durchlaufen/ kommen aus Codec und sollen nicht weiter bearbeitet werden ---*/
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/
    SLOT_NO_EC            = 0x20,      /*--- verodert: keinen EC verwenden ---*/
    /*--- fixe Werte: koennen nicht veraendert werden ---*/
    SLOT_QUANT            = 0x40,      /*--- verodert: Linear-Daten, aber bereits Quantisiert (also eigentlich aus PCM-Quelle (fuer EC)) ---*/
    SLOT_MULTISRC         = 0x80,      /*--- verodert: bei Tongeneratoren etc. RefChan ist dann der der Senke! ---*/
    SLOT_POTS             = 0x100,     /*--- verodert: POTS-Channel (anderes Verhalten beim EC) ---*/
    SLOT_G722_AVAIL       = 0x200,     /*--- verodert: G722 faehig ---*/      
    SLOT_FPGA             = 0x400,     /*--- verodert: Hardwarechannel ---*/      
    SLOT_DECTFILTER_AVAIL = 0x800,     /*--- verodert: Filter fuer DECT-Slots ---*/
    /*--- nur intern im Router verwendet: ---*/
    SLOT_FAXPLC           = 0x1000,   /*--- verodert: PLC wird auf speziellen Fax-Modus gestellt ---*/      
    /*--- von "aussen" aenderbar: ---*/
    SLOT_CED_NO_ANSam     = 0x2000    /*--- verodert: Fax: CED soll durch CED ohne Phasensprung ersetzt werden, da AVM-T.38 nicht V.8 faehig ---*/      
};
#define SLOT_PARAM_CODEC_MASK  (~(SLOT_QUANT | SLOT_MULTISRC | SLOT_NO_EC | SLOT_POTS | SLOT_G722_AVAIL | SLOT_FPGA | SLOT_FAXPLC | SLOT_DECTFILTER_AVAIL | SLOT_CED_NO_ANSam))
#define SLOT_PARAM_FEAT_MASK   (SLOT_NO_EC | SLOT_CED_NO_ANSam | SLOT_QUANT)

#define PCMROUTE_NO_HANDLE  (unsigned char)(0xFF)
#define PCMROUTE_OFF        (unsigned char)(0xFE)

/*--------------------------------------------------------------------------------*\
 * diese Struktur wir beim PCMRoute_Init() uebergeben (Konstant!)
\*--------------------------------------------------------------------------------*/
struct _slotentry {
    const char *Name;
    uint32 RefChan;                    /*--- RefHandle ---*/   
    enum _slotparameter rxCodecParam;  /*--- Quellparameter ---*/
    enum _slotparameter txCodecParam;  /*--- Senke-Parameter ---*/
    void (*rxfree_slotdata)(unsigned char slot_idx, uint32 RefChan);   /*--- Callback zum Freigeben der Daten  ---*/
    unsigned short (*rxget_slotdata)(unsigned char slot_idx, uint32 RefChan, unsigned char **buf); /*--- Callback zum Abholen Daten waehrend des ganzen Tasklet-Aufrufs sind/muessen die Daten gueltig sein! ---*/
    unsigned char *(*txalloc_slotdata)(unsigned char slot_idx, uint32 RefChan); /*--- Buffer aus Senke holen: NULL Senke gibt es nicht (z.B. bei Generatoren) ---*/
    void (*txput_slotdata)(unsigned char slot_idx, uint32 RefChan, unsigned short len); /* Buffer in Senke gueltig (alles ws=1 - also ohne Param ! ---*/
    void (*user_slotparam)(unsigned char slot_idx, uint32 RefChan, unsigned char *userdata); /*--- Callback: setze userparams ---*/
    /*--- Callback fuer Userfilter: speziell in erster Linie fuer tuut_filter von POTS ---*/
    void (*userfilter)(unsigned char slot_idx, uint32 RefChan, uint32 RxCodecParam, unsigned char *buf, unsigned short len);
};
/*--------------------------------------------------------------------------------*\
  falls Hardwarekanal: 
  hwcross_possible: falls die 2 Slots exklusiv miteinander verschaltet, so ist Hw-Cross moeglich
  hwrcv_on:  muss von seiner Hardwarequelle Daten empfangen koennen
  hwsend_on: muss zu seiner Hardwaresenke Daten senden koennen
\*--------------------------------------------------------------------------------*/
struct _user_settimeslotparam {
    unsigned char sink_idx;
    unsigned char source1_idx;
    unsigned char source2_idx;
    unsigned char hwcross_possible:1;
    unsigned char hwrcv_on:1;
    unsigned char hwsend_on:1;
    unsigned char reserved:5;
    enum _slotparameter sink_idx_txcodecparam;
    enum _slotparameter source1_idx_rxcodecparam;
    enum _slotparameter source2_idx_rxcodecparam;
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmroute_eq {
    unsigned short lowfreq;
    unsigned short highfreq;
    char lowgain, midgain, highgain; /*--- in -20 ... 20 dB ---*/
};
/*--------------------------------------------------------------------------------*\
 * user_settimeslot: wird getriggert wenn sich Timeslots aendern -> sinnvoll fuer 
 * hwcross_possible: falls die 2 Slots exklusiv miteinander verschaltet, so ist Hw-Cross moeglich
\*--------------------------------------------------------------------------------*/
void PCMRoute_Init(struct _slotentry *SlotTab, unsigned char SlotEntries, 
                    void (*user_settimeslot)(struct _user_settimeslotparam *usersettimeslotparam),
                    void (*DTMF_Ind)(unsigned char slot_idx, unsigned char dtmf));
void PCMRoute_Exit(void);

/*--------------------------------------------------------------------------------*\
 * Hauptroutine fuer Handling des PCM-Routers
\*--------------------------------------------------------------------------------*/
void PCMRoute(void);

/*--------------------------------------------------------------------------------*\
 * debug: 1 Liste jeden Change im Router
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetDebug(unsigned int debug);

/*--------------------------------------------------------------------------------*\
 * liefert Maske fuer verwendete FPGA-Hw-Channel (FPGA_SLOT)
 * Definition: RefChan wird als Bit verodert, muss also eindeutig sein
\*--------------------------------------------------------------------------------*/
unsigned long PCMRoute_GetFPGAHwMask(void);

/*--------------------------------------------------------------------------------*\
 * Return: -1 wenn Fehler
 * Empfiehlt sich nur wenn RefChan Fix ist (Nebenlaeufigkeiten)
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_GetRefChan(unsigned char slot_idx);

/*--------------------------------------------------------------------------------*\
 * Charakteristik wie: Laenge, PCM, 16 KHz aus dem uebergebenen CodecParam ermitteln
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_GetCodecParamProfile(enum _slotparameter CodecParam,  unsigned char *pcm, unsigned char *b16khz);

/*--------------------------------------------------------------------------------*\
 *  sinkslot: Senke nach hierhin sollen die Daten gehen
 *  Rx:  Quelle 1
 *  Rx2: Quelle 2 (Konferenz)
 *
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetTimeSlot(unsigned char sinkslot, unsigned char Rx, unsigned char Rx2);

/*--------------------------------------------------------------------------------*\
 * sinkslot: Senke 
 * Es wird geschaut, ob der Timeslot <sinkslot> EINMALIG als Quelle vermerkt
 * Dann wird dessen Senke als Quelle fuer diesem Timeslot verwendet
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RestoreDuplexTimeSlot(unsigned char sinkslot);

/*--------------------------------------------------------------------------------*\
 * sinkslot: Senke 
 * Es wird zusaetzlich geschaut, ob Rx1/Rx2 als Senke fuer sinkslot dient, diese
 * werden dann auch komplett getrennt
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_DisconnectDuplexTimeSlot(unsigned char sinkslot);

/*--------------------------------------------------------------------------------*\
 * Ermittelt, mit welchen Quellen Senke verbunden
 * Schaut dabei auch die noch zu bearbeitende Queue durch
 * Funktion kontextfest
 * falls Quelle MULTI_SLOT: MULTI_SLOT wird nur geliefert, wenn SaveSourceIdx = PCMROUTE_NO_HANDLE
 * sonst wird die "echte" Quelle zurueckgeliefert
 * ret: 0 ok (gefunden) sonst nicht gefunden
\*--------------------------------------------------------------------------------*/
unsigned PCMRoute_GetTimeSlot(unsigned char slot, unsigned char *Rx, unsigned char *Rx2);

/*--------------------------------------------------------------------------------*\
 *  Tausche ALLE OldRx durch NewRx
 *  NewRx:  neue Quelle oder PCMROUTE_OFF
 *  OldRx: alte Quelle aus SaveSlot (first match) oder RxSlot !
 *  Nebeneffekt: MULTI_SLOTS koennen ueber diesen Mechanismus auch ausgetragen werden
 * (OldRx "echter" Slot, aktuell: MULTI_SLOT - ersetzt MULTI_SLOT mit NewRx, da OldRx im SavedSlot) 
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_ReplaceRxTimeSlot(unsigned char NewRx, unsigned char OldRx);

/*--------------------------------------------------------------------------------*\
 * Falls die Quellen dieses Slots durch einen MultiSrcSlot "verdraengt" wurde, wird dieser 
 * hiermit wieder restauriert
 * Es wird NUR Quelle1 restauriert !
 * Das setzen der Slots erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RestoreRxTimeSlot(unsigned char slot);

/*--------------------------------------------------------------------------------*\
 * Triggert userset-Funktion fuer slot (auch ohne Aenderung)
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RefreshTimeslot(unsigned char slot);

/*--------------------------------------------------------------------------------*\
 * Testet ob dieser Slot in einer Konferenz involviert
 * Schaut dabei auch die noch zu bearbeitende Queue durch
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
unsigned PCMRoute_IsConference(unsigned char slot, unsigned char *Rx, unsigned char *Rx2);

/*--------------------------------------------------------------------------------*\
 * Aendere Routingdaten: Codec
 * Das Setzen der Codec erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetSlotCodecParam(unsigned char slot, enum _slotparameter TxCodec, enum _slotparameter RxCodec);

/*--------------------------------------------------------------------------------*\
 * Aendere Feature des Slots: 
 * Param: veroderbar:
 *        SLOT_CED_NO_ANSam/ 0      
 *        SLOT_NO_EC/0
 * ParamMask: (veroderbar - welches Feature soll geaendert werden:       
 *        SLOT_CED_NO_ANSam / 0      
 *        SLOT_NO_EC / 0
 * Das setzen der Codec erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetSlotFeatureParam(unsigned char slot, enum _slotparameter rxtxCodecParam, enum _slotparameter rxtxCodecParamMask);

/*--------------------------------------------------------------------------------*\
 * setze slotspezifische Userdaten (UserCallback)
 * Wird z.B. benoetigt um DSP-Linkebene die Konfigurationen Rx/Tx/EC/16KHz 
 * zu vermitteln
 *
 * Das Setzen der Userparam erfolgt erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetSlotUserParam(unsigned char slot, unsigned char *Userdata, unsigned int UserLen);

/*--------------------------------------------------------------------------------*\
 * Alle Daten zu diesem Slot werden blockiert, d.h es geht auch kein DTMF-Scan etc.
 * Das setzen von RxOff erst in PCMRoute()
 * Achtung! bei Aenderung der Verschaltung wird dieses Flag NICHT resetet
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_RxOff(unsigned char slot, unsigned int RxOff);

/*--------------------------------------------------------------------------------*\
 * Alle Slots die von diesem Slot empfangen bekommen nur Ruhedaten
 * Das setzen von TxOff erst in PCMRoute()
 * Achtung! bei Aenderung der Verschaltung wird dieses Flag IMMER resetet
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_TxOff(unsigned char slot, unsigned int TxOff);

/*--------------------------------------------------------------------------------*\
 * Abfrage der Einstellungen des Routers
\*--------------------------------------------------------------------------------*/
void PCMRoute_ListRouting(void);

/*--------------------------------------------------------------------------------*\
 * Ermittelt, wieviele Senken mit folgender Quelle verbunden sind (SrcSlot[num])
 * num: 0 oder 1
 * Funktion kontextfest
 * ret: 0 ok (gefunden) sonst nicht gefunden
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_NumConnectedwithSrc(unsigned char src_idx, unsigned char num);
#if defined(PCMROUTE_SUPPORT_DTMFGEN)
/*--------------------------------------------------------------------------------*\
 * DTMFTone: ASCII: '0'-'9', '*', '#', 'A', 'B' 'C' 'D' (maximal 100 msec)
 * *                'T' (maximal 75 msec) 
 * Sondertoene:     'P': (pieps) 425 Hz 'Q':(quietsch) 450 Hz 'S': 425 Hz + 450 Hz  (maximal 200 msec)
 * 0: Ende
 * gain: Daempfung/Verstaerkung (0: normal)
 * Nach versendeten DTMF steht automatisch die "vorhergehende" Quelle wieder zur
 * Verfuegung 
\*--------------------------------------------------------------------------------*/
void PCMRoute_DTMFGen(unsigned char sinkslot, char DTMFTone, char gain);

#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFGEN) ---*/
/*--------------------------------------------------------------------------------*\
 * wandelt ASCII-DTMF in Wert 0 - x (DTMF-Tabellen-Index)
\*--------------------------------------------------------------------------------*/
unsigned char PCMRoute_dtmf_getid(char DTMFTone);

#if defined(PCMROUTE_SUPPORT_DTMFSCAN)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot auf DTMF-Listen an/aus + hearusfiltern der DTMF's
 * Momentan nur fuer Lineardaten!
 * Das setzen der Codec erst in PCMRoute()
 * flag: 0 fuer SLICS (direkt am Quelleingang)
 * flag: 0x1 Senken-DTMF 
 * verodert mit: 0x2 Delete-Sample
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_DTMFListen(unsigned char slot, unsigned int on, unsigned int flag);
#endif/*--- #if defined(PCMROUTE_SUPPORT_DTMFSCAN) ---*/

#if defined(PCMROUTE_SUPPORT_EC)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot EC an/aus
 * Momentan nur fuer Lineardaten!
 * Das setzen der Codec erst in PCMRoute()
 * on > 1: force retrain
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_EC(unsigned char slot, unsigned int on);
#endif/*--- #if defined(PCMROUTE_SUPPORT_EC) ---*/

#if defined(PCMROUTE_SUPPORT_PLC)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot PLC an/aus
 * on: 2 Faxmode
 * Das setzen der Codec erst in PCMRoute()
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_PLC(unsigned char slot, unsigned int on);
#endif/*--- #if defined(PCMROUTE_SUPPORT_PLC) ---*/

#if defined(PCMROUTE_SUPPORT_CODECS)
/*--------------------------------------------------------------------------------*\
 * Aktueller Slot Codec an/aus
 * Das setzen der Codec erst in PCMRoute()
 * codec_id:  capicodec_off - Codec aus
 * Funktion kontextfest
\*--------------------------------------------------------------------------------*/
void PCMRoute_SetCODEC(unsigned char slot, enum _capicodec_id codec_id, struct _capicodec_openparam *param);

/*--------------------------------------------------------------------------------*\
 * Installiere Callbacks fuer Blockebene
 * codec_availstatus: Router ruft diese Callback immer auf, wenn ein Register/Release
 * von einem Codectreiber erfolgt
 * codec_disconnectind: vorzeitiges Disconnect aus dem Codec erwuenscht
\*--------------------------------------------------------------------------------*/
void PCMRoute_CODECCallbackIndications(
        void (*codec_availstatus)(enum _capicodec_id codec_id, unsigned int on),
        void (*codec_disconnectind)(unsigned char slot, enum _capicodec_id codec_id, unsigned int error, unsigned char *param));

/*--------------------------------------------------------------------------------*\
 * Interne CODECS (i.R. Maske) bzw. interne Parameter der Codec abfragen
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_InternalCODEC(enum _capicodec_id codec_id);
#endif/*--- #if defined(PCMROUTE_SUPPORT_CODECS) ---*/

/*--------------------------------------------------------------------------------*\
 * Schaltet den Equalizer hinzu/ab
 * eq == NULL: ausschalten
\*--------------------------------------------------------------------------------*/
void PCMRoute_Equalizer(unsigned char slot, struct _pcmroute_eq *eq);

/*--------------------------------------------------------------------------------*\
 * nur fuer Testzwecke
\*--------------------------------------------------------------------------------*/
void PCMRoute_DTMFTestScan(unsigned char slot, enum _slotparameter CodecParam, unsigned char *rxbuf, unsigned short *rxlen);

/*--------------------------------------------------------------------------------*\
 * nur fuer Debug-Zwecke!
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_SetContext(unsigned int context);

/*--------------------------------------------------------------------------------*\
 * LMR-Abfrage
\*--------------------------------------------------------------------------------*/
#define LMR_THRESH_OFF       				(-1)
#define LMR_OFF       				        0
#define LMR_MAX_NORMAL_LEVEL				8
#define LMR_MAX_LEVEL       			    LMR_MAX_NORMAL_LEVEL

#if defined(PCMROUTE_SUPPORT_LMR)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void PCMRoute_LMR(unsigned char slot, unsigned int on);
void PCMRoute_LMRReset(unsigned char slot);
/*--------------------------------------------------------------------------------*\
 * DetectLevel: < 0 Abfragen: 0 
\*--------------------------------------------------------------------------------*/
int PCMRoute_LMRSetGetLevel(unsigned char slot, int DetectLevel);
#endif/*--- #if defined(PCMROUTE_SUPPORT_LMR) ---*/

#endif/*--- #if !defined(__pcm_route_h__) ---*/
