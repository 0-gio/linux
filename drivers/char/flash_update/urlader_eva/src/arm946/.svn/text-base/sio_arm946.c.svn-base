/*-------------------------------------------------------------------------------------*\

  aus aladin4/hardware/src/serial.c     angepasst für EVA- Urlader
  
    Revision 1.11  2004/11/05 15:17:36Z  strevisany

\*-------------------------------------------------------------------------------------*/

#include "sysdefs.h"
#include "asm/hardware.h"
#include "arm.h"

static unsigned int BaudRate;
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void init_sio(unsigned int Baud) {
    unsigned char Dummy;

	if (BaudRate == Baud) return;
	BaudRate = Baud;

	Baud = UBIK2_BAUD(GetCPU_Clock(), Baud);

    ubik2_ioarea_uart->UARTCR    = 0;                   /*--- disable UART ---*/
    ubik2_ioarea_uart->UARTDMACR = 0;                   /*--- disable DMA if enabled ---*/

	GPIO_Enable(UBIK2_GPDIS0_URXD_I | UBIK2_GPDIS0_UTXD_O, 0); 

	while (!(ubik2_ioarea_uart->UARTFR & (UBIK2_UARTFR_TXFE | UBIK2_UARTFR_RXFE))) {
        Dummy = ubik2_ioarea_uart->UARTDR;                      /*--- wait for end of reception of the current character ---*/
    }
    ubik2_ioarea_uart->UARTLCR_H = 0;                            /*--- Flush FIFO ---*/

    ubik2_ioarea_uart->UARTIBRD  = Baud >> 8;                   
    ubik2_ioarea_uart->UARTFBRD  = Baud & 0xFF;                  /*--- Baud VOR LCR_H setzen !!! ---*/
    ubik2_ioarea_uart->UARTLCR_H = UBIK2_UARTLCR_H_WLEN_8BIT |   /*--- non parity, 8 databits 1 stopbit ---*/
                                   UBIK2_UARTLCR_H_FEN;          /*--- FIfOs enabled ---*/             
                                                
	ubik2_ioarea_uart->UARTICR   = (unsigned short)-1; 			 /*--- clear all irq ---*/
	ubik2_ioarea_uart->UARTIMSC  = 0; 			   				 /*--- mask all irq ---*/
    ubik2_ioarea_uart->UARTCR    = UBIK2_UARTCR_UART_EN  |          
                                   UBIK2_UARTCR_UART_TXE |
                                   UBIK2_UARTCR_UART_RXE;        /*--- enable UART with --*/        
	ubik2_ioarea_uart->UARTDR    = 0;                            /*--- clear last break ---*/

	GPIO_TestSerialDebug(0);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void serial_RestoreBaud(void) {
	unsigned int Baud;

	if (BaudRate == 0) return;
	Baud = UBIK2_BAUD(GetCPU_Clock(), BaudRate);
    ubik2_ioarea_uart->UARTIBRD  = Baud >> 8;                   
    ubik2_ioarea_uart->UARTFBRD  = Baud & 0xFF;                  /*--- Baud VOR LCR_H setzen !!! ---*/
}

/*---------------------------------------------------------------------------------*\
 * serial_rxready
\*---------------------------------------------------------------------------------*/
unsigned int sio_checkc(void) {
    return (ubik2_ioarea_uart->UARTFR & UBIK2_UARTFR_RXFE) ? FALSE : TRUE;
}

/*---------------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------------*/
unsigned int serial_txready(void) {

    unsigned int status = ubik2_ioarea_uart->UARTFR;

    if (status & UBIK2_UARTFR_TXFF) {
        return FALSE;
    }
    if (status & UBIK2_UARTFR_TXFE) {
        return 2;
    }
    return TRUE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int serial_txempty(void) {
    if ((ubik2_ioarea_uart->UARTFR & (UBIK2_UARTFR_TXFE | UBIK2_UARTFR_BUSY)) == UBIK2_UARTFR_TXFE) {
        return TRUE;
    }
    return FALSE;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void sio_flush(void) {
    while ((ubik2_ioarea_uart->UARTFR & UBIK2_UARTFR_TXFE) == 0);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void sio_putc(char ch) {
    for( ;; ) {
        switch(serial_txready()) {
        case 0:
        	break;
        case 2:
            /*--- GPIO_TestSerialDebug(0); ---*/
        default:
            ubik2_ioarea_uart->UARTDR = (unsigned char)ch;
            return;
        }
    }
}

/*---------------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------------*/
#ifndef URLADER
void serial_puts_withWDTrigger(char *s) {
    while(*s) {
        if(*s == '\n') {
            serial_putc('\r');
        }
#if !defined(BOOT)
		Watchdog_Retrigger();
#endif /*--- #if !defined(BOOT) ---*/
        serial_putc(*s++);
    }
}
#endif

/*---------------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------------*/
void sio_puts(char *s) {
    while(*s) {
        if(*s == '\n')
            sio_putc('\r');
        sio_putc(*s++);
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char sio_getc(void) {

    while (ubik2_ioarea_uart->UARTFR & UBIK2_UARTFR_RXFE) 
        ;
    return ubik2_ioarea_uart->UARTDR;
}

/*---------------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------------*/
unsigned int serial_checkbreak(void) {

    if (ubik2_ioarea_uart->UARTRIS & UBIK2_UARTIMSC_BEIM) {
 		/*--- clear last break ---*/
		unsigned int tmp;
        unsigned int Wert = ubik2_ioarea_systemservices->IEN_IRQ.Register;
        ubik2_ioarea_systemservices->IEN_IRQ.Register = 0;

        ubik2_ioarea_uart->UARTCR |= UBIK2_UARTCR_UART_LOOP;
        /*--- clear irq ---*/
        ubik2_ioarea_uart->UARTICR = UBIK2_UARTICR_RXIC | UBIK2_UARTICR_RTIC | UBIK2_UARTICR_FEIC |
                                     UBIK2_UARTICR_PEIC | UBIK2_UARTICR_BEIC | UBIK2_UARTICR_OEIC; 			  

        ubik2_ioarea_uart->UARTDR = 0;      /*--- clear last break ---*/
		tmp = 0;
		while (!serial_txempty() || sio_checkc()) sio_getc();
        
        /*--- clear irq ---*/
        ubik2_ioarea_uart->UARTICR = UBIK2_UARTICR_RXIC | UBIK2_UARTICR_RTIC | UBIK2_UARTICR_FEIC |
                                     UBIK2_UARTICR_PEIC | UBIK2_UARTICR_BEIC | UBIK2_UARTICR_OEIC; 			  

        ubik2_ioarea_uart->UARTCR &= ~UBIK2_UARTCR_UART_LOOP;

        ubik2_ioarea_systemservices->IEN_IRQ.Register = Wert;
        return TRUE;
    }
    return FALSE;
}

