/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "urlader_config.h"
#include "flash16.h"
#include "queue.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "hw.h"
#include "target.h"

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS)  || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_OHIO) || defined(AR7DB) || defined(CONFIG_MIPS_AR7240) /*--- AR7 Mips ---*/
#define FLASH_BASE              UNCACHED(FLASH_BASE_ADDRESS)
#define DRAM_BASE               UNCACHED(DRAM_BASE_ADDRESS)
#elif defined(ARM946e)      /*--- UBIK ---*/
#define FLASH_BASE              FLASH_BASE_ADDRESS
#define DRAM_BASE               DRAM_BASE_ADDRESS
#elif defined(ARM926)       /*--- ARM926 ---*/
#define FLASH_BASE              FLASH_BASE_ADDRESS
#define DRAM_BASE               DRAM_BASE_ADDRESS
#elif defined(ARM1176)      /*--- PUMA ---*/
#define FLASH_BASE              FLASH_BASE_ADDRESS
#define DRAM_BASE               DRAM_BASE_ADDRESS
#else
#error no known CPU defined
#endif

#ifndef NDEBUG
#define DEBUG_FLASH
#define DBG_FLASH(...)      /*--- DebugPrintf(__VA_ARGS__) ---*/
#define DBG_FLASH_CFI(...)  /*--- DebugPrintf(__VA_ARGS__) ---*/
#else
#define DBG_FLASH(...)  
#define DBG_FLASH_CFI(...)  
#endif

#define FLASH_MAX_WAIT      125


#if !defined(EEPROM)

extern struct _Flash_Functions_    *Flash;
struct _Flash_Functions_            nor_Flash;

extern struct _save_urlader_config_ save_urlader_config;
extern unsigned int                 Delete_Default_Config;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef ARM946e
void Enable(void) {
    /*--- ubik2_ioarea_systemservices->IEN_FIRQ.Register = UBIK2_IRQSTAT_ISDNSOF; ---*/
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef ARM946e
void Disable(void) {
    /*--- ubik2_ioarea_systemservices->IEN_FIRQ.Register = 0; ---*/
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void FlashReset(unsigned short Cmd) {

    unsigned int Delay;
    /*--- irgend eine (gltige) Adresse ---*/
    unsigned char tmp;
    volatile unsigned char *Dummy = (volatile unsigned char *)&tmp;
    unsigned char cDummy;

    /*--- bei einem Write_Buffer_Abort muss die Komandosequenz vorangestellt werden ---*/
    if (Cmd == MX_Write_Buffer) { 
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write1)) = MX_Enable_Rom_Write1_Data;
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write2)) = MX_Enable_Rom_Write2_Data;
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write1)) = MX_Flash_Reset; 
    } else {
        *((volatile unsigned short *)FLASH_BASE) = Cmd;
        *((volatile unsigned short *)FLASH_BASE) = Cmd;     /*--- um beim ST-Flash aus dem CFI-Mode zu kommen ---*/
    }
    for(Delay = 0 ; Delay < 10000 * 5 ; Delay++) {
        cDummy = *Dummy;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void MX_FlashReset(void) {
    
    FlashReset(MX_Flash_Reset);

}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int MX_Cmd(volatile unsigned int Addr, unsigned int Cmd, unsigned short Wert, unsigned int Error) {

    volatile unsigned short ReadWert;

#ifdef ARM946e
    Disable();          /*--- Interrupts sind abgeschaltet ---*/
#endif
    /*--- DBG_FLASH("MX- Program: %s (adr=%x Value=%x)\n\r", Cmd == MX_Erase ? "Erase":"Write", Addr, Wert); ---*/

    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write1)) = MX_Enable_Rom_Write1_Data;
    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write2)) = MX_Enable_Rom_Write2_Data;

    if (Cmd == MX_Write_Buffer) {
        *((volatile unsigned short *)(Addr)) = Cmd;
        *((volatile unsigned short *)(Addr)) = Wert;
        return PROGRAM_ERROR_NO_ERROR;
    } else {
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write3)) = Cmd;
    }

    if(Cmd == MX_Erase) { /*--- clear chip erase ---*/
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write4)) = MX_Enable_Rom_Write4_Data;
        *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write5)) = MX_Enable_Rom_Write5_Data;
        *((volatile unsigned short *)(Addr)) = MX_SectorErase;
    } else {
        *((volatile unsigned short *)(Addr)) = Wert;
    }

    while (1) {
        ReadWert = *((volatile unsigned short *)Addr);
        if ((ReadWert & 0x40) != (*((volatile unsigned short *)Addr) & 0x40)) { /*--- Q6 still toggling ---*/
            if (ReadWert & 0x20) {  
                break;  /*--- Q5 set ---*/
            }
        } else {
            break;      /*--- Q6 not toggling ---*/
        } 
    }
    
    ReadWert = *((volatile unsigned short *)Addr);
    if (Wert == ReadWert) {
#ifdef ARM946e
        Enable();
#endif
        return PROGRAM_ERROR_NO_ERROR;
    } else {
        MX_FlashReset();
    }
#ifdef ARM946e
    Enable();
#endif
    DBG_FLASH("<FlashCmd>: %s Error: Addr 0x%x Read=%x Wert=%x ", Cmd == MX_Erase ? "Erase":"Write", Addr, ReadWert, Wert);

    return Error;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int MX_Flash_Cmd(volatile unsigned int Addr, unsigned short Wert) {

    return MX_Cmd(Addr, MX_Program, Wert, PROGRAM_ERROR_WRITE_FAILED);
        
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int MX_Erase_Cmd(volatile unsigned int Addr) {

    Addr = UNCACHED(Addr);
    return MX_Cmd(Addr, MX_Erase, 0xFFFF, PROGRAM_ERROR_CLEAR_FAILED);
        
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef INTEL_FLASH
void INTEL_FlashReset(void) {

    FlashReset(INTEL_Read_Array);

}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef INTEL_FLASH
int INTEL_Cmd(volatile unsigned int Addr, unsigned int Cmd, unsigned short Wert, unsigned int Error) {

    unsigned short ReadWert = 0;
    unsigned int Count;

    /*--- DBG_FLASH("INTEL- Program: %s (adr=%x Value=%x)\n\r", Cmd == INTEL_Erase ? "Erase":"Write", Addr, Wert); ---*/
#ifdef ARM946e
    Disable();          /*--- Interrupts sind abgeschaltet ---*/
#endif

    *((volatile unsigned short *)(Addr)) = Cmd;
    *((volatile unsigned short *)(Addr)) = Wert;

    /*---------------------------------------------------------------------------------*\
        prfen ob daten korrekt sind
    \*---------------------------------------------------------------------------------*/
    if(Cmd == INTEL_Erase) { 
        Count = FLASH_MAX_WAIT * 5000000;
    } else {
        Count = FLASH_MAX_WAIT * 10000;
    }
    while (Count--) {
        ReadWert = *((volatile unsigned short *)(Addr));
        if (!(ReadWert & 0x80)) 
            continue;               /*--- noch nicht fertig ---*/

        if(ReadWert & 0x3A) {
            break;                  /*--- es ist ein Fehler aufgetreten ---*/
        }
 #ifdef ARM946e
        Enable();
#endif
        *((volatile unsigned short *)(Addr)) = INTEL_Clear_Status;      /*--- reset Status ---*/
        return PROGRAM_ERROR_NO_ERROR;
    }
    INTEL_FlashReset();

    DebugPrintf("<FlashCmd>: %s Error: Addr 0x%x Read=%x Wert=%x ", Cmd == INTEL_Erase ? "Erase":"Write", Addr, ReadWert, Wert);
#ifdef ARM946e
    Enable();
#endif
    return Error;
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef INTEL_FLASH
int INTEL_Flash_Cmd(volatile unsigned int Addr, unsigned short Wert) {

    return INTEL_Cmd(Addr, INTEL_Enable_Rom_Write, Wert, PROGRAM_ERROR_WRITE_FAILED);
        
}
#endif

/*------------------------------------------------------------------------------------------*\
 * da alle Sectoren des INTEL- C3 nach dem Reset gelockt sind ...
\*------------------------------------------------------------------------------------------*/
#ifdef INTEL_FLASH
void INTEL_Unlock(unsigned int start, unsigned int end) {

#ifdef ARM946e
    Disable();
#endif
    while (start < end) {
        if (INTEL_Cmd((volatile unsigned int)start, INTEL_Lock_Cmd, INTEL_Unlock_Block, PROGRAM_ERROR_UNLOCK_FAILED) != PROGRAM_ERROR_NO_ERROR) {
            DebugPrintf("UNLOCK failed %x\n", *((volatile unsigned short *)(start)));
        }
        INTEL_FlashReset();
        start += flash_GetBlockSize(start);
    }
#ifdef ARM946e
    Enable();
#endif
}
#endif
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef INTEL_FLASH
int INTEL_Erase_Cmd(volatile unsigned int Addr) {

    return INTEL_Cmd(Addr, INTEL_Erase, INTEL_Sector_Erase_Data, PROGRAM_ERROR_CLEAR_FAILED);
        
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int flash_GetBlockSize(unsigned int address) {

    int i;
    unsigned int regions = 0;

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)
    address = UNCACHED(address);
#endif

    if((address >= FLASH_BASE) && (address < (FLASH_BASE + Flash->Device.Size))) {
        for (i=0;i<Flash->Device.Geometry.num_erase_regions;i++) {
            regions += Flash->Device.Geometry.erase_regions[i].size; 
            if (address < (FLASH_BASE + regions))
                return Flash->Device.Geometry.erase_regions[i].blk_size;
        }
    }
    return(0);
}

/*------------------------------------------------------------------------------------------*\
 * testet den Inhalt eines Segments, wenn es leer ist wird FALSE zurückgegeben
\*------------------------------------------------------------------------------------------*/
int flash_not_free(unsigned int start_address, unsigned int len) {
    
    unsigned int end = start_address + len;

    DBG_FLASH("[flash_not_free] addr 0x%x ", start_address);
    
    while (start_address < end) {
        if (*(volatile unsigned int *)start_address != -1) {
            return TRUE;
        }
        start_address += 4;
    }
    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int flash_WriteByte(unsigned int adr, unsigned char cVal) {

    bit16u  *pDest, *pSrc;
    char     Data[2];

    if ((adr >= save_urlader_config.start_addr) && (adr < save_urlader_config.end_addr)) {
        if (!Delete_Default_Config) {
            cVal = save_urlader_config.data[adr - save_urlader_config.start_addr];
        }
    }

    pSrc = (bit16u *)(adr &~ 1);
    pDest = (bit16u *)Data;
    *pDest = *pSrc;
    Data[adr & 1] = cVal;
    
    if (PROGRAM_ERROR_NO_ERROR == Flash->Device.Program_Cmd((volatile unsigned int)pSrc, (unsigned short)*pDest))
        return 1;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int MX_Write_Block(unsigned int Addr, unsigned char *pdata, unsigned int datalen) {

    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned short ReadWert = 0;
    unsigned short toggle, tmp, *pShort, *pAddr = (unsigned short *)Addr;
    unsigned int SectorSize = Flash->GetBlockSize(Addr);
    unsigned int buffer_size;
    int i, j = 0, status = 0;
    
    if (Flash->Device.Blockmode)
        buffer_size = Flash->Device.Geometry.writeBuffer_size;
    else
        buffer_size = sizeof(unsigned short);


    if (!SectorSize) {
        DebugPrintf("Error: <sector_size == 0 Addr 0x%x>\n", Addr);
        return 0;
    }

    if (datalen > buffer_size) {
        DebugPrintf("Error: <FLASH_BUFFER_SIZE>\n");
        return 0;
    }
        
    if ((unsigned int)pdata & 1) {
        memset(buffer, 0xff, FLASH_BUFFER_SIZE);
        memcpy(buffer, pdata, datalen);   /*--- die daten sind unaligned ---*/
        pShort = (unsigned short *)&buffer;
    } else {
        pShort = (unsigned short *)pdata;
    }

    if (!Flash->Device.Blockmode) {
        if (PROGRAM_ERROR_NO_ERROR == Flash->Device.Program_Cmd(Addr, *pShort))
            return (sizeof(unsigned short));
        return 0;
    }

    /*--- wir dürfen nicht über eine Sectorgrenze schreiben ---*/
    if (((unsigned int)pAddr % SectorSize) && (datalen > ((unsigned int)pAddr % SectorSize))) {
        datalen -= (unsigned int)pAddr % SectorSize;
    }

    /*--- nicht über die Grenze des Writebuffers schreiben ---*/
    if (((unsigned int)pAddr % buffer_size) && (datalen > (buffer_size - ((unsigned int)pAddr % buffer_size)))) {
        datalen = (buffer_size - ((unsigned int)pAddr % buffer_size));
    }

#ifdef ARM946e
    Disable();
#endif

    /*--- Datenbuffer im Flash vorbereiten ---*/
    MX_Cmd(Addr, MX_Write_Buffer, (datalen >> 1)-1, PROGRAM_ERROR_WRITE_FAILED);    

    /*--- Daten in Buffer schreiben ---*/
    for (i=0;i<(datalen>>1);i++) {
        *((volatile unsigned short *)(pAddr)) = *pShort;
        pShort++;
        pAddr++;
    }
    --pAddr;
    --pShort;

    /*------------------------------------------------------------------------------------------*\
      toggle wurde eingeführt um einen sicheren Abbruch zu haben, wenn eine Zelle nicht 
      programmiert werden kann - die MX-Mirrorbits antworten nicht mit Abort wenn in einer 
      Zelle 0x00 steht und mit 0x12 beschrieben wird
    \*------------------------------------------------------------------------------------------*/

    toggle = tmp = *pShort;

    /*--- und nun ins Flash schreiben - die Adresse ist die letzte an die Daten geschrieben werden ---*/
    *((volatile unsigned short *)(pAddr)) = MX_Program_Buffer;

retry:
    while (1) {
        ReadWert = *((volatile unsigned short *)pAddr);
        DBG_FLASH("0x%x 0x%x\n", ReadWert, toggle);
        if ((ReadWert != tmp) && (ReadWert != toggle)) {        /*--- Q7 != Data ---*/
            if (ReadWert & 0x20) {        /*--- Q5 set (timeout) ---*/
                DBG_FLASH("Q5 set 0x%x 0x%x 0x%x\n", pAddr, ReadWert, tmp);
                status = 0x20;
                break;
            }
            if (ReadWert & 0x02) {        /*--- Q1 set (abort) ---*/
                DBG_FLASH("Q1 set 0x%x 0x%x 0x%x\n", pAddr, ReadWert, tmp);
                status = 0x02;
                break;
            }
            toggle = ReadWert;
        } else {
            break;      /*--- Q7 == Data ---*/
        } 
    }

    ReadWert = *((volatile unsigned short *)pAddr);
    if (ReadWert != tmp) {
        if (j < 20) {   /*--- es gab einen Effekt, dass ein timeout signalisiert wurde, obwohl der Flash noch ---*/
            j++;        /*--- beim flashen war, nach mehrmaligem lesen war alles i.O. ---*/
            DBG_FLASH("retry 0x%x 0x%x\n", ReadWert, tmp);
            goto retry;
        } else {
            DebugPrintf("\n<FlashBlock>: %sError: Addr 0x%x should=0x%x read=0x%x read1=0x%x!\n", 
                (ReadWert & 0x02) ? "Buffer ":"", pAddr, *pShort, ReadWert, *((volatile unsigned short *)pAddr));
            if (status == 0x02)
                FlashReset(MX_Write_Buffer);        /*--- hier Write_Buffer_Abort ---*/ 
            FlashReset(MX_Flash_Reset);
            for (i=0;i<datalen;i++) {
                if (*pdata++ != *((volatile unsigned char *)Addr)) {
#ifdef ARM946e
                    Enable();
#endif
                    return 0;
                }
                Addr += 1;
            }
        }
    }

#ifdef ARM946e
    Enable();
#endif
    return datalen;
}
#else  /*--- #if defined(EEPROM) ---*/
extern unsigned int i2c_block_write(unsigned short eeprom_mem_address, unsigned char *WriteBuffer, unsigned int WriteLength); 
unsigned int (*_i2c_block_write)(unsigned short , unsigned char *, unsigned int) = &i2c_block_write;
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int flash_Read(unsigned int adr, unsigned char *pdata, unsigned int len) {
    memcpy((unsigned char *)pdata, (void *)adr, len);
    return len;
}

/*------------------------------------------------------------------------------------------*\
 * wenn ein Bufferwrite zur Verfügung steht, dann werden gleich mehrere Bytes geschrieben
 *
 *   |< config_area < 0         >|< config_area >= 0                                     >|
 *   +------------------------------------------------------------------------------------+
 *   |                           | config    |                                            |
 *   +------------------------------------------------------------------------------------+
 *                               ^save_urlader_config.start_addr
 *
\*------------------------------------------------------------------------------------------*/
int flash_Write(unsigned int adr, unsigned char *pdata, unsigned int len) {

#if defined(EEPROM)
    return (*_i2c_block_write)(adr, pdata, len);
#else
    unsigned int Bytes = 0;
    unsigned int  Address;
    unsigned char *pAddr;
    unsigned int written;
    unsigned int write;
    int          config_area, config_len;
    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned int buffer_size;
   
    Address = UNCACHED(adr);
    pAddr = (unsigned char *)Address;

    if (Flash->Device.Blockmode)
        buffer_size = Flash->Device.Geometry.writeBuffer_size;
    else
        buffer_size = sizeof(unsigned short);

    DBG_FLASH("[flash_Write] adr 0x%x len %d ", Address, len);

#if defined(CONFIG_MIPS_AR7) && !defined(FLASH_UPDATE_DRIVER)
    if (is_Vlynq_Eeprom_Boot()) {
        memcpy((char *)CACHED(Address), pdata, len);
        return len;
    }
#endif

    while (Bytes < len) {
        /*--- schreiben an ungeraden Adressen erfolgt Byteweise ---*/
        if ((Address & 1) || ((len - Bytes) == 1)) {
#ifndef NDEBUG
            if ((Address & 1) && (Flash->Device.Blockmode))      /*--- zur Sicherheit eine Meldung ---*/ 
                DebugPrintf("<unaligned address> ");
#endif
            written = flash_WriteByte((unsigned int)pAddr, *pdata);
        } else {
            /*--- bei Benutzung des Writebuffers die Urladerconfig berücksichtigen ---*/
            write = (len - Bytes) > buffer_size ? buffer_size : (len - Bytes);
            write &= ~1;                                    /*--- Länge muss gerade sein ---*/
            config_area = ((unsigned int)pAddr -  save_urlader_config.start_addr); 
            if (!Delete_Default_Config && (config_area >= 0) && (config_area < save_urlader_config.size)) {
                config_len = save_urlader_config.size - config_area;
                config_len = (config_len > buffer_size) ? buffer_size : config_len;
                /*--- wir dürfen maximal "write" Bytes schreiben ---*/
                config_len = (config_len > write) ? write : config_len; 
                memcpy(buffer, 
                       &save_urlader_config.data[(unsigned int)pAddr - save_urlader_config.start_addr],
                       config_len);
                written = MX_Write_Block((unsigned int)pAddr, buffer, config_len);
            } else {    
                /*------------------------------------------------------------------------------------------*\
                 * save_urlader_config.size ist beim Flash-Update-Treiber immer 0, damit kann es nicht zu 
                 * Fehlern kommen da config_area < 0 durch Überschreitung des Wertebereichs werden kann
                 * im Urlader tritt dieser Fehler nicht auf, da save_urlader_config.start_addr gesetzt ist
                \*------------------------------------------------------------------------------------------*/
                if (save_urlader_config.size && (config_area < 0) && (((unsigned int)pAddr + write) > save_urlader_config.start_addr)) {
                    /*--- wir würden in den Configbereich hineinschreiben - also write verkleinern ---*/
                    write = save_urlader_config.start_addr - (unsigned int)pAddr;
                }
                written = MX_Write_Block((unsigned int)pAddr, pdata, write);
            }
        }
        pdata += written;
        pAddr += written;
        Bytes += written;

        if (written == 0) {
            DebugPrintf("<ERROR: Flash write aborted %x>\n", (int)pAddr);
            break;
        }
    }

    /*--- DebugPrintf("[InvalidateDCache] 0x%x %d\n", adr, len); ---*/
    InvalidateDCache(adr, len);
    return Bytes;
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned short cfi_read_short(unsigned short offset) {

    unsigned short tmp;

    tmp = (*((volatile unsigned short *)(FLASH_BASE  + FLASH_OFFSET(offset + 0))) & 0xFF);
    tmp += (*((volatile unsigned short *)(FLASH_BASE + FLASH_OFFSET(offset + 1))) & 0xFF) << 8;

    return tmp;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned char cfi_read_char(unsigned short offset) {

    return (*((volatile unsigned short *)(FLASH_BASE + FLASH_OFFSET(offset))) & 0xFF);
}
    
/*------------------------------------------------------------------------------------------*\
 * stellt die Flashparameter entsprechend den Werten des CFI ein
\*------------------------------------------------------------------------------------------*/
unsigned int set_flash_Device(struct _Flash_Functions_ *flash) {

    unsigned char *pchar;
    unsigned int ret = FLASH_SUCCESS;
    int i = 0;
    unsigned char addr;
#ifdef INTEL_FLASH
    unsigned int intel = 0;
#endif
    unsigned short bottom;
    unsigned short write_buffer;

    memset(flash, 0, sizeof(struct _Flash_Functions_));

    /*--- mal sehen ob der Intelflash die Kommandosequenz verträgt ---*/
    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write1)) = MX_Enable_Rom_Write1_Data;
    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write2)) = MX_Enable_Rom_Write2_Data;
    *((volatile unsigned short *)(FLASH_BASE + MX_Enable_Rom_Write3)) = Autosel;
     
    /*--- zuerst den Hersteller herausfinden ---*/
    flash->Device.Manufacturer = cfi_read_char(0x00);
    flash->Device.ID = cfi_read_char(0x01);
    if (flash->Device.ID == MIRRORBIT_DEVICE_ID) {    /*--- bei Mirrorbit steht Device-ID bei 0x0E ---*/
        flash->Device.ID = cfi_read_char(0x0E);
    }

    /*--- enable CFI- Query Read ---*/
    *((volatile unsigned short *)(FLASH_BASE + Enable_CFI_Query)) = CFI_Query;

    /*--- lesen der CFI- Identification Data Values ---*/
    /*--- zuerst testen des "QRY" Strings ---*/
    pchar = (unsigned char *)&flash->Device.Ident.Query;
    for (i=0;i<3;i++)
        *pchar++ = cfi_read_char(CFI_QRY_STRING + i) & 0xFF;
    if (strcmp(flash->Device.Ident.Query, "QRY")) {
        ret = FLASH_QUERY_FAILED;
    } else {
        /*--- lesen der restlichen Werte ---*/
        unsigned int *ptmp_int = (unsigned int *)&flash->Device.Ident.PriVendorCmdSet_ID;
        for (i=0;i<8;i+=2)
            *ptmp_int++ = cfi_read_short(CFI_PRIM_VENDOR_CMD + i);
    }
 
    /*--- System-Data lesen ---*/
    pchar = (unsigned char *)&flash->Device.System;
    for (i=0;i<sizeof(struct _CFI_System_Data_);i++) 
        *pchar++ = cfi_read_char(CFI_SYSTEM_DATA + i);

    /*--- Device-Geometrie lesen ---*/
    flash->Device.Size = (1L << cfi_read_char(CFI_GEO_DEVICE_SIZE));
    write_buffer = cfi_read_short(CFI_GEO_WRITE_BUFFER_SIZE);
    if (write_buffer)
        flash->Device.Geometry.writeBuffer_size = (1 << write_buffer);
    flash->Device.Geometry.num_erase_regions = cfi_read_char(CFI_GEO_NUM_ERASE_REGIONS);
    if (flash->Device.Geometry.num_erase_regions > 4)
        ret = FLASH_ERASE_REGIONS;

    /*--- read Erase region information ---*/
    addr = CFI_GEO_ERASE_INFO;    
    for (i=0;i<flash->Device.Geometry.num_erase_regions;i++, addr+=4) {
        flash->Device.Geometry.erase_regions[i].blk_num = cfi_read_short(addr)+1;
        flash->Device.Geometry.erase_regions[i].blk_size = cfi_read_short(addr+2)<<8; 
    }
    
    if (ret == FLASH_SUCCESS) {
        switch (flash->Device.Manufacturer) {
#ifdef INTEL_FLASH
            case INTEL_MANUFACTURE_ID:
                /*--- setzen der Flashfunktionen auf Intel-flash ---*/
                flash->Device.Organisation = flash->Device.ID & 1;
                flash->Program_Cmd = INTEL_Flash_Cmd;
                flash->Erase_Cmd = INTEL_Erase_Cmd;
                flash->Reset_Cmd = INTEL_FlashReset;
                intel = TRUE;
                break;
#endif
            case MX_MANUFACTURE_ID:
            case SPANSION_MANUFACTURE_ID:
            case ST_MANUFACTURE_ID:
                /*--- DebugPrintf("Device.Size 0x%x\n", flash->Device.Size); ---*/
                /*--- die MX29LV160XX tanzen aus der Reihe, das Bootflag steht nicht im CFI ---*/
                if (flash->Device.Size > 0x200000) {
                    /*--- Primary Vendor-Specific Extended Query Data lesen ---*/
                    addr = flash->Device.Ident.Addr_ext_Query_Table;
                    /*--- DebugPrintf("Device.Ident.Addr_ext_Query_Table 0x%x\n", addr + MX_BOOTSECTOR_FLAG_OFFSET); ---*/
                    bottom = cfi_read_char(addr + MX_BOOTSECTOR_FLAG_OFFSET);
                } else {
                    bottom = (flash->Device.ID & 1) ? 2 : 3;    /*--- do it by hand ---*/
                }
#if 0
                DebugPrintf("bottom %d\n", bottom);
                { 
                    int i;
                    for(i=0;i<32;i++) {
                        DebugPrintf("0x%x 0x%x\n", (addr + i), cfi_read_char(addr + i));
                    }
                }
#endif
                switch (bottom) {
                    case 2:
                        flash->Device.Organisation = BOTTOM_FLASH;
                        break;
                    case 3:
                        flash->Device.Organisation = TOP_FLASH;
                        break;
                    case 4:
                    case 5:
                        flash->Device.Organisation = UNIFORM_FLASH;
                        break;
                    case 0:
                        if (flash->Device.Manufacturer == ST_MANUFACTURE_ID) {
                            flash->Device.Organisation = UNIFORM_FLASH;
                            break;
                        }
                    default:
                        ret = FLASH_MX_BOTTOM_FAILED;
                }

                /*--- setzen der Flashfunktionen auf Macronix-flash ---*/
                flash->Device.Program_Cmd = MX_Flash_Cmd;
                flash->Device.Erase_Cmd = MX_Erase_Cmd;
                flash->Reset = MX_FlashReset;
                flash->Write = flash_Write;
                flash->Read = flash_Read;
#if !defined(FLASH_UPDATE_DRIVER)
                flash->Erase = Erase;                       /*--- ist universell einsetzbar ---*/
#endif
                flash->not_free = flash_not_free;
                flash->GetBlockSize = flash_GetBlockSize;
                /*--- bei den TOP- Flashs sind die Erase- Regions vertauscht angegeben, die Indetifikation der ---*/
                /*--- TOP- Flashs ist je nach Flashsize unterschiedlich ---*/
                /*--- der Einfachheit halber lesen wir die Erase- Regions in umgekehrter Reihenfolge ---*/
                if (((flash->Device.Organisation == BOTTOM_FLASH) && (flash->Device.Size > 0x200000)) || 
                     (flash->Device.Organisation == TOP_FLASH)){
                    addr = CFI_GEO_ERASE_INFO + ((flash->Device.Geometry.num_erase_regions - 1)<<2);    
                    for (i=0; i<flash->Device.Geometry.num_erase_regions; i++, addr-=4) {
                        flash->Device.Geometry.erase_regions[i].blk_num = cfi_read_short(addr)+1;
                        flash->Device.Geometry.erase_regions[i].blk_size = cfi_read_short(addr+2)<<8; 
                    }
                }
                if (flash->Device.Geometry.writeBuffer_size) {
                    if (flash->Device.Geometry.writeBuffer_size <= FLASH_BUFFER_SIZE)
                        flash->Device.Blockmode = TRUE;
                    else
                        DebugPrintf("ACHTUNG: FLASH_BUFFER_SIZE zu kein\n");
                }
                break;
            default:
                ret = FLASH_ID_FAILED;
                break;
        }
    }

    if (ret == FLASH_SUCCESS) {
        for (i=0;i<flash->Device.Geometry.num_erase_regions;i++) {
            flash->Device.Geometry.erase_regions[i].size = 
                flash->Device.Geometry.erase_regions[i].blk_size * flash->Device.Geometry.erase_regions[i].blk_num;
        }

        flash->Reset();

#ifdef INTEL_FLASH
        if (intel)
            INTEL_Unlock(FLASH_BASE, FLASH_BASE + flash->Device.Size);
#endif
    } else  {
        print_flash_info();
        DebugPrintf("<ERROR>: no valid Flash detected 0x%x\n", ret);
    }

    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash_device(void) {

    Flash = &nor_Flash;
    return set_flash_Device(Flash);
}

