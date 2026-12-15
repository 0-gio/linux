/*****************************************************************************
 * CPE Chip Rev1 DDR TUNING
 * Support : Danube, ARX & VRX Platform
 *
 * IFAP DC COM SD
 *****************************************************************************/
#include "_stdio.h"
#include "env.h"
#include "urlader_config.h"
#include "hw.h"
#include "emif.h"
#include "led.h"
#include "memory.h"
#include "ar9.h"

#include "support.h"
#include "main.h"
#include "support.h"
#include "flash16.h"
#include "hw_boot.h"
#include "hardware.h"
#include "ar9_mac.h"
#include "hw_gpio.h"

#define ARX_CHIP
/*--- #define PRINT_DDR_SIZE ---*/
/*--- #define DEBUGMODE ---*/          /*--- debug mode will display more info of auto-tuning result ---*/

u8 mode;

#if defined(PRINT_DDR_SIZE)
u32 ddrsize = 0x20000000;
u32 chipid;
#endif

//;boot_data bootrom;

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
#define TUNING_STATUS  0xBE1A5F20
#endif


#ifdef VRX_CHIP // VRX CHIP
#define READMIN 0
#define READMAX 0x3f
#define READMIN_Q 0x15
#define READMAX_Q 0x2b
#define WRITEDQS_Q 0x55
#define WRITEMIN 0x40
#define WRITEMAX 0x7f
#define MC_START     0xbf401070
#define REG01   0xBE22FF10
#define REG02   0xBE22FF14
#define REG03   0xBE22FF18
#define REG04   0xBE22FF1C
#define TUNING_STATUS  0xBE22FF20
#endif

/* VRX Memory controller register for data-eye tuning */
#define MC_RD_SLICE0    0xBF401270
#define MC_RD_SLICE1    0xBF401280
#define MC_WR_SLICE0    0xBF4012B0
#define MC_WR_SLICE1    0xBF4012C0
#define MC_DLL_SLICE0   0xBF4012F0
#define MC_DLL_SLICE1   0xBF401300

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

#include "ifx_asc.h"
#define ASC_FIFO_PRESENT
#define SET_BIT(reg, mask)                  reg |= (mask)
#define CLEAR_BIT(reg, mask)                reg &= (~mask)
#define CLEAR_BITS(reg, mask)               CLEAR_BIT(reg, mask)
#define SET_BITS(reg, mask)                 SET_BIT(reg, mask)
#define SET_BITFIELD(reg, mask, off, val)   {reg &= (~mask); reg |= (val << off);}

static volatile DanubeAsc_t *_pAsc = (DanubeAsc_t *)AR9_UARTB_BASE;

u32 asc_setbaud (void) {
	u32 uiReloadValue=0;
	u32 fdv=0;
	u32 fpiclock;
    u32 freq = 0;

    fpiclock = REG32(0xbf103010);
    switch(fpiclock & 0x59) {
		case 0x9:
		case 0x0:
            freq = 0x166;
			/*115200 @166.67M, delta 0.000231*/
			fdv=436;
			uiReloadValue=76;
			break;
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

void asc_puts(char *chr) {
    while(*chr) {
        asc_putc(*chr++);
    }
}

const char ascii[16] = { '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f' };
void print_u8(u8 data) {
   char string[3]={0,0,0};

   string[0]=ascii[(data & 0xf0)>>4];
   string[1]=ascii[ data & 0x0f];

   asc_puts(string);
}

void print_u32(u32 data) {
   print_u8( (u8) (data>>24)&0xff);
   print_u8( (u8) (data>>16)&0xff);
   print_u8( (u8) (data>>8)&0xff);
   print_u8( (u8) (data>>0)&0xff);
}

/*--- die 6. LED ist rot ---*/
const unsigned int leds[7] = { (35 - 32), (37 - 32), (38 - 32), (47 - 32), (44 - 32), (45 - 32)};

void led_init(void) {
    unsigned int i, shift;

    for (i=0;i<6;i++) {
        shift = leds[i];
        *(AMAZON_S_GPIO_P2_OUT)     |=  (1<<shift);
        *(AMAZON_S_GPIO_P2_ALTSEL0) &= ~(1<<shift);
        *(AMAZON_S_GPIO_P2_ALTSEL1) &= ~(1<<shift);
        *(AMAZON_S_GPIO_P2_OD)      |=  (1<<shift);
        *(AMAZON_S_GPIO_P2_DIR)     |=  (1<<shift);
    }
}

void set_led(unsigned int led, unsigned int on_off) {

    unsigned int shift = leds[led];
    if (on_off)     /*--- led on ---*/
        *(AMAZON_S_GPIO_P2_OUT) &= ~(1<<shift);      /*--- alle LED werden invers gesteuert ---*/
    else            /*--- led off ---*/         
        *(AMAZON_S_GPIO_P2_OUT) |=  (1<<shift);

}

short cur_state = 0;
short up_down = 1;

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

    print_state();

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

/*------------------------------------------------------------------------------------------*\
 * Global routines
\*------------------------------------------------------------------------------------------*/
void tune_ddr(void) {

    u32 min_l, max_l, max_u, min_u;
    u32 write_l, read_l, read_u;
    u32 readq_l, readq_u;
    u32 l,u,k,i,j;
    u16 pass=0;
    u32 freq;
    u8 test_l[128], test_u[128];
#ifdef VRX_CHIP
    u32 write_u;
#endif


    for(k=0;k<128;k++) {
        test_l[k]=0;
        test_u[k]=0;
    }
    //cache_enable();


    REG32(0xbe100b1c) &= ~(1<<3);
    REG32(0xbe100b20) &= ~(1<<3);
#ifdef	ARX_CHIP
    enable_afe();
#endif

    freq = asc_init();
    led_init();

#if defined(PRINT_DDR_SIZE)
    asc_puts("DDR Access auto data-eye tuning Rev 0.1a\n");
    chipid = REG32(0xbf107344);
    { 
        unsigned int fpiclock;
        fpiclock = REG32(0xbf103010);
        switch(chipid & 0x0fffffff) {
            case 0x0016d083 :
                asc_puts("ARX 168 chip found\n");
                if((fpiclock & 0x18) != 0 ) {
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
    }
    asc_puts("DDR set @ "); print_u32(freq); asc_puts("MHz\n");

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
    ddrsize = ddrsize >> (((REG32(0xBF801130)>>8)&0x7)-2) ;
    ddrsize = ddrsize >> ((REG32(0xBF801140))&0x7) ;
    switch ((REG32(0xBF8010F0)>>8)&0xf) {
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
    asc_puts("DDR size 0x"); 
    print_u32(ddrsize); 
    asc_puts(" from 0xa0000000 - 0x"); 
    print_u32(0xa0000000+(ddrsize-1));
    asc_putc('\n');
#endif /*--- #if defined(PRINT_DDR_SIZE) ---*/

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
    mode = 0;
#endif

    //asc_puts("DDR DLL lock element = "); print_u32((REG32(0xbf801150)&0x7f));asc_putc('\n');
    /*--- asc_puts("TUNING_STATUS "); print_u32(REG32(TUNING_STATUS)); asc_putc('\n'); ---*/
    if (REG32(TUNING_STATUS) == 0) {
        if(sdramtest(2,0) == 0) 
            pass = 1; //asc_puts("Initial DDR setting for SDRAM test pass\n");
    }

    if(pass) {
        asc_puts("DDR check ok...\n\n");
        REG32(TUNING_STATUS) = 0x1;
        goto start_uboot;
    } else {
		asc_puts("Initial DDR check failed!\n\n");
        if(REG32(TUNING_STATUS)!=0xff)
            asc_puts("Unknown command from u-boot\n");
        pass = 0;
    }
    /*--- asc_puts("Start DDR tuning\n"); ---*/
    REG32(TUNING_STATUS) = 0x10;

    cur_state=1;
    asc_puts("[-]");

    /* -------------------------------------------------------------------- */
    /* Perform quick test to determine the inital readdqs for write tunning */
#if defined(DEBUGMODE)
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
        REG32(MC_START) = 0;
#ifdef  VRX_CHIP
        REG32(MC_WR_SLICE0) = (REG32(MC_WR_SLICE0)&0xff00ff)| ((WRITEDQS_Q+j)<<8);
        REG32(MC_WR_SLICE1) = (REG32(MC_WR_SLICE1)&0xff00ff)| ((WRITEDQS_Q+j)<<8);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (WRITEDQS_Q+j);
#endif
        for(k=READMIN_Q;k<READMAX_Q;k++) {
            REG32(MC_START) = 0;
#ifdef  VRX_CHIP
            REG32(MC_RD_SLICE0) = (REG32(MC_RD_SLICE0)&0xff00ff)| k<<8;
            REG32(MC_RD_SLICE1) = (REG32(MC_RD_SLICE1)&0xff00ff)| k<<8;
            REG32(MC_START) = 0x1010100;
            while(((REG32(MC_DLL_SLICE0)&0x1)&(REG32(MC_DLL_SLICE1)&0x1))==0);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
            REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | k | k<<0x8;
            REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | k<<0x8;
            REG32(MC_START) = 0x00000100;
            while((REG32(MC_STAT)&0x8)!=0x8);
#endif
            for(i=0;i<0x200;i++);

            l=0; u=0;
            if(sdramtest(0,1)==0) {
                l=1;
                if(min_l > k) min_l = k;
                if(max_l < k) max_l = k;
            }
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

#if defined(PRINT_RESULTS)
    asc_puts("\nread DQS slice0 min 0x"); print_u32(min_l); asc_puts(" max 0x"); print_u32(max_l);
    asc_puts("\nread DQS slice1 min 0x"); print_u32(min_u); asc_puts(" max 0x"); print_u32(max_u);
#endif


    /*-----------------End of Quick Test to determine Read DQS-------------------------------*/
    /*---------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------*/
/*------------------------ Start of Write Data Eye Tuning -------------------------------*/
/*---------------------------------------------------------------------------------------*/

#if defined(DEBUGMODE)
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
    REG32(MC_START) = 0;
#ifdef  VRX_CHIP
    REG32(MC_RD_SLICE0) = (REG32(MC_RD_SLICE0)&0xff00ff)| readq_l<<8;
    REG32(MC_RD_SLICE1) = (REG32(MC_RD_SLICE1)&0xff00ff)| readq_u<<8;
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | readq_u | readq_u <<0x8;
    REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | readq_l<<0x8;
#endif
    for(k=WRITEMIN;k<WRITEMAX;k++) {
        REG32(MC_START) = 0;
#ifdef  VRX_CHIP
        REG32(MC_WR_SLICE0) = (REG32(MC_WR_SLICE0)&0xff00ff)| k<<8;
        REG32(MC_WR_SLICE1) = (REG32(MC_WR_SLICE1)&0xff00ff)| k<<8;
        REG32(MC_START) = 0x1010100;
        while(((REG32(MC_DLL_SLICE0)&0x1)&(REG32(MC_DLL_SLICE1)&0x1))==0);
        for(i=0;i<0x2000;i++);

        l=0; u=0;
        if(sdramtest(0,0)==0) {
            l=1;
            if(min_l > k) min_l = k;
            if(max_l < k) max_l = k;
        }
        if(sdramtest(1,0)==0) {
            u=1;
            if(min_u > k) min_u = k;
            if(max_u < k) max_u = k;
        }
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (k);
        REG32(MC_START) = 0x00000100;
        while((REG32(MC_STAT)&0x8)!=0x8);
        for(i=0;i<0x2000;i++);

        l=0;
        if(sdramtest(2,0)==0) {
            l=1;
            if(min_l > k) min_l = k;
            if(max_l < k) max_l = k;
        }
#endif

#if defined(DEBUGMODE)
        test_l[k]=l;
        test_u[k]=u;
#endif
    }

#if defined(DEBUGMODE)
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
#endif /*--- #ifdef VRX_CHIP ---*/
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
#endif /*--- #if defined(ARX_CHIP) || defined(DANUBE_CHIP) ---*/
#endif /*--- #if defined(DEBUGMODE) ---*/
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

#if defined(PRINT_RESULTS)
    asc_puts("\nwrite DQS min 0x"); print_u32(min_l); asc_puts(" max 0x"); print_u32(max_l);
#endif

    REG32(TUNING_STATUS) = 0x11;
    /*------------------------ End of Write Data Eye Tuning ---------------------------------*/
    /*---------------------------------------------------------------------------------------*/


    /*---------------------------------------------------------------------------------------*/
    /*------------------------ Start of Read Data Eye Tuning --------------------------------*/

#if defined(DEBUGMODE)
    for(k=0;k<128;k++) {
        test_l[k]=0;
        test_u[k]=0;
    }
#endif
    min_l = READMAX;
    max_l = READMIN;
    min_u = READMAX;
    max_u = READMIN;

    REG32(MC_START) = 0;
#ifdef  VRX_CHIP
    REG32(MC_WR_SLICE0) = (REG32(MC_WR_SLICE0)&0xff00ff)| write_l<<8;
    REG32(MC_WR_SLICE1) = (REG32(MC_WR_SLICE1)&0xff00ff)| write_u<<8;
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    REG32(MC_DC15) = (REG32(MC_DC15) & ~0xff) | (write_l);
#endif
    for(k=READMIN;k<READMAX;k++) {
        REG32(MC_START) = 0;
#ifdef  VRX_CHIP
        REG32(MC_RD_SLICE0) = (REG32(MC_RD_SLICE0)&0xff00ff)| k<<8;
        REG32(MC_RD_SLICE1) = (REG32(MC_RD_SLICE1)&0xff00ff)| k<<8;
        REG32(MC_START) = 0x1010100;
        while(((REG32(MC_DLL_SLICE0)&0x1)&(REG32(MC_DLL_SLICE1)&0x1))==0);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
        REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | k | k<<0x8;
        REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | k<<0x8;
        REG32(MC_START) = 0x00000100;
        while((REG32(MC_STAT)&0x8)!=0x8);
#endif
        for(i=0;i<0x2000;i++);

        l=0; u=0;
        if(sdramtest(0,0)==0) {
            l=1;
            if(min_l > k) 
                min_l = k;
            if(max_l < k) 
                max_l = k;
        }
        if(sdramtest(1,0)==0) {
            u=1;
            if(min_u > k) 
                min_u = k;
            if(max_u < k) 
                max_u = k;
        }
#if defined(DEBUGMODE)
        test_l[k]=l;
        test_u[k]=u;
#endif
    }
#if defined(DEBUGMODE)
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

#if defined(PRINT_RESULTS)
    asc_puts("\nDQS_delay slice0 min 0x"); print_u32(min_l); asc_puts(" max 0x"); print_u32(max_l);
    asc_puts("\nDQS_delay slice1 min 0x"); print_u32(min_u); asc_puts(" max 0x"); print_u32(max_u);
#endif

    REG32(TUNING_STATUS) = 0x12;

    /*------------------------- End of Read Data Eye Tuning ---------------------------------*/
    /*---------------------------------------------------------------------------------------*/
    REG32(MC_START) = 0;
#ifdef VRX_CHIP
#if 0
    asc_puts("\nRead DQS Delay Slice0     :"); print_u32(read_l);  asc_putc('\n');
    asc_puts(  "Read DQS Delay Slice1     :"); print_u32(read_u);  asc_putc('\n');
    asc_puts(  "Write DQS Delay Slice0    :"); print_u32(write_l); asc_putc('\n');
    asc_puts(  "Write DQS Delay Slice1    :"); print_u32(write_u); asc_putc('\n');
#endif
    REG32(MC_RD_SLICE0) = (REG32(MC_RD_SLICE0) & 0xff00ff) | read_l<<8;
    REG32(MC_RD_SLICE1) = (REG32(MC_RD_SLICE1) & 0xff00ff) | read_u<<8;
    REG32(MC_START) = 0x1010100;
    while(((REG32(MC_DLL_SLICE0) & 0x1) & (REG32(MC_DLL_SLICE1) & 0x1)) == 0);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
#if defined(PRINT_RESULTS)
    asc_puts("\nRead DQS Delay Slice0     :"); print_u32(read_l); asc_putc('\n');
    asc_puts("Read DQS Delay Slice1     :"); print_u32(read_u); asc_putc('\n');
    asc_puts("Write DQS Setting         :"); print_u32(write_l); asc_putc('\n');
    asc_puts("Fix DQS Out Shift         :"); print_u32(DQSOUTSHIFT); asc_putc('\n');
#endif
    REG32(MC_DC22) = (REG32(MC_DC22) & (~((u32)0xffff))) | read_u | read_u<<0x8;
    REG32(MC_DC21) = (REG32(MC_DC21) & (~((u32)0xff00))) | read_l<<0x8;
    REG32(MC_START) = 0x00000100;
    while((REG32(MC_STAT)&0x8)!=0x8);
#endif
    for(i=0;i<0x2000;i++);
    goto store_para;

end:
    //TODO: need to decide what happen if tunning fail.....
    REG32(TUNING_STATUS) = 0x1f;
    set_led(6, 1);
    while(1);

store_para:
#ifdef VRX_CHIP
    REG32(RESULT_REG_DC15) = REG32(MC_RD_SLICE0);
    REG32(RESULT_REG_DC21) = REG32(MC_RD_SLICE1);
    REG32(RESULT_REG_DC22) = REG32(MC_WR_SLICE0);
    REG32(RESULT_REG_DC24) = REG32(MC_WR_SLICE1);
#endif
#if defined(ARX_CHIP) || defined(DANUBE_CHIP)
    REG32(RESULT_REG_DC15) = REG32(MC_DC15);      /*--- write_l ---*/
    REG32(RESULT_REG_DC21) = REG32(MC_DC21);      /*--- read_l ---*/
    REG32(RESULT_REG_DC22) = REG32(MC_DC22);      /*--- read_u ---*/
    REG32(RESULT_REG_DC24) = REG32(MC_DC24);      /*--- DQSOUTSHIFT ---*/
#endif
    REG32(TUNING_STATUS) = 0x2;
    
start_uboot:
    asc_puts("\b\b\b");
    return;
}


