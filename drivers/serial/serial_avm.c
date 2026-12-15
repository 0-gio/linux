
#if defined(CONFIG_SERIAL_AVM_8250_CONSOLE) && defined(CONFIG_MAGIC_SYSRQ)
#define SUPPORT_SYSRQ
#endif

#if defined(CONFIG_SERIAL_8250)
#error CONFIG Fehler: entweder CONFIG_SERIAL_8250 oder CONFIG_SERIAL_AVM_8250
#endif

#include <linux/version.h>
#include <linux/module.h>
#include <linux/reboot.h>
#include <linux/tty.h>
#include <linux/ioport.h>
#include <linux/init.h>
#include <linux/console.h>
#include <linux/device.h>
#include <linux/tty_flip.h>
#include <linux/serial_core.h>
#include <linux/serial.h>
#include <linux/serial_reg.h>
#include <linux/interrupt.h>

#include <asm/io.h>
#include <asm/irq.h>
#include <asm/delay.h>
#if defined(CONFIG_CPU_FREQ)
#include <linux/cpufreq.h>
#endif/*--- #if defined(CONFIG_CPU_FREQ) ---*/

#if defined (CONFIG_MIPS_UR8)
	#include <asm/addrspace.h>
	#include <asm/mach-ur8/ur8_clk.h>
#else
	#include <linux/ioport.h>
#endif 

/*--- #define DEBUG_UART_AVM ---*/
#include "serial_avm_ath_hi.h"
#include "serial_avm_8250.h"
#if defined(CONFIG_SERIAL_AVM_ATH_HI)
#include "atheros.h"
#include "934x_clock.h"
#endif /*--- #if defined(CONFIG_SERIAL_AVM_ATH_HI) ---*/


#if LINUX_VERSION_CODE < KERNEL_VERSION(2, 6, 32) 
	#define UART_INFO info
	#define S_UART_INFO struct uart_info
#else
	#define UART_INFO state
	#define S_UART_INFO struct uart_state
#endif

#if defined (CONFIG_MIPS)
	#define ASM_MIPS_ONLY(x) asm(x)
#else
	#define ASM_MIPS_ONLY(x)
#endif

#define SERIAL_UART_AVM_NAME	"ttyS"
#define SERIAL_UART_AVM_MAJOR	TTY_MAJOR
#define SERIAL_UART_AVM_MINOR	64

#define tx_enabled(port) ((port)->unused[0])
#define rx_enabled(port) ((port)->unused[1])

#define BOTH_EMPTY (UART_LSR_TEMT | UART_LSR_THRE)

#if defined(DEBUG_UART_AVM)
	#define UART_PRINTK(...) printk(__VA_ARGS__)
#else
	#define UART_PRINTK(...)
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct avm_serial_priv avm_uarts_priv_data[NR_MAX_UARTS];

int uart_reboot(struct notifier_block *nb, unsigned long event, void *buf);
static struct notifier_block uart_notifier = {
	uart_reboot,   /* callback   */
	NULL,         /* next block */
	1             /* priority   */
};

/* --- die folgenden Dinge werden im architekturspezifischen Teil implementiert bzw. initialisiert --- */ 
int nr_uart_avm_ports = 0;
int avm_console_uart = 0;
int uart_reboot_in_progress = 0;
extern struct uart_port uart_avm_port[]; 
extern int uart_avm_setup_ports(void);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void uart_avm_stop_tx(struct uart_port *port) {
	if (tx_enabled(port)) {
		struct avm_serial_priv *port_priv_data = port->private_data;
#if defined(DEBUG_UART_AVM)
		port_priv_data->stop_tx_cnt ++;
#endif
        port_priv_data->uart_avm_disable_tx_irq(port_priv_data);
		tx_enabled(port) = 0;
	}
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void uart_avm_start_tx(struct uart_port *port) {
    if (!tx_enabled(port)) {
        struct avm_serial_priv *port_priv_data = port->private_data;
#if defined(DEBUG_UART_AVM)
        port_priv_data->start_tx_cnt ++;
#endif
        if(!uart_reboot_in_progress) {
            port_priv_data->uart_avm_enable_tx_irq(port_priv_data);
        }
        tx_enabled(port) = 1;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static void uart_avm_stop_rx(struct uart_port *port) {
	if (rx_enabled(port)) {
		struct avm_serial_priv *port_priv_data = port->private_data;
        port_priv_data ->uart_avm_disable_rx_irq(port_priv_data);
		rx_enabled(port) = 0;
	}
}

static void uart_avm_enable_ms(struct uart_port *port) {

}

/*------------------------------------------------------------------------------------------*\
 * Ende IRQ Routine
\*------------------------------------------------------------------------------------------*/
static unsigned int uart_avm_tx_empty(struct uart_port *port) {
	struct avm_serial_priv *port_priv_data = port->private_data;
    return port_priv_data->uart_avm_tx_empty(port);
}


static unsigned int uart_avm_get_mctrl(struct uart_port *port) {
	/* no modem control lines */
	return TIOCM_CAR | TIOCM_DSR | TIOCM_CTS;
}

static void uart_avm_set_mctrl(struct uart_port *port, unsigned int mctrl) {
    /* no modem control - just return */
    return;
}

static void uart_avm_break_ctl(struct uart_port *port, int break_state) {
    /* no way to send a break */
    return;
}

static int uart_avm_startup(struct uart_port *port){
    int ret = 0;
    unsigned long flags;
	struct avm_serial_priv *port_priv_data = port->private_data;

	/* block the IRQs */
    local_irq_save(flags);

    port_priv_data->uart_avm_set_baudrate(port);
	 
    /* setup FCR */
	tx_enabled(port) = 1;
	rx_enabled(port) = 1;

	ret = request_irq( port->irq, port_priv_data->uart_avm_irq, IRQF_DISABLED, port_priv_data->uart_avm_name, port);

	/* enable Interrupts */
    if(!uart_reboot_in_progress) {
        port_priv_data->uart_avm_enable_tx_irq(port_priv_data);
        port_priv_data->uart_avm_enable_rx_irq(port_priv_data);
    }

	local_irq_restore(flags);

	UART_PRINTK("[%s] Setup IRQ %d\n", __FUNCTION__, port->irq);

    return ret;
}

static void uart_avm_shutdown(struct uart_port *port) {
    unsigned long flags;
	struct avm_serial_priv *port_priv_data = port->private_data;

    local_irq_save(flags);
    port_priv_data->uart_avm_disable_tx_irq(port_priv_data);
    port_priv_data->uart_avm_disable_rx_irq(port_priv_data);
	local_irq_restore(flags);
    
	disable_irq( port->irq);
	free_irq( port->irq, port);
    
}


static void uart_avm_set_termios(struct uart_port *port, struct ktermios *termios, struct ktermios *old) {
    unsigned long flags;
    unsigned int f_size_chg = 1;
    unsigned int f_baudrate_chg = 1;
    unsigned int cflag = termios->c_cflag;
	struct avm_serial_priv *port_priv_data = port->private_data;
    struct avm_8250_regs *regs;

    u32 wordsize = 0;
    u32 baudrate = 0;

	/*
	 * We don't support modem control lines.
	 */
	termios->c_cflag &= ~(HUPCL | CRTSCTS | CMSPAR);
	termios->c_cflag |= CLOCAL;

    //  only support baudrate change and word length change
    if ( old ) {
        if ( (old->c_cflag & CSIZE) == (cflag & CSIZE) ) {
            f_size_chg = 0;
        }
        if ( (old->c_cflag & CBAUD) == (cflag & CBAUD) ) {
            f_baudrate_chg = 0;
        }
    }

    if ( f_size_chg || f_baudrate_chg ) {

        if ( f_size_chg ) {
            switch (cflag & CSIZE) {
				case CS5:
					wordsize = UART_LCR_WLEN5;
					break;
				case CS6:
					wordsize = UART_LCR_WLEN6;
					break;
				case CS7:
					wordsize = UART_LCR_WLEN7;
					break;
				case CS8:
				default:
					wordsize = UART_LCR_WLEN8;
					break;
			}
		}
        if ( f_baudrate_chg ) {

			baudrate = uart_get_baud_rate(port, termios, old, 0, port->uartclk / 16 ); 
			if (port->UART_INFO && port->UART_INFO->port.tty) {
				struct tty_struct *tty = port->UART_INFO->port.tty;
				tty_encode_baud_rate(tty, baudrate, baudrate);			
			}
        }

		spin_lock_irqsave(&port->lock, flags);

		/*
		 * Update the per-port timeout.
		 */
		uart_update_timeout(port, termios->c_cflag, baudrate);

        if ( f_size_chg && (port_priv_data->hwtype == avm_serial_hwtype_8250)) {
			unsigned int lcr;
		    regs = port_priv_data->base_8250;
			lcr = regs->lcr;
			lcr &= ~0x3;
			lcr |= wordsize;
			regs->lcr = lcr;
        }

        if ( f_baudrate_chg ) {
            port_priv_data->baudval = baudrate;
            port_priv_data->uart_avm_set_baudrate(port);
        }
		
		spin_unlock_irqrestore(&port->lock, flags);
    }
}



static const char *uart_avm_type(struct uart_port *port) {
    switch(port->type) {
        case PORT_16550A:
            return "PORT_16550A";
        case PORT_ATHEROS_HI:
            return "PORT_ATHEROS_HI";
        default:
            return NULL;
    }
}



static void uart_avm_release_port(struct uart_port *port) {
    UART_PRINTK("[%s] release port %d", __FUNCTION__, port->line);
	release_mem_region(port->iobase, sizeof(struct avm_8250_regs)); 
}

static int uart_avm_request_port(struct uart_port *port) {
    unsigned int res;
    char *name = "AVM Serial Driver";
    UART_PRINTK("[%s] request port %d", __FUNCTION__, port->line);
	res = request_mem_region(port->iobase, sizeof(struct avm_8250_regs), name) != NULL ? 0 : -EBUSY; 
    return res;
}

static void uart_avm_config_port(struct uart_port *port, int flags) {
	if ( (flags & UART_CONFIG_TYPE)  && (uart_avm_request_port(port) == 0)) {
		port->type = PORT_16550A;
	}
	if ( (flags & UART_CONFIG_TYPE)  && (uart_avm_request_port(port) == 1)) {
		port->type = PORT_ATHEROS_HI;
	}
}

static int uart_avm_verify_port(struct uart_port *port, struct serial_struct *ser) {
	int ret = 0;

	if (ser->type != PORT_UNKNOWN && ser->type != PORT_16550A && ser->type != PORT_ATHEROS_HI)
		ret = -EINVAL;
	if (ser->irq != port->irq)
		ret = -EINVAL;
    if ( ser->baud_base < 9600 ) 
		ret = -EINVAL;

	return ret;
}

static struct uart_ops uart_avm_ops = {
	.tx_empty	= uart_avm_tx_empty,
	.get_mctrl	= uart_avm_get_mctrl,
	.set_mctrl	= uart_avm_set_mctrl,
	.stop_tx	= uart_avm_stop_tx,
	.start_tx	= uart_avm_start_tx,
	.stop_rx	= uart_avm_stop_rx,
	.enable_ms	= uart_avm_enable_ms,
	.break_ctl	= uart_avm_break_ctl,
	.startup	= uart_avm_startup,
	.shutdown	= uart_avm_shutdown,
	.set_termios	= uart_avm_set_termios,
	.type			= uart_avm_type,
	.release_port	= uart_avm_release_port,
	.request_port	= uart_avm_request_port,
	.config_port	= uart_avm_config_port,
	.verify_port	= uart_avm_verify_port,
};



#ifdef CONFIG_SERIAL_AVM_8250_CONSOLE
static void uart_avm_8250_console_putchar(struct uart_port *port, int ch);

static void uart_avm_console_write(struct console *co, const char *s, unsigned int count) {
    struct uart_port *port = &uart_avm_port[avm_console_uart];
	struct avm_serial_priv *port_priv_data = port->private_data;
    if(port_priv_data == NULL) {  /* HACK fuer erly console */
	    uart_console_write(port, s, count, uart_avm_8250_console_putchar); 
    } else {
	    uart_console_write(port, s, count, port_priv_data->uart_avm_console_putchar); 
    }
}


static int __init uart_avm_console_setup(struct console *co, char *options) {
	struct uart_port *port = &uart_avm_port[avm_console_uart];
	int baud = 38400;
	int bits = 8;
	int parity = 'n';
	int flow = 'n';

	/*
	 * Check whether an invalid uart number has been specified, and
	 * if so, search for the first available port that does have
	 * console support.
	 */
	if (options)
		uart_parse_options(options, &baud, &parity, &bits, &flow);
	return uart_set_options(port, co, baud, parity, bits, flow);
}


static struct uart_driver uart_avm_driver;

static struct console uart_avm_console =
{
	.name		= SERIAL_UART_AVM_NAME,
	.write		= uart_avm_console_write,
	.device		= uart_console_device,
	.setup		= uart_avm_console_setup,
	.flags		= CON_PRINTBUFFER,
	.index		= -1,
	.data		= &uart_avm_driver,
};

void uart_avm_console_stop(void) {
	struct uart_port *port = &uart_avm_port[avm_console_uart];
    uart_avm_shutdown(port);
}
EXPORT_SYMBOL(uart_avm_console_stop);
void uart_avm_console_start(void) {
	struct uart_port *port = &uart_avm_port[avm_console_uart];
    uart_avm_startup(port);
}
EXPORT_SYMBOL(uart_avm_console_start);

static int __init rs_avm_console_init(void)
{
	nr_uart_avm_ports = uart_avm_setup_ports();
	uart_avm_post_setup_ports();
	register_console(&uart_avm_console);
	register_reboot_notifier(&uart_notifier);
	return 0;
}
console_initcall(rs_avm_console_init);

#if defined(CONFIG_CPU_FREQ) && defined(CONFIG_MIPS_UR8)
static int __init _avmserial_cpufreq_register_init(void) {
    /*--- printk("[%s]\n", __func__); ---*/
	cpufreq_register_notifier(&notifier_cpufreq_block, CPUFREQ_TRANSITION_NOTIFIER);
	return 0;
}
late_initcall(_avmserial_cpufreq_register_init);
#endif/*--- #if define(CONFIG_CPU_FREQ) && defined(CONFIG_MIPS_UR8) ---*/

int uart_reboot(struct notifier_block *nb __attribute__((unused)), unsigned long event, void *buf __attribute__((unused))) {

	int i;
    /*--- printk("[%s] resetting uart...\n", __FUNCTION__); ---*/
	if ((event != SYS_RESTART) && (event != SYS_HALT) && (event != SYS_POWER_OFF)) {
		return (NOTIFY_DONE);
    }

    uart_reboot_in_progress = 1;

	/*--- Aufraeumen ---*/
    for ( i = 0; i < nr_uart_avm_ports; i++){
        int ch;
        struct avm_serial_priv *port_priv_data = uart_avm_port[i].private_data;
        port_priv_data->uart_avm_disable_rx_irq(port_priv_data);
        port_priv_data->uart_avm_disable_tx_irq(port_priv_data);
        port_priv_data->uart_avm_rx_chars(&uart_avm_port[i], &ch);
    }

    /*--- printk("[%s] done!n", __FUNCTION__); ---*/
	return (NOTIFY_OK);
}



#define UART_AVM_8250_CONSOLE	&uart_avm_console
#else /*--- #ifdef CONFIG_SERIAL_AVM_8250_CONSOLE ---*/
#define UART_AVM_8250_CONSOLE	NULL
#endif /*--- #else ---*/ /*--- #ifdef CONFIG_SERIAL_AVM_8250_CONSOLE ---*/


static struct uart_driver uart_avm_driver = {
	.owner			= THIS_MODULE,
	.driver_name	= SERIAL_UART_AVM_NAME,
	.dev_name		= SERIAL_UART_AVM_NAME,	
	.major			= SERIAL_UART_AVM_MAJOR,
	.minor			= SERIAL_UART_AVM_MINOR,
	.cons			= UART_AVM_8250_CONSOLE,
	/*--- .nr wird nach uart_avm_setup_ports() aufruf gesetzt ---*/
};

static int __init uart_avm_init(void) {
	int ret;


	nr_uart_avm_ports = uart_avm_setup_ports();
	uart_avm_post_setup_ports();

	ret = uart_register_driver(&uart_avm_driver);
	if (ret == 0){
		int i;
		for ( i = 0; i < nr_uart_avm_ports; i++){
			uart_add_one_port(&uart_avm_driver, &uart_avm_port[i]);
		}
	}
	return ret;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#include "serial_avm_8250.c"
#if defined(CONFIG_SERIAL_AVM_ATH_HI)
#include "serial_avm_ath_hi.c"

#endif /*--- #if defined(CONFIG_SERIAL_AVM_ATH_HI) ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void uart_avm_post_setup_ports(void) {
	int i;
	uart_avm_driver.nr = nr_uart_avm_ports;

	for (i = 0; i < nr_uart_avm_ports; i++) {
		if ( i >= NR_MAX_UARTS) {
			printk("[UART AVM] Max Nr. Uartports(%d) ueberschritten: %d\n", NR_MAX_UARTS, i);
			nr_uart_avm_ports = NR_MAX_UARTS;
			break;
		}
		uart_avm_port[i].ops         = &uart_avm_ops;
		uart_avm_port[i].flags       = ASYNC_BOOT_AUTOCONF;

		if ( uart_avm_port[i].private_data == NULL ) {
			struct avm_serial_priv *priv_data = &(avm_uarts_priv_data[i]); 
			uart_avm_port[i].private_data   = (char *)priv_data;
			printk(KERN_ERR "[%s] setup membase=%#x for uart%d\n",__FUNCTION__, (unsigned int)uart_avm_port[i].membase, i );

            switch(i) {
                case 0:  /* 8250 */

		            uart_avm_port[i].type               = PORT_16550A;
	                priv_data->uart_avm_name            = "AVM Serial (8250)";
                    priv_data->hwtype                   = avm_serial_hwtype_8250;
                    priv_data->base_8250                = (struct avm_8250_regs *)(uart_avm_port[i].iobase | KSEG1);
                    priv_data->uart_avm_enable_tx_irq   = uart_avm_8250_enable_tx_irq   ;
                    priv_data->uart_avm_disable_tx_irq  = uart_avm_8250_disable_tx_irq  ;
                    priv_data->uart_avm_enable_rx_irq   = uart_avm_8250_enable_rx_irq   ;
                    priv_data->uart_avm_disable_rx_irq  = uart_avm_8250_disable_rx_irq  ;

                    priv_data->uart_avm_rx_chars        = uart_avm_8250_rx_chars        ;
                    priv_data->uart_avm_tx_chars        = uart_avm_8250_tx_chars        ;

                    priv_data->uart_avm_tx_empty        = uart_avm_8250_tx_empty        ;
                    priv_data->uart_avm_set_baudrate    = uart_avm_8250_set_baudrate    ;

                    priv_data->uart_avm_irq             = uart_avm_8250_irq             ;

                    priv_data->uart_avm_console_putchar = uart_avm_8250_console_putchar ;
                    break;
#if defined(CONFIG_SERIAL_AVM_ATH_HI)
                case 1:  /* Atheros High Speed UART */
		            uart_avm_port[i].type               = PORT_ATHEROS_HI;
	                priv_data->uart_avm_name            = "AVM Serial (Atheros HI)";
                    priv_data->hwtype                   = avm_serial_hwtype_ath_hi;
                    priv_data->base_ath_hi              = (struct avm_ath_hi_regs *)(uart_avm_port[i].iobase | KSEG1);
                    priv_data->uart_avm_enable_tx_irq   = uart_avm_ath_hi_enable_tx_irq   ;
                    priv_data->uart_avm_disable_tx_irq  = uart_avm_ath_hi_disable_tx_irq  ;
                    priv_data->uart_avm_enable_rx_irq   = uart_avm_ath_hi_enable_rx_irq   ;
                    priv_data->uart_avm_disable_rx_irq  = uart_avm_ath_hi_disable_rx_irq  ;

                    priv_data->uart_avm_rx_chars        = uart_avm_ath_hi_rx_chars        ;
                    priv_data->uart_avm_tx_chars        = uart_avm_ath_hi_tx_chars        ;

                    priv_data->uart_avm_tx_empty        = uart_avm_ath_hi_tx_empty        ;
                    priv_data->uart_avm_set_baudrate    = uart_avm_ath_hi_set_baudrate    ;

                    priv_data->uart_avm_irq             = uart_avm_ath_hi_irq             ;

                    priv_data->uart_avm_console_putchar = uart_avm_ath_hi_console_putchar ;
             
                    {
                        union avm_ath_hi_regs_config config; 
                        union avm_ath_hi_regs_irq_status enable;
                        union _934x_switch_clock_source_control *clk_ctrl = (union _934x_switch_clock_source_control *)((ATH_SWITCH_CLK_CONFIG) | KSEG1);
                        /*--- printk("[CLK_CTRL] 0x%x\n", *((volatile unsigned int *)((ATH_SWITCH_CLK_CONFIG) | KSEG1))); ---*/
                        /*--- *((volatile unsigned int *)((ATH_SWITCH_CLK_CONFIG) | KSEG1)) |= (1 << 7); ---*/
                        /*--- printk("[CLK_CTRL] 0x%x\n", *((volatile unsigned int *)((ATH_SWITCH_CLK_CONFIG) | KSEG1))); ---*/
                        clk_ctrl->Bits.uart1_clk_sel = 1;
                        wmb();
                        ath_reg_rmw_clear(ATH_RESET, ATH_RESET_UART1);

                        udelay(100);

                        enable.Register = 0;
                        enable.Bits.tx_empty = 0;
                        enable.Bits.rx_full = 0;
                        enable.Bits.rx_break_off = 0;
                        enable.Bits.rx_break_on = 0;
                        enable.Bits.rx_parity_err = 0;
                        enable.Bits.tx_overflow_err = 0;
                        enable.Bits.rx_overflow_err = 0;
                        enable.Bits.rx_framing_err = 0;
                        enable.Bits.tx_ready_int = 0;
                        enable.Bits.tx_ready_int = 0;
                        enable.Bits.rx_valid_int = 0;

                        config.Register = 0;
                        config.Bits.flow_control = 3; /* reverse RTS/CTS flow control */
                        /*--- config.Bits.flow_control = 2; ---*/ /* normal RTS/CTS flow control */
                        config.Bits.rx_ready_oride = 0; /*--- kein flow control immer ready ---*/
                        config.Bits.tx_ready_oride = 0; /*--- kein flow control immer ready ---*/
                        /*------------------------------------------------------------------*\
                         * ACHTUNG: Hier ist das Datenblatt falsch: 2 ist DTE Mode zumindest nach dem Applikation sheet
                        \*------------------------------------------------------------------*/
                        config.Bits.interface_mode = 2; /* DTE mode, tx on TD, rx on RD */
                        config.Bits.parity_mode = 0; /* keine parity */
                        config.Bits.irq_en = 0;

                        wmb();
                        priv_data->base_ath_hi->enable = enable;
                        wmb();
                        priv_data->base_ath_hi->config = config;

                        priv_data->baudval = 9600;
                        
                    }

                    break;
#endif /*--- #if defined(CONFIG_SERIAL_AVM_ATH_HI) ---*/
                default:
                    panic ("no hardware driver functions avail\n");
            }
		}
	}
}

static void __exit uart_avm_exit(void) {
	int i;
	unregister_reboot_notifier(&uart_notifier);
	for ( i = 0; i < nr_uart_avm_ports; i++){
		uart_remove_one_port(&uart_avm_driver, &uart_avm_port[i]);
	}
	uart_unregister_driver(&uart_avm_driver);
}

module_init(uart_avm_init);
module_exit(uart_avm_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("AVM Serial Driver for 8250 16550-Uart");

