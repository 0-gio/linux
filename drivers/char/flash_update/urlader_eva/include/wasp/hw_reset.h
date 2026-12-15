/*--------------------------------------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_reset_h_
#define _hw_reset_h_

/*--------------------------------------------------------------------------------------------------------------*\
 * Reset Control bits
\*--------------------------------------------------------------------------------------------------------------*/
#define USB_OHCI_DLL_BIT            3
#define USB_RESET_BIT               5
#define PCIE_RESET_BIT              6
#define PCIE_PHY_RESET_BIT          7
#define ETH_MACPHY_RESET_BIT        8
#define GE0_MAC_RESET_BIT           9
#define PCIE_PHY_SERIAL_RESET_BIT   10
/*--- #define GE1_PHY_RESET_BIT           12 ---*//*--- nicht 7242 ---*/
#define GE1_MAC_RESET_BIT           13
#define DDR_RESET_BIT               16
#define CPU_COLD_RESET_BIT          20
#define CPU_NMI_RESET_BIT           21
#define MDIO_GE0_RESET_BIT          22
#define MDIO_GE1_RESET_BIT          23
#define FULLCHIP_RESET_BIT          24
#define RES_RESET_BIT               28

#define RESET_I2S_RESET_MASK_BIT                    (1<<0)
#define RESET_MBOX_RESET_MASK_BIT                   (1<<1)
#define RESET_LUT_RESET_MASK_BIT                    (1<<2)
#define RESET_USB_PHY_SUSPEND_OVERRIDE_MASK_BIT     (1<<3)
#define RESET_USB_PHY_RESET_MASK_BIT                (1<<4)
#define RESET_USB_HOST_RESET_MASK_BIT               (1<<5)
#define RESET_PCIE_RESET_MASK_BIT                   (1<<6)
#define RESET_PCIE_PHY_RESET_MASK_BIT               (1<<7)
#define RESET_ETH_SWITCH_RESET_MASK_BIT             (1<<8)
#define RESET_GE0_MAC_RESET_MASK_BIT                (1<<9)

#define RESET_USB_PHY_ARESET_MASK_BIT               (1<<11)
#define RESET_ETH_SWITCH_ARESET_MASK_BIT            (1<<12)
#define RESET_GE1_MAC_RESET_MASK_BIT                (1<<13)
#define RESET_NANDF_RESET_MASK_BIT                  (1<<14)
#define RESET_USB_PHY_PLL_PWD_EXT_MASK_BIT          (1<<15)
#define RESET_DDR_RESET_MASK_BIT                    (1<<16)
#define RESET_UART1_RESET_MASK_BIT                  (1<<17)
#define RESET_PCIEEP_RESET_MASK_BIT                 (1<<18)
#define RESET_HOST_RESET_INT_MASK_BIT               (1<<19)
#define RESET_CPU_COLD_RESET_MASK_BIT               (1<<20)
#define RESET_CPU_NMI_MASK_BIT                      (1<<21)
#define RESET_GE0_MDIO_RESET_MASK_BIT               (1<<22)  
#define RESET_GE1_MDIO_RESET_MASK_BIT               (1<<23)
#define RESET_FULL_CHIP_RESET_MASK_BIT              (1<<24)
#define RESET_CHKSUM_ACC_RESET_MASK_BIT             (1<<25)
#define RESET_PCIEEP_RST_INT_MASK_BIT               (1<<26)
#define RESET_RTC_RESET_MASK_BIT                    (1<<27)
#define RESET_EXTERNAL_RESET_MASK_BIT               (1<<28)
#define RESET_HDMA_RESET_MASK_BIT                   (1<<29)
#define RESET_SLIC_RESET_MASK_BIT                   (1<<30)
#define RESET_HOST_RESET_MASK_BIT                   (1<<31)

#if 0
union _hw_non_reset {
    volatile unsigned int Reg;
    struct __hw_non_reset {
        unsigned int uart0_unreset	    : 1;
        unsigned int uart1_unreset	    : 1;
        unsigned int spi_unreset  	    : 1;
        unsigned int timer0_unreset  	: 1;
        unsigned int timer1_unreset     : 1;
        unsigned int reserved5_unreset  : 1;
        unsigned int gpio_unreset 	    : 1;
        unsigned int adslss_unreset     : 1;
        unsigned int usb_unreset  	    : 1;
        unsigned int nwss_unreset  	    : 1;
        unsigned int tdm_unreset        : 1;
        unsigned int reserved11_unreset : 1;
        unsigned int reserved12_unreset : 1;
        unsigned int reserved13_unreset : 1;
        unsigned int reserved14_unreset : 1;
        unsigned int vlynq0_unreset     : 1;
        unsigned int pci_unreset        : 1;
        unsigned int reserved17_unreset : 1;
        unsigned int uart_dma_unreset   : 1;
        unsigned int reserved19_unreset : 1;
        unsigned int c55x_unreset       : 1;
        unsigned int reserved21_unreset : 1;
        unsigned int mdio_unreset	    : 1;
        unsigned int adslss_dsp_unreset : 1;
        unsigned int reserved24_unreset : 1;
        unsigned int reserved25_unreset : 1;
        unsigned int usb_phy_unreset    : 1;
        unsigned int reserved27_unreset : 1;
        unsigned int reserved28_unreset : 1;
        unsigned int mcsp_unreset       : 1;
        unsigned int pci_reset_out      : 1;
        unsigned int pci_output_en      : 1;
    } Bits;
};

struct _hw_reset {
    union _hw_non_reset non_reset;
    union _hw_reset_ctrl {
        struct __hw_reset_ctrl {
            unsigned int swr0 : 1;
            unsigned int swr1 : 1;
            unsigned int reserved : 30;
        } Bits;
        volatile unsigned int Register;
    } reset_ctrl;
    union _hw_reset_status {
        struct __hw_reset_status {
            unsigned int cause : 2;
            unsigned int reserved : 30;
        } Bits;
        volatile unsigned int Register;
    } reset_status;
};
#endif

struct reset_register {
    volatile unsigned int   TIMER0;
    volatile unsigned int   TIMER0_RELOAD;
    volatile unsigned int   WATCHDOG_CONTROL;
    volatile unsigned int   WATCHDOG_TIMER;
    volatile unsigned int   INT_STATUS;
    volatile unsigned int   INT_MASK;
    volatile unsigned int   GLOBAL_INT_MASK;
    volatile unsigned int   RESET;
    volatile unsigned int   reserved[(0x90-0x1C)/sizeof(unsigned int)];
    volatile unsigned int   REV_ID;
    volatile unsigned int   TIMER1;
    volatile unsigned int   TIMER1_RELOAD;
    volatile unsigned int   TIMER2;
    volatile unsigned int   TIMER2_RELOAD;
    volatile unsigned int   TIMER3;
    volatile unsigned int   TIMER3_RELOAD;
};


#endif /*--- #ifndef _hw_reset_h_ ---*/
