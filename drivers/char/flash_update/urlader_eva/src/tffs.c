/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "env.h"
#include "flash16.h"
#include "hw.h"
#include "support.h"
#include "sio.h"
#include "shell.h"
#include "memory.h"
#include "ar7.h"

#include "urlader_config.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define CONFIG_TFFS_DOUBLE_BUFFER

#define TFFS_NAME_TABLE
#include <linux/tffs.h>

#ifndef NDEBUG
/*--- #define DEBUG_TFFS ---*/
#define DBG_TFFS(...)           /*--- DebugPrintf(__VA_ARGS__) ---*/
#define DBG_TFFS_0(...)         /*--- DebugPrintf(__VA_ARGS__) ---*/
#define DBG_TFFS_1(...)
#else
#define DBG_TFFS(...)       
#define DBG_TFFS_0(...)
#define DBG_TFFS_1(...)
#endif

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
t_env_var env_vars[SYS_USER_ENVIRONMENT_MAX_INDEX];
struct env_buffer envbuffer[SYS_USER_ENVIRONMENT_MAX_INDEX];
struct _TFFS_Entry *TFFS_Index[FLASH_FS_ID_LAST];
unsigned int TFFS_Index_Ok = 0;
unsigned char malloc_buffer[FLASH_ENV_ENTRY_SIZE * MAX_ENV_ENTRY];
unsigned char TFFS_Write_buffer[FLASH_ENV_ENTRY_SIZE];

extern struct _Flash_Functions_     *Flash;
static struct _Flash_Functions_     *tffs_Flash;

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int MTD_READ(unsigned long flash_addr, unsigned int size, int *retlen, char *buffer) {

    tffs_Flash->Read(flash_addr, (unsigned char *)buffer, size);
    DBG_TFFS_1("read %x len=%u buff=%x ", flash_addr, size, (unsigned int *)buffer);
    *retlen = (int)size;
    return 0;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int MTD_WRITE(unsigned long flash_addr, unsigned int size, int *retlen, char *buffer) {


    if (is_Vlynq_Eeprom_Boot()) {   /*--- beide haben keinen Flash ---*/
        memcpy((void *)flash_addr, (unsigned char *)buffer, size);
    } else {
        tffs_Flash->Write(flash_addr, (unsigned char *)buffer, size);
    }
    *retlen = (int)size;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void adam2_extract_name_table(unsigned char *address, int len) {
    unsigned int index = 0;
    unsigned int name_len;
    int ret_len;
    char         tmp[64];            /*--- buffer für die Nametable strings ---*/
    char         *buffer = 0;

    memset(&TFFS_Name_Table[0], 0, sizeof(TFFS_Name_Table));

    DBG_TFFS("adam2_extract_name_table(buffer=%x, len=%x)\n", (unsigned int)buffer, len);
    while(len > 0 && index < MAX_ENV_ENTRY) {
        buffer = tmp;
        MTD_READ((unsigned long)address, 64, &ret_len, buffer);
        TFFS_Name_Table[index].id = *(unsigned int *)buffer;
        buffer   += sizeof(unsigned int);
        len      -= sizeof(unsigned int);
        name_len  = strlen((char *)buffer) + 1;
        name_len  = (name_len + 3) & ~0x03;
        if (name_len > 64)  /*--- falls ein Eintrag defekt ist ---*/
            name_len = 64;
        
        memcpy(TFFS_Name_Table[index].Name, buffer, name_len);
        len    -= name_len;
        address += name_len;
        address += sizeof(unsigned int);
        DBG_TFFS("[%u] id=0x%x Name=%s %d\n", index, TFFS_Name_Table[index].id, TFFS_Name_Table[index].Name, name_len);
        index++;
    }
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static unsigned int adam2_build_name_table(unsigned char *buffer, int max_len) {
    unsigned int index = 0;
    unsigned int name_len, output_len = 0;

    DBG_TFFS("adam2_build_name_table(buffer=%x, max_len=%x)\n", (unsigned int)buffer, max_len);
    DBG_TFFS_0("all possible names: ");
    /*--- hier eine andere Initialisierung von TFFS_Name_Table, T_Init geändert! -> spart ca. 3kB Code ---*/
    while (T_Init[index].id && index < MAX_ENV_ENTRY && output_len + 64 < max_len) {
        if(T_Init[index].Name && T_Init[index].Name[0]) {
            TFFS_Name_Table[index].id = T_Init[index].id;
            *(unsigned int *)buffer = TFFS_Name_Table[index].id;
            buffer      += sizeof(unsigned int);
            output_len  += sizeof(unsigned int);
            name_len  = strlen(T_Init[index].Name) + 1;
            name_len  = (name_len + 3) & ~0x03;
            memcpy(TFFS_Name_Table[index].Name, T_Init[index].Name, name_len);
            memcpy((unsigned char *)buffer, (unsigned char *)TFFS_Name_Table[index].Name, name_len);
            buffer      += name_len;
            output_len  += name_len;
            DBG_TFFS_0("[%s]", TFFS_Name_Table[index].Name);
        }
        index++;
    }
    DBG_TFFS_0("\n");
    return output_len;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
unsigned int TFFS_name(char *Name) {
    struct _TFFS_Name_Table *T = &TFFS_Name_Table[0];
    while(T->id) {
        DBG_TFFS("TFFS_name: Name=%s T->Name=%s\n", Name, T->Name);
        if(Name[0] == T->Name[0] && !strcmp(Name, T->Name))
            return T->id;  /*--- gefunden ---*/
        if(Name[0] < T->Name[0]) {
            return (unsigned int)-1;  /*--- hat keinen Zweck mehr ---*/
        }
        T++;
    }
    return (unsigned int)-1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int current_end;
unsigned int current_start;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void TFFS_Init(void) {

    int retlen, i, j=0;
    unsigned int start, segment;
    unsigned int segment_nr[2] = { 0, 0 };
    union _tffs_segment_entry u;

    for (i=2;i>0;i--) {
        segment = (MTD_TFFS_4+1)-i;
        start = urlader_mtds[segment].start;
        MTD_READ(start, sizeof(union _tffs_segment_entry), &retlen, (char *)u.Buffer);
        if((u.Entry.ID == FLASH_FS_ID_SEGMENT) && (u.Entry.Length == (sizeof(u.Entry.ID) + sizeof(u.Entry.Length)))) {
            segment_nr[j] = TFFS_GET_SEGMENT_VALUE(&u);
        }
        j++;
    }

    if((segment_nr[0] == 0 && segment_nr[1] == 0)) {
        DebugPrintf("\n<create new TFFS>\n");
        for (i=2;i>0;i--) {
            segment = (MTD_TFFS_4+1)-i;

            start = urlader_mtds[segment].start;
            tffs_Flash->Erase(start, start + urlader_mtds[segment].size);

            u.Entry.ID = FLASH_FS_ID_SEGMENT;
            u.Entry.Length = sizeof(unsigned int);
            TFFS_SET_SEGMENT_VALUE(&u, 1);
            MTD_WRITE(start, sizeof(union _tffs_segment_entry), &retlen, (char *)u.Buffer);
            current_start = start;
            current_end   = start + urlader_mtds[segment].size;
        }
        return;
    }

    if(segment_nr[0] > segment_nr[1]) {
        segment = MTD_TFFS_3;
    } else {
        segment = MTD_TFFS_4;       
    }

    DBG_TFFS("TFFS_Init: use tffs file system on mtd[%u]\n", segment);
    start = urlader_mtds[segment].start;
    current_start = (unsigned int)start;
    current_end   = (unsigned int)(start + urlader_mtds[segment].size);
    DBG_TFFS("[TFFS_Init]: start 0x%x end 0x%x\n", current_start, current_end);
    return; 
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void *EnvGetEnvBase(unsigned int *end) {        
    *end = current_end;
    return (void *)current_start;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
unsigned int TFFS_Write(enum _tffs_id Id, char *write_buffer, unsigned int write_length) {
    int ret, retlen;
    struct _TFFS_Entry *E, Entry;
    unsigned int Len = 0;
    unsigned int write_end;

    E = (struct _TFFS_Entry *)EnvGetEnvBase(&write_end);
    if(!write_buffer) {
        write_length = 0;
    } else { 
        DBG_TFFS("TFFS_Write(%u, %s)", Id, write_buffer); 
    }

    while((unsigned int)E + sizeof(struct _TFFS_Entry) + write_length < write_end) {

        ret = MTD_READ((unsigned long)E, sizeof(struct _TFFS_Entry), &retlen, (char *)&Entry);
        if(ret) return ret;

        DBG_TFFS("Entry.ID %u Entry.Length %u\n", Entry.ID, Entry.Length);

        /*---------------------------------------------------------------------------------------*\
         * ID gefunden
        \*---------------------------------------------------------------------------------------*/
        if(Entry.ID == (unsigned short)Id && Id < FLASH_FS_DROPABLE_DATA) { /*---  Alter Eintrag gefunden ----*/
            DBG_TFFS("alter Eintrag mit ID=%x gefunden ", Id);

            /*-----------------------------------------------------------------------------------*\
             * prüfen ob eintrag identisch
            \*-----------------------------------------------------------------------------------*/
            if(Entry.Length == write_length) {
                char *buff = (char *)TFFS_Write_buffer;
                if (Entry.Length > FLASH_ENV_ENTRY_SIZE) {
                    DebugPrintf("{%s}<Entry too long>\n", __FUNCTION__);
                    return (unsigned int)-1;
                }
                ret = MTD_READ((unsigned long)E + sizeof(struct _TFFS_Entry), Entry.Length, &retlen, buff);
                if(ret) return ret;

                if(!memcmp(write_buffer, buff, Entry.Length)) {
                    DBG_TFFS("alter Eintrag mit neuem identisch\n");
                    return 0;
                }
            }

            /*-----------------------------------------------------------------------------------*\
             * gefundenen Eintrag auf FLASH_FS_ID_SKIP setzen
            \*-----------------------------------------------------------------------------------*/
            Entry.ID     = FLASH_FS_ID_SKIP;
            ret = MTD_WRITE((unsigned long)E, sizeof(struct _TFFS_Entry), &retlen, (char *)&Entry);
            if(ret) return ret; 


            TFFS_Index[Id] = (struct _TFFS_Entry *)FLASH_FS_ID_FREE;
            DBG_TFFS("geloescht\n");
            
            /*-----------------------------------------------------------------------------------*\
             * sollte es keine Daten für neuen satz geben dann sind wir fertig
            \*-----------------------------------------------------------------------------------*/
            if(write_buffer == NULL) {
                DBG_TFFS("(1) nur loeschen kein neuer Eintrag\n");
                return 0;
            }
        }
        /*---------------------------------------------------------------------------------------*\
         * freie ID gefunden
        \*---------------------------------------------------------------------------------------*/
        if(Entry.ID == FLASH_FS_ID_FREE) { /*---  Freier Eintrag gefunden ----*/
            DBG_TFFS("freier Eintrag gefunden\n");
            if(write_buffer == NULL) {
                DBG_TFFS("(2) nur loeschen kein neuer Eintrag\n");
                return 0;
            }
            Entry.ID     = (unsigned short)Id;
            Entry.Length = (unsigned short)write_length;
            TFFS_Index[Entry.ID] = E;

            ret = MTD_WRITE((unsigned long)E, sizeof(struct _TFFS_Entry), &retlen, (char *)&Entry);
            if(ret) return ret;
            DBG_TFFS("header mit id %x geschrieben\n", Id);

            ret = MTD_WRITE((unsigned long)E + sizeof(struct _TFFS_Entry), Entry.Length, &retlen, write_buffer);
            if(ret) return ret;

            DBG_TFFS("%d bytes daten geschrieben\n", write_length);
            
            /*-------------------------------------------------------------------------*\
                Prüfen ob Filesystem mehr als 75% Voll ist 
            \*-------------------------------------------------------------------------*/
#if 0
            {
                unsigned int Fuell = (unsigned int)E + Entry.Length; /*--- aktueller Fuellstand ---*/
                Fuell -= TFFS->mtd_offset;
                Fuell *= 100;
                Fuell /= TFFS->mtd_block_size;

                DBG_TFFS("fuellstand %u%%\n", Fuell);
                if(Fuell > 75) {
                    tffs_send_event(TFFS_EVENT_CLEANUP);
                }
            }
#endif /*--- #if 0 ---*/
            return 0;
        }
        
        Len = (Entry.Length + 3) & ~0x03;
        E = (struct _TFFS_Entry *)((unsigned int)E + sizeof(struct _TFFS_Entry) + Len);
    }
    return (unsigned int)-1;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
static struct _TFFS_Entry Entry;
char *TFFS_Read(enum _tffs_id Id, unsigned int *ret_length) {
    int retlen, ret;
    struct _TFFS_Entry *E;

    if(TFFS_Index_Ok == 0)
        return NULL;

    if (Id == FLASH_FS_ID_FREE)
        return NULL;

    *ret_length = 0;
    E = TFFS_Index[Id];
    if(E && (E != (struct _TFFS_Entry *)FLASH_FS_ID_FREE)) {
        DBG_TFFS("Eintrag gefunden\n");
		ret = MTD_READ((unsigned long)E, sizeof(struct _TFFS_Entry), &retlen, (char *)&Entry);
        if(ret) return NULL;
        *ret_length = Entry.Length;
        return (char *)E + sizeof(struct _TFFS_Entry);
    }
    DBG_TFFS("Eintrag %i nicht gefunden\n", Id);
    return NULL;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *get_408(char *Buffer, unsigned int max_length, unsigned int shift) {
    unsigned char *raw;
    char *dest = Buffer;
    unsigned int ret_length = max_length;
    raw = (unsigned char *)TFFS_Read(0x408, &ret_length);
    if(raw == NULL) {
        return NULL;
    }
    if(max_length < ret_length + 2) {
        return NULL;
    }
    while(ret_length--) {
        unsigned char ch;
        ch = ((*raw++) >> shift) & 0x0F;
        if(ch < 10)
            *dest++ = ch + '0';
        else
            *dest++ = ch + 'A' - 10;
    }
    *dest = '\r';
    *dest = '\n';
    *dest = '\0';
    return Buffer;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
unsigned int TFFS_Create_Index(void) {
    int retlen, ret;
    struct _TFFS_Entry *E, Entry;
    unsigned int Len;
    unsigned int i;
    unsigned int end, start;

    for(i = 0 ; i < FLASH_FS_ID_LAST ; i++) {
        TFFS_Index[i] = (struct _TFFS_Entry *)FLASH_FS_ID_FREE;
    }
    /*--- E = (struct _TFFS_Entry *)TFFS->mtd_offset; ---*/
    DBG_TFFS_0("TFFS_Create_Index(): ");

    start = (unsigned int)EnvGetEnvBase(&end);
    E = (struct _TFFS_Entry *)start;
    while((unsigned int)E + sizeof(struct _TFFS_Entry) < end) {
        ret = MTD_READ((unsigned long)E, sizeof(struct _TFFS_Entry), &retlen, (char *)&Entry);
        if(ret) return ret;

        if(Entry.ID >= (unsigned short)FLASH_FS_ID_FREE) { /*--- letzten Eintrag gefunden ----*/
#if !defined(NDEBUG)
            unsigned int Filled;
            /*--- Filled = (unsigned int)E - sizeof(struct _TFFS_Entry) - start; ---*/
            Filled = (unsigned int)E - start;
            Filled *= 100;
            Filled /= end - start;
            DebugPrintf(" [end found %u%% filled]\n", Filled);
#endif
            TFFS_Index_Ok = 1;
            return 0;
        }
        DBG_TFFS_0(" [<%u> %u bytes] ", Entry.ID, Entry.Length);
        TFFS_Index[Entry.ID] = E;
        Len = (Entry.Length + 3) & ~0x03;
        E = (struct _TFFS_Entry *)((unsigned int)E + sizeof(struct _TFFS_Entry) + Len);
    }
    DBG_TFFS_0(" [filesystem full]\n");
    TFFS_Index_Ok = 1;
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * extern genutzte funktionen
\*------------------------------------------------------------------------------------------*/
int sys_setenv(char *var,char *val) {
    unsigned int id = TFFS_name(var);
    if(id > FLASH_FS_ID_LAST) {
        /*--- DebugPrintf(format, var X_FILE X_LINE); ---*/
        return -1;
    }
    return TFFS_Write(id, val, strlen(val) + 1);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int sys_unsetenv(char *var) {
    unsigned int id = TFFS_name(var);
    if(id > FLASH_FS_ID_LAST) {
        DBG_TFFS("sys_unsetenv: env'%s' not supported\n", var);
        return -1;
    }
    return TFFS_Write(id, NULL, 0);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char env_buffer[ENV_BUFFER_SIZE];
char *sys_getenv(char *var) {

    int ret_length; 
    unsigned int len;
    char *env;
    unsigned int id = TFFS_name(var);

    env_buffer[0] = 0;

    if(id > FLASH_FS_ID_LAST) {
        return NULL;
    }
#if 0
    {
        unsigned int end;
        DebugPrintf("sys_getenv(start = %x end = %x)\n", EnvGetEnvBase(&end), end);
    }
#endif
    env = TFFS_Read(id, &len);
#if defined(DEBUG_TFFS)
    if (!env) {
        if (len > ENV_BUFFER_SIZE)
            DebugPrintf("[sys_getenv] buffer too small id %d %d\n", id, len);
        return NULL;
    }
#else
    if (!env || (len > ENV_BUFFER_SIZE)) {
        return NULL;
    }
#endif

    MTD_READ((unsigned long)env, len, &ret_length, env_buffer); 
    if (len == ret_length) {
        DBG_TFFS("[sys_getenv] %s=%s\n", var, env_buffer);
        return env_buffer;
    }

    DBG_TFFS("[sys_getenv] %s ret_lenght %d len %d\n", var, ret_length, len);
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *sys_getienv(int sindex) {
    unsigned int ret_length;
    if(sindex < 0)
        return NULL;
    if(sindex >= (sizeof(TFFS_Name_Table) / sizeof(struct _TFFS_Name_Table)))
        return NULL;

    if (TFFS_Name_Table[sindex].id > FLASH_FS_ID_LAST)
        return NULL;

    if(TFFS_Read(TFFS_Name_Table[sindex].id, &ret_length) && TFFS_Name_Table[sindex].Name && TFFS_Name_Table[sindex].Name[0]) {
        return TFFS_Name_Table[sindex].Name;
    }
    return NULL;
}

/*------------------------------------------------------------------------------------------*\
 * Environment für kernel load aufbauen
\*------------------------------------------------------------------------------------------*/
void init_env(void) {
    int i,j;
    char *var,*val;

    for(i=0 ; i < SYS_USER_ENVIRONMENT_MAX_INDEX ; i++) {
        env_vars[i].name = NULL;
        env_vars[i].val = NULL;
        memset(envbuffer[i].name_buffer, 0, 64);
        memset(envbuffer[i].val_buffer, 0, 64);
    }

    for(i = 0, j = 0 ; (i < MAX_ENV_ENTRY) && (j < (SYS_USER_ENVIRONMENT_MAX_INDEX - 1)) ; i++) {
        var=sys_getienv(i);
        if(var) {
            val=sys_getenv(var);
            if (val) {
                strcat(envbuffer[j].name_buffer, var);
                env_vars[j].name=envbuffer[j].name_buffer;
                strcat(envbuffer[j].val_buffer, val);
                env_vars[j].val=envbuffer[j].val_buffer;
                j++;
            }
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void EnvNewNameTable(void) {
    unsigned char *buffer;
    unsigned int ret_length;
    unsigned int i, segment;
    unsigned int start;

    buffer = malloc_buffer;

    DBG_TFFS("adam2_open(): read name table failed\n");
    memset((unsigned char *)&TFFS_Name_Table[0], 0, sizeof(TFFS_Name_Table));
    ret_length = adam2_build_name_table(buffer, FLASH_ENV_ENTRY_SIZE * MAX_ENV_ENTRY);

    DBG_TFFS("adam2_open(): build name table success (%u bytes)\n", ret_length);

    /*--- NameTable in mtd3 und mtd4 schreiben! current_start bleibt dann auf mtd4 stehen ---*/
    for (i=2;i>0;i--) {
        segment = (MTD_TFFS_4+1)-i;     /*--- es muss mtd5 initial stehen ---*/
        start = urlader_mtds[segment].start;
        current_start = (unsigned int)start;
        current_end   = (unsigned int)(start + urlader_mtds[segment].size);
        TFFS_Write(FLASH_FS_NAME_TABLE, (char *)buffer, ret_length);
    }
}

/*------------------------------------------------------------------------------------------*\
 * uerberpruefen und ggf. loeschen
\*------------------------------------------------------------------------------------------*/
int EnvInit(void) {
    unsigned char *buffer = 0;
    unsigned int ret_length;

    tffs_Flash = Flash;     /*--- setzen der Flash-funktionen - zu diesem Zeitpunkt "default-Flash" initialisiert ---*/

    TFFS_Init();
    TFFS_Create_Index();

    buffer = (unsigned char *)TFFS_Read(FLASH_FS_NAME_TABLE, &ret_length);
    if(buffer) {
        DBG_TFFS("adam2_open(): read name table success (%u bytes)\n", ret_length);
        adam2_extract_name_table(buffer, ret_length);
        DBG_TFFS("adam2_open(): extract name table success\n");
    } else {
        EnvNewNameTable();
    }
    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wenn das Filesystem aus dem Flash ins RAM geladen wird, dann soll die memsize nicht immer
 * ins TFFS geschrieben werden. So wird dem Kernel die memsize ohne Filesystem übergeben
 * Achtung: funktioniert nur bei MIPS!!! Nach dem Env_set_memsize darf init_env() nicht mehr
 * aufgerufen werden, da sonst die ursprüngliche memsize eingetragen wird!!!
 * Der Kernel des ARM hat einen besseren Mechanismus
\*------------------------------------------------------------------------------------------*/
void Env_set_memsize(unsigned int memsize) {

    int i;
    char    sbuf[64];

    for(i = 0; i < MAX_ENV_ENTRY; i++) {
        if (!strcmp("memsize", envbuffer[i].name_buffer)) {
            sprintf(sbuf,"0x%08x", memsize);
            strncpy(envbuffer[i].val_buffer, sbuf, 64);
        }
    }
}

