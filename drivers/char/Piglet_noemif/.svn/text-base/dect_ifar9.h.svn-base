/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __dect_ifar9__
#define __dect_ifar9__

#define HW_UARTREGBASESIZE  sizeof(ifx_asc_reg_t)

extern void get_fdv_and_reload_value(unsigned int baudrate, unsigned int *fdv, unsigned int *reload);

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_putchar(char c) {
    ifx_asc_reg_t*asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;

     while(asc_reg->asc_fstat & ASCFSTAT_TXFFLMASK) ;

    /*--- printk("send: %x\n", c); ---*/
    if((asc_reg->asc_id & ASCID_TX32)) {
        *(((char*)&asc_reg->asc_tbuf) + 3) = c;
    } else {
        asc_reg->asc_tbuf = c;
    }
    asm("sync");
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned int dectuart_getchar(unsigned int timeout) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;
    unsigned int val, rsr;

    if(timeout) {
        timeout = msecs_to_jiffies(timeout) + 1;
    }

    for(;;) {
        while((asc_reg->asc_fstat & ASCFSTAT_RXFFLMASK) == 0) {
            if(timeout-- == 0) {
                /*--- printk("<timeout>"); ---*/
                return (unsigned int)-1;
            }
            /*--- udelay(250); ---*/
            mdelay(jiffies_to_msecs(1));
        }
        val = asc_reg->asc_rbuf;
        rsr = (asc_reg->asc_state & ASCSTATE_ANY);
        if((rsr & ASCSTATE_ANY)) {
            if ( (rsr & ASCSTATE_PE)) {
                printk("<PE>");
                asc_reg->asc_whbstate = ASCWHBSTATE_CLRPE;
            } else if ((rsr & ASCSTATE_FE)) {
                printk("<FE>");
                asc_reg->asc_whbstate = ASCWHBSTATE_CLRFE;
            }
            if((rsr & ASCSTATE_ROE)) {
                printk("<OVR>");
                asc_reg->asc_whbstate = ASCWHBSTATE_CLRROE;
            }
            continue;
        }
        break;
    }
    /*--- printk("<val=%x>", val); ---*/
    msleep(10);  /*--- der DECT-Uart ist gnadenlos ueberfordert, wenn wir zu schnell antworten ---*/
    return val;
}
/*--------------------------------------------------------------------------------*\
 * Uart-RD ziehen
\*--------------------------------------------------------------------------------*/
static inline void dect_gpio_rd(unsigned int reset) {
    /*--- printk("%s(%d)\n", __func__, reset);  ---*/
    if(reset) {
        /*--- als Output-GPIO: auf 0 ziehen ---*/
        ifx_gpio_dir_out_set(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
        ifx_gpio_altsel0_clear(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
        ifx_gpio_altsel1_clear(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
        ifx_gpio_output_clear(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
        /*--- ifx_gpio_open_drain_clear(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET); ---*/
    } else {
        /*--- wieder UART-Rx ---*/
        ifx_gpio_altsel0_set(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
        ifx_gpio_altsel1_clear(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
        ifx_gpio_dir_in_set(IFX_GPIO_PIN_ID(0, 11), IFX_GPIO_MODULE_PIGLET);
    }
}
#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void print_asc(ifx_asc_reg_t *asc_reg){
    printk("asc_clc      %x\n"
           "asc_whbstate %x\n"
           "asc_mcon     %x\n"
           "asc_eomcon   %x\n" 
           "asc_rxfcon   %x\n"
           "asc_txfcon   %x\n"
           "asc_irnen    %x\n"
           "asc_irnicr   %x\n"
           "asc_irncr    %x\n"
           "asc_fdv      %x\n"
           "asc_bg       %x\n"
                                   ,asc_reg->asc_clc, 
                                    asc_reg->asc_whbstate, 
                                    asc_reg->asc_mcon,
                                    asc_reg->asc_eomcon,
                                    asc_reg->asc_rxfcon,
                                    asc_reg->asc_txfcon,
                                    asc_reg->asc_irnen,
                                    asc_reg->asc_irnicr,
                                    asc_reg->asc_irncr,
                                    asc_reg->asc_fdv,
                                    asc_reg->asc_bg
                                    );
}
#endif
static int last_baudrate;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_baudreinit(void) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;
    unsigned int fdv = 0, reload = 0;

    /* turn off baudrate generator */
    asc_reg->asc_mcon &= ~ASCMCON_R;
	get_fdv_and_reload_value(last_baudrate, &fdv, &reload);

    asc_reg->asc_fdv = fdv;
    asc_reg->asc_bg  = reload;
    asc_reg->asc_mcon |= ASCMCON_R;             /* turn on baudrate generator */
}
/*--------------------------------------------------------------------------------*\
 * option: != 0 FIFO an und Rx-Irq an
\*--------------------------------------------------------------------------------*/
static inline void dectuart_init(unsigned int baudrate, int option) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;
    unsigned int fdv = 0, reload = 0;
    /*--- printk("%s baud %d option %d\n", __func__, baudrate, option); ---*/

    ifx_gpio_deregister(IFX_GPIO_MODULE_ASC0);
    ifx_gpio_register(IFX_GPIO_MODULE_ASC0);

    asc_reg->asc_clc      =  0x1 <<  ASCCLC_RMCOFFSET; /* Set CLC register*/
    asc_reg->asc_mcon     =  ASCMCON_M_8ASYNC | 0x00c00000;  /* Initialy we are in async mode */
    
    asc_reg->asc_irnen = IFX_ASC_IRQ_LINE_MASK_ALL; /* disable ASC interrupts in module */
    asc_reg->asc_irncr = 0xFF;

    asc_reg->asc_rxfcon |= ASCRXFCON_RXFEN; /* enable receiver */
    asc_reg->asc_txfcon |= ASCTXFCON_TXFEN; /* enable tranmsitter */
    asc_reg->asc_mcon   |= ASCMCON_FEN;     /* enable error signals */

    /* Clear all error interrupts and disable receiver */
    asc_reg->asc_whbstate = ASCWHBSTATE_CLRPE | ASCWHBSTATE_CLRFE | ASCWHBSTATE_CLRRUE | ASCWHBSTATE_CLRROE | ASCWHBSTATE_CLRTOE | ASCWHBSTATE_CLRBE;
    asc_reg->asc_eomcon   = 0x00010300;

    asc_reg->asc_mcon    |= ASCMCON_FDE; /* set up to use divisor of 2 */
    /* now we can write the new baudrate into the register */

    /*--- ifx_asc_get_fdv_and_reload_value(baudrate, &fdv, &reload); ---*/
	get_fdv_and_reload_value(baudrate, &fdv, &reload);

    asc_reg->asc_fdv = fdv;
    asc_reg->asc_bg  = reload;

    asc_reg->asc_mcon  = (asc_reg->asc_mcon & ~ASCMCON_WLSMASK) | (ASCMCON_WLS_8BIT << ASCMCON_WLSOFFSET);  /*--- 8 bit ---*/
    asc_reg->asc_mcon &= ~ASCMCON_PEN;     /*--- no parity ---*/
    asc_reg->asc_mcon &= ~ASCMCON_STP;     /*--- number of stopp-bits ---*/

    if(option) {
        /* flush fifo */
        asc_reg->asc_rxfcon = (IFX_ASC_RXFIFO_FL << ASCRXFCON_RXFITLOFF) | ASCRXFCON_RXFFLU;
    }
    if(option) {
        /*--- EIR muss enabled sein, sonst gibt es keine RIR's !!!! ---*/
        asc_reg->asc_irnen  = IFX_ASC_IRQ_LINE_RIR | IFX_ASC_IRQ_LINE_EIR;
        asc_reg->asc_irnicr = IFX_ASC_IRQ_LINE_RIR | IFX_ASC_IRQ_LINE_EIR;
        asc_reg->asc_irncr = 0xFF;

       asc_reg->asc_rxfcon = (0x1 << ASCRXFCON_RXFITLOFF) | ASCRXFCON_RXFEN;
        if((asc_reg->asc_id & ASCID_TX32)) {
            /* setup fifos and timeout */
            asc_reg->asc_eomcon = 0x1040300;
        } else {
            asc_reg->asc_eomcon = 0x1040600;
        }
    }
    asc_reg->asc_mcon |= ASCMCON_R;             /* turn on baudrate generator */
    asc_reg->asc_whbstate = ASCWHBSTATE_SETREN; /* enable receiver */
    /*--- print_asc(asc_reg); ---*/
    last_baudrate = baudrate;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_exit(void) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;

    asc_reg->asc_irnen = IFX_ASC_IRQ_LINE_MASK_ALL; /* disable ASC interrupts in module */
    /* turn off baudrate generator */
    asc_reg->asc_mcon &= ~ASCMCON_R;

    /* flush and then disable the fifos */
    asc_reg->asc_rxfcon = ASCRXFCON_RXFFLU;
    asc_reg->asc_txfcon = ASCTXFCON_TXFFLU;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_rxavail(unsigned char *data) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;

    if((asc_reg->asc_fstat & ASCFSTAT_RXFFLMASK)) {
        *data = asc_reg->asc_rbuf;
        return 1;
    }
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_rxirqstatus(void) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;
    if(asc_reg->asc_irnen & IFX_ASC_IRQ_LINE_RIR) {
        asc_reg->asc_irnen &= ~IFX_ASC_IRQ_LINE_RIR;
    }
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_rxirqenable(void) {
    ifx_asc_reg_t *asc_reg = (ifx_asc_reg_t *)DECT_UART_BASE;
    asc_reg->asc_irnen |= IFX_ASC_IRQ_LINE_RIR;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioinit(void) {
    /*--- printk("%s\n", __func__);  ---*/
    ifx_gpio_deregister(IFX_GPIO_MODULE_PIGLET);
    ifx_gpio_register(IFX_GPIO_MODULE_PIGLET);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioexit(void) {
    /*--- printk("%s\n", __func__);  ---*/
    ifx_gpio_deregister(IFX_GPIO_MODULE_PIGLET);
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
    /*--- printk("%s gpio %d reset %d\n", __func__, GPIO_DECTRESET(), reset);  ---*/
    if(GPIO_DECTRESET() != -1) {
        if(reset) {
#if 0
            /*--- wird mit ifx_gpio_register() korrekt gesetzt ---*/
            ifx_gpio_open_drain_set(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
            ifx_gpio_dir_out_set(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
            ifx_gpio_altsel0_clear(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
            ifx_gpio_altsel1_clear(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
#endif
            ifx_gpio_output_clear(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
        } else {
            ifx_gpio_output_set(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
        }
    }
}
#endif/*--- #ifndef __dect_ifar9__ ---*/
