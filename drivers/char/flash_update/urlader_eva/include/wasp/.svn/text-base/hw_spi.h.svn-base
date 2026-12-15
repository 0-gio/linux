/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#if !defined(_HW_SPI_H_)
#define _HW_SPI_H_

#define AR7240_SPI_FS               0x1f000000
#define AR7240_SPI_CLOCK            0x1f000004
#define AR7240_SPI_WRITE            0x1f000008
#define AR7240_SPI_READ             0x1f000000
#define AR7240_SPI_RD_STATUS        0x1f00000c

#define AR7240_SPI_CS_DIS           0x70000
#define AR7240_SPI_CE_LOW           0x60000
#define AR7240_SPI_CE_HIGH          0x60100

#define AR7240_SPI_CMD_WREN         0x06
#define AR7240_SPI_CMD_RD_STATUS    0x05
#define AR7240_SPI_CMD_FAST_READ    0x0b
#define AR7240_SPI_CMD_PAGE_PROG    0x02
#define AR7240_SPI_CMD_SECTOR_ERASE 0xd8

#define AR7240_SPI_SECTOR_SIZE      (1024*64)
#define AR7240_SPI_PAGE_SIZE        256

#if !defined(_ASSEMBLER_)
union _spi_function {
    volatile unsigned int Register;
    struct __spi_function {
        unsigned int reserved0          : 31;
        volatile unsigned int select    : 1;
    } Bits;
};

union _spi_control {
    volatile unsigned int Register;
    struct __spi_control {
        unsigned int reserved0          : 25;
        volatile unsigned int remap     : 1;
        volatile unsigned int div       : 6;
    } Bits;
};

union _spi_io {
    volatile unsigned int Register;
    struct __spi_io {
        unsigned int reserved2          : 13;
        volatile unsigned int cs2       : 1;
        volatile unsigned int cs1       : 1;
        volatile unsigned int cs0       : 1;
        unsigned int reserved1          : 7;
        volatile unsigned int clk       : 1;
        unsigned int reserved0          : 7;
        volatile unsigned int out       : 1;
    } Bits;
};

union _spi_data {
    volatile unsigned int Register;
    struct __spi_data_short {
        volatile unsigned int reserved  : 16;
        volatile unsigned int Bytes     : 16;
    } Short;
    struct __spi_data_char {
        volatile unsigned int reserved  : 24;
        volatile unsigned int Byte      : 8;
    } Char;
};

struct _spi_register {
    union _spi_function     SEL;
    union _spi_control      CONTROL;
    union _spi_io           IO;
    volatile unsigned int   DATA;
    volatile unsigned int   ShiftDataOut;
    volatile unsigned int   ShiftCntAddr;
    volatile unsigned int   ShiftDataIn;
};

#endif /*--- #if !defined(_ASSEMBLER_) ---*/

#endif
