cmd_drivers/net/avm_cpmac/cpmac_puma_if.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-Fritz_Box_7390-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/net/avm_cpmac/.cpmac_puma_if.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -D__KERNEL__ -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include -include include/linux/autoconf.h  -DNEW_CONFIG -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/include -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-error=unused-but-set-variable -O1 -ffunction-sections -freorder-blocks-and-partition -Werror-implicit-function-declaration -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=24kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=24kc -Wa,--trap -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv -I/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic -D"VMLINUX_LOAD_ADDRESS=0xffffffff80010000" -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fwrapv -DCPMAC_SIGNAL_CONGESTION -DCPPHY_USE_SWITCH -Wall -Wextra -Werror -DAVM_CPMAC_VERSION="\"`svn info drivers/net/avm_cpmac | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"` - Revision `svnversion -cn drivers/net/avm_cpmac` - `date +\"%a %e.%m.%Y %H:%M:%S\"` \""  -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(cpmac_puma_if)"  -D"KBUILD_MODNAME=KBUILD_STR(avm_cpmac)"  -c -o drivers/net/avm_cpmac/cpmac_puma_if.o drivers/net/avm_cpmac/cpmac_puma_if.c

deps_drivers/net/avm_cpmac/cpmac_puma_if.o := \
  drivers/net/avm_cpmac/cpmac_puma_if.c \
    $(wildcard include/config/arch/puma5.h) \
    $(wildcard include/config/inet/lro.h) \
    $(wildcard include/config/ip/multicast/fastforward.h) \
    $(wildcard include/config/ti/device/protocol/handling.h) \
    $(wildcard include/config/avm/pa.h) \

drivers/net/avm_cpmac/cpmac_puma_if.o: $(deps_drivers/net/avm_cpmac/cpmac_puma_if.o)

$(deps_drivers/net/avm_cpmac/cpmac_puma_if.o):
