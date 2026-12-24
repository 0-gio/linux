cmd_drivers/char/flash_update/urlader_eva/src/srloader.o := /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/char/flash_update/urlader_eva/src/.srloader.o.d  -nostdinc -isystem /home/mpommerenke/GU_RELEASE_Wasp/archiv/tmp-0-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.0/include -Iinclude  -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=74kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=74kc -Wa,--trap -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-atheros -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -g -fno-inline-functions-called-once -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/wasp -DCONFIG_MIPS_AR9344 -DUSE_40MHZ -DCFG_PLL_FREQ -I/home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include -DFLASH_UPDATE_DRIVER -DURLADER_CONFIG_SIZE=1020 -DURLADER_CONFIG_II_SIZE=512 -DNDEBUG -D_PAGE_SIZE_=4096 -DCONFIG_TFFS_ENV -DTFFS_DOUBLE_BUFFER -DMTD_TFFS_4=4 -DMTD_TFFS_3=3 -DEB -DBIG_ENDIAN  -DMODULE -mlong-calls -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(srloader)"  -D"KBUILD_MODNAME=KBUILD_STR(flash_update)"  -c -o drivers/char/flash_update/urlader_eva/src/srloader.o drivers/char/flash_update/urlader_eva/src/srloader.c

deps_drivers/char/flash_update/urlader_eva/src/srloader.o := \
  drivers/char/flash_update/urlader_eva/src/srloader.c \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/_stdio.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/wasp/sysdefs.h \
    $(wildcard include/config/mips/ar9.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/_stdarg.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/support.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/_stdio.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/srloader.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/memory.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/shell.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/urlader_config.h \
    $(wildcard include/config/.h) \
    $(wildcard include/config/async/wait/off.h) \
    $(wildcard include/config/sdram/bank/off.h) \
    $(wildcard include/config/sdram/refresh/off.h) \
    $(wildcard include/config/sdram/timing/off.h) \
    $(wildcard include/config/async/bank0.h) \
    $(wildcard include/config/async/bank1.h) \
    $(wildcard include/config/async/bank2.h) \
    $(wildcard include/config/async/bank3.h) \
    $(wildcard include/config/feature/low/off.h) \
    $(wildcard include/config/mips/ikanos.h) \
    $(wildcard include/config/mips/ur8.h) \
    $(wildcard include/config/mips/ar7.h) \
    $(wildcard include/config/mips/ohio.h) \
    $(wildcard include/config/mips/vr9.h) \
    $(wildcard include/config/mips/ar7240.h) \
    $(wildcard include/config/mips/ar9344.h) \
    $(wildcard include/config/base.h) \
    $(wildcard include/config/ii/base.h) \
    $(wildcard include/config/ii/version.h) \
    $(wildcard include/config/ii/size.h) \
    $(wildcard include/config/size.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/wasp/emif.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/LzmaDecode.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/wasp/hw.h \
    $(wildcard include/config/page/size/4kb.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/errors.h \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/flash16.h \
    $(wildcard include/config/mips/ar7242.h) \
  /home/mpommerenke/GU_RELEASE_Wasp/RELEASE_KERNEL_wasp_build/kernel/linux-2.6.32/drivers/char/flash_update/urlader_eva/include/crc32-8.h \

drivers/char/flash_update/urlader_eva/src/srloader.o: $(deps_drivers/char/flash_update/urlader_eva/src/srloader.o)

$(deps_drivers/char/flash_update/urlader_eva/src/srloader.o):
