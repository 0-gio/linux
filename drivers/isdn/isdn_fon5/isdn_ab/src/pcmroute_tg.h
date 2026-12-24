/*--------------------------------------------------------------------------------*\
 * pcmroute_tg.c
 * (kein Part des PCM-Routers - definierte MULTI-Slots)
\*--------------------------------------------------------------------------------*/
#ifndef __pcmroute_tg_h__
#define __pcmroute_tg_h__
unsigned short PCMRoute_testtone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void PCMRoute_testtone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short dialtone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void dialtone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short alerttone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void alerttone_reset(void);
void alerttone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short fallbackbusytone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void fallbackbusytone_reset(void);
void fallbackbusytone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short busytone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void busytone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short fastbusytone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void fastbusytone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short sitone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void sitone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short posquit_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void posquit_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short negquit_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void negquit_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short tone425_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void tone425_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short tone450_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void tone450_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short tonemixed_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void tonemixed_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short wakeup_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void wakeup_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
void wakeup_reset(void);

/*--- Achtung! PCM-Daten! ---*/
/*--- benoetigt gefuellte MOH-Daten ---*/
unsigned short moh_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void moh_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);
unsigned short specialdialtone_rx_getslotdata(unsigned char slot_idx, unsigned int RefChan, unsigned char **buf);
void specialdialtone_rxfree_slotdata(unsigned char slot_idx, unsigned int RefChan);

#endif/*--- #ifndef __pcmroute_tg_h__ ---*/
