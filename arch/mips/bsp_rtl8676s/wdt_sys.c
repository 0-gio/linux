#include <linux/module.h>
#include <linux/delay.h>
#include <linux/jiffies.h> 
#include <linux/timer.h>

#include <bspchip.h>

#define MODULE_NAME "WDT_SYS"
#define dbg(fmt, args...) //printk(fmt, ##args)

// watchdog register : 0xB800311C
#define WDT_ENABLE (0x1 << 23 | (0x3 << 21)) // OVERFLOW select max value and clear watchdog
#define WDT_DISABLE	(0xA5 << 24 | 0x1 << 23) // 0xA5 is disable pattern

static void wdt_timer_reset(unsigned long data);
struct timer_list wdt_tmr;

static void wdt_timer_reset(unsigned long data)
{
	REG32(BSP_WDTCNR) = WDT_ENABLE;
	dbg("WDT : %X \n", REG32(BSP_WDTCNR));
	mod_timer(&wdt_tmr, jiffies + msecs_to_jiffies(50));
}

static int __init wdt_sys_init(void)
{
	// Init. Watchdog system monitor
	init_timer(&wdt_tmr);
	wdt_tmr.data = 0;
	wdt_tmr.function = &wdt_timer_reset;	
	wdt_tmr.expires = jiffies + msecs_to_jiffies(50); // start the timer after 30 sec
	add_timer(&wdt_tmr);
	printk(KERN_INFO MODULE_NAME" : module loaded\n");
    return 0;
}

static void __exit wdt_sys_exit(void)
{
		if (timer_pending(&wdt_tmr))
			del_timer_sync(&wdt_tmr);
		// Disable Watchdog timer
		REG32(BSP_WDTCNR) = WDT_DISABLE;
		printk(KERN_INFO MODULE_NAME" : module unloaded\n");

}

// init and cleanup functions 
module_init(wdt_sys_init);
module_exit(wdt_sys_exit);


