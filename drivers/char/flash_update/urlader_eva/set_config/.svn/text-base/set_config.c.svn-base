/*------------------------------------------------------------------------------------------*\
 * erstellt eine Urladerconfiguration aus einer Configdatei
 * die Werte der Urladerconfiguration werden entsprechend der Configdatei aus der
 * Configdatei oder dem TFFS der Box ausgelesen, die Basis der Urladerconfiguration wird
 * direkt aus dem Urlader gelesen
\*------------------------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "../include/urlader_config.h"
#include "../tools/urlader_config/include/tags.h"
#include "urlader_config_errors.h"
#include "../include/ur8.h"

#define MAX_URLADER_SIZE    128*1024
#define MAX_ENV_SIZE        16*1024

#define FALSE   0
#define TRUE    1

#define LINE_LEN            256
#define MAX_ENV_ENTRIES     64

#define PHYS(a)     ((a) + FLASH_BASE_ADDRESS + URLADER_CONFIG_BASE)

/*--- #define _DEBUG_READ ---*/

#if    !defined(CONFIG_MIPS_AR7) \
    && !defined(CONFIG_MIPS_UR8) \
    && !defined(CONFIG_MIPS_IKANOS) \
    && !defined(CONFIG_MIPS_AR9) \
    && !defined(CONFIG_MIPS_VR9) \
    && !defined(CONFIG_MIPS_AR7242) \
    && !defined(CONFIG_MIPS_AR9344) \
    && !defined(ARM926) \
    && !defined(ARM946e) \
    && !defined(ARM1176)
#error "no CPU defined"
#endif

static unsigned int silent = TRUE;
static char *p_env;

struct _var_data_ {
    unsigned int size;
    unsigned int len;
    char *name[MAX_ENV_ENTRIES];
    char *value[MAX_ENV_ENTRIES];
} urlader_var_data;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int be_lfix(unsigned int i) {
#if defined(BIG_ENDIAN)
        return (((i >> 24) & 0xFF) <<  0) |
               (((i >> 16) & 0xFF) <<  8) |
               (((i >>  8) & 0xFF) << 16) |
               (((i >>  0) & 0xFF) << 24);
#else
        return i;
#endif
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
char *copy_tag(char *dest, char *src) {

    char *psrc  = src;
    char *pdest = dest;

    while(psrc && *psrc && ((*psrc == ' ') || (*psrc == '\t'))) /* skip spaces */
        psrc++;
    
    while(psrc && *psrc && (*psrc != ' ') && (*psrc != '\t') && (*psrc != '\n') && (*psrc != '\r'))
        *pdest++ = *psrc++;
        
    *pdest = 0;

    if (!silent && *dest) printf("[copy_tag] \"%s\" \n", dest);

    if (psrc == src)
        return FALSE;

    return psrc;
        
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *copy_parameter(char *dest, char *src) {

    char *psrc  = src;
    char *pdest = dest;

    while(psrc && *psrc && ((*psrc == ' ') || (*psrc == '\t')))  /*--- skip spaces ---*/
        psrc++;

    while(psrc && *psrc && (*psrc != '\t') && (*psrc != '\n') && (*psrc != '\r')) /*--- copy all chars, include spaces ---*/
        *pdest++ = *psrc++;

    *pdest-- = 0; /*--- terminate string ---*/

    while ((*pdest == ' ') || (*pdest == '\t')) /*--- remove tailing spaces ---*/
        pdest--;

    *(++pdest) = 0;

    if (!silent) printf("[copy_parameter] \"%s\" ", dest);

    if ((psrc == src) || (!*psrc))
        return FALSE;

    return psrc;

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
 * zuerst die Adresse der Tabelle laden in der alle nötigen Werte gespeichert sind,
 * um an die defaultconfig zu gelangen
\*------------------------------------------------------------------------------------------*/
int copy_default_config(char *config, char *urlader) {

    struct _config_tab_ {
        unsigned int version;
        unsigned int default_config;
        unsigned int end_flash;
        unsigned int ram_start;
        unsigned int load_header_offset;
    };

    struct _config_tab_ *config_tab;
    unsigned int *tab_off;
    unsigned int conf_off;

    tab_off = (unsigned int *)&urlader[URLADER_CONFIG_BASE + URLADER_CONFIG_SIZE];
    /*--- printf("tab_off 0x%x\n", *tab_off); ---*/
    if (*tab_off && (*tab_off != (unsigned int)(-1)) && (*tab_off & 0xFFFF)) { 
#if defined(ARM926) || defined(ARM1176)
        config_tab = (struct _config_tab_ *)&urlader[(*tab_off - URLADER_START_ADDR) & 0xFFFF];
#else
        config_tab = (struct _config_tab_ *)&urlader[*tab_off & 0xFFFF];
#endif
        switch (config_tab->version) {
            case 1:
                /*--- printf("config_tab->version 0x%x\n0x%x 0x%x 0x%x\n", config_tab->version, config_tab->default_config,config_tab->end_flash,config_tab->ram_start); ---*/
                conf_off = (config_tab->default_config & 0xFFFF) - (config_tab->ram_start & 0xFFFF) + (config_tab->end_flash & 0xFFFF); 
                /*--- printf("[Adresse Default_config 0x%x\n", conf_off); ---*/
                memcpy(config, &urlader[conf_off], sizeof(struct _urlader_config_));
                /*--- print_config(config); ---*/
                return 0;
            case 2:
                /*--- printf("config_tab->version 0x%x\n0x%x 0x%x 0x%x\n", config_tab->version, config_tab->default_config,config_tab->end_flash,config_tab->ram_start); ---*/
                conf_off = (config_tab->default_config & 0xFFFF) - (config_tab->ram_start & 0xFFFF) + (config_tab->load_header_offset); 
                /*--- printf("[Adresse Default_config 0x%x\n", conf_off); ---*/
                memcpy(config, &urlader[conf_off], sizeof(struct _urlader_config_));
                /*--- print_config(config); ---*/
                return 0;
            default:
                break;
        }
    }
    printf("ERROR: found no Defaultconfig\n");
    return -ERR_READ_DEFAULT;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int config_empty(char *config, int offset, int size) {

    unsigned int i = size;
    unsigned char *p = (unsigned char *)&config[offset];

    if (!silent) printf("[config_empty] offset 0x%x size %d\n", offset, size);
    while (i--) {
        if (*p++ != 0xFF) {
            printf("ERROR: Config not empty\n");
            return -ERR_CONFIG_NOT_EMPTY;
        }
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * um die DECT- und WLAN-conifg getrennt schreiben zu können muss der Flash-Bereich nach
 * einer bereits vorhandenen Konfig durchstöbert werden
 * wenn DECT geschrieben werden soll, dürfen keine DECT-Calwerte im Flash sein 
 * das gleiche gilt für WLAN und den Rest
\*------------------------------------------------------------------------------------------*/
int config_II_empty(enum wlan_dect_type type, char *config, int offset, int size) {

    unsigned int i = size;
    unsigned int config_offset = 0;
    unsigned char *p = (unsigned char *)&config[offset];
    struct wlan_dect_config *pconfig;

    if (!silent) printf("[config_II_empty] offset 0x%x size %d\n", offset, size);
    while (i--) {
        if (*p != 0xFF) {
            if (!silent) printf("[config_II_empty] Config not empty\n");
            pconfig = (struct wlan_dect_config *)p;
            /*--- printf("Version %d Type %d len %d 0x%x\n", pconfig->Version, pconfig->Type, pconfig->Len, pconfig->Len); ---*/
            if (pconfig->Version != URLADER_CONFIG_II_VERSION) {
                printf("ERROR: Config_II not empty unknown Version\n");
                return -ERR_CONFIG_NOT_EMPTY;
            } else if (pconfig->Type == type) {
                printf("ERROR: Config_II not empty - this Type of Config exists\n");
                return -ERR_CONFIG_NOT_EMPTY;
            } else if ((pconfig->Len + sizeof(struct wlan_dect_config)) > URLADER_CONFIG_II_SIZE) {
                printf("ERROR: Config_II not empty\n");
                return -ERR_CONFIG_NOT_EMPTY;
            } else {
                p += pconfig->Len + sizeof(struct wlan_dect_config);
                config_offset += pconfig->Len + sizeof(struct wlan_dect_config);
            }
        } else {
            p++;
        }
    }
    return config_offset;

}

/*------------------------------------------------------------------------------------------*\
 * liest die Konfiguration aus dem File "file_name" vergleicht die maximale Größe und
 * schreibt die Konfiguration in config ab dem config_offset - Funktioniert sowohl für 
 * DECT als auch für WLAN
\*------------------------------------------------------------------------------------------*/
int read_extra_config(enum wlan_dect_type type, char *file_name, char *config, int config_offset, int max_size) {

    int len;
    FILE *file;
    struct stat properties;
    struct wlan_dect_config tmp_config;

    if (file_name) {
        if (!stat(file_name, &properties)) {
            if (!silent) printf("[read_extra_config] size %d\n", (int)properties.st_size);
            if (properties.st_size < max_size) {
                file = fopen(file_name, "rb");
                if (file) {
                    len = fread(config + config_offset + sizeof(struct wlan_dect_config), sizeof(char), properties.st_size, file);
                    if (!silent) printf("[read_extra_config] read len %d\n", len);
                    if (len == properties.st_size) {
                        tmp_config.Version = URLADER_CONFIG_II_VERSION;
                        tmp_config.Type = type;
                        tmp_config.Len = len;
                        memcpy(config + config_offset, &tmp_config,  sizeof(struct wlan_dect_config));
                        fclose(file);
                        return len + sizeof(struct wlan_dect_config);
                    }
                }
                printf("ERROR: open %s failed\n", file_name);
            }
            printf("ERROR: Configfile size missmatch %d - %d\n", max_size, (int)properties.st_size);
        }
        printf("ERROR: Configfile properties\n");
    }
    return -ERR_READ_CONFIG;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int read_file_2_buffer(char *file_name, char *buffer, int size, int min_size) {

    FILE *file;
    int len = 0;

    file = fopen(file_name, "r");
    if (file) {
        len = fread(buffer, sizeof(char), size, file);
        if (len > 0) {
            if (min_size && (len != min_size))
               goto exit; 
            fclose(file);
            return 0;
        }
    }
    
exit:
    printf("ERROR: reading file %s len %d", file_name, len);
    return -ERR_ENV_FILE;
 
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int write_config(char *config, char *file, int offset, int config_size) {

    unsigned int len;
    int error = -ERR_WRITE_CONFIG;
    FILE *mtd2;

    if (!silent) printf("[write_config] file %s offset 0x%x config_size %d\n", file, offset, config_size);
    mtd2 = fopen(file, "w");
    if (mtd2) {
        if (!fseek(mtd2, offset, SEEK_SET)) {
            len = fwrite(config, sizeof(unsigned char), config_size, mtd2);
            if (!silent) printf("[write_config] len %d\n", len);
            if (len == config_size) {
                error = 0;
            }
        }
        fclose(mtd2);
    }
    if (!error)
        printf("[write_config] ERROR: %d\n", error);
    return error;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int get_env_line(char *line, int len, char *buffer) {

    char *pdest = line;
    int index = 0;

    while (*p_env && (*p_env != '\r') && (*p_env != '\n') && (index < len)) {
        index++;
        *pdest++ = *p_env++;
    }
    
    while ((*p_env == '\r') || (*p_env == '\n')) {   /*--- auch das Zeilenende kopieren ---*/
        index++;
        *pdest++ = *p_env++;
    }

    *(pdest) = 0;         /*--- terminate string ---*/
    
    return index;
    
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int seek(char *buffer, unsigned int offset, int whence) {

    if (whence == SEEK_SET) {
        if (offset < MAX_ENV_SIZE) {
            p_env = &buffer[offset];
            return 0;
        }
    } 
    return -1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int search_env(char *env, char *parameter, char *name) {

    char line[LINE_LEN];
    char search_name[LINE_LEN];
    char *pline;

    if (!silent) printf("\n[search_env] %s\n", name);
    seek(env, 0, SEEK_SET);
    while (get_env_line(line, LINE_LEN, env)) {
        if (line[0] == TAG_COMMENT)
            continue;
    
        if (!silent) printf("<line> %s", line);
        pline = copy_tag(search_name, line);
        if (!pline)
            continue;           /* wir haben kein tag gefunden - nächste Zeile */

        if (!strcmp(name, search_name)) {                   /*--- wir haben einen Eintrag ---*/
            copy_parameter(parameter, &line[pline - line]); /*--- wir haben den richtigen Eintrag ---*/
            if (!silent) printf("{found parameter %s}\n", parameter);
            return 0;
        } else
            continue;           /*--- nächster Versuch ---*/
    }
    parameter = 0;
    return 1;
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
    phys_offset = PHYS(offset);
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
int build_urlader_config(char *config_file_name, char *config_buffer, char *env) {

    FILE *config_file = 0;
    unsigned int pointer, value;
    int i,error = 0;

    char line[LINE_LEN];
    char name[LINE_LEN];
    char flag[LINE_LEN];
    char parameter[LINE_LEN];
    char *pline;
    struct _var_data_   var_data;
    struct _urlader_config_ *default_config;

    memset(&var_data, 0, sizeof(struct _var_data_));

    config_file = fopen(config_file_name, "r");
    if (!config_file) {
        printf("ERROR: open config_file %s\n", config_file_name);
        return -ERR_CONF_FILE;
    }

    pointer = sizeof(struct _urlader_config_);  /*--- an den anfang - hier werden die Pointer geschrieben ---*/
    value = URLADER_CONFIG_SIZE;                /*--- ans ende - hier werden die Werte geschrieben ---*/

    if (!silent) printf("go\n");
    while (fgets(line, LINE_LEN, config_file)) {       /*--- zeilenweises lesen des config_files ---*/
        
#ifdef _DEBUG_READ
        printf("[read] %s", line);
#endif
        
        if (line[0] == TAG_COMMENT)     /* ist erstes Zeichen '#' können wir die nächste Zeile lesen */
            continue;
        
        pline = copy_tag(name, line);                               /*--- 1. name einlesen ---*/
        if (!pline)
            continue;       /* wir haben kein tag gefunden - nächste Zeile */

        pline = copy_tag(flag, &line[pline - line]);                /*--- 2. flag einlesen ---*/
        if (!pline) {
            printf("ERROR: no flag found for %s\n", name);
            error = -ERR_CONF_FILE;
            goto exit;
        }

        pline = copy_parameter(parameter, &line[pline - line]);     /*--- 3. parameter in config-datei suchen ---*/
        if (!pline || !*parameter) {
            search_env(env, parameter, name);                       /*--- 4. parameter im Environment suchen ---*/
            if (!*parameter) {                                      /*--- nichts gefunden - Fehler ---*/
                printf("ERROR: keinen Parameter für %s gefunden", name);
                error = -ERR_SET_ENV_VARIABLE;
                goto exit;
            }
        }
        
        /*--- wir haben einen Namen und einen Parameter ---*/
        if (!strcmp(flag, "overwrite")) {                           /*--- 5. entsprechend dem Flag Werte merken ---*/
            write_tag(config_buffer, &pointer, &value, parameter);
            write_tag(config_buffer, &pointer, &value, name);
        } else if (save_variable_tag(&var_data, name, parameter)) {
            if (!silent) printf("ERROR: no Memory in save_variable_tag\n");
            error = -ERR_NO_MEMORY;
            goto exit;
        }
    }

    /*--- nun noch das ende der Environmentvariablen eintragen ---*/
    memset(&config_buffer[pointer], 0, sizeof(unsigned int));
    pointer += sizeof(unsigned int);
    memset(&config_buffer[pointer], 0, sizeof(unsigned int));
    pointer += sizeof(unsigned int);
    
    default_config = (struct _urlader_config_ *)config_buffer;
    default_config->var_data = PHYS(pointer); /*--- wir wissen jetzt wohin die var_data geschrieben werden sollen ---*/

    if (!silent) printf("available memory %d\n", (value - pointer));
    if ((value - pointer) > var_data.len) {     /*--- ist noch genügend platz da ---*/
        if (var_data.size) {
            if (!silent) printf("variable Parameter %d\n", var_data.size);
            for (i=0; i<var_data.size; i++) {
                write_vartag(config_buffer, &pointer, var_data.name[i]);
                write_vartag(config_buffer, &pointer, var_data.value[i]);
            }
        }
    } else {
        printf("no Memory available %d need %d\n", (value - pointer), var_data.len);
        error = -ERR_NO_MEMORY;
        goto exit;
    }

exit:
    
    if (config_file)    
        fclose(config_file);
    return error;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void printhelp(char *program) {
    printf("\n%s [options] Version 1.%s ConfigSize %d\n"
           "\t-env          environment\n"
           "\t-dect         dect_cal-file\n"
           "\t-docsis       docsis_cal-file\n"
           "\t-i            configfile\n"
           "\t-urlader      urladerfile\n"
           "\t-w            wlan_cal-file\n"
           "\t-w2           wlan_cal2-file\n" 
           "\t-zertifikate  zertifikate-file\n", program, SET_CONFIG_VERSION, URLADER_CONFIG_II_SIZE);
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
 * die environment-daten lesen wir aus dem /proc- Filesystem, hier muss der gesamte Inhalt
 * mit einem Mal ausgelesen werden, nicht Zeilenweise.
 *
 * Aufbau der config-Datei
 * name     tag         parameter
 * maca     once        00:04:0e:00:00:01 - der parameter wird aus der Configdatei genommen, aber nur gesetzt
 *                                          wenn er nicht vorhanden ist 
 * macb     overwrite                     - der Parameter wird aus dem Environment gelesen und immer überschrieben
 *                                          sobald er von der Vorgabe abweicht - unveränderlich
\*------------------------------------------------------------------------------------------*/
int main(int argc, char *argv[], char *envp[]) {

    int i, error = 0;

    /*--- file_names ---*/
    char *config_file = 0;
    char *env_file = "/proc/sys/dev/adam2/environment";
    char *urlader_file = 0;
    char *wlan_file = 0;
    char *wlan_file2 = 0;
    char *dect_file = 0;
    char *docsis_file = 0;
    char *zertifikate_file = 0;

    /*--- buffer ---*/
    char *env = 0;                  /*--- hier einen 16kB großen Buffer anlegen ---*/
    char *config = 0;
    char *extra_config = 0;
    char *urlader = 0;
    int  len, offset = 0, extra_config_len = 0;

    if (argc == 1) {
        printhelp(argv[0]);
        return 0;
    }
    
    for( i = 1 ; i < argc ; i++) {
        if(argv[i][0] == '-') {
            switch(argv[i][1]) {
                case 'i': /*--- input file ---*/
                    config_file = argv[++i];
                    break;
                case 'e': /*--- env file ---*/
                    env_file = argv[++i];
                    break;
                case 'u': /*--- urlader file ---*/
                    urlader_file = argv[++i];
                    break;
                case 'l': /*--- weitere Ausgaben ---*/
                    silent = FALSE;
                    break;
                case 'd': /*--- dect_cal ---*/
                    if (argv[i][2] == 'o')
                        docsis_file = argv[++i];
                    else
                        dect_file = argv[++i];
                    break;
                case 'w': /*--- wlan_cal ---*/
                    if (argv[i][2] == '2')
                        wlan_file2 = argv[++i];
                    else
                        wlan_file = argv[++i];
                    break;
                case 'z':
                    zertifikate_file = argv[++i];
                    break;
                case 'h':
                    printhelp(argv[0]);
                    exit(0);
            }
        }
    }
    
    p_env = env = (char *)malloc(MAX_ENV_SIZE);
    if (!env) {
        error = -ERR_NO_MEMORY;
        goto exit;
    }

    urlader = (char *)malloc(MAX_URLADER_SIZE);
    if (!urlader) {
        error = -ERR_NO_MEMORY;
        goto exit;
    }
   
    config = (char *)malloc(URLADER_CONFIG_SIZE);
    if (!config) {
        error = -ERR_NO_MEMORY;
        goto exit;
    }

    extra_config = (char *)malloc(URLADER_CONFIG_II_SIZE);
    if (!extra_config) {
        error = -ERR_NO_MEMORY;
        goto exit;
    }
         
    memset(env, 0, MAX_ENV_SIZE);
    memset(urlader, 0xff, MAX_URLADER_SIZE);
    memset(config, 0xff, URLADER_CONFIG_SIZE);
    memset(extra_config, 0xff, URLADER_CONFIG_II_SIZE);

    if (urlader_file) {
        error = read_file_2_buffer(urlader_file, urlader, MAX_URLADER_SIZE, MAX_URLADER_SIZE);
        if (error)
            goto exit;
    }

    if (config_file) {
        error = config_empty(urlader, URLADER_CONFIG_BASE, URLADER_CONFIG_SIZE);
        if (!error) {
            error = copy_default_config(config, urlader);
            if (!error) {
                error = read_file_2_buffer(env_file, env, MAX_ENV_SIZE, 0);
                if (!error) {
                    error = build_urlader_config(config_file, config, env); /*--- die Urladerconfig zusammenbauen ---*/

                }
            }
        }
    }
    if (error)
        goto exit;
   
    /*------------------------------------------------------------------------------------------*\
     * die DECT- und WLAN-Config werden hintereinander in den Buffer extra_config kopiert, 
     * extra_config_len zeigt die entsprechende Position an
     *
     * set_config kann mehrmals aufgerufen werden - offset zeigt auf den Anfang des leeren Flashs
    \*------------------------------------------------------------------------------------------*/
    if (wlan_file) {
        len = read_extra_config(WLAN, wlan_file, extra_config, extra_config_len, URLADER_CONFIG_II_SIZE - extra_config_len);     
        if (len > 0) {
            extra_config_len += len;
        } else {
            error = -ERR_CONFIG_FORMAT;
            goto exit;
        }
    }
    if (wlan_file2) {
        len = read_extra_config(WLAN2, wlan_file2, extra_config, extra_config_len, URLADER_CONFIG_II_SIZE - extra_config_len);     
        if (len > 0) {
            extra_config_len += len;
        } else {
            error = -ERR_CONFIG_FORMAT;
            goto exit;
        }
    }
    if (dect_file) {
        len = read_extra_config(DECT, dect_file, extra_config, extra_config_len, URLADER_CONFIG_II_SIZE - extra_config_len);     
        if (len > 0) {
            extra_config_len += len;
        } else {
            error = -ERR_CONFIG_FORMAT;
            goto exit;
        }
    }
    if (docsis_file) {
        len = read_extra_config(DOCSIS, docsis_file, extra_config, extra_config_len, URLADER_CONFIG_II_SIZE - extra_config_len);     
        if (len > 0) {
            extra_config_len += len;
        } else {
            error = -ERR_CONFIG_FORMAT;
            goto exit;
        }
    }

    if (zertifikate_file) {
        len = read_extra_config(ZERTIFIKATE, zertifikate_file, extra_config, extra_config_len, URLADER_CONFIG_II_SIZE - extra_config_len);     
        if (len > 0) {
            extra_config_len += len;
        } else {
            error = -ERR_CONFIG_FORMAT;
            goto exit;
        }
    }


    if (wlan_file || wlan_file2 || dect_file || docsis_file || zertifikate_file) {           /*--- soll überhaupt DECT oder WLAN geschrieben werden ---*/

        if (wlan_file) {
            offset = config_II_empty(WLAN, urlader, URLADER_CONFIG_II_BASE, extra_config_len);
            if (offset < 0) {
                error = offset;
                goto exit;
            } 
        }
        if (wlan_file2) {
            offset = config_II_empty(WLAN2, urlader, URLADER_CONFIG_II_BASE, extra_config_len);
            if (offset < 0) {
                error = offset;
                goto exit;
            } 
        }
        if (dect_file) {
            offset = config_II_empty(DECT, urlader, URLADER_CONFIG_II_BASE, extra_config_len);
            if (offset < 0) {
                error = offset;
                goto exit;
            } 
        }
        if (docsis_file) {
            offset = config_II_empty(DOCSIS, urlader, URLADER_CONFIG_II_BASE, extra_config_len);
            if (offset < 0) {
                error = offset;
                goto exit;
            } 
        }
        if (zertifikate_file) {
            offset = config_II_empty(ZERTIFIKATE, urlader, URLADER_CONFIG_II_BASE, extra_config_len);
            if (offset < 0) {
                error = offset;
                goto exit;
            } 
        }

        /*--- zum Schluß die WLAN- und DECT-Cal Daten in den Extrabereich schreiben - nur beim UR8 ---*/
        if (!silent && wlan_file) printf("write %s to %s\n", wlan_file, urlader_file);
        if (!silent && wlan_file2) printf("write %s to %s\n", wlan_file2, urlader_file);
        if (!silent && dect_file) printf("write %s to %s\n", dect_file, urlader_file);
        if (!silent && docsis_file) printf("write %s to %s\n", docsis_file, urlader_file);
        if (!silent && zertifikate_file) printf("write %s to %s\n", zertifikate_file, urlader_file);
        error = write_config(extra_config, urlader_file, URLADER_CONFIG_II_BASE + offset, extra_config_len);
        if (error) {
            goto exit;
        }
    }

    /*------------------------------------------------------------------------------------------*\
     * zum Schluß wird die Urladerconfig in den Flash geschrieben
     * wir schreiben entweder alles oder nichts! Wenn wir hier angekommen sind, ist alles
     * geprüft, gelesen, kopiert. Es sollte also nichts mehr schief gehen
    \*------------------------------------------------------------------------------------------*/
    if (config_file) {
        if (!silent) printf("write to %s\n", urlader_file);
        error = write_config(config, urlader_file, URLADER_CONFIG_BASE, URLADER_CONFIG_SIZE);
        if (error)
            goto exit;
    }

exit:

    if (urlader)
        free(urlader);
    if (env)
        free(env);
    if (config)
        free(config);
    if (extra_config)
        free(extra_config);

    free_var_data();

    return error;
}
