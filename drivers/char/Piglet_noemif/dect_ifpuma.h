/*--------------------------------------------------------------------------------*\
 * Hardware-spezifisch fuer PUMA
\*--------------------------------------------------------------------------------*/
#ifndef __dect_ifpuma__
#define __dect_ifpuma__

#define HW_UARTREGBASESIZE  sizeof(struct _hw_uart)
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_baud(int baudrate, int setrdtd_func __attribute__((unused))) {
    int baud;
    baud            = ((avm_get_clock(avm_clock_id_vbus) / baudrate) + 8) >> 4;
    /*--- printk("dect_uart: init uart baud: %d(%d %d)\n", baudrate, baud,  avm_get_clock(avm_clock_id_vbus)); ---*/
    return baud;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_putchar(char c) {
    struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;

     while((U->ls.Register & SIO_LS_TI) == 0) 
                ;
     U->data.tx.data = c;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned int dectuart_getchar(unsigned int timeout) {
    unsigned int val;
    struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;
    if(timeout) {
        timeout = msecs_to_jiffies(timeout) + 1;
    }
    while(((U->ls.Register & SIO_LS_RX) == 0)) {
        if(timeout-- == 0) {
            return (unsigned int)-1;
        }
        if(U->ls.Register & SIO_LS_FE) {
            printk("<FE>");
            val = U->data.rx.data;
        }
        /*--- udelay(250); ---*/
        mdelay(jiffies_to_msecs(1));
    }
    val = U->data.rx.data;
    msleep(10);  /*--- der DECT-Uart ist gnadenlos ueberfordert, wenn wir zu schnell antworten ---*/
    return val;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_rxavail(unsigned char *data) {
    struct _hw_uart *U    = (struct _hw_uart *)DECT_UART_BASE;
    if(U->ls.Register & SIO_LS_RX) {
        *data = U->data.rx.data;
        return 1;
    }
    return 0;
}
static int last_baudrate;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_baudreinit(void) {
    unsigned long flags;
    unsigned int baud;
    struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;
    if(last_baudrate == 0) {
        return;
    }
    baud = dectuart_baud(last_baudrate, 0);
    flags = piglet_lock();
    U->lc.Bits.dlab = 1;
    U->data.tx.data = baud;
    U->ie.Register  = baud >> 8;
    U->lc.Bits.dlab = 0;
    piglet_unlock(flags);
}
/*--------------------------------------------------------------------------------*\
 * option: != 0 FIFO an und Rx-Irq an
\*--------------------------------------------------------------------------------*/
static inline void dectuart_init(unsigned int baudrate, int option) {
    unsigned int baud;
    unsigned long flags;
    unsigned char data;

    struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;

    flags = piglet_lock();
    baud = dectuart_baud(baudrate, 0);
    U->iir_fcr.Bits_fcr.fen     =  0;       /*--- fifo disabled ---*/ 
    U->lc.Bits.ws   = 3;   /*--- 8 Bit ---*/
    U->lc.Bits.dlab = 1;
    U->data.tx.data = baud;
    U->ie.Register  = baud >> 8;
    U->lc.Bits.dlab = 0;

    U->ie.Register  =  0;
    if(option) {
        U->iir_fcr.Bits_fcr.rxrst   =  1;
        U->iir_fcr.Bits_fcr.txrst   =  1;
        U->iir_fcr.Bits_fcr.dmam    =  0;
        U->iir_fcr.Bits_fcr.rxtrg   =  3;
        U->iir_fcr.Bits_fcr.fen     =  1;       /*--- fifo enabled ---*/ 
        U->ie.Bits.erbi             =  1;       /*--- rx-irq enable ---*/ 
    }
    while(dectuart_rxavail(&data)) {
            ; /*--- flush ---*/
    }
    last_baudrate = baudrate;
    piglet_unlock(flags);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_exit(void) {
    unsigned long flags;
    struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;
    flags = piglet_lock();
    U->iir_fcr.Bits_fcr.fen     =  0;       /*--- fifo disabled ---*/ 
    U->ie.Register              =  0;       /*--- irqs off ---*/
    piglet_unlock(flags);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_rxirqstatus(void) {
    struct _hw_uart *U    = (struct _hw_uart *)DECT_UART_BASE;
    if(!U->iir_fcr.Bits_iir.no_int) {
        U->ie.Bits.erbi  =  0;       /*--- rx-irq disable ---*/ 
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_rxirqenable(void) {
    struct _hw_uart *U    = (struct _hw_uart *)DECT_UART_BASE;
    U->ie.Bits.erbi  =  1;       /*--- rx-irq enable ---*/ 
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioinit(void) {
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioexit(void) {
}
/*--------------------------------------------------------------------------------*\
 * bei shared Nutzung des UART
\*--------------------------------------------------------------------------------*/
static inline void dect_uartcontext(int mode __attribute__((unused))){
}
/*--------------------------------------------------------------------------------*\
 * DECT-Reset
\*--------------------------------------------------------------------------------*/
static inline void dect_gpio_r(unsigned int reset) {
    if(GPIO_DECTRESET() != -1) {
        if(reset) {
            avm_gpio_ctrl(GPIO_DECTRESET(), GPIO_PIN, GPIO_OUTPUT_PIN);
            avm_gpio_out_bit(GPIO_DECTRESET() , 0);  /*--- DECT-Reset ---*/
        } else {
            avm_gpio_out_bit(GPIO_DECTRESET(), 1);
        }
    }
}
/*--------------------------------------------------------------------------------*\
 * Uart-RD ziehen
 * aktuell fuer 6312 ueber anderen GPIO, da UART1-RxPin nicht GPIO-faehig 
\*--------------------------------------------------------------------------------*/
static inline void dect_gpio_rd(unsigned int reset __attribute__((unused))) {
    if(GPIO_DECT_RD() != -1) {
        if(reset) {
            /*--- als Output-GPIO und auf 0 ziehen ---*/
            /*--- printk("dect_uart: set rd(%d) to 0\n", GPIO_DECT_RD()); ---*/
            avm_gpio_ctrl(GPIO_DECT_RD(), GPIO_PIN, GPIO_OUTPUT_PIN);
            avm_gpio_out_bit(GPIO_DECT_RD() , 0);
        } else {
            /*--- UART-Rx wieder nutzbar ---*/
            /*--- printk("dect_uart: set rd(%d) to input\n", GPIO_DECT_RD()); ---*/
            avm_gpio_ctrl(GPIO_DECT_RD(), GPIO_PIN, GPIO_INPUT_PIN);
        }
    } 
}
#endif/*--- #ifndef __dect_ifpuma__ ---*/
