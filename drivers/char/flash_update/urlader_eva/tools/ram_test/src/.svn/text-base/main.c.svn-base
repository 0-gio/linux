/*------------------------------------------------------------------------------------------*\
 * main loop
\*------------------------------------------------------------------------------------------*/
#include "flash16.h"
#include "errors.h"
#include "env.h"
#if defined(CONFIG_MIPS_AR7)
#include "ar7.h"
#elif defined(CONFIG_MIPS_UR8)
#include "ur8.h"
#endif

#ifndef NDEBUG
#define DEBUG
#define DBG_MEMTEST(args...)    DebugPrintf(args)
#else
#define DBG_MEMTEST(args...)
#endif

#define CONFIG_TFFS_ENV
#undef __KERNEL__
#include <linux/tffs.h>
#define __KERNEL__

void led(void);
void init_power(void);
void reboot(void);
void sio_putc(char chr);
unsigned int myatox(char *str, unsigned int *num); 

extern unsigned int RAM_START;      /*--- hier startet unser code ---*/
extern unsigned int end;            /*--- hier endet alles incl. BSS ---*/

struct error {
    unsigned int start;
    unsigned int len;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define FLASH_BASE_ADDRESS      0xb0000000
#define URLADER_SIZE            0x10000
int write_error(unsigned int *address) {

    struct error  error;
    unsigned int error_cnt = 10;
    unsigned int *ende = (unsigned int *)(FLASH_BASE_ADDRESS+URLADER_SIZE);

    DBG_MEMTEST("write_flash 0x%x\n", address);

    error.start = (unsigned int)address & ~((4<<10)-1);
    error.len   = (4<<10);

    DBG_MEMTEST("error.start 0x%x error.len 0x%x\n", error.start, error.len);

    ende -= 2;
    while ((*ende != (-1)) && (*(ende+1) != (-1)) && error_cnt) {
        DBG_MEMTEST("ende 0x%x=0x%x error_cnt %d\n", ende, *ende, error_cnt);
        if (*ende == error.start)
            return 0;
        ende -= 2;
        error_cnt--;
    }
    DBG_MEMTEST("write on 0x%x 0x%x\n", ende, *ende);

    FWBWrite((unsigned int)ende, (unsigned char *)&error, sizeof(struct error)); 
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MEM_PATTERN_CNT 4
int memtest(unsigned int *memstart, unsigned int *memend) {

    unsigned int *mem, *address;
    unsigned int i, offset, pattern;
    unsigned int pattern_array[MEM_PATTERN_CNT] = {0xAAAAAAAA, 0x55555555, 0x0000FFFF, 0xFFFF0000};

    DBG_MEMTEST("[memtest] from 0x%x to 0x%x\n", memstart, memend);
    
    /*--- zuerst alles Pattern schreiben ---*/
    for (i = 0; i < MEM_PATTERN_CNT; i++) {
        pattern = pattern_array[i];
        offset = 0;
        while (offset < 21) {
            sio_putc('.');
            led();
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
                    DBG_MEMTEST("[memtest] <ERROR> 0x%x=0x%x\n", mem, *mem);
                    write_error(mem);
                }
                mem += 20;;
            }
            offset++;
        }
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
 * wir brauchen unbedingt das TFFS, um die RAM-Size zu finden, also scannen wir den gesamten
 * FLASH nach dem START_Pattern
 * wir suchen das erste, das wir finden können, dann suchen wir die Flashsize und suchen
 * damit das zweite TFFS um sicher zu sein, das richtige zu haben
\*------------------------------------------------------------------------------------------*/
unsigned int *search_tffs(unsigned int *address) {

    struct _TFFS_Entry  *tffs;

    DBG_MEMTEST("[search_tffs] on 0x%x\n", address);

    while (1) {
        address += ((1<<16) / sizeof(unsigned int));
        tffs = (struct _TFFS_Entry *)address;
        if ((tffs->ID == FLASH_FS_ID_SEGMENT) && (tffs->Length == 4)) {
            DBG_MEMTEST("found TFFS on 0x%x\n", address);
            return address;
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _TFFS_Entry *search_tffs_id(unsigned int *address, enum _tffs_id search) {

    struct _TFFS_Entry  *tffs_entry = (struct _TFFS_Entry *)address;
    unsigned int offset;

    DBG_MEMTEST("[search_tffs_id] address 0x%x entry 0x%x\n", address, tffs_entry->ID);
    
    while (tffs_entry->ID != search) {
        offset = 0;
        if (tffs_entry->Length % sizeof(unsigned short))
            offset += (tffs_entry->Length % sizeof(unsigned short));
        offset += tffs_entry->Length + sizeof(struct _TFFS_Entry);
        if (offset % sizeof(unsigned int))
            offset += (offset % sizeof(unsigned int));
        tffs_entry += (offset / sizeof(struct _TFFS_Entry));
        DBG_MEMTEST("[search_tffs_id] id 0x%x len 0x%x\n", tffs_entry->ID, tffs_entry->Length);
        if (tffs_entry->ID == (unsigned short)(-1)) 
            return 0;
    }

    return tffs_entry;
}

/*------------------------------------------------------------------------------------------*\
 * ACHTUNG: funktioniert nur mit Werten, die nicht 0 sind!!!
\*------------------------------------------------------------------------------------------*/
int get_tffs_value(unsigned int *address, enum _tffs_id id) {

    struct _TFFS_Entry  *tffs_entry;
    unsigned int        value;

    DBG_MEMTEST("search for 0x%x on 0x%x\n", id, address);
    tffs_entry = search_tffs_id(address, id);   
    if (tffs_entry) {
        DBG_MEMTEST("found on 0x%x 0x%x\n", tffs_entry, tffs_entry->ID);
        if (myatox((char *)(tffs_entry+1), &value)) {
            return value;
        }
    }
    return 0;
    
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int main(void) {

    unsigned int        *mtd[2];
    unsigned int        memsize;
    struct _TFFS_Entry  *tffs_entry;
    unsigned int        i;
    unsigned int        *memstart[2] = { 0, &end };
    unsigned int        *memend[2]   = { &RAM_START, 0};
    unsigned int        *address = (unsigned int *)FLASH_BASE_ADDRESS;
     
    init_power();
    init_flash_device();
#if defined(DEBUG)
    print_flash_info();
#endif

    memstart[0] = (unsigned int *)((unsigned int)memstart[1] & ~(0x4000000 - 1));

    mtd[0] = search_tffs(address);                   /*--- zuerst das tffs suchen ---*/
    tffs_entry = (struct _TFFS_Entry *)get_tffs_value(mtd[0], FLASH_FS_MTD_4);
    if (!tffs_entry || (tffs_entry->ID != FLASH_FS_ID_SEGMENT)) {
        DBG_MEMTEST("[Error] no TFFS on MTD3 0x%x\n", tffs_entry);					 
        /*--- einen haben wir noch wir können mtd4 suchen dann mtd3 ---*/
        address = mtd[0];
        mtd[1] = search_tffs(address);
        tffs_entry = (struct _TFFS_Entry *)get_tffs_value(mtd[1], FLASH_FS_MTD_3);
        if (!tffs_entry || (tffs_entry->ID != FLASH_FS_ID_SEGMENT)) {
            DBG_MEMTEST("[Error] no TFFS on MTD4 0x%x\n", tffs_entry);					 
            reboot();
        }
    } else {
        mtd[1] = (unsigned int *)tffs_entry;
        DBG_MEMTEST("found valid tffs\n");
    }
    
    for (i=0;i<2;i++) {
        DBG_MEMTEST("search memsize on 0x%x\n", mtd[i]);
        memsize = get_tffs_value(mtd[i], FLASH_FS_MEMSIZE);
        if (memsize) {
            DBG_MEMTEST("memsize 0x%x\n",memsize);
            memend[1] = memstart[0] + (memsize/sizeof(unsigned int));
            for (i=0;i<2;i++) {
                memtest(memstart[i], memend[i]);
            }
        } 
    }

    if (!memsize) {
        DBG_MEMTEST("no memsize found\n");
    }

    reboot();
    return 0;
}
