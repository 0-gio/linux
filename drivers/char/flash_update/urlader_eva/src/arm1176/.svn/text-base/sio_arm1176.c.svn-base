/*-------------------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------------------*/
#include "hw.h"
#include "hw_uart.h"
#include "main.h"

#if defined(USE_DEMOBOARD)
struct _hw_uart * const SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(AVALANCHE_UART1_REGS_BASE));
#else
struct _hw_uart * const SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(AVALANCHE_UART0_REGS_BASE));
#endif

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void init_sio (unsigned int requested_baud) {

    int avbaud;
    unsigned int peripheral_clock = GetSystem_Clock();
    avbaud = (((peripheral_clock) / requested_baud) + 8) >> 4;

	/*--- int baud_divisor; ---*/
	/*--- baud_divisor = (((UART_CLOCK >> 4) + (baudrate>>1)) / baudrate); ---*/

    SIO->ls.Register = 0x03;
	SIO->ie.Register = 0x00;
    SIO->mc.Register = 0x00;
    SIO->iir_fcr.Register = 0x00;               /*--- Set fifo disabled ---*/
    SIO->lc.Register = LCR_BKSE | LCR_WLS_8;    /*--- Set divisor latch ---*/
    SIO->data.Register = avbaud & 0xFF;         /*--- Set baud rate LSB ---*/
    SIO->ie.Register = (avbaud >> 8) & 0xFF;    /*--- Set baud rate MSB ---*/
    SIO->lc.Register = LCR_WLS_8;               /*--- Set word length ---*/
    SIO->mc.Register = 0x0f;                    /*--- Set modem control ---*/
    SIO->iir_fcr.Register = FCR_FIFO_EN | FCR_RXCLR | FCR_TXCLR | DMA_MODE;  /*--- Set fifo enabled(Signal at 4 bytes) ---*/
    SIO->ie.Register = 5;      /*--- enable alle Interrupts ausser TX-Int (fix: for too much work for irq) ---*/

}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void sio_putc(char chr) {
    while(SIO->ls.Bits.thre == 0) ;
    SIO->data.tx.data = chr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_flush(void) {
    while(SIO->ls.Bits.temt == 0)
        ;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int sio_checkc(void) {
    if (SIO->iir_fcr.Bits_iir.no_int == 0) {
        if (SIO->ls.Bits.bi) {
            char tmp;
            tmp = SIO->data.rx.data;
        }
    }
    return SIO->ls.Bits.rx;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char sio_getc(void) {
    while(SIO->ls.Bits.rx == 0)
        ;
    return SIO->data.rx.data;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_puts(char *chr) {
    while(*chr) {
        if (*chr == '\n')   /*--- um VT52 Mode benutzen zu können ---*/
            sio_putc('\r');
        sio_putc(*chr++);
    }
}
