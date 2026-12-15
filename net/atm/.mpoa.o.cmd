cmd_net/atm/mpoa.o := mips-openwrt-linux-uclibc-ld  -m elf32btsmip   -r -o net/atm/mpoa.o net/atm/mpc.o net/atm/mpoa_caches.o net/atm/mpoa_proc.o ; scripts/mod/modpost net/atm/mpoa.o
