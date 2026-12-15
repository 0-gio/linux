/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _AR9_H_
#define _AR9_H_

#ifndef _ASSEMBLER_

#include "env.h"

unsigned int ExeAt(unsigned int pc, struct kernel_args *kernel_args);

/*--- Assembler- Funktionen ---*/
void t_clear(void);
void t_set(unsigned int);
unsigned int get_random(void);

void FlushICache(void);
void FlushDCache(void);
void InvalidateDCache(unsigned int adr, unsigned int len);
int  SysMemTest(void);

void cache_enable(void);
int dcache_linesize_mips32(void);
void dcache_hit_invalidate(unsigned int size, unsigned int dcache_line_size, unsigned int start_addr);
void dcache_writeback_invalidate(unsigned int size, unsigned int dcache_line_size, unsigned int start_addr);

void copy_vector(unsigned int adr);
unsigned int reboot_cause(unsigned int flag);
void late_init(void);

#define Rnd Cpmac_Rnd

int is_Vlynq_Eeprom_Boot(void);
void reset_CPU2(unsigned int reset);

unsigned int load_kernel(int mtd_index, unsigned int *start_address); 
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int index_mtd_filesystem);

void set_mtd_fs_start(void);

int get_HWRevision(void);

#endif      /*--- #ifndef _ASSEMBLER_ ---*/
#endif      /*--- #ifndef _AR9_H_ ---*/
