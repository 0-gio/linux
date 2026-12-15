/*--------------------------------------------------------------------------------*\
 *  Codec-Schnittstelle zur Integration in den PCM-Router
 * Prinzip:                                 
 *                                                              Sink-InSlotParam   +---------------+ 
 *              +---------------+     Src      +-------------------------+  --->   | encodetosink  | -> Senke 1
 *              | decodefromsrc | OutSlotParam | wenn OutSlotParam nicht |         +---------------+  mit Sink-OutSlotParam
 *   Quelle --> | (Decoder      |     -->      | CODEC_DATEN: PLC, Adder |         +---------------+ 
 *     mit      | der Quelle)   |              | DTMF-Scan, LMR,...      |  ---->  | encodetosink  | -> Senke 2 
 *      Src     +---------------+              +-------------------------+         +---------------+ mit Sink-OutSlotParam
 *  InSlotParam                                                                    Encoder der Senken                                                             
 *                                                                                  ...
 *  Der PCM-Router folgt der Logik Senke <- Quelle(n)
 *  Für eine Vollduplexverbindung werden also 2 getrennte Verschaltungen durchgefuehrt.
 *  Da ein Kanal bestehend aus Quelle und Senke immer die gleiche Codec verwenden wird,
 *  koennen decodefromsrc und encodetosink gleichzeitig gesetzt werden.
 *  Ein Sonderfall stellt z.B. Fax, dar. 
 *  Es werden Daten von der Quelle(Kanal VOIP/Festenetz)  und Handshake zur Senke(gleiche Kanal) 
 *  benoetigt. Der "Kanal" Blockebene bekommt gleich SFF-Daten. Die Daten des Kanals Blockebene wiederum werden ignoriert. 
 *  Faxbeispiel: Source (VOIP/Festnetz) T30 -> decodefromsrc -> SFF (T38) -> BCHAN
 *               Senke  (VOIP/Festnetz) T30 <-  encodetosink               <- BCHAN (Daten ignorieren)  
 *                                         (Handshake nach VOIP)    
\*--------------------------------------------------------------------------------*/
#ifndef _linux_capi_codec_h__
#define _linux_capi_codec_h__

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum _capicodec_id {
    capicodec_off           = 0x0,
    capicodec_T30_to_sff    = 0x1,  /*--- Festnetz oder VOIP ---*/
    capicodec_flexible      = 0x2,  /*--- welcher Codec wirklich verwendet wird, steht innerhalb des Codecpaketes ---*/
    capicodec_sff_to_T30    = 0x3,
    capicodec_max           = 0x4,
    capicodec_signalize_off = 0x5  /*--- es wird Abbauwunsch signalisiert und gewartet, bis Codec DisconnectInd schickt ---*/          
};
/*--- SlotParam Achtung! defines muessen mit denen in pcmrouter uebereinstimmen! ---*/
#define CAPICODEC_LIN         0x0  
#define CAPICODEC_PCM         0x1  
#define CAPICODEC_LIN16       0x2
#define CAPICODEC_PCM16       0x3
/*--- Sonderformate, da abhaengig von PCM-Bus-Anbindung ---*/
#define CAPICODEC_G722        0x4  /*--- G722: Format: G[0] G[1] G[0] G[1] G[2] G[3] G[2] G[3] ... (jedes 16 Bit Wort doppelt) ---*/
#define CAPICODEC_I722        0x5  /*--- G722 ueber ISDN: pcm_to_lin(G[x]) (jedes Byte in Linearwert) ---*/
#define CAPICODEC_CODEC       0x10  
#define CAPICODEC_NO_EC       0x20 /*--- verodert: keinen EC verwenden ---*/
#define CAPICODEC_MASK       0x1F

#define CAPICODEC_STOPDATA    0x10000  /*--- Returnwert bei capicodec_decodefromsrc: keine Daten mehr liefern ---*/
/*--------------------------------------------------------------------------------*\
    codec-specific parameter (cstruct)
    T30/T30Ext: 
    len
    short     T30_Ext;
    short     T30_ResOption;
    short     T30_Format;
    cstruct   T30_StationID[]
    cstruct   T30_HeadLine[]
    
    falls capicodec_T30_to_sff/ capicodec_sff_to_T30:
    capicodec_get_codec liefert Pointer auf cstruct (Pointer muss bis zum close gueltig sein!): 
    len
    short	T30Ext_Rate;	// Seite 121
    short T30Ext_Options;
    short T30Ext_Format;
    short T30Ext_Pages;
    cstruct  T30Ext_ReceiveID;
\*--------------------------------------------------------------------------------*/

struct _capicodec_openparam {
    /*--------------------------------------------------------------------------------*\
        falls FromSrc_MaxOutDataSize nicht CAPICODEC_CODEC: so entspricht die Size 
        der Laenge die wirklich zurueckgegeben werden sollte. Kleinere Laengen sind
        nur erlaubt, wenn der im Router integrierte PLC genutzt werden soll.
    \*--------------------------------------------------------------------------------*/
    unsigned short FromSrc_MaxInDataSize;
    unsigned short FromSrc_MaxOutDataSize;
    unsigned int   FromSrc_InSlotParam;
    unsigned int   FromSrc_OutSlotParam;

    /*--------------------------------------------------------------------------------*\
        falls ToSink_OutSlotParam nicht CAPICODEC_CODEC, so entspricht die Size 
        der Laenge die wirklich zurueckgegeben werden muss!
    \*--------------------------------------------------------------------------------*/
    unsigned short ToSink_MaxInDataSize;
    unsigned short ToSink_MaxOutDataSize;
    unsigned int   ToSink_InSlotParam;
    unsigned int   ToSink_OutSlotParam;
    /*--------------------------------------------------------------------------------*\
     * codec-abhaengige Parameter als ctruct
    \*--------------------------------------------------------------------------------*/
    void *codec_specificparam;
};

/*--------------------------------------------------------------------------------*\
 * hier relevante Daten zum Codec
\*--------------------------------------------------------------------------------*/
struct _capicodec_statistic {
    unsigned int PLC;
};

struct _capicodec_ctrlstruct {
    enum _capicodec_id codec_id;
    /*--------------------------------------------------------------------------------*\
     * Returnwert handle, falls erfolgreich
    \*--------------------------------------------------------------------------------*/
    void *(*capicodec_open)(struct _capicodec_openparam *param);
    /*--------------------------------------------------------------------------------*\
     * param: 0 kompletter Abbau
     *        1 Signalisierung, dass EOF (z.B. bei Fax)  - der wirkliche Abbau muss
     *          dann aktiv mit Returnwert von capicodec_decodefromsrc erfolgen!
     * ret: evtl. Fehlerwert
    \*--------------------------------------------------------------------------------*/
    int (*capicodec_close)(void *handle, unsigned int param);
    /*--------------------------------------------------------------------------------*\
     * Als Decoder eingesetzt also Codec -> Linearformat
     * (bei Fax incoming: Handshaking zur Faxquelle)
     * Codec durchlaufen mit Quelldaten mit FromSrc_InSlotParam und Daten entsprechend FromSrc_OutSlotParam zurueck
     * wird periodisch getriggert (z.Z. alle 8 msec)
     * (*inoutbuf):  NULL keine Daten (in und/oder out)
     * Inbuffer darf NICHT manipuliert werden!
     * (*outparam): abweichendes FromSrc_OutSlotParam ( z.B. G722 nicht decoden)
     *              falls dies nicht erwuenscht muss *outparam auf den Standard FromSrc_OutSlotParam zurueckgesetzt werden!
     *              desweiteren kann damit FromSrc_OutSlotParam manipuliert werden (z.B. Clearchat werdennnel schaltet EC aus)
     * Returnwert: 0 ok sonst Fehlerwert, der zum Abbau fuehrt
    \*--------------------------------------------------------------------------------*/
    unsigned int (*capicodec_decodefromsrc)(void *handle, unsigned char **inoutbuf, unsigned int *inoutlen, unsigned int *outparam);
    /*--------------------------------------------------------------------------------*\
     * Als Encoder eingesetzt also Linearformat -> Codec
     * (bei Fax incomming: SFF-Daten fuer den Stack)
     * wird periodisch getriggert (z.Z. alle 8 msec)
     * der inoutbuf kann entsprechend manipuliert werden, ohne Manipulation wird der Inhalt transparent
     * weitergereicht. Dies muss allerdings mit dem OutSlotParam-Fomat uebereinstimmen!
     * inparam: von ToSink_InSlotParam abweichender Param (z.B. G722) 
     *          falls das Format nicht moeglich inparam zurueckgesetzt auf ToSink_InSlotParam
     *          - dann erfolgt ein nochmaliger Aufruf mit dem ToSink_InSlotParam
     * ret: Laenge der Daten
    \*--------------------------------------------------------------------------------*/
    unsigned int (*capicodec_encodetosink)(void *handle, unsigned char *inoutbuf, unsigned int inlen, unsigned int *inparam);
    /*--------------------------------------------------------------------------------*\
     * liefert Maske bzgl. der intern zu Verfuegung stehenden Codecs
     * NULL: wenn dies Funktionalitaet nicht benoetigt (capicodec_T30_to_sff)
    \*--------------------------------------------------------------------------------*/
    unsigned int (*capicodec_supported_codecs)(void);
    /*--------------------------------------------------------------------------------*\
     * capicodec_flexible:
     * liefert im Lowword:Decoder-Enum,  Highword: Encoder-Enum
     * SpezialFlag: 0x8000 (Low/Highword) Bitorder nach RFC3551 bei G726
     * capicodec_T30_to_sff/capicodec_sff_to_T30: 
     * Pointer auf faxspezifische Daten
    \*--------------------------------------------------------------------------------*/
    unsigned int (*capicodec_get_codec)(void *handle);
    /*--------------------------------------------------------------------------------*\
     * Wird im Routerkontext NACH Abhandlung aller Quellen/Senken aufgerufen
     * Ermoeglicht rechenintensive Operationen (statt in Threads) hierhin auszulagern
     * wird periodisch getriggert (z.Z. alle 8 msec)
     * param: reserved
    \*--------------------------------------------------------------------------------*/
    void (*capicodec_postprocess)(enum _capicodec_id codec_id, unsigned int param);
    /*--------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------*/
    void (*capicodec_statistic)(void *handle, struct _capicodec_statistic *pstat);
};
/*--------------------------------------------------------------------------------*\
 * Schnittstelle zum PCM-Router zum Anmelden
\*--------------------------------------------------------------------------------*/
unsigned int PCMRoute_RegisterCODEC(struct _capicodec_ctrlstruct *capicodec_ctrlstruct);

/*--------------------------------------------------------------------------------*\
 * Schnittstelle zum PCM-Router zum Abmelden
\*--------------------------------------------------------------------------------*/
void PCMRoute_ReleaseCODEC(enum _capicodec_id codec_id);

#endif/*--- #ifndef _linux_capi_codec_h__ ---*/
