/*--------------------------------------------------------------------------------*\
 * Nur Lantiq-Platform
 * Bitfileunabhängiger Part fuer Kommunikation mit MIPS unter Verwendung der 2. VPE
 * OS-unabhaengig !
 *
 *  ExportFkt.:
 *  VPELink_...
 *
 *  vpe triggert pcmlink_ll.c
 *  Pollfunktion wird in pcm_link_ll.c bereitgestellt
 *  ruft regelmaessig VPELink_Poll() auf.
 *
 *       +------------+             +--------------+      +----------------+
 *  TDM  |  VPE       |-------------| vpe_link.c   |------|                |
 *       |           | shared memory |             | <->  |  pcmlink_ul.c  |  <-> PCMRouter
 *       |            |-------------|              |------|                |  <-> Register write/read
 *       +------------+             +--------------+      +----------------+
 *                                  | pcmlink_ll.c |
 *                                  +--------------+
\*--------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/vmalloc.h>
#include <linux/wait.h>
#include <linux/spinlock.h>
#include <linux/interrupt.h>
#include <linux/elf.h>
#include <linux/ioport.h>
#include <linux/avm_debug.h>
#include <asm/mach_avm.h>
#include <asm/vpe.h>
#include <linux/ar7wdt.h>
#if defined(CONFIG_AVM_POWER)
#include <linux/avm_power.h>
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/

#include <linux/avm_debug.h>
#include <linux/pcmlink_ul.h>
#include <linux/sched.h>

#include <ifx_types.h>
#include <ifx_regs.h>
#include <ifx_gpio.h>
#include <ifx_clk.h>
#include <ifxmips_tdm.h>
#include <common_routines.h>

#define PRINTK avm_DebugPrintf
#include "pcmlink_ll.h"
#include "mcsptdm_link.h"
#include "config.h"
#include "echok.h"

#include "mcsptdm_os.h"
#include "pcmlink_main.h"
#include "vpe_link.h"

#include "echok.h"
#include "ec_output.h"
#include "config.h"


/*--- #define DEBUG_VPE_LINK ---*/

#define DBG_ERR(args...)    printk(args)
#if defined(DEBUG_VPE_LINK)
#error
#define DBG_TRC(args...)    printk(args)
#else/*--- #define(DEBUG_VPE_LINK) ---*/
#define DBG_TRC(args...)
#endif/*--- #else ---*//*--- #defined(DEBUG_VPE_LINK) ---*/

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

static spinlock_t gLock;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _vpe_privstruct {
    unsigned int irq;
    unsigned int  irqCount;
    sMipsInterface MipsVPEInterface;
    volatile enum { vpe_initial, vpe_activate_pending, vpe_ready } init;
    unsigned int (*vpe_completed)(void);
    unsigned int   runsum;
    unsigned int   irqrunsum;
    unsigned int   runcnt;
    unsigned short runpeak;
    unsigned short vpestoppeak;
    unsigned int   vpe0stopsum;
    unsigned int   vpe1violation;
    unsigned int   vpebase;
    unsigned int   vpelen;
    unsigned int   suspend;
    unsigned int   suspend_demand;
    unsigned int   zerberus;
    unsigned int   zerberus_demand;
    int            irqnmb;
} vpe_priv;

/*--------------------------------------------------------------------------------*\
 * @param pDebugBox
\*--------------------------------------------------------------------------------*/
static void vpe_printDebug(struct _c55pipe *pDebugBox){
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
	    C55_BUFPRINTK("%s\n", buf);
    }
}
/*--------------------------------------------------------------------------------*\
 * @param pMesgBox  pointer to c55 messagebox.
 * @param id        Id of the message
 * @param pData     pointer of message data. Could be NULL!
 * @param dataSize  size (in words) of the data.
 * @return          0 on success, otherwise errorCode
\*--------------------------------------------------------------------------------*/
static int vpe_writeMessageBox(struct _c55pipe *sendpipe, eMessageID id, void *pData, unsigned short dataSize) {
    sMessageHeader MesgHeader;
    unsigned short mesgSize= sizeof(sMessageHeader) / sizeof(short) + dataSize;
    static int full;
    int ret = 0;
    if(dataSize && (pData == NULL)) {
        DBG_ERR( "c55_writeMessageBox: invalid param\n");
        return -1;
    }
    MesgHeader.id     = id;
    MesgHeader.length = mesgSize;
    {
    LOCK();
    if(c55pipe_free(sendpipe) >= mesgSize) {
        /*--- DBG_ERR( "<%d %x %d>\n", c55pipe_free(sendpipe), id, mesgSize); ---*/
        c55pipe_enqueue(sendpipe, (unsigned short *)&MesgHeader, sizeof(MesgHeader) / sizeof(short));
        if(pData) {
            c55pipe_enqueue(sendpipe, (unsigned short *)pData, dataSize);
        }
        UNLOCK();
        full = 0;
    } else {
        UNLOCK();
        if(full == 0) DBG_ERR( "c55_writeMessageBox: pipe full mesgSize %d freesize %d r %d w %d %d\n", mesgSize, c55pipe_free(sendpipe), sendpipe->read_idx, sendpipe->write_idx, sendpipe->size);
        full = 1;
        ret = -2;
    }
    }
#if 0
    printk("VPE send: %x %x %x %p %p id=%x dataSize=%d %d!\n", sendpipe->read_idx, sendpipe->write_idx, sendpipe->size, sendpipe->c55_buf, sendpipe->mips_buf,
                MesgHeader.id, dataSize,  c55pipe_fill(sendpipe));
#endif
    return ret;
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void vpe_readMessageBox(struct _vpe_privstruct *pVPEPrivData ) {
    sMessageHeader mipsMesgHeader;
    unsigned short dataSize, CodecChan,  vpeecsize, run;
    //unsigned long vpeecaddr;
    struct _c55pipe *rcvpipe = pVPEPrivData->MipsVPEInterface.pRecvMesgBox;

	//DBG_ERR( "vpe_readMessageBox\n", dataSize );

    while(c55pipe_fill(rcvpipe)){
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
        if(count++ < 100)
        printk("C55 rcv: %x %x %x %p %p id=%x dataSize=%d %d!\n", rcvpipe->read_idx, rcvpipe->write_idx, rcvpipe->size, rcvpipe->c55_buf, rcvpipe->mips_buf,
                mipsMesgHeader.id, dataSize,  c55pipe_fill(rcvpipe));
#endif
        c55pipe_dequeue(rcvpipe, NULL, sizeof(mipsMesgHeader) / sizeof(short));
        switch ((eMessageID)mipsMesgHeader.id) {
            case C55_Uninit:
                printk("[pcmlink]VPE is uninitialized!\n");
                break;
            case C55_Initialized: {
                c55pipe_dequeue(rcvpipe, NULL, dataSize - (sizeof(mipsMesgHeader) / sizeof(short)));
                DBG_TRC("VPE is initialized!\n");
                break;
            }
            case C55_MCSPCOMPLETE_TRIGGER:
                if(pVPEPrivData->vpe_completed) {
                    pVPEPrivData->vpe_completed();
                }
                dataSize -=  sizeof(mipsMesgHeader) / sizeof(short);
                if(dataSize) {
                    /*--- obere Byte run, untere Byte irqrun ---*/
                    c55pipe_dequeue(rcvpipe, &run, 1), dataSize -= 1;
                    pVPEPrivData->runsum += (run >> 8), pVPEPrivData->irqrunsum += (run & 0xFF), pVPEPrivData->runcnt++;
                    if(pVPEPrivData->runpeak < (run >> 8) && ((run >> 8) != 0xFF)) {
                        pVPEPrivData->runpeak = (run >> 8);
                    }
                    if((pVPEPrivData->runcnt & 0xFFF) == 0x1) {
                        /*--- ca. alle halbe Minute ---*/
#if defined(CONFIG_AVM_POWER)
                        unsigned int actrun = (pVPEPrivData->runsum) / pVPEPrivData->runcnt;
                        PowerManagmentRessourceInfo(powerdevice_vdsp_loadrate, (actrun * 100) / 255);
#endif/*--- #if defined(CONFIG_AVM_POWER) ---*/
                    }
                    if(pVPEPrivData->runcnt > (0x1 << 16)) {
                        pVPEPrivData->runcnt    >>= 8;
                        pVPEPrivData->runsum    >>= 8;
                        pVPEPrivData->irqrunsum >>= 8;
                        pVPEPrivData->vpe1violation >>= 8;
                    }
                    if(dataSize) {
                        unsigned short vpestop;
                        c55pipe_dequeue(rcvpipe, &vpestop, 1);
                        pVPEPrivData->vpe0stopsum   += vpestop & 0xFF;
                        if(pVPEPrivData->vpestoppeak < (vpestop & 0xFF)) {
                            pVPEPrivData->vpestoppeak = vpestop & 0xFF;
                        }
                        pVPEPrivData->vpe1violation += (vpestop >> 8) & 0xFF;
                        dataSize -= 1;
                    }
                    if(dataSize) c55pipe_dequeue(rcvpipe, NULL, dataSize);
                    if(pVPEPrivData->suspend_demand != pVPEPrivData->suspend) {
                        /*--- Suspend synchron mit Trigger uebernehmen (Queue kann so auch nicht voll laufen!) ---*/
                        int ret = vpe_writeMessageBox(pVPEPrivData->MipsVPEInterface.pSendMesgBox, pVPEPrivData->suspend_demand ? MIPS_SUSPEND : MIPS_RESUME, NULL, 0);
                        if(ret == 0) {
                            pVPEPrivData->suspend = pVPEPrivData->suspend_demand;
                        }
                    } else if(pVPEPrivData->zerberus_demand != pVPEPrivData->zerberus) {
                        /*--- Suspend synchron mit Trigger uebernehmen (Queue kann so auch nicht voll laufen!) ---*/
                        int ret = vpe_writeMessageBox(pVPEPrivData->MipsVPEInterface.pSendMesgBox, pVPEPrivData->zerberus_demand ? MIPS_ZERBERUS_ON : MIPS_ZERBERUS_OFF, NULL, 0);
                        if(ret == 0) {
                            pVPEPrivData->zerberus = pVPEPrivData->zerberus_demand;
                        }
                    }
                }
                break;
            case C55_MCSPRXTEST_TRIGGER:
                break;
            case C55_MCSPTXTEST_TRIGGER:
                break;
            case C55_MCSPECSTAT_TRIGGER:
                dataSize -=  sizeof(mipsMesgHeader) / sizeof(short);
                if(dataSize >= 6) {
					unsigned short bDSPIsC55;
					unsigned short bDSPIsBigEndian;
					unsigned short ecAdrLo;	
					unsigned short ecAdrHi;	
					
                    c55pipe_dequeue(rcvpipe, &ecAdrLo, 			1);
                    c55pipe_dequeue(rcvpipe, &ecAdrHi, 			1);
                    c55pipe_dequeue(rcvpipe, &CodecChan,	 	1);
                    c55pipe_dequeue(rcvpipe, &vpeecsize,	 	1);
                    c55pipe_dequeue(rcvpipe, &bDSPIsC55, 		1);
                    c55pipe_dequeue(rcvpipe, &bDSPIsBigEndian, 	1);
                    dataSize -=6;
                    
#					if MIPS_OUTPUT_FILTER_COEFS_C55
					{
    					unsigned short *	pEC_DSP_src_us	= (unsigned short *)CombineHiLoTo32Bit( ecAdrLo, ecAdrHi );
						//DBG_TRC( "vpe_readMessageBox() pEC_DSP_src_us 0x%08x\n", (unsigned int)pEC_DSP_src_us );
						//DBG_TRC( "vpeecsize 0x%08x\n", vpeecsize );
						//DBG_TRC( "ecAdrLo 0x%04x\n", ecAdrLo );
						//DBG_TRC( "ecAdrHi 0x%04x\n", ecAdrHi );
						//DBG_TRC( "bDSPIsC55 %d\n", bDSPIsC55 );
						//DBG_TRC( "bDSPIsBigEndian %d\n", bDSPIsBigEndian );
		                PrintFilterCoefs_C55(CodecChan, pEC_DSP_src_us, vpeecsize, bDSPIsC55, bDSPIsBigEndian  );
					}
#					endif
                }
                if(dataSize) c55pipe_dequeue(rcvpipe, NULL, dataSize);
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
            case C55_DEBUGMESSAGE:
                vpe_printDebug(pVPEPrivData->MipsVPEInterface.pDebugBox);
                break;
            default:
                DBG_ERR( "Unknown messageID %x!\n", mipsMesgHeader.id);
                c55pipe_dequeue(rcvpipe, NULL, dataSize - (sizeof(mipsMesgHeader) / sizeof(short)));
            }
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static irqreturn_t vpe_isr(int irq __attribute__((unused)), void *handle) {
    struct _vpe_privstruct *pvpe = (struct _vpe_privstruct *) handle;
    int handled = 1;
#if defined(CONFIG_AR9VR9_C55_MEMORY_START) && (CONFIG_AR9VR9_C55_MEMORY_SIZE != 0)
    /*--- DBG_ERR("IRQ: %d state=%d!\n", irq, pvpe->init); ---*/
    if(pvpe->init == vpe_activate_pending) {
        sMipsInterface *pVPEInterf = NULL;
        unsigned int *p = (unsigned int *)vpe_get_shared(1);
        /*--- Speicherbereiche des VPE anmelden ---*/
        if((p == NULL) || (*p == 0)) {
            PANIC("\n[pcmlink]Couldn't start vpe-fw: vpe_get_shared() = %p\n", p);
            return IRQ_RETVAL(handled);
        }
        pVPEInterf = (sMipsInterface *) KSEG1ADDR(*p);
        DBG_TRC("pVPEInterf : %p\n", pVPEInterf);
        if((pVPEInterf->magicword       != C55_MAGICWORD) ||
            (pVPEInterf->pDebugBox      == NULL) ||
            (pVPEInterf->pRecvMesgBox   == NULL) ||
            (pVPEInterf->pSendMesgBox   == NULL) ||
            (pVPEInterf->pFPGASharedMem == NULL)
            ) {
            printk("[pcmlink]spurious irq without initialized VPE-Interface vpe-fw magic=%lx\n", pVPEInterf->magicword);
            return IRQ_RETVAL(handled);
        }
        DBG_TRC("\n[pcmlink]vpe_isr: d=%p r=%p s=%p m=%p\n", pVPEInterf->pDebugBox,
                                                   pVPEInterf->pRecvMesgBox,
                                                   pVPEInterf->pSendMesgBox,
                                                   pVPEInterf->pFPGASharedMem);
        pvpe->MipsVPEInterface.pDebugBox      = (struct _c55pipe *)pVPEInterf->pDebugBox;
        pvpe->MipsVPEInterface.pRecvMesgBox   = (struct _c55pipe *)pVPEInterf->pRecvMesgBox;
        pvpe->MipsVPEInterface.pSendMesgBox   = (struct _c55pipe *)pVPEInterf->pSendMesgBox;
        pvpe->MipsVPEInterface.pFPGASharedMem = (struct _pcmlink_dsp_mips *)pVPEInterf->pFPGASharedMem;
        c55pipe_init(pvpe->MipsVPEInterface.pDebugBox, 0, NULL);
        c55pipe_init(pvpe->MipsVPEInterface.pRecvMesgBox, 0, NULL);
        c55pipe_init(pvpe->MipsVPEInterface.pSendMesgBox, 0, NULL);

        DBG_TRC( "dbgpipe: %p vpe_buf=%p host_buf=%p size=%x rd=%x wd=%x\n", pvpe->MipsVPEInterface.pDebugBox,
                                                       pvpe->MipsVPEInterface.pDebugBox->c55_buf,
                                                       pvpe->MipsVPEInterface.pDebugBox->mips_buf,
                                                       pvpe->MipsVPEInterface.pDebugBox->size,
                                                       pvpe->MipsVPEInterface.pDebugBox->read_idx,
                                                       pvpe->MipsVPEInterface.pDebugBox->write_idx);
        DBG_TRC( "rcvpipe: %p vpe_buf=%p host_buf=%p size=%x rd=%x wd=%x\n", pvpe->MipsVPEInterface.pRecvMesgBox,
                                                       pvpe->MipsVPEInterface.pRecvMesgBox->c55_buf,
                                                       pvpe->MipsVPEInterface.pRecvMesgBox->mips_buf,
                                                       pvpe->MipsVPEInterface.pRecvMesgBox->size,
                                                       pvpe->MipsVPEInterface.pRecvMesgBox->read_idx,
                                                       pvpe->MipsVPEInterface.pRecvMesgBox->write_idx);
        DBG_TRC( "sendpipe: %p vpe_buf=%p host_buf=%p size=%x rd=%x wd=%x\n", pvpe->MipsVPEInterface.pSendMesgBox,
                                                       pvpe->MipsVPEInterface.pSendMesgBox->c55_buf,
                                                       pvpe->MipsVPEInterface.pSendMesgBox->mips_buf,
                                                       pvpe->MipsVPEInterface.pSendMesgBox->size,
                                                       pvpe->MipsVPEInterface.pSendMesgBox->read_idx,
                                                       pvpe->MipsVPEInterface.pSendMesgBox->write_idx);
        DBG_TRC( "tdmsharedmem: %p timeslots: %d Tx %p Rx %p MsgToMipsData %p UlChan %p\n", pvpe->MipsVPEInterface.pFPGASharedMem,
                                                     pvpe->MipsVPEInterface.pFPGASharedMem->TimeSlots,
                                                     pvpe->MipsVPEInterface.pFPGASharedMem->TxData,
                                                     pvpe->MipsVPEInterface.pFPGASharedMem->RxData,
                                                     pvpe->MipsVPEInterface.pFPGASharedMem->MsgToMipsData,
                                                     pvpe->MipsVPEInterface.pFPGASharedMem->UlChanToCodecChan);

        pvpe->irqCount = 0;
        pvpe->init = vpe_ready;
    }
    pvpe->irqCount++;
    if(pvpe->init == vpe_ready) {
        vpe_readMessageBox(pvpe);
    } else {
        printk("[pcmlink]vpe:unhandled IRQ: state=%d cnt=%d\n", pvpe->init, pvpe->irqCount);
    }
#endif/*--- #if defined(CONFIG_AR9VR9_C55_MEMORY_START) && (CONFIG_AR9VR9_C55_MEMORY_SIZE != 0) ---*/
    return IRQ_RETVAL(handled);
}
/*--------------------------------------------------------------------------------*\
 * sucht das spezielle note-info "PCMLINK"
 *          aktuell verwendet, um den verwendeten HOST-IRQ zu ermitteln
 * ret: < 0 Fehler
 *        sonst liefere Irqnummer
\*--------------------------------------------------------------------------------*/
static int vpe_get_note_info(char *file) {
	Elf_Ehdr hdr;
	Elf_Shdr sechdrs;
    struct {
        Elf32_Nhdr nhdr;
        char name[8] __attribute__((aligned(4)));
        int  hostirq __attribute__((aligned(4)));
    } nhdrdesc;
    mm_segment_t oldfs;
    unsigned int len, i;
    int ret = -1;
    struct file *fp;

    fp = filp_open(file, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        DEB_ERR(KERN_ERR"[%s] failed: could not open file '%s'\n", __func__, file);
        return -1;
    }
    if (fp->f_op->read == NULL) {
        DEB_ERR(KERN_ERR"[%s] failed: could not read file '%s'\n", __func__, file);
        filp_close(fp, NULL);
        return -1;
    }
    /* Disable parameter checking */
    oldfs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an lesen */
    fp->f_pos = 0;

    len = fp->f_op->read(fp, (char *)&hdr, sizeof(hdr), &fp->f_pos);
    if(len != sizeof(hdr)) {
        goto error_ret;
    }
    fp->f_pos = hdr.e_shoff; 
    /*--- printk(KERN_INFO"shnum %d\n", hdr.e_shnum); ---*/
	for (i = 1; i < hdr.e_shnum; i++) {
        size_t oldpos;
        len = fp->f_op->read(fp, (char *)&sechdrs, sizeof(sechdrs), &fp->f_pos);
        if(len != sizeof(sechdrs)) {
            ret = -1;
            goto error_ret;
        }
        /*--- printk(KERN_INFO"sh_type: %d offset %d size %d\n", sechdrs.sh_type, sechdrs.sh_offset, sechdrs.sh_size); ---*/
        if((sechdrs.sh_type != SHT_NOTE) ||
           (sechdrs.sh_size < sizeof(nhdrdesc))) {
            continue;
        }
        oldpos = fp->f_pos;
        fp->f_pos = sechdrs.sh_offset;
        len = fp->f_op->read(fp, (char *)&nhdrdesc, sizeof(nhdrdesc), &fp->f_pos);
        if(len != min(sechdrs.sh_size, sizeof(nhdrdesc))) {
            ret = -1;
            goto error_ret;
        }
        /*--- printk(KERN_INFO"sh_type: %d found offset %d size %d namesize=%d contentsize=%d n_type=%d (%s) %d\n", sechdrs.sh_type, sechdrs.sh_offset, sechdrs.sh_size, nhdrdesc.nhdr.n_namesz, nhdrdesc.nhdr.n_descsz, nhdrdesc.nhdr.n_type, nhdrdesc.name, nhdrdesc.hostirq); ---*/
        if(sizeof(nhdrdesc.nhdr.n_namesz == sizeof("PCMLINK")) && 
           (strcmp(nhdrdesc.name, "PCMLINK") == 0) && 
           (nhdrdesc.nhdr.n_type >= 0x10) && 
           (nhdrdesc.nhdr.n_descsz >= sizeof(int))) {
            ret = nhdrdesc.hostirq;
            break;
        }
        fp->f_pos = oldpos;
    }
error_ret:
    set_fs(oldfs);
    filp_close(fp, NULL);
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int vpe_load(char *file) {
    mm_segment_t oldfs;
    unsigned int len;
    unsigned char buf[256];
    struct file *fp, *fw;

    fp = filp_open(file, O_RDONLY, 00);
    if(IS_ERR(fp)) {
        DEB_ERR(KERN_ERR"[%s] failed: could not open file '%s'\n", __func__, file);
        return -1;
    }
    if (fp->f_op->read == NULL) {
        DEB_ERR(KERN_ERR"[%s] failed: could not read file '%s'\n", __func__, file);
        filp_close(fp, NULL);
        return -1;
    }
    fw = filp_open("/dev/vpe", O_WRONLY, 00);
    if(IS_ERR(fw)) {
        filp_close(fp, NULL);
        DEB_ERR(KERN_ERR"[%s] failed: could not open vpe-device\n", __func__);
        return -1;
    }
    if (fw->f_op->write == NULL) {
        DEB_ERR(KERN_ERR"[%s] failed: could not write to vpe-device\n", __func__);
        filp_close(fw, NULL);
        filp_close(fp, NULL);
        return -1;
    }
    /* Disable parameter checking */
    oldfs = get_fs();
    set_fs(KERNEL_DS);
    /* Von Anfang an lesen */
    fp->f_pos = 0;
    /* Von Anfang an schreiben */
    fw->f_pos = 0;

    while((len = fp->f_op->read(fp, buf, sizeof(buf), &fp->f_pos))) {
        /*--- DBG_TRC("write: %d pos %d\n", len, fw->f_pos); ---*/
        fw->f_op->write(fw, buf, len, &fw->f_pos);
    }
    set_fs(oldfs);
    filp_close(fp, NULL);
    filp_close(fw, NULL);
    return 0;
}
extern int prom_c55_get_base_memory(unsigned int *base, unsigned int *len);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
int VPELink_PreInit(unsigned int flag __attribute__((unused))) {
#if defined(CONFIG_AR9VR9_C55_MEMORY_START) && (CONFIG_AR9VR9_C55_MEMORY_SIZE != 0)
    struct _vpe_privstruct *pvpe = &vpe_priv;
    unsigned int base, len;

    prom_c55_get_base_memory(&base, &len);
    pvpe->vpebase = base;
    pvpe->vpelen  = len;

    pvpe->irqnmb = vpe_get_note_info(vpe_file);
    if(pvpe->irqnmb < 0) {
        pvpe->irqnmb = IFX_PCMLINK_INT;
   	    DEB_ERR(KERN_INFO"[pcmlink]VPE-Interface: no valid note-section in vpefirmware found - use default-hostirq\n");
    }
    DBG_ERR(KERN_INFO"[pcmlink]VPE-Interface: base 0x%x, maxsize %d, host-irq %d\n", base, len, pvpe->irqnmb);
    LOCK_INIT();
    ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
    ifx_gpio_register(IFX_GPIO_MODULE_PCMLINK);

    if(request_irq(pvpe->irqnmb, vpe_isr, IRQF_DISABLED | IRQF_TRIGGER_RISING, "IFX_PCMLINK_INT", pvpe) < 0) {
   	    DEB_ERR(KERN_ERR"[pcmlink][%s]Can't allocate irq %d\n", __func__, pvpe->irqnmb);
        ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
        return -1;
    }
    pvpe->irq  = 0x3;
    mcsptdm_linkpreinit();
    return 0;
#else/*--- #if defined(CONFIG_AR9VR9_C55_MEMORY) && (CONFIG_AR9VR9_C55_MEMORY != 0) ---*/
    DEB_ERR(KERN_ERR"no CONFIG_xxx_C55_MEMORY defined, that means no memory for vpe reserved\n");
    return -EBUSY;
#endif/*--- #else ---*//*--- #if defined(CONFIG_AR9VR9_C55_MEMORY_START) && (CONFIG_AR9VR9_C55_MEMORY_SIZE != 0) ---*/
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dsp_checkhw(void) {
    struct _vpe_privstruct *pvpe = &vpe_priv;
    if((pvpe->init == vpe_ready) && pvpe->runcnt) {
        unsigned int runpromille, runpeakpromille, runirqpromille, vpestoppromille, vpepeakpromille, vpe1violationpp;
        runpromille     = ((pvpe->runsum / pvpe->runcnt) * 1000) / 255;
        runpeakpromille = ((pvpe->runpeak) * 1000) / 255;
        runirqpromille  = ((pvpe->irqrunsum / pvpe->runcnt) * 1000) / 255;
        vpestoppromille = ((pvpe->vpe0stopsum / pvpe->runcnt) * 1000) / 255;
        vpepeakpromille = ((pvpe->vpestoppeak) * 1000) / 255;
        vpe1violationpp = (((pvpe->vpe1violation / pvpe->runcnt) * 1000)) / 255;

        PRINTK("%s:(irq-cnt=%d) cpu: %d.%d %% (peak: %d.%d %%) irqrun %d.%d %% vpestop %d.%d %%(peak %d.%d %%) violation: %d.%d %%%%\n",
                     __func__,
                     pvpe->irqCount,
                     runpromille / 10, runpromille % 10,
                     runpeakpromille / 10, runpeakpromille % 10,
                     runirqpromille  / 10, runirqpromille % 10,
                     vpestoppromille / 10, vpestoppromille % 10,
                     vpepeakpromille / 10, vpepeakpromille % 10,
                     vpe1violationpp / 10, vpe1violationpp % 10
                     );
        {
        LOCK();
        pvpe->runcnt        = 0;
        pvpe->runsum        = 0;
        pvpe->irqrunsum     = 0;
        pvpe->vpe0stopsum   = 0;
        pvpe->vpe1violation = 0;
        UNLOCK();
        }
        pvpe->runpeak     = 0;
        pvpe->vpestoppeak = 0;
    }
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void dsp_zerberus(unsigned int enable){
    struct _vpe_privstruct *pvpe = &vpe_priv;
    pvpe->zerberus_demand = enable ? 1 : 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VPELink_Init(void){
    struct _vpe_privstruct *pvpe = &vpe_priv;
    /*--- unsigned long val; ---*/
    int retry = 10;

    pvpe->zerberus_demand = 0;
    pvpe->init = vpe_activate_pending;
    if((pvpe->irq & 0x2) == 0) {
        pvpe->irq |= 0x2;
        enable_irq(pvpe->irqnmb);
    }
#if defined(DEBUG_VPELINK) && 0
    {
	unsigned int val = read_c0_mvpcontrol();
	DBG_ERR("MVPControl 0x%lx, STLB %ld VPC %ld EVP %ld\n", val,
	       (val & MVPCONTROL_STLB) >> MVPCONTROL_STLB_SHIFT,
	       (val & MVPCONTROL_VPC) >> MVPCONTROL_VPC_SHIFT,
	       (val & MVPCONTROL_EVP));
    }
#endif /*--- #if defined(DEBUG_VPELINK) ---*/
    while(retry--) {
        if(vpe_load(vpe_file)) {
            PANIC("[%s]can't start VPE\n", __func__);
            return;
        }
        set_current_state(TASK_UNINTERRUPTIBLE);
        schedule_timeout(HZ);
        if(pvpe->init == vpe_ready) {
            break;
        }
        DBG_ERR("[%s]no interrupt\n", __func__);
    }
}
/*--------------------------------------------------------------------------------*\
 * rxtxcomplete: Callback die mit Hw_Irq aufgerufen wird
\*--------------------------------------------------------------------------------*/
void VPELink_Activate(unsigned int (*rxtxcomplete)(void)){
    struct _vpe_privstruct *pvpe = &vpe_priv;
    pvpe->vpe_completed = rxtxcomplete;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VPELink_Deactivate(void){
    struct _vpe_privstruct *pvpe = &vpe_priv;
    LOCK();
    pvpe->vpe_completed = NULL;
    UNLOCK();
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VPELink_Exit(void) {
    struct _vpe_privstruct *pvpe = &vpe_priv;
    pvpe->zerberus = 0;
    if(pvpe->irq & 0x2){
        pvpe->irq &= ~0x2;
        disable_irq(pvpe->irqnmb);
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VPELink_PostExit(void) {
    struct _vpe_privstruct *pvpe = &vpe_priv;
    pvpe->irq  = 0;
    pvpe->init = vpe_initial;
    free_irq(pvpe->irqnmb, pvpe);
    mcsptdm_linkpostexit();
    ifx_gpio_deregister(IFX_GPIO_MODULE_PCMLINK);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VPELink_Poll(unsigned context){
    context = context;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
struct _pcmlink_dsp_mips *VPELink_SharedMemory(void){
    struct _vpe_privstruct *pvpe = &vpe_priv;
    if(pvpe->init == vpe_ready) {
        return pvpe->MipsVPEInterface.pFPGASharedMem;
    }
    PANIC("[pcmlink][%s]:can't get memory from vpe\n", __func__);
    return NULL;
}
/*--------------------------------------------------------------------------------*\
 * cacheable_len = 0: uncached
\*--------------------------------------------------------------------------------*/
unsigned long VPELink_DSP_HOST_ADDR(unsigned long addr, unsigned int cacheable_len){
    struct _vpe_privstruct *pvpe = &vpe_priv;
    if(pvpe->init == vpe_ready) {
        if(cacheable_len) {
            return (unsigned long)KSEG0ADDR(addr);
        }
        return KSEG1ADDR(addr);
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
 * ret: 1 suspended
\*--------------------------------------------------------------------------------*/
int VPELink_SuspendResume(unsigned int resume){
    struct _vpe_privstruct *pvpe = &vpe_priv;

    if(pvpe->init != vpe_ready) {
        pvpe->suspend_demand = 0;
        return pvpe->suspend_demand;
    }
    pvpe->suspend_demand = !resume;
    return pvpe->suspend_demand;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void VPELink_StatusPCMBus(char *prefix, unsigned int checktdm){
    mcsptdm_debug(prefix);
    dsp_checkhw();
    if(checktdm) {
        mcsptdm_checkhw();
    }
}
