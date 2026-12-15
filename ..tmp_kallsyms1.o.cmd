cmd_.tmp_kallsyms1.o := mips-linux-uclibc-gcc -Wp,-MD,./..tmp_kallsyms1.o.d -D__ASSEMBLY__  -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=74kc -Wa,-march=74kc -Wa,--trap -I/home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/mach-atheros -mdspr2 -I/home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/mach-generic   -nostdinc -isystem /home/wangquzhi/gitRepo/branch_db120/build/gcc-4.3.3/build_mips/staging_dir/usr/bin/../lib/gcc/mips-linux-uclibc/4.3.3/include -Iinclude  -I/home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__    -c -o .tmp_kallsyms1.o .tmp_kallsyms1.S

deps_.tmp_kallsyms1.o := \
  .tmp_kallsyms1.S \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/types.h \
    $(wildcard include/config/highmem.h) \
    $(wildcard include/config/64bit/phys/addr.h) \
    $(wildcard include/config/64bit.h) \
  include/asm-generic/int-ll64.h \
  /home/wangquzhi/gitRepo/branch_db120/ap136/linux/kernels/mips-linux-2.6.31/arch/mips/include/asm/bitsperlong.h \
  include/asm-generic/bitsperlong.h \

.tmp_kallsyms1.o: $(deps_.tmp_kallsyms1.o)

$(deps_.tmp_kallsyms1.o):
