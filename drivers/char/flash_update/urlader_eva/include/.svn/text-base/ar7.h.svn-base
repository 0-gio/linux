/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _AR_7_H_
#define _AR_7_H_

#define MS_COUNT        75000   /*--- MIPS- Freq. = 150MHz -> clockcount/MS_COUNT = 1ms ---*/
#define MS_COUNT_OHIO  105984   /*--- OHIO- Freq. 211.968MHz ---*/

#ifndef _ASSEMBLER_

unsigned int ExeAt(unsigned int pc, struct kernel_args *kernel_args);

/*--- Assembler- Funktionen ---*/
void t_clear(void);
void t_set(unsigned int);
void platform_init_vlynq(void);

#ifdef EEPROM
#define FlushICache _Flush_ICache_
#else
#define _t_set t_set
#define _t_get t_get
#endif
void FlushICache(void);
void FlushDCache(void);
void InvalidateDCache(unsigned int adr, unsigned int len);  /*--- Assemblercode adr und len wird z.Z. nicht genutzt ---*/
int  SysMemTest(void);

void copy_vector(unsigned int adr);

#define Rnd Cpmac_Rnd

int is_OHIO_CHIP(void);
int new_Chip_Rev(void); 
int is_Vlynq_Eeprom_Boot(void);
void reset_CPU2(unsigned int reset);

unsigned int load_kernel(int mtd_index, unsigned int *start_address); 
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int index_mtd_filesystem);

#endif      /*--- #ifndef _ASSEMBLER_ ---*/
#endif      /*--- #ifndef _AR_7_H_ ---*/
