/*--------------------------------------------------------------------------------*\
 * Hardware-spezifisch fuer AR934x
\*--------------------------------------------------------------------------------*/
#ifndef __dect_ifar934x_h__
#define __dect_ifar934x_h__

#include <atheros_uart.h>

#define HW_UARTREGBASESIZE  sizeof(struct _hw_uart)

#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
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
#endif
/*--------------------------------------------------------------------------------*\
 * setrdtd_func: UART-RD/TD als Function-Pin 
\*--------------------------------------------------------------------------------*/
static inline int dectuart_baud(int baudrate, int setrdtd_func __attribute__((unused))) {
    int baud;
    baud            = ((avm_get_clock(avm_clock_id_peripheral) / baudrate) + 8) >> 4;
    /*--- printk("dect_uart: init uart baud: %d(%d %d)\n", baudrate, baud, ath_uart_freq); ---*/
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
    /*--- printk("<[%lu]read: %x %p %x>", jiffies, val, &U->ls.Register, U->ls.Register); ---*/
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


    flags = piglet_lock();

    baud = dectuart_baud(baudrate, option);

    U->lc.Bits.ws   = 3;   /*--- 8 Bit ---*/
    U->lc.Bits.dlab = 1;
    U->data.tx.data = baud;
    U->ie.Register  = baud >> 8;
    U->lc.Bits.dlab = 0;
    /*--- U->lc.Bits.stb =  0;     ---*//*--- 2 Stopbits ---*/

    /*--- folgender Block muss beim Wasp unbedingt ausgefuehrt werden: ---*/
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

    /*--- avm_set_clock_notify(avm_clock_id_cpu, ldectuart_clock_notify, 0); ---*/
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
#if 0
    printk( KERN_ERR "[%s] GPIO register dump:\n", __FUNCTION__);
    printk( KERN_ERR "    ATH_GPIO_OE           = 0x%x\n", ath_reg_rd(ATH_GPIO_OE));
    printk( KERN_ERR "    ATH_GPIO_IN           = 0x%x\n", ath_reg_rd(ATH_GPIO_IN));
    printk( KERN_ERR "    ATH_GPIO_OUT          = 0x%x\n", ath_reg_rd(ATH_GPIO_OUT));
    printk( KERN_ERR "    ATH_GPIO_SET          = 0x%x\n", ath_reg_rd(ATH_GPIO_SET));
    printk( KERN_ERR "    ATH_GPIO_CLEAR        = 0x%x\n", ath_reg_rd(ATH_GPIO_CLEAR));
    printk( KERN_ERR "    ATH_GPIO_INT_ENABLE   = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_ENABLE));
    printk( KERN_ERR "    ATH_GPIO_INT_TYPE     = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_TYPE));
    printk( KERN_ERR "    ATH_GPIO_INT_POLARITY = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_POLARITY));
    printk( KERN_ERR "    ATH_GPIO_INT_PENDING  = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_PENDING));
    printk( KERN_ERR "    ATH_GPIO_INT_MASK     = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_MASK));
    printk( KERN_ERR "    ATH_GPIO_FUNCTIONS    = 0x%x\n", ath_reg_rd(ATH_GPIO_FUNCTIONS));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION2= 0x%x\n", ath_reg_rd(ATH_GPIO_OUT_FUNCTION2));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE0   = 0x%x\n", ath_reg_rd(ATH_GPIO_IN_ENABLE0));
#endif
    /*--- DECT_RST-GPIO auf 0 (kein Muxing) ---*/
    ath_reg_wr(ATH_GPIO_OUT_FUNCTION2, ath_reg_rd(ATH_GPIO_OUT_FUNCTION2) & ~ATH_GPIO_OUT_FUNCTION2_ENABLE_GPIO_11(0xFF));
}
/*--------------------------------------------------------------------------------*\
 * bei shared Nutzung des UART
 * mode: 0 exit 1 init
\*--------------------------------------------------------------------------------*/
static inline void dect_uartcontext(int mode){
    /*--- static unsigned int restore_baud, restore_ie; ---*/
    if(mode == 0) {
        unsigned long flags;
        struct _hw_uart *U    = (struct _hw_uart *)DECT_UART_BASE;
        flags = piglet_lock();
        U->iir_fcr.Bits_fcr.fen     =  1;       /*--- fifo enabled ---*/ 
        piglet_unlock(flags);
        uart_avm_console_start();
    } else {
        msleep(10);
        __printk("\n\x1b[5;38m\n[piglet]===== shared usage of UART (DECT and CONSOLE) - unusual characters shown: ====\n\n\x1b[8m");
        uart_avm_console_stop();
        printk("\n\x1b[2J\n\x1b[0;0H\n\x1b[5;38m[piglet]===== end of shared usage of UART (DECT and CONSOLE) ====\n\x1b[0m");
    }
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioexit(void) {
#if 0
    printk( KERN_ERR "[%s] GPIO register dump:\n", __FUNCTION__);
    printk( KERN_ERR "    ATH_GPIO_OE           = 0x%x\n", ath_reg_rd(ATH_GPIO_OE));
    printk( KERN_ERR "    ATH_GPIO_IN           = 0x%x\n", ath_reg_rd(ATH_GPIO_IN));
    printk( KERN_ERR "    ATH_GPIO_OUT          = 0x%x\n", ath_reg_rd(ATH_GPIO_OUT));
    printk( KERN_ERR "    ATH_GPIO_SET          = 0x%x\n", ath_reg_rd(ATH_GPIO_SET));
    printk( KERN_ERR "    ATH_GPIO_CLEAR        = 0x%x\n", ath_reg_rd(ATH_GPIO_CLEAR));
    printk( KERN_ERR "    ATH_GPIO_INT_ENABLE   = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_ENABLE));
    printk( KERN_ERR "    ATH_GPIO_INT_TYPE     = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_TYPE));
    printk( KERN_ERR "    ATH_GPIO_INT_POLARITY = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_POLARITY));
    printk( KERN_ERR "    ATH_GPIO_INT_PENDING  = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_PENDING));
    printk( KERN_ERR "    ATH_GPIO_INT_MASK     = 0x%x\n", ath_reg_rd(ATH_GPIO_INT_MASK));
    printk( KERN_ERR "    ATH_GPIO_FUNCTIONS    = 0x%x\n", ath_reg_rd(ATH_GPIO_FUNCTIONS));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION2= 0x%x\n", ath_reg_rd(ATH_GPIO_OUT_FUNCTION2));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE0   = 0x%x\n", ath_reg_rd(ATH_GPIO_IN_ENABLE0));
#endif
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
    if(GPIO_DECT_RD() != -1) {
        unsigned long flags = piglet_lock();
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
        piglet_unlock(flags);
    }
}
#endif/*--- #ifndef __dect_ifar934x_h__ ---*/
