/*--------------------------------------------------------------------------------*\
 * Hardware-spezifisch fuer UR8
\*--------------------------------------------------------------------------------*/
#ifndef __dect_ifur8__
#define __dect_ifur8__

#define HW_UARTREGBASESIZE  sizeof(struct _hw_uart)

static unsigned int last_baudrate;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#if defined(CONFIG_UR8_CLOCK_SWITCH)
static unsigned int ldectuart_clock_notify(enum _avm_clock_id clock_id, unsigned int new_clk) {
    if(last_baudrate == 0) {
        return 0;
    }
    if(clock_id == avm_clock_id_peripheral) {
        struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;
        unsigned int baud = (new_clk / last_baudrate + 8) >> 4;
        unsigned long flags = piglet_lock();
        U->lc.Bits.dlab = 1;
        U->data.tx.data = baud;
        U->ie.Register  = baud >> 8;
        U->lc.Bits.dlab = 0;
        piglet_unlock(flags);
    }
    return 0;
}
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/

/*--------------------------------------------------------------------------------*\
 * setrdtd_func: UART-RD/TD als Function-Pin 
\*--------------------------------------------------------------------------------*/
static inline int dectuart_baud(int baudrate, int setrdtd_func __attribute__((unused))) {
    int baud;
#if defined(CONFIG_UR8_CLOCK_SWITCH)
#if 0
    if(setrdtd_func) {
        volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
        hw_gpio->Direction.Bits.uart1_td = GPIO_INPUT_PIN, hw_gpio->Enable.Bits.uart1_td = GPIO_PIN;
        hw_gpio->Enable.Bits.uart1_rd = FUNCTION_PIN;
    }
#endif
    baud            = ((avm_get_clock_notify(avm_clock_id_peripheral, ldectuart_clock_notify) / baudrate) + 8) >> 4;
    /*--- printk("dect_uart: init uart baud: %d(%d %d)\n", baudrate, baud,  avm_get_clock(avm_clock_id_peripheral)); ---*/
#else /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
    baud            = ((avm_get_clock(avm_clock_id_peripheral) / baudrate) + 8) >> 4;
#endif /*--- #else ---*/ /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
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
        timeout = msecs_to_jiffies(timeout);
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
    /*--- printk("<[%d]read: %x>", jiffies, val); ---*/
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
\*--------------------------------------------------------------------------------*/
static inline void dectuart_baudreinit(void) {
}
/*--------------------------------------------------------------------------------*\
 * option: != 0 FIFO an und Rx-Irq an
\*--------------------------------------------------------------------------------*/
static inline void dectuart_init(unsigned int baudrate, int option) {
    unsigned char data;
    unsigned int baud;
    unsigned long flags;
    struct _hw_uart *U = (struct _hw_uart *)DECT_UART_BASE;

    last_baudrate = baudrate;
    flags = piglet_lock();
    baud = dectuart_baud(baudrate, option);
    U->iir_fcr.Bits_fcr.fen     =  0;       /*--- fifo disabled ---*/ 
    U->lc.Bits.ws   = 3;   /*--- 8 Bit ---*/
    U->lc.Bits.dlab = 1;
    U->data.tx.data = baud;
    U->ie.Register  = baud >> 8;
    U->lc.Bits.dlab = 0;

    /*--- folgender Block muss beim UR8 unbedingt ausgefuehrt werden: ---*/
    U->iir_fcr.Bits_fcr.rxrst   =  1;
    U->iir_fcr.Bits_fcr.txrst   =  1;
    U->iir_fcr.Bits_fcr.dmam    =  0;
    U->iir_fcr.Bits_fcr.rxtrg   =  0;
    U->ie.Register  =  0;

    if(option) {
        U->iir_fcr.Bits_fcr.fen     =  1;       /*--- fifo enabled ---*/ 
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

#if defined(CONFIG_UR8_CLOCK_SWITCH)
    avm_set_clock_notify(avm_clock_id_cpu, ldectuart_clock_notify, 0);
#endif /*--- #if defined(CONFIG_UR8_CLOCK_SWITCH) ---*/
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
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
    unsigned long flags = piglet_lock();
    R->Bits.uart1_unreset = 1;
    hw_gpio->Direction.Bits.uart1_td = GPIO_OUTPUT_PIN, hw_gpio->Enable.Bits.uart1_td = FUNCTION_PIN;
    hw_gpio->Enable.Bits.uart1_rd = FUNCTION_PIN;
    piglet_unlock(flags);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioexit(void) {
    volatile union _hw_non_reset *R = (union _hw_non_reset *)UR8_RESET_BASE;
    unsigned long flags = piglet_lock();
    R->Bits.uart1_unreset = 0;
    piglet_unlock(flags);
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
    volatile struct _hw_gpio *hw_gpio = (struct _hw_gpio *)UR8_GPIO_BASE;
    unsigned long flags = piglet_lock();
    if(reset) {
        hw_gpio->Direction.Bits.uart1_rd = GPIO_OUTPUT_PIN, hw_gpio->Enable.Bits.uart1_rd = GPIO_PIN;
        hw_gpio->OutputData.Bits.uart1_rd = 0;
    } else {
        hw_gpio->Enable.Bits.uart1_rd = FUNCTION_PIN;
    }
    piglet_unlock(flags);
}
#endif/*--- #ifndef __dect_ifur8__ ---*/
