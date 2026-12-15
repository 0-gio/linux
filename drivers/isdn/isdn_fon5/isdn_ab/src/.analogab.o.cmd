cmd_drivers/isdn/isdn_fon5/isdn_ab/src/analogab.o := /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/isdn/isdn_fon5/isdn_ab/src/.analogab.o.d  -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.0/include -Iinclude  -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=74kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=74kc -Wa,--trap -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -g -fno-inline-functions-called-once -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/include -Wall -Wextra -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/utils -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/blk_pcmlink/src -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/isdn_ab/src -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/ebene1/src -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/os/src -mlong-calls -DDEBUG_LEVEL= -DCONFIG_VCTRLS_NUMBER=5 -DCONFIG_FBOX_UBIK2=4 -DD1 -D_FPGA_ -I /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/ebene1 -DCA_PRINTF=avm_DebugPrintf -DNDEBUG -DFRITZX -DC_PASSIV   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(analogab)"  -D"KBUILD_MODNAME=KBUILD_STR(analogab)"  -c -o drivers/isdn/isdn_fon5/isdn_ab/src/analogab.o drivers/isdn/isdn_fon5/isdn_ab/src/analogab.c

deps_drivers/isdn/isdn_fon5/isdn_ab/src/analogab.o := \
  drivers/isdn/isdn_fon5/isdn_ab/src/analogab.c \
    $(wildcard include/config/fbox/ubik2.h) \
  drivers/isdn/isdn_fon5/isdn_ab/src/ab_cpu.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/mips_ssi.h \
  include/linux/version.h \
  include/asm/mach_avm.h \
    $(wildcard include/config/mips/ohio.h) \
    $(wildcard include/config/mips/ar7.h) \
    $(wildcard include/config/mips/ur8.h) \
    $(wildcard include/config/ar9.h) \
    $(wildcard include/config/vr9.h) \
    $(wildcard include/config/mips/fusiv.h) \
    $(wildcard include/config/mach/ar7240.h) \
    $(wildcard include/config/mach/ar724x.h) \
    $(wildcard include/config/mach/ar934x.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros/atheros.h \
    $(wildcard include/config/ath/emulation.h) \
    $(wildcard include/config/mach/ar933x.h) \
    $(wildcard include/config/pci.h) \
  include/linux/compiler.h \
    $(wildcard include/config/trace/branch/profiling.h) \
    $(wildcard include/config/profile/all/branches.h) \
    $(wildcard include/config/enable/must/check.h) \
    $(wildcard include/config/enable/warn/deprecated.h) \
  include/linux/compiler-gcc.h \
    $(wildcard include/config/arch/supports/optimized/inlining.h) \
    $(wildcard include/config/optimize/inlining.h) \
  include/linux/compiler-gcc4.h \
  include/linux/types.h \
    $(wildcard include/config/uid16.h) \
    $(wildcard include/config/lbdaf.h) \
    $(wildcard include/config/phys/addr/t/64bit.h) \
    $(wildcard include/config/64bit.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/types.h \
    $(wildcard include/config/highmem.h) \
    $(wildcard include/config/64bit/phys/addr.h) \
  include/asm-generic/int-ll64.h \
  include/asm-generic/bitsperlong.h \
  include/linux/posix_types.h \
  include/linux/stddef.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/posix_types.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/sgidefs.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/addrspace.h \
    $(wildcard include/config/cpu/r8000.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-generic/spaces.h \
    $(wildcard include/config/32bit.h) \
    $(wildcard include/config/dma/noncoherent.h) \
  include/linux/const.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros/934x.h \
    $(wildcard include/config/base.h) \
    $(wildcard include/config/16bit.h) \
    $(wildcard include/config/page/open.h) \
    $(wildcard include/config/cas/lat/shift.h) \
    $(wildcard include/config/tmrd/shift.h) \
    $(wildcard include/config/trfc/shift.h) \
    $(wildcard include/config/trrd/shift.h) \
    $(wildcard include/config/trp/shift.h) \
    $(wildcard include/config/trcd/shift.h) \
    $(wildcard include/config/tras/shift.h) \
    $(wildcard include/config/ath/hs/uart.h) \
    $(wildcard include/config/ath/hs/uart/bits.h) \
    $(wildcard include/config/pericom.h) \
    $(wildcard include/config/spdif/enable.h) \
    $(wildcard include/config/enable.h) \
    $(wildcard include/config/reset.h) \
    $(wildcard include/config/delay.h) \
    $(wildcard include/config/pcm/swap.h) \
    $(wildcard include/config/mic/word/size.h) \
    $(wildcard include/config/mode.h) \
    $(wildcard include/config/data/word/size.h) \
    $(wildcard include/config/i2s/32b/word.h) \
    $(wildcard include/config/i2s/mclk/sel.h) \
    $(wildcard include/config/sample/cnt/clear/type.h) \
    $(wildcard include/config/master.h) \
    $(wildcard include/config/psedge.h) \
    $(wildcard include/config/updating/msb.h) \
    $(wildcard include/config/updating/lsb.h) \
    $(wildcard include/config/updating/mask.h) \
    $(wildcard include/config/updating/get.h) \
    $(wildcard include/config/updating/set.h) \
    $(wildcard include/config/updating/reset.h) \
    $(wildcard include/config/pllpwd/msb.h) \
    $(wildcard include/config/pllpwd/lsb.h) \
    $(wildcard include/config/pllpwd/mask.h) \
    $(wildcard include/config/pllpwd/get.h) \
    $(wildcard include/config/pllpwd/set.h) \
    $(wildcard include/config/pllpwd/reset.h) \
    $(wildcard include/config/spare/msb.h) \
    $(wildcard include/config/spare/lsb.h) \
    $(wildcard include/config/spare/mask.h) \
    $(wildcard include/config/spare/get.h) \
    $(wildcard include/config/spare/set.h) \
    $(wildcard include/config/spare/reset.h) \
    $(wildcard include/config/outdiv/msb.h) \
    $(wildcard include/config/outdiv/lsb.h) \
    $(wildcard include/config/outdiv/mask.h) \
    $(wildcard include/config/outdiv/get.h) \
    $(wildcard include/config/outdiv/set.h) \
    $(wildcard include/config/outdiv/reset.h) \
    $(wildcard include/config/range/msb.h) \
    $(wildcard include/config/range/lsb.h) \
    $(wildcard include/config/range/mask.h) \
    $(wildcard include/config/range/get.h) \
    $(wildcard include/config/range/set.h) \
    $(wildcard include/config/range/reset.h) \
    $(wildcard include/config/refdiv/msb.h) \
    $(wildcard include/config/refdiv/lsb.h) \
    $(wildcard include/config/refdiv/mask.h) \
    $(wildcard include/config/refdiv/get.h) \
    $(wildcard include/config/refdiv/set.h) \
    $(wildcard include/config/refdiv/reset.h) \
    $(wildcard include/config/nint/msb.h) \
    $(wildcard include/config/nint/lsb.h) \
    $(wildcard include/config/nint/mask.h) \
    $(wildcard include/config/nint/get.h) \
    $(wildcard include/config/nint/set.h) \
    $(wildcard include/config/nint/reset.h) \
    $(wildcard include/config/nfrac/msb.h) \
    $(wildcard include/config/nfrac/lsb.h) \
    $(wildcard include/config/nfrac/mask.h) \
    $(wildcard include/config/nfrac/get.h) \
    $(wildcard include/config/nfrac/set.h) \
    $(wildcard include/config/nfrac/reset.h) \
    $(wildcard include/config/address.h) \
    $(wildcard include/config/offset.h) \
    $(wildcard include/config/sw/mask.h) \
    $(wildcard include/config/rstmask.h) \
    $(wildcard include/config/bypass/msb.h) \
    $(wildcard include/config/bypass/lsb.h) \
    $(wildcard include/config/bypass/mask.h) \
    $(wildcard include/config/bypass/get.h) \
    $(wildcard include/config/bypass/set.h) \
    $(wildcard include/config/bypass/reset.h) \
    $(wildcard include/config/ext/div/msb.h) \
    $(wildcard include/config/ext/div/lsb.h) \
    $(wildcard include/config/ext/div/mask.h) \
    $(wildcard include/config/ext/div/get.h) \
    $(wildcard include/config/ext/div/set.h) \
    $(wildcard include/config/ext/div/reset.h) \
    $(wildcard include/config/postplldiv/msb.h) \
    $(wildcard include/config/postplldiv/lsb.h) \
    $(wildcard include/config/postplldiv/mask.h) \
    $(wildcard include/config/postplldiv/get.h) \
    $(wildcard include/config/postplldiv/set.h) \
    $(wildcard include/config/postplldiv/reset.h) \
    $(wildcard include/config/athrs/hw/nat.h) \
    $(wildcard include/config/athrs/hw/acl.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros/atheros_gpio.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/ssi_io.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/capidef.h \
  include/linux/string.h \
    $(wildcard include/config/binary/printf.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.0/include/stdarg.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/string.h \
    $(wildcard include/config/cpu/r3000.h) \
  drivers/isdn/isdn_fon5/isdn_ab/src/analogab.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/sicofiio.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/v23pcm.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/isdn/isdn_fon5/stack/src/debug.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/ab_fpga.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/clip_rx.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/ab_timer.h \
  drivers/isdn/isdn_fon5/isdn_ab/src/pots.h \

drivers/isdn/isdn_fon5/isdn_ab/src/analogab.o: $(deps_drivers/isdn/isdn_fon5/isdn_ab/src/analogab.o)

$(deps_drivers/isdn/isdn_fon5/isdn_ab/src/analogab.o):
