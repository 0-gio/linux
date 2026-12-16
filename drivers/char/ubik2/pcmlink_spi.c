/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/

#include <linux/module.h>
#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/delay.h>
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/fs.h>
#include <linux/file.h>
#include <linux/mm.h>
#include <linux/highmem.h>
#include <linux/avm_debug.h>
#include <linux/ioport.h>

#include "pcmroute.h"
#include "pcmroute_intern.h"
#include <linux/pcmlink_audio.h>

#include "pcmlink_main.h"
#include "pcmlink_ll.h"
#include "mcsptdm_link.h"
#if LINUX_VERSION_CODE >= KERNEL_VERSION(2, 6, 32)
#include <asm/mach-ur8/ur8.h>
#else
#include <asm/mips-boards/ur8.h>
#endif
#include <asm/mach-ur8/hw_clock.h>
#include <asm/mach-ur8/hw_reset.h>
#include <asm/mach-ur8/hw_gpio.h>
#include <asm/mach-ur8/hw_spi.h>
#include <asm/mach_avm.h>

/*--- #define DBG_TRC(args...) avm_DebugPrintf(args) ---*/
#define DBG_TRC(args...)
static volatile struct _spi_register *SPI;
static spinlock_t gLock;

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static struct resource spi_resource_pins = {
    .name  = "spi-pcmlink_audio (func)",
    .flags = IORESOURCE_IO,
    .start = 10,
    .end   = 14
};
/*--------------------------------------------------------------------------------*\
 * ret: 0 ok
\*--------------------------------------------------------------------------------*/
int pcmlink_audio_spiinit(void) {
    int ret;
    volatile struct _hw_clock *Clock = (struct _hw_clock *)UR8_CLOCK_BASE;
    volatile union _hw_non_reset *Reset = (union _hw_non_reset *)UR8_RESET_BASE;

    DBG_TRC("[pcmlink_audio_spiinit]\n");
    LOCK_INIT();
    ret = request_resource(&gpio_resource, &spi_resource_pins);
    if (ret) {
        printk(KERN_ERR"[pcmlink_audio_spiinit] <ERROR request_resource failed %d>\n", ret);
        return -1;
    }
    ur8_gpio_ctrl(10, FUNCTION_PIN, 0);
    ur8_gpio_ctrl(11, FUNCTION_PIN, 0);
    ur8_gpio_ctrl(12, FUNCTION_PIN, 0);
    ur8_gpio_ctrl(13, FUNCTION_PIN, 0);
    ur8_gpio_ctrl(14, FUNCTION_PIN, 0);

    {
    LOCK();
    Clock->PDCR.Bits.spip   = 0;        /*--- disable Powerdown SPI ---*/
    Reset->Bits.spi_unreset = 1;        /*--- unreset SPI ---*/
    SPI = (struct _spi_register *)&(*(volatile unsigned int *)(UR8_SPI_BASE));

    /*--- FM ---*/
    SPI->device_cfg.Bits.ckp0 = 0;
    SPI->device_cfg.Bits.csp0 = 0;
    SPI->device_cfg.Bits.dd0  = 0;

    /*--- DAC ---*/
    SPI->device_cfg.Bits.ckp1 = 0;
    SPI->device_cfg.Bits.csp1 = 0;
    SPI->device_cfg.Bits.dd1  = 0;
    /*--- max clk: DAC 5 MHz, FM : 400 KHz ---*/
    SPI->clk_ctrl.Bits.dclk_div = 299;  /*--- 60 MHz / 300 = 200 KHz ---*/
    SPI->clk_ctrl.Bits.enable = 1;
    UNLOCK();
    }
    
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_spiexit(void) {
    volatile struct _hw_clock *Clock = (struct _hw_clock *)UR8_CLOCK_BASE;
    volatile union _hw_non_reset *Reset = (union _hw_non_reset *)UR8_RESET_BASE;
    LOCK();
    if(SPI == NULL) {
        UNLOCK();
        return;
    }
    SPI = NULL;
    Reset->Bits.spi_unreset = 0;        /*--- reset SPI ---*/
    Clock->PDCR.Bits.spip   = 1;        /*--- enable Powerdown SPI ---*/
    UNLOCK();
    release_resource(&spi_resource_pins);
}
/*--------------------------------------------------------------------------------*\
 * DAC:
 * C1 C0 RW A4-A0 D7-D0
 * C1-C0: Fix: "01"
 * READ: 0 WRITE: 1
 *
 * aus dem Dataregister wird das CMD oben herausgeschoben, 
 * unten kommt der Status herein 
\*--------------------------------------------------------------------------------*/
#define AKM_READ(addr, ctrl)  ((1 << (8+5 + 1)) | (0 << (8+5)) | (((addr) & 0x1F) << 8) | ((ctrl) & 0xFF))
#define AKM_WRITE(addr, ctrl) ((1 << (8+5 + 1)) | (1 << (8+5)) | (((addr) & 0x1F) << 8) | ((ctrl) & 0xFF))

/*--------------------------------------------------------------------------------*\
 * FM-Transmitter
 * write: immer 8Bytes + CTL-Byte senden (CTL-Byte - 0x48) 
 * read:  immer 16Bytes + CTL-Byte lesen (CTL-Byte - 0x80) -> framelength = 4
\*--------------------------------------------------------------------------------*/
#define FM_READ        (0xE0)
#define FM_WRITE(cmd) ((0x48 << 8) | (((cmd) & 0xFF)))           
#define FM_STATUS      (0xA0)

/*--------------------------------------------------------------------------------*\
 * SPI read
 * CS: Chipselect: 0 FM-Transmitter
 *                 1 DAC
 * ret: 0 im CS-0-Fall
 *      Ergebnis im CS-1-Fall
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_audio_spiread(unsigned int cs, unsigned int addr, unsigned char *spi_data, int bufferlen){
    unsigned int data, i, len = bufferlen - 1;

    LOCK();
    if(SPI == NULL) {
        UNLOCK();
        return 0;
    }
    /*--------------------------------------------------------------------------------*\
    insgesamt müssen 17 Bytes kopiert werden (1 CTL + 1 STA + 15 Daten)
    das CTL + STA werden als 16BIT-Wort übertragen, danach 15*8BIT Worte
    bufferlen == 15 - dh. Framelen == bufferlen + 1 funktioniert genau
    \*--------------------------------------------------------------------------------*/
    if(cs == SPI_FM_CS) {   /*--- FM-Transmitter ---*/
        if(bufferlen == 1){
            SPI->data.Register = FM_STATUS << 24;
        }else{
            SPI->data.Register = FM_READ << 24;
        }
        SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_8 + SPI_CMD_READ + (len << 0);    
        while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
        for (i=0;i<bufferlen;i++) {
            SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_8 + SPI_CMD_READ + ((len-i) << 0);    
            while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
            spi_data[i] = SPI->data.Register & 0xFF;
            DBG_TRC("FM_READ: 0x%x - 0x%x 0x%x\n", FM_READ<<24,  SPI_USE_CS0 + SPI_WORD_LEN_32 + SPI_CMD_READ + ((bufferlen-i) << 0), spi_data[i]);
        }
        data = 0;
    } else {        /*--- DAC ---*/
        SPI->data.Register = AKM_READ(addr, 0) << 16;
        SPI->cmd.Register = SPI_USE_CS1 + SPI_WORD_LEN_16 + SPI_CMD_READ + (0 << 0);    /*--- framelength = 0 ---*/
        DBG_TRC("AKM_READ: 0x%x - 0x%x\n", AKM_READ(addr, 0),  SPI_USE_CS1 + SPI_WORD_LEN_16 + SPI_CMD_READ + (1 << 0));
        while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
        data = SPI->data.Register & 0xFF;
        if(bufferlen) spi_data[0] = data;
    }
    UNLOCK();
    return data;
}
EXPORT_SYMBOL(pcmlink_audio_spiread);

/*--------------------------------------------------------------------------------*\
 * SPI write
 * CS: Chipselect: 0 FM-Transmitter
 *                 1 DAC
\*--------------------------------------------------------------------------------*/
void pcmlink_audio_spiwrite(unsigned int cs, unsigned int addr, unsigned char *spi_data, int bufferlen){
    int i;

    LOCK();
    if(SPI == NULL) {
        UNLOCK();
        return;
    }
    if(cs == SPI_FM_CS) {
        SPI->data.Register = FM_WRITE(addr) << 16;  /*--- addr ist hier cmd! ---*/
        SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_16 + SPI_CMD_WRITE + (bufferlen << 0);    
        while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
        DBG_TRC("FM_WRITE: 0x%x - 0x%x 0x%x\n", FM_READ<<24,  SPI_USE_CS0 + SPI_WORD_LEN_32 + SPI_CMD_READ + ((bufferlen) << 0), FM_WRITE(addr)<<16);
        for (i=0;i<bufferlen;i++) {
            SPI->data.Register = spi_data[i] << 24;
            SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_8 + SPI_CMD_WRITE + ((bufferlen-i) << 0);    
            while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
            DBG_TRC("FM_WRITE: 0x%x - 0x%x 0x%x\n", FM_READ<<24,  SPI_USE_CS0 + SPI_WORD_LEN_32 + SPI_CMD_READ + ((bufferlen-i) << 0), spi_data[i]);
        }
    } else {
        SPI->data.Register = AKM_WRITE(addr, spi_data[0]) << 16;
        SPI->cmd.Register = SPI_USE_CS1 + SPI_WORD_LEN_16 + SPI_CMD_WRITE + (0 << 0);    /*--- framelength = 0 ---*/
        DBG_TRC("AKM_WRITE: 0x%x - 0x%x\n", AKM_WRITE(addr, spi_data[0]),  SPI_USE_CS1 + SPI_WORD_LEN_16 + SPI_CMD_WRITE + (0 << 0));
        while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
    }
    while (SPI->status.Bits.busy || !SPI->status.Bits.wc);
    UNLOCK();
}
EXPORT_SYMBOL(pcmlink_audio_spiwrite);

/*--------------------------------------------------------------------------------*\
 * SPI Status
 * CS: Chipselect: 0 FM-Transmitter
 *                 1 DAC
\*--------------------------------------------------------------------------------*/
unsigned int pcmlink_audio_spistatus(unsigned int cs) {
    unsigned char ret = 0;
    LOCK();
    if(SPI == NULL) {
        UNLOCK();
        return 0;
    }
    if (cs == SPI_FM_CS) {
        UNLOCK();
        pcmlink_audio_spiread(cs, 0, &ret, 1);
        DBG_TRC("FM_READ_STATUS: 0x%x\n", ret);
        return (unsigned int)ret;
    } else {
        int i;
        for (i=0;i<20;i+=sizeof(unsigned int)) {
            DBG_TRC("[SPI] 0x%x 0x%x\n", UR8_SPI_BASE + i, *(volatile unsigned int *)(UR8_SPI_BASE + i));
        }
        DBG_TRC("[GPIO] enable 0x%x direction 0x%x\n", GPIO_R_EN, GPIO_R_DIR);
    }
    UNLOCK();
    return 0;
}
EXPORT_SYMBOL(pcmlink_audio_spistatus);
