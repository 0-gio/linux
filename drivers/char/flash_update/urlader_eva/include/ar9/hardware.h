#ifndef _ar9_hardware_h_
#define _ar9_hardware_h_

#ifndef __ASSEMBLY__
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union __ar9_clock_pll0_config {
    struct _ar9_clock_pll0_config {
        volatile unsigned int reserved0 : 1; /*--- Bit 31 ---*/
        volatile unsigned int PLL_BP : 1; /*--- Bit 30 ---*/
        volatile unsigned int reserved1 : 6 ; /*--- Bit 24-29 ---*/
        volatile unsigned int PLL1_FMOD_S0 : 1; /*--- Bit 23 ---*/
        volatile unsigned int PLL1_FMOD_S1 : 1; /*--- Bit 22 ---*/
        volatile unsigned int PLL0_PS_2_EN : 1; /*--- Bit 21 ---*/
        volatile unsigned int PLL0_PS_1_EN : 1; /*--- Bit 20 ---*/
        volatile unsigned int reserved2 : 5; /*--- Bit 15-19 ---*/
        volatile unsigned int PLL_DIV_EN : 1; /*--- Bit 14 ---*/
        volatile unsigned int PLLN : 8; /*--- Bit 6-13 ---*/
        volatile unsigned int PLLM : 4; /*--- Bit 2-5 ---*/
        volatile unsigned int PLLL : 1; /*--- Bit 1 ---*/
        volatile unsigned int PLL_EN : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_pll1_config {
    struct _ar9_clock_pll1_config {
        volatile unsigned int PHDIV_EN : 1; /*--- Bit 31 ---*/
        volatile unsigned int PLL_BP : 1; /*--- Bit 30 ---*/
        volatile unsigned int CT_EN : 1; /*--- Bit 29 ---*/
        volatile unsigned int DSM_SEL : 1; /*--- Bit 28 ---*/
        volatile unsigned int Frac_EN : 1; /*--- Bit 27 ---*/
        volatile unsigned int PLLK : 10; /*--- Bit 17-26 ---*/
        volatile unsigned int PLLD : 4; /*--- Bit 13-16 ---*/
        volatile unsigned int PLLN : 7; /*--- Bit 6-12 ---*/
        volatile unsigned int PLLM : 4; /*--- Bit 2-5 ---*/
        volatile unsigned int PLLL : 1; /*--- Bit 1 ---*/
        volatile unsigned int PLL_EN : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_sys_mux {
    struct _ar9_clock_sys_mux {
        volatile unsigned int reserved0 : 21; /*--- Bit 11-31 ---*/
        volatile unsigned int reserved1 : 2; /*--- Bit 9-10 ---*/
        volatile unsigned int reserved2 : 1; /*--- Bit 8 ---*/
        volatile unsigned int PPE_SEL : 1; /*--- Bit 7 ---*/
        volatile unsigned int FPI_SEL : 1; /*--- Bit 6 ---*/
        volatile unsigned int reserved3 : 1; /*--- Bit 5 ---*/
        volatile unsigned int SYS_SEL : 2; /*--- Bit 3-4 ---*/
        volatile unsigned int CPU_SEL : 1; /*--- Bit 2 ---*/
        volatile unsigned int reserved4 : 1; /*--- Bit 1 ---*/
        volatile unsigned int DDR_SEL : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_cgu_update {
    struct _ar9_clock_cgu_update {
        volatile unsigned int reserved0 : 31; /*--- Bit 1-31 ---*/
        volatile unsigned int Update : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_interface {
    struct _ar9_clock_interface {
        volatile unsigned int reserved0 : 7; /*--- Bit 25-31 ---*/
        volatile unsigned int PCI_CLK : 5; /*--- Bit 20-14 ---*/
        volatile unsigned int PDA : 1; /*--- Bit 19 ---*/
        volatile unsigned int PCI_B : 1; /*--- Bit 18 ---*/
        volatile unsigned int PCIBM : 1; /*--- Bit 17 ---*/
        volatile unsigned int PCIS : 1; /*--- Bit 16 ---*/
        volatile unsigned int CLKOD0 : 2; /*--- Bit 14-15 ---*/
        volatile unsigned int CLKOD1 : 2; /*--- Bit 12-13 ---*/
        volatile unsigned int CLKOD2 : 2; /*--- Bit 10-11 ---*/
        volatile unsigned int CLKOD3 : 2; /*--- Bit 8-9 ---*/
        volatile unsigned int reserved1 : 4; /*--- Bit 4-7 ---*/
        volatile unsigned int VLYNQ_SEL : 2; /*--- Bit 2-3 ---*/
        volatile unsigned int USB_SEL : 2; /*--- Bit 0-1 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_cgu_status_1 {
    struct _ar9_cgu_clock_status_1 {
        volatile unsigned int reserved0 : 18; /*--- Bit 14-31 ---*/
        volatile unsigned int PDOUT : 14; /*--- Bit 0-13 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_cgu_ct_kval {
    struct _ar9_clock_cgu_ct_kval {
        volatile unsigned int reserved0 : 22; /*--- Bit 10-31 ---*/
        volatile unsigned int PLL1K : 10; /*--- Bit 0-9 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_cgu_pcm_control {
    struct _ar9_clock_cgu_pcm_control {
        volatile unsigned int reserved0 : 2; /*--- Bit 20-31 ---*/
        volatile unsigned int INT_CFG : 2; /*--- Bit 28-29 ---*/
        volatile unsigned int DCL_SEL : 3; /*--- Bit 25-17 ---*/
        volatile unsigned int reserved1 : 2; /*--- Bit 23-24 ---*/
        volatile unsigned int MUXDCL : 1; /*--- Bit 22 ---*/
        volatile unsigned int reserved2 : 3; /*--- Bit 19-21 ---*/
        volatile unsigned int MUXFSC : 1; /*--- Bit 18 ---*/
        volatile unsigned int reserved3 : 4; /*--- Bit 14-17 ---*/
        volatile unsigned int PCM_SL : 1; /*--- Bit 13 ---*/
        volatile unsigned int DNTR : 2; /*--- Bit 11-12 ---*/
        volatile unsigned int NTRS : 1; /*--- Bit 10 ---*/
        volatile unsigned int AC97_EN : 1; /*--- Bit 9 ---*/
        volatile unsigned int CTTMUX : 1; /*--- Bit 8 ---*/
        volatile unsigned int CT_MUX_SEL : 2; /*--- Bit 6-7 ---*/
        volatile unsigned int FSC_DUTY : 1; /*--- Bit 5 ---*/
        volatile unsigned int CTM_SEL : 1; /*--- Bit 4 ---*/
        volatile unsigned int reserved4 : 4; /*--- Bit 0-3 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_pci_control {
    struct _ar9_clock_pci_control {
        volatile unsigned int PAD_SEL : 1; /*--- Bit 31 ---*/
        volatile unsigned int RES_SEL : 1; /*--- Bit 30 ---*/
        volatile unsigned int reserved0 : 6; /*--- Bit 24-29 ---*/
        volatile unsigned int PCID_H : 3; /*--- Bit 21-23 ---*/
        volatile unsigned int PCID_L : 3; /*--- Bit 18-20 ---*/
        volatile unsigned int reserved1 : 18; /*--- Bit 0-17 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_clock_cgu_sdram_control {
    struct _ar9_clock_cgu_sdram_control {
        volatile unsigned int reserved0 : 10; /*--- Bit 22-31 ---*/
        volatile unsigned int DDR_PRG : 1; /*--- Bit 21 ---*/
        volatile unsigned int DDR_CQ : 1; /*--- Bit 20 ---*/
        volatile unsigned int DDR_EQ : 1; /*--- Bit 19 ---*/
        volatile unsigned int MIDS : 6; /*--- Bit 12-17 ---*/
        volatile unsigned int MODS : 6; /*--- Bit 6-11 ---*/
        volatile unsigned int MDSEL : 6; /*--- Bit 0-5 ---*/
    } Bits;
    volatile unsigned int Reg;
};

// union __ar9_clock_ {
//     struct _ar9_clock_ {
//         volatile unsigned int  : ; /*--- Bit  ---*/
//     } Bits;
//     volatile unsigned int Reg;
// };

struct _ar9_clock {
    /*--- offset 0x00 ---*/ unsigned int reserved0[1];  
    /*--- offset 0x04 ---*/ union __ar9_clock_pll0_config pll0_config;
    /*--- offset 0x08 ---*/ union __ar9_clock_pll1_config pll1_config;
    /*--- offset 0x0C ---*/ unsigned int reserved1[1];  
    /*--- offset 0x10 ---*/ union __ar9_clock_sys_mux cgu_sys;
    /*--- offset 0x14 ---*/ union __ar9_clock_cgu_update cgu_update;
    /*--- offset 0x18 ---*/ union __ar9_clock_interface interface;
    /*--- offset 0x20 ---*/ union __ar9_clock_cgu_sdram_control sdram_control;
    /*--- offset 0x24 ---*/ unsigned int reserved2[1];  
    /*--- offset 0x28 ---*/ union __ar9_clock_cgu_status_1 cgu_status_1;
    /*--- offset 0x2C ---*/ union __ar9_clock_cgu_ct_kval cgu_ct_kval;
    /*--- offset 0x30 ---*/ union __ar9_clock_cgu_pcm_control cgu_pcm_control;
    /*--- offset 0x34 ---*/ union __ar9_clock_pci_control pci_control;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union __ar9_reset_request {
    struct _ar9_reset_request {
        volatile unsigned int reserved0 : 1; /*--- Bit 31 ---*/
        volatile unsigned int SRST : 1; /*--- Bit 30 ---*/
        volatile unsigned int reserved1 : 1; /*--- Bit 29 ---*/
        volatile unsigned int RD3 : 1; /*--- Bit 28 ---*/
        volatile unsigned int reserved2 : 1; /*--- Bit 27 ---*/
        volatile unsigned int Reg25_PD : 1; /*--- Bit 26 ---*/
        volatile unsigned int Endinit : 1; /*--- Bit 25 ---*/
        volatile unsigned int reserved3 : 2; /*--- Bit 23-24 ---*/
        volatile unsigned int RD16 : 1; /*--- Bit 22 ---*/
        volatile unsigned int RD15 : 1; /*--- Bit 21 ---*/
        volatile unsigned int ARC_DEN : 1; /*--- Bit 20 ---*/
        volatile unsigned int RD17 : 1; /*--- Bit 19 ---*/
        volatile unsigned int reserved4 : 1; /*--- Bit 18 ---*/
        volatile unsigned int PCIMUX : 2; /*--- Bit 16-17 ---*/
        volatile unsigned int reserved5 : 1; /*--- Bit 15 ---*/
        volatile unsigned int RD14 : 1; /*--- Bit 14 ---*/
        volatile unsigned int RD13 : 1; /*--- Bit 13 ---*/
        volatile unsigned int reserved6 : 2; /*--- Bit 11-12 ---*/
        volatile unsigned int RD10 : 1; /*--- Bit 10 ---*/
        volatile unsigned int RD9 : 1; /*--- Bit 9 ---*/
        volatile unsigned int RD8 : 1; /*--- Bit 8 ---*/
        volatile unsigned int RD7 : 1; /*--- Bit 7 ---*/
        volatile unsigned int RD6 : 1; /*--- Bit 6 ---*/
        volatile unsigned int reserved7 : 1; /*--- Bit 5 ---*/
        volatile unsigned int RD4 : 1; /*--- Bit 4 ---*/
        volatile unsigned int reserved8 : 1; /*--- Bit 3 ---*/
        volatile unsigned int RD2 : 1; /*--- Bit 2 ---*/
        volatile unsigned int RD1 : 1; /*--- Bit 1 ---*/
        volatile unsigned int RD0 : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_reset_status {
    struct _ar9_reset_status {
        volatile const unsigned int WDTRST : 1; /*--- Bit 31 ---*/
        volatile const unsigned int reserved0 : 1; /*--- Bit 30 ---*/
        volatile const unsigned int SRST : 1; /*--- Bit 29 ---*/
        volatile const unsigned int SRD3 : 1; /*--- Bit 28 ---*/
        volatile const unsigned int PWOR : 1; /*--- Bit 27 ---*/
        volatile const unsigned int EJRST : 1; /*--- Bit 26 ---*/
        volatile const unsigned int SRC17 : 1; /*--- Bit 25 ---*/
        volatile const unsigned int reserved1 : 1; /*--- Bit 24 ---*/
        volatile const unsigned int SRD16 : 1; /*--- Bit 23 ---*/
        volatile const unsigned int reserved2 : 1; /*--- Bit 22 ---*/
        volatile const unsigned int ENDIAN : 1; /*--- Bit 21 ---*/
        volatile const unsigned int BOOT : 7; /*--- Bit 17-20 ---*/
        volatile const unsigned int SRD15 : 1; /*--- Bit 16 ---*/
        volatile const unsigned int Test_Md : 1; /*--- Bit 15 ---*/
        volatile const unsigned int SRD14 : 1; /*--- Bit 14 ---*/
        volatile const unsigned int SRD13 : 1; /*--- Bit 13 ---*/
        volatile const unsigned int reserved3 : 2; /*--- Bit 11-12 ---*/
        volatile const unsigned int SRD10 : 1; /*--- Bit 10 ---*/
        volatile const unsigned int SRD9 : 1; /*--- Bit 9 ---*/
        volatile const unsigned int SRD8 : 1; /*--- Bit 8 ---*/
        volatile const unsigned int SRD7 : 1; /*--- Bit 7 ---*/
        volatile const unsigned int SRD6 : 1; /*--- Bit 6 ---*/
        volatile const unsigned int reserved4 : 1; /*--- Bit 5 ---*/
        volatile const unsigned int SRD4 : 1; /*--- Bit 4 ---*/
        volatile const unsigned int reserved5 : 1; /*--- Bit 3 ---*/
        volatile const unsigned int SRD2 : 1; /*--- Bit 2 ---*/
        volatile const unsigned int SRD1 : 1; /*--- Bit 1 ---*/
        volatile const unsigned int SRD0 : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_reset_usb0_config {
    struct _ar9_reset_usb0_config {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int Host_Dev : 1; /*--- Bit 11 ---*/
        volatile unsigned int Host_End : 1; /*--- Bit 10 ---*/
        volatile unsigned int Dev_End : 1; /*--- Bit 9 ---*/
        volatile unsigned int Arbiter_Pause : 1; /*--- Bit 8 ---*/
        volatile unsigned int Arb_Ctrl : 1; /*--- Bit 7 ---*/
        volatile unsigned int reserved1 : 7; /*--- Bit 0-6 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_reset_pci_rdy {
    struct _ar9_reset_pci_rdy {
        volatile unsigned int reserved0 : 30; /*--- Bit 1-31 ---*/
        volatile unsigned int PCI_rdy : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_reset_ethernet_config {
    struct _ar9_reset_ethernet_config {
        volatile unsigned int reserved0 : 11; /*--- Bit 21-31 ---*/
        volatile unsigned int DLL_BP4 : 3; /*--- Bit 18-20 ---*/
        volatile unsigned int DLL_BP3 : 3; /*--- Bit 15-17 ---*/
        volatile unsigned int DLL_BP2 : 3; /*--- Bit 12-14 ---*/
        volatile unsigned int DLL_BP1 : 3; /*--- Bit 9-11 ---*/
        volatile unsigned int reserved1 : 9; /*--- Bit 0-8 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_reset_usb1_config {
    struct _ar9_reset_usb1_config {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int Host_Dev : 1; /*--- Bit 11 ---*/
        volatile unsigned int Host_End : 1; /*--- Bit 10 ---*/
        volatile unsigned int Dev_End : 1; /*--- Bit 9 ---*/
        volatile unsigned int Arbiter_Pause : 1; /*--- Bit 8 ---*/
        volatile unsigned int reserved1 : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

// union __ar9_reset_ {
//     struct _ar9_reset_ {
//         volatile unsigned int  : ; /*--- Bit  ---*/
//     } Bits;
//     volatile unsigned int Reg;
// };


struct _ar9_reset {
    /*--- offset 0x00 ---*/ unsigned int reserved0[4];  
    /*--- offset 0x10 ---*/ union __ar9_reset_request request;
    /*--- offset 0x14 ---*/ union __ar9_reset_status status;
    /*--- offset 0x18 ---*/ union __ar9_reset_usb0_config usb0_config;
    /*--- offset 0x20 ---*/ unsigned int reserved1[2];  
    /*--- offset 0x28 ---*/ union __ar9_reset_pci_rdy pci_rdy;
    /*--- offset 0x2C ---*/ union __ar9_reset_ethernet_config ethernet_config;
    /*--- offset 0x30 ---*/ unsigned int reserved2[1];  
    /*--- offset 0x34 ---*/ union __ar9_reset_usb1_config usb1_config;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union __ar9_ddr_control_00 {
    struct _ar9_ddr_control_00 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int Dll_increment : 8; /*--- Bit 8-15 ---*/
        volatile unsigned int Dll_start_point : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_01 {
    struct _ar9_ddr_control_01 {
        volatile unsigned int reserved0 : 17; /*--- Bit 15-31 ---*/
        volatile unsigned int Int_ack : 7; /*--- Bit 8-14 ---*/
        volatile unsigned int Int_status : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_02 {
    struct _ar9_ddr_control_02 {
        volatile unsigned int reserved0 : 18; /*--- Bit 14-31 ---*/
        volatile unsigned int ORL : 6; /*--- Bit 8-13 ---*/
        volatile unsigned int IINTM : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_03 {
    struct _ar9_ddr_control_03 {
        volatile unsigned int reserved0 : 23; /*--- Bit 9-31 ---*/
        volatile unsigned int S : 1; /*--- Bit 8 ---*/
        volatile unsigned int reserved1 : 5; /*--- Bit 3-7 ---*/
        volatile unsigned int ORT : 3; /*--- Bit 0-2 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_04 {
    struct _ar9_ddr_control_04 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int MAX_COL : 4; /*--- Bit 8-11 ---*/
        volatile unsigned int reserved1 : 4; /*--- Bit 4-7 ---*/
        volatile unsigned int MAX_ROW : 4; /*--- Bit 0-3 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_05 {
    struct _ar9_ddr_control_05 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int Initref : 4; /*--- Bit 8-11 ---*/
        volatile unsigned int reserved1 : 5; /*--- Bit 3-7 ---*/
        volatile unsigned int MAX_CS : 3; /*--- Bit 0-2 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_06 {
    struct _ar9_ddr_control_06 {
        volatile unsigned int reserved0 : 21; /*--- Bit 11-31 ---*/
        volatile unsigned int caslty : 3; /*--- Bit 8-10 ---*/
        volatile unsigned int reserved1 : 4; /*--- Bit 4-7 ---*/
        volatile unsigned int caslat_lin : 4; /*--- Bit 0-3 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_07 {
    struct _ar9_ddr_control_07 {
        volatile unsigned int reserved0 : 21; /*--- Bit 11-31 ---*/
        volatile unsigned int t_wr : 3; /*--- Bit 8-10 ---*/
        volatile unsigned int reserved1 : 5; /*--- Bit 3-7 ---*/
        volatile unsigned int bstlen : 3; /*--- Bit 0-2 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_08 {
    struct _ar9_ddr_control_08 {
        volatile unsigned int reserved0 : 21; /*--- Bit 11-31 ---*/
        volatile unsigned int t_pdex : 3; /*--- Bit 8-10 ---*/
        volatile unsigned int reserved1 : 5; /*--- Bit 3-7 ---*/
        volatile unsigned int t_rrd : 3; /*--- Bit 0-2 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_09 {
    struct _ar9_ddr_control_09 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int t_ras_min : 8; /*--- Bit 8-15 ---*/
        volatile unsigned int reserved1 : 3; /*--- Bit 5-7 ---*/
        volatile unsigned int t_rc : 5; /*--- Bit 0-4 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_10 {
    struct _ar9_ddr_control_10 {
        volatile unsigned int reserved0 : 22; /*--- Bit 10-31 ---*/
        volatile unsigned int t_emrs : 2; /*--- Bit 8-9 ---*/
        volatile unsigned int reserved1 : 4; /*--- Bit 4-7 ---*/
        volatile unsigned int t_rp : 4; /*--- Bit 0-3 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_11 {
    struct _ar9_ddr_control_11 {
        volatile unsigned int reserved0 : 19; /*--- Bit 13-31 ---*/
        volatile unsigned int t_rfc : 5; /*--- Bit 8-12 ---*/
        volatile unsigned int reserved1 : 6; /*--- Bit 2-7 ---*/
        volatile unsigned int t_mrd : 2; /*--- Bit 0-1 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_12 {
    struct _ar9_ddr_control_12 {
        volatile unsigned int reserved0 : 21; /*--- Bit 11-31 ---*/
        volatile unsigned int t_wtr : 3; /*--- Bit 8-10 ---*/
        volatile unsigned int t_dll : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_13 {
    struct _ar9_ddr_control_13 {
        volatile unsigned int reserved0 : 23; /*--- Bit 9-31 ---*/
        volatile unsigned int AR : 1; /*--- Bit 8 ---*/
        volatile unsigned int reserved1 : 7; /*--- Bit 1-7 ---*/
        volatile unsigned int WRC : 1; /*--- Bit 1 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_14 {
    struct _ar9_ddr_control_14 {
        volatile unsigned int reserved0 : 23; /*--- Bit 9-31 ---*/
        volatile unsigned int NCM : 1; /*--- Bit 8 ---*/
        volatile unsigned int reserved1 : 7; /*--- Bit 1-7 ---*/
        volatile unsigned int ARM : 1; /*--- Bit 1 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_15 {
    struct _ar9_ddr_control_15 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int CSM : 4; /*--- Bit 8-11 ---*/
        volatile unsigned int reserved1 : 1; /*--- Bit 7 ---*/
        volatile unsigned int WDS : 7; /*--- Bit 0-6 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_16 {
    struct _ar9_ddr_control_16 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int t_xsr : 8; /*--- Bit 8-15 ---*/
        volatile unsigned int reserved1 : 7; /*--- Bit 1-7 ---*/
        volatile unsigned int PD : 1; /*--- Bit 0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_17 {
    struct _ar9_ddr_control_17 {
        volatile unsigned int reserved0 : 23; /*--- Bit 9-31 ---*/
        volatile unsigned int SR : 1; /*--- Bit 1 ---*/
        volatile unsigned int t_xsnr : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_18 {
    struct _ar9_ddr_control_18 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int t_rcd : 4; /*--- Bit 8-11 ---*/
        volatile unsigned int reserved1 : 5; /*--- Bit 3-7 ---*/
        volatile unsigned int t_cke : 3; /*--- Bit 0-2 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_19 {
    struct _ar9_ddr_control_19 {
        volatile unsigned int reserved0 : 21; /*--- Bit 11-31 ---*/
        volatile unsigned int ADDR : 3; /*--- Bit 8-10 ---*/
        volatile unsigned int reserved1 : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_20 {
    struct _ar9_ddr_control_20 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int APB : 4; /*--- Bit 8-11 ---*/
        volatile unsigned int reserved1 : 5; /*--- Bit 3-7 ---*/
        volatile unsigned int CSIZE : 3; /*--- Bit 0-2 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_21 {
    struct _ar9_ddr_control_21 {
        volatile unsigned int reserved0 : 17; /*--- Bit 15-31 ---*/
        volatile unsigned int DQS0 : 7; /*--- Bit 8-14 ---*/
        volatile unsigned int LOCK: 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_22 {
    struct _ar9_ddr_control_22 {
        volatile unsigned int reserved0 : 17; /*--- Bit 15-31 ---*/
        volatile unsigned int DQS2 : 7; /*--- Bit 8-14 ---*/
        volatile unsigned int reserved1 : 1; /*--- Bit 7 ---*/
        volatile unsigned int DQS1 : 7; /*--- Bit 0-6 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_24 {
    struct _ar9_ddr_control_24 {
        volatile unsigned int reserved0 : 22; /*--- Bit 10-31 ---*/
        volatile unsigned int CRAW : 2; /*--- Bit 8-9 ---*/
        volatile unsigned int reserved1 : 1; /*--- Bit 7 ---*/
        volatile unsigned int DQSOS : 7; /*--- Bit 0-6 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_26 {
    struct _ar9_ddr_control_26 {
        volatile unsigned int reserved0 : 23; /*--- Bit 9-31 ---*/
        volatile unsigned int BE : 1; /*--- Bit 8 ---*/
        volatile unsigned int reserved1 : 8; /*--- Bit 0-7 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_27 {
    struct _ar9_ddr_control_27 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int version : 16; /*--- Bit 0-15 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_28 {
    struct _ar9_ddr_control_28 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int T_REF : 12; /*--- Bit 0-11 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_29 {
    struct _ar9_ddr_control_29 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int T_RAS : 16; /*--- Bit 0-15 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_30 {
    struct _ar9_ddr_control_30 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int T_INIT : 16; /*--- Bit 0-15 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_31 {
    struct _ar9_ddr_control_31 {
        volatile unsigned int reserved0 : 17; /*--- Bit 15-31 ---*/
        volatile unsigned int EMRS : 15; /*--- Bit 0-14 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_37 {
    struct _ar9_ddr_control_37 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int ORA  : 16; /*--- Bit 15-0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_38 {
    struct _ar9_ddr_control_38 {
        volatile unsigned int reserved0 : 16; /*--- Bit 16-31 ---*/
        volatile unsigned int ORAC : 16; /*--- Bit 15-0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_39 {
    struct _ar9_ddr_control_39 {
        volatile unsigned int reserved0 : 30; /*--- Bit 2-31 ---*/
        volatile unsigned int ORAC : 2; /*--- Bit 1-0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

union __ar9_ddr_control_45 {
    struct _ar9_ddr_control_45 {
        volatile unsigned int reserved0 : 20; /*--- Bit 12-31 ---*/
        volatile unsigned int CASLAT    : 4;  /*--- Bit 11-8 ---*/
        volatile unsigned int reserved1 : 8;  /*--- Bit 7-0 ---*/
    } Bits;
    volatile unsigned int Reg;
};

// union __ar9_ddr_ {
//     struct _ar9_ddr_ {
//         volatile unsigned int  : ; /*--- Bit  ---*/
//     } Bits;
//     volatile unsigned int Reg;
// };

struct _ar9_ddr {
    /*--- offset 0x00 ---*/ union __ar9_ddr_control_00 control_00;
    /*--- offset 0x04 ---*/ unsigned int reserved0[3];  
    /*--- offset 0x10 ---*/ union __ar9_ddr_control_01 control_01;
    /*--- offset 0x14 ---*/ unsigned int reserved1[3];  
    /*--- offset 0x20 ---*/ union __ar9_ddr_control_02 control_02;
    /*--- offset 0x24 ---*/ unsigned int reserved2[3];  
    /*--- offset 0x30 ---*/ union __ar9_ddr_control_03 control_03;
    /*--- offset 0x34 ---*/ unsigned int reserved3[3];  
    /*--- offset 0x40 ---*/ union __ar9_ddr_control_04 control_04;
    /*--- offset 0x44 ---*/ unsigned int reserved4[3];  
    /*--- offset 0x50 ---*/ union __ar9_ddr_control_05 control_05;
    /*--- offset 0x54 ---*/ unsigned int reserved5[3];  
    /*--- offset 0x60 ---*/ union __ar9_ddr_control_06 control_06;
    /*--- offset 0x64 ---*/ unsigned int reserved6[3];  
    /*--- offset 0x70 ---*/ union __ar9_ddr_control_07 control_07;
    /*--- offset 0x74 ---*/ unsigned int reserved7[3];  
    /*--- offset 0x80 ---*/ union __ar9_ddr_control_08 control_08;
    /*--- offset 0x84 ---*/ unsigned int reserved8[3];  
    /*--- offset 0x90 ---*/ union __ar9_ddr_control_09 control_09;
    /*--- offset 0x94 ---*/ unsigned int reserved9[3];  
    /*--- offset 0xA0 ---*/ union __ar9_ddr_control_10 control_10;
    /*--- offset 0xA4 ---*/ unsigned int reserved10[3];  
    /*--- offset 0xB0 ---*/ union __ar9_ddr_control_11 control_11;
    /*--- offset 0xB4 ---*/ unsigned int reserved11[3];  
    /*--- offset 0xC0 ---*/ union __ar9_ddr_control_12 control_12;
    /*--- offset 0xC4 ---*/ unsigned int reserved12[3];  
    /*--- offset 0xD0 ---*/ union __ar9_ddr_control_12 control_13;
    /*--- offset 0xD4 ---*/ unsigned int reserved13[3]; 
    /*--- offset 0xE0 ---*/ union __ar9_ddr_control_14 control_14;
    /*--- offset 0xE4 ---*/ unsigned int reserved14[3];  
    /*--- offset 0xF0 ---*/ union __ar9_ddr_control_15 control_15;
    /*--- offset 0xF4 ---*/ unsigned int reserved15[3];  
    /*--- offset 0x100 ---*/ union __ar9_ddr_control_16 control_16;
    /*--- offset 0x104 ---*/ unsigned int reserved16[3];  
    /*--- offset 0x110 ---*/ union __ar9_ddr_control_17 control_17;
    /*--- offset 0x114 ---*/ unsigned int reserved17[3];  
    /*--- offset 0x120 ---*/ union __ar9_ddr_control_18 control_18;
    /*--- offset 0x124 ---*/ unsigned int reserved18[3];  
    /*--- offset 0x130 ---*/ union __ar9_ddr_control_19 control_19;
    /*--- offset 0x134 ---*/ unsigned int reserved19[3];  
    /*--- offset 0x140 ---*/ union __ar9_ddr_control_20 control_20;
    /*--- offset 0x144 ---*/ unsigned int reserved20[3];  
    /*--- offset 0x150 ---*/ union __ar9_ddr_control_21 control_21;
    /*--- offset 0x154 ---*/ unsigned int reserved21[3];  
    /*--- offset 0x160 ---*/ union __ar9_ddr_control_22 control_22;
    /*--- offset 0x164 ---*/ unsigned int reserved22[3 * 2 + 1];  
    /*--- offset 0x180 ---*/ union __ar9_ddr_control_24 control_24;
    /*--- offset 0x184 ---*/ unsigned int reserved23[3 * 2 + 1];  
    /*--- offset 0x1A0 ---*/ union __ar9_ddr_control_26 control_26;
    /*--- offset 0x1A4 ---*/ unsigned int reserved24[3];  
    /*--- offset 0x1B0 ---*/ union __ar9_ddr_control_27 control_27;
    /*--- offset 0x1B4 ---*/ unsigned int reserved25[3];  
    /*--- offset 0x1C0 ---*/ union __ar9_ddr_control_28 control_28;
    /*--- offset 0x1C4 ---*/ unsigned int reserved26[3];  
    /*--- offset 0x1D0 ---*/ union __ar9_ddr_control_29 control_29;
    /*--- offset 0x1D4 ---*/ unsigned int reserved27[3];  
    /*--- offset 0x1E0 ---*/ union __ar9_ddr_control_30 control_30;
    /*--- offset 0x1E4 ---*/ unsigned int reserved28[3];  
    /*--- offset 0x1F0 ---*/ union __ar9_ddr_control_31 control_31;
    /*--- offset 0x1F4 ---*/ unsigned int reserved29[3 * 6 + 5];  
    /*--- offset 0x250 ---*/ union __ar9_ddr_control_37 control_37;
    /*--- offset 0x254 ---*/ unsigned int reserved30[3];  
    /*--- offset 0x260 ---*/ union __ar9_ddr_control_38 control_38;
    /*--- offset 0x264 ---*/ unsigned int reserved31[3];  
    /*--- offset 0x270 ---*/ union __ar9_ddr_control_39 control_39;
    /*--- offset 0x274 ---*/ unsigned int reserved32[6 * 3 + 5];  
    /*--- offset 0x2D0 ---*/ union __ar9_ddr_control_45 control_45;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/



















/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
union __ar9_ebu_clock_control_register {
    struct _ar9_ebu_clock_control_register {
        volatile unsigned int reserved0 : 30;  /*--- Bit 2-31 ---*/
		volatile unsigned int DISS	    :  1;  /*--- Bit 1 ---*/
		volatile unsigned int DISR	    :  1;	/*--- Bit 0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_ebu_identification_register {
    struct _ar9_ebu_identification_register {
		volatile unsigned int MODNUM	: 24;	/*--- Bit 31:8 ---*/
		volatile unsigned int REVNUM	:  8;	/*--- Bit 7:0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_ebu_control_register {
    struct _ar9_ebu_control_register {
        volatile unsigned int reserved0 :  3;   /*--- Bit 31-29 ---*/
		volatile unsigned int Clk_Dly	:  6;	/*--- Bit 28:23 ---*/
		volatile unsigned int DTACS	    :  3;	/*--- Bit 22:20 ---*/
        volatile unsigned int reserved1 :  1;   /*--- Bit 19 ---*/
		volatile unsigned int DTARW	    :  3;	/*--- Bit 18:16 ---*/
		volatile unsigned int TOUTC	    :  8;	/*--- Bit 15:8 ---*/
		volatile unsigned int ARBSYNC	:  2;	/*--- Bit 7:6 ---*/
		volatile unsigned int ARBMODE	:  1;	/*--- Bit 5 ---*/
        volatile unsigned int reserved2 :  5;   /*--- Bit 4-0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_ebu_address_select_register {
    struct _ar9_ebu_address_select_register {
		volatile unsigned int BASE	    : 20;	/*--- Bit 31:12 ---*/
        volatile unsigned int reserved0 :  4;   /*--- Bit 11-8 ---*/
		volatile unsigned int MASK	    :  4;	/*--- Bit 7:4 ---*/
        volatile unsigned int reserved1 :  2;   /*--- Bit 3-2 ---*/
		volatile unsigned int MRME	    :  1;	/*--- Bit 1 ---*/
		volatile unsigned int REGEN	    :  1;	/*--- Bit 0 ---*/
#define AR9_EBU_ADDRESS_SELECT_REGISTER_MRME	(1   << 1 )
#define AR9_EBU_ADDRESS_SELECT_REGISTER_REGEN	(1   << 0 )
#define AR9_EBU_ADDRESS_SELECT_REGISTER_BASE(x) ((x) << 12)
#define AR9_EBU_ADDRESS_SELECT_REGISTER_MASK(x) ((x) << 4 )

	} Bits;
	volatile unsigned int Reg;
};

union __ar9_ebu_configuration_register {
    struct _ar9_ebu_configuration_register {
		volatile unsigned int WRDIS	    :  1;	/*--- Bit 31 ---*/
		volatile unsigned int ADSWP	    :  1;	/*--- Bit 30 ---*/
		volatile unsigned int PG_EN	    :  1;	/*--- Bit 29 ---*/
		volatile unsigned int Rev	    :  2;	/*--- Bit 28:27 ---*/
		volatile unsigned int AGEN	    :  3;	/*--- Bit 26:24 ---*/
        volatile unsigned int reserved0 :  1;   /*--- Bit 23 ---*/
		volatile unsigned int SETUP	    :  1;	/*--- Bit 22 ---*/
		volatile unsigned int WAIT	    :  2;	/*--- Bit 21:20 ---*/
		volatile unsigned int WINV	    :  1;	/*--- Bit 19 ---*/
		volatile unsigned int VN_EN	    :  1;	/*--- Bit 18 ---*/
		volatile unsigned int PW	    :  2;	/*--- Bit 17:16 ---*/
		volatile unsigned int ALEC	    :  2;	/*--- Bit 15:14 ---*/
		volatile unsigned int BCGEN	    :  2;	/*--- Bit 13:12 ---*/
        volatile unsigned int reserved1 :  1;   /*--- Bit 11 ---*/
		volatile unsigned int WAITWRC	:  3;	/*--- Bit 10:8 ---*/
		volatile unsigned int WAITRDC	:  2;	/*--- Bit 7:6 ---*/
		volatile unsigned int HOLDC	    :  2;	/*--- Bit 5:4 ---*/
		volatile unsigned int RECOVC	:  2;	/*--- Bit 3:2 ---*/
		volatile unsigned int CMULT	    :  2;	/*--- Bit 1:0 ---*/

#define AR9_EBU_CONFIGURATION_REGISTER_WRDIS	    (1   << 31)
#define AR9_EBU_CONFIGURATION_REGISTER_ADSWP	    (1   << 30)
#define AR9_EBU_CONFIGURATION_REGISTER_PG_EN	    (1   << 29)
#define AR9_EBU_CONFIGURATION_REGISTER_SETUP	    (1   << 22)
#define AR9_EBU_CONFIGURATION_REGISTER_WINV	        (1   << 19)
#define AR9_EBU_CONFIGURATION_REGISTER_VN_EN	    (1   << 18)

#define AR9_EBU_CONFIGURATION_REGISTER_AGEN(x)      ((x) << 24)
#define AR9_EBU_CONFIGURATION_REGISTER_WAIT(x)      ((x) << 20)
#define AR9_EBU_CONFIGURATION_REGISTER_PW(x)        ((x) << 16)
#define AR9_EBU_CONFIGURATION_REGISTER_ALEC(x)      ((x) << 14)
#define AR9_EBU_CONFIGURATION_REGISTER_BCGEN(x)     ((x) << 12)
#define AR9_EBU_CONFIGURATION_REGISTER_WAITWRC(x)   ((x) << 8 )
#define AR9_EBU_CONFIGURATION_REGISTER_WAITRDC(x)   ((x) << 6 )
#define AR9_EBU_CONFIGURATION_REGISTER_HOLDC(x)     ((x) << 4 )
#define AR9_EBU_CONFIGURATION_REGISTER_RECOVC(x)    ((x) << 2 )
#define AR9_EBU_CONFIGURATION_REGISTER_CMULT(x)     ((x) << 0  )
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_ebu_sync_interface_control_register {
    struct _ar9_ebu_sync_interface_control_register {
		volatile unsigned int Cs1_MM	:  1;	/*--- Bit 31 ---*/
		volatile unsigned int SYNC1_RL	:  4;	/*--- Bit 30:27 ---*/
		volatile unsigned int SYNC1_WL	:  4;	/*--- Bit 26:23 ---*/
		volatile unsigned int SYNC1SZ	:  2;	/*--- Bit 22:21 ---*/
		volatile unsigned int SYNC1EG	:  2;	/*--- Bit 20:19 ---*/
		volatile unsigned int Syn1_Clk	:  2;	/*--- Bit 18:17 ---*/
		volatile unsigned int EBUSYNC1	:  1;	/*--- Bit 16 ---*/
		volatile unsigned int Cs0_MM	:  1;	/*--- Bit 15 ---*/
		volatile unsigned int SYNC0_RL	:  4;	/*--- Bit 14:11 ---*/
		volatile unsigned int SYNC0_WL	:  4;	/*--- Bit 10:7 ---*/
		volatile unsigned int SYNC0SZ	:  2;	/*--- Bit 6:5 ---*/
		volatile unsigned int SYNC0EG	:  2;	/*--- Bit 4:3 ---*/
		volatile unsigned int Syn0_Clk	:  2;	/*--- Bit 2:1 ---*/
		volatile unsigned int EBUSYNC0	:  1;	/*--- Bit 0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_nand_controller_control_register {
    struct _ar9_nand_controller_control_register {
        volatile unsigned int reserved0 :  8;   /*--- Bit 31-24 ---*/
		volatile unsigned int lat_En	:  6;	/*--- Bit 23:18 ---*/
        volatile unsigned int reserved1 :  6;   /*--- Bit 17-12 ---*/
		volatile unsigned int OUT_CS_S	:  2;	/*--- Bit 11:10 ---*/
		volatile unsigned int In_CS_S	:  2;	/*--- Bit 9:8 ---*/
		volatile unsigned int PRE_P	    :  1;	/*--- Bit 7 ---*/
		volatile unsigned int WP_P	    :  1;	/*--- Bit 6 ---*/
		volatile unsigned int SE_P	    :  1;	/*--- Bit 5 ---*/
		volatile unsigned int CS_P	    :  1;	/*--- Bit 4 ---*/
		volatile unsigned int CLE_P	    :  1;	/*--- Bit 3 ---*/
		volatile unsigned int ALE_P	    :  1;	/*--- Bit 2 ---*/
		volatile unsigned int CSMUX_E   :  1;	/*--- Bit 1 ---*/
		volatile unsigned int NANDM	    :  1;	/*--- Bit 0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_nand_flash_device_rd_by_state_register {
    struct _ar9_nand_flash_device_rd_by_state_register {
        volatile unsigned int reserved0 : 28;   /*--- Bit 31-4 ---*/
		volatile unsigned int wR_C	    :  1;	/*--- Bit 3 ---*/
		volatile unsigned int RD_E	    :  1;	/*--- Bit 2 ---*/
		volatile unsigned int BY_E	    :  1;	/*--- Bit 1 ---*/
		volatile unsigned int RD_BY	    :  1;	/*--- Bit 0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_nand_flash_ecc_register {
    struct _ar9_nand_flash_ecc_register {
        volatile unsigned int reserved0 :  8;   /*--- Bit 31-24 ---*/
		volatile unsigned int eCC_B2	:  8;	/*--- Bit 23:16 ---*/
		volatile unsigned int ECC_B1	:  8;	/*--- Bit 15:8 ---*/
		volatile unsigned int ECC_B0	:  8;	/*--- Bit 7:0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_nand_flash_ecc_register_address_counter {
    struct _ar9_nand_flash_ecc_register_address_counter {
		volatile unsigned int res	    : 23;	/*--- Bit 31:9 ---*/
		volatile unsigned int ECC_AC	:  9;	/*--- Bit 8:0 ---*/
	} Bits;
	volatile unsigned int Reg;
};

union __ar9_nand_flash_ecc_comparison_register {
    struct _ar9_nand_flash_ecc_comparison_register {
		volatile unsigned int eCC_CRM	:  1;	/*--- Bit 31 ---*/
        volatile unsigned int reserved0 : 15;   /*--- Bit 30-16 ---*/
		volatile unsigned int ECC_Pg	:  2;	/*--- Bit 15:14 ---*/
		volatile unsigned int ECC_CRR	:  9;	/*--- Bit 13:5 ---*/
		volatile unsigned int ECC_CRB	:  3;	/*--- Bit 4:2 ---*/
		volatile unsigned int ECC_CR	:  2;	/*--- Bit 1:0 ---*/
	} Bits;
	volatile unsigned int Reg;
};


#define AR9_EBU_BASE_ADDR     0x1E105300
struct _ar9_ebu {
    /*--- offset 0x00 ---*/ union __ar9_ebu_clock_control_register                   EBU_CLC;
    /*--- offset 0x04 ---*/ unsigned int reserved0[1];  
    /*--- offset 0x08 ---*/ union __ar9_ebu_identification_register                  EBU_ID;
    /*--- offset 0x0C ---*/ unsigned int reserved1[1];  
    /*--- offset 0x10 ---*/ union __ar9_ebu_control_register                         EBU_CONT;
    /*--- offset 0x14 ---*/ unsigned int reserved2[3];  
    /*--- offset 0x20 ---*/ union __ar9_ebu_address_select_register                  EBU_ADDR_SEL_0;
    /*--- offset 0x24 ---*/ union __ar9_ebu_address_select_register                  EBU_ADDR_SEL_1;
    /*--- offset 0x28 ---*/ union __ar9_ebu_address_select_register                  EBU_ADDR_SEL_2;
    /*--- offset 0x2C ---*/ union __ar9_ebu_address_select_register                  EBU_ADDR_SEL_3;
    /*--- offset 0x30 ---*/ unsigned int reserved3[12];  
    /*--- offset 0x60 ---*/ union __ar9_ebu_configuration_register                   EBU_CONF_0;
    /*--- offset 0x64 ---*/ union __ar9_ebu_configuration_register                   EBU_CONF_1;
    /*--- offset 0x68 ---*/ union __ar9_ebu_configuration_register                   EBU_CONF_2;
    /*--- offset 0x6C ---*/ union __ar9_ebu_configuration_register                   EBU_CONF_3;
    /*--- offset 0x70 ---*/ unsigned int reserved4[7];  
    /*--- offset 0x8C ---*/ union __ar9_ebu_sync_interface_control_register          EBU_SYN_CON_0;
    /*--- offset 0x90 ---*/ unsigned int reserved5[8];  
    /*--- offset 0xB0 ---*/ union __ar9_nand_controller_control_register             NAND_CON;
    /*--- offset 0xB4 ---*/ union __ar9_nand_flash_device_rd_by_state_register       NAND_Wait;
    /*--- offset 0xB8 ---*/ union __ar9_nand_flash_ecc_register                      NAND_ECC0;
    /*--- offset 0xBC ---*/ union __ar9_nand_flash_ecc_register                      NAND_ECC_AC;
    /*--- offset 0xC0 ---*/ union __ar9_nand_flash_ecc_comparison_register           NAND_ECC_CR;
    /*--- offset 0xC4 ---*/ union __ar9_ebu_sync_interface_control_register          EBU_SYN_CON_1;
};

#endif /*--- #ifndef _ASSEMBLER_ ---*/

#endif /*--- #ifndef _ar9_hardware_h_ ---*/
