#ifndef G722_2_BITS_H_INCLUDED
#define G722_2_BITS_H_INCLUDED

/*--------------------------------------------------------------------------*
 *                         BITS.H                                           *
 *--------------------------------------------------------------------------*
 *       Number of bits for different modes			                        *
 *--------------------------------------------------------------------------*/

#ifndef __KERNEL__
#include <stdio.h>
#endif

#include <typedef.h>
#include "g722_2_cnst.h"

#define NBBITS_7k     132                  /* 6.60k  */
#define NBBITS_9k     177                  /* 8.85k  */
#define NBBITS_12k    253                  /* 12.65k */
#define NBBITS_14k    285                  /* 14.25k */
#define NBBITS_16k    317                  /* 15.85k */
#define NBBITS_18k    365                  /* 18.25k */
#define NBBITS_20k    397                  /* 19.85k */
#define NBBITS_23k    461                  /* 23.05k */
#define NBBITS_24k    477                  /* 23.85k */

#define NBBITS_SID    35
#define NB_BITS_MAX   NBBITS_24k

extern const Word16 SHLIB_LOCAL_SYMBOL nb_of_bits[NUM_OF_MODES];

typedef struct
{
    Word16 sid_update_counter;
    Word16 sid_handover_debt;
    Word16 prev_ft;
} TX_State;


typedef struct
{
    Word16 prev_ft;
    Word16 prev_mode;
} RX_State;


Word16 SHLIB_LOCAL_SYMBOL Init_write_serial(TX_State ** st);
Word16 SHLIB_LOCAL_SYMBOL Close_write_serial(TX_State *st);
void SHLIB_LOCAL_SYMBOL Reset_write_serial(TX_State * st);
Word16 SHLIB_LOCAL_SYMBOL Init_read_serial(RX_State ** st);
Word16 SHLIB_LOCAL_SYMBOL Close_read_serial(RX_State *st);
void SHLIB_LOCAL_SYMBOL Reset_read_serial(RX_State * st);
size_t SHLIB_LOCAL_SYMBOL Write_serial(Word16 *stream, Word16 prms[], Word16 coding_mode, Word16 mode, TX_State *st, Word16 bitstreamformat);
#ifndef __KERNEL__
size_t SHLIB_LOCAL_SYMBOL Read_serial(FILE * fp, Word16 prms[], Word16 * frame_type, Word16 * mode, RX_State *st, Word16 bitstreamformat);
#endif
size_t SHLIB_LOCAL_SYMBOL Read_serial2(const unsigned char * pData, size_t rBytesIn, size_t maxBytesIn, Word16 prms[], Word16 * frame_type, Word16 * mode, RX_State *st, Word16 bitstreamformat);
#ifndef __KERNEL__
size_t SHLIB_LOCAL_SYMBOL Read_serial3(FILE *f, unsigned char * pData);
#endif

void SHLIB_LOCAL_SYMBOL Parm_serial(
     Word16 value,                         /* input : parameter value */
     Word16 no_of_bits,                    /* input : number of bits  */
     Word16 ** prms
);
Word16 SHLIB_LOCAL_SYMBOL Serial_parm(                        /* Return the parameter    */
     Word16 no_of_bits,                    /* input : number of bits  */
     Word16 ** prms
);

#endif
