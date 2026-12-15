/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "urlader_config.h"
#include "flash16.h"
#include "queue.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "hw.h"
#include "hw_spi.h"
#include "target.h"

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

extern struct _Flash_Functions_     *Flash;
struct _Flash_Functions_            spi_Flash;

extern struct _save_urlader_config_ save_urlader_config;
extern unsigned int                 Delete_Default_Config;

#define SPI_2_FLASH
#define SPI_BIG_ENDIAN      /*--- gibt an wie die Daten ins SPI-Flash geschrieben werden ---*/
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
\*------------------------------------------------------------------------------------------*/
#if 0
unsigned int spi_read_byte(unsigned int address, unsigned char *pdata) {

#if defined(SPI_BIG_ENDIAN)
    SPI->data.Register = SPI_CMD_READ + (address ^ 3);
#else
    SPI->data.Register = SPI_CMD_READ + address;
#endif
    SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_32 + SPI_CMD_WRITE + 1;  /*--- framelength = 2 ---*/
    WAIT();
    SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_8 + SPI_CMD_READ + 1;    /*--- framelength = 2 ---*/
    WAIT();
    *pdata = SPI->data.Byte[0];
    return 1;
}
#endif

/*------------------------------------------------------------------------------------------*\
 * 4 Byte aligned, wir kopieren immer 4 Bytes 
\*------------------------------------------------------------------------------------------*/
#if 0
unsigned int spi_read_block(unsigned int address, unsigned char *pdata, unsigned int datalen) {

    unsigned int len;
   
    len = datalen = datalen >> 2;

    SPI->data.Register = SPI_CMD_READ + address;
    SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_32 + SPI_CMD_WRITE + len;    /*--- (len - 1) + 1 ist Framelen ---*/
    WAIT();

    while (len) {
        SPI->cmd.Register = SPI_USE_CS0 + SPI_WORD_LEN_32 + SPI_CMD_READ + len;
        WAIT();
        /*--- DBG_SPI("[spi_read_block] 0x%x\n", SPI->data); ---*/
#if defined(SPI_BIG_ENDIAN)
        *(unsigned int *)pdata = SPI->data.Register;
        pdata += 4;
#else
        *pdata++ = SPI->data.Byte[3];   /*--- da wir 4 Byte lesen, ist LSB im MSB ---*/
        *pdata++ = SPI->data.Byte[2];
        *pdata++ = SPI->data.Byte[1];
        *pdata++ = SPI->data.Byte[0];
#endif
        len--;
    }

    return datalen << 2;
}
#endif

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
    if(((address >= FLASH_BASE_ADDRESS) && (address < (FLASH_BASE_ADDRESS + Flash->Device.Size))) ||
       ((address >= FLASH_BASE2_ADDRESS) && (address < (FLASH_BASE2_ADDRESS + Flash->Device.Size)))) {
        return Flash->Device.Geometry.erase_regions[0].blk_size;
    }
#endif
    return(0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(ARM1176)
int spi_not_free(unsigned int start_address, unsigned int len) {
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
int spi_not_free(unsigned int start_address, unsigned int len) {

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

    if (address == save_urlader_config.flash_addr) {
        if (!Delete_Default_Config) {
            *pdata = save_urlader_config.data[save_urlader_config.flash_addr - save_urlader_config.start_addr];
        }
    }
 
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

    if (Flash->Device.Blockmode)
        BufferSize = Flash->Device.Geometry.writeBuffer_size;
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
 *   |< config_area < 0         >|< config_area >= 0                                     >|
 *   +------------------------------------------------------------------------------------+
 *   |                           | config    |                                            |
 *   +------------------------------------------------------------------------------------+
 *                               ^save_urlader_config.start_addr
\*------------------------------------------------------------------------------------------*/
int spi_write(unsigned int address, unsigned char *pdata, unsigned int len) {

    unsigned int  Bytes = 0;
    unsigned int  written, write;
    int           config_area, config_len;
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int  buffer_size = FLASH_BUFFER_SIZE;
 
    DBG_SPI("[spi_write] address 0x%x len %d pdata 0x%p\n", address, len, pdata);
    while (Bytes < len) {
        if ((address & 3) || ((unsigned int)pdata & 3) || ((len - Bytes) < 4)) {     /*--- byteweise lesen ---*/
            DBG_SPI("[spi_write] Bytes addr 0x%x\n", address);
            written = spi_write_byte(address, pdata);
        } else {
            write = (len - Bytes) > buffer_size ? buffer_size : (len - Bytes);
            write &= ~3;
            DBG_SPI("[spi_write] Integer 0x%x len %d\n", address, write);
            
            config_area = (address -  save_urlader_config.start_addr); 

            if (!Delete_Default_Config && (config_area >= 0) && (config_area < save_urlader_config.size)) {
                config_len = save_urlader_config.size - config_area;
                config_len = (config_len > buffer_size) ? buffer_size : config_len;
                /*--- wir dürfen maximal "write" Bytes schreiben ---*/
                config_len = (config_len > write) ? write : config_len; 
                memcpy(buffer, 
                       &save_urlader_config.data[address - save_urlader_config.start_addr],
                       config_len);
                written = spi_write_block((unsigned int)address, buffer, config_len);
            } else {
                if ((config_area < 0) && ((address + write) > save_urlader_config.start_addr)) {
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
            DebugPrintf("<ERROR: Flash write aborted %x>\n", (int)address);
            break;
        }
    }

    return Bytes;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_erase_cmd(volatile unsigned int address) {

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
 * auf dem Demoboard nutzen wir SERIAL_CS1
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash_device(void) {

    unsigned int flash_type, flash_size;

    Flash = get_flash_device(TYPE_SPI);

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
            Flash->Device.Manufacturer = MX_MANUFACTURE_ID;
            Flash->Device.ID = MX_MEMORY_TYPE_SPI;
            Flash->Device.Size = 1<<(SPI->data.Register & 0xFF);
            Flash->Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash->Device.Geometry.num_erase_regions = 1;
            Flash->Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash->Device.Geometry.erase_regions[0].size = Flash->Device.Size;
            Flash->Device.Geometry.erase_regions[0].blk_num = Flash->Device.Size / 0x10000;
                    /*--- flash->Device.Geometry.erase_regions[i].blk_size * flash->Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash->Device.Organisation = UNIFORM_FLASH;
            Flash->Device.Blockmode = TRUE;

            break;
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_SPI << 8)):
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_II_SPI << 8)):
            Flash->Device.Manufacturer = SPANSION_MANUFACTURE_ID;
            Flash->Device.ID = SPANSION_MEMORY_TYPE_SPI;
            Flash->Device.Size = 1<<(SPI->data.Register & 0xFF);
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
    if ((flash_type != Flash->Device.Manufacturer) || 
        (flash_size != Flash->Device.Size)) {
        DebugPrintf("[init_spi] <no 2. flash detected>\n");
        return FLASH_ID_FAILED;
    }
#endif 
    Flash->Device.Program_Cmd = 0;       /*--- gibt es so nicht ---*/
    Flash->Device.Erase_Cmd = spi_erase_cmd;      
    Flash->Write = spi_write;
    Flash->Read = spi_read;
    Flash->Erase = Erase;
    Flash->Reset = spi_reset;
    Flash->not_free = spi_not_free;
    Flash->GetBlockSize = spi_GetBlockSize;

    SPI->sfi_switch.Bits.mmpt_s = 1;       /*--- memory-mapped SPI-Interface ein ---*/

    return FLASH_SUCCESS;

}

