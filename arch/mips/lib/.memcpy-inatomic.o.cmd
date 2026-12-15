cmd_arch/mips/lib/memcpy-inatomic.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-Fritz_Box_7390-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,arch/mips/lib/.memcpy-inatomic.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -D__KERNEL__ -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include -include include/linux/autoconf.h  -DNEW_CONFIG -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/include -D__ASSEMBLY__ -ffunction-sections -freorder-blocks-and-partition -Werror-implicit-function-declaration -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=24kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=24kc -Wa,--trap -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic     -c -o arch/mips/lib/memcpy-inatomic.o arch/mips/lib/memcpy-inatomic.S

deps_arch/mips/lib/memcpy-inatomic.o := \
  arch/mips/lib/memcpy-inatomic.S \
    $(wildcard include/config/dma/coherent.h) \
    $(wildcard include/config/dma/ip27.h) \
    $(wildcard include/config/cpu/has/prefetch.h) \
    $(wildcard include/config/mips/malta.h) \
    $(wildcard include/config/64bit.h) \
    $(wildcard include/config/cpu/little/endian.h) \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
    $(wildcard include/config/mach/fusiv/mips1.h) \
    $(wildcard include/config/cpu/sb1.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/asm.h \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/sgi/ip28.h) \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sgidefs.h \
  include/asm/asm-offsets.h \
  /home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/regdef.h \

arch/mips/lib/memcpy-inatomic.o: $(deps_arch/mips/lib/memcpy-inatomic.o)

$(deps_arch/mips/lib/memcpy-inatomic.o):
