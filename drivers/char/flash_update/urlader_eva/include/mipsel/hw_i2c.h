/*------------------------------------------------------------------------------------------------------------------------*\
 *
 *      $Id: hw_i2c.h 1.5 2004/03/29 13:24:06Z mpommerenke Exp $
 *
 *      $Log: hw_i2c.h $
 *      Revision 1.5  2004/03/29 13:24:06Z  mpommerenke
 *      Revision 1.4  2004/03/23 16:27:01Z  mpommerenke
 *      Revision 1.3  2004/02/13 15:30:33Z  mpommerenke
 *      Revision 1.2  2004/02/04 17:32:59Z  mpommerenke
 *
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_i2c_h_
#define _hw_i2c_h_


/*--------------------------------------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------------------------------------*/
#define I2C_DATA_HI    	(*(volatile unsigned short *)(I2C_BASE+0x0000))
#define I2C_DATA_HI_DEVICE_ADDRESS_MASK             (0x7F <<  0)
#define I2C_DATA_HI_READ_MODE                       (0x03 <<  8)
#define I2C_DATA_HI_WRITE_MODE                      (0x02 <<  8)
#define I2C_DATA_HI_END_BUSRT                       (0x01 << 10)

#define I2C_DATA_LOW   	(*(volatile unsigned short *)(I2C_BASE+0x0004))
#define I2C_DATA_LOW_DATA_MASK                      (0xFF <<  0)

#define I2C_CONFIG     	(*(volatile unsigned short *)(I2C_BASE+0x0008))
#define I2C_CONFIG_SPIKE_MASK(mask)                 ((mask) << 12)
#define I2C_CONFIG_IRQ_MASK                         (0x01 <<  0)

#define I2C_DATA_READ  	(*(volatile unsigned short *)(I2C_BASE+0x000C))
#define I2C_DATA_READ_ERROR                         (0x01 << 15)
#define I2C_DATA_READ_IRQ                           (0x01 << 14)
#define I2C_DATA_READ_WRITE_NOT_ALLOWED             (0x01 << 13)
#define I2C_DATA_READ_DATA_MASK                     (0xFF <<  0)

#define I2C_CLOCK_DIV  	(*(volatile unsigned short *)(I2C_BASE+0x0010))


/*--- #define I2C_CLOCK_DIV_MAX_CLOCK		                 100000 ---*/          /* 100kHz */
#define I2C_CLOCK_DIV_MAX_CLOCK		                 (100000*4)          /* 400kHz */

/*--- #define I2C_PAGE_SIZE                                32 ---*/
#define I2C_PAGE_SIZE                                128

#define I2C_WRITE       I2C_DATA_READ_WRITE_NOT_ALLOWED
#define I2C_READ        I2C_DATA_READ_IRQ

struct _i2c_register {
    union _data_high_ {                             /*--- Adresse 0x0 ---*/
        volatile unsigned short Reg;
        volatile struct __data_high__ {
            unsigned short slave_addres     : 7;
            unsigned short unused_7         : 1;
            unsigned short rw_mode          : 2;
            unsigned short end_burst        : 1;
            unsigned short unused_11_15     : 5;
        } Bits;
    } Data_high;
    unsigned short unused_Space_0;                  /*--- Adresse 0x2 ---*/
    union _data_low_ {                              /*--- Adresse 0x4 ---*/
        volatile unsigned short Reg;
        volatile struct __data_low__ {
            unsigned short data             : 8;
            unsigned short unused           : 8;
        } Bits;
    } Data_low;
    unsigned short unused_Space_1;                  /*--- Adresse 0x6 ---*/
    union _config_ {                                /*--- Adresse 0x8 ---*/
        volatile unsigned short Reg;
        volatile struct __config__ {
            unsigned short interrupt_mask   : 1;
            unsigned short unused_1_11      : 10;
            unsigned short spike_filter     : 3;
            unsigned short unused_15        : 1;
        } Bits;
    } Config;
    unsigned short unused_Space_2;                  /*--- Adresse 0xa ---*/
    union _data_read_ {                             /*--- Adresse 0xc ---*/
        volatile unsigned short Reg;
        volatile struct __data_read__ {
            unsigned short data             : 8;
            unsigned short unused_8_12      : 5;
            unsigned short write_not_allowed: 1;
            unsigned short interrupt        : 1;
            unsigned short Error            : 1;
        } Bits;
    } Data_read;    
    unsigned short unused_Space_3;                  /*--- Adresse 0xe ---*/
    unsigned short clock_divider;                   /*--- Adresse 0x10 ---*/
}; 



        



#endif /*--- #ifndef _hw_i2c_h_ ---*/
