/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "urlader_config.h"
#include "flash16.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "hw.h"
#include "hw_spi.h"
#include "target.h"
#include "urlader_loader.h"
#include "sio.h"

#ifndef NDEBUG
#define DEBUG_SPI
#define DBG_SPI(...)        /*--- DebugPrintf(__VA_ARGS__) ---*/
#else
#define DBG_SPI(...) 
#endif

#if defined(ARM1176)
#define WAIT()               while (SPI->status.Bits.busy)
#else
#define WAIT()              (while (SPI->status.Bits.busy || !SPI->status.Bits.wc))
#endif

struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(SPI_BASE));
extern struct _hw_gpio *GPIO;

struct _Flash_Functions_    Flash;

extern unsigned int END_FLASH_FKT;
extern unsigned int URLADER_START;

static unsigned char *urlader = (unsigned char *)&URLADER_START;

#define memcpy flash_memcpy
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int strcmp(const char *s1,const char *s2) {

	while (*s1 || *s2)
	    if (*s1++ != *s2++)
    		return (*--s1 - *--s2);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void *memset(void *dest, int value, size_t count) {
    unsigned char *_dest = (unsigned char *)dest;
    while(count--) *_dest++ = (unsigned char)value;
    return dest;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void *memcpy(void *Dest, const void *Source, size_t Count) {
    unsigned char *_Dest   = (unsigned char *)Dest;
    unsigned char *_Source = (unsigned char *)Source;
    while(Count--)
        *_Dest++ = *_Source++;
    return Dest;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int memcmp(char *ptr1, char *ptr2, int len) {
    while(len--) {
        if(*ptr1 > *ptr2) return 1;
        if(*ptr1 < *ptr2) return -1;
        ptr1++, ptr2++;
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int config_empty(unsigned char *address) {

    int i;
    unsigned char *p = address;

    for(i=0;i<URLADER_CONFIG_SIZE;i++) {
        if (*p++ != 0xFF)
            return FALSE;
    }

    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
 * die Defaultconfig wird in den urlader kopiert, anschliessend wird der Urlader geflasht
\*------------------------------------------------------------------------------------------*/
int copy_config(unsigned int *pconfig, unsigned char *pDatabuffer) {

    struct _config_tab_ {
        unsigned int version;
        unsigned int default_config;
        unsigned int end_flash;
        unsigned int ram_start;
    };

    struct _config_tab_ *config_tab;
    unsigned int *tab_off;
    unsigned int config_offset;

    DebugPrintf("\n[copy_config] pconfig 0x%x pDatabuffer 0x%x Urlader_start 0x%x\n", pconfig, pDatabuffer, &URLADER_START);

    tab_off = (unsigned int *)&urlader[URLADER_CONFIG_BASE + URLADER_CONFIG_SIZE];

    if (*tab_off && (*tab_off != (unsigned int)(-1)) && (*tab_off & 0xFFFF)) { 
#if defined(ARM926) || defined(ARM1176)
       config_tab = (struct _config_tab_ *)&urlader[(*tab_off - START_ADDR) & 0xFFFF];
#else
       config_tab = (struct _config_tab_ *)&urlader[*tab_off & 0xFFFF];
#endif
        DebugPrintf("config_tab 0x%x version 0x%x 0x%x 0x%x 0x%x\n", config_tab, 
                                                                     config_tab->version, 
                                                                     config_tab->default_config,
                                                                     config_tab->end_flash,
                                                                     config_tab->ram_start);
        if (config_tab->version == 1) {
            config_offset = ((config_tab->default_config) - (config_tab->ram_start) + (config_tab->end_flash)) & 0xFFFF;
            DebugPrintf("config_offset 0x%x\n", config_offset);
            if (config_empty(&urlader[config_offset])) {
                memcpy(&urlader[config_offset], pconfig, URLADER_CONFIG_SIZE);
                return 0;
            } else
                DebugPrintf("<ERROR config not empty>\n");
        } else
            DebugPrintf("<ERROR config failure>");
    }
    return FLASH_ERROR;
}

#define SPI_2_FLASH
#define SPI_BIG_ENDIAN
/*------------------------------------------------------------------------------------------*\
 * Der UR8 Bootcode liest 32Bit Worte in den internen RAM und führt diese aus.
 * 32Bit Worte kommen in BIG_ENDIAN im Dataregister an - wir schreiben auch BIG_ENDIAN
 * bei 8Bit Worten muss die Adresse entsprechend BIG_ENDIAN ungerechnet werden
\*------------------------------------------------------------------------------------------*/
void spi_cmd_simple(unsigned int cmd, unsigned int cs) {

    DBG_SPI("[%s] cs 0x%x\n", __FUNCTION__, cs);
    SPI->data.Register = cmd;
    SPI->cmd.Register = cs + SPI_WORD_LEN_8 + SPI_CMD_WRITE + 0;    /*--- framelength = 1 ---*/
    WAIT();

}

/*------------------------------------------------------------------------------------------*\
 * beim PUMA-Design gibt es 2 SPI-Flashs an 2 CS
 * anhand der Adresse wird das CS ausgerechnet
\*------------------------------------------------------------------------------------------*/
unsigned int calc_cs(unsigned int address) {
    
    DBG_SPI("[%s] address 0x%x\n", __FUNCTION__, address);

    if (address < FLASH_BASE2_ADDRESS)
        return SPI_USE_CS0;
    else
        return SPI_USE_CS1;
}

/*------------------------------------------------------------------------------------------*\
 * aus Performacegründen kopieren wir zuerst 32bit weise, den Rest 8bit weise
\*------------------------------------------------------------------------------------------*/
#if defined(ARM1176)
/*--- beim PUMA gibt es ein memory-mapped Interface zum SPI-Flash ---*/
int spi_read(unsigned int address, unsigned char *pdata, unsigned int len) {

    memcpy(pdata, (unsigned char *)address, len);
    return len;
}
#else
int spi_read(unsigned int address, unsigned char *pdata, unsigned int len) {

    unsigned int Bytes = 0;
    unsigned int read, read_len;
    
    DBG_SPI("[spi_read] 0x%x len %d 0x%p\n", address, len, pdata);

    address &= 0xFFFFFF;    /*--- die oberen Adressen sind uninteressant ---*/
    while (Bytes < len) {
        if ((address & 3) || ((unsigned int)pdata & 3) || ((len - Bytes) < 4)) {     /*--- byteweise lesen ---*/
            DBG_SPI("[spi_read] Bytes 0x%x len %d\n", address, len);
            read = spi_read_byte(address, pdata);
        } else {
            DBG_SPI("[spi_read] Int 0x%x len %d\n", address, len & ~3);
            read_len = (len - Bytes) > ((SPI_MAX_FRAME_LEN-1)<<2) ? ((SPI_MAX_FRAME_LEN-1)<<2) : (len - Bytes);
            read = spi_read_block(address, pdata, read_len);
        }
        address += read;
        pdata += read;
        Bytes += read;
        if (read == 0) {
            DebugPrintf("<ERROR: Flash read aborted %x>\n", (int)address);
            break;
        }
    }

    return Bytes;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_GetBlockSize(unsigned int address) {

#if 0
    int i;
    unsigned int regions = 0;

    if((address >= FLASH_BASE) && (address < (FLASH_BASE + Flash.Device.Size))) {
        for (i=0;i<Flash.Device.Geometry.num_erase_regions;i++) {
            regions += Flash.Device.Geometry.erase_regions[i].size; 
            if (address < (FLASH_BASE + regions))
                return Flash.Device.Geometry.erase_regions[i].blk_size;
        }
    }
#else
    if(((address >= FLASH_BASE_ADDRESS) && (address < (FLASH_BASE_ADDRESS + Flash.Device.Size))) ||
       ((address >= FLASH_BASE2_ADDRESS) && (address < (FLASH_BASE2_ADDRESS + Flash.Device.Size)))) {
        return Flash.Device.Geometry.erase_regions[0].blk_size;
    }
#endif
    return(0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(ARM1176)
unsigned int spi_not_free(unsigned int start_address, unsigned int len) {
    unsigned int end = start_address + len;

    DBG_SPI("[flash_not_free] addr 0x%x ", start_address);
    
    while (start_address < end) {
        if (*(volatile unsigned int *)start_address != -1) {
            return TRUE;
        }
        start_address += sizeof(unsigned int);
    }
    return FALSE;
}
#else
unsigned int spi_not_free(unsigned int start_address, unsigned int len) {

    unsigned int end = start_address + len;
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int *data, i;

    DBG_SPI("[flash_not_free] addr 0x%x ", start_address);
    
    while (start_address < end) {
        spi_read(start_address, buffer, FLASH_BUFFER_SIZE);
        data = (unsigned int *)buffer;
        for (i=0;i<(FLASH_BUFFER_SIZE/4);i++) {
            if(*data != -1)
                return TRUE;
            data++;
        }
        start_address += FLASH_BUFFER_SIZE;
    }
    return FALSE;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned char spi_read_status(unsigned int cs) {

    SPI->data.Register = SPI_READ_STATUS << 8;
    SPI->cmd.Register = cs + SPI_WORD_LEN_16 + SPI_CMD_WRITE + (0 << 0);    /*--- framelength = 1 ---*/
    WAIT();
    
    return (SPI->data.Register & 0xFF);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_write_byte(unsigned int address, unsigned char *pdata) {

    unsigned int cs = calc_cs(address);
    unsigned char status;
    unsigned char buffer;
    
    SPI->sfi_switch.Bits.mmpt_s = 0;    /*--- memory-mapped SPI-Interface aus ---*/

    spi_cmd_simple(SPI_WRITE_ENABLE, cs);
    /*--- DBG_SPI("[spi_write_byte] status 0x%x\n", spi_read_status()); ---*/

    SPI->data.Register = SPI_PAGE_PROGRAM + (address & 0xFFFFFF);
    SPI->cmd.Register = cs + SPI_WORD_LEN_32 + SPI_CMD_WRITE + (1 << 0);    /*--- framelength = 2 ---*/
    WAIT();
    
    /*--- DBG_SPI("[spi_write_byte] 0x%x\n", *pdata); ---*/
    SPI->data.Register = *pdata;
    SPI->cmd.Register = cs + SPI_WORD_LEN_8 + SPI_CMD_WRITE + (1 << 0);    /*--- framelength = 2 ---*/
    WAIT();

    while (1) {
        status = spi_read_status(cs);
        if (!(status & WIP))
            break;
    }

    SPI->sfi_switch.Bits.mmpt_s = 1;    /*--- memory-mapped SPI-Interface ein ---*/
    
    spi_read(address, &buffer, 1);
    if (buffer != *pdata) {
        DebugPrintf("\n<Flash>: B Error: Addr 0x%x should=0x%x read=0x%x\n", address, *pdata, buffer);
        return 0;
    }

    return 1;
    
}

/*------------------------------------------------------------------------------------------*\
 * wir schreiben hier die Daten immer 32 Bit weise
\*------------------------------------------------------------------------------------------*/
unsigned int spi_write_block(unsigned int address, unsigned char *data, unsigned int datalen) {

    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int *pData, *pAddr = (unsigned int *)address;
    unsigned int SectorSize = spi_GetBlockSize(address);
    unsigned int  BufferSize;
    unsigned int cs = calc_cs(address);
    int i, status = 0;

    if (Flash.Device.Blockmode)
        BufferSize = Flash.Device.Geometry.writeBuffer_size;
    else
        BufferSize = sizeof(unsigned short);

    if (!SectorSize) {
        DebugPrintf("Error: <sector_size == 0 Addr 0x%x>\n", address);
        return 0;
    }

    if (datalen > BufferSize) {
        DebugPrintf("Error: <len > BufferSize %d>\n", BufferSize);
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
    if (((unsigned int)pAddr % SectorSize) && (datalen > ((unsigned int)pAddr % SectorSize))) {
        datalen -= (unsigned int)pAddr % SectorSize;
    }

    /*--- nicht über die Grenze des Writebuffers schreiben ---*/
    if (((unsigned int)pAddr % BufferSize) && (datalen > (BufferSize - ((unsigned int)pAddr % BufferSize)))) {
        datalen = (BufferSize - ((unsigned int)pAddr % BufferSize));
    }

    SPI->sfi_switch.Bits.mmpt_s = 0;    /*--- memory-mapped SPI-Interface aus ---*/

    spi_cmd_simple(SPI_WRITE_ENABLE, cs);

    SPI->data.Register = SPI_PAGE_PROGRAM + (address & 0xFFFFFF);
    SPI->cmd.Register = cs + SPI_WORD_LEN_32 + SPI_CMD_WRITE + (datalen >> 2);
    WAIT();

    for (i=0;i<(datalen>>2);i++) {
        /*--- DBG_SPI("[spi_write_block] 0x%x\n", *(unsigned int *)pdata); ---*/
        SPI->data.Register = *(unsigned int *)pData;
        pData++;
        SPI->cmd.Register = cs + SPI_WORD_LEN_32 + SPI_CMD_WRITE + (datalen >> 2);
        WAIT();
    }

    while (1) {
        status = spi_read_status(cs);
        if (!(status & WIP) && !(status & WEL))
            break;
    }

    SPI->sfi_switch.Bits.mmpt_s = 1;    /*--- memory-mapped SPI-Interface ein ---*/

    DBG_SPI("[spi_write_buffer] %d Bytes 0x%x 0x%x\n", datalen, address, *(volatile unsigned int *)address);

    /*--- zum Schluss noch alles Vergleichen ---*/
    spi_read(address, buffer, datalen);
    if (memcmp((char *)buffer, (char *)data, datalen)) {
#if 0
        for (i=0;i<datalen;i++)
            DebugPrintf("0x%x ", buffer[i]);
        DebugPrintf("\n\n");
        for (i=0;i<datalen;i++)
            DebugPrintf("0x%x ", data[i]);
#endif
        DebugPrintf("\n<FlashBlock>: %d Error: Addr 0x%x should=0x%B read=0x%B\n", datalen, address, data, buffer);
        return 0;
    }

    DBG_SPI("[spi_write_block] wrote %d\n", datalen);
    return datalen;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_write(unsigned int address, unsigned char *pdata, unsigned int len) {

    unsigned int Bytes = 0;
    unsigned int written, write;

#if !defined(ARM1176)
    address &= 0xFFFFFF;
#endif

    DBG_SPI("[spi_write] address 0x%x len %d pdata 0x%p\n", address, len, pdata);
    while (Bytes < len) {
        if ((address & 3) || ((unsigned int)pdata & 3) || ((len - Bytes) < 4)) {     /*--- byteweise lesen ---*/
            DBG_SPI("[spi_write] Bytes addr 0x%x\n", address);
            written = spi_write_byte(address, pdata);
        } else {
            write = (len - Bytes) > FLASH_BUFFER_SIZE ? FLASH_BUFFER_SIZE : (len - Bytes);
            write &= ~3;
            DBG_SPI("[spi_write] Integer 0x%x len %d\n", address, write);
            written = spi_write_block(address, pdata, write);
        }
        address += written;
        pdata += written;
        Bytes += written;

        if (written == 0) {
            DebugPrintf("<ERROR: Flash write aborted %x>\n", (int)address);
            break;
        }
    }

    return Bytes;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_erase_cmd(volatile unsigned int address) {

    unsigned char status;
    unsigned int ret = PROGRAM_ERROR_NO_ERROR;
    unsigned int blocksize = spi_GetBlockSize(address);
    unsigned int cs = calc_cs(address);

    SPI->sfi_switch.Bits.mmpt_s = 0;    /*--- memory-mapped SPI-Interface aus ---*/
    spi_cmd_simple(SPI_WRITE_ENABLE, cs);   /*--- WRITE_ENABLE muss nicht gelöscht werden ---*/ 

    DBG_SPI("[%s] 0x%x\n", __FUNCTION__, address);
    
    SPI->data.Register = SPI_SECTOR_ERASE + (address & 0xFFFFFF);
    SPI->cmd.Register = cs + SPI_WORD_LEN_32 + SPI_CMD_WRITE + (0 << 0);    /*--- framelength = 1 ---*/
    WAIT();

    while (1) {
        status = spi_read_status(cs);
        if (!(status & WIP) && !(status & WEL))
            break;
    }
    
    SPI->sfi_switch.Bits.mmpt_s = 1;    /*--- memory-mapped SPI-Interface ein ---*/

    if (spi_not_free(address, blocksize)) {
        return PROGRAM_ERROR_WRITE_FAILED;
    } 
    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_erase(unsigned int start, unsigned int end) {

    unsigned int ret = PROGRAM_ERROR_WRITE_FAILED;
    unsigned int blocksize;

    while (start < end) {
        blocksize = spi_GetBlockSize(start);
        if (blocksize) {
            ret = spi_erase_cmd(start);
            if (ret != PROGRAM_ERROR_NO_ERROR) {
                return ret;
            }
            start += blocksize;
        } else {
            return PROGRAM_ERROR_WRITE_FAILED;
        }
    }
    return ret;
}

/*------------------------------------------------------------------------------------------*\
 * wir lesen das Status-Register und entscheiden dann, was zu tun ist
\*------------------------------------------------------------------------------------------*/
void spi_reset(void) {

#if 0
    unsigned int cs = SPI_USE_CS0;

    SPI->sfi_switch.Bits.mmpt_s = 0;    /*--- memory-mapped SPI-Interface aus ---*/
    unsigned char status = spi_read_status(cs);
    DBG_SPI("[spi_reset] status 0x%x\n", status);
    if (status & WEL) {         /*--- write_enable ---*/
        spi_cmd_simple(SPI_WRITE_DISABLE, cs);
    }
    SPI->sfi_switch.Bits.mmpt_s = 1;    /*--- memory-mapped SPI-Interface ein ---*/
#else
    DebugPrintf("[%s] not used\n", __FUNCTION__);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_flash_info(void) {

    char *manufacturer;
    char *flash = "[FLASH:]";
    char *geometry;
    unsigned int i;

    if (Flash.Device.Manufacturer) {
        switch (Flash.Device.Manufacturer) {
            case INTEL_MANUFACTURE_ID:
                manufacturer = "INTEL";
                break;
            case MX_MANUFACTURE_ID:
                manufacturer = "MACRONIX";
                break;
            case SPANSION_MANUFACTURE_ID:
                manufacturer = "SPANSION";
                break;
            case ST_MANUFACTURE_ID:
                manufacturer = "ST";
                break;
            default:
                manufacturer = 0;
        }
        
        switch (Flash.Device.Organisation) {
            case TOP_FLASH:
                geometry = "Top";
                break;
            case BOTTOM_FLASH:
                geometry = "Bottom";
                break;
            case UNIFORM_FLASH:
                geometry = "Uniform";
                break;
            default:
                geometry = "Unknown";
        }
        
        DebugPrintf("\n%s %s %s-Flash %dMB ",flash, manufacturer ? manufacturer:"<UNKNOWN>", geometry, Flash.Device.Size>>20);
        if (Flash.Device.Blockmode)
            DebugPrintf("%d Bytes WriteBuffer", Flash.Device.Geometry.writeBuffer_size);
        if (!manufacturer)
            DebugPrintf("\n%s Manufacturer ID 0x%x Device ID 0x%x\n", flash, Flash.Device.Manufacturer, Flash.Device.ID);
        for (i=0;i<Flash.Device.Geometry.num_erase_regions;i++) {
            DebugPrintf("\n%s(Eraseregion [%d] %d sectors a %dkB) ",flash, i, 
                                                     Flash.Device.Geometry.erase_regions[i].blk_num,
                                                     Flash.Device.Geometry.erase_regions[i].blk_size>>10);
        }
    }
}

/*------------------------------------------------------------------------------------------*\
 * main_flash ist an 0x94620700 gelinkt und wird vom pre-Urlader über LAN geladen und 
 * ausgeführt, wir kopieren die Default_config in den Urlader und flashen diesen,
 * anschließend kehren wir zurück und der pre-urlader versendet das "fertig" Packet
 * ACHTUNG: beide Programme müssen unabhängig voneinander funktionieren - also keine
 * Querabhängigkeiten
\*------------------------------------------------------------------------------------------*/
int main_flash(unsigned int *pconfig, unsigned char *pDatabuffer) {
    
    int len;

#if defined(CONFIG_MIPS_IKANOS) || defined(ARM1176)
    init_sio(115200);
#else
    init_sio(38400);
#endif

    init_flash_device();
    print_flash_info();
    if (!copy_config(pconfig, pDatabuffer)) {
        DebugPrintf("FLASH_BASE_ADDRESS 0x%x\n", FLASH_BASE_ADDRESS);
        if (spi_erase(FLASH_BASE_ADDRESS, FLASH_BASE_ADDRESS + 0x20000) == FLASH_SUCCESS) {
            len = pDatabuffer - urlader;
            DebugPrintf("Flash erased - write Urlader %d Bytes ", len);
            if (spi_write(FLASH_BASE_ADDRESS, urlader, len) == len) {
                DebugPrintf("SUCCESS\n");
                sio_flush();
                return FLASH_SUCCESS;
            }
        } else {
            DebugPrintf("Flash Erase failed\n");
        }
    }
    return FLASH_ERROR;
}

/*------------------------------------------------------------------------------------------*\
 * auf dem Demoboard nutzen wir SERIAL_CS1
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash_device(void) {

    unsigned int flash_type, flash_size;

#if defined(DEBUG_SPI) && 0
    SPI->clk_ctrl.Bits.dclk_div = 255;  /*--- zum debuggen etwas langsamer, der Ossi ist nicht so schnell ---*/
#else
    SPI->clk_ctrl.Bits.dclk_div = 2;    /*--- spi -clock max. 3x modulefrequency 60/3 = 20MHz ---*/
#endif
    SPI->clk_ctrl.Bits.enable = 1;

    SPI->sfi_switch.Bits.mmpt_s = 0;    /*--- memory-mapped SPI-Interface aus ---*/

    /*--- write REMS ---*/
    SPI->data.Register = SPI_READ_ELECTRONIC_ID_MANUFACTURE;
    SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_8 + SPI_CMD_WRITE + (1 << 0);    /*--- framelength = 1 ---*/
    WAIT();

    /*--- read ---*/
    SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_24 + SPI_CMD_READ + (1 << 0);    /*--- framelength = 1 ---*/
    WAIT();

    DBG_SPI("SPI->data.Register 0x%x\n", SPI->data.Register);
    switch (SPI->data.Register & 0xFFFF00) {
        case ((MX_MANUFACTURE_ID << 16) + (MX_MEMORY_TYPE_SPI << 8)):
            Flash.Device.Manufacturer = MX_MANUFACTURE_ID;
            Flash.Device.ID = MX_MEMORY_TYPE_SPI;
            Flash.Device.Size = 1<<(SPI->data.Register & 0xFF);
            Flash.Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash.Device.Geometry.num_erase_regions = 1;
            Flash.Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash.Device.Geometry.erase_regions[0].size = Flash.Device.Size;
            Flash.Device.Geometry.erase_regions[0].blk_num = Flash.Device.Size / 0x10000;
                    /*--- flash->Device.Geometry.erase_regions[i].blk_size * flash->Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash.Device.Organisation = UNIFORM_FLASH;
            Flash.Device.Blockmode = TRUE;

            break;
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_SPI << 8)):
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_II_SPI << 8)):
            Flash.Device.Manufacturer = SPANSION_MANUFACTURE_ID;
            Flash.Device.ID = SPANSION_MEMORY_TYPE_SPI;
            Flash.Device.Size = 1<<(SPI->data.Register & 0xFF);
            Flash.Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash.Device.Geometry.num_erase_regions = 1;
            Flash.Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash.Device.Geometry.erase_regions[0].size = Flash.Device.Size;
            Flash.Device.Geometry.erase_regions[0].blk_num = Flash.Device.Size / 0x10000;
                    /*--- flash->Device.Geometry.erase_regions[i].blk_size * flash->Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash.Device.Organisation = UNIFORM_FLASH;
            Flash.Device.Blockmode = TRUE;

            break;
        default:
            DebugPrintf("[init_spi] <no flash detected>\n");
            return FLASH_ID_FAILED;
    }

#if defined(SPI_2_FLASH)
    SPI->data.Register = SPI_READ_ELECTRONIC_ID_MANUFACTURE;
    SPI->cmd.Register = SPI_USE_CS1 + SPI_WORD_LEN_8 + SPI_CMD_WRITE + (1 << 0);    /*--- framelength = 1 ---*/
    WAIT();
    /*--- read ---*/
    SPI->cmd.Register = SPI_USE_CS1 + SPI_WORD_LEN_24 + SPI_CMD_READ + (1 << 0);    /*--- framelength = 1 ---*/
    WAIT();

    DBG_SPI("SPI->data.Register 0x%x\n", SPI->data.Register);
    flash_type = SPI->data.Register >> 16;
    flash_size = 1<<(SPI->data.Register & 0xFF);
    if ((flash_type != Flash.Device.Manufacturer) || 
        (flash_size != Flash.Device.Size)) {
        DebugPrintf("[init_spi] <no 2. flash detected>\n");
        return FLASH_ID_FAILED;
    }
#endif 

    SPI->sfi_switch.Bits.mmpt_s = 1;       /*--- memory-mapped SPI-Interface ein ---*/

    return FLASH_SUCCESS;

}

