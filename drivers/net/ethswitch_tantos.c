/*------------------------------------------------------------------------------------------*\
 *
 * Konfiguration für den externen Tantos Switch (vom AR9 Ref-Board)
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



/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int tantos_switch_init(void);
void tantos_switch_config(int mode, int port);
void tantos_config_gphy_gpio(void);
void tantos_reset_ext_gphy(int port);
irqreturn_t tantos_mii1_gphy_int_handler (int irq, void *dev_id);
#if defined(SELECT_25MHZ_CLOCK_FROM_GPIO) && SELECT_25MHZ_CLOCK_FROM_GPIO
void tantos_select_25MhzClock(void);
#endif



/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
const struct _ext_switch ifx_ext_switch = {
    .init               = tantos_switch_init,
    .config             = tantos_switch_config,
    .config_gpio        = tantos_config_gphy_gpio,
    .reset              = tantos_reset_ext_gphy,
    .int_handler        = tantos_mii1_gphy_int_handler,
#if defined(SELECT_25MHZ_CLOCK_FROM_GPIO) && SELECT_25MHZ_CLOCK_FROM_GPIO
    .select_int_clock   = tantos_select_25MhzClock,
#endif
};


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static const int eth_gpio_module_id = IFX_GPIO_MODULE_INTERNAL_SWITCH;
extern int eth1_up;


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
void tantos_select_25MhzClock(void)
{
    unsigned int reg;
    reg = IFX_REG_R32(IFX_CGU_IF_CLK);
     /*Select Clock_Out2 @25MHz */
    reg &= ~(3<<10);
    IFX_REG_W32( reg, IFX_CGU_IF_CLK);
    
    ifx_gpio_pin_reserve(GPIO_CLK_OUT2, eth_gpio_module_id);
    ifx_gpio_dir_out_set(GPIO_CLK_OUT2, eth_gpio_module_id);
    ifx_gpio_altsel0_set(GPIO_CLK_OUT2, eth_gpio_module_id);
    ifx_gpio_altsel1_clear(GPIO_CLK_OUT2, eth_gpio_module_id);
    ifx_gpio_open_drain_set(GPIO_CLK_OUT2, eth_gpio_module_id);
    
}
#endif /*SELECT_25MHZ_CLOCK_FROM_GPIO */
/*------------------------------------------------------------------------------------------*\
 * Reset of the Extern GPHY
\*------------------------------------------------------------------------------------------*/
void tantos_reset_ext_gphy(int port)
{
    int gpio;
    gpio = port ? GPIO_RESET_GPHY1 
                : GPIO_RESET_GPHY0;
    printk("[%s] %d\n", __FUNCTION__, gpio);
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
}

/**Reserve & setting of GPIO pins for MDIO/MDC */
void reserve_gpiopins_for_mdio(void)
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
void tantos_config_gphy_gpio(void)
{
    ifx_gpio_pin_reserve(GPIO_EXT_INT, eth_gpio_module_id);
#if ( (GPIO_EXT_INT == 0) || (GPIO_EXT_INT == 1) )
    ifx_gpio_altsel0_set(GPIO_EXT_INT, eth_gpio_module_id);
    ifx_gpio_altsel1_clear(GPIO_EXT_INT, eth_gpio_module_id);
#elif ((GPIO_EXT_INT == 2) || (GPIO_EXT_INT == 39) )
    ifx_gpio_altsel0_clear(GPIO_EXT_INT, eth_gpio_module_id);
    ifx_gpio_altsel1_set(GPIO_EXT_INT, eth_gpio_module_id);
#elif ((GPIO_EXT_INT == 10) || (GPIO_EXT_INT == 9) )
    ifx_gpio_altsel0_set(GPIO_EXT_INT, eth_gpio_module_id);
    ifx_gpio_altsel1_set(GPIO_EXT_INT, eth_gpio_module_id);
#else
    #error ERROR EXT INT NO
#endif
    ifx_gpio_dir_in_set(GPIO_EXT_INT, eth_gpio_module_id);
}
#endif /** CONFIG_MII1_AUTONEG */


/*------------------------------------------------------------------------------------------*\
 * Extern tantos switch init
\*------------------------------------------------------------------------------------------*/
unsigned int tantos_switch_init(void)
{
    u16 reg;
    reserve_gpiopins_for_mdio();
    reg = (unsigned short)(ar9_smi_reg_read(0x101));
    printk(" External Switch ID :0x%08x\n",reg);
    if (reg == TANTOS_CHIP_ID) {
        ar9_smi_reg_write(0xa1,0x0004); /*PORT 5 */
        udelay(500);
        reg = (unsigned short)(ar9_smi_reg_read(0xa1));
        if(reg != 0x4) 
            printk("%s[%d]   Error!!!!\n", __FUNCTION__,__LINE__);
        ar9_smi_reg_write(0xc1,0x0004); /*PORT 6*/
        udelay(500);
        reg = (unsigned short)(ar9_smi_reg_read(0xc1));
        if(reg != 0x4) 
            printk("%s[%d]   Error!!!!\n", __FUNCTION__,__LINE__);
            
#if   defined( ENABLE_SWITCH_FLOW_CONTROL ) && ENABLE_SWITCH_FLOW_CONTROL
        ar9_smi_reg_write(0xf5,0x0bbb); /*Enable flow control */
        udelay(500);
        reg = (unsigned short)(ar9_smi_reg_read(0xf5));
        if(reg != 0x0bbb) 
            printk("%s[%d]   Error!!!!\n", __FUNCTION__,__LINE__);
#else
        ar9_smi_reg_write(0xf5,0x0aaa); /*Disable flow control */
        udelay(500);
        reg = (unsigned short)(ar9_smi_reg_read(0xf5));
        if(reg != 0x0aaa) 
            printk("%s[%d]   Error!!!!\n", __FUNCTION__,__LINE__);
#endif
/*Set Bypass mode */
        /*P0 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0x03));
        ar9_smi_reg_write(0x03, (reg| 0x80));
        /*P1 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0x23));
        ar9_smi_reg_write(0x23, (reg| 0x80));
        /*P2 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0x43));
        ar9_smi_reg_write(0x43, (reg| 0x80));
        /*P3 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0x63));
        ar9_smi_reg_write(0x63, (reg| 0x80));
        /*P4 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0x83));
        ar9_smi_reg_write(0x83, (reg| 0x80));
        /*P5 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0xa3));
        ar9_smi_reg_write(0xa3, (reg| 0x80));
        /*P6 portbase vlan map reg */
        reg = (unsigned short)(ar9_smi_reg_read(0xc3));
        ar9_smi_reg_write(0xc3, (reg| 0x80));
        
    } else {
        printk("no external Switch\n");
        return 0;
    }
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void tantos_switch_config(int mode, int port) 
{
    unsigned int reg;

#   if 0 /* There should be no delays for AVM hardware! */
    reg = IFX_REG_R32(IFX_RCU_PPE_CONF);
    if ( port == 0) {
        reg &= 0xFFFF81FF;
        /*DLL bypass for SWITCH Rx port 1.75ns delay */
         reg |= (0x5 << 9);
    }
    else if ( port == 1) {
        reg &= 0xFFE07FFF;
         /* Tx-->1.75ns, Rx-->1.75ns */
        reg |= (0x20 << 15);
    }
    IFX_REG_W32( reg, IFX_RCU_PPE_CONF);  
#   endif /*--- #if 0 ---*/
    IFX_REG_W32(0, IFX_RCU_PPE_CONF);  
    
    reg = IFX_REG_R32(IFX_AR9_ETH_RGMII_CTL);
    if ( port == 0) {
        reg &= ~(RGMII_CTL_P0TDLY_MASK | RGMII_CTL_P0RDLY_MASK |RGMII_CTL_P0IS_MASK \
                | RGMII_CTL_P0FRQ |RGMII_CTL_P0CKIO );
        /*Set RGMI0 Rx clock delay DLL 1.75nSec*/
        reg |= RGMII_CTL_P0RDLY_1_75;
        if ( mode == RGMII_MODE) {
        reg |= (RGMII_CTL_P0IS_RGMII | RGMII_CTL_P0SPD_1000);
        } else if (RGMII_MODE_100MB ) {
            reg |= (RGMII_CTL_P0IS_RGMII | RGMII_CTL_P0SPD_100);
        }
    }
    else if (port == 1) {
        reg &= ~(RGMII_CTL_P1TDLY_MASK | RGMII_CTL_P1RDLY_MASK |RGMII_CTL_P1IS_MASK \
                   | RGMII_CTL_P1FRQ |RGMII_CTL_P1CKIO  );
        if ( mode == RGMII_MODE) {
        reg |= (RGMII_CTL_P1IS_RGMII | RGMII_CTL_P1SPD_1000);
        } else if (RGMII_MODE_100MB ) {
            reg |= (RGMII_CTL_P1IS_RGMII | RGMII_CTL_P1SPD_100);
        }
    }
   
#if   defined( ENABLE_SWITCH_FLOW_CONTROL ) && ENABLE_SWITCH_FLOW_CONTROL
    reg |= RGMII_CTL_FCE_SET(port,1);
#else
    reg |= RGMII_CTL_FCE_SET(port,0);
#endif
    IFX_REG_W32( reg, IFX_AR9_ETH_RGMII_CTL);
    
    if (port)
        reg = IFX_REG_R32(IFX_AR9_ETH_P1_CTL );
    else
        reg = IFX_REG_R32(IFX_AR9_ETH_P0_CTL );
#if defined(INGRESS_DIRECT_FORWARD_ENABLE) && INGRESS_DIRECT_FORWARD_ENABLE
    reg |= PX_CTL_DFWD;
#else
    reg &= ~PX_CTL_DFWD;
#endif
    reg |= PX_CTL_BYPASS;
    /* Link is up during the interface up */
    /*reg |= PX_CTL_FLP; */
    reg |= (PX_CTL_IPVLAN | PX_CTL_SPE | PX_CTL_VPE);
    if (port)
        IFX_REG_W32( reg, IFX_AR9_ETH_P1_CTL);
    else
       IFX_REG_W32( reg, IFX_AR9_ETH_P0_CTL);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if defined (CONFIG_MII1_AUTONEG) && CONFIG_MII1_AUTONEG
/*Used for Interrupt Handler */
irqreturn_t tantos_mii1_gphy_int_handler (int irq, void *dev_id)
{
    unsigned short  status, linkReg, speedReg;
    unsigned int reg_rgmii, reg_port1;
    struct mii1_gphy_status *phy_status  = (struct mii1_gphy_status *)dev_id;
    /*read data from phy register to clear phy interrupts */
    /*printk("%s: Got interrupt\n",__func__);*/
    
    status=ar9_switch_read_mdio(0x11,0x1a); 
    /*interrupt status bit */
    if(status & 0x8000) { 
        /*cause the interrupt due to link status, speed & FDX */
        if( (status & 0x7000)) {
            linkReg=ar9_switch_read_mdio(0x11,0x01);
            /*Link on PHY is down */
            reg_port1 = IFX_REG_R32(IFX_AR9_ETH_P1_CTL);
            if((linkReg&0x04)==0) {

                reg_port1 &= ~(PX_CTL_FLD|PX_CTL_FLP);
                /*Port1 force link down */
                reg_port1 |= PX_CTL_FLD;
                phy_status->link = 0x0; /*LINK DOWN */
            } else {
                speedReg=ar9_switch_read_mdio(0x11,0x1c);
                reg_rgmii = IFX_REG_R32(IFX_AR9_ETH_RGMII_CTL);
                if(speedReg & 0x20) {
                    reg_rgmii |= RGMII_CTL_DUP_SET(1,1);
                    phy_status->duplex = DUPLEX_FULL;
                }else {
                    reg_rgmii |= RGMII_CTL_DUP_SET(1,1);
                    phy_status->duplex = DUPLEX_HALF;
                }
                switch ((speedReg & 0x18) >> 3 ) {
                    case 0 :  /*speed 10BASE-T */
                        reg_rgmii &= ~RGMII_CTL_P1SPD_MASK;
                        reg_rgmii |= RGMII_CTL_P1SPD_10;
                        reg_port1 &= ~(PX_CTL_FLD|PX_CTL_FLP);
                        /*Port1 force link up*/
#if defined(CONFIG_PMAC_DMA_ENABLE) && CONFIG_PMAC_DMA_ENABLE
                        if(eth1_up)
                            reg_port1 |= PX_CTL_FLP;
#else
                        reg_port1 |= PX_CTL_FLP;
#endif 
                        phy_status->speed = SPEED_10;
                        phy_status->link = 0x1; /*LINK UP */
                        break;
                    case 1:	  /*speed 100BASE-TX*/
                        reg_rgmii &= ~RGMII_CTL_P1SPD_MASK;
                        reg_rgmii |= RGMII_CTL_P1SPD_100;
                        reg_port1 &= ~(PX_CTL_FLD|PX_CTL_FLP);
                        /*Port1 force link up*/
#if defined(CONFIG_PMAC_DMA_ENABLE) && CONFIG_PMAC_DMA_ENABLE
                        if(eth1_up)
                            reg_port1 |= PX_CTL_FLP;
#else
                        reg_port1 |= PX_CTL_FLP;
#endif 
                        phy_status->speed = SPEED_100;
                        phy_status->link = 0x1; /*LINK UP */
                        break;
                    case 2:	  /*speed 1000BASE-T*/
                        reg_rgmii &= ~RGMII_CTL_P1SPD_MASK;
                        reg_rgmii |= RGMII_CTL_P1SPD_1000;
                        reg_port1 &= ~(PX_CTL_FLD|PX_CTL_FLP);
                        /*Port1 force link up*/
#if defined(CONFIG_PMAC_DMA_ENABLE) && CONFIG_PMAC_DMA_ENABLE
                        if(eth1_up)
                            reg_port1 |= PX_CTL_FLP;
#else
                        reg_port1 |= PX_CTL_FLP;
#endif 
                        phy_status->speed = SPEED_1000;
                        phy_status->link = 0x1; /*LINK UP */
                        break;
                }
                IFX_REG_W32( reg_rgmii, IFX_AR9_ETH_RGMII_CTL);
            }
            IFX_REG_W32( reg_port1, IFX_AR9_ETH_P1_CTL);
        }
    }
    return IRQ_HANDLED;
}
#endif /*CONFIG_MII1_AUTONEG*/
