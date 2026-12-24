cmd_arch/mips/lib/strncpy_user.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_7322-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,arch/mips/lib/.strncpy_user.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ar9-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -D__ASSEMBLY__ -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32  -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=34kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=34kc -Wa,--trap -Iarch/mips/include/asm/mach-infineon -I/home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic       -c -o arch/mips/lib/strncpy_user.o arch/mips/lib/strncpy_user.S

deps_arch/mips/lib/strncpy_user.o := \
  arch/mips/lib/strncpy_user.S \
  include/linux/errno.h \
  /home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/errno.h \
  include/asm-generic/errno-base.h \
  /home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/asm.h \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/cpu/has/prefetch.h) \
    $(wildcard include/config/sgi/ip28.h) \
  /home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/sgidefs.h \
  include/asm/asm-offsets.h \
  /home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/regdef.h \

arch/mips/lib/strncpy_user.o: $(deps_arch/mips/lib/strncpy_user.o)

$(deps_arch/mips/lib/strncpy_user.o):
