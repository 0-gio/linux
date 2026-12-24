#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

#include "ifx_asc.h"
#include "vr9.h"

#if defined(NDEBUG)

#define CGU_SYS                      ((volatile u32*)(VR9_CGU_BASE + CGU_SYS_OFF))
#define CGU_IF_CLK                   ((volatile u32*)(VR9_CGU_BASE + CGU_IF_CLK_OFF))
/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    switch ((*CGU_IF_CLK) >> 25) {
        case 0:
        case 1:
        case 10:
            return 62500000;
        case 2:
            return 83500000;
        case 3:
        case 4:
        case 5:
            return 125000000;
        case 6:
            return 167000000;
        case 7:
            return 200000000;
        case 8:
            return 250000000;
        case 9:
            return 300000000;
        case 11:
            return 98304000;
        case 12:
            return 150000000;
        case 13:
            return 196608000;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    /*--- DebugPrintf("[%s] 0x%x\n", __FUNCTION__, *(CGU_SYS)); ---*/
    switch (*(CGU_SYS) >> 4) {
        case 1:
            return MHZ(500);
        case 2:
            return MHZ(393);
        case 3:
            return MHZ(333);
        case 6:
            return MHZ(197);
        case 7:
            return MHZ(166);
        case 8:
            return MHZ(125);
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetDDR_Clock(void){

    switch (*(CGU_SYS) & 0x7) {
        case 0:
            return GetCPU_Clock();
        case 2:
            return GetCPU_Clock() >> 1;
        case 3: 
            return ((GetCPU_Clock() * 2) / 5);
        case 4:
            return GetCPU_Clock() / 3;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int amazon_s_get_fpiclk(void) {

    unsigned int fpi_clk = *(CGU_IF_CLK) >> 25;

    switch (fpi_clk) {
        case 0:
        case 1:
        case 10:
            return MHZ(625)/10;
        case 2:
            return MHZ(835)/10;
        case 3:
        case 4:
        case 5:
            return MHZ(125);
        case 6:
            return MHZ(167);
        case 7:
            return MHZ(200);
        case 8:
            return MHZ(250);
        case 9:
            return MHZ(300);
        case 11:
            return MHZ(983)/10;
        case 12:
            return MHZ(150);
        case 13:
            return MHZ(1966)/10;
        default:
            return 0;
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz/%dMHz\n", "AR9", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000, GetDDR_Clock()/1000000);

}
#endif /*--- #if defined(NDEBUG) ---*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define ASC_FIFO_PRESENT
#define SET_BIT(reg, mask)                  reg |= (mask)
#define CLEAR_BIT(reg, mask)                reg &= (~mask)
#define CLEAR_BITS(reg, mask)               CLEAR_BIT(reg, mask)
#define SET_BITS(reg, mask)                 SET_BIT(reg, mask)
#define SET_BITFIELD(reg, mask, off, val)   {reg &= (~mask); reg |= (val << off);}

static volatile DanubeAsc_t *pAsc = (DanubeAsc_t *)AR9_UARTB_BASE;

typedef struct{
  u16 fdv; /* 0~511 fractional divider value*/
  u16 reload; /* 13 bit reload value*/
} ifx_asc_baud_reg_t;

const ifx_asc_baud_reg_t g_danube_asc_baud[] = {

    // following settings are generated using asc_fdv_reload.c
    // gcc asc_fdv_reload.c -o asc.exe

    { 151, 9   }, //FPI_CLK = 62500000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 151, 9   }, //FPI_CLK = 62500000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 486, 42  }, //FPI_CLK = 83500000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.146802
    { 151, 19  }, //FPI_CLK = 125000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 151, 19  }, //FPI_CLK = 125000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 151, 19  }, //FPI_CLK = 125000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 243, 42  }, //FPI_CLK = 167000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.146802
    { 486, 102 }, //FPI_CLK = 200000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.549757
    { 419, 110 }, //FPI_CLK = 250000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.016329
    { 475, 150 }, //FPI_CLK = 300000000 //TARGET_BAUDRATE = 115200 //min_deviation = 1.195364
    { 151, 9   }, //FPI_CLK = 62500000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 48, 4    }, //FPI_CLK = 98300000 //TARGET_BAUDRATE = 115200 //min_deviation = 4.687500
    { 151, 23  }, //FPI_CLK = 150000000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856771
    { 24, 4    }, //FPI_CLK = 196600000 //TARGET_BAUDRATE = 115200 //min_deviation = 4.687500
    { 151, 9   }, //FPI_CLK = 62500000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250
    { 151, 9   }, //FPI_CLK = 62500000 //TARGET_BAUDRATE = 115200 //min_deviation = 3.856250

};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int compute_cgu_pos(void) {

#define VR9_CGU_IF_CLK           ((volatile u32*)(VR9_CGU_BASE + CGU_IF_CLK_OFF))

    u32 if_clk = (*VR9_CGU_IF_CLK );
    return (if_clk >> 25) & 0xF; // cgu_pos = if_clk[28:25]
}

void sio_setbrg (void) {

	u32 uiReloadValue, fdv;
    u32 cgu_pos = compute_cgu_pos();

    fdv = g_danube_asc_baud[cgu_pos].fdv;
    uiReloadValue = g_danube_asc_baud[cgu_pos].reload;  

	/* Disable Baud Rate Generator; BG should only be written when R=0 */
	CLEAR_BIT(pAsc->asc_con, ASCCON_R);

	/* Enable Fractional Divider */
	SET_BIT(pAsc->asc_con, ASCCON_FDE); /* FDE = 1 */

	/* Set fractional divider value */
	pAsc->asc_fdv = fdv & ASCFDV_VALUE_MASK;

	/* Set reload value in BG */
	pAsc->asc_bg = uiReloadValue;

	/* Enable Baud Rate Generator */
	SET_BIT(pAsc->asc_con, ASCCON_R);           /* R = 1 */
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void init_sio(unsigned int requested_baud __attribute__ ((unused))) {

	/* and we have to set CLC register*/
	CLEAR_BIT(pAsc->asc_clc, ASCCLC_DISS);
	SET_BITFIELD(pAsc->asc_clc, ASCCLC_RMCMASK, ASCCLC_RMCOFFSET, 0x0001);


	/* initialy we are in async mode */
	pAsc->asc_con = ASCCON_M_8ASYNC;

	/* select input port */
	pAsc->asc_pisel = (CONSOLE_TTY & 0x1);

	/* TXFIFO's filling level */
	SET_BITFIELD(pAsc->asc_txfcon, ASCTXFCON_TXFITLMASK,
			ASCTXFCON_TXFITLOFF, DANUBEASC_TXFIFO_FL);
	/* enable TXFIFO */
	SET_BIT(pAsc->asc_txfcon, ASCTXFCON_TXFEN);

	/* RXFIFO's filling level */
	SET_BITFIELD(pAsc->asc_txfcon, ASCRXFCON_RXFITLMASK,
			ASCRXFCON_RXFITLOFF, DANUBEASC_RXFIFO_FL);
	/* enable RXFIFO */
	SET_BIT(pAsc->asc_rxfcon, ASCRXFCON_RXFEN);

	/* set baud rate */
	sio_setbrg();

	/* enable error signals &  Receiver enable  */
	SET_BIT(pAsc->asc_whbstate, ASCWHBSTATE_SETREN|ASCCON_FEN|ASCCON_TOEN|ASCCON_ROEN);
}

