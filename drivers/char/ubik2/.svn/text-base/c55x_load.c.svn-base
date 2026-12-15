/*--------------------------------------------------------------------------------*\
    Ablauf des Ladens des C55:
    C55 im Reset 
    Startadresse in external_address_conf setzen (16 Mbyte-Pages) 
    P-Code im MIPS an definierte Adresse (Adressbereich: 16 MByte - <x> KByte -> Linkadresse des C55 !!!) 
    Modifikation des Resetvektors mit Branch auf Funktion, die ICache ausschaltet/flusht, und in Endlossschleife bleibt (Verifikation, dass wirklich in dieser Funktion durch Unmsetzen meines Magic-Words und vom Host ausgegeben: ok)
    C55 aus Reset
    Datenbereich laden
    C55 in den Reset
    Resetvektors auf Start
    C55 aus Reset -> go
\*--------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/sched.h>
#include <linux/kernel.h>
#include <linux/version.h>
#include <linux/fs.h>
#include <asm/uaccess.h>
#include <linux/vmalloc.h>
#include <asm/errno.h>
#include <asm/io.h>
#include <asm/atomic.h>
#include <linux/fs.h>
#include <linux/file.h>
#include <linux/proc_fs.h>
#include <linux/interrupt.h>
#include <linux/ioport.h>

#include <linux/cdev.h>
#include <linux/delay.h>
#include <linux/avm_debug.h>
#include <asm/mach_avm.h>
#include <linux/ar7wdt.h>
#include <linux/env.h>

#include "pcmlink_main.h"
#include "mcsptdm_link.h"

#include "mcsptdm_os.h"
#include "c55_interface.h"
#include "c55_link.h"
#include "echok.h"
#include "ec_output.h"
#include "config.h"
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/

#define CE3_C55_STARTADDRESS        0xC00000    /*--- im C55x ist Host-Speicher CE3 ! ---*/
#define MAX_FIRMWARESIZE            (1 << 18)

#define MAX_C55_MEMORY              ((1 << 15) - 0xC0)
#define MAX_C55_MEMORY_ADDR         ((1 << 15))

#define TIME_DIFF(act, old) ((unsigned)(act) - (unsigned)(old))
#define MAX(a, b) ((a) > (b)) ? (a) : (b)

#define C55_ERROR( MODULE, ARGS... )   __printk(KERN_ERR"[C55" #MODULE "] ERROR:" ARGS )

/*--- #define C55_DEBUG( MODULE, ARGS... )   printk(KERN_INFO "[C55 " #MODULE "] " ARGS ) ---*/
#define C55_DEBUG( MODULE, ARGS... )

#define C55_VECTOR_TABLE   0x00FFFF00
#define C55_STOP_FUNCTION  0x00FFFE00 /*--- an dieser Adresse muss sich im C55-Code eine stop-code Fkt. befinden! ---*/
#define C55_STOP_FUNCTION_MAGIC  0x1234 /*--- diesen Wert setzt die stop-code Fkt.! ---*/

static void print_c55register(char *prefix);

#if defined(CONFIG_MIPS_UR8)
#include "c55xur8.h"
#elif defined(CONFIG_ARM_PUMA_C55_MEMORY)
#include "c55xpuma.h"
#else
#error not supported c55 on actual target
#endif
enum e_load_stat {
    LOAD_INIT = 0,
    LOAD_START,
    LOAD_CMD,
    LOAD_SECTION_ADDR,
    LOAD_SECTION_P,
    LOAD_SECTION_D,
    /*--- SAVE_RESET_P, ---*/
    LOAD_END,
};
enum e_load_error {
    LOAD_ERROR_NONE = 0,
    LOAD_ERROR_INVALID_FILE,
    LOAD_ERROR_INVALID_CMD,
    LOAD_ERROR_INVALID_ADDR_FMT,
    LOAD_ERROR_INVALID_VALUE
};
struct resource c55_dram = {
    name:  "c55 data",
    start: PHYS_VDSP_MEMBASE,
    end:   PHYS_VDSP_MEMBASE + MAX_C55_MEMORY_ADDR - 1,
    flags: IORESOURCE_MEM | IORESOURCE_BUSY,
};

/*--------------------------------------------------------------------------------*\
 * C55-program-area: uncached!!
\*--------------------------------------------------------------------------------*/
#define VDSP_ALLOC_VIRTPAGE(phys_page, pagelen)  ioremap_nocache(phys_page, pagelen)
#define VDSP_FREE_VIRTPAGE(virtpage)             iounmap((void*)virtpage)

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _cache_status {
    unsigned int emulate;   /*--- nicht Schreiben, sondern "nur" Max/Min Adressen ermitteln ---*/
    unsigned long caddr;
    unsigned long min_caddr;
    unsigned long max_caddr;
    unsigned long cval;
};
/*--- #define C55_STAT ---*/
#if defined(C55_STAT)
struct _c55stat {
    unsigned int  rxfirst;
    unsigned long rxtrigger;
    unsigned long txtrigger;
    unsigned long completetrigger;

    unsigned long max_rxtx_trigger_latency;
    unsigned long sum_rxtx_trigger_latency;
    unsigned long trigger;
    unsigned long max_completetrigger_latency;
    unsigned long sum_completetrigger_latency;
    unsigned long max_readytrigger_latency;
    unsigned long sum_readytrigger_latency;
};

static void c55_disp_statistic(struct _c55stat *pstat);
static void c55_statistic(struct _c55stat *pstat, unsigned long ready_cycle);
#endif/*--- #if defined(C55_STAT) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _c55x_privstruct {
    unsigned long phys_pageaddr;
    unsigned long virt_pageaddr;
    unsigned long virt_pageoffset; /*--- korrigiert um - (16 MByte - C55_MEMORY_RESERVED) ---*/
    unsigned long c55codelen;
    unsigned long c55addr;
    unsigned long c55xInterfaceAddr;
    sMipsInterface MipsC55Interface;
    unsigned int irq;
    unsigned int  irqCount;
    volatile enum { c55_initial, c55_load_pending, c55_activate_pending, c55_ready } init;
    unsigned int retry;
#define UK0TEST_LEVEL   10
    unsigned short uk0testmode;
#if defined(PCMLINK_DUMP)
    unsigned short uk0testbuffer[8192];
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
#if defined(C55_STAT)
    struct _c55stat stat;
#endif/*--- #if defined(C55_STAT) ---*/
    void *DbgHandle;
    unsigned int (*c55x_completed)(void);
    unsigned long text_checksum;
    unsigned int pollnorm;
    unsigned int pollnormsum;
    unsigned int poll;
    unsigned int peakpoll;
    unsigned int pollsum;
    unsigned int runpercent;
    unsigned int peakrunpercent;
    unsigned int suspend;
    unsigned int suspend_demand;
    unsigned int dectframegpioinit;
};
static struct _c55x_privstruct c55x_priv;
static int c55_load(struct _c55x_privstruct *pC55xPrivData, char *hexfile, unsigned int virt_pageoffset, unsigned int virt_pagedataoffset, int *state);
static void c55_printDebug(struct _c55pipe *pDebugBox);
static void c55_readMessageBox(struct _c55x_privstruct *pC55xPrivData );
static int  c55_writeMessageBox(struct _c55pipe *sendpipe, eMessageID id, void *pData, unsigned short dataSize);
static unsigned long c55_checksum(unsigned long pageaddr, unsigned long pagelen);

#if defined(PCMLINK_DUMP)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int c55_uk0dumptdm(void) {
    struct _c55x_privstruct *pc55x = &c55x_priv;
    if(pc55x->uk0testmode < UK0TEST_LEVEL) {
        return 1;
    }
    return 0;
}
#endif/*--- #if defined(PCMLINK_DUMP) ---*/

#define IS_HEXCHAR(c) (((c)>='0'&&(c)<='9')||((c)>='a'&&(c)<='f')||((c)>='A'&&(c)<='F'))
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int char2hex( unsigned char c ) {
	switch(c) {
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9': return( c-'0' );
		case 'a': case 'A': return 0x0a;
        case 'b': case 'B': return 0x0b;
		case 'c': case 'C': return 0x0c;
		case 'd': case 'D': return 0x0d;
		case 'e': case 'E': return 0x0e;
		case 'f': case 'F': return 0x0f;
	}
    C55_ERROR(LOAD, "ERROR: '%c' is not a char\n", c);
    return 0;
}
#if defined(PCMLINK_DUMP)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int sample_parsed(void *ref, short *buf, unsigned smp_cnt) {
    int ret;
    struct _c55x_privstruct *pc55x = (struct _c55x_privstruct *)ref;
    do {
        ret = c55_writeMessageBox(pc55x->MipsC55Interface.pSendMesgBox, MIPS_TESTSAMPLE, buf, smp_cnt);
        schedule_timeout(HZ /100);
    } while(ret);
    return ret;
}
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
#define SYNC_PRINTK  printk
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void print_c55register(char *prefix) {
    struct _vdsp_registers *pvdsp =  (struct _vdsp_registers *)VDSP_REGISTER_BASE;
    struct _c55x_privstruct *pc55x = &c55x_priv;

    if(prefix && strlen(prefix)) {
        SYNC_PRINTK("%s:\n", prefix);
    }
    if((pc55x->init > c55_initial) &&
       (((sMipsInterface *)(pc55x->c55xInterfaceAddr))->magicword != C55_MAGICWORD)) {
        SYNC_PRINTK("error: C55-Errorcode: %s(%lx)\n", ((sMipsInterface *)(pc55x->c55xInterfaceAddr))->magicword == 1 ? "write" :
                                                       ((sMipsInterface *)(pc55x->c55xInterfaceAddr))->magicword == 2 ? "ovr" : "",
                                                       ((sMipsInterface *)(pc55x->c55xInterfaceAddr))->magicword);
    }
    SYNC_PRINTK("%p local_bootconf:              %x\n", &pvdsp->local_bootconf, pvdsp->local_bootconf.reg);
    SYNC_PRINTK("%p external_address_conf:       %x\n", &pvdsp->external_address_conf, pvdsp->external_address_conf);
    SYNC_PRINTK("%p xport_base_address_conf:     %x\n", &pvdsp->xport_base_address_conf, pvdsp->xport_base_address_conf);
    SYNC_PRINTK("%p memory_protection_conf:      %x\n", &pvdsp->memory_protection_conf, pvdsp->memory_protection_conf.reg);
    SYNC_PRINTK("%p memory_startaddr:            %x\n", &pvdsp->memory_protection_startaddr, pvdsp->memory_protection_startaddr);
    SYNC_PRINTK("%p memory_endaddr:              %x\n", &pvdsp->memory_protection_endaddr, pvdsp->memory_protection_endaddr);
    SYNC_PRINTK("%p address_error_cause:         %x\n", &pvdsp->address_error_cause, pvdsp->address_error_cause.reg);
    SYNC_PRINTK("%p uma_boundary_in:             %x\n", &pvdsp->uma_boundary_in, pvdsp->uma_boundary_in.reg);
    SYNC_PRINTK("%p uma_boundary_status:         %x\n", &pvdsp->uma_boundary_status, pvdsp->uma_boundary_status.reg);
    SYNC_PRINTK("%p dsp_ack_ivec:                %x\n", &pvdsp->dsp_ack_ivec, pvdsp->dsp_ack_ivec.reg);
    SYNC_PRINTK("%p dsp_interrupt_polarity:      %x\n", &pvdsp->dsp_interrupt_polarity, pvdsp->dsp_interrupt_polarity.reg);
    SYNC_PRINTK("%p dspss_host_idle_handshake:   %x\n", &pvdsp->dspss_host_idle_handshake, pvdsp->dspss_host_idle_handshake.reg);
    SYNC_PRINTK("%p dspss_idle_status:           %x\n", &pvdsp->dspss_idle_status, pvdsp->dspss_idle_status.reg);
    SYNC_PRINTK("%p dspss_idle_interrupt:        %x\n", &pvdsp->dspss_idle_interrupt, pvdsp->dspss_idle_interrupt.reg);
    SYNC_PRINTK("%p dspss_priority0_timeperiod:  %x\n", &pvdsp->dspss_priority0_timeperiod, pvdsp->dspss_priority0_timeperiod);
    SYNC_PRINTK("%p dspss_priority1_timeperiod:  %x\n", &pvdsp->dspss_priority1_timeperiod, pvdsp->dspss_priority1_timeperiod);
    SYNC_PRINTK("%p dspss_priority2_timeperiod:  %x\n", &pvdsp->dspss_priority2_timeperiod, pvdsp->dspss_priority2_timeperiod);
    SYNC_PRINTK("%p dspss_priority_level_conf :  %x\n", &pvdsp->dspss_priority_level_conf, pvdsp->dspss_priority_level_conf.reg);
    SYNC_PRINTK("%p dspss_new_priority:          %x\n", &pvdsp->dspss_new_priority, pvdsp->dspss_new_priority.reg);
}
#define DBG_LOADHEX    "load"
#define DBG_RESET      "reset"
#define DBG_UNRESET    "unreset"
#define DBG_UK0SEND    "uk0"
#define DBG_DUMP       "d"
#define DBG_PDUMP      "p"
#define DBG_CHANGE     "c"
#define DBG_TDMREG     "tdmreg"
#define DBG_C55REG     "reg"
#define DBG_MEM        "mem"
#define DBG_MCSPDMA    "dma"
#define DBG_TESTSAMPLE "sample"
#define DBG_STAT       "stat"
#define SKIP_SPACE(a)    while(*(a) && (*(a) == ' ' || *(a) == '\t')) (a)++
#define SKIP_UNTIL_SPACE(a) while(*(a) && *(a) != ' ' && *(a) != '\t') (a)++

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void dump_memory(unsigned int addr, unsigned int hostaddr, unsigned int words, unsigned int esize) {
    unsigned int tab = 0, i;
    if((esize == 0) || (esize == 3) || (esize > 4)) {
        esize = 1;
    }
    hostaddr &= ~(1 << (esize -1));
    for(i = 0; i < words; i++) {
        if(tab == 0) {
            if((esize == 1) && (addr == hostaddr)) {
                printk("\n%08x:", hostaddr);
            } else {
                printk("\n%08x(%08x):", addr, hostaddr);
            }
        }
        switch(esize) {
            case 1:  printk(" %02x", *((unsigned char *)(hostaddr))); break;
            case 2:  printk(" %04x", *((unsigned short *)(hostaddr))); break;
            case 4:  printk(" %08x", *((unsigned int *)(hostaddr))); break;
        }
        hostaddr += esize, tab++, addr++;
        if(tab == 24 / esize) tab = 0;
    }
    printk("\n");
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void cmdlineparse(char *cmdline, void *_pc55x) {
    int param, addr, words;
    struct _c55x_privstruct *pc55x = (struct _c55x_privstruct *)_pc55x;
    char *p = cmdline;

    if(strstr(p, DBG_LOADHEX) == p) {
        pc55x->MipsC55Interface.pDebugBox = NULL;
        if(pc55x->irq & 0x2){
            pc55x->irq &= ~0x2;
            disable_irq(IRQ_C55_DSP);
        }
        c55_unreset(0);
        c55_tdminit(0);
        mdelay(10);
        c55_tdminit(1);
        if((pc55x->irq & 0x2) == 0){
            pc55x->irq |= 0x2;
            enable_irq(IRQ_C55_DSP);
        }
        pc55x->init = c55_load_pending;
        if(c55_load(pc55x, "/var/c55fw.hex", pc55x->virt_pageoffset, pc55x->c55addr, (int *)(void *)&pc55x->init) == 0) {
            C55_DEBUG(LOAD, "c55x load success\n");
        }
    } else if(strstr(p, DBG_UNRESET) == p) {
        LOCK();
        pc55x->init  = c55_activate_pending;
        pc55x->retry = 0;
        pc55x->MipsC55Interface.pDebugBox = NULL;
        c55_unreset(1);
        UNLOCK();
        if((pc55x->irq & 0x2) == 0){
            pc55x->irq |= 0x2;
            enable_irq(IRQ_C55_DSP);
        }
        C55_DEBUG(LOAD, "c55x unreset\n");
    } else if(strstr(p, DBG_RESET) == p) {
        LOCK();
        pc55x->init = c55_initial;
        pc55x->MipsC55Interface.pDebugBox = NULL;
        if(pc55x->irq & 0x2){
            pc55x->irq &= ~0x2;
            disable_irq(IRQ_C55_DSP);
        }
        c55_unreset(0);
        UNLOCK();
        C55_DEBUG(LOAD, "c55x reset\n");
    } else if(strstr(p, DBG_MCSPDMA) == p) {
        mcsptdm_debug("MCSPDMA:");
        dsp_checkhw();
    } else if(strstr(p, DBG_UK0SEND) == p) {
        p += sizeof(DBG_UK0SEND) - 1;
        param = -1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &param);
        C55_DEBUG(LOAD, "c55x uk0 %d %d\n", param, pc55x->init);
        if((param != -1) && (pc55x->init == c55_ready)) {
            unsigned short pparam = (unsigned short)param;
            c55_writeMessageBox(pc55x->MipsC55Interface.pSendMesgBox, MIPS_UK0TEST, &pparam, sizeof(pparam) / sizeof(short));
            pc55x->uk0testmode = pparam;
        }
    } else if(strstr(p, DBG_TDMREG) == p) {
        unsigned int val      = (unsigned int)-1;
        int reg = -1;
        p += sizeof(DBG_TDMREG) - 1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
        if((reg >= 0) && (reg <= (int)sizeof(struct _TDM))  && (val != (unsigned int)-1)) {
            volatile unsigned int *tdmaddr = (unsigned int *)((unsigned int)TDM_BASE + (reg & ~0x3));
            *tdmaddr = val;
            printk("set tdmreg %p set to %x(want: %x)\n", tdmaddr, *tdmaddr, val);
        }
    } else if(strstr(p, DBG_C55REG) == p) {
            unsigned int val      = (unsigned int)-1;
            int reg = -1;
            p += sizeof(DBG_C55REG) - 1;
            SKIP_SPACE(p); if(*p) sscanf(p, "%x", &reg); SKIP_UNTIL_SPACE(p);
            SKIP_SPACE(p); if(*p) sscanf(p, "%x", &val);
            if((reg >= 0) && (reg <= (int)sizeof(struct _vdsp_registers))  && (val != (unsigned int)-1)) {
                volatile unsigned int *vdspaddr = (unsigned int *)((unsigned int)VDSP_REGISTER_BASE + (reg & ~0x3));
                *vdspaddr = val;
                printk("set vdspreg %p set to %x(want: %x)\n", vdspaddr, *vdspaddr, val);
            } else {
                LOCK();
                print_c55register(NULL);
                UNLOCK();
            }
    } else if(strstr(p, DBG_MEM) == p) {
        p += sizeof(DBG_MEM) - 1;
        addr = -1;
        words = 8;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &words);
        if(addr != -1) {
            LOCK();
            dump_memory(addr, addr, words, 1);
            UNLOCK();
        }
    } else if(strstr(p, DBG_PDUMP) == p) {
        p += sizeof(DBG_PDUMP) - 1;
        addr = -1;
        words = 8;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &words);
        if((addr >= 0) && (addr < ((1 << 24)))){
            LOCK();
            dump_memory(addr, pc55x->virt_pageoffset + addr - CE3_C55_STARTADDRESS, words, 1);
            UNLOCK();
        }
    } else if(strstr(p, DBG_DUMP) == p) {
        p += sizeof(DBG_DUMP) - 1;
        addr = -1;
        words = 8;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &words);
        if((addr >= 0) && (addr < MAX_C55_MEMORY) && (pc55x->init == c55_ready)) {
            LOCK();
            dump_memory(addr, pc55x->c55addr + (addr * 2), words, 2);
            UNLOCK();
        }
    } else if(strstr(p, DBG_CHANGE) == p) {
        p += sizeof(DBG_CHANGE) - 1;
        addr = -1;
        words = -1;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &addr);SKIP_UNTIL_SPACE(p);
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &words);
        if((addr >= 0) && (addr < MAX_C55_MEMORY) && (words != -1)){
            unsigned int haddr = pc55x->c55addr + (addr * 2);
            LOCK();
            *((volatile unsigned short *)(haddr)) = words;
            printk(" %x -> %04x (%04x)", haddr, *((volatile unsigned short *)(haddr)), words);
            UNLOCK();
        } else {
            *((volatile unsigned char *)(addr)) = words;
        }
#if defined(PCMLINK_DUMP)
    } else if(strstr(p, DBG_TESTSAMPLE) == p) {
        p += sizeof(DBG_TESTSAMPLE) - 1;
        param = 0;
        SKIP_SPACE(p); if(*p) sscanf(p, "%x", &param);SKIP_UNTIL_SPACE(p);
        param = pcmlink_sampleload(pc55x, "/var/sample.pcm", 64, NULL, param, sample_parsed);
        printk("read samples %d\n", param);
#endif/*--- #if defined(PCMLINK_DUMP) ---*/
#if defined(C55_STAT)
    } else if(strstr(p, DBG_STAT) == p) {
        c55_disp_statistic(&pc55x->stat);
#endif/*--- #if defined(C55_STAT) ---*/
    } else {
        C55_DEBUG(LOAD, "option are %s (/var/c55fw.hex), %s, %s, %s <param>\n", DBG_LOADHEX, DBG_RESET, DBG_UNRESET, DBG_UK0SEND );
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static char *GetErrorText( enum e_load_error error ) {
    char *text="unknown error";
    switch(error){
        case LOAD_ERROR_NONE:
            text="success"; break;
        case LOAD_ERROR_INVALID_FILE:
            text="invalid or corrupt file"; break;
        case LOAD_ERROR_INVALID_CMD:
            text="unknown command character"; break;
        case LOAD_ERROR_INVALID_ADDR_FMT:
            text="valid address from 000000 to FFFFFF"; break;
        case LOAD_ERROR_INVALID_VALUE:
            text="only occurs in verification with memory content (disabled)"; break;
    }
    return text;
}

#if defined(C55_STAT)
/*--------------------------------------------------------------------------------*\
 * alles wurde gelesen
\*--------------------------------------------------------------------------------*/
static void c55_statistic(struct _c55stat *pstat, unsigned long ready_cycle){
    unsigned long latency, latest_cycle;

    if((pstat->rxtrigger == 0) || (pstat->txtrigger == 0)) {
        return;
    }
    pstat->trigger++;
    latency                  = TIME_DIFF(pstat->rxtrigger, pstat->txtrigger);
    if(latency > 0xFFFFFFFFUL / 2) {
        latency              = TIME_DIFF(pstat->txtrigger, pstat->rxtrigger);
        latest_cycle         = pstat->rxtrigger;
        pstat->rxfirst       = 1;
    } else {
        pstat->rxfirst       = 0;
        latest_cycle         = pstat->txtrigger;
    }
    pstat->max_rxtx_trigger_latency  = MAX(pstat->max_rxtx_trigger_latency, latency);
    pstat->sum_rxtx_trigger_latency += CLK_TO_USEC(latency);

    latency                             = TIME_DIFF(pstat->completetrigger, latest_cycle);
    pstat->max_completetrigger_latency  = MAX(pstat->max_completetrigger_latency, latency);
    pstat->sum_completetrigger_latency += CLK_TO_USEC(latency);

    latency                          = TIME_DIFF(ready_cycle, latest_cycle);
    pstat->max_readytrigger_latency  = MAX(pstat->max_readytrigger_latency, latency);
    pstat->sum_readytrigger_latency += CLK_TO_USEC(latency);

}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void c55_disp_statistic(struct _c55stat *pstat){

    if((pstat->trigger == 0) || (pstat->rxtrigger == 0) || (pstat->txtrigger == 0)) {
        return;
    }
    avm_DebugPrintf("\n");
    avm_DebugPrintf("Messure-Time %d sec (%x %x %x)\n", pstat->trigger / 125,
            pstat->rxtrigger, pstat->txtrigger, pstat->completetrigger);
    avm_DebugPrintf("max latency between C55-%cx-Trigger until complete-ready %lu usec\n", pstat->rxfirst ? 'R' : 'T',
                                                                                           CLK_TO_USEC(pstat->max_readytrigger_latency));
    avm_DebugPrintf("avg latency between %cx-Trigger until complete-ready %lu usec\n", pstat->rxfirst ? 'R' : 'T',
                                                                                       pstat->sum_readytrigger_latency / pstat->trigger);
    avm_DebugPrintf("max latency between C55-%cx-Trigger and c55-%cx-Trigger %lu usec\n", pstat->rxfirst ? 'R' : 'T',
                                                                                          pstat->rxfirst ? 'T' : 'R',
                                                                                          CLK_TO_USEC(pstat->max_rxtx_trigger_latency));
    avm_DebugPrintf("avg latency between C55-%cx-Trigger and c55-%cx-Trigger %lu usec\n", pstat->rxfirst ? 'R' : 'T',
                                                                                          pstat->rxfirst ? 'T' : 'R',
                                                                                          pstat->sum_rxtx_trigger_latency / pstat->trigger);
    avm_DebugPrintf("max latency between C55-%cx-Trigger and c55-COMPLETE-Trigger %lu usec\n", pstat->rxfirst ? 'R' : 'T',
                                                                                               CLK_TO_USEC(pstat->max_completetrigger_latency));
    avm_DebugPrintf("avg latency between C55-%cx-Trigger and c55-COMPLETE-Trigger %lu usec\n", pstat->rxfirst ? 'R' : 'T',
                                                                                               pstat->sum_completetrigger_latency / pstat->trigger);
    avm_DebugPrintf("\n");
    pstat-> trigger                     = 0;
    pstat-> max_rxtx_trigger_latency    = 0;
    pstat-> sum_rxtx_trigger_latency    = 0;
    pstat-> max_completetrigger_latency = 0;
    pstat-> sum_completetrigger_latency = 0;
    pstat-> max_readytrigger_latency    = 0;
    pstat-> sum_readytrigger_latency    = 0;
}
#endif/*--- #if defined(C55_STAT) ---*/
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned long CacheLoad(struct _cache_status *pcache, unsigned long addr) {
    addr = addr & (~3);
    if( addr!=pcache->caddr ) {
        if( pcache->caddr ) {
            *((unsigned long *)pcache->caddr) = pcache->cval;
            if(*((volatile unsigned long *)pcache->caddr) != pcache->cval){
                C55_ERROR(LOAD, "<E %08lx %08lx != %08lx>\n", pcache->caddr, *((volatile unsigned long *)pcache->caddr), pcache->cval);
            }
        }
        pcache->caddr = addr;
        if( pcache->caddr )
            pcache->cval = *((unsigned long *)pcache->caddr);
    }
    if((pcache->min_caddr == 0) || (pcache->min_caddr > addr)) {
        pcache->min_caddr = addr;
    }
    if(pcache->max_caddr < addr) {
        pcache->max_caddr = addr;
    }
    return pcache->cval;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void CacheFlush(struct _cache_status *pcache) {
    if(pcache->emulate) {
        return;
    }
    if(pcache->caddr) {
        *((unsigned long *)pcache->caddr) = pcache->cval;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void CacheWriteByte(struct _cache_status *pcache, unsigned long addr, int byte) {
    if(pcache->emulate == 0) {
        int shift = (3-(addr & 0x00000003))<<3;
        pcache->cval = CacheLoad(pcache, addr);
        pcache->cval &= ~(0xff<<shift);
        pcache->cval |= (byte & 0xff)<<shift;
        return;
    }
    if((pcache->min_caddr == 0) || (pcache->min_caddr > addr)) {
        pcache->min_caddr = addr;
    }
    if(pcache->max_caddr < addr) {
        pcache->max_caddr = addr;
    }
}
/*--------------------------------------------------------------------------------*\
 * ermoeglicht es den C55 schon vorher aus dem Reset zu holen
 * um die C55 Datenbereiche initial zu setzen
 * replace: 0 in infinite-Mode
 *   sonst Vektorstartcontents
 * Rueckgabe: val: echter Vektorstartcontents
\*--------------------------------------------------------------------------------*/
static unsigned int c55_setinfinite_loopmode(unsigned int virt_pageoffset, unsigned int replace) {
    struct _vdsp_registers *pvdsp =  (struct _vdsp_registers *)VDSP_REGISTER_BASE;
    struct _cache_status pcache;
    unsigned char *bytep = (unsigned char *)(C55_VECTOR_TABLE + (virt_pageoffset) - CE3_C55_STARTADDRESS);   /*--- Vectortable ---*/
    unsigned int check = replace;
    LOCK();

    c55_unreset(0); /*--- c55 aus powerdown holen aber im Reset lassen ---*/
    memset(&pcache, 0, sizeof(pcache));
    if(replace == 0) {
        /*--- in infinite-mode ---*/
        replace = CacheLoad(&pcache, (unsigned long)bytep);
        CacheWriteByte(&pcache, (unsigned long)bytep++, 0xCA);
        CacheWriteByte(&pcache, (unsigned long)bytep++, C55_STOP_FUNCTION >> 16);
        CacheWriteByte(&pcache, (unsigned long)bytep++, C55_STOP_FUNCTION >> 8);
        CacheWriteByte(&pcache, (unsigned long)bytep++, C55_STOP_FUNCTION >> 0);
        C55_DEBUG(LOAD, "c55_setinfinite_loopmode: %p ->infinite (backup:%x)\n", bytep - 4, replace);
    } else {
        C55_DEBUG(LOAD, "c55_setinfinite_loopmode: %p -> go %x\n", bytep, replace);
        CacheLoad(&pcache, (unsigned long)bytep);
        pcache.cval = replace;
    }
    CacheFlush(&pcache);
    udelay(10);
    c55_unreset(1);
    udelay(10);
    pvdsp->uma_boundary_status.reg = 0x700;
    mdelay(10); /*--- etwas laenger warten, da sonst Datenraum des C55 noch nicht ansprechbar ---*/
    if(check == 0) {
        /*--- hier testen ob C55 wirklich stop-code-Fkt. angesprungen (C55 setzt in tStop-Fkt. Magic-Word auf 0x1234): ---*/
        struct _c55x_privstruct *pc55x = &c55x_priv;
        sMipsInterface *pC55xInterf;
        pC55xInterf = (sMipsInterface *) pc55x->c55xInterfaceAddr;
        if(pC55xInterf->magicword != C55_STOP_FUNCTION_MAGIC) {
            C55_ERROR(LOAD, "magic =%lx is not set to %x from c55\n", pC55xInterf->magicword, C55_STOP_FUNCTION_MAGIC);
        }
    }
    UNLOCK();
    return replace;
}
/*--------------------------------------------------------------------------------*\
 * wenn virt_pageoffset == 0: Returnwert ist die Groesse der Firmware (groesser 0!)
 * wenn virt_pageoffset == 0xFFFFFFFF Lade Data
\*--------------------------------------------------------------------------------*/
static int c55_load(struct _c55x_privstruct *pc55x, char *hexfile, unsigned int virt_pageoffset, unsigned int virt_pagedataoffset, int *state){
    struct file *fp;
    mm_segment_t oldfs;
    enum e_load_error error = LOAD_ERROR_NONE;
    enum e_load_stat status = LOAD_INIT;
    unsigned long sect_addr = 0;
    unsigned char *bytep = NULL;
    struct _cache_status cache;
    int digits = 0, datamode = 0;
    unsigned int val = 0;

    memset(&cache, 0, sizeof(cache));
    cache.emulate = !virt_pageoffset;
    if(virt_pageoffset == 0xFFFFFFFF) {
        datamode = 1;
    }
    C55_DEBUG( LOAD, "%s pageaddr=%x %s\n", __func__, virt_pageoffset, datamode ? "DATA" : "");
    fp = filp_open(hexfile, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        C55_ERROR(LOAD, "[%s] failed: could not open file '%s'\n", __func__, hexfile);
        return -1;
    }
    /* Lesezugriff auf File(system) erlaubt? */
    if (fp->f_op->read == NULL) {
        C55_ERROR(LOAD, "[%s] failed: could not read file '%s'\n", __func__, hexfile);
        filp_close(fp, NULL);
        return -1;
    }
    /* Disable parameter checking */
    oldfs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an lesen */
    fp->f_pos = 0;
    status = LOAD_INIT;
    for(;;) {
        unsigned char c;
        if(fp->f_op->read(fp, &c, 1, &fp->f_pos) == 0) {
            break;
        }
        switch(status) {
            case LOAD_INIT:
                if(c != 2) {
                    error = LOAD_ERROR_INVALID_FILE;
                } else {
                    status=LOAD_START;
                }
                break;
            case LOAD_START:
                if(c == '$') {
                    status=LOAD_CMD;
                }
                break;
            case LOAD_CMD:
                val=digits=0;
                if(c == 'A') {
                    status    = LOAD_SECTION_ADDR;
                    sect_addr = 0;
                } else {
                    error = LOAD_ERROR_INVALID_CMD;
                    C55_ERROR(LOAD, "[%s]ERROR unknown cmd '%c'\n", __func__, c);
                }
                break;
            case LOAD_SECTION_ADDR:
                if(IS_HEXCHAR(c)) {
                    val = (val<<4) | char2hex(c);
                    digits++;
                } else {
                    if( digits > 6 || c!=',' ) {
                        error = LOAD_ERROR_INVALID_ADDR_FMT;
                        C55_ERROR(LOAD, "[%s] load error %d '%c'\n", __func__, digits, c);
                    } else {
                        sect_addr = val & 0x00FFFFFF;
                        /*--- if(sect_addr == C55_VECTOR_TABLE) { ---*/
                        /*---     ResetIdx = 0; ---*/
                        /*---     status   = SAVE_RESET_P; ---*/
                        /*--- } else  ---*/
                        if(sect_addr >= MAX_C55_MEMORY_ADDR) {
                            bytep = (unsigned char *)(sect_addr + virt_pageoffset - CE3_C55_STARTADDRESS/*c55addr*/);
                            status = LOAD_SECTION_P;
                            if(datamode == 0) {
                                C55_DEBUG(LOAD, "[%s]p_section @ %lx: %p\n", __func__, sect_addr, bytep);
                            }
                        } else {
                            bytep = (unsigned char *)(sect_addr + virt_pagedataoffset);
                            status=LOAD_SECTION_D;
                            if(datamode == 1) {
                                C55_DEBUG(LOAD, "[%s]d_section @ %lx: %p\n", __func__, sect_addr, bytep);
                            }
                        }
                    }
                    val=digits=0;
                }
                break;
            case LOAD_SECTION_P:
            case LOAD_SECTION_D:
                if( IS_HEXCHAR(c) ) {
                    val = (val << 4) | char2hex(c);
                    digits++;
                } else {
                    if(digits == 2) {
                        unsigned long addr = (unsigned long)(bytep++);
                        if((status == LOAD_SECTION_P) && (datamode == 0)) {
                            CacheWriteByte(&cache, addr, val);
                        } else if((status == LOAD_SECTION_D) && (datamode == 1)) {
                            CacheWriteByte(&cache, addr, val);
                        }
                    }
                    if(c == '$') {
                        status = LOAD_CMD;
                    } else if(c == 3) {
                        status = LOAD_END;
                    }
                    val = digits = 0;
                }
                break;
            case LOAD_END:
                C55_ERROR(LOAD, "[%s]WARNING: end code 3 not at EOF detected\n", __func__);
                break;
        }
        /* stop on error */
        if( error != LOAD_ERROR_NONE ) {
            break;
        }
    }
    CacheFlush(&cache);
    set_fs(oldfs);
    filp_close(fp, NULL);
    if(error) {
        C55_ERROR(LOAD, "[%s] load error %d [%s]\n", __func__, error, GetErrorText(error));
    } else if((cache.emulate == 0) && (datamode == 0)) {
        unsigned saved_opcode;
        pc55x->text_checksum = c55_checksum(pc55x->virt_pageaddr, pc55x->c55codelen);
        __printk(KERN_INFO"\n[pcmlink]c55: simple checksum: %lX\n", pc55x->text_checksum);
        saved_opcode = c55_setinfinite_loopmode(virt_pageoffset, 0);
        memset((void *)virt_pagedataoffset, 0, MAX_C55_MEMORY); /*--- C55-Speicher komplett loeschen ---*/
        c55_load(pc55x, hexfile, 0xFFFFFFFF, virt_pagedataoffset, NULL);  /*--- und nun noch Daten in den C55-Speicher (cinit geht nur bis 0x4000 ?)  ---*/
        {
        LOCK();
        if(state) *state = c55_activate_pending; /*--- gelockt, damit wir irq nicht verlieren ---*/
        c55_setinfinite_loopmode(virt_pageoffset, saved_opcode);
        UNLOCK();
        }
    }
    return virt_pageoffset ? error : (cache.max_caddr - cache.min_caddr) + 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t c55_isr(int irq __attribute__((unused)), void *handle) {
    struct _c55x_privstruct *pc55x = (struct _c55x_privstruct *) handle;
    int handled = 1;

    /*--- printk("IRQ: %d state=%d!\n", irq, pc55x->init); ---*/
    if(pc55x->init == c55_activate_pending) {
        sMipsInterface *pC55xInterf;
        /*--- Speicherbereiche des C55 anmelden ---*/
        pC55xInterf = (sMipsInterface *) pc55x->c55xInterfaceAddr;
        if((pC55xInterf->magicword       != C55_MAGICWORD) ||
            (pC55xInterf->pDebugBox      == NULL) || ((unsigned int)pC55xInterf->pDebugBox      >= (MAX_C55_MEMORY_ADDR >> 1)) ||
            (pC55xInterf->pRecvMesgBox   == NULL) || ((unsigned int)pC55xInterf->pRecvMesgBox   >= (MAX_C55_MEMORY_ADDR >> 1)) ||
            (pC55xInterf->pSendMesgBox   == NULL) || ((unsigned int)pC55xInterf->pSendMesgBox   >= (MAX_C55_MEMORY_ADDR >> 1)) ||
            (pC55xInterf->pFPGASharedMem == NULL) || ((unsigned int)pC55xInterf->pFPGASharedMem >= (MAX_C55_MEMORY_ADDR >> 1))
            ) {
            if(pc55x->retry++ < 10) {
                C55_ERROR(LOAD, "[pcmlink]c55_isr: magic-error on start %lx -> retry(%02d)\n", pC55xInterf->magicword, pc55x->retry);
                c55_unreset(0);
                return IRQ_RETVAL(handled);
            }
            c55_unreset(0);
            PANIC("\n[pcmlink]Couldn't start c55-fw checksum %lX\n", c55_checksum(pc55x->virt_pageaddr, pc55x->c55codelen));
            return IRQ_RETVAL(handled);
        }
        C55_DEBUG(LOAD, "c55-addr=%lx start=%p\n", pc55x->c55addr, pC55xInterf);
        C55_DEBUG(LOAD, "\n[pcmlink]c55_isr: d=%p r=%p s=%p m=%p\n", pC55xInterf->pDebugBox,
                                                   pC55xInterf->pRecvMesgBox,
                                                   pC55xInterf->pSendMesgBox,
                                                   pC55xInterf->pFPGASharedMem);
        pc55x->MipsC55Interface.pDebugBox      = (struct _c55pipe *)(pc55x->c55addr + ((unsigned long)pC55xInterf->pDebugBox << 1));
        pc55x->MipsC55Interface.pRecvMesgBox   = (struct _c55pipe *)(pc55x->c55addr + ((unsigned long)pC55xInterf->pRecvMesgBox << 1));
        pc55x->MipsC55Interface.pSendMesgBox   = (struct _c55pipe *)(pc55x->c55addr + ((unsigned long)pC55xInterf->pSendMesgBox << 1));
        pc55x->MipsC55Interface.pFPGASharedMem = (struct _pcmlink_dsp_mips *)(pc55x->c55addr + ((unsigned long)pC55xInterf->pFPGASharedMem << 1));
        c55pipe_init(pc55x->MipsC55Interface.pDebugBox, 0, (unsigned short *)pc55x->c55addr);
        c55pipe_init(pc55x->MipsC55Interface.pRecvMesgBox, 0, (unsigned short *)pc55x->c55addr);
        c55pipe_init(pc55x->MipsC55Interface.pSendMesgBox, 0, (unsigned short *)pc55x->c55addr);

        C55_DEBUG(LOAD, "dbgpipe: %p c55_buf=%p host_buf=%p size=%x rd=%x wd=%x\n", pc55x->MipsC55Interface.pDebugBox,
                                                       pc55x->MipsC55Interface.pDebugBox->c55_buf,
                                                       pc55x->MipsC55Interface.pDebugBox->mips_buf,
                                                       pc55x->MipsC55Interface.pDebugBox->size,
                                                       pc55x->MipsC55Interface.pDebugBox->read_idx,
                                                       pc55x->MipsC55Interface.pDebugBox->write_idx);
        C55_DEBUG(LOAD, "rcvpipe: %p c55_buf=%p host_buf=%p size=%x rd=%x wd=%x\n", pc55x->MipsC55Interface.pRecvMesgBox,
                                                       pc55x->MipsC55Interface.pRecvMesgBox->c55_buf,
                                                       pc55x->MipsC55Interface.pRecvMesgBox->mips_buf,
                                                       pc55x->MipsC55Interface.pRecvMesgBox->size,
                                                       pc55x->MipsC55Interface.pRecvMesgBox->read_idx,
                                                       pc55x->MipsC55Interface.pRecvMesgBox->write_idx);
        C55_DEBUG(LOAD, "sendpipe: %p c55_buf=%p host_buf=%p size=%x rd=%x wd=%x\n", pc55x->MipsC55Interface.pSendMesgBox,
                                                       pc55x->MipsC55Interface.pSendMesgBox->c55_buf,
                                                       pc55x->MipsC55Interface.pSendMesgBox->mips_buf,
                                                       pc55x->MipsC55Interface.pSendMesgBox->size,
                                                       pc55x->MipsC55Interface.pSendMesgBox->read_idx,
                                                       pc55x->MipsC55Interface.pSendMesgBox->write_idx);
        C55_DEBUG(LOAD, "tdmsharedmem: %p timeslots: %d DMA Rx %p %p Tx %p %p UlChan %p\n", pc55x->MipsC55Interface.pFPGASharedMem,
                                                     pc55x->MipsC55Interface.pFPGASharedMem->TimeSlots,
                                                     pc55x->MipsC55Interface.pFPGASharedMem->RxDMABuffer.pDMASlots[0],
                                                     pc55x->MipsC55Interface.pFPGASharedMem->RxDMABuffer.pDMASlots[1],
                                                     pc55x->MipsC55Interface.pFPGASharedMem->TxDMABuffer.pDMASlots[0],
                                                     pc55x->MipsC55Interface.pFPGASharedMem->TxDMABuffer.pDMASlots[1],
                                                     pc55x->MipsC55Interface.pFPGASharedMem->UlChanToCodecChan);

        pc55x->irqCount = 0;
        pc55x->init = c55_ready;
    }
    pc55x->irqCount++;
    if(pc55x->init == c55_ready) {
        c55_readMessageBox(pc55x);
    } else {
        printk(KERN_ERR"[pcmlink]c55:unhandled IRQ: state=%d cnt=%d\n", pc55x->init, pc55x->irqCount);
    }
    return IRQ_RETVAL(handled);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void c55xexit(void){
#if defined(C55_MEMORY_RESERVED)
    struct _c55x_privstruct *pc55x = &c55x_priv;
    sMipsInterface *pC55xInterf = (sMipsInterface *) pc55x->c55xInterfaceAddr;
    int timeout = 100;

    LOCK();
    if(pc55x->irq & 0x2){
        pc55x->irq &= ~0x2;
        disable_irq(IRQ_C55_DSP);
    }
    /*--- veranlasse, dass C55 stoppt und C55-I-Cache flushed:---*/
    pC55xInterf->magicword  = 0;
    while(timeout-- && (pC55xInterf->magicword == 0)) {
        mdelay(10);
    }
    __printk(KERN_INFO"[%s] context=%lx (countdown %d)\n", __func__, pC55xInterf->magicword, timeout);   
    pc55x->MipsC55Interface.pDebugBox = NULL;
    pc55x->init = c55_initial;
    VDSP_FREE_CACHABLE_AREAS();
    c55_tdminit(0);
    UNLOCK();
    C55_DEBUG(LOAD, "[%s]\n",__FUNCTION__);
#endif/*--- #if defined(C55_MEMORY_RESERVED) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int c55xinit(char *hexfile){
#if defined(C55_MEMORY_RESERVED)
    unsigned int timeout = 0;
    unsigned long checksum = 0;
    struct _c55x_privstruct *pc55x = &c55x_priv;

    pc55x->MipsC55Interface.pDebugBox = NULL;
    c55_unreset(0);
    c55_tdminit(1);

    if((pc55x->irq & 0x2) == 0){
        pc55x->irq |= 0x2;
        enable_irq(IRQ_C55_DSP);
    }
    for(;;) {
        if(pc55x->init == c55_ready) {
            break;
        }
        if(timeout) {
            int countdown = 100;
            sMipsInterface *pC55xInterf = (sMipsInterface *) pc55x->c55xInterfaceAddr;
            print_c55register("c55xsharedmem: retry");
            /*--- veranlasse, dass C55 stoppt und C55-I-Cache flushed:---*/
            pC55xInterf->magicword  = 0;
            while(countdown-- && (pC55xInterf->magicword == 0)) {
                mdelay(10);
            }
            printk(KERN_INFO"[%s] context=%lx (countdown %d)\n", __func__, pC55xInterf->magicword, countdown);   
        }
        pc55x->retry = 0;
        pc55x->init = c55_load_pending;
        c55_load(pc55x, hexfile, pc55x->virt_pageoffset, pc55x->c55addr, (int *)(void *)&pc55x->init);
        checksum = c55_checksum(pc55x->virt_pageaddr, pc55x->c55codelen);
        if(checksum != pc55x->text_checksum) {
            C55_ERROR(LOAD, "\n[pcmlink]c55: simple checksum: %lX != %lX\n", pc55x->text_checksum, checksum);
        }
        if(timeout++ >= 10) {
            c55xmainexit();
            return -EBADE;
        }
        set_current_state(TASK_UNINTERRUPTIBLE);
        schedule_timeout(HZ / 5);
    }
    C55_DEBUG(LOAD, "c55 loaded virt pageaddr %lx checksum %lx\n", pc55x->virt_pageoffset, pc55x->text_checksum);
    return 0;
#else /*--- #if defined(C55_MEMORY_RESERVED) ---*/
    C55_ERROR( LOAD, "no CONFIG_xxx_C55_MEMORY defined, that means no memory for c55 reserved\n");
    return -EBUSY;
#endif /*--- #else  ---*//*--- #if defined(C55_MEMORY_RESERVED) ---*/
}
/*--------------------------------------------------------------------------------*\
 * @param pMesgBox  pointer to c55 messagebox.
 * @param id        Id of the message
 * @param pData     pointer of message data. Could be NULL!
 * @param dataSize  size (in words) of the data.
 * @return          0 on success, otherwise errorCode
\*--------------------------------------------------------------------------------*/
static int c55_writeMessageBox(struct _c55pipe *sendpipe, eMessageID id, void *pData, unsigned short dataSize) {
    sMessageHeader MesgHeader;
    unsigned short mesgSize= sizeof(sMessageHeader) / sizeof(short) + dataSize;
    static int full;
    int ret = 0;
    if( dataSize && pData == NULL) {
        C55_ERROR( MSGB, "%s: invalid param\n", __func__);
        return -1;
    }
    MesgHeader.id     = id;
    MesgHeader.length = mesgSize;
    {
    LOCK();
    if(c55pipe_free(sendpipe) >= mesgSize) {
        /*--- C55_ERROR( MSGB, "<%d %x %d>\n", c55pipe_free(sendpipe), id, mesgSize); ---*/
        c55pipe_enqueue(sendpipe, (unsigned short *)&MesgHeader, sizeof(MesgHeader) / sizeof(short));
        if(pData) {
            c55pipe_enqueue(sendpipe, (unsigned short *)pData, dataSize);
        }
        UNLOCK();
        full = 0;
    } else {
        UNLOCK();
        if(full == 0) C55_ERROR( MSGB, "%s: pipe full mesgSize %d freesize %d r %d w %d %d\n", __func__, mesgSize, c55pipe_free(sendpipe), sendpipe->read_idx, sendpipe->write_idx, sendpipe->size);
        full = 1;
        ret = -2;
    }
    }
#if 0
    printk("C55 send: %x %x %x %p %p id=%x dataSize=%d %d!\n", sendpipe->read_idx, sendpipe->write_idx, sendpipe->size, sendpipe->c55_buf, sendpipe->mips_buf,
                MesgHeader.id, dataSize,  c55pipe_fill(sendpipe));
#endif
    return ret;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void c55_readMessageBox(struct _c55x_privstruct *pC55xPrivData ) {
    sMessageHeader mipsMesgHeader;
    unsigned short dataSize, CodecChan,  c55ecsize, pollcnt;
    //unsigned long c55ecaddr;
    struct _c55pipe *rcvpipe = pC55xPrivData->MipsC55Interface.pRecvMesgBox;
/*--- static count;     ---*/
    while(c55pipe_fill(rcvpipe)){
        /*--- if(count< 100) printk("actlen = %d\n", c55pipe_fill(rcvpipe)); ---*/
        if(c55pipe_peek(rcvpipe, (unsigned short *)&mipsMesgHeader, sizeof(mipsMesgHeader) / sizeof(short)) == 0) {
            /*--- kein Messagheader empfangen ---*/
            break;
        }
        dataSize = mipsMesgHeader.length;
        if(c55pipe_fill(rcvpipe) < dataSize) {
            /*--- Message noch nicht komplett ---*/
            break;
        }
#if 0
        /*--- if(count++ < 100) ---*/
        printk("C55 rcv: %x %x %x %p %p id=%x dataSize=%d %d!\n", rcvpipe->read_idx, rcvpipe->write_idx, rcvpipe->size, rcvpipe->c55_buf, rcvpipe->mips_buf,
                mipsMesgHeader.id, dataSize,  c55pipe_fill(rcvpipe));
#endif
        c55pipe_dequeue(rcvpipe, NULL, sizeof(mipsMesgHeader) / sizeof(short));
        switch ((eMessageID)mipsMesgHeader.id) {
            case C55_Uninit:
                C55_ERROR(MSGB, "[pcmlink]C55 is uninitialized!\n");
                break;
            case C55_Initialized: {
                c55pipe_dequeue(rcvpipe, NULL, dataSize - (sizeof(mipsMesgHeader) / sizeof(short)));
                pC55xPrivData->pollnormsum = 0;
                C55_DEBUG( MSGB, "C55 is initialized!\n");
                break;
            }
            case C55_MCSPCOMPLETE_TRIGGER:
#if defined(C55_STAT)
                pC55xPrivData->stat.completetrigger = get_cycles();
#endif/*--- #if defined(C55_STAT) ---*/
                if(pC55xPrivData->c55x_completed) {
                    pC55xPrivData->c55x_completed();
                }
#if defined(C55_STAT)
                c55_statistic(&pC55xPrivData->stat, get_cycles());
#endif/*--- #if defined(C55_STAT) ---*/
                dataSize -=  sizeof(mipsMesgHeader) / sizeof(short);
                if(dataSize) {
#define POLL_MESSURE            (125 * 3)   /*--- 3 Sekunden ---*/
                    c55pipe_dequeue(rcvpipe, &pollcnt, 1), dataSize -= 1;
                    /*--- C55-CPU-Last mitteln ---*/
                    if((pC55xPrivData->pollnormsum < POLL_MESSURE) && (pC55xPrivData->irqCount > 10)) {
                        /*--- Normwert ermitteln ---*/
                        pC55xPrivData->pollnormsum++;
                        pC55xPrivData->pollnorm += pollcnt;
                        pC55xPrivData->peakpoll =  (unsigned int)-1;
                    } else if(pC55xPrivData->pollsum < POLL_MESSURE) {
                        pC55xPrivData->pollsum++;
                        pC55xPrivData->poll += pollcnt;
                        if(pC55xPrivData->peakpoll > pollcnt) {
                            pC55xPrivData->peakpoll = pollcnt;
                        }
                    } else if(pC55xPrivData->pollnormsum) {
                        unsigned int idlepercent, runpercent;
                        idlepercent  = (pC55xPrivData->poll * 100 ) / pC55xPrivData->pollnorm;
                        idlepercent = idlepercent > 100 ? 100 : idlepercent;
                        runpercent = 100 - idlepercent;
                        idlepercent = (pC55xPrivData->peakpoll * POLL_MESSURE * 100 ) / pC55xPrivData->pollnorm;
                        idlepercent = idlepercent > 100 ? 100 : idlepercent;
                        pC55xPrivData->peakrunpercent =100 - idlepercent;
                        /*--- printk("[%d %% peak %d %% poll %d(%d) norm %d]", pC55xPrivData->runpercent, pC55xPrivData->peakrunpercent, pC55xPrivData->poll, pC55xPrivData->peakpoll, pC55xPrivData->pollnorm); ---*/
                        if(pC55xPrivData->runpercent != runpercent) {
#if defined(CONFIG_AVM_POWER)
                            PowerManagmentRessourceInfo(powerdevice_vdsp_loadrate, runpercent);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
                            pC55xPrivData->runpercent     = runpercent;
                        }
                        pC55xPrivData->pollsum  = 0;
                        pC55xPrivData->poll     = 0;
                        pC55xPrivData->peakpoll = (unsigned int)-1;
                    }
                    if(dataSize) c55pipe_dequeue(rcvpipe, NULL, dataSize);
                    if(pC55xPrivData->suspend_demand != pC55xPrivData->suspend) {
                        int ret = c55_writeMessageBox(pC55xPrivData->MipsC55Interface.pSendMesgBox, pC55xPrivData->suspend_demand ? MIPS_SUSPEND: MIPS_RESUME, NULL, 0);
                        if(ret == 0) {
                            pC55xPrivData->suspend = pC55xPrivData->suspend_demand;
                        }
                    }
                }
                break;
            case C55_MCSPRXTEST_TRIGGER:
#if defined(C55_STAT)
                pC55xPrivData->stat.rxtrigger = get_cycles() | 1;
#endif/*--- #if defined(C55_STAT) ---*/
                break;
            case C55_MCSPTXTEST_TRIGGER:
#if defined(C55_STAT)
                pC55xPrivData->stat.txtrigger = get_cycles() | 1;
#endif/*--- #if defined(C55_STAT) ---*/
                break;
            case C55_MCSPECSTAT_TRIGGER:
                dataSize -=  sizeof(mipsMesgHeader) / sizeof(short);
                if(dataSize >= 6) {
					unsigned short		bDSPIsC55;
					unsigned short		bDSPIsBigEndian;
					unsigned short		ecAdrLo;	
					unsigned short		ecAdrHi;	
                    c55pipe_dequeue(rcvpipe, &ecAdrLo, 			1);
                    c55pipe_dequeue(rcvpipe, &ecAdrHi, 			1);
                    c55pipe_dequeue(rcvpipe, &CodecChan, 		1);
                    c55pipe_dequeue(rcvpipe, &c55ecsize,		1);
                    c55pipe_dequeue(rcvpipe, &bDSPIsC55, 		1);
                    c55pipe_dequeue(rcvpipe, &bDSPIsBigEndian, 	1);
                    dataSize -=6;
                    
#					if MIPS_OUTPUT_FILTER_COEFS_C55
					{		
    					unsigned long		pEC_C55_src_us	= (unsigned long)CombineHiLoTo32Bit( ecAdrLo, ecAdrHi );
    					unsigned short *	pEC_DSP_src_us	= (unsigned short *)c55xtohostaddr( pEC_C55_src_us, 0 );
	                    PrintFilterCoefs_C55(CodecChan, pEC_DSP_src_us, c55ecsize, bDSPIsC55, bDSPIsBigEndian  );
					} 
#					endif
                }
                break;
            case C55_TESTSAMPLE: {
                int cnt = 0;
                dataSize -=  sizeof(mipsMesgHeader) / sizeof(short);
                printk("[TESTSAMPLE: \n");

                while(dataSize--) {
                    short test;
                    c55pipe_dequeue(rcvpipe, &test, 1);
                    printk("% -6d, ", test);
                    if(++cnt == 8) {
                        cnt = 0;
                        printk("\n");
                    }
                }
                printk("\n]\n");
                break;
            }
            case C55_UK0SAMPLE:
                if(pC55xPrivData->uk0testmode < UK0TEST_LEVEL) {
                    /*--- Daten nur flushen: ---*/
                    c55pipe_dequeue(rcvpipe, NULL, dataSize - (sizeof(mipsMesgHeader) / sizeof(short)));
                    break;
                }
#if !defined(PCMLINK_DUMP)
               /*--- Daten nur flushen: ---*/
               c55pipe_dequeue(rcvpipe, NULL, dataSize - (sizeof(mipsMesgHeader) / sizeof(short)));
#else/*--- #if !defined(PCMLINK_DUMP) ---*/
                dataSize -=  sizeof(mipsMesgHeader) / sizeof(short);
                while(dataSize) {
                    unsigned int block = min((unsigned int)dataSize, sizeof(pC55xPrivData->uk0testbuffer)/ sizeof(short));
                    c55pipe_dequeue(rcvpipe, pC55xPrivData->uk0testbuffer, block);
                    pcmlinkfile_getdata((unsigned char *)pC55xPrivData->uk0testbuffer, block * sizeof(short), 2);
                    dataSize -= block;
                }
#endif/*--- #if !defined(PCMLINK_DUMP) ---*/
                break;
            case C55_DEBUGMESSAGE:
                c55_printDebug(pC55xPrivData->MipsC55Interface.pDebugBox);

                break;
            default:
                C55_ERROR(MSGB, "Unknown messageID %x!\n", mipsMesgHeader.id);
                c55pipe_dequeue(rcvpipe, NULL, dataSize - (sizeof(mipsMesgHeader) / sizeof(short)));
            }
    }
}
#if	defined(C55_NO_UNWANTED_NEWLINE)
#define C55_PRINT_BUFSIZE  1024
#else /*--- #if	defined(C55_NO_UNWANTED_NEWLINE) ---*/
#define C55_PRINT_BUFSIZE  256
#endif /*--- #else  ---*//*--- #if	defined(C55_NO_UNWANTED_NEWLINE) ---*/

#if	defined(C55_NO_TIMESTAMP)
#define C55_BUFPRINTK(args...)  printk(args)
#else /*--- #if	defined(C55_NO_TIMESTAMP) ---*/
#define C55_BUFPRINTK(args...)  avm_DebugPrintf(args)
#endif /*--- #else ---*//*--- #if	defined(C55_NO_TIMESTAMP) ---*/
/*--------------------------------------------------------------------------------*\
 * @param pDebugBox
\*--------------------------------------------------------------------------------*/
static void c55_printDebug(struct _c55pipe *pDebugBox){
    static unsigned char buf[C55_PRINT_BUFSIZE];
    unsigned int idx = 0;
    unsigned short val;

    /*--- avm_DebugPrintf("C55 rcv: %x %x %x %p %p %32B\n", pDebugBox->read_idx, pDebugBox->write_idx, pDebugBox->size, pDebugBox->c55_buf, pDebugBox->mips_buf, &pDebugBox->mips_buf[pDebugBox->read_idx]); ---*/
    while(c55pipe_dequeue_el(pDebugBox, &val)){
        if((idx >= sizeof(buf) - 1) || (val == '\n')) {
            buf[idx] = 0;
            idx = 0;
	        C55_BUFPRINTK("%s\n", buf);
        }
        if(val != '\n') {
            buf[idx++] =  (unsigned char)val;
        }
    }
    if(idx) {
        buf[idx] = 0;
 	    C55_BUFPRINTK("%s", buf);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dsp_checkhw(void) {
    struct _c55x_privstruct *pc55x = &c55x_priv;
    if(pc55x->init == c55_ready) {
        unsigned long text_checksum = c55_checksum(pc55x->virt_pageaddr, pc55x->c55codelen);
        SYNC_PRINTK("%s(irq-cnt=%d) cpu: %d %% (peak: %d %% [%d]): %s checksum %lx %s %lx\n", __func__,
                     pc55x->irqCount, pc55x->runpercent, pc55x->peakrunpercent, pc55x->pollnorm / POLL_MESSURE, pc55x->text_checksum != text_checksum ? "false" : "correct",
                     pc55x->text_checksum,
                     pc55x->text_checksum != text_checksum ? "!=" : "==",
                     text_checksum
                     );
        print_c55register("C55");
    }
}
/*--------------------------------------------------------------------------------*\
 * Triggercallback vom C55 zum MIPS: wenn DMA-Buffer verarbeitet
\*--------------------------------------------------------------------------------*/
void c55xregistercompletetrigger(unsigned int (*c55x_completed)(void)) {
    struct _c55x_privstruct *pc55x = &c55x_priv;
    if(pc55x->init > c55_initial) {
        pc55x->c55x_completed = c55x_completed;
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void c55xunregistercompletetrigger(void) {
    struct _c55x_privstruct *pc55x = &c55x_priv;
    pc55x->c55x_completed = NULL;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
unsigned long c55xtohostaddr(unsigned long addr, unsigned int cachable) {
    struct _c55x_privstruct *pc55x = &c55x_priv;
    if(pc55x->init == c55_ready) {
        if(cachable) {
            /*--- bei Ur8: nur KSEG0ADDR(x), bei Puma: ioremap_cachable ---*/
            return (unsigned long)VDSP_ALLOC_CACHABLE_AREA((addr << 1) + pc55x->c55addr, cachable);
        }
        return (addr << 1) + pc55x->c55addr;
    }
    PANIC("[pcmlink]c55xtohostaddr: address-error! %lx init=%d\n", addr, pc55x->init);
    return addr;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct  _pcmlink_dsp_mips *c55xsharedmem(void) {
    struct _c55x_privstruct *pc55x = &c55x_priv;

    if(pc55x->init == c55_ready) {
        return pc55x->MipsC55Interface.pFPGASharedMem;
    }
    PANIC("[pcmlink]c55xsharedmem:can't get memory from c55\n");
    return NULL;
}
/*--------------------------------------------------------------------------------*\
 * Workaround
    C55-Speicher: Vorinitialisierung des Programspeichers mit Branch auf sich selbst
    Vektortabelle immer auf Softreset
    Dies scheint notwendig, da der C55 manchmal "falsch" loslaeuft
\*--------------------------------------------------------------------------------*/
static void c55_initialize_pmemory(unsigned long pageaddr, unsigned long pagelen) {
    unsigned long addr;
    struct _cache_status cache;
    /*--- UNBEDINGT reservierten Speicherbereich invalidieren (da evtl. noch Cachelines vom Urlader dirty) :---*/
    dma_cache_inv(pageaddr, pagelen);
    memset(&cache, 0, sizeof(cache));
    C55_DEBUG(LOAD, "[%s] pageaddr=%lx pagelen=%lu\n",__FUNCTION__, pageaddr, pagelen);
    for(addr = pageaddr; addr < pageaddr + pagelen;) {
        if(addr >= pageaddr + pagelen - 8 * 32) {
            /*--- Hack: IrqTable auf Softresetvector ---*/
            CacheWriteByte(&cache, addr++, 0xCA);
            CacheWriteByte(&cache, addr++, C55_VECTOR_TABLE >> 16);
            CacheWriteByte(&cache, addr++, C55_VECTOR_TABLE >> 8);
            CacheWriteByte(&cache, addr++,   C55_VECTOR_TABLE >> 0);
            /*--- __printk("%lx: %lx\n", tmp -3, CacheLoad(&cache, tmp -3)); ---*/
            continue;
        }
        /*--- Hack: branch auf sich selbst ---*/
        CacheWriteByte(&cache, addr++, 0x4A);
        CacheWriteByte(&cache, addr++, 0x7E);
        CacheWriteByte(&cache, addr++, 0x4A);
        CacheWriteByte(&cache, addr++, 0x7E);
    }
    CacheFlush(&cache);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned long c55_checksum(unsigned long pageaddr, unsigned long pagelen) {
    unsigned char *addr;
    unsigned long checksum = 0x0;

    for(addr = (unsigned char *)pageaddr; addr < (unsigned char *)(pageaddr + pagelen);addr++) {
        checksum += (unsigned long) *addr;
    }
    return checksum;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int c55xmaininit(char *hexfile) {
#if defined(C55_MEMORY_RESERVED)
    struct _c55x_privstruct *pc55x = &c55x_priv;
    unsigned int phys_pageaddr, pagelen;
    struct _vdsp_registers *pvdsp =  (struct _vdsp_registers *)VDSP_REGISTER_BASE;
    int size;

    memset(pc55x, 0, sizeof(struct _c55x_privstruct));
    LOCK_INIT();
    if(request_resource(&iomem_resource, &c55_dram)){
        return -EBUSY;
    }
    prom_c55_get_base_memory(&phys_pageaddr, &pagelen); /*--- die erhaltene Adresse hat UNCACHED zu sein!!! ---*/
    C55_DEBUG(LOAD, "[%s] '%s' %p\n",__FUNCTION__, hexfile, (void *)phys_pageaddr);
    size = c55_load(pc55x, hexfile, 0, 0, NULL);
    if(size <= 0) {
        C55_ERROR( LOAD, "[c55xmaininit]corrupt/invalid/nonexist: '%s'\n", hexfile);
        return -EBADF;
    }
    if((int)pagelen < size) {
        C55_ERROR( LOAD, "[c55xmaininit]great error: firmwarwesize (%x) greater than reserved page (%x)\n", size, pagelen);
    }
    pc55x->c55codelen        = pagelen;
    pc55x->c55addr           = VDSP_MEMBASE;
    pc55x->c55xInterfaceAddr = pc55x->c55addr + 0xc0;
    pc55x->phys_pageaddr     = (phys_pageaddr & ~((1 << 22) -1));                            /*--- alignen ---*/
    pc55x->virt_pageaddr     = (unsigned long)VDSP_ALLOC_VIRTPAGE(phys_pageaddr, pagelen);   /*--- uncached Startadresse des C55-PCodes (also FC0000) ---*/
    pc55x->virt_pageoffset   = pc55x->virt_pageaddr + pc55x->phys_pageaddr - phys_pageaddr;  /*--- Startadresse entsprechend external_address_conf ---*/
    C55_DEBUG(LOAD, "[c55xmaininit] phys-pageaddr %x virt-pageaddr %lx(%lx) size %x pagelen %x result: %lx c55x-addr %lx\n",
                        phys_pageaddr, pc55x->virt_pageaddr, pc55x->virt_pageoffset,
                        size, pagelen, pc55x->phys_pageaddr, pc55x->c55addr
                        );
    c55_initialize_pmemory(pc55x->virt_pageaddr, pagelen);

    c55_unreset(0); /*--- c55 aus powerdown holen aber im Reset lassen ---*/
    pvdsp->external_address_conf = 0;   /*--- einen C55-InstructionCacheflush triggern ? ---*/
    msleep(10);
    pvdsp->external_address_conf = pc55x->phys_pageaddr & ~((1 << 24) -1);
    pc55x->init  = c55_initial;
    pc55x->retry = 0;
   	if(request_irq(IRQ_C55_DSP, c55_isr, IRQF_DISABLED, "c55 dsp", pc55x)) {
   	    C55_ERROR( LOAD, "[c55xmaininit]Can't allocate irq %d\n", IRQ_C55_DSP);
        c55xmainexit();
		return -EBUSY;
    }
	pc55x->irq = 0x3;
    if(pc55x->DbgHandle == NULL) {
        pc55x->DbgHandle = avm_DebugCallRegister("c55_", cmdlineparse, pc55x);
    }
    return 0;
#else/*--- #if defined(C55_MEMORY_RESERVED) ---*/
    C55_ERROR( LOAD, "no CONFIG_xxx_C55_MEMORY defined, that means no memory for c55 reserved\n");
    return -EBUSY;
#endif/*--- #else ---*//*--- #if defined(C55_MEMORY_RESERVED) ---*/
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void c55xmainexit(void) {
    struct _c55x_privstruct *pc55x = &c55x_priv;

    if(pc55x->irq & 0x1 ) {
        free_irq( IRQ_C55_DSP, pc55x );
        pc55x->irq = 0x0;
    }
    /*--- reset and powerdown---*/
    c55_unreset(-1);
    if(pc55x->DbgHandle) {
        avm_DebugCallUnRegister(pc55x->DbgHandle);
        pc55x->DbgHandle = NULL;
    }
    if(pc55x->virt_pageaddr) {
        VDSP_FREE_VIRTPAGE(pc55x->virt_pageaddr);
        pc55x->virt_pageaddr = 0;
    }
    release_resource(&c55_dram);
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int c55xsuspendresume(unsigned int resume){
    struct _c55x_privstruct *pc55x = &c55x_priv;

    if(pc55x->init != c55_ready) {
        pc55x->suspend_demand = 0;
        return pc55x->suspend_demand;
    }
    pc55x->suspend_demand = !resume;
    return pc55x->suspend_demand;
}
/*--------------------------------------------------------------------------------*\
 * zur Detection von DECT-Framefehlern
\*--------------------------------------------------------------------------------*/
void c55xdectframe_gpioinit(unsigned int unreset){
    struct _c55x_privstruct *pc55x = &c55x_priv;

    if(unreset) {
        if(pc55x->dectframegpioinit) {
            return;
        }
        pc55x->dectframegpioinit = c55_dectframe_gpioinit(1);
        return;
    }
    if(pc55x->dectframegpioinit == 0) {
        return;
    }
    pc55x->dectframegpioinit = 0;
    c55_dectframe_gpioinit(0);
}
/*--------------------------------------------------------------------------------*\
 * zur Detection von DECT-Framefehlern
\*--------------------------------------------------------------------------------*/
unsigned int c55xdectframe_gpioread(void){
    struct _c55x_privstruct *pc55x = &c55x_priv;

    if(pc55x->dectframegpioinit == 0) {
        return 0;
    }
    return c55_dectframe_gpioread();
}
