cmd_crypto/built-in.o :=  mips-linux-uclibc-ld  -m elf32btsmip   -r -o crypto/built-in.o crypto/crypto.o crypto/crypto_algapi.o crypto/pcompress.o crypto/aes_generic.o crypto/zlib.o crypto/unlzma.o 
