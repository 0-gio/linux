/*------------------------------------------------------------------------------------------*\
 *
 *  $Id: i2c.h 1.5 2004/03/29 13:24:08Z mpommerenke Exp $
 *
 *  $Log: i2c.h $
 *  Revision 1.5  2004/03/29 13:24:08Z  mpommerenke
 *  Revision 1.4  2004/02/13 15:30:33Z  mpommerenke
 *  Revision 1.3  2004/02/04 17:33:00Z  mpommerenke
 *  Revision 1.2  2004/01/30 12:27:06Z  mpommerenke
 *
\*------------------------------------------------------------------------------------------*/
#ifndef _i2c_h_
#define _i2c_h_


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
typedef struct i2c_int_status {
	unsigned char	*dp;
	unsigned int    length;
	unsigned int	is_write;
	unsigned int	status; /* TRUE = ok, FALSE = error */
} I2C_STATUS_t;


typedef struct i2c_load_header {
    unsigned int kennung;
#define I2C_KENNUNG     0xabcd1423
    unsigned int length;
    unsigned int dest;
} I2C_LOAD_HEADER_t;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void i2c_init(void);
unsigned int i2c_load(void);
unsigned int i2c_block_read(unsigned short eeprom_mem_address, unsigned char *ReadBuffer, unsigned int ReadLength);
unsigned int i2c_block_write(unsigned short eeprom_mem_address, unsigned char *WriteBuffer, unsigned int WriteLength);
unsigned int i2c_read(unsigned int dev_address, unsigned char *ReadData, unsigned int ReadLength);
unsigned int i2c_write(unsigned int dev_address, unsigned char *WriteData, unsigned int WriteLength);
unsigned int i2c_write_wait(void);
unsigned int i2c_data_wait(void);
unsigned int i2c_wait(unsigned short);
unsigned int i2c_poll( I2C_STATUS_t *i2c_pkt);

/*------------------------------------------------------------------------------------------*\
 * für Davinci
\*------------------------------------------------------------------------------------------*/
int i2c_write_byte(unsigned char slave_address, unsigned char data);
int i2c_read_byte(unsigned char slave_address, unsigned char data);

#endif /*--- #ifndef _i2c_h_ ---*/
