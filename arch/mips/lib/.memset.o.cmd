cmd_arch/mips/lib/memset.o := mips-openwrt-linux-uclibc-gcc -Wp,-MD,arch/mips/lib/.memset.o.d  -nostdinc -isystem /home/dev/newUI_vr200v/lantiq/staging_dir/toolchain-mips_r2_gcc-4.3.3+cs_uClibc-0.9.30.1/usr/lib/gcc/mips-openwrt-linux-uclibc/4.3.3/include -Iinclude  -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -D__ASSEMBLY__ -ffunction-sections  -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding  -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -Iinclude/asm/ifx -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include/asm/mach-generic       -c -o arch/mips/lib/memset.o arch/mips/lib/memset.S

deps_arch/mips/lib/memset.o := \
  arch/mips/lib/memset.S \
    $(wildcard include/config/cpu/daddi/workarounds.h) \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include/asm/asm.h \
    $(wildcard include/config/printk.h) \
    $(wildcard include/config/cpu/has/prefetch.h) \
    $(wildcard include/config/sgi/ip28.h) \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include/asm/sgidefs.h \
  include/asm/asm-offsets.h \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include/asm/regdef.h \

arch/mips/lib/memset.o: $(deps_arch/mips/lib/memset.o)

$(deps_arch/mips/lib/memset.o):
