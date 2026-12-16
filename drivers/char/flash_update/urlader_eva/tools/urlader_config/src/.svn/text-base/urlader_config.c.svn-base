/*------------------------------------------------------------------------------------------*\
 * erstellt eine Konfigurationsdatei, die ins Flash der Fritz!Box gebrannt werden kann      *
\*------------------------------------------------------------------------------------------*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tags.h"
#include "urlader_config.h"
#include "urlader_config_errors.h"

/*------------------------------------------------------------------------------------------*\
 * eine kleine Krücke um auch unter Windows eine Urlader_version anzuzeigen
 * normalerweise wird der Urlader mit den Tools zuerst unter Linux übersetzt, dann unter
 * Windows. Dadurch existiert urlader_version.h dann auch unter Windows
\*------------------------------------------------------------------------------------------*/
#include "urlader_version.h"

#ifdef WIN32
#include "time.h"
#endif

#define TRUE            1
#define FALSE           0
#define LINE_LEN        256
#define MAX_ENV_ENTRIES 256

#define TR69PASSPHRASE  "tr069_passphrase"
#define TR69SERIAL      "tr069_serial"
#define TR69START       "00040E-"

#define PHYS(a)     ((a) + config_memory_address)

#if !defined(CONFIG_MIPS_AR7) \
 && !defined(CONFIG_MIPS_UR8) \
 && !defined(CONFIG_MIPS_IKANOS) \
 && !defined(CONFIG_MIPS_AR9) \
 && !defined(CONFIG_MIPS_VR9) \
 && !defined(CONFIG_MIPS_VIRIAN) \
 && !defined(CONFIG_MIPS_AR9344) \
 && !defined(ARM946e) \
 && !defined(ARM926) \
 && !defined(ARM1176)
#error "no CPU defined"
#endif

static int bigEndian = 0;
static int wordSwap = 0;
static int silent = 0;
static unsigned int config_memory_address = MEMORY;

struct _env_struct_ {
    int size;
    struct _config_environment_ environment[MAX_ENV_ENTRIES];
} urlader_environment;

struct _var_data_ {
    unsigned int size;
    unsigned int len;
    char *name[MAX_ENV_ENTRIES];
    char *value[MAX_ENV_ENTRIES];
} urlader_var_data;

/*------------------------------------------------------------------------------------------*\
 * eine minimal- configuration
\*------------------------------------------------------------------------------------------*/
struct _urlader_config_ default_urlader_config;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int be_lfix(unsigned int i) {
    if (bigEndian) {
        return (((i >> 24) & 0xFF) <<  0) |
               (((i >> 16) & 0xFF) <<  8) |
               (((i >>  8) & 0xFF) << 16) |
               (((i >>  0) & 0xFF) << 24);
    } else {
        return i;
    }
}

/*------------------------------------------------------------------------------------------*\
 * Debug
\*------------------------------------------------------------------------------------------*/
void print_config(char *config) {

    struct _urlader_config_ *default_urlader_config = (struct _urlader_config_ *)config;

    printf("version 0x%x\n", default_urlader_config->version);
    printf("memsize 0x%x\n", default_urlader_config->memsize);
    printf("flashsize 0x%x\n", default_urlader_config->flashsize);
    printf("cpufrequency %d\n", default_urlader_config->cpufrequency);
    printf("systemfrequency %d\n", default_urlader_config->systemfrequency);
    printf("feature_low 0x%x\n", default_urlader_config->feature_low);
    printf("feature_high 0x%x\n", default_urlader_config->feature_high);
    printf("var_data 0x%x\n", default_urlader_config->var_data);
    
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int htoi(char *p) {
    unsigned int value = 0;

    if(*p == '0' && (p[1] == 'x' || p[1] == 'X')) {
        if(!p || !*p) return value; if(*p == '0') p++;
        if(!p || !*p) return value; if(*p == 'x') p++;
        for( ;; ) {
            if(!p || !*p) return value;
            value <<= 4;
            if(*p >= '0' && *p <= '9')
                value |= *p - '0';
            else if(*p >= 'a' && *p <= 'f')
                value |= *p - 'a' + 10;
            else if(*p >= 'A' && *p <= 'F')
                value |= *p - 'A' + 10;
            else
                break;
            p++;
        }
        return value;
    }
    return atoi(p);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *copy_tag(char *dest, char *src) {

    char *psrc  = src;
    char *pdest = dest;

    while(psrc && *psrc && ((*psrc == ' ') || (*psrc == '\t'))) /* skip spaces */
        psrc++;
    
    while(psrc && *psrc && (*psrc != ' ') && (*psrc != '\t') && (*psrc != '\n') && (*psrc != '\r'))
        *pdest++ = *psrc++;
        
    *pdest = 0;

    if (!silent && *dest) printf("[copy_tag] \"%s\" ", dest);

    if (psrc == src)
        return FALSE;

    return psrc;
        
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *copy_parameter(char *dest, char *src) {

    char *psrc  = src;
    char *pdest = dest;

    while(psrc && *psrc && ((*psrc == ' ') || (*psrc == '\t')))     /*--- skip spaces ---*/
        psrc++;

    while(psrc && *psrc && (*psrc != '\t') && (*psrc != '\n') && (*psrc != '\r')) /*--- copy all chars, include spaces ---*/
        *pdest++ = *psrc++;

    *pdest-- = 0; /*--- terminate string ---*/

    while ((*pdest == ' ') || (*pdest == '\t')) /*--- remove tailing spaces ---*/
        pdest--;

    *(++pdest) = 0;

    if (!silent) printf("[copy_parameter] \"%s\" ", dest);

    if (psrc == src)
        return FALSE;

    return psrc;

}

/*------------------------------------------------------------------------------------------*\
    separiert den string der form 0xYYYYYYY,0xZZZZZZZZ in 0xYYYYYY 0xZZZZZZZ
    gibt 0xZZZZZZZZ zurück
\*------------------------------------------------------------------------------------------*/
char *separate_parameter(char *string) {

    char *p = string;

    while (p && (*p != ','))
        p++;

    *p++ = 0;

    if (p)
        return p;

    return FALSE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int set_fix_config(char *tag, char *parameter) {

    unsigned int value;
    unsigned int size = -1;

    if (!strcmp(tag, TAG_VERSION)) {
        value = htoi(parameter);
        default_urlader_config.version = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_ASYNC_WAIT)) {
        value = htoi(parameter);
        default_urlader_config.emif.AsyncWait.i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_SDRAM_BANK)) {
        value = htoi(parameter);
        default_urlader_config.emif.SDRAM_Bank.i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_SDRAM_REFRESH)) {
        value = htoi(parameter);
        default_urlader_config.emif.SDRAM_Refresh.i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_SDRAM_TIMING)) {
        value = htoi(parameter);
        default_urlader_config.emif.SDRAM_Timing.i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_ASYNC_BANK_1)) {
        value = htoi(parameter);
        default_urlader_config.emif.AsynConfig[0].i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_ASYNC_BANK_2)) {
        value = htoi(parameter);
        default_urlader_config.emif.AsynConfig[1].i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_ASYNC_BANK_3)) {
        value = htoi(parameter);
        default_urlader_config.emif.AsynConfig[2].i = be_lfix(value);
    } else if (!strcmp(tag, TAG_EMIF_ASYNC_BANK_4)) {
        value = htoi(parameter);
        default_urlader_config.emif.AsynConfig[3].i = be_lfix(value);
    } else if (!strcmp(tag, TAG_FIRMWARE_SYSTEM_CLOCK)) {
        value = htoi(parameter);
        default_urlader_config.systemfrequency = be_lfix(value);
    } else if (!strcmp(tag, TAG_FIRMWARE_MIPS_CLOCK)) {
        value = htoi(parameter);
        default_urlader_config.cpufrequency = be_lfix(value);
    } else if (!strcmp(tag, TAG_MTD_0)) {
        size = htoi(separate_parameter(parameter));
        value = htoi(parameter);
        default_urlader_config.mtd[0].start = be_lfix(value);
        default_urlader_config.mtd[0].size = be_lfix(size);
    } else if (!strcmp(tag, TAG_MTD_1)) {
        size = htoi(separate_parameter(parameter));
        value = htoi(parameter);
        default_urlader_config.mtd[1].start = be_lfix(value);
        default_urlader_config.mtd[1].size = be_lfix(size);
    } else if (!strcmp(tag, TAG_MTD_2)) {
        size = htoi(separate_parameter(parameter));
        value = htoi(parameter);
        default_urlader_config.mtd[2].start = be_lfix(value);
        default_urlader_config.mtd[2].size = be_lfix(size);
    } else if (!strcmp(tag, TAG_MTD_3)) {
        size = htoi(separate_parameter(parameter));
        value = htoi(parameter);
        default_urlader_config.mtd[3].start = be_lfix(value);
        default_urlader_config.mtd[3].size = be_lfix(size);
    } else if (!strcmp(tag, TAG_MTD_4)) {
        size = htoi(separate_parameter(parameter));
        value = htoi(parameter);
        default_urlader_config.mtd[4].start = be_lfix(value);
        default_urlader_config.mtd[4].size = be_lfix(size);
    } else if (!strcmp(tag, TAG_MTD_5)) {
        size = htoi(separate_parameter(parameter));
        value = htoi(parameter);
        default_urlader_config.mtd[5].start = be_lfix(value);
        default_urlader_config.mtd[5].size = be_lfix(size);
    } else if (!strcmp(tag, TAG_SDRAM_SIZE)) {
        value = htoi(parameter);
        default_urlader_config.memsize = be_lfix(value);
    } else if (!strcmp(tag, TAG_FLASH_SIZE)) {
        value = htoi(parameter);
        default_urlader_config.flashsize = be_lfix(value);
    } else {
        if (!silent) printf("no fix value\n");
        return FALSE;
    }

    if (!silent) {
        if (size == (-1))
            printf("\nset fix value %s to 0x%x\n", tag, value);
        else
            printf("\nset fix value %s start to 0x%x size to 0x%x\n", tag, value, size);
    }

    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int set_feature_bit(char *tag, char *parameter) {

    int i;

    for (i = 0; low_feature_tags[i].tag; i++) {
        if (!strcmp(tag, low_feature_tags[i].tag)) {
            if (!silent) printf("found low_feature %s ", low_feature_tags[i].tag);
            if (!strcmp(parameter, "on")) {
                if (!silent) printf("on\n");
                default_urlader_config.feature_low |= be_lfix(1 << i);     /*--- bit setzen ---*/
            } else if (!strcmp(parameter, "off")) {
                if (!silent) printf("off\n");
                default_urlader_config.feature_low &= be_lfix(1 << i);     /*--- bit löschen ---*/
            } else {
                fprintf(stderr, "\n[ERROR]: feature %s in unknown state\n", low_feature_tags[i].tag);
            }
            return TRUE;
        }
    }

    for (i = 0; high_feature_tags[i].tag; i++) {
        if (!strcmp(tag, high_feature_tags[i].tag)) {
            if (!silent) printf("found high_feature %s ", high_feature_tags[i].tag);
            if (!strcmp(parameter, "on")) {
                if (!silent) printf("on\n"); 
                default_urlader_config.feature_high |= be_lfix(1 << i);     /*--- bit setzen ---*/
            } else if (!strcmp(parameter, "off")) {
                if (!silent) printf("off\n");
                default_urlader_config.feature_high &= be_lfix(1 << i);     /*--- bit löschen ---*/
            } else {
                fprintf(stderr, "\n[ERROR]: feature %s in unknown state\n", high_feature_tags[i].tag);
            }
            return TRUE;
        }
    }

    return FALSE;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void free_var_data(void) {

    unsigned int i = 0;
    while(i < urlader_var_data.size) {
        free(urlader_var_data.name[i]);
        free(urlader_var_data.value[i]);
        i++;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void free_env_variables (void) {

    int i = 0;
    while (i < urlader_environment.size) {
        free(urlader_environment.environment[i].value);
        free(urlader_environment.environment[i].name);
        i++;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int save_variable_tag(struct _var_data_ *var_parameter, char *name, char *parameter) {

    char *pname, *pparameter;
    unsigned int len;

    pname = malloc(strlen(name)+1);
    pparameter = malloc(strlen(parameter)+1);

    if (!pname || !pparameter)
        return 1;

    len = strlen(name)+1;
    var_parameter->len += len;
    memcpy(pname, name, len);
    
    len = strlen(parameter)+1;
    var_parameter->len += len;
    memcpy(pparameter, parameter, strlen(parameter)+1);

    var_parameter->name[var_parameter->size] = pname;
    var_parameter->value[var_parameter->size] = pparameter;
    var_parameter->size++;

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int write_tag(char *dest, unsigned int *pointer, unsigned int *value, char *tag) {

    unsigned int len;
    unsigned int offset;
    unsigned int phys_offset;

    len = strlen(tag) + 1;
    offset = *value - len; 
    phys_offset = be_lfix(PHYS(offset));
    memcpy(&dest[*pointer], &phys_offset, sizeof(unsigned int));    /*--- den Pointer schreiben ---*/
    memcpy(&dest[offset], tag, len);                                /*--- den Wert schreiben ---*/
    *pointer += sizeof(unsigned int);
    *value -= len;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int write_vartag(char *dest, unsigned int *pointer, char *tag) {

    unsigned int len;

    len = strlen(tag) + 1;
    memcpy(&dest[*pointer], tag, len);
    *pointer += len;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_help(void) {

    printf("\nmake_urlader_config EVA Version: %d Config-Version %d\n", URLADER_VERSION, default_urlader_config.version);

#ifdef WIN32
    printf("(C) Copyright 2006 AVM Date: %s\n", __TIMESTAMP__);
#else
    printf("(C) Copyright 2006 AVM Date: %s Time %s\n", __DATE__, __TIME__);
#endif

    printf("\nerstellt eine binaere Urlader- Configuration,\ndie in den Flash geschrieben wird.\n");
    printf("Die Configurationsdatei darf nicht laenger als %d Bytes sein!\n", URLADER_CONFIG_SIZE);

    printf("\nuse: make_urlader_config -i urlader_config_file.config -o config_file.bin [-options]\n");
    
    printf("    -i                  - Inputfile - ist eine Textdatei\n");
    printf("    -o                  - Outputfile\n\n");
    printf("optionale Parameter:\n");
    printf("    -s                  - silent\n");
    printf("folgende Parameter koennen auch im config_file.in mit angegeben werden:\n");
    printf("    -memory             - Basisadresse der Konfiguration (default = 0x%x)\n", MEMORY);
    printf("    -maca               - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -macb               - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -macwlan            - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -macwlan2           - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -macdsl             - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -usb_board_mac      - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -usb_rndis_mac      - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -bluetooth          - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -reserved           - MAC Adresse Format: xx:xx:xx:xx:xx:xx\n");
    printf("    -firmware_version   - OEM der Fritzbox\n");
    printf("    -hw_revision        - Hardware-Revision\n");
    printf("    -hw_subrevision     - Hardware-SubRevision\n");
    printf("    -tr69               - tr69 Key & Passphrase wird generiert\n");
    printf("    -endian_big         - Konfiguration fuer BigEndian\n");
    printf("    -word_swap_on       - Konfiguration fuer Flash mit word-swap Adressierung\n");

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void SkipSpaces(char **ptr) {
    while((**ptr==' ')||(**ptr=='\t')) (*ptr)++;
}

int islower(char c) {
    return((c>='a')&&(c<='z'));
}        
  
int isupper(char c) {
    return((c>='A')&&(c<='Z'));
}      

int isalpha(char c) {
    return(isupper(c)||islower(c));
}

int isdigit(char c) {
    return((c>='0')&&(c<='9'));
}    

int isxdigit(char c) {

    if (isdigit(c) || ((c>='a')&&(c<='f')) || ((c>='A')&&(c<='F')))  
        return(TRUE);
    else
        return(FALSE);   
}    

unsigned int atox(char *str, unsigned int *num, int base) {

	unsigned int tmp  =  0;
    char    c;
  
    /*--- diesen Sonderfall gilt es zu beachten ---*/
    if (!str || !*str)
        return FALSE;

    SkipSpaces(&str);

    if (!base) {
        if ((str[0] == '0') && ((str[1]&0x5f) == 'X')) {
            base = 16;
            str += 2;
        } else
            base = 10;
    }

    while(*str) {
        c = *str++;
        if ((c == ',') || (c == ' ') || (c == ':'))     /*--- environmentvariablen sind durch ',' getrennt ---*/
            break;
        if (!isxdigit(c))                       /*--- darf nicht sein ---*/
            return FALSE;
        if (isalpha(c) && (base == 16)) {
            c &= 0x5f;
            c -= 'A' - 10;
        } else if (isdigit(c)) {
            c -= '0';
        } else
            return FALSE;
        tmp *= base;
        tmp += c;
    }
    *num = tmp;
    return TRUE;
}

int check_mac_address(char *MacAddr) {

    unsigned int tmp;
    char *p;
    int len,i;

    len = strlen(MacAddr);
    if (len != 17)
        return FALSE;

    p = MacAddr;
    
	for (i = 0; i < 6; i++) {
        if (atox(p, &tmp, 16)) {
            p += 3;
        } else 
            return FALSE;   /*--- keine gültige MAC- Adresse ---*/
	}
    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
 * aus der maca-Adresse wird die serial-number generiert
 * tr69pass wird zufällig erzeugt
 * TR69 serialnumber ist folgendermaßen aufgebaut "00040E-MACA-Adresse" z.B. "00040E-00040E102030405"
 * leider hat die MAC-Adresse folgende Form "00:04:0E:FF:FF:01"
\*------------------------------------------------------------------------------------------*/
int set_tr69_serial(char *maca, char *tr69serial) {

    int i;
    char *p = tr69serial+sizeof(TR69START)-1;
    char *q = maca;

    memcpy(tr69serial, TR69START , sizeof(TR69START));

    for (i=0; i<6; i++) {   /*--- die Ziffern aus der MAC-Adresse in tr69serial kopieren ---*/
        *p++ = *q++;
        *p++ = *q++;
        q++;
    }
    *p = '\0';              /*--- macht sich bei Strings besser ;-) ---*/

#ifdef _DEBUG
    printf("[set_tr69_variable] tr69serial %s\n", tr69serial);
#endif
    return TRUE;

}

/*-------------------------------------------------------------------------------------*\
 * Fixe Länge von 32 Ascii-Hex-Werte
\*-------------------------------------------------------------------------------------*/
int set_tr69_pass(char *tr69pass) {

    unsigned int i;
#ifdef WIN32
    time_t _randtime;

    time(&_randtime);
    srand(_randtime);  
    tr69pass[0] = 0;
#else
    FILE *rand;
    unsigned int a;

    rand = fopen("/dev/random", "r");
    if(rand == NULL) {
        fprintf(stderr, "[set_tr69_pass]: cant open /dev/random\n");
        return FALSE;
    }
#endif

    for( i = 0; i < 12;) {
#ifdef WIN32
        unsigned int a = rand() & 0xFF;
#else
        if (!fread(&a, 1, sizeof(unsigned char), rand)) {
            fprintf(stderr, "[set_tr69_pass]: cant read /dev/random\n");
            return FALSE;
        }
#endif
        /*--- a = [0-9A-Za-z][^lOI] ---*/
        if (((a > 0x2F) && (a < 0x3A)) || ((a > 0x40) && (a < 0x5B)) || ((a > 0x60) && (a < 0x7B))) {
            if ((a != 0x49) && (a != 0x4F) && (a != 0x6C)) {   /*--- l,I und O sind nicht zugelassen ---*/
                sprintf(&tr69pass[i], "%c", a);        
                i++;
            }
        }
    }
#ifdef _DEBUG
    printf("[set_tr69_variable] tr69pass %s\n", tr69pass);
#endif

    return TRUE;
}

/*------------------------------------------------------------------------------------------*\
 * Schreibt die Urlader-Config-Daten im vorgegebenen word-swap-Format in eine Datei
 * config_size muss ein Vielfaches von sizeof(unsigned int) sein.
\*------------------------------------------------------------------------------------------*/
size_t save_config(FILE *out, char *config, size_t config_size, int word_swap) 
{
    unsigned int data, i;
    size_t len = 0;

    if(!word_swap) {
        return fwrite(config, sizeof(unsigned char), config_size, out);
    }

    for(i = 0; i < config_size/sizeof(unsigned int); i++) {
        data = ((( ((unsigned int *)config)[i] >> 16) & 0xFFFF) <<  0) |
               ((( ((unsigned int *)config)[i] >>  0) & 0xFFFF) << 16);
        len += fwrite(&data, sizeof(unsigned char), sizeof(unsigned int)/sizeof(unsigned char), out);
    }
    return len;
}

/*------------------------------------------------------------------------------------------*\
 * Aufbau Urlader_config
 * {
 *  [default_config ]
 *      [version]
 *      [config_emif]
 *      [memsize]
 *      [flashsize]
 *      [systemfrequency]
 *      [cpufrequency]
 *      [mtd]
 *      [feature_bits]
 *      [pvar_data]------------
 *  [environment    ]         |
 *      [pname1]--------      |
 *      [pvalue1]------|      |
 *      [pname2]------||      |
 *      [pvalue2]----|||      |
 *          .       ||||      |
 *          .       ||||      |
 *      [pnamen]----||||      |
 *      [pvaluen]--|||||      |
 *  [var_data     |||||| ]<----
 *                ||||||
 *      [namen]<---|||||
 *      [valuen]<---||||
 *      [value2]<----|||
 *      [name2]<------||
 *      [value1]<------|
 *      [name1]<--------
 * }
 *
\*------------------------------------------------------------------------------------------*/
int main(int argc, char *argv[]) {

    FILE *conf = 0, *out = 0;
    int  j, len, error = 0;
    unsigned int i, mtd_size = 0;
#ifdef _DEBUG
    char *input_file = "config.in";
    char *output_file = "ar7_urlader_config.bin";
#else
    char *input_file = NULL;
    char *output_file = NULL;
#endif
    char line[LINE_LEN];
    char name[LINE_LEN];
    char flag[LINE_LEN];
    char parameter[LINE_LEN];
    char *config = 0;
    char *pline;
    
    /*--- Variablen für tr69 ---*/ 
    char maca[32];
    int  tr69 = 0;
    char tr69serial[32];
    char tr69pass[32];

    unsigned int pointer, value;
    struct _var_data_       var_data;
    struct _urlader_config_ *default_config;

    maca[0] = 0;
    memset(&var_data, 0, sizeof(struct _var_data_));

#ifndef _DEBUG
    if (argc == 1) {
        print_help();
        return ERR_HELP;
    }
#endif

    for( j = 1 ; j < argc ; j++) {
        if(argv[j][0] == '-') {
            switch(argv[j][1]) {
                case 'b':
                    if (!strcmp(&argv[j][1], "bluetooth")) {
                        memcpy(name, &argv[j][1], strlen(&argv[j][1])+1);
                        if (check_mac_address(argv[++j])) {
                            save_variable_tag(&var_data, name, argv[j]);
                        } else {
                            fprintf(stderr, "[%s]: ERROR: %s mac-address\n", argv[0], name);
                            return -ERR_WRONG_MAC_ADDRESS;
                        }
                    }
                    break;
                case 'f':
                    if (!strcmp(&argv[j][1], "firmware_version")) {
                        save_variable_tag(&var_data, "firmware_version", argv[++j]);
                    }
                    break;
                case 'h':
                    if (!strcmp(&argv[j][1], "hw_revision")) {
                        save_variable_tag(&var_data, "HWRevision", argv[++j]);
                    } else if (!strcmp(&argv[j][1], "hw_subrevision")) {
                        save_variable_tag(&var_data, "HWSubRevision", argv[++j]);
                    } else {
                        print_help();
                        return 0;
                    }
                    break;
                case 'i': /*--- input file ---*/
                    input_file = argv[++j];
                    break;
                case 'o': /*--- output file ---*/
                    output_file = argv[++j];
                    break;
                case 'm':
                    if (!strcmp(&argv[j][1], "memory")) {
                        config_memory_address = htoi(argv[++j]);
                    }
                    if (!strcmp(&argv[j][1], "maca")) {     /*--- maca zwischenspeichern für tr69 ---*/
                        memcpy(maca, argv[j+1], strlen(argv[j+1])+1);
                    }
                    if (!strcmp(&argv[j][1], "maca") || 
                        !strcmp(&argv[j][1], "macb") ||
                        !strcmp(&argv[j][1], "macwlan") ||
                        !strcmp(&argv[j][1], "macwlan2") ||
                        !strcmp(&argv[j][1], "macdsl") ) {
                        memcpy(name, &argv[j][1], strlen(&argv[j][1])+1);
                        if (check_mac_address(argv[++j])) {
                            save_variable_tag(&var_data, name, argv[j]);
                        } else {
                            fprintf(stderr, "[%s]: ERROR: %s mac-address\n", argv[0], name);
                            return -ERR_WRONG_MAC_ADDRESS;
                        }
                    }
                    break;
                case 'r':
                    if (!strcmp(&argv[j][1], "reserved")) {
                        memcpy(name, &argv[j][1], strlen(&argv[j][1])+1);
                        if (check_mac_address(argv[++j])) {
                            save_variable_tag(&var_data, name, argv[j]);
                        } else {
                            fprintf(stderr, "[%s]: ERROR: %s mac-address\n", argv[0], name);
                            return -ERR_WRONG_MAC_ADDRESS;
                        }
                    }
                    break;
                case 's':
                    if (argv[j][2] == '1')
                        silent = 1;
                    else
                        silent = 2;
                    break;
                case 't':
                    if (!strcmp(&argv[j][1], "tr69")) {
                        tr69 = TRUE;
                    }
                    break;
                case 'u':
                    if (!strcmp(&argv[j][1], "usb_board_mac") || !strcmp(&argv[j][1], "usb_rndis_mac")) {
                        memcpy(name, &argv[j][1], strlen(&argv[j][1])+1);
                        if (check_mac_address(argv[++j])) {
                            save_variable_tag(&var_data, name, argv[j]);
                        } else {
                            fprintf(stderr, "[%s]: ERROR: %s mac-address\n", argv[0], name);
                            return -ERR_WRONG_MAC_ADDRESS;
                        }
                    }
                    break;
                case 'e':
                    if (!strcmp(&argv[j][1], "endian_big")) {
                        bigEndian = 1;
                    }
                    break;
                case 'w':
                    if (!strcmp(&argv[j][1], "word_swap_on")) {
                        wordSwap = 1;
                    }
                    break;
            }
        }
    }

    /*--- printf("[%s]: input %s output %s\n", argv[0], input_file, output_file); ---*/

    default_urlader_config.version = be_lfix(URLADER_CONFIG_VERSION);     /*--- z.Z. 2 ---*/
    default_urlader_config.systemfrequency = 0;     /*--- wird von allen Urladern neu gesetzt ---*/
    default_urlader_config.cpufrequency = 0;        /*--- wird von allen Urladern neu gesetzt ---*/
    default_urlader_config.feature_low = be_lfix(FEATURE_INIT);
    default_urlader_config.feature_high = 0;

    conf = fopen(input_file, "r");
    if(conf == NULL) {
        fprintf(stderr, "[%s]: cant open input file %s\n", argv[0], input_file);
        return -ERR_CONF_FILE;
    }

    config = (char *)malloc(URLADER_CONFIG_SIZE);
    if (!config) {
        error = -ERR_NO_MEMORY;
        goto exit;
    }
 
    memset(config, 0xff, URLADER_CONFIG_SIZE);

    pointer = sizeof(struct _urlader_config_);  /*--- an den anfang - hier werden die Pointer geschrieben ---*/
    value = URLADER_CONFIG_SIZE;                /*--- ans ende - hier werden die Werte geschrieben ---*/

    while (fgets(line, LINE_LEN, conf)) {       /*--- zeilenweises lesen des config_files ---*/
        
#ifdef _DEBUG_READ
        printf("[read] %s", line);
#endif
        
        if (line[0] == TAG_COMMENT)     /* ist erstes Zeichen '#' können wir die nächste Zeile lesen */
            continue;
        
        pline = copy_tag(name, line);   /*--- zuerst tag-namen suchen ---*/
        if (!pline)
            continue;       /* wir haben nichts gefunden - nächste Zeile */

        pline = copy_tag(flag, &line[pline - line]);    /*--- dann flag fürs tag suchen ---*/
        if (!pline) {
            fprintf(stderr, "[%s]: ERROR: no flag found for %s\n", argv[0], name);
            error = -ERR_CONF_FILE;
            goto exit;
        }

        /*--- feature-bit hat nur "on" oder "off" als flag - erster Versuch ---*/
        if (silent == 1) printf("name %s flag %s\n", name, flag);    
        if (!strcmp(flag, "on") || !strcmp(flag, "off")) {
            if (set_feature_bit(name, flag)) {
                continue;
            }
        }

        /*--- nun bleiben nur noch feste bzw. variable Environmentwerte, die haben einen zusätzlichen Parameter ---*/
        pline = copy_parameter(parameter, &line[pline - line]);
        if (!pline || !parameter || !*parameter) {
            /*--- feste configwerte haben eine Zahl als flag - zweiter Versuch ---*/
            if (set_fix_config(name, flag)) {
                continue;
            }
        }
        
        /*--- wir haben einen Namen und einen Parameter ---*/
        if (!strcmp(flag, "overwrite")) {
            if (!silent) printf("\noverwrite %s %s\n", name, parameter);
            write_tag(config, &pointer, &value, parameter);
            write_tag(config, &pointer, &value, name);
        } else if (!strcmp(flag, "once")) {
            if (save_variable_tag(&var_data, name, parameter)) {
                fprintf(stderr, "[%s]: ERROR: no Memory in save_variable_tag\n", argv[0]);
                error = -ERR_NO_MEMORY;
                goto exit;
            }
        } else {
                fprintf(stderr, "[%s]: ERROR: keinen Parameter für %s gefunden", argv[0], name);
                error = -ERR_SET_ENV_VARIABLE;
                goto exit;
        }
    }

    /*--- tr69-serial & tr69-passphrase schreiben ---*/
    if (tr69) {
        if (maca[0]) {
            /*--- tr69_key ---*/
            set_tr69_serial(maca, tr69serial);
            write_tag(config, &pointer, &value, tr69serial);        /*--- erst der Parameter ---*/
            write_tag(config, &pointer, &value, TR69SERIAL);        /*--- dann der Name ---*/
            /*--- tr69_pass ---*/
            if (set_tr69_pass(tr69pass)) {
                write_tag(config, &pointer, &value, tr69pass);          /*--- erst der Parameter ---*/
                write_tag(config, &pointer, &value, TR69PASSPHRASE);    /*--- dann der Name ---*/
            } else {
                fprintf(stderr, "[%s]: ERROR: TR69 - no maca Address\n", argv[0]);
                error = -ERR_TR69;
                goto exit;
            }
        } else {
            fprintf(stderr, "[%s]: ERROR: TR69 - no maca Address\n", argv[0]);
            error = -ERR_TR69;
            goto exit;
        }
    }

#if 0
    /*--- ein Gültigkeitstest der mtd's ---*/
    for (i = 0; i < 5; i++) {
        mtd_size += be_lfix(default_urlader_config.mtd[i].size);
    }

    if (mtd_size > be_lfix(default_urlader_config.flashsize)) {
        fprintf(stderr, "[%s]: ERROR: falsche Flashsize 0x%x oder flasche mtd-size 0x%x!\n", argv[0], be_lfix(default_urlader_config.flashsize), mtd_size);
        error = -ERR_FLASH_SIZE;
        goto exit;
    }
#endif

    /*--- nun noch das ende der Environmentvariablen mit '0' markieren ---*/
    memset(&config[pointer], 0, sizeof(unsigned int));
    pointer += sizeof(unsigned int);
    memset(&config[pointer], 0, sizeof(unsigned int));
    pointer += sizeof(unsigned int);

    /*--- die festen Configwerte aus default_urlader_config in config kopieren ---*/
    memcpy(config, &default_urlader_config, sizeof(struct _urlader_config_));
    
    default_config = (struct _urlader_config_ *)config;

    /*--- wir wissen jetzt wohin die var_data geschrieben werden sollen ---*/
    default_config->var_data = be_lfix(PHYS(pointer)); 

    if (!silent) printf("available memory for variable data %d\n", (value - pointer));
    if ((value - pointer) > var_data.len) {     /*--- ist noch genügend platz da ---*/
        if (var_data.size) {
            if (!silent) printf("variable Parameter %d\n", var_data.size);
            for (i=0; i<var_data.size; i++) {
                write_vartag(config, &pointer, var_data.name[i]);
                write_vartag(config, &pointer, var_data.value[i]);
            }
        }
    } else {
        fprintf(stderr, "[%s]: ERROR: no Memory available %d need %d\n", argv[0], (value - pointer), var_data.len);
        error = -ERR_NO_MEMORY;
        goto exit;
    }

    if (!silent) printf("free memory %d\n", (value - pointer));
 
    /*--- nun noch die Configuration in eine Datei schreiben ---*/
    out = fopen(output_file, "wb");
    if (out) {
        len = save_config(out, config, URLADER_CONFIG_SIZE, wordSwap);
        if (!silent) printf("[write_config%s] len %d\n", (wordSwap ? " word-swapped" : ""), len);
        if (len != URLADER_CONFIG_SIZE) {
            error = -ERR_WRITE_CONFIG;
        }
    } else { 
        error = -ERR_OUTPUT_FILE;
    }

exit:

    if (out)
        fclose(out);
    if (conf)    
        fclose(conf);
    if (config)
        free(config);
    free_var_data();

    if (tr69)
        fprintf(stdout, "%s\n", tr69pass);

    return error;
    
}
