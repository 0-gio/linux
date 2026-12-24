/*--------------------------------------------------------------------------------*\
 * Bedient den MC-SP ODER TDM
 * 
\*--------------------------------------------------------------------------------*/
#ifndef __mcbsptdm_link_h__
#define __mcbsptdm_link_h__

#ifndef NULL
#define NULL            ((void *)0)
#endif /*--- #ifndef NULL ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _mcsptdm_definitions {
    void *RefData; 
    unsigned int DMA_ElementNumber;                        /*--- Anzahl der Elemente ---*/   
    unsigned int DMA_ElementSize;                          /*--- 2: 32 Bit, 1: 16 Bit, 0: 8 Bit ---*/  
    unsigned int FrameElementNmb;                          /*--- Word per Frame ---*/  
    void *(*AllocRxDMA)(void *RefData);                    /*--- holt sich einen Buffer für Slots im Rx-DMA ---*/
    int  (*PutRxDMA)(void *RefData, void *RcvdBuffer);     /*--- Rx Buffer steht zur Verfügung ---*/
    void *(*GetTxDMA)(void *RefData);                      /*--- holt sich einen Buffer für Slots im Tx-DMA ---*/
    int  (*FreeTxDMA)(void *RefData, void *FreeBuffer);    /*--- Tx Buffer steht wieder zur Verfügung ---*/
};

/*--------------------------------------------------------------------------------*\
 * Struktur muss vom Aufrufer gefuellt werden
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkinit(struct _mcsptdm_definitions *def);

/*--------------------------------------------------------------------------------*\
 * aktiviert die DMA-Einheiten
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkactivate(unsigned int (*rxtxtcomplete)(void));

/*--------------------------------------------------------------------------------*\
 * deaktiviert die DMA-Einheiten
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkdeactivate(void);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkexit(void);

/*--------------------------------------------------------------------------------*\
 * Neu Aufsetzen des mcsp (falls auslaufend)
 * ret: != 0 neu aufsetzen erforderlich
\*--------------------------------------------------------------------------------*/
int mcsptdm_linkpoll(void);

/*--------------------------------------------------------------------------------*\
 * Umsetzen des TDM-Tx fuer Suspend/Resume-Mechanismus
\*--------------------------------------------------------------------------------*/
void mcsptdm_linksupendresume(unsigned int resume);

/*--------------------------------------------------------------------------------*\
 * sinnvoll nur vor panic etc. 
 * testet ob Hw-Signale noch anliegen
\*--------------------------------------------------------------------------------*/
unsigned int mcsptdm_checkhw(void);


/*--------------------------------------------------------------------------------*\
 * TDM-Irqs disablen
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkentercritical(void);

/*--------------------------------------------------------------------------------*\
 * TDM-Irqs wieder enablen
\*--------------------------------------------------------------------------------*/
void mcsptdm_linkleavecritical(void);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void mcsptdm_debug(const char *prefix);

/*--------------------------------------------------------------------------------*\
 * TDM initialisieren fuer C55
 * mode 1: initialisieren 0: tdm-Einheit in den Reset
\*--------------------------------------------------------------------------------*/
void c55_tdminit(unsigned int mode);

/*--------------------------------------------------------------------------------*\
 * aktueller IrqCount des Rx-Interrupts
\*--------------------------------------------------------------------------------*/
unsigned long mcsptdm_linkrxirqcount(void);
void mcsptdm_linkrxirqcountreset(void);
/*--------------------------------------------------------------------------------*\
 * Anzahl der verwendeten Deskriptoren
\*--------------------------------------------------------------------------------*/
unsigned int mcsptdm_linkdmadescriptorcount(void);


void mcsptdm_linkpreinit(void);
void mcsptdm_linkpostexit(void);
#endif/*--- #ifndef __mcbsptdm_link_h__ ---*/
