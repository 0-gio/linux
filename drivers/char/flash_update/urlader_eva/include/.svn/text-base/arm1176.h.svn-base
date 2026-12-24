/*-------------------------------------------------------------------------------------*\
 * DAVINCI 
\*-------------------------------------------------------------------------------------*/
#ifndef _ARM1176_H_
#define _ARM1176_H_

#define MS_COUNT_ARM    27000       /*--- 27MHz Clock ---*/

#define Rnd Cpmac_Rnd
unsigned int ExeAt(unsigned int pc, struct kernel_args *kernel_args);

unsigned short Rnd(void);

int cleanup_before_linux (void);

int disable_interrupts (void) ;

void init_arm_timer(void);

void icache_enable (void);
void dcache_enable (void);
void icache_disable (void);
void mmu_enable(void);
void FlushDCache(void);

int is_Vlynq_Eeprom_Boot(void);
unsigned int load_kernel(int mtd_index, unsigned int *start_address);
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int index_mtd_filesystem);

void set_mtd_fs_start(void);

#endif/*--- #ifndef _ARM1176_H_ ---*/
