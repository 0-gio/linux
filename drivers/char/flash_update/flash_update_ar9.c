/*------------------------------------------------------------------------------------------*\
 * spezifische Funktionen für AR9
\*------------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "hw.h"
#include "urlader_config.h"
#include "flash16.h"

#include "hw_ebu.h"

#include <ifx_clk.h>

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

	(*(volatile unsigned int *)(RCU_BASE + RCU_RST_REQ_OFF)) = 0x40000008;
     while (1);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_init(int value) {

#if defined(CONFIG_MIPS_AR9)
    struct ebu_register   *ebu = (struct ebu_register *)UNCACHED(AR9_EBU_BASE_ADDR);
#else
    struct ebu_register   *ebu = (struct ebu_register *)UNCACHED(VR9_EBU_BASE);
#endif

    ebu->con0.Register =
        /*--- AR9_EBU_CONFIGURATION_REGISTER_ADSWP      | ---*/ /*--- Address Swapping on ---*/
        AR9_EBU_CONFIGURATION_REGISTER_PW(1)      | /*--- 16-bit Data Width Control ---*/
        AR9_EBU_CONFIGURATION_REGISTER_ALEC	(3)   | /*--- # Additional Setup cycles for Address Latch Enable ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_BCGEN(1)   | /*--- Byte Control Signal Timing Mode: Intel/Infineon ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITWRC(7) | /*--- # Write Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_WAITRDC(3) | /*--- # Read Wait States ---*/
        AR9_EBU_CONFIGURATION_REGISTER_HOLDC(3)   | /*--- # Hold Wait Cycles ---*/ 
        AR9_EBU_CONFIGURATION_REGISTER_RECOVC(3)  | /*--- # Recovery Cycles ---*/
        AR9_EBU_CONFIGURATION_REGISTER_CMULT(3);    /*--- Multiplier is 16 ---*/ 

    ebu->addr_sel0.Register =
        AR9_EBU_ADDRESS_SELECT_REGISTER_BASE(0x10000) | /*--- Flash Base 0xb0000000 >> 12 ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_MASK(3)       | /*--- Address Mask der BASE ab Bit 26 abwärts (Bit 31-27 immer signigikant)  ---*/
        AR9_EBU_ADDRESS_SELECT_REGISTER_REGEN;          /*--- Memory Region Enabled ---*/

    ebu->con0.Bits.wrdis = 0;  /*--- Write Protection aus ---*/
    ebu->con1.Bits.wrdis = 0;  /*--- Write Protection aus ---*/

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_exec(int value) {

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_exit(int value) {

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void (*_dma_cache_wback_inv)(unsigned long start, unsigned long size);
void InvalidateDCache(unsigned int addr, unsigned int len) {
    
    _dma_cache_wback_inv(addr, len);

}

