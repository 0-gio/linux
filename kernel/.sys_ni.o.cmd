cmd_kernel/sys_ni.o := /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,kernel/.sys_ni.o.d  -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.0/include -Iinclude  -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=74kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=74kc -Wa,--trap -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -g -fno-inline-functions-called-once -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(sys_ni)"  -D"KBUILD_MODNAME=KBUILD_STR(sys_ni)"  -c -o kernel/sys_ni.o kernel/sys_ni.c

deps_kernel/sys_ni.o := \
  kernel/sys_ni.c \
  include/linux/linkage.h \
  include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
  include/linux/compiler-gcc4.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/linkage.h \
  include/linux/errno.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/errno.h \
  include/asm-generic/errno-base.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/unistd.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/mips32/o32.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/sgidefs.h \

kernel/sys_ni.o: $(deps_kernel/sys_ni.o)

$(deps_kernel/sys_ni.o):
