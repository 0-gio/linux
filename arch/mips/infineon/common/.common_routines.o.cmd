cmd_arch/mips/infineon/common/common_routines.o := mips-openwrt-linux-uclibc-gcc -Wp,-MD,arch/mips/infineon/common/.common_routines.o.d  -nostdinc -isystem /home/dev/newUI_vr200v/lantiq/staging_dir/toolchain-mips_r2_gcc-4.3.3+cs_uClibc-0.9.30.1/usr/lib/gcc/mips-openwrt-linux-uclibc/4.3.3/include -Iinclude  -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -O2 -fno-reorder-blocks -fno-tree-ch -ffunction-sections -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -Iinclude/asm/ifx -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include/asm/mach-generic -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(common_routines)"  -D"KBUILD_MODNAME=KBUILD_STR(common_routines)"  -c -o arch/mips/infineon/common/common_routines.o arch/mips/infineon/common/common_routines.c

deps_arch/mips/infineon/common/common_routines.o := \
  arch/mips/infineon/common/common_routines.c \

arch/mips/infineon/common/common_routines.o: $(deps_arch/mips/infineon/common/common_routines.o)

$(deps_arch/mips/infineon/common/common_routines.o):
