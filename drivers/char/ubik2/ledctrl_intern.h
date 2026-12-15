/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __ledctrlintern_h__
#define __ledctrlintern_h__

#define LED_FRAMEBUFFER         (28 * 2)

struct _ledctrl_mmap_if {
    struct file *fp_r;
    struct file *fp_w;
    void *mmapbuf_r;
    void *mmapbuf_w;
    int sync;
    unsigned int *realbuf_r;
    unsigned short *realbuf_w;
    unsigned int Size;      /*--- LED-Frambuffer-Size ---*/
};
/*--------------------------------------------------------------------------------*\
 * ledctrl_common.c
\*--------------------------------------------------------------------------------*/
int ledctrl_mmap_init(struct _ledctrl_mmap_if *pledmmap, int Size);
void ledctrl_mmap_exit(struct _ledctrl_mmap_if *pledmmap);
void ledctrl_rwbufferfordma(struct _ledctrl_mmap_if *pledmmap, unsigned int *ptx, unsigned short *prx, unsigned int fifosize);

void ledctrl_cmdlineparse(char *cmdline, void *pledctrl);

/*--------------------------------------------------------------------------------*\
 * nur fuer Debug-Schnittstelle: in ledctrl.c
\*--------------------------------------------------------------------------------*/
int ledctrl_dbgsetslotfailure(void *_pledctrl, int slotfailure);
int ledctrl_dbgsetdump(void *_pledctrl, int val);
int ledctrl_dbgsetledtouch(void *_pledctrl, int chan, int val);

extern struct _audio_dbg_if *gpledctrlaudio_dbg;
/*--------------------------------------------------------------------------------*\
 * pcmlink_spi.c
\*--------------------------------------------------------------------------------*/
extern int pcmlink_audio_spiinit(void);
extern void pcmlink_audio_spiexit(void);
#endif/*--- #ifndef __ledctrlintern_h__ ---*/
