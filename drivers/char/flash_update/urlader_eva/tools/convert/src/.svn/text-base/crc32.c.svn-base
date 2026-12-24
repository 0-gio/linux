#include "stdio.h"
#include "crc32-8.h" 

#ifndef _DEBUG
#define NDEBUG
#endif

#ifdef WIN32
#define DebugPrintf printf
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define CRC_TYPE    unsigned int 
#define USE_BITS    8
#define POLYNOM     POLYNOM_32_8

unsigned int CrcTab32_8[1 << 8];

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_crc32(void) {
    CRC_TYPE v;
    unsigned int b;

    int     i;

    /*--- sys_printf("init_crc32: "); ---*/

    for (b = 0 ; b < (1 << USE_BITS) ; b++) {

        v = (CRC_TYPE)b;

        /*--- sys_printf("."); ---*/

        for (i = 0 ; i < USE_BITS ; i++) {
            if(v & 0x01) {
                v = ((CRC_TYPE)(v >> 1) ^ POLYNOM);
            } else {
                v = (CRC_TYPE)(v >> 1);
            }
            /*--- v = (CRC_TYPE)(v & 0x01 ? ((CRC_TYPE)(v >> 1) ^ POLYNOM) : (v >> 1)); ---*/
        }

        CrcTab32_8[b] = v;
    }
    /*--- sys_printf("done\n"); ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int crc32_check(unsigned char *start, unsigned char *end) {
    CRC_TYPE crc32 = (unsigned int)-1;

#ifndef NDEBUG
    DebugPrintf("crc32_check(0x%x - 0x%x): [1] crc32=0x%x\n", start, end, crc32);
#endif

    while((unsigned int)start < (unsigned int)end) {
        crc32 = DoCrc32_8(crc32, *start);
        start++;
    }

#ifndef NDEBUG
    DebugPrintf("crc32_check(0x%x - 0x%x): [2] crc32=0x%x\n", start, end, crc32);
#endif

    crc32 ^= (unsigned int)-1;

#ifndef NDEBUG
    DebugPrintf("[3] crc32=%x\n", crc32);
#endif
    return crc32;
}
