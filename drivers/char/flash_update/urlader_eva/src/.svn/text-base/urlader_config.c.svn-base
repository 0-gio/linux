/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#ifdef URLADER
#include "hw.h"
#else /*--- #ifdef URLADER ---*/
#include "config.h"
#endif /*--- #else ---*/ /*--- #ifdef URLADER ---*/

#include "urlader_config.h"

#define NULL (void *)0

/*--- #define USE_VAR_DATA ---*/
#ifdef USE_VAR_DATA
extern const char var_data_env[];
#endif /*--- #if USE_VAR_DATA ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if (MTD_SIZE_0 + MTD_SIZE_1 + MTD_SIZE_2 + MTD_SIZE_3 + MTD_SIZE_4 + MDT_SIZE_5) > FLASH_SIZE
#error Flashaufteilung zu gross
#endif

/*------------------------------------------------------------------------------------------*\
    veränderliche Konfigwerte sind in main.c
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
 * initialisieren des Speichers; diese Werte sind in der Default-Configuration im Flash abgelegt
   ---------------------------------------------------------------------------------------
      EMIF Configuration:   (alles Werte in nano Sekunden)

           RxSetup  RxStobe   RxHold   TxSetup  TxStobe   TxHold  RW_Turn_around width
      CS0    5        90         0        0        45        0      5             16
      CS3    34      113         0       34        79        0      34             8
      CS4    5       145        15        5       145       15      5             ??
      CS5    5       145        15        5       145       15      5             16

   ---------------------------------------------------------------------------------------
   siehe EMIF Module Guide
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _urlader_config_ default_urlader_config = {
    version: URLADER_CONFIG_VERSION,
    emif: {
        AsyncWait: {
#ifdef CONFIG_EMIF_ASYNC_CONFIG
            i: CONFIG_EMIF_ASYNC_CONFIG
#else
            Bits: {  
                max_ext_wait: 128,      /*--- max_ext_wait : 8; ---*/
                wp:           1         /*--- wp : 1; ---*/
            }
#endif
        },
        SDRAM_Bank: {
#ifdef CONFIG_EMIF_SDRAM_BANK
            i:  CONFIG_EMIF_SDRAM_BANK
#elif (SDRAM_SIZE == 0x800000)          /*--- Fritz!Box SL mit 2MB Flash und 8MB SDRAM ---*/
            Bits: {
                page_size: 0,       /*--- page_size : 3; ---*/      /*--- 256 Worte ---*/
                ebank: 0,           /*--- ebank : 1; ---*/
                ibank: 2,           /*--- ibank : 3; ---*/
                pa: 0,              /*--- pa : 1; ---*/
                cl: 1,              /*--- cl : 1; ---*/             /*--- CL3 ---*/
                nm: 1,              /*--- nm : 1; ---*/
                sr: 0               /*--- sr : 1; ---*/
            }
#else
            Bits: {
                page_size: 1,       /*--- page_size : 3; ---*/      /*--- 512 Worte ---*/
                ebank: 0,           /*--- ebank : 1; ---*/
                ibank: 2,           /*--- ibank : 3; ---*/
                pa: 0,              /*--- pa : 1; ---*/
                cl: 1,              /*--- cl : 1; ---*/             /*--- CL3 ---*/
                nm: 1,              /*--- nm : 1; ---*/
                sr: 0               /*--- sr : 1; ---*/
            }
#endif
        },
        SDRAM_Refresh: {
#ifdef CONFIG_EMIF_SDRAM_REFRESH
            i:  CONFIG_EMIF_SDRAM_REFRESH
#else
            Bits : {
                refresh_rate: 1963, /*--- refresh_rate : 13; ---*/  /*--- 4096 / 64ms ---*/
                at: 0,              /*--- at : 1; ---*/
                lt: 0,              /*--- lt : 1; ---*/
            }
#endif
        },
        SDRAM_Timing: {
#ifdef CONFIG_EMIF_SDRAM_TIMING
            i: CONFIG_EMIF_SDRAM_TIMING
#else
#ifdef OLD_SDRAM_TIMING
            Bits : {  
                t_rfc: 9,      /*--- t_rfc : 4; ---*/
                t_rrd: 2,      /*--- t_rrd : 3; ---*/ 
                t_rc:  10,     /*--- t_rc : 4; ---*/
                t_ras: 7,      /*--- t_ras : 4; ---*/
                t_wr:  2,      /*--- t_wr : 3; ---*/
                t_rcd: 2,      /*--- t_rcd : 3; ---*/ 
                t_rp:  2,      /*--- t_rp : 3; ---*/
            }
#else
            Bits : {  
                t_rfc: 8,      /*--- t_rfc : 4; ---*/
                t_rrd: 1,      /*--- t_rrd : 3; ---*/ 
                t_rc:  8,      /*--- t_rc : 4; ---*/
                t_ras: 5,      /*--- t_ras : 4; ---*/
                t_wr:  1,      /*--- t_wr : 3; ---*/
                t_rcd: 2,      /*--- t_rcd : 3; ---*/ 
                t_rp:  2,      /*--- t_rp : 3; ---*/
            }
#endif
#endif
        },
        AsynConfig: {
            {/*--- CS0 ---*/
#ifdef CONFIG_EMIF_ASYNC_BANK1
                i: CONFIG_EMIF_ASYNC_BANK1
#else
                Bits : {  /*--- ASyncBank[0].Bits  EMIF_ASYNC_BANK1 ---*/
                    asize:    1,      /*--- asize : 2; ---*/
                    ta:       0,      /*--- ta : 2; ---*/
                    r_hold:   1,      /*--- r_hold : 3; ---*/
                    r_strobe: 4,     /*--- r_strobe : 6; ---*/
                    r_setup:  7,      /*--- r_setup : 4; ---*/
                    w_hold:   3,      /*--- w_hold : 3; ---*/
                    w_strobe: 4,     /*--- w_strobe : 6; ---*/
                    w_setup:  3,      /*--- w_setup : 4; ---*/
                    ew:       0,      /*--- ew : 1; ---*/
                    ss:       0       /*--- ss : 1; ---*/
                }
#endif
            },
            {/*--- CS3 ---*/
#ifdef CONFIG_EMIF_ASYNC_BANK2
                i: CONFIG_EMIF_ASYNC_BANK2
#else
                Bits : {  /*--- ASyncBank[1].Bits  EMIF_ASYNC_BANK2 ---*/
                    asize:    0,      /*--- asize : 2; ---*/
                    ta:       4,      /*--- ta : 2; ---*/
                    r_hold:   0,      /*--- r_hold : 3; ---*/
                    r_strobe: 14,     /*--- r_strobe : 6; ---*/
                    r_setup:  4,      /*--- r_setup : 4; ---*/
                    w_hold:   0,      /*--- w_hold : 3; ---*/
                    w_strobe: 9,      /*--- w_strobe : 6; ---*/
                    w_setup:  4,      /*--- w_setup : 4; ---*/
                    ew:       0,      /*--- ew : 1; ---*/
                    ss:       0       /*--- ss : 1; ---*/
                }                
#endif
            },
            {/*--- CS4 ---*/    /*--- unused EMIF_ASYNC_BANK3 ---*/
#ifdef CONFIG_EMIF_ASYNC_BANK3
                i: CONFIG_EMIF_ASYNC_BANK3
#else
                Bits : {  /*--- ASyncBank[2].Bits  EMIF_ASYNC_BANK2 ---*/
                    asize:    0,      /*--- asize : 2; ---*/
                    ta:       1,      /*--- ta : 2; ---*/
                    r_hold:   3,      /*--- r_hold : 3; ---*/
                    r_strobe: 26,     /*--- r_strobe : 6; ---*/
                    r_setup:  1,      /*--- r_setup : 4; ---*/
                    w_hold:   3,      /*--- w_hold : 3; ---*/
                    w_strobe: 26,     /*--- w_strobe : 6; ---*/
                    w_setup:  1,      /*--- w_setup : 4; ---*/
                    ew:       0,      /*--- ew : 1; ---*/
                    ss:       0       /*--- ss : 1; ---*/
                }                
#endif
            },
            {/*--- CS5 ---*/    /*--- unused EMIF_ASYNC_BANK4 ---*/
#ifdef CONFIG_EMIF_ASYNC_BANK4
                i: CONFIG_EMIF_ASYNC_BANK4
#else
                Bits : {  /*--- ASyncBank[3].Bits  EMIF_ASYNC_BANK3 ---*/
                    asize:    1,      /*--- asize : 2; ---*/
                    ta:       1,      /*--- ta : 2; ---*/
                    r_hold:   3,      /*--y- r_hold : 3; ---*/
                    r_strobe: 26,     /*--- r_strobe : 6; ---*/
                    r_setup:  1,      /*--- r_setup : 4; ---*/
                    w_hold:   3,      /*--- w_hold : 3; ---*/
                    w_strobe: 26,     /*--- w_strobe : 6; ---*/
                    w_setup:  1,      /*--- w_setup : 4; ---*/
                    ew:       0,      /*--- ye-y- r_hold : 3; ---*/
                    ss:       0       /*--- ss : 1; ---*/
                }                
#endif
            }
        }
    },
#if defined(EEPROM)
    memsize: SDRAM_SIZE - (MTD_SIZE_3 + MTD_SIZE_4),    /*--- 2 * 64k fuer das TFFS abziehen ---*/
#else
    memsize: SDRAM_SIZE,
#endif
#ifdef EEPROM
    flashsize: 0,                                       /*--- die EEPROM- Variante hat keinen Flash ---*/
#else /*--- #ifdef EEPROM ---*/
    flashsize: FLASH_SIZE,
#endif /*--- #else ---*/ /*--- #ifdef EEPROM ---*/
#if defined(ARM1176)
    systemfrequency: 0,  
    cpufrequency: 0,
#else
    systemfrequency: FIRMWARE_SYSTEM_CLOCK,  
    cpufrequency: FIRMWARE_CPU_CLOCK,
#endif
    mtd: {
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9)
#ifdef EEPROM
/*------------------------------------------------------------------------------------------*\
 * AR7 mit EEPROM
\*------------------------------------------------------------------------------------------*/
        { start: 0,           size:  0 },                           /*--- root filesystem nicht vorhanden ---*/
        { start: 0,           size:  0 },                           /*--- kernel nicht vorhanden ---*/
        { start: 0,           size:  MTD_SIZE_2 },                  /*--- urlader (serieller EEPROM) ---*/
        { start: DRAM_BASE_ADDRESS + (SDRAM_SIZE - (MTD_SIZE_3 + MTD_SIZE_4)) , size:  MTD_SIZE_3 },
        { start: DRAM_BASE_ADDRESS + (SDRAM_SIZE - MTD_SIZE_4)                , size:  MTD_SIZE_4 },
        { start: 0,           size:  0 }
#else /*--- #ifdef EEPROM ---*/
/*------------------------------------------------------------------------------------------*\
 * AR7 ohne EEPROM (standart)
\*------------------------------------------------------------------------------------------*/
        { start: MTD_START_0, size:  MTD_SIZE_0 },                  /*--- root filesystem ---*/
        { start: MTD_START_1, size:  MTD_SIZE_1 },                  /*--- kernel ---*/
        { start: MTD_START_2, size:  MTD_SIZE_2 },                  /*--- urlader ---*/
        { start: MTD_START_3, size:  MTD_SIZE_3 },
        { start: MTD_START_4, size:  MTD_SIZE_4 },
#if (MTD_COUNT > 5)
        { start: MTD_START_5, size:  MTD_SIZE_5 }
#else /*--- #if (MTD_COUNT > 5) ---*/
        { start:           0, size:           0 }
#endif /*--- #else ---*/ /*--- #if (MTD_COUNT > 5) ---*/
#endif /*--- #else ---*/ /*--- #ifdef EEPROM ---*/
#elif defined(ARM926) || defined(ARM1176)   /*--- #if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) ---*/
/*------------------------------------------------------------------------------------------*\
 * ARM - DaVinci
\*------------------------------------------------------------------------------------------*/
        { start: MTD_START_0, size: MTD_SIZE_0 },       /*--- root filesystem ---*/
        { start: MTD_START_1, size: MTD_SIZE_1 },       /*--- kernel ---*/ 
        { start: MTD_START_2, size: MTD_SIZE_2 },       /*--- urlader ---*/ 
        { start: MTD_START_3, size: MTD_SIZE_3 },
        { start: MTD_START_4, size: MTD_SIZE_4 },
#if (MTD_COUNT > 5)
        { start: MTD_START_5, size: MTD_SIZE_5 }
#else /*--- #if (MTD_COUNT > 5) ---*/
        { start:           0, size:           0 }
#endif /*--- #else ---*/ /*--- #if (MTD_COUNT > 5) ---*/
#elif defined(ARM946e)  /*--- #elif defined(ARM926) ---*/
/*------------------------------------------------------------------------------------------*\
 * ARM
\*------------------------------------------------------------------------------------------*/
        { start: MTD_START_0 - 0x70000000, size: MTD_SIZE_0 },       /*--- root filesystem ---*/
        { start: MTD_START_1 - 0x70000000, size: MTD_SIZE_1 },       /*--- kernel ---*/ 
        { start: MTD_START_2 - 0x70000000, size: MTD_SIZE_2 },       /*--- urlader ---*/ 
        { start: MTD_START_3 - 0x70000000, size: MTD_SIZE_3 },
        { start: MTD_START_4 - 0x70000000, size: MTD_SIZE_4 },
#if (MTD_COUNT > 5)
        { start: MTD_START_5 - 0x70000000, size: MTD_SIZE_5 }
#else /*--- #if (MTD_COUNT > 5) ---*/
        { start:           0, size:           0 }
#endif /*--- #else ---*/ /*--- #if (MTD_COUNT > 5) ---*/
#if 0   /*--- so sollte es normalerweise aussehen ---*/
        { start: 0x20000000, size: ((0x000 - 0x000) * (1 << 12))},   /*--- root filesystem ---*/
        { start: 0x20010000, size: ((0x1F0 - 0x010) * (1 << 12))},   /*--- kernel ---*/ 
        { start: 0x20000000, size: ((0x010 - 0x000) * (1 << 12))},   /*--- urlader ---*/ 
        { start: 0x201F0000, size: ((0x1F8 - 0x1F0) * (1 << 12))},
        { start: 0x201F8000, size: ((0x200 - 0x1F8) * (1 << 12))},
        { start: 0         , size: 0 }
#endif
#endif /*--- #elif defined(ARM946e) ---*/  /*--- #elif defined(ARM926) ---*/
    },
#ifdef EEPROM
    feature_low:  URLADER_FEATURE_LOW,
    feature_high: URLADER_FEATURE_HIGH,
#endif /*--- #ifdef EEPROM ---*/
#ifdef USE_VAR_DATA
    var_data:     (unsigned int)&var_data_env
#else /*--- #ifdef USE_VAR_DATA ---*/
    var_data:     (unsigned int)(-1)
#endif /*--- #else ---*/ /*--- #ifdef USE_VAR_DATA ---*/
#ifdef URLADER
    ,
environment:{
#if !defined(CONFIG_URLADER_CHANGE_HWR)
        { HW_REVISION        , "HWRevision"    },
#endif
        { BOARD_REF          , "ProductID"     },
        { USB_DEVICE_ID      , "usb_device_id"     },
        { USB_REVISION_ID    , "usb_revision_id"     },
        { USB_DEVICE_NAME    , "usb_device_name"     },
        { "AVM"              , "usb_manufacturer_name"     },
        { ANNEX              , "annex"         },
        { NULL , NULL}
    }
#endif /*--- #ifdef URLADER ---*/
};

#ifdef USE_VAR_DATA
#ifdef URLADER
/*--- um mit der von set_config erzeugten Urladerconfiguration kompatibel zu sein ---*/
/*--- muss var_data_env als char var_data_env[] angelegt sein. Das letzte Zeichen 0xff markiert ---*/
/*--- das Ende des var_data_env- Bereiches, geht leider nicht anders ---*/
/*--- die Funktion zum auslesen des Bereiches ist in main.c - set_var_env(void)... muss das var_data_env ---*/
/*--- lesen können, da schon Urlader unterwegs sind ---*/
const char var_data_env[] = 
#if defined(CONFIG_URLADER_CHANGE_HWR)
            "HWRevision"    "\0"    HW_REVISION             "\0"
#endif
#if defined(CONFIG_URLADER_IP_ADDR)
            "my_ipaddress"  "\0"    CONFIG_URLADER_IP_ADDR  "\0"
#else
            "my_ipaddress"  "\0"    "192.168.178.1"         "\0"
#endif
            "autoload"      "\0"    "yes"                   "\0"
            "modetty0"      "\0"    "38400,n,8,1,hw"        "\0"
            "modetty1"      "\0"    "38400,n,8,1,hw"        "\0"
            "bootserport"   "\0"    "AVM_Ar7"               "\0"
            "SerialNumber"  "\0"    "0000000000000000"      "\0"
            "reserved"      "\0"    "00:04:0E:FF:FF:00"     "\0"
            "maca"          "\0"    "00:04:0E:FF:FF:01"     "\0"
            "macb"          "\0"    "00:04:0E:FF:FF:02"     "\0"
            "macwlan"       "\0"    "00:04:0E:FF:FF:03"     "\0"
            "macdsl"        "\0"    "00:04:0E:FF:FF:04"     "\0"
            "usb_board_mac" "\0"    "00:04:0E:FF:FF:05"     "\0"
            "usb_rndis_mac" "\0"    "00:04:0E:FF:FF:06"     "\0"
            "bluetooth"     "\0"    "00:04:0E:FF:FF:07"     "\0"
            "\xff"                                  /*--- Markierung des Endes ---*/
        ;
#endif
#endif /*--- #if USE_VAR_DATA ---*/
