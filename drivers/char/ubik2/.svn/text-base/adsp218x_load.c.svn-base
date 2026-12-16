/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>
#include <linux/avm_debug.h>
#include <linux/ar7wdt.h>
#include <asm/mach_avm.h>
#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mach-ikan_mips/vx180.h>
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2.6.28) ---*/
#include <vx180.h>
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2.6.28) ---*/

#include "mcsptdm_os.h"
#include "pcmlink_main.h"
/*--- #define DEBUG_ADSP ---*/

#if defined(DEBUG_ADSP)
#define DBG_TRC(args...)    printk(args)     
#else/*--- #define DBG_TRC ---*/
#define DBG_TRC(args...)
#endif/*--- #else ---*//*--- #define DBG_TRC ---*/

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
enum {
    data_word_size      = 2, 
    program_word_size   = 3,
    program_top         = 0x37ff, 
    data_top            = 0x3dff
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _binheadersection {
    enum {  program = 0xEEEEEEEF, 
            data    = 0xDDDDDDDF,
            end     = 0xBBBBBBBB
    } type;
    unsigned short sect_addr;   /*--- falls end: svnVersion ---*/
    unsigned short sect_words;        
};

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _adsp_preload {
    unsigned char *buf;
    unsigned int len;
    unsigned int seek;
};

static spinlock_t gLock;

static struct _adsp_preload *adsp_preload(char *file);
static int adsp_load(struct _adsp_preload *ppreload, unsigned int dsp, unsigned int *svnVersion);

static int adsp_checkreset(unsigned int dsp);
static void adsp_reset(unsigned int reset, unsigned int dsp);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _adsp218x_privstruct {
    void *DbgHandle;
    int   irq[2];
    unsigned int (*adsp_completed)(void);
    struct _adsp_preload *adsp_preload;
} adsp218_priv;

#define DBG_LOAD0     "load0"
#define DBG_RESET0    "reset0"
#define DBG_PREAD0    "pr0"
#define DBG_DREAD0    "dr0"
#define DBG_PWRITE0   "pw0"
#define DBG_DWRITE0   "dw0"
#define DBG_REG       "reg"
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *_padps) {
    int addr = -1, words = 1, i, tab = 0, value = -1;
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)_padps;
    char *p = cmdline;

    if(strstr(p, DBG_LOAD0) == p) {
        LOCK();
        if(padsp->adsp_preload) {
             vfree(padsp->adsp_preload);
        }
        padsp->adsp_preload = adsp_preload("/var/adsp.bin");
        if(adsp_load(padsp->adsp_preload, 0, NULL) == 0) {
            printk("adsp load success\n");
        }
        UNLOCK();
    } else if(strstr(p, DBG_RESET0) == p) {
        p += sizeof(DBG_RESET0) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &value);
        if(value != -1) {
            LOCK();
            adsp_reset(value, 0);
            UNLOCK();
            /*--- printk("adsp %sreset\n", value == 0 ? "un" : ""); ---*/
        }
    } else if(strstr(p, DBG_DREAD0) == p) {
        p += sizeof(DBG_DREAD0) - 1;

        if(adsp_checkreset(0)){
            printk("can't access because dsp in mode reset/powerdown\n");
            return;
        }
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &words);
        if((addr != -1) && (words < (1 << 13) * 3)) {
            LOCK();
            for(i = 0; i < words; i++) {
                if(tab == 0) {
                    printk("\ndata %04x:", addr);
                }
                printk(" %04x", adsp_readdataword(0, addr));
                addr++, tab++;
                if(tab == 8) tab = 0;
            }
            printk("\n");
            UNLOCK();
        }
    } else if(strstr(p, DBG_PREAD0) == p) {
        p += sizeof(DBG_PREAD0) - 1;

        if(adsp_checkreset(0)){
            printk("can't access because dsp in mode reset/powerdown\n");
            return;
        }
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &words);
        if((addr != -1) && (words < (1 << 13) * 3)) {
            LOCK();
            for(i = 0; i < words; i++) {
                if(tab == 0) {
                    printk("\nprog %04x:", addr);
                }
                printk(" %08x", adsp_readprogword(0, addr));
                addr++, tab++;
                if(tab == 8) tab = 0;
            }
            printk("\n");
            UNLOCK();
        }
    } else if(strstr(p, DBG_DWRITE0) == p) {
        p += sizeof(DBG_DWRITE0) - 1;

        if(adsp_checkreset(0)){
            printk("can't access because dsp in mode reset/powerdown\n");
            return;
        }
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &value);
        if((addr != -1) && (value != -1)) {
            LOCK();
            adsp_writedataword(0, addr, value);
            printk("data: %04x: %04x -> %04x\n", addr, value, adsp_readdataword(0, addr));
            UNLOCK();
        }
    } else if(strstr(p, DBG_PWRITE0) == p) {
        p += sizeof(DBG_PWRITE0) - 1;

        if(adsp_checkreset(0)){
            printk("can't access because dsp in mode reset/powerdown\n");
            return;
        }
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &value);
        if((addr != -1) && (value != -1)) {
            LOCK();
            adsp_writeprogword(0, addr, value);
            printk("prog: %04x: %08x -> %08x\n", addr, value, adsp_readprogword(0, addr));
            UNLOCK();
        }
    } else if(strstr(p, DBG_REG) == p) {
        p += sizeof(DBG_REG) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &value);
        if(addr >= KSEG1ADDR(0) ) {
            LOCK();
            if(value != -1) {
                printk("wreg %p: %x\n", (volatile unsigned int *)addr, value);
                *((volatile unsigned int *)addr) = value;
            } else {
                printk("rreg %p: %x\n", (volatile unsigned int *)addr, *((volatile unsigned int *)addr));
            }
            UNLOCK();
        }
    } else {
        printk("option are %s (/var/adsp.bin), %s <reset>, %s/%s <addr> <len>, %s/%s <addr> <value>\n", DBG_LOAD0, DBG_RESET0, DBG_DREAD0, DBG_PREAD0, DBG_DWRITE0, DBG_PWRITE0);
    }
}
#define MAGIC_TEST_MASK  0xFFFF00FF
#define MAGIC_TEST       ((MAGIC_TEST_MASK) & 0xAABBCCDD)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void adsp_reset(unsigned int reset, unsigned int dsp){
    union __vx180_cpe_peripheral_interrupt_register *ppir = (union __vx180_cpe_peripheral_interrupt_register *)VX180_DSP_TO_CPE_PERIPHERAL_INTERRUPT_BASE;
    /*--- union __vx180_dsp_pll_control *pdsppll = (union __vx180_dsp_pll_control *)VX180_DSP_PLL_CONTROL; ---*/
    /*--- union __vx180_cpe_peripheral_interrupt_register pireg; ---*/
    LOCK();
    reset  = reset ? 1: 0;
    /*--- pireg.Reg = ppir->Reg; ---*/
#if 0
    DEB_ERR("[adsp_load] pre: dsp%d %sreset ppir %p: %0x\n"
            "VX180_SYSTEM_CONTROL_BASE   %p %x\n"
            "VX180_MODE_CONTROL_BASE     %p %x\n" 
            "VX180_IDMA_ERROR_STATUS_REGISTER %p %x\n"
            "VX180_IDMA_ERROR_ADDR_REGISTER %p %x\n"
            "VX180_DSP_PLL_CONTROL       %p %x\n"
            "VX180_CLK_GATE_CONTROL      %p %x\n"
            "VX180_PAD_PIO_MISC_CTRL_BASE %p %x\n"
            "VX180_IACK_MAXIMUMCOUNT_REGISTER %p %x\n"
            "VX180_SPORT_MUX_CTRL_BASE   %p %x\n"
                     ,dsp, reset ? "" : "un", ppir, ppir->Reg, 
                     VX180_SYSTEM_CONTROL_BASE, *VX180_SYSTEM_CONTROL_BASE,
                     VX180_MODE_CONTROL_BASE, *VX180_MODE_CONTROL_BASE,
                     VX180_IDMA_ERROR_STATUS_REGISTER(dsp), *VX180_IDMA_ERROR_STATUS_REGISTER(dsp), 
                     VX180_IDMA_ERROR_ADDR_REGISTER(dsp), *VX180_IDMA_ERROR_ADDR_REGISTER(dsp), 
                     VX180_DSP_PLL_CONTROL, *VX180_DSP_PLL_CONTROL,
                     VX180_CLK_GATE_CONTROL, *VX180_CLK_GATE_CONTROL,
                     VX180_PAD_PIO_MISC_CTRL_BASE, *VX180_PAD_PIO_MISC_CTRL_BASE,
                     VX180_IACK_MAXIMUMCOUNT_REGISTER, *VX180_IACK_MAXIMUMCOUNT_REGISTER,
                     VX180_SPORT_MUX_CTRL_BASE , *VX180_SPORT_MUX_CTRL_BASE
                     );
#endif
    if(dsp == 0) {
        ppir->Bits.DSP0_RESET_N = reset;
        ppir->Bits.DSP0_PDWN    = reset;
        /*--- pireg.Bits.DSP0_RESET_N = reset; ---*/
        /*--- pireg.Bits.DSP0_PDWN    = reset; ---*/
    } else {
        ppir->Bits.DSP1_RESET_N = reset;
        ppir->Bits.DSP1_PDWN    = reset;
        /*--- pireg.Bits.DSP1_RESET_N = reset; ---*/
        /*--- pireg.Bits.DSP1_PDWN    = reset; ---*/
    }
    /*--- pireg.Bits.VPHY_FLAG_POLARITY = 0; ---*/
    /*--- ppir->Reg = pireg.Reg; ---*/

    if(reset == 0) {
        /*--- Teste ob schreiben geht! ---*/
        adsp_writeprogword(dsp, 1, MAGIC_TEST);
        if((adsp_readprogword(dsp, 1) & MAGIC_TEST_MASK) != MAGIC_TEST) {
            PANIC("[adsp_reset] dsp%d error on write to dsp: %0x, err_stat %x err_addr %x\n", dsp, adsp_readprogword(dsp, 1), *VX180_IDMA_ERROR_STATUS_REGISTER(dsp), *VX180_IDMA_ERROR_ADDR_REGISTER(dsp));
        }
    }
    UNLOCK();
    DBG_TRC("[adsp_reset] dsp%d %sreset ppir %p: %0x\n", dsp, reset ? "" : "un", ppir, ppir->Reg);
}
/*--------------------------------------------------------------------------------*\
 * 0 laeuft, 1 reset 2 pd (verodert)
\*--------------------------------------------------------------------------------*/
static int adsp_checkreset(unsigned int dsp){
    union __vx180_cpe_peripheral_interrupt_register *ppir = (union __vx180_cpe_peripheral_interrupt_register *)VX180_DSP_TO_CPE_PERIPHERAL_INTERRUPT_BASE;
    unsigned int val;

    if(dsp == 0) {
        val  = ppir->Bits.DSP0_RESET_N;
        val |= ppir->Bits.DSP0_PDWN ? 2 : 0;
    } else {
        val  = ppir->Bits.DSP1_RESET_N;
        val |= ppir->Bits.DSP1_PDWN ? 2 : 0;
    }
    return val;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void adsp218x_powerdown(int dsp){
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    union __vx180_cpe_peripheral_interrupt_register *ppir = (union __vx180_cpe_peripheral_interrupt_register *)VX180_DSP_TO_CPE_PERIPHERAL_INTERRUPT_BASE;
    LOCK();
    if(padsp->irq[dsp] & 0x3) {
        padsp->irq[dsp] = 0x1;
        disable_irq((dsp == 0) ? INT_FL0_DSP0 : INT_FL0_DSP1);
    }
    if(dsp == 0) {
        ppir->Bits.DSP0_PDWN    = 1;
    } else {
        ppir->Bits.DSP1_PDWN    = 1;
    }
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void adsp218x_resume(int dsp){
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    union __vx180_cpe_peripheral_interrupt_register *ppir = (union __vx180_cpe_peripheral_interrupt_register *)VX180_DSP_TO_CPE_PERIPHERAL_INTERRUPT_BASE;
    LOCK();
    if(dsp == 0) {
        ppir->Bits.DSP0_PDWN    = 0;
    } else {
        ppir->Bits.DSP1_PDWN    = 0;
    }
    if(padsp->irq[dsp] && !(padsp->irq[dsp] & 0x2)) {
        padsp->irq[dsp] = 0x3;
        enable_irq((dsp == 0) ? INT_FL0_DSP0 : INT_FL0_DSP1);
    }
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void adsp_cleardatamemory(unsigned int dsp) {
    unsigned int i;
    *VX180_IDMA_BASE_REGISTER(dsp) = 0 + DSPx_DATAMEM_OFFSET;
    for(i = 0; i < data_top; i++) {
        *VX180_IDMA_DATA_MEMORY_ACCESS(dsp) = 0;
    }
}
/*--------------------------------------------------------------------------------*\
 * notwendig, da reload aus irq-kontext moeglich
\*--------------------------------------------------------------------------------*/
static struct _adsp_preload *adsp_preload(char *file) {
    struct _adsp_preload *ppreload;
    unsigned int filesize, bytesRead;
    struct file *fp;
    mm_segment_t oldfs;

    fp = filp_open(file, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        printk(KERN_ERR "[adsp_preload] failed: open %s\n", file);
        return NULL;
    }
    /* Lesezugriff auf File(system) erlaubt? */
    if (fp->f_op->read == NULL) {
        DEB_ERR("[adsp_preload] failed: could not read file '%s'\n", file);
        filp_close(fp, NULL);
        return NULL;
    }
    oldfs = get_fs();
    set_fs(KERNEL_DS);
    filesize = fp->f_op->llseek(fp, 0LL, SEEK_END);
    if(filesize < 0LL) {
        printk(KERN_ERR "[adsp_preload] failed: filesize %s\n", file);
        set_fs(oldfs);
        filp_close(fp, NULL);
        return NULL;
    }
    ppreload = vmalloc(filesize + sizeof(struct _adsp_preload));
    if(ppreload == NULL) {
        printk(KERN_ERR "[adsp_preload] failed: memory\n");
        set_fs(oldfs);
        filp_close(fp, NULL);
        return NULL;
    }
    ppreload->buf  =(unsigned char *)(ppreload + 1);
    ppreload->seek = 0;
    fp->f_pos = 0; /* Von Anfang an lesen */
    bytesRead = fp->f_op->read(fp, ppreload->buf, (unsigned int)filesize, &fp->f_pos);
    set_fs(oldfs);
    filp_close(fp, NULL);
    if(bytesRead != filesize) {
        vfree(ppreload);
        set_fs(oldfs);
        filp_close(fp, NULL);
        printk(KERN_ERR "[adsp_preload] failed: read not all bytes\n");
        return NULL;
    }
    ppreload->len  = bytesRead;
    return ppreload;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int adsp_preload_read(struct _adsp_preload *ppreload, unsigned char *buf, unsigned int len) {
    unsigned int tail;
    if(ppreload->seek + len > ppreload->len) {
        tail = ppreload->len - ppreload->seek;
    } else {
        tail = len;
    }
    if(tail) {
        memcpy(buf, &ppreload->buf[ppreload->seek], tail);
        ppreload->seek += tail;
    }
    return tail;
}
/*--------------------------------------------------------------------------------*\
* Aufbau des Binfiles: <header><content><header><content>...
\*--------------------------------------------------------------------------------*/
static int adsp_load(struct _adsp_preload *ppreload, unsigned int dsp, unsigned int *svnVersion) {
    struct _binheadersection head; 
    unsigned int progstartvalue = 0;
    enum {status_success = 0, status_load, 
          err_prog_overflow, err_prog_readfile, 
          error_head_readfile, err_data_overflow, 
          err_data_readfile, err_false_section,
          err_prog_start }
    status = status_load;

    if(ppreload == NULL) {
        return err_data_readfile;
    }
    DBG_TRC("[adsp_load] dsp%d load len=%d\n", dsp, ppreload->len);
    adsp_reset(1, dsp);
    udelay(500);
    adsp_reset(0, dsp);
    /*--- Speicher des DSP's loeschen ---*/
    adsp_cleardatamemory(dsp);
    /* Von Anfang an lesen */
    ppreload->seek = 0;
    do {
        memset(&head, 0, sizeof(head));
        if(adsp_preload_read(ppreload, (unsigned char *)&head, sizeof(head)) != sizeof(head)) {
            DEB_ERR("[adsp_load] failed: error_head_readfile\n");
            status = err_prog_readfile;
            break;
        }
        switch(head.type) {
            case program:
                if ((head.sect_addr + head.sect_words) > program_top) {
                    DEB_ERR("[adsp_load] failed: err_prog_overflow addr %x words %x\n", head.sect_addr, head.sect_words);
                    status = err_prog_overflow;
                    break;
                }
                if((head.sect_addr == 0) && head.sect_words) {
                    /*--- erst zum Schluss schreiben um DSP zu starten ---*/
                    if(adsp_preload_read(ppreload, (unsigned char *)&progstartvalue, sizeof(progstartvalue)) != sizeof(progstartvalue)) {
                        DEB_ERR("[adsp_load] failed: err_prog_readfile\n");
                        status = err_prog_readfile;
                        break;
                    }
                    head.sect_words--;
                    *VX180_IDMA_BASE_REGISTER(dsp) = head.sect_addr + 1;
                } else {
                    *VX180_IDMA_BASE_REGISTER(dsp) = head.sect_addr;
                }
                while(head.sect_words--) {
                    unsigned int progvalue;
                    if(adsp_preload_read(ppreload, (unsigned char *)&progvalue, sizeof(progvalue)) != sizeof(progvalue)) {
                        DEB_ERR("[adsp_load] failed: err_prog_readfile\n");
                        status = err_prog_readfile;
                        break;
                    }
                    *VX180_IDMA_PROG_MEMORY_ACCESS(dsp) = progvalue;
                }
                break;
            case data:
                if ((head.sect_addr + head.sect_words) > data_top) {
                    DEB_ERR("[adsp_load] failed: err_data_overflow addr %x words %x\n", head.sect_addr, head.sect_words);
                    status = err_data_overflow;
                    break;
                }
                *VX180_IDMA_BASE_REGISTER(dsp) = head.sect_addr + DSPx_DATAMEM_OFFSET;
                while(head.sect_words--) {
                    unsigned short datavalue;
                    if(adsp_preload_read(ppreload, (unsigned char *)&datavalue, sizeof(datavalue)) != sizeof(datavalue)) {
                        DEB_ERR("[adsp_load] failed: err_data_readfile\n");
                        status = err_data_readfile;
                        break;
                    }
                    *VX180_IDMA_DATA_MEMORY_ACCESS(dsp) = datavalue;
                }
                break;
            case end:
                status = status_success;
                DEB_ERR("[adsp_load] file loaded svnVersion %d\n", head.sect_addr);
                if(svnVersion) *svnVersion = head.sect_addr;
                break;
            default:
                DEB_ERR("[adsp_load] failed: err_false_section %x\n", head.type);
                status = err_false_section;
                break;
        }
    } while(status == status_load);
    if(progstartvalue == 0) {
        DEB_ERR("[adsp_load] failed: err_prog_start\n");
        status = err_prog_start;
    }
    if(status == status_success) {
        /*--- DSP loslaufen lassen ---*/
        DBG_TRC("[adsp_load] start adsp218x\n");
        adsp_writeprogword(dsp, 0, progstartvalue);
    }
    return status;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t adsp_irq(int irq, void *handle) {
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *) handle;
    union __vx180_dsp_to_cpe_flag_interrupt_register *pcpeflag = (union __vx180_dsp_to_cpe_flag_interrupt_register *)VX180_DSP_TO_CPE_INTERRUPT_FLAG_BASE;
    union __vx180_dsp_to_cpe_flag_interrupt_register flag;  

    if(padsp->adsp_completed) {
        padsp->adsp_completed();
    }
    flag.Reg               = 0;
    if(irq == INT_FL0_DSP0) {
        flag.Bits.DSP0_FL0_INT = 1;
    } else {
        flag.Bits.DSP1_FL0_INT = 1;
    }
    pcpeflag->Reg = flag.Reg;
    /*--- printk("<irq0: %ld %p %x %d>", jiffies, pcpeflag, pcpeflag->Reg); ---*/
    return IRQ_HANDLED;
}
/*--------------------------------------------------------------------------------*\
 * Debugdevice bereitstellen
\*--------------------------------------------------------------------------------*/
void adsp218x_maininit(void) {
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    if(padsp->DbgHandle == NULL) {
        padsp->DbgHandle = avm_DebugCallRegister("adsp_", cmdlineparse, padsp);
    }
    LOCK_INIT();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void adsp218x_mainexit(void){
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    if(padsp->DbgHandle) {
        avm_DebugCallUnRegister(padsp->DbgHandle);
        padsp->DbgHandle = NULL;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int  adsp218x_init(char *file, int dsp, unsigned int *svnVersion) {
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;

    DBG_TRC("adsp218x_init(%d) Irq=%p\n", dsp, padsp->IrqHandle[dsp]);
    if(padsp->irq[dsp] == 0) {
        if(request_irq( (dsp == 0 ? INT_FL0_DSP0 : INT_FL0_DSP1),
                        adsp_irq, IRQF_DISABLED, 
                        (dsp == 0 ? "INT_FL0_DSP0" : "INT_FL0_DSP1"), padsp)) {
            DEB_ERR("request_irq(INT_FL0_DSPx) error\n");
        } else {
            padsp->irq[dsp] = 0x3;
        }
    }
    if(padsp->irq[dsp] == 0x0) {
        return 1;
    }
    padsp->adsp_preload = adsp_preload(file);
    if(adsp_load(padsp->adsp_preload, dsp, svnVersion)) {
        DEB_ERR("adsp load error\n");
        padsp->irq[dsp] = 0x0;
        free_irq(dsp == 0 ? INT_FL0_DSP0 : INT_FL0_DSP1, padsp);
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int adsp218x_reactivate(char *file, int dsp) {
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    LOCK();
    /*--- adsp218x_activate(dsp, 0); ---*/
    /*--- adsp_reset(1, dsp); ---*/
    if(adsp_load(padsp->adsp_preload, dsp, NULL)) {
        DEB_ERR("adsp load error\n");
        UNLOCK();
        return 1;
    }
    /*--- adsp218x_activate(dsp, 1); ---*/
    UNLOCK();
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int adsp218x_activate(int dsp, int mode){         /*--- Irqs an ---*/
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    DBG_TRC("adsp218x_activate(%d) mode=%d Irq=%p\n", dsp, mode, padsp->IrqHandle[dsp]);
    if(padsp->irq[dsp]) {
        if(mode == 0) {
            if(padsp->irq[dsp] & 0x3) {
                padsp->irq[dsp] = 1;
                disable_irq((dsp == 0) ? INT_FL0_DSP0 : INT_FL0_DSP1);
            }
        } else {
            if(!(padsp->irq[dsp] & 0x2)) {
                padsp->irq[dsp] = 0x3;
                enable_irq((dsp == 0) ? INT_FL0_DSP0 : INT_FL0_DSP1);
            }
        }
        return 0;
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void adsp218x_exit(int dsp){
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    DBG_TRC("adsp218x_exit(%d) Irq=%p\n", dsp, padsp->IrqHandle[dsp]);
    if(padsp->irq[dsp]) {
        padsp->irq[dsp] = 0x0;
        free_irq(dsp == 0 ? INT_FL0_DSP0 : INT_FL0_DSP1, padsp);
    }
    if(padsp->adsp_preload) {
         vfree(padsp->adsp_preload);
         padsp->adsp_preload = NULL;
    }
    adsp_reset(1, dsp);
}
/*--------------------------------------------------------------------------------*\
 * Triggercallback vom ADSP zum MIPS: wenn DMA-Buffer verarbeitet
\*--------------------------------------------------------------------------------*/
void adsp218x_registercompletetrigger(unsigned int (*adsp_completed)(void)) {
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    padsp->adsp_completed = adsp_completed;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void adsp218x_unregistercompletetrigger(void) {
    struct _adsp218x_privstruct *padsp = (struct _adsp218x_privstruct *)&adsp218_priv;
    padsp->adsp_completed = NULL;
}
