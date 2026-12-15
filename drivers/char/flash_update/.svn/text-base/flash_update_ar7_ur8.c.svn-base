/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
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

#include <linux/mman.h>
#include <linux/vmalloc.h>

#include <linux/avm_led.h>

#include "flash16.h"

#include "urlader_config.h"
#include "cksum.h"
#include "flash_update.h"
#include "srloader.h"
#include "crc32-8.h"

#define UNCACHED     KSEG1ADDR
#define CACHED       KSEG0ADDR

#ifndef NDEBUG
#define DBG(args...)        DebugPrintf(args)
#else
#define DBG(args...)        /*--- DebugPrintf(args) ---*/
#endif

#if defined(FLASH_UPDATE_RAMTEST)
#include "ramtest.hex"
#endif

void DebugPrintf(const char * fmt, ...);
extern struct _Flash_Functions_    *Flash;

/*------------------------------------------------------------------------------------------*\
 * set_urlader_flash_address
 * in save_urlader_config wird die Urladerconfig gespeichert, damit sie beim Urladerupdate
 * nicht überschrieben wird.
 * beim Flashupdate wird sie nicht gebraucht
\*------------------------------------------------------------------------------------------*/
struct _save_urlader_config_ save_urlader_config;
unsigned int                 Delete_Default_Config = 1;

void set_urlader_flash_address(unsigned int bytes __attribute__((unused))) {

    return;
}

/*------------------------------------------------------------------------------------------*\
 * bei den Spansion-Flashs stimmt das Timing nicht, es kommt zu Abbrüchen beim Schreiben
 * wir prüfen auf einen Spansion-Flash und den Flash-Timing-Parameter
\*------------------------------------------------------------------------------------------*/

#define EMIF_BASE               0xA8610800
#define EMIF_ASYNC_CS2_OFF      0x10        
#define NEW_ASYNC_TIMING        0xB00581
#define CONFIG_ASYNC_BANK0      20      /*--- AR7 CS0 (FLASH) ---*/
#define URLADER_START_ADDRESS   0xb0000000
#define URLADER_CONFIG_START    0x580
#define URLADER_CONFIG_SIZE     1020
int flash_timing(void) {

    volatile unsigned int *async_timing = (volatile unsigned *)(EMIF_BASE+EMIF_ASYNC_CS2_OFF);

    DBG("[flash_timing] %s 0x%x\n", (Flash->Device.Manufacturer == SPANSION_MANUFACTURE_ID) ? "SPANSION" : "uninteressant", *async_timing);
    if ((Flash->Device.Manufacturer == SPANSION_MANUFACTURE_ID) && (*async_timing != NEW_ASYNC_TIMING)) {
        *async_timing = NEW_ASYNC_TIMING;
        DBG("new timing 0x%x\n", *async_timing);
        return -1;
    }
    return 0;

}

/*------------------------------------------------------------------------------------------*\
 * wir fixen das EMIF_ASYNC_CS0 -Timing im Urlader der Box, wir laden den Urlader, löschen
 * das Segment, patchen die UrladerConfig und schreiben alles wieder zurück
\*------------------------------------------------------------------------------------------*/
int set_new_flash_timing(unsigned char *buffer, unsigned int size) {

    unsigned char *urlader = (unsigned char *)URLADER_START_ADDRESS;
    unsigned int  *config_value;
    unsigned int  bytes;

    memcpy(buffer, urlader, size);          /*--- urlader lesen ---*/

    if (buffer[URLADER_CONFIG_START] == 0xFF) {     /*--- hat der Urlader eine Configuration ? ---*/
        DBG("[set_new_flash_timing] -> default_config no fix\n");
        return 0;
    }

    DBG("[set_new_flash_timing] fix config\n");
    config_value = (unsigned int *)&buffer[URLADER_CONFIG_START+CONFIG_ASYNC_BANK0];    /*--- Timing korrigieren ---*/
    
    DBG("[set_new_flash_timing] fix config 0x%x\n", *config_value);

    if (*config_value == NEW_ASYNC_TIMING) {
        DBG("[set_new_flash_timing] -> config_value == new_value - no fix\n");
        return 0;
    }

    *config_value = NEW_ASYNC_TIMING;
    if (Flash->Device.Erase_Cmd((volatile unsigned int)URLADER_START_ADDRESS) == PROGRAM_ERROR_CLEAR_FAILED) { /*--- urlader löschen ---*/
        DBG("[set_new_flash_timing] ERROR: erase failed\n");
        return -1;
    } 

    bytes = Flash->Write(URLADER_START_ADDRESS, buffer, size);      /*--- urlader neu schreiben ---*/
    if (bytes != size) {
        DBG("[set_new_flash_timing] ERROR: flash failed\n");
        return -1;
    }

    DBG("[set_new_flash_timing] config fixed\n");
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wir kopieren noch die Config aus dem orginalen Urlader in den "neuen" Urlader
\*------------------------------------------------------------------------------------------*/
int copy_urlader_config(struct _flash_update_parameter_ *parameter) {

    unsigned char *pdest = parameter->pfilebuffer;
    unsigned char *psrc  = (unsigned char *)URLADER_START_ADDRESS;
    
    pdest += URLADER_CONFIG_START;
    psrc  += URLADER_CONFIG_START;

    memcpy(pdest, psrc, URLADER_CONFIG_SIZE);

    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wir überprüfen den Header des updatefiles, die Checksumme und kopieren die Konfiguration
\*------------------------------------------------------------------------------------------*/
#define TEST    1       /*--- wird imageloader mit TEST aufgerufen, wird nichts kopiert nur getestet ---*/
#define HEADER_LEN  (3*sizeof(unsigned int))
int is_not_valid_urladerfile(struct _flash_update_parameter_ *parameter) {

    unsigned int start_address = 0;

    if (parameter->filelen < ((1<<16) + 2*HEADER_LEN)) {      /*--- 24 Byte Header (12 Bytes pre, 12 Bytes post) ---*/
        start_address = imageloader(parameter->filebuffer, parameter->filelen, TEST);
        DBG("len %d start_address 0x%x\n", parameter->len, start_address);
        switch (start_address) {
            case 0:
                DebugPrintf("urlader_checksum failed\n");
                return -1;
            case 0x94600700:
                /*--- die Checksumme des Urladerfiles ist OK, wir müssen die ersten 12 Bytes verwerfen ---*/
                /*--- und kopieren deshalb die Buffer um, die letzten 12 Bytes verwerfen wir über die filelen ---*/
                parameter->pfilebuffer += HEADER_LEN;
                parameter->filelen -= 2*HEADER_LEN;
                return 0;
        }
    }
    DebugPrintf("Error: urlader filelen\n");
    return -1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define RESET_BASE          0xA8611600
#define RESET_SWRC_OFF      0x04
void flash_update_reboot(void) {

    DebugPrintf("\n\r<reboot System>\n");
    (*(volatile unsigned int *)(RESET_BASE+RESET_SWRC_OFF)) = 1;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned char   *urlader_buffer;
int platform_init(unsigned int HWRevision __attribute__((unused))) {

    urlader_buffer = (unsigned char *)vmalloc(128 * 1024);    /*--- vorsichtshalber schon mal den Buffer reservieren ---*/
    if (!urlader_buffer)
        return -1;

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_exec(unsigned int value __attribute__((unused))) {

    unsigned int blocksize = Flash->GetBlockSize(URLADER_START_ADDRESS);

    if (!blocksize || (blocksize > (128 * 1024))) {
        DebugPrintf("[flash_update] Blocksize ERROR\n");
        return -1;
    }

    if (flash_timing()) {
        if (urlader_buffer)
            set_new_flash_timing(urlader_buffer, blocksize);
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int platform_exit(unsigned int value) {

#if defined(FLASH_UPDATE_RAMTEST)
    /*--- spezielle Behandlung für 7050: memtest ausführen ---*/
    if (value) { 
        unsigned int    *start = (unsigned int *)0x941646E0;
        unsigned int    *end;
        unsigned int    *src = urlader;     /*--- aus ramtest.hex ---*/

        end   = start + (sizeof(urlader)/sizeof(unsigned int));

        while (start < end) {       
            *start++ = *src++;          /*--- wir kopieren das Programm ---*/
        }

        {   /*--- flushDCache ---*/
            __asm__ __volatile__(
                    ".set noreorder\n\t"
                    ".set mips3\n\t"
                    "li     $4, 1024*16\n\t"
                    "li     $5, 16\n\t"
                    "li	    $6, 0x80000000\n\t"
                    "addu	$7, $6, $4\n\t"
                    "subu   $7, $5\n\t"
                    "1:\n\t"	
                    "cache	(0<<2 | 1), 0($6)\n\t" 
                    "bne	$6, $7, 1b\n\t"
                    "addu	$6, $5\n\t"
                    ".set mips0\n\t");
        }

        {   /*--- flushICache ---*/
            __asm__ __volatile__(
                    ".set noreorder\n\t"
                    ".set mips3\n\t"
                    "li     $4, 1024*16\n\t"
                    "li     $5, 16\n\t"
                    "li	    $6, 0x80000000\n\t"
                    "addu	$7, $6, $4\n\t"
                    "subu   $7, $5\n\t"
                    "1:\n\t"	
                    "cache	(0<<2 | 0), 0($6)\n\t" 
                    "bne	$6, $7, 1b\n\t"
                    "addu	$6, $5\n\t"
                    ".set mips0\n\t");
        }
         
        {   /*--- Exec code ---*/
            __asm__ __volatile__(
                    ".set noreorder\n\t"
                    ".set mips3\n\t"
                    "li $2, 0x941646E0\n\t"
                    "nop\n\t"
                    "jr $2\n\t"
                    "nop\n\t"
                    ".set mips0\n\t");
        }
    }
#endif

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern void (*_dma_cache_wback_inv)(unsigned long start, unsigned long size);
void InvalidateDCache(unsigned int addr, unsigned int len) {
    
    _dma_cache_wback_inv(addr, len);

}

