#include "_stdio.h"
#include "urlader_config.h"
#include "flash16.h"
#include "queue.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "hw.h"
#include "target.h"

#include "ar7240_soc.h"
#include "ar7240_flash.h"

#include "hw_spi.h"

#ifndef NDEBUG
#define DEBUG_SPI
#define DBG_SPI(...)        /*--- DebugPrintf(__VA_ARGS__) ---*/
#else
#define DBG_SPI(...)        /*--- DebugPrintf(__VA_ARGS__) ---*/
#endif

#define FLASH_BASE          UNCACHED(FLASH_BASE_ADDRESS)


extern struct _save_urlader_config_ save_urlader_config;
extern unsigned int                 Delete_Default_Config;
extern struct _Flash_Functions_    *Flash;

struct _Flash_Functions_            spi_Flash;

#define SPI_BIG_ENDIAN

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline void ar7240_spi_data_out(unsigned int data, int bits) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));
    int databit;

    while (bits--) {
        databit = (data & (1<<bits)) ? 1:0;
        SPI->IO.Register = AR7240_SPI_CE_LOW | databit;
        __asm__ __volatile__ ("nop\n\t");
        SPI->IO.Register = AR7240_SPI_CE_HIGH | databit;
        __asm__ __volatile__ ("nop\n\t");
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static uint32_t read_id(void) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));
    uint32_t id;

    SPI->SEL.Register = 1;
    SPI->IO.Register = AR7240_SPI_CS_DIS;
    SPI->IO.Register = AR7240_SPI_CE_LOW;
    ar7240_spi_data_out(SPI_READ_ID, 32);
    id = SPI->DATA;
    SPI->IO.Register = AR7240_SPI_CE_LOW;
    SPI->IO.Register = AR7240_SPI_CS_DIS;
    SPI->SEL.Register = 0;
    return id;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void spi_cmd_simple(unsigned int cmd) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));

    SPI->IO.Register = AR7240_SPI_CS_DIS;
    SPI->IO.Register = AR7240_SPI_CE_LOW;
    ar7240_spi_data_out(cmd, 8);
    SPI->IO.Register = AR7240_SPI_CE_LOW;
    SPI->IO.Register = AR7240_SPI_CS_DIS;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned char spi_read_status(void) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));
    unsigned int status;

    SPI->IO.Register = AR7240_SPI_CE_LOW;
    ar7240_spi_data_out(SPI_READ_STATUS << 8, 16);
    status = SPI->DATA & 0xFF;
    SPI->IO.Register = AR7240_SPI_CE_LOW;
    SPI->IO.Register = AR7240_SPI_CS_DIS;
    return status;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_read(unsigned int address, unsigned char *pdata, unsigned int len) {

    memcpy(pdata, (unsigned char *)address, len);
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_GetBlockSize(unsigned int address) {

    int i;
    unsigned int regions = 0;
    
    address = UNCACHED(address);

    if((address >= FLASH_BASE) && (address < (FLASH_BASE + spi_Flash.Device.Size))) {
        for (i=0;i<spi_Flash.Device.Geometry.num_erase_regions;i++) {
            regions += spi_Flash.Device.Geometry.erase_regions[i].size; 
            if (address < (FLASH_BASE + regions))
                return spi_Flash.Device.Geometry.erase_regions[i].blk_size;
        }
    }
    return(0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_not_free(unsigned int start_address, unsigned int len) {

    unsigned int end = start_address + len;
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int *data, i;

    DBG_SPI("[%s] addr 0x%x end 0x%x", __FUNCTION__, start_address, end);
    
    while (start_address < end) {
        spi_read(start_address, buffer, FLASH_BUFFER_SIZE);
        data = (unsigned int *)buffer;
        for (i=0;i<(FLASH_BUFFER_SIZE>>2);i++) {
            if(*data != -1) {
                /*--- DebugPrintf("[%s] i=%d\n", __FUNCTION__, i); ---*/
                return TRUE;
            }
            data++;
        }
        start_address += FLASH_BUFFER_SIZE;
    }

    DBG_SPI("[%s] all free\n", __FUNCTION__);
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_write_byte(unsigned int address, unsigned char *pdata) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));
    unsigned char status;
    unsigned char buffer;
    
    address &= ~0xFF000000;

    if ((address >= save_urlader_config.start_addr) && (address < save_urlader_config.end_addr)) {
        if (!Delete_Default_Config) {
            *pdata = save_urlader_config.data[address - save_urlader_config.start_addr];
        }
    }

    SPI->SEL.Register = 1;
    spi_cmd_simple(SPI_WRITE_ENABLE);

    SPI->IO.Register = AR7240_SPI_CE_LOW;
    ar7240_spi_data_out(SPI_PAGE_PROGRAM + address, 32);

    ar7240_spi_data_out(*pdata, 8);

    SPI->IO.Register = AR7240_SPI_CE_LOW;
    SPI->IO.Register = AR7240_SPI_CS_DIS;

    while (1) {
        status = spi_read_status();
        if (!(status & WIP))
            break;
    }
    SPI->SEL.Register = 0;

    {
        volatile unsigned int dummy = *(volatile unsigned int *)(FLASH_BASE);
        status = (unsigned char) dummy;     /*--- damit der compiler nicht meckert ---*/
        /*--- DebugPrintf("dummy 0x%x\n", dummy); ---*/
    }

    spi_read(address + FLASH_BASE, &buffer, 1);
    if (buffer != *pdata) {
        DebugPrintf("\n<Flash>: B Error: Addr 0x%x should=0x%x read=0x%x\n", address + FLASH_BASE, *pdata, buffer);
        return 0;
    }

    return 1;
    
}

/*------------------------------------------------------------------------------------------*\
 * wir schreiben hier die Daten immer 32 Bit weise
\*------------------------------------------------------------------------------------------*/
unsigned int spi_write_block(unsigned int address, unsigned char *data, unsigned int datalen) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int *pData;
    unsigned int SectorSize = spi_GetBlockSize(address);
    unsigned int  BufferSize;
    int i, status = 0;

    address &= ~0xFF000000;

    /*--- DebugPrintf("[%s] 0x%x\n", __FUNCTION__, address); ---*/

    if (spi_Flash.Device.Blockmode)
        BufferSize = spi_Flash.Device.Geometry.writeBuffer_size;
    else
        BufferSize = sizeof(unsigned short);

    if (!SectorSize) {
        DebugPrintf("[%s] Error: <sector_size == 0 Addr 0x%x>\n", __FUNCTION__, address);
        return 0;
    }

    if (datalen > BufferSize) {
        DebugPrintf("Error: <len %d > BufferSize %d>\n", datalen, BufferSize);
        return 0;
    }
        
    if ((unsigned int)data & 3) {
        memset(buffer, 0xff, FLASH_BUFFER_SIZE);
        memcpy(buffer, data, datalen);         /*--- die Daten aligned in den Buffer kopieren ---*/
        pData = (unsigned int *)&buffer;
    } else {
        pData = (unsigned int *)data;
    }

    /*--- wir dürfen nicht über eine Sectorgrenze schreiben ---*/
    if ((address % SectorSize) && (datalen > (address % SectorSize))) {
        datalen -= address % SectorSize;
    }

    /*--- nicht über die Grenze des Writebuffers schreiben ---*/
    if ((address % BufferSize) && (datalen > (BufferSize - (address % BufferSize)))) {
        datalen = (BufferSize - (address % BufferSize));
    }

#if 0
    spi_read(FLASH_BASE + address, buffer, datalen);
    for (i=0;i<datalen;i++)
        DebugPrintf(" 0x%x", buffer[i]);
    DebugPrintf("\n\n");
    for (i=0;i<datalen;i++)
        DebugPrintf(" 0x%x", data[i]);
    DebugPrintf("\n\n");
#endif

    SPI->SEL.Register = 1;
    spi_cmd_simple(SPI_WRITE_ENABLE);

    SPI->IO.Register = AR7240_SPI_CE_LOW;
    ar7240_spi_data_out(SPI_PAGE_PROGRAM + address, 32);

    for (i=0;i<(datalen>>2);i++) {
        /*--- DebugPrintf("[spi_write_block] 0x%x\n", *(unsigned int *)pData); ---*/
        ar7240_spi_data_out(*(unsigned int *)pData, 32);
        pData++;
    }

    SPI->IO.Register = AR7240_SPI_CE_LOW;
    SPI->IO.Register = AR7240_SPI_CS_DIS;

    while (1) {
        status = spi_read_status();
        if (!(status & WIP) && !(status & WEL))
            break;
    }
    SPI->SEL.Register = 0;

    {
        volatile unsigned int dummy = *(volatile unsigned int *)(FLASH_BASE);
        status = (unsigned char) dummy;     /*--- damit der compiler nicht meckert ---*/
        /*--- DebugPrintf("dummy 0x%x\n", dummy); ---*/
    }

    /*--- zum Schluss noch alles Vergleichen ---*/
    spi_read(FLASH_BASE + address, buffer, datalen);
    if (memcmp((char *)buffer, (char *)data, datalen)) {
/*--- #if 0 ---*/
        for (i=0;i<datalen;i++)
            DebugPrintf(" 0x%x", data[i]);
        DebugPrintf("\n\n");
        for (i=0;i<datalen;i++)
            DebugPrintf(" 0x%x", buffer[i]);
/*--- #endif ---*/
        DebugPrintf("\n<FlashBlock>: %d Error: Addr 0x%x should=0x%B read=0x%B\n", 
                datalen, FLASH_BASE + address, data, buffer);
        return 0;
    }

    DBG_SPI("[spi_write_block] wrote %d\n", datalen);
    return datalen;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_write(unsigned int addr, unsigned char *pdata, unsigned int len) {

    unsigned int Bytes = 0;
    unsigned int written, write, address;
    int           config_area, config_len;
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int  buffersize = spi_Flash.Device.Geometry.writeBuffer_size;

    address = addr;

    DBG_SPI("[spi_write] address 0x%x len %d pdata 0x%p\n", address, len, pdata);
    while (Bytes < len) {
        if ((address & 3) || ((len - Bytes) < 4)) {     /*--- byteweise lesen ---*/
            DBG_SPI("[spi_write] Bytes addr 0x%x pdata 0x%p\n", address, pdata);
            written = spi_write_byte(address, pdata);
        } else {
            write = (len - Bytes) > buffersize ? buffersize : (len - Bytes);
            write &= ~3;
            DBG_SPI("[spi_write] Integer 0x%x len %d\n", address, write);

            config_area = (address -  save_urlader_config.start_addr); 

            if (!Delete_Default_Config && (config_area >= 0) && (config_area < save_urlader_config.size)) {
                config_len = save_urlader_config.size - config_area;
                config_len = (config_len > buffersize) ? buffersize : config_len;
                /*--- wir dürfen maximal "write" Bytes schreiben ---*/
                config_len = (config_len > write) ? write : config_len; 
                memcpy(buffer, 
                        &save_urlader_config.data[address - save_urlader_config.start_addr], config_len);
                written = spi_write_block((unsigned int)address, buffer, config_len);
            } else {
                if (save_urlader_config.size && (config_area < 0) && ((address + write) > save_urlader_config.start_addr)) {
                    /*--- wir würden in den Configbereich hineinschreiben - also write verkleinern ---*/
                    write = save_urlader_config.start_addr - address;
                }
                written = spi_write_block(address, pdata, write);
            }
        }
        address += written;
        pdata += written;
        Bytes += written;

        if (written == 0) {
            DebugPrintf("[%s] <ERROR: Flash write aborted 0x%x>\n", __FUNCTION__, (int)address);
            break;
        }
    }

    InvalidateDCache(addr, len);
    return Bytes;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_erase_cmd(volatile unsigned int address) {

    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));
    unsigned char status;
    unsigned int  ret = PROGRAM_ERROR_NO_ERROR;
    unsigned int  blocksize = spi_GetBlockSize(address);
    unsigned int  spi_addr = address & ~0xFF000000;

    SPI->SEL.Register = 1;
    spi_cmd_simple(SPI_WRITE_ENABLE);   /*--- WRITE_ENABLE muss nicht gelöscht werden ---*/ 

    DBG_SPI("[%s] 0x%x\n", __FUNCTION__, spi_addr);

    SPI->IO.Register = AR7240_SPI_CE_LOW;
    ar7240_spi_data_out(SPI_SECTOR_ERASE + spi_addr, 32);
    SPI->IO.Register = AR7240_SPI_CE_LOW;
    SPI->IO.Register = AR7240_SPI_CS_DIS;

    while (1) {
        status = spi_read_status();
        if (!(status & WIP) && !(status & WEL))
            break;
    }
    SPI->SEL.Register = 0;
    
    {
        volatile unsigned int dummy = *(volatile unsigned int *)(FLASH_BASE);
        /*--- DebugPrintf("[%s] dummy 0x%x\n", __FUNCTION__, dummy); ---*/
        status = (unsigned char) dummy;     /*--- damit der compiler nicht meckert ---*/
    }

    if (spi_not_free(UNCACHED(address), blocksize)) {
        DebugPrintf("[%s] erase failed\n", __FUNCTION__);
        return PROGRAM_ERROR_WRITE_FAILED;
    } 

    return ret;
}

/*------------------------------------------------------------------------------------------*\
 * wir lesen das Status-Register und entscheiden dann, was zu tun ist
\*------------------------------------------------------------------------------------------*/
void spi_reset(void) {

    DebugPrintf("[%s] not used\n", __FUNCTION__);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void spi_init (void) {
    
    struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR7242_SPI_BASE));

    SPI->SEL.Register = 1;
    SPI->CONTROL.Register = 0x43;
    SPI->SEL.Register = 0;

    return;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash_device(void) {

    unsigned int flash_data;

#if defined(FLASH_UPDATE_DRIVER)
    Flash = &spi_Flash;
#else
    Flash = get_flash_device(TYPE_SPI);
#endif

    spi_init();

    flash_data = read_id();

    DBG_SPI("[%s] FlashID 0x%x\n", __FUNCTION__, flash_data & 0xFFFFFF);

    switch (flash_data & 0x00FFFF00) {
        case ((MX_MANUFACTURE_ID << 16) + (MX_MEMORY_TYPE_SPI << 8)):
            DBG_SPI("[%s] Manufacturer MX\n", __FUNCTION__);
            Flash->Device.Manufacturer = MX_MANUFACTURE_ID;
            Flash->Device.ID = MX_MEMORY_TYPE_SPI;
            Flash->Device.Size = 1<<(flash_data & 0xFF);
            Flash->Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash->Device.Geometry.num_erase_regions = 1;
            Flash->Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash->Device.Geometry.erase_regions[0].size = Flash->Device.Size;
            Flash->Device.Geometry.erase_regions[0].blk_num = Flash->Device.Size / 0x10000;
                    /*--- flash->Device.Geometry.erase_regions[i].blk_size * flash->Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash->Device.Organisation = UNIFORM_FLASH;
            Flash->Device.Blockmode = TRUE;

            break;
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_II_SPI << 8)):
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_SPI << 8)):
            DBG_SPI("[%s] Manufacturer SPANSION\n", __FUNCTION__);
            Flash->Device.Manufacturer = SPANSION_MANUFACTURE_ID;
            Flash->Device.ID = SPANSION_MEMORY_TYPE_SPI;
            Flash->Device.Size = 1<<(flash_data & 0xFF);
            Flash->Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash->Device.Geometry.num_erase_regions = 1;
            Flash->Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash->Device.Geometry.erase_regions[0].size = Flash->Device.Size;
            Flash->Device.Geometry.erase_regions[0].blk_num = Flash->Device.Size / 0x10000;
                    /*--- flash->Device.Geometry.erase_regions[i].blk_size * flash->Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash->Device.Organisation = UNIFORM_FLASH;
            Flash->Device.Blockmode = TRUE;

            break;
        default:
            DebugPrintf("[init_spi] <no valid flash detected>\n");
            return FLASH_ID_FAILED;
    }

    Flash->Device.Program_Cmd = 0;       /*--- gibt es so nicht ---*/
    Flash->Device.Erase_Cmd = spi_erase_cmd;      
    Flash->Write = spi_write;
    Flash->Read = spi_read;
    Flash->Erase = Erase;
    Flash->Reset = spi_reset;
    Flash->not_free = spi_not_free;
    Flash->GetBlockSize = spi_GetBlockSize;

    return FLASH_SUCCESS;

}

