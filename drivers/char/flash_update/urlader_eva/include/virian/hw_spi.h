/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#if !defined(_HW_SPI_H_)
#define _HW_SPI_H_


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
};

#endif /*--- #if !defined(_ASSEMBLER_) ---*/

#endif
