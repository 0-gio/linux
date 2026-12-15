/*------------------------------------------------------------------------------------------*\
 * Header für Konfiguration von externen Switches für AR9/VR9
\*------------------------------------------------------------------------------------------*/
#ifndef _ETHSWITCH_H_
#define _ETHSWITCH_H_

/**  default board related configuration  */
/* MII0 mode */
#if defined(CONFIG_MII0_RGMII_MODE)
#define MII0_MODE_SETUP                         RGMII_MODE
#else
#define MII0_MODE_SETUP                         RGMII_MODE_100MB
#endif

#if CONFIG_AR9_AVM_FRITZ_BOX
  #define MII1_GPHY_INT_EXT_INT_NO              3
#else
  #define MII1_GPHY_INT_EXT_INT_NO              5
#endif

#if defined(CONFIG_MII1_RGMII_MODE_100MB)
  #define MII1_MODE_SETUP                       RGMII_MODE_100MB
#elif defined(CONFIG_MII1_RGMII_MODE)
  #define MII1_MODE_SETUP                       RGMII_MODE
#elif defined(CONFIG_MII1_AUTONEG)
  #define MII1_MODE_SETUP                       RGMII_MODE_100MB  //  default setting before auto-negotiate
  #if MII1_GPHY_INT_EXT_INT_NO == 0
    #define MII1_GPHY_INT                       INT_NUM_IM4_IRL30
    #define GPIO_EXT_INT                        0
  #elif MII1_GPHY_INT_EXT_INT_NO == 1
    #define MII1_GPHY_INT                       INT_NUM_IM3_IRL31
    #define GPIO_EXT_INT                        1
  #elif MII1_GPHY_INT_EXT_INT_NO == 2
    #define MII1_GPHY_INT                       INT_NUM_IM1_IRL26
    #define GPIO_EXT_INT                        2
  #elif MII1_GPHY_INT_EXT_INT_NO == 3
    #define MII1_GPHY_INT                       INT_NUM_IM1_IRL0
    #define GPIO_EXT_INT                        39
  #elif MII1_GPHY_INT_EXT_INT_NO == 4
    #define MII1_GPHY_INT                       INT_NUM_IM1_IRL1
    #define GPIO_EXT_INT                        10
  #elif MII1_GPHY_INT_EXT_INT_NO == 5
    #define MII1_GPHY_INT                       INT_NUM_IM1_IRL2
    #define GPIO_EXT_INT                        9
  #endif
#else
  #error you must specify MII1 link state in current stage
#endif

#ifdef CONFIG_SW_ROUTING_MODE
    #define CONFIG_PMAC_DMA_ENABLE          1   /*g_pmac_dma */
    #define CONFIG_DMA_PMAC_ENABLE          1   /*g_dma_pmac*/
    #define INGRESS_DIRECT_FORWARD_ENABLE   1
#else
    #define CONFIG_PMAC_DMA_ENABLE          0   /*g_pmac_dma */
    #define CONFIG_DMA_PMAC_ENABLE          0   /*g_dma_pmac*/
    #define INGRESS_DIRECT_FORWARD_ENABLE   0
#endif

#if defined(CONFIG_PMAC_DMA_ENABLE) && CONFIG_PMAC_DMA_ENABLE
    #define NUM_ETH_INF                     2
#else
    #define NUM_ETH_INF                     1
#endif
#define CONFIG_IFX_MAC1                     1
#define ENABLE_SWITCH_FLOW_CONTROL          1
/* select 25MHz clock based on design board*/
#define SELECT_25MHZ_CLOCK_FROM_GPIO        0
/** GPIO 42 (P2.10) */
#define GPIO_MDIO                           42
/** GPIO 43 (P2.11) */
#define GPIO_MDC                            43
 /*GPIO 3 (P0.3) */
#define GPIO_CLK_OUT2                       3

/*--- AVM HW ---*/
#define GPIO_RESET_GPHY0                    34
#define GPIO_RESET_GPHY1                    36
/** HW related configuration */
#define PHY0_ADDR                           0x0
#define PHY1_ADDR                           0x1
#define TANTOS_CHIP_ID                      0x2599
#define PHY_11G_CHIP_ID                     0x0302
#define PHY_11G_SUB_ID                      0x60D1


struct _ext_switch {
    int test;
    unsigned int (*init)(void);
    void (*config)(int mode, int port);
    void (*config_gpio)(void);
    void (*reset)(int port);
    void (*select_int_clock)(void);
    irqreturn_t (*int_handler)(int irq, void *dev_id);
};

struct mii1_gphy_status {
    int link;  /*link status, up/down */
    int speed;  /* preset link speed, 10/100/1000*/
    int duplex;  /*duplex status, FD/HD*/
};

extern const struct _ext_switch ifx_ext_switch;

unsigned short ar9_smi_reg_read(unsigned short reg_addr);
void ar9_switch_write_mdio(unsigned int uPhyAddr, unsigned int uRegAddr,unsigned int data );
void ar9_smi_reg_write(unsigned short reg_addr, unsigned short data);
void ar9_switch_write_mdio(unsigned int uPhyAddr, unsigned int uRegAddr,unsigned int data );
unsigned short ar9_switch_read_mdio(unsigned int uPhyAddr, unsigned int uRegAddr );


#endif /*--- #ifndef _ETHSWITCH_H_ ---*/
