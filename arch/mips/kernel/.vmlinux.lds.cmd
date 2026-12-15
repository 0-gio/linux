cmd_arch/mips/kernel/vmlinux.lds := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_7270plus-gcc_x86_64/usr/bin/mipsel-linux-gcc -E -Wp,-MD,arch/mips/kernel/.vmlinux.lds.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ur8-gcc_x86_64/usr/bin/../lib/gcc/mipsel-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff94100000" -D"DATAOFFSET=0"   -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=implicit-function-declaration -Wno-error=unused-but-set-variable -Os -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32  -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8 -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024  -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -P -C -Umips -D__ASSEMBLY__ -DLINKER_SCRIPT -o arch/mips/kernel/vmlinux.lds arch/mips/kernel/vmlinux.lds.S

deps_arch/mips/kernel/vmlinux.lds := \
  arch/mips/kernel/vmlinux.lds.S \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/cpu/little/endian.h) \
    $(wildcard include/config/boot/elf64.h) \
    $(wildcard include/config/mapped/kernel.h) \
    $(wildcard include/config/mips/l1/cache/shift.h) \
  include/asm/asm-offsets.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/page.h \
    $(wildcard include/config/page/size/4kb.h) \
    $(wildcard include/config/page/size/8kb.h) \
    $(wildcard include/config/page/size/16kb.h) \
    $(wildcard include/config/page/size/32kb.h) \
    $(wildcard include/config/page/size/64kb.h) \
    $(wildcard include/config/hugetlb/page.h) \
    $(wildcard include/config/64bit/phys/addr.h) \
    $(wildcard include/config/cpu/mips32.h) \
    $(wildcard include/config/64bit.h) \
    $(wildcard include/config/flatmem.h) \
    $(wildcard include/config/sparsemem.h) \
    $(wildcard include/config/need/multiple/nodes.h) \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8/spaces.h \
  /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic/spaces.h \
    $(wildcard include/config/dma/noncoherent.h) \
  include/linux/const.h \
  include/asm-generic/memory_model.h \
    $(wildcard include/config/discontigmem.h) \
    $(wildcard include/config/sparsemem/vmemmap.h) \
  include/asm-generic/getorder.h \
  include/asm-generic/vmlinux.lds.h \
    $(wildcard include/config/hotplug.h) \
    $(wildcard include/config/hotplug/cpu.h) \
    $(wildcard include/config/memory/hotplug.h) \
    $(wildcard include/config/ftrace/mcount/record.h) \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/event/tracing.h) \
    $(wildcard include/config/tracing.h) \
    $(wildcard include/config/ftrace/syscalls.h) \
    $(wildcard include/config/function/graph/tracer.h) \
    $(wildcard include/config/constructors.h) \
    $(wildcard include/config/generic/bug.h) \
    $(wildcard include/config/pm/trace.h) \
    $(wildcard include/config/blk/dev/initrd.h) \

arch/mips/kernel/vmlinux.lds: $(deps_arch/mips/kernel/vmlinux.lds)

$(deps_arch/mips/kernel/vmlinux.lds):
