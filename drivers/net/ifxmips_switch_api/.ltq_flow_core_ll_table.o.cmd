cmd_drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.o := mips-openwrt-linux-uclibc-gcc -Wp,-MD,drivers/net/ifxmips_switch_api/.ltq_flow_core_ll_table.o.d  -nostdinc -isystem /home/dev/newUI_vr200v/lantiq/staging_dir/toolchain-mips_r2_gcc-4.3.3+cs_uClibc-0.9.30.1/usr/lib/gcc/mips-openwrt-linux-uclibc/4.3.3/include -Iinclude  -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xFFFFFFFF80002000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -O2 -fno-reorder-blocks -fno-tree-ch -ffunction-sections -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -Iinclude/asm/ifx -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/arch/mips/include/asm/mach-generic -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -I/home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/include/switch_api -DVR9 -DGSWIP -DIFX_ETHSW_API_COC -DIFX_ETHSW_API_COC_PMCU   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(ltq_flow_core_ll_table)"  -D"KBUILD_MODNAME=KBUILD_STR(drv_switch_api)"  -c -o drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.o drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.c

deps_drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.o := \
  drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.c \
    $(wildcard include/config/ltq/8021x.h) \
    $(wildcard include/config/ltq/multicast.h) \
    $(wildcard include/config/ltq/qos.h) \
    $(wildcard include/config/ltq/stp.h) \
    $(wildcard include/config/ltq/vlan.h) \
    $(wildcard include/config/ltq/wol.h) \
  include/asm/ifx/ifx_types.h \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/include/switch_api/ltq_ethsw_flow_ll.h \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/include/switch_api/ifx_ethsw.h \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/include/switch_api/ifx_types.h \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/include/switch_api/ifx_ethsw_flow.h \
  /home/dev/newUI_vr200v/lantiq/build_dir/linux-ltqcpe_AC750/linux-2.6.32.42/include/switch_api/ltq_linux_ioctl_ll_fkt.h \

drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.o: $(deps_drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.o)

$(deps_drivers/net/ifxmips_switch_api/ltq_flow_core_ll_table.o):
