cmd_drivers/char/avm_power/we_led.o := /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-Fritz_Box_7270plus-gcc_x86_64/usr/bin/mipsel-linux-gcc -Wp,-MD,drivers/char/avm_power/.we_led.o.d  -nostdinc -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ur8-gcc_x86_64/usr/bin/../lib/gcc/mipsel-unknown-linux-uclibc/4.6.1/include -Iinclude  -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include -include include/linux/autoconf.h -D__KERNEL__ -D"VMLINUX_LOAD_ADDRESS=0xffffffff94100000" -D"DATAOFFSET=0" -Wall -Wundef -Wstrict-prototypes -Wno-trigraphs -fno-strict-aliasing -fno-common -Werror-implicit-function-declaration -Wno-format-security -fno-delete-null-pointer-checks -Wno-error=implicit-function-declaration -Wno-error=unused-but-set-variable -Os -freorder-blocks-and-partition -ffunction-sections -falign-functions=32 -falign-loops=32 -falign-jumps=32 -mno-check-zero-division -mabi=32 -G 0 -mno-abicalls -fno-pic -pipe -msoft-float -ffreestanding -march=mips32r2 -Wa,-mips32r2 -Wa,--trap -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8 -I/home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic -Wframe-larger-than=1024 -fno-stack-protector -fomit-frame-pointer -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-overflow -fno-dwarf2-cfi-asm -fconserve-stack -Wall -Wextra -O2   -D"KBUILD_STR(s)=\#s" -D"KBUILD_BASENAME=KBUILD_STR(we_led)"  -D"KBUILD_MODNAME=KBUILD_STR(avm_power)"  -c -o drivers/char/avm_power/we_led.o drivers/char/avm_power/we_led.c

deps_drivers/char/avm_power/we_led.o := \
  drivers/char/avm_power/we_led.c \
    $(wildcard include/config/mips/ur8.h) \
    $(wildcard include/config/mips/ohio.h) \
    $(wildcard include/config/avm/led/output/shift/register/master/reset.h) \
    $(wildcard include/config/avm/led/output/shift/register/shift/clock.h) \
    $(wildcard include/config/avm/led/output/shift/register/storage/clock.h) \
    $(wildcard include/config/avm/led/output/shift/register/store/clock.h) \
    $(wildcard include/config/avm/led/output/shift/register/data.h) \

drivers/char/avm_power/we_led.o: $(deps_drivers/char/avm_power/we_led.o)

$(deps_drivers/char/avm_power/we_led.o):
