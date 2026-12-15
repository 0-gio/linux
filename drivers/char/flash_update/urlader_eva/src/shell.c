/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "version.h"
#include "sysdefs.h"
#include "support.h"
#include "hw.h"
#include "sio.h"
#include "target.h"
#if defined(CONFIG_MIPS_AR7)
#include "vlynq.h"
#endif
#include "errors.h"
#include "shell.h"
#include "urlader_config.h"
#include "queue.h"
#include "flash16.h"
#include "srloader.h"
#include "main.h"
#include "memory.h"
#include "led.h"
#include "timer.h"

#if defined(CONFIG_MIPS_IKANOS)
#include "pll.h"
#include "seth.h"
#endif

#ifndef NDEBUG
/*--- #define DEBUG_SHELL ---*/
/*--- #define DEBUG_DO_COMMAND ---*/
#define DBG_SHELL(args...)      /*--- DebugPrintf(args) ---*/
#else /*--- #ifndef NDEBUG ---*/
#define DBG_SHELL(args...)
#endif /*--- #else ---*/ /*--- #ifndef NDEBUG ---*/

#if !defined(KUNDEN_VERSION)
#define USE_HIDDEN_COMMANDS
#endif
int cpu2(int argc, char *argv[]);
int test(int argc, char *argv[]);
int mem_test1(int argc, char *argv[]);
int queues(int argc, char *argv[]);
/*--- int test_crc(int argc, char *argv[]); ---*/
/*--- int show_phy_status(int argc, char *argv[]); ---*/
/*--- int show_network_statistic(int argc, char *argv[]); ---*/
/*--- int show_ap_status(int argc, char *argv[]); ---*/
int shell_mdio_read(int argc, char *argv[]);
int shell_mdio_write(int argc, char *argv[]);
#if defined(CONFIG_MIPS_AR9) || defined(SHELL_TEST_COUNT)
int shell_test_count(int argc, char *argv[]);
int show_tuneresults(int argc, char *argv[]);
#endif
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316) || defined(ATH_USE_32BIT_MDIO)
int shell_mdio_read32(int argc, char *argv[]);
int shell_mdio_write32(int argc, char *argv[]);
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/

#if defined(CONFIG_MIPS_IKANOS)
int shell_gpio(int argc, char *argv[]);
int show_clocks(int argc, char *argv[]);
int ShowMacAddr(int argc, char *argv[]);
#endif

#if defined(USE_NAND)
int sn(int argc, char *argv[]);
#if defined(NAND_TEST_CMD)
int dn(int argc, char *argv[]);
int cn(int argc, char *argv[]);
int en(int argc, char *argv[]);
int wn(int argc, char *argv[]);
#endif /*--- #if defined(NAND_TEST_CMD) ---*/
#endif

typedef struct _CommandInfo {
    char   *command_str;
    int    (*commandFunction)(int argc, char *argv[]);
    char   *description;
} CommandInfo;

static CommandInfo ShellCommands[] = {
#if defined(KUNDEN_VERSION)
	{"go",		    gocommand,	        "start"},
    {"help",        printhelp,          "help"},
	{"printenv",    printenvcmd,        "print Env. Variables"},
    {"restart",     rebootcmd,          "reboot Device"},
#else /*--- #if defined(KUNDEN_VERSION) ---*/
    {"help",        printhelp,          "help"},
    {"dm",          dm,                 "dump mem 32 Bit <addr> <range>"},
    {"cm",          cm,                 "change mem 32 Bit <addr> <value>"},
    {"dh",          dh,                 "dump mem 16 Bit <addr> <range>"},
    {"ch",          ch,                 "change mem 16 Bit <addr> <value>"},
    {"db",          db,                 "dump mem 8 Bit <addr> <range>"},
    {"cb",          cb,                 "change mem 8 Bit <addr> <value>"},
#if defined(USE_NAND)
    {"sn",          sn,                 "scan nand"},
#if defined(NAND_TEST_CMD)
    {"dn",          dn,                 "dump nand <page>"},
    {"cn",          cn,                 "copy nand <source> <dest>"},
    {"en",          en,                 "erase nand <block>"},
    {"wn",          wn,                 "write nand <page>"},
    {"dn",          dn,                 "dump nand <page>"},
#endif /*--- #if defined(NAND_TEST_CMD) ---*/
#endif /*--- #if defined(USE_NAND) ---*/
#ifndef EEPROM
	{"erase",	    erasecmd,	        "Erase Flash <mtd>"},
#endif
	{"printenv",    printenvcmd,        "print Env. Variables"},
    {"restart",     rebootcmd,          "reboot Device"},
	{"setenv",      setenvcmd,	        "set Env. variable <var> <value>"},
	{"unsetenv",    unsetenvcmd,        "unset Env. variable <var>"},
	{"go",		    gocommand,	        "load & start kernel from mtd1"},
    {"setmac",      setmac,             "set mac addresses <addr> (like 12:23:40)"},
#if defined(CONFIG_SWITCH_8216) || defined(CONFIG_SWITCH_8316) || defined(ATH_USE_32BIT_MDIO)
    {"mdio-read32", shell_mdio_read32,  "read 32-Bit mdio value"},
    {"mdio-write32", shell_mdio_write32,"write 32-Bit mdio value"},
#endif /*--- #if defined(CONFIG_SWITCH_8216) ---*/
    {"mdio-read",   shell_mdio_read,    "read 16-Bit mdio value"},
    {"mdio-write",  shell_mdio_write,   "write 16-Bit mdio value"},
#if defined(CONFIG_MIPS_AR9) || defined(SHELL_TEST_COUNT)
    {"eth-status",  shell_test_count,   "eth Status"},
#endif
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS)
#ifdef TEST_URLADER
    {"memtest",     mem_test,           "test memory <-t f-System> <-s start> <-e end> <-r region>"},
#else /*--- #ifdef TEST_URLADER ---*/
    {"memtest",     mem_test,           "test memory"},
#endif /*--- #ifdef TEST_URLADER ---*/
#endif
#if defined(CONFIG_MIPS_IKANOS)
    {"gpio",        shell_gpio,               "change or query GPIOs [number] [value]"},
    /*--- {"clocks",      show_clocks,        "show all pll clock settings"}, ---*/
    /*--- {"macaddr",     ShowMacAddr,        "show MAC address"}, ---*/
    /*--- {"phy",         show_phy_status,    "show Phy Status"}, ---*/
    /*--- { "netstat",    show_network_statistic, "show network statistic"}, ---*/
    /*--- { "apstat",     show_ap_status , "show AP status"}, ---*/
    /*--- { "crc",        test_crc, "test crc"}, ---*/
#endif /*--- #if defined(CONFIG_MIPS_IKANOS) ---*/
#endif /*--- #else ---*/ /*--- #if defined(KUNDEN_VERSION) ---*/
    {0,         0,          0}
};

#ifdef USE_HIDDEN_COMMANDS
static CommandInfo HiddenShellCmd[] = {
#if (defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS)) && defined(SHOW_QUEUES)
    {"queues",      queues,             "\n"},
#endif
    {"cpu2",        cpu2,               "\n"},
    {"test",        test,               "\n"},
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS) || defined(ARM1176) || defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9) || defined(CONFIG_MIPS_AR7242) || defined(CONFIG_MIPS_AR9344)
    {"new_memtest", mem_test1,          "\n"},
#endif
#if defined(CONFIG_MIPS_AR9)
    {"tuneddr",     show_tuneresults,      "\n"},
#endif
    {0,             0,                  0,}
};
#endif

int     shell_argc;
char    *shell_argv[MAX_ARG_COUNT];
char    kernel_args_tmp[KERNEL_ARGS_LEN];

extern unsigned int ErrorCode;
extern struct _urlader_config_ *urlader_config;
extern const struct _config_environment_ default_env_mac[];

extern Queue flash_Queue;
extern Queue free_Queue;

extern unsigned int end;                        /*--- wird vom Linker gesetzt ---*/
extern unsigned int RAM_START;                  /*--- wird vom Linker gesetzt ---*/
/*------------------------------------------------------------------------------------------*\
 * nimmt die eingegebene Zeile auseinander und erstellt einen Argumenten- Vektor
 * die Eingabezeile wird als Buffer genutzt, im Idealfall werden die Leerzeichen durch 0 
 * ersetzt und die einzelnen Teile dem argv zugeordnet
\*------------------------------------------------------------------------------------------*/
int MakeCommandLine(char *line, int *argc, char *argv[], char extendet) {

    char *k, *p = line;
    int  i;

    *argc = 0;
    for (i = 0; i < MAX_ARG_COUNT; i++)            /*--- die Vektoren initialisieren ---*/
        argv[i] = 0;

    SkipSpaces(&p);                     /*--- Leerzeichen verwerfen ---*/
    argv[*argc] = k = p;                /*--- argv[0] und k zeigen hier auf das erste Zeichen von line ---*/
    
    while (*p) {
#ifdef DEBUG_SHELL
        DebugPrintf("%c", *p);
#endif
        switch (*p) {
            case '\n':                  /*--- Zeilenende verwerfen ---*/
            case '\r':
                *k = 0;
                p++;
                break;
            case '\t':
                p++;
                break;
            case '\b':                  /*--- lösche die Zeichen ---*/
                if (k == argv[0]) {     /*--- wenn alle Zeichen gelöscht sind ---*/
                    p++;
                    break;
                }
                if (k == argv[*argc]) {  /*--- sind alle Zeichen dieses Argumentes gelöscht ---*/
                    k = argv[--(*argc)]; /*--- springe zum vorherigen Argument ---*/
                    k += strlen(k)+1;    /*--- springe ans Ende des Arguments + "Trenner" berücksichtigen ---*/
                }
                *(--k) = 0;
                p++;
                break;
            case '.':
            case ',':
                if (!extendet) {
#ifdef DEBUG_SHELL
                    DebugPrintf(">");
#endif
                    *k++ = *p++;
                    break;
                } else {
                    while ((*p == '.') || (*p == ','))
                        p++;
                }
            case ' ':                   /*--- Leerzeichen trennt die Argumente ---*/
                while (*p == ' ') 
                    p++;
                *k++ = 0;               /*--- terminate String ---*/
                argv[++(*argc)] = k;
#ifdef DEBUG_SHELL
                DebugPrintf("\n");
#endif
                break;
            default:                    /*--- kopiere alles was übrigbleibt ---*/
#ifdef DEBUG_SHELL
                DebugPrintf(">");
#endif
                *k++ = *p++;
        }
    }

    if (argv[0][0]) {                   /*--- argc signalisiert ein vorhandenes Kommando ---*/
        DebugPrintf("\n");
        (*argc)++;
    }

#ifdef DEBUG_SHELL
    for(i=0;i<*argc;i++) 
        DebugPrintf("\nargc %d; argv: %s", i, argv[i]);
    DebugPrintf("\n");
#endif
    return *argc;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ShellDoCommand(void) {

    int i = 0;

    if (shell_argc) {
        while (ShellCommands[i].command_str != NULL) {
#ifdef DEBUG_DO_COMMAND
            DebugPrintf("command: %s commandstr: %s\n", shell_argv[0], ShellCommands[i].command_str);
#endif
            if (strcmp(shell_argv[0], ShellCommands[i].command_str) == 0) {
#ifdef DEBUG_DO_COMMAND
                DebugPrintf("exec\n");
#endif
                DebugPrintf("\n");
                if (ShellCommands[i].commandFunction(shell_argc, shell_argv))
                    DebugPrintf("<failed>");
                return 0;
            }
            i++;
        }
#ifdef USE_HIDDEN_COMMANDS
        /*--- diese Kommandos erscheinen nicht in der Help ---*/
        i = 0;
        while (HiddenShellCmd[i].command_str != NULL) {
            if (strcmp(shell_argv[0], HiddenShellCmd[i].command_str) == 0) {
                HiddenShellCmd[i].commandFunction(shell_argc, shell_argv);
                return 0;
            }
            i++;
        }
#endif
    } 

    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int taste_hoch(void) {

    char chr1, chr2;

    chr1 = sio_getc();
    chr2 = sio_getc();
    
    if ((chr1 == 91) && (chr2 == 'A'))
        return 1;
    return 0; 
}

int copy_InputLine(char *Line) {

    int i, len;
    char *pline = Line;
    
    for(i=0;i<shell_argc;i++) {
        len = strlen(shell_argv[i]);
        memcpy(pline, shell_argv[i], len);
        pline += len;
        *pline++ = ' ';
    }
    *(--pline) = 0;                             /*--- an das letzte Zeichen kein Space ---*/
    return pline - Line;
}

/*------------------------------------------------------------------------------------------*\
 * prüft bei jedesmal ob ein Zeichen empfangen wurde
 * die empfangenen Zeichen werden zu einer Zeile zusammengefügt die mit "0x0d" als ab-
 * geschlossen gilt
\*------------------------------------------------------------------------------------------*/
int ReadLine(char chr, char **line) {

    static char    InputLine[INPUT_LINE_LEN];
    static int     PosInput = 0;

    if (PosInput < INPUT_LINE_LEN) {
        if ((chr == 27) && (taste_hoch())) {
            if (shell_argc) {  /*--- die CmdLine nur einmal ausgeben ---*/
                PosInput = copy_InputLine(InputLine); /*--- um die zuletzt eingegebene Zeile nocheinmal zu verwenden ---*/
                DebugPrintf("%s", *line);
                shell_argc=0;
            }
        } else {
            sio_putc(chr);                      /*--- print echo ---*/
            if (chr == '\b')
                sio_puts(" \b");             /*--- die Zeichen auf dem Terminal löschen ---*/
            InputLine[PosInput++] = chr;
        }
        if (chr == CR) {                        /*--- aus sysdefs.h ---*/
            InputLine[PosInput] = 0;            /*--- terminate end of line ---*/
            *line = InputLine;
            PosInput = 0;
            if (MakeCommandLine(*line, &shell_argc, shell_argv, 0))
                if (ShellDoCommand())
                    printhelp(0,NULL);
            return 1;
        }
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * überprüft die angegebene Address auf Gültigkeit
 * check_write prüft zusätzlich, dass nicht in den Flash geschrieben wird
\*------------------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x00001000, 0 },     /*--- internal ram ---*/
    { 0x01000000, 0x02000100, 0 },     /*--- ADSLSS + BBIF Control ---*/
    { 0x03000000, 0x03800000, 0 },     /*--- ATM SAR + USB ---*/
    { 0x04000000, 0x08000000, 0 },     /*--- VLYNQ0 ---*/
#if defined(CONFIG_MIPS_AR7)
    { 0x08610000, 0x08613000, 0 },     /*--- register set ---*/
#else
    { 0x08610000, 0x08621000, 0 },     /*--- register set ---*/
#endif
#if defined(DUMP_FLASH)
    { 0x10000000, 0x14000000, 0 },     /*--- CS0 (Flash) - Memorydump des Flash ist erlaubt ---*/
#else
    { 0x10000000, 0x14000000, 1 },     /*--- CS0 (Flash) ---*/
#endif
    { 0x14000000, 0x1f000000 },     /*--- CS1 (SDRAM) - CS5 ---*/
    { 0x1fc00000, 0x1fc10000 },     /*--- internal rom ---*/
    { 0, 0 }
};
#define START_ADDRESS   0x80000000
#elif defined(ARM946e)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x00004000, 0 },     /*--- 16k internal ram ---*/
    { 0x10000000, 0x12000100, 0 },     /*--- CS[4] SDRAM ---*/
    { 0x20000000, 0x22000000, 0 },     /*--- CS[0] Flash ---*/
    { 0x48000000, 0x48007000, 0 },     /*--- UBIK2 interne Hardware ---*/
    { 0x80000000, 0x80002000, 0 },     /*--- DMA- Controller / Systemservices ---*/
    { 0, 0 }
};
#define START_ADDRESS   0
#elif defined(ARM926)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x00004000, 0 },     /*--- 16k internal ram ---*/
    { 0x01C00000, 0x01E20000, 0 },     /*--- Configration-Memory ---*/
    { 0x02000000, 0x0A000000, 0 },     /*--- AEMIF ---*/
    { 0x20000000, 0x20008000, 0 },     /*--- DDR2 EMIF ---*/
    { 0x80000000, 0x90000000, 0 },     /*--- DDR2 RAM ---*/
    { 0, 0 }
};
#define START_ADDRESS   0
#elif defined(CONFIG_MIPS_IKANOS)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x1d000000, 0 },     /*--- internal ram ---*/
    { 0x19000000, 0x19510000, 0 },     /*--- Vx180 Blocks ---*/
    { 0x1f000000, 0x20000000, 0 },     /*--- CS0 (Flash) ---*/
    { 0, 0 }
};
#define START_ADDRESS   0
#elif defined(CONFIG_MIPS_AR9)
struct _memory_map_ memory_map[] = {
#if defined(DUMP_FLASH)
    { 0x00000000, 0x10000000, 0 },     /*--- RAM & Flash auslesen erlaubt---*/
#else
    { 0x00000000, 0x10000000, 1 },     /*--- RAM & Flash ---*/
#endif
    { 0x10000000, 0x20000000, 0 },     /*--- Vx180 Blocks ---*/
    { 0, 0 }
};
#define START_ADDRESS   0
#elif defined(CONFIG_MIPS_VR9)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x01000000, 0 },     /*--- RAM erlaubt ---*/
#if defined(DUMP_FLASH)
    { 0x00000000, 0x00040000, 0 },     /*--- Flash auslesen erlaubt ---*/
    { 0x10000000, 0x1e000000, 0 },     /*--- Flash auslesen erlaubt ---*/
#else
    { 0x00000000, 0x00040000, 1 },     /*--- Flash ---*/
    { 0x10000000, 0x1e000000, 1 },     /*--- Flash ---*/
#endif
    { 0x1e000000, 0x20000000, 0 },     /*--- Vx280 Blocks ---*/
    { 0, 0 }
};
#if defined(DUMP_FLASH)
#define START_ADDRESS   0
#else
#define START_ADDRESS   0x80000000
#endif
#elif defined(CONFIG_MIPS_AR7242)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x10000000, 0 },     /*--- RAM ---*/
    { 0x10000000, 0x20000000, 0 },     
    { 0, 0 }
};
#define START_ADDRESS   0x80000000
#elif defined(CONFIG_MIPS_AR9344)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x10000000, 0 },     /*--- RAM ---*/
    { 0x10000000, 0x20000000, 0 },     
    { 0, 0 }
};
#define START_ADDRESS   0x80000000
#elif defined(ARM1176)
struct _memory_map_ memory_map[] = {
    { 0x00000000, 0x10000000, 0 },     /*--- Register ---*/
    { 0x20000000, 0x2F000000, 0 },     /*--- DDR2 Controller ---*/
    { 0x38000000, 0x40000000, 0 },     /*--- CS0 (Flash) EMIF ---*/
    { 0x48000000, 0x49000000, 0 },     /*--- CS0 (Flash) SPI_MM ---*/
    { 0x4C000000, 0x4D000000, 0 },     /*--- CS1 (Flash) SPI_MM ---*/
    { 0x50000000, 0x5F000000, 0 },     /*--- Interrupt Controller ---*/
    { 0x80000000, 0x90000000, 0 },     /*--- RAM ---*/
    { 0, 0 }
};
#define START_ADDRESS   0
#endif

unsigned int check_address(unsigned int start, unsigned int end, unsigned int check_write, unsigned int obj_size) {

    struct _memory_map_ *map = memory_map;
    unsigned int phys_start, phys_end;

    phys_start = PHYS(start);   /*--- start in den uncached- Bereich setzen ---*/
    phys_end = PHYS(end);       /*--- end in den uncached- Bereich setzen ---*/

    DBG_SHELL("[%s] start 0x%x end 0x%x\n", __FUNCTION__, phys_start, phys_end);
    
    if ((start >= START_ADDRESS) && ((!(phys_start & (obj_size - 1))) || (!(phys_end & (obj_size - 1))))) {
        while (map->end) {
            if (!map->dump || (check_write & JFFS2_CHECK)) {
                if (((phys_start >= map->start) && (phys_start < map->end)) && (phys_end <= map->end)) {
                    if (check_write & WRITE_CHECK) {
                        if ((phys_start >= PHYS(FLASH_BASE_ADDRESS)) && 
                            (phys_start <  PHYS(FLASH_BASE_ADDRESS + urlader_config->flashsize))) {
                            break;
                        }
                    }
                    return 1;
                }
            }
            map++;
        }
    }
    DebugPrintf("\nERROR: address space or alignment\n");
    return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int rebootcmd(int argc, char *argv[]) {

    reboot();
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * akzeptiert 2 Argumente
 * arg[1]   Adresse die ausgeben werden soll
 * arg[2]   Anzahl der auszugebenden INT- Werte
\*------------------------------------------------------------------------------------------*/
extern struct _Flash_Functions_    *Flash;

#if !defined(KUNDEN_VERSION)
int dm(int argc, char *argv[]) {

    unsigned int    tmp, addr[2];
             int    i, first = 1;
            char    cTmp;

    /*--- Adressen in hex oder dezimal ---*/
    for (i = 0; i < 2; i++) {
        if (!(argv[i+1] && myatox( argv[i+1], &addr[i])))
            addr[i] = 0;

#ifdef DEBUG_SHELL
        DebugPrintf("[dm] addr[%d]= %u = 0x%x\n",i, addr[i], addr[i]);
#endif
    }

    if (!addr[1])
        addr[1] = 16;               /*--- setzen einer Defaultlänge zum auslesen des Speichers ---*/ 
 
    /*--- check_address muss die Endadresse übergeben werden ---*/
    if (check_address(addr[0], addr[0] + (addr[1] * sizeof(unsigned int *)), NO_WRITE_CHECK, sizeof(unsigned int))) {    
   
        for (i=addr[0]; i<(addr[0]+(addr[1]<<2)); i+=4) {
            if ((!(i & 0x0f) || first))         /*--- am Anfang der Zeile die Adresse mit ausgeben ---*/
                DebugPrintf("\n0x%08x:", i);
            first = 0;

            if (sio_checkc()) {                 /*--- hier eine Möglichkeit zum Abbruch ---*/
                cTmp = sio_getc();                     
                if (cTmp == CR)
                    break;
            }
            if ((i >= FLASH_BASE_ADDRESS) && (i < (FLASH_BASE_ADDRESS+urlader_config->memsize))) 
                Flash->Read(i, (unsigned char *)&tmp, sizeof(unsigned int));
            else
                tmp = *((unsigned int *)i);
            DebugPrintf(" 0x%08x", tmp);
        }
        DebugPrintf("\n");

        return 0;
    }
    return 1;
}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int cm(int argc, char *argv[]) {

    int i;
    unsigned int addr[2];

    for (i = 0; i < 2; i++) {
        if (!(argv[i+1] && myatox( argv[i+1], &addr[i])))
            addr[i] = 0;
    }

    /*--- Zugriff aufs Flash verhindern sowohl cached als auch uncached ---*/
    if (check_address(addr[0], addr[0] + sizeof(unsigned int *), WRITE_CHECK, sizeof(unsigned int))) {
        *((unsigned int *)addr[0]) = addr[1];
        DebugPrintf("\n0x%08x: 0x%08x\n", addr[0], *((unsigned int *)addr[0]));
        return 0;
    }
    return 1;

}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
 * akzeptiert 2 Argumente
 * arg[1]   Adresse die ausgeben werden soll
 * arg[2]   Anzahl der auszugebenden INT- Werte
\*------------------------------------------------------------------------------------------*/
#if defined(USE_NAND) &&  !defined(KUNDEN_VERSION)
#include "nand.h"
extern struct _Flash_Functions_    nand_Flash;
int sn(int argc, char *argv[]) {

    unsigned int    blocknum = nand_Flash.Device.nand_Geometry.blk_num;
    unsigned int    i = 0;

#if defined(DEBUG_SHELL)
    unsigned int    pagesize = nand_Flash.Device.nand_Geometry.pagesize;
    DebugPrintf("[%s] Pages per Block %d Blocks %d scan %d pages\n", __FUNCTION__, PagesInBlock, blocknum, blocknum*PagesInBlock);
#endif

    nand_force_erase(1);
    while (i < (blocknum * nand_Flash.Device.nand_Geometry.blocksize)) {
        DBG_SHELL("scan block 0x%x\n", i);
        /*--- nand_erase(i); ---*/
        if (nand_block_is_bad(i)) {
            DebugPrintf("<scan Block 0x%x is bad>\n", i);
        }
        i += nand_Flash.Device.nand_Geometry.blocksize;
    }
    DebugPrintf("ready\n");
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(NAND_TEST_CMD)
int en(int argc, char *argv[]) {

    unsigned int block;
    if (argc > 1) {
        myatox( argv[1], &block);
        if (argc == 3) {
            if (argv[2][0] == 'f')
                nand_force_erase(1);
        }
        nand_erase(block);
        nand_force_erase(0);
        return 0;
    }
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int nand_write_page(unsigned int page, unsigned char *buffer);
enum flash_error nand_read_page(unsigned int page, unsigned char *buffer);
int nand_write(unsigned int page, unsigned char *pdata, unsigned int len);
void nand_dump(unsigned int page, unsigned char *buffer, unsigned char *oob_buf);
int cn(int argc, char *argv[]) {

    unsigned int source, dest, len;
    unsigned char *pbuffer = (unsigned char *)&end;     /*--- als buffer dient der Speicher hinterm Urlader ---*/
    int ret;

    if (argc == 2) {
        myatox( argv[1], &dest);
        ret = nand_mark_badblock(dest);
        DebugPrintf("mark_badblock 0x%x return %d\n", dest, ret);
    }

    if (argc > 2) {
        myatox( argv[1], &source);
        myatox( argv[2], &dest);
        if (argc == 4)
            myatox( argv[3], &len);
        else
            len = nand_Flash.Device.nand_Geometry.pagesize;

        DebugPrintf("[%s] copy %d Bytes from 0x%x to 0x%x\n", __FUNCTION__, len, source, dest);
        ret = nand_read(source, pbuffer, len);
        DebugPrintf("[%s] read %d Bytes\n", __FUNCTION__, ret);
        ret = nand_write(dest, pbuffer, len);
        DebugPrintf("[%s] %d Bytes written\n", __FUNCTION__, ret);

        return 0;
    }
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int wn(int argc, char *argv[]) {

    unsigned int i,j,page;
    unsigned char buffer[2048];
    int ret;

    for (i=0,j=0;i<2048;i++) {
        buffer[i] = j++;
        if (j>255)
            j = 0;
    }

    if (argc == 2) {
        myatox( argv[1], &page);

        ret = nand_write_page(page, buffer);
        DebugPrintf("[%s] %d written\n", __FUNCTION__, ret);
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int dn(int argc, char *argv[]) {

    unsigned int    page; 
    unsigned int    pagesize = nand_Flash.Device.nand_Geometry.pagesize;
    unsigned int    oobsize = nand_Flash.Device.nand_Geometry.oobsize;
    unsigned char   buffer[nand_Flash.Device.nand_Geometry.pagesize];
    unsigned char   oobbuf[nand_Flash.Device.nand_Geometry.oobsize];
    unsigned char   *pdata;
             int    i, j;

    if (argc == 2) {
        myatox( argv[1], &page);

/*--- #ifdef DEBUG_SHELL ---*/
        DebugPrintf("[dn] page 0x%x\n",page);
/*--- #endif ---*/

        nand_dump(page, buffer, oobbuf);
        DebugPrintf("\n0x%08x:\n", page);
        pdata = buffer;
        for (i=0; i<pagesize;i+=16) {
            for (j=0;j<16;j++) {
                DebugPrintf(" %02x", *((unsigned char *)pdata++));
            }
            DebugPrintf("\n");
        }
        DebugPrintf("oob\n");
        pdata = oobbuf;
        for (i=0; i<oobsize;i+=16) {
            for (j=0;j<16;j++) {
                DebugPrintf(" %02x", *((unsigned char *)pdata++));
            }
            DebugPrintf("\n");
        }
        DebugPrintf("\n");
        return 0;
    }
    return 1;
}
#endif /*--- #if defined(NAND_TEST_CMD) ---*/
#endif /*--- #if defined(USE_NAND) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int dh(int argc, char *argv[]) {

    unsigned int    addr[2];
             int    i, first = 1;
            char    cTmp;

    /*--- Adressen in hex oder dezimal ---*/
    for (i = 0; i < 2; i++) {
        if (!(argv[i+1] && myatox( argv[i+1], &addr[i])))
            addr[i] = 0;

#ifdef DEBUG_SHELL
        DebugPrintf("[dn] addr[%d]= %u = 0x%x\n",i, addr[i], addr[i]);
#endif
    }

    if (!addr[1])
        addr[1] = 16;               /*--- setzen einer Defaultlänge zum auslesen des Speichers ---*/ 
 
    /*--- check_address muss die Endadresse übergeben werden ---*/
    if (check_address(addr[0], addr[0] + (addr[1] * sizeof(unsigned int *)), NO_WRITE_CHECK, sizeof(unsigned short))) {    
   
        for (i=addr[0]; i<(addr[0]+(addr[1]<<2)); i+=2) {
            if ((!(i & 0x0f) || first))         /*--- am Anfang der Zeile die Adresse mit ausgeben ---*/
                DebugPrintf("\n0x%08x:", i);
            first = 0;

            if (sio_checkc()) {                 /*--- hier eine Möglichkeit zum Abbruch ---*/
                cTmp = sio_getc();                     
                if (cTmp == CR)
                    break;
            }
            DebugPrintf(" 0x%04x",*((unsigned short *)i));
        }
        DebugPrintf("\n");

        return 0;
    }
    return 1;
}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int ch(int argc, char *argv[]) {

    int i;
    unsigned int addr[2];

    for (i = 0; i < 2; i++) {
        if (!(argv[i+1] && myatox( argv[i+1], &addr[i])))
            addr[i] = 0;
    }

    /*--- Zugriff aufs Flash verhindern sowohl cached als auch uncached ---*/
    if (check_address(addr[0], addr[0] + sizeof(unsigned int *), WRITE_CHECK, sizeof(unsigned short))) {
        *((unsigned short *)addr[0]) = addr[1];
        DebugPrintf("\n0x%08x: 0x%04x\n", addr[0], *((unsigned short *)addr[0]));
        return 0;
    }
    return 1;

}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int db(int argc, char *argv[]) {

    unsigned int    addr[2];
             int    i, first = 1;
            char    cTmp;

    /*--- Adressen in hex oder dezimal ---*/
    for (i = 0; i < 2; i++) {
        if (!(argv[i+1] && myatox( argv[i+1], &addr[i])))
            addr[i] = 0;

#ifdef DEBUG_SHELL
        DebugPrintf("[dn] addr[%d]= %u = 0x%x\n",i, addr[i], addr[i]);
#endif
    }

    if (!addr[1])
        addr[1] = 16;               /*--- setzen einer Defaultlänge zum auslesen des Speichers ---*/ 
 
    /*--- check_address muss die Endadresse übergeben werden ---*/
    if (check_address(addr[0], addr[0] + (addr[1] * sizeof(unsigned int *)), NO_WRITE_CHECK, sizeof(unsigned char))) {    
   
        for (i=addr[0]; i<(addr[0]+(addr[1]<<2)); i++) {
            if ((!(i & 0x0f) || first))         /*--- am Anfang der Zeile die Adresse mit ausgeben ---*/
                DebugPrintf("\n0x%08x:", i);
            first = 0;

            if (sio_checkc()) {                 /*--- hier eine Möglichkeit zum Abbruch ---*/
                cTmp = sio_getc();                     
                if (cTmp == CR)
                    break;
            }
            DebugPrintf(" 0x%02x",*((unsigned char *)i));
        }
        DebugPrintf("\n");

        return 0;
    }
    return 1;
}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int cb(int argc, char *argv[]) {

    int i;
    unsigned int addr[2];

    for (i = 0; i < 2; i++) {
        if (!(argv[i+1] && myatox( argv[i+1], &addr[i])))
            addr[i] = 0;
    }

    /*--- Zugriff aufs Flash verhindern sowohl cached als auch uncached ---*/
    if (check_address(addr[0], addr[0] + sizeof(unsigned int *), WRITE_CHECK, sizeof(unsigned char))) {
        *((unsigned char *)addr[0]) = addr[1];
        DebugPrintf("\n0x%08x: 0x%04x\n", addr[0], *((unsigned char *)addr[0]));
        return 0;
    }
    return 1;

}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
 * erlaubt das löschen von Partitionen, ausser die Bootpartition 
\*------------------------------------------------------------------------------------------*/
#if !defined(EEPROM) && !defined(KUNDEN_VERSION)
int erasecmd(int argc, char *argv[]) {

    flash_Addr      flash_Address;
    int             mtd_index;
    unsigned int    jffs_len;
    char *          cp;

    if (argc > 0) {
            mtd_index = argv[1][3] - '0';   /*--- gültiger Index {0,1,3,4,5} ---*/
            argv[1][3] = 0;
            if (!strcmp(argv[1], "mtd")) {
#if (defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)) && (defined(USE_NAND) && defined(USE_SPI))
                if ((mtd_index == 1) || (mtd_index == 0)) {
                    Flash = get_flash_device(TYPE_NAND);
                } else {
                    Flash = get_flash_device(TYPE_SPI);
                }
#endif
                if ((mtd_index >= 0) && (mtd_index < MTD_COUNT)) {
                    /*------------------------------------------------------------------------------------------*\
                     * wir erlauben nicht das Löschen des Bootloaders
                     * ACHTUNG ein mtd kann die Adresse des Bootloaders haben, damit ist es über einen 
                     * Umweg möglich den Bootloader zu löschen
                    \*------------------------------------------------------------------------------------------*/
#if (defined(CONFIG_MIPS_AR9) || defined(CONFIG_MIPS_VR9)) && (defined(USE_NAND) && defined(USE_SPI))
                    if (!((mtd_index == 2) && (Flash == get_flash_device(TYPE_SPI)))) {
#else
                    if ((urlader_mtds[mtd_index].size) && 
                        (urlader_mtds[mtd_index].start != FLASH_BASE_ADDRESS)) {
#endif
                        flash_Address.start = urlader_mtds[mtd_index].start;
                        flash_Address.end = flash_Address.start + urlader_mtds[mtd_index].size - 1;

                        if (argv[1][4] == '+') {
                            cp = sys_getenv("jffs2_size");
                            if (myatox(cp, &jffs_len)) {
                                jffs_len = (jffs_len * (1<<16));    /*--- Blöcke à 64k ---*/
                                if (jffs_len < urlader_mtds[mtd_index].size)
                                    flash_Address.end = flash_Address.end - jffs_len;
                            }
                        }

                        DebugPrintf("erase from 0x%x to 0x%x\n", flash_Address.start, flash_Address.end);
                        Enqueue_Message(&flash_Queue, &free_Queue, SERASE, 
                                            (unsigned char *)&flash_Address, sizeof(flash_Addr));
                        return 0;
                    }
                }
            }
    }
    DebugPrintf("\nERROR: wrong partition\n");
    return 1;

}
#endif /*--- #if !defined(EEPROM) && !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int printenvcmd(int argc, char *argv[]) {

	int i;
	char *cp,*cp2;

	for(i=0; i<MAX_ENV_ENTRY; i++)
    {
		cp=sys_getienv(i);
		if (cp) {
			cp2=sys_getenv(cp);
			if (!cp2) 
				continue;
			DebugPrintf("%-20s  %s\n", cp, cp2);
		}
    }
	return 0;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int setenvcmd(int argc, char *argv[]) {

    char value[256];
    int i;
    
    if (argc > 1) {
        value[0] = 0;
        value[1] = 0;
        for (i=2; i<argc; i++) {
            strcat(value, " ");
            strcat(value, argv[i]);
        }
        return sys_setenv(argv[1], &value[1]);
    }
    return 1;
}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int unsetenvcmd(int argc, char *argv[]) {

    if (argc == 2) {
        return sys_unsetenv(argv[1]);
    }
    return 1;
}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
 * start_from - wenn -1, wurde das Filesystem bereits in den RAM geladen
\*------------------------------------------------------------------------------------------*/
extern unsigned int feature_low;

#define MTD_INDEX_1         1
#define START_FROM_RAM      (-1)
#define START_FROM_FLASH    MTD_INDEX_1
int executeProgram(unsigned int start_address, int argc, char *argv[], int start_from) {

    struct kernel_args *kernel_args;

    if (!start_address || (start_address == TRUE) || !check_address(start_address, 0, NO_WRITE_CHECK, sizeof(unsigned int))) {
        DebugPrintf("Invalid PC Value.\n");
        ErrorCode = ERROR_LED_FIRMWARE_CHECK_SUM;
        return 0;
    }

    init_env();
    kernel_args = prepare_kernel_start(argc, argv, start_from);
    if (kernel_args) {

        led_set(POWER_LED, LED_ON);  /*--- damit die Powerled beim booten der Box leuchtet ---*/

        DBG_SHELL("los gehts! start_address 0x%x env_vars 0x%x\n", start_address, env_vars);
        FlushDCache();
        DBG_SHELL("done\nstart kernel 0x%x\n", start_address);
        ExeAt(start_address, kernel_args);
    }

    ErrorCode = ERROR_LED_FIRMWARE_CHECK_SUM;

    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * argc und argv muessen gesetzt werden, um die kernel_args richtig zu setzen
\*------------------------------------------------------------------------------------------*/
int run_program(unsigned int start_address) {

    shell_argc = 1;
    shell_argv[0] = "gocommand";
    
    if (start_address)
        return executeProgram(start_address, shell_argc, shell_argv, START_FROM_RAM);
    else
        return gocommand(shell_argc, shell_argv);

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int gocommand(int argc, char *argv[]) {

    unsigned int gopc, error;

    error = load_kernel(START_FROM_FLASH, &gopc);      /*--- mtd_index = 1 ---*/
    if (error) {
        ErrorCode = error;
		return FLASH_INVAL_ADDR;
    }

    DBG_SHELL("executeProgram on 0x%x\n", gopc);
    return (executeProgram(gopc, argc, argv, START_FROM_FLASH));

}

/*------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------*/
#if !defined(KUNDEN_VERSION)
int setmac(int argc,char *argv[]) {
    unsigned int i, start;
    char buffer[32];

    strcpy(buffer, "00:04:0E:xx:xx:xx");

	/* Need to deal with ffffffff0 - rollover */  
    if((argc != 2) || (strlen(argv[1]) != 8) || (argv[1][7] < '0') || (argv[1][7] > '8'))
        return 1;

    DebugPrintf("setmac to 00:04:0E:%s ( + 0[..7])\n", argv[1]);

    buffer[ 9] = argv[1][0];
    buffer[10] = argv[1][1];
    buffer[12] = argv[1][3];
    buffer[13] = argv[1][4];
    buffer[15] = argv[1][6];

    for(i = 0, start = argv[1][7] - '0'; default_env_mac[i].name; i++) {
        if(start + i > 9)
            buffer[16] = start + i - 10 + 'A';
        else
            buffer[16] = start + i + '0';
        sys_setenv(default_env_mac[i].name, buffer);
    }

    return 0;
}
#endif /*--- #if !defined(KUNDEN_VERSION) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int printhelp(int argc, char *argv[]) {

	int i =0;

	DebugPrintf("%15s   %s\n","Commands","Description");
	DebugPrintf("%15s   %s\n","--------","-----------");

	while (ShellCommands[i].command_str != NULL)
	{
		DebugPrintf("%15s   %s\n", ShellCommands[i].command_str, ShellCommands[i].description);
		i++;
	}
    return 0;

}

#ifdef USE_HIDDEN_COMMANDS
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int cpu2(int argc, char *argv[]) {
#if defined(CONFIG_MIPS_AR7)
#if !defined(EEPROM) 
    vlynq_boot_cpu2();
#endif
#endif
    return 0;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int test(int argc, char *argv[]) {

    /*--- cpmac_print_error_count(); ---*/

    DebugPrintf("test -> ");
    DebugPrintf(" 0x%08x",*((unsigned int *)0x03));
    return 0;
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 1
int mem_test1(int argc, char *argv[]) {

    unsigned int *memstart = (unsigned int *)((unsigned int)&end);
    unsigned int *memend   = (unsigned int *)(EMIF_SDRAM_BASE + urlader_config->memsize);
    unsigned int *mem, *address;
    unsigned int i, offset, pattern;
    unsigned int pattern_array[] = {
        0xAAAAAAAA, 0x55555555, 
        0x0000FFFF, 0xFFFF0000, 
        0xF0F0F0F0, 0x0F0F0F0F,
        0x00000000, 0xFFFFFFFF 
    };
#define MEM_PATTERN_CNT (sizeof(pattern_array) / sizeof(unsigned int))
    unsigned int loop = 0, flash = 0;
            char cTmp;
    
    if (argc == 2) {
        if (!myatox(argv[1], &loop))
            loop = 1;
    } 

    while (1) {
       if (argc > 1) {
            if (loop)
                loop--;
            else
                break;
        }
        
        /*--- zuerst alles Pattern schreiben ---*/
        for (i = 0; i < MEM_PATTERN_CNT; i++) {
            pattern = pattern_array[i];
            offset = 0;
            DebugPrintf("\n0x%08x: ", pattern);
            while (offset < 21) {
                if (sio_checkc()) {                 /*--- hier eine Möglichkeit zum Abbruch ---*/
                    cTmp = sio_getc();                     
                    if (cTmp == CR) {
                        led_set(ALL_LED, LED_OFF);
                        return 0;
                    }
                }
                DebugPrintf(".");
                if (flash)
                    led_toggle(ALL_LED);
                mem = address = memstart + offset;
                while (mem < memend) {     /*--- zuerst an jede 20.-Adresse ein Pattern schreiben ---*/
                    if (mem == address) {
                        *mem = pattern;
                        address += 20;
                    }
                    mem++;
                }
                mem = address = memstart + offset;
                while (mem < memend) {     /*--- dann an alle anderen-Adresse inverses Pattern schreiben ---*/
                    if (mem != address) {
                        *mem = ~pattern;
                    } else {
                        address += 20;
                    }
                    mem++;
                }        
                mem = address = memstart + offset;
                while (mem < memend) {     /*--- jetzt noch nachsehen, ob sich etwas geändert hat ---*/
                    if (*mem != pattern) {
                        if (!flash) {
                            flash = 1;
                            led_set(POWER_LED, LED_OFF);
                        }
                        DebugPrintf("[test1] <ERROR> 0x%x=0x%x - 0x%x\n", mem, *mem, pattern);
                    }
                    mem += 20;;
                }
                offset++;
            }
        }
    }
    return 0;
}
#endif

#if defined(CONFIG_MIPS_AR7) || defined(CONFIG_MIPS_UR8) || defined(CONFIG_MIPS_IKANOS)
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(SHOW_QUEUES)
extern Queue    CPMAC_Rx_Queue;
#if !defined(CONFIG_MIPS_UR8)
extern Queue    CPMAC_Tx_Queue;
#endif
extern Queue    ip_Queue;
extern Queue    eth_Tx_Queue;
extern Queue    timer_Queue;
extern Queue flash_Queue;
extern Queue tcp_Queue;
extern Queue ftp_Cmd_Queue;
extern Queue ftp_Data_Queue;
extern Queue urlader_Update_Queue;
extern Queue        icmp_Queue;
extern Queue arp_Queue;

void show_queues(void) {
    queues(0, NULL);
}

int queue_count(Queue *queue) {

    Item *buffer; 
    int     count = 0;

    if (queue == &CPMAC_Rx_Queue)
        buffer = (Item *)UNCACHED(queue->head);
    else
        buffer = queue->head;

    while(buffer && buffer->next) {
        count++;
        buffer = (Item *)UNCACHED(buffer->next);
    }
    return ++count;
}

#include "xmac.h"
extern struct cpmac_regs *CPMAC;

int queues(int argc, char *argv[]) {

    DebugPrintf("\nfreeQueue %d count %d tail 0x%x\n", free_Queue.size, queue_count(&free_Queue), free_Queue.tail);
#if !defined(CONFIG_MIPS_UR8)
    DebugPrintf("eth_tx \t%d count %d\n", eth_Tx_Queue.size, queue_count(&eth_Tx_Queue));
#endif
    DebugPrintf("tx \t%d count %d\n", CPMAC_Tx_Queue.size, queue_count(&CPMAC_Tx_Queue));
    DebugPrintf("rx \t%d count %d\n", CPMAC_Rx_Queue.size, queue_count(&CPMAC_Rx_Queue));
    DebugPrintf("Ip \t%d count %d\n", ip_Queue.size, queue_count(&ip_Queue));
    DebugPrintf("timer \t%d count %d\n", timer_Queue.size, queue_count(&timer_Queue));
    DebugPrintf("flashqueue \t%d count %d\n", flash_Queue.size, queue_count(&flash_Queue));
    DebugPrintf("tcp \t%d count %d\n", tcp_Queue.size, queue_count(&tcp_Queue));
    DebugPrintf("ftp_cmd \t%d count %d\n", ftp_Cmd_Queue.size, queue_count(&ftp_Cmd_Queue));
    DebugPrintf("ftp_data \t%d count %d\n", ftp_Data_Queue.size, queue_count(&ftp_Data_Queue));
    DebugPrintf("urlader_update \t%d count %d\n", urlader_Update_Queue.size, queue_count(&urlader_Update_Queue));
    DebugPrintf("icmp \t%d count %d\n", icmp_Queue.size, queue_count(&icmp_Queue));
    DebugPrintf("arp \t%d count %d\n", arp_Queue.size, queue_count(&arp_Queue));

    DebugPrintf("CPMAC->RX_DMA_HDP 0x%x\n", CPMAC->RX_DMA_HDP);
    DebugPrintf("CPMAC_Rx_Queue.head 0x%x\n", UNCACHED(CPMAC_Rx_Queue.head));
    return 0;
}
#endif  /*--- #if defined(SHOW_QUEUES) ---*/

/*------------------------------------------------------------------------------------------*\
 * extra für die HW-Abteilung
\*------------------------------------------------------------------------------------------*/
#ifdef TEST_URLADER
    struct _ramtestdata_ {
        unsigned int start;
        unsigned int len;
        unsigned int pattern;
        unsigned int orginal_pattern;
    };

extern unsigned int RamDataTest(struct _ramtestdata_ *data);
#else
extern unsigned int RamDataTest(unsigned int StartAddress, unsigned int size);
#ifdef EEPROM
unsigned int (*_RamDataTest)(unsigned int StartAddress, unsigned int size) = &RamDataTest;
#endif /*--- #ifdef EEPROM ---*/
#endif
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if 1
int mem_test(int argc, char *argv[]) {

    unsigned int i;
    unsigned int len[2];
    unsigned int start[2]; 

#ifdef TEST_URLADER
    void set_system_freq(unsigned int timing);

    char *tmp;
    unsigned int ende = 0, timing = 0;
    unsigned int refresh = 0;
    struct _ramtestdata_ data;
    unsigned int memsize;

    myatox(sys_getenv("memsize"), &memsize);    
    
    for (i=0;i<2;i++) {
        len[i] = 0;
        start[i] = 0;
    }

    for (i=1; i<argc; i++) {
        if (argv[i][0] == '-') {
            switch(argv[i][1]) {
                case 's':           /*--- start ---*/
                    if (argv[i][2])
                        tmp = &argv[i][2];
                    else
                        tmp = argv[i+1];
                    if (!myatox(tmp, &start[0]))
                        start[0] = 0;
                    break;
                case 'e':           /*--- ende ---*/
                    if (argv[i][2])
                        tmp = &argv[i][2];
                    else
                        tmp = argv[i+1];
                    if (!myatox(tmp, &ende))
                        ende = 0;
                    break;
                case 'r':           /*--- region ---*/
                    if (argv[i][2])
                        tmp = &argv[i][2];
                    else
                        tmp = argv[i+1];
                    if (!myatox(tmp, &len[0]))
                        len[0] = 0;
                    break;
#if 0
                case 't':           /*--- timing ---*/
                    if (argv[i][2])
                        tmp = &argv[i][2];
                    else
                        tmp = argv[i+1];
                    if (!myatox(tmp, &timing))
                        timing = 0;
                    if (timing % 25) {
                        DebugPrintf("use -t <25,50,75,100,...>\n");
                        return 0;
                    }
                    break;
#endif
            } 
        }
    }

#if 0
    if (timing) {
        refresh = (157 * timing) / 10;
        DebugPrintf("set SystemFrequency to %d MHz refresh %d\n", timing, refresh);
        timing = (timing/25) - 1;
        DebugPrintf("use pll- multipier %d\n", timing);
        delay(100000);
        EMIF_REFRESH = refresh;     /*--- zuerst refresh neu setzen ---*/
        set_system_freq(timing);    /*--- dann timing ---*/
        delay(10000);
        init_sio(38400);
        delay(10000);
    }
#endif

    if (ende)
        len[0] = ende - start[0];

    if (ende <= (EMIF_SDRAM_BASE +  urlader_config->memsize)) {
        if (start[0] && len[0]) {
            start[1] = start[0];
            len[1]   = len[0];
            i=1;
        } else {
            len[0] = (unsigned int)&RAM_START - EMIF_SDRAM_BASE;
            len[1] =  (EMIF_SDRAM_BASE + memsize) - ((unsigned int)&end);
            start[0] = EMIF_SDRAM_BASE;
            start[1] = (unsigned int)&end; 
            i=0;
        }
        for ( /*--- kein i setzten ---*/; i<2; i++) { 
            data.start = start[i];
            data.len = len[i];
            while (data.start) {
                DebugPrintf("RamDataTest from 0x%x to 0x%x ", data.start, data.start + data.len);
                RamDataTest(&data);
                if (data.start) {
                    DebugPrintf("\n<ERROR> Addresse 0x%x write 0x%x read 0x%x\n", 
                            data.start, data.orginal_pattern, data.pattern);
                    data.start += 4;
                    data.len = data.len - data.start;
                } else {
                    DebugPrintf("successful!\n");
                }
            }
        }
    } else
        DebugPrintf("<ERROR: Endadresse zu groß!!!>\n");
    return 0;
    
#else /*--- #ifdef TEST_URLADER ---*/
    unsigned int ret = 0;

    start[0] = EMIF_SDRAM_BASE;
    len[0] = (unsigned int)&RAM_START - EMIF_SDRAM_BASE;
    start[1] = (unsigned int)&end; 
    len[1] =  (EMIF_SDRAM_BASE + urlader_config->memsize) - ((unsigned int)&end);
    DebugPrintf("Test RAM from 0x%x to 0x%x and from 0x%x to 0x%x.", 
            start[0], start[0] + len[0],
            start[1], start[1] + len[1]);

    while (argc--) {
        for (i=0;i<2;i++) { 
            DebugPrintf("RamDataTest from 0x%x to 0x%x ", start[i], start[i] + len[i]);
#if defined(EEPROM) 
            ret = (*_RamDataTest)(start[i], len[i]);
#else /*--- #ifdef EEPROM ---*/
            ret = RamDataTest(start[i], len[i]);
#endif /*--- #else ---*/ /*--- #ifdef EEPROM ---*/
            if (ret)
                DebugPrintf("<ERROR> RamDataTest Addresse 0x%x\n", ret);
            else
                DebugPrintf("RamDataTest successful!\n");
        }
    }
    return 0;
#endif /*--- #else ---*/ /*--- #ifdef TEST_URLADER ---*/
}
#endif 
#endif /*--- #ifdef CONFIG_MIPS_AR7 ---*/
#endif /*--- #ifdef USE_HIDDEN_COMMANDS ---*/
