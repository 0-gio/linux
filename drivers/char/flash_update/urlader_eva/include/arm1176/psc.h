/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef _HW_PSC_
#define _HW_PSC_

/* PSC Domains */
#define LPSC_ARM            0       // ARM
#define LPSC_VLYNQ          1       // 
#define LPSC_DSPSS          2       // 
#define LPSC_MPEG_OUT       3       // 
#define LPSC_DDRPHY         4       // 
#define LPSC_DDREMIF        5       // 
#define LPSC_CPSPDMA        6       // 
#define LPSC_MCDMA          7       // 
#define LPSC_TDM            8       // 
#define LPSC_BBU            9       // 
#define LPSC_PERFMON        10      // 
#define LPSC_DOCSIS         11      // 
#define LPSC_GROUP1         12      // bootcfg, Uart0, I2C, wdt, dsp_inc
#define LPSC_UART1          13      // 
#define LPSC_GPIO           14      // 
#define LPSC_TIMER0         15      // 
#define LPSC_TIMER1         16      // 
#define LPSC_TIMER2         17      // 
#define LPSC_ROM            18      // 
#define LPSC_AEMIF          19      // 
#define LPSC_MMAP_SPI       20      // 
#define LPSC_DEBUGSS        21      // 
#define LPSC_SRAM           22      // 
#define LPSC_GROUP2         23      // 
#define LPSC_SR0            24      // 
#define LPSC_SR1            25      // 
#define LPSC_SR2            26      // 
#define LPSC_SR3            27      //
#define LPSC_CPPI41         28      // 
#define LPSC_SR5            29      // 
#define LPSC_CPGMAC         30      // 
#define LPSC_MDIO           31      // 
#define LPSC_ADC            32      // 
#define LPSC_RESERVED       33      // 
#define LPSC_USBPHY         34      // 
#define LPSC_DSPPROXY       35      // 
#define LPSC_EMIF_VRST      36      // 
#define LPSC_SBRM           37      // 
#define LPSC_SRMST0         38      // 
#define LPSC_SRMST1         39      // 

#if !defined(__ASSEMBLY__)
struct psc_regs {
    volatile unsigned int pid;
    volatile unsigned int reserved1[3];
    volatile unsigned int gblctl;               /*--- 0x10 ---*/           
    volatile unsigned int reserved2;
    volatile unsigned int inteval;              /*--- 0x18 ---*/
    volatile unsigned int reserved3[9];
    volatile unsigned int merrpr0;              /*--- 0x40 ---*/
    volatile unsigned int merrpr1;              /*--- 0x44 ---*/
    volatile unsigned int reserved4[2];
    volatile unsigned int merrcr0;              /*--- 0x50 ---*/
    volatile unsigned int merrcr1;              /*--- 0x54 ---*/
    volatile unsigned int reserved5[2];
    volatile unsigned int perrpr;               /*--- 0x60 ---*/
    volatile unsigned int reserved6;
    volatile unsigned int percpr;               /*--- 0x68 ---*/
    volatile unsigned int reserved7;
    volatile unsigned int epcpr;                /*--- 0x70 ---*/
    volatile unsigned int reserved8;
    volatile unsigned int epccr;                /*--- 0x78 ---*/
    volatile unsigned int reserved9[33];
    volatile unsigned int railstat;             /*--- 0x100 ---*/
    volatile unsigned int railctl;              /*--- 0x104 ---*/
    volatile unsigned int railsel;              /*--- 0x108 ---*/
    volatile unsigned int reserved10[5];
    volatile unsigned int ptcmd;                /*--- 0x120 ---*/
    volatile unsigned int reserved11;
    volatile unsigned int ptstat;               /*--- 0x128 ---*/
    volatile unsigned int reserved12[53];
    volatile unsigned int pdstat0;              /*--- 0x200 ---*/
    volatile unsigned int pdstat1;              /*--- 0x204 ---*/
    volatile unsigned int reserved13[62];
    volatile unsigned int reserved14[64];       /*--- 0x300 ---*/
    volatile unsigned int pdcfg;                /*--- 0x400 ---*/
    volatile unsigned int reserved15[67];
    volatile unsigned int mckout0;              /*--- 0x510 ---*/
    volatile unsigned int mckout1;              /*--- 0x514 ---*/
    volatile unsigned int reserved16[58];
    volatile unsigned int mdcfg[41];            /*--- 0x600 ---*/
    volatile unsigned int reserved17[87];
    volatile unsigned int mdstat[41];           /*--- 0x800 ---*/
    volatile unsigned int reserved18[87];
    volatile unsigned int mdctl[31];            /*--- 0xA00 ---*/
    volatile unsigned int reserved19[87];
};
#endif


/*--- erstmal bis es läuft ---*/
#define REG_PSCPTCMD            0x08621120
#define REG_PSCPTSTAT           0x08621128
#define PSCMDCTL_BASE           0x08621A00
#define REG_PSCMDCTL(moduleid)  (PSCMDCTL_BASE + 4*moduleid)

#define PSC_PTCMD_OFFSET            0x120
#define PSC_PTSTAT_OFFSET           0x128
#define PSC_PDSTAT_OFFSET           0x280
#define PSC_PDCTL_OFFSET            0x380

#endif
