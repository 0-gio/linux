#include "_stdio.h"
#include "env.h"
#include "hw.h"
#include "xmac.h"
#include "support.h"
#include "main.h"
#include "ar9344_soc.h"

#if defined(NDEBUG)
unsigned int GetPLL_freq(unsigned int pll) {

    unsigned int value, nint, pll_div;

    value = ar7240_reg_rd(pll);

    nint = CPU_PLL_CONFIG_NINT_GET(value);
    pll_div = CPU_PLL_CONFIG_REFDIV_GET(value);

    if (pll_div)
#if defined(USE_40MHZ)
        return (MHZ(40) * nint)/pll_div;
#else
        return (MHZ(25) * nint)/pll_div;
#endif
    else
#if defined(USE_40MHZ)
        return (MHZ(40) * nint);
#else
        return (MHZ(25) * nint);
#endif

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetSystem_Clock(void) {

    unsigned int ahb_clk_source, value;
    unsigned int clock;

    value = ar7240_reg_rd(AR9344_CPU_DDR_CLOCK_CONTROL);
    ahb_clk_source = CPU_DDR_CLOCK_CONTROL_AHBCLK_FROM_DDRPLL_GET(value);

    if (ahb_clk_source) {
        clock = GetPLL_freq(AR9344_CPU_PLL_CONFIG);
        return (clock / (CPU_DDR_CLOCK_CONTROL_AHB_POST_DIV_GET(value) + 1));
    } else {
        clock = GetPLL_freq(AR9344_DDR_PLL_CONFIG);
        return (clock / (CPU_DDR_CLOCK_CONTROL_AHB_POST_DIV_GET(value) + 1));
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int GetCPU_Clock(void) {

    unsigned int value = ar7240_reg_rd(AR9344_CPU_DDR_CLOCK_CONTROL);

    if (CPU_DDR_CLOCK_CONTROL_CPU_POST_DIV_GET(value)) {
        return (GetPLL_freq(AR9344_CPU_PLL_CONFIG) / CPU_DDR_CLOCK_CONTROL_CPU_POST_DIV_GET(value) + 1);
    } else {
        return (GetPLL_freq(AR9344_CPU_PLL_CONFIG));
    }

}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void print_config_info(void) {

    DebugPrintf("\n[SYSTEM:] %s on %dMHz/%dMHz\n", "AR9341", GetCPU_Clock()/1000000, GetSystem_Clock()/1000000);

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

#define         UART16550_READ(y)       ar7240_reg_rd((AR9344_UART_BASE+y))
#define         UART16550_WRITE(x, z)   ar7240_reg_wr((AR9344_UART_BASE+x), z)

void init_sio(unsigned int baudrate) {

    u32 div;
#if defined(USE_40MHZ)
    u32 systemclock = MHZ(40);          /*--- der UART ist nicht vom AHB-Clock abgeleitet ---*/
#else
    u32 systemclock = MHZ(25);          /*--- der UART ist nicht vom AHB-Clock abgeleitet ---*/
#endif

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

