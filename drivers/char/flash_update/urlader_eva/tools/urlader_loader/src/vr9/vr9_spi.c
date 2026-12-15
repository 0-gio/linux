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
#include "urlader_loader.h"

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

#define FLASH_BASE              0

extern int amazon_s_get_fpiclk(void);

struct _spi_register   *const SPI = (struct _spi_register *)&(*(volatile unsigned int *)(AR9_SPI_BASE));

struct _Flash_Functions_            Flash;

extern unsigned int END_FLASH_FKT;
extern unsigned int URLADER_START;

static unsigned char *urlader = (unsigned char *)&URLADER_START;

#define memcpy flash_memcpy
#define memcmp flash_memcmp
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
        unsigned int load_header_offset;
    };

    struct _config_tab_ *config_tab;
    unsigned int *tab_off;
    unsigned int config_offset;

    DebugPrintf("\n[%s] pconfig 0x%x pDatabuffer 0x%x Urlader_start 0x%x\n", __FUNCTION__, pconfig, pDatabuffer, &URLADER_START);

    tab_off = (unsigned int *)&urlader[URLADER_CONFIG_BASE + URLADER_CONFIG_SIZE];

    if (*tab_off && (*tab_off != (unsigned int)(-1)) && (*tab_off & 0xFFFF)) { 
        config_tab = (struct _config_tab_ *)&urlader[*tab_off & 0xFFFF];
        DebugPrintf("config_tab 0x%x version 0x%x 0x%x 0x%x 0x%x\n", config_tab, 
                                                                     config_tab->version, 
                                                                     config_tab->default_config,
                                                                     config_tab->end_flash,
                                                                     config_tab->ram_start);
        switch (config_tab->version) {
            case 1:
                config_offset = ((config_tab->default_config) - (config_tab->ram_start) + (config_tab->end_flash)) & 0xFFFF;
                DebugPrintf("config_offset 0x%x\n", config_offset);
                if (config_empty(&urlader[config_offset])) {
                    memcpy(&urlader[config_offset], pconfig, URLADER_CONFIG_SIZE);
                    return 0;
                } else
                    DebugPrintf("<ERROR config not empty>\n");
                break;
            case 2:
                config_offset = ((config_tab->default_config) - (config_tab->ram_start) + (config_tab->load_header_offset)) & 0xFFFF;
                DebugPrintf("config_offset 0x%x\n", config_offset);
                if (config_empty(&urlader[config_offset])) {
                    memcpy(&urlader[config_offset], pconfig, URLADER_CONFIG_SIZE);
                    return 0;
                } else
                    DebugPrintf("<ERROR config not empty>\n");
                break;
            default:
                DebugPrintf("<ERROR config failure>");
        }
    }
    return FLASH_ERROR;
}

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

    if((address >= FLASH_BASE) && (address < (FLASH_BASE + Flash.Device.Size))) {
        for (i=0;i<Flash.Device.Geometry.num_erase_regions;i++) {
            regions += Flash.Device.Geometry.erase_regions[i].size; 
            if (address < (FLASH_BASE + regions))
                return Flash.Device.Geometry.erase_regions[i].blk_size;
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

    if (Flash.Device.Blockmode)
        BufferSize = Flash.Device.Geometry.writeBuffer_size;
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
        /*--- DBG_SPI("[spi_write_block] 0x%x\n", *(unsigned int *)pdata); ---*/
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
    /*--- int           config_area, config_len; ---*/
    /*--- unsigned char buffer[FLASH_BUFFER_SIZE]; ---*/
    unsigned int  buffersize = Flash.Device.Geometry.writeBuffer_size;

    DBG_SPI("[spi_write] address 0x%x len %d pdata 0x%p\n", address, len, pdata);
    while (Bytes < len) {
        if ((address & 3) || ((len - Bytes) < 4)) {     /*--- byteweise lesen ---*/
            DBG_SPI("[spi_write] Bytes addr 0x%x pdata 0x%p\n", address, pdata);
            written = spi_write_byte(address, pdata);
        } else {
            write = (len - Bytes) > buffersize ? buffersize : (len - Bytes);
            write &= ~3;
            DBG_SPI("[spi_write] Integer 0x%x len %d\n", address, write);

#if 0
            config_area = (address -  save_urlader_config.start_addr); 

            if (!Delete_Default_Config && (config_area >= 0) && (config_area < save_urlader_config.size)) {
                config_len = save_urlader_config.size - config_area;
                config_len = (config_len > buffersize) ? buffersize : config_len;
                /*--- wir dürfen maximal "write" Bytes schreiben ---*/
                config_len = (config_len > write) ? write : config_len; 
                memcpy(buffer, 
                       &save_urlader_config.data[save_urlader_config.flash_addr - save_urlader_config.start_addr],
                       config_len);
                written = spi_write_block((unsigned int)address, buffer, config_len);
                set_urlader_flash_address(written);
            } else {
                if ((config_area < 0) && ((address + write) > save_urlader_config.start_addr)) {
                    /*--- wir würden in den Configbereich hineinschreiben - also write verkleinern ---*/
                    write = save_urlader_config.start_addr - address;
                }
#endif
                written = spi_write_block(address, pdata, write);
            /*--- } ---*/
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
        
        if (Flash.Device.Size >> 20)
            DebugPrintf("\n%s %s %s-Flash %dMB ",flash, manufacturer ? manufacturer:"<UNKNOWN>", geometry, Flash.Device.Size>>20);
        else
            DebugPrintf("\n%s %s %s-Flash %dkB ",flash, manufacturer ? manufacturer:"<UNKNOWN>", geometry, Flash.Device.Size>>10);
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
	*(GPIO_P0_DIR)     |= BIT(SPI_CS4);
	*(GPIO_P0_ALTSEL0) &= ~ BIT(SPI_CS4);
	*(GPIO_P0_ALTSEL1) |= BIT(SPI_CS4);
	*(GPIO_P0_OD)      |= BIT(SPI_CS4);	

	/* p1.0 SPI_DIN, p1.1 SPI_DOUT, p1.2 SPI_CLK */
	*(GPIO_P1_DIR)     |=  (BIT(SPI_DOUT) | BIT(SPI_CLK));
    *(GPIO_P1_DIR)     &= ~(BIT(SPI_DIN));
	*(GPIO_P1_ALTSEL0) |=  (BIT(SPI_DOUT) | BIT(SPI_CLK) | BIT(SPI_DIN));
	*(GPIO_P1_ALTSEL1) &= ~(BIT(SPI_DOUT) | BIT(SPI_CLK) | BIT(SPI_DIN));
	*(GPIO_P1_OD)      |=  (BIT(SPI_DOUT) | BIT(SPI_CLK));	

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
    /*--- DebugPrintf("{%s} FPI Clk %d\n", __FUNCTION__, amazon_s_get_fpiclk()); ---*/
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

    spi_init(SFLASH_BAUDRATE);

    SPI->CON.Bits.rxoff = 0;
    SPI->CON.Bits.txoff = 0;

	spi_cs(IFX_SSC_CS4, select);
    SPI->TB.Register = SPI_READ_ELECTRONIC_ID_MANUFACTURE << 24;
    while (SPI->STAT.Bits.rxbv < 4);
	spi_cs(IFX_SSC_CS4, deselect);
    
    flash_data = SPI->RB;

    /*--- DebugPrintf("[%s] FlashID 0x%x\n", __FUNCTION__, flash_data & 0xFFFFFF); ---*/

    spi_read_status(IFX_SSC_CS4);

    switch (flash_data & 0x00FFFF00) {
        case ((MX_MANUFACTURE_ID << 16) + (MX_MEMORY_TYPE_SPI << 8)):
            /*--- DebugPrintf("[%s] Manufacturer MX\n", __FUNCTION__); ---*/
            Flash.Device.Manufacturer = MX_MANUFACTURE_ID;
            Flash.Device.ID = MX_MEMORY_TYPE_SPI;
            Flash.Device.Size = 1<<(flash_data & 0xFF);
            Flash.Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash.Device.Geometry.num_erase_regions = 1;
            Flash.Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash.Device.Geometry.erase_regions[0].size = Flash.Device.Size;
            Flash.Device.Geometry.erase_regions[0].blk_num = Flash.Device.Size / 0x10000;
                    /*--- flash.Device.Geometry.erase_regions[i].blk_size * flash.Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash.Device.Organisation = UNIFORM_FLASH;
            Flash.Device.Blockmode = TRUE;

            break;
        case ((SPANSION_MANUFACTURE_ID << 16) + ( SPANSION_MEMORY_TYPE_SPI << 8)):
            /*--- DebugPrintf("[%s] Manufacturer SPANSION\n", __FUNCTION__); ---*/
            Flash.Device.Manufacturer = SPANSION_MANUFACTURE_ID;
            Flash.Device.ID = SPANSION_MEMORY_TYPE_SPI;
            Flash.Device.Size = 1<<(flash_data & 0xFF);
            Flash.Device.Geometry.writeBuffer_size = FLASH_BUFFER_SIZE;
            Flash.Device.Geometry.num_erase_regions = 1;
            Flash.Device.Geometry.erase_regions[0].blk_size = 0x10000;
            Flash.Device.Geometry.erase_regions[0].size = Flash.Device.Size;
            Flash.Device.Geometry.erase_regions[0].blk_num = Flash.Device.Size / 0x10000;
                    /*--- flash.Device.Geometry.erase_regions[i].blk_size * flash.Device.Geometry.erase_regions[i].blk_num; ---*/

            Flash.Device.Organisation = UNIFORM_FLASH;
            Flash.Device.Blockmode = TRUE;

            break;
        default:
            DebugPrintf("[init_spi] <no valid flash detected>\n");
            return FLASH_ID_FAILED;
    }

    return FLASH_SUCCESS;

}

/*------------------------------------------------------------------------------------------*\
 * main_flash ist an 0x94620700 gelinkt und wird vom pre-Urlader über LAN geladen und 
 * ausgeführt, wir kopieren die Default_config in den Urlader und flashen diesen,
 * anschließend kehren wir zurück und der pre-urlader versendet das "fertig" Packet
 * ACHTUNG: beide Programme müssen unabhängig voneinander funktionieren - also keine
 * Querabhängigkeiten
\*------------------------------------------------------------------------------------------*/
void sio_flush(void);
void init_sio(unsigned int baudrate);
int main_flash(unsigned int *pconfig, unsigned char *pDatabuffer) {
    
    int len;

#if defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)
    init_sio(115200);
#else
    init_sio(38400);
#endif

    init_flash_device();
    print_flash_info();
    if (!copy_config(pconfig, pDatabuffer)) {
        if ((spi_erase_cmd(FLASH_BASE_ADDRESS) == SUCCESS) && 
            (spi_erase_cmd(FLASH_BASE_ADDRESS + Flash.Device.Geometry.erase_regions[0].blk_size) == SUCCESS))  {
            len = pDatabuffer - urlader;
            DebugPrintf("Flash erased - write Urlader %d Bytes ", len);
            if (spi_write(FLASH_BASE_ADDRESS, urlader, len) == len) {
                DebugPrintf("SUCCESS\n");
                sio_flush();
                return 0;
            }
        } 
    }
    return FLASH_ERROR;
}


