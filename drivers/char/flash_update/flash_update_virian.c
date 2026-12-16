/*------------------------------------------------------------------------------------------*\
 * spezifische Funktionen für virian/wasp
\*------------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "hw.h"
#if defined(CONFIG_MIPS_AR9344)
#include "ar9344_soc.h"
#endif
#include "urlader_config.h"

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

#if defined(CONFIG_MIPS_AR9344)
	(*(volatile unsigned int *)(AR9344_RESET_BASE + RESET_REQ_OFF)) = (AR9344_RESET_FULL_CHIP | AR9344_RESET_DDR);
#else
	(*(volatile unsigned int *)(AR7242_RESET_BASE + RESET_REQ_OFF)) = (AR7240_RESET_FULL_CHIP | AR7240_RESET_DDR);
#endif
     while (1);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_init(int value) {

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

