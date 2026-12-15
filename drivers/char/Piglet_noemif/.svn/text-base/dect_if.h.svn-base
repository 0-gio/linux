#ifndef __dect_if_h__
#define __dect_if_h__

#if defined(CONFIG_AVM_PIGLET_DECT)
typedef struct 
{
    unsigned short addr; 
    unsigned short len; 
} block_header_t;

enum block_state { INITIAL = 0, PENDING };
    
typedef struct 
{
    int state;
    unsigned short cnt; 
    unsigned short next_record_offset;
    block_header_t header;
    block_header_t *p_dst;
} block_ctrl_t;

/*--------------------------------------------------------------------------------*\
 * Piglet_file_noemif.c
\*--------------------------------------------------------------------------------*/
extern unsigned long piglet_lock(void);
extern void piglet_unlock(unsigned long flags);

/*--------------------------------------------------------------------------------*\
 * dect_loader.c
 * ret = 0 : ok
\*--------------------------------------------------------------------------------*/
int dect_file_process(char *firstloaderfile, char *secondloaderfile, unsigned int dectmode);
int dect_requestinit(void);
void dect_requestrelease(void);

/*--------------------------------------------------------------------------------*\
 * Anderes Protokoll bei 14488 !!
\*--------------------------------------------------------------------------------*/
int dect14488_file_process(char *firstloaderfile, char *secondloaderfile, unsigned int dectmode);
int dect14488_requestinit(void);
void dect14488_requestrelease(void);

/*--------------------------------------------------------------------------------*\
 * dect_uart.c
\*--------------------------------------------------------------------------------*/
int dectuart_sniffer_init(unsigned int baud, int serial);
void dectuart_sniffer_exit(void);


#if defined(CONFIG_MIPS_UR8)
#include "dect_ifur8.h"
#elif defined(CONFIG_MIPS_FUSIV)
#include "dect_ifiks.h"
#elif defined(CONFIG_ARCH_PUMA5)
#include "dect_ifpuma.h"
#elif defined(CONFIG_AR9)
#include "dect_ifar9.h"
#elif defined(CONFIG_VR9)
#include "dect_ifvr9.h"
#elif defined(CONFIG_MACH_AR934x)
#include "dect_ifar934x.h"
#else
#error unknown platform
#endif

#endif/*--- #if defined(CONFIG_AVM_PIGLET_DECT) ---*/

#endif/*--- #ifndef __dect_if_h__ ---*/
