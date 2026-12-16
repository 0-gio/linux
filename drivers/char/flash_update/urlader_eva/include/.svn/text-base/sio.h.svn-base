/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _sio_h_
#define _sio_h_

#ifdef EEPROM
#define sio_puts _sio_puts_         /*--- map functioncall ---*/
#define sio_putc _sio_putc_         /*--- map functioncall ---*/
#endif
void sio_putc(char chr);
char sio_getc(void);
unsigned int sio_checkc(void);
void sio_flush(void);
void sio_puts(char *chr);
void sio_puti(unsigned int value);
void sio_putb(unsigned int value);
void init_sio(unsigned int baud);

#endif /*--- #ifndef _sio_h_ ---*/
