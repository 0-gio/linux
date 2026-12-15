/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include <linux/file.h>	
#include "audio.h"

int (*ppcmlink_audio_register)(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels);
void (*ppcmlink_audio_unregister)(void);
unsigned int (*ppcmlink_audio_readconfig)(unsigned int addr);
void (*ppcmlink_audio_writeconfig)(unsigned int addr, unsigned int val);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void audio_register_audio_and_reg(
        int (*_ppcmlink_audio_register)(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels),
        void (*_ppcmlink_audio_unregister)(void),
        unsigned int (*_ppcmlink_audio_readconfig)(unsigned int addr),
        void (*_ppcmlink_audio_writeconfig)(unsigned int addr, unsigned int val)
        ) {
        ppcmlink_audio_register     = _ppcmlink_audio_register;
        ppcmlink_audio_unregister   = _ppcmlink_audio_unregister;
        ppcmlink_audio_readconfig   = _ppcmlink_audio_readconfig;
        ppcmlink_audio_writeconfig  = _ppcmlink_audio_writeconfig;
}
/*--------------------------------------------------------------------------------*\
 * Audio anmelden am pcmlink-Treiber
 * pcmlink_audio:  Callbacks
 * smp_fifo_count: liefert die Anzahl der Samples pro Aufruf (pro Channel) zurueck
 * channels: Anzahl Channel (momentan Fix auf 2)
 * ret: 0 ok
\*--------------------------------------------------------------------------------*/
int pcmlink_audio_register(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels){
    if(ppcmlink_audio_register) return ppcmlink_audio_register(pcmlink_audio, smp_fifo_count, channels);
    return -1;
}
EXPORT_SYMBOL(pcmlink_audio_register);
/*--------------------------------------------------------------------------------*\
 * Audio abmelden am pcmlink-Treiber
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_unregister(void){
    if(ppcmlink_audio_unregister) ppcmlink_audio_unregister();
}
EXPORT_SYMBOL(pcmlink_audio_unregister);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_audio_readconfig(unsigned int addr) {
    if(ppcmlink_audio_readconfig) return ppcmlink_audio_readconfig(addr);
    return 0;
}
EXPORT_SYMBOL(pcmlink_audio_readconfig);

/*--------------------------------------------------------------------------------*\
 * Achtung! Asynchron - ein nachfolgendes (sofortiges) Lesen ergibt nicht diesen Wert
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_writeconfig(unsigned int addr, unsigned int val) {
    if(ppcmlink_audio_writeconfig) ppcmlink_audio_writeconfig(addr, val);
}
EXPORT_SYMBOL(pcmlink_audio_writeconfig);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void audio_dbg_init(struct _audio_dbg_if *paudio_dbg, int Size) {
    memset(paudio_dbg, 0, sizeof(struct _audio_dbg_if));
    paudio_dbg->pdbgbuf = kmalloc(Size, GFP_ATOMIC);
    if(paudio_dbg->pdbgbuf) {
        paudio_dbg->dbg_bufsize = Size;
    }
}        
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void audio_dbg_exit(struct _audio_dbg_if *paudio_dbg) {
    if(paudio_dbg->pdbgbuf) {
        kfree(paudio_dbg->pdbgbuf);
    }
    memset(paudio_dbg, 0, sizeof(struct _audio_dbg_if));
}

