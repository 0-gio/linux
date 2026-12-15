#ifndef EXPORT_SYMTAB
#define EXPORT_SYMTAB
#endif

//#include <linux/config.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/signal.h>
#include <linux/sched.h>
#include <linux/interrupt.h>
#include <linux/irq.h>
#include <linux/init.h>
#include <linux/resource.h>
#include <linux/proc_fs.h>
#include <linux/miscdevice.h>
#include <asm/types.h>
#include <asm/irq.h>
#include <asm/delay.h>
#include <asm/system.h>
#include <asm/prom.h>
#include <linux/slab.h>

#define GPIO_FUNCTION_TABLE
#include <atheros_gpio.h>

#include <atheros.h>



struct _hw_gpio_irqhandle *ath_avm_gpio_first_handle;

unsigned int ath_gpio_int_both_edge;


/*------------------------------------------------------------------------------------------*\
 * LOW LEVEL GPIO ACCESS FUNCTIONS
\*------------------------------------------------------------------------------------------*/


void ath_gpio_config_output(int gpio) {
    if(is_ar934x())
        ath_reg_rmw_clear(ATH_GPIO_OE, (1 << gpio));
    else
        ath_reg_rmw_set(ATH_GPIO_OE, (1 << gpio));
}

void ath_gpio_config_input(int gpio)
{
    if(is_ar934x())
        ath_reg_rmw_set(ATH_GPIO_OE, (1 << gpio));
    else
        ath_reg_rmw_clear(ATH_GPIO_OE, (1 << gpio));
}

void ath_gpio_out_val(int gpio, int val) {
    if (val & 0x1) {
        ath_reg_rmw_set(ATH_GPIO_OUT, (1 << gpio));
    }
    else {
        ath_reg_rmw_clear(ATH_GPIO_OUT, (1 << gpio));
    }
}

int ath_gpio_in_val(int gpio) {
    /*--- printk(KERN_ERR "[%s] gpio=0x%x both_edge=0x%x => val=0x%x (active %s)\n", __FUNCTION__, ---*/
            /*--- (1 << gpio) & ath_reg_rd(ATH_GPIO_IN), ath_gpio_int_both_edge, ---*/
            /*--- (1 << gpio) & (ath_reg_rd(ATH_GPIO_IN) ^ ath_gpio_int_both_edge), ---*/
            /*--- (ath_reg_rd(ATH_GPIO_INT_POLARITY) & (1 << gpio)) ? "high" : "low"); ---*/
    return (1 << gpio) & (ath_reg_rd(ATH_GPIO_IN) ^ ath_gpio_int_both_edge);
}

static void ath_gpio_intr_enable(unsigned int irq)
{
	struct irq_desc *desc = irq_to_desc(irq);
    /*--- printk(KERN_ERR "[%s] status=0x%x\n", __FUNCTION__, desc->status); ---*/
    ath_reg_rmw_set(ATH_GPIO_INT_MASK, 
                      (1 << (irq - ATH_GPIO_IRQ_BASE)));
	desc->status &= ~IRQ_MASKED;
}

static void ath_gpio_intr_unmask(unsigned int irq)
{
    ath_reg_rmw_set(ATH_GPIO_INT_MASK, 
                      (1 << (irq - ATH_GPIO_IRQ_BASE)));
}

static void ath_gpio_intr_mask(unsigned int irq)
{
    ath_reg_rmw_clear(ATH_GPIO_INT_MASK, (1 << (irq - ATH_GPIO_IRQ_BASE)));
}

static void ath_gpio_intr_disable(unsigned int irq)
{
    ath_reg_rmw_clear(ATH_GPIO_INT_MASK, 
                        (1 << (irq - ATH_GPIO_IRQ_BASE)));
}

static unsigned int ath_gpio_intr_startup(unsigned int irq)
{
    /*--- ath_reg_rmw_set(ATH_GPIO_INT_PENDING, (1 << (irq - ATH_GPIO_IRQ_BASE))); ---*/
    ath_reg_rmw_set(ATH_GPIO_INT_ENABLE, (1 << (irq - ATH_GPIO_IRQ_BASE)));
	ath_gpio_intr_enable(irq);
	return 0;
}

static void ath_gpio_intr_shutdown(unsigned int irq)
{
	ath_gpio_intr_disable(irq);
}

static void ath_gpio_intr_ack(unsigned int irq)
{
    unsigned int gpio_bit = (1 << (irq - ATH_GPIO_IRQ_BASE));

    if(unlikely(ath_gpio_int_both_edge & gpio_bit)) {
    	ath_reg_wr(ATH_GPIO_INT_POLARITY, ath_reg_rd(ATH_GPIO_INT_POLARITY) ^ gpio_bit);
	    ath_reg_rd(ATH_GPIO_INT_POLARITY);
    }
}

static void ath_gpio_intr_end(unsigned int irq)
{
	if (!(irq_desc[irq].status & (IRQ_DISABLED | IRQ_INPROGRESS)))
	    ath_gpio_intr_enable(irq);
}

static int ath_gpio_intr_set_affinity(unsigned int irq, const struct cpumask *mask)
{
	/* 
     * Only 1 CPU; ignore affinity request
     */
	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_gpio_intr_set_type(unsigned int irq, unsigned int flow_type)
{
    unsigned int gpio_bit;
    struct irq_desc *desc = &irq_desc[irq];

    gpio_bit = 1 << (irq - ATH_GPIO_IRQ_BASE);
    /*--- printk(KERN_ERR "[%s]: irq %d trigger type %d\n", __func__, irq, flow_type); ---*/

    switch (flow_type) {
        case IRQF_TRIGGER_NONE:
            printk(KERN_ERR "[%s %d]: Assuming IRQ%d level triggered are already configured!\n", __func__, __LINE__, irq);
            ath_gpio_int_both_edge &= ~gpio_bit;
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_level_irq);
	        spin_lock(&desc->lock);
            break;
        case IRQF_TRIGGER_RISING:
            /* edge triggered & active high */
            ath_gpio_int_both_edge &= ~gpio_bit;
            ath_reg_rmw_clear(ATH_GPIO_INT_TYPE, gpio_bit);
            ath_reg_rmw_set (ATH_GPIO_INT_POLARITY, gpio_bit);
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_edge_irq);
	        spin_lock(&desc->lock);
            break;
        case IRQF_TRIGGER_FALLING:
            /* edge triggered & active low */
            ath_gpio_int_both_edge &= ~gpio_bit;
            ath_reg_rmw_clear(ATH_GPIO_INT_TYPE, gpio_bit);
            ath_reg_rmw_clear(ATH_GPIO_INT_POLARITY, gpio_bit);
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_edge_irq);
	        spin_lock(&desc->lock);
            break;
        case IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING | IRQF_TRIGGER_HIGH:
            /* both edge triggered & active high (emuliert, initial wie IRQF_TRIGGER_RISING) */
            ath_gpio_int_both_edge |= gpio_bit;
            printk(KERN_ERR "[%s] gpio_bit=9x%x both_edge=0x%x", __FUNCTION__, gpio_bit, ath_gpio_int_both_edge);
            ath_reg_rmw_clear(ATH_GPIO_INT_TYPE, gpio_bit);
            ath_reg_rmw_set (ATH_GPIO_INT_POLARITY, gpio_bit);
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_edge_irq);
	        spin_lock(&desc->lock);
            break;
        case IRQF_TRIGGER_RISING | IRQF_TRIGGER_FALLING | IRQF_TRIGGER_LOW:
            /* both edge triggered & active high (emuliert, initial wie IRQF_TRIGGER_FALLING) */
            ath_gpio_int_both_edge |= gpio_bit;
            ath_reg_rmw_clear(ATH_GPIO_INT_TYPE, gpio_bit);
            ath_reg_rmw_clear (ATH_GPIO_INT_POLARITY, gpio_bit);
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_edge_irq);
	        spin_lock(&desc->lock);
            break;
        case IRQF_TRIGGER_HIGH:
            /* level sensitive & active high */
            ath_gpio_int_both_edge &= ~gpio_bit;
            ath_reg_rmw_set(ATH_GPIO_INT_TYPE, gpio_bit);
            ath_reg_rmw_set (ATH_GPIO_INT_POLARITY, gpio_bit);
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_level_irq);
	        spin_lock(&desc->lock);
            break;
        case IRQF_TRIGGER_LOW:
            /* level sensitive & active low */
            ath_gpio_int_both_edge &= ~gpio_bit;
            ath_reg_rmw_set(ATH_GPIO_INT_TYPE, gpio_bit);
            ath_reg_rmw_clear(ATH_GPIO_INT_POLARITY, gpio_bit);
	        spin_unlock(&desc->lock);  /*--- wir dürfen den Lock nicht behalten sonst haben wir einen deadlock ---*/
            set_irq_handler(irq, handle_level_irq);
	        spin_lock(&desc->lock);
            break;
        default:
            printk(KERN_ERR "[%s %d]: Invalid irq %d trigger type %d\n", __func__, __LINE__, irq, flow_type);
            break;
    }

    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct irq_chip /* hw_interrupt_type */ ath_gpio_intr_controller = {
	.name		    = "AR7240 GPIO",
	.set_type       = ath_gpio_intr_set_type,
	.startup	    = ath_gpio_intr_startup,
	.shutdown	    = ath_gpio_intr_shutdown,
	.enable		    = ath_gpio_intr_enable,
	.disable	    = ath_gpio_intr_disable,
    .mask           = ath_gpio_intr_mask,
    .unmask         = ath_gpio_intr_unmask,
    .ack            = ath_gpio_intr_ack,
	.end		    = ath_gpio_intr_end,
	.eoi		    = ath_gpio_intr_end,
	.set_affinity   = ath_gpio_intr_set_affinity,
};

void ath_gpio_irq_init(int irq_base)
{
	int i;
    ath_gpio_int_both_edge = 0;
	for (i = irq_base; i < irq_base + ATH_GPIO_IRQ_COUNT; i++) {
		irq_desc[i].status  = IRQ_DISABLED;
		irq_desc[i].action  = NULL;
		irq_desc[i].depth   = 1;
		//irq_desc[i].chip = &ath_gpio_intr_controller;
		set_irq_chip_and_handler(i, &ath_gpio_intr_controller,
					 handle_level_irq);
	}
    printk(KERN_ERR "[%s] done\n", __FUNCTION__);
}



/*------------------------------------------------------------------------------------------*\
 * AVM GPIO API
\*------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_avm_gpio_dump_registers(const char *prefix) {
    printk( KERN_ERR "[%s] GPIO register dump:\n", prefix ? prefix : "");
    printk( KERN_ERR "    ATH_GPIO_OE(%08x)               = 0x%08x\n", KSEG1ADDR(ATH_GPIO_OE),  ath_reg_rd(ATH_GPIO_OE));
    printk( KERN_ERR "    ATH_GPIO_IN(%08x)               = 0x%08x\n", KSEG1ADDR(ATH_GPIO_IN),  ath_reg_rd(ATH_GPIO_IN));
    printk( KERN_ERR "    ATH_GPIO_OUT(%08x)              = 0x%08x\n", KSEG1ADDR(ATH_GPIO_OUT), ath_reg_rd(ATH_GPIO_OUT));
    printk( KERN_ERR "    ATH_GPIO_INT_ENABLE(%08x)       = 0x%08x\n", KSEG1ADDR(ATH_GPIO_INT_ENABLE), ath_reg_rd(ATH_GPIO_INT_ENABLE));
    printk( KERN_ERR "    ATH_GPIO_INT_TYPE(%08x)         = 0x%08x\n", KSEG1ADDR(ATH_GPIO_INT_TYPE), ath_reg_rd(ATH_GPIO_INT_TYPE));
    printk( KERN_ERR "    ATH_GPIO_INT_POLARITY(%08x)     = 0x%08x\n", KSEG1ADDR(ATH_GPIO_INT_POLARITY), ath_reg_rd(ATH_GPIO_INT_POLARITY));
    printk( KERN_ERR "    ATH_GPIO_INT_PENDING(%08x)      = 0x%08x\n", KSEG1ADDR(ATH_GPIO_INT_PENDING), ath_reg_rd(ATH_GPIO_INT_PENDING));
    printk( KERN_ERR "    ATH_GPIO_INT_MASK(%08x)         = 0x%08x\n", KSEG1ADDR(ATH_GPIO_INT_MASK), ath_reg_rd(ATH_GPIO_INT_MASK));
#ifdef CONFIG_MACH_AR724x
    printk( KERN_ERR "    ATH_GPIO_FUNCTIONS(%08x)        = 0x%08x\n", KSEG1ADDR(ATH_GPIO_FUNCTIONS), ath_reg_rd(ATH_GPIO_FUNCTIONS));
    printk( KERN_ERR "    ATH_GPIO_FUNCTION_2             = 0x%08x\n", ath_reg_rd(ATH_GPIO_FUNCTION_2));
#endif /*--- #ifdef CONFIG_MACH_AR724x ---*/
#ifdef CONFIG_MACH_AR934x
    printk( KERN_ERR "    ATH_GPIO_IN_ETH_SWITCH_LED(%08x)= 0x%08x\n",              KSEG1ADDR(ATH_GPIO_IN_ETH_SWITCH_LED), ath_reg_rd(ATH_GPIO_IN_ETH_SWITCH_LED));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION0(%08x)    = 0x%08x (gpio 0-3)\n",   KSEG1ADDR(ATH_GPIO_OUT_FUNCTION0), ath_reg_rd(ATH_GPIO_OUT_FUNCTION0));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION1(%08x)    = 0x%08x (gpio 4-7)\n",   KSEG1ADDR(ATH_GPIO_OUT_FUNCTION1), ath_reg_rd(ATH_GPIO_OUT_FUNCTION1));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION2(%08x)    = 0x%08x (gpio 8-11)\n",  KSEG1ADDR(ATH_GPIO_OUT_FUNCTION2), ath_reg_rd(ATH_GPIO_OUT_FUNCTION2));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION3(%08x)    = 0x%08x (gpio 12-15)\n", KSEG1ADDR(ATH_GPIO_OUT_FUNCTION3), ath_reg_rd(ATH_GPIO_OUT_FUNCTION3));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION4(%08x)    = 0x%08x (gpio 16-19)\n", KSEG1ADDR(ATH_GPIO_OUT_FUNCTION4), ath_reg_rd(ATH_GPIO_OUT_FUNCTION4));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE0(%08x)       = 0x%08x (UART0/SPI)\n",  KSEG1ADDR(ATH_GPIO_IN_ENABLE0), ath_reg_rd(ATH_GPIO_IN_ENABLE0));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE1(%08x)       = 0x%08x (I2C)\n",        KSEG1ADDR(ATH_GPIO_IN_ENABLE1), ath_reg_rd(ATH_GPIO_IN_ENABLE1));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE2(%08x)       = 0x%08x (ETHRX)\n",      KSEG1ADDR(ATH_GPIO_IN_ENABLE2), ath_reg_rd(ATH_GPIO_IN_ENABLE2));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE3(%08x)       = 0x%08x (MDIO)\n",       KSEG1ADDR(ATH_GPIO_IN_ENABLE3), ath_reg_rd(ATH_GPIO_IN_ENABLE3));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE4(%08x)       = 0x%08x (SLIC)\n",       KSEG1ADDR(ATH_GPIO_IN_ENABLE4), ath_reg_rd(ATH_GPIO_IN_ENABLE4));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE5(%08x)       = 0x%08x (?)\n",          KSEG1ADDR(ATH_GPIO_IN_ENABLE5), ath_reg_rd(ATH_GPIO_IN_ENABLE5));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE6(%08x)       = 0x%08x (?)\n",          KSEG1ADDR(ATH_GPIO_IN_ENABLE6), ath_reg_rd(ATH_GPIO_IN_ENABLE6));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE7(%08x)       = 0x%08x (?)\n",          KSEG1ADDR(ATH_GPIO_IN_ENABLE7), ath_reg_rd(ATH_GPIO_IN_ENABLE7));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE8(%08x)       = 0x%08x (?)\n",          KSEG1ADDR(ATH_GPIO_IN_ENABLE8), ath_reg_rd(ATH_GPIO_IN_ENABLE8));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE9(%08x)       = 0x%08x (UART1)\n",      KSEG1ADDR(ATH_GPIO_IN_ENABLE9), ath_reg_rd(ATH_GPIO_IN_ENABLE9));
    printk( KERN_ERR "    ATH_GPIO_FUNCTIONS(%08x)        = 0x%08x\n",              KSEG1ADDR(ATH_GPIO_FUNCTIONS), ath_reg_rd(ATH_GPIO_FUNCTIONS));
#endif/*--- #ifdef CONFIG_MACH_AR934x ---*/
}
EXPORT_SYMBOL(ath_avm_gpio_dump_registers);

#ifdef CONFIG_MACH_AR934x
/*--------------------------------------------------------------------------------*\
 * mbahr: Doppelbelegung erlaubt ?
 * was sind ATH_GPIO_IN_ENABLE5 - ATH_GPIO_IN_ENABLE8 ?? 
\*--------------------------------------------------------------------------------*/
static void ath_infunction_clear(unsigned int gpio_pin) {
    unsigned int inaddr, i;
    for(inaddr = ATH_GPIO_IN_ENABLE0; inaddr <= ATH_GPIO_IN_ENABLE9; inaddr += sizeof(unsigned int)) {
        unsigned int funcin_val;
        if((inaddr >= ATH_GPIO_IN_ENABLE4) && (inaddr != ATH_GPIO_IN_ENABLE9)) {
            /*--- undokumentiert ?  ---*/
            continue;
        }
        funcin_val  = ath_reg_rd(inaddr);
        for(i = 0; i < 32; i += 8) {
            if(((funcin_val >> i) & 0xFF) == gpio_pin) {
                printk(KERN_ERR"warning[%d]: %08x %08x contain gpio_pin %d\n", i, inaddr, funcin_val, gpio_pin);
                funcin_val = (funcin_val & ~(0xFF << i));
                ath_reg_wr(inaddr, funcin_val);
            }
        }
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void __gpio_infunction_set(unsigned int gpio_pin, int func) 
{
    unsigned int val;
#if 0
    if(((func == GPIO_IN_SPI_MISO) || (func == GPIO_IN_UART0_SIN)) && (gpio_pin > 17)) {
        printk("[%s] error: invalid GPIO %d for input function %d (only gpio pin < 18 allowed)\n",__FUNCTION__, gpio_pin, func);
        return;
    }
#endif
    ath_infunction_clear(gpio_pin);
    if(func == NO_FUNCTION) {
        printk("[%s] Clear input function register for gpio %d\n", __FUNCTION__, gpio_pin);
        return;
    }
    val = ath_reg_rd(GPIO_IN_ENABLE_REG(func));
    val = GPIO_IN_ENABLE_SET(val, func, gpio_pin);
    ath_reg_wr(GPIO_IN_ENABLE_REG(func), val);
    /*--- printk("[%s] Set input function register for gpio %u to func %d (reg=0x%x, val=0x%x)\n", __FUNCTION__, ---*/ 
            /*--- gpio_pin, func, GPIO_IN_ENABLE_REG(func), val); ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void __gpio_outfunction_set(unsigned int gpio_pin, int func) 
{
    unsigned int val;
    if(func == NO_FUNCTION)
        func = 0;
    val = ath_reg_rd(GPIO_OUT_FUNC_REG(gpio_pin));
    val = GPIO_OUT_FUNC_SET(val, func, gpio_pin);
    ath_reg_wr(GPIO_OUT_FUNC_REG(gpio_pin), val);
    /*--- printk("[%s] Set output function register for gpio %u to func %d (reg=0x%x, val=0x%x)\n", __FUNCTION__, ---*/ 
           /*--- gpio_pin, func, GPIO_OUT_FUNC_REG(gpio_pin), val); ---*/
}
static inline void ath_avm_gpio_infunction_set(unsigned int gpio_pin, int func) 
{
    __gpio_outfunction_set(gpio_pin, NO_FUNCTION);
    __gpio_infunction_set(gpio_pin, func);
}
static inline void ath_avm_gpio_outfunction_set(unsigned int gpio_pin, int func) 
{
    __gpio_infunction_set(gpio_pin, NO_FUNCTION);
    __gpio_outfunction_set(gpio_pin, func);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_avm_gpio_init_functions(void)
{
    unsigned int hwrev, pin, i, inaddr;
    char *s, *p;
    struct _gpio_function *gpio_table = NULL;

    s = prom_getenv("HWRevision");
    if (s) {
		hwrev = simple_strtoul(s, &p, 10);
	} else {
	  printk("[%s] error: no HWRevision detected in environment variables\n",__FUNCTION__);
	  BUG_ON(1);
	}

    for(i = 0; i < sizeof(gpio_func_tables)/sizeof(struct _gpio_func_table); i++) {
        if(gpio_func_tables[i].hwrev == hwrev) {
            gpio_table = gpio_func_tables[i].table;
            break;
        }

    }
    if(i == sizeof(gpio_func_tables)/sizeof(struct _gpio_func_table)) {
        /*--- Kein Tabelleneintrag für HWRevsion ---*/
        return;
    }
#if 0
    for(inaddr = ATH_GPIO_IN_ENABLE0; inaddr <= ATH_GPIO_IN_ENABLE9; inaddr += sizeof(unsigned int)) {
        if((inaddr >= ATH_GPIO_IN_ENABLE4) && (inaddr != ATH_GPIO_IN_ENABLE9)) {
            /*--- undokumentiert ?  ---*/
            continue;
        }
        printk("[%s] ATH_GPIO_IN_ENABLE: 0x%x => 0x%x\n", __FUNCTION__, inaddr, ath_reg_rd(inaddr));
        ath_reg_wr(inaddr, 0);
    }
	printk("[%s] Setting gpio functions for HWRevision %d\n", __FUNCTION__, hwrev);
#endif
    for(pin = 0; pin < gpio_func_tables[i].size; pin++) {
        if(gpio_table[pin].func == IGNORE_FUNCTION)
            continue;

        if(pin < 4)
            ath_reg_rmw_set(ATH_GPIO_FUNCTIONS, ATH_GPIO_FUNCTION_JTAG_DISABLE);

        if(gpio_table[pin].dir == GPIO_INPUT_PIN) {
            ath_avm_gpio_infunction_set(pin, gpio_table[pin].func);
            ath_gpio_config_input(pin);
        } else {
            ath_avm_gpio_outfunction_set(pin, gpio_table[pin].func);
            ath_gpio_config_output(pin);
        }
    }

}
#endif/*--- #ifdef CONFIG_MACH_AR934x ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_gpio_setup_pin_mode(unsigned int gpio_pin, enum _hw_gpio_function pin_mode, enum _hw_gpio_direction pin_dir)
{
#ifdef CONFIG_MACH_AR724x
    unsigned int bits = 0;
    unsigned int bits2 = 0;
#endif

	switch (gpio_pin) {
#ifdef CONFIG_MACH_AR724x
		case 0:
			/* SPI Chip select on GPIO_0 [Bit 13] */
			bits |= ATH_GPIO_FUNCTION_SPI_CS_0_EN; 
			/* Enables I2S_WS on GPIO_0 [FUNC_2 Bit 4] */
			bits2 |= ATH_GPIO_FUNCTION_2_EN_I2WS_ON_0;
			break;
		case 1:
			/* SPI Chip select on GPIO_1 [Bit 14] */
			bits |= ATH_GPIO_FUNCTION_SPI_CS_1_EN;
			/* Enables I2S_CK Out on GPIO_1 [FUNC_2 Bit 3] */
			bits2 |= ATH_GPIO_FUNCTION_2_EN_I2SCK_ON_1;
			break;
		case 2:
		case 3:
		case 4:
		case 5:
			/* SPI Chip select on GPIO_2 - GPIO_5 [Bit 18] */
			bits |= ATH_GPIO_FUNCTION_SPI_EN;
			break;
		case 6:
		case 7:
		case 8:
		/*--- case 11: ---*/
		/*--- case 12: ---*/
			/* I2S on GPIO_6-8 and 11-12 [Bit 26] */
			bits |= ATH_GPIO_FUNCTION_I2S0_EN;
			break;
		case 9:
		case 10:
			/* Enables UART on GPIO_11 and GPIO_12 [Bit 1] */
			bits |= ATH_GPIO_FUNCTION_UART_EN;
			break;
		case 11:
            if( pin_mode == GPIO_PIN ) {
			    /* Master Audio CLK_MCK on GPIO_11 (only if Bit 26 is set) [Bit 27] - clear only! */
			    bits |= ATH_GPIO_FUNCTION_I2S_MCKEN; 
			    /* Disable undocumented Function [Bit 20] (otherwise GPIO mode won't work) */
			    bits |= ATH_GPIO_FUNCTION_CLK_OBS6_ENABLE;
            }
		case 12:
			/* Enables UART RTS/CTS on GPIO_11 and GPIO_12 [Bit 2] - default */
			bits |= ATH_GPIO_FUNCTION_UART_RTS_CTS_EN;
			/* I2S on GPIO_6-8 and 11-12 [Bit 26] - clear only! */
            if( pin_mode == GPIO_PIN )
			    bits |= ATH_GPIO_FUNCTION_I2S0_EN; 
            if(gpio_pin == 12) {
                /* Enables I2S_SD on GPIO_12 [FUNC_2 Bit 5] */
                bits2 |= ATH_GPIO_FUNCTION_2_EN_I2WS_ON_0;
            }
			break;
		case 13:
			/* Enables Ethernet LED on GPIO_13 [Bit 13] */
			bits |= ATH_GPIO_FUNCTION_ETH_SWITCH_LED0_EN;
            if( pin_mode == GPIO_PIN )
			    /* Disable undocumented Function [Bit 8] (otherwise GPIO mode won't work) */
			    bits |= ATH_GPIO_FUNCTION_CLK_OBS1_ENABLE;
            if( pin_mode == GPIO_PIN )
			    /* Disable TCK as SPDIF Serial out on GPIO_13 [Bit 30] - clear only! */
			    bits |= ATH_GPIO_FUNCTION_SPDIF_EN; 
			break;
		case 14:
		case 15:
		case 16:
			/* Enables I2C LED on GPIO_14 - 16 [FUNC_2 Bit 1] */
            bits2 |= ATH_GPIO_FUNCTION_2_I2S_ON_LED;
			break;
#elif defined(CONFIG_MACH_AR934x)
#if 0
		case 12: {   
            /*--- ath_avm_gpio_infunction_set(pin, (pin_dir == GPIO_INPUT_PIN) ? XXX : NO_FUNCTION); ---*/
            /*--- ath_avm_gpio_outfunction_set(pin, (pin_dir == GPIO_OUTPUT_PIN) ? XXX : NO_FUNCTION); ---*/

            /*--- /infunc ---*/
            int func4in_val  = ath_reg_rd(ATH_GPIO_IN_ENABLE4) & ~ATH_GPIO_IN_ENABLE4_SLIC_PCM_FS_IN(0xFF) ;
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_12(0xFF);

            ath_infunction_clear(gpio_pin);
            if(pin_dir == GPIO_INPUT_PIN)  { /*--- SLIC_FSC (IN) ---*/
                ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val);  /*--- no output  ---*/
                ath_reg_wr(ATH_GPIO_IN_ENABLE4, func4in_val | ATH_GPIO_IN_ENABLE4_SLIC_PCM_FS_IN(gpio_pin));
                ath_gpio_config_input( gpio_pin );
            } else { /*--- SLIC_FSC (OUT) ---*/
                ath_reg_wr(ATH_GPIO_IN_ENABLE4, func4in_val);  /* no input */
                if(pin_mode != GPIO_PIN) {
                    ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val | ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_12(5));
                    ath_gpio_config_output( gpio_pin );
                }
            }
            break;
        }
		case 13:  {  
            int func1in_val  = ath_reg_rd(ATH_GPIO_IN_ENABLE1) & ~ATH_GPIO_IN_ENABLE1_SLIC_PCM_DCL(0xFF) ;
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_13(0xFF);

            ath_infunction_clear(gpio_pin);
            if(pin_dir == GPIO_INPUT_PIN)  { /*--- SLIC_DCL (IN) ---*/
                ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val); /*--- no output  ---*/
                ath_reg_wr(ATH_GPIO_IN_ENABLE1, func1in_val | ATH_GPIO_IN_ENABLE1_SLIC_PCM_DCL(gpio_pin));
                ath_gpio_config_input( gpio_pin );
            } else { /*--- SLIC_DCL (OUT) ---*/
                int func1in_val  = ath_reg_rd(ATH_GPIO_IN_ENABLE1) & ~ATH_GPIO_IN_ENABLE1_SLIC_PCM_DCL(0xFF) ;
                ath_reg_wr(ATH_GPIO_IN_ENABLE1, func1in_val); /* no input */
                if(pin_mode != GPIO_PIN) {
                    ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val | ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_13(6));
                    ath_gpio_config_output( gpio_pin );
                }
            }
            break;
        }
		case 14: {   /*--- SLIC_DO  (OUT)---*/
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_14(0xFF);
            ath_infunction_clear(gpio_pin);
            if(pin_mode != GPIO_PIN) {
                func3out_val |= ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_14(0x4); /*--- program as SLIC_DATA_OUT ---*/
                ath_gpio_config_output( gpio_pin );
            }
            ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val);
            break;
        }
		case 15: {  
            int func4in_val  = ath_reg_rd(ATH_GPIO_IN_ENABLE4) & ~ATH_GPIO_IN_ENABLE4_SLIC_DATA_IN(0xFF);
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_15(0xFF);

            ath_infunction_clear(gpio_pin);
            if(pin_dir == GPIO_INPUT_PIN)  {  /*--- SLIC_DI (IN)---*/
                ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val);  /*--- no output  ---*/
                ath_reg_wr(ATH_GPIO_IN_ENABLE4, func4in_val | ATH_GPIO_IN_ENABLE4_SLIC_DATA_IN(gpio_pin));
                ath_gpio_config_input( gpio_pin );
            } else { /*--- SLIC_DI (OUT)---*/
                ath_reg_wr(ATH_GPIO_IN_ENABLE4, func4in_val); /* no input */
                ath_gpio_config_output( gpio_pin );
            }
            break;
       }
#endif
            /*--- avm (mbahr): ---*/
		case 12:
            if(pin_dir == GPIO_INPUT_PIN) {
                ath_avm_gpio_infunction_set(gpio_pin, (pin_mode == GPIO_PIN) ? NO_FUNCTION
                                                                             : GPIO_IN_SLIC_PCM_FS);
                ath_gpio_config_input( gpio_pin );
            } else {
                ath_avm_gpio_outfunction_set(gpio_pin, (pin_mode == GPIO_PIN) ? NO_FUNCTION
                                                                              : GPIO_OUT_SLIC_PCM_FS);
                ath_gpio_config_output( gpio_pin );
            }
            break;
		case 13:
            if(pin_dir == GPIO_INPUT_PIN) {
                /*--- IN: SLIC_PCM_DCL (Doppelfunktion mit I2S_MCLK) ---*/
                ath_avm_gpio_infunction_set(gpio_pin, (pin_mode == GPIO_PIN) ? NO_FUNCTION
                                                                             : GPIO_IN_I2S_MCLK); 
                ath_gpio_config_input( gpio_pin );
            } else {
                ath_avm_gpio_outfunction_set(gpio_pin, (pin_mode == GPIO_PIN) ? NO_FUNCTION
                                                                              : GPIO_OUT_SLIC_PCM_CLK);
                ath_gpio_config_output( gpio_pin );
            }
            break;
		case 14:
            /*--- SLIC_DO  (OUT)---*/
            if(pin_dir == GPIO_INPUT_PIN) {
                ath_avm_gpio_infunction_set(gpio_pin, NO_FUNCTION);
                ath_gpio_config_input( gpio_pin );
            } else {
                ath_avm_gpio_outfunction_set(gpio_pin, (pin_mode == GPIO_PIN) ? NO_FUNCTION
                                                                              : GPIO_OUT_SLIC_DATA_OUT);
                ath_gpio_config_output( gpio_pin );
            }
            break;
		case 15:
            if(pin_dir == GPIO_INPUT_PIN) {
                ath_avm_gpio_infunction_set(gpio_pin, (pin_mode == GPIO_PIN) ? NO_FUNCTION
                                                                             : GPIO_IN_SLIC_DATA_IN);
                ath_gpio_config_input( gpio_pin );
            } else {
                ath_avm_gpio_outfunction_set(gpio_pin, NO_FUNCTION);
                ath_gpio_config_output( gpio_pin );
            }
            break;
#endif
		default:
			return -1;
	}
#ifdef CONFIG_MACH_AR724x
	if ( pin_mode == GPIO_PIN ) {
        if(bits)
    		ath_reg_rmw_clear(ATH_GPIO_FUNCTIONS, bits);
        if(bits2)
		    ath_reg_rmw_clear(ATH_GPIO_FUNCTION_2, bits2);
	} else {
        if(bits)
    		ath_reg_rmw_set(ATH_GPIO_FUNCTIONS, bits);
        if(bits2)
		    ath_reg_rmw_set(ATH_GPIO_FUNCTION_2, bits2);
	}
#endif /*--- #ifdef CONFIG_MACH_AR724x ---*/

	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_avm_gpio_ctrl(unsigned int gpio_pin, enum _hw_gpio_function pin_mode, enum _hw_gpio_direction pin_dir)
{
    printk("[%s] gpio=%u as %s direction=%s\n", __FUNCTION__, gpio_pin, 
            pin_mode == GPIO_PIN       ? "gpio"  : "function",
            pin_dir  == GPIO_INPUT_PIN ? "input" : "output");

	ath_gpio_setup_pin_mode(gpio_pin, pin_mode, pin_dir);

    if(pin_mode == GPIO_PIN) {
        if (pin_dir == GPIO_INPUT_PIN)
			ath_gpio_config_input( gpio_pin );
        else
			ath_gpio_config_output( gpio_pin );
    }
    /*--- ath_avm_gpio_dump_registers(__func__); ---*/
    return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_avm_gpio_out_bit(unsigned int gpio_pin, int value)
{	
	if (gpio_pin > ATH_GPIO_IRQ_COUNT) {
		return - 1;
	} 

	ath_gpio_out_val(gpio_pin, value);
	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_avm_gpio_in_bit(unsigned int gpio_pin){
	/* wird von sammel-treiber verwendet */
	return ath_gpio_in_val( gpio_pin ) ? 1 : 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int ath_avm_gpio_in_value(void){
    return ath_reg_rd(ATH_GPIO_IN);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void ath_avm_gpio_set_bitmask(unsigned int mask, unsigned int value){
	/* wird von sammel-treiber verwendet */
	ath_reg_rmw_clear(ATH_GPIO_OUT, mask);
	ath_reg_rmw_set(ATH_GPIO_OUT, (value & mask)); 
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_avm_gpio_init(void){
    printk("[%s]\n", __FUNCTION__);
    /*--- ath_avm_gpio_dump_registers(__func__); ---*/
    ath_avm_gpio_first_handle = NULL;
#ifdef CONFIG_MACH_AR934x
    ath_avm_gpio_init_functions();
#endif
    return 0;
}
arch_initcall(ath_avm_gpio_init);


EXPORT_SYMBOL(ath_avm_gpio_init);
EXPORT_SYMBOL(ath_avm_gpio_ctrl);
EXPORT_SYMBOL(ath_avm_gpio_out_bit);
EXPORT_SYMBOL(ath_avm_gpio_in_bit);
EXPORT_SYMBOL(ath_avm_gpio_in_value);
EXPORT_SYMBOL(ath_avm_gpio_set_bitmask);

