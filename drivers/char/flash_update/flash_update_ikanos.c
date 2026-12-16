/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include <linux/version.h>
#include "_stdio.h"
#include "urlader_config.h"
#include "flash16.h"

#if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28)
#include <asm/mach-ikan_mips/vx180.h>
#else /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/
#include <vx180.h>
#endif /*--- #else ---*/ /*--- #if LINUX_VERSION_CODE < KERNEL_VERSION(2,6,28) ---*/

#define RESET_BASE          0xB9000000
#define RESET_SWRC_OFF      0x00

extern struct _Flash_Functions_    *Flash;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int Erase(unsigned int start __attribute__((unused)), unsigned int end __attribute__((unused))) {

    DebugPrintf("[%s] <ERROR: not used>\n", __FUNCTION__);
    return -1;
}

/*------------------------------------------------------------------------------------------*\
 * set_urlader_flash_address
 * in save_urlader_config wird die Urladerconfig gespeichert, damit sie beim Urladerupdate
 * nicht überschrieben wird.
 * beim Flashupdate wird sie nicht gebraucht
\*------------------------------------------------------------------------------------------*/
struct _save_urlader_config_ save_urlader_config;
unsigned int                 Delete_Default_Config = TRUE;

void set_urlader_flash_address(unsigned int bytes __attribute__((unused))) {

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void flash_update_reboot(void) {

    DebugPrintf("\n\r<reboot System>\n");
    (*(volatile unsigned int *)(RESET_BASE+RESET_SWRC_OFF)) = 1;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(VX180_UART2_BASE)
    #define VX180_UART2_BASE    0x190A0000
#endif
extern void set_uart_address(unsigned int base_address);
int platform_init(int HWRevision) {

    if ((HWRevision == 156) || (HWRevision == 171))
        set_uart_address(VX180_UART2_BASE);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_exec(unsigned int value __attribute__((unused))) {

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_exit(unsigned int value __attribute__((unused))) {

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void (*_dma_cache_wback_inv)(unsigned long start, unsigned long size);
void InvalidateDCache(unsigned int addr, unsigned int len) {
    
    _dma_cache_wback_inv(addr, len);

}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define FLASH_BASE              KSEG1ADDR(VX180_FLASH_START)
void iksFlashReset(void) {

    unsigned int Delay;
    /*--- irgend eine (gltige) Adresse ---*/
    unsigned char tmp;
    volatile unsigned char *Dummy = (volatile unsigned char *)&tmp;
    unsigned char cDummy;

    /*--- bei einem Write_Buffer_Abort muss die Komandosequenz vorangestellt werden ---*/
    *((volatile unsigned short *)FLASH_BASE) = MX_Flash_Reset;
    *((volatile unsigned short *)FLASH_BASE) = MX_Flash_Reset;     /*--- um beim ST-Flash aus dem CFI-Mode zu kommen ---*/
    for(Delay = 0 ; Delay < 10000 * 5 ; Delay++) {
        cDummy = *Dummy;
    }
}

int iks_Cmd(volatile unsigned int Addr, unsigned int Cmd, unsigned short Wert, unsigned int Error) {

    volatile unsigned short ReadWert;

    /*--- DebugPrintf("MX- Program: %s (adr=%x Value=%x)\n\r", Cmd == MX_Erase ? "Erase":"Write", Addr, Wert); ---*/

    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write1)) = MX_Enable_Rom_Write1_Data;
    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write2)) = MX_Enable_Rom_Write2_Data;

    if (Cmd == MX_Write_Buffer) {
        *((volatile unsigned short *)(Addr)) = Cmd;
        *((volatile unsigned short *)(Addr)) = Wert;
        return PROGRAM_ERROR_NO_ERROR;
    } else {
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write3)) = Cmd;
    }

    if(Cmd == MX_Erase) { /*--- clear chip erase ---*/
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write4)) = MX_Enable_Rom_Write4_Data;
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write5)) = MX_Enable_Rom_Write5_Data;
        *((volatile unsigned short *)(Addr)) = MX_SectorErase;
    } else {
        *((volatile unsigned short *)(Addr)) = Wert;
    }

    while (1) {
        ReadWert = *((volatile unsigned short *)Addr);
        if ((ReadWert & 0x40) != (*((volatile unsigned short *)Addr) & 0x40)) { /*--- Q6 still toggling ---*/
            if (ReadWert & 0x20) {  
                break;  /*--- Q5 set ---*/
            }
        } else {
            break;      /*--- Q6 not toggling ---*/
        } 
    }
    
    ReadWert = *((volatile unsigned short *)Addr);
    if (Wert == ReadWert) {
        return PROGRAM_ERROR_NO_ERROR;
    } else {
        iksFlashReset();
    }
    DebugPrintf("<FlashCmd>: %s Error: Addr 0x%x Read=%x Wert=%x ", Cmd == MX_Erase ? "Erase":"Write", Addr, ReadWert, Wert);

    return Error;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void delay(unsigned int units);
#define AMC_BASE                    KSEG1ADDR(0x19148000)
unsigned int Ikanos_Erase_Flash(volatile unsigned int from) {

    unsigned int retry = 0;

    from = KSEG1ADDR(from);

    DebugPrintf("[%s] from 0x%x\n", __FUNCTION__, from);

    while (retry < 10) {
        if (iks_Cmd(from, MX_Erase, 0xFFFF, PROGRAM_ERROR_CLEAR_FAILED) == PROGRAM_ERROR_CLEAR_FAILED) {
            switch (retry) {
                case 0:
                    /*--- Flashtiming ---*/
                    DebugPrintf("[reset Flashtiming] 0x%x 0x%x 0x%x\n", *(volatile unsigned int *)(AMC_BASE + 0), 
                                                                        *(volatile unsigned int *)(AMC_BASE + 4), 
                                                                        *(volatile unsigned int *)(AMC_BASE + 8));
                    break;
                case 1:
                    /*--- DSP Reset ---*/
                    DebugPrintf("[reset DSP]\n");
                    *(volatile unsigned int *)0xb9050300 = (1<<9)|(1<<25);  /*--- CPE Peripheral Interrupt Register ---*/
                    break;
                case 2:
                    /*--- DMA Reset ---*/
                    DebugPrintf("[reset DMA]\n");
                    *(volatile unsigned int *)0xb9120004 = (1<<1);          /*--- reset DMA ---*/
                    break;
                case 3:
                    /*--- EMAC Reset ---*/
                    DebugPrintf("[reset EMAC]\n");
                    *(volatile unsigned int *)0xb9110300 = (1<<15); /* GEMAC1 AP */
                    *(volatile unsigned int *)0xb9150300 = (1<<15); /* GEMAC2 AP */
                    break;
                case 4:
                    /*--- BMU Reset ---*/
                    DebugPrintf("[reset BMU]\n");
                    *(volatile unsigned int *)0xb9210300 = (1<<15); /* BMU AP    */
                    break;
                case 5:
                    /*--- Sec Reset ---*/
                    DebugPrintf("[reset SEC]\n");
                    *(volatile unsigned int *)0xb9100300 = (1<<15); /* SEC AP    */
                    break;
                case 6:
                    /*--- DSL Reset ---*/
                    DebugPrintf("[reset DSL]\n");
                    *(volatile unsigned int *)0xb9190300 = (1<<15); /* VDSL AP   */
                    *(volatile unsigned int *)0xb90000cc = 0; /* VDSL AP   */
                    break;
                case 7:
                    /*--- USB Reset ---*/
                    DebugPrintf("[reset USB]\n");
                    *(volatile unsigned int *)0xb9230010 =  (1<<1); /* USB EHCI   */
                    *(volatile unsigned int *)0xb9240804 =  0;      /* USB OHCI   */
                    break;
                case 8:
                    /*--- PCI Reset ---*/
                    DebugPrintf("[reset PCI]\n");
                    *(volatile unsigned int *)0xb9050700 = (1<<0); /* PCI   */
                    delay(100);
                    *(volatile unsigned int *)0xb9050700 = (3<<0); /* PCI   */
                    break;
                default:
                    break;

            }
            retry++;
        } else {
            return 0;
        }
    }
    return -1;
}

