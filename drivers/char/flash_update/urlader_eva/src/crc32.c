
#define DEFINE_CRC32_TABLE

#include "crc32-8.h" 

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define CRC_TYPE    unsigned int 
#define USE_BITS    8
#define POLYNOM     POLYNOM_32_8

#if !defined(DEFINE_CRC32_TABLE)
unsigned int CrcTab32_8[1 << 8];
#endif /*--- #if !defined(DEFINE_CRC32_TABLE) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_crc32(void) {
#if !defined(DEFINE_CRC32_TABLE)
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
#endif /*--- #if !defined(DEFINE_CRC32_TABLE) ---*/

}

#if 0
unsigned char test_buffer[1024];
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void test_crc(int argc, char *argv[]) {
    int i;
   for(i = 0 ; i < sizeof(test_buffer) ; i++) {
        test_buffer[i] = i & 0xFF;
    }
    init_crc32();
    i = crc32_check(test_buffer, test_buffer + sizeof(test_buffer));
    DebugPrintf("Testbuffer Crc 0x%x\n", i);
}
#endif


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int crc32_check(unsigned char *start, unsigned char *end) {
    CRC_TYPE crc32 = (unsigned int)-1;

#ifndef NDEBUG
    DebugPrintf("crc32_check(0x%x - 0x%x): [1] crc32=0x%x\n", start, end, crc32);
#endif

    while(start < end) {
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
