#include <_stdio.h>


#define VX180_PLL_BASE          0xB9000000



/*------------------------------------------------------------------------------------------*\
    Reserved                 1:0               R           Reserved
    PROC_PLL_CNTRST          2                 R/W         PROC PLL counter reset.
    PROC_PLL_RST             3                 R/W         PROC PLL reset.
    PROC_PLL_PD              4                 R/W         PROC PLL power down.
    Reserved                 7:5               R           Reserved
    PROC_PLL_MVAL            13:8              R/W         PROC PLL multiplication value.
    Reserved                 31:14             R           Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_PROC_PLL_CONTROL      0xB90000B4

/*------------------------------------------------------------------------------------------*\
    Reserved     15:0  R   Reserved
    CONFIG_RESET 16    R/W ‘1’ : Resets PLL, in addition to the whole
                           Fusiv Vx180 System.
                           The reset is active low and remains for 8191 input
                           clock (25 MHz) cycles.
    Reserved     31:17 R   Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_CONFIG_RESET_CONTROL  0xB90000B8

/*------------------------------------------------------------------------------------------*\
    Reserved                  1:0               R           Reserved
    DSP_PLL_CNTRST            2                 R/W         DSP PLL counter reset.
    DSP_PLL_RST               3                 R/W         DSP PLL reset
    DSP_PLL_PD                4                 R/W         DSP PLL power down.
    Reserved                  7:5               R           Reserved
    DSP_PLL_MVAL              13:8              R/W         DSP PLL multiplication value.
    Reserved                  31:14             R           Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_DSP_PLL_CONTROL       0xB90000BC

/*------------------------------------------------------------------------------------------*\
    Reserved       1:0   R   Reserved.
    SYS_PLL_CNTRST 2     R/W Processor PLL counter reset.
    SYS_PLL_RST    3     R/W Processor PLL reset.
    SYS_PLL_PD     4     R/W Processor PLL power down.
    Reserved       7:5   R   Reserved
    SYS_PLL_MVAL   13:8  R/W Processor PLL multiplication value.
    Reserved       31:14 R   Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_DDR_SYSTEM_PLL_CONTROL   0xB90000AC

/*------------------------------------------------------------------------------------------*\
    USB_12MHZ_SEL            1:0                R/W        USB PLL 12 MHz clock select.
    USB_PLL_CNTRST           2                  R/W        USB PLL counter reset.
    USB_PLL_RST              3                  R/W       USB PLL reset.
    USB_PLLPD                4                  R/W        USB PLL power down.
    USB_CLKOUT_SEL           6:5                R/W        USB PLL output clock select.
                                                                2’b00 : 12 MHz clock
                                                                2’b01 : 96 MHz clock
                                                                2’b10 : 480 MHz clock
                                                                2’b11 : Disable
    Reserved                 17:7               R          Reserved
    PCI_PLL_CNTRST           18                 R/W        PCI PLL counter reset.
    PCI_PLL_RST              19                 R/W        PCI PLL reset.
    PCI_PLL_PD               20                 R/W        PCI PLL power down.
    Reserved                 31:21              R          Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_USB_PCI_PLL_CONTROL   0xB90000C8


/*------------------------------------------------------------------------------------------*\
    DLL_ADJ0 7:0   R/W DLL adjustment-0 value.
    DLL_ADJ1 15:8  R/W DLL adjustment-1 value.
    DLL_ADJ2 23:16 R/W DLL adjustment-2 value.
    DLL_ADJ3 31:24 R/W DLL adjustment-3 value.
\*------------------------------------------------------------------------------------------*/
#define VX180_DLL1_CONTROL   0xB9000014


/*------------------------------------------------------------------------------------------*\
    PHR_DLL_MADJ              7:0             R/W         Peripheral DLL M adjustment value.
    PER_DLL_TEST              13:8            R/W         Peripheral DLL test value.
    Reserved                  14              R           Reserved
    DLL_TESTMODE              15              R/W         DLL test mode.
    Reserved                  31:16           R           Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_DLL2_CONTROL   0xB9000018


/*------------------------------------------------------------------------------------------*\
    XTAL_16M_CNTRL 7:0  R/W Crystal 16 M control.
    XTAL_25M_CNTRL 15:8 R/W Crystal 25 M control.
    Reserved 31:16 R/W Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_CRYSTAL_CONTROL   0xB90000F0



/*------------------------------------------------------------------------------------------*\
        PCI_CLK_EN               0                 R/W           ‘1’ : Enables PCI System clock.
                                                                 ‘0’ : Disables PCI System clock.
        VPHY_CLK_EN              1                 R/W           ‘1’ : Enables VPHY System clock.
                                                                 ‘0’ : Disabled VPHY System clock.
        EBI_CLK_EN               2                 R/W           ‘1’ : Enables AMC System clock.
                                                                 ‘0’ : Disables AMC System clock.
        GIGE1_CLK_EN             3                 R/W           ‘1’ : Enables EMAC1 System clock.
                                                                 ‘0’ : Disables EMAC1 System clock.
        GIGE1_APU_CLK_EN         4                 R/W           ‘1’ : Enables GIGE1 APU clock.
                                                                 ‘0’ : Disables GIGE1 APU clock.
        GIGE2_CLK_EN             5                 R/W           ‘1’ : Enables GIGE2 System clock.
                                                                 ‘0’ : Disabled GIGE2 System clock.
        GIGE2_APU_CLK_EN         6                 R/W           ‘1’ : Enables GIGE2 APU clock.
                                                                 ‘0’ : Disables GIGE2 APU clock.
        VAP_SYS_CLK_EN           7                 R/W           ‘1’ : Enables VAP System clock.
                                                                 ‘0’ - Disables VAP System clock.
        VAP_APU_CLK_EN           8                 R/W           ‘1’: Enables VAP APU clock.
                                                                 ‘0’: Disables VAP APU clock.
        BMU_APU_CLK_EN           9                 R/W           ‘1’: Enables BMU APU clock.
                                                                 ‘0’: disables BMU APU clock
        BMU_SYS_CLK_EN           10                R/W           ‘1’: Enables BMU System clock.
                                                                 ‘0’: Disables BMU System clock.
        WAP_APU_CLK_EN           11                R/W           ‘1’: Enables WAP APU clock.
                                                                 ‘0’ : Disables WAP APU clock.
        WAP_SYS_CLK_EN           12                R/W           ‘1’ : Enables WAP System clock.
                                                                 ‘0’ : Disables WAP System clock.
        USBH_CLK_EN              13                R/W           ‘1’ : Enables USB Host System clock.
                                                                 ‘0’ : Disabled USB Host System clock.
        SAP_APU_CLK_EN           14                R/W           ‘1’ : Enables SAP APU clock.
                                                                 ‘0’ : Disables SAP APU clock.
        SAP_SYS_CLK_EN           15                R/W           ‘1’ : Enables SAP System clock .
                                                                 ‘0’ : Disables SAP System clock.
        Reserved                 31:16             R           Reserved
\*------------------------------------------------------------------------------------------*/
#define VX180_CLOCK_GATE_CONTROL       0xB90000CC
#define VX180_CLOCK_GATE_PCI_CLK_EN               0                 /*--- R/W           ‘1’ : Enables PCI System clock. ---*/
#define VX180_CLOCK_GATE_VPHY_CLK_EN              1                 /*--- R/W           ‘1’ : Enables VPHY System clock. ---*/
#define VX180_CLOCK_GATE_EBI_CLK_EN               2                 /*--- R/W           ‘1’ : Enables AMC System clock. ---*/
#define VX180_CLOCK_GATE_GIGE1_CLK_EN             3                 /*--- R/W           ‘1’ : Enables EMAC1 System clock. ---*/
#define VX180_CLOCK_GATE_GIGE1_APU_CLK_EN         4                 /*--- R/W           ‘1’ : Enables GIGE1 APU clock. ---*/
#define VX180_CLOCK_GATE_GIGE2_CLK_EN             5                 /*--- R/W           ‘1’ : Enables GIGE2 System clock. ---*/
#define VX180_CLOCK_GATE_GIGE2_APU_CLK_EN         6                 /*--- R/W           ‘1’ : Enables GIGE2 APU clock. ---*/
#define VX180_CLOCK_GATE_VAP_SYS_CLK_EN           7                 /*--- R/W           ‘1’ : Enables VAP System clock. ---*/
#define VX180_CLOCK_GATE_VAP_APU_CLK_EN           8                 /*--- R/W           ‘1’: Enables VAP APU clock. ---*/
#define VX180_CLOCK_GATE_BMU_APU_CLK_EN           9                 /*--- R/W           ‘1’: Enables BMU APU clock. ---*/
#define VX180_CLOCK_GATE_BMU_SYS_CLK_EN           10                /*--- R/W           ‘1’: Enables BMU System clock. ---*/
#define VX180_CLOCK_GATE_WAP_APU_CLK_EN           11                /*--- R/W           ‘1’: Enables WAP APU clock. ---*/
#define VX180_CLOCK_GATE_WAP_SYS_CLK_EN           12                /*--- R/W           ‘1’ : Enables WAP System clock. ---*/
#define VX180_CLOCK_GATE_USBH_CLK_EN              13                /*--- R/W           ‘1’ : Enables USB Host System clock. ---*/
#define VX180_CLOCK_GATE_SAP_APU_CLK_EN           14                /*--- R/W           ‘1’ : Enables SAP APU clock. ---*/
#define VX180_CLOCK_GATE_SAP_SYS_CLK_EN           15                /*--- R/W           ‘1’ : Enables SAP System clock . ---*/


#define VX180_16MHZ_XTAL        16328000
#define VX180_25MHZ_XTAL        25000000

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static unsigned int dsp_clock = 0, mips_clock = 0, gmii_clock = 0, pci_clock33 = 0, pci_clock66 = 0;
static unsigned int ddr_clock = 0, system_clock = 0, usb_clock12 = 0, usb_clock48 = 0;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void update_clocks(void) {
    volatile unsigned int *mips_pll = (volatile unsigned int *)VX180_PROC_PLL_CONTROL;
    volatile unsigned int *dsp_pll = (volatile unsigned int *)VX180_DSP_PLL_CONTROL;
    volatile unsigned int *system_pll = (volatile unsigned int *)VX180_DDR_SYSTEM_PLL_CONTROL;
    volatile unsigned int *pci_pll = (volatile unsigned int *)VX180_USB_PCI_PLL_CONTROL;
    /*--- volatile unsigned int *dll1 = (volatile unsigned int *)VX180_DLL1_CONTROL; ---*/
    /*--- volatile unsigned int *dll2 = (volatile unsigned int *)VX180_DLL2_CONTROL; ---*/

    unsigned int bypass_pll = 0;
    unsigned int mult;

    unsigned int _16MHz_Xtal = VX180_16MHZ_XTAL;
    unsigned int _25MHz_Xtal = VX180_25MHZ_XTAL;

    if((*dsp_pll & (1 << 4)) == 0) {
        mult      = bypass_pll ? 1 : ((*dsp_pll >> 8) & ((1 << 6) - 1)) >> 1;
        dsp_clock = mult * _16MHz_Xtal;
    }

    if((*mips_pll & (1 << 4)) == 0) {
        mult      = bypass_pll ? 1 : ((*mips_pll >> 8) & ((1 << 6) - 1));
        mips_clock  = mult * _25MHz_Xtal;
        mips_clock /= 2;
    }

    if((*system_pll & (1 << 4)) == 0) {
        mult      = bypass_pll ? 1 : ((*system_pll >> 8) & ((1 << 6) - 1));
        mult      = mult * _25MHz_Xtal;
        ddr_clock = mult / 3;
        system_clock = mult / 6;
    }

    if((*pci_pll & (1 << 20)) == 0) {   /*--- pci_pll power down ---*/
        if(bypass_pll) {
            mult = _25MHz_Xtal;
        } else {
            mult = _25MHz_Xtal * 40;  /*--- fest ---*/
        }
        gmii_clock  = mult / 8;
        pci_clock33 = mult / 30;
        pci_clock66 = mult / 15;
    }

    if((*pci_pll & (1 << 4)) == 0) {  /*--- usb pll power down ---*/
        if(bypass_pll) {
            mult = _25MHz_Xtal;
        } else {
            mult = _25MHz_Xtal / 5 * 48;  /*--- fest ---*/
        }
        usb_clock12 = mult / 20;
        usb_clock48 = mult / 5;
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {
    update_clocks();
    return mips_clock;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {
    update_clocks();
    return system_clock;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#if !defined(NDEBUG)
int show_clocks(int argc __attribute__ ((unused)), char *argv[] __attribute__ ((unused))) {

    update_clocks();

    DebugPrintf("Clocks: \n");
    DebugPrintf("\tDSP %d.06%d MHz\n",
        dsp_clock / 1000000,
        dsp_clock % 1000000);
    DebugPrintf("\tMIPS %d.06%d MHz\n",
        mips_clock / 1000000,
        mips_clock % 1000000);
    DebugPrintf("\tGMII %d.06%d MHz\n",
        gmii_clock / 1000000,
        gmii_clock % 1000000);
    DebugPrintf("\tPCI(33) %d.06%d MHz ",
        pci_clock33 / 1000000,
        pci_clock33 % 1000000);
    DebugPrintf("\tPCI(66) %d.06%d MHz\n",
        pci_clock66 / 1000000,
        pci_clock66 % 1000000);
    DebugPrintf("\tDDR %d.06%d MHz\n",
        ddr_clock / 1000000,
        ddr_clock % 1000000);
    DebugPrintf("\tSystem %d.06%d MHz\n",
        system_clock / 1000000,
        system_clock % 1000000);
    DebugPrintf("\tUSB(12) %d.06%d MHz ",
        usb_clock12 / 1000000,
        usb_clock12 % 1000000);
    DebugPrintf("\tUSB(48) %d.06%d MHz\n",
        usb_clock48  / 1000000,
        usb_clock48  % 1000000);

    DebugPrintf("PCI System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_PCI_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("VPHY System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_VPHY_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("AMC System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_EBI_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("EMAC1 System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_GIGE1_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("GIGE1 APU (Processor) clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_GIGE1_APU_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("GIGE2 System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_GIGE2_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("GIGE2 APU (Processor) clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_GIGE2_APU_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("VAP System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_VAP_SYS_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("VAP APU (Processor) clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_VAP_APU_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("BMU APU (Processor) clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_BMU_APU_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("BMU System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_BMU_SYS_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("WAP APU (Processor) clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_WAP_APU_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("WAP System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_WAP_SYS_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("USB Host System clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_USBH_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("SAP APU (Processor) clock %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_SAP_APU_CLK_EN) ? "enabled" : "disabled");
    DebugPrintf("SAP System clock  %s\n", 
        *((unsigned int *)VX180_CLOCK_GATE_CONTROL) & (1 << VX180_CLOCK_GATE_SAP_SYS_CLK_EN) ? "enabled" : "disabled");

    return 0;
}
#endif
