/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_gpio_h_
#define _hw_gpio_h_

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
/* GPIO registers */
#define GPIO_R_IN           (*(volatile unsigned int *)(GPIO_BASE+0x0))
#define GPIO_R_OUT   		(*(volatile unsigned int *)(GPIO_BASE+0x4))
#define GPIO_R_DIR   		(*(volatile unsigned int *)(GPIO_BASE+0x8))     /* 0=o/p, 1=i/p */
#define GPIO_R_EN    		(*(volatile unsigned int *)(GPIO_BASE+0xc))     /* 0=GPIO Mux 1=GPIO */
#define GPIO_VERSION        (*(volatile unsigned int *)(GPIO_BASE+0x14))

#define GPIO_BIT_AUTO_MDIX          (1 << 28)
#define GPIO_BIT_MMI_DCLK           (1 << 27)
#define GPIO_BIT_MMI_DIO		    (1 << 26)
#define GPIO_BIT_MBSP0_TFS      	(1 << 25)
#define GPIO_BIT_MBSP0_RFS      	(1 << 24)
#define GPIO_BIT_MBSP0_TD       	(1 << 23)
#define GPIO_BIT_MBSP0_RD       	(1 << 22)
#define GPIO_BIT_MBSP0_RCLK     	(1 << 21)
#define GPIO_BIT_MBSP0_TCLK     	(1 << 20)
#define GPIO_BIT_EINT1          	(1 << 19)
#define GPIO_BIT_EINT0          	(1 << 18)
#define GPIO_BIT_EPHY_FDUPLEX   	(1 << 17)
#define GPIO_BIT_EPHY_ACTIVITY  	(1 << 16)
#define GPIO_BIT_EPHY_LINKON    	(1 << 15)
#define GPIO_BIT_EPHY_SPEED100  	(1 << 14)
#define GPIO_BIT_EXT_AFE_CDOUT  	(1 << 13)
#define GPIO_BIT_EXT_AFE_CDIN   	(1 << 12)
#define GPIO_BIT_EXT_AFE_RXD0   	(1 << 11)
#define GPIO_BIT_EXT_AFE_RXD1   	(1 << 10)
#define GPIO_BIT_EXT_AFE_RX_FS  	(1 <<  9)
#define GPIO_BIT_EXT_AFE_TXD    	(1 <<  8)
#define GPIO_BIT_EXT_AFE_TX_FS  	(1 <<  7)
#define GPIO_BIT_EXT_AFE_SCLK   	(1 <<  6)
#define GPIO_BIT_FSER_D         	(1 <<  5)
#define GPIO_BIT_FSER_CLK       	(1 <<  4)
#define GPIO_BIT_UART0_RTS      	(1 <<  3)
#define GPIO_BIT_UART0_CTS      	(1 <<  2)
#define GPIO_BIT_UART0_TD       	(1 <<  1)
#define GPIO_BIT_UART0_RD       	(1 <<  0)

union _gpio {
    volatile unsigned int Reg;
    struct __gpio {
        unsigned int uart0_rd       : 1;
        unsigned int uart0_td       : 1;
        unsigned int uart0_cts      : 1;
        unsigned int uart0_rts      : 1;
        unsigned int fser_clk       : 1;
        unsigned int fser_d         : 1;
        unsigned int ext_afe_sclk   : 1;
        unsigned int ext_afe_tx_fs  : 1;
        unsigned int ext_afe_txd    : 1;
        unsigned int ext_afe_rx_fs  : 1;
        unsigned int ext_afe_rxd1   : 1;
        unsigned int ext_afe_rxd0   : 1;
        unsigned int ext_afe_cdin   : 1;
        unsigned int ext_afe_cdout  : 1;
        unsigned int ephy_speed100  : 1;
        unsigned int ephy_linkon    : 1;
        unsigned int ephy_activity  : 1;
        unsigned int ephy_fduplex   : 1;
        unsigned int eint0          : 1;
        unsigned int eint1          : 1;
        unsigned int mbsp0_tclk     : 1;
        unsigned int mbsp0_rclk     : 1;
        unsigned int mbsp0_rd       : 1;
        unsigned int mbsp0_td       : 1;
        unsigned int mbsp0_rfs      : 1;
        unsigned int mbsp0_tfs      : 1;
        unsigned int mii_dio        : 1;
        unsigned int mii_dclk       : 1;
        unsigned int auto_mdix      : 1;
    } Bits;
};

union _chip_version {
    volatile unsigned int Reg;
    struct __chip_version {
        unsigned int Id             : 16;
        unsigned int revision       : 8;
        unsigned int reserved       : 8;
    } Bits;
};

struct gpio_regs {
    union   _gpio           gpio_in;
    union   _gpio           gpio_out;
    union   _gpio           gpio_dir;
    union   _gpio           gpio_en;
    unsigned int            reserved;
    union   _chip_version   version;
    unsigned int            didr1;
    unsigned int            didr2;
};


#endif /*--- #ifndef _hw_gpio_h_ ---*/
