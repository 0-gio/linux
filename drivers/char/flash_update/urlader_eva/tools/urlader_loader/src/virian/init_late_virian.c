#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"

#if defined(NDEBUG)
unsigned int GetPLL_freq(void) {

    unsigned int pll, ref_div, pll_div;

    pll = ar7240_reg_rd(AR7240_CPU_PLL_CONFIG);
    pll_div = ((pll & PLL_CONFIG_PLL_DIV_MASK) >> PLL_CONFIG_PLL_DIV_SHIFT);
    ref_div = ((pll & PLL_CONFIG_PLL_REF_DIV_MASK) >> PLL_CONFIG_PLL_REF_DIV_SHIFT);

    return ((pll_div/ref_div) * 40000000) >> 1; 
    /*--- return pll_div * ref_div * 5000000; ---*/

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    unsigned int ahb_div, pll;
   
    pll = ar7240_reg_rd(AR7240_CPU_PLL_CONFIG);
    ahb_div = (((pll & PLL_CONFIG_AHB_DIV_MASK) >> PLL_CONFIG_AHB_DIV_SHIFT) + 1)*2;

    return GetPLL_freq()/ahb_div;

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    return GetPLL_freq();

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz\n", "AR7242", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000);

}
#endif /*--- #if defined(NDEBUG) ---*/

#define		REG_OFFSET		4
/* register offset */
#define         OFS_RCV_BUFFER          (0*REG_OFFSET)
#define         OFS_TRANS_HOLD          (0*REG_OFFSET)
#define         OFS_SEND_BUFFER         (0*REG_OFFSET)
#define         OFS_INTR_ENABLE         (1*REG_OFFSET)
#define         OFS_INTR_ID             (2*REG_OFFSET)
#define         OFS_DATA_FORMAT         (3*REG_OFFSET)
#define         OFS_LINE_CONTROL        (3*REG_OFFSET)
#define         OFS_MODEM_CONTROL       (4*REG_OFFSET)
#define         OFS_RS232_OUTPUT        (4*REG_OFFSET)
#define         OFS_LINE_STATUS         (5*REG_OFFSET)
#define         OFS_MODEM_STATUS        (6*REG_OFFSET)
#define         OFS_RS232_INPUT         (6*REG_OFFSET)
#define         OFS_SCRATCH_PAD         (7*REG_OFFSET)

#define         OFS_DIVISOR_LSB         (0*REG_OFFSET)
#define         OFS_DIVISOR_MSB         (1*REG_OFFSET)

#define         UART16550_READ(y)       ar7240_reg_rd((AR7240_UART_BASE+y))
#define         UART16550_WRITE(x, z)   ar7240_reg_wr((AR7240_UART_BASE+x), z)

void init_sio(unsigned int baudrate) {

    u32 div;
    u32 systemclock = GetSystem_Clock();

    div  = systemclock/(16 * baudrate);  

    /* set DIAB bit */
    UART16550_WRITE(OFS_LINE_CONTROL, 0x80);
        
    /* set divisor */
    UART16550_WRITE(OFS_DIVISOR_LSB, (div & 0xff));
    UART16550_WRITE(OFS_DIVISOR_MSB, ((div >> 8) & 0xff));

    /* clear DIAB bit*/ 
    UART16550_WRITE(OFS_LINE_CONTROL, 0x00);

    /* set data format */
    UART16550_WRITE(OFS_DATA_FORMAT, 0x3);

    UART16550_WRITE(OFS_INTR_ENABLE, 0);
}

