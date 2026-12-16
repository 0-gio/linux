cmd_drivers/net/avm_cpmac/cpphy_if_g.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_3370-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/net/avm_cpmac/.cpphy_if_g.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-vr9-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=34kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=34kc -Wa,--trap -Iarch/mips/include/asm/mach-infineon -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -DCPMAC_SIGNAL_CONGESTION -DCPPHY_USE_SWITCH -Wall -Wextra -Werror -DAVM_CPMAC_VERSION="\"`svn info drivers/net/avm_cpmac | grep URL | sed -e "s/^.*\/\([0-9.]\+\)-[^\/]*/\1/g"` - Revision `svnversion -cn drivers/net/avm_cpmac` - `date +\"%a %e.%m.%Y %H:%M:%S\"` \""   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(cpphy_if_g)"  -D"KBUILD_MODNAME=KBUILD_STR(avm_cpmac)"  -c -o drivers/net/avm_cpmac/cpphy_if_g.o drivers/net/avm_cpmac/cpphy_if_g.c

deps_drivers/net/avm_cpmac/cpphy_if_g.o := \
  drivers/net/avm_cpmac/cpphy_if_g.c \
    $(wildcard include/config/mips/ur8.h) \
    $(wildcard include/config/avm/simple/profiling.h) \
    $(wildcard include/config/netchip/adm69961.h) \

drivers/net/avm_cpmac/cpphy_if_g.o: $(deps_drivers/net/avm_cpmac/cpphy_if_g.o)

$(deps_drivers/net/avm_cpmac/cpphy_if_g.o):
