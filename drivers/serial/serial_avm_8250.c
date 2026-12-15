#if defined(CONFIG_CPU_FREQ) && defined(CONFIG_MIPS_UR8)
/*--------------------------------------------------------------------------------*\
 * UR8: die CPU-Clk und damit die Peripheral-Clk hat sich geaendert: Baudrate anpassen
\*--------------------------------------------------------------------------------*/
static int cpufreq_notifier(struct notifier_block *nb, unsigned long val, void *data) {
    struct uart_port *port = &uart_avm_port[avm_console_uart];
	struct avm_serial_priv *port_priv_data = port->private_data;
    unsigned long flags;

    if(port_priv_data == NULL) {
        return 0; /*--- kein UART-Setup ---*/
    }
	if (val == CPUFREQ_PRECHANGE) {
    } else if(val == CPUFREQ_POSTCHANGE) {
        struct avm_8250_regs *regs = port_priv_data->base_8250;
		struct avm_8250_regs_dlab *dlab_regs = (struct avm_8250_regs_dlab*)regs;
        unsigned int quot;
        unsigned int baudrate = 38400; /*--- unsauber: wir gehen fix von 38400 aus ---*/

		port->uartclk = avm_get_clock(avm_clock_id_peripheral);
        quot          = (((port->uartclk) / baudrate) + 8) >> 4; 
        port_priv_data->baudval = quot;
		spin_lock_irqsave(&port->lock, flags);
        /* hardware in DLAB mode */
        regs->lcr |= UART_LCR_DLAB;
        /* die unteren 8 bit in dll */ 
        dlab_regs->dll = (quot & 0xFF);
        /* die oberen 8 bit in dlh */ 
        dlab_regs->dlh = (quot >> 8);

        regs->lcr &= ~(UART_LCR_DLAB);
        /* hardware wieder in normal mode */
        spin_unlock_irqrestore(port->lock, flags);
        /*--- printk("[%s] peripheral-clk %d\n", __func__, port->uartclk); ---*/
    }
	return 0;
}
static struct notifier_block notifier_cpufreq_block = {
	.notifier_call = cpufreq_notifier
};
#endif/*--- #if defined(CONFIG_CPU_FREQ) && defined(CONFIG_MIPS_UR8) ---*/

/* --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- --- */ 

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void uart_avm_8250_enable_tx_irq(struct avm_serial_priv *port_priv_data) {
    port_priv_data->base_8250->ier |= UART_IER_THRI; /* Enable Transmitter Holding Register Empty Interrupt */
}

static void uart_avm_8250_disable_tx_irq(struct avm_serial_priv *port_priv_data) {
    port_priv_data->base_8250->ier &= ~UART_IER_THRI; /* Enable Transmitter Holding Register Empty Interrupt */
}

static void uart_avm_8250_enable_rx_irq(struct avm_serial_priv *port_priv_data) {
    port_priv_data->base_8250->ier |= (UART_IER_RLSI | UART_IER_RDI); /* 0x04 Enable RX Interrupt */
}

static void uart_avm_8250_disable_rx_irq(struct avm_serial_priv *port_priv_data) {
    port_priv_data->base_8250->ier &= ~(UART_IER_RLSI | UART_IER_RDI); /* 0x04 Disable RX Interrupt */
}

/*------------------------------------------------------------------------------------------*\
 * IRQ Routine
\*------------------------------------------------------------------------------------------*/
void uart_avm_8250_rx_chars(struct uart_port *port , unsigned int *lsrp){
	unsigned int lsr = *lsrp;
	int max_count = 256;
	struct avm_serial_priv *port_priv_data = port->private_data;
	struct avm_8250_regs *regs = port_priv_data->base_8250;
	S_UART_INFO *UART_INFO = port->UART_INFO;
	struct tty_struct *tty = UART_INFO->port.tty;
	unsigned int ch = 0;
	char flag;

	while ((max_count-- > 0) && (lsr & (UART_LSR_DR | UART_LSR_BI))) {
		ch = regs->rbr_thr;
		flag = TTY_NORMAL;
		port->icount.rx++;

		/*
		 * Note that the error handling code is
		 * out of the main execution path
		 */

		if (unlikely(lsr & UART_LSR_BRK_ERROR_BITS)) {
			/*
			 * For statistics only
			 */
			if (lsr & UART_LSR_BI) {
				lsr &= ~(UART_LSR_FE | UART_LSR_PE);
				port->icount.brk++;
				/*
				 * We do the SysRQ and SAK checking
				 * here because otherwise the break
				 * may get masked by ignore_status_mask
				 * or read_status_mask.
				 */
				if (uart_handle_break(port))
					goto ignore_char;
			} else if (lsr & UART_LSR_PE)
				port->icount.parity++;
			else if (lsr & UART_LSR_FE)
				port->icount.frame++;
			if (lsr & UART_LSR_OE)
				port->icount.overrun++;

			/*
			 * Mask off conditions which should be ignored.
			 */
			lsr &= port->read_status_mask;

			if (lsr & UART_LSR_BI) {
				flag = TTY_BREAK;
			} else if (lsr & UART_LSR_PE)
				flag = TTY_PARITY;
			else if (lsr & UART_LSR_FE)
				flag = TTY_FRAME;
		}
		if (uart_handle_sysrq_char(port, ch))
			goto ignore_char;

		uart_insert_char(port, lsr, UART_LSR_OE, ch, flag);
ignore_char:
		lsr = port_priv_data->base_8250->lsr; 
	}
	spin_unlock(port->lock);
	tty_flip_buffer_push(tty);
	spin_lock(port->lock);
	*lsrp = lsr;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void uart_avm_8250_tx_chars(struct uart_port *port ){
	struct circ_buf *xmit = &port->UART_INFO->xmit;
	struct avm_serial_priv *port_priv_data = port->private_data;
    struct avm_8250_regs *regs = port_priv_data->base_8250;
	int fifocnt;

	if (port->x_char) {
		port_priv_data->uart_avm_console_putchar(port, (int)(port->x_char));
		port->icount.tx++;
		port->x_char = 0;
		return;
	}
	if (uart_circ_empty(xmit) || uart_tx_stopped(port)) {
		uart_avm_stop_tx(port);
		return;
	}

	/* 
	 * Constraint: Funktion wird nur aufgerufen wenn fifo komplett leer, 
	 * somit passen immer fifosize Zeichen in die Queue
	 */
	fifocnt = port->fifosize;
	while(fifocnt--) {
		regs->rbr_thr = xmit->buf[xmit->tail];
		xmit->tail = (xmit->tail + 1) & (UART_XMIT_SIZE - 1);
		port->icount.tx++;
		if (uart_circ_empty(xmit))
			break;
	} 

	if (uart_circ_chars_pending(xmit) < WAKEUP_CHARS)
		uart_write_wakeup(port);

	if (uart_circ_empty(xmit))
		uart_avm_stop_tx(port);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static irqreturn_t uart_avm_8250_irq(int irq, void *dev_id) {
	struct uart_port *port = dev_id;
	struct avm_serial_priv *port_priv_data = port->private_data;
	unsigned int handled = 0;
	unsigned int iir;

	iir = port_priv_data->base_8250->iir_fcr;

	/* Vorsicht invers: letztes bit ist '0' falls Interrupt anliegt */
	if (!(iir & UART_IIR_NO_INT)) { 
		unsigned int lsr;
		lsr = port_priv_data->base_8250->lsr; 

		if ( rx_enabled(port) && (lsr & (UART_LSR_DR | UART_LSR_BI))){	
			port_priv_data->uart_avm_rx_chars(port, &lsr);
			handled = 1;
		}
		if ( tx_enabled(port) && (lsr & UART_LSR_THRE)) { 
			/* tx_fifo komplett leer */
			port_priv_data->uart_avm_tx_chars(port);
			handled = 1;
		}
	} 

	return IRQ_RETVAL(handled);
}

static unsigned int uart_avm_8250_tx_empty(struct uart_port *port) {
	struct avm_serial_priv *port_priv_data = port->private_data;
    struct avm_8250_regs *regs = port_priv_data->base_8250;
	unsigned long flags;
	unsigned int lsr;
	spin_lock_irqsave(port->lock, flags);
	lsr = regs->lsr; 
	spin_unlock_irqrestore(port->lock, flags);
	return ((lsr & BOTH_EMPTY) == BOTH_EMPTY ) ? 1 : 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void uart_avm_8250_set_baudrate(struct uart_port *port) {
	struct avm_serial_priv *port_priv_data = port->private_data;
    struct avm_8250_regs *regs = port_priv_data->base_8250;

    unsigned int quot = uart_get_divisor(port, port_priv_data->baudval);

	regs->iir_fcr = UART_FCR_R_TRIG_11 |UART_FCR_CLEAR_XMIT | UART_FCR_CLEAR_RCVR | UART_FCR_ENABLE_FIFO;
    
    if(quot) {
		struct avm_8250_regs_dlab *dlab_regs = (struct avm_8250_regs_dlab*)regs;
        /*--- restauriere evtl. vorhandene Baudrate: ---*/
        /* hardware in DLAB mode */
        regs->lcr |= UART_LCR_DLAB;
        /* die unteren 8 bit in dll */ 
        dlab_regs->dll = (quot & 0xFF);
        /* die oberen 8 bit in dlh */ 
        dlab_regs->dlh = (quot >> 8);

        regs->lcr &= ~(UART_LCR_DLAB);
        /* hardware wieder in normal mode */
    }
}

static void uart_avm_8250_console_putchar(struct uart_port *port, int ch) {
	struct avm_serial_priv *port_priv_data = port->private_data;
    struct avm_8250_regs *regs = port_priv_data->base_8250;
	unsigned int status, tmout = 10000;

	regs->rbr_thr = (char)ch;
    ASM_MIPS_ONLY("sync");

	/* Wait up to 10ms for the character(s) to be sent. */
	do {
		status = regs->lsr;
		if (--tmout == 0)
			break;
		udelay(1);
	} while ((status & UART_LSR_THRE ) != UART_LSR_THRE );
}


