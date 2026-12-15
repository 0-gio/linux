cmd_lib/zlib_inflate/inflate.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-Fritz_Box_7390-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,lib/zlib_inflate/.inflate.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -D__KERNEL__ -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include -include include/linux/autoconf.h  -DNEW_CONFIG -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/include -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-error=unused-but-set-variable -O1 -ffunction-sections -freorder-blocks-and-partition -Werror-implicit-function-declaration -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=24kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=24kc -Wa,--trap -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic -D"VMLINUX_LOAD_ADDRESS=0xffffffff80010000" -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fwrapv  -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(inflate)"  -D"KBUILD_MODNAME=KBUILD_STR(zlib_inflate)"  -c -o lib/zlib_inflate/inflate.o lib/zlib_inflate/inflate.c

deps_lib/zlib_inflate/inflate.o := \
  lib/zlib_inflate/inflate.c \
  include/linux/zutil.h \
  include/linux/zlib.h \
  include/linux/zconf.h \
  include/linux/string.h \
  include/linux/compiler.h \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  include/linux/compiler-gcc4.h \
  include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
  include/linux/types.h \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/lbd.h) \
    $(wildcard include/config/lsf.h) \
    $(wildcard include/config/phys/addr/t/64bit.h) \
  include/linux/posix_types.h \
  include/linux/stddef.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/posix_types.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sgidefs.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/types.h \
    $(wildcard include/config/highmem.h) \
    $(wildcard include/config/64bit/phys/addr.h) \
    $(wildcard include/config/64bit.h) \
  include/asm-generic/int-ll64.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/string.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/cpu/r3000.h) \
  include/linux/kernel.h \
    $(wildcard include/config/preempt/voluntary.h) \
    $(wildcard include/config/debug/spinlock/sleep.h) \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/dynamic/printk/debug.h) \
    $(wildcard include/config/numa.h) \
    $(wildcard include/config/ftrace/mcount/record.h) \
  /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include/stdarg.h \
  include/linux/linkage.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/linkage.h \
  include/linux/bitops.h \
    $(wildcard include/config/generic/find/first/bit.h) \
    $(wildcard include/config/generic/find/next/bit.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h \
    $(wildcard include/config/mach/fusiv/mips1.h) \
    $(wildcard include/config/cpu/mipsr2.h) \
  include/linux/irqflags.h \
    $(wildcard include/config/trace/irqflags.h) \
    $(wildcard include/config/irqsoff/tracer.h) \
    $(wildcard include/config/preempt/tracer.h) \
    $(wildcard include/config/trace/irqflags/support.h) \
    $(wildcard include/config/x86.h) \
  include/linux/typecheck.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h \
    $(wildcard include/config/mips/mt/smtc.h) \
    $(wildcard include/config/irq/cpu.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h \
    $(wildcard include/config/cpu/mipsr1.h) \
    $(wildcard include/config/cpu/r10000.h) \
    $(wildcard include/config/cpu/rm9000.h) \
    $(wildcard include/config/cpu/sb1.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-features.h \
    $(wildcard include/config/smp.h) \
    $(wildcard include/config/cpu/mipsr2/irq/vi.h) \
    $(wildcard include/config/cpu/mipsr2/irq/ei.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-info.h \
    $(wildcard include/config/mips/mt/smp.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cache.h \
    $(wildcard include/config/mips/l1/cache/shift.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/kmalloc.h \
    $(wildcard include/config/dma/coherent.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv/cpu-feature-overrides.h \
    $(wildcard include/config/cpu/mips32.h) \
    $(wildcard include/config/cpu/has/llsc.h) \
    $(wildcard include/config/cpu/mips64.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/barrier.h \
    $(wildcard include/config/cpu/has/sync.h) \
    $(wildcard include/config/sgi/ip28.h) \
    $(wildcard include/config/cpu/has/wb.h) \
    $(wildcard include/config/weak/ordering.h) \
    $(wildcard include/config/weak/reordering/beyond/llsc.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h \
    $(wildcard include/config/bug.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/break.h \
  include/asm-generic/bug.h \
    $(wildcard include/config/generic/bug.h) \
    $(wildcard include/config/debug/bugverbose.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/byteorder.h \
    $(wildcard include/config/cpu/mips64/r2.h) \
  include/linux/byteorder.h \
  include/linux/swab.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/war.h \
    $(wildcard include/config/cpu/r4000/workarounds.h) \
    $(wildcard include/config/cpu/r4400/workarounds.h) \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv/war.h \
  include/asm-generic/bitops/non-atomic.h \
  include/asm-generic/bitops/fls64.h \
  include/asm-generic/bitops/ffz.h \
  include/asm-generic/bitops/find.h \
  include/asm-generic/bitops/sched.h \
  include/asm-generic/bitops/hweight.h \
  include/asm-generic/bitops/ext2-non-atomic.h \
  include/asm-generic/bitops/le.h \
  include/asm-generic/bitops/ext2-atomic.h \
  include/asm-generic/bitops/minix.h \
  include/linux/log2.h \
    $(wildcard include/config/arch/has/ilog2/u32.h) \
    $(wildcard include/config/arch/has/ilog2/u64.h) \
  include/linux/ratelimit.h \
  include/linux/param.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/param.h \
    $(wildcard include/config/hz.h) \
  include/linux/dynamic_printk.h \
  lib/zlib_inflate/inftrees.h \
  lib/zlib_inflate/inflate.h \
  lib/zlib_inflate/inffast.h \
  lib/zlib_inflate/infutil.h \
  lib/zlib_inflate/inffixed.h \

lib/zlib_inflate/inflate.o: $(deps_lib/zlib_inflate/inflate.o)

$(deps_lib/zlib_inflate/inflate.o):
