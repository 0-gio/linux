	.file	1 "bounds.c"
	.section .mdebug.abi32
	.previous
	.gnu_attribute 4, 3

 # -G value = 0, Arch = mips32r2, ISA = 33
 # GNU C (Buildroot 2011.08) version 4.6.1 (mipsel-unknown-linux-uclibc)
 #	compiled by GNU C version 4.5.2, GMP version 5.0.1, MPFR version 3.0.1, MPC version 0.9
 # GGC heuristics: --param ggc-min-expand=100 --param ggc-min-heapsize=131072
 # angegebene Optionen:  -nostdinc -I include
 # -I /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include
 # -I /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-ur8
 # -I /home/jpluschke/FBox/test/GPL_test/7270_05.20-22011/GPL/linux-2.6.32/arch/mips/include/asm/mach-generic
 # -iprefix /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ur8-gcc_x86_64/usr/bin/../lib/gcc/mipsel-unknown-linux-uclibc/4.6.1/
 # -isysroot /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ur8-gcc_x86_64/usr/bin/../mipsel-unknown-linux-uclibc/sysroot
 # -D __KERNEL__ -D VMLINUX_LOAD_ADDRESS=0xffffffff94100000 -D DATAOFFSET=0
 # -D KBUILD_STR(s)=#s -D KBUILD_BASENAME=KBUILD_STR(bounds)
 # -D KBUILD_MODNAME=KBUILD_STR(bounds)
 # -isystem /home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7270/archiv/tmp-ur8-gcc_x86_64/usr/bin/../lib/gcc/mipsel-unknown-linux-uclibc/4.6.1/include
 # -include include/linux/autoconf.h -MD kernel/.bounds.s.d kernel/bounds.c
 # -G 0 -mno-check-zero-division -mabi=32 -mno-abicalls -msoft-float
 # -march=mips32r2 -mtune=mips32r2 -mllsc -mno-synci -mno-shared
 # -auxbase-strip kernel/bounds.s -Os -Wall -Wundef -Wstrict-prototypes
 # -Wno-trigraphs -Werror=implicit-function-declaration
 # -Wno-format-security -Wno-error=implicit-function-declaration
 # -Wno-error=unused-but-set-variable -Wframe-larger-than=1024
 # -Wdeclaration-after-statement -Wno-pointer-sign -fno-strict-aliasing
 # -fno-common -fno-delete-null-pointer-checks
 # -freorder-blocks-and-partition -ffunction-sections -falign-functions=32
 # -falign-loops=32 -falign-jumps=32 -fno-pic -ffreestanding
 # -fno-stack-protector -fomit-frame-pointer -fno-strict-overflow
 # -fno-dwarf2-cfi-asm -fconserve-stack -fverbose-asm
 # angeschaltete Optionen:  -fauto-inc-dec -fbranch-count-reg
 # -fcaller-saves -fcombine-stack-adjustments -fcompare-elim
 # -fcprop-registers -fcrossjumping -fcse-follow-jumps -fdefer-pop
 # -fdelayed-branch -fdevirtualize -fearly-inlining
 # -feliminate-unused-debug-types -fexpensive-optimizations
 # -fforward-propagate -ffunction-cse -ffunction-sections -fgcse -fgcse-lm
 # -fguess-branch-probability -fident -fif-conversion -fif-conversion2
 # -findirect-inlining -finline -finline-functions
 # -finline-functions-called-once -finline-small-functions -fipa-cp
 # -fipa-profile -fipa-pure-const -fipa-reference -fipa-sra
 # -fira-share-save-slots -fira-share-spill-slots -fivopts
 # -fkeep-static-consts -fleading-underscore -fmath-errno -fmerge-constants
 # -fmerge-debug-strings -fmove-loop-invariants -fomit-frame-pointer
 # -foptimize-register-move -foptimize-sibling-calls -fpartial-inlining
 # -fpcc-struct-return -fpeephole -fpeephole2 -fprefetch-loop-arrays
 # -fregmove -freorder-blocks -freorder-blocks-and-partition
 # -freorder-functions -frerun-cse-after-loop
 # -fsched-critical-path-heuristic -fsched-dep-count-heuristic
 # -fsched-group-heuristic -fsched-interblock -fsched-last-insn-heuristic
 # -fsched-rank-heuristic -fsched-spec -fsched-spec-insn-heuristic
 # -fsched-stalled-insns-dep -fschedule-insns2 -fshow-column -fsigned-zeros
 # -fsplit-ivs-in-unroller -fsplit-wide-types -fstrict-volatile-bitfields
 # -fthread-jumps -ftoplevel-reorder -ftrapping-math -ftree-bit-ccp
 # -ftree-builtin-call-dce -ftree-ccp -ftree-ch -ftree-copy-prop
 # -ftree-copyrename -ftree-cselim -ftree-dce -ftree-dominator-opts
 # -ftree-dse -ftree-forwprop -ftree-fre -ftree-loop-if-convert
 # -ftree-loop-im -ftree-loop-ivcanon -ftree-loop-optimize
 # -ftree-parallelize-loops= -ftree-phiprop -ftree-pre -ftree-pta
 # -ftree-reassoc -ftree-scev-cprop -ftree-sink -ftree-slp-vectorize
 # -ftree-sra -ftree-switch-conversion -ftree-ter -ftree-vect-loop-version
 # -ftree-vrp -funit-at-a-time -fverbose-asm -fzero-initialized-in-bss
 # -mbranch-likely -mdivide-traps -mdouble-float -mel -mexplicit-relocs
 # -mextern-sdata -mfp-exceptions -mfp32 -mfused-madd -mgp32 -mgpopt -mllsc
 # -mlocal-sdata -mlong32 -mmemcpy -mno-mdmx -mno-mips16 -mno-mips3d
 # -msoft-float -msplit-addresses -muclibc

 # Compiler executable checksum: bb1454f3825df48dffc534974a8d18f1

	.section	.text.unlikely.foo,"ax",@progbits
	.align	2
$LCOLDB0:
	.section	.text.foo,"ax",@progbits
$LHOTB0:
	.align	2
	.globl	foo
	.set	nomips16
	.ent	foo
	.type	foo, @function
foo:
	.frame	$sp,0,$31		# vars= 0, regs= 0/0, args= 0, gp= 0
	.mask	0x00000000,0
	.fmask	0x00000000,0
#APP
 # 16 "kernel/bounds.c" 1
	
->NR_PAGEFLAGS 23 __NR_PAGEFLAGS	 #
 # 0 "" 2
 # 17 "kernel/bounds.c" 1
	
->MAX_NR_ZONES 2 __MAX_NR_ZONES	 #
 # 0 "" 2
#NO_APP
	j	$31
	.end	foo
	.size	foo, .-foo
	.section	.text.unlikely.foo
$LCOLDE0:
	.section	.text.foo
$LHOTE0:
	.ident	"GCC: (Buildroot 2011.08) 4.6.1"
