cmd_drivers/isdn/isdn_fon5/stack/src/manu.o := /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/isdn/isdn_fon5/stack/src/.manu.o.d  -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.0/include -Iinclude  -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=74kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=74kc -Wa,--trap -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -g -fno-inline-functions-called-once -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include -Wall -Wextra -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/utils -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/mapper11 -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/dss1 -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/newd2 -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/ebene1/src -mlong-calls -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/ntmode -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/c20lib -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/isdn_ab/src -D_cdecl= -DTARGET_32BIT -DC_PASSIV -D__AR7__ -DCONFIG_VCTRLS_NUMBER=5 -DDEBUG_LEVEL= -DFRITZX -DNDEBUG -DCONFIG_FBOX_UBIK2=4 -DRM_MEMSUB -DCA_PRINTF=avm_DebugPrintf   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(manu)"  -D"KBUILD_MODNAME=KBUILD_STR(manu)"  -c -o drivers/isdn/isdn_fon5/stack/src/manu.o drivers/isdn/isdn_fon5/stack/src/manu.c

deps_drivers/isdn/isdn_fon5/stack/src/manu.o := \
  drivers/isdn/isdn_fon5/stack/src/manu.c \
    $(wildcard include/config/fbox/ubik2.h) \
  drivers/isdn/isdn_fon5/stack/src/manumain.c \
  drivers/isdn/isdn_fon5/stack/src/manuint.h \
  drivers/isdn/isdn_fon5/stack/src/basetype.h \
  include/linux/string.h \
    $(wildcard include/config/binary/printf.h) \
  include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
  include/linux/compiler-gcc4.h \
  include/linux/types.h \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/lbdaf.h) \
    $(wildcard include/config/phys/addr/t/64bit.h) \
    $(wildcard include/config/64bit.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/types.h \
    $(wildcard include/config/highmem.h) \
    $(wildcard include/config/64bit/phys/addr.h) \
  include/asm-generic/int-ll64.h \
  include/asm-generic/bitsperlong.h \
  include/linux/posix_types.h \
  include/linux/stddef.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/posix_types.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/sgidefs.h \
  /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.0/include/stdarg.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/string.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/cpu/r3000.h) \
  include/linux/kernel.h \
    $(wildcard include/config/preempt/voluntary.h) \
    $(wildcard include/config/debug/spinlock/sleep.h) \
    $(wildcard include/config/prove/locking.h) \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/dynamic/debug.h) \
    $(wildcard include/config/ring/buffer.h) \
    $(wildcard include/config/tracing.h) \
    $(wildcard include/config/numa.h) \
    $(wildcard include/config/ftrace/mcount/record.h) \
  include/linux/linkage.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/linkage.h \
  include/linux/bitops.h \
    $(wildcard include/config/generic/find/first/bit.h) \
    $(wildcard include/config/generic/find/last/bit.h) \
    $(wildcard include/config/generic/find/next/bit.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/bitops.h \
    $(wildcard include/config/mach/fusiv/mips1.h) \
    $(wildcard include/config/cpu/mipsr2.h) \
  include/linux/irqflags.h \
    $(wildcard include/config/trace/irqflags.h) \
    $(wildcard include/config/irqsoff/tracer.h) \
    $(wildcard include/config/preempt/tracer.h) \
    $(wildcard include/config/trace/irqflags/support.h) \
    $(wildcard include/config/x86.h) \
  include/linux/typecheck.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/irqflags.h \
    $(wildcard include/config/mips/mt/smtc.h) \
    $(wildcard include/config/irq/cpu.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/hazards.h \
    $(wildcard include/config/cpu/cavium/octeon.h) \
    $(wildcard include/config/cpu/mipsr1.h) \
    $(wildcard include/config/mach/alchemy.h) \
    $(wildcard include/config/cpu/loongson2.h) \
    $(wildcard include/config/cpu/r10000.h) \
    $(wildcard include/config/cpu/r5500.h) \
    $(wildcard include/config/cpu/rm9000.h) \
    $(wildcard include/config/cpu/sb1.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/cpu-features.h \
    $(wildcard include/config/smp.h) \
    $(wildcard include/config/cpu/mipsr2/irq/vi.h) \
    $(wildcard include/config/cpu/mipsr2/irq/ei.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/cpu.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/cpu-info.h \
    $(wildcard include/config/mips/mt/smp.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/cache.h \
    $(wildcard include/config/mips/l1/cache/shift.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros/kmalloc.h \
    $(wildcard include/config/dma/coherent.h) \
    $(wildcard include/config/kmalloc/minalign/64byte.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros/cpu-feature-overrides.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/barrier.h \
    $(wildcard include/config/cpu/has/sync.h) \
    $(wildcard include/config/sgi/ip28.h) \
    $(wildcard include/config/cpu/has/wb.h) \
    $(wildcard include/config/weak/ordering.h) \
    $(wildcard include/config/weak/reordering/beyond/llsc.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/bug.h \
    $(wildcard include/config/bug.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/break.h \
  include/asm-generic/bug.h \
    $(wildcard include/config/generic/bug.h) \
    $(wildcard include/config/generic/bug/relative/pointers.h) \
    $(wildcard include/config/debug/bugverbose.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/byteorder.h \
  include/linux/byteorder/big_endian.h \
  include/linux/swab.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/swab.h \
  include/linux/byteorder/generic.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/war.h \
    $(wildcard include/config/cpu/r4000/workarounds.h) \
    $(wildcard include/config/cpu/r4400/workarounds.h) \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros/war.h \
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
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/param.h \
    $(wildcard include/config/hz.h) \
  include/linux/dynamic_debug.h \
  include/linux/capi_oslib.h \
  drivers/isdn/isdn_fon5/stack/src/dconsts.h \
    $(wildcard include/config/vctrls/number.h) \
  drivers/isdn/isdn_fon5/stack/src/manu.h \
  drivers/isdn/isdn_fon5/stack/src/capi20.h \
  drivers/isdn/isdn_fon5/stack/src/cap20d.h \
  drivers/isdn/isdn_fon5/stack/src/cap20_pr.h \
  drivers/isdn/isdn_fon5/stack/src/map11_20.h \
  drivers/isdn/isdn_fon5/stack/src/cap20.h \
  drivers/isdn/isdn_fon5/stack/src/cap20b.h \
  drivers/isdn/isdn_fon5/stack/src/li.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/utils/lower.h \
  drivers/isdn/isdn_fon5/stack/src/messages.h \
  drivers/isdn/isdn_fon5/stack/src/queues.h \
  drivers/isdn/isdn_fon5/stack/src/channel.h \
  drivers/isdn/isdn_fon5/stack/src/e1.h \
  drivers/isdn/isdn_fon5/stack/src/b2.h \
  drivers/isdn/isdn_fon5/stack/src/b2_irq.h \
  drivers/isdn/isdn_fon5/stack/src/d3_bch.h \
  drivers/isdn/isdn_fon5/stack/src/bconsts.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/isdn_ab/src/capidef.h \
  drivers/isdn/isdn_fon5/stack/src/debug.h \
  drivers/isdn/isdn_fon5/stack/src/manuatm.h \
  drivers/isdn/isdn_fon5/stack/src/manusup.h \
  drivers/isdn/isdn_fon5/stack/src/trace.h \
  drivers/isdn/isdn_fon5/stack/src/manutro.h \
  drivers/isdn/isdn_fon5/stack/src/manuusa.h \
  drivers/isdn/isdn_fon5/stack/src/manuvcom.h \
  drivers/isdn/isdn_fon5/stack/src/manufx.h \
  drivers/isdn/isdn_fon5/stack/src/manuhard.h \
  drivers/isdn/isdn_fon5/stack/src/manu12.h \
  drivers/isdn/isdn_fon5/stack/src/manu13.h \
  drivers/isdn/isdn_fon5/stack/src/manudect.h \
  drivers/isdn/isdn_fon5/stack/src/manudeup.h \
  drivers/isdn/isdn_fon5/stack/src/manudepb.h \
  drivers/isdn/isdn_fon5/stack/src/manudets.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/utils/zugriff.h \
  include/linux/zugriff.h \
  drivers/isdn/isdn_fon5/stack/src/manu_debug.h \
  drivers/isdn/isdn_fon5/stack/src/manuatm.c \
  drivers/isdn/isdn_fon5/stack/src/manufx.c \
  drivers/isdn/isdn_fon5/stack/src/manufxi.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/isdn_ab/src/analogab.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/isdn_ab/src/pots.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/ebene1/src/blk.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/cap20_pr.h \
  drivers/isdn/isdn_fon5/stack/src/manusup.c \
  drivers/isdn/isdn_fon5/stack/src/manusupi.h \
  drivers/isdn/isdn_fon5/stack/src/manutro.c \
  drivers/isdn/isdn_fon5/stack/src/manutroi.h \
  drivers/isdn/isdn_fon5/stack/src/mem_sub.h \
  drivers/isdn/isdn_fon5/stack/src/d3_data.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/dss1/d3data.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/basetype.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/capi20.h \
  drivers/isdn/isdn_fon5/stack/src/err20.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/ntmode/d3n_capiinterface.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/ntmode/d3n_const.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/dconsts.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/ntmode/d3n_interface.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/d3_etsi.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/newd2/ext.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/channel.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include/memory.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/debug.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/newd2/d2l.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/ntmode/d3n_timer.h \
  drivers/isdn/isdn_fon5/stack/src/manuusa.c \
  drivers/isdn/isdn_fon5/stack/src/manuvcom.c \
  drivers/isdn/isdn_fon5/stack/src/manuvcoi.h \
  drivers/isdn/isdn_fon5/stack/src/manuhard.c \
  drivers/isdn/isdn_fon5/stack/src/manu12.c \
  drivers/isdn/isdn_fon5/stack/src/manu13.c \
    $(wildcard include/config/appl.h) \
  drivers/isdn/isdn_fon5/stack/src/manudect.c \
  drivers/isdn/isdn_fon5/stack/src/manudeup.c \
  drivers/isdn/isdn_fon5/stack/src/manudepb.c \
  drivers/isdn/isdn_fon5/stack/src/manudets.c \

drivers/isdn/isdn_fon5/stack/src/manu.o: $(deps_drivers/isdn/isdn_fon5/stack/src/manu.o)

$(deps_drivers/isdn/isdn_fon5/stack/src/manu.o):
