/*****************************************************************************
 * CPE Chip Rev1 DDR TUNING
 * Support : Danube, ARX & VRX Platform
 *
 * LQAP DC COM SD
 *****************************************************************************/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "emif.h"
#include "led.h"
#include "memory.h"
#include "vr9.h"

#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "hw_gpio.h"

#include "hw_ddr.h"

#include "ifx_asc.h"
#define ASC_FIFO_PRESENT
#define SET_BIT(reg, mask)                  reg |= (mask)
#define CLEAR_BIT(reg, mask)                reg &= (~mask)
#define CLEAR_BITS(reg, mask)               CLEAR_BIT(reg, mask)
#define SET_BITS(reg, mask)                 SET_BIT(reg, mask)
#define SET_BITFIELD(reg, mask, off, val)   {reg &= (~mask); reg |= (val << off);}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static volatile DanubeAsc_t *_pAsc = (DanubeAsc_t *)AR9_UARTB_BASE;

u32 asc_setbaud (void) {
	u32 uiReloadValue=0;
	u32 fdv=0;
	u32 fpiclock;
    u32 freq = 0;

    fpiclock = REG32(0xbf103024);
    switch(fpiclock >> 25) {
		case 13:
            freq = 0x196;
			fdv=24;
			uiReloadValue=4;
			break;
        case 8:
            freq = 0x250;
			fdv=419;
			uiReloadValue=110;
			break;
#if 0
		case 0x10: //for PLL1 to set DDR166
			/*115200 @166.67M, delta 0.000231*/
			if(REG32(0xbf103008)==0x9800f25f) {
                freq = 0x166;
				fdv=436;
				uiReloadValue=76;
			} else if((REG32(0xbf103008) & ~(1<<29))==0x9d26f017) { //cpu/ddr=393/196 
                freq = 0x196;
				fdv=504;
				uiReloadValue=104;
			} 
            break;
#endif
	}

	/* Disable Baud Rate Generator; BG should only be written when R=0 */
	CLEAR_BIT(_pAsc->asc_con, ASCCON_R);

	/* Enable Fractional Divider */
	SET_BIT(_pAsc->asc_con, ASCCON_FDE); /* FDE = 1 */

	/* Set fractional divider value */
	_pAsc->asc_fdv = fdv & ASCFDV_VALUE_MASK;

	/* Set reload value in BG */
	_pAsc->asc_bg = uiReloadValue;

	/* Enable Baud Rate Generator */
	SET_BIT(_pAsc->asc_con, ASCCON_R);           /* R = 1 */

    return freq;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 asc_init(void) {

    u32 fpiclock;

	/* and we have to set CLC register*/
	CLEAR_BIT(_pAsc->asc_clc, ASCCLC_DISS);
	SET_BITFIELD(_pAsc->asc_clc, ASCCLC_RMCMASK, ASCCLC_RMCOFFSET, 0x0001);

	/* initialy we are in async mode */
	_pAsc->asc_con = ASCCON_M_8ASYNC;

	/* select input port */
	_pAsc->asc_pisel = (CONSOLE_TTY & 0x1);

	/* TXFIFO's filling level */
	SET_BITFIELD(_pAsc->asc_txfcon, ASCTXFCON_TXFITLMASK, ASCTXFCON_TXFITLOFF, DANUBEASC_TXFIFO_FL);
	/* enable TXFIFO */
	SET_BIT(_pAsc->asc_txfcon, ASCTXFCON_TXFEN);

	/* RXFIFO's filling level */
	SET_BITFIELD(_pAsc->asc_txfcon, ASCRXFCON_RXFITLMASK, ASCRXFCON_RXFITLOFF, DANUBEASC_RXFIFO_FL);
	/* enable RXFIFO */
	SET_BIT(_pAsc->asc_rxfcon, ASCRXFCON_RXFEN);

	/* set baud rate */
	fpiclock = asc_setbaud();

	/* enable error signals &  Receiver enable  */
	SET_BIT(_pAsc->asc_whbstate, ASCWHBSTATE_SETREN|ASCCON_FEN|ASCCON_TOEN|ASCCON_ROEN);

    return fpiclock;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void asc_putc(const char c) {
	u32 txFl = 0;

	if (c == '\n')
		asc_putc ('\r');
	/* check do we have a free space in the TX FIFO */
	/* get current filling level */
	do {
		txFl = ( _pAsc->asc_fstat & ASCFSTAT_TXFFLMASK ) >> ASCFSTAT_TXFFLOFF;
	}
	while ( txFl == DANUBEASC_TXFIFO_FULL );

	_pAsc->asc_tbuf = c; /* write char to Transmit Buffer Register */

	/* check for errors */
	if ( _pAsc->asc_state & ASCSTATE_TOE ) {
		SET_BIT(_pAsc->asc_whbstate, ASCWHBSTATE_CLRTOE);
		return;
	}
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void asc_puts(char *chr) {
    while(*chr) {
        asc_putc(*chr++);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char ascii[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' };
void print_u8(u8 data) {
   char string[3]={0,0,0};

   string[0]=ascii[(data&0xf0)>>4];
   string[1]=ascii[data&0xf];

   asc_puts(string);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_u32(u32 data) {
   print_u8( (u8) (data>>24)&0xff);
   print_u8( (u8) (data>>16)&0xff);
   print_u8( (u8) (data>>8)&0xff);
   print_u8( (u8) (data>>0)&0xff);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- die 6. LED ist rot ---*/
const unsigned int leds[7] = { (32 - 32), (33 - 32), (34 - 32), (38 - 32), (39 - 32), (47 - 32)};

void led_init(void) {
    unsigned int i, shift;

    for (i=0;i<6;i++) {
        shift = leds[i];
        *(GPIO_P2_OUT)     |=  (1<<shift);
        *(GPIO_P2_ALTSEL0) &= ~(1<<shift);
        *(GPIO_P2_ALTSEL1) &= ~(1<<shift);
        *(GPIO_P2_OD)      |=  (1<<shift);
        *(GPIO_P2_DIR)     |=  (1<<shift);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void set_led(unsigned int led, unsigned int on_off) {

    unsigned int shift = leds[led];
    if (on_off)     /*--- led on ---*/
        *(GPIO_P2_OUT) &= ~(1<<shift);      /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/         
        *(GPIO_P2_OUT) |=  (1<<shift);

}

short cur_state = 0;
short up_down = 1;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_state() {
#if 1
    switch(cur_state) {
        case 0:  
            asc_puts("\b\b\b[-]");
            cur_state=1;
            break;
        case 1:  
            asc_puts("\b\b\b[\\]");
            cur_state=2;
            break;
        case 2:  
            asc_puts("\b\b\b[|]");
            cur_state=3;
            break;
        case 3:  
            asc_puts("\b\b\b[/]");
            cur_state=0;
            break;
        default: 
            cur_state=0;
            break;
    }
#else
    set_led(cur_state, 0);
    cur_state += up_down;   /*--- nur die grünen leds leuchten lassen ---*/
    if (cur_state > 3)      /*--- keine Überschreitung des Breiches ---*/
        up_down = -1;
    if (cur_state < 1)      /*--- keine Überschreitung des Breiches ---*/
        up_down = 1;
    set_led(cur_state, 1);
#endif
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define CFG_HZ       (ifx_get_cpuclk() / 2)
u32 ifx_get_cpuclk (void) {
    return 500000000;  /* XXX, TODO according to your CPU*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 get_timer_pcie(u32 base) {
   u32 count;

   asm volatile ("mfc0 %0, $9" : "=r" (count) :);
   return (count - base);
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 mips_count_get(void) {
    u32 count;

    asm volatile ("mfc0 %0, $9" : "=r" (count) :);
    return count;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void udelay_pcie (unsigned long usec) {
    unsigned long tmo;
    unsigned long start = get_timer_pcie(0);

    tmo = usec *(CFG_HZ / 1000);
    tmo /= 1000;
//  tmo = usec*(CFG_HZ/1000000);

    while ((unsigned long)((mips_count_get() - start)) < tmo)
        /*NOP*/;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void  mdelay(unsigned long msec) {
    unsigned long i;

    for(i=0;i<msec;i++)
        udelay_pcie(1000);
}

/*------------------------------------------------------------------------------------------*\
 *   REG8(PDI_DCDC_NON_OV_DELAY) = 0x44;
 *   REG8(PDI_DCDC_DUTY_CYCLE_MAX_SAT) = 0xC6; 
 *   REG8(PDI_DCDC_DUTY_CYCLE_MIN_SAT) = 0x3C;  
\*------------------------------------------------------------------------------------------*/
void final_setup_dcdc(void) {
    /*--- 1.  Set DUTY_MAX_SAT=90 and  DUTY_MIN_SAT= 70 ---*/
    *((volatile unsigned char *)0xBF106A17) = 0x5A;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBF106A17) = 0x5A;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBF106A18) = 0x46;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBF106A18) = 0x46;\n");
#endif
    mdelay(30); // 3 ms delay;

    /*--- 2.  Set FREEZE_PID= 1 (register “CONF_TEST_DIG”) ---*/	
    *((volatile unsigned char *)0xBF106A11) = 0x13;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBF106A11) = 0x13;\n");
#endif
    mdelay(30); // 3 ms delay;

    /*--- 3.  Program the “Low gain coefficients” (6 registers of 8 bits) ---*/
    *((volatile unsigned char *)0xBf106A00) = 0;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a00) = 0;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A01) = 0;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a01) = 0;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A02) = 0xFF;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a02) = 0xFF;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A03) = 0xE6;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a03) = 0xE6;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A04) = 0;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a04) = 0;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A05) = 0x1B;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a05) = 0x1B;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A15) = 0x8B;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a15) = 0x8B;\n");
#endif
    mdelay(30); // 3 ms delay;

    /*--- 4.  Set DUTY_MAX_SAT=128 and DUTY_MIN_SAT=40 ---*/	
    *((volatile unsigned char *)0xBf106A17) = 0x80;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a17) = 0x80;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A18) = 0x28;
#ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("*((volatile unsigned char *)0xBf106a18) = 0x28;\n");
#endif
    mdelay(30); // 3 ms delay;

    *((volatile unsigned char *)0xBf106A06) = 0x52;
    mdelay(30); // 3 ms delay;

    /*--- 5.  Set FREEZE_PID=0 ---*/	
    *((volatile unsigned char *)0xBF106A11) = 0x03;
    mdelay(30); // 3 ms delay;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define VRX_CHIP
/*--- #define GLP_UBOOT_FIX ---*/
/*--- #define PCIE_UBOOT_FIX ---*/
/*--- #define DEBUG_PCIE_UBOOT_FIX ---*/

#if defined(GLP_UBOOT_FIX) || defined(PCIE_UBOOT_FIX) 

void setv(unsigned char dcdc) {
    REG8(0xbf106a0b)  = dcdc;
}

void setv_1v0_to_1v2(void) {
    // 0x7f ~ 1v0; 0x92 ~ 1.2v
    u8 dcdc_values[] = {0x82, 0x86, 0x8a, 0x8d};
    u8 i;
    for (i=0; i<4; i++) {
        setv(dcdc_values[i]); // set the DC-DC value
#ifdef DEBUG_PCIE_UBOOT_FIX 
        asc_puts("DC-DC value :"); print_u8(dcdc_values[i]); asc_putc('\n');
#endif
        mdelay(300); // 3 ms delay;
    }

}

void setv_1v2_to_1v0(void) {
    // 0x7f ~ 1v0; 0x92 ~ 1.2v
    u8 dcdc_values[] = {0x8a, 0x86, 0x82, 0x7f};
    u8 i;
    for (i=0; i<4; i++) {
        setv(dcdc_values[i]); // set the DC-DC  value
#ifdef DEBUG_PCIE_UBOOT_FIX 
        asc_puts("DC-DC value :"); print_u8(dcdc_values[i]); asc_putc('\n');
#endif
        mdelay(300); // 3 ms delay;
    }
}


#endif

#ifdef GLP_UBOOT_FIX
#include "dsl_address_define.h"
#define RST_REQ 0xBF203010
#define PMU_OFFSET  0xBF102000
#define PMU_PWDCR        (PMU_OFFSET + 0x001C)


/******************************************************************************
 * Global macros
 ******************************************************************************/

#define me_dx_rd(a,d,n) {REG32(MEIAD(ME_DX_AD))=a;for (k=0;k<n;k++) { *((d)+k)=REG32(MEIAD(ME_DX_DATA));};}
#define me_dx_wr(a,d,n) {REG32(MEIAD(ME_DX_AD))=a;for (k=0;k<n;k++) { REG32(MEIAD(ME_DX_DATA))=*((d)+k);};}
#define me_dbg_wr(a,d) {REG32(MEIAD(ME_DBG_WR_AD))=a; REG32(MEIAD(ME_DBG_DATA))=d; while(!(REG32(MEIAD(ME_ARC2ME_STAT))&0x10));REG32(MEIAD(ME_ARC2ME_STAT))=0x10; }
#define me_dbg_rd(a,d) {REG32(MEIAD(ME_DBG_RD_AD))=a; while(!(REG32(MEIAD(ME_ARC2ME_STAT))&0x10));REG32(MEIAD(ME_ARC2ME_STAT))=0x10; d=REG32(MEIAD(ME_DBG_DATA));}

#define me_dbg_master_on {REG32(MEIAD(ME_DBG_MASTER))=1;}
#define me_dbg_master_off {REG32(MEIAD(ME_DBG_MASTER))=0;}
#define me_dbg_port(p) {REG32(MEIAD(ME_DBG_PORT_SEL))=p;}
#define me_dbg_decode(acc) {REG32(MEIAD(ME_DBG_DECODE))=acc;}

#define ARC_CORE_REG_ADDR_SPACE 3
#define ARC_AUX_REG_ADDR_SPACE  0
#define ARC_LDST_ADDR_SPACE     1

//  DSL power down bit
u32 dsl_on() {
    u32 read_data;
    read_data = REG32(PMU_PWDCR); // PMU_PWDCR register
    REG32(PMU_PWDCR) = read_data & 0xFFFFFDFF;
    return read_data;
}

u32 dfe_reset() {
    u32 read_data, i;
    read_data = REG32(RST_REQ);
    REG32(RST_REQ) = read_data | 1 <<7 | 1 << 11;
    for (i=0; i < 10000; i++) {};
    REG32(RST_REQ) = read_data;
    return read_data;
}

u32 me_rd(u32 a) {
    u32 rd, de;
    me_dbg_master_on;
    me_dbg_port(0);
    de = REG32(MEIAD(ME_DBG_DECODE));
    me_dbg_decode(ARC_LDST_ADDR_SPACE);
    me_dbg_rd(a,rd);
    me_dbg_decode(de);
    me_dbg_master_off;
    return rd;

}

void me_wr (u32 a, u32 d) {
    u32 de;
    me_dbg_master_on;
    me_dbg_port(0);
    de = REG32(MEIAD(ME_DBG_DECODE));
    me_dbg_decode(ARC_LDST_ADDR_SPACE);
    me_dbg_wr(a,d);
    me_dbg_decode(de);
    me_dbg_master_off;
}

void GlpDeassertReset(void) {
    u32 data;
    data = me_rd(GLP_TOP_CFG);
    data = data | 1 << 4 | 1 << 12;
    me_wr(GLP_TOP_CFG, data);
}

void GlpMacroPLLCfg (void) {
    me_wr(GLPM_PLL_A_CTRL1, 0x1200);
    me_wr(GLPM_PLL_A_CTRL2, 0x3956);
    me_wr(GLPM_PLL_A_CTRL3, 0x0900);
}

void GLPMacroCfg(void) {

    me_wr( 0x20CCD0, 0x00000702);
    me_wr( 0x20CCF0, 0x00000702);
    me_wr( 0x20CD00, 0x0000000D);
    me_wr( 0x20CD0C, 0x00001011);
    me_wr( 0x20CD10, 0x00004707);
    me_wr( 0x20CD20, 0x00000008);
}

void GlpEn (void) {
    me_wr(0x20CE00, 0x00331011);
}

void GlpDis (void) {
    me_wr(0x20CE00, 0x00330000);
}

void glp_cdr_toggle_offset_mode(void) {
    u32 k;

    me_wr(GLPM_RX1_CDR, 0x00000200);
    for (k=0; k<1000; k++) {
        me_wr(GLPM_RX1_CTRL1, 0x00000079);
        me_wr(GLPM_RX1_CTRL1, 0x000000F9);
    }
    me_wr(GLPM_RX1_CTRL1, 0x00000001);
}

void glp_uboot_fix(void) {

    u8 dcdc_default;
    u32 rst, pmu;
    dcdc_default =REG8(0xbf106a0b);
    //switch on the DSL Macro
    pmu = dsl_on();
    rst = dfe_reset();
    GlpDeassertReset();
    // Download the PHY profiles (seems needed)
    GlpMacroPLLCfg();
    GLPMacroCfg();
    // enable the PHY;
    GlpEn();
    // increase the voltage from 1v0 to 1v2
    setv_1v0_to_1v2();
    // toggle CDR using offset calibration mode
    glp_cdr_toggle_offset_mode();
    // decrease the voltage from 1v2 to 1v0
    setv_1v2_to_1v0();
    // set back to default DC-DC value
    setv(dcdc_default);
    // disable the GLP PHY
    //
    GlpDis();
    REG32(PMU_PWDCR) = pmu;
    REG32(RST_REQ) = rst;
}
#endif


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifdef PCIE_UBOOT_FIX
void pciercu (void) {

    volatile int i;

#define BSP_PCI_REG32( addr )		    (*(volatile  u32*)(addr))
#define BSP_PMU_PWDCR                   ((volatile u32*)(BSP_PMU_BASE_ADDR + 0x001C))
#define BSP_PMU_PWDCR1                  ((volatile u32*)(BSP_PMU_BASE_ADDR + 0x0024))
#define BSP_RCU_AHB_ENDIAN              (0x004C + BSP_RCU_BASE_ADDR) 
#define BSP_RC_AHB_BE_PCIE_M            (1 << 0)
#define BSP_RC_AHB_BE_PDI               (1 << 7)
#define BSP_PMU_PCIE_PHY                (1 << 0) 
#define BSP_PMU_PDI                     (1 << 4)

#define BSP_RCU_RST_REQ                 ((volatile u32*)(BSP_RCU_BASE_ADDR + 0x0010))

    /* AHB Master/Slave enabled */    
    *BSP_PMU_PWDCR  &= ~(BSP_PMU_AHBM | BSP_PMU_AHBS);

    /* AHB Master as Big endian */
    BSP_PCI_REG32(BSP_RCU_AHB_ENDIAN) |= BSP_RC_AHB_BE_PCIE_M/* | BSP_RC_AHB_BE_PCIE_S*/;

    /* Make sure we disable the PHY first */
    *BSP_PMU_PWDCR1 |= (BSP_PMU_PCIE_PHY);  

    /* PCIe PHY & core reset activate */
    *BSP_RCU_RST_REQ |= 0x00401000;

    for (i=0; i<0x10; i++) ; 

    /* PCIe PHY & core reset disactivate */
    *BSP_RCU_RST_REQ &= ~0x00401000;

    /* Program PDI for PLL programming */
    *BSP_PMU_PWDCR1 &= ~(BSP_PMU_PDI);
    BSP_PCI_REG32(BSP_RCU_AHB_ENDIAN) |= BSP_RC_AHB_BE_PDI;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcie_pdi_36mode_configuration(void) {

#define PCIE_PLL_AS_GLP        0
#define PCIE_PLL_AS_GLP_LB     0
#define PCIE_PLL_MMD_TUNE      1

#define IFX_PCIE_PHY_REG(__reg, __value, __mask) do { \
    u16 read_data;                                    \
    u16 write_data;                                   \
    read_data = REG16((__reg));      \
    write_data = (read_data & ((u16)~(__mask))) | (((u16)(__value)) & ((u16)(__mask)));\
    REG16(__reg) =  write_data; \
    read_data = REG16((__reg));      \
} while (0)

#define PCIE_PDI_BASE           (0xBF106800)
#define PCIE_PHY_TX1_CTRL1       (PCIE_PDI_BASE + (0x30 << 1))
#define PCIE_PHY_TX1_CTRL2       (PCIE_PDI_BASE + (0x31 << 1))
#define PCIE_PHY_TX1_CTRL3       (PCIE_PDI_BASE + (0x32 << 1))
#define PCIE_PHY_TX1_A_CTRL1     (PCIE_PDI_BASE + (0x33 << 1))
#define PCIE_PHY_TX1_A_CTRL2     (PCIE_PDI_BASE + (0x34 << 1))
#define PCIE_PHY_TX2_CTRL1       (PCIE_PDI_BASE + (0x38 << 1))
#define PCIE_PHY_TX2_CTRL2       (PCIE_PDI_BASE + (0x39 << 1))
#define PCIE_PHY_TX2_A_CTRL1     (PCIE_PDI_BASE + (0x3B << 1))
#define PCIE_PHY_TX2_A_CTRL2     (PCIE_PDI_BASE + (0x3C << 1))
#define PCIE_PHY_RX1_CTRL1       (PCIE_PDI_BASE + (0x50 << 1))
#define PCIE_PHY_RX1_CDR         (PCIE_PDI_BASE + (0x52 << 1))
#define PCIE_PHY_RX1_EI          (PCIE_PDI_BASE + (0x53 << 1))
#define PCIE_PHY_RX1_A_CTRL      (PCIE_PDI_BASE + (0x55 << 1))
#define	PCIE_PHY_PLL_CTRL1	     (PCIE_PDI_BASE + (0x22 << 1))
#define	PCIE_PHY_PLL_CTRL2       (PCIE_PDI_BASE + (0x23 << 1))
#define	PCIE_PHY_PLL_CTRL3	     (PCIE_PDI_BASE + (0x24 << 1))
#define	PCIE_PHY_PLL_CTRL4	     (PCIE_PDI_BASE + (0x25 << 1))
#define	PCIE_PHY_PLL_CTRL5	     (PCIE_PDI_BASE + (0x26 << 1))
#define	PCIE_PHY_PLL_CTRL6	     (PCIE_PDI_BASE + (0x27 << 1))
#define	PCIE_PHY_PLL_CTRL7	     (PCIE_PDI_BASE + (0x28 << 1))
#define	PCIE_PHY_PLL_A_CTRL1	 (PCIE_PDI_BASE + (0x29 << 1))
#define	PCIE_PHY_PLL_A_CTRL2	 (PCIE_PDI_BASE + (0x2A << 1))
#define	PCIE_PHY_PLL_A_CTRL3	 (PCIE_PDI_BASE + (0x2B << 1))
#define	PCIE_PHY_PLL_STATUS      (PCIE_PDI_BASE + (0x2C << 1))
#define PCIE_PHY_TX1_MOD1     (PCIE_PDI_BASE + (0x35 << 1))
#define PCIE_PHY_TX1_MOD2     (PCIE_PDI_BASE + (0x36 << 1))
#define PCIE_PHY_TX1_MOD3     (PCIE_PDI_BASE + (0x37 << 1))
#define PCIE_PHY_TX2_MOD1     (PCIE_PDI_BASE + (0x3D << 1))
#define PCIE_PHY_TX2_MOD2     (PCIE_PDI_BASE + (0x3E << 1))
#define PCIE_PHY_TX2_MOD3     (PCIE_PDI_BASE + (0x3F << 1))


    typedef unsigned short		UINT16;

    if (!PCIE_PLL_AS_GLP) {
        /* PLL Setting */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL1, 0x120e, 0xFFFF);
    } else {
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL1, 0x121e, 0xFFFF);
    }

    /* increase the bias reference voltage */
    IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL2, 0x39D7, 0xFFFF);
    IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL3, 0x0900, 0xFFFF);

    /* Endcnt */
    IFX_PCIE_PHY_REG(PCIE_PHY_RX1_EI, 0x0004, 0xFFFF);
    IFX_PCIE_PHY_REG(PCIE_PHY_RX1_A_CTRL, 0x6803, 0xFFFF);

    /* force */
    IFX_PCIE_PHY_REG(PCIE_PHY_TX1_CTRL1, 0x0008, 0x0008);

    /* predrv_ser_en */
    IFX_PCIE_PHY_REG(PCIE_PHY_TX1_A_CTRL2, 0x0706, 0xFFFF);

    /* ctrl_lim */
    IFX_PCIE_PHY_REG(PCIE_PHY_TX1_CTRL3, 0x1FFF, 0xFFFF);

    /* ctrl */
    IFX_PCIE_PHY_REG(PCIE_PHY_TX1_A_CTRL1, 0x0800, 0xFF00);

    /* predrv_ser_en */
    IFX_PCIE_PHY_REG(PCIE_PHY_TX2_A_CTRL2, 0x4702, 0x7F00);

    /* RTERM*/
    IFX_PCIE_PHY_REG(PCIE_PHY_TX1_CTRL2, 0x2e00, 0xFFFF);


    if (!PCIE_PLL_AS_GLP) {
        /* en_ext_mmd_div_ratio */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL3, 0x0000, 0x0002);

        /* ext_mmd_div_ratio*/
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL3, 0x0000, 0x0070);

        /* pll_ensdm */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL2, 0x0200, 0x0200);

        /* en_const_sdm */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL2, 0x0100, 0x0100);

        /* mmd */
        if (!PCIE_PLL_MMD_TUNE) {
            IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL3, 0x2000, 0xe000);
        } else {
            IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL3, 0x0000, 0xe000);
        }		

        /* lf_mode */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL2, 0x0000, 0x4000);

        /* const_sdm */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL1, 0x38e4, 0xFFFF);

        /* const sdm */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL2, 0x00ee, 0x00FF);

        /* pllmod */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL7, 0x0002, 0xFFFF);
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL6, 0x3a04, 0xFFFF);
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL5, 0xfae3, 0xFFFF);
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_CTRL4, 0x1b72, 0xFFFF);    
    }
    if (PCIE_PLL_AS_GLP_LB) {
        /* low bandwidth settings,2.5Ghz */
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL1, 0x0200, 0xFFFF);
        IFX_PCIE_PHY_REG(PCIE_PHY_PLL_A_CTRL3, 0x3900, 0xFFFF);
    }

    /* improved 100MHz clock output  */
    IFX_PCIE_PHY_REG(PCIE_PHY_TX2_CTRL2, 0x3096, 0xFFFF);
    IFX_PCIE_PHY_REG(PCIE_PHY_TX2_A_CTRL2, 0x4707, 0xFFFF); 

    /* reduced CDR BW to avoid glitches */
    IFX_PCIE_PHY_REG(PCIE_PHY_RX1_CDR, 0x02F0, 0xFFFF);     

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcie_phy_en(void) {
#define BSP_PMU_PWDCR1                  ((volatile u32*)(BSP_PMU_BASE_ADDR + 0x0024))
#define BSP_PMU_PCIE_PHY                (1 << 0) 
    *BSP_PMU_PWDCR1 &= ~(BSP_PMU_PCIE_PHY);   
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcie_phy_dis(void) {
#define BSP_PMU_PWDCR1                  ((volatile u32*)(BSP_PMU_BASE_ADDR + 0x0024))
#define BSP_PMU_PCIE_PHY                (1 << 0) 
    *BSP_PMU_PWDCR1 |= (BSP_PMU_PCIE_PHY);  
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void pcie_cdr_toggle_offset_mode(void) {
    u32 k;
#define PCIE_PDI_BASE           (0xBF106800)
#define PCIE_PHY_RX1_CDR         (PCIE_PDI_BASE + (0x52 << 1))
#define PCIE_PHY_RX1_CTRL1       (PCIE_PDI_BASE + (0x50 << 1))

    #ifdef DEBUG_PCIE_UBOOT_FIX 
    asc_puts("inside CDR toggle\n");
    #endif
    IFX_PCIE_PHY_REG(PCIE_PHY_RX1_CDR, 0x0000, 0x00FF);     
    for (k=0; k<1000; k++) {
    #ifdef DEBUG_PCIE_UBOOT_FIX 
        asc_puts("K is :"); print_u32(k); asc_putc('\n');
    #endif
        IFX_PCIE_PHY_REG(PCIE_PHY_RX1_CTRL1, 0x0078, 0x00F8);
        IFX_PCIE_PHY_REG(PCIE_PHY_RX1_CTRL1, 0x00F8, 0x00F8);
    }
    IFX_PCIE_PHY_REG(PCIE_PHY_RX1_CTRL1, 0x0000, 0x00F8);

}

/*---------------------------------------------------- */
// Main routine for the Fix
/*---------------------------------------------------- */

void pcie_uboot_fix(void) {
    u8 dcdc_default;  
    dcdc_default =REG8(0xbf106a0b);
    // Take the PCIe controller, PHY out of reset
    pciercu();
    // Download the PHY profiles (seems needed)
    pcie_pdi_36mode_configuration();
    // enable the PHY;
    pcie_phy_en();
    // increase the voltage from 1v0 to 1v2
    setv_1v0_to_1v2();
    // toggle CDR using offset calibration mode
    pcie_cdr_toggle_offset_mode();
    // decrease the voltage from 1v2 to 1v0
    setv_1v2_to_1v0();
    // set back to default DC-DC value
    setv(dcdc_default);
    // disable the PCIe PHY
    pcie_phy_dis();
}

#endif

#if defined(GLP_UBOOT_FIX) && defined(PCIE_UBOOT_FIX) 
void glp_pcie_uboot_fix(void) {
    u8 dcdc_default;
    u32 rst, pmu;
    dcdc_default =REG8(0xbf106a0b);
    // Take the PCIe controller, PHY out of reset
    pciercu();
    // Download the PHY profiles (seems needed)
    pcie_pdi_36mode_configuration();
    //switch on the DSL Macro
    pmu = dsl_on();
    rst = dfe_reset();
    GlpDeassertReset();
    // Download the PHY profiles (seems needed)
    GlpMacroPLLCfg();
    GLPMacroCfg();
    // enable the PHY;
    GlpEn();
    pcie_phy_en();
    // increase the voltage from 1v0 to 1v2
    setv_1v0_to_1v2();
    // toggle CDR using offset calibration mode
    pcie_cdr_toggle_offset_mode();
    glp_cdr_toggle_offset_mode();
    // decrease the voltage from 1v2 to 1v0
    setv_1v2_to_1v0();
    // set back to default DC-DC value
    setv(dcdc_default);
    // disable the PCIe PHY
    pcie_phy_dis();
    GlpDis();
    REG32(PMU_PWDCR) = pmu;
    REG32(RST_REQ) = rst;

}
#endif

u8 mode;
u32 ddrsize,chipid;

/* Bootstrap modules */
//#include "ssc.h"
//#include "sflash.h"
//#include "nand.h"
//#include "test.h"
//#include "eeprom.h"
//#include "iccp.h"

//;boot_data bootrom;
//#define DEBUGMODE 1         // debug mode will display more info of auto-tuning result

struct tune_status {
    volatile unsigned int REG01;
    volatile unsigned int REG02;
    volatile unsigned int REG03;
    volatile unsigned int REG04;
    volatile unsigned int STATUS;
};

#ifdef ARX_CHIP // ARX CHIP
#define READMIN 0
#define READMAX 0x3f
#define READMIN_Q 0x1
#define READMAX_Q 0x20
#define DQSOUTSHIFT 0x68
#define WRITEDQS_Q 0x3e
#define WRITEMIN 0x28
#define WRITEMAX 0x67
#define MC_START 0xbf801030
#define REG01   0xBE1A7F10
#define REG02   0xBE1A7F14
#define REG03   0xBE1A7F18
#define REG04   0xBE1A7F1C
#define STATUS  0xBE1A7F20
#endif

#ifdef DANUBE_CHIP // DANUBE CHIP
#define READMIN 0
#define READMAX 0x3f
#define READMIN_Q 0x1
#define READMAX_Q 0x20
#define DQSOUTSHIFT 0x64
#define WRITEDQS_Q 0x3e
#define WRITEMIN 0x28
#define WRITEMAX 0x67
#define MC_START 0xbf801030
#define REG01   0xBE1A5F10
#define REG02   0xBE1A5F14
#define REG03   0xBE1A5F18
#define REG04   0xBE1A5F1C
#define STATUS  0xBE1A5F20
#endif


#ifdef VRX_CHIP // VRX CHIP
#define READMIN 0
#define READMAX 0x3f
#define READMIN_Q 0x15
#define READMAX_Q 0x2b
#define WRITEDQS_Q 0x55
#define WRITEMIN 0x40
#define WRITEMAX 0x7f
/*--- #define REG01   0xBE22FF10 ---*/
/*--- #define REG02   0xBE22FF14 ---*/
/*--- #define REG03   0xBE22FF18 ---*/
/*--- #define REG04   0xBE22FF1C ---*/
/*--- #define STATUS  0xBE22FF20 ---*/
#endif

/* VRX Memory controller register for data-eye tuning */
/*--- #define MC_START     0xbf401070 ---*/
/*--- #define MC_RD_SLICE0    0xBF401270 ---*/
/*--- #define MC_RD_SLICE1    0xBF401280 ---*/
/*--- #define MC_WR_SLICE0    0xBF4012B0 ---*/
/*--- #define MC_WR_SLICE1    0xBF4012C0 ---*/
/*--- #define MC_DLL_SLICE0   0xBF4012F0 ---*/
/*--- #define MC_DLL_SLICE1   0xBF401300 ---*/

/* ARX & Danube Memory controller register for data-eye tuning */
#define MC_STAT  0xBF800070     // DLL lock status
#define MC_DC15	 0xBF8010F0     // WRITE DQS
#define MC_DC21	 0xBF801150     // Data Slice 0
#define MC_DC22	 0xBF801160     // Data Slice 1
#define MC_DC24	 0xBF801180     // DQS Out Shift

// Declare a reference to the global pointer
extern unsigned int _gp;

//extern void cache_enable();
//extern u32 dma_memcopy_test();

#ifdef ARX_CHIP
/******************************************************************************
 * Local routines
 ******************************************************************************/

#define DFE_BASE_ADDR         0xBE116000
#define mei_dbg_deco_c        (DFE_BASE_ADDR + 0x00000030)
#define mei_fr_arcint_c       (DFE_BASE_ADDR + 0x0000001C)
#define mei_dbg_master_c      (DFE_BASE_ADDR + 0x0000003C)
#define mei_dbg_waddr_c       (DFE_BASE_ADDR + 0x00000024)
#define mei_dbg_raddr_c       (DFE_BASE_ADDR + 0x00000028)
#define mei_dbg_data_c        (DFE_BASE_ADDR + 0x0000002C)

#define ADSL_BASE 0x20000
#define CRI_BASE          ADSL_BASE + 0x11F00
#define CRI_CCR0          CRI_BASE + 0x00
#define CRI_CCR1          CRI_BASE + 0x01*4
#define CRI_UPDCTL        CRI_BASE + 0x0D*4
#define CRI_EVENT0        CRI_BASE + 0x10*4
#define CRI_EVENT1        CRI_BASE + 0x11*4
#define CRI_EVENT2        CRI_BASE + 0x12*4
//#define REG32(addr)		   *((volatile u32 *)(addr))
// Register Definitions
#define aux_access 0x0
#define dmp_access 0x1 // or 0x2
#define core_access 0x3

#define iri_i_enable	0x32000
#define sty_smode	0x3c004

#define afe_tcr_0	0x3c0dc
#define afe_addr_addr	0x3c0e8
#define afe_rdata_addr	0x3c0ec
#define afe_wdata_addr	0x3c0f0
#define afe_config	0x3c0f4
#define afe_serial_cfg	0x3c0fc


u32 mei = 0x1;
u32 jtag = 0x0;
u32 dmp_core_access = 0x2;

void mei_master(u32 mode){
  REG32(mei_dbg_master_c) = mode; // MEI as the master
};

void poll_status(void){
  while( (REG32(mei_fr_arcint_c) & 0x20) != 0x20 ){};
};

void mei_dmp_acc(void){
  REG32(mei_dbg_deco_c) = dmp_access;
};

u32 ReadARCmem(u32 addr){
  u32 data;
  mei_master(mei);
  mei_dmp_acc();
  REG32(mei_dbg_raddr_c) = addr;
  poll_status();
  data = REG32(mei_dbg_data_c);
  mei_master(jtag);
  return data;
};

void WriteARCmem(u32 addr, u32 data){
  mei_master(mei);
  mei_dmp_acc();
  REG32(mei_dbg_waddr_c) = addr;
  REG32(mei_dbg_data_c) = data;
  poll_status();
  mei_master(jtag);
};

u32 afe_reg_read(u32 addr) {
	WriteARCmem(CRI_EVENT2,0x20);
	WriteARCmem(afe_addr_addr,addr);
	WriteARCmem(afe_rdata_addr,0x0);
	while((ReadARCmem(CRI_EVENT2)&0x20)!=0x20);
	return(ReadARCmem(afe_rdata_addr));
}

u16 afe_reg_write(u32 addr,u32 data) {
	WriteARCmem(afe_addr_addr,addr);
	WriteARCmem(afe_wdata_addr,data);
	while((ReadARCmem(CRI_EVENT2)&0x20)!=0x20);
	return 0;
}

u16 enable_afe() {	
	u32	read_data,i;

	read_data = REG32(0xbf10201c);
	REG32(0xbf10201c) = read_data & 0xffff7dbe;
	//asc_puts("Enabling AFE....\n");
	/* Start the clock */
	WriteARCmem(CRI_UPDCTL, 0x08);
	WriteARCmem(CRI_CCR0, 0x14);
	WriteARCmem(CRI_CCR1, 0x500); 
	WriteARCmem(afe_config,0x01c8); 
	WriteARCmem(afe_serial_cfg,0x16); // (DANUBE_PCI_CFG_BASE+(1<<addrline))AFE serial interface clock & data latch edge
	WriteARCmem(afe_tcr_0,0x2);
	//Take afe out of reset
	WriteARCmem(afe_config,0x0c0); 
	WriteARCmem(iri_i_enable,0x0101); 
	WriteARCmem(sty_smode,0x01980); 
	for(i=0;i<0x100;i++);
	afe_reg_write(0x4c,0x3);
	
	return(0);

}
#endif


#define TESTADDR    0x80100000
#define TESTADDR_UC 0xA0000000
#define CHECK_DQ_LINE_FAIL 0

#if CHECK_DQ_LINE_FAIL

void clear_error(u8* data) {
    u8 i;

    for(i=0;i<16;i++)
        data[i] =0;
}

u16 check_data_bit_fail(u32 d1, u32 d2, u8* bit) {
    u8 i;

    for(i=0;i<16;i++) {
        if((((u16)d1) & ~(1<<i))!=(((u16)d2) & ~(1<<i)))
            bit[i]=1;
        if((((u16)(d1>>16)) & ~(1<<i))!=(((u16)(d2>>16)) & ~(1<<i)))
            bit[i]=1;
    }
    return(0);
}
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 d_pattern[8];
u16 w_pattern[4];
u8  b_pattern[4];

void init_pattern(void) {
    b_pattern[0]=0x55;
    b_pattern[1]=0x00;
    b_pattern[2]=0xFE;
    b_pattern[3]=0x01;

    w_pattern[0]=0x5555;
    w_pattern[1]=0xFFFF;
    w_pattern[2]=0x8000;
    w_pattern[3]=0x7FFF;

    d_pattern[0]=0x5555aaaa;
    d_pattern[1]=0xFFFF0000;
    d_pattern[2]=0x80000001;
    d_pattern[3]=0x7FFFFFFE;
    d_pattern[4]=0x12345678;
    d_pattern[5]=0x9ABCDEF0;
    d_pattern[6]=0xC3C3C3C3;
    d_pattern[7]=0xFFFFFFFF;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
u32 sdramtest(u8 masktype, u8 mode) {
    u32 j,k,l;
    u32 x;
    u32 mask,pattern;
    u16 wmask;
    u8 bmask;
    //u8  dq_error[16];


    switch (masktype) {
        case 0:
            mask =0x00ff00ff;
            break;
        case 1:
            mask = 0xff00ff00;
            break;
        default:
            mask = 0xffffffff;
            break;
    }

    wmask =(u16) mask;
    bmask = (u8) mask;

// Test# 1 32bit short Uncache Access

    for(j=0;j<8;j++) {
        for(k=0;k<0x20;k=k+4) {
            l=j;
            REG32(TESTADDR_UC+(j<<16)+k)=d_pattern[l];
            REG32(TESTADDR_UC+((j+16)<<16)+k)=~d_pattern[l];
        }
    }
    for(j=0;j<8;j++) {
        for(k=0;k<0x20;k=k+4) {
            l=j;
            x = REG32(TESTADDR_UC+(j<<16)+k);
            if((x&mask)!=(d_pattern[l]&mask))
                return(1);
            x = REG32(TESTADDR_UC+((j+16)<<16)+k);
            if((x&mask)!=((~d_pattern[l])&mask))
                return(1);
        }
    }

    if(mode != 1) { // Normal mode 1: Quick test
        // Test# 2 16bit Uncache Access
        for(j=0;j<4;j++) {
            for(k=0;k<0x40;k=k+2) {
                l=j;
                REG16(TESTADDR_UC+(j<<16)+k)=w_pattern[l];
                REG16(TESTADDR_UC+((j+16)<<16)+k)=~w_pattern[l];
            }
        }
        for(j=0;j<4;j++) {
            for(k=0;k<0x40;k=k+2) {
                l=j;
                x = REG16(TESTADDR_UC+(j<<16)+k);
                if((x&wmask)!=(w_pattern[l]&wmask))
                    return(1);
                x = REG16(TESTADDR_UC+((j+16)<<16)+k);
                if((x&wmask)!=((~w_pattern[l])&wmask))
                    return(1);
            }
        }

        // Test# 3 8bit Uncache Access
        for(j=0;j<4;j++) {
            for(k=0;k<0x80;k=k+1) {
                l=j;
                REG8(TESTADDR_UC+(j<<16)+k)=b_pattern[l];
                REG8(TESTADDR_UC+((j+16)<<16)+k)=~b_pattern[l];
            }
        }
        for(j=0;j<4;j++) {
            for(k=0;k<0x80;k=k+1) {
                l=j;
                x = REG8(TESTADDR_UC+(j<<16)+k);
                if((x&bmask)!=(b_pattern[l]&bmask))
                    return(1);
                x = REG8(TESTADDR_UC+((j+16)<<16)+k);
                if((x&bmask)!=((~b_pattern[l])&bmask))
                    return(1);
            }
        }

        // Test# 4 32bit Cache Access Random Pattern (short)
        for(j=0;j<8;j++) {
            for(k=0;k<0x100;k=k+4) {
                l=(j+(k>>2))%8;
                REG32(TESTADDR+(j<<16)+k)=d_pattern[l];
                REG32(TESTADDR+((j+16)<<16)+k)=~d_pattern[l];
            }
        }
        for(j=0;j<8;j++) {
            for(k=0;k<0x100;k=k+4) {
                l=(j+(k>>2))%8;
                x = REG32(TESTADDR+(j<<16)+k);
                if((x&mask)!=(d_pattern[l]&mask))
                    return(1);
                x = REG32(TESTADDR+((j+16)<<16)+k);
                if((x&mask)!=((~d_pattern[l])&mask))
                    return(1);
            }
        }

        // Test# 5 32bit Cache Access Checker Pattern (short)
        pattern=0x55555555;
        for(j=0;j<8;j++) {
            for(k=0;k<0x400;k=k+4) {
                REG32(TESTADDR+(j<<16)+k)=pattern;
                REG32(TESTADDR+((j+16)<<16)+k)=~pattern;
            }
        }
        for(j=0;j<8;j++) {
            for(k=0;k<0x400;k=k+4) {
                x = REG32(TESTADDR+(j<<16)+k);
                if((x&mask)!=(pattern&mask))
                    return(1);
                x = REG32(TESTADDR+((j+16)<<16)+k);
                if((x&mask)!=((~pattern)&mask))
                    return(1);
            }
        }

        // Test# 6 32bit Cache Access Moving 0 & 1 Pattern
        for(j=0;j<8;j++) {
            pattern=0x10001;
            for(k=0;k<0x400;k=k+4) {
                REG32(TESTADDR+(j<<16)+k)=pattern;
                REG32(TESTADDR+((j+16)<<16)+k)=~pattern;
                pattern=pattern<<1;
                if(pattern==0) pattern=0x10001;
            }
        }
        for(j=0;j<8;j++) {
            pattern=0x10001;
            for(k=0;k<0x400;k=k+4) {
                x = REG32(TESTADDR+(j<<16)+k);
                if((x&mask)!=(pattern&mask))
                    return(1);
                x = REG32(TESTADDR+((j+16)<<16)+k);
                if((x&mask)!=((~pattern)&mask))
                    return(1);
                pattern=pattern<<1;
                if(pattern==0) pattern=0x10001;
            }
        }

        // Test# 7 32bit Cache Access Random Pattern (long)
        for(j=0;j<8;j++) {
            for(k=0;k<0x4000;k=k+4) {
                l=(j+(k>>2)+2)%8;
                REG32(TESTADDR+(j<<16)+k)=d_pattern[l];
                REG32(TESTADDR+((j+16)<<16)+k)=~d_pattern[l];
            }
        }
        for(j=0;j<8;j++) {
            for(k=0;k<0x4000;k=k+4) {
                l=(j+(k>>2)+2)%8;
                x = REG32(TESTADDR+(j<<16)+k);
                if((x&mask)!=(d_pattern[l]&mask))
                    return(1);
                x = REG32(TESTADDR+((j+16)<<16)+k);
                if((x&mask)!=((~d_pattern[l])&mask))
                    return(1);
            }
        }
    }

    return(0);
}

/******************************************************************************
 * Global routines
 ******************************************************************************/
void tune_ddr(void) {

	u32 min_l, max_l, max_u, min_u;
	u32 write_l, read_l, read_u;
    u32 readq_l, readq_u;
	u32 l,u,k,i,j;
	u16 pass=0;
    u32 freq;
	u8 test_l[128], test_u[128];

    volatile struct ddr_ctl_register  *DDR_Ctrl = (struct ddr_ctl_register *)UNCACHED(DDR_CTL_BASE);
    struct tune_status *tune_Status = (struct tune_status *)0xBE22FF10;

#ifdef VRX_CHIP
    u32 write_u;
#endif

	ddrsize=0x20000000;
	for(k=0;k<128;k++) {
        test_l[k]=0;
        test_u[k]=0;
    }
	//cache_enable();

	chipid = REG32(0xbf107344);

    REG32(0xbe100b1c) &= ~(1<<3);
    REG32(0xbe100b20) &= ~(1<<3);

#ifdef	ARX_CHIP
	enable_afe();
#endif

    freq = asc_init();
    led_init();


// GLP, PCIE uboot fix

#if defined(PCIE_UBOOT_FIX) || defined(GLP_UBOOT_FIX) 
   asc_puts("<fix pcie II>\n");
#endif

#if defined(PCIE_UBOOT_FIX) && defined(GLP_UBOOT_FIX) 
   glp_pcie_uboot_fix();
#else
 #if defined(PCIE_UBOOT_FIX)
    pcie_uboot_fix();
 #else
  #if defined(GLP_UBOOT_FIX)
   glp_uboot_fix();
  #endif
 #endif
#endif
    final_setup_dcdc();

	/*--- asc_puts("DDR Access auto data-eye tuning Rev 0.1a\n"); ---*/
#if 0 // Chip ID detection not required
    switch(chipid & 0x0fffffff) {
		case 0x0016d083 :
			 asc_puts("ARX 168 chip found\n");
			 if((fpiclock & 0x18) != 0 )
			 {
			 	  asc_puts("CGU_SYS setting not supported by ARX188, Exit!!!\n");
			 	  goto end;
			 }
			 break;
		case 0x0016c083 :
			 asc_puts("ARX188 chip found\n");
			 break;
		case 0x00171083 :
			 asc_puts("GRX168 chip found\n");
			 break;
		case 0x00170083 :
			 asc_puts("GRX188 chip found\n");
			 break;
	    default:
			 asc_puts("XRX1xx chip found\n");
			 break;
	}
#endif
#ifdef VRX_CHIP
	ddrsize = ddrsize >>  ( DDR_Ctrl->CCR11 & 0x7) ;        // Row Address; 0=14, 1=13, 2=12, 3=11, 4=10
	ddrsize = ddrsize >> (( DDR_Ctrl->CCR11 >> 24) & 0x7) ; // Col Address; 0=12, 1=11, 2=10, 3=9, 4=8;
	ddrsize = ddrsize >> ((~DDR_Ctrl->CCR03) & 0x1) ;       // Bank Address;
	switch ((DDR_Ctrl->CCR08 >> 24) & 0x3) {
		   case 1:
		   		k=0;
		   		break;
   		   case 3:
   		   		k=1;
   		   		break;
   		   default:
   		        asc_puts("Chip select selection not define correctly, EXIT\n");
   		        goto end;
   		        break;
	}
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
	ddrsize = ddrsize >> (((REG32(0xBF801130)>>8) & 0x7)-2) ;
	ddrsize = ddrsize >> ((REG32(0xBF801140)) & 0x7) ;
	switch ((REG32(0xBF8010F0)>>8) & 0xf) {
		   case 1:
		   		k=0;
		   		break;
   		   case 3:
   		   		k=1;
   		   		break;
           case 0xf:
           		k=2;
           		break;
   		   default:
   		        asc_puts("Chip select selection not define correctly, EXIT\n");
   		        goto end;
   		        break;
	}
#endif
	ddrsize = ddrsize << k;
	//print_u32(ddrsize); asc_putc('\n');
#if 0
	testch=asc_getc();
	if(testch=='~') mode =2;
	else if (testch=='*') {mode =1; asc_puts("Debug mode tunning started\n");}
	else if (testch=='&') {mode =1;
		 	asc_puts("Debug mode tunning started with Class II\n");
			REG32(0xBF103020) |= (1<<21);
			REG32(0xBF103014) = 1;
		 }
	else mode =0;
#else
	 mode =0;
#endif

#if 0 // no need to determine clock speed.
    switch(fpiclock &0x19) {
            case 0x1 :
	            asc_puts("DDR set @ 111.1MHz\n");
                break;
            case 0x10:
	    		if(REG32(0xbf103008)==0x9800f25f)
				    asc_puts("DDR set @ 166.6MHz\n");
				else if(REG32(0xbf103008)==0x9d26f017)
				    asc_puts("DDR set @ 196.6Mhz\n");
				else
				{
					asc_puts("DDR set @ 221.2Mhz\n");
					REG32(0xBF103020) |= (1<<21);
					REG32(0xBF103014) = 1;
				}
				break;
	    	case 0x9:
	    	case 0x0:
        	/*115200 @83.3M, delta 0.000231*/
	            asc_puts("DDR set @ 166.6MHz\n");
                break;
	    	case 0x8:
        	/*115200 @83.3M, delta 0.000231*/
            	asc_puts("DDR set @ 250MHz\n");
				REG32(0xBF103020) |= (1<<21);
				REG32(0xBF103014) = 1;
                break;
    }
#endif
	/*--- asc_puts("DDR size from 0xa0000000 - 0x"); print_u32(0xa0000000+(ddrsize-1));asc_putc('\n'); ---*/
	//asc_puts("DDR DLL lock element = "); print_u32((REG32(0xbf801150)&0x7f));asc_putc('\n');

    if(tune_Status->STATUS == 0x0) {
	   asc_puts("Initial DDR setting for SDRAM test ");
       if(sdramtest(2,0)==0) {
           pass=1; 
           asc_puts("pass");
       }
       asc_puts("\n");
    }

	if(pass) {
		asc_puts("Initial DDR check ok...\n\n");
		tune_Status->STATUS = 0x1;
		/*--- goto start_uboot; ---*/
	} else {
		asc_puts("Initial DDR check failed!\n\n");
		if(tune_Status->STATUS != 0xff)
  		    asc_puts("Unknown command from u-boot\n");
		pass=0;
	}
	/*--- asc_puts("Start DDR tuning "); ---*/
	tune_Status->STATUS = 0x10;

    cur_state=1;
    asc_puts("[-]");

/*---------------------------------------------------------------------------------------*/
/*------------- Quick test to determine the inital readdqs for write tunning ------------*/
/*---------------------------------------------------------------------------------------*/

#if DEBUGMODE
    asc_puts("\n Start of initial quick test\n");
	for(k=0;k<128;k++) {
        test_l[k]=0;
        test_u[k]=0;
    }
#endif

	min_l = READMAX_Q;
	max_l = READMIN_Q;
	min_u = READMAX_Q;
	max_u = READMIN_Q;

#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    REG32(MC_DC24) = (REG32(MC_DC24) & (~((u32)0xff))) | DQSOUTSHIFT;        // Program for the fix DQS out shift
#endif
    for(j=0;j<15;j++) {
        DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
        /*--- Typically, this value is 3/4 of a clock cycle, 270°. ---*/ 
        /*--- Each increment of this field represents 1/128th of a clock cycle. ---*/
        DDR_Ctrl->MC_WR_SLICE0 = (DDR_Ctrl->MC_WR_SLICE0 & 0xff00ff) | ((WRITEDQS_Q+j)<<8); /*--- 85...[96]...100 ---*/
        DDR_Ctrl->MC_WR_SLICE1 = (DDR_Ctrl->MC_WR_SLICE1 & 0xff00ff) | ((WRITEDQS_Q+j)<<8); 
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (WRITEDQS_Q+j);
#endif
        for(k=READMIN_Q;k<READMAX_Q;k++) {
            DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
            /*--- Typically, this value is 1/4 of a clock cycle, 90°. ---*/ 
            /*--- Each increment of this field represents 1/128th of a clock cycle. ---*/
            DDR_Ctrl->MC_RD_SLICE0 = (DDR_Ctrl->MC_RD_SLICE0 & 0xff00ff) | k << 8;    /*--- 21...[32]...43 ---*/
            DDR_Ctrl->MC_RD_SLICE1 = (DDR_Ctrl->MC_RD_SLICE1 & 0xff00ff) | k << 8;
            DDR_Ctrl->MC_START = 0x1010100;
            while (((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) & (DDR_Ctrl->MC_DLL_SLICE1 & 0x1)) == 0);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
            REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | k | k<<0x8;
            REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | k<<0x8;
	        REG32(MC_START) = 0x00000100;
	        while((REG32(MC_STAT) & 0x8) != 0x8);
#endif
            print_state();
            for(i=0;i<0x200;i++);

            l=0; u=0;
            if(sdramtest(0,1)==0) {
                l=1;
                if(min_l > k) min_l = k;
                if(max_l < k) max_l = k;
            }
            print_state();
            if(sdramtest(1,1)==0) {
                u=1;
                if(min_u > k) min_u = k;
                if(max_u < k) max_u = k;
            }
            test_l[k]=l;
            test_u[k]=u;
        }
    }
    if( max_l > min_l) {
        readq_l = (min_l+max_l)>>1;
    } else {
        asc_puts("Error001: Could not determine a suitable read DQS delay for slice 0!\n");
        goto end;
    }
    if( max_u > min_u) {
        readq_u = (min_u+max_u)>>1;
    } else {
        asc_puts("Error002: Could not determine a suitable read DQS delay for slice 1!\n");
        goto end;
    }


/*---------------------------------------------------------------------------------------*/
/*------------------------ Start of Write Data Eye Tuning -------------------------------*/
/*---------------------------------------------------------------------------------------*/

#if DEBUGMODE
    asc_puts("\n Start of Write Data Eye Tuning\n");
	for(k=0;k<128;k++) {
        test_l[k]=0;
        test_u[k]=0;
    }
#endif

    min_l = WRITEMAX;
    max_l = WRITEMIN;
    min_u = WRITEMAX;
    max_u = WRITEMIN;

	for(k=0;k<0x1fff;k++);
    DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
    DDR_Ctrl->MC_RD_SLICE0 = (DDR_Ctrl->MC_RD_SLICE0 & 0xff00ff)| readq_l<<8;
    DDR_Ctrl->MC_RD_SLICE1 = (DDR_Ctrl->MC_RD_SLICE1 & 0xff00ff)| readq_u<<8;
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | readq_u | readq_u <<0x8;
    REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | readq_l<<0x8;
#endif
    /*--- detect minimum write delay: ---*/
    for(k=WRITEMIN;k<WRITEMAX;k++) {
#if DEBUGMODE
	    asc_puts("wmin="); print_u32(k); asc_putc('\n');
#endif
        DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
        /*--- Typically, this value is 3/4 of a clock cycle, 270°. ---*/ 
        /*--- Each increment of this field represents 1/128th of a clock cycle. ---*/
        DDR_Ctrl->MC_WR_SLICE0 = (DDR_Ctrl->MC_WR_SLICE0 & 0xff00ff)| k<<8; /*--- 64...[96]...127 ---*/
        DDR_Ctrl->MC_WR_SLICE1 = (DDR_Ctrl->MC_WR_SLICE1 & 0xff00ff)| k<<8;
        DDR_Ctrl->MC_START = 0x1010100;
        while(((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) & (DDR_Ctrl->MC_DLL_SLICE1 & 0x1))==0);

        print_state();
        for(i=0;i<0x2000;i++);

        l=0; u=0;
        if(sdramtest(0,0)==0) {
            l=1;
            if(min_l > k) min_l = k;
        }
        print_state();
        if(sdramtest(1,0)==0) {
            u=1;
            if(min_u > k) min_u = k;
        }
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (k);
        REG32(MC_START) = 0x00000100;
        while((REG32(MC_STAT) & 0x8) != 0x8);
        print_state();
        for(i=0;i<0x2000;i++);

        l=0;
        if(sdramtest(2,0)==0) {
            l=1;
            if(min_l > k) min_l = k;
        }
#endif
#if DEBUGMODE
        test_l[k]=l;
        test_u[k]=u;
#endif
        if((min_l != WRITEMAX) && (min_u != WRITEMAX))
            break; /*--- Minima erfolgreich ermittelt ---*/
    }

    /*--- detect maximum write delay: ---*/
    for(k=WRITEMAX-1;k>=WRITEMIN;k--) {
#if DEBUGMODE
	    asc_puts("wmax="); print_u32(k); asc_putc('\n');
#endif
        DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
        /*--- Typically, this value is 3/4 of a clock cycle, 270°. ---*/ 
        /*--- Each increment of this field represents 1/128th of a clock cycle. ---*/
        DDR_Ctrl->MC_WR_SLICE0 = (DDR_Ctrl->MC_WR_SLICE0 & 0xff00ff)| k<<8; /*--- 64...[96]...127 ---*/
        DDR_Ctrl->MC_WR_SLICE1 = (DDR_Ctrl->MC_WR_SLICE1 & 0xff00ff)| k<<8;
        DDR_Ctrl->MC_START = 0x1010100;
        while(((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) & (DDR_Ctrl->MC_DLL_SLICE1 & 0x1))==0);

        print_state();
        for(i=0;i<0x2000;i++);

        l=0; u=0;
        if(sdramtest(0,0)==0) {
            l=1;
            if(max_l < k) max_l = k;
        }
        print_state();
        if(sdramtest(1,0)==0) {
            u=1;
            if(max_u < k) max_u = k;
        }
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (k);
        REG32(MC_START) = 0x00000100;
        while((REG32(MC_STAT) & 0x8) != 0x8);
        print_state();
        for(i=0;i<0x2000;i++);

        l=0;
        if(sdramtest(2,0)==0) {
            l=1;
            if(max_l < k) max_l = k;
        }
#endif
#if DEBUGMODE
        test_l[k]=l;
        test_u[k]=u;
#endif
        if((max_l != WRITEMIN) && (max_u != WRITEMIN))
            break; /*--- Maxima erfolgreich ermittelt ---*/
    }


#if DEBUGMODE
	asc_puts("min_l="); print_u32(min_l); asc_putc('\n');
	asc_puts("min_u="); print_u32(min_u); asc_putc('\n');
	asc_puts("max_l="); print_u32(max_l); asc_putc('\n');
	asc_puts("max_u="); print_u32(max_u); asc_putc('\n');
#endif

#if DEBUGMODE
#ifdef VRX_CHIP
    asc_puts("\n Show slice 0 write setting\n");
    for(k=WRITEMIN; k< WRITEMAX+1; k++) {
        if(test_l[k]==0) 
            asc_putc('0');
        else 
            asc_putc('1');
        if(k%16 == 15) 
            asc_putc('\n');
        else 
            asc_putc(' ');
    }

    asc_puts("\n Show slice 1 write setting\n");
    for(k=WRITEMIN; k< WRITEMAX+1; k++) {
        if(test_u[k]==0) 
            asc_putc('0');
        else 
            asc_putc('1');
        if(k%16 == 15) 
            asc_putc('\n');
        else 
            asc_putc(' ');
    }
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    asc_puts("\n Show Write DQS setting\n");
    for(k=WRITEMIN; k< WRITEMAX+1; k++) {
        if(test_l[k]==0) 
            asc_putc('0');
        else 
            asc_putc('1');
        if(k%16 == 15) 
            asc_putc('\n');
        else 
            asc_putc(' ');
    }
#endif
#endif
    if( max_l > min_l) {
        write_l = (min_l+max_l)>>1;
    } else {
        asc_puts("Error003: Could not determine a suitable write DQS delay for slice 0 !\n");
        goto end;
    }
#ifdef VRX_CHIP
    if( max_u > min_u) {
        write_u = (min_u+max_u)>>1;
    } else {
        asc_puts("Error004: Could not determine a suitable write DQS delay for slice 1!\n");
        goto end;
    }
#endif

	tune_Status->STATUS = 0x11;


/*---------------------------------------------------------------------------------------*/
/*------------------------ Start of Read Data Eye Tuning --------------------------------*/
/*---------------------------------------------------------------------------------------*/

#if DEBUGMODE
	for(k=0;k<128;k++) {
        test_l[k]=0;
        test_u[k]=0;
    }
#endif
	min_l = READMAX;
	max_l = READMIN;
	min_u = READMAX;
	max_u = READMIN;

    DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
    DDR_Ctrl->MC_WR_SLICE0 = (DDR_Ctrl->MC_WR_SLICE0 & 0xff00ff) | write_l<<8;
    DDR_Ctrl->MC_WR_SLICE1 = (DDR_Ctrl->MC_WR_SLICE1 & 0xff00ff) | write_u<<8;
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (write_l);
#endif

    /*--- detect minimum read delay: ---*/
    for(k=READMIN;k<READMAX;k++) {
#if DEBUGMODE
	    asc_puts("rmin="); print_u32(k); asc_putc('\n');
#endif
        DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
        /*--- Typically, this value is 1/4 of a clock cycle, 90°. ---*/ 
        /*--- Each increment of this field represents 1/128th of a clock cycle. ---*/
        DDR_Ctrl->MC_RD_SLICE0 = (DDR_Ctrl->MC_RD_SLICE0 & 0xff00ff) | k<<8; /*--- 0...[32]...63 ---*/
        DDR_Ctrl->MC_RD_SLICE1 = (DDR_Ctrl->MC_RD_SLICE1 & 0xff00ff) | k<<8;
        DDR_Ctrl->MC_START = 0x1010100;
        while(((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) & (DDR_Ctrl->MC_DLL_SLICE1 & 0x1))==0);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | k | k<<0x8;
        REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | k<<0x8;
        REG32(MC_START) = 0x00000100;
        while((REG32(MC_STAT) & 0x8) != 0x8);
#endif
        print_state();
        for(i=0;i<0x2000;i++);

        l=0; u=0;
        if(sdramtest(0,0)==0) {
            l=1;
            if(min_l > k) min_l = k;
        }
        print_state();
        if(sdramtest(1,0)==0) {
            u=1;
            if(min_u > k) min_u = k;
        }
#if DEBUGMODE
        test_l[k]=l;
        test_u[k]=u;
#endif
        if((min_l != READMAX) && (min_u != READMAX))
            break; /*--- Minima erfolgreich ermittelt ---*/
    }

    /*--- detect maximum read delay: ---*/
    for(k=READMAX-1;k>=READMIN;k--) {
#if DEBUGMODE
	    asc_puts("rmax="); print_u32(k); asc_putc('\n');
#endif
        DDR_Ctrl->MC_START = 0;
#ifdef  VRX_CHIP
        /*--- Typically, this value is 1/4 of a clock cycle, 90°. ---*/ 
        /*--- Each increment of this field represents 1/128th of a clock cycle. ---*/
        DDR_Ctrl->MC_RD_SLICE0 = (DDR_Ctrl->MC_RD_SLICE0 & 0xff00ff) | k<<8; /*--- 0...[32]...63 ---*/
        DDR_Ctrl->MC_RD_SLICE1 = (DDR_Ctrl->MC_RD_SLICE1 & 0xff00ff) | k<<8;
        DDR_Ctrl->MC_START = 0x1010100;
        while(((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) & (DDR_Ctrl->MC_DLL_SLICE1 & 0x1)) == 0);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | k | k<<0x8;
        REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | k<<0x8;
        REG32(MC_START) = 0x00000100;
        while((REG32(MC_STAT) & 0x8) != 0x8);
#endif
        print_state();
        for(i=0;i<0x2000;i++);

        l=0; u=0;
        if(sdramtest(0,0)==0) {
            l=1;
            if(max_l < k) max_l = k;
        }
        print_state();
        if(sdramtest(1,0)==0) {
            u=1;
            if(max_u < k) max_u = k;
        }
#if DEBUGMODE
        test_l[k]=l;
        test_u[k]=u;
#endif
        if((max_l != READMIN) && (max_u != READMIN))
            break; /*--- Maxima erfolgreich ermittelt ---*/
    }

#if DEBUGMODE
	asc_puts("min_l="); print_u32(min_l); asc_putc('\n');
	asc_puts("min_u="); print_u32(min_u); asc_putc('\n');
	asc_puts("max_l="); print_u32(max_l); asc_putc('\n');
	asc_puts("max_u="); print_u32(max_u); asc_putc('\n');
#endif

#if DEBUGMODE
    asc_puts("\n Show slice 0 read setting\n");
    for(k=READMIN; k< READMAX+1; k++) {
        if(test_l[k]==0) 
            asc_putc('0');
        else 
            asc_putc('1');
        if(k%16 == 15) 
            asc_putc('\n');
        else 
            asc_putc(' ');
    }

    asc_puts("\n Show slice 1 read setting\n");
    for(k=READMIN; k< READMAX+1; k++) {
        if(test_u[k]==0) 
            asc_putc('0');
        else 
            asc_putc('1');
        if(k%16 == 15) 
            asc_putc('\n');
        else 
            asc_putc(' ');
    }
#endif
    if( max_l > min_l) {
        read_l = (min_l+max_l)>>1;
    } else {
        asc_puts("Error005: Could not determine a suitable read DQS delay for slice 0 !\n");
        goto end;
    }
    if( max_u > min_u) {
        read_u = (min_u+max_u)>>1;
    } else {
        asc_puts("Error006: Could not determine a suitable read DQS delay for slice 1!\n");
        goto end;
    }
	tune_Status->STATUS = 0x12;
    print_state();
/*------------------------- End of Read Data Eye Tuning ---------------------------------*/
/*---------------------------------------------------------------------------------------*/

    DDR_Ctrl->MC_START = 0;
#ifdef VRX_CHIP
	/*--- asc_puts("\nRead DQS Delay Slice0     :"); print_u32(read_l); asc_putc('\n'); ---*/
	/*--- asc_puts("Read DQS Delay Slice1     :"); print_u32(read_u); asc_putc('\n'); ---*/
	/*--- asc_puts("Write DQS Delay Slice0    :"); print_u32(write_l); asc_putc('\n'); ---*/
	/*--- asc_puts("Write DQS Delay Slice1    :"); print_u32(write_u); asc_putc('\n'); ---*/
    DDR_Ctrl->MC_RD_SLICE0 = (DDR_Ctrl->MC_RD_SLICE0 & 0xff00ff) | read_l<<8;
    DDR_Ctrl->MC_RD_SLICE1 = (DDR_Ctrl->MC_RD_SLICE1 & 0xff00ff) | read_u<<8;
    DDR_Ctrl->MC_START = 0x1010100;
    i = 0x1000;
    mdelay(10);
    while((((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) & (DDR_Ctrl->MC_DLL_SLICE1 & 0x1)) == 0) && i) {
#if DEBUGMODE
        if((i-1)%0x1000 > 0x1000-4) {
	        print_u32(i); asc_putc('\n');
        }
#endif
        i--;
    }
    if(i == 0) { 
        /*--- => nach ca. 12-sekündigem time-out: ---*/
        if(((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) | (DDR_Ctrl->MC_DLL_SLICE1 & 0x1)) == 0)
	        asc_puts("\nWarning - time out: DLLs for Slices 0 and 1 have not locked\n"); 
        else if((DDR_Ctrl->MC_DLL_SLICE0 & 0x1) == 0)
	        asc_puts("\nWarning - time out: DLL for Slice 0 has not locked\n"); 
        else
	        asc_puts("\nWarning - time out: DLL for Slice 1 has not locked\n"); 
    }
    /*--- XXX DEBUG XXX ---*/
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
/* TODO print*/
	asc_puts("\nRead DQS Delay Slice0     :"); print_u32(read_l); asc_putc('\n');
	asc_puts("Read DQS Delay Slice1     :"); print_u32(read_u); asc_putc('\n');
	asc_puts("Write DQS Setting         :"); print_u32(write_l); asc_putc('\n');
	asc_puts("Fix DQS Out Shift         :"); print_u32(DQSOUTSHIFT); asc_putc('\n');
    REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | read_u | read_u<<0x8;
    REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | read_l<<0x8;
    REG32(MC_START) = 0x00000100;
    while((REG32(MC_STAT) & 0x8) != 0x8);
#endif
    for(i=0;i<0x2000;i++);
    goto store_para;
end:
	//TODO: need to decide what happen if tunning fail.....
	tune_Status->STATUS = 0x1f;
	while(1);
	//asc_getc();
    
store_para:
#ifdef VRX_CHIP
	tune_Status->REG01 = DDR_Ctrl->MC_RD_SLICE0;
	tune_Status->REG02 = DDR_Ctrl->MC_RD_SLICE1;
	tune_Status->REG03 = DDR_Ctrl->MC_WR_SLICE0;
	tune_Status->REG04 = DDR_Ctrl->MC_WR_SLICE1;
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
	REG32(REG01) = REG32(MC_DC15);
	REG32(REG02) = REG32(MC_DC21);
	REG32(REG03) = REG32(MC_DC22);
	REG32(REG04) = REG32(MC_DC24);
#endif
	tune_Status->STATUS = 0x2;

#ifdef CONFIG_BOOT_FROM_NOR	
start_uboot:
	for(k=0;k<0x80;k++); // jump delay
	void (*jump)(void);
	jump = (void (*)(void))(0xB0000000);
	for(k=0;k<0x80;k++); // jump delay
	(*jump)();

	while(1);
#endif	
	return;
	/* TODO: Needs to be updated acc. to final CFG definition! */
}


/*------------------------------------------------------------------------------------------*\
 * den restlichen Code in den RAM laden
\*------------------------------------------------------------------------------------------*/
#if defined(CFG_BOOT_FROM_SPI) && defined(NDEBUG)
extern void boot_spi_read(u32 source, u32 dest, u32 end);
extern u32 RAM_START;
extern u32 DATA_SIZE;

void load_code(void) {

    u32 source, dest, end, len;

    source = 0x580 + URLADER_CONFIG_SIZE + URLADER_CONFIG_II_SIZE + 4;
    dest   = (u32)&RAM_START;
    end    = (u32)&RAM_START + (u32)&DATA_SIZE;

    while (dest < end) {
        
        len = ((end - dest) > 4096) ? 4096 : end - dest;

        boot_spi_read(source, dest, dest + len);
        source += len;
        dest   += len;
    }

}
#endif /*--- #if defined(CONFIG_BOOT_FROM_SPI) ---*/

