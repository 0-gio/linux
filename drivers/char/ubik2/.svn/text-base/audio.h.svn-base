/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __audio_h__
#define __audio_h__

#include <linux/pcmlink_audio.h>

void audio_register_audio_and_reg(
        int (*_ppcmlink_audio_register)(struct _pcmlink_audio *pcmlink_audio, int *smp_fifo_count, int *channels),
        void (*_ppcmlink_audio_unregister)(void),
        unsigned int (*_ppcmlink_audio_readconfig)(unsigned int addr),
        void (*_ppcmlink_audio_writeconfig)(unsigned int addr, unsigned int val)
        );

struct _audio_dbg_if {
    unsigned short freq_r;
    unsigned short startfreq_r;
    unsigned short amp_r;
    unsigned short freq_l;
    unsigned short startfreq_l;
    unsigned short amp_l;
    unsigned int dbg_bufsize;
    short *pdbgbuf;
};

void audio_dbg_init(struct _audio_dbg_if *paudio_dbg, int Size);
void audio_dbg_exit(struct _audio_dbg_if *paudio_dbg);

#endif/*--- #ifndef __audio_h__ ---*/
