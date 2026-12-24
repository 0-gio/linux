/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/

#ifndef _UR_8_H_
#define _UR_8_H_

#ifndef __ASSEMBLY__

#include "env.h"

unsigned int ExeAt(unsigned int pc, struct kernel_args *kernel_args);

/*--- Assembler- Funktionen ---*/
void t_clear(void);
void t_set(unsigned int);

#define _t_set t_set
#define _t_get t_get

void FlushICache(void);
void FlushDCache(void);
void InvalidateDCache(unsigned int adr, unsigned int len);  /*--- Assemblercode adr und len wird z.Z. nicht genutzt ---*/
int  SysMemTest(void);

void copy_vector(unsigned int adr);

#define Rnd Cpmac_Rnd

int is_Vlynq_Eeprom_Boot(void);
void reset_CPU2(unsigned int reset);

unsigned int load_kernel(int mtd_index, unsigned int *start_address); 
struct kernel_args *prepare_kernel_start(int argc, char *argv[], int index_mtd_filesystem);

#endif      /*--- #ifndef _ASSEMBLER_ ---*/
#endif      /*--- #ifndef _UR_8_H_ ---*/
