/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __dect_ifvr9__
#define __dect_ifvr9__

#define HW_UARTREGBASESIZE  IFX_USIF_SIZE

#define DBG_USIF_TRC(args...)    
/*--- #define DBG_USIF_TRC(args...)    printk(args) ---*/
/*--------------------------------------------------------------------------------*\
 * damit USIF-Makros verwendbar
\*--------------------------------------------------------------------------------*/
static struct  _usif_port {
    unsigned char __iomem *membase;
} usif_port;
#if 0
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void print_usif(struct _usif_port *port){
    printk("USIF_ID           0x%08x\n", IFX_USIF_GET_ID(port));
    printk("USIF_SWCID        0x%08x\n", IFX_USIF_GET_SWC_ID(port));
    printk("USIF_FIFO_ID      0x%08x\n", IFX_USIF_GET_FIFO_ID(port));

    printk("USIF_CLC_CNT      0x%08x\n", IFX_USIF_GET_CLOCK_COUNTER(port));
    printk("USIF_CLC_STAT     0x%08x\n", IFX_USIG_GET_CLOCK_STATUS(port));

    printk("USIF_MODE_CFG     0x%08x\n", IFX_USIF_GET_MODE_CONFIG(port));
    printk("USIF_PRTC_CFG     0x%08x\n", IFX_USIF_GET_PROTOCOL_CONFIG(port));
    printk("USIF_PRTC_STAT    0x%08x\n", IFX_USIF_GET_PROTOCOL_STATUS(port));

    printk("USIF_CS_CFG       0x%08x\n", IFX_USIF_GET_CHIPSELECT_CONFIG(port));
    printk("USIF_FDIV_CFG     0x%08x\n", IFX_USIF_GET_FRAC_DIV(port));
    printk("USIF_BC_CFG       0x%08x\n", IFX_USIF_GET_BAUDRATE_COUNTER(port));
    printk("USIF_ICTMO_CFG    0x%08x\n", IFX_USIF_GET_INTERCHARACTER_TIMEOUT(port));

    printk("USIF_FIFO_CFG     0x%08x\n", IFX_USIF_GET_FIFO_CONFIG(port));
    printk("USIF_FIFO_STAT    0x%08x\n", IFX_USIF_GET_FIFO_STATUS(port));
    printk("USIF_TXD_SB       0x%08x\n", IFX_USIF_GET_TXD_SIDEBAND_CONFIG(port));
    printk("USIF_DPLUS_STAT   0x%08x\n", IFX_USIF_GET_DPLUS_STATUS(port));
    printk("USIF_TXD          0x%08x\n", IFX_USIF_GET_TX_WORD(port));
    if (IFX_USIG_GET_CLOCK_STATUS(port) & IFX_USIF_CLC_STAT_RUN) {
        printk("USIF_RXD          0x%08x\n", IFX_USIF_GET_RX_WORD(port));
    }
    printk("USIF_MRPS_CTRL    0x%08x\n", IFX_USIF_GET_RX_MRPS(port));
    printk("USIF_RIS          0x%08x\n", IFX_USIF_GET_RAW_INT_STATUS(port));
    printk("USIF_IMSC         0x%08x\n", IFX_USIF_GET_INT_MASK(port));
    printk("USIF_MIS          0x%08x\n", IFX_USIF_GET_INT_STATUS(port));
}
#endif
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_putchar(char c) {
    IFX_USIF_TXD_t txd_data;
    
    /* Wait till the FIFO becomes empty */
    while (IFX_USIF_GET_TX_FILL_FIFO(&usif_port) != 0x0){
        ;
    }
    txd_data.txd_byte.byte[0] = c;
    IFX_USIF_PUT_TX_LAST_WORD(IFX_USIF_TXD_BE1, txd_data.txd_word, &usif_port); 
}

/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int usif_uart_rx_err(void) {
    unsigned int ret;
    unsigned int error_state;

    ret = IFX_USIF_UART_RX_GOOD_CHAR;
    /*
     * USIF supports RX overflow error, parity error and frame error.
     * It does not support the break error 
     */
    error_state = IFX_USIF_GET_RAW_INT_STATUS(&usif_port) & IFX_USIF_RX_ERR;
    DBG_USIF_TRC("error_state: %x %08x\n", error_state, IFX_USIF_GET_RAW_INT_STATUS(&usif_port));
    if (error_state) {
        if ((error_state & IFX_USIF_INT_RXOF)) {
            printk("<OVR>");
            /*--- IFX_USIF_CLR_INT(IFX_USIF_INT_RXOF, &usif_port); ---*/
        }
        if ((error_state & IFX_USIF_INT_PE)) {
            printk("<PAR>");
            /*--- IFX_USIF_CLR_INT(IFX_USIF_INT_PE, &usif_port); ---*/
        }
        if ((error_state & IFX_USIF_INT_FE)) {
            printk("<FE>");
            /*--- IFX_USIF_CLR_INT(IFX_USIF_INT_FE, &usif_port); ---*/
        }
        /* Check whether we need to ignore the characters */
        if (error_state) {
            IFX_USIF_CLR_INT(error_state, &usif_port);
            return IFX_USIF_UART_RX_IGNORE_CHAR;
        }
    }
    /* Else do nothing, no error detected */
    return ret;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline unsigned int dectuart_getchar(unsigned int timeout) {
    IFX_USIF_RXD_t rxd_data;
    unsigned int reg, val = (unsigned int)-1;

    if(timeout) {
        timeout = msecs_to_jiffies(timeout) + 1;
    }

    for(;;) {
        reg = IFX_USIF_GET_DPLUS_STATUS(&usif_port);
        if(reg & (0x1 << 31)) { /*--- RXEMPTY ---*/
            if(timeout-- == 0) {
                break;
            }
            /*--- udelay(250); ---*/
            mdelay(jiffies_to_msecs(1));
            continue;
        }
        /*--- printk("<fifo-stat %08x %08x %d>", IFX_USIF_GET_FIFO_STATUS(&usif_port), IFX_USIF_GET_DPLUS_STATUS(&usif_port), rx_cnt); ---*/
        usif_uart_rx_err(); /*--- ... but ignore error ---*/
        rxd_data.rxd_word = IFX_USIF_GET_RX_WORD(&usif_port); 
        DBG_USIF_TRC("<read %x>", val);
        msleep(10);  /*--- der DECT-Uart ist gnadenlos ueberfordert, wenn wir zu schnell antworten ---*/
        val = rxd_data.rxd_byte.byte[0];
        break;
    }
    return val;
}
/*--------------------------------------------------------------------------------*\
 * Uart-RD ziehen
\*--------------------------------------------------------------------------------*/
static inline void dect_gpio_rd(unsigned int reset) {
    DBG_USIF_TRC("%s(%d)\n", __func__, reset); 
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
extern unsigned int ifx_get_usif_hz(void);
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static unsigned int usif_uart_get_kernel_clk(struct _usif_port *port) {
    /* This function assumes that the CLC register is set with the * appropriate value for RMC.  */
    u32 rmc;

    rmc = MS(IFX_USIF_GET_CLOCK_COUNTER(port), IFX_USIF_CLC_CNT_RMC);
    if (rmc == 0) {
        printk(KERN_ERR "%s rmc==0 \n", __func__);
        return 0;
    }
    return (unsigned int)(ifx_get_usif_hz() / rmc);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static int usif_uart_clk_to_baudtbl_idx(struct _usif_port *port) {
    int baud_tbl_idx;
    
    unsigned int clk = usif_uart_get_kernel_clk(port);
    switch (clk) {
        case 100000000: baud_tbl_idx = 0; break;
        /*--- case 20000000:  baud_tbl_idx = 1; break; ---*/
        default:       
            printk(KERN_ERR "%s: unsupported kernel-clk\n", __func__);
            baud_tbl_idx = 0; break;

    }
    DBG_USIF_TRC("%s:uart-clk=%d -> idx=%d\n", __func__, clk, baud_tbl_idx);
    return baud_tbl_idx;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static IFX_USIF_HW_BAUDRATE_IDX_t usif_uart_baud_to_idx(unsigned int baud) {
    IFX_USIF_HW_BAUDRATE_IDX_t baudrate = IFX_USIF_HW_BPS_115200;
    
    switch (baud) {
        case 9600:   baudrate = IFX_USIF_HW_BPS_9600; break;
        case 115200: baudrate = IFX_USIF_HW_BPS_115200; break;
        case 230400: baudrate = IFX_USIF_HW_BPS_230400; break;
    }
    return baudrate;
}
static const IFX_USIF_HW_BAUDTABLE_t usif_uart_baudrate_table[] = {
    /* baud table index 0 for silicon 100000000 */
    { 230400,
    {
    { 1, 2, 6921, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_300},     /*     300 baud */
    { 1, 346, 14, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_1200 },   /*    1200 baud */
    { 1, 185, 13, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_2400 },   /*    2400 baud */
    { 1, 92, 13, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_4800 },    /*    4800 baud */
    { 1, 92,  6, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_9600 },    /*    9600 baud */
    { 25,601, 12, 1, 1, 10, 0,  IFX_USIF_HW_SHORT_TIMEOUT_19200 },  /*   19200 baud  */
    { 25,288, 12, 1, 1, 20, 0,  IFX_USIF_HW_SHORT_TIMEOUT_38400 },  /*   38400 baud */
    { 75,551,12, 1, 1, 29, 0,  IFX_USIF_HW_SHORT_TIMEOUT_57600 },   /*   57600 baud */
    { 75,238,12, 1, 2, 58, 0,  IFX_USIF_HW_SHORT_TIMEOUT_115200 },  /*  115200 baud */
    { 150,163,12, 1, 2, 116, 0,  IFX_USIF_HW_SHORT_TIMEOUT_230400 },  /*  230400 baud */
    }
    }
#if 0
    /* baud table index 1 for silicon 20000000 */
    ,{ 115200,
    {
    { 1, 259, 15,  1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_300},     /*     300 baud */
    { 1, 346,2,1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_1200 },       /*    1200 baud */
    { 3, 139,10, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_2400 },     /*    2400 baud */
    { 5, 88, 13, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_4800 },     /*    4800 baud */
    { 5, 88, 6, 1, 1, 5,  0,  IFX_USIF_HW_SHORT_TIMEOUT_9600 },      /*    9600 baud */
    { 29,89, 15, 1, 1, 10, 0,  IFX_USIF_HW_SHORT_TIMEOUT_19200 },    /*   19200 baud  */
    { 29,30, 15, 1, 1, 20, 0,  IFX_USIF_HW_SHORT_TIMEOUT_38400 },    /*   38400 baud */
    { 77,480,2, 1, 1, 29, 0,  IFX_USIF_HW_SHORT_TIMEOUT_57600 },     /*   57600 baud */
    { 154,403,2, 1, 2, 58, 0,  IFX_USIF_HW_SHORT_TIMEOUT_115200 },   /*  115200 baud */
    { 154,403,2, 1, 2, 58, 0,  IFX_USIF_HW_SHORT_TIMEOUT_115200 },   /*  placeholder */
    }
    },
#endif
};
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void usif_uart_clc_cfg_mode(struct _usif_port *port) {
    int i;
#define IFX_USIF_UART_CLC_CFG_TIMEOUT  10 
    /* 
     * HW WAR, dummy read to make sure the previous read/write to take effect
     * before we go to config mode
     * Please note, must be a config register, instead of status register
     */
#ifndef CONFIG_USE_EMULATOR
    IFX_USIF_GET_MODE_CONFIG(port);
#endif /* CONFIG_USE_EMULATOR */
    IFX_USIF_CLC_CONFIG_MODE(port);
    for (i = 0; i < IFX_USIF_UART_CLC_CFG_TIMEOUT; i++) {
        if ((IFX_USIG_GET_CLOCK_STATUS(port) & IFX_USIF_CLC_STAT_CFG_UPDATE_DONE) == IFX_USIF_CLC_STAT_CFG_UPDATE_DONE) {
            break;
        }
    }
    if (i >= IFX_USIF_UART_CLC_CFG_TIMEOUT) {
        printk(KERN_ERR "%s timeout\n", __func__);
    }
#undef IFX_USIF_UART_CLC_CFG_TIMEOUT
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void usif_uart_clc_run_mode(struct _usif_port *port) {
    int i;
#define IFX_USIF_UART_CLC_RUN_TIMEOUT  10
    /* 
     * WAR, Dummy read to make sure the previous configuration to take effect 
     * before we go to running mode.
     * Please note, must be a config register, instead of status register
     */
#ifndef CONFIG_USE_EMULATOR
    IFX_USIF_GET_MODE_CONFIG(port);
#endif /* CONFIG_USE_EMULATOR */
    IFX_USIF_CLC_RUN_MODE(port);
    for (i = 0; i < IFX_USIF_UART_CLC_RUN_TIMEOUT; i++) {
        if ((IFX_USIG_GET_CLOCK_STATUS(port) & IFX_USIF_CLC_STAT_RUN_UPDATE_DONE) 
            == IFX_USIF_CLC_STAT_RUN_UPDATE_DONE) {
            break;
        }
    }
    if (i >= IFX_USIF_UART_CLC_RUN_TIMEOUT) {
        printk(KERN_ERR "%s timeout\n", __func__);
    }
#undef IFX_USIF_UART_CLC_RUN_TIMEOUT
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void usif_uart_run_time_config(struct _usif_port *port) {
    u32 reg;
    /* 
     * NB, Configure RX MRPS to zero, so intercharacter timeout must be set 
     * This is important, otherwise, rx interrupt may not generate.
     * MRPS should be configured for every rx transaction
     * Once config/run mode switched, MRPS will be reset to zero
     */
    IFX_USIF_CONFIG_RX_MRPS(0, port);
    /* TX sideband register, class 0, no DMA for RX/TX */
    IFX_USIF_CONFIG_TXD_SIDEBAND(SM(IFX_USIF_TXD_CLASS0, IFX_USIF_TXD_SB_TX_CLS), port);
    reg = IFX_USIF_DPLUS_CTRL_TX_DIS | IFX_USIF_DPLUS_CTRL_RX_MASK | IFX_USIF_DPLUS_CTRL_SET_MASK;
    IFX_USIF_CONFIG_DPLUS_CONTROL(reg, port);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static void usif_uart_baud_setup(struct _usif_port *port, u32 baud) {
    int baud_tbl_index;
    u32 baud_bc_cfg;
    u32 ictmo_cfg;
    IFX_USIF_HW_BAUDRATE_IDX_t baudrate;
    IFX_USIF_BAUDRATE_FDIV_t baud_fdiv;
    
    baudrate = usif_uart_baud_to_idx(baud);
    baud_tbl_index = usif_uart_clk_to_baudtbl_idx(port);

    baud_fdiv.fdiv_cfg_bits.inc = usif_uart_baudrate_table[baud_tbl_index].fpi[baudrate].inc;
    baud_fdiv.fdiv_cfg_bits.dec = usif_uart_baudrate_table[baud_tbl_index].fpi[baudrate].dec;
    baud_fdiv.fdiv_cfg_bits.dummy = 0;
    baud_bc_cfg = usif_uart_baudrate_table[baud_tbl_index].fpi[baudrate].bc;
    ictmo_cfg   = usif_uart_baudrate_table[baud_tbl_index].fpi[baudrate].tmo;

    /* fdiv < inc, dec >, bc <bcriv> */
    IFX_USIF_FRAC_DIV_CONFIG(baud_fdiv.fdiv_cfg_word, port);
 
    /* Update the baudrate counter configuration register for baudrate */
    IFX_USIF_BAUDRATE_COUNTER_CONFIG(baud_bc_cfg, port);

    /*
     * Update the intercharacter timeout configuration register, for RX
     * Value not calculated/optinimed, just set some large value
     * Observed that, this value is small or not set, then RPS is not updated
     */
    IFX_USIF_INTERCHARACTER_TIMEOUT_CONFIG(ictmo_cfg, port);
    DBG_USIF_TRC("%s: baud=%d inc=%d dec=%d bc=%d tmo=%d\n", __func__, baud,
                                                   baud_fdiv.fdiv_cfg_bits.inc, 
                                                   baud_fdiv.fdiv_cfg_bits.dec,
                                                   baud_bc_cfg, 
                                                   ictmo_cfg);
    /*--- print_usif(port); ---*/
}
static int last_baudrate;
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_baudreinit(void) {
    struct _usif_port *port = &usif_port;
    u32 reg;

    /* Switch to USIF configuration mode */
    reg = IFX_USIF_CLC_MOD_EN;
    IFX_USIF_SET_RUN_CONTROL(reg, port);
    usif_uart_clc_cfg_mode(port);

    usif_uart_baud_setup(port, last_baudrate);

    /* Switch to USIF working mode */
    usif_uart_clc_run_mode(port);

    usif_uart_run_time_config(port);
}
/*--------------------------------------------------------------------------------*\
 * option: != 0 FIFO an und Rx-Irq an
\*--------------------------------------------------------------------------------*/
static inline void dectuart_init(unsigned int baud, int option __attribute__((unused))) {
    struct _usif_port *port = &usif_port;
    u32 reg;
    usif_port.membase = (unsigned char __iomem *)(IFX_USIF_VIRT_BASE);

     /* RMC first for AHB clock dmain  */
    IFX_USIF_SET_CLOCK_COUNTER((SM(IFX_USIF_UART_DEFAULT_RMC, IFX_USIF_CLC_CNT_RMC) |
        SM(IFX_USIF_UART_DEFAULT_ORMC, IFX_USIF_CLC_CNT_ORMC)), port);
     
    /* Switch to USIF configuration mode */
    reg = IFX_USIF_CLC_MOD_EN;
    IFX_USIF_SET_RUN_CONTROL(reg, port);
    usif_uart_clc_cfg_mode(port);
    
    /* Disable all interrupts */
    IFX_USIF_SET_INT_MASK(0, port);
    IFX_USIF_CLR_INT(IFX_USIF_INT_ALL, port);

    /* Mode configuration, Master, async, Enable Tx/Rx */
    reg = IFX_USIF_MODE_CFG_TX_EN | IFX_USIF_MODE_CFG_MA | IFX_USIF_MODE_CFG_RX_EN
       /*--- | IFX_USIF_MODE_CFG_LB       ---*/
        ;
    IFX_USIF_SET_MODE_CONFIG(reg, port);
 
    /* One byte per character, LSB first, even parity */
    reg = IFX_USIF_PRTC_CFG_CLEN8 /* | IFX_USIF_PRTC_CFG_ERR_FE | IFX_USIF_PRTC_CFG_PAR*/;
    IFX_USIF_SET_PROTOCOL_CONFIG(reg, port);
    
    /* Baudrate Setup */
    usif_uart_baud_setup(port, baud);

    /* Configure the TX/RX FIFO */
    reg = IFX_USIF_UART_FIFO_SETUP;
    /* Enable TX swap and RX swap  */
    reg |= IFX_USIF_FIFO_CFG_TX_SWAP | IFX_USIF_FIFO_CFG_RX_SWAP;
    IFX_USIF_SET_FIFO_CONFIG(reg, port);

    /* IMP, must be set after FIFO_CFG during configuration phase */
    IFX_USIF_SET_FIFO_CTRL(IFX_USIF_FIFO_CTRL_RX_AR_ON, port);

    /* Switch to USIF working mode */
    usif_uart_clc_run_mode(port);

    usif_uart_run_time_config(port);

    /*--- print_usif(&usif_port); ---*/
    last_baudrate = baud;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_exit(void) {
    usif_port.membase = (unsigned char __iomem *)(IFX_USIF_VIRT_BASE);
    /* Disable all interrupts */
    IFX_USIF_SET_INT_MASK(0, &usif_port);
    IFX_USIF_CLR_INT(IFX_USIF_INT_ALL, &usif_port);

    usif_uart_clc_cfg_mode(&usif_port); 
    USIF_PMU_SETUP(IFX_PMU_DISABLE);
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_rxavail(unsigned char *data __attribute__((unused))) {
    return 0;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline int dectuart_rxirqstatus(void) {
    return 1;
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dectuart_rxirqenable(void) {
}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioinit(void) {
    ifx_gpio_deregister(IFX_GPIO_MODULE_PIGLET);
    ifx_gpio_register(IFX_GPIO_MODULE_PIGLET);

    USIF_PMU_SETUP(IFX_PMU_ENABLE);

}
/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
static inline void dect_gpioexit(void) {
    printk("%s\n", __func__); 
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
    DBG_USIF_TRC("%s gpio %d reset %d\n", __func__, GPIO_DECTRESET(), reset); 
    if(GPIO_DECTRESET() != -1) {
        if(reset) {
            ifx_gpio_output_clear(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
        } else {
            ifx_gpio_output_set(GPIO_DECTRESET(), IFX_GPIO_MODULE_PIGLET);
        }
    }
}
#endif/*--- #ifndef __dect_ifvr9__ ---*/
