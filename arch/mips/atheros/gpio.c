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
#include <linux/slab.h>

#include <atheros_gpio.h>
#include <atheros.h>


void ath_avm_gpio_dump_registers(void);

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
void ath_avm_gpio_dump_registers(void) {
    printk( KERN_ERR "[%s] GPIO register dump:\n", __FUNCTION__);
    printk( KERN_ERR "    ATH_GPIO_OE               = 0x%08x\n", ath_reg_rd(ATH_GPIO_OE));
    printk( KERN_ERR "    ATH_GPIO_IN               = 0x%08x\n", ath_reg_rd(ATH_GPIO_IN));
    printk( KERN_ERR "    ATH_GPIO_OUT              = 0x%08x\n", ath_reg_rd(ATH_GPIO_OUT));
    /*--- printk( KERN_ERR "    ATH_GPIO_SET          = 0x%x\n", ath_reg_rd(ATH_GPIO_SET)); ---*/
    /*--- printk( KERN_ERR "    ATH_GPIO_CLEAR        = 0x%x\n", ath_reg_rd(ATH_GPIO_CLEAR)); ---*/
    printk( KERN_ERR "    ATH_GPIO_INT_ENABLE       = 0x%08x\n", ath_reg_rd(ATH_GPIO_INT_ENABLE));
    printk( KERN_ERR "    ATH_GPIO_INT_TYPE         = 0x%08x\n", ath_reg_rd(ATH_GPIO_INT_TYPE));
    printk( KERN_ERR "    ATH_GPIO_INT_POLARITY     = 0x%08x\n", ath_reg_rd(ATH_GPIO_INT_POLARITY));
    printk( KERN_ERR "    ATH_GPIO_INT_PENDING      = 0x%08x\n", ath_reg_rd(ATH_GPIO_INT_PENDING));
    printk( KERN_ERR "    ATH_GPIO_INT_MASK         = 0x%08x\n", ath_reg_rd(ATH_GPIO_INT_MASK));
    printk( KERN_ERR "    ATH_GPIO_FUNCTIONS        = 0x%08x\n", ath_reg_rd(ATH_GPIO_FUNCTIONS));
#ifdef CONFIG_MACH_AR724x
    printk( KERN_ERR "    ATH_GPIO_FUNCTION_2       = 0x%08x\n", ath_reg_rd(ATH_GPIO_FUNCTION_2));
#endif /*--- #ifdef CONFIG_MACH_AR724x ---*/
#ifdef CONFIG_MACH_AR934x
    printk( KERN_ERR "    ATH_GPIO_IN_ETH_SWITCH_LED= 0x%08x\n", ath_reg_rd(ATH_GPIO_IN_ETH_SWITCH_LED));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION0    = 0x%08x (gpio 0-3)\n", ath_reg_rd(ATH_GPIO_OUT_FUNCTION0));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION1    = 0x%08x (gpio 4-7)\n", ath_reg_rd(ATH_GPIO_OUT_FUNCTION1));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION2    = 0x%08x (gpio 8-11)\n", ath_reg_rd(ATH_GPIO_OUT_FUNCTION2));
    printk( KERN_ERR "    ATH_GPIO_OUT_FUNCTION3    = 0x%08x (gpio 12-15)\n", ath_reg_rd(ATH_GPIO_OUT_FUNCTION3));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE0       = 0x%08x (UART0/SPI)\n", ath_reg_rd(ATH_GPIO_IN_ENABLE0));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE1       = 0x%08x (I2C)\n", ath_reg_rd(ATH_GPIO_IN_ENABLE1));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE2       = 0x%08x (ETHRX)\n", ath_reg_rd(ATH_GPIO_IN_ENABLE2));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE3       = 0x%08x (MDIO)\n", ath_reg_rd(ATH_GPIO_IN_ENABLE3));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE4       = 0x%08x (SLIC)\n", ath_reg_rd(ATH_GPIO_IN_ENABLE4));
    printk( KERN_ERR "    ATH_GPIO_IN_ENABLE9       = 0x%08x (UART1)\n", ath_reg_rd(ATH_GPIO_IN_ENABLE9));
#endif/*--- #ifdef CONFIG_MACH_AR934x ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_gpio_setup_pin_mode(unsigned int gpio_pin, enum _hw_gpio_function pin_mode ){
	unsigned int function_register = 0;
	unsigned int function_register2 = 0;
	unsigned int bits = 0;
	unsigned int bits2 = 0;
	switch (gpio_pin) {
		case 0:
			/* SPI Chip select on GPIO_0 [Bit 13] */
			bits |= ATH_GPIO_FUNCTION_SPI_CS_0_EN; 
			function_register = ATH_GPIO_FUNCTIONS;
			/* Enables I2S_WS on GPIO_0 [FUNC_2 Bit 4] */
			bits2 |= ATH_GPIO_FUNCTION_2_EN_I2WS_ON_0;
			function_register2 = ATH_GPIO_FUNCTIONS;
			break;
		case 1:
			/* SPI Chip select on GPIO_1 [Bit 14] */
			bits |= ATH_GPIO_FUNCTION_SPI_CS_1_EN;
			function_register = ATH_GPIO_FUNCTIONS;
			/* Enables I2S_CK Out on GPIO_1 [FUNC_2 Bit 3] */
			bits2 |= ATH_GPIO_FUNCTION_2_EN_I2SCK_ON_1;
			function_register2 = ATH_GPIO_FUNCTIONS;
			break;
		case 2:
		case 3:
		case 4:
		case 5:
			/* SPI Chip select on GPIO_2 - GPIO_5 [Bit 18] */
			bits |= ATH_GPIO_FUNCTION_SPI_EN;
			function_register = ATH_GPIO_FUNCTIONS;
			break;
		case 6:
		case 7:
		case 8:
		/*--- case 11: ---*/
		/*--- case 12: ---*/
			/* I2S on GPIO_6-8 and 11-12 [Bit 26] */
			bits |= ATH_GPIO_FUNCTION_I2S0_EN;
			function_register = ATH_GPIO_FUNCTIONS;
			break;
		case 9:
		case 10:
			/* Enables UART on GPIO_11 and GPIO_12 [Bit 1] */
			bits |= ATH_GPIO_FUNCTION_UART_EN;
			function_register = ATH_GPIO_FUNCTIONS;
			break;
		case 11:
            if( pin_mode == GPIO_PIN ) {
			    /* Master Audio CLK_MCK on GPIO_11 (only if Bit 26 is set) [Bit 27] - clear only! */
			    bits |= ATH_GPIO_FUNCTION_I2S_MCKEN; 
			    /* Disable undocumented Function [Bit 20] (otherwise GPIO mode won't work) */
			    bits |= ATH_GPIO_FUNCTION_CLK_OBS6_ENABLE;
            }
#if defined(CONFIG_MACH_AR724x)
		case 12:
			/* Enables UART RTS/CTS on GPIO_11 and GPIO_12 [Bit 2] - default */
			bits |= ATH_GPIO_FUNCTION_UART_RTS_CTS_EN;
			/* I2S on GPIO_6-8 and 11-12 [Bit 26] - clear only! */
            if( pin_mode == GPIO_PIN )
			    bits |= ATH_GPIO_FUNCTION_I2S0_EN; 
			function_register = ATH_GPIO_FUNCTIONS;
            if(gpio_pin == 12) {
                /* Enables I2S_SD on GPIO_12 [FUNC_2 Bit 5] */
                bits2 |= ATH_GPIO_FUNCTION_2_EN_I2WS_ON_0;
                function_register2 = ATH_GPIO_FUNCTIONS;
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
			function_register = ATH_GPIO_FUNCTIONS;
			break;
		case 14:
		case 15:
#else if defined(CONFIG_MACH_AR934x)
            /*--- avm (mbahr): ---*/
		case 12: {   /*--- SLIC_FSC (IN) ---*/
            int func4in_val  = ath_reg_rd(ATH_GPIO_IN_ENABLE4) & ~ATH_GPIO_IN_ENABLE4_SLIC_PCM_FS_IN(0xFF) ;
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_12(0xFF);
            ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val);  /*--- no output  ---*/
            ath_reg_wr(ATH_GPIO_IN_ENABLE4, func4in_val | ATH_GPIO_IN_ENABLE4_SLIC_PCM_FS_IN(gpio_pin));
            break;
        }
		case 13:  {  /*--- SLIC_DCL (IN) ---*/
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_13(0xFF);
            ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val); /*--- no output  ---*/
            break;
        }
		case 14: {   /*--- SLIC_DO  (OUT)---*/
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_14(0xFF);
            if(pin_mode != GPIO_PIN) {
                func3out_val |= (0x4 << 16); /*--- program as SLIC_DATA_OUT ---*/
            }
            ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val);
            break;
        }
		case 15: {   /*--- SLIC_DI (IN)---*/
            int func4in_val  = ath_reg_rd(ATH_GPIO_IN_ENABLE4) & ~ATH_GPIO_IN_ENABLE4_SLIC_DATA_IN(0xFF);
            int func3out_val = ath_reg_rd(ATH_GPIO_OUT_FUNCTION3) & ~ATH_GPIO_OUT_FUNCTION3_ENABLE_GPIO_15(0xFF);
            ath_reg_wr(ATH_GPIO_OUT_FUNCTION3, func3out_val);  /*--- no output  ---*/
            ath_reg_wr(ATH_GPIO_IN_ENABLE4, func4in_val | ATH_GPIO_IN_ENABLE4_SLIC_DATA_IN(gpio_pin));
            break;
       }
#endif
		case 16:
			/* Enables I2C LED on GPIO_14 - 16 [FUNC_2 Bit 1] */
            if(!is_ar934x()) {
                bits2 |= ATH_GPIO_FUNCTION_2_I2S_ON_LED;
#ifdef CONFIG_MACH_AR724x
                function_register2 = ATH_GPIO_FUNCTION_2;
#endif
            }
			break;
		default:
			return -1;
	}
	if ( pin_mode == GPIO_PIN ) {
        if(function_register)
    		ath_reg_rmw_clear(function_register, bits);
        if(function_register2)
		    ath_reg_rmw_clear(function_register2, bits2);
	} else {
        if(function_register)
    		ath_reg_rmw_set(function_register, bits);
        if(function_register2)
		    ath_reg_rmw_set(function_register2, bits2);
	}

	return 0;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
int ath_avm_gpio_ctrl(unsigned int gpio_pin, enum _hw_gpio_function pin_mode, enum _hw_gpio_direction pin_dir)
{
    printk("[%s] gpio=%u as %s direction=%s\n", __FUNCTION__, gpio_pin, 
            pin_mode == GPIO_PIN       ? "gpio"  : "function",
            pin_dir  == GPIO_INPUT_PIN ? "input" : "output");

	ath_gpio_setup_pin_mode(gpio_pin, pin_mode);

    if(pin_mode == GPIO_PIN) {
        if (pin_dir == GPIO_INPUT_PIN)
			ath_gpio_config_input( gpio_pin );
        else
			ath_gpio_config_output( gpio_pin );
    }
/*--- ath_avm_gpio_dump_registers(); ---*/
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
    /*--- ath_avm_gpio_dump_registers(); ---*/
    ath_avm_gpio_first_handle = NULL;

    return 0;
}
arch_initcall(ath_avm_gpio_init);


EXPORT_SYMBOL(ath_avm_gpio_init);
EXPORT_SYMBOL(ath_avm_gpio_ctrl);
EXPORT_SYMBOL(ath_avm_gpio_out_bit);
EXPORT_SYMBOL(ath_avm_gpio_in_bit);
EXPORT_SYMBOL(ath_avm_gpio_in_value);
EXPORT_SYMBOL(ath_avm_gpio_set_bitmask);

