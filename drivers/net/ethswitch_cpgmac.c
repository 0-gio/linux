/*------------------------------------------------------------------------------------------*\
 *
 * Konfiguration für den externen Infinion Phy11G Switch (vom AR9 Ref-Board)
 *
 *
 * TODO: Read/Write MDIO mit schedule anstatt BusyWait (=> ar9_smi_reg_read/write)
 *
\*------------------------------------------------------------------------------------------*/
#include <linux/module.h>
#include <linux/kernel.h> /* printk() */
#include <linux/moduleparam.h>
#include <linux/types.h>  /* size_t */
#include <linux/netdevice.h>   /* struct device, and other headers */
#include <linux/ethtool.h>
#include <linux/mii.h>
#include <linux/if_ether.h>
#include <linux/etherdevice.h> /* eth_type_trans */
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/spinlock.h>
#include <asm/atomic.h>
#include <asm/io.h>
#include <asm/irq.h>

#include <ifx_gpio.h>
#include <ifx_types.h>
#include <ifx_regs.h>
#include <ifx_pmu.h>

#include "ifxmips_eth.h"
#if defined(CONFIG_AR9)
#include "ifxmips_3port_sw_reg.h"
#include "ethswitch.h"
#endif /*CONFIG_AR9*/


#define PRINT_AR9_DEBUG(fmt, args...) printk(KERN_ERR "[%s] " fmt, __FUNCTION__, args)

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct _mythread_t {
    struct task_struct *thread_pid;
    struct completion on_exit;
    wait_queue_head_t wait_queue;
    atomic_t Changes;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int cpgmac_switch_init(void);
void cpgmac_switch_config(int mode, int port);
static void cpgmac_config_gphy_gpio(void);
static void cpgmac_reset_ext_gphy(int port);
static irqreturn_t cpgmac_int_handler(int irq, void *dev_id);
#if defined(SELECT_25MHZ_CLOCK_FROM_GPIO) && SELECT_25MHZ_CLOCK_FROM_GPIO
static void cpgmac_select_25MhzClock(void);
#endif

static void trigger_mdio_soft_handler(struct _mythread_t *my_thread);
void mdio_thread_init(void);
static void mdio_thread_exit(void);


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
const struct _ext_switch ifx_ext_switch =  {
    .init               = cpgmac_switch_init,
    .config             = cpgmac_switch_config,
    .config_gpio        = cpgmac_config_gphy_gpio,
    .reset              = cpgmac_reset_ext_gphy,
    .int_handler        = cpgmac_int_handler,
#if defined(SELECT_25MHZ_CLOCK_FROM_GPIO) && SELECT_25MHZ_CLOCK_FROM_GPIO
    .select_int_clock   = cpgmac_select_25MhzClock,
#endif
};

struct _mythread_t mdio_thread;

static const int eth_gpio_module_id = IFX_GPIO_MODULE_INTERNAL_SWITCH;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void inline ifx_mdelay( int delay){
	int i;
	for ( i=delay; i > 0; i--)
		udelay(1000);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined(SELECT_25MHZ_CLOCK_FROM_GPIO) && SELECT_25MHZ_CLOCK_FROM_GPIO
/** Select the 25MHz clock for GPHY using the GPIO */
static void cpgmac_select_25MhzClock(void)
{
    /*--- TODO ---*/
}
#endif /*SELECT_25MHZ_CLOCK_FROM_GPIO */
/*------------------------------------------------------------------------------------------*\
 * Reset of the Extern GPHY
\*------------------------------------------------------------------------------------------*/
static void cpgmac_reset_ext_gphy(int port)
{
    int gpio;
    gpio = port ? GPIO_RESET_GPHY1 
                : GPIO_RESET_GPHY0;
    printk("gpio=%d\n", gpio);
    ifx_gpio_pin_reserve(gpio, eth_gpio_module_id);
    ifx_gpio_altsel0_clear(gpio, eth_gpio_module_id);
    ifx_gpio_altsel1_clear(gpio, eth_gpio_module_id);
    ifx_gpio_dir_out_set(gpio, eth_gpio_module_id);
    ifx_gpio_open_drain_set(gpio, eth_gpio_module_id);
    ifx_gpio_output_set(gpio, eth_gpio_module_id);
    ifx_mdelay(100);
    ifx_gpio_output_clear(gpio, eth_gpio_module_id);
    ifx_mdelay(100);
    ifx_gpio_output_set(gpio, eth_gpio_module_id);
    ifx_mdelay(100);
    /*--- Optimierung der ADC-Einstellung im PHY - Hinweis von Lantiq ---*/
    ar9_switch_write_mdio(0x11, 0x1d, 0x100);
    ar9_switch_write_mdio(0x13, 0x1d, 0x100);
    /*--- Optimierung der ADC-Einstellung im PHY - Hinweis von Lantiq ---*/
    /*--- ar9_smi_reg_write((port<<5|0x1d), 0x100); ---*/      /*--- TPGDATA = 0x100 ---*/
    /*--- XXX TODO: Welches stimmt? XXX ---*/
}

/**Reserve & setting of GPIO pins for MDIO/MDC */
static void reserve_gpiopins_for_mdio(void)
{
    ifx_gpio_pin_reserve(GPIO_MDIO, eth_gpio_module_id);
    ifx_gpio_dir_out_set(GPIO_MDIO, eth_gpio_module_id);
    ifx_gpio_altsel0_set(GPIO_MDIO, eth_gpio_module_id);
    ifx_gpio_altsel1_clear(GPIO_MDIO, eth_gpio_module_id);
    ifx_gpio_open_drain_set(GPIO_MDIO, eth_gpio_module_id);
    
    ifx_gpio_pin_reserve(GPIO_MDC, eth_gpio_module_id);
    ifx_gpio_dir_out_set(GPIO_MDC, eth_gpio_module_id);
    ifx_gpio_altsel0_set(GPIO_MDC, eth_gpio_module_id);
    ifx_gpio_altsel1_clear(GPIO_MDC, eth_gpio_module_id);
    ifx_gpio_open_drain_set(GPIO_MDC, eth_gpio_module_id);   
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined (CONFIG_MII1_AUTONEG) && CONFIG_MII1_AUTONEG  
static void cpgmac_config_gphy_gpio(void)
{
    ifx_gpio_pin_reserve(GPIO_EXT_INT, eth_gpio_module_id);
    ifx_gpio_altsel0_clear(GPIO_EXT_INT, eth_gpio_module_id);
    ifx_gpio_altsel1_set(GPIO_EXT_INT, eth_gpio_module_id);
    ifx_gpio_dir_in_set(GPIO_EXT_INT, eth_gpio_module_id);
}
#endif /** CONFIG_MII1_AUTONEG */


/*------------------------------------------------------------------------------------------*\
 * Extern cpgmac switch init
\*------------------------------------------------------------------------------------------*/
static unsigned int cpgmac_switch_init(void)
{
    u16 reg, chipID, subID, port;

    reserve_gpiopins_for_mdio();
    port = 0;
    chipID = ar9_smi_reg_read((port<<5)|2);
    subID  = ar9_smi_reg_read((port<<5)|3);
    printk(" External Switch: Chip-ID=0x%08x Sub-ID=0x%08x\n", chipID, subID);
    /*--- Bit 0-3 ist Revisionsnummer ---*/
    if ((chipID != PHY_11G_CHIP_ID) || ((subID & 0xFFF0) != (PHY_11G_SUB_ID & 0xFFF0))) {    
        printk("no external Switch\n");
        return 0;
    }

    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void cpgmac_switch_config(int mode, int port) 
{
    int i;
    unsigned int reg;

    /*------------------------------------------------------------------------------------------*\
     * configure
    \*------------------------------------------------------------------------------------------*/
    PRINT_AR9_DEBUG("port %d mode %d\n", port, mode);
    if(port) {
        if (mode  == MII_MAC_MODE) {   //MII mode

            for(i=0;i<8;i++) {
                *AMAZON_S_DMA_CS = i;
                *AMAZON_S_DMA_CCTRL &= ~1;  /*stop the dma channel*/
            } 

			*AMAZON_S_GPIO_P2_ALTSEL0   |=  (0xf000);
			*AMAZON_S_GPIO_P2_ALTSEL1   &= ~(0xf000);
			*AMAZON_S_GPIO_P2_DIR       = (*AMAZON_S_GPIO_P2_DIR & ~(0xf000)) | 0x2000;
			*AMAZON_S_GPIO_P2_OD        |=   0x2000;
		} else if((mode == REV_MII_MAC_MODE) || (mode == TURBO_REV_MAC_MII_MODE)) { //Rev Mii mode
			*AMAZON_S_GPIO_P2_ALTSEL0   |=  (0xf000);
			*AMAZON_S_GPIO_P2_ALTSEL1   &= ~(0xf000);
			*AMAZON_S_GPIO_P2_DIR       = (*AMAZON_S_GPIO_P2_DIR | (0xf000)) & ~0x2000;
			*AMAZON_S_GPIO_P2_OD        |=   0xd000;
		}
	} else { //Port 0
		if (mode  == MII_MAC_MODE) { //MII mode
			*AMAZON_S_GPIO_P2_ALTSEL0   |=  (0x0303);
			*AMAZON_S_GPIO_P2_ALTSEL1   &= ~(0x0303);
			*AMAZON_S_GPIO_P2_DIR       = (*AMAZON_S_GPIO_P2_DIR & ~(0x0303)) | 0x0100;
			*AMAZON_S_GPIO_P2_OD        |=   0x0100;
		}
		else if((mode == REV_MII_MAC_MODE) || (mode == TURBO_REV_MAC_MII_MODE)) { //Rev Mii mode
			*AMAZON_S_GPIO_P2_ALTSEL0   |=  (0x0303);
			*AMAZON_S_GPIO_P2_ALTSEL1   &= ~(0x0303);
			*AMAZON_S_GPIO_P2_DIR       = (*AMAZON_S_GPIO_P2_DIR | (0x0303)) & ~0x0100;
			*AMAZON_S_GPIO_P2_OD        |=   0x0203;
		}
	}

    /*------------------------------------------------------------------------------------------*\
     * enable
    \*------------------------------------------------------------------------------------------*/

    reg = IFX_REG_R32(IFX_AR9_ETH_GCTL0);
    reg |= GCTL0_SE;
    IFX_REG_W32(reg, IFX_AR9_ETH_GCTL0);

    reg = IFX_REG_R32(IFX_AR9_ETH_RGMII_CTL);

    PRINT_AR9_DEBUG("port 0x%x 0x%x\n", port, mode);
    if (port == 0) {

        reg &= 0xffcffc0e ; 
        PRINT_AR9_DEBUG("AMAZON_S_SW_RGMII_CTL 0x%x\n", reg);

        //#if AR9_REFBOARD_TANTOS
        /*--- Bypass of DLL of SWITCH port 0 TX Clock: 0.5 ns delay (Bypass Disabled for RX): ---*/
        /*--- REG32(AMAZON_S_RCU_PPE_CONF) &= 0xffff81ff; ---*/
        /*--- REG32(AMAZON_S_RCU_PPE_CONF) |= 4<<9 ; ---*/ 
        //#endif

        reg |= ((u32)(mode & 0x3))<<8;
        PRINT_AR9_DEBUG("AMAZON_S_SW_RGMII_CTL 0x%x mode %d\n", reg, mode);
        if((mode & 0x3) == 0) {
            PRINT_AR9_DEBUG("set mode %d\n", mode);
            reg &= 0xfffffff3;
            if(mode == RGMII_MODE_100MB)
                reg |= 0x6;
            else
                reg |= 0x8;		
            PRINT_AR9_DEBUG("AMAZON_S_SW_RGMII_CTL 0x%x\n", reg);
        }		
#if 0
        if(mode == TURBO_REV_MAC_MII_MODE)
            reg |= ((u32) (1<<20));
        if(mode == RED_MII_MAC_MODE_OC)
            reg |= ((u32) (1<<21));
#endif

    } else {
        reg &= 0xff303fff ; 
        reg |= ((u32)(mode & 0x3))<<18;
        if((mode & 0x3) == 0) {
            reg &= 0xffffcfff;
            if(mode == RGMII_MODE_100MB)
                reg |= 0x1000;
            else
                reg |= 0x2000;		
        }		
#if 0
        if(mode == TURBO_REV_MAC_MII_MODE)
            reg |= ((u32) (1<<22));
        if(mode == RED_MII_MAC_MODE_OC)
            reg |= ((u32) (1<<23));
#endif
    }

    if(mode == TURBO_REV_MAC_MII_MODE)
        reg |= ((u32) (1<<(20+(port*2))));
    if(mode == RED_MII_MAC_MODE_OC)
        reg |= ((u32) (1<<(21+(port*2))));

    IFX_REG_W32( reg, IFX_AR9_ETH_RGMII_CTL);
}



/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static int linkstatus[2];
static irqreturn_t cpgmac_int_handler(int irq, void *dev_id)
{
    unsigned short status; 
    int port, mode = RGMII_MODE;

    disable_irq(MII1_GPHY_INT);
    trigger_mdio_soft_handler(&mdio_thread); /*--- => Auswertung ausserhalb vom Interrupt-Kontextvom Interrupt-Kontext ---*/

    return IRQ_HANDLED;
}

/*------------------------------------------------------------------------------------------*\
 * XXX TODO
\*------------------------------------------------------------------------------------------*/
void update_link_status(void) 
{
    for (port=0;port<2;port++) {
        status = ar9_smi_reg_read(port<<5|0x18);    /*--- read Media-Independet-Status Register ---*/
        /*--- PRINT_AR9_DEBUG("port %d status 0x%x\n", port, status & 3); ---*/
        switch (status & 0x3) {
            case 0:                 /*--- 10MBit ---*/
                mode = RGMII_MODE_10MB;
                break;
            case 1:                 /*--- 100MBit ---*/
                mode = RGMII_MODE_100MB;
                break;
            case 2:                 /*--- 1000MBit ---*/
                mode = RGMII_MODE;
                break;
        }
        if (linkstatus[port] != status) {
            PRINT_AR9_DEBUG("set new status 0x%x\n", status);
            cpgmac_switch_config(port, mode);
            /*--- enable_switch_port(port,mode); ---*/
            linkstatus[port] = status;
        }
    }
}

/*------------------------------------------------------------------------------------------*\
 * Thread für MDIO-Konfiguration ausserhalb des Interrupt-Kontextes
\*------------------------------------------------------------------------------------------*/
static int handle_int_request( void *data ) 
{
    struct _mythread_t *my_thread = (struct _mythread_t *)data;

    daemonize("handle_int_request");
    allow_signal(SIGTERM );
    PRINT_AR9_DEBUG("[handle_int_request] mdio thread started\n");

    for(;;) {
        if(wait_event_interruptible( my_thread->wait_queue, atomic_read(&my_thread->Changes)))
            break;

        update_link_status();
        atomic_dec(&my_thread->Changes);
        enable_irq(MII1_GPHY_INT);
    }
    PRINT_AR9_DEBUG("[handle_int_request] mdio thread left loop\n");

    update_link_status();

    my_thread->thread_pid = NULL;
    complete(&my_thread->on_exit); /*--- complete_and_exit(&my_thread->on_exit, 0 ); ---*/
    PRINT_AR9_DEBUG("[handle_int_request] mdio thread terminated\n");
    return 0;
}

static void trigger_mdio_soft_handler(struct _mythread_t *my_thread) 
{
    atomic_inc(&my_thread->Changes);
    /*--- PRINT_AR9_DEBUG("[trigger_mdio_soft_handler] wake up mdio thread\n"); ---*/
    wake_up_interruptible(&my_thread->wait_queue);
}

void mdio_thread_init(void) 
{
    struct _mythread_t *my_thread = (struct _mythread_t *)&mdio_thread;

    init_waitqueue_head(&my_thread->wait_queue);
    init_completion(&my_thread->on_exit );
    my_thread->thread_pid = kthread_create(handle_int_request, 
                                         (void *)my_thread, "eth_mdio_thread");
}

static void mdio_thread_exit(void) 
{
    struct _mythread_t *my_thread = (struct _mythread_t *)&mdio_thread;

    if(my_thread->thread_pid) {
        send_sig(SIGTERM, my_thread->thread_pid, 1);
        wait_for_completion( &my_thread->on_exit );
    }

}

