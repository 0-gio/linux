
#define __IRAM	__attribute__ ((__section__(".iram")))
/* #define __IRAM */
#define __4K_IRAM __attribute__ ((__section__(".iram")))
/* #define __4K_IRAM */
#define __DRAM __attribute__ ((__section__(".dram")))

/* #define __DRAM */
#define __IRAM_USB_HIGH		/*noinline __attribute__ ((__section__(".iram-usb-high")))*/
#define __IRAM_USB_MIDDLE	/*noinline __attribute__ ((__section__(".iram-usb-middle")))*/
#define __IRAM_USB_LOW		/*noinline __attribute__ ((__section__(".iram-usb-low")))*/
#define __IRAM_SYS_HIGH		noinline __attribute__ ((__section__(".iram-sys-high")))
#define __IRAM_SYS_MIDDLE	noinline __attribute__ ((__section__(".iram-sys-middle")))
#define __IRAM_PP_HIGH		noinline __attribute__ ((__section__(".iram-pp-high")))
#define __IRAM_PP_MIDDLE	noinline __attribute__ ((__section__(".iram-pp-middle")))
#define __IRAM_PP_LOW		noinline __attribute__ ((__section__(".iram-pp-low")))

#define __IRAM_NOPP __attribute__ ((__section__(".iramnopp")))
#define __IRAM_SAR __IRAM_NOPP
#define __IRAM_NIC __IRAM_NOPP
#ifdef CONFIG_RTL8681_PTM
#define __IRAM_PTM __IRAM_NOPP
#endif
#ifdef CONFIG_ETHWAN
#define __SRAM __attribute__ ((__section__(".sram")))
#endif 
