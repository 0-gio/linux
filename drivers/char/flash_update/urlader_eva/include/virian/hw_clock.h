/*------------------------------------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------------------------------------*/
#ifndef _hw_clock_h_
#define _hw_clock_h_

union cpu_pll_cfg {   
    struct __cpu_pll_ctrl {
        volatile unsigned int reserved3 : 6;
        volatile unsigned int reset :     1;
        volatile unsigned int reserved2 : 2;
        volatile unsigned int ddr_div :   1;
        volatile unsigned int reserved1 : 2;
        volatile unsigned int ahb_div :   1;
        volatile unsigned int nopwd :     1;
        volatile unsigned int updating :  1;
        volatile unsigned int bypass :    1;
        volatile unsigned int reserved :  2;
        volatile unsigned int refdiv:     4;
        volatile unsigned int div:       10;
    } Bits;
    volatile unsigned int Register;
}; 

union eth_usb_pll_cfg {   
    struct __eth_usb_pll_ctrl {
        volatile unsigned int reserved3 : 6;
        volatile unsigned int reset :     1;
        volatile unsigned int reserved1 : 5;
        volatile unsigned int pllreset :  1;
        volatile unsigned int nopwd :     1;
        volatile unsigned int updating :  1;
        volatile unsigned int bypass :    1;
        volatile unsigned int reserved :  2;
        volatile unsigned int refdiv:     4;
        volatile unsigned int div:       10;
     } Bits;
    volatile unsigned int Register;
}; 


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
struct hw_clock {

    union cpu_pll_cfg       CPU_CFG;
    union eth_usb_pll_cfg   USB_CFG;
    volatile unsigned int   CPU_CONTROL;
    volatile unsigned int   PCIE;
    volatile unsigned int   PCIE_MAX_LIMIT;
    volatile unsigned int   PCIE_MIN_LIMIT;
    volatile unsigned int   PCIE_DITHER_STEP;
    volatile unsigned int   LDO_POWER_CONTROL;
    volatile unsigned int   ETH_CLOCK_SPARE;
    volatile unsigned int   CURRENT_PCIE_PLL_DITHER;
    volatile unsigned int   ETH_XMII;
    volatile unsigned int   AUDIO_CFG;
    volatile unsigned int   AUDIO_PLL_MOD;
    volatile unsigned int   AUDIO_PLL_MOD_STEP;
    volatile unsigned int   CURRENT_AUDIO_PLL_MOD;
};
    
#endif /*--- #ifndef _hw_clock_h_ ---*/
