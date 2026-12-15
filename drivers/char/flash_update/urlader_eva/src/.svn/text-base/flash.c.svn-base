/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "hw.h"
#include "urlader_config.h"
#include "flash16.h"
#include "queue.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "target.h"
#include "main.h"
#include "crc32-8.h"
#include "srloader.h"
#include "shell.h"

extern Queue free_Queue;
extern Queue ftp_Cmd_Queue;
Queue flash_Queue;
unsigned int Delete_Default_Config = FALSE;

/*------------------------------------------------------------------------------------------*\
 * Speicherplatz für die Urlader- konfiguration
\*------------------------------------------------------------------------------------------*/
struct _save_urlader_config_        save_urlader_config;

struct _Flash_Functions_            *Flash;
extern struct _urlader_config_      *urlader_config; 
extern char Prompt[64];

#ifndef NDEBUG
/*--- #define DEBUG_FLASH ---*/
#define DEBUG_CONFIG
#define DBG_FLASH(args...)  /*--- DebugPrintf(args) ---*/
#else
#define DBG_FLASH(args...)  /*--- DebugPrintf(args) ---*/
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short getwritebuffer_use(void) {

#if !defined(EEPROM)
    return Flash->Device.Blockmode ? FEATURE_BUFFER_WRITE : 0;
#else
    return 0;
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int getflashsize(void) {
    return Flash->Device.Size;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash(void) {

    flash_Queue.head = flash_Queue.tail = NULL;
    flash_Queue.size = 0;
#ifdef QUEUE_NAME
    flash_Queue.name = "flash_Queue";
#endif

    return init_flash_device();
} 

/*------------------------------------------------------------------------------------------*\
 * anlegen eines leeren JFFS2, geht 1000mal schneller als im Kernel
\*------------------------------------------------------------------------------------------*/
#if !defined(EEPROM)
#define JFFS2_TOKEN_LEN     12
#if defined(BIG_ENDIAN)
#define JFFS2_TOKEN         { \
                            /*--- offset  0 ---*/  0x19, 0x85, 0x20, 0x03, \
                            /*--- offset  4 ---*/  0x00, 0x00, 0x00, 0x0c, \
                            /*--- offset  8 ---*/  0xf0, 0x60, 0xdc, 0x98  \
                            }
#endif /*--- #if defined(BIG_ENDIAN) ---*/
#if defined(LITTLE_ENDIAN)
#define JFFS2_TOKEN         { \
                            /*--- offset  0 ---*/  0x85, 0x19, 0x03, 0x20, \
                            /*--- offset  4 ---*/  0x0C, 0x00, 0x00, 0x00, \
                            /*--- offset  8 ---*/  0xB1, 0xB0, 0x1E, 0xE4  \
                            }
                              
#endif /*--- #if defined(LITTLE_ENDIAN) ---*/

void create_jffs2(unsigned int jffs2_size) {

    unsigned int blocksize = Flash->GetBlockSize(urlader_mtds[1].start);
    unsigned char jffs2_token[JFFS2_TOKEN_LEN] = JFFS2_TOKEN;
    unsigned int jffs2_len = jffs2_size * (1<<16);
    unsigned int jffs2_end = urlader_mtds[1].start + urlader_mtds[1].size;
    unsigned int addr = jffs2_end - jffs2_len;

    if (check_address(addr, addr + jffs2_len, JFFS2_CHECK, sizeof(unsigned int))) {
        if (!Flash->not_free(addr, jffs2_len)) {
            DebugPrintf("<create jffs2 from 0x%x len 0x%x jffs2_size %d>", addr, jffs2_len, jffs2_size);
            /*--- alles i.O. jffs2 schreiben ---*/
            while (addr < jffs2_end) {
                if (Flash->Write(addr, jffs2_token, JFFS2_TOKEN_LEN) != JFFS2_TOKEN_LEN) {
                    DebugPrintf("<ERROR: write JFFS2>\n");
                    return;
                }
                addr += blocksize;
            }
        } 
    }
    return;
}
#endif /*--- #if !defined(EEPROM) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int Erase(unsigned int start, unsigned int end) {

    int ret = PROGRAM_ERROR_NO_ERROR;
    unsigned int blocksize, size, start_address;

    start_address = start;
    size = end - start;

    while (start < end) {
        blocksize = Flash->GetBlockSize(start);
        if (blocksize) {
            if (Flash->not_free(start, blocksize))
                if ((ret = Flash->Device.Erase_Cmd((volatile unsigned int)start)) != PROGRAM_ERROR_NO_ERROR)
                    break;      /*--- hier ist was schief gegangen ---*/
#if defined(CONFIG_MIPS_AR7)
        } else if (is_Vlynq_Eeprom_Boot()) {
            memset((char *)CACHED(start), 0xff, size);   /*--- wir haben gar keinen Flash ---*/
            return PROGRAM_ERROR_NO_ERROR;
#endif
        } else {
            ret = FLASH_ERASE_REGIONS;
            break;              /*--- hier ist was schief gegangen ---*/
        } 
        start += blocksize;
    }
#ifdef DEBUG_FLASH
    if (ret)
        DebugPrintf("Formatting Flash disk Failed! 0x%x\n", ret);
#endif

#if !defined(ARM1176)
    InvalidateDCache(start_address, size);
#endif
    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern struct _Flash_Functions_  nor_Flash;
extern struct _Flash_Functions_  nand_Flash;
extern struct _Flash_Functions_  spi_Flash;
void set_flash_type(enum flash_type Type) {

    switch (Type) {
        case TYPE_NOR:
#if !defined(USE_NAND) && !defined(USE_SPI)
            DBG_FLASH("%s -> NOR\n", __FUNCTION__);
            Flash = &nor_Flash;
#else
            DBG_FLASH("%s -> NOR_Flash not usable\n", __FUNCTION__);
#endif
            break;
        case TYPE_NAND:
#if defined(USE_NAND)
            DBG_FLASH("%s -> NAND\n", __FUNCTION__);
            Flash = &nand_Flash;
#else
            DBG_FLASH("%s -> NAND_Flash not usable\n", __FUNCTION__);
#endif
            break;
        case TYPE_SPI:
#if defined(USE_SPI)
            DBG_FLASH("%s -> SPI\n", __FUNCTION__);
            Flash = &spi_Flash;
#else
            DBG_FLASH("%s -> SPI_Flash not usable\n", __FUNCTION__);
#endif
            break;
        default:
            DBG_FLASH("%s -> unknown Type not usable\n", __FUNCTION__);
            break;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _Flash_Functions_ *get_flash_device(enum flash_type Type) {

    switch (Type) {
        case TYPE_NOR:
#if !defined(USE_NAND) && !defined(USE_SPI)
            DBG_FLASH("%s -> NOR\n", __FUNCTION__);
            return &nor_Flash;
#else
            DBG_FLASH("%s -> NOR_Flash not usable\n", __FUNCTION__);
            return 0;
#endif
        case TYPE_NAND:
#if defined(USE_NAND)
            DBG_FLASH("%s -> NAND\n", __FUNCTION__);
            return &nand_Flash;
#else
            DBG_FLASH("%s -> NAND_Flash not usable\n", __FUNCTION__);
            return 0;
#endif
        case TYPE_SPI:
#if defined(USE_SPI)
            DBG_FLASH("%s -> SPI\n", __FUNCTION__);
            return &spi_Flash;
#else
            DBG_FLASH("%s -> SPI_Flash not usable\n", __FUNCTION__);
            return 0;
#endif
        default:
            DBG_FLASH("%s -> unknown Type not usable\n", __FUNCTION__);
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int flash_Poll(void) {

    Item        *buffer;
    flash_Addr  Address;
    unsigned int ret;
#if !defined(EEPROM)
    unsigned int blocksize;
#endif

    if (flash_Queue.size) {
        buffer = Dequeue_Buffer(&flash_Queue);
        memcpy(&Address, buffer->pData, sizeof(flash_Addr));

        switch (buffer->type) {
            case CRC_CHECK:

                DBG_FLASH("CRC_CHECK from 0x%x to 0x%x\n", Address.start, Address.end);

                ret = crc32_check((unsigned char*)Address.start, (unsigned char*)Address.end);

#if !defined(USE_NAND)
                make_checksum(urlader_mtds[1].start, urlader_mtds[1].size, 1);
#endif
               
                Enqueue_Message(buffer->DataHandler, buffer->DataHandler, CRC_CHECK, (unsigned char *)&ret, sizeof(ret));
                break;

            case SERASE:

                DBG_FLASH("[%s] erase from 0x%x to 0x%x\n", __FUNCTION__, Address.start, Address.end);

#if defined(EEPROM)     /*--- hier gibt es nichts zu löschen ---*/
                Enqueue_Message(buffer->DataHandler, buffer->DataHandler, SERASE_SUCCESS, 0, 0); 
#else
                blocksize = Flash->GetBlockSize(Address.start);
                if (blocksize) {

                    DBG_FLASH("[%s] Erasing from 0x%x len 0x%x\n", __FUNCTION__, Address.start, blocksize);
                    DebugPrintf(".");

                    if (Flash->not_free(Address.start, blocksize)) {
                        DBG_FLASH("not free\n");
                        ret = Flash->Device.Erase_Cmd((volatile unsigned int)Address.start);
                    } else {
                        DBG_FLASH("free\n");
                        ret = PROGRAM_ERROR_NO_ERROR;
                    }

                    if (ret != PROGRAM_ERROR_CLEAR_FAILED) {
                        Address.start += blocksize;
                        if (Address.start < Address.end) {
                            DBG_FLASH("enqueue new Message\n");
                            Enqueue_Message(&flash_Queue, buffer->DataHandler, buffer->type, (unsigned char *)&Address, sizeof(flash_Addr));
                        } else {
                            DBG_FLASH("\nErase Successful.\n");
                            Enqueue_Message(buffer->DataHandler, buffer->DataHandler, SERASE_SUCCESS, 0, 0); 
                            DebugPrintf("\n%s >", Prompt);
                        }
                    } else {
                        DebugPrintf("\n<Flash Erase Failed 0x%x>\n", Address.start);
                        Enqueue_Message(buffer->DataHandler, buffer->DataHandler, SERASE_FAILED, 0, 0);
                    }
                } else {
                    DBG_FLASH("no flash blocksize available\n");
                }
#endif  /*--- #else ---*/ /*--- #if defined(EEPROM) ---*/
                break;
        }   /*--- switch ---*/
        Enqueue_Buffer(&free_Queue, buffer);
    }
    return flash_Queue.size;
}

