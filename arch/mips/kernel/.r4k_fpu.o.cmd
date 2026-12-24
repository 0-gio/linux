cmd_arch/mips/kernel/r4k_fpu.o := mips-linux-uclibc-gcc -Wp,-MD,arch/mips/kernel/.r4k_fpu.o.d  -nostdinc -isystem /home/wangquzhi/gitRepo/branch_db120/build/gcc-4.3.3/build_mips/staging_dir/usr/bin/../lib/gcc/mips-linux-uclibc/4.3.3/include -Iinclude  -I/home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D__ASSEMBLY__  -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=74kc -Wa,-march=74kc -Wa,--trap -I/home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/mach-atheros -mdspr2 -I/home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/mach-generic       -c -o arch/mips/kernel/r4k_fpu.o arch/mips/kernel/r4k_fpu.S

deps_arch/mips/kernel/r4k_fpu.o := \
  arch/mips/kernel/r4k_fpu.S \
    $(wildcard include/config/64bit.h) \
    $(wildcard include/config/mips32/compat.h) \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/asm.h \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/cpu/has/prefetch.h) \
    $(wildcard include/config/sgi/ip28.h) \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/sgidefs.h \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/errno.h \
  include/asm-generic/errno-base.h \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/fpregdef.h \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/mipsregs.h \
    $(wildcard include/config/cpu/vr41xx.h) \
    $(wildcard include/config/page/size/4kb.h) \
    $(wildcard include/config/page/size/8kb.h) \
    $(wildcard include/config/page/size/16kb.h) \
    $(wildcard include/config/page/size/32kb.h) \
    $(wildcard include/config/page/size/64kb.h) \
    $(wildcard include/config/hugetlb/page.h) \
    $(wildcard include/config/mips/mt/smtc.h) \
  include/linux/linkage.h \
  include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/linkage.h \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/hazards.h \
    $(wildcard include/config/cpu/mipsr2.h) \
    $(wildcard include/config/cpu/cavium/octeon.h) \
    $(wildcard include/config/cpu/mipsr1.h) \
    $(wildcard include/config/mach/alchemy.h) \
    $(wildcard include/config/cpu/loongson2.h) \
    $(wildcard include/config/cpu/r10000.h) \
    $(wildcard include/config/cpu/r5500.h) \
    $(wildcard include/config/cpu/rm9000.h) \
    $(wildcard include/config/cpu/sb1.h) \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/war.h \
    $(wildcard include/config/cpu/r4000/workarounds.h) \
    $(wildcard include/config/cpu/r4400/workarounds.h) \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/mach-atheros/war.h \
  include/asm/asm-offsets.h \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/regdef.h \

arch/mips/kernel/r4k_fpu.o: $(deps_arch/mips/kernel/r4k_fpu.o)

$(deps_arch/mips/kernel/r4k_fpu.o):
