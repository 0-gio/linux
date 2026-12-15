cmd_arch/mips/kernel/head.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_7270plus-gcc_x86_64/usr/bin/mipsel-linux-gcc -Wp,-MD,arch/mips/kernel/.head.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ur8-gcc_x86_64/usr/bin/../lib/gcc/mipsel-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff94100000" -D"DATAOFFSET=0" -D__ASSEMBLY__ -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32  -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8 -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic       -c -o arch/mips/kernel/head.o arch/mips/kernel/head.S

deps_arch/mips/kernel/head.o := \
  arch/mips/kernel/head.S \
    $(wildcard include/config/mapped/kernel.h) \
    $(wildcard include/config/mips/mt/smtc.h) \
    $(wildcard include/config/cpu/has/dsp/ase.h) \
    $(wildcard include/config/64bit.h) \
    $(wildcard include/config/no/except/fill.h) \
    $(wildcard include/config/boot/raw.h) \
    $(wildcard include/config/image/cmdline/hack.h) \
    $(wildcard include/config/mips/ur8.h) \
    $(wildcard include/config/bdi/switch.h) \
    $(wildcard include/config/smp.h) \
  include/linux/init.h \
    $(wildcard include/config/ltq/br/opt.h) \
    $(wildcard include/config/ltq/sys/opt.h) \
    $(wildcard include/config/modules.h) \
    $(wildcard include/config/hotplug.h) \
  include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  include/linux/threads.h \
    $(wildcard include/config/nr/cpus.h) \
    $(wildcard include/config/base/small.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/addrspace.h \
    $(wildcard include/config/cpu/r8000.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8/spaces.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/spaces.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/dma/noncoherent.h) \
  include/linux/const.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/asm.h \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/cpu/has/prefetch.h) \
    $(wildcard include/config/sgi/ip28.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/sgidefs.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/asmmacro.h \
    $(wildcard include/config/cpu/mipsr2.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/hazards.h \
    $(wildcard include/config/cpu/cavium/octeon.h) \
    $(wildcard include/config/cpu/mipsr1.h) \
    $(wildcard include/config/mach/alchemy.h) \
    $(wildcard include/config/cpu/loongson2.h) \
    $(wildcard include/config/cpu/r10000.h) \
    $(wildcard include/config/cpu/r5500.h) \
    $(wildcard include/config/cpu/rm9000.h) \
    $(wildcard include/config/cpu/sb1.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/asmmacro-32.h \
  include/asm/asm-offsets.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/regdef.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/fpregdef.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mipsregs.h \
    $(wildcard include/config/cpu/vr41xx.h) \
    $(wildcard include/config/page/size/4kb.h) \
    $(wildcard include/config/page/size/8kb.h) \
    $(wildcard include/config/page/size/16kb.h) \
    $(wildcard include/config/page/size/32kb.h) \
    $(wildcard include/config/page/size/64kb.h) \
    $(wildcard include/config/hugetlb/page.h) \
  include/linux/linkage.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/linkage.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/war.h \
    $(wildcard include/config/cpu/r4000/workarounds.h) \
    $(wildcard include/config/cpu/r4400/workarounds.h) \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8/war.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/irqflags.h \
    $(wildcard include/config/avm/simple/profiling.h) \
    $(wildcard include/config/avm/simple/profiling/irq/on/off.h) \
    $(wildcard include/config/irq/cpu.h) \
    $(wildcard include/config/trace/irqflags.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/page.h \
    $(wildcard include/config/64bit/phys/addr.h) \
    $(wildcard include/config/cpu/mips32.h) \
    $(wildcard include/config/flatmem.h) \
    $(wildcard include/config/sparsemem.h) \
    $(wildcard include/config/need/multiple/nodes.h) \
  include/asm-generic/memory_model.h \
    $(wildcard include/config/discontigmem.h) \
    $(wildcard include/config/sparsemem/vmemmap.h) \
  include/asm-generic/getorder.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/pgtable-bits.h \
    $(wildcard include/config/cpu/r3000.h) \
    $(wildcard include/config/cpu/tx39xx.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/stackframe.h \
    $(wildcard include/config/cpu/has/smartmips.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/kernel-entry-init.h \

arch/mips/kernel/head.o: $(deps_arch/mips/kernel/head.o)

$(deps_arch/mips/kernel/head.o):
