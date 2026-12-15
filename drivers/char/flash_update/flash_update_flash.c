/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#include <linux/version.h>
#include <linux/autoconf.h>
#include <linux/module.h>
#include <linux/kernel.h>
#undef printk
#include <linux/init.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <asm/uaccess.h>
#include <linux/slab.h>
#include <linux/fs.h>

#include <linux/avm_led.h>

#include "flash16.h"

#include "cksum.h"
#include "flash_update.h"
#include "srloader.h"
#include "crc32-8.h"

#define UNCACHED     KSEG1ADDR
#define CACHED       KSEG0ADDR

#ifndef NDEBUG
#define DBG(args...)        /*--- DebugPrintf(args) ---*/
#else
#define DBG(args...)        /*--- DebugPrintf(args) ---*/
#endif

void DebugPrintf(const char * fmt, ...);
void led_toggle(unsigned int leds);

#if defined(FLASH_UPDATE_UPDATE_URLADER)
int copy_urlader_config(struct _flash_update_parameter_ *parameter);
int is_not_valid_urladerfile(struct _flash_update_parameter_ *parameter);
#endif /*--- #if defined(FLASH_UPDATE_UPDATE_URLADER) ---*/

#if defined(CONFIG_MIPS_FUSIV)
extern unsigned int Ikanos_Erase_Flash(unsigned int from);
#endif

struct _Flash_Functions_    *Flash;
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void delay(unsigned int units) {
	volatile unsigned int  ii;
	for (ii = 0; ii < units; ii++);
}

/*------------------------------------------------------------------------------------------*\
 * 1. pruefen ob ein Block leer ist
 * 2. evtl. loeschen des Blocks
 * 3. flashen des Blocks
\*------------------------------------------------------------------------------------------*/
int flash_file(struct _flash_update_parameter_ *parameter) {

    unsigned int from = UNCACHED(parameter->address);
    unsigned int flash_end = from + parameter->len;     /*--- parameter->len != parameter->filelen !!! ---*/
    unsigned int file_end = from + parameter->filelen;  /*--- wir löschen den Flash bis parameter->len ---*/
    unsigned int len, blocksize;
    unsigned int led_status = 0;
    int bytes;

    DBG("[flash_file] from 0x%x to 0x%x\n", from, flash_end);

    switch (parameter->fw_sort) {
        case urlader_adam2:
            return 1;       /*--- wir flashen keinen "adam2" Urlader ---*/
        case urlader_eva:
#if !defined(FLASH_UPDATE_UPDATE_URLADER)
            return 1;       /*--- noch kein Urladerupdate beim Ikanos ---*/
#else
            if(is_not_valid_urladerfile(parameter)) {
                DebugPrintf("[flash_file] no urlader_file found\n");
                return 1;
            }
            copy_urlader_config(parameter);
            /*--- kein break ---*/
#endif
        case firmware:
            while (from < flash_end) {
                blocksize = Flash->GetBlockSize(from);
                DBG("test from 0x%x blocksize 0x%x\n", from, Flash->GetBlockSize(from));
                if (blocksize) {
                    if (Flash->not_free(from, blocksize)) {
                        DBG("erase 0x%x\n", from);
                        if (Flash->Device.Erase_Cmd((volatile unsigned int)from) == PROGRAM_ERROR_CLEAR_FAILED) {
                            DebugPrintf("[flash_file] ERROR: erase failed\n");
#if defined(CONFIG_MIPS_FUSIV)
                            if (Ikanos_Erase_Flash(from)) {
                                return -1;
                            }
#else
                            return -1;
#endif
                        }    
                    }
                    if (from < file_end) {      /*--- wir flashen blockweise ---*/
                        len = ((from + blocksize) < file_end) ? blocksize : file_end - from;
                        DBG("[flash_file] from 0x%x filelen %d\n", from, len);
                        bytes = Flash->Write(from, parameter->pfilebuffer, len);
                        if (bytes < 0)
                            return -1;
                        else                    /*--- (blocksize - bytes) == 0 außer beim letzten Block! ---*/
                            bytes += blocksize - bytes;     /*--- letzen Block nichts mehr schreiben, Inhalt 0xFF ---*/
                    } else {
                        bytes = blocksize;  /*--- das Ende des Files ist erreicht, nur noch Sectorerase wenn notwendig ---*/
                    }
                    DebugPrintf(".");
                    from += bytes;
                    parameter->pfilebuffer += bytes;
                } else
                    return -1;              /*--- wenn blocksize==0 stimmt etwas nicht! ---*/

                led_status = handle_led(parameter, led_status);
            } 
            break;
    }

    return 0;
}
