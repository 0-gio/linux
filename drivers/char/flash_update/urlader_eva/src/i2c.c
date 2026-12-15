/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/

#include "sysdefs.h"
#include "hw.h"
#include "i2c.h"
#include "led.h"
#include "load_file.h"

struct _i2c_register        * const I2C_Register = (struct _i2c_register *)&(*(volatile unsigned short *)I2C_BASE);

extern void sio_putc(char chr);
extern void sio_puts(char *chr);
extern void sio_puti(unsigned int value);
extern void InvalidateDCache(void); 
extern void FlushICache(void);
extern void t_set(unsigned int);
extern unsigned int t_get(void);

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
extern unsigned int _edata;
unsigned int i2c_load_start = (unsigned int)&_edata;
Ar7_I2C_Load i2c_load_header;
unsigned int no_load;

const char no_load_text[] = " no load";
const char failed_text[] = "\r\ni2c_load: failed\r\n";

extern unsigned int END_IRAM;
extern unsigned int RAM_START;
extern unsigned int DATA_SIZE;

#if !defined(EEPROM)
#define sio_puti(x)
#endif

/*--- #define DEBUG_I2C ---*/
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_load(void) {

    /*--- if(no_load) { ---*/
        /*--- sio_puts((char *)no_load_text); ---*/
        /*--- ar7_puti(no_load); ---*/
        /*--- return 1; ---*/
    /*--- } ---*/

    sio_puts("read from i2c ");
    /*--- bis zu diesem Zeitpunkt ist kein Cached Memory genutzt ---*/
    /*--- sio_puts("invalidate d cache ..."); ---*/
    InvalidateDCache(); 
    /*--- sio_puts("invalidate i cache ..."); ---*/
    FlushICache();

    i2c_load_start = (unsigned int)&END_IRAM;
    i2c_load_header.Addr = (unsigned int)&RAM_START;
    i2c_load_header.Length = (unsigned int)&DATA_SIZE;

#ifdef DEBUG_I2C
    sio_puts("\r\ni2c_load: start ");
    sio_puti(i2c_load_start);
    sio_puts("\n");
    sio_puti(i2c_load_header.Addr);
    sio_puts("\n");
    sio_puti(i2c_load_header.Length);
    sio_puts("\n");
#endif
    if(i2c_block_read(i2c_load_start, (unsigned char *)i2c_load_header.Addr, i2c_load_header.Length)) {
        sio_puts((char *)failed_text);
        return 1;
    }

    i2c_load_start -= LOAD_ADDR;                /*--- länge der Firmware ---*/
    i2c_load_start += sizeof(Ar7_Ti_I2C_Load);  /*--- länge des Ti ROM Headers ---*/
    i2c_load_start &= 0x7FFF;                   /*--- nur die untersten 15 Bit ---*/


    /*--------------------------------------------------------------------------------------*\
    \*--------------------------------------------------------------------------------------*/
    for( ;; ) {
#ifdef DEBUG_I2C
        sio_puts("\r\ni2c_load: start ");
        sio_puti(i2c_load_start);
#endif
        /*----------------------------------------------------------------------------------*\
         * 16 Byte align bezogen auf die I2C Adresse
        \*----------------------------------------------------------------------------------*/
        i2c_load_start += 15, i2c_load_start &= ~0x0F; /*--- 16 Byte align ---*/
#ifdef DEBUG_I2C
        sio_puti(i2c_load_start);
#endif

        if(i2c_block_read(i2c_load_start, (unsigned char *)&i2c_load_header, sizeof(i2c_load_header))) {
            sio_puts((char *)failed_text);
            return 1;
        }
        if(i2c_load_header.Kennung != I2C_KENNUNG) {
#ifdef DEBUG_I2C
            sio_puts("\r\ni2c_load: ende\r\n");
#endif
            return 0;
        }
        i2c_load_start += sizeof(i2c_load_header);

#ifdef DEBUG_I2C
        sio_puts(" to");
        sio_puti(i2c_load_header.Addr);
#endif

        if(i2c_block_read(i2c_load_start, (unsigned char *)i2c_load_header.Addr, i2c_load_header.Length)) {
            sio_puts((char *)failed_text);
            return 1;
        }

        i2c_load_start += i2c_load_header.Length;
    }
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void wait_msec(unsigned int ms) {
    unsigned int start;

    while (ms--) {
        start = t_get();
        while(t_get() - start < ((MIPS_CLOCK_OHIO / 1000) / 2)) ;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define I2C_WRITE_EN        (1<<11)        /*--- GPIO11 ---*/
#define i2c_dev_address     0

void i2c_init(void) {

    GPIO_R_EN  |= I2C_WRITE_EN;
    GPIO_R_DIR &= ~I2C_WRITE_EN;
    GPIO_R_OUT |= I2C_WRITE_EN;

    CLK_PDCR   &= ~PDCR_BIT_IIC;    /*--- aus dem Powerdown holen ---*/

    RESET_PRCR &= ~IIC_RESET_BIT;
    wait_msec(1);
    RESET_PRCR |= IIC_RESET_BIT;

	/*--- In theory the write allowed bit is cleared if the bus master can ---*/
	/*--- twidle the data line, if not we have a bus fault ---*/
#ifdef DEBUG_I2C
    sio_puts("\n[i2c_init] ");
#endif
    if((i2c_wait(I2C_WRITE) & I2C_DATA_READ_ERROR) == 0) {		
		/*--- Set the divisor of VBUS to the maximum speed allowed ---*/
        I2C_Register->clock_divider = SYSTEM_CLOCK / I2C_CLOCK_DIV_MAX_CLOCK;
        I2C_Register->Config.Reg = I2C_CONFIG_SPIKE_MASK(0) | I2C_CONFIG_IRQ_MASK;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_block_do(
        unsigned int (*i2c_do)(unsigned int, unsigned char *, unsigned int),
        unsigned short eeprom_mem_address, unsigned char *Buffer, unsigned int Length) {
	unsigned int uDevAddr;
    unsigned int ret;
    unsigned char addr[2];


    /*  In small devices the addressing is as follows:
        First, the 16 bit address is written into the EEPROM using
        the device address. Then, bulk read is performed. */

    uDevAddr = (0x50 |					    /* 0  1  0  1  0  0  0	0 */
                (i2c_dev_address & 0x7));  	/* 0  1  0  1  0  a2 a1 a0	*/

    if(i2c_do == i2c_read) {
        /*  Write the address - these two bytes tell the EEPROM
            where the read operation should read from.      */
        addr[0] = eeprom_mem_address >> 8;
        addr[1] = eeprom_mem_address & 0xFF;
        ret = i2c_write(uDevAddr, addr, 2);
        if(ret) return ret;
    }

    wait_msec(20);  /*--- Delay 20Ms ---*/
    ret = (*i2c_do)(uDevAddr, Buffer, Length);      /*--- Bulk read the whole data ---*/
    wait_msec(20);  /*--- Delay 20Ms ---*/

    return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_block_read(unsigned short eeprom_mem_address, unsigned char *ReadBuffer, unsigned int ReadLength) {
    return i2c_block_do(i2c_read, eeprom_mem_address, ReadBuffer, ReadLength);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_block_write(unsigned short eeprom_mem_address, unsigned char *WriteBuffer, unsigned int WriteLength) {
    unsigned int bytes = WriteLength;
    unsigned int count;
    unsigned char tmp[I2C_PAGE_SIZE + 2];
#ifdef DEBUG_I2C
    unsigned int test;

    DebugPrintf("[i2c_block_write] address 0x%x len %d\n", eeprom_mem_address, WriteLength);
#endif
    GPIO_R_OUT &= ~I2C_WRITE_EN;

    while (WriteLength) {
        tmp[0] = eeprom_mem_address >> 8;
        tmp[1] = eeprom_mem_address & 0xFF;
        for(count = 0 ; WriteLength ; ) {
            tmp[2 + count] = *WriteBuffer++;
            eeprom_mem_address++, count++, WriteLength--;
            if((eeprom_mem_address % I2C_PAGE_SIZE) == 0)
                break;
        }
#ifdef DEBUG_I2C
        DebugPrintf("[i2c_block_write] address 0x%x count %d\n", eeprom_mem_address, count + 2);
        test = i2c_block_do(i2c_write, eeprom_mem_address, tmp, count + 2);
        if (test) {
            DebugPrintf("[i2c_block_write] test 0x%x\n",test);
#else
        if (i2c_block_do(i2c_write, eeprom_mem_address, tmp, count + 2)) {
#endif
            return 0;
        }
    }
    GPIO_R_OUT |= I2C_WRITE_EN;

    return bytes;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_read(unsigned int dev_address, unsigned char *ReadData, unsigned int ReadLength) {
	I2C_STATUS_t i2c_int_data;

    i2c_int_data.dp       = ReadData;
    i2c_int_data.is_write = FALSE;
    i2c_int_data.length   = ReadLength;

    if(i2c_wait(I2C_WRITE) & I2C_DATA_READ_ERROR) {
        return I2C_DATA_READ_ERROR;
    }
    I2C_Register->Data_high.Reg = (unsigned short)dev_address | I2C_DATA_HI_READ_MODE;
    return i2c_poll(&i2c_int_data);
} 

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_write(unsigned int dev_address, unsigned char *WriteData, unsigned int WriteLength) {
	I2C_STATUS_t i2c_int_data;

    i2c_int_data.dp        = WriteData;
    i2c_int_data.is_write  = TRUE;
    i2c_int_data.length    = WriteLength;

    if((i2c_wait(I2C_WRITE) & I2C_DATA_READ_ERROR)) {
        sio_puts("[i2c_write] data_error\n");
        return I2C_DATA_READ_ERROR;
    } 
    I2C_Register->Data_high.Reg = (unsigned short)dev_address | I2C_DATA_HI_WRITE_MODE;
    return i2c_poll(&i2c_int_data);
} 

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_wait(unsigned short read_write) {
	unsigned short reg_value;
    signed long start;

    /*--- maximal 10 ms warten ---*/
    start = t_get();
    while((t_get() - start) < ((MIPS_CLOCK_OHIO / 100) / 2)) {

		reg_value = I2C_Register->Data_read.Reg;
        /*--- DebugPrintf("i2c_write_wait 0x%x ", reg_value); ---*/
		if(reg_value & I2C_DATA_READ_ERROR) {               /*--- Error Flag gesetzt ---*/
            /*--- DebugPrintf("exit DATA_READ_ERROR\n"); ---*/
            return I2C_DATA_READ_ERROR | 0x10;
		}
        if(((read_write == I2C_READ) && (reg_value & I2C_DATA_READ_IRQ)) ||
           ((read_write == I2C_WRITE) && ((reg_value & read_write) == 0))) {
            /*--- DebugPrintf("exit OK\n"); ---*/
            return reg_value;
		}
	}	
	
    sio_puts("<exit Timeout>\n");
    return I2C_DATA_READ_ERROR | (read_write >> 16);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int i2c_poll( I2C_STATUS_t *i2c_pkt) {
	register UINT16	reg_value = 0;
    unsigned int error = 0;

    reg_value = i2c_wait(I2C_WRITE);
    if(reg_value & I2C_DATA_READ_ERROR) {
        return I2C_DATA_READ_ERROR | 0x01;
    }

	while(i2c_pkt->length && (error == FALSE)) {
        (i2c_pkt->length)--;

        if(i2c_pkt->is_write) {
            I2C_Register->Data_low.Reg = (unsigned short)*(i2c_pkt->dp);

            reg_value = i2c_wait(I2C_WRITE);
            if(reg_value & I2C_DATA_READ_ERROR) {
                error = reg_value | 0x02;
                break;
            }					
        } else {
            I2C_DATA_LOW = 0x00FF;

            if (!(i2c_pkt->length % 2048))    /*--- nur beim lesen ---*/
                sio_putc('.');

            reg_value = i2c_wait(I2C_READ);
            if(reg_value & I2C_DATA_READ_ERROR) {
                error = reg_value | 0x03;
                break;
            }
            *(i2c_pkt->dp) = (UINT8)(reg_value & I2C_DATA_READ_DATA_MASK);
        }

        (i2c_pkt->dp)++;
	} 

    I2C_Register->Data_high.Bits.end_burst = 1;
    I2C_Register->Data_read.Reg = 0;
    return error;
}
