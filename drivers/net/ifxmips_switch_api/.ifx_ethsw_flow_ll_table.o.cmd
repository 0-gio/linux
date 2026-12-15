cmd_drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_3370-gcc_x86_64/usr/bin/mips-linux-gcc -Wp,-MD,drivers/net/ifxmips_switch_api/.ifx_ethsw_flow_ll_table.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-vr9-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=unused-but-set-variable -Os -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=34kc -U_MIPS_ISA -D_MIPS_ISA=_MIPS_ISA_MIPS32 -Wa,-march=34kc -Wa,--trap -Iarch/mips/include/asm/mach-infineon -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -I/home/jpluschke/FBox/test/GPL_test/3370_05.20-22011/GPL/linux-2.6.32/include/switch_api -DVR9   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(ifx_ethsw_flow_ll_table)"  -D"KBUILD_MODNAME=KBUILD_STR(drv_switch_api)"  -c -o drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.o drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.c

deps_drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.o := \
  drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.c \
    $(wildcard include/config/8021x.h) \
    $(wildcard include/config/multicast.h) \
    $(wildcard include/config/qos.h) \
    $(wildcard include/config/stp.h) \
    $(wildcard include/config/vlan.h) \
    $(wildcard include/config/wol.h) \
  arch/mips/include/asm/mach-infineon/ifx_types.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_flow_ll.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_types.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_flow.h \
  arch/mips/include/asm/mach-infineon/switch_api/ifx_ethsw_ll_fkt.h \

drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.o: $(deps_drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.o)

$(deps_drivers/net/ifxmips_switch_api/ifx_ethsw_flow_ll_table.o):
