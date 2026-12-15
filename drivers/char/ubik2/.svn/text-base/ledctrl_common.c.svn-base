#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include <linux/file.h>	
#include <linux/mm.h> 
#include <linux/highmem.h>
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 32)
#include <asm/mman.h>
#endif
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
#include <linux/delay.h>

#include <linux/pcmlink_audio.h>
#include <linux/avm_debug.h>

#include "pcmroute.h"
#include "pcmroute_intern.h"
#include "mcsptdm_link.h"
#include "audio.h"
#include "ledctrl_intern.h"

/*--- #define DBG_TRC(args...) avm_DebugPrintf(args) ---*/
#define DBG_TRC(args...)

struct _ledctrl_mmap_if *gpledmmap;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int ledctrl_mmap_init(struct _ledctrl_mmap_if *pledmmap, int Size) {
    unsigned int size = 1;
    struct page *P[size];
    memset(pledmmap, 0, sizeof(struct _ledctrl_mmap_if));
    pledmmap->sync = -1;
    /*--- init_file("/var/led_read"); ---*/
    /*--- init_file("/var/led_write"); ---*/
    pledmmap->fp_w = filp_open("/var/led_read", O_RDWR, FMODE_WRITE);  /*--- open write ---*/
    pledmmap->fp_r = filp_open( "/var/led_write", O_RDWR, FMODE_READ);
    pledmmap->Size = Size;

    if(IS_ERR(pledmmap->fp_r) || IS_ERR(pledmmap->fp_w)) {
        DBG_ERR(("[pcmlink]ledctrl_init: error fp: %p %p\n", pledmmap->fp_r, pledmmap->fp_w));
        pledmmap->fp_r = NULL;
        pledmmap->fp_w = NULL;
        return -1;
    }
    pledmmap->mmapbuf_w = (void *)do_mmap(pledmmap->fp_w, 0, Size, PROT_READ|PROT_WRITE, MAP_SHARED, 0);
    pledmmap->mmapbuf_r = (void *)do_mmap(pledmmap->fp_r, 0, Size, PROT_READ|PROT_WRITE, MAP_SHARED, 0);
    if(IS_ERR(pledmmap->mmapbuf_r) || IS_ERR(pledmmap->mmapbuf_w)) {
        DBG_ERR(("[pcmlink]ledctrl_init: error mmapbuf: %p %p\n", pledmmap->mmapbuf_r, pledmmap->mmapbuf_w));
        pledmmap->mmapbuf_r = NULL;
        pledmmap->mmapbuf_w = NULL;
        return -1;
    }
    get_user_pages( current, /*--- struct task_struct *tsk, ---*/
                    current->mm, /*--- struct mm_struct *mm, ---*/
                    (unsigned long)pledmmap->mmapbuf_w, /*--- unsigned long start, ---*/
                    size, /*--- int len, ---*/
                    1, /*--- int write, ---*/
                    0, /*--- int force, ---*/
                    P, /*--- struct page **pages, ---*/
                    NULL /*--- struct vm_area_struct **vmas); ---*/
    );
    pledmmap->realbuf_w = lowmem_page_address(P[0]);
    memset(pledmmap->realbuf_w, 0x0, Size);
    get_user_pages( current, /*--- struct task_struct *tsk, ---*/
                    current->mm, /*--- struct mm_struct *mm, ---*/
                    (unsigned long)pledmmap->mmapbuf_r, /*--- unsigned long start, ---*/
                    size, /*--- int len, ---*/
                    0, /*--- int write, ---*/
                    0, /*--- int force, ---*/
                    P, /*--- struct page **pages, ---*/
                    NULL /*--- struct vm_area_struct **vmas); ---*/
    );
    pledmmap->realbuf_r = lowmem_page_address(P[0]);
    memset(pledmmap->realbuf_r, 0x0, Size);
    /*--- pledmmap->realbuf_r = pledmmap->mmapbuf_r; ---*/
    DBG_TRC(("[pcmlink]ledctrl_mmap_init: %p %p %p %p \n",
                                                  pledmmap->realbuf_r,
                                                  pledmmap->realbuf_w,
                                                  pledmmap->mmapbuf_r,
                                                  pledmmap->mmapbuf_w));
    gpledmmap = pledmmap;
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ledctrl_mmap_exit(struct _ledctrl_mmap_if *pledmmap) {
    if(pledmmap->fp_r) {
        filp_close(pledmmap->fp_r, 0);
    }
    if(pledmmap->fp_w) {
        filp_close(pledmmap->fp_w, 0);
    }
    if(pledmmap->mmapbuf_r)do_munmap(current->mm, (unsigned long)pledmmap->mmapbuf_r, pledmmap->Size);
    if(pledmmap->mmapbuf_w)do_munmap(current->mm, (unsigned long)pledmmap->mmapbuf_w, pledmmap->Size);

    memset(pledmmap, 0, sizeof(struct _ledctrl_mmap_if));
    gpledmmap = NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ledctrl_rwbufferfordma(struct _ledctrl_mmap_if *pledmmap, unsigned int *ptx, unsigned short *prx, unsigned int fifosize) {
    int i;

    /*--- read values ---*/
    for(i = 0; i < fifosize / sizeof(unsigned short); i++) {
        /*--- DBG_TRC("%d %p %x\n", i, prx, *prx); ---*/
        if((*prx & 0xF) == 0x8) {
            pledmmap->sync = 0;
            /*--- DBG_TRC("sync: %d %x\n", i, *prx); ---*/
        }
        if(pledmmap->sync == -1) {
            prx++;
            continue;
        }
        /*--- DBG_TRC("w: %x\n", *prx); ---*/
        pledmmap->realbuf_w[pledmmap->sync++] = *prx++;
        if(pledmmap->sync >= pledmmap->Size / sizeof(short)) {
            pledmmap->sync = -1;
        }
    }
    /*--- write values ---*/
    *ptx++ = (pledmmap->realbuf_r[0] & ~0xF) | 0x8;
    for(i = 1; i < pledmmap->Size / sizeof(unsigned int); i++) {
        unsigned int mask = (i > 6) ? ~0x0 : ~0xF; /*--- alle ungeraden 32 Bit Wert sind komplett ---*/
        *ptx++ = pledmmap->realbuf_r[i] & mask;
    }
}
#define DBG_PCMREINIT  "pcmreinit"
#define DBG_WRITE      "c"
#define DBG_READ       "d"
#define DBG_SINUS      "freq"
#define DBG_TDM        "tdm"
#define DBG_MCSPDMA    "dma"
#define DBG_SPIR       "spir"
#define DBG_SPIW       "spiw"
#define DBG_SPIS       "spis"
#define DBG_DUMP       "led"
#define DBG_TOUCH      "touch"
#define DBG_CFGREAD    "cfgread"
#define DBG_CFGWRITE   "cfgwrite"
#define DBG_FAIL       "fail"
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++

struct _audio_dbg_if *gpledctrlaudio_dbg;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void ledctrl_cmdlineparse(char *cmdline, void *pledctrl) {
    unsigned int i, reg = 0, val = 0, chan = 0, freq = 0, amp = 100, cs = 0;
    char *p = cmdline;

    if(strstr(p, DBG_MCSPDMA)) {
        mcsptdm_debug("MCSPDMA:");
    } else if(strstr(p, DBG_FAIL)) {
        if(ledctrl_dbgsetslotfailure(pledctrl, 101) == 0) {
            avm_DebugPrintf("force reinit mcsp-dma\n");
        }
    } else if(strstr(p, DBG_PCMREINIT)) {
#if defined(CONFIG_AVM_POWER)
        PowerManagmentActivatePowerMode("pcmlink_bus_off");
        msleep(100);
        PowerManagmentActivatePowerMode("pcmlink_bus_on");
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
    } else if(strstr(p, DBG_TDM)) {
        mcsptdm_checkhw();
    } else if(strstr(p, DBG_SPIR)) {
        unsigned char buffer[SPI_FM_READ_BUFFER_LEN];
        memset(buffer, 0, SPI_FM_READ_BUFFER_LEN);
        p += sizeof(DBG_SPIR) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &cs); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        avm_DebugPrintf("spi-read: %s %x = %x\n", cs ? "CS1" : "CS0", reg, pcmlink_audio_spiread(cs, reg, buffer, SPI_FM_READ_BUFFER_LEN));
        if (!cs) {
            int j;
            for (j=0; j< SPI_FM_READ_BUFFER_LEN; j++) {
                printk("0x%x ", buffer[j]);
            }
            printk("\n");
        }
    } else if(strstr(p, DBG_SPIW)) {
        int j = 0;
        unsigned char write_buffer[SPI_FM_WRITE_BUFFER_LEN];
        unsigned char read_buffer[SPI_FM_READ_BUFFER_LEN];
        memset(read_buffer, 0, SPI_FM_READ_BUFFER_LEN);
        memset(write_buffer, 0, SPI_FM_WRITE_BUFFER_LEN);
        p += sizeof(DBG_SPIW) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &cs); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        while (*p && (j<SPI_FM_WRITE_BUFFER_LEN)) {
            SKIP_SPACE(p); if(*p) sscanf(p, "%c", &write_buffer[j++]); SKIP_UNTIL_SPACE(p);
        }
        printk("\n");
        avm_DebugPrintf("spi-write: %s %x -> %x\n", cs ? "CS1" : "CS0", reg, write_buffer[0]);
        pcmlink_audio_spiwrite(cs, reg, write_buffer, SPI_FM_WRITE_BUFFER_LEN);
        pcmlink_audio_spiread(cs, reg, read_buffer, SPI_FM_READ_BUFFER_LEN);
        {
            int j;
            for (j=0; j< SPI_FM_READ_BUFFER_LEN; j++) {
                printk("0x%x ", read_buffer[j]);
            }
            printk("\n");
        }
    } else if(strstr(p, DBG_CFGREAD)) {
        p += sizeof(DBG_CFGREAD) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg);
        avm_DebugPrintf("readcfg %x: %08x\n", reg, pcmlink_audio_readconfig(reg));
    } else if(strstr(p, DBG_CFGWRITE)) {
        p += sizeof(DBG_CFGWRITE) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        avm_DebugPrintf("writcfg %x -> %08x\n", reg, val);
        pcmlink_audio_writeconfig(reg, val);
    } else if(strstr(p, DBG_SPIS)) {
        avm_DebugPrintf("spi-status FM: 0x%x\n", pcmlink_audio_spistatus(0));
    } else if(strstr(p, DBG_DUMP)) {
        p += sizeof(DBG_DUMP) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(ledctrl_dbgsetdump(pledctrl, val)) {
            avm_DebugPrintf("no support for C55\n");
        }
    } else if(strstr(p, DBG_TOUCH)) {
        p += sizeof(DBG_TOUCH) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &chan); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val); SKIP_UNTIL_SPACE(p);
        if(ledctrl_dbgsetledtouch(pledctrl, chan, val)) {
            avm_DebugPrintf("no support for C55\n");
        }
    } else if(strstr(p, DBG_WRITE)) {
        p += sizeof(DBG_WRITE) - 1;
        val =  (unsigned int)-1;
        reg = LED_FRAMEBUFFER;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        if((reg < LED_FRAMEBUFFER/ sizeof(unsigned int)) && val != ((unsigned int)-1)) {
            if(gpledmmap) {
                gpledmmap->realbuf_r[reg] = val;
                avm_DebugPrintf("word %x -> %08x\n", reg, val);
            }
        }
    } else if(strstr(p, DBG_READ)) {
        for(i = 0; i< LED_FRAMEBUFFER / sizeof(unsigned int); i++) {
            avm_DebugPrintf("%x:%08x\n", i, gpledmmap ? gpledmmap->realbuf_r[i] : 0);
        }
    } else if(strstr(p, DBG_SINUS)) {
        p += sizeof(DBG_SINUS) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &chan); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &freq); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%d", &amp); SKIP_UNTIL_SPACE(p);
        if(gpledctrlaudio_dbg== NULL) {
            return;
        }
        if(chan == 0) {
            if(amp == 0) {
                gpledctrlaudio_dbg->freq_l = 0;
            } else {
                gpledctrlaudio_dbg->amp_l  = amp;
                gpledctrlaudio_dbg->freq_l = pcmroute_tonefreq(freq, 48000);
            }
        } else {
            if(amp == 0) {
                gpledctrlaudio_dbg->freq_r = 0;
            } else {
                gpledctrlaudio_dbg->amp_r  = amp;
                gpledctrlaudio_dbg->freq_r = pcmroute_tonefreq(freq, 48000);
            }
        }
        avm_DebugPrintf("set %s chan %d Hz %d %%\n", chan == 0 ? "left" : "right", freq, amp);
    } else {
        avm_DebugPrintf(DBG_WRITE" <idx> <val>\n");
        avm_DebugPrintf(DBG_READ"\n");
        avm_DebugPrintf(DBG_SINUS"<chan> <freq> <amp> (chan: 0 left, 1 right freq: 0 off, amp %%)\n");
        avm_DebugPrintf(DBG_SPIR"<cs> <addr>\n");
        avm_DebugPrintf(DBG_SPIW"<cs> <addr> <val>\n");
        avm_DebugPrintf(DBG_CFGWRITE" <addr> <val>\n");
        avm_DebugPrintf(DBG_CFGREAD" <addr>\n");
        avm_DebugPrintf(DBG_DUMP" <on>\n");
    }
}
