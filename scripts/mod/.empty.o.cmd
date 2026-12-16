cmd_scripts/mod/empty.o := mipsel-linux-gcc -Wp,-MD,scripts/mod/.empty.o.d  -nostdinc -isystem /hudson/build/austin/output/production/ipcentral/publication/src/mipsel-ea7300-mtk-gcc463/extracted/buildroot-gcc463_NTPL/usr/bin/../lib/gcc/mipsel-buildroot-linux-uclibc/4.6.3/include -I/hudson/build/austin/output/production/ipcentral/publication/src/linux/extracted/linux-2.6.36/arch/mips/include -Iinclude  -include include/generated/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff80001000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -O2 -ffunction-sections -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -DCONFIG_MIPS_TC3262 -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -I/hudson/build/austin/output/production/ipcentral/publication/src/linux/extracted/linux-2.6.36/arch/mips/include/asm/mach-ralink -I/hudson/build/austin/output/production/ipcentral/publication/src/linux/extracted/linux-2.6.36/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fconserve-stack    -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(empty)"  -D"KBUILD_MODNAME=KBUILD_STR(empty)"  -c -o scripts/mod/empty.o scripts/mod/empty.c

deps_scripts/mod/empty.o := \
  scripts/mod/empty.c \

scripts/mod/empty.o: $(deps_scripts/mod/empty.o)

$(deps_scripts/mod/empty.o):
