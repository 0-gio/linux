cmd_scripts/mod/devicetable-offsets.s := mipsel-linux-gcc -Wp,-MD,scripts/mod/.devicetable-offsets.s.d  -nostdinc -isystem /hudson/build/jekyll/output/production/ipcentral/publication/src/mipsel-ea7300-mtk-gcc463/extracted/buildroot-gcc463_NTPL/usr/bin/../lib/gcc/mipsel-buildroot-linux-uclibc/4.6.3/include -I/hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include -Iarch/mips/include/generated  -Iinclude -I/hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/uapi -Iarch/mips/include/generated/uapi -I/hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/include/uapi -Iinclude/generated/uapi -include /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/include/linux/kconfig.h -D__KERNEL__ -DVMLINUX_LOAD_ADDRESS=0xffffffff00000000+0x81001000 -DDATAOFFSET=0 -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -std=gnu89 -O2 -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -I/hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/asm/mach-ralink -I/hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -Wno-unused-but-set-variable -fomit-frame-pointer -fno-var-tracking-assignments -g -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fconserve-stack -DCC_HAVE_ASM_GOTO    -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(devicetable_offsets)"  -D"KBUILD_MODNAME=KBUILD_STR(devicetable_offsets)" -fverbose-asm -S -o scripts/mod/devicetable-offsets.s scripts/mod/devicetable-offsets.c

source_scripts/mod/devicetable-offsets.s := scripts/mod/devicetable-offsets.c

deps_scripts/mod/devicetable-offsets.s := \
  include/linux/kbuild.h \
  include/linux/mod_devicetable.h \
  include/linux/types.h \
    $(wildcard include/config/have/uid16.h) \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/lbdaf.h) \
    $(wildcard include/config/arch/dma/addr/t/64bit.h) \
    $(wildcard include/config/phys/addr/t/64bit.h) \
    $(wildcard include/config/64bit.h) \
  include/uapi/linux/types.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/asm/types.h \
    $(wildcard include/config/64bit/phys/addr.h) \
  include/asm-generic/int-ll64.h \
  include/uapi/asm-generic/int-ll64.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/uapi/asm/bitsperlong.h \
  include/asm-generic/bitsperlong.h \
  include/uapi/asm-generic/bitsperlong.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/uapi/asm/types.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/include/uapi/linux/posix_types.h \
  include/linux/stddef.h \
  include/uapi/linux/stddef.h \
  include/linux/compiler.h \
    $(wildcard include/config/sparse/rcu/pointer.h) \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
    $(wildcard include/config/kprobes.h) \
  include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
    $(wildcard include/config/gcov/kernel.h) \
    $(wildcard include/config/arch/use/builtin/bswap.h) \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/uapi/asm/posix_types.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/uapi/asm/sgidefs.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/include/uapi/asm-generic/posix_types.h \
  include/linux/uuid.h \
  include/uapi/linux/uuid.h \
  include/linux/string.h \
    $(wildcard include/config/binary/printf.h) \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/mipsel-ea7300-mtk-gcc463/extracted/buildroot-gcc463_NTPL/usr/bin/../lib/gcc/mipsel-buildroot-linux-uclibc/4.6.3/include/stdarg.h \
  include/uapi/linux/string.h \
  /hudson/build/jekyll/output/production/ipcentral/publication/src/linux/extracted/linux-3.10.108/arch/mips/include/asm/string.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/cpu/r3000.h) \

scripts/mod/devicetable-offsets.s: $(deps_scripts/mod/devicetable-offsets.s)

$(deps_scripts/mod/devicetable-offsets.s):
