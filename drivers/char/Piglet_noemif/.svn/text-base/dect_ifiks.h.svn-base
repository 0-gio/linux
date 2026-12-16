/*--------------------------------------------------------------------------------*\
 * Hardware-spezifisch fuer Ikanos
\*--------------------------------------------------------------------------------*/
#ifndef __dect_ifiks__
#define __dect_ifiks__

#define HW_UARTREGBASESIZE  sizeof(struct _hw_uart)
/*--------------------------------------------------------------------------------*\
 * setrdtd_func: UART-RD/TD als Function-Pin 
\*--------------------------------------------------------------------------------*/
static inline int dectuart_baud(int baudrate, int setrdtd_func __attribute__((unused))) {
    int baud            = ((avm_get_clock(avm_clock_id_system) / baudrate) + 8) >> 4;
    /*--- printk("dect_uart: init uart baud: %d(%d %d)\n", baudrate, baud,  avm_get_clock(avm_clock_id_system)); ---*/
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
/*--------------------------------------------------------------------------------*\
 * dummy: clockchange nicht moeglich
\*--------------------------------------------------------------------------------*/
static inline void dectuart_baudreinit(void) {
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

    U->ie.Register =  0;
    if(option) {
        /*--- hat keine FIFO! -> nicht enablen ---*/
        U->ie.Bits.erbi             =  1;       /*--- rx-irq enable ---*/ 
    }
    while(dectuart_rxavail(&data)) {
            ; /*--- flush ---*/
    }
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
\*--------------------------------------------------------------------------------*/
static inline void dect_gpio_rd(unsigned int reset) {
    /*--- Dummy ---*/
}
#endif/*--- #ifndef __dect_ifiks__ ---*/
