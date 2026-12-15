/*--------------------------------------------------------------------------------------*\

    $Id: serial.h 1.3 2004/11/05 15:17:35Z strevisany Exp $

    $Log: serial.h $
    Revision 1.3  2004/11/05 15:17:35Z  strevisany
    Revision 1.2  2004/11/01 12:07:27Z  strevisany
    Revision 1.1  2004/05/11 14:27:59Z  mbahr
    Initial revision
    Revision 1.3  2004/04/26 08:59:39Z  mbahr
    Revision 1.2  2004/04/21 10:56:59Z  mbahr
    Revision 1.1  2004/04/20 11:54:49Z  mbahr
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef _SERIAL_H_
#define _SERIAL_H_


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void init_sio(unsigned int Baud);
void serial_RestoreBaud(void);

unsigned int serial_txready(void);
unsigned int serial_txempty(void);
void sio_putc(char ch);
void sio_flush(void);
char sio_getc(void);
unsigned int sio_checkc(void); 
void serial_puts_withWDTrigger(char *s);
void sio_puts(char *s);
unsigned int serial_checkbreak(void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int serial_rxready(void);


#endif /*--- #ifndef _SERIAL_H_ ---*/
