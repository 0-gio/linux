/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _PROGRAM_H_
#define _PROGRAM_H_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define PROGRAM_ERROR_NO_ERROR                  0
#define PROGRAM_ERROR_WRITE_FAILED              1
#define PROGRAM_ERROR_CLEAR_FAILED              2
#define PROGRAM_ERROR_MANUFACTURER_FAILED       3
#define PROGRAM_ERROR_LAYOUT_FAILED             4
#define PROGRAM_ERROR_CRC_FAILED                5
#define PROGRAM_ERROR_UNKNOWN                   6
#define PROGRAM_ERROR_UNLOCK_FAILED             7

#define CFI_Query                               0x98
#define Autosel                                 0x90

/*-------------------------------------------------------------------------------------*\
 * MACRONIX Definitionen
\*-------------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)
#define FLASH_OFFSET(ADDR) (((ADDR) << 1) ^ (0x2))
#else
#define FLASH_OFFSET(ADDR)  ((ADDR) << 1)
#endif

#define Enable_CFI_Query                        FLASH_OFFSET(0x0055) /*--- address for cfi query enable ---*/
#define MX_Enable_Rom_Write1      				FLASH_OFFSET(0x0555) /*--- address1 ---*/
#define MX_Enable_Rom_Write2      				FLASH_OFFSET(0x02AA) /*--- address2 ---*/
#define MX_Enable_Rom_Write3      				FLASH_OFFSET(0x0555) /*--- address3 ---*/
#define MX_Enable_Rom_Write4      				FLASH_OFFSET(0x0555) /*--- address4 ---*/
#define MX_Enable_Rom_Write5      				FLASH_OFFSET(0x02AA) /*--- address5 ---*/
#define MX_Enable_Rom_Write6      				FLASH_OFFSET(0x0555) /*--- address6 ---*/

#define MX_Enable_Rom_Write1_Data 				0xAA      /*--- data for address1 ---*/
#define MX_Enable_Rom_Write2_Data 				0x55      /*--- data for address2 ---*/
#define MX_Program                				0xA0      /*--- program ---*/
#define MX_Autosel                				0x90      /*--- autosel ---*/
#define MX_Erase                  				0x80      /*--- Enable erase ---*/
#define MX_Enable_Rom_Write4_Data 				0xAA      /*--- data for address4 ---*/
#define MX_Enable_Rom_Write5_Data 				0x55      /*--- data for address5 ---*/
#define MX_ChipErase              				0x10      /*--- chip erase ---*/
#define MX_SectorErase            				0x30      /*--- Sector erase ---*/ 
#define MX_Enable_Rom_Erase       				0x80      /*--- data for chiperase ---*/
#define MX_toggle6                				0x40
#define MX_toggle62               				0x44
#define MX_Flash_Reset							0xF0      /*--- data for flashreset ---*/

#define MX_Write_Buffer                         0x25
#define MX_Program_Buffer                       0x29

#define MIRRORBIT_DEVICE_ID                     0x7E      /*--- Mirrorbit Flashs Macronix/Spansion ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MX_MANUFACTURE_ID                       0xC2      
#define MX_DEVICE_ID_64MB_TOP                   0xC9      /*--- MX29LV640AT ---*/
#define MX_DEVICE_ID_64MB_BOTTOM                0xCB      /*--- MX29LV640AT ---*/ 
#define MX_DEVICE_ID_32MB_TOP                   0xA7      /*--- MX29LV320AT ---*/
#define MX_DEVICE_ID_32MB_BOTTOM                0xA8      /*--- MX29LV320AB ---*/
#define MX_DEVICE_ID_16MB_TOP                   0xC4      /*--- MX29LV160AT ---*/
#define MX_DEVICE_ID_16MB_BOTTOM                0x49      /*--- MX29LV160AB ---*/

#define MX_MEMORY_TYPE_SPI                      0x20      /*--- MX25L6405 ---*/
#define MX_SIZE_64MB_SPI                        0x17      
#define MX_SIZE_128MB_SPI                       0x18      

/*------------------------------------------------------------------------------------------*\
 * Spansion ist identisch zu Macronix
\*------------------------------------------------------------------------------------------*/
#define SPANSION_MANUFACTURE_ID                 0x01
#define SPANSION_L016A_BOTTOM                   0x49
#define SPANSION_L016A_TOP                      0xC4
#define SPANSION_L032A_MIRROR_BT                0x1A      /*--- kann sowohl Bottom als auch Top sein ---*/
#define SPANSION_L032A_MIRROR_UNIFORM           0x1D
#define SPANSION_L064A_MIRROR_BT                0x10
#define SPANSION_L064A_MIRROR_UNIFORM           0x0C
#define SPANSION_L064A_MIRROR_UNIFORM_R67       0x13      /*--- wird vom Design nicht unterstützt ---*/

#define SPANSION_MEMORY_TYPE_SPI                0x02      /*--- S25FL064A ---*/
#define SPANSION_MEMORY_TYPE_I_SPI              0x19      /*--- S70FL256P ---*/
#define SPANSION_MEMORY_TYPE_II_SPI             0x20      /*--- S25FL129 ---*/
#define SPANSION_SIZE_64MB_SPI                  0x16      

/*------------------------------------------------------------------------------------------*\
 * ST ist identisch zu Macronix
\*------------------------------------------------------------------------------------------*/
#define ST_MANUFACTURE_ID                       0x20
#define ST_M29W640GH_GL                         0x0C
#define ST_M29W640GT_GB                         0x10
#define ST_M29W128GH_GL                         0x7E

/*------------------------------------------------------------------------------------------*\
 * offsets cfi
\*------------------------------------------------------------------------------------------*/
#define CFI_QRY_STRING                          0x10
#define CFI_PRIM_VENDOR_CMD                     0x13
#define CFI_SYSTEM_DATA                         0x1B
#define CFI_GEO_DEVICE_SIZE                     0x27
#define CFI_GEO_WRITE_BUFFER_SIZE               0x2A
#define CFI_GEO_NUM_ERASE_REGIONS               0x2C
#define CFI_GEO_ERASE_INFO                      0x2D


/*--- macronix spezifisch, die Adresse der Primary Table wird separat ermittelt ---*/
#define MX_BOOTSECTOR_FLAG_OFFSET               0x0F    


/*------------------------------------------------------------------------------------------*\
 * INTEL Definitionen
\*------------------------------------------------------------------------------------------*/
#define INTEL_Read_Array                        0xFFFF
#define INTEL_Read_ID_Data                      0x9090
#define INTEL_Read_Status                       0x7070
#define INTEL_Clear_Status                      0x5050
#define INTEL_Enable_Rom_Write                  0x4040
#define INTEL_Erase                             0x2020
#define INTEL_Erase_Suspend                     0xB0B0
#define INTEL_Erase_Resume                      0xD0D0
#define INTEL_Lock_Cmd                          0x6060
#define INTEL_Lock_Block                        0x0101
#define INTEL_Unlock_Block                      0xD0D0
#define INTEL_Lock_Down_Block                   0x2F2F
#define INTEL_Protection_Block                  0xC0C0
#define INTEL_Sector_Erase_Data                 0xD0D0

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define INTEL_MANUFACTURE_ID                    0x89
#define INTEL_DEVICE_ID_8M_TOP                  0xC0      /*--- 8-MBit Top Boot Device ---*/
#define INTEL_DEVICE_ID_8M_BOTTOM               0xC1      /*--- 8-MBit Bottom Boot Device ---*/
#define INTEL_DEVICE_ID_16M_TOP                 0xC2      /*--- 16-MBit Top Boot Device ---*/
#define INTEL_DEVICE_ID_16M_BOTTOM              0xC3      /*--- 16-MBit Bottom Boot Device ---*/
#define INTEL_DEVICE_ID_32M_TOP                 0xC4      /*--- 32-MBit Top Boot Device ---*/
#define INTEL_DEVICE_ID_32M_BOTTOM              0xC5      /*--- 32-MBit Bottom Boot Device ---*/
#define INTEL_DEVICE_ID_64M_TOP                 0xCC      /*--- 64-MBit Top Boot Device ---*/
#define INTEL_DEVICE_ID_64M_BOTTOM              0xCD      /*--- 64-MBit Bottom Boot Device ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define TOP_FLASH           0
#define BOTTOM_FLASH        1
#define UNIFORM_FLASH       2
#define FLASH_BUFFER_SIZE   256

/*------------------------------------------------------------------------------------------*\
 * Definitionen SPI-Flash
 * nach einigen Komandos muss CE wieder high sein -> deshalb gleich (x << 24)
 * gesetzt werden diese mit spi_cmd_simple
 * beim PUMA-SPI-Interface hat sich das Interface geändert, Kommandos werden nicht geshiftet
\*------------------------------------------------------------------------------------------*/
#if defined(ARM1176) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR7242) || defined(CONFIG_MIPS_AR9344)
    #define SPI_CMD_SHIFT_24   0
#else
    #define SPI_CMD_SHIFT_24   24
#endif
#define SPI_WRITE_ENABLE                    (0x06 << SPI_CMD_SHIFT_24)       /*--- write enable ---*/
#define SPI_WRITE_DISABLE                   (0x04 << SPI_CMD_SHIFT_24)       /*--- write disable ---*/
#define SPI_READ_ID                         (0x9F << 24)       /*--- read identification ---*/
#define SPI_READ_STATUS                     (0x05 << SPI_CMD_SHIFT_24)       /*--- read status register ---*/
#define SPI_WRITE_STATUS                    (0x01 << 24)       /*--- write status register ---*/
#define SPI_READ                            (0x03 << 24)       /*--- read data ---*/
#define SPI_FASTREAD                        (0x0B << 24)       /*--- fast read data ---*/
#define SPI_PARALLEL_MODE                   (0x55 << 24)       /*--- parallel mode ---*/
#define SPI_SECTOR_ERASE                    (0xD8 << 24)       /*--- sector erase ---*/ 
#define SPI_CHIP_ERASE                      (0xD7 << 24)       /*--- chip erase ---*/
#define SPI_PAGE_PROGRAM                    (0x02 << 24)       /*--- page program ---*/
#define SPI_DEEP_POWER_DOWN                 (0xB9 << 24)       /*--- deep power down ---*/
#define SPI_ENTER_4K                        (0xA5 << 24)       /*--- enter 4kb ---*/
#define SPI_EXIT_4K                         (0xB5 << 24)       /*--- exit 4kb ---*/
#define SPI_RELEASE_POWER_DOWN              (0xAB << 24)       /*--- release from deep power-down ---*/
#define SPI_READ_ELECTRONIK_ID  SPI_REALEASE_POWER_DOWN        /*--- read electronic id ---*/
#define SPI_READ_ELECTRONIC_ID_MANUFACTURE  (0x9F << SPI_CMD_SHIFT_24)       /*--- read electronic manufacturer id & device id ---*/

/*--- status bits ---*/ 
#define WIP                 (1 << 0)
#define WEL                 (1 << 1)
#define BP0                 (1 << 2)
#define BP1                 (1 << 3)
#define BP2                 (1 << 4)
#define BP3                 (1 << 5)
#define PROG_ERROR          (1 << 6)
#define REG_WRITE_PROTECT   (1 << 7)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
enum flash_type {
    TYPE_NOR,
    TYPE_NAND,
    TYPE_SPI
};

typedef struct _flash_addr_ {
    unsigned int    start;
    unsigned int    end;
} flash_Addr;

struct _CFI_System_Data_ {
    unsigned char  min_VCC;
    unsigned char  max_VCC;
    unsigned char  min_VPP;
    unsigned char  max_VPP;
    unsigned char  write_timeout;
    unsigned char  buffer_write_timeout;
    unsigned char  erase_sector_timeout;
    unsigned char  erase_chip_timeout;
    unsigned char  max_write_timeout;
    unsigned char  max_buffer_write_timeout;
    unsigned char  max_erase_sector_timeout;
    unsigned char  max_erase_chip_timeout;
};
    
struct _CFI_Erase_Regions_ {
    unsigned short  blk_num;
    unsigned int    blk_size;
    unsigned int    size;
};
 
struct _CFI_Device_Geometry_ {
    unsigned short  flash_interface_size;
    unsigned short  interface_code;
    unsigned short  writeBuffer_size;
    unsigned char   num_erase_regions;
    struct _CFI_Erase_Regions_ erase_regions[4];
};

struct _CFI_ {
    char            Query[3];
    unsigned int    PriVendorCmdSet_ID;
    unsigned int    Addr_ext_Query_Table;
    unsigned int    AltVendorIDCode;
    unsigned int    Addr_Second_ext_Query_Table;   
};

#if defined(USE_NAND)
#include "nand.h"
#endif

struct _flash_device_ {
    unsigned char   Manufacturer;
    unsigned char   ID;
    unsigned char   Organisation;
    unsigned char   Blockmode;
    unsigned int    Size;
#if defined(USE_NAND)
    struct nand_Geometry            nand_Geometry;
    void            (*ecc_enable)(unsigned int chipselect);
    void            (*ecc_calculate)(unsigned char *pdata, unsigned char *pecc_code);
    enum ecc_errors (*ecc_correct)(unsigned char *pdata, unsigned char *read_ecc, unsigned char *calc_ecc);
#endif
    struct _CFI_                    Ident;
    struct _CFI_System_Data_        System;
    struct _CFI_Device_Geometry_    Geometry;

    int             (*Program_Cmd)(volatile unsigned int Addr, unsigned short Wert);
    int             (*Erase_Cmd)(volatile unsigned int Addr);
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int FWBOpen(unsigned int base);                             /*--- Prepare for flash writes ---*/
int FWBClose(void);                                         /*--- Write any pending data to flash ---*/
int Erase(unsigned int start, unsigned int end);

unsigned short getwritebuffer_use(void);
unsigned int getflashsize(void); 
unsigned int flash_size_error(void);
unsigned int flash_Poll(void); 

void print_flash_info(void);
unsigned int init_flash(void);
unsigned int init_flash_device(void);
struct _urlader_config_ *save_urlader_configuration(void);

void create_jffs2(unsigned int jffs2_size);
void set_urlader_flash_address(unsigned int bytes);

void set_flash_type(enum flash_type Type);
struct _Flash_Functions_ *get_flash_device(enum flash_type Type);
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
struct _Flash_Functions_ {
    struct _flash_device_   Device;
    int             (*Read)(volatile unsigned int Addr, unsigned char *pdata, unsigned int len);
    int             (*Write)(volatile unsigned int Addr, unsigned char *pdata, unsigned int len);
    int             (*Erase)(volatile unsigned int Addr, unsigned int size);
    void            (*Reset)(void);
    
    int             (*not_free)(unsigned int start_address, unsigned int len);
    unsigned int    (*GetBlockSize)(unsigned int address);
};

#endif /*--- #ifndef _PROGRAM_H_ ---*/
