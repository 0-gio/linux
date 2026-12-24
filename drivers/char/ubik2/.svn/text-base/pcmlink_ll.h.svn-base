/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __pcmlink_ll_h__
#define __pcmlink_ll_h__

#include "pcmroute.h"
#if !defined(PCMLINK_NO_VOICE_DSP)
#include "pcmroute_intern.h"
#endif/*--- #if !defined(PCMLINK_NO_VOICE_DSP) ---*/
#include "fpga_memshared.h"


#if defined(__KERNEL__)

#include "linux_pcmlink_ul.h"
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _ll_link {
    int (*llLink_PreInit)(unsigned int flag);    /*--- init beim Starten des Treibers: ret: 0 ok sonst Treiberreturnwert ---*/
    void (*llLink_Init)(void);      /*--- init nach Aufruf von pcmlink_ll_init() (z.B. isdn: anmelden des isdn-Treibers) ---*/
    void (*llLink_Activate)(unsigned int (*ll_rxtxtrigger)(void)); /*--- Hardirq einklinken ---*/
    void (*llLink_Poll)(unsigned context);      /*--- Berarbeitungstasklet/Irq/PollTimer ---*/
    int  (*llLink_UpperLayer)(void *ll_handle);
    void (*llLink_Deactivate)(void);
    void (*llLink_Exit)(void);
    void (*llLink_PostExit)(void);  /*--- exit vor entladen des Treibers ---*/
    int (*llLink_ResumeSuspend)(unsigned int resume); /*--- ret: 1: suspend ---*/
    void (*llLink_ReinitPCMBus)(void);
    void (*llLink_StatusPCMBus)(char *prefix, unsigned int checktdm);
    struct _pcmlink_dsp_mips *(*llLink_SharedMemory)(void);
    unsigned long (*llLink_DSP_HOST_ADDR)(unsigned long addr, unsigned int cacheable);
    unsigned int llLink_maxdelay;   /*--- maxdelay in usec ---*/
};

/*--------------------------------------------------------------------------------*\
 * pcmlink_ll.c
\*--------------------------------------------------------------------------------*/
void *pcmlink_ll_init(struct _ll_link *linkcallbacks);
void pcmlink_ll_activate(void *ll_Handle);
void pcmlink_ll_exit(void *ll_Handle);
void pcmlink_ll_stat(void);
int pcmlink_ll_resumesuspend(unsigned int resume);
void pcmlink_ll_reinit_pcmbus(void);
void pcmlink_ll_status_pcmbus(char *prefix, unsigned int checktdm);
unsigned int pcmlink_ll_rxtxtrigger(void);
void pcmlink_ll_clockchange(void);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *pcmlink_ll_sharedmemory(void *ll_handle);
unsigned long pcmlink_ll_dsp_to_mips_addr(void *ll_handle, unsigned long addr, unsigned int kseg0);

/*--------------------------------------------------------------------------------*\
 * pcmlink_ul.c
\*--------------------------------------------------------------------------------*/
extern int pcmlink_ul_handler(void *ll_handle);

#endif/*--- #if defined(__KERNEL__) ---*/

#include "mcsptdm_os.h"


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _dynhwchan {
    unsigned int   channel_id;
    unsigned short fromdyn_hwchansize;
    unsigned short todyn_hwchansize;
    unsigned char *buf_from_dynhwchan;
    unsigned char buf_to_dynhwchan[MAX_ROUTING_BUFFERSIZE];
    void (*dynhwchan_rxtxcallback)(unsigned int channel_id, unsigned char **p_txrx, unsigned short *slotlen);
};
#endif/*--- #ifndef __pcmlink_ll_h__ ---*/
