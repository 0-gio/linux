#include <linux/clocksource.h>
#include <linux/init.h>
#include <asm/time.h>
#include "bspchip.h"

static cycle_t c0_hpt_read(struct clocksource *cs)
{
	return read_c0_count();
}

static struct clocksource clocksource_rlx = {
	.name  = "processor",
	.read  = c0_hpt_read,
	.mask  = CLOCKSOURCE_MASK(32),
	.flags  = CLOCK_SOURCE_IS_CONTINUOUS,
	.shift  = 30
};

static u32 board_CPU_freq(void) {
        return ((REG32(BSP_SCCR) & 0xff) + 2)*25*1000000;
}

int __init rlx_clocksource_init(void)
{
	u32 c;
	c = read_c0_cause();
	c &= ~(1<<27);
	write_c0_cause(c);

	clocksource_rlx.rating = board_CPU_freq() / 1000000;
	clocksource_rlx.mult = clocksource_hz2mult(board_CPU_freq(), clocksource_rlx.shift);

	clocksource_register(&clocksource_rlx);

	return 0;
}

module_init(rlx_clocksource_init);

