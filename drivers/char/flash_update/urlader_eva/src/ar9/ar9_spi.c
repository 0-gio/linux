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
#include "hw_gpio.h"
#include "target.h"
#include "main.h"

#ifndef NDEBUG
#define DEBUG_SPI
#define DBG_SPI(...)        /*--- DebugPrintf(__VA_ARGS__) ---*/
#else
#define DBG_SPI(...)        /*--- DebugPrintf(__VA_ARGS__) ---*/
#endif

#define BIT(x)              (1 << (x))
#define WAIT()              while (SPI->STAT.Bits.bsy)

#define SPI_CS4     (10 & 0xF)  /* P0.10 */
#define SPI_DIN     (0 & 0xF)  /* P1.0 */
#define SPI_DOUT    (1 & 0xF)  /* P1.1 */
#define SPI_CLK     (2 & 0xF)  /* P1.2 */

#define AMAZON_S_SSC_BR_BR_VALUE(value)   (((( 1 << 16) - 1) & (value)) << 0) 

#define FLASH_BASE              FLASH_BASE_ADDRESS

extern int amazon_s_get_fpiclk(void);

struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR9_SPI_BASE));

extern struct _save_urlader_config_ save_urlader_config;
extern unsigned int                 Delete_Default_Config;
extern struct _Flash_Functions_    *Flash;

struct _Flash_Functions_            spi_Flash;

#define SPI_BIG_ENDIAN

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void spi_cs(enum spi_cs cs, enum spi_cs_enum set) {

    switch (set) {
        case deselect:          /*--- set CS high ---*/
            SPI->FGPO = (1 << cs) << 8;
            break;
        case select:            /*--- set CS low ---*/
            SPI->FGPO = (1 << cs);
            break;
    }

}

/*------------------------------------------------------------------------------------------*\
 * es muss RX & TX eingeschaltet sein, damit spi_cmd_simple funktioniert
\*------------------------------------------------------------------------------------------*/
void spi_cmd_simple(unsigned int cmd) {

    volatile unsigned int tmp;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Char.Byte = cmd;
    while (SPI->FSTAT.Bits.rxffl < 1);
    tmp = SPI->RB;                          /*--- das gelesene Byte aus der Rx-Fifo löschen ---*/
	spi_cs(IFX_SSC_CS4, deselect);
    delay(5);

}

/*-----------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_read_byte(unsigned int address, unsigned char *pdata) {

    address -= FLASH_BASE;

    SPI->CON.Bits.rxoff = 1;
    SPI->CON.Bits.txoff = 0;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_READ | address;
    WAIT();

    SPI->CON.Bits.txoff = 1;
    SPI->CON.Bits.rxoff = 0;

    SPI->RXREQ = 1;             /*--- 1 Byte lesen ---*/
    while (SPI->FSTAT.Bits.rxffl < 1);
	spi_cs(IFX_SSC_CS4, deselect);
    SPI->CON.Bits.txoff = 0;

    *pdata = SPI->RB;

    return 1;
}

/*------------------------------------------------------------------------------------------*\
 * 4 Byte aligned, wir kopieren immer 4 Bytes 
\*------------------------------------------------------------------------------------------*/
unsigned int spi_read_block(unsigned int address, unsigned char *pdata, unsigned int datalen) {

    unsigned int len;
   
    len = datalen = datalen >> 2;
    address -= FLASH_BASE;

    SPI->CON.Bits.rxoff = 1;
    SPI->CON.Bits.txoff = 0;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_READ | address;
    WAIT();

    SPI->CON.Bits.txoff = 1;
    SPI->CON.Bits.rxoff = 0;

    while (len) {
        SPI->RXREQ = 4;                 /*--- 4 Byte lesen ---*/
        while (SPI->FSTAT.Bits.rxffl < 1);
        delay(5);

        /*--- DBG_SPI("[spi_read_block] 0x%x\n", SPI->data); ---*/
#if defined(SPI_BIG_ENDIAN)
        *(unsigned int *)pdata = SPI->RB;
        pdata += 4;
#else
        *pdata++ = SPI->data.Byte[3];   /*--- da wir 4 Byte lesen, ist LSB im MSB ---*/
        *pdata++ = SPI->data.Byte[2];
        *pdata++ = SPI->data.Byte[1];
        *pdata++ = SPI->data.Byte[0];
#endif
        len--;
    }

	spi_cs(IFX_SSC_CS4, deselect);
    SPI->CON.Bits.txoff = 0;

    return datalen << 2;
}

/*------------------------------------------------------------------------------------------*\
 * aus Performacegründen kopieren wir zuerst 32bit weise, den Rest 8bit weise
\*------------------------------------------------------------------------------------------*/
int spi_read(unsigned int address, unsigned char *pdata, unsigned int len) {

    unsigned int Bytes = 0;
    unsigned int read, read_len;

    DBG_SPI("[spi_read] 0x%x len %d 0x%p\n", address, len, pdata);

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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_GetBlockSize(unsigned int address) {

    int i;
    unsigned int regions = 0;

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

    DBG_SPI("[flash_not_free] addr 0x%x end 0x%x", start_address, end);
    
    while (start_address < end) {
        spi_read(start_address, buffer, FLASH_BUFFER_SIZE);
        data = (unsigned int *)buffer;
        for (i=0;i<(FLASH_BUFFER_SIZE>>2);i++) {
            if(*data != -1)
                return TRUE;
            data++;
        }
        start_address += FLASH_BUFFER_SIZE;
    }
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned char spi_read_status(enum spi_cs cs) {

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Short.Bytes = SPI_READ_STATUS << 8;
    while (SPI->FSTAT.Bits.rxffl < 1);
	spi_cs(IFX_SSC_CS4, deselect);

    return (SPI->RB & 0xFF);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int spi_write_byte(unsigned int address, unsigned char *pdata) {

    unsigned char status;
    unsigned char buffer;
    
    address -= FLASH_BASE;

    if (address == save_urlader_config.flash_addr) {
        if (!Delete_Default_Config) {
            *pdata = save_urlader_config.data[save_urlader_config.flash_addr - save_urlader_config.start_addr];
            set_urlader_flash_address(1);
        }
    }

    spi_cmd_simple(SPI_WRITE_ENABLE);
    DBG_SPI("[spi_write_byte] status 0x%x\n", spi_read_status(IFX_SSC_CS4));

    SPI->CON.Bits.rxoff = 1;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_PAGE_PROGRAM | address;
    WAIT();
    
    SPI->TB.Char.Byte = *pdata;
    WAIT();

	spi_cs(IFX_SSC_CS4, deselect);

    SPI->CON.Bits.rxoff = 0;

    while (1) {
        status = spi_read_status(IFX_SSC_CS4);
        if (!(status & WIP))
            break;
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

    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int *pData;
    unsigned int SectorSize = spi_GetBlockSize(address);
    unsigned int  BufferSize;
    enum spi_cs   cs = IFX_SSC_CS4;
    int i, status = 0;

    address -= FLASH_BASE;

    if (spi_Flash.Device.Blockmode)
        BufferSize = spi_Flash.Device.Geometry.writeBuffer_size;
    else
        BufferSize = sizeof(unsigned short);

    if (!SectorSize) {
        DebugPrintf("[%s] Error: <sector_size == 0 Addr 0x%x>\n", __FUNCTION__, address);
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
    if ((address % SectorSize) && (datalen > (address % SectorSize))) {
        datalen -= address % SectorSize;
    }

    /*--- nicht über die Grenze des Writebuffers schreiben ---*/
    if ((address % BufferSize) && (datalen > (BufferSize - (address % BufferSize)))) {
        datalen = (BufferSize - (address % BufferSize));
    }

    spi_cmd_simple(SPI_WRITE_ENABLE);

    SPI->CON.Bits.rxoff = 1;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_PAGE_PROGRAM | address;
    WAIT();

    for (i=0;i<(datalen>>2);i++) {
        /*--- DebugPrintf("[spi_write_block] 0x%x\n", *(unsigned int *)pData); ---*/
        SPI->TB.Register = *(unsigned int *)pData;
        pData++;
        WAIT();
    }

	spi_cs(IFX_SSC_CS4, deselect);
    SPI->CON.Bits.rxoff = 0;

    while (1) {
        status = spi_read_status(cs);
        if (!(status & WIP) && !(status & WEL))
            break;
    }

    /*--- zum Schluss noch alles Vergleichen ---*/
    spi_read(FLASH_BASE + address, buffer, datalen);
    if (memcmp((char *)buffer, (char *)data, datalen)) {
#if 0
        for (i=0;i<datalen;i++)
            DebugPrintf("0x%x ", buffer[i]);
        DebugPrintf("\n\n");
        for (i=0;i<datalen;i++)
            DebugPrintf("0x%x ", data[i]);
#endif
        DebugPrintf("\n<FlashBlock>: %d Error: Addr 0x%x should=0x%B read=0x%B\n", 
                datalen, FLASH_BASE + address, data, buffer);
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
    int           config_area, config_len;
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int  buffersize = spi_Flash.Device.Geometry.writeBuffer_size;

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
                       &save_urlader_config.data[address - save_urlader_config.start_addr],
                       config_len);
                written = spi_write_block((unsigned int)address, buffer, config_len);
                set_urlader_flash_address(written);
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
            DebugPrintf("[%s] <ERROR: Flash write aborted 0x%x>\n", __FUNCTION__, (int)address);
            break;
        }
    }

    return Bytes;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int spi_erase_cmd(volatile unsigned int address) {

    unsigned char status;
    unsigned int  ret = PROGRAM_ERROR_NO_ERROR;
    unsigned int  blocksize = spi_GetBlockSize(address);
    enum spi_cs   cs = IFX_SSC_CS4;

    address -= FLASH_BASE;

    spi_cmd_simple(SPI_WRITE_ENABLE);   /*--- WRITE_ENABLE muss nicht gelöscht werden ---*/ 

    DBG_SPI("[%s] 0x%x\n", __FUNCTION__, address);

    SPI->CON.Bits.rxoff = 1;
	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_SECTOR_ERASE + address;
    WAIT();
	spi_cs(IFX_SSC_CS4, deselect);
    SPI->CON.Bits.rxoff = 0;

    while (1) {
        status = spi_read_status(cs);
        if (!(status & WIP) && !(status & WEL))
            break;
    }
    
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

    unsigned char status = spi_read_status(cs);
    DBG_SPI("[spi_reset] status 0x%x\n", status);
    if (status & WEL) {         /*--- write_enable ---*/
        spi_cmd_simple(SPI_WRITE_DISABLE, cs);
    }
#else
    DebugPrintf("[%s] not used\n", __FUNCTION__);
#endif
}

/*------------------------------------------------------------------------------------------*\
 * initialize SSC1 module  
 * Parameter:	baudrate FPI/clock ~ FPI/clock/2^16
\*------------------------------------------------------------------------------------------*/
void spi_init(unsigned int baudrate) {

	/* enable SSC1 */
	//*AMAZON_S_PMU_PM_GEN |= AMAZON_S_PMU_PM_GEN_EN11;

	/* SSC0 Ports */
	/* P0.10 as CS4 for flash or eeprom depends on jumper */
    /* P0.10 ALT0= 0, ALT1=1, DIR=1 */
	*(AMAZON_S_GPIO_P0_DIR)     |= BIT(SPI_CS4);
	*(AMAZON_S_GPIO_P0_ALTSEL0) &= ~ BIT(SPI_CS4);
	*(AMAZON_S_GPIO_P0_ALTSEL1) |= BIT(SPI_CS4);
	*(AMAZON_S_GPIO_P0_OD)      |= BIT(SPI_CS4);	

	/* p1.0 SPI_DIN, p1.1 SPI_DOUT, p1.2 SPI_CLK */
	*(AMAZON_S_GPIO_P1_DIR)     |= (BIT(SPI_DOUT) | BIT(SPI_CLK));
    *(AMAZON_S_GPIO_P1_DIR)     &= ~(BIT(SPI_DIN));
	*(AMAZON_S_GPIO_P1_ALTSEL0) |= (BIT(SPI_DOUT) | BIT(SPI_CLK) | BIT(SPI_DIN));
	*(AMAZON_S_GPIO_P1_ALTSEL1) &= ~(BIT(SPI_DOUT) | BIT(SPI_CLK) | BIT(SPI_DIN));
	*(AMAZON_S_GPIO_P1_OD)      |= (BIT(SPI_DOUT) | BIT(SPI_CLK));	

	/* Clock Control Register */ /* DISS OFF and RMC = 1 */
	SPI->CLC = (1<<8);          /*--- *AMAZON_S_SSC1_CLC = (1<<8); ---*/
	/* Disable SSC to get access to the control bits */
	SPI->WHBSTATE = 1;          /*--- *AMAZON_S_SSC1_WHBSTATE = 0x1; ---*/
	asm("SYNC");	
	/*CS4 */
	SPI->GPOCON = (1<<11);      /*--- *AMAZON_S_SSC1_GPOCON = (1<<11); ---*/

	spi_cs(IFX_SSC_CS4, deselect);
	/* disable IRQ */
	SPI->IRNEN = 0;             /*--- *AMAZON_S_SSC1_IRNEN = 0x0; ---*/
   
    /*------------------------------------------------------------------------------------------*\
     * Set the Baudrate 
     *	  BR = (FPI clk / (2 * Baudrate)) - 1 
     *	  Note: Must be set while SSC is disabled!
    \*------------------------------------------------------------------------------------------*/
    DBG_SPI("{%s} FPI Clk %d\n", __FUNCTION__, amazon_s_get_fpiclk());
    SPI->BRT = AMAZON_S_SSC_BR_BR_VALUE(((amazon_s_get_fpiclk()>>1) + baudrate/2)/(baudrate) - 1);

	/*enable and flush RX/TX FIFO*/
    SPI->RXFCON.Register = (0xF<<8)|(1<<1)|(1<<0);
    SPI->TXFCON.Register = (0xF<<8)|(1<<1)|(1<<0);

	/* set CON, TX off , RX off, ENBV=0, BM=7(8 bit valid) HB=1(MSB first), PO=0,PH=1(SPI Mode 0)*/
	SPI->CON.Register = CON_ENBV | CON_PH | CON_HB | CON_RXOFF | CON_TXOFF;  /*--- 0x00070033 ---*/
	asm("SYNC");

	/*Set Master mode and  Enable SSC */
	SPI->WHBSTATE = (1<<3) | (1<<1);
	asm("SYNC");
	
}


/*------------------------------------------------------------------------------------------*\
 * auf dem Demoboard nutzen wir SERIAL_CS1
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash_device(void) {

    unsigned int flash_data;

    Flash = get_flash_device(TYPE_SPI);

    spi_init(SFLASH_BAUDRATE);

    SPI->CON.Bits.rxoff = 0;
    SPI->CON.Bits.txoff = 0;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_READ_ELECTRONIC_ID_MANUFACTURE << 24;
    while (SPI->STAT.Bits.rxbv < 4);
	spi_cs(IFX_SSC_CS4, deselect);
    
    flash_data = SPI->RB;

    DBG_SPI("[%s] FlashID 0x%x\n", __FUNCTION__, flash_data & 0xFFFFFF);

    spi_read_status(IFX_SSC_CS4);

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

