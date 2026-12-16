#ifndef _mach_avm_h_
#define _mach_avm_h_

#include <avm/enh/reboot_status.h>
/*------------------------------------------------------------------------------------------*\
 * 240-254 char	LOCAL/EXPERIMENTAL USE
 * 240-254 block	LOCAL/EXPERIMENTAL USE
 *         Allocated for local/experimental use.  For devices not
 *         assigned official numbers, these ranges should be
 *         used in order to avoid conflicting with future assignments.
\*------------------------------------------------------------------------------------------*/
#define AVM_DECT_IO_MAJOR	    227
#define AVM_USERMAN_MAJOR	    228
#define KDSLD_USERMAN_MAJOR	    229
#define AVM_TIATM_MAJOR         230
#define TFFS_MAJOR              240
#define AVM_EVENT_MAJOR         241
#define WATCHDOG_MAJOR          242
#define KDSLD_MAJOR             243
#define KDSLDPTRACE_MAJOR       244
#define UBIK_MAJOR              245
#define DEBUG_TRACE_MAJOR       246
#define AVM_LED_MAJOR           247
#define AVM_I2C_MAJOR           248
#define YAFFS                   249
#define AVM_AUDIO_MAJOR         250
#define AVM_NEW_LED_MAJOR       251
#define AVM_POWER_MAJOR         252
#define AVM_VINAX_MAJOR		    253
#define AVM_HSK_MAJOR		    254
#define AVM_NET_TRACE_MAJOR     255
#define AVM_ATH_EEPROM              239

/*------------------------------------------------------------------------------------------*\
 * zusaetzlich folgende:
 *
 * 207 char	Compaq ProLiant health feature indicate
 * 220 char	Myricom Myrinet "GM" board
 * 224 char	A2232 serial card
 * 225 char	A2232 serial card (alternate devices)
 * 227 char	IBM 3270 terminal Unix tty access
 * 228 char	IBM 3270 terminal block-mode access
 * 229 char	IBM iSeries virtual console
 * 230 char	IBM iSeries virtual tape
 *
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
#define MAX_ENV_ENTRY               256

#if defined(CONFIG_ARCH_PUMA5) || defined(CONFIG_MACH_PUMA6)
/*--------------------------------------------------------------------------------*\
 * PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  PUMA  
\*--------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
enum _avm_clock_id {
    avm_clock_id_non        = 0x00,
    avm_clock_id_cpu        = 0x01,
    avm_clock_id_system     = 0x02, /*--- DDR and fast-peripherals ---*/
    avm_clock_id_usb        = 0x04,
    avm_clock_id_docsis     = 0x08,
    avm_clock_id_gmii       = 0x10,
    avm_clock_id_vlynq      = 0x20, /*--- vlynq and slow peripherals ---*/
    avm_clock_id_vbus       = 0x40, /*--- vlynq and slow peripherals ---*/
    avm_clock_id_sflash     = 0x80,
    avm_clock_id_tdm        = 0x100
};

extern unsigned int puma_get_clock(enum _avm_clock_id clock_id);
extern unsigned int puma_set_clock(enum _avm_clock_id clock_id, unsigned int clk);

#define avm_get_clock               puma_get_clock
#define avm_set_clock               puma_set_clock
#if defined(CONFIG_ARCH_PUMA5)
#include <arch-avalanche/puma5/puma5.h>
#elif defined(CONFIG_MACH_PUMA6)
#include <arch-avalanche/puma6/puma6.h>
#endif/*--- #elif defined(CONFIG_MACH_PUMA6) ---*/

#include <mach/hw_gpio.h>
/*--- #include <asm/gpio.h> ---*/

#define avm_gpio_init        puma_gpio_init
#define avm_gpio_ctrl        puma_gpio_ctrl
#define avm_gpio_out_bit     puma_gpio_out_bit
#define avm_gpio_in_bit      puma_gpio_in_bit

#endif/*--- #ifdef CONFIG_ARCH_PUMA5 ---*/

#if defined(CONFIG_X86)
#include <linux/cpufreq.h>

typedef enum _hw_gpio_function {
    FUNCTIONAL_PIN = 0,
    GPIO_PIN = 1
} GPIO_MODE;

typedef enum _hw_gpio_direction {
    GPIO_OUTPUT_PIN = 0,
    GPIO_INPUT_PIN = 1
}GPIO_DIR;

int x86_gpio_ctrl(unsigned int gpio_pin, enum _hw_gpio_function pin_mode, enum _hw_gpio_direction pin_dir);
int x86_gpio_out_bit(unsigned int gpio_pin, int value);
int x86_gpio_in_bit(unsigned int gpio_pin);
void __deprecated *x86_gpioin_regbase(unsigned int gpio_pin);

#define avm_gpio_ctrl        x86_gpio_ctrl
#define avm_gpio_out_bit     x86_gpio_out_bit
#define avm_gpio_in_bit      x86_gpio_in_bit
#define avm_gpioin_regbase   x86_gpioin_regbase


/**--------------------------------------------------------------------------------**\
 * only use for x86_gpio_bitbang_in_bit() or x86_gpio_bitbang_out_bit()
 * you know what you do !
\**--------------------------------------------------------------------------------**/
void *x86_gpio_get_bitbang_handle(unsigned int gpio_pin);

/**--------------------------------------------------------------------------------**\
 * free handle
\**--------------------------------------------------------------------------------**/
void x86_gpio_put_bitbang_handle(void *handle);
int x86_gpio_bitbang_in_bit(void *handle);

/**--------------------------------------------------------------------------------**\
\**--------------------------------------------------------------------------------**/
void x86_gpio_bitbang_out_bit(void *handle, unsigned int set);

#define avm_gpio_get_bitbang_handle x86_gpio_get_bitbang_handle
#define avm_gpio_put_bitbang_handle x86_gpio_put_bitbang_handle
#define avm_gpio_bitbang_in_bit     x86_gpio_bitbang_in_bit
#define avm_gpio_bitbang_out_bit    x86_gpio_bitbang_out_bit

enum _avm_clock_id {
    avm_clock_id_cpu        = 0x01,
};
/**--------------------------------------------------------------------------------**\
\**--------------------------------------------------------------------------------**/
static inline unsigned int x86_get_clock(enum _avm_clock_id clock_id){
    unsigned int cpufreq = 0;
    if(clock_id == avm_clock_id_cpu) {
        cpufreq = cpufreq_quick_get(raw_smp_processor_id());
        if(cpufreq == 0) {
            cpufreq= cpu_khz;
        }
        cpufreq *= 1000;
    }
    return cpufreq;
}
/**--------------------------------------------------------------------------------**\
\**--------------------------------------------------------------------------------**/
static inline unsigned int x86_set_clock(enum _avm_clock_id clock_id __attribute__((unused)), unsigned int clk __attribute__((unused))){ return -1;}

#define avm_get_clock               x86_get_clock
#define avm_set_clock               x86_set_clock

static inline unsigned int avm_get_cycles(void) {
    register unsigned long ts;
    rdtscl(ts);
    return ts;
}
#define avm_get_cyclefreq()          avm_get_clock(avm_clock_id_cpu)
#define avm_cycles_cpuclock_depend() (1)

#endif

#endif /*--- #ifndef _mach_avm_h_ ---*/
