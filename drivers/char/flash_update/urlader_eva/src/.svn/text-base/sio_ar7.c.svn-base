/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#include "sysdefs.h"
#include "hw.h"
#include "target.h"
#include "urlader_config.h"
#include "main.h"

#if defined(CONFIG_UART2)
struct _hw_uart * SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(UARTB_BASE));
#else
struct _hw_uart * SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(UARTA_BASE));
#endif

#ifdef FLASH_UPDATE_DRIVER
void set_uart_address(unsigned int base_address) {

    SIO = (struct _hw_uart *)&(*(volatile unsigned int *)(base_address));

}
#endif
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef EEPROM
extern void sio_putc(char chr) __attribute__ ((section(".startup")));
void (*_sio_putc)(char chr) = &sio_putc;

void _sio_putc_(char chr) {
    (*_sio_putc)(chr);
}
#endif
void sio_putc(char chr) {
    while(SIO->ls.Bits.thre == 0)
        ;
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
#ifdef EEPROM
extern void sio_puts(char *chr) __attribute__ ((section(".startup")));
void (*_sio_puts)(char *chr) = &sio_puts;

void _sio_puts_(char *chr) {
    (*_sio_puts)(chr);
}
#endif
void sio_puts(char *chr) {
    while(*chr) {
        if (*chr == '\n')   /*--- um VT52 Mode benutzen zu können ---*/
            sio_putc('\r');
        sio_putc(*chr++);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef EEPROM
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_put_(unsigned int value, unsigned int anzahl) __attribute__ ((section(".startup")));
void sio_put_(unsigned int value, unsigned int anzahl) {
    int i;
    sio_puts(" 0x");
    for(i = anzahl ; i >= 0 ; i--) {
        int ch = (value >> (i * 4)) & 0x0F;
        if(ch > 9)
            sio_putc(ch - 10 + 'A');
        else
            sio_putc(ch + '0');
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_puti(unsigned int value) __attribute__ ((section(".startup")));
void sio_puti(unsigned int value) {
    sio_put_(value, 7);
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef FLASH_UPDATE_DRIVER
#ifdef EEPROM
void init_sio(unsigned int requested_baud) __attribute__ ((section(".startup")));
#endif
void init_sio(unsigned int requested_baud) {
    /*--- char ctmp; ---*/
    int avbaud;
    unsigned int peripheral_clock = GetSystem_Clock();
    avbaud = (((peripheral_clock) / requested_baud) + 8) >> 4;

    SIO->ls.Register = 0x03;                    /*--- Clear Divisor latch ---*/
    SIO->ie.Register = 0x00;                    /*--- Disable all interrupts ---*/
    SIO->mc.Register = 0x00;                    /*--- Set modem control ---*/
    SIO->iir_fcr.Register = 0x00;               /*--- Set fifo disabled ---*/
    SIO->lc.Register = (unsigned char)0x83;     /*--- Set divisor latch ---*/
    SIO->data.Register = avbaud;                /*--- Set baud rate LSB ---*/
    SIO->ie.Register = (avbaud >> 8);           /*--- Set baud rate MSB ---*/
    SIO->lc.Register = 0x03;                    /*--- Set word length ---*/
    SIO->mc.Register = 0x0f;                    /*--- Set modem control ---*/
    SIO->iir_fcr.Register = 0x49;               /*--- Set fifo enabled(Signal at 4 bytes) ---*/
    SIO->ie.Register = 5;      /*--- enable alle Interrupts ausser TX-Int (fix: for too much work for irq) ---*/

    /*--- ctmp  = SIO->ls.Register; ---*/                   /*--- dummy auslesen von registern ---*/
    /*--- ctmp |= SIO->data.rx.data; ---*/
    /*--- ctmp |= SIO->ms.Register; ---*/
    /*--- ctmp |= SIO->iir_fcr.Register; ---*/
}
#endif /*--- #ifndef FLASH_UPDATE_DRIVER ---*/
