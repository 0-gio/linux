/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#include "_stdio.h"
#include "version.h"
#include "urlader_config.h"
#include "env.h"
#include "hw.h"
#include "sio.h"
#include "target.h"
#include "main.h"
#include "flash16.h"
#include "shell.h"
#include "queue.h"
#include "ip.h"
#include "arp.h"
#include "icmp.h"
#include "tcp.h"
#include "ftp.h"
#include "errors.h"
#include "memory.h"
#include "support.h"
#include "timer.h"
#include "led.h"
#include "crc32-8.h"

#if defined(CONFIG_MIPS_AR7)
#include "vlynq.h"
#endif

#ifndef NDEBUG
#define DEBUG
#define DBG_MAIN(args...)    /*--- DebugPrintf(args) ---*/
#else
#define DBG_MAIN(args...)    /*--- DebugPrintf(args) ---*/
#endif

#if defined(ARM946e)
unsigned int Usb_Init(void);
unsigned int Usb_Poll(void);
#endif

const struct _config_environment_ default_env[] = {     
    { "yes"                , "autoload"         },
    { "38400,n,8,1,hw"     , "modetty0"         },
    { "38400,n,8,1,hw"     , "modetty1"         },
    { "tty0"               , "bootserport"      },
    { "Eva_AVM"            , "prompt"           },
    { NULL                 , NULL               }
}; 

const struct _config_environment_ default_env_cpu2[] = {
    { "192.168.179.2"      , "my_ipaddress"     },     /*--- im EEPROM sind wir im Moment immer die *.179.2 ---*/
    { "/dev/nfs"           , "nfsroot"          },
    { "ip=192.168.179.2:192.168.179.1:192.168.179.1:255.255.255.0:fritz_nfs:cpmac0:off", "kernel_args" },
    { "nfsroot=192.168.179.1:/,nfsvers=3,wsize=8192,rsize=8192", "kernel_args1" },
    { "no"                 , "autoload"         },
    { "00:04:0E:FF:FF:08"  , "maca"             },      /*--- CPU2 und CPU1 sollten niemals die gleiche maca haben ---*/
    { NULL                 , NULL               }
};

const struct _config_environment_ default_env_mac[] = {     
    /*--- { "00:04:0E:FF:FF:00"  , "reserved"         }, ---*/
    { "00:04:0E:FF:FF:01"  , "maca"             },
    { "00:04:0E:FF:FF:02"  , "macb"             },
    { "00:04:0E:FF:FF:03"  , "macwlan"          },
    { "00:04:0E:FF:FF:04"  , "macdsl"           },
    { "00:04:0E:FF:FF:05"  , "usb_board_mac"    },
    { "00:04:0E:FF:FF:06"  , "usb_rndis_mac"    },
    /*--- { "00:04:0E:FF:FF:07"  , "bluetooth"        }, ---*/
    { NULL                 , NULL               }
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*--- Urlader-Configuration ist an FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE (0x580) gespeichert ---*/
struct _urlader_config_ *urlader_config; 

extern struct _Flash_Functions_  *Flash;
extern char  kernel_args_tmp[KERNEL_ARGS_LEN];

char Prompt[64];
unsigned int feature_low;
unsigned int feature_high;

struct config_mtd   urlader_mtds[6];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned int end;                        /*--- wird vom Linker gesetzt ---*/
extern unsigned int ErrorCode;

extern Queue free_Queue;
extern Queue tcp_Queue;
extern Queue arp_Queue;
extern Queue icmp_Queue;
extern Queue eth_Tx_Queue;
extern Queue ftp_Data_Queue;
extern Queue ftp_Cmd_Queue;
extern Queue flash_Queue;
extern Queue timer_Queue;

void init_crc32(void);

/*---------------------------------------------------------------------------------*\
 * initialisieren der Environmentvariablen
 * ist fixed != 0 wird die Variable immer gesetzt
 * TFFS_Write vergleicht die Werte und schreibt nur wenn sie nicht übereinstimmen
 *
 * Die urlader_config wird ins RAM kopiert - die Pointer der Environmentvariablen 
 * zeigen allerdings weiterhin in den Flash, was beim VR9 nicht funktioniert
 * wir rechnen also den Offset auf die Variablen in der urlader_config aus.
 * Wenn wir statt der urlader_config die default_urlader_config o.A. nutzen kann der 
 * Pointer direkt verwendet werden.
\*---------------------------------------------------------------------------------*/
#define OVERWRITE   1
#define ONCE        0
void set_default_env(const struct _config_environment_ *fix_default_env, int fixed) { 
    unsigned int i;
    char        *env, *name, *value;

    for (i = 0; fix_default_env[i].name; i++) {
        if (fixed && (fix_default_env != default_urlader_config.environment)) {
            name = (char *)((unsigned int)urlader_config + ((unsigned int)fix_default_env[i].name - FLASH_BASE_ADDRESS - URLADER_CONFIG_BASE));
            value = (char *)((unsigned int)urlader_config + ((unsigned int)fix_default_env[i].value - FLASH_BASE_ADDRESS - URLADER_CONFIG_BASE));
        } else {
            name = fix_default_env[i].name;
            value = fix_default_env[i].value;
        }

        env = sys_getenv(name);
        if ((env == 0) || (*env == 0) || fixed) {
            DBG_MAIN("add: '%s' '%s'\n", name, value);
            /*------------------------------------------------------------------------------------------*\
             * die urlader_config wird in den RAM kopiert, aber die Pointer des Environment zeigen
             * weiterhin auf den Flash - beim SPI-Flash werden sie vorher an eine sichere Stelle kopiert
            \*------------------------------------------------------------------------------------------*/
            sys_setenv(name, value);
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int check_mtd(char *mtd_name, unsigned int start, unsigned int size, char *buffer) {

    char *env;

    sprintf(buffer, "0x%x,0x%x", start, start + size);   
    env = sys_getenv(mtd_name);
    if (!env || strcmp(env, buffer)) {
        return 1;
    }
    return 0;
}

/*---------------------------------------------------------------------------------*\
 * set mtd[0..MTD_COUNT]
\*---------------------------------------------------------------------------------*/
void set_mtd_env(void) { 

    char buffer[2][64];
    unsigned int i;
    char mtd_name[8];

    strcpy(mtd_name, "mtd1");
    for(i = 0 ; i < MTD_COUNT ; i++) {
        mtd_name[3] = i + '0';
        DBG_MAIN("{mtd%d start 0x%x len 0x%x}\n", i, urlader_config->mtd[i].start, urlader_config->mtd[i].size);
        if (!urlader_config->mtd[i].size)
            continue;

        DBG_MAIN("[set_mtd_env] index %d %s\n", i, mtd_name);
        if (check_mtd(mtd_name, urlader_config->mtd[i].start, urlader_config->mtd[i].size, buffer[0])) {
            /*--- der mtd-Eintrag scheint unterschiedlich zu sein ---*/
            /*--- eine Ausnahme bei mtd1 - hier kann das mtd in 2 Teile geteilt sein (mtd1 & mtd5) ---*/
            /*--- wir versuchen es einfach mit der 2. Hälfte noch einmal ---*/
            DBG_MAIN(" check_mtd failed 0x%x,0x%x %s\n", urlader_config->mtd[i].start, urlader_config->mtd[i].size, buffer);
            if (i == 1) {
                if (!check_mtd(mtd_name, urlader_config->mtd[5].start, urlader_config->mtd[5].size, buffer[1])) {
                    unsigned int tmp = urlader_config->mtd[1].start;
                    urlader_config->mtd[1].start = urlader_config->mtd[5].start;
                    urlader_config->mtd[5].start = tmp;
                    continue;
                }
            } 
            DBG_MAIN("change '%s' to %s\n", mtd_name, buffer[0]);
            sys_setenv(mtd_name, buffer[0]);
        }
    }
}

/*------------------------------------------------------------------------------------------*\
 * wenn die FW nicht gültig ist, wird mtd1 umgesetzt auf mtd5
\*------------------------------------------------------------------------------------------*/
unsigned int change_firmware(void) {

    unsigned int tmp;

    if (feature_low & FEATURE_DOUBLE_FW) {
        DBG_MAIN("[check_firmware] <FW nicht OK> 0x%x\n", urlader_config->mtd[1].start);
        tmp = urlader_config->mtd[1].start;
        urlader_mtds[1].start = urlader_config->mtd[1].start = urlader_config->mtd[5].start;
        urlader_mtds[5].start = urlader_config->mtd[5].start = tmp;
        sys_unsetenv("mtd1");
        set_mtd_env();
        return 0;
    } 
    return -1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_variable_env(struct _urlader_config_ *config) {

    int name_len, value_len;
    char *pdata, *env;
    char buffer_name[256];
    char buffer_value[256];

    if (config->var_data && (config->var_data != (unsigned int)(-1))) {
        DBG_MAIN("set variable environment\n");
        pdata = (char *)config->var_data;
            while (pdata && (*pdata != (char)(-1))) {
                name_len = strlen(pdata);
                value_len = strlen(&pdata[name_len + 1]);
                if (name_len) {
                    env = sys_getenv(pdata);
                    if (env == 0) {
                        DBG_MAIN("<found %s-%s>\n", pdata, &pdata[name_len + 1]);
                        strncpy(buffer_name, pdata, 256);
                        strncpy(buffer_value,  &pdata[name_len + 1], 256);
                        sys_setenv(buffer_name, buffer_value);
                    }
                }
                pdata += name_len + value_len + 2;
            }
    } 
#ifdef DEBUG
    else {
        DebugPrintf("no variable environment\n");
    }
#endif
}

#if !defined(EEPROM)
/*------------------------------------------------------------------------------------------*\
 * am Ende des Config_bereiches muss die Adresse von default_urlader_config im Flash stehen 
 * um den Offset zur Config aus Linux heraus berechnen zu können, wir kopieren einen Pointer
 * auf die Tabelle in der alle nötigen Daten sind
\*------------------------------------------------------------------------------------------*/
extern unsigned int addr_tab_urlader_config;
extern unsigned int Delete_Default_Config;
static inline void copy_tab_default_urlader_config(void)  {

    unsigned int value;
    unsigned int address_config_tab  = (FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE + URLADER_CONFIG_SIZE);

    Flash->Read(address_config_tab, (unsigned char *)&value, sizeof(unsigned int));
    if (value == (unsigned int)(-1)) {
#if defined(CFG_BOOT_FROM_SPI) && defined(CONFIG_MIPS_VR9)
        value = ((unsigned int)&addr_tab_urlader_config & 0xffff) + VR9_SPI_LOAD_HEADER_OFFSET;
#else
        value = (unsigned int)&addr_tab_urlader_config;         /*--- label aus boot_ar7.S ---*/
#endif
        DBG_MAIN("<copy tab_urlader_config 0x%x>\n", value);
        Delete_Default_Config = 1;      /*--- addr_tab_urlader_config wird sonst nicht geschrieben ---*/
        Flash->Write(address_config_tab, (unsigned char *)&value, sizeof(unsigned int));
        Delete_Default_Config = 0;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline struct _urlader_config_ *init_urlader_config(void) {

    /*--- setzen und sichern der Defaultconfiguration ---*/
    struct _urlader_config_ *config = save_urlader_configuration();
    
    /*------------------------------------------------------------------------------------------*\
     * setzen der Konfiguration muss vor EnvInit erledigt sein
     * es kann sich um eine Configuration des ARM handeln, dann verweist verweist 
     * urlader_config->environment an eine falsche Adresse, um sicher zu sein wird diese 
     * Adresse überprüft
    \*------------------------------------------------------------------------------------------*/
    if (config->version == URLADER_CONFIG_VERSION) {
        struct _config_environment_ *fix_default_env = config->environment;
        if (fix_default_env[0].name) {
            if (((unsigned int)fix_default_env[0].name < (FLASH_BASE_ADDRESS+URLADER_CONFIG_BASE)) ||  
                ((unsigned int)fix_default_env[0].name > (FLASH_BASE_ADDRESS+URLADER_CONFIG_BASE+URLADER_CONFIG_SIZE))) {
                    config = &default_urlader_config;
                    ErrorCode = DEFAULT_CONFIG;             /*--- die INFO- LED zeigt Fehler ---*/
            } 
        }
    } else {
        config = &default_urlader_config;
        ErrorCode = DEFAULT_CONFIG;             /*--- die INFO- LED zeigt Fehler ---*/
        DebugPrintf("<no Config>\n");
    }

    /*------------------------------------------------------------------------------------------*\
     * urlader mit Mirrorbit-Flash hatten einen Fehler beim Schreiben der Urladerconfiguration 
     * während des Urladerupdates. Folge: beim Update eines Urladers ohne Urladerconfiguration 
     * wird der Pointer auf die Defaultconfig des Urladers mit 0xff überschrieben und WLAN-CAL
     * kann keine Urladerconfiguration schreiben, deshalb muß bei allen Urladern der Pointer
     * überprüft werden
     * Wenn Featurebit FEATURE_PDEFAULT gesetzt ist wird der Pointer auf die Urladerconfiguration 
     * neu geschrieben
     * ACHTUNG: hier darf auf urlader_config->feature_low zugegriffen werden,
     * bei alten Urladern gibt es das FEATURE_PDEFAULT nicht, damit wird auch nichts kopiert und
     * alles ist in Ordnung
    \*------------------------------------------------------------------------------------------*/
    if (config->feature_low & FEATURE_PDEFAULT) 
        copy_tab_default_urlader_config();

    return config;
}

#if defined(CONFIG_MIPS_AR7)
/*------------------------------------------------------------------------------------------*\
 * wenn wir über VLYNQ gebootet haben müssen wir die Konfiguration anpassen, es gibt keinen
 * Flash und das TFFS liegt im RAM
\*------------------------------------------------------------------------------------------*/
static inline void patch_default_config(void) {

    int i;
    unsigned int mtd_size = urlader_config->mtd[3].size;

    urlader_config->memsize -= 2 * mtd_size;
    urlader_config->flashsize = 0;
    for(i = 0 ; i < MTD_COUNT ; i++) {
        urlader_config->mtd[i].start = 0;
        urlader_config->mtd[i].size = 0;
    }
    urlader_config->mtd[3].size  = urlader_config->mtd[4].size  = mtd_size;
    urlader_mtds[3].size  = urlader_mtds[4].size = mtd_size;
    urlader_mtds[3].start = urlader_config->mtd[3].start = DRAM_BASE_ADDRESS + urlader_config->memsize;
    urlader_mtds[4].start = urlader_config->mtd[4].start = DRAM_BASE_ADDRESS + urlader_config->memsize - mtd_size;

}
#endif /*--- #if defined(CONFIG_MIPS_AR7) ---*/
#endif /*--- #if !defined(EEPROM) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_environment(void) {

    set_mtd_env();
    set_default_env(urlader_config->environment, OVERWRITE);
    set_default_env(default_env, ONCE);
    set_variable_env(urlader_config);
    set_default_env(default_env_mac, ONCE);
#if !defined(EEPROM)                                /*--- aus Kompatiblilitätsgründen!!! ---*/
    set_variable_env(&default_urlader_config);      /*--- seit 163 ist die IP-Adresse mit in der var. Config ---*/
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned int i2c_block_write(unsigned short eeprom_mem_address, unsigned char *WriteBuffer, unsigned int WriteLength); 
extern unsigned int i2c_block_read(unsigned short eeprom_mem_address, unsigned char *ReadBuffer, unsigned int ReadLength);
void setup_vectors(void);

void urlader_main(unsigned int reboot_flag) {

    char    sbuf[64];
    char    *Line;
    char    chr, first_char = 1;
#if defined(CONFIG_MIPS_AR7)
    int     vlynq_boot = is_Vlynq_Eeprom_Boot();
#endif
#if !defined(EEPROM)
    char    *p; 
#endif
    int i;
    
#if defined(EEPROM)
    setup_vectors();        /*--- die Initialisierung der Exceptionvectoren kann erst hier erfolgen ---*/
                            /*--- dabei werden Teile des internen RAM überschrieben ---*/
    /*--- SysMemTest(); ---*/
    init_phy();
    urlader_config = &default_urlader_config;   /*--- im EEPROM gibt es nur die default_config ---*/
    memset((char *)urlader_config->mtd[3].start, 0, urlader_config->mtd[3].size);
    memset((char *)urlader_config->mtd[4].start, 0, urlader_config->mtd[4].size);
#else
#if defined(CONFIG_MIPS_AR7)
    if (vlynq_boot) {       /*--- das tffs liegt im RAM, die Konfig muss angepasst werden! ---*/
        urlader_config = &default_urlader_config;   /*--- im EEPROM gibt es nur die default_config ---*/
        patch_default_config();
        memset((char *)urlader_config->mtd[3].start, 0, urlader_config->mtd[3].size);
        memset((char *)urlader_config->mtd[4].start, 0, urlader_config->mtd[4].size);
    } else
#endif
        urlader_config = init_urlader_config();
#endif

    feature_low = urlader_config->feature_low;      /*--- aus Kompatiblilitätsgründen!!! ---*/
    feature_high = urlader_config->feature_high;    /*--- aus Kompatiblilitätsgründen!!! ---*/

    /*--- wir arbeiten nur noch mit urlader_mtds[i] ---*/
    for (i=0;i<MTD_COUNT;i++) {
        urlader_mtds[i].start = urlader_config->mtd[i].start;
        urlader_mtds[i].size = urlader_config->mtd[i].size;
    }

    /*------------------------------------------------------------------------------------------*\
     * ein paar Worte zum Environment 
     * - Werte im urlader_config->environment werden im tffs ersetzt, falls nicht vorhanden oder
     * einem abweichenden Wert
     * - Werte im urlader_config->var_data werden nur ersetzt, falls die Werte nicht vorhanden sind
     * var_data sind Strings [name value]...
     * seit Urladerversion 1.163 sind alle erzeugten Urlader gleich, sie unterscheiden sich nur
     * noch in der Default_configuration!!! seit dieser Version steht die IP-Adresse in der
     * Default-Config und muss mit gesetzt werden (vor Version 1.163 war sie einkompiliert)
     * d.h. seit 1.163 werden alle variablen Werte der Default-Config noch einmal überprüft und ggf.
     * auch neu gesetzt
     * Feature-Bits: bei neuen Urladern gibt es Featurebits, die in alten Konfigurationen nicht 
     * vorhanden sind. Neue Bits werden deshalb in feature_low und feature_high ergänzt.
     * Es darf deshalb nur auf feature_low + feature_high zugegriffen werden, nicht auf
     * urlader_config->feature_low + urlader_config->feature_high
    \*------------------------------------------------------------------------------------------*/

    EnvInit();
    set_environment();
#if !defined(EEPROM)                                /*--- aus Kompatiblilitätsgründen!!! ---*/
    feature_low |= default_urlader_config.feature_low & 0xFFF0;    /*--- aus Kompatiblilitätsgründen!!! ---*/
#endif

#if defined(CONFIG_MIPS_AR7)
    if (vlynq_boot) {       /*--- wir brauchen zusätzliche Environmentvariablen und Default-MAC-Adressen ---*/
        set_default_env(default_env_cpu2, OVERWRITE);  /*--- maca wird hierbei überschrieben - kein Problem TFFS liegt nur im RAM ---*/
    }

    if (vlynq_boot == 7)
        feature_low |= FEATURE_VLYNQ_BOOT;
#endif
    feature_low |= getwritebuffer_use();

#if defined(CONFIG_MIPS_IKANOS) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)
    feature_low |= FEATURE_IKANOS;
#endif
    if (feature_low & FEATURE_XILINX_RESET)
        xilinx_reset();

    init_phy();
    init_queue();           /*--- muss auf jeden Fall vor Cpmac_Init() aufgerufen werden!!! ---*/
    init_timer();
    init_led();                 
    init_crc32();
 
#if defined(ARM1176)
    set_mtd_fs_start();
#endif

    /*---------------------------------------------------------------------------------*\
     * hier ein paar Ausgaben für den Anwender
    \*---------------------------------------------------------------------------------*/
    sprintf(sbuf,"%d.%s", AVM_Urlader_MajorRev, AVM_Urlader_MinorRev);
    sys_setenv("bootloaderVersion",sbuf);

    DebugPrintf("\n\r(AVM) EVA Revision: %s Version: %d\n\r", sbuf, URLADER_VERSION + 1000);
    DebugPrintf("(C) Copyright 2005 AVM Date: %s Time: %s ", __DATE__, __TIME__);
#if defined(EEPROM)
    DebugPrintf(" EEPROM ");
#endif

#if defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)
    reboot_flag = reboot_cause(reboot_flag);
#endif

    DebugPrintf("(%d) %d 0x%x-0x%x\n", reboot_flag & 0x0F,  urlader_config->version, 
                                   feature_high, feature_low );

#ifdef TEST_URLADER
    DebugPrintf("<TestUrlader - Unverkaeufliches Muster - nicht zu kommerziellen Zwecken>\n");
#endif
    
#if !defined(EEPROM)
    print_flash_info();
#if (defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)) && defined(USE_NAND)
    nand_print_flash_info();    /*--- falls NAND und SPI genutzt werden, NAND-Parameter ausgegeben ---*/
#endif
#endif
    print_config_info();

    /*---------------------------------------------------------------------------------*\
    \*---------------------------------------------------------------------------------*/
    DBG_MAIN("\nMemSize 0x%08x", urlader_config->memsize);
    DBG_MAIN("\nFlashSize 0x%08x\n", urlader_config->flashsize);

    sprintf(sbuf,"0x%08x",(unsigned int)&end);              /*--- "end" wird vom Linker gesetzt ---*/                     
    sys_setenv("firstfreeaddress", sbuf);

    sprintf(sbuf,"%d", GetCPU_Clock());
    sys_setenv("cpufrequency", sbuf);

    sprintf(sbuf,"%d", GetSystem_Clock());
    sys_setenv("sysfrequency", sbuf);
    sys_setenv("req_fullrate_freq", sbuf);

    sprintf(sbuf,"0x%08x", urlader_config->memsize);        /*--- ---*/
    sys_setenv("memsize", sbuf);

#if !defined(CONFIG_MIPS_VR9) && !defined(CONFIG_MIPS_AR9) && !defined(CONFIG_MIPS_AR7242) && !defined(CONFIG_MIPS_AR9344)
    /*--- flashsize wird in Zukunft in late_init() gesetzt ---*/
    sprintf(sbuf,"0x%08x", urlader_config->flashsize);      /*--- ---*/
    sys_setenv("flashsize", sbuf);
#else
    late_init();
#endif
    
    sprintf(sbuf,"%d", URLADER_VERSION + 1000);
    sys_setenv("urlader-version", sbuf);

    /*---------------------------------------------------------------------------------*\
    \*---------------------------------------------------------------------------------*/
#if !defined(EEPROM)
    p = sys_getenv("jffs2_size");
    if (p) {
        unsigned int jffs2_size;
        DBG_MAIN("jffs2_size=%s\n",p);
        if (myatox(p, &jffs2_size)) {
            create_jffs2(jffs2_size);
        }
    }
#endif
    
#if !defined(EEPROM)
    /*--- wenn die Flashsize nicht mit der Configuration übereinstimmt gibt es ein Problem ---*/
#if 0
    if (getflashsize() != urlader_config->flashsize) {
        DebugPrintf("<ERROR ungueltige Flashsize>");
        ErrorCode = DEFAULT_CONFIG;             /*--- die INFO- LED zeigt Fehler ---*/
    }
#endif

    if (flash_size_error())
        ErrorCode = DEFAULT_CONFIG;

#endif /*--- #if !defined(EEPROM) ---*/

    /*---------------------------------------------------------------------------------*\
        hier gehts auch schon los
    \*---------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8)
    /*--- auf der Profi-VoIP hält CPU_1 CPU_2 im Schach, der Switch wird sonst nicht initialisiert ---*/
    if (urlader_config->feature_low & FEATURE_PROFI_VOIP) {
        if (!sys_getenv("nfsroot")) {
            reset_CPU2(1);          /*--- CPU2 im Reset halten ---*/
        } else {
            memcpy(kernel_args_tmp, "CPU_NR=2", sizeof("CPU_NR=2")+1);  /*--- inclusive '\0' ---*/
        }
    }
#endif

    /*--- der Prompt muss kopiert werden, pPrompt zeigt auf einen Flashbereich ---*/
    /*--- der sich durch schreiben von Environmentvariablen ändern kann ---*/
    {
#ifdef TEST_URLADER
        char *pPrompt = "<TEST_URLADER>";
#else
        char *pPrompt = sys_getenv("prompt");
#endif
        if (pPrompt) {
            int len = strlen(pPrompt);
            memcpy(Prompt, pPrompt, len);
        } else 
            Prompt[0] = '*';    /*--- preset ---*/
    }

    /*--- blinkende LED erzeugen ---*/
    Enqueue_Timer(&timer_Queue, TIMER_LED_TOGGLE, timer_getvalue() + 1000);
    if (init_ip())
        ErrorCode = IP_NO_ADDRESS;
    FTPServerInit();

#ifdef ARM946e
    Usb_Init();                 /*--- nimmt den Pullup vom USB hoch ---*/
#endif

    DebugPrintf("\n%s >", Prompt);

    /*---------------------------------------------------------------------------------*\
    \*---------------------------------------------------------------------------------*/
#if !defined(EEPROM)
    p = sys_getenv("autoload");
    if(p) {
        DBG_MAIN("autoload=%s\n", p);
        if(*p == 'j' || *p == 'y') {
            /*--- einen Timer setzen, der zum Start des Kernels führt -> 7s ---*/
#ifndef TEST_URLADER
#ifdef NDEBUG   /*--- beim Debuggen ist dieser Timer lästig ---*/
#if defined(ARM1176)    /*--- beim PUMA die Zeit etwas verlängern - ar7_manager findet die Box manchmal nicht ---*/
            Enqueue_Timer(&free_Queue, TIMER_START, timer_getvalue() + 14000);
#else
            Enqueue_Timer(&free_Queue, TIMER_START, timer_getvalue() + 7000);
#endif
#endif
#endif /*--- #ifndef TEST_URLADER ---*/
        }
    }
#endif /*--- #if !defined(EEPROM) ---*/

    /*--- ACHTUNG: die Reihenfolge der Pollaufrufe ist kritisch! ---*/
    while(TRUE) {
        timer_Poll();
        if (ftp_Data_Poll() > 5) {
            continue;
        }
        if (ftp_Cmd_Queue.size)
            ftp_Cmd_Poll();
        /*--- cpmac_Poll muss vor tcp_Poll aufgerufen werden, da die CPMAC_Tx_Queue rechtzeitig ---*/
        /*--- gelöscht werden muss. Ansonsten können ACKs für Buffer empfangen werden, die noch ---*/
        /*--- in der CPMAC_Tx_Queue sind und das ist schwer zu handeln ---*/
#if !defined(ARM946)
        cpmac_Poll();           
#else
        Usb_Poll();         
#endif
        tcp_Poll();                     /*--- tcp_Queue ist leer, nachdem tcp_Poll() Aufruf ---*/
        ip_Poll();                      /*--- ip_Queue ist leer, nach dem Aufruf ---*/
        if (arp_Queue.size)
            arp_Poll();
#ifdef PING_SUPPORT
        if (icmp_Queue.size)
            icmp_Poll();
#endif
        if (flash_Queue.size)
            flash_Poll();

        if (sio_checkc()) {
            chr = sio_getc();
            if (first_char) {
                /*--- das erste eingegebene Zeichen löscht den Timer zum starten des Kernels ---*/
                timer_clear(TIMER_START);
                first_char = 0;
            }
            if (ReadLine(chr, &Line)) {
#ifdef DEBUG
                for(i=0; i<strlen(Line);i++)
                    DBG_MAIN("0x%x ", Line[i]);
                DBG_MAIN("\n[Line]: %s\n", Line);
#endif
                DebugPrintf("\n%s >", Prompt);
            }
        }
    }
}

/*------------------------------------------------------------------------------------------*\
 * Achtung: wir arbeiten hier in 2 verschiedenen Speicherbereichen!
 * Wenn EEPROM gesetzt ist wird c_entry im IRAM aufgerufen urlader_main befindet sich im DRAM
 * normalerweise wird hier schon alles aus dem DRAM gestartet
\*------------------------------------------------------------------------------------------*/
#ifdef EEPROM
unsigned int i2c_init(void); 
unsigned int i2c_load(void); 
void (*_urlader_main)(unsigned int) = &urlader_main;
extern void c_entry(unsigned int reboot_flag) __attribute__ ((section(".startup")));
#endif

void c_entry(unsigned int reboot_flag) {

    init_power();
    init_platform();
    init_sio(BAUD_RATE);

#if defined(EEPROM)
    i2c_init();
#if defined(NDEBUG)
    i2c_load();             /*--- den Urlader in den RAM laden ---*/
#endif
    (*_urlader_main)(reboot_flag);
#else /*--- #if defined(EEPROM) ---*/

    if (!is_Vlynq_Eeprom_Boot()) {
        if (init_flash() != FLASH_SUCCESS) {    /*--- muss vor EnvInit() aufgerufen werden ---*/
            reboot();                           /*--- wir haben keinen Flash gefunden, was nu??? ---*/
        }
    }

    urlader_main(reboot_flag);
#endif /*--- #else ---*/ /*--- #if defined(EEPROM) ---*/
}

