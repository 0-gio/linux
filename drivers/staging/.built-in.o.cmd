cmd_drivers/staging/built-in.o :=  mips-openwrt-linux-uclibc-ld  -m elf32btsmip   -r -o drivers/staging/built-in.o drivers/staging/staging.o ; scripts/mod/modpost drivers/staging/built-in.o
