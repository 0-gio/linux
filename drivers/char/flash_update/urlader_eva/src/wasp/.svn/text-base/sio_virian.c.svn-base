
#include "_stdio.h"
#include "hw.h"
#include "wasp.h"
#include "ar9344_soc.h"

#define		REG_OFFSET		4

/* === END OF CONFIG === */

/* register offset */
#define         OFS_RCV_BUFFER          (0*REG_OFFSET)
#define         OFS_TRANS_HOLD          (0*REG_OFFSET)
#define         OFS_SEND_BUFFER         (0*REG_OFFSET)
#define         OFS_INTR_ENABLE         (1*REG_OFFSET)
#define         OFS_INTR_ID             (2*REG_OFFSET)
#define         OFS_DATA_FORMAT         (3*REG_OFFSET)
#define         OFS_LINE_CONTROL        (3*REG_OFFSET)
#define         OFS_MODEM_CONTROL       (4*REG_OFFSET)
#define         OFS_RS232_OUTPUT        (4*REG_OFFSET)
#define         OFS_LINE_STATUS         (5*REG_OFFSET)
#define         OFS_MODEM_STATUS        (6*REG_OFFSET)
#define         OFS_RS232_INPUT         (6*REG_OFFSET)
#define         OFS_SCRATCH_PAD         (7*REG_OFFSET)

#define         OFS_DIVISOR_LSB         (0*REG_OFFSET)
#define         OFS_DIVISOR_MSB         (1*REG_OFFSET)

#define         UART16550_READ(y)       ar7240_reg_rd((AR9344_UART_BASE+y))
#define         UART16550_WRITE(x, z)   ar7240_reg_wr((AR9344_UART_BASE+x), z)

#ifndef FLASH_UPDATE_DRIVER
void init_sio(unsigned int baudrate) {

    u32 div;

#if defined(USE_40MHZ)
    u32 systemclock = MHZ(40);          /*--- der UART ist nicht vom AHB-Clock abgeleitet ---*/
#else
    u32 systemclock = MHZ(25);          /*--- der UART ist nicht vom AHB-Clock abgeleitet ---*/
#endif

    div  = (systemclock/(16 * baudrate));

    /* set DIAB bit */
    UART16550_WRITE(OFS_LINE_CONTROL, 0x80);
        
    /* set divisor */
    UART16550_WRITE(OFS_DIVISOR_LSB, (div & 0xff));
    UART16550_WRITE(OFS_DIVISOR_MSB, ((div >> 8) & 0xff));

    /* clear DIAB bit*/ 
    UART16550_WRITE(OFS_LINE_CONTROL, 0x00);

    /* set data format */
    UART16550_WRITE(OFS_DATA_FORMAT, 0x3);

    UART16550_WRITE(OFS_INTR_ENABLE, 0);
}
#endif

unsigned int sio_checkc (void) {
    return(UART16550_READ(OFS_LINE_STATUS) & 0x1);
}

char sio_getc(void) {
    while(!sio_checkc());

    return UART16550_READ(OFS_RCV_BUFFER);
}


void sio_putc(u8 byte) {
    if (byte == '\n') sio_putc ('\r');

    while (((UART16550_READ(OFS_LINE_STATUS)) & 0x20) == 0x0);
    UART16550_WRITE(OFS_SEND_BUFFER, byte);
}

void sio_puts (const char *s) {
	while (*s) {
		sio_putc (*s++);
	}
}

void sio_flush(void) {

}
