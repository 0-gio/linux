#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

#include "ifx_asc.h"

#if defined(NDEBUG)
#define AMAZON_S_CGU_SYS                      ((volatile u32*)(AR9_CGU_BASE + 0x0010))
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int amazon_s_get_ddr_hz(void) {

    switch((*AMAZON_S_CGU_SYS) & 0x3){
            case 0:
                    return 166666667;
            case 1:
                    return 133333333;
            case 2:
                    return 111111111;
            case 3:
                    return 83333333;
    }
    return 166666667;

}

/*------------------------------------------------------------------------------------------*\
 * System_Clock wird aus der Mips_Clock geteilt
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x18)
        return 393219000;
    else
        return 333333333;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

unsigned int GetDDR_Clock(void){

    if  ((*AMAZON_S_CGU_SYS) & 0x1)
        return 166666665;
    else
        return (GetSystem_Clock() >> 1);

}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    if  ((*AMAZON_S_CGU_SYS) & 0x4)
        return GetDDR_Clock();
    else
        return GetSystem_Clock();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int amazon_s_get_fpiclk(void) {

        unsigned int ddr_clock=amazon_s_get_ddr_hz();
        if ((*AMAZON_S_CGU_SYS) & 0x40){
                return ddr_clock >> 1;
        }
        return ddr_clock;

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

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_setbrg (void) {

	u32 uiReloadValue=0;
	u32 fdv=0;
	u32 fpiclock;

	//f_ASC = amazon_s_get_fpiclk();

    fpiclock = REG32(0xbf103010);
    switch(fpiclock & 0x59) {
		case 0x80 :
			/*115200 @250M*/
			fdv=453;
			uiReloadValue=119;
			break;
		case 0x48 :
			/*115200 @125M*/
			fdv=453;
			uiReloadValue=59;
			break;
		case 0x41 :
			/*115200 @55.5M, delta 0.000231*/
			fdv=510;
			uiReloadValue=29;
			break;
		case 0x49 :
		case 0x40 :
			/*115200 @83.33M, delta 0.000231*/
			fdv=487;
			uiReloadValue=42;
			break;
		case 0x1 :
			/*115200 @111.1M */
			fdv=68;
			uiReloadValue=7;
			break ;
		case 0x9:
		case 0x0:
			/*115200 @166.67M, delta 0.000231*/
			fdv=436;
			uiReloadValue=76;
			break;
		case 0x10: //for PLL1 to set DDR166
			/*115200 @166.67M, delta 0.000231*/
			if(REG32(0xbf103008)==0x9800f25f) {
				fdv=436;
				uiReloadValue=76;
			} else if((REG32(0xbf103008) & ~(1<<29))==0x9d26f017) { //cpu/ddr=393/196 
				fdv=504;
				uiReloadValue=104;
			} else { //cpu/ddr=442/221
				fdv=448;
				uiReloadValue=104;
			}
			break;
		case 0x08://cpu 500M hz,DDR=250Mhz,FPI=250Mhz
			fdv=151;
			uiReloadValue=39;
			break;
		case 0x11://cpu 442M, RAM 147M
			fdv=442;
			uiReloadValue=68;
	}


	/*use for Venus testing --- to be remove for realchip */
	#if 0  
	fdv = 503;
	uiReloadValue=7;
	#endif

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

