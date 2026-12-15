
#ifndef SERIAL_AVM_8250_H
#define SERIAL_AVM_8250_H

void uart_avm_post_setup_ports(void);

#if 0
#define THR 0x0000
#define RBR 0x0000
#define DLL 0x0000
#define DLH 0x0004
#define IER 0x0004
#define IID 0x0008
#define FCR 0x0008
#define LCR 0x000C
#define MCR 0x0010
#define LSR 0x0014
#define MSR 0x0018
#define SCR 0x001C
#endif


/*------------------------------------------------------------------------------------------*\
 * Register Map fuer DLAB = 0
\*------------------------------------------------------------------------------------------*/
struct avm_8250_regs {
	volatile unsigned int rbr_thr;   /*  0x0000  */ 
	volatile unsigned int ier;       /*  0x0004  */
	volatile unsigned int iir_fcr;   /*  0x0008  */
	volatile unsigned int lcr;       /*  0x000C  */
	volatile unsigned int mcr;       /*  0x0010  */
	volatile unsigned int lsr;       /*  0x0014  */
	volatile unsigned int msr;       /*  0x0018  */
	volatile unsigned int scr;       /*  0x001C  */
};                                    

/*------------------------------------------------------------------------------------------*\
 * Register Map fuer DLAB = 1
\*------------------------------------------------------------------------------------------*/
struct avm_8250_regs_dlab {
	volatile unsigned int dll;		 /*  0x0000  */ 
	volatile unsigned int dlh;       /*  0x0004  */
	volatile unsigned int iir_fcr;   /*  0x0008  */
	volatile unsigned int lcr;       /*  0x000C  */
	volatile unsigned int mcr;       /*  0x0010  */
	volatile unsigned int lsr;       /*  0x0014  */
	volatile unsigned int msr;       /*  0x0018  */
	volatile unsigned int scr;       /*  0x001C  */
};
                                      
struct avm_serial_priv {
    enum _avm_serial_hwtype { avm_serial_hwtype_8250, avm_serial_hwtype_ath_hi } hwtype;
    struct avm_8250_regs *base_8250;      /* Port base address */
    struct avm_ath_hi_regs *base_ath_hi;  /* Port base address */

    void (*uart_avm_enable_tx_irq)(struct avm_serial_priv *);
    void (*uart_avm_disable_tx_irq)(struct avm_serial_priv *);
    void (*uart_avm_enable_rx_irq)(struct avm_serial_priv *);
    void (*uart_avm_disable_rx_irq)(struct avm_serial_priv *);

    void (*uart_avm_rx_chars)(struct uart_port *, unsigned int *);
    void (*uart_avm_tx_chars)(struct uart_port *);

    unsigned int (*uart_avm_tx_empty)(struct uart_port *);
    void (*uart_avm_set_baudrate)(struct uart_port *);

    irqreturn_t (*uart_avm_irq)(int, void *);

    void (*uart_avm_console_putchar)(struct uart_port *, int );

    char *uart_avm_name;

#if defined(DEBUG_UART_AVM)
	u32					 stop_tx_cnt;
	u32					 start_tx_cnt;
#endif
    u32 baudval;
}; 

#define NR_MAX_UARTS 2
/*--- #define NR_MAX_UARTS 1 ---*/
#endif
