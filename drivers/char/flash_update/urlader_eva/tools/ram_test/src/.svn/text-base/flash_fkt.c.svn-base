/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "urlader_config.h"
#include "flash16.h"
#include "memory.h"
#include "errors.h"
#include "support.h"
#include "hw.h"
#include "target.h"
#include "sio.h"

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8)  /*--- AR7 Mips ---*/
#define FLASH_BASE              UNCACHED(FLASH_BASE_ADDRESS)
#define DRAM_BASE               UNCACHED(DRAM_BASE_ADDRESS)
#elif defined(ARM946e)      /*--- UBIK ---*/
#define FLASH_BASE              FLASH_BASE_ADDRESS
#define DRAM_BASE               DRAM_BASE_ADDRESS
#elif defined(ARM926)       /*--- ARM926 ---*/
#define FLASH_BASE              FLASH_BASE_ADDRESS
#define DRAM_BASE               DRAM_BASE_ADDRESS
#else
#error no known CPU defined
#endif

#ifndef NDEBUG
#define DEBUG_FLASH
#define DBG_FLASH(...)      DebugPrintf(__VA_ARGS__)
#define DBG_FLASH_CFI(...)  DebugPrintf(__VA_ARGS__)
#else
#define DBG_FLASH(...)  
#define DBG_FLASH_CFI(...)  
#endif

#define FLASH_MAX_WAIT      125

/*--- static int    FWBopen=FALSE; ---*/

struct _Flash_Functions_    Flash;
/*------------------------------------------------------------------------------------------*\
 * Speicherplatz für die Urlader- konfiguration
\*------------------------------------------------------------------------------------------*/
#ifdef SAVE_URLADER_CONFIG
unsigned int Delete_Default_Config = FALSE;
struct _save_urlader_config_ save_urlader_config;
#endif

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
    volatile unsigned char *Dummy = (volatile unsigned char *)DRAM_BASE;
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
unsigned int MX_Cmd(volatile unsigned int Addr, unsigned int Cmd, unsigned short Wert, unsigned int Error) {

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
unsigned int MX_Flash_Cmd(volatile unsigned int Addr, unsigned short Wert) {

    return MX_Cmd(Addr, MX_Program, Wert, PROGRAM_ERROR_WRITE_FAILED);
        
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int MX_Erase_Cmd(volatile unsigned int Addr) {

    return MX_Cmd(Addr, MX_Erase, 0xFFFF, PROGRAM_ERROR_CLEAR_FAILED);
        
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef INTEL_FLASH
void INTEL_FlashReset(void) {

    FlashReset(INTEL_Read_Array);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int INTEL_Cmd(volatile unsigned int Addr, unsigned int Cmd, unsigned short Wert, unsigned int Error) {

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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int INTEL_Flash_Cmd(volatile unsigned int Addr, unsigned short Wert) {

    return INTEL_Cmd(Addr, INTEL_Enable_Rom_Write, Wert, PROGRAM_ERROR_WRITE_FAILED);
        
}

/*------------------------------------------------------------------------------------------*\
 * da alle Sectoren des INTEL- C3 nach dem Reset gelockt sind ...
\*------------------------------------------------------------------------------------------*/
void INTEL_Unlock(unsigned int start, unsigned int end) {

#ifdef ARM946e
    Disable();
#endif
    while (start < end) {
        if (INTEL_Cmd((volatile unsigned int)start, INTEL_Lock_Cmd, INTEL_Unlock_Block, PROGRAM_ERROR_UNLOCK_FAILED) != PROGRAM_ERROR_NO_ERROR) {
            DebugPrintf("UNLOCK failed %x\n", *((volatile unsigned short *)(start)));
        }
        INTEL_FlashReset();
        start += FWBGetBlockSize(start);
    }
#ifdef ARM946e
    Enable();
#endif
}
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int INTEL_Erase_Cmd(volatile unsigned int Addr) {

    return INTEL_Cmd(Addr, INTEL_Erase, INTEL_Sector_Erase_Data, PROGRAM_ERROR_CLEAR_FAILED);
        
}
#endif  /*--- #ifdef INTEL_FLASH ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short cfi_read_short(unsigned short offset) {

    unsigned short tmp;

    tmp = (*((volatile unsigned short *)(FLASH_BASE + (offset << 1))) & 0xFF);
    tmp += (*((volatile unsigned short *)(FLASH_BASE + ((offset + 1) << 1))) & 0xFF) << 8;

    return tmp;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned char cfi_read_char(unsigned short offset) {

    return (*((volatile unsigned short *)(FLASH_BASE + (offset << 1))) & 0xFF);
}
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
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
        
        DebugPrintf("\n%s %s %s-%sFlash %dMB ",flash, manufacturer ? manufacturer:"<UNKNOWN>", geometry,
                                    Flash.Device.Blockmode ? "MirrorBit-":"", 
                                    Flash.Device.Size>>20);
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
#endif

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
    unsigned short write_buffer;
    unsigned short bottom;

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
    *((volatile unsigned short *)(FLASH_BASE + (0x55<<1))) = CFI_Query;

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
    flash->Device.Size = (1 << cfi_read_char(CFI_GEO_DEVICE_SIZE));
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
                /*--- die MX29LV160XX tanzen aus der Reihe, das Bootflag steht nicht im CFI ---*/
                if (flash->Device.Size > 0x200000) {
                    /*--- Primary Vendor-Specific Extended Query Data lesen ---*/
                    addr = flash->Device.Ident.Addr_ext_Query_Table;
                    bottom = cfi_read_char(addr + MX_BOOTSECTOR_FLAG_OFFSET);
                } else {
                    bottom = (flash->Device.ID & 1) ? 2 : 3;    /*--- do it by hand ---*/
                }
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
                    default:
                        ret = FLASH_MX_BOTTOM_FAILED;
                }

                /*--- setzen der Flashfunktionen auf Macronix-flash ---*/
                flash->Program_Cmd = MX_Flash_Cmd;
                flash->Erase_Cmd = MX_Erase_Cmd;
                flash->Reset_Cmd = MX_FlashReset;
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
                if (flash->Device.Geometry.writeBuffer_size == FLASH_BUFFER_SIZE)
                    flash->Device.Blockmode = TRUE;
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

        flash->Reset_Cmd();

#ifdef INTEL_FLASH
        if (intel)
            INTEL_Unlock(FLASH_BASE, FLASH_BASE + flash->Device.Size);
#endif
    } else  {
#if !defined(NDEBUG)
        print_flash_info();
        DebugPrintf("<ERROR>: no valid Flash detected 0x%x\n", ret);
#else
        sio_puts("<ERROR>: no valid Flash detected\n");
#endif
    }

    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int getflashsize(void) {
    return Flash.Device.Size;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int FWBGetBlockSize(unsigned int address) {

    int i;
    unsigned int regions = 0;

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8)
    address&=0x1fffffff;       /*--- address in den uncached bereich mappen ---*/
    address|=0xa0000000;
#endif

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
 * testet den Inhalt eines Segments, wenn es leer ist wird FALSE zurückgegeben
\*------------------------------------------------------------------------------------------*/
#if 0
unsigned int flash_not_free(unsigned int start_address, unsigned int len) {
    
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
void set_urlader_flash_address(unsigned int bytes) {

    save_urlader_config.flash_addr += bytes;
    if (save_urlader_config.flash_addr >= save_urlader_config.end_addr)
        save_urlader_config.flash_addr = save_urlader_config.start_addr;
    return;
}
#endif  /*--- #ifdef 0 ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int init_flash_device(void) {
    return set_flash_Device(&Flash);
}
    
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int FWBWriteByte(unsigned int adr, unsigned char cVal) {

    bit16u  *pDest, *pSrc;
    char     Data[2];

#ifdef SAVE_URLADER_CONFIG
    if (adr == save_urlader_config.flash_addr) {
        if (!Delete_Default_Config) {
            cVal = save_urlader_config.data[save_urlader_config.flash_addr - save_urlader_config.start_addr];
            set_urlader_flash_address(1);
        }
    }
#endif /*--- #ifdef SAVE_URLADER_CONFIG ---*/
    
    pSrc = (bit16u *)(adr &~ 1);
    pDest = (bit16u *)Data;
    *pDest = *pSrc;
    Data[adr & 1] = cVal;
    
    if (PROGRAM_ERROR_NO_ERROR == Flash.Program_Cmd((volatile unsigned int)pSrc, (unsigned short)*pDest))
        return 1;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int MX_Write_Block(unsigned int Addr, unsigned char *pdata, unsigned int datalen) {

    unsigned char buffer[FLASH_BUFFER_SIZE];
    unsigned short ReadWert = 0;
    unsigned short *pShort = (unsigned short *)pdata;
    unsigned short *pAddr = (unsigned short *)Addr;
    unsigned int SectorSize = FWBGetBlockSize(Addr);
    int i, j = 0, status = 0;
    
    if (!SectorSize) {
#if !defined(NDEBUG)
        DebugPrintf("Error: <sector_size == 0 Addr 0x%x>\n", Addr);
#else
        sio_puts("Error: <sector_size == 0>\n");
#endif
        return 0;
    }

    if (datalen > FLASH_BUFFER_SIZE) {
#if !defined(NDEBUG)
        DebugPrintf("Error: <len > FLASH_BUFFER_SIZE>\n");
#else
        sio_puts("Error: <len > FLASH_BUFFER_SIZE>\n");
#endif
        return 0;
    }
        
    if ((unsigned int)pdata & 1) {
        memset(buffer, 0xff, FLASH_BUFFER_SIZE);
        memcpy(buffer, pdata, datalen);   /*--- die daten sind unaligned ---*/
        pShort = (unsigned short *)buffer;
    }

    /*--- wir dürfen nicht über eine Sectorgrenze schreiben ---*/
    if (((unsigned int)pAddr % SectorSize) && (datalen > ((unsigned int)pAddr % SectorSize))) {
        datalen -= (unsigned int)pAddr % SectorSize;
    }

    /*--- nicht über die Grenze des Writebuffers schreiben ---*/
    if (((unsigned int)pAddr % FLASH_BUFFER_SIZE) && (datalen > (FLASH_BUFFER_SIZE - ((unsigned int)pAddr % FLASH_BUFFER_SIZE)))) {
        datalen = (FLASH_BUFFER_SIZE - ((unsigned int)pAddr % FLASH_BUFFER_SIZE));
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

    /*--- und nun ins Flash schreiben - die Adresse ist die letzte an die Daten geschrieben werden ---*/
    *((volatile unsigned short *)(pAddr)) = MX_Program_Buffer;

retry:
    while (1) {
        ReadWert = *((volatile unsigned short *)pAddr);
        if ((ReadWert & 0x80) != (*pShort & 0x80)) {        /*--- Q6 still programming ---*/
            if (ReadWert & 0x20) {        /*--- Q5 set (timeout) ---*/
                DBG_FLASH("Q5 set 0x%x 0x%x\n", pAddr, ReadWert);
                status = 0x20;
                break;
            }
            if (ReadWert & 0x02) {        /*--- Q1 set (abort) ---*/
                DBG_FLASH("Q1 set 0x%x 0x%x\n", pAddr, ReadWert);
                status = 0x02;
                break;
            }
        } else {
            break;      /*--- Q6 not toggling ---*/
        } 
    }

    ReadWert = *((volatile unsigned short *)pAddr);
    if (ReadWert != *pShort) {
#if !defined(NDEBUG)
        DebugPrintf("\n<FlashBlock>: %sError: Addr 0x%x should=0x%x read=0x%x !\n", 
                (ReadWert & 0x02) ? "Buffer ":"", pAddr, *pShort, ReadWert);
#else
        sio_puts("\n<FlashBlock: Error\n");
#endif
        if (j < 20) {   /*--- es gab einen Effekt, dass ein timeout signalisiert wurde, obwohl der Flash noch ---*/
            j++;        /*--- beim flashen war, nach mehrmaligem lesen war alles i.O. ---*/
            goto retry;
        } else {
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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 0
int FWBOpen(unsigned int base) {

    FWBopen=FALSE;
#if !defined(EEPROM)
    if (FWBGetBlockSize(base)==0)
        return(FALSE);
#endif
    FWBopen=TRUE;
    return(TRUE);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int FWBClose(void) {

    if (!FWBopen)
        return(FALSE);
    FWBopen=FALSE;
    return(TRUE);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned short getwritebuffer_use(void) {

#if !defined(EEPROM)
    return Flash.Device.Blockmode ? FEATURE_BUFFER_WRITE : 0;
#else
    return 0;
#endif
}

/*------------------------------------------------------------------------------------------*\
 * wird nur von TFFS_Init benutzt, da zur Laufzeit bis dahin noch nichts initialisiert ist 
 * und sowieso sofort gelöscht werden soll, um die Environmentvariablen neu zu setzen
\*------------------------------------------------------------------------------------------*/
unsigned int erase(unsigned int start, unsigned int end) {

#if defined(EEPROM)
    memset((char *)start, 0xff, end - start);   /*--- wir haben gar keinen Flash ---*/
    return PROGRAM_ERROR_NO_ERROR;
#else
    unsigned int ret = PROGRAM_ERROR_NO_ERROR;
    unsigned int len;

	DBG_FLASH("Erasing from 0x%x to 0x%x\n", start, end);

    while (start < end) {
        len = FWBGetBlockSize(start);
        if (flash_not_free(start, len))
            if ((ret = Flash.Erase_Cmd((volatile unsigned int)start)) != PROGRAM_ERROR_NO_ERROR)
                break;      /*--- hier ist was schief gegangen ---*/
        start += len;

    }
#ifdef DEBUG_FLASH
    if (ret)
        DebugPrintf("Formatting Flash disk Failed! 0x%x\n", ret);
#endif
    return ret;
#endif
}
#endif

/*------------------------------------------------------------------------------------------*\
 * wenn ein Bufferwrite zur Verfügung steht, dann werden gleich mehrere Bytes geschrieben
\*------------------------------------------------------------------------------------------*/
int FWBWrite(unsigned int adr, unsigned char *pdata, unsigned int len) {

#if defined(EEPROM)
    return (*_i2c_block_write)(adr, pdata, len);
#else
    unsigned int Bytes = 0;
    unsigned char *pAddr = (unsigned char *)adr;
    unsigned int written;
    unsigned int write;
    /*--- int          config_area, config_len; ---*/
    /*--- unsigned char buffer[FLASH_BUFFER_SIZE]; ---*/

#if !defined(NDEBUG)
    DBG_FLASH("[FWBWrite] adr 0x%x len %d ", adr, len);
#endif

    while (Bytes < len) {
        /*--- schreiben an ungeraden Adressen erfolgt Byteweise ---*/
        if ((adr & 1) || (!Flash.Device.Blockmode) || ((len - Bytes) == 1)) {
#if !defined(NDEBUG)
            if ((adr & 1) && (Flash.Device.Blockmode))      /*--- zur Sicherheit eine Meldung ---*/ 
                DebugPrintf("<unaligned address> ");
#endif
            written = FWBWriteByte((unsigned int)pAddr, *pdata);
        } else {
            /*--- bei Benutzung des Writebuffers die Urladerconfig berücksichtigen ---*/
            write = (len - Bytes) > FLASH_BUFFER_SIZE ? FLASH_BUFFER_SIZE : (len - Bytes);
            write &= ~1;                                    /*--- Länge muss gerade sein ---*/
#if 0
            config_area = ((unsigned int)pAddr -  save_urlader_config.start_addr); 
            if ((config_area >= 0) && (config_area < URLADER_CONFIG_SIZE) && !Delete_Default_Config) {
                config_len = URLADER_CONFIG_SIZE - config_area;
                config_len = (config_len > FLASH_BUFFER_SIZE) ? FLASH_BUFFER_SIZE : config_len;
                /*--- wir dürfen maximal "write" Bytes schreiben ---*/
                config_len = (config_len > write) ? write : config_len; 
                memcpy(buffer, 
                       &save_urlader_config.data[save_urlader_config.flash_addr - save_urlader_config.start_addr],
                       config_len);
                written = MX_Write_Block((unsigned int)pAddr, buffer, config_len);
                set_urlader_flash_address(written);
            } else {
#endif
                written = MX_Write_Block((unsigned int)pAddr, pdata, write);
            /*--- } ---*/
        }
        pdata += written;
        pAddr += written;
        Bytes += written;

        if (written == 0) {
#if !defined(NDEBUG)
            DebugPrintf("<ERROR: Flash write aborted %x>\n", (int)pAddr);
#else
            sio_puts("<ERROR: Flash write aborted\n");
#endif
            break;
        }
    }

    return Bytes;
#endif
}

