/*------------------------------------------------------------------------------------------*\
 *
\*------------------------------------------------------------------------------------------*/
#include "sysdefs.h"
#include "hw.h"
#include "target.h"
#include "urlader_config.h"
#include "main.h"

#include "ifx_asc.h"
#include "vr9.h"


#define ASC_FIFO_PRESENT
#define SET_BIT(reg, mask)                  reg |= (mask)
#define CLEAR_BIT(reg, mask)                reg &= (~mask)
#define CLEAR_BITS(reg, mask)               CLEAR_BIT(reg, mask)
#define SET_BITS(reg, mask)                 SET_BIT(reg, mask)
#define SET_BITFIELD(reg, mask, off, val)   {reg &= (~mask); reg |= (val << off);}

/*TODO: undefine this !!!*/
#undef DEBUG_ASC_RAW
#ifdef DEBUG_ASC_RAW
#define DEBUG_ASC_RAW_RX_BUF		0xA0800000
#define DEBUG_ASC_RAW_TX_BUF		0xA0900000
#endif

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

void sio_setbrg (void);

static volatile DanubeAsc_t *pAsc = (DanubeAsc_t *)AR9_UARTB_BASE;

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_putc(char c) {
	u32 txFl = 0;
#ifdef DEBUG_ASC_RAW
	static u8 * debug = (u8 *) DEBUG_ASC_RAW_TX_BUF;
	*debug++=c;
#endif
	if (c == '\n')
		sio_putc ('\r');
	/* check do we have a free space in the TX FIFO */
	/* get current filling level */
	do {
		txFl = ( pAsc->asc_fstat & ASCFSTAT_TXFFLMASK ) >> ASCFSTAT_TXFFLOFF;
	}
	while ( txFl == DANUBEASC_TXFIFO_FULL );

	pAsc->asc_tbuf = c; /* write char to Transmit Buffer Register */

	/* check for errors */
	if ( pAsc->asc_state & ASCSTATE_TOE ) {
		SET_BIT(pAsc->asc_whbstate, ASCWHBSTATE_CLRTOE);
		return;
	}
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_flush(void) {
    /*--- TODO ---*/
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int sio_checkc(void) {

    if ( (pAsc->asc_fstat & ASCFSTAT_RXFFLMASK) == 0 )
        return 0;
    return 1;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char sio_getc(void) {
	char c;
	while ((pAsc->asc_fstat & ASCFSTAT_RXFFLMASK) == 0 );
	c = (char)(pAsc->asc_rbuf & 0xff);

#ifdef 	DEBUG_ASC_RAW
	static u8* debug=(u8*)(DEBUG_ASC_RAW_RX_BUF);
	*debug++=c;
#endif
	return c;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void sio_puts(char *chr) {
    while(*chr) {
        sio_putc(*chr++);
    }
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#ifndef FLASH_UPDATE_DRIVER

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

#endif /*--- #ifndef FLASH_UPDATE_DRIVER ---*/
