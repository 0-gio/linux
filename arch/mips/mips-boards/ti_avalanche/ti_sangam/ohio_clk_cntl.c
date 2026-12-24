#include "asm/avalanche/sangam/sangam_clk_cntl.h"
#include <asm/avalanche/sangam/sangam_reset.h>
#include <asm/avalanche/sangam/sangam.h>
/*--- #include <asm/avalanche/sangam/vlynq.h> ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
enum _sangam_reset_cause sangam_reset_status(void) {
    volatile unsigned int *reset_ctrl = (volatile unsigned int *)(AVALANCHE_RESET_CONTROL_BASE + 0x08);
    return (enum _sangam_reset_cause)(*reset_ctrl & 0x03);
}


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
/*--- #define DBG_CLK_SWITCH(...)     printk(__VA_ARGS__) ---*/
#define DBG_CLK_SWITCH(...) 
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

/*****************************************************************************
 * Clock Control
 *****************************************************************************/

#define MIN(x,y)               ( ((x) <  (y)) ? (x) : (y) )
#define MAX(x,y)               ( ((x) >  (y)) ? (x) : (y) )
#define ABS(x)                 ( ((signed)(x) > 0) ? (x) : (-(x)) )
#define CEIL(x,y)              ( ((x) + (y) / 2) / (y) )

#define CLKC_CLKCR(x)          (AVALANCHE_CLOCK_CONTROL_BASE + 0x20 + (0x20 * (x)))
#define CLKC_CLKPLLCR(x)       (AVALANCHE_CLOCK_CONTROL_BASE + 0x30 + (0x20 * (x)))

#define CLKC_PRE_DIVIDER        0x001F0000
#define CLKC_POST_DIVIDER       0x0000001F

#define CLKC_PLL_STATUS         0x1
#define CLKC_PLL_FACTOR         0x0000F000

#define BOOTCR_PLL_BYPASS       (1 << 5)
#define BOOTCR_MIPS_ASYNC_MODE  (1 << 25)

#define MIPS_PLL_SELECT         0x00030000      
#define SYSTEM_PLL_SELECT       0x0000C000      
#define USB_PLL_SELECT          0x000C0000      
#define ADSLSS_PLL_SELECT       0x00C00000      
                                                
#define MIPS_AFECLKI_SELECT     0x00000000      
#define MIPS_REFCLKI_SELECT     0x00010000      
#define MIPS_XTAL3IN_SELECT     0x00020000      
                                                
#define SYSTEM_AFECLKI_SELECT   0x00000000      
#define SYSTEM_REFCLKI_SELECT   0x00004000      
#define SYSTEM_XTAL3IN_SELECT   0x00008000      
#define SYSTEM_MIPSPLL_SELECT   0x0000C000      
                                                
#define USB_SYSPLL_SELECT       0x00000000      
#define USB_REFCLKI_SELECT      0x00040000      
#define USB_XTAL3IN_SELECT      0x00080000      
#define USB_MIPSPLL_SELECT      0x000C0000      

#define ADSLSS_AFECLKI_SELECT   (0 << 22)
#define ADSLSS_REFCLKI_SELECT   (1 << 22)
#define ADSLSS_XTAL3IN_SELECT   (2 << 22)
#define ADSLSS_MIPSPLL_SELECT   (3 << 22)
                                                

#define  SYS_MAX                CLK_MHZ(150)
#define  SYS_MIN                CLK_MHZ(1)

/*--- #define VBUS_MAX                SYS_MAX/2 ---*/
#define VBUS_MAX                SYS_MAX
#define VBUS_MIN                SYS_MIN

#define  MIPS_SYNC_MAX          SYS_MAX
#define  MIPS_ASYNC_MAX         CLK_MHZ(163)
#define  MIPS_MIN               CLK_MHZ(1)

#define  USB_MAX                CLK_MHZ(100)
#define  USB_MIN                CLK_MHZ(1)

#define  ADSLSS_MAX             CLK_MHZ(250)
#define  ADSLSS_MIN             CLK_MHZ(1)


#define  PLL_MUL_MAXFACTOR      15
#define  MAX_DIV_VALUE          32
#define  MIN_DIV_VALUE          1

#define  MIN_PLL_INP_FREQ       CLK_MHZ(8)
#define  MAX_PLL_INP_FREQ       CLK_MHZ(100)


/* These are hard coded wait values  */
#define  DIVIDER_LOCK_TIME      (10100)
#define  PLL_LOCK_TIME          (10100 * 75)

#define KSEG1_BASE              0xa0000000

#ifndef KSEG_INV_MASK
#define KSEG_INV_MASK               0x1FFFFFFF /* Inverted mask for kseg address */
#endif

#ifndef PHYS_ADDR
#define PHYS_ADDR(addr)             ((addr) & KSEG_INV_MASK)
#endif

#ifndef PHYS_TO_K1
#define PHYS_TO_K1(addr)            (PHYS_ADDR(addr)|KSEG1_BASE)
#endif

#ifndef REG8_ADDR
#define REG8_ADDR(addr)             (volatile UINT8 *)(PHYS_TO_K1(addr))
#define REG8_DATA(addr)             (*(volatile UINT8 *)(PHYS_TO_K1(addr)))
#define REG8_WRITE(addr, data)      REG8_DATA(addr) = data;
#define REG8_READ(addr, data)       data = (UINT8) REG8_DATA(addr);
#endif

#ifndef REG16_ADDR
#define REG16_ADDR(addr)            (volatile unsigned short *)(PHYS_TO_K1(addr))
#define REG16_DATA(addr)            (*(volatile unsigned short *)(PHYS_TO_K1(addr)))
#define REG16_WRITE(addr, data)     REG16_DATA(addr) = data;
#define REG16_READ(addr, data)      data = (unsigned short) REG16_DATA(addr);
#endif

#ifndef REG32_ADDR
#define REG32_ADDR(addr)            (volatile unsigned int *)(PHYS_TO_K1(addr))
#define REG32_DATA(addr)            (*(volatile unsigned int *)(PHYS_TO_K1(addr)))
#define REG32_WRITE(addr, data)     REG32_DATA(addr) = data;
#define REG32_READ(addr, data)      data = (unsigned int) REG32_DATA(addr);
#endif



/****************************************************************************
 * FUNCTION: avalanche_clkc_init
 ****************************************************************************
 * Description: The routine initializes the internal variables depending on
 *              on the sources selected for different clocks.
 ***************************************************************************/
void avalanche_clkc_init(unsigned int afeclk, unsigned int refclk, unsigned int xtal3in) {
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int avalanche_clkc_get_freq ( AVALANCHE_CLKC_ID_T clk_id) {
    switch(clk_id) {
        case CLKC_USB:
            return  48000000;
        case CLKC_VBUS:
            return 125000000 / 2;
        case CLKC_SYS:
            return 125000000;
        case CLKC_MIPS:
            return 211000000;
        case CLKC_ADSLSS:
            return 250000000;
        case CLKC_NUM:
            return 0;
    }
}

/****************************************************************************
 * FUNCTION: avalanche_clkc_set_freq
 ****************************************************************************
 * Description: The above routine is called to set the output_frequency of the
 *              selected clock(using clk_id) to the  required value given
 *              by the variable output_freq.
 * 
 * Returns     0           if the required frequency is set exactly
 *             1           if the frequency set is not exact but an approximate value
 *                         of the requested frequency
 *
 *             -1          In case of an error.
 *
 ***************************************************************************/
int avalanche_clkc_set_freq ( AVALANCHE_CLKC_ID_T clk_id, unsigned int output_freq) {
    return output_freq;
}
    
EXPORT_SYMBOL(sangam_reset_status);
EXPORT_SYMBOL(avalanche_clkc_init);
EXPORT_SYMBOL(avalanche_clkc_set_freq);
EXPORT_SYMBOL(avalanche_clkc_get_freq);

