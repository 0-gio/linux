cmd_drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_3370-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/net/avm_cpmac/ifx_ar9/.ifxmips_7port_eth_sw.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-vr9-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=34kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=34kc -Wa,--trap -Iarch/mips/include/asm/mach-infineon -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -DCPMAC_SIGNAL_CONGESTION -DCPPHY_USE_SWITCH -Wall -Wextra -Werror -DAVM_CPMAC_VERSION="\"`svn info drivers/net/avm_cpmac | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"` - Revision `svnversion -cn drivers/net/avm_cpmac` - `date +\"%a %e.%m.%Y %H:%M:%S\"` \""   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(ifxmips_7port_eth_sw)"  -D"KBUILD_MODNAME=KBUILD_STR(avm_cpmac)"  -c -o drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.o drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.c

deps_drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.o := \
  drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.c \
    $(wildcard include/config/reload/phy/fw.h) \
    $(wildcard include/config/version.h) \
    $(wildcard include/config/hz.h) \
    $(wildcard include/config/mac5.h) \
    $(wildcard include/config/avm/pa.h) \
    $(wildcard include/config/ip/multicast/fastforward.h) \
  include/linux/module.h \
    $(wildcard include/config/modules.h) \
    $(wildcard include/config/modversions.h) \
    $(wildcard include/config/unused/symbols.h) \
    $(wildcard include/config/generic/bug.h) \
    $(wildcard include/config/kallsyms.h) \
    $(wildcard include/config/tracepoints.h) \
    $(wildcard include/config/tracing.h) \
    $(wildcard include/config/event/tracing.h) \
    $(wildcard include/config/ftrace/mcount/record.h) \
    $(wildcard include/config/module/unload.h) \
    $(wildcard include/config/smp.h) \
    $(wildcard include/config/constructors.h) \
    $(wildcard include/config/sysfs.h) \
  include/linux/list.h \
    $(wildcard include/config/debug/list.h) \
  include/linux/stddef.h \
  include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
  include/linux/compiler-gcc4.h \
  include/linux/poison.h \
    $(wildcard include/config/illegal/pointer/value.h) \
  include/linux/prefetch.h \
  include/linux/types.h \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/lbdaf.h) \
    $(wildcard include/config/phys/addr/t/64bit.h) \
    $(wildcard include/config/64bit.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/types.h \
    $(wildcard include/config/highmem.h) \
    $(wildcard include/config/64bit/phys/addr.h) \
  include/asm-generic/int-ll64.h \
  include/asm-generic/bitsperlong.h \
  include/linux/posix_types.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/posix_types.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/sgidefs.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/processor.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/cpu/cavium/octeon.h) \
    $(wildcard include/config/cavium/octeon/cvmseg/size.h) \
    $(wildcard include/config/mips/mt/fpaff.h) \
    $(wildcard include/config/cpu/has/prefetch.h) \
  include/linux/cpumask.h \
    $(wildcard include/config/cpumask/offstack.h) \
    $(wildcard include/config/hotplug/cpu.h) \
    $(wildcard include/config/debug/per/cpu/maps.h) \
    $(wildcard include/config/disable/obsolete/cpumask/functions.h) \
  include/linux/kernel.h \
    $(wildcard include/config/preempt/voluntary.h) \
    $(wildcard include/config/debug/spinlock/sleep.h) \
    $(wildcard include/config/prove/locking.h) \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/dynamic/debug.h) \
    $(wildcard include/config/ring/buffer.h) \
    $(wildcard include/config/numa.h) \
  /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-vr9-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include/stdarg.h \
  include/linux/linkage.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/linkage.h \
  include/linux/bitops.h \
    $(wildcard include/config/generic/find/first/bit.h) \
    $(wildcard include/config/generic/find/last/bit.h) \
    $(wildcard include/config/generic/find/next/bit.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/bitops.h \
    $(wildcard include/config/mach/fusiv/mips1.h) \
    $(wildcard include/config/cpu/mipsr2.h) \
  include/linux/irqflags.h \
    $(wildcard include/config/trace/irqflags.h) \
    $(wildcard include/config/irqsoff/tracer.h) \
    $(wildcard include/config/preempt/tracer.h) \
    $(wildcard include/config/trace/irqflags/support.h) \
    $(wildcard include/config/x86.h) \
  include/linux/typecheck.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/irqflags.h \
    $(wildcard include/config/avm/simple/profiling.h) \
    $(wildcard include/config/mips/mt/smtc.h) \
    $(wildcard include/config/avm/simple/profiling/irq/on/off.h) \
    $(wildcard include/config/irq/cpu.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/hazards.h \
    $(wildcard include/config/cpu/mipsr1.h) \
    $(wildcard include/config/mach/alchemy.h) \
    $(wildcard include/config/cpu/loongson2.h) \
    $(wildcard include/config/cpu/r10000.h) \
    $(wildcard include/config/cpu/r5500.h) \
    $(wildcard include/config/cpu/rm9000.h) \
    $(wildcard include/config/cpu/sb1.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cpu-features.h \
    $(wildcard include/config/cpu/mipsr2/irq/vi.h) \
    $(wildcard include/config/cpu/mipsr2/irq/ei.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cpu.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cpu-info.h \
    $(wildcard include/config/mips/mt/smp.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cache.h \
    $(wildcard include/config/mips/l1/cache/shift.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/kmalloc.h \
    $(wildcard include/config/dma/coherent.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/cpu-feature-overrides.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/barrier.h \
    $(wildcard include/config/cpu/has/sync.h) \
    $(wildcard include/config/sgi/ip28.h) \
    $(wildcard include/config/cpu/has/wb.h) \
    $(wildcard include/config/weak/ordering.h) \
    $(wildcard include/config/weak/reordering/beyond/llsc.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/bug.h \
    $(wildcard include/config/bug.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/break.h \
  include/asm-generic/bug.h \
    $(wildcard include/config/generic/bug/relative/pointers.h) \
    $(wildcard include/config/debug/bugverbose.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/byteorder.h \
  include/linux/byteorder/big_endian.h \
  include/linux/swab.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/swab.h \
  include/linux/byteorder/generic.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/war.h \
    $(wildcard include/config/cpu/r4000/workarounds.h) \
    $(wildcard include/config/cpu/r4400/workarounds.h) \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
  arch/mips/include/asm/mach-infineon/war.h \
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
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/param.h \
  include/linux/dynamic_debug.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/div64.h \
  include/asm-generic/div64.h \
  include/linux/threads.h \
    $(wildcard include/config/nr/cpus.h) \
    $(wildcard include/config/base/small.h) \
  include/linux/bitmap.h \
  include/linux/string.h \
    $(wildcard include/config/binary/printf.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/string.h \
    $(wildcard include/config/cpu/r3000.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cachectl.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mipsregs.h \
    $(wildcard include/config/cpu/vr41xx.h) \
    $(wildcard include/config/page/size/4kb.h) \
    $(wildcard include/config/page/size/8kb.h) \
    $(wildcard include/config/page/size/16kb.h) \
    $(wildcard include/config/page/size/32kb.h) \
    $(wildcard include/config/page/size/64kb.h) \
    $(wildcard include/config/hugetlb/page.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/prefetch.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/system.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/addrspace.h \
    $(wildcard include/config/cpu/r8000.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/spaces.h \
    $(wildcard include/config/dma/noncoherent.h) \
  include/linux/const.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cmpxchg.h \
  include/asm-generic/cmpxchg-local.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/dsp.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/watch.h \
    $(wildcard include/config/hardware/watchpoints.h) \
  include/linux/stat.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/stat.h \
  include/linux/time.h \
    $(wildcard include/config/arch/uses/gettimeoffset.h) \
  include/linux/cache.h \
    $(wildcard include/config/arch/has/cache/line/size.h) \
  include/linux/seqlock.h \
  include/linux/spinlock.h \
    $(wildcard include/config/debug/spinlock.h) \
    $(wildcard include/config/generic/lockbreak.h) \
    $(wildcard include/config/preempt.h) \
    $(wildcard include/config/debug/lock/alloc.h) \
  include/linux/preempt.h \
    $(wildcard include/config/debug/preempt.h) \
    $(wildcard include/config/preempt/notifiers.h) \
  include/linux/thread_info.h \
    $(wildcard include/config/compat.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/thread_info.h \
    $(wildcard include/config/thread/size/order.h) \
    $(wildcard include/config/debug/stack/usage.h) \
    $(wildcard include/config/mips32/o32.h) \
    $(wildcard include/config/mips32/n32.h) \
  include/linux/stringify.h \
  include/linux/bottom_half.h \
  include/linux/spinlock_types.h \
  include/linux/spinlock_types_up.h \
  include/linux/lockdep.h \
    $(wildcard include/config/lockdep.h) \
    $(wildcard include/config/lock/stat.h) \
    $(wildcard include/config/generic/hardirqs.h) \
  include/linux/spinlock_up.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/atomic.h \
  include/asm-generic/atomic-long.h \
  include/linux/spinlock_api_up.h \
  include/linux/math64.h \
  include/linux/kmod.h \
  include/linux/gfp.h \
    $(wildcard include/config/kmemcheck.h) \
    $(wildcard include/config/zone/dma.h) \
    $(wildcard include/config/zone/dma32.h) \
    $(wildcard include/config/debug/vm.h) \
  include/linux/mmzone.h \
    $(wildcard include/config/force/max/zoneorder.h) \
    $(wildcard include/config/memory/hotplug.h) \
    $(wildcard include/config/sparsemem.h) \
    $(wildcard include/config/arch/populates/node/map.h) \
    $(wildcard include/config/discontigmem.h) \
    $(wildcard include/config/flat/node/mem/map.h) \
    $(wildcard include/config/cgroup/mem/res/ctlr.h) \
    $(wildcard include/config/have/memory/present.h) \
    $(wildcard include/config/need/node/memmap/size.h) \
    $(wildcard include/config/need/multiple/nodes.h) \
    $(wildcard include/config/have/arch/early/pfn/to/nid.h) \
    $(wildcard include/config/flatmem.h) \
    $(wildcard include/config/sparsemem/extreme.h) \
    $(wildcard include/config/nodes/span/other/nodes.h) \
    $(wildcard include/config/holes/in/zone.h) \
    $(wildcard include/config/arch/has/holes/memorymodel.h) \
  include/linux/wait.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/current.h \
  include/linux/numa.h \
    $(wildcard include/config/nodes/shift.h) \
  include/linux/init.h \
    $(wildcard include/config/ltq/br/opt.h) \
    $(wildcard include/config/ltq/sys/opt.h) \
    $(wildcard include/config/hotplug.h) \
  include/linux/nodemask.h \
  include/linux/pageblock-flags.h \
    $(wildcard include/config/hugetlb/page/size/variable.h) \
  include/linux/bounds.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/page.h \
    $(wildcard include/config/cpu/mips32.h) \
  include/linux/pfn.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/io.h \
  include/asm-generic/iomap.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/pgtable-bits.h \
    $(wildcard include/config/cpu/tx39xx.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/ioremap.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/mangle-port.h \
    $(wildcard include/config/swap/io/space.h) \
  include/asm-generic/memory_model.h \
    $(wildcard include/config/sparsemem/vmemmap.h) \
  include/asm-generic/getorder.h \
  include/linux/memory_hotplug.h \
    $(wildcard include/config/have/arch/nodedata/extension.h) \
    $(wildcard include/config/memory/hotremove.h) \
  include/linux/notifier.h \
  include/linux/errno.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/errno.h \
  include/asm-generic/errno-base.h \
  include/linux/mutex.h \
    $(wildcard include/config/debug/mutexes.h) \
  include/linux/rwsem.h \
    $(wildcard include/config/rwsem/generic/spinlock.h) \
  include/linux/rwsem-spinlock.h \
  include/linux/srcu.h \
  include/linux/topology.h \
    $(wildcard include/config/sched/smt.h) \
    $(wildcard include/config/sched/mc.h) \
  include/linux/smp.h \
    $(wildcard include/config/use/generic/smp/helpers.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/topology.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/topology.h \
  include/asm-generic/topology.h \
  include/linux/mmdebug.h \
    $(wildcard include/config/debug/virtual.h) \
  include/linux/elf.h \
  include/linux/elf-em.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/elf.h \
    $(wildcard include/config/mips32/compat.h) \
  include/linux/kobject.h \
  include/linux/sysfs.h \
  include/linux/kref.h \
  include/linux/moduleparam.h \
    $(wildcard include/config/alpha.h) \
    $(wildcard include/config/ia64.h) \
    $(wildcard include/config/ppc64.h) \
  include/linux/tracepoint.h \
  include/linux/rcupdate.h \
    $(wildcard include/config/tree/preempt/rcu.h) \
    $(wildcard include/config/tree/rcu.h) \
  include/linux/completion.h \
  include/linux/rcutree.h \
    $(wildcard include/config/no/hz.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/local.h \
  include/linux/percpu.h \
    $(wildcard include/config/have/legacy/per/cpu/area.h) \
    $(wildcard include/config/need/per/cpu/embed/first/chunk.h) \
    $(wildcard include/config/need/per/cpu/page/first/chunk.h) \
    $(wildcard include/config/debug/kmemleak.h) \
    $(wildcard include/config/have/setup/per/cpu/area.h) \
  include/linux/slab.h \
    $(wildcard include/config/slab/debug.h) \
    $(wildcard include/config/debug/objects.h) \
    $(wildcard include/config/slub.h) \
    $(wildcard include/config/slob.h) \
    $(wildcard include/config/debug/slab.h) \
  include/linux/slab_def.h \
    $(wildcard include/config/kmemtrace.h) \
  include/linux/kmemtrace.h \
  include/trace/events/kmem.h \
  include/trace/define_trace.h \
  include/linux/kmalloc_sizes.h \
    $(wildcard include/config/ath/2x8.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/percpu.h \
  include/asm-generic/percpu.h \
  include/linux/percpu-defs.h \
    $(wildcard include/config/debug/force/weak/per/cpu.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/module.h \
    $(wildcard include/config/cpu/mips32/r1.h) \
    $(wildcard include/config/cpu/mips32/r2.h) \
    $(wildcard include/config/cpu/mips/24k.h) \
    $(wildcard include/config/cpu/mips/34k.h) \
    $(wildcard include/config/cpu/mips/74k.h) \
    $(wildcard include/config/cpu/mips64/r1.h) \
    $(wildcard include/config/cpu/mips64/r2.h) \
    $(wildcard include/config/cpu/r4300.h) \
    $(wildcard include/config/cpu/r4x00.h) \
    $(wildcard include/config/cpu/tx49xx.h) \
    $(wildcard include/config/cpu/r5000.h) \
    $(wildcard include/config/cpu/r5432.h) \
    $(wildcard include/config/cpu/r6000.h) \
    $(wildcard include/config/cpu/nevada.h) \
    $(wildcard include/config/cpu/rm7000.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/uaccess.h \
  include/trace/events/module.h \
  include/linux/netdevice.h \
    $(wildcard include/config/dcb.h) \
    $(wildcard include/config/wlan/80211.h) \
    $(wildcard include/config/ax25.h) \
    $(wildcard include/config/mac80211/mesh.h) \
    $(wildcard include/config/tr.h) \
    $(wildcard include/config/net/ipip.h) \
    $(wildcard include/config/net/ipgre.h) \
    $(wildcard include/config/ipv6/sit.h) \
    $(wildcard include/config/ipv6/tunnel.h) \
    $(wildcard include/config/netpoll.h) \
    $(wildcard include/config/net/poll/controller.h) \
    $(wildcard include/config/fcoe.h) \
    $(wildcard include/config/wireless/ext.h) \
    $(wildcard include/config/net/dsa.h) \
    $(wildcard include/config/net/ns.h) \
    $(wildcard include/config/net/dsa/tag/dsa.h) \
    $(wildcard include/config/net/dsa/tag/trailer.h) \
    $(wildcard include/config/netpoll/trap.h) \
    $(wildcard include/config/proc/fs.h) \
  include/linux/if.h \
  include/linux/socket.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/socket.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/sockios.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/ioctl.h \
  include/asm-generic/ioctl.h \
  include/linux/sockios.h \
    $(wildcard include/config/ifx/igmp/snooping.h) \
  include/linux/uio.h \
  include/linux/hdlc/ioctl.h \
  include/linux/if_ether.h \
    $(wildcard include/config/sysctl.h) \
  include/linux/skbuff.h \
    $(wildcard include/config/imq.h) \
    $(wildcard include/config/generic/conntrack.h) \
    $(wildcard include/config/fusiv/kernel/host/ipqos.h) \
    $(wildcard include/config/fusiv/kernel/ap/2/ap.h) \
    $(wildcard include/config/bridge.h) \
    $(wildcard include/config/fusiv/kernel/peri/ap.h) \
    $(wildcard include/config/ip/nf/ipsec.h) \
    $(wildcard include/config/nf/conntrack.h) \
    $(wildcard include/config/bridge/netfilter.h) \
    $(wildcard include/config/priv/skb/mem.h) \
    $(wildcard include/config/has/dma.h) \
    $(wildcard include/config/xfrm.h) \
    $(wildcard include/config/fusiv/enable/ap/mbuf.h) \
    $(wildcard include/config/fusiv/enable/mbuf/ap.h) \
    $(wildcard include/config/net/sched.h) \
    $(wildcard include/config/net/cls/act.h) \
    $(wildcard include/config/ipv6/ndisc/nodetype.h) \
    $(wildcard include/config/net/dma.h) \
    $(wildcard include/config/network/secmark.h) \
    $(wildcard include/config/athrs/hw/nat.h) \
    $(wildcard include/config/ar9.h) \
    $(wildcard include/config/vr9.h) \
    $(wildcard include/config/mach/atheros.h) \
  include/linux/kmemcheck.h \
  include/linux/mm_types.h \
    $(wildcard include/config/split/ptlock/cpus.h) \
    $(wildcard include/config/want/page/debug/flags.h) \
    $(wildcard include/config/mmu.h) \
    $(wildcard include/config/aio.h) \
    $(wildcard include/config/mm/owner.h) \
    $(wildcard include/config/mmu/notifier.h) \
  include/linux/auxvec.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/auxvec.h \
  include/linux/prio_tree.h \
  include/linux/rbtree.h \
  include/linux/page-debug-flags.h \
    $(wildcard include/config/page/poisoning.h) \
    $(wildcard include/config/page/debug/something/else.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mmu.h \
  include/linux/net.h \
  include/linux/random.h \
    $(wildcard include/config/fips/rng.h) \
  include/linux/ioctl.h \
  include/linux/irqnr.h \
  include/linux/fcntl.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/fcntl.h \
  include/asm-generic/fcntl.h \
  include/linux/sysctl.h \
    $(wildcard include/config/ltq/netfilter/procfs.h) \
  include/linux/textsearch.h \
  include/linux/err.h \
  include/net/checksum.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/checksum.h \
  include/linux/in6.h \
  include/linux/dmaengine.h \
    $(wildcard include/config/dma/engine.h) \
    $(wildcard include/config/async/tx/dma.h) \
    $(wildcard include/config/async/tx/disable/channel/switch.h) \
  include/linux/device.h \
    $(wildcard include/config/debug/devres.h) \
    $(wildcard include/config/devtmpfs.h) \
  include/linux/ioport.h \
    $(wildcard include/config/mips/ur8.h) \
  include/linux/klist.h \
  include/linux/pm.h \
    $(wildcard include/config/pm/sleep.h) \
    $(wildcard include/config/pm/runtime.h) \
  include/linux/workqueue.h \
  include/linux/timer.h \
    $(wildcard include/config/timer/stats.h) \
    $(wildcard include/config/debug/objects/timers.h) \
  include/linux/ktime.h \
    $(wildcard include/config/ktime/scalar.h) \
  include/linux/jiffies.h \
  include/linux/timex.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/timex.h \
  include/linux/debugobjects.h \
    $(wildcard include/config/debug/objects/free.h) \
  include/linux/semaphore.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/device.h \
  include/asm-generic/device.h \
  include/linux/pm_wakeup.h \
    $(wildcard include/config/pm.h) \
  include/linux/dma-mapping.h \
    $(wildcard include/config/have/dma/attrs.h) \
  include/linux/dma-attrs.h \
  include/linux/bug.h \
  include/linux/scatterlist.h \
    $(wildcard include/config/debug/sg.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/scatterlist.h \
  include/linux/mm.h \
    $(wildcard include/config/stack/growsup.h) \
    $(wildcard include/config/swap.h) \
    $(wildcard include/config/debug/pagealloc.h) \
    $(wildcard include/config/hibernation.h) \
    $(wildcard include/config/fusiv/usb/optimization.h) \
  include/linux/debug_locks.h \
    $(wildcard include/config/debug/locking/api/selftests.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/pgtable.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/pgtable-32.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/fixmap.h \
    $(wildcard include/config/bcm63xx.h) \
  include/asm-generic/pgtable-nopmd.h \
  include/asm-generic/pgtable-nopud.h \
  include/asm-generic/pgtable.h \
  include/linux/page-flags.h \
    $(wildcard include/config/pageflags/extended.h) \
    $(wildcard include/config/have/mlocked/page/bit.h) \
    $(wildcard include/config/arch/uses/pg/uncached.h) \
    $(wildcard include/config/memory/failure.h) \
    $(wildcard include/config/s390.h) \
  include/linux/vmstat.h \
    $(wildcard include/config/vm/event/counters.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/dma-mapping.h \
  include/asm-generic/dma-coherent.h \
    $(wildcard include/config/have/generic/dma/coherent.h) \
  include/linux/hrtimer.h \
    $(wildcard include/config/high/res/timers.h) \
  include/linux/avm_pa.h \
    $(wildcard include/config/ifx/pa.h) \
  include/linux/generic-ct.h \
  include/linux/avm_profile.h \
    $(wildcard include/config/avm/profiling/trace/mode.h) \
    $(wildcard include/config/arch/puma5.h) \
    $(wildcard include/config/mips.h) \
    $(wildcard include/config/fusiv/vx180.h) \
  include/linux/version.h \
  include/linux/if_packet.h \
  include/linux/delay.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/delay.h \
  include/linux/rculist.h \
  include/linux/ethtool.h \
  include/net/net_namespace.h \
    $(wildcard include/config/ipv6.h) \
    $(wildcard include/config/ip/dccp.h) \
    $(wildcard include/config/netfilter.h) \
    $(wildcard include/config/net.h) \
  include/net/netns/core.h \
  include/net/netns/mib.h \
    $(wildcard include/config/xfrm/statistics.h) \
  include/net/snmp.h \
  include/linux/snmp.h \
  include/net/netns/unix.h \
  include/net/netns/packet.h \
  include/net/netns/ipv4.h \
    $(wildcard include/config/ip/multiple/tables.h) \
    $(wildcard include/config/ip/mroute.h) \
    $(wildcard include/config/ip/pimsm/v1.h) \
    $(wildcard include/config/ip/pimsm/v2.h) \
  include/net/inet_frag.h \
  include/net/netns/ipv6.h \
    $(wildcard include/config/ipv6/multiple/tables.h) \
    $(wildcard include/config/ipv6/mroute.h) \
    $(wildcard include/config/ipv6/pimsm/v2.h) \
  include/net/dst_ops.h \
  include/net/netns/dccp.h \
  include/net/netns/x_tables.h \
    $(wildcard include/config/bridge/nf/ebtables.h) \
  include/linux/netfilter.h \
    $(wildcard include/config/ath/hw/nat.h) \
    $(wildcard include/config/netfilter/debug.h) \
    $(wildcard include/config/nf/nat/needed.h) \
  include/linux/in.h \
  include/net/flow.h \
    $(wildcard include/config/mapping.h) \
  include/linux/proc_fs.h \
    $(wildcard include/config/proc/devicetree.h) \
    $(wildcard include/config/proc/kcore.h) \
  include/linux/fs.h \
    $(wildcard include/config/dnotify.h) \
    $(wildcard include/config/quota.h) \
    $(wildcard include/config/fsnotify.h) \
    $(wildcard include/config/inotify.h) \
    $(wildcard include/config/security.h) \
    $(wildcard include/config/fs/posix/acl.h) \
    $(wildcard include/config/epoll.h) \
    $(wildcard include/config/debug/writecount.h) \
    $(wildcard include/config/file/locking.h) \
    $(wildcard include/config/auditsyscall.h) \
    $(wildcard include/config/block.h) \
    $(wildcard include/config/fs/xip.h) \
    $(wildcard include/config/migration.h) \
  include/linux/limits.h \
    $(wildcard include/config/ltq/optimization.h) \
    $(wildcard include/config/feature/lq/optimization.h) \
  include/linux/kdev_t.h \
  include/linux/dcache.h \
  include/linux/path.h \
  include/linux/radix-tree.h \
  include/linux/pid.h \
  include/linux/capability.h \
    $(wildcard include/config/security/file/capabilities.h) \
  include/linux/fiemap.h \
  include/linux/quota.h \
  include/linux/dqblk_xfs.h \
  include/linux/dqblk_v1.h \
  include/linux/dqblk_v2.h \
  include/linux/dqblk_qtree.h \
  include/linux/nfs_fs_i.h \
  include/linux/nfs.h \
  include/linux/sunrpc/msg_prot.h \
  include/linux/inet.h \
  include/linux/magic.h \
  include/net/netns/xfrm.h \
  include/linux/xfrm.h \
  include/linux/seq_file_net.h \
  include/linux/seq_file.h \
  include/net/dsa.h \
  include/linux/interrupt.h \
    $(wildcard include/config/generic/irq/probe.h) \
    $(wildcard include/config/debug/shirq.h) \
  include/linux/irqreturn.h \
  include/linux/hardirq.h \
    $(wildcard include/config/virt/cpu/accounting.h) \
    $(wildcard include/config/irq/time/accounting.h) \
  include/linux/ftrace_irq.h \
    $(wildcard include/config/ftrace/nmi/enter.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/hardirq.h \
  include/asm-generic/hardirq.h \
  include/linux/irq.h \
    $(wildcard include/config/irq/per/cpu.h) \
    $(wildcard include/config/irq/release/method.h) \
    $(wildcard include/config/intr/remap.h) \
    $(wildcard include/config/generic/pending/irq.h) \
    $(wildcard include/config/sparse/irq.h) \
    $(wildcard include/config/numa/irq/desc.h) \
    $(wildcard include/config/generic/hardirqs/no//do/irq.h) \
    $(wildcard include/config/cpumasks/offstack.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/irq.h \
    $(wildcard include/config/i8259.h) \
    $(wildcard include/config/mips/mt/smtc/irqaff.h) \
    $(wildcard include/config/mips/mt/smtc/im/backstop.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mipsmtregs.h \
    $(wildcard include/config/ifx/vpe/cache/split.h) \
  arch/mips/include/asm/mach-infineon/irq.h \
    $(wildcard include/config/mips/mt.h) \
    $(wildcard include/config/danube.h) \
    $(wildcard include/config/amazon/se.h) \
    $(wildcard include/config/ar10.h) \
  arch/mips/include/asm/mach-infineon/vr9/irq.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/ptrace.h \
    $(wildcard include/config/cpu/has/smartmips.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/isadep.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/irq_regs.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/hw_irq.h \
  include/linux/irq_cpustat.h \
  include/linux/mii.h \
  include/linux/etherdevice.h \
    $(wildcard include/config/have/efficient/unaligned/access.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/unaligned.h \
  include/linux/unaligned/be_struct.h \
  include/linux/unaligned/packed_struct.h \
  include/linux/unaligned/le_byteshift.h \
  include/linux/unaligned/generic.h \
  include/linux/if_vlan.h \
    $(wildcard include/config/vlan/8021q.h) \
  include/linux/sched.h \
    $(wildcard include/config/sched/debug.h) \
    $(wildcard include/config/detect/softlockup.h) \
    $(wildcard include/config/detect/hung/task.h) \
    $(wildcard include/config/core/dump/default/elf/headers.h) \
    $(wildcard include/config/bsd/process/acct.h) \
    $(wildcard include/config/taskstats.h) \
    $(wildcard include/config/audit.h) \
    $(wildcard include/config/inotify/user.h) \
    $(wildcard include/config/posix/mqueue.h) \
    $(wildcard include/config/keys.h) \
    $(wildcard include/config/perf/events.h) \
    $(wildcard include/config/schedstats.h) \
    $(wildcard include/config/task/delay/acct.h) \
    $(wildcard include/config/fair/group/sched.h) \
    $(wildcard include/config/rt/group/sched.h) \
    $(wildcard include/config/blk/dev/io/trace.h) \
    $(wildcard include/config/cc/stackprotector.h) \
    $(wildcard include/config/sysvipc.h) \
    $(wildcard include/config/rt/mutexes.h) \
    $(wildcard include/config/task/xacct.h) \
    $(wildcard include/config/cpusets.h) \
    $(wildcard include/config/cgroups.h) \
    $(wildcard include/config/futex.h) \
    $(wildcard include/config/fault/injection.h) \
    $(wildcard include/config/latencytop.h) \
    $(wildcard include/config/function/graph/tracer.h) \
    $(wildcard include/config/have/unstable/sched/clock.h) \
    $(wildcard include/config/cgroup/sched.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/cputime.h \
  include/asm-generic/cputime.h \
  include/linux/sem.h \
  include/linux/ipc.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/ipcbuf.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/sembuf.h \
  include/linux/signal.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/signal.h \
    $(wildcard include/config/trad/signals.h) \
  include/asm-generic/signal-defs.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/sigcontext.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/siginfo.h \
  include/asm-generic/siginfo.h \
  include/linux/proportions.h \
  include/linux/percpu_counter.h \
  include/linux/seccomp.h \
    $(wildcard include/config/seccomp.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/seccomp.h \
  include/linux/unistd.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/unistd.h \
  include/linux/rtmutex.h \
    $(wildcard include/config/debug/rt/mutexes.h) \
  include/linux/plist.h \
    $(wildcard include/config/debug/pi/list.h) \
  include/linux/resource.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/resource.h \
  include/asm-generic/resource.h \
  include/linux/task_io_accounting.h \
    $(wildcard include/config/task/io/accounting.h) \
  include/linux/latencytop.h \
  include/linux/cred.h \
    $(wildcard include/config/debug/credentials.h) \
  include/linux/key.h \
  include/linux/selinux.h \
    $(wildcard include/config/security/selinux.h) \
  include/linux/aio.h \
  include/linux/aio_abi.h \
  include/linux/avm_hw_config.h \
    $(wildcard include/config/h/.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/prom.h \
    $(wildcard include/config/entries.h) \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/prealloc_memory.h \
    $(wildcard include/config/mips/ur8/c55/memory.h) \
    $(wildcard include/config/mips/ur8/wlan/memory.h) \
  arch/mips/include/asm/mach-infineon/ifx_types.h \
  arch/mips/include/asm/mach-infineon/ifx_regs.h \
  arch/mips/include/asm/mach-infineon/vr9/vr9.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/bootinfo.h \
  /home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/setup.h \
  arch/mips/include/asm/mach-infineon/ifx_board.h \
    $(wildcard include/config/danube/ref/board.h) \
    $(wildcard include/config/ar9/ref/board.h) \
    $(wildcard include/config/vr9/ref/board.h) \
    $(wildcard include/config/ar10/ref/board.h) \
    $(wildcard include/config/ar9/avm/fritz/box.h) \
    $(wildcard include/config/vr9/avm/fritz/box.h) \
  arch/mips/include/asm/mach-infineon/vr9/vr9_avm_fritz_box.h \
    $(wildcard include/config/usb/host/ifx.h) \
  arch/mips/include/asm/mach-infineon/common_routines.h \
  arch/mips/include/asm/mach-infineon/ifx_pmu.h \
    $(wildcard include/config/ifx/pmu/power/gating.h) \
  arch/mips/include/asm/mach-infineon/ifx_dma_core.h \
    $(wildcard include/config/napi/enabled.h) \
    $(wildcard include/config/ifx/extra/cfg.h) \
    $(wildcard include/config/ifx/dma/descriptor/number.h) \
  arch/mips/include/asm/mach-infineon/ifx_eth_framework.h \
  drivers/net/avm_cpmac/ifx_ar9/ifxmips_eth.h \
  drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_sw_reg.h \
  drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.h \
    $(wildcard include/config/mii0/port/enabled.h) \
    $(wildcard include/config/mac0.h) \
    $(wildcard include/config/mii1/port/enabled.h) \
    $(wildcard include/config/mac1.h) \
    $(wildcard include/config/mii2/port/enabled.h) \
    $(wildcard include/config/mac2.h) \
    $(wildcard include/config/mii3/port/enabled.h) \
    $(wildcard include/config/mac3.h) \
    $(wildcard include/config/mii4/port/enabled.h) \
    $(wildcard include/config/mac4.h) \
    $(wildcard include/config/mii5/port/enabled.h) \
    $(wildcard include/config/mii0/rgmii/mac/mode.h) \
    $(wildcard include/config/mii0/rmii/mac/mode.h) \
    $(wildcard include/config/mii0/rmii/phy/mode.h) \
    $(wildcard include/config/mii0/mii/mac/mode.h) \
    $(wildcard include/config/mii0/mii/phy/mode.h) \
    $(wildcard include/config/mii1/rgmii/mac/mode.h) \
    $(wildcard include/config/mii1/rmii/mac/mode.h) \
    $(wildcard include/config/mii1/rmii/phy/mode.h) \
    $(wildcard include/config/mii1/mii/mac/mode.h) \
    $(wildcard include/config/mii1/mii/phy/mode.h) \
    $(wildcard include/config/mii2/gmii/mode.h) \
    $(wildcard include/config/mii2/mii/mac/mode.h) \
    $(wildcard include/config/mii3/mii/mac/mode.h) \
    $(wildcard include/config/mii4/gmii/mode.h) \
    $(wildcard include/config/mii4/mii/mac/mode.h) \
    $(wildcard include/config/mii5/rgmii/mode.h) \
    $(wildcard include/config/mii5/mii/mac/mode.h) \
    $(wildcard include/config/pmac/dma/enable.h) \
    $(wildcard include/config/dma/pmac/enable.h) \
    $(wildcard include/config/sw/routing/mode.h) \
  arch/mips/include/asm/mach-infineon/ifx_gpio.h \
    $(wildcard include/config/od/set.h) \
    $(wildcard include/config/od/clear.h) \
    $(wildcard include/config/pudsel/set.h) \
    $(wildcard include/config/pudsel/clear.h) \
    $(wildcard include/config/puden/set.h) \
    $(wildcard include/config/puden/clear.h) \
    $(wildcard include/config/stoff/set.h) \
    $(wildcard include/config/stoff/clear.h) \
    $(wildcard include/config/dir/out.h) \
    $(wildcard include/config/dir/in.h) \
    $(wildcard include/config/output/set.h) \
    $(wildcard include/config/output/clear.h) \
    $(wildcard include/config/altsel0/set.h) \
    $(wildcard include/config/altsel0/clear.h) \
    $(wildcard include/config/altsel1/set.h) \
    $(wildcard include/config/altsel1/clear.h) \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_pce.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_types.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_flow.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_api.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_PSB6970.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_ll_fkt.h \
  arch/mips/include/asm/mach-infineon/switch_api/regmapper.h \
  arch/mips/include/asm/mach-infineon/switch_api/commonReg.h \
  arch/mips/include/asm/mach-infineon/switch_api/Tantos3G.h \
  arch/mips/include/asm/mach-infineon/switch_api/AR9.h \
  arch/mips/include/asm/mach-infineon/switch_api/VR9_switch.h \
  arch/mips/include/asm/mach-infineon/switch_api/VR9_top.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_flow_ll.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_api.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_kernel_api.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_debug.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_ar9_if.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_interface.h \
  include/linux/avm_event.h \
    $(wildcard include/config/no/printk.h) \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_if.h \
    $(wildcard include/config/mips/ohio.h) \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_const.h \
  include/linux/mcfastforward.h \
  include/linux/ip.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_priority.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpgmac_f.h \
  drivers/net/avm_cpmac/ifx_ar9/../xmac.h \
  include/linux/avm_cpmac.h \
    $(wildcard include/config/set/switch/mode/special.h) \
    $(wildcard include/config/set/switch/mode.h) \
    $(wildcard include/config/get/info.h) \
    $(wildcard include/config/get/switch/mode.h) \
    $(wildcard include/config/get/switch/mode/current.h) \
    $(wildcard include/config/set/switch/register.h) \
    $(wildcard include/config/get/switch/register.h) \
    $(wildcard include/config/set/phy/power.h) \
    $(wildcard include/config/get/phy/power.h) \
    $(wildcard include/config/get/switch/register/dump.h) \
    $(wildcard include/config/testcmd.h) \
    $(wildcard include/config/get/wan/keeptag.h) \
    $(wildcard include/config/get/port/out/vid/map.h) \
    $(wildcard include/config/set/phy/register.h) \
    $(wildcard include/config/get/phy/register.h) \
    $(wildcard include/config/get/bytes/in/wan.h) \
    $(wildcard include/config/set/pppoa.h) \
    $(wildcard include/config/add/port/to/wan.h) \
    $(wildcard include/config/peek.h) \
    $(wildcard include/config/poke.h) \
    $(wildcard include/config/set/wan/dup.h) \
  drivers/net/avm_cpmac/ifx_ar9/../cpphy_switch.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpphy_types.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_product_conf.h \
  drivers/net/avm_cpmac/ifx_ar9/../cpmac_test.h \
  drivers/net/avm_cpmac/ifx_ar9/../mii_reg.h \

drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.o: $(deps_drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.o)

$(deps_drivers/net/avm_cpmac/ifx_ar9/ifxmips_7port_eth_sw.o):
