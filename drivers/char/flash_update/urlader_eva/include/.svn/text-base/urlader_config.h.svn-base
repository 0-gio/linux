/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifndef _URLADER_CONFIG_
#define _URLADER_CONFIG_

#ifdef _ASSEMBLER_

/*------------------------------------------------------------------------------------------*\
 * Offsetwerte für EMIF- Controller- Werte aus struct _urlader_config_
\*------------------------------------------------------------------------------------------*/
#define CONFIG_ASYNC_WAIT_OFF        4
#define CONFIG_SDRAM_BANK_OFF        8
#define CONFIG_SDRAM_REFRESH_OFF    12
#define CONFIG_SDRAM_TIMING_OFF     16
#define CONFIG_ASYNC_BANK0          20      /*--- AR7 CS0 (FLASH) ---*/
#define CONFIG_ASYNC_BANK1          24      /*--- AR7 CS3 ---*/ 
#define CONFIG_ASYNC_BANK2          28      /*--- AR7 CS4 ---*/
#define CONFIG_ASYNC_BANK3          32      /*--- AR7 CS5 ---*/
#define CONFIG_FEATURE_LOW_OFF     100

#else /*--- #ifdef _ASSEMBLER_ ---*/

#include "emif.h"

/*------------------------------------------------------------------------------------------*\
 * Konfiguration
\*------------------------------------------------------------------------------------------*/
/*--- #define OLD_SDRAM_TIMING ---*/
#define KERNEL_ARGS_LEN     (1024)        /*--- wir haben noch kernel_arg_tmp, da kann es knapp werden ---*/

/*--- cpmac ---*/
#define CPMAC_INIT_BUFFER    20
#define CPMAC_INIT_RX_BUFFER 20           /*--- RX + TX = 32 ---*/
#define CPMAC_INIT_TX_BUFFER 12
#define AUTO_MDIX_WAIT      1500 /*--- ms ---*/

/*--- arp ---*/
#define MAX_ARP_ENTRIES	    5

/*--- tcp ---*/
#define MAX_SEG_SIZE        1440                /*--- Maximum Segment Size ---*/ 
#if defined(CONFIG_MIPS_IKANOS)         /*--- es gibt nur 12 Netzwerkbuffer ---*/ 
#define WINDOW_PACKETS      8                   /*--- unsere Windowsize = WINDOW_PACKETS * MAX_SEG_SIZE ---*/
#else
#define WINDOW_PACKETS      20                  /*--- unsere Windowsize = WINDOW_PACKETS * MAX_SEG_SIZE ---*/
#endif

#define SEND_TIMER          5       /*--- ms ---*/  /*--- diese Zeit werden Daten vor dem Senden gesammelt ---*/
#define RETRANSMIT_TIMEOUT  3500    /*--- ms ---*/ /*--- Zeit bis zum Retransmit ---*/
#define MAX_RETRANSMIT_COUNT 4                  /*--- Anzahl der Retransmits ---*/
#define DUP_ACK_CNT         1                   /*--- nach DUP_ACK_CNT+1 ACKs wird das Packet neu gesendet ---*/

/*--- udp ---*/
#define UDP_BOOT_PORT       5035

/*--- ftp ---*/
#define INDICATE_WRITE 	    64                  /*--- zum Ausgeben eines Punktes 64 ... ---*/
#define USERNAME_LEN	    16

/*--- shell ---*/
#define MAX_ARG_COUNT       32
#define INPUT_LINE_LEN      1024

/*--- queue ---*/
#define MAX_BUFFERS         192
#if defined(CONFIG_MIPS_UR8)                    /*--- die Gesamtlänge des Descriptors ist 2048 Bytes ---*/
#define BUFFER_DATA_SIZE    1972                /*--- die Bufferdescriptoren sollen 64 Bytealigned sein ---*/
#elif defined(CONIFG_MIPS_AR9)
#define BUFFER_DATA_SIZE    1998                /*--- die Bufferdescriptoren sollen 128 Bytealigned sein ---*/
#else
#define BUFFER_DATA_SIZE    2048
#endif

/*--- tffs ---*/
#define ENV_BUFFER_SIZE     (32*1024)

/*--- error leds blinkend, das Blinken wird über led_toggle gelöst, deshalb die merkwürdige Definition ---*/
#define ERROR_LED_FIRMWARE_CHECK_SUM        (((1)<<1)-1)
#define ERROR_LED_FIRMWARE_ILLEGAL_CONFIG   (((2)<<1)-1)
#define DEFAULT_CONFIG                      (((3)<<1)-1)
#define IP_NO_ADDRESS                       (((4)<<1)-1)

/*--- error leds statisch ---*/
/*--- init_cache        LED_1   (1) ---*/               /*--- reset_flash.s ---*/
/*--- sys_mem           LED_2   (2) ---*/               /*--- reset_flash.s ---*/
/*--- init_flash        LED_1 + LED_2 (3) ---*/         /*--- main.c ---*/
/*--- exception         LED_3   (4) ---*/               /*--- reset_flash.s ---*/
 
/*--- features - 64 Bit zum Signalisieren von Features ---*/
#define FEATURE_INIT            (1 <<  0)   /*--- initial Value ---*/
#define FEATURE_CPMAC_B         (1 <<  1)   /*--- use CPMAC B ---*/
#define FEATURE_BUFFER_WRITE    (1 <<  2)   /*--- flash uses Writebuffer (wird automatisch gesetzt) ---*/
#define FEATURE_PDEFAULT        (1 <<  3)   /*--- schreibt die Adresse der Defaultconfig ans Ende des Config ---*/
/*------------------------------------------------------------------------------------------*\
 * diese Featurebits sind neu, die Funktionalität war einkompiliert, es gibt ein Problem
 * mit alten Anlagen beim Urladerupdate, da die Bits nicht im Configbereich gesichert wurden
 * deshalb werden die oberen Featurebits aus der Defaultconfig gemerged
\*------------------------------------------------------------------------------------------*/
#define FEATURE_XILINX_RESET    (1 <<  4)   /*--- zieht Prog_B am Xilinx auf "low" ---*/
#define FEATURE_ARM926          (1 <<  5)   /*--- zeigt dem ar7_manager dass es sich um den Davinci handelt ---*/
#define FEATURE_PROFI_VOIP      (1 <<  6)   /*--- zeigt dem ar7_manager dass es sich um Profi-VoIP (load2ram) ---*/
#define FEATURE_CPU_QUARZ25     (1 <<  7)   /*--- syncroner Mode mit einem 25MHz Quarz ---*/
#define FEATURE_VLYNQ_BOOT      (1 <<  8)   /*--- zeigt an, ob die CPU über VLYNQ gebootet hat, wird automatisch gesetzt ---*/
#define FEATURE_ARM926_NEW      (1 <<  9)   /*--- FritzMedia 2. Generation (wird automatisch gesetzt) ---*/
#define FEATURE_FW_CRC          (1 << 10)   /*--- am Ende des FW-Segments ist eine CRC-Summe ---*/
#define FEATURE_DOUBLE_FW       (1 << 11)   /*--- die FW ist im mtd1 doppelt abgelegt ---*/
#define FEATURE_IKANOS          (1 << 12)   /*--- BigEndian + der Hauptspeicher beginnt bei physikalisch 0x0000000 (automatisch gesetzt) ---*/
#define FEATURE_BIGENDIAN       (1 << 13)   
#define FEATURE_NAND_FS         (1 << 14)   /*--- Filesystem liegt im NAND ---*/  

#if defined(EEPROM) || !defined(NDEBUG)
/*--- für die EEPROM-Version werden hier die Feature-Bits definiert, es gibt keine Default_config ---*/
#ifdef USE_CPMAC_B
#define FEATURE_CPMAC_B_INIT    FEATURE_CPMAC_B
#else
#define FEATURE_CPMAC_B_INIT    0
#endif        

#ifdef XILINX_RESET
#define FEATURE_XILINX_INIT     FEATURE_XILINX_RESET
#else
#define FEATURE_XILINX_INIT     0
#endif

#ifdef ARM926
#define FEATURE_ARM926_INIT     FEATURE_ARM926
#else
#define FEATURE_ARM926_INIT     0
#endif

#ifdef ARM1176
#define FEATURE_ARM1176_INIT     FEATURE_ARM926
#else
#define FEATURE_ARM1176_INIT     0
#endif

#if defined(PROFI_VOIP) || defined(EEPROM)
#define FEATURE_PROFI_VOIP_INIT FEATURE_PROFI_VOIP
#else
#define FEATURE_PROFI_VOIP_INIT 0
#endif

#if defined(CONFIG_MIPS_IKANOS) 
#define FEATURE_IKANOS_INIT   FEATURE_IKANOS
#else
#define FEATURE_IKANOS_INIT   0
#endif

#if defined(BIG_ENDIAN) 
#define FEATURE_BIGENDIAN_INIT  FEATURE_BIGENDIAN
#else
#define FEATURE_BIGENDIAN_INIT  0
#endif

#define URLADER_FEATURE_LOW    (FEATURE_INIT + \
                                FEATURE_CPMAC_B_INIT + \
                                FEATURE_PDEFAULT + \
                                FEATURE_XILINX_INIT + \
                                FEATURE_ARM926_INIT + \
                                FEATURE_ARM1176_INIT + \
                                FEATURE_PROFI_VOIP_INIT + \
                                FEATURE_IKANOS_INIT + \
                                FEATURE_BIGENDIAN_INIT + \
                                0) 

#define URLADER_FEATURE_HIGH    0
#endif /*--- #if defined(EEPROM) ---*/

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_OHIO) || defined(AR7DB)
/*--- wird für urlader_configuration des AR7 benutzt ---*/
#define DRAM_BASE_ADDRESS       0x94000000
#define FLASH_BASE_ADDRESS      0x90000000
#define BAUD_RATE               38400
#elif defined(CONFIG_MIPS_AR9) 
/*--- wird für urlader_configuration des AR9 benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#if defined(CFG_BOOT_FROM_NOR)
#define FLASH_BASE_ADDRESS      0x90000000
#else
#define FLASH_BASE_ADDRESS      0
#endif
#define BAUD_RATE               115200
#elif defined(CONFIG_MIPS_VR9) 
/*--- wird für urlader_configuration des VR9 benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#if defined(CFG_BOOT_FROM_SPI)
#define FLASH_BASE_ADDRESS      0
#else
#define FLASH_BASE_ADDRESS      0x90000000
#endif
#define BAUD_RATE               115200
/*--- #define VR9_SPI_LOAD_HEADER_OFFSET   0x244 ---*/  /*--- definiert in hw.h ---*/
#elif defined(CONFIG_MIPS_AR7240) 
/*--- wird für urlader_configuration des VIRIAN benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#define FLASH_BASE_ADDRESS      0x9F000000
#define BAUD_RATE               115200
#elif defined(CONFIG_MIPS_AR9344) 
/*--- wird für urlader_configuration des VIRIAN benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#define FLASH_BASE_ADDRESS      0x9F000000
#define BAUD_RATE               115200
#elif defined(CONFIG_MIPS_IKANOS) 
/*--- wird für urlader_configuration des Ikanos mit 16 MByte Flash benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#define FLASH_BASE_ADDRESS      0xBF000000
#define BAUD_RATE               115200
#elif defined(ARM946e)
/*--- wird für urlader_configuration des ARM benutzt ---*/
#define DRAM_BASE_ADDRESS       0x10000000
#define FLASH_BASE_ADDRESS      0x20000000
#define BAUD_RATE               115200
#elif defined(ARM926)
/*--- wird für urlader_configuration des Davinci benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#define FLASH_BASE_ADDRESS      0x02000000
#define BAUD_RATE               38400
#elif defined(ARM1176)
/*--- wird für urlader_configuration des Puma benutzt ---*/
#define DRAM_BASE_ADDRESS       0x80000000
#define FLASH_BASE_ADDRESS      0x48000000
#define FLASH_BASE2_ADDRESS     0x4C000000      /*--- 2. SPI-Flash ---*/
#define BAUD_RATE               115200
#endif
#define URLADER_CONFIG_BASE     0x580
#define URLADER_CONFIG_II_BASE  0x980

#define URLADER_CONFIG_II_VERSION   2

#if !defined(URLADER_CONFIG_II_SIZE)
#define URLADER_CONFIG_II_SIZE  0
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _config_environment_ {
    char  *value;
    char  *name;
};

enum header_token {
    token_end = 0xff
};

struct config_mtd {
    unsigned int start, size;
};

struct var_data_header {
    unsigned char  token;
    unsigned char  len;
};

struct _urlader_config_ {
    unsigned int version;
    struct _config_emif {
        union EMIF_AsyncWaitCR     AsyncWait;
        union EMIF_SDRAM_BANKCR    SDRAM_Bank;
        union EMIF_SDRAM_RefreshCR SDRAM_Refresh;
        union EMIF_SDRAM_TimingCR  SDRAM_Timing;
        union EMIF_AsyncBankCR     AsynConfig[4];
    } emif;
    unsigned int memsize;
    unsigned int flashsize;
    unsigned int systemfrequency;
    unsigned int cpufrequency;
    struct config_mtd mtd[6];
    unsigned int feature_low;
    unsigned int feature_high;
    unsigned int var_data;          /*--- um den Code auf einem 64-Bit System richtig übersetzten zu können ---*/
#ifdef URLADER
    struct  _config_environment_  environment[];
#endif
};

/*--- hier wird die Configuration des Urladers gespeichert um sie beim Update zurückschreiben zu können ---*/
struct _save_urlader_config_ {
    unsigned int start_addr;
    unsigned int end_addr;
    unsigned int flash_addr;
    unsigned int size;
    unsigned char data[URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4];        /*--- urlader_config ---*/
};  /*--- + 4 -> zwischen URLADER_CONFIG_SIZE & URLADER_CONFIG_II_SIZE wird die Adresse der Configtab geschrieben ---*/

/*--- wird zur Gültigkeitsprüfung von Speicheradressen benutzt ---*/
struct _memory_map_ {
    unsigned int start;
    unsigned int end;
    unsigned int dump;
};

enum wlan_dect_type {
    WLAN,
    DECT,
    WLAN2,
    ZERTIFIKATE,
    DOCSIS,
    EMPTY = 0xFF
};

#if !defined(WIN32) 
struct __attribute__ ((packed)) wlan_dect_config {
    unsigned char           Version;        /*--- z.Z. 1 ---*/
    enum  wlan_dect_type    Type :8;        /*--- 0 - WLAN; 1 - DECT ---*/
    unsigned short          Len;            /*--- 384 - WLAN, 128 - DECT ---*/
};
#endif

extern struct config_mtd urlader_mtds[6];
extern struct _urlader_config_  default_urlader_config;  /*--- falls die Urladerconfiguration nicht gültig ist ---*/

#endif /*--- #else ---*/ /*--- #ifdef _ASSEMBLER_ ---*/

#endif /*--- #ifndef _URLADER_CONFIG_ ---*/
