#include <linux/version.h>

#if LINUX_VERSION_CODE == KERNEL_VERSION(2,4,17)
# include <asm/avalanche/avalanche_map.h>
# include <asm/avalanche/generic/avalanche_misc.h>
# include <asm/avalanche/generic/avalanche_intc.h>
#  define ohio_interrupt_type_active_high	0
#  define ohio_interrupt_type_active_low 	1
#  define ohio_interrupt_type_edge			0
#  define ohio_interrupt_type_level			1
#  define ohioint_set_type(irq, type_trigger, type_polarity) \
		do { \
				avalanche_intr_type_set(irq, type_trigger); \
				avalanche_intr_polarity_set(irq, type_polarity); \
		} while (0) 
# include <asm/avalanche/sangam/sangam.h>
# include <asm/avalanche/sangam/hw_boot.h>
# include <asm/avalanche/sangam/hw_emif.h>
# include <asm/avalanche/sangam/hw_gpio.h>
#  define avm_gpio_ctrl(pin, mode, dir)	avalanche_gpio_ctrl(pin, mode, dir)
#  define avm_gpio_out_bit(pin, value)	avalanche_gpio_out_bit(pin, value)
#else
# if LINUX_VERSION_CODE == KERNEL_VERSION(2,6,13)
#if defined(CONFIG_MIPS_OHIO)
#  include <asm/mips-boards/ohio.h>
#  define AVALANCHE_EMIF_CONTROL_BASE 		OHIO_EMIF_BASE
#  define AVALANCHE_DEVICE_CONFIG_LATCH_BASE 	OHIO_DEVICE_CONFIG_BASE
#  include <asm/mach_avm.h>
#  include <asm/mips-boards/ohioint.h>
#  include <asm/mach-ohio/hw_boot.h>
#  include <asm/mach-ohio/hw_emif.h>
#elif defined(CONFIG_MIPS_AR7)
#  include <asm/mips-boards/ar7.h>
#  define AVALANCHE_EMIF_CONTROL_BASE 		    AR7_EMIF_BASE
#  define AVALANCHE_DEVICE_CONFIG_LATCH_BASE 	AR7_DEVICE_CONFIG_BASE
#  include <asm/mach_avm.h>
#  include <asm/mips-boards/ar7int.h>
#  include <asm/mach-ar7/hw_boot.h>
#  include <asm/mach-ar7/hw_emif.h>
#else
#error unknown Configuration: Support CONFIG_MIPS_AR7, CONFIG_MIPS_OHIO
#endif
#  define FUNCTIONAL_PIN			FUNCTION_PIN
# else
#  error "avm_piglet: Unknown kernel version!"
# endif
#endif

#define MODULE_NAME "avm_piglet"

