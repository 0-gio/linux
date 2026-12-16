cmd_fs/debugfs/debugfs.o := mips-openwrt-linux-uclibc-ld  -m elf32btsmip   -r -o fs/debugfs/debugfs.o fs/debugfs/inode.o fs/debugfs/file.o ; scripts/mod/modpost fs/debugfs/debugfs.o
