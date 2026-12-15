cmd_drivers/net/avm_cpmac/cpmac_puma_if.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_7322-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/net/avm_cpmac/.cpmac_puma_if.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ar9-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=34kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=34kc -Wa,--trap -Iarch/mips/include/asm/mach-infineon -I/home/jpluschke/FBox/test/GPL_test/7330_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -DCPMAC_SIGNAL_CONGESTION -DCPPHY_USE_SWITCH -Wall -Wextra -Werror -DAVM_CPMAC_VERSION="\"`svn info drivers/net/avm_cpmac | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"` - Revision `svnversion -cn drivers/net/avm_cpmac` - `date +\"%a %e.%m.%Y %H:%M:%S\"` \""   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(cpmac_puma_if)"  -D"KBUILD_MODNAME=KBUILD_STR(avm_cpmac)"  -c -o drivers/net/avm_cpmac/cpmac_puma_if.o drivers/net/avm_cpmac/cpmac_puma_if.c

deps_drivers/net/avm_cpmac/cpmac_puma_if.o := \
  drivers/net/avm_cpmac/cpmac_puma_if.c \
    $(wildcard include/config/arch/puma5.h) \
    $(wildcard include/config/ip/multicast/fastforward.h) \
    $(wildcard include/config/fusiv/vx180.h) \
    $(wildcard include/config/ti/device/protocol/handling.h) \

drivers/net/avm_cpmac/cpmac_puma_if.o: $(deps_drivers/net/avm_cpmac/cpmac_puma_if.o)

$(deps_drivers/net/avm_cpmac/cpmac_puma_if.o):
