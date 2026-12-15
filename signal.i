# 1 "arch/mips/kernel/signal.c"
# 1 "<eingebaut>"
# 1 "<Kommandozeile>"
# 1 "./include/linux/autoconf.h" 1
# 1 "<Kommandozeile>" 2
# 1 "arch/mips/kernel/signal.c"
# 10 "arch/mips/kernel/signal.c"
# 1 "include/linux/cache.h" 1



# 1 "include/linux/kernel.h" 1
# 10 "include/linux/kernel.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include/stdarg.h" 1 3 4
# 40 "/home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include/stdarg.h" 3 4
typedef __builtin_va_list __gnuc_va_list;
# 102 "/home/jpluschke/FBox/test/GPL_test/GU_SELL11_GPL_7390/archiv/tmp-iks-gcc_x86_64/usr/bin/../lib/gcc/mips-unknown-linux-uclibc/4.6.1/include/stdarg.h" 3 4
typedef __gnuc_va_list va_list;
# 11 "include/linux/kernel.h" 2
# 1 "include/linux/linkage.h" 1



# 1 "include/linux/compiler.h" 1
# 40 "include/linux/compiler.h"
# 1 "include/linux/compiler-gcc4.h" 1





# 1 "include/linux/compiler-gcc.h" 1
# 7 "include/linux/compiler-gcc4.h" 2
# 41 "include/linux/compiler.h" 2
# 5 "include/linux/linkage.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/linkage.h" 1
# 6 "include/linux/linkage.h" 2
# 12 "include/linux/kernel.h" 2
# 1 "include/linux/stddef.h" 1
# 15 "include/linux/stddef.h"
enum {
 false = 0,
 true = 1
};
# 13 "include/linux/kernel.h" 2
# 1 "include/linux/types.h" 1
# 11 "include/linux/types.h"
# 1 "include/linux/posix_types.h" 1
# 36 "include/linux/posix_types.h"
typedef struct {
 unsigned long fds_bits [(1024/(8 * sizeof(unsigned long)))];
} __kernel_fd_set;


typedef void (*__kernel_sighandler_t)(int);


typedef int __kernel_key_t;
typedef int __kernel_mqd_t;

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/posix_types.h" 1
# 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/posix_types.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sgidefs.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/posix_types.h" 2







typedef unsigned long __kernel_ino_t;
typedef unsigned int __kernel_mode_t;

typedef unsigned long __kernel_nlink_t;




typedef long __kernel_off_t;
typedef int __kernel_pid_t;
typedef int __kernel_ipc_pid_t;
typedef unsigned int __kernel_uid_t;
typedef unsigned int __kernel_gid_t;

typedef unsigned int __kernel_size_t;
typedef int __kernel_ssize_t;
typedef int __kernel_ptrdiff_t;






typedef long __kernel_time_t;
typedef long __kernel_suseconds_t;
typedef long __kernel_clock_t;
typedef int __kernel_timer_t;
typedef int __kernel_clockid_t;
typedef long __kernel_daddr_t;
typedef char * __kernel_caddr_t;

typedef unsigned short __kernel_uid16_t;
typedef unsigned short __kernel_gid16_t;
typedef unsigned int __kernel_uid32_t;
typedef unsigned int __kernel_gid32_t;
typedef __kernel_uid_t __kernel_old_uid_t;
typedef __kernel_gid_t __kernel_old_gid_t;
typedef unsigned int __kernel_old_dev_t;


typedef long long __kernel_loff_t;


typedef struct {

 long val[2];




} __kernel_fsid_t;




static __inline__ __attribute__((always_inline)) void __FD_SET(unsigned long __fd, __kernel_fd_set *__fdsetp)
{
 unsigned long __tmp = __fd / (8 * sizeof(unsigned long));
 unsigned long __rem = __fd % (8 * sizeof(unsigned long));
 __fdsetp->fds_bits[__tmp] |= (1UL<<__rem);
}


static __inline__ __attribute__((always_inline)) void __FD_CLR(unsigned long __fd, __kernel_fd_set *__fdsetp)
{
 unsigned long __tmp = __fd / (8 * sizeof(unsigned long));
 unsigned long __rem = __fd % (8 * sizeof(unsigned long));
 __fdsetp->fds_bits[__tmp] &= ~(1UL<<__rem);
}


static __inline__ __attribute__((always_inline)) int __FD_ISSET(unsigned long __fd, const __kernel_fd_set *__p)
{
 unsigned long __tmp = __fd / (8 * sizeof(unsigned long));
 unsigned long __rem = __fd % (8 * sizeof(unsigned long));
 return (__p->fds_bits[__tmp] & (1UL<<__rem)) != 0;
}






static __inline__ __attribute__((always_inline)) void __FD_ZERO(__kernel_fd_set *__p)
{
 unsigned long *__tmp = __p->fds_bits;
 int __i;

 if (__builtin_constant_p((1024/(8 * sizeof(unsigned long))))) {
  switch ((1024/(8 * sizeof(unsigned long)))) {
  case 16:
   __tmp[ 0] = 0; __tmp[ 1] = 0;
   __tmp[ 2] = 0; __tmp[ 3] = 0;
   __tmp[ 4] = 0; __tmp[ 5] = 0;
   __tmp[ 6] = 0; __tmp[ 7] = 0;
   __tmp[ 8] = 0; __tmp[ 9] = 0;
   __tmp[10] = 0; __tmp[11] = 0;
   __tmp[12] = 0; __tmp[13] = 0;
   __tmp[14] = 0; __tmp[15] = 0;
   return;

  case 8:
   __tmp[ 0] = 0; __tmp[ 1] = 0;
   __tmp[ 2] = 0; __tmp[ 3] = 0;
   __tmp[ 4] = 0; __tmp[ 5] = 0;
   __tmp[ 6] = 0; __tmp[ 7] = 0;
   return;

  case 4:
   __tmp[ 0] = 0; __tmp[ 1] = 0;
   __tmp[ 2] = 0; __tmp[ 3] = 0;
   return;
  }
 }
 __i = (1024/(8 * sizeof(unsigned long)));
 while (__i) {
  __i--;
  *__tmp = 0;
  __tmp++;
 }
}
# 48 "include/linux/posix_types.h" 2
# 12 "include/linux/types.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/types.h" 1
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/types.h"
# 1 "include/asm-generic/int-ll64.h" 1
# 17 "include/asm-generic/int-ll64.h"
typedef __signed__ char __s8;
typedef unsigned char __u8;

typedef __signed__ short __s16;
typedef unsigned short __u16;

typedef __signed__ int __s32;
typedef unsigned int __u32;


__extension__ typedef __signed__ long long __s64;
__extension__ typedef unsigned long long __u64;
# 40 "include/asm-generic/int-ll64.h"
typedef signed char s8;
typedef unsigned char u8;

typedef signed short s16;
typedef unsigned short u16;

typedef signed int s32;
typedef unsigned int u32;

typedef signed long long s64;
typedef unsigned long long u64;
# 16 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/types.h" 2




typedef unsigned short umode_t;
# 37 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/types.h"
typedef u32 dma_addr_t;

typedef u64 dma64_addr_t;







typedef unsigned long phys_t;
# 13 "include/linux/types.h" 2



typedef __u32 __kernel_dev_t;

typedef __kernel_fd_set fd_set;
typedef __kernel_dev_t dev_t;
typedef __kernel_ino_t ino_t;
typedef __kernel_mode_t mode_t;
typedef __kernel_nlink_t nlink_t;
typedef __kernel_off_t off_t;
typedef __kernel_pid_t pid_t;
typedef __kernel_daddr_t daddr_t;
typedef __kernel_key_t key_t;
typedef __kernel_suseconds_t suseconds_t;
typedef __kernel_timer_t timer_t;
typedef __kernel_clockid_t clockid_t;
typedef __kernel_mqd_t mqd_t;


typedef _Bool bool;

typedef __kernel_uid32_t uid_t;
typedef __kernel_gid32_t gid_t;
typedef __kernel_uid16_t uid16_t;
typedef __kernel_gid16_t gid16_t;

typedef unsigned long uintptr_t;
# 57 "include/linux/types.h"
typedef __kernel_loff_t loff_t;
# 66 "include/linux/types.h"
typedef __kernel_size_t size_t;




typedef __kernel_ssize_t ssize_t;




typedef __kernel_ptrdiff_t ptrdiff_t;




typedef __kernel_time_t time_t;




typedef __kernel_clock_t clock_t;




typedef __kernel_caddr_t caddr_t;



typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;


typedef unsigned char unchar;
typedef unsigned short ushort;
typedef unsigned int uint;
typedef unsigned long ulong;




typedef __u8 u_int8_t;
typedef __s8 int8_t;
typedef __u16 u_int16_t;
typedef __s16 int16_t;
typedef __u32 u_int32_t;
typedef __s32 int32_t;



typedef __u8 uint8_t;
typedef __u16 uint16_t;
typedef __u32 uint32_t;


typedef __u64 uint64_t;
typedef __u64 u_int64_t;
typedef __s64 int64_t;
# 142 "include/linux/types.h"
typedef unsigned long sector_t;
# 151 "include/linux/types.h"
typedef unsigned long blkcnt_t;
# 180 "include/linux/types.h"
typedef __u16 __le16;
typedef __u16 __be16;
typedef __u32 __le32;
typedef __u32 __be32;

typedef __u64 __le64;
typedef __u64 __be64;

typedef __u16 __sum16;
typedef __u32 __wsum;


typedef unsigned gfp_t;
typedef unsigned fmode_t;




typedef u32 phys_addr_t;


typedef phys_addr_t resource_size_t;

struct ustat {
 __kernel_daddr_t f_tfree;
 __kernel_ino_t f_tinode;
 char f_fname[6];
 char f_fpack[6];
};
# 14 "include/linux/kernel.h" 2

# 1 "include/linux/bitops.h" 1
# 17 "include/linux/bitops.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 1
# 17 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
# 1 "include/linux/irqflags.h" 1
# 14 "include/linux/irqflags.h"
# 1 "include/linux/typecheck.h" 1
# 15 "include/linux/irqflags.h" 2
# 57 "include/linux/irqflags.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 1
# 17 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 1
# 17 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-features.h" 1
# 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-features.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu.h" 1
# 162 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu.h"
enum cpu_type_enum {
 CPU_UNKNOWN,




 CPU_R2000, CPU_R3000, CPU_R3000A, CPU_R3041, CPU_R3051, CPU_R3052,
 CPU_R3081, CPU_R3081E,




 CPU_R6000, CPU_R6000A,




 CPU_R4000PC, CPU_R4000SC, CPU_R4000MC, CPU_R4200, CPU_R4300, CPU_R4310,
 CPU_R4400PC, CPU_R4400SC, CPU_R4400MC, CPU_R4600, CPU_R4640, CPU_R4650,
 CPU_R4700, CPU_R5000, CPU_R5000A, CPU_R5500, CPU_NEVADA, CPU_R5432,
 CPU_R10000, CPU_R12000, CPU_R14000, CPU_VR41XX, CPU_VR4111, CPU_VR4121,
 CPU_VR4122, CPU_VR4131, CPU_VR4133, CPU_VR4181, CPU_VR4181A, CPU_RM7000,
 CPU_SR71000, CPU_RM9000, CPU_TX49XX,




 CPU_R8000,




 CPU_TX3912, CPU_TX3922, CPU_TX3927,




 CPU_4KC, CPU_4KEC, CPU_4KSC, CPU_24K, CPU_34K, CPU_1004K, CPU_74K,
 CPU_AU1000, CPU_AU1100, CPU_AU1200, CPU_AU1210, CPU_AU1250, CPU_AU1500,
 CPU_AU1550, CPU_PR4450, CPU_BCM3302, CPU_BCM4710,




 CPU_5KC, CPU_20KC, CPU_25KF, CPU_SB1, CPU_SB1A, CPU_LOONGSON2,

 CPU_LAST
};
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-features.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-info.h" 1
# 17 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-info.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cache.h" 1
# 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cache.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/kmalloc.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cache.h" 2
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-info.h" 2




struct cache_desc {
 unsigned int waysize;
 unsigned short sets;
 unsigned char ways;
 unsigned char linesz;
 unsigned char waybit;
 unsigned char flags;
};
# 41 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-info.h"
struct cpuinfo_mips {
 unsigned long udelay_val;
 unsigned long asid_cache;




 unsigned long options;
 unsigned long ases;
 unsigned int processor_id;
 unsigned int fpu_id;
 unsigned int cputype;
 int isa_level;
 int tlbsize;
 struct cache_desc icache;
 struct cache_desc dcache;
 struct cache_desc scache;
 struct cache_desc tcache;
 int srsets;
 int core;
# 73 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-info.h"
 void *data;
 unsigned int watch_reg_count;
 unsigned int watch_reg_use_cnt;

 u16 watch_reg_masks[4];
} __attribute__((aligned((1 << 5))));

extern struct cpuinfo_mips cpu_data[];



extern void cpu_probe(void);
extern void cpu_report(void);

extern const char *__cpu_name[];
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-features.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv/cpu-feature-overrides.h" 1
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cpu-features.h" 2
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h" 2
# 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h"
extern void mips_ihb(void);



__asm__(".macro " "_ssnop" "; " "sll $0, $0, 1" "; .endm"); static inline __attribute__((always_inline)) void _ssnop(void) { __asm__ __volatile__ ("_ssnop"); }



__asm__(".macro " "_ehb" "; " "sll $0, $0, 3" "; .endm"); static inline __attribute__((always_inline)) void _ehb(void) { __asm__ __volatile__ ("_ehb"); }
# 51 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h"
__asm__(".macro " "mtc0_tlbw_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void mtc0_tlbw_hazard(void) { __asm__ __volatile__ ("mtc0_tlbw_hazard"); }


__asm__(".macro " "tlbw_use_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void tlbw_use_hazard(void) { __asm__ __volatile__ ("tlbw_use_hazard"); }


__asm__(".macro " "tlb_probe_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void tlb_probe_hazard(void) { __asm__ __volatile__ ("tlb_probe_hazard"); }


__asm__(".macro " "irq_enable_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void irq_enable_hazard(void) { __asm__ __volatile__ ("irq_enable_hazard"); }


__asm__(".macro " "irq_disable_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void irq_disable_hazard(void) { __asm__ __volatile__ ("irq_disable_hazard"); }


__asm__(".macro " "back_to_back_c0_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void back_to_back_c0_hazard(void) { __asm__ __volatile__ ("back_to_back_c0_hazard"); }
# 256 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/hazards.h"
__asm__(".macro " "enable_fpu_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void enable_fpu_hazard(void) { __asm__ __volatile__ ("enable_fpu_hazard"); }


__asm__(".macro " "disable_fpu_hazard" "; " "_ehb" "; .endm"); static inline __attribute__((always_inline)) void disable_fpu_hazard(void) { __asm__ __volatile__ ("disable_fpu_hazard"); }
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h" 2

__asm__(
 "	.macro	raw_local_irq_enable				\n"
 "	.set	push						\n"
 "	.set	reorder						\n"
 "	.set	noat						\n"






 "	ei							\n"






 "	irq_enable_hazard					\n"
 "	.set	pop						\n"
 "	.endm");

extern void smtc_ipi_replay(void);

static inline __attribute__((always_inline)) void raw_local_irq_enable(void)
{







 __asm__ __volatile__(
  "raw_local_irq_enable"
  :
  :
  : "memory");
}
# 78 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h"
__asm__(
 "	.macro	raw_local_irq_disable\n"
 "	.set	push						\n"
 "	.set	noat						\n"






 "	di							\n"







 "	irq_disable_hazard					\n"
 "	.set	pop						\n"
 "	.endm							\n");

static inline __attribute__((always_inline)) void raw_local_irq_disable(void)
{
 __asm__ __volatile__(
  "raw_local_irq_disable"
  :
  :
  : "memory");
}

__asm__(
 "	.macro	raw_local_save_flags flags			\n"
 "	.set	push						\n"
 "	.set	reorder						\n"



 "	mfc0	\\flags, $12					\n"

 "	.set	pop						\n"
 "	.endm							\n");






__asm__(
 "	.macro	raw_local_irq_save result			\n"
 "	.set	push						\n"
 "	.set	reorder						\n"
 "	.set	noat						\n"







 "	di	\\result					\n"
 "	andi	\\result, 1					\n"







 "	irq_disable_hazard					\n"
 "	.set	pop						\n"
 "	.endm							\n");
# 158 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h"
__asm__(
 "	.macro	raw_local_irq_restore flags			\n"
 "	.set	push						\n"
 "	.set	noreorder					\n"
 "	.set	noat						\n"
# 175 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h"
 "	beqz	\\flags, 1f					\n"
 "	 di							\n"
 "	ei							\n"
 "1:								\n"
# 194 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h"
 "	irq_disable_hazard					\n"
 "	.set	pop						\n"
 "	.endm							\n");


static inline __attribute__((always_inline)) void raw_local_irq_restore(unsigned long flags)
{
 unsigned long __tmp1;
# 213 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/irqflags.h"
 __asm__ __volatile__(
  "raw_local_irq_restore\t%0"
  : "=r" (__tmp1)
  : "0" (flags)
  : "memory");
}

static inline __attribute__((always_inline)) void __raw_local_irq_restore(unsigned long flags)
{
 unsigned long __tmp1;

 __asm__ __volatile__(
  "raw_local_irq_restore\t%0"
  : "=r" (__tmp1)
  : "0" (flags)
  : "memory");
}

static inline __attribute__((always_inline)) int raw_irqs_disabled_flags(unsigned long flags)
{






 return !(flags & 1);

}
# 58 "include/linux/irqflags.h" 2
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/barrier.h" 1
# 20 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 1







# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/break.h" 1
# 9 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 2

static inline __attribute__((always_inline)) void __attribute__((noreturn)) BUG(void)
{
 __asm__ __volatile__("break %0" : : "i" (512));

 while (1)
  ;
}





static inline __attribute__((always_inline)) void __BUG_ON(unsigned long condition)
{
 if (__builtin_constant_p(condition)) {
  if (condition)
   BUG();
  else
   return;
 }
 __asm__ __volatile__("tne $0, %0, %1"
        : : "r" (condition), "i" (512));
}
# 42 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h"
# 1 "include/asm-generic/bug.h" 1
# 36 "include/asm-generic/bug.h"
extern void warn_on_slowpath(const char *file, const int line);
extern void warn_slowpath(const char *file, const int line,
  const char *fmt, ...) __attribute__((format(printf, 3, 4)));
# 43 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bug.h" 2
# 21 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/byteorder.h" 1
# 26 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/byteorder.h"
static inline __attribute__((always_inline)) __attribute__((__const__)) __u16 __arch_swab16(__u16 x)
{
 __asm__(
 "	wsbh	%0, %1			\n"
 : "=r" (x)
 : "r" (x));

 return x;
}


static inline __attribute__((always_inline)) __attribute__((__const__)) __u32 __arch_swab32(__u32 x)
{
 __asm__(
 "	wsbh	%0, %1			\n"
 "	rotr	%0, %0, 16		\n"
 : "=r" (x)
 : "r" (x));

 return x;
}
# 65 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/byteorder.h"
# 1 "include/linux/byteorder.h" 1




# 1 "include/linux/swab.h" 1





# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/byteorder.h" 1
# 7 "include/linux/swab.h" 2
# 46 "include/linux/swab.h"
static inline __attribute__((always_inline)) __attribute__((__const__)) __u16 ___swab16(__u16 val)
{

 return __arch_swab16(val);



}

static inline __attribute__((always_inline)) __attribute__((__const__)) __u32 ___swab32(__u32 val)
{

 return __arch_swab32(val);



}

static inline __attribute__((always_inline)) __attribute__((__const__)) __u64 ___swab64(__u64 val)
{



 __u32 h = val >> 32;
 __u32 l = val & ((1ULL << 32) - 1);
 return (((__u64)___swab32(l)) << 32) | ((__u64)(___swab32(h)));



}

static inline __attribute__((always_inline)) __attribute__((__const__)) __u32 ___swahw32(__u32 val)
{



 return ((__u32)( (((__u32)(val) & (__u32)0x0000ffffUL) << 16) | (((__u32)(val) & (__u32)0xffff0000UL) >> 16)));

}

static inline __attribute__((always_inline)) __attribute__((__const__)) __u32 ___swahb32(__u32 val)
{



 return ((__u32)( (((__u32)(val) & (__u32)0x00ff00ffUL) << 8) | (((__u32)(val) & (__u32)0xff00ff00UL) >> 8)));

}
# 148 "include/linux/swab.h"
static inline __attribute__((always_inline)) __u16 __swab16p(const __u16 *p)
{



 return (__builtin_constant_p((__u16)(*p)) ? ((__u16)( (((__u16)((*p)) & (__u16)0x00ffU) << 8) | (((__u16)((*p)) & (__u16)0xff00U) >> 8))) : ___swab16((*p)));

}





static inline __attribute__((always_inline)) __u32 __swab32p(const __u32 *p)
{



 return (__builtin_constant_p((__u32)(*p)) ? ((__u32)( (((__u32)((*p)) & (__u32)0x000000ffUL) << 24) | (((__u32)((*p)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((*p)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((*p)) & (__u32)0xff000000UL) >> 24))) : ___swab32((*p)));

}





static inline __attribute__((always_inline)) __u64 __swab64p(const __u64 *p)
{



 return (__builtin_constant_p((__u64)(*p)) ? ((__u64)( (((__u64)((*p)) & (__u64)0x00000000000000ffULL) << 56) | (((__u64)((*p)) & (__u64)0x000000000000ff00ULL) << 40) | (((__u64)((*p)) & (__u64)0x0000000000ff0000ULL) << 24) | (((__u64)((*p)) & (__u64)0x00000000ff000000ULL) << 8) | (((__u64)((*p)) & (__u64)0x000000ff00000000ULL) >> 8) | (((__u64)((*p)) & (__u64)0x0000ff0000000000ULL) >> 24) | (((__u64)((*p)) & (__u64)0x00ff000000000000ULL) >> 40) | (((__u64)((*p)) & (__u64)0xff00000000000000ULL) >> 56))) : ___swab64((*p)));

}







static inline __attribute__((always_inline)) __u32 __swahw32p(const __u32 *p)
{



 return (__builtin_constant_p((__u32)(*p)) ? ((__u32)( (((__u32)((*p)) & (__u32)0x0000ffffUL) << 16) | (((__u32)((*p)) & (__u32)0xffff0000UL) >> 16))) : ___swahw32((*p)));

}







static inline __attribute__((always_inline)) __u32 __swahb32p(const __u32 *p)
{



 return (__builtin_constant_p((__u32)(*p)) ? ((__u32)( (((__u32)((*p)) & (__u32)0x00ff00ffUL) << 8) | (((__u32)((*p)) & (__u32)0xff00ff00UL) >> 8))) : ___swahb32((*p)));

}





static inline __attribute__((always_inline)) void __swab16s(__u16 *p)
{



 *p = __swab16p(p);

}




static inline __attribute__((always_inline)) void __swab32s(__u32 *p)
{



 *p = __swab32p(p);

}





static inline __attribute__((always_inline)) void __swab64s(__u64 *p)
{



 *p = __swab64p(p);

}







static inline __attribute__((always_inline)) void __swahw32s(__u32 *p)
{



 *p = __swahw32p(p);

}







static inline __attribute__((always_inline)) void __swahb32s(__u32 *p)
{



 *p = __swahb32p(p);

}
# 6 "include/linux/byteorder.h" 2
# 88 "include/linux/byteorder.h"
static inline __attribute__((always_inline)) void __le16_to_cpus(__u16 *p)
{

 __swab16s(p);



}

static inline __attribute__((always_inline)) void __cpu_to_le16s(__u16 *p)
{

 __swab16s(p);



}

static inline __attribute__((always_inline)) void __le32_to_cpus(__u32 *p)
{

 __swab32s(p);

}

static inline __attribute__((always_inline)) void __cpu_to_le32s(__u32 *p)
{

 __swab32s(p);



}

static inline __attribute__((always_inline)) void __le64_to_cpus(__u64 *p)
{

 __swab64s(p);



}

static inline __attribute__((always_inline)) void __cpu_to_le64s(__u64 *p)
{

 __swab64s(p);



}

static inline __attribute__((always_inline)) void __be16_to_cpus(__u16 *p)
{



    p = p;

}

static inline __attribute__((always_inline)) void __cpu_to_be16s(__u16 *p)
{



    p = p;

}

static inline __attribute__((always_inline)) void __be32_to_cpus(__u32 *p)
{



    p = p;

}

static inline __attribute__((always_inline)) void __cpu_to_be32s(__u32 *p)
{



    p = p;

}

static inline __attribute__((always_inline)) void __be64_to_cpus(__u64 *p)
{



    p = p;

}

static inline __attribute__((always_inline)) void __cpu_to_be64s(__u64 *p)
{



    p = p;

}

static inline __attribute__((always_inline)) __u16 __le16_to_cpup(const __le16 *p)
{



 return __swab16p(( __u16 *)p);

}

static inline __attribute__((always_inline)) __u32 __le32_to_cpup(const __le32 *p)
{



 return __swab32p(( __u32 *)p);

}

static inline __attribute__((always_inline)) __u64 __le64_to_cpup(const __le64 *p)
{



 return __swab64p(( __u64 *)p);

}

static inline __attribute__((always_inline)) __le16 __cpu_to_le16p(const __u16 *p)
{



 return ( __le16)__swab16p(p);

}

static inline __attribute__((always_inline)) __le32 __cpu_to_le32p(const __u32 *p)
{



 return ( __le32)__swab32p(p);

}

static inline __attribute__((always_inline)) __le64 __cpu_to_le64p(const __u64 *p)
{



 return ( __le64)__swab64p(p);

}

static inline __attribute__((always_inline)) __u16 __be16_to_cpup(const __be16 *p)
{

 return ( __u16)*p;



}

static inline __attribute__((always_inline)) __u32 __be32_to_cpup(const __be32 *p)
{

 return ( __u32)*p;



}

static inline __attribute__((always_inline)) __u64 __be64_to_cpup(const __be64 *p)
{

 return ( __u64)*p;



}

static inline __attribute__((always_inline)) __be16 __cpu_to_be16p(const __u16 *p)
{

 return ( __be16)*p;



}

static inline __attribute__((always_inline)) __be32 __cpu_to_be32p(const __u32 *p)
{

 return ( __be32)*p;



}

static inline __attribute__((always_inline)) __be64 __cpu_to_be64p(const __u64 *p)
{

 return ( __be64)*p;



}
# 363 "include/linux/byteorder.h"
static inline __attribute__((always_inline)) void le16_add_cpu(__le16 *var, u16 val)
{
 *var = (( __le16)(__builtin_constant_p((__u16)(__le16_to_cpup(var) + val)) ? ((__u16)( (((__u16)((__le16_to_cpup(var) + val)) & (__u16)0x00ffU) << 8) | (((__u16)((__le16_to_cpup(var) + val)) & (__u16)0xff00U) >> 8))) : ___swab16((__le16_to_cpup(var) + val))));
}

static inline __attribute__((always_inline)) void le32_add_cpu(__le32 *var, u32 val)
{
 *var = (( __le32)(__builtin_constant_p((__u32)(__le32_to_cpup(var) + val)) ? ((__u32)( (((__u32)((__le32_to_cpup(var) + val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((__le32_to_cpup(var) + val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((__le32_to_cpup(var) + val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((__le32_to_cpup(var) + val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((__le32_to_cpup(var) + val))));
}

static inline __attribute__((always_inline)) void le64_add_cpu(__le64 *var, u64 val)
{
 *var = (( __le64)(__builtin_constant_p((__u64)(__le64_to_cpup(var) + val)) ? ((__u64)( (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x00000000000000ffULL) << 56) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x000000000000ff00ULL) << 40) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x0000000000ff0000ULL) << 24) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x00000000ff000000ULL) << 8) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x000000ff00000000ULL) >> 8) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x0000ff0000000000ULL) >> 24) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0x00ff000000000000ULL) >> 40) | (((__u64)((__le64_to_cpup(var) + val)) & (__u64)0xff00000000000000ULL) >> 56))) : ___swab64((__le64_to_cpup(var) + val))));
}

static inline __attribute__((always_inline)) void be16_add_cpu(__be16 *var, u16 val)
{
 *var = (( __be16)(__u16)(__be16_to_cpup(var) + val));
}

static inline __attribute__((always_inline)) void be32_add_cpu(__be32 *var, u32 val)
{
 *var = (( __be32)(__u32)(__be32_to_cpup(var) + val));
}

static inline __attribute__((always_inline)) void be64_add_cpu(__be64 *var, u64 val)
{
 *var = (( __be64)(__u64)(__be64_to_cpup(var) + val));
}
# 66 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/byteorder.h" 2
# 22 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/war.h" 1
# 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/war.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-fusiv/war.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/war.h" 2
# 25 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 63 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) void set_bit(unsigned long nr, volatile unsigned long *addr)
{
 unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
 unsigned short bit = nr & 31UL;
 unsigned long temp;

 if (1 && 0) {
  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1			# set_bit	\n"
  "	or	%0, %2					\n"
  "	" "sc	" "%0, %1					\n"
  "	beqzl	%0, 1b					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (1UL << bit), "m" (*m));

 } else if (__builtin_constant_p(bit)) {
  __asm__ __volatile__(
  "1:	" "ll	" "%0, %1			# set_bit	\n"
  "	" "ins    " "%0, %4, %2, 1				\n"
  "	" "sc	" "%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (bit), "m" (*m), "r" (~0));

 } else if (1) {
  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1			# set_bit	\n"
  "	or	%0, %2					\n"
  "	" "sc	" "%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (1UL << bit), "m" (*m));
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  *a |= mask;
  raw_local_irq_restore(flags);
 }
}
# 128 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) void clear_bit(unsigned long nr, volatile unsigned long *addr)
{
 unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
 unsigned short bit = nr & 31UL;
 unsigned long temp;

 if (1 && 0) {
  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1			# clear_bit	\n"
  "	and	%0, %2					\n"
  "	" "sc	" "%0, %1					\n"
  "	beqzl	%0, 1b					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (~(1UL << bit)), "m" (*m));

 } else if (__builtin_constant_p(bit)) {
  __asm__ __volatile__(
  "1:	" "ll	" "%0, %1			# clear_bit	\n"
  "	" "ins    " "%0, $0, %2, 1				\n"
  "	" "sc	" "%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (bit), "m" (*m));

 } else if (1) {
  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1			# clear_bit	\n"
  "	and	%0, %2					\n"
  "	" "sc	" "%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (~(1UL << bit)), "m" (*m));
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  *a &= ~mask;
  raw_local_irq_restore(flags);
 }
}
# 191 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) void clear_bit_unlock(unsigned long nr, volatile unsigned long *addr)
{
 __asm__ __volatile__("		\n" : : :"memory");
 clear_bit(nr, addr);
}
# 206 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) void change_bit(unsigned long nr, volatile unsigned long *addr)
{
 unsigned short bit = nr & 31UL;

 if (1 && 0) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3				\n"
  "1:	" "ll	" "%0, %1		# change_bit	\n"
  "	xor	%0, %2				\n"
  "	" "sc	" "%0, %1				\n"
  "	beqzl	%0, 1b				\n"
  "	.set	mips0				\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (1UL << bit), "m" (*m));
 } else if (1) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3				\n"
  "1:	" "ll	" "%0, %1		# change_bit	\n"
  "	xor	%0, %2				\n"
  "	" "sc	" "%0, %1				\n"
  "	beqz	%0, 2f				\n"
  "	.subsection 2				\n"
  "2:	b	1b				\n"
  "	.previous				\n"
  "	.set	mips0				\n"
  : "=&r" (temp), "=m" (*m)
  : "ir" (1UL << bit), "m" (*m));
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  *a ^= mask;
  raw_local_irq_restore(flags);
 }
}
# 260 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) int test_and_set_bit(unsigned long nr,
 volatile unsigned long *addr)
{
 unsigned short bit = nr & 31UL;
 unsigned long res;

 __asm__ __volatile__("		\n" : : :"memory");

 if (1 && 0) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_set_bit	\n"
  "	or	%2, %0, %3				\n"
  "	" "sc	" "%2, %1					\n"
  "	beqzl	%2, 1b					\n"
  "	and	%2, %0, %3				\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else if (1) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	push					\n"
  "	.set	noreorder				\n"
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_set_bit	\n"
  "	or	%2, %0, %3				\n"
  "	" "sc	" "%2, %1					\n"
  "	beqz	%2, 2f					\n"
  "	 and	%2, %0, %3				\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	 nop						\n"
  "	.previous					\n"
  "	.set	pop					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  res = (mask & *a);
  *a |= mask;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return res != 0;
}
# 330 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) int test_and_set_bit_lock(unsigned long nr,
 volatile unsigned long *addr)
{
 unsigned short bit = nr & 31UL;
 unsigned long res;

 if (1 && 0) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_set_bit	\n"
  "	or	%2, %0, %3				\n"
  "	" "sc	" "%2, %1					\n"
  "	beqzl	%2, 1b					\n"
  "	and	%2, %0, %3				\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else if (1) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	push					\n"
  "	.set	noreorder				\n"
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_set_bit	\n"
  "	or	%2, %0, %3				\n"
  "	" "sc	" "%2, %1					\n"
  "	beqz	%2, 2f					\n"
  "	 and	%2, %0, %3				\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	 nop						\n"
  "	.previous					\n"
  "	.set	pop					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  res = (mask & *a);
  *a |= mask;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return res != 0;
}
# 397 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) int test_and_clear_bit(unsigned long nr,
 volatile unsigned long *addr)
{
 unsigned short bit = nr & 31UL;
 unsigned long res;

 __asm__ __volatile__("		\n" : : :"memory");

 if (1 && 0) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_clear_bit	\n"
  "	or	%2, %0, %3				\n"
  "	xor	%2, %3					\n"
  "	" "sc	" "%2, %1					\n"
  "	beqzl	%2, 1b					\n"
  "	and	%2, %0, %3				\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");

 } else if (__builtin_constant_p(nr)) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "1:	" "ll	" "%0, %1		# test_and_clear_bit	\n"
  "	" "ext    " "%2, %0, %3, 1				\n"
  "	" "ins    " "%0, $0, %3, 1				\n"
  "	" "sc	" "%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "ir" (bit), "m" (*m)
  : "memory");

 } else if (1) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	push					\n"
  "	.set	noreorder				\n"
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_clear_bit	\n"
  "	or	%2, %0, %3				\n"
  "	xor	%2, %3					\n"
  "	" "sc	" "%2, %1					\n"
  "	beqz	%2, 2f					\n"
  "	 and	%2, %0, %3				\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	 nop						\n"
  "	.previous					\n"
  "	.set	pop					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  res = (mask & *a);
  *a &= ~mask;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return res != 0;
}
# 487 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) int test_and_change_bit(unsigned long nr,
 volatile unsigned long *addr)
{
 unsigned short bit = nr & 31UL;
 unsigned long res;

 __asm__ __volatile__("		\n" : : :"memory");

 if (1 && 0) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_change_bit	\n"
  "	xor	%2, %0, %3				\n"
  "	" "sc	" "%2, %1					\n"
  "	beqzl	%2, 1b					\n"
  "	and	%2, %0, %3				\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else if (1) {
  unsigned long *m = ((unsigned long *) addr) + (nr >> 5);
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	push					\n"
  "	.set	noreorder				\n"
  "	.set	mips3					\n"
  "1:	" "ll	" "%0, %1		# test_and_change_bit	\n"
  "	xor	%2, %0, %3				\n"
  "	" "sc	" "\t%2, %1				\n"
  "	beqz	%2, 2f					\n"
  "	 and	%2, %0, %3				\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	 nop						\n"
  "	.previous					\n"
  "	.set	pop					\n"
  : "=&r" (temp), "=m" (*m), "=&r" (res)
  : "r" (1UL << bit), "m" (*m)
  : "memory");
 } else {
  volatile unsigned long *a = addr;
  unsigned long mask;
  unsigned long flags;

  a += nr >> 5;
  mask = 1UL << bit;
  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  res = (mask & *a);
  *a ^= mask;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return res != 0;
}

# 1 "include/asm-generic/bitops/non-atomic.h" 1
# 15 "include/asm-generic/bitops/non-atomic.h"
static inline __attribute__((always_inline)) void __set_bit(int nr, volatile unsigned long *addr)
{
 unsigned long mask = (1UL << ((nr) % 32));
 unsigned long *p = ((unsigned long *)addr) + ((nr) / 32);

 *p |= mask;
}

static inline __attribute__((always_inline)) void __clear_bit(int nr, volatile unsigned long *addr)
{
 unsigned long mask = (1UL << ((nr) % 32));
 unsigned long *p = ((unsigned long *)addr) + ((nr) / 32);

 *p &= ~mask;
}
# 40 "include/asm-generic/bitops/non-atomic.h"
static inline __attribute__((always_inline)) void __change_bit(int nr, volatile unsigned long *addr)
{
 unsigned long mask = (1UL << ((nr) % 32));
 unsigned long *p = ((unsigned long *)addr) + ((nr) / 32);

 *p ^= mask;
}
# 57 "include/asm-generic/bitops/non-atomic.h"
static inline __attribute__((always_inline)) int __test_and_set_bit(int nr, volatile unsigned long *addr)
{
 unsigned long mask = (1UL << ((nr) % 32));
 unsigned long *p = ((unsigned long *)addr) + ((nr) / 32);
 unsigned long old = *p;

 *p = old | mask;
 return (old & mask) != 0;
}
# 76 "include/asm-generic/bitops/non-atomic.h"
static inline __attribute__((always_inline)) int __test_and_clear_bit(int nr, volatile unsigned long *addr)
{
 unsigned long mask = (1UL << ((nr) % 32));
 unsigned long *p = ((unsigned long *)addr) + ((nr) / 32);
 unsigned long old = *p;

 *p = old & ~mask;
 return (old & mask) != 0;
}


static inline __attribute__((always_inline)) int __test_and_change_bit(int nr,
         volatile unsigned long *addr)
{
 unsigned long mask = (1UL << ((nr) % 32));
 unsigned long *p = ((unsigned long *)addr) + ((nr) / 32);
 unsigned long old = *p;

 *p = old ^ mask;
 return (old & mask) != 0;
}






static inline __attribute__((always_inline)) int test_bit(int nr, const volatile unsigned long *addr)
{
 return 1UL & (addr[((nr) / 32)] >> (nr & (32 -1)));
}
# 550 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 560 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) void __clear_bit_unlock(unsigned long nr, volatile unsigned long *addr)
{
 __asm__ __volatile__("		\n" : : :"memory");
 __clear_bit(nr, addr);
}





static inline __attribute__((always_inline)) unsigned long __fls(unsigned long word)
{
 int num;

 if (32 == 32 &&
     __builtin_constant_p(((cpu_data[0].isa_level & 0x00000020) | (cpu_data[0].isa_level & 0x00000040) | (cpu_data[0].isa_level & 0x00000080) | (cpu_data[0].isa_level & 0x00000100))) && ((cpu_data[0].isa_level & 0x00000020) | (cpu_data[0].isa_level & 0x00000040) | (cpu_data[0].isa_level & 0x00000080) | (cpu_data[0].isa_level & 0x00000100))) {
  __asm__(
  "	.set	push					\n"
  "	.set	mips32					\n"
  "	clz	%0, %1					\n"
  "	.set	pop					\n"
  : "=r" (num)
  : "r" (word));

  return 31 - num;
 }

 if (32 == 64 &&
     __builtin_constant_p(((cpu_data[0].isa_level & 0x00000080) | (cpu_data[0].isa_level & 0x00000100))) && ((cpu_data[0].isa_level & 0x00000080) | (cpu_data[0].isa_level & 0x00000100))) {
  __asm__(
  "	.set	push					\n"
  "	.set	mips64					\n"
  "	dclz	%0, %1					\n"
  "	.set	pop					\n"
  : "=r" (num)
  : "r" (word));

  return 63 - num;
 }

 num = 32 - 1;







 if (!(word & (~0ul << (32 -16)))) {
  num -= 16;
  word <<= 16;
 }
 if (!(word & (~0ul << (32 -8)))) {
  num -= 8;
  word <<= 8;
 }
 if (!(word & (~0ul << (32 -4)))) {
  num -= 4;
  word <<= 4;
 }
 if (!(word & (~0ul << (32 -2)))) {
  num -= 2;
  word <<= 2;
 }
 if (!(word & (~0ul << (32 -1))))
  num -= 1;
 return num;
}
# 636 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) unsigned long __ffs(unsigned long word)
{
 return __fls(word & -word);
}
# 648 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) int fls(int x)
{
 int r;

 if (__builtin_constant_p(((cpu_data[0].isa_level & 0x00000020) | (cpu_data[0].isa_level & 0x00000040) | (cpu_data[0].isa_level & 0x00000080) | (cpu_data[0].isa_level & 0x00000100))) && ((cpu_data[0].isa_level & 0x00000020) | (cpu_data[0].isa_level & 0x00000040) | (cpu_data[0].isa_level & 0x00000080) | (cpu_data[0].isa_level & 0x00000100))) {
  __asm__("clz %0, %1" : "=r" (x) : "r" (x));

  return 32 - x;
 }

 r = 32;
 if (!x)
  return 0;
 if (!(x & 0xffff0000u)) {
  x <<= 16;
  r -= 16;
 }
 if (!(x & 0xff000000u)) {
  x <<= 8;
  r -= 8;
 }
 if (!(x & 0xf0000000u)) {
  x <<= 4;
  r -= 4;
 }
 if (!(x & 0xc0000000u)) {
  x <<= 2;
  r -= 2;
 }
 if (!(x & 0x80000000u)) {
  x <<= 1;
  r -= 1;
 }
 return r;
}

# 1 "include/asm-generic/bitops/fls64.h" 1
# 18 "include/asm-generic/bitops/fls64.h"
static inline __attribute__((always_inline)) int fls64(__u64 x)
{
 __u32 h = x >> 32;
 if (h)
  return fls(h) + 32;
 return fls(x);
}
# 685 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 694 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h"
static inline __attribute__((always_inline)) int ffs(int word)
{
 if (!word)
  return 0;

 return fls(word & -word);
}

# 1 "include/asm-generic/bitops/ffz.h" 1
# 703 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "include/asm-generic/bitops/find.h" 1
# 704 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2



# 1 "include/asm-generic/bitops/sched.h" 1
# 12 "include/asm-generic/bitops/sched.h"
static inline __attribute__((always_inline)) int sched_find_first_bit(const unsigned long *b)
{





 if (b[0])
  return __ffs(b[0]);
 if (b[1])
  return __ffs(b[1]) + 32;
 if (b[2])
  return __ffs(b[2]) + 64;
 return __ffs(b[3]) + 96;



}
# 708 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "include/asm-generic/bitops/hweight.h" 1





extern unsigned int hweight32(unsigned int w);
extern unsigned int hweight16(unsigned int w);
extern unsigned int hweight8(unsigned int w);
extern unsigned long hweight64(__u64 w);
# 709 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "include/asm-generic/bitops/ext2-non-atomic.h" 1



# 1 "include/asm-generic/bitops/le.h" 1
# 45 "include/asm-generic/bitops/le.h"
extern unsigned long generic_find_next_zero_le_bit(const unsigned long *addr,
  unsigned long size, unsigned long offset);
extern unsigned long generic_find_next_le_bit(const unsigned long *addr,
  unsigned long size, unsigned long offset);
# 5 "include/asm-generic/bitops/ext2-non-atomic.h" 2
# 710 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "include/asm-generic/bitops/ext2-atomic.h" 1
# 711 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 1 "include/asm-generic/bitops/minix.h" 1
# 712 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/bitops.h" 2
# 18 "include/linux/bitops.h" 2







static __inline__ __attribute__((always_inline)) int get_bitmask_order(unsigned int count)
{
 int order;

 order = fls(count);
 return order;
}

static __inline__ __attribute__((always_inline)) int get_count_order(unsigned int count)
{
 int order;

 order = fls(count) - 1;
 if (count & (count - 1))
  order++;
 return order;
}

static inline __attribute__((always_inline)) unsigned long hweight_long(unsigned long w)
{
 return sizeof(w) == 4 ? hweight32(w) : hweight64(w);
}






static inline __attribute__((always_inline)) __u32 rol32(__u32 word, unsigned int shift)
{
 return (word << shift) | (word >> (32 - shift));
}






static inline __attribute__((always_inline)) __u32 ror32(__u32 word, unsigned int shift)
{
 return (word >> shift) | (word << (32 - shift));
}






static inline __attribute__((always_inline)) __u16 rol16(__u16 word, unsigned int shift)
{
 return (word << shift) | (word >> (16 - shift));
}






static inline __attribute__((always_inline)) __u16 ror16(__u16 word, unsigned int shift)
{
 return (word >> shift) | (word << (16 - shift));
}






static inline __attribute__((always_inline)) __u8 rol8(__u8 word, unsigned int shift)
{
 return (word << shift) | (word >> (8 - shift));
}






static inline __attribute__((always_inline)) __u8 ror8(__u8 word, unsigned int shift)
{
 return (word >> shift) | (word << (8 - shift));
}

static inline __attribute__((always_inline)) unsigned fls_long(unsigned long l)
{
 if (sizeof(l) == 4)
  return fls(l);
 return fls64(l);
}
# 148 "include/linux/bitops.h"
extern unsigned long find_next_bit(const unsigned long *addr,
       unsigned long size, unsigned long offset);
# 158 "include/linux/bitops.h"
extern unsigned long find_next_zero_bit(const unsigned long *addr,
     unsigned long size,
     unsigned long offset);
# 16 "include/linux/kernel.h" 2
# 1 "include/linux/log2.h" 1
# 21 "include/linux/log2.h"
extern __attribute__((const, noreturn))
int ____ilog2_NaN(void);
# 31 "include/linux/log2.h"
static inline __attribute__((always_inline)) __attribute__((const))
int __ilog2_u32(u32 n)
{
 return fls(n) - 1;
}



static inline __attribute__((always_inline)) __attribute__((const))
int __ilog2_u64(u64 n)
{
 return fls64(n) - 1;
}







static inline __attribute__((always_inline)) __attribute__((const))
bool is_power_of_2(unsigned long n)
{
 return (n != 0 && ((n & (n - 1)) == 0));
}




static inline __attribute__((always_inline)) __attribute__((const))
unsigned long __roundup_pow_of_two(unsigned long n)
{
 return 1UL << fls_long(n - 1);
}




static inline __attribute__((always_inline)) __attribute__((const))
unsigned long __rounddown_pow_of_two(unsigned long n)
{
 return 1UL << (fls_long(n) - 1);
}
# 17 "include/linux/kernel.h" 2

# 1 "include/linux/ratelimit.h" 1


# 1 "include/linux/param.h" 1



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/param.h" 1
# 5 "include/linux/param.h" 2
# 4 "include/linux/ratelimit.h" 2




struct ratelimit_state {
 int interval;
 int burst;
 int printed;
 int missed;
 unsigned long begin;
};




extern int __ratelimit(struct ratelimit_state *rs);
# 19 "include/linux/kernel.h" 2
# 1 "include/linux/dynamic_printk.h" 1
# 13 "include/linux/dynamic_printk.h"
extern int dynamic_enabled;





extern long long dynamic_printk_enabled;
extern long long dynamic_printk_enabled2;

struct mod_debug {
 char *modname;
 char *logical_modname;
 char *flag_names;
 int type;
 int hash;
 int hash2;
} __attribute__((aligned(8)));

int register_dynamic_debug_module(char *mod_name, int type, char *share_name,
     char *flags, int hash, int hash2);
# 78 "include/linux/dynamic_printk.h"
static inline __attribute__((always_inline)) int unregister_dynamic_debug_module(const char *mod_name)
{
    mod_name = mod_name;
 return 0;
}
static inline __attribute__((always_inline)) int __dynamic_dbg_enabled_helper(char *modname, int type,
      int value, int hash)
{
    modname = modname;
    type = type;
    value = value;
    hash = hash;
 return 0;
}
# 20 "include/linux/kernel.h" 2



extern const char linux_banner[];
extern const char linux_proc_banner[];
# 101 "include/linux/kernel.h"
extern int console_printk[];






struct completion;
struct pt_regs;
struct user;
# 149 "include/linux/kernel.h"
extern struct atomic_notifier_head panic_notifier_list;
extern long (*panic_blink)(long time);
 void panic(const char * fmt, ...)
 __attribute__ ((noreturn, format (printf, 1, 2))) __attribute__((__cold__));
extern void oops_enter(void);
extern void oops_exit(void);
extern int oops_may_print(void);
 void do_exit(long error_code)
 __attribute__((noreturn));
 void complete_and_exit(struct completion *, long)
 __attribute__((noreturn));
extern unsigned long simple_strtoul(const char *,char **,unsigned int);
extern long simple_strtol(const char *,char **,unsigned int);
extern unsigned long long simple_strtoull(const char *,char **,unsigned int);
extern long long simple_strtoll(const char *,char **,unsigned int);
extern int strict_strtoul(const char *, unsigned int, unsigned long *);
extern int strict_strtol(const char *, unsigned int, long *);
extern int strict_strtoull(const char *, unsigned int, unsigned long long *);
extern int strict_strtoll(const char *, unsigned int, long long *);
extern int sprintf(char * buf, const char * fmt, ...)
 __attribute__ ((format (printf, 2, 3)));
extern int vsprintf(char *buf, const char *, va_list)
 __attribute__ ((format (printf, 2, 0)));
extern int snprintf(char * buf, size_t size, const char * fmt, ...)
 __attribute__ ((format (printf, 3, 4)));
extern int vsnprintf(char *buf, size_t size, const char *fmt, va_list args)
 __attribute__ ((format (printf, 3, 0)));
extern int scnprintf(char * buf, size_t size, const char * fmt, ...)
 __attribute__ ((format (printf, 3, 4)));
extern int vscnprintf(char *buf, size_t size, const char *fmt, va_list args)
 __attribute__ ((format (printf, 3, 0)));
extern char *kasprintf(gfp_t gfp, const char *fmt, ...)
 __attribute__ ((format (printf, 2, 3)));
extern char *kvasprintf(gfp_t gfp, const char *fmt, va_list args);

extern int sscanf(const char *, const char *, ...)
 __attribute__ ((format (scanf, 2, 3)));
extern int vsscanf(const char *, const char *, va_list)
 __attribute__ ((format (scanf, 2, 0)));

extern int get_option(char **str, int *pint);
extern char *get_options(const char *str, int nints, int *ints);
extern unsigned long long memparse(const char *ptr, char **retptr);

extern int core_kernel_text(unsigned long addr);
extern int __kernel_text_address(unsigned long addr);
extern int kernel_text_address(unsigned long addr);
struct pid;
extern struct pid *session_of_pgrp(struct pid *pgrp);
# 224 "include/linux/kernel.h"
 int vprintk(const char *fmt, va_list args)
 __attribute__ ((format (printf, 1, 0)));
 int printk(const char * fmt, ...)
 __attribute__ ((format (printf, 1, 2))) __attribute__((__cold__));

extern struct ratelimit_state printk_ratelimit_state;
extern int printk_ratelimit(void);
extern bool printk_timed_ratelimit(unsigned long *caller_jiffies,
       unsigned int interval_msec);



extern int (*__printk)(const char * fmt, ...) __attribute__ ((format (printf, 1, 2)));
extern int (*__vprintk)(const char * fmt, va_list args);




extern int (*_printk)(const char * fmt, ...) __attribute__ ((format (printf, 1, 2)));
extern int (*_vprintk)(const char * fmt, va_list args);

void set_printk(int (*__print)(const char * fmt, ...) __attribute__ ((format (printf, 1, 2))));
void set_vprintk(int (*__vprint)(const char * fmt, va_list args));
void restore_printk(void);
# 262 "include/linux/kernel.h"
extern int printk_needs_cpu(int cpu);
extern void printk_tick(void);

extern void __attribute__((format(printf, 1, 2)))
 early_printk(const char *fmt, ...);

unsigned long int_sqrt(unsigned long);

static inline __attribute__((always_inline)) void console_silent(void)
{
 (console_printk[0]) = 0;
}

static inline __attribute__((always_inline)) void console_verbose(void)
{
 if ((console_printk[0]))
  (console_printk[0]) = 15;
}

extern void bust_spinlocks(int yes);
extern void wake_up_klogd(void);
extern int oops_in_progress;
extern int panic_timeout;
extern int panic_on_oops;
extern int panic_on_unrecovered_nmi;
extern const char *print_tainted(void);
extern void add_taint(unsigned flag);
extern int test_taint(unsigned flag);
extern unsigned long get_taint(void);
extern int root_mountflags;


extern enum system_states {
 SYSTEM_BOOTING,
 SYSTEM_RUNNING,
 SYSTEM_HALT,
 SYSTEM_POWER_OFF,
 SYSTEM_RESTART,
 SYSTEM_SUSPEND_DISK,
} system_state;
# 315 "include/linux/kernel.h"
extern void dump_stack(void) __attribute__((__cold__));

enum {
 DUMP_PREFIX_NONE,
 DUMP_PREFIX_ADDRESS,
 DUMP_PREFIX_OFFSET
};
extern void hex_dump_to_buffer(const void *buf, size_t len,
    int rowsize, int groupsize,
    char *linebuf, size_t linebuflen, bool ascii);
extern void print_hex_dump(const char *level, const char *prefix_str,
    int prefix_type, int rowsize, int groupsize,
    const void *buf, size_t len, bool ascii);
extern void print_hex_dump_bytes(const char *prefix_str, int prefix_type,
   const void *buf, size_t len);

extern const char hex_asc[];



static inline __attribute__((always_inline)) char *pack_hex_byte(char *buf, u8 byte)
{
 *buf++ = hex_asc[((byte) & 0xf0) >> 4];
 *buf++ = hex_asc[((byte) & 0x0f)];
 return buf;
}
# 506 "include/linux/kernel.h"
struct sysinfo;
extern int do_sysinfo(struct sysinfo *info);




struct sysinfo {
 long uptime;
 unsigned long loads[3];
 unsigned long totalram;
 unsigned long freeram;
 unsigned long sharedram;
 unsigned long bufferram;
 unsigned long totalswap;
 unsigned long freeswap;
 unsigned short procs;
 unsigned short pad;
 unsigned long totalhigh;
 unsigned long freehigh;
 unsigned int mem_unit;
 char _f[20-2*sizeof(long)-sizeof(int)];
};
# 5 "include/linux/cache.h" 2
# 11 "arch/mips/kernel/signal.c" 2
# 1 "include/linux/sched.h" 1
# 44 "include/linux/sched.h"
struct sched_param {
 int sched_priority;
};



# 1 "include/linux/capability.h" 1
# 18 "include/linux/capability.h"
struct task_struct;
# 40 "include/linux/capability.h"
typedef struct __user_cap_header_struct {
 __u32 version;
 int pid;
} *cap_user_header_t;

typedef struct __user_cap_data_struct {
        __u32 effective;
        __u32 permitted;
        __u32 inheritable;
} *cap_user_data_t;
# 72 "include/linux/capability.h"
struct vfs_cap_data {
 __le32 magic_etc;
 struct {
  __le32 permitted;
  __le32 inheritable;
 } data[2];
};
# 95 "include/linux/capability.h"
typedef struct kernel_cap_struct {
 __u32 cap[2];
} kernel_cap_t;
# 433 "include/linux/capability.h"
static inline __attribute__((always_inline)) kernel_cap_t cap_combine(const kernel_cap_t a,
           const kernel_cap_t b)
{
 kernel_cap_t dest;
 do { unsigned __capi; for (__capi = 0; __capi < 2; ++__capi) { dest.cap[__capi] = a.cap[__capi] | b.cap[__capi]; } } while (0);
 return dest;
}

static inline __attribute__((always_inline)) kernel_cap_t cap_intersect(const kernel_cap_t a,
      const kernel_cap_t b)
{
 kernel_cap_t dest;
 do { unsigned __capi; for (__capi = 0; __capi < 2; ++__capi) { dest.cap[__capi] = a.cap[__capi] & b.cap[__capi]; } } while (0);
 return dest;
}

static inline __attribute__((always_inline)) kernel_cap_t cap_drop(const kernel_cap_t a,
        const kernel_cap_t drop)
{
 kernel_cap_t dest;
 do { unsigned __capi; for (__capi = 0; __capi < 2; ++__capi) { dest.cap[__capi] = a.cap[__capi] &~ drop.cap[__capi]; } } while (0);
 return dest;
}

static inline __attribute__((always_inline)) kernel_cap_t cap_invert(const kernel_cap_t c)
{
 kernel_cap_t dest;
 do { unsigned __capi; for (__capi = 0; __capi < 2; ++__capi) { dest.cap[__capi] = ~ c.cap[__capi]; } } while (0);
 return dest;
}

static inline __attribute__((always_inline)) int cap_isclear(const kernel_cap_t a)
{
 unsigned __capi;
 for (__capi = 0; __capi < 2; ++__capi) {
  if (a.cap[__capi] != 0)
   return 0;
 }
 return 1;
}

static inline __attribute__((always_inline)) int cap_issubset(const kernel_cap_t a, const kernel_cap_t set)
{
 kernel_cap_t dest;
 dest = cap_drop(a, set);
 return cap_isclear(dest);
}



static inline __attribute__((always_inline)) int cap_is_fs_cap(int cap)
{
 const kernel_cap_t __cap_fs_set = ((kernel_cap_t){{ ((1 << ((0) & 31)) | (1 << ((27) & 31)) | (1 << ((1) & 31)) | (1 << ((2) & 31)) | (1 << ((3) & 31)) | (1 << ((4) & 31))) | (1 << ((9) & 31)), ((1 << ((32) & 31))) } });
 return !!((1 << ((cap) & 31)) & __cap_fs_set.cap[((cap) >> 5)]);
}

static inline __attribute__((always_inline)) kernel_cap_t cap_drop_fs_set(const kernel_cap_t a)
{
 const kernel_cap_t __cap_fs_set = ((kernel_cap_t){{ ((1 << ((0) & 31)) | (1 << ((27) & 31)) | (1 << ((1) & 31)) | (1 << ((2) & 31)) | (1 << ((3) & 31)) | (1 << ((4) & 31))) | (1 << ((9) & 31)), ((1 << ((32) & 31))) } });
 return cap_drop(a, __cap_fs_set);
}

static inline __attribute__((always_inline)) kernel_cap_t cap_raise_fs_set(const kernel_cap_t a,
         const kernel_cap_t permitted)
{
 const kernel_cap_t __cap_fs_set = ((kernel_cap_t){{ ((1 << ((0) & 31)) | (1 << ((27) & 31)) | (1 << ((1) & 31)) | (1 << ((2) & 31)) | (1 << ((3) & 31)) | (1 << ((4) & 31))) | (1 << ((9) & 31)), ((1 << ((32) & 31))) } });
 return cap_combine(a,
      cap_intersect(permitted, __cap_fs_set));
}

static inline __attribute__((always_inline)) kernel_cap_t cap_drop_nfsd_set(const kernel_cap_t a)
{
 const kernel_cap_t __cap_fs_set = ((kernel_cap_t){{ ((1 << ((0) & 31)) | (1 << ((27) & 31)) | (1 << ((1) & 31)) | (1 << ((2) & 31)) | (1 << ((3) & 31)) | (1 << ((4) & 31))) | (1 << ((24) & 31)), ((1 << ((32) & 31))) } });
 return cap_drop(a, __cap_fs_set);
}

static inline __attribute__((always_inline)) kernel_cap_t cap_raise_nfsd_set(const kernel_cap_t a,
           const kernel_cap_t permitted)
{
 const kernel_cap_t __cap_nfsd_set = ((kernel_cap_t){{ ((1 << ((0) & 31)) | (1 << ((27) & 31)) | (1 << ((1) & 31)) | (1 << ((2) & 31)) | (1 << ((3) & 31)) | (1 << ((4) & 31))) | (1 << ((24) & 31)), ((1 << ((32) & 31))) } });
 return cap_combine(a,
      cap_intersect(permitted, __cap_nfsd_set));
}

extern const kernel_cap_t __cap_empty_set;
extern const kernel_cap_t __cap_full_set;
extern const kernel_cap_t __cap_init_eff_set;

kernel_cap_t cap_set_effective(const kernel_cap_t pE_new);
# 535 "include/linux/capability.h"
extern int capable(int cap);
# 51 "include/linux/sched.h" 2
# 1 "include/linux/threads.h" 1
# 52 "include/linux/sched.h" 2


# 1 "include/linux/timex.h" 1
# 57 "include/linux/timex.h"
# 1 "include/linux/time.h" 1







# 1 "include/linux/seqlock.h" 1
# 29 "include/linux/seqlock.h"
# 1 "include/linux/spinlock.h" 1
# 50 "include/linux/spinlock.h"
# 1 "include/linux/preempt.h" 1
# 9 "include/linux/preempt.h"
# 1 "include/linux/thread_info.h" 1
# 12 "include/linux/thread_info.h"
struct timespec;
struct compat_timespec;




struct restart_block {
 long (*fn)(struct restart_block *);
 union {
  struct {
   unsigned long arg0, arg1, arg2, arg3;
  };

  struct {
   u32 *uaddr;
   u32 val;
   u32 flags;
   u32 bitset;
   u64 time;
  } futex;

  struct {
   clockid_t index;
   struct timespec *rmtp;



   u64 expires;
  } nanosleep;

  struct {
   struct pollfd *ufds;
   int nfds;
   int has_timeout;
   unsigned long tv_sec;
   unsigned long tv_nsec;
  } poll;
 };
};

extern long do_no_restart_syscall(struct restart_block *parm);


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/thread_info.h" 1
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/thread_info.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 1
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
# 1 "include/linux/cpumask.h" 1
# 142 "include/linux/cpumask.h"
# 1 "include/linux/bitmap.h" 1







# 1 "include/linux/string.h" 1
# 14 "include/linux/string.h"
extern char *strndup_user(const char *, long);




# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/string.h" 1
# 23 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/string.h"
static __inline__ __attribute__((always_inline)) char *strcpy(char *__dest, __const__ char *__src)
{
  char *__xdest = __dest;

  __asm__ __volatile__(
 ".set\tnoreorder\n\t"
 ".set\tnoat\n"
 "1:\tlbu\t$1,(%1)\n\t"
 "addiu\t%1,1\n\t"
 "sb\t$1,(%0)\n\t"
 "bnez\t$1,1b\n\t"
 "addiu\t%0,1\n\t"
 ".set\tat\n\t"
 ".set\treorder"
 : "=r" (__dest), "=r" (__src)
        : "0" (__dest), "1" (__src)
 : "memory");

  return __xdest;
}


static __inline__ __attribute__((always_inline)) char *strncpy(char *__dest, __const__ char *__src, size_t __n)
{
  char *__xdest = __dest;

  if (__n == 0)
    return __xdest;

  __asm__ __volatile__(
 ".set\tnoreorder\n\t"
 ".set\tnoat\n"
 "1:\tlbu\t$1,(%1)\n\t"
 "subu\t%2,1\n\t"
 "sb\t$1,(%0)\n\t"
 "beqz\t$1,2f\n\t"
 "addiu\t%0,1\n\t"
 "bnez\t%2,1b\n\t"
 "addiu\t%1,1\n"
 "2:\n\t"
 ".set\tat\n\t"
 ".set\treorder"
        : "=r" (__dest), "=r" (__src), "=r" (__n)
        : "0" (__dest), "1" (__src), "2" (__n)
        : "memory");

  return __xdest;
}


static __inline__ __attribute__((always_inline)) int strcmp(__const__ char *__cs, __const__ char *__ct)
{
  int __res;

  __asm__ __volatile__(
 ".set\tnoreorder\n\t"
 ".set\tnoat\n\t"
 "lbu\t%2,(%0)\n"
 "1:\tlbu\t$1,(%1)\n\t"
 "addiu\t%0,1\n\t"
 "bne\t$1,%2,2f\n\t"
 "addiu\t%1,1\n\t"
 "bnez\t%2,1b\n\t"
 "lbu\t%2,(%0)\n\t"



 "move\t%2,$1\n"
 "2:\tsubu\t%2,$1\n"
 "3:\t.set\tat\n\t"
 ".set\treorder"
 : "=r" (__cs), "=r" (__ct), "=r" (__res)
 : "0" (__cs), "1" (__ct));

  return __res;
}




static __inline__ __attribute__((always_inline)) int
strncmp(__const__ char *__cs, __const__ char *__ct, size_t __count)
{
 int __res;

 __asm__ __volatile__(
 ".set\tnoreorder\n\t"
 ".set\tnoat\n"
 "1:\tlbu\t%3,(%0)\n\t"
 "beqz\t%2,2f\n\t"
 "lbu\t$1,(%1)\n\t"
 "subu\t%2,1\n\t"
 "bne\t$1,%3,3f\n\t"
 "addiu\t%0,1\n\t"
 "bnez\t%3,1b\n\t"
 "addiu\t%1,1\n"
 "2:\n\t"



 "move\t%3,$1\n"
 "3:\tsubu\t%3,$1\n\t"
 ".set\tat\n\t"
 ".set\treorder"
 : "=r" (__cs), "=r" (__ct), "=r" (__count), "=r" (__res)
 : "0" (__cs), "1" (__ct), "2" (__count));

 return __res;
}



extern void *memset(void *__s, int __c, size_t __count);


extern void *memcpy(void *__to, __const__ void *__from, size_t __n);


extern void *memmove(void *__dest, __const__ void *__src, size_t __n);
# 20 "include/linux/string.h" 2
# 28 "include/linux/string.h"
size_t strlcpy(char *, const char *, size_t);


extern char * strcat(char *, const char *);


extern char * strncat(char *, const char *, __kernel_size_t);


extern size_t strlcat(char *, const char *, __kernel_size_t);
# 46 "include/linux/string.h"
extern int strnicmp(const char *, const char *, __kernel_size_t);


extern int strcasecmp(const char *s1, const char *s2);


extern int strncasecmp(const char *s1, const char *s2, size_t n);


extern char * strchr(const char *,int);


extern char * strnchr(const char *, size_t, int);


extern char * strrchr(const char *,int);

extern char * strstrip(char *);

extern char * strstr(const char *,const char *);


extern __kernel_size_t strlen(const char *);


extern __kernel_size_t strnlen(const char *,__kernel_size_t);


extern char * strpbrk(const char *,const char *);


extern char * strsep(char **,const char *);


extern __kernel_size_t strspn(const char *,const char *);


extern __kernel_size_t strcspn(const char *,const char *);
# 96 "include/linux/string.h"
extern void * memscan(void *,int,__kernel_size_t);


extern int memcmp(const void *,const void *,__kernel_size_t);


extern void * memchr(const void *,int,__kernel_size_t);


extern char *kstrdup(const char *s, gfp_t gfp);
extern char *kstrndup(const char *s, size_t len, gfp_t gfp);
extern void *kmemdup(const void *src, size_t len, gfp_t gfp);

extern char **argv_split(gfp_t gfp, const char *str, int *argcp);
extern void argv_free(char **argv);

extern bool sysfs_streq(const char *s1, const char *s2);

extern ssize_t memory_read_from_buffer(void *to, size_t count, loff_t *ppos,
   const void *from, size_t available);
# 9 "include/linux/bitmap.h" 2
# 87 "include/linux/bitmap.h"
extern int __bitmap_empty(const unsigned long *bitmap, int bits);
extern int __bitmap_full(const unsigned long *bitmap, int bits);
extern int __bitmap_equal(const unsigned long *bitmap1,
                 const unsigned long *bitmap2, int bits);
extern void __bitmap_complement(unsigned long *dst, const unsigned long *src,
   int bits);
extern void __bitmap_shift_right(unsigned long *dst,
                        const unsigned long *src, int shift, int bits);
extern void __bitmap_shift_left(unsigned long *dst,
                        const unsigned long *src, int shift, int bits);
extern void __bitmap_and(unsigned long *dst, const unsigned long *bitmap1,
   const unsigned long *bitmap2, int bits);
extern void __bitmap_or(unsigned long *dst, const unsigned long *bitmap1,
   const unsigned long *bitmap2, int bits);
extern void __bitmap_xor(unsigned long *dst, const unsigned long *bitmap1,
   const unsigned long *bitmap2, int bits);
extern void __bitmap_andnot(unsigned long *dst, const unsigned long *bitmap1,
   const unsigned long *bitmap2, int bits);
extern int __bitmap_intersects(const unsigned long *bitmap1,
   const unsigned long *bitmap2, int bits);
extern int __bitmap_subset(const unsigned long *bitmap1,
   const unsigned long *bitmap2, int bits);
extern int __bitmap_weight(const unsigned long *bitmap, int bits);

extern int bitmap_scnprintf(char *buf, unsigned int len,
   const unsigned long *src, int nbits);
extern int __bitmap_parse(const char *buf, unsigned int buflen, int is_user,
   unsigned long *dst, int nbits);
extern int bitmap_parse_user(const char *ubuf, unsigned int ulen,
   unsigned long *dst, int nbits);
extern int bitmap_scnlistprintf(char *buf, unsigned int len,
   const unsigned long *src, int nbits);
extern int bitmap_parselist(const char *buf, unsigned long *maskp,
   int nmaskbits);
extern void bitmap_remap(unsigned long *dst, const unsigned long *src,
  const unsigned long *old, const unsigned long *new, int bits);
extern int bitmap_bitremap(int oldbit,
  const unsigned long *old, const unsigned long *new, int bits);
extern void bitmap_onto(unsigned long *dst, const unsigned long *orig,
  const unsigned long *relmap, int bits);
extern void bitmap_fold(unsigned long *dst, const unsigned long *orig,
  int sz, int bits);
extern int bitmap_find_free_region(unsigned long *bitmap, int bits, int order);
extern void bitmap_release_region(unsigned long *bitmap, int pos, int order);
extern int bitmap_allocate_region(unsigned long *bitmap, int pos, int order);
extern void bitmap_copy_le(void *dst, const unsigned long *src, int nbits);







static inline __attribute__((always_inline)) void bitmap_zero(unsigned long *dst, int nbits)
{
 if (nbits <= 32)
  *dst = 0UL;
 else {
  int len = (((nbits) + (8 * sizeof(long)) - 1) / (8 * sizeof(long))) * sizeof(unsigned long);
  memset(dst, 0, len);
 }
}

static inline __attribute__((always_inline)) void bitmap_fill(unsigned long *dst, int nbits)
{
 size_t nlongs = (((nbits) + (8 * sizeof(long)) - 1) / (8 * sizeof(long)));
 if (nlongs > 1) {
  int len = (nlongs - 1) * sizeof(unsigned long);
  memset(dst, 0xff, len);
 }
 dst[nlongs - 1] = ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL );
}

static inline __attribute__((always_inline)) void bitmap_copy(unsigned long *dst, const unsigned long *src,
   int nbits)
{
 if (nbits <= 32)
  *dst = *src;
 else {
  int len = (((nbits) + (8 * sizeof(long)) - 1) / (8 * sizeof(long))) * sizeof(unsigned long);
  memcpy(dst, src, len);
 }
}

static inline __attribute__((always_inline)) void bitmap_and(unsigned long *dst, const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  *dst = *src1 & *src2;
 else
  __bitmap_and(dst, src1, src2, nbits);
}

static inline __attribute__((always_inline)) void bitmap_or(unsigned long *dst, const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  *dst = *src1 | *src2;
 else
  __bitmap_or(dst, src1, src2, nbits);
}

static inline __attribute__((always_inline)) void bitmap_xor(unsigned long *dst, const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  *dst = *src1 ^ *src2;
 else
  __bitmap_xor(dst, src1, src2, nbits);
}

static inline __attribute__((always_inline)) void bitmap_andnot(unsigned long *dst, const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  *dst = *src1 & ~(*src2);
 else
  __bitmap_andnot(dst, src1, src2, nbits);
}

static inline __attribute__((always_inline)) void bitmap_complement(unsigned long *dst, const unsigned long *src,
   int nbits)
{
 if (nbits <= 32)
  *dst = ~(*src) & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL );
 else
  __bitmap_complement(dst, src, nbits);
}

static inline __attribute__((always_inline)) int bitmap_equal(const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  return ! ((*src1 ^ *src2) & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL ));
 else
  return __bitmap_equal(src1, src2, nbits);
}

static inline __attribute__((always_inline)) int bitmap_intersects(const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  return ((*src1 & *src2) & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL )) != 0;
 else
  return __bitmap_intersects(src1, src2, nbits);
}

static inline __attribute__((always_inline)) int bitmap_subset(const unsigned long *src1,
   const unsigned long *src2, int nbits)
{
 if (nbits <= 32)
  return ! ((*src1 & ~(*src2)) & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL ));
 else
  return __bitmap_subset(src1, src2, nbits);
}

static inline __attribute__((always_inline)) int bitmap_empty(const unsigned long *src, int nbits)
{
 if (nbits <= 32)
  return ! (*src & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL ));
 else
  return __bitmap_empty(src, nbits);
}

static inline __attribute__((always_inline)) int bitmap_full(const unsigned long *src, int nbits)
{
 if (nbits <= 32)
  return ! (~(*src) & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL ));
 else
  return __bitmap_full(src, nbits);
}

static inline __attribute__((always_inline)) int bitmap_weight(const unsigned long *src, int nbits)
{
 if (nbits <= 32)
  return hweight_long(*src & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL ));
 return __bitmap_weight(src, nbits);
}

static inline __attribute__((always_inline)) void bitmap_shift_right(unsigned long *dst,
   const unsigned long *src, int n, int nbits)
{
 if (nbits <= 32)
  *dst = *src >> n;
 else
  __bitmap_shift_right(dst, src, n, nbits);
}

static inline __attribute__((always_inline)) void bitmap_shift_left(unsigned long *dst,
   const unsigned long *src, int n, int nbits)
{
 if (nbits <= 32)
  *dst = (*src << n) & ( ((nbits) % 32) ? (1UL<<((nbits) % 32))-1 : ~0UL );
 else
  __bitmap_shift_left(dst, src, n, nbits);
}

static inline __attribute__((always_inline)) int bitmap_parse(const char *buf, unsigned int buflen,
   unsigned long *maskp, int nmaskbits)
{
 return __bitmap_parse(buf, buflen, 0, maskp, nmaskbits);
}
# 143 "include/linux/cpumask.h" 2

typedef struct cpumask { unsigned long bits[(((1) + (8 * sizeof(long)) - 1) / (8 * sizeof(long)))]; } cpumask_t;
extern cpumask_t _unused_cpumask_arg_;


static inline __attribute__((always_inline)) void __cpu_set(int cpu, volatile cpumask_t *dstp)
{
 set_bit(cpu, dstp->bits);
}


static inline __attribute__((always_inline)) void __cpu_clear(int cpu, volatile cpumask_t *dstp)
{
 clear_bit(cpu, dstp->bits);
}


static inline __attribute__((always_inline)) void __cpus_setall(cpumask_t *dstp, int nbits)
{
 bitmap_fill(dstp->bits, nbits);
}


static inline __attribute__((always_inline)) void __cpus_clear(cpumask_t *dstp, int nbits)
{
 bitmap_zero(dstp->bits, nbits);
}





static inline __attribute__((always_inline)) int __cpu_test_and_set(int cpu, cpumask_t *addr)
{
 return test_and_set_bit(cpu, addr->bits);
}


static inline __attribute__((always_inline)) void __cpus_and(cpumask_t *dstp, const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 bitmap_and(dstp->bits, src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) void __cpus_or(cpumask_t *dstp, const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 bitmap_or(dstp->bits, src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) void __cpus_xor(cpumask_t *dstp, const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 bitmap_xor(dstp->bits, src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) void __cpus_andnot(cpumask_t *dstp, const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 bitmap_andnot(dstp->bits, src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) void __cpus_complement(cpumask_t *dstp,
     const cpumask_t *srcp, int nbits)
{
 bitmap_complement(dstp->bits, srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpus_equal(const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 return bitmap_equal(src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpus_intersects(const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 return bitmap_intersects(src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpus_subset(const cpumask_t *src1p,
     const cpumask_t *src2p, int nbits)
{
 return bitmap_subset(src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpus_empty(const cpumask_t *srcp, int nbits)
{
 return bitmap_empty(srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpus_full(const cpumask_t *srcp, int nbits)
{
 return bitmap_full(srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpus_weight(const cpumask_t *srcp, int nbits)
{
 return bitmap_weight(srcp->bits, nbits);
}



static inline __attribute__((always_inline)) void __cpus_shift_right(cpumask_t *dstp,
     const cpumask_t *srcp, int n, int nbits)
{
 bitmap_shift_right(dstp->bits, srcp->bits, n, nbits);
}



static inline __attribute__((always_inline)) void __cpus_shift_left(cpumask_t *dstp,
     const cpumask_t *srcp, int n, int nbits)
{
 bitmap_shift_left(dstp->bits, srcp->bits, n, nbits);
}
# 278 "include/linux/cpumask.h"
extern const unsigned long
 cpu_bit_bitmap[32 +1][(((1) + (8 * sizeof(long)) - 1) / (8 * sizeof(long)))];

static inline __attribute__((always_inline)) const cpumask_t *get_cpu_mask(unsigned int cpu)
{
 const unsigned long *p = cpu_bit_bitmap[1 + cpu % 32];
 p -= cpu / 32;
 return (const cpumask_t *)p;
}
# 344 "include/linux/cpumask.h"
static inline __attribute__((always_inline)) int __cpumask_scnprintf(char *buf, int len,
     const cpumask_t *srcp, int nbits)
{
 return bitmap_scnprintf(buf, len, srcp->bits, nbits);
}



static inline __attribute__((always_inline)) int __cpumask_parse_user(const char *buf, int len,
     cpumask_t *dstp, int nbits)
{
 return bitmap_parse_user(buf, len, dstp->bits, nbits);
}



static inline __attribute__((always_inline)) int __cpulist_scnprintf(char *buf, int len,
     const cpumask_t *srcp, int nbits)
{
 return bitmap_scnlistprintf(buf, len, srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __cpulist_parse(const char *buf, cpumask_t *dstp, int nbits)
{
 return bitmap_parselist(buf, dstp->bits, nbits);
}



static inline __attribute__((always_inline)) int __cpu_remap(int oldbit,
  const cpumask_t *oldp, const cpumask_t *newp, int nbits)
{
 return bitmap_bitremap(oldbit, oldp->bits, newp->bits, nbits);
}



static inline __attribute__((always_inline)) void __cpus_remap(cpumask_t *dstp, const cpumask_t *srcp,
  const cpumask_t *oldp, const cpumask_t *newp, int nbits)
{
 bitmap_remap(dstp->bits, srcp->bits, oldp->bits, newp->bits, nbits);
}



static inline __attribute__((always_inline)) void __cpus_onto(cpumask_t *dstp, const cpumask_t *origp,
  const cpumask_t *relmapp, int nbits)
{
 bitmap_onto(dstp->bits, origp->bits, relmapp->bits, nbits);
}



static inline __attribute__((always_inline)) void __cpus_fold(cpumask_t *dstp, const cpumask_t *origp,
  int sz, int nbits)
{
 bitmap_fold(dstp->bits, origp->bits, sz, nbits);
}
# 504 "include/linux/cpumask.h"
extern cpumask_t cpu_possible_map;
extern cpumask_t cpu_online_map;
extern cpumask_t cpu_present_map;
extern cpumask_t cpu_active_map;
# 558 "include/linux/cpumask.h"
static inline __attribute__((always_inline)) unsigned int cpumask_check(unsigned int cpu)
{



 return cpu;
}



static inline __attribute__((always_inline)) unsigned int cpumask_first(const struct cpumask *srcp __attribute__ ((unused)) )
{
 return 0;
}


static inline __attribute__((always_inline)) unsigned int cpumask_next(int n, const struct cpumask *srcp __attribute__ ((unused)) )
{
 return n+1;
}

static inline __attribute__((always_inline)) unsigned int cpumask_next_zero(int n, const struct cpumask *srcp __attribute__ ((unused)) )
{
 return n+1;
}

static inline __attribute__((always_inline)) unsigned int cpumask_next_and(int n,
         const struct cpumask *srcp __attribute__ ((unused)) ,
         const struct cpumask *andp __attribute__ ((unused)) )
{
 return n+1;
}


static inline __attribute__((always_inline)) unsigned int cpumask_any_but(const struct cpumask *mask __attribute__ ((unused)) ,
        unsigned int cpu __attribute__ ((unused)) )
{
 return 1;
}
# 694 "include/linux/cpumask.h"
static inline __attribute__((always_inline)) void cpumask_set_cpu(unsigned int cpu, struct cpumask *dstp)
{
 set_bit(cpumask_check(cpu), ((dstp)->bits));
}






static inline __attribute__((always_inline)) void cpumask_clear_cpu(int cpu, struct cpumask *dstp)
{
 clear_bit(cpumask_check(cpu), ((dstp)->bits));
}
# 726 "include/linux/cpumask.h"
static inline __attribute__((always_inline)) int cpumask_test_and_set_cpu(int cpu, struct cpumask *cpumask)
{
 return test_and_set_bit(cpumask_check(cpu), ((cpumask)->bits));
}





static inline __attribute__((always_inline)) void cpumask_setall(struct cpumask *dstp)
{
 bitmap_fill(((dstp)->bits), 1);
}





static inline __attribute__((always_inline)) void cpumask_clear(struct cpumask *dstp)
{
 bitmap_zero(((dstp)->bits), 1);
}







static inline __attribute__((always_inline)) void cpumask_and(struct cpumask *dstp,
          const struct cpumask *src1p,
          const struct cpumask *src2p)
{
 bitmap_and(((dstp)->bits), ((src1p)->bits),
           ((src2p)->bits), 1);
}







static inline __attribute__((always_inline)) void cpumask_or(struct cpumask *dstp, const struct cpumask *src1p,
         const struct cpumask *src2p)
{
 bitmap_or(((dstp)->bits), ((src1p)->bits),
          ((src2p)->bits), 1);
}







static inline __attribute__((always_inline)) void cpumask_xor(struct cpumask *dstp,
          const struct cpumask *src1p,
          const struct cpumask *src2p)
{
 bitmap_xor(((dstp)->bits), ((src1p)->bits),
           ((src2p)->bits), 1);
}







static inline __attribute__((always_inline)) void cpumask_andnot(struct cpumask *dstp,
      const struct cpumask *src1p,
      const struct cpumask *src2p)
{
 bitmap_andnot(((dstp)->bits), ((src1p)->bits),
       ((src2p)->bits), 1);
}






static inline __attribute__((always_inline)) void cpumask_complement(struct cpumask *dstp,
          const struct cpumask *srcp)
{
 bitmap_complement(((dstp)->bits), ((srcp)->bits),
           1);
}






static inline __attribute__((always_inline)) bool cpumask_equal(const struct cpumask *src1p,
    const struct cpumask *src2p)
{
 return bitmap_equal(((src1p)->bits), ((src2p)->bits),
       1);
}






static inline __attribute__((always_inline)) bool cpumask_intersects(const struct cpumask *src1p,
         const struct cpumask *src2p)
{
 return bitmap_intersects(((src1p)->bits), ((src2p)->bits),
            1);
}






static inline __attribute__((always_inline)) int cpumask_subset(const struct cpumask *src1p,
     const struct cpumask *src2p)
{
 return bitmap_subset(((src1p)->bits), ((src2p)->bits),
        1);
}





static inline __attribute__((always_inline)) bool cpumask_empty(const struct cpumask *srcp)
{
 return bitmap_empty(((srcp)->bits), 1);
}





static inline __attribute__((always_inline)) bool cpumask_full(const struct cpumask *srcp)
{
 return bitmap_full(((srcp)->bits), 1);
}





static inline __attribute__((always_inline)) unsigned int cpumask_weight(const struct cpumask *srcp)
{
 return bitmap_weight(((srcp)->bits), 1);
}







static inline __attribute__((always_inline)) void cpumask_shift_right(struct cpumask *dstp,
           const struct cpumask *srcp, int n)
{
 bitmap_shift_right(((dstp)->bits), ((srcp)->bits), n,
            1);
}







static inline __attribute__((always_inline)) void cpumask_shift_left(struct cpumask *dstp,
          const struct cpumask *srcp, int n)
{
 bitmap_shift_left(((dstp)->bits), ((srcp)->bits), n,
           1);
}






static inline __attribute__((always_inline)) void cpumask_copy(struct cpumask *dstp,
    const struct cpumask *srcp)
{
 bitmap_copy(((dstp)->bits), ((srcp)->bits), 1);
}
# 962 "include/linux/cpumask.h"
static inline __attribute__((always_inline)) int __check_is_bitmap(const unsigned long *bitmap __attribute__ ((unused)))
{
 return 1;
}






static inline __attribute__((always_inline)) size_t cpumask_size(void)
{


 return (((1) + (8 * sizeof(long)) - 1) / (8 * sizeof(long))) * sizeof(long);
}
# 1004 "include/linux/cpumask.h"
typedef struct cpumask cpumask_var_t[1];

static inline __attribute__((always_inline)) bool alloc_cpumask_var(cpumask_var_t *mask __attribute__ ((unused)), gfp_t flags __attribute__ ((unused)))
{
 return true;
}

static inline __attribute__((always_inline)) void alloc_bootmem_cpumask_var(cpumask_var_t *mask __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void free_cpumask_var(cpumask_var_t mask __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void free_bootmem_cpumask_var(cpumask_var_t mask __attribute__ ((unused)))
{
}
# 1032 "include/linux/cpumask.h"
extern const unsigned long cpu_all_bits[(((1) + (8 * sizeof(long)) - 1) / (8 * sizeof(long)))];






static inline __attribute__((always_inline)) void set_cpu_possible(unsigned int cpu, bool possible)
{
 if (possible)
  cpumask_set_cpu(cpu, &cpu_possible_map);
 else
  cpumask_clear_cpu(cpu, &cpu_possible_map);
}

static inline __attribute__((always_inline)) void set_cpu_present(unsigned int cpu, bool present)
{
 if (present)
  cpumask_set_cpu(cpu, &cpu_present_map);
 else
  cpumask_clear_cpu(cpu, &cpu_present_map);
}

static inline __attribute__((always_inline)) void set_cpu_online(unsigned int cpu, bool online)
{
 if (online)
  cpumask_set_cpu(cpu, &cpu_online_map);
 else
  cpumask_clear_cpu(cpu, &cpu_online_map);
}

static inline __attribute__((always_inline)) void set_cpu_active(unsigned int cpu, bool active)
{
 if (active)
  cpumask_set_cpu(cpu, &cpu_active_map);
 else
  cpumask_clear_cpu(cpu, &cpu_active_map);
}

static inline __attribute__((always_inline)) void init_cpu_present(const struct cpumask *src)
{
 cpumask_copy(&cpu_present_map, src);
}

static inline __attribute__((always_inline)) void init_cpu_possible(const struct cpumask *src)
{
 cpumask_copy(&cpu_possible_map, src);
}

static inline __attribute__((always_inline)) void init_cpu_online(const struct cpumask *src)
{
 cpumask_copy(&cpu_online_map, src);
}
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 2


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cachectl.h" 1
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 2


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h" 1
# 1314 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h"
static inline __attribute__((always_inline)) void tlb_probe(void)
{
 __asm__ __volatile__(
  ".set noreorder\n\t"
  "tlbp\n\t"
  ".set reorder");
}

static inline __attribute__((always_inline)) void tlb_read(void)
{
# 1341 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h"
 __asm__ __volatile__(
  ".set noreorder\n\t"
  "tlbr\n\t"
  ".set reorder");
# 1357 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h"
}

static inline __attribute__((always_inline)) void tlb_write_indexed(void)
{
 __asm__ __volatile__(
  ".set noreorder\n\t"
  "tlbwi\n\t"
  ".set reorder");
}

static inline __attribute__((always_inline)) void tlb_write_random(void)
{
 __asm__ __volatile__(
  ".set noreorder\n\t"
  "tlbwr\n\t"
  ".set reorder");
}
# 1533 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mipsregs.h"
static inline __attribute__((always_inline)) unsigned int set_c0_status(unsigned int set) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res |= set; do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int clear_c0_status(unsigned int clear) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~clear; do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int change_c0_status(unsigned int change, unsigned int new) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~change; res |= (new & change); do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; }
static inline __attribute__((always_inline)) unsigned int set_c0_cause(unsigned int set) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$13" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$13" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res |= set; do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$13" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$13" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int clear_c0_cause(unsigned int clear) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$13" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$13" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~clear; do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$13" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$13" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int change_c0_cause(unsigned int change, unsigned int new) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$13" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$13" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~change; res |= (new & change); do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$13" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$13" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; }
static inline __attribute__((always_inline)) unsigned int set_c0_config(unsigned int set) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$16" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$16" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res |= set; do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$16" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$16" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int clear_c0_config(unsigned int clear) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$16" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$16" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~clear; do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$16" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$16" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int change_c0_config(unsigned int change, unsigned int new) { unsigned int res; res = ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$16" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$16" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~change; res |= (new & change); do { if (0 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$16" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$16" ", " "0" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; }
static inline __attribute__((always_inline)) unsigned int set_c0_intcontrol(unsigned int set) { unsigned int res; res = ({ int __res; __asm__ __volatile__( "cfc0\t%0, " "$20" "\n\t" : "=r" (__res)); __res; }); res |= set; do { __asm__ __volatile__( "ctc0\t%z0, " "$20" "\n\t" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int clear_c0_intcontrol(unsigned int clear) { unsigned int res; res = ({ int __res; __asm__ __volatile__( "cfc0\t%0, " "$20" "\n\t" : "=r" (__res)); __res; }); res &= ~clear; do { __asm__ __volatile__( "ctc0\t%z0, " "$20" "\n\t" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int change_c0_intcontrol(unsigned int change, unsigned int new) { unsigned int res; res = ({ int __res; __asm__ __volatile__( "cfc0\t%0, " "$20" "\n\t" : "=r" (__res)); __res; }); res &= ~change; res |= (new & change); do { __asm__ __volatile__( "ctc0\t%z0, " "$20" "\n\t" : : "Jr" ((unsigned int)(res))); } while (0); return res; }
static inline __attribute__((always_inline)) unsigned int set_c0_intctl(unsigned int set) { unsigned int res; res = ({ int __res; if (1 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "1" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res |= set; do { if (1 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "1" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int clear_c0_intctl(unsigned int clear) { unsigned int res; res = ({ int __res; if (1 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "1" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~clear; do { if (1 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "1" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int change_c0_intctl(unsigned int change, unsigned int new) { unsigned int res; res = ({ int __res; if (1 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "1" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~change; res |= (new & change); do { if (1 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "1" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; }
static inline __attribute__((always_inline)) unsigned int set_c0_srsmap(unsigned int set) { unsigned int res; res = ({ int __res; if (3 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "3" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res |= set; do { if (3 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "3" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int clear_c0_srsmap(unsigned int clear) { unsigned int res; res = ({ int __res; if (3 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "3" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~clear; do { if (3 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "3" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; } static inline __attribute__((always_inline)) unsigned int change_c0_srsmap(unsigned int change, unsigned int new) { unsigned int res; res = ({ int __res; if (3 == 0) __asm__ __volatile__( "mfc0\t%0, " "$12" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$12" ", " "3" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; }); res &= ~change; res |= (new & change); do { if (3 == 0) __asm__ __volatile__( "mtc0\t%z0, " "$12" "\n\t" : : "Jr" ((unsigned int)(res))); else __asm__ __volatile__( ".set\tmips32\n\t" "mtc0\t%z0, " "$12" ", " "3" "\n\t" ".set\tmips0" : : "Jr" ((unsigned int)(res))); } while (0); return res; }
# 21 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/prefetch.h" 1
# 22 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h" 1
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/addrspace.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/addrspace.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/spaces.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/spaces.h"
# 1 "include/linux/const.h" 1
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/spaces.h" 2
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/addrspace.h" 2
# 19 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h" 2

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cmpxchg.h" 1
# 73 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cmpxchg.h"
extern void __cmpxchg_called_with_bad_pointer(void);
# 120 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cmpxchg.h"
# 1 "include/asm-generic/cmpxchg-local.h" 1





extern unsigned long wrong_size_cmpxchg(volatile void *ptr);





static inline __attribute__((always_inline)) unsigned long __cmpxchg_local_generic(volatile void *ptr,
  unsigned long old, unsigned long new, int size)
{
 unsigned long flags, prev;




 if (size == 8 && sizeof(unsigned long) != 8)
  wrong_size_cmpxchg(ptr);

 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory"); do { } while (0); } while (0);
 switch (size) {
 case 1: prev = *(u8 *)ptr;
  if (prev == old)
   *(u8 *)ptr = (u8)new;
  break;
 case 2: prev = *(u16 *)ptr;
  if (prev == old)
   *(u16 *)ptr = (u16)new;
  break;
 case 4: prev = *(u32 *)ptr;
  if (prev == old)
   *(u32 *)ptr = (u32)new;
  break;
 case 8: prev = *(u64 *)ptr;
  if (prev == old)
   *(u64 *)ptr = (u64)new;
  break;
 default:
  wrong_size_cmpxchg(ptr);
 }
 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(flags)) { raw_local_irq_restore(flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(flags); } } while (0);
 return prev;
}




static inline __attribute__((always_inline)) u64 __cmpxchg64_local_generic(volatile void *ptr,
  u64 old, u64 new)
{
 u64 prev;
 unsigned long flags;

 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory"); do { } while (0); } while (0);
 prev = *(u64 *)ptr;
 if (prev == old)
  *(u64 *)ptr = new;
 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(flags)) { raw_local_irq_restore(flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(flags); } } while (0);
 return prev;
}
# 121 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cmpxchg.h" 2
# 21 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h" 2

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h" 1
# 26 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/dsp.h"
static inline __attribute__((always_inline)) void __init_dsp(void)
{
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mthi	$1, $ac1				\n" "	.word	0x00200811				\n" "	.set	pop					\n" : : "r" (0)); } while (0);
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mtlo	$1, $ac1				\n" "	.word	0x00200813				\n" "	.set	pop					\n" : : "r" (0)); } while (0);
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mthi	$1, $ac2				\n" "	.word	0x00201011				\n" "	.set	pop					\n" : : "r" (0)); } while (0);
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mtlo	$1, $ac2				\n" "	.word	0x00201013				\n" "	.set	pop					\n" : : "r" (0)); } while (0);
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mthi	$1, $ac3				\n" "	.word	0x00201811				\n" "	.set	pop					\n" : : "r" (0)); } while (0);
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mtlo	$1, $ac3				\n" "	.word	0x00201813				\n" "	.set	pop					\n" : : "r" (0)); } while (0);
 do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# wrdsp $1, %x1					\n" "	.word	0x7c2004f8 | (%x1 << 11)		\n" "	.set	pop					\n" : : "r" (0x00000000), "i" (0x3ff)); } while (0);
}

static inline __attribute__((always_inline)) void init_dsp(void)
{
 if ((cpu_data[0].ases & 0x00000010))
  __init_dsp();
}
# 23 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/watch.h" 1
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/watch.h"
void mips_install_watch_registers(void);
void mips_read_watch_registers(void);
void mips_clear_watch_registers(void);
void mips_probe_watch_registers(struct cpuinfo_mips *c);
# 24 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h" 2







extern void *resume(void *last, void *next, void *next_ti);

struct task_struct;
# 83 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h"
static inline __attribute__((always_inline)) unsigned long __xchg_u32(volatile int * m, unsigned int val)
{
 __u32 retval;

 if (1 && 0) {
  unsigned long dummy;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%0, %3			# xchg_u32	\n"
  "	.set	mips0					\n"
  "	move	%2, %z4					\n"
  "	.set	mips3					\n"
  "	sc	%2, %1					\n"
  "	beqzl	%2, 1b					\n"
  "	.set	mips0					\n"
  : "=&r" (retval), "=m" (*m), "=&r" (dummy)
  : "R" (*m), "Jr" (val)
  : "memory");
 } else if (1) {
  unsigned long dummy;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%0, %3			# xchg_u32	\n"
  "	.set	mips0					\n"
  "	move	%2, %z4					\n"
  "	.set	mips3					\n"
  "	sc	%2, %1					\n"
  "	beqz	%2, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (retval), "=m" (*m), "=&r" (dummy)
  : "R" (*m), "Jr" (val)
  : "memory");
 } else {
  unsigned long flags;

  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  retval = *m;
  *m = val;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return retval;
}
# 182 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/system.h"
extern __u64 __xchg_u64_unsupported_on_32bit_kernels(volatile __u64 * m, __u64 val);





extern void __xchg_called_with_bad_pointer(void);

static inline __attribute__((always_inline)) unsigned long __xchg(unsigned long x, volatile void * ptr, int size)
{
 switch (size) {
 case 4:
  return __xchg_u32(ptr, x);
 case 8:
  return __xchg_u64_unsupported_on_32bit_kernels(ptr, x);
 }
 __xchg_called_with_bad_pointer();
 return x;
}



extern void set_handler(unsigned long offset, void *addr, unsigned long len);
extern void set_uncached_handler(unsigned long offset, void *addr, unsigned long len);

typedef void (*vi_handler_t)(void);
extern void *set_vi_handler(int n, vi_handler_t addr);

extern void *set_except_vector(int n, void *addr);
extern unsigned long ebase;
extern void per_cpu_trap_init(void);







extern unsigned long arch_align_stack(unsigned long sp);
# 23 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h" 2
# 32 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
extern void (*cpu_wait)(void);

extern unsigned int vced_count, vcei_count;
# 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
typedef __u64 fpureg_t;
# 90 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
struct mips_fpu_struct {
 fpureg_t fpr[32];
 unsigned int fcr31;
};



typedef __u32 dspreg_t;

struct mips_dsp_state {
 dspreg_t dspr[6];
 unsigned int dspcontrol;
};





struct mips3264_watch_reg_state {



 unsigned long watchlo[4];

 u16 watchhi[4];
};

union mips_watch_reg_state {
 struct mips3264_watch_reg_state mips3264;
};

typedef struct {
 unsigned long seg;
} mm_segment_t;



struct mips_abi;




struct thread_struct {

 unsigned long reg16;
 unsigned long reg17, reg18, reg19, reg20, reg21, reg22, reg23;
 unsigned long reg29, reg30, reg31;


 unsigned long cp0_status;


 struct mips_fpu_struct fpu;
# 151 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
 struct mips_dsp_state dsp;


 union mips_watch_reg_state watch;


 unsigned long cp0_badvaddr;
 unsigned long cp0_baduaddr;
 unsigned long error_code;
 unsigned long trap_no;
 unsigned long irix_trampoline;
 unsigned long irix_oldctx;
 struct mips_abi *abi;
};
# 226 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
struct task_struct;







extern long kernel_thread(int (*fn)(void *), void * arg, unsigned long flags);

extern unsigned long thread_saved_pc(struct task_struct *tsk);




extern void start_thread(struct pt_regs * regs, unsigned long pc, unsigned long sp);

unsigned long get_wchan(struct task_struct *p);
# 271 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/processor.h"
static inline __attribute__((always_inline)) void prefetch(const void *addr)
{
 __asm__ __volatile__(
 "	.set	mips4		\n"
 "	pref	%0, (%1)	\n"
 "	.set	mips0		\n"
 :
 : "i" (0), "r" (addr));
}
# 16 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/thread_info.h" 2
# 24 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/thread_info.h"
struct thread_info {
 struct task_struct *task;
 struct exec_domain *exec_domain;
 unsigned long flags;
 unsigned long tp_value;
 __u32 cpu;
 int preempt_count;

 mm_segment_t addr_limit;



 struct restart_block restart_block;
 struct pt_regs *regs;
};
# 62 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/thread_info.h"
register struct thread_info *__current_thread_info __asm__("$28");
# 56 "include/linux/thread_info.h" 2
# 64 "include/linux/thread_info.h"
static inline __attribute__((always_inline)) void set_ti_thread_flag(struct thread_info *ti, int flag)
{
 set_bit(flag, (unsigned long *)&ti->flags);
}

static inline __attribute__((always_inline)) void clear_ti_thread_flag(struct thread_info *ti, int flag)
{
 clear_bit(flag, (unsigned long *)&ti->flags);
}

static inline __attribute__((always_inline)) int test_and_set_ti_thread_flag(struct thread_info *ti, int flag)
{
 return test_and_set_bit(flag, (unsigned long *)&ti->flags);
}

static inline __attribute__((always_inline)) int test_and_clear_ti_thread_flag(struct thread_info *ti, int flag)
{
 return test_and_clear_bit(flag, (unsigned long *)&ti->flags);
}

static inline __attribute__((always_inline)) int test_ti_thread_flag(struct thread_info *ti, int flag)
{
 return test_bit(flag, (unsigned long *)&ti->flags);
}
# 121 "include/linux/thread_info.h"
static inline __attribute__((always_inline)) void set_restore_sigmask(void)
{
 set_ti_thread_flag(__current_thread_info, 9);
 set_ti_thread_flag(__current_thread_info, 1);
}
# 10 "include/linux/preempt.h" 2

# 1 "include/linux/list.h" 1




# 1 "include/linux/poison.h" 1
# 6 "include/linux/list.h" 2
# 1 "include/linux/prefetch.h" 1
# 53 "include/linux/prefetch.h"
static inline __attribute__((always_inline)) void prefetch_range(void *addr, size_t len)
{

 char *cp;
 char *end = addr + len;

 for (cp = addr; cp < end; cp += (4*(1 << 5)))
  prefetch(cp);

}
# 7 "include/linux/list.h" 2
# 19 "include/linux/list.h"
struct list_head {
 struct list_head *next, *prev;
};






static inline __attribute__((always_inline)) void INIT_LIST_HEAD(struct list_head *list)
{
 list->next = list;
 list->prev = list;
}
# 41 "include/linux/list.h"
static inline __attribute__((always_inline)) void __list_add(struct list_head *new,
         struct list_head *prev,
         struct list_head *next)
{
 next->prev = new;
 new->next = next;
 new->prev = prev;
 prev->next = new;
}
# 64 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_add(struct list_head *new, struct list_head *head)
{
 __list_add(new, head, head->next);
}
# 78 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_add_tail(struct list_head *new, struct list_head *head)
{
 __list_add(new, head->prev, head);
}
# 90 "include/linux/list.h"
static inline __attribute__((always_inline)) void __list_del(struct list_head * prev, struct list_head * next)
{
 next->prev = prev;
 prev->next = next;
}
# 103 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_del(struct list_head *entry)
{
 __list_del(entry->prev, entry->next);
 entry->next = ((void *) 0x00100100);
 entry->prev = ((void *) 0x00200200);
}
# 120 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_replace(struct list_head *old,
    struct list_head *new)
{
 new->next = old->next;
 new->next->prev = new;
 new->prev = old->prev;
 new->prev->next = new;
}

static inline __attribute__((always_inline)) void list_replace_init(struct list_head *old,
     struct list_head *new)
{
 list_replace(old, new);
 INIT_LIST_HEAD(old);
}





static inline __attribute__((always_inline)) void list_del_init(struct list_head *entry)
{
 __list_del(entry->prev, entry->next);
 INIT_LIST_HEAD(entry);
}






static inline __attribute__((always_inline)) void list_move(struct list_head *list, struct list_head *head)
{
 __list_del(list->prev, list->next);
 list_add(list, head);
}






static inline __attribute__((always_inline)) void list_move_tail(struct list_head *list,
      struct list_head *head)
{
 __list_del(list->prev, list->next);
 list_add_tail(list, head);
}






static inline __attribute__((always_inline)) int list_is_last(const struct list_head *list,
    const struct list_head *head)
{
 return list->next == head;
}





static inline __attribute__((always_inline)) int list_empty(const struct list_head *head)
{
 return head->next == head;
}
# 202 "include/linux/list.h"
static inline __attribute__((always_inline)) int list_empty_careful(const struct list_head *head)
{
 struct list_head *next = head->next;
 return (next == head) && (next == head->prev);
}





static inline __attribute__((always_inline)) int list_is_singular(const struct list_head *head)
{
 return !list_empty(head) && (head->next == head->prev);
}

static inline __attribute__((always_inline)) void __list_cut_position(struct list_head *list,
  struct list_head *head, struct list_head *entry)
{
 struct list_head *new_first = entry->next;
 list->next = head->next;
 list->next->prev = list;
 list->prev = entry;
 entry->next = list;
 head->next = new_first;
 new_first->prev = head;
}
# 243 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_cut_position(struct list_head *list,
  struct list_head *head, struct list_head *entry)
{
 if (list_empty(head))
  return;
 if (list_is_singular(head) &&
  (head->next != entry && head != entry))
  return;
 if (entry == head)
  INIT_LIST_HEAD(list);
 else
  __list_cut_position(list, head, entry);
}

static inline __attribute__((always_inline)) void __list_splice(const struct list_head *list,
     struct list_head *prev,
     struct list_head *next)
{
 struct list_head *first = list->next;
 struct list_head *last = list->prev;

 first->prev = prev;
 prev->next = first;

 last->next = next;
 next->prev = last;
}






static inline __attribute__((always_inline)) void list_splice(const struct list_head *list,
    struct list_head *head)
{
 if (!list_empty(list))
  __list_splice(list, head, head->next);
}






static inline __attribute__((always_inline)) void list_splice_tail(struct list_head *list,
    struct list_head *head)
{
 if (!list_empty(list))
  __list_splice(list, head->prev, head);
}
# 302 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_splice_init(struct list_head *list,
        struct list_head *head)
{
 if (!list_empty(list)) {
  __list_splice(list, head, head->next);
  INIT_LIST_HEAD(list);
 }
}
# 319 "include/linux/list.h"
static inline __attribute__((always_inline)) void list_splice_tail_init(struct list_head *list,
      struct list_head *head)
{
 if (!list_empty(list)) {
  __list_splice(list, head->prev, head);
  INIT_LIST_HEAD(list);
 }
}
# 540 "include/linux/list.h"
struct hlist_head {
 struct hlist_node *first;
};

struct hlist_node {
 struct hlist_node *next, **pprev;
};




static inline __attribute__((always_inline)) void INIT_HLIST_NODE(struct hlist_node *h)
{
 h->next = ((void *)0);
 h->pprev = ((void *)0);
}

static inline __attribute__((always_inline)) int hlist_unhashed(const struct hlist_node *h)
{
 return !h->pprev;
}

static inline __attribute__((always_inline)) int hlist_empty(const struct hlist_head *h)
{
 return !h->first;
}

static inline __attribute__((always_inline)) void __hlist_del(struct hlist_node *n)
{
 struct hlist_node *next = n->next;
 struct hlist_node **pprev = n->pprev;
 *pprev = next;
 if (next)
  next->pprev = pprev;
}

static inline __attribute__((always_inline)) void hlist_del(struct hlist_node *n)
{
 __hlist_del(n);
 n->next = ((void *) 0x00100100);
 n->pprev = ((void *) 0x00200200);
}

static inline __attribute__((always_inline)) void hlist_del_init(struct hlist_node *n)
{
 if (!hlist_unhashed(n)) {
  __hlist_del(n);
  INIT_HLIST_NODE(n);
 }
}

static inline __attribute__((always_inline)) void hlist_add_head(struct hlist_node *n, struct hlist_head *h)
{
 struct hlist_node *first = h->first;
 n->next = first;
 if (first)
  first->pprev = &n->next;
 h->first = n;
 n->pprev = &h->first;
}


static inline __attribute__((always_inline)) void hlist_add_before(struct hlist_node *n,
     struct hlist_node *next)
{
 n->pprev = next->pprev;
 n->next = next;
 next->pprev = &n->next;
 *(n->pprev) = n;
}

static inline __attribute__((always_inline)) void hlist_add_after(struct hlist_node *n,
     struct hlist_node *next)
{
 next->next = n->next;
 n->next = next;
 next->pprev = &n->next;

 if(next->next)
  next->next->pprev = &next->next;
}





static inline __attribute__((always_inline)) void hlist_move_list(struct hlist_head *old,
       struct hlist_head *new)
{
 new->first = old->first;
 if (new->first)
  new->first->pprev = &new->first;
 old->first = ((void *)0);
}
# 12 "include/linux/preempt.h" 2
# 51 "include/linux/spinlock.h" 2




# 1 "include/linux/stringify.h" 1
# 56 "include/linux/spinlock.h" 2
# 1 "include/linux/bottom_half.h" 1



extern void local_bh_disable(void);
extern void __local_bh_enable(void);
extern void _local_bh_enable(void);
extern void local_bh_enable(void);
extern void local_bh_enable_ip(unsigned long ip);
# 57 "include/linux/spinlock.h" 2
# 80 "include/linux/spinlock.h"
# 1 "include/linux/spinlock_types.h" 1
# 15 "include/linux/spinlock_types.h"
# 1 "include/linux/spinlock_types_up.h" 1
# 25 "include/linux/spinlock_types_up.h"
typedef struct { } raw_spinlock_t;





typedef struct {

} raw_rwlock_t;
# 16 "include/linux/spinlock_types.h" 2


# 1 "include/linux/lockdep.h" 1
# 12 "include/linux/lockdep.h"
struct task_struct;
struct lockdep_map;
# 321 "include/linux/lockdep.h"
static inline __attribute__((always_inline)) void lockdep_off(void)
{
}

static inline __attribute__((always_inline)) void lockdep_on(void)
{
}
# 350 "include/linux/lockdep.h"
struct lock_class_key { };
# 383 "include/linux/lockdep.h"
static inline __attribute__((always_inline)) void early_init_irq_lock_class(void)
{
}







static inline __attribute__((always_inline)) void early_boot_irqs_off(void)
{
}
static inline __attribute__((always_inline)) void early_boot_irqs_on(void)
{
}
static inline __attribute__((always_inline)) void print_irqtrace_events(struct task_struct *curr __attribute__ ((unused)))
{
}
# 19 "include/linux/spinlock_types.h" 2

typedef struct {
 raw_spinlock_t raw_lock;
# 32 "include/linux/spinlock_types.h"
} spinlock_t;



typedef struct {
 raw_rwlock_t raw_lock;
# 48 "include/linux/spinlock_types.h"
} rwlock_t;
# 81 "include/linux/spinlock.h" 2

extern int __attribute__((section(".spinlock.text"))) generic__raw_read_trylock(raw_rwlock_t *lock);







# 1 "include/linux/spinlock_up.h" 1
# 91 "include/linux/spinlock.h" 2
# 142 "include/linux/spinlock.h"
# 1 "include/linux/spinlock_api_up.h" 1
# 143 "include/linux/spinlock.h" 2
# 348 "include/linux/spinlock.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h" 1
# 23 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h"
typedef struct { volatile int counter; } atomic_t;
# 51 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h"
static __inline__ __attribute__((always_inline)) void atomic_add(int i, atomic_t * v)
{
 if (1 && 0) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%0, %1		# atomic_add		\n"
  "	addu	%0, %2					\n"
  "	sc	%0, %1					\n"
  "	beqzl	%0, 1b					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter));
 } else if (1) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%0, %1		# atomic_add		\n"
  "	addu	%0, %2					\n"
  "	sc	%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter));
 } else {
  unsigned long flags;

  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  v->counter += i;
  raw_local_irq_restore(flags);
 }
}
# 96 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h"
static __inline__ __attribute__((always_inline)) void atomic_sub(int i, atomic_t * v)
{
 if (1 && 0) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%0, %1		# atomic_sub		\n"
  "	subu	%0, %2					\n"
  "	sc	%0, %1					\n"
  "	beqzl	%0, 1b					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter));
 } else if (1) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%0, %1		# atomic_sub		\n"
  "	subu	%0, %2					\n"
  "	sc	%0, %1					\n"
  "	beqz	%0, 2f					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter));
 } else {
  unsigned long flags;

  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  v->counter -= i;
  raw_local_irq_restore(flags);
 }
}




static __inline__ __attribute__((always_inline)) int atomic_add_return(int i, atomic_t * v)
{
 unsigned long result;

 __asm__ __volatile__("		\n" : : :"memory");

 if (1 && 0) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%1, %2		# atomic_add_return	\n"
  "	addu	%0, %1, %3				\n"
  "	sc	%0, %2					\n"
  "	beqzl	%0, 1b					\n"
  "	addu	%0, %1, %3				\n"
  "	.set	mips0					\n"
  : "=&r" (result), "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter)
  : "memory");
 } else if (1) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%1, %2		# atomic_add_return	\n"
  "	addu	%0, %1, %3				\n"
  "	sc	%0, %2					\n"
  "	beqz	%0, 2f					\n"
  "	addu	%0, %1, %3				\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (result), "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter)
  : "memory");
 } else {
  unsigned long flags;

  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  result = v->counter;
  result += i;
  v->counter = result;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return result;
}

static __inline__ __attribute__((always_inline)) int atomic_sub_return(int i, atomic_t * v)
{
 unsigned long result;

 __asm__ __volatile__("		\n" : : :"memory");

 if (1 && 0) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%1, %2		# atomic_sub_return	\n"
  "	subu	%0, %1, %3				\n"
  "	sc	%0, %2					\n"
  "	beqzl	%0, 1b					\n"
  "	subu	%0, %1, %3				\n"
  "	.set	mips0					\n"
  : "=&r" (result), "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter)
  : "memory");
 } else if (1) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%1, %2		# atomic_sub_return	\n"
  "	subu	%0, %1, %3				\n"
  "	sc	%0, %2					\n"
  "	beqz	%0, 2f					\n"
  "	subu	%0, %1, %3				\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "	.set	mips0					\n"
  : "=&r" (result), "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter)
  : "memory");
 } else {
  unsigned long flags;

  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  result = v->counter;
  result -= i;
  v->counter = result;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return result;
}
# 249 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h"
static __inline__ __attribute__((always_inline)) int atomic_sub_if_positive(int i, atomic_t * v)
{
 unsigned long result;

 __asm__ __volatile__("		\n" : : :"memory");

 if (1 && 0) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%1, %2		# atomic_sub_if_positive\n"
  "	subu	%0, %1, %3				\n"
  "	bltz	%0, 1f					\n"
  "	sc	%0, %2					\n"
  "	.set	noreorder				\n"
  "	beqzl	%0, 1b					\n"
  "	 subu	%0, %1, %3				\n"
  "	.set	reorder					\n"
  "1:							\n"
  "	.set	mips0					\n"
  : "=&r" (result), "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter)
  : "memory");
 } else if (1) {
  unsigned long temp;

  __asm__ __volatile__(
  "	.set	mips3					\n"
  "1:	ll	%1, %2		# atomic_sub_if_positive\n"
  "	subu	%0, %1, %3				\n"
  "	bltz	%0, 1f					\n"
  "	sc	%0, %2					\n"
  "	.set	noreorder				\n"
  "	beqz	%0, 2f					\n"
  "	 subu	%0, %1, %3				\n"
  "	.set	reorder					\n"
  "	.subsection 2					\n"
  "2:	b	1b					\n"
  "	.previous					\n"
  "1:							\n"
  "	.set	mips0					\n"
  : "=&r" (result), "=&r" (temp), "=m" (v->counter)
  : "Ir" (i), "m" (v->counter)
  : "memory");
 } else {
  unsigned long flags;

  __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory");
  result = v->counter;
  result -= i;

   v->counter = result;
  raw_local_irq_restore(flags);
 }

 __asm__ __volatile__("		\n" : : :"memory");

 return result;
}
# 322 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h"
static __inline__ __attribute__((always_inline)) int atomic_add_unless(atomic_t *v, int a, int u)
{
 int c, old;
 c = ((v)->counter);
 for (;;) {
  if (__builtin_expect(!!(c == (u)), 0))
   break;
  old = (({ __typeof__(&(((v))->counter)) __ptr = (&(((v))->counter)); __typeof__(*(&(((v))->counter))) __old = ((c)); __typeof__(*(&(((v))->counter))) __new = ((c + (a))); __typeof__(*(&(((v))->counter))) __res = 0; __asm__ __volatile__("		\n" : : :"memory"); switch (sizeof(*(__ptr))) { case 4: __res = ({ __typeof(*(__ptr)) __ret; if (1 && 0) { __asm__ __volatile__( "	.set	push				\n" "	.set	noat				\n" "	.set	mips3				\n" "1:	" "ll" "	%0, %2		# __cmpxchg_asm	\n" "	bne	%0, %z3, 2f			\n" "	.set	mips0				\n" "	move	$1, %z4				\n" "	.set	mips3				\n" "	" "sc" "	$1, %1				\n" "	beqzl	$1, 1b				\n" "2:						\n" "	.set	pop				\n" : "=&r" (__ret), "=R" (*__ptr) : "R" (*__ptr), "Jr" (__old), "Jr" (__new) : "memory"); } else if (1) { __asm__ __volatile__( "	.set	push				\n" "	.set	noat				\n" "	.set	mips3				\n" "1:	" "ll" "	%0, %2		# __cmpxchg_asm	\n" "	bne	%0, %z3, 2f			\n" "	.set	mips0				\n" "	move	$1, %z4				\n" "	.set	mips3				\n" "	" "sc" "	$1, %1				\n" "	beqz	$1, 3f				\n" "2:						\n" "	.subsection 2				\n" "3:	b	1b				\n" "	.previous				\n" "	.set	pop				\n" : "=&r" (__ret), "=R" (*__ptr) : "R" (*__ptr), "Jr" (__old), "Jr" (__new) : "memory"); } else { unsigned long __flags; __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); __ret = *__ptr; if (__ret == __old) *__ptr = __new; raw_local_irq_restore(__flags); } __ret; }); break; case 8: if (sizeof(long) == 8) { __res = ({ __typeof(*(__ptr)) __ret; if (1 && 0) { __asm__ __volatile__( "	.set	push				\n" "	.set	noat				\n" "	.set	mips3				\n" "1:	" "lld" "	%0, %2		# __cmpxchg_asm	\n" "	bne	%0, %z3, 2f			\n" "	.set	mips0				\n" "	move	$1, %z4				\n" "	.set	mips3				\n" "	" "scd" "	$1, %1				\n" "	beqzl	$1, 1b				\n" "2:						\n" "	.set	pop				\n" : "=&r" (__ret), "=R" (*__ptr) : "R" (*__ptr), "Jr" (__old), "Jr" (__new) : "memory"); } else if (1) { __asm__ __volatile__( "	.set	push				\n" "	.set	noat				\n" "	.set	mips3				\n" "1:	" "lld" "	%0, %2		# __cmpxchg_asm	\n" "	bne	%0, %z3, 2f			\n" "	.set	mips0				\n" "	move	$1, %z4				\n" "	.set	mips3				\n" "	" "scd" "	$1, %1				\n" "	beqz	$1, 3f				\n" "2:						\n" "	.subsection 2				\n" "3:	b	1b				\n" "	.previous				\n" "	.set	pop				\n" : "=&r" (__ret), "=R" (*__ptr) : "R" (*__ptr), "Jr" (__old), "Jr" (__new) : "memory"); } else { unsigned long __flags; __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); __ret = *__ptr; if (__ret == __old) *__ptr = __new; raw_local_irq_restore(__flags); } __ret; }); break; } default: __cmpxchg_called_with_bad_pointer(); break; } __asm__ __volatile__("		\n" : : :"memory"); __res; }));
  if (__builtin_expect(!!(old == c), 1))
   break;
  c = old;
 }
 return c != (u);
}
# 799 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h"
# 1 "include/asm-generic/atomic.h" 1
# 141 "include/asm-generic/atomic.h"
typedef atomic_t atomic_long_t;


static inline __attribute__((always_inline)) long atomic_long_read(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (long)((v)->counter);
}

static inline __attribute__((always_inline)) void atomic_long_set(atomic_long_t *l, long i)
{
 atomic_t *v = (atomic_t *)l;

 ((v)->counter = (i));
}

static inline __attribute__((always_inline)) void atomic_long_inc(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 atomic_add(1, (v));
}

static inline __attribute__((always_inline)) void atomic_long_dec(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 atomic_sub(1, (v));
}

static inline __attribute__((always_inline)) void atomic_long_add(long i, atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 atomic_add(i, v);
}

static inline __attribute__((always_inline)) void atomic_long_sub(long i, atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 atomic_sub(i, v);
}

static inline __attribute__((always_inline)) int atomic_long_sub_and_test(long i, atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (atomic_sub_return((i), (v)) == 0);
}

static inline __attribute__((always_inline)) int atomic_long_dec_and_test(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (atomic_sub_return(1, (v)) == 0);
}

static inline __attribute__((always_inline)) int atomic_long_inc_and_test(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (atomic_add_return(1, (v)) == 0);
}

static inline __attribute__((always_inline)) int atomic_long_add_negative(long i, atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (atomic_add_return(i, (v)) < 0);
}

static inline __attribute__((always_inline)) long atomic_long_add_return(long i, atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (long)atomic_add_return(i, v);
}

static inline __attribute__((always_inline)) long atomic_long_sub_return(long i, atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (long)atomic_sub_return(i, v);
}

static inline __attribute__((always_inline)) long atomic_long_inc_return(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (long)atomic_add_return(1, (v));
}

static inline __attribute__((always_inline)) long atomic_long_dec_return(atomic_long_t *l)
{
 atomic_t *v = (atomic_t *)l;

 return (long)atomic_sub_return(1, (v));
}

static inline __attribute__((always_inline)) long atomic_long_add_unless(atomic_long_t *l, long a, long u)
{
 atomic_t *v = (atomic_t *)l;

 return (long)atomic_add_unless(v, a, u);
}
# 800 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/atomic.h" 2
# 349 "include/linux/spinlock.h" 2
# 357 "include/linux/spinlock.h"
extern int _atomic_dec_and_lock(atomic_t *atomic, spinlock_t *lock);
# 30 "include/linux/seqlock.h" 2


typedef struct {
 unsigned sequence;
 spinlock_t lock;
} seqlock_t;
# 60 "include/linux/seqlock.h"
static inline __attribute__((always_inline)) void write_seqlock(seqlock_t *sl)
{
 do { do { } while (0); (void)0; (void)(&sl->lock); } while (0);
 ++sl->sequence;
 __asm__ __volatile__("		\n" : : :"memory");
}

static inline __attribute__((always_inline)) void write_sequnlock(seqlock_t *sl)
{
 __asm__ __volatile__("		\n" : : :"memory");
 sl->sequence++;
 do { do { } while (0); (void)0; (void)(&sl->lock); } while (0);
}

static inline __attribute__((always_inline)) int write_tryseqlock(seqlock_t *sl)
{
 int ret = (({ do { do { } while (0); (void)0; (void)(&sl->lock); } while (0); 1; }));

 if (ret) {
  ++sl->sequence;
  __asm__ __volatile__("		\n" : : :"memory");
 }
 return ret;
}


static inline __attribute__((always_inline)) __attribute__((always_inline)) unsigned read_seqbegin(const seqlock_t *sl)
{
 unsigned ret;

repeat:
 ret = sl->sequence;
 __asm__ __volatile__("		\n" : : :"memory");
 if (__builtin_expect(!!(ret & 1), 0)) {
  __asm__ __volatile__("": : :"memory");
  goto repeat;
 }

 return ret;
}






static inline __attribute__((always_inline)) __attribute__((always_inline)) int read_seqretry(const seqlock_t *sl, unsigned start)
{
 __asm__ __volatile__("		\n" : : :"memory");

 return (sl->sequence != start);
}
# 121 "include/linux/seqlock.h"
typedef struct seqcount {
 unsigned sequence;
} seqcount_t;





static inline __attribute__((always_inline)) unsigned read_seqcount_begin(const seqcount_t *s)
{
 unsigned ret;

repeat:
 ret = s->sequence;
 __asm__ __volatile__("		\n" : : :"memory");
 if (__builtin_expect(!!(ret & 1), 0)) {
  __asm__ __volatile__("": : :"memory");
  goto repeat;
 }
 return ret;
}




static inline __attribute__((always_inline)) int read_seqcount_retry(const seqcount_t *s, unsigned start)
{
 __asm__ __volatile__("		\n" : : :"memory");

 return s->sequence != start;
}






static inline __attribute__((always_inline)) void write_seqcount_begin(seqcount_t *s)
{
 s->sequence++;
 __asm__ __volatile__("		\n" : : :"memory");
}

static inline __attribute__((always_inline)) void write_seqcount_end(seqcount_t *s)
{
 __asm__ __volatile__("		\n" : : :"memory");
 s->sequence++;
}
# 9 "include/linux/time.h" 2
# 1 "include/linux/math64.h" 1




# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/div64.h" 1
# 16 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/div64.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/compiler.h" 1
# 17 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/div64.h" 2
# 6 "include/linux/math64.h" 2
# 41 "include/linux/math64.h"
static inline __attribute__((always_inline)) u64 div_u64_rem(u64 dividend, u32 divisor, u32 *remainder)
{
 *remainder = ({ unsigned long long __quot; unsigned long __mod; unsigned long long __div; unsigned long __upper, __low, __high, __base; __div = (dividend); __base = (divisor); __high = __div >> 32; __low = __div; __upper = __high; if (__high) { __asm__("divu	$0, %1, %2" : "=x" (__div) : "r" (__high), "r" (__base) : "$0"); __upper = __div >> 32; __high = __div; } __mod = ({ unsigned long __quot32, __mod32; unsigned long __cf, __tmp, __tmp2, __i; __asm__(".set	push\n\t" ".set	noat\n\t" ".set	noreorder\n\t" "move	%2, $0\n\t" "move	%3, $0\n\t" "b	1f\n\t" " li	%4, 0x21\n" "0:\n\t" "sll	$1, %0, 0x1\n\t" "srl	%3, %0, 0x1f\n\t" "or	%0, $1, %5\n\t" "sll	%1, %1, 0x1\n\t" "sll	%2, %2, 0x1\n" "1:\n\t" "bnez	%3, 2f\n\t" " sltu	%5, %0, %z6\n\t" "bnez	%5, 3f\n" "2:\n\t" " addiu	%4, %4, -1\n\t" "subu	%0, %0, %z6\n\t" "addiu	%2, %2, 1\n" "3:\n\t" "bnez	%4, 0b\n\t" " srl	%5, %1, 0x1f\n\t" ".set	pop" : "=&r" (__mod32), "=&r" (__tmp), "=&r" (__quot32), "=&r" (__cf), "=&r" (__i), "=&r" (__tmp2) : "Jr" (__base), "0" (__upper), "1" (__low)); (__low) = __quot32; __mod32; }); __quot = __high; __quot = __quot << 32 | __low; (dividend) = __quot; __mod; });
 return dividend;
}



extern s64 div_s64_rem(s64 dividend, s32 divisor, s32 *remainder);



extern u64 div64_u64(u64 dividend, u64 divisor);
# 66 "include/linux/math64.h"
static inline __attribute__((always_inline)) u64 div_u64(u64 dividend, u32 divisor)
{
 u32 remainder;
 return div_u64_rem(dividend, divisor, &remainder);
}






static inline __attribute__((always_inline)) s64 div_s64(s64 dividend, s32 divisor)
{
 s32 remainder;
 return div_s64_rem(dividend, divisor, &remainder);
}


u32 iter_div_u64_rem(u64 dividend, u32 divisor, u64 *remainder);

static inline __attribute__((always_inline)) __attribute__((always_inline)) u32
__iter_div_u64_rem(u64 dividend, u32 divisor, u64 *remainder)
{
 u32 ret = 0;

 while (dividend >= divisor) {


  asm("" : "+rm"(dividend));

  dividend -= divisor;
  ret++;
 }

 *remainder = dividend;

 return ret;
}
# 10 "include/linux/time.h" 2




struct timespec {
 time_t tv_sec;
 long tv_nsec;
};


struct timeval {
 time_t tv_sec;
 suseconds_t tv_usec;
};

struct timezone {
 int tz_minuteswest;
 int tz_dsttime;
};



extern struct timezone sys_tz;
# 45 "include/linux/time.h"
static inline __attribute__((always_inline)) int timespec_equal(const struct timespec *a,
                                 const struct timespec *b)
{
 return (a->tv_sec == b->tv_sec) && (a->tv_nsec == b->tv_nsec);
}






static inline __attribute__((always_inline)) int timespec_compare(const struct timespec *lhs, const struct timespec *rhs)
{
 if (lhs->tv_sec < rhs->tv_sec)
  return -1;
 if (lhs->tv_sec > rhs->tv_sec)
  return 1;
 return lhs->tv_nsec - rhs->tv_nsec;
}

static inline __attribute__((always_inline)) int timeval_compare(const struct timeval *lhs, const struct timeval *rhs)
{
 if (lhs->tv_sec < rhs->tv_sec)
  return -1;
 if (lhs->tv_sec > rhs->tv_sec)
  return 1;
 return lhs->tv_usec - rhs->tv_usec;
}

extern unsigned long mktime(const unsigned int year, const unsigned int mon,
       const unsigned int day, const unsigned int hour,
       const unsigned int min, const unsigned int sec);

extern void set_normalized_timespec(struct timespec *ts, time_t sec, long nsec);
extern struct timespec timespec_add_safe(const struct timespec lhs,
      const struct timespec rhs);




static inline __attribute__((always_inline)) struct timespec timespec_sub(struct timespec lhs,
      struct timespec rhs)
{
 struct timespec ts_delta;
 set_normalized_timespec(&ts_delta, lhs.tv_sec - rhs.tv_sec,
    lhs.tv_nsec - rhs.tv_nsec);
 return ts_delta;
}







extern struct timespec xtime;
extern struct timespec wall_to_monotonic;
extern seqlock_t xtime_lock;

extern unsigned long read_persistent_clock(void);
extern int update_persistent_clock(struct timespec now);
extern int no_sync_cmos_clock ;
void timekeeping_init(void);
extern int timekeeping_suspended;

unsigned long get_seconds(void);
struct timespec current_kernel_time(void);




extern void do_gettimeofday(struct timeval *tv);
extern int do_settimeofday(struct timespec *tv);
extern int do_sys_settimeofday(struct timespec *tv, struct timezone *tz);

extern long do_utimes(int dfd, char *filename, struct timespec *times, int flags);
struct itimerval;
extern int do_setitimer(int which, struct itimerval *value,
   struct itimerval *ovalue);
extern unsigned int alarm_setitimer(unsigned int seconds);
extern int do_getitimer(int which, struct itimerval *value);
extern void getnstimeofday(struct timespec *tv);
extern void getrawmonotonic(struct timespec *ts);
extern void getboottime(struct timespec *ts);
extern void monotonic_to_bootbased(struct timespec *ts);

extern struct timespec timespec_trunc(struct timespec t, unsigned gran);
extern int timekeeping_valid_for_hres(void);
extern void update_wall_time(void);
extern void update_xtime_cache(u64 nsec);

struct tms;
extern void do_sys_times(struct tms *);
# 146 "include/linux/time.h"
static inline __attribute__((always_inline)) s64 timespec_to_ns(const struct timespec *ts)
{
 return ((s64) ts->tv_sec * 1000000000L) + ts->tv_nsec;
}
# 158 "include/linux/time.h"
static inline __attribute__((always_inline)) s64 timeval_to_ns(const struct timeval *tv)
{
 return ((s64) tv->tv_sec * 1000000000L) +
  tv->tv_usec * 1000L;
}







extern struct timespec ns_to_timespec(const s64 nsec);







extern struct timeval ns_to_timeval(const s64 nsec);
# 188 "include/linux/time.h"
static inline __attribute__((always_inline)) __attribute__((always_inline)) void timespec_add_ns(struct timespec *a, u64 ns)
{
 a->tv_sec += __iter_div_u64_rem(a->tv_nsec + ns, 1000000000L, &ns);
 a->tv_nsec = ns;
}
# 211 "include/linux/time.h"
struct itimerspec {
 struct timespec it_interval;
 struct timespec it_value;
};

struct itimerval {
 struct timeval it_interval;
 struct timeval it_value;
};
# 58 "include/linux/timex.h" 2
# 100 "include/linux/timex.h"
struct timex {
 unsigned int modes;
 long offset;
 long freq;
 long maxerror;
 long esterror;
 int status;
 long constant;
 long precision;
 long tolerance;


 struct timeval time;
 long tick;

 long ppsfreq;
 long jitter;
 int shift;
 long stabil;
 long jitcnt;
 long calcnt;
 long errcnt;
 long stbcnt;

 int tai;

 int :32; int :32; int :32; int :32;
 int :32; int :32; int :32; int :32;
 int :32; int :32; int :32;
};
# 202 "include/linux/timex.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/timex.h" 1
# 34 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/timex.h"
typedef unsigned int cycles_t;

static inline __attribute__((always_inline)) cycles_t get_cycles(void)
{
 return ({ int __res; if (0 == 0) __asm__ __volatile__( "mfc0\t%0, " "$9" "\n\t" : "=r" (__res)); else __asm__ __volatile__( ".set\tmips32\n\t" "mfc0\t%0, " "$9" ", " "0" "\n\t" ".set\tmips0\n\t" : "=r" (__res)); __res; });
}
# 203 "include/linux/timex.h" 2






extern unsigned long tick_usec;
extern unsigned long tick_nsec;
extern int tickadj;




extern int time_status;
extern long time_maxerror;
extern long time_esterror;

extern long time_adjust;

extern void ntp_init(void);
extern void ntp_clear(void);





static inline __attribute__((always_inline)) int ntp_synced(void)
{
 return !(time_status & 0x0040);
}
# 251 "include/linux/timex.h"
extern u64 tick_length;

extern void second_overflow(void);
extern void update_ntp_one_tick(void);
extern int do_adjtimex(struct timex *);




int read_current_timer(unsigned long *timer_val);
# 55 "include/linux/sched.h" 2
# 1 "include/linux/jiffies.h" 1
# 81 "include/linux/jiffies.h"
extern u64 __attribute__((section(".data"))) jiffies_64;
extern unsigned long volatile __attribute__((section(".data"))) jiffies;


u64 get_jiffies_64(void);
# 173 "include/linux/jiffies.h"
extern unsigned long preset_lpj;
# 286 "include/linux/jiffies.h"
extern unsigned int jiffies_to_msecs(const unsigned long j);
extern unsigned int jiffies_to_usecs(const unsigned long j);
extern unsigned long msecs_to_jiffies(const unsigned int m);
extern unsigned long usecs_to_jiffies(const unsigned int u);
extern unsigned long timespec_to_jiffies(const struct timespec *value);
extern void jiffies_to_timespec(const unsigned long jiffies,
    struct timespec *value);
extern unsigned long timeval_to_jiffies(const struct timeval *value);
extern void jiffies_to_timeval(const unsigned long jiffies,
          struct timeval *value);
extern clock_t jiffies_to_clock_t(long x);
extern unsigned long clock_t_to_jiffies(unsigned long x);
extern u64 jiffies_64_to_clock_t(u64 x);
extern u64 nsec_to_clock_t(u64 x);
# 56 "include/linux/sched.h" 2
# 1 "include/linux/rbtree.h" 1
# 100 "include/linux/rbtree.h"
struct rb_node
{
 unsigned long rb_parent_color;


 struct rb_node *rb_right;
 struct rb_node *rb_left;
} __attribute__((aligned(sizeof(long))));


struct rb_root
{
 struct rb_node *rb_node;
};
# 123 "include/linux/rbtree.h"
static inline __attribute__((always_inline)) void rb_set_parent(struct rb_node *rb, struct rb_node *p)
{
 rb->rb_parent_color = (rb->rb_parent_color & 3) | (unsigned long)p;
}
static inline __attribute__((always_inline)) void rb_set_color(struct rb_node *rb, int color)
{
 rb->rb_parent_color = (rb->rb_parent_color & ~1) | color;
}
# 139 "include/linux/rbtree.h"
extern void rb_insert_color(struct rb_node *, struct rb_root *);
extern void rb_erase(struct rb_node *, struct rb_root *);


extern struct rb_node *rb_next(struct rb_node *);
extern struct rb_node *rb_prev(struct rb_node *);
extern struct rb_node *rb_first(struct rb_root *);
extern struct rb_node *rb_last(struct rb_root *);


extern void rb_replace_node(struct rb_node *victim, struct rb_node *new,
       struct rb_root *root);

static inline __attribute__((always_inline)) void rb_link_node(struct rb_node * node, struct rb_node * parent,
    struct rb_node ** rb_link)
{
 node->rb_parent_color = (unsigned long )parent;
 node->rb_left = node->rb_right = ((void *)0);

 *rb_link = node;
}
# 57 "include/linux/sched.h" 2


# 1 "include/linux/errno.h" 1



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/errno.h" 1
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/errno.h"
# 1 "include/asm-generic/errno-base.h" 1
# 16 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/errno.h" 2
# 5 "include/linux/errno.h" 2
# 60 "include/linux/sched.h" 2
# 1 "include/linux/nodemask.h" 1
# 90 "include/linux/nodemask.h"
# 1 "include/linux/numa.h" 1
# 91 "include/linux/nodemask.h" 2

typedef struct { unsigned long bits[((((1 << 0)) + (8 * sizeof(long)) - 1) / (8 * sizeof(long)))]; } nodemask_t;
extern nodemask_t _unused_nodemask_arg_;


static inline __attribute__((always_inline)) void __node_set(int node, volatile nodemask_t *dstp)
{
 set_bit(node, dstp->bits);
}


static inline __attribute__((always_inline)) void __node_clear(int node, volatile nodemask_t *dstp)
{
 clear_bit(node, dstp->bits);
}


static inline __attribute__((always_inline)) void __nodes_setall(nodemask_t *dstp, int nbits)
{
 bitmap_fill(dstp->bits, nbits);
}


static inline __attribute__((always_inline)) void __nodes_clear(nodemask_t *dstp, int nbits)
{
 bitmap_zero(dstp->bits, nbits);
}






static inline __attribute__((always_inline)) int __node_test_and_set(int node, nodemask_t *addr)
{
 return test_and_set_bit(node, addr->bits);
}



static inline __attribute__((always_inline)) void __nodes_and(nodemask_t *dstp, const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 bitmap_and(dstp->bits, src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_or(nodemask_t *dstp, const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 bitmap_or(dstp->bits, src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_xor(nodemask_t *dstp, const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 bitmap_xor(dstp->bits, src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_andnot(nodemask_t *dstp, const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 bitmap_andnot(dstp->bits, src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_complement(nodemask_t *dstp,
     const nodemask_t *srcp, int nbits)
{
 bitmap_complement(dstp->bits, srcp->bits, nbits);
}



static inline __attribute__((always_inline)) int __nodes_equal(const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 return bitmap_equal(src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) int __nodes_intersects(const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 return bitmap_intersects(src1p->bits, src2p->bits, nbits);
}



static inline __attribute__((always_inline)) int __nodes_subset(const nodemask_t *src1p,
     const nodemask_t *src2p, int nbits)
{
 return bitmap_subset(src1p->bits, src2p->bits, nbits);
}


static inline __attribute__((always_inline)) int __nodes_empty(const nodemask_t *srcp, int nbits)
{
 return bitmap_empty(srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __nodes_full(const nodemask_t *srcp, int nbits)
{
 return bitmap_full(srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __nodes_weight(const nodemask_t *srcp, int nbits)
{
 return bitmap_weight(srcp->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_shift_right(nodemask_t *dstp,
     const nodemask_t *srcp, int n, int nbits)
{
 bitmap_shift_right(dstp->bits, srcp->bits, n, nbits);
}



static inline __attribute__((always_inline)) void __nodes_shift_left(nodemask_t *dstp,
     const nodemask_t *srcp, int n, int nbits)
{
 bitmap_shift_left(dstp->bits, srcp->bits, n, nbits);
}





static inline __attribute__((always_inline)) int __first_node(const nodemask_t *srcp)
{
 return ({ int __min1 = ((1 << 0)); int __min2 = (find_next_bit((srcp->bits), ((1 << 0)), 0)); __min1 < __min2 ? __min1: __min2; });
}


static inline __attribute__((always_inline)) int __next_node(int n, const nodemask_t *srcp)
{
 return ({ int __min1 = ((1 << 0)); int __min2 = (find_next_bit(srcp->bits, (1 << 0), n+1)); __min1 < __min2 ? __min1: __min2; });
}
# 255 "include/linux/nodemask.h"
static inline __attribute__((always_inline)) int __first_unset_node(const nodemask_t *maskp)
{
 return ({ int __min1 = ((1 << 0)); int __min2 = (find_next_zero_bit((maskp->bits), ((1 << 0)), 0)); __min1 < __min2 ? __min1: __min2; })
                                                  ;
}
# 289 "include/linux/nodemask.h"
static inline __attribute__((always_inline)) int __nodemask_scnprintf(char *buf, int len,
     const nodemask_t *srcp, int nbits)
{
 return bitmap_scnprintf(buf, len, srcp->bits, nbits);
}



static inline __attribute__((always_inline)) int __nodemask_parse_user(const char *buf, int len,
     nodemask_t *dstp, int nbits)
{
 return bitmap_parse_user(buf, len, dstp->bits, nbits);
}



static inline __attribute__((always_inline)) int __nodelist_scnprintf(char *buf, int len,
     const nodemask_t *srcp, int nbits)
{
 return bitmap_scnlistprintf(buf, len, srcp->bits, nbits);
}


static inline __attribute__((always_inline)) int __nodelist_parse(const char *buf, nodemask_t *dstp, int nbits)
{
 return bitmap_parselist(buf, dstp->bits, nbits);
}



static inline __attribute__((always_inline)) int __node_remap(int oldbit,
  const nodemask_t *oldp, const nodemask_t *newp, int nbits)
{
 return bitmap_bitremap(oldbit, oldp->bits, newp->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_remap(nodemask_t *dstp, const nodemask_t *srcp,
  const nodemask_t *oldp, const nodemask_t *newp, int nbits)
{
 bitmap_remap(dstp->bits, srcp->bits, oldp->bits, newp->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_onto(nodemask_t *dstp, const nodemask_t *origp,
  const nodemask_t *relmapp, int nbits)
{
 bitmap_onto(dstp->bits, origp->bits, relmapp->bits, nbits);
}



static inline __attribute__((always_inline)) void __nodes_fold(nodemask_t *dstp, const nodemask_t *origp,
  int sz, int nbits)
{
 bitmap_fold(dstp->bits, origp->bits, sz, nbits);
}
# 363 "include/linux/nodemask.h"
enum node_states {
 N_POSSIBLE,
 N_ONLINE,
 N_NORMAL_MEMORY,



 N_HIGH_MEMORY = N_NORMAL_MEMORY,

 N_CPU,
 NR_NODE_STATES
};






extern nodemask_t node_states[NR_NODE_STATES];
# 413 "include/linux/nodemask.h"
static inline __attribute__((always_inline)) int node_state(int node, enum node_states state __attribute__ ((unused)))
{
 return node == 0;
}

static inline __attribute__((always_inline)) void node_set_state(int node __attribute__ ((unused)), enum node_states state __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void node_clear_state(int node __attribute__ ((unused)), enum node_states state __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) int num_node_state(enum node_states state __attribute__ ((unused)))
{
 return 1;
}
# 61 "include/linux/sched.h" 2
# 1 "include/linux/mm_types.h" 1



# 1 "include/linux/auxvec.h" 1



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/auxvec.h" 1
# 5 "include/linux/auxvec.h" 2
# 5 "include/linux/mm_types.h" 2




# 1 "include/linux/prio_tree.h" 1
# 14 "include/linux/prio_tree.h"
struct raw_prio_tree_node {
 struct prio_tree_node *left;
 struct prio_tree_node *right;
 struct prio_tree_node *parent;
};

struct prio_tree_node {
 struct prio_tree_node *left;
 struct prio_tree_node *right;
 struct prio_tree_node *parent;
 unsigned long start;
 unsigned long last;
};

struct prio_tree_root {
 struct prio_tree_node *prio_tree_node;
 unsigned short index_bits;
 unsigned short raw;




};

struct prio_tree_iter {
 struct prio_tree_node *cur;
 unsigned long mask;
 unsigned long value;
 int size_level;

 struct prio_tree_root *root;
 unsigned long r_index;
 unsigned long h_index;
};

static inline __attribute__((always_inline)) void prio_tree_iter_init(struct prio_tree_iter *iter,
  struct prio_tree_root *root, unsigned long r_index, unsigned long h_index)
{
 iter->root = root;
 iter->r_index = r_index;
 iter->h_index = h_index;
 iter->cur = ((void *)0);
}
# 84 "include/linux/prio_tree.h"
static inline __attribute__((always_inline)) int prio_tree_empty(const struct prio_tree_root *root)
{
 return root->prio_tree_node == ((void *)0);
}

static inline __attribute__((always_inline)) int prio_tree_root(const struct prio_tree_node *node)
{
 return node->parent == node;
}

static inline __attribute__((always_inline)) int prio_tree_left_empty(const struct prio_tree_node *node)
{
 return node->left == node;
}

static inline __attribute__((always_inline)) int prio_tree_right_empty(const struct prio_tree_node *node)
{
 return node->right == node;
}


struct prio_tree_node *prio_tree_replace(struct prio_tree_root *root,
                struct prio_tree_node *old, struct prio_tree_node *node);
struct prio_tree_node *prio_tree_insert(struct prio_tree_root *root,
                struct prio_tree_node *node);
void prio_tree_remove(struct prio_tree_root *root, struct prio_tree_node *node);
struct prio_tree_node *prio_tree_next(struct prio_tree_iter *iter);
# 10 "include/linux/mm_types.h" 2

# 1 "include/linux/rwsem.h" 1
# 17 "include/linux/rwsem.h"
struct rw_semaphore;


# 1 "include/linux/rwsem-spinlock.h" 1
# 22 "include/linux/rwsem-spinlock.h"
struct rwsem_waiter;
# 31 "include/linux/rwsem-spinlock.h"
struct rw_semaphore {
 __s32 activity;
 spinlock_t wait_lock;
 struct list_head wait_list;



};
# 53 "include/linux/rwsem-spinlock.h"
extern void __init_rwsem(struct rw_semaphore *sem, const char *name,
    struct lock_class_key *key);
# 63 "include/linux/rwsem-spinlock.h"
extern void __down_read(struct rw_semaphore *sem);
extern int __down_read_trylock(struct rw_semaphore *sem);
extern void __down_write(struct rw_semaphore *sem);
extern void __down_write_nested(struct rw_semaphore *sem, int subclass);
extern int __down_write_trylock(struct rw_semaphore *sem);
extern void __up_read(struct rw_semaphore *sem);
extern void __up_write(struct rw_semaphore *sem);
extern void __downgrade_write(struct rw_semaphore *sem);

static inline __attribute__((always_inline)) int rwsem_is_locked(struct rw_semaphore *sem)
{
 return (sem->activity != 0);
}
# 21 "include/linux/rwsem.h" 2







extern void down_read(struct rw_semaphore *sem);




extern int down_read_trylock(struct rw_semaphore *sem);




extern void down_write(struct rw_semaphore *sem);




extern int down_write_trylock(struct rw_semaphore *sem);




extern void up_read(struct rw_semaphore *sem);




extern void up_write(struct rw_semaphore *sem);




extern void downgrade_write(struct rw_semaphore *sem);
# 12 "include/linux/mm_types.h" 2
# 1 "include/linux/completion.h" 1
# 11 "include/linux/completion.h"
# 1 "include/linux/wait.h" 1
# 26 "include/linux/wait.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/current.h" 1
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/current.h"
struct task_struct;

static inline __attribute__((always_inline)) struct task_struct * get_current(void)
{
 return __current_thread_info->task;
}
# 27 "include/linux/wait.h" 2

typedef struct __wait_queue wait_queue_t;
typedef int (*wait_queue_func_t)(wait_queue_t *wait, unsigned mode, int sync, void *key);
int default_wake_function(wait_queue_t *wait, unsigned mode, int sync, void *key);

struct __wait_queue {
 unsigned int flags;

 void *private;
 wait_queue_func_t func;
 struct list_head task_list;
};

struct wait_bit_key {
 void *flags;
 int bit_nr;
};

struct wait_bit_queue {
 struct wait_bit_key key;
 wait_queue_t wait;
};

struct __wait_queue_head {
 spinlock_t lock;
 struct list_head task_list;
};
typedef struct __wait_queue_head wait_queue_head_t;

struct task_struct;
# 80 "include/linux/wait.h"
extern void init_waitqueue_head(wait_queue_head_t *q);
# 91 "include/linux/wait.h"
static inline __attribute__((always_inline)) void init_waitqueue_entry(wait_queue_t *q, struct task_struct *p)
{
 q->flags = 0;
 q->private = p;
 q->func = default_wake_function;
}

static inline __attribute__((always_inline)) void init_waitqueue_func_entry(wait_queue_t *q,
     wait_queue_func_t func)
{
 q->flags = 0;
 q->private = ((void *)0);
 q->func = func;
}

static inline __attribute__((always_inline)) int waitqueue_active(wait_queue_head_t *q)
{
 return !list_empty(&q->task_list);
}

extern void add_wait_queue(wait_queue_head_t *q, wait_queue_t *wait);
extern void add_wait_queue_exclusive(wait_queue_head_t *q, wait_queue_t *wait);
extern void remove_wait_queue(wait_queue_head_t *q, wait_queue_t *wait);

static inline __attribute__((always_inline)) void __add_wait_queue(wait_queue_head_t *head, wait_queue_t *new)
{
 list_add(&new->task_list, &head->task_list);
}




static inline __attribute__((always_inline)) void __add_wait_queue_tail(wait_queue_head_t *head,
      wait_queue_t *new)
{
 list_add_tail(&new->task_list, &head->task_list);
}

static inline __attribute__((always_inline)) void __remove_wait_queue(wait_queue_head_t *head __attribute__ ((unused)),
       wait_queue_t *old)
{
 list_del(&old->task_list);
}

void __wake_up_common(wait_queue_head_t *q, unsigned int mode,
   int nr_exclusive, int sync, void *key);
void __wake_up(wait_queue_head_t *q, unsigned int mode, int nr, void *key);
extern void __wake_up_locked(wait_queue_head_t *q, unsigned int mode);
extern void __wake_up_sync(wait_queue_head_t *q, unsigned int mode, int nr);
void __wake_up_bit(wait_queue_head_t *, void *, int);
int __wait_on_bit(wait_queue_head_t *, struct wait_bit_queue *, int (*)(void *), unsigned);
int __wait_on_bit_lock(wait_queue_head_t *, struct wait_bit_queue *, int (*)(void *), unsigned);
void wake_up_bit(void *, int);
int out_of_line_wait_on_bit(void *, int, int (*)(void *), unsigned);
int out_of_line_wait_on_bit_lock(void *, int, int (*)(void *), unsigned);
wait_queue_head_t *bit_waitqueue(void *, int);
# 405 "include/linux/wait.h"
static inline __attribute__((always_inline)) void add_wait_queue_exclusive_locked(wait_queue_head_t *q,
         wait_queue_t * wait)
{
 wait->flags |= 0x01;
 __add_wait_queue_tail(q, wait);
}




static inline __attribute__((always_inline)) void remove_wait_queue_locked(wait_queue_head_t *q,
         wait_queue_t * wait)
{
 __remove_wait_queue(q, wait);
}






extern void sleep_on(wait_queue_head_t *q);
extern long sleep_on_timeout(wait_queue_head_t *q,
          signed long timeout);
extern void interruptible_sleep_on(wait_queue_head_t *q);
extern long interruptible_sleep_on_timeout(wait_queue_head_t *q,
        signed long timeout);




void prepare_to_wait(wait_queue_head_t *q, wait_queue_t *wait, int state);
void prepare_to_wait_exclusive(wait_queue_head_t *q, wait_queue_t *wait, int state);
void finish_wait(wait_queue_head_t *q, wait_queue_t *wait);
void abort_exclusive_wait(wait_queue_head_t *q, wait_queue_t *wait,
   unsigned int mode, void *key);
int autoremove_wake_function(wait_queue_t *wait, unsigned mode, int sync, void *key);
int wake_bit_function(wait_queue_t *wait, unsigned mode, int sync, void *key);
# 483 "include/linux/wait.h"
static inline __attribute__((always_inline)) int wait_on_bit(void *word, int bit,
    int (*action)(void *), unsigned mode)
{
 if (!test_bit(bit, word))
  return 0;
 return out_of_line_wait_on_bit(word, bit, action, mode);
}
# 507 "include/linux/wait.h"
static inline __attribute__((always_inline)) int wait_on_bit_lock(void *word, int bit,
    int (*action)(void *), unsigned mode)
{
 if (!test_and_set_bit(bit, word))
  return 0;
 return out_of_line_wait_on_bit_lock(word, bit, action, mode);
}
# 12 "include/linux/completion.h" 2
# 25 "include/linux/completion.h"
struct completion {
 unsigned int done;
 wait_queue_head_t wait;
};
# 73 "include/linux/completion.h"
static inline __attribute__((always_inline)) void init_completion(struct completion *x)
{
 x->done = 0;
 init_waitqueue_head(&x->wait);
}

extern void wait_for_completion(struct completion *);
extern int wait_for_completion_interruptible(struct completion *x);
extern int wait_for_completion_killable(struct completion *x);
extern unsigned long wait_for_completion_timeout(struct completion *x,
         unsigned long timeout);
extern unsigned long wait_for_completion_interruptible_timeout(
   struct completion *x, unsigned long timeout);
extern bool try_wait_for_completion(struct completion *x);
extern bool completion_done(struct completion *x);

extern void complete(struct completion *);
extern void complete_all(struct completion *);
# 13 "include/linux/mm_types.h" 2

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h" 1
# 34 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h"
# 1 "include/linux/pfn.h" 1
# 35 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h" 1
# 23 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
# 1 "include/asm-generic/iomap.h" 1
# 28 "include/asm-generic/iomap.h"
extern unsigned int ioread8(void *);
extern unsigned int ioread16(void *);
extern unsigned int ioread16be(void *);
extern unsigned int ioread32(void *);
extern unsigned int ioread32be(void *);

extern void iowrite8(u8, void *);
extern void iowrite16(u16, void *);
extern void iowrite16be(u16, void *);
extern void iowrite32(u32, void *);
extern void iowrite32be(u32, void *);
# 51 "include/asm-generic/iomap.h"
extern void ioread8_rep(void *port, void *buf, unsigned long count);
extern void ioread16_rep(void *port, void *buf, unsigned long count);
extern void ioread32_rep(void *port, void *buf, unsigned long count);

extern void iowrite8_rep(void *port, const void *buf, unsigned long count);
extern void iowrite16_rep(void *port, const void *buf, unsigned long count);
extern void iowrite32_rep(void *port, const void *buf, unsigned long count);


extern void *ioport_map(unsigned long port, unsigned int nr);
extern void ioport_unmap(void *);






struct pci_dev;
extern void *pci_iomap(struct pci_dev *dev, int bar, unsigned long max);
extern void pci_iounmap(struct pci_dev *dev, void *);
# 24 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h" 1
# 25 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-bits.h" 1
# 26 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h" 2



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/ioremap.h" 1
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/ioremap.h"
static inline __attribute__((always_inline)) phys_t fixup_bigphys_addr(phys_t phys_addr, phys_t size __attribute__ ((unused)))
{
 return phys_addr;
}

static inline __attribute__((always_inline)) void *plat_ioremap(phys_t offset __attribute__ ((unused)), unsigned long size __attribute__ ((unused)),
 unsigned long flags __attribute__ ((unused)))
{
 return ((void *)0);
}

static inline __attribute__((always_inline)) int plat_iounmap(const volatile void *addr __attribute__ ((unused)))
{
 return 0;
}
# 30 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/mangle-port.h" 1
# 31 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h" 2
# 61 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
extern const unsigned long mips_io_port_base;
# 72 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void set_io_port_base(unsigned long base)
{
 * (unsigned long *) &mips_io_port_base = base;
 __asm__ __volatile__("": : :"memory");
}
# 117 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) unsigned long virt_to_phys(volatile const void *address)
{
 return (unsigned long)address - ((0x80000000UL) + (0UL)) + (0UL);
}
# 134 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void * phys_to_virt(unsigned long address)
{
 return (void *)(address + ((0x80000000UL) + (0UL)) - (0UL));
}




static inline __attribute__((always_inline)) unsigned long isa_virt_to_bus(volatile void * address)
{
 return (unsigned long)address - ((0x80000000UL) + (0UL));
}

static inline __attribute__((always_inline)) void * isa_bus_to_virt(unsigned long address)
{
 return (void *)(address + ((0x80000000UL) + (0UL)));
}
# 168 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
extern void * __ioremap(phys_t offset, phys_t size, unsigned long flags);
extern void __iounmap(const volatile void *addr);

static inline __attribute__((always_inline)) void * __ioremap_mode(phys_t offset, unsigned long size,
 unsigned long flags)
{
 void *addr = plat_ioremap(offset, size, flags);

 if (addr)
  return addr;



 if (0) {
  u64 base = (0xa0000000UL);





  if (flags == (2<<9))
   base = (u64) (0xa0000000UL);
  return (void *) (unsigned long) (base + offset);
 } else if (__builtin_constant_p(offset) &&
     __builtin_constant_p(size) && __builtin_constant_p(flags)) {
  phys_t phys_addr, last_addr;

  phys_addr = fixup_bigphys_addr(offset, size);


  last_addr = phys_addr + size - 1;
  if (!size || last_addr < phys_addr)
   return ((void *)0);





  if ((!((phys_t)(phys_addr) & (phys_t) ~0x1fffffffULL)) && (!((phys_t)(last_addr) & (phys_t) ~0x1fffffffULL)) &&
      flags == (2<<9))
   return (void *)
    (unsigned long)((((int)(int)(phys_addr)) & 0x1fffffff) | 0xa0000000);
 }

 return __ioremap(offset, size, flags);


}
# 282 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void iounmap(const volatile void *addr)
{
 if (plat_iounmap(addr))
  return;



 if (0 ||
     (__builtin_constant_p(addr) && (((unsigned long)(addr) & ~0x1fffffffUL) == 0xa0000000)))
  return;

 __iounmap(addr);


}
# 409 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void __raw_writeb(u8 val, volatile void *mem) { volatile u8 *__mem; u8 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u8) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u8 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u8 __raw_readb(const volatile void *mem) { volatile u8 *__mem; u8 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u8) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void writeb(u8 val, volatile void *mem) { volatile u8 *__mem; u8 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u8) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u8 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u8 readb(const volatile void *mem) { volatile u8 *__mem; u8 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u8) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void __mem_writeb(u8 val, volatile void *mem) { volatile u8 *__mem; u8 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u8) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u8 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u8 __mem_readb(const volatile void *mem) { volatile u8 *__mem; u8 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u8) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); }
static inline __attribute__((always_inline)) void __raw_writew(u16 val, volatile void *mem) { volatile u16 *__mem; u16 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u16) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u16 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u16 __raw_readw(const volatile void *mem) { volatile u16 *__mem; u16 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u16) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void writew(u16 val, volatile void *mem) { volatile u16 *__mem; u16 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u16) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u16 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u16 readw(const volatile void *mem) { volatile u16 *__mem; u16 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u16) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void __mem_writew(u16 val, volatile void *mem) { volatile u16 *__mem; u16 __val; __mem = (void *)((unsigned long)(mem)); __val = (( __le16)(__builtin_constant_p((__u16)(val)) ? ((__u16)( (((__u16)((val)) & (__u16)0x00ffU) << 8) | (((__u16)((val)) & (__u16)0xff00U) >> 8))) : ___swab16((val)))); if (sizeof(u16) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u16 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u16 __mem_readw(const volatile void *mem) { volatile u16 *__mem; u16 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u16) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (( __le16)(__builtin_constant_p((__u16)(__val)) ? ((__u16)( (((__u16)((__val)) & (__u16)0x00ffU) << 8) | (((__u16)((__val)) & (__u16)0xff00U) >> 8))) : ___swab16((__val)))); }
static inline __attribute__((always_inline)) void __raw_writel(u32 val, volatile void *mem) { volatile u32 *__mem; u32 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u32) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u32 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u32 __raw_readl(const volatile void *mem) { volatile u32 *__mem; u32 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u32) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void writel(u32 val, volatile void *mem) { volatile u32 *__mem; u32 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u32) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u32 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u32 readl(const volatile void *mem) { volatile u32 *__mem; u32 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u32) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void __mem_writel(u32 val, volatile void *mem) { volatile u32 *__mem; u32 __val; __mem = (void *)((unsigned long)(mem)); __val = (( __le32)(__builtin_constant_p((__u32)(val)) ? ((__u32)( (((__u32)((val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((val)))); if (sizeof(u32) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u32 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u32 __mem_readl(const volatile void *mem) { volatile u32 *__mem; u32 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u32) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (( __le32)(__builtin_constant_p((__u32)(__val)) ? ((__u32)( (((__u32)((__val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((__val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((__val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((__val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((__val)))); }
static inline __attribute__((always_inline)) void __raw_writeq(u64 val, volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u64 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u64 __raw_readq(const volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void writeq(u64 val, volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u64 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u64 readq(const volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); } static inline __attribute__((always_inline)) void __mem_writeq(u64 val, volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); __val = (( __le32)(__builtin_constant_p((__u32)(val)) ? ((__u32)( (((__u32)((val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((val)))); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u64 __tmp; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u64 __mem_readq(const volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (1) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (( __le32)(__builtin_constant_p((__u32)(__val)) ? ((__u32)( (((__u32)((__val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((__val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((__val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((__val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((__val)))); }
# 422 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void outb(u8 val, unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u8 inb(unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void outb_p(u8 val, unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u8 inb_p(unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void __mem_outb(u8 val, unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u8 __mem_inb(unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void __mem_outb_p(u8 val, unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u8 __mem_inb_p(unsigned long port) { volatile u8 *__addr; u8 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u8) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); }
static inline __attribute__((always_inline)) void outw(u16 val, unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u16 inw(unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void outw_p(u16 val, unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u16 inw_p(unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void __mem_outw(u16 val, unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); __val = (( __le16)(__builtin_constant_p((__u16)(val)) ? ((__u16)( (((__u16)((val)) & (__u16)0x00ffU) << 8) | (((__u16)((val)) & (__u16)0xff00U) >> 8))) : ___swab16((val)))); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u16 __mem_inw(unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); __val = *__addr; ; return (( __le16)(__builtin_constant_p((__u16)(__val)) ? ((__u16)( (((__u16)((__val)) & (__u16)0x00ffU) << 8) | (((__u16)((__val)) & (__u16)0xff00U) >> 8))) : ___swab16((__val)))); } static inline __attribute__((always_inline)) void __mem_outw_p(u16 val, unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); __val = (( __le16)(__builtin_constant_p((__u16)(val)) ? ((__u16)( (((__u16)((val)) & (__u16)0x00ffU) << 8) | (((__u16)((val)) & (__u16)0xff00U) >> 8))) : ___swab16((val)))); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u16 __mem_inw_p(unsigned long port) { volatile u16 *__addr; u16 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u16) > sizeof(unsigned long))])); __val = *__addr; ; return (( __le16)(__builtin_constant_p((__u16)(__val)) ? ((__u16)( (((__u16)((__val)) & (__u16)0x00ffU) << 8) | (((__u16)((__val)) & (__u16)0xff00U) >> 8))) : ___swab16((__val)))); }
static inline __attribute__((always_inline)) void outl(u32 val, unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u32 inl(unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void outl_p(u32 val, unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); __val = (val); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u32 inl_p(unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); __val = *__addr; ; return (__val); } static inline __attribute__((always_inline)) void __mem_outl(u32 val, unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); __val = (( __le32)(__builtin_constant_p((__u32)(val)) ? ((__u32)( (((__u32)((val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((val)))); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u32 __mem_inl(unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); __val = *__addr; ; return (( __le32)(__builtin_constant_p((__u32)(__val)) ? ((__u32)( (((__u32)((__val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((__val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((__val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((__val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((__val)))); } static inline __attribute__((always_inline)) void __mem_outl_p(u32 val, unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); __val = (( __le32)(__builtin_constant_p((__u32)(val)) ? ((__u32)( (((__u32)((val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((val)))); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); *__addr = __val; ; } static inline __attribute__((always_inline)) u32 __mem_inl_p(unsigned long port) { volatile u32 *__addr; u32 __val; __addr = (void *)(mips_io_port_base + port); ((void)sizeof(char[1 - 2*!!(sizeof(u32) > sizeof(unsigned long))])); __val = *__addr; ; return (( __le32)(__builtin_constant_p((__u32)(__val)) ? ((__u32)( (((__u32)((__val)) & (__u32)0x000000ffUL) << 24) | (((__u32)((__val)) & (__u32)0x0000ff00UL) << 8) | (((__u32)((__val)) & (__u32)0x00ff0000UL) >> 8) | (((__u32)((__val)) & (__u32)0xff000000UL) >> 24))) : ___swab32((__val)))); }
# 433 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void ____raw_writeq(u64 val, volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); __val = (val); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) *__mem = __val; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; u64 __tmp; if (0) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __writeq""\n\t" "dsll32	%L0, %L0, 0" "\n\t" "dsrl32	%L0, %L0, 0" "\n\t" "dsll32	%M0, %M0, 0" "\n\t" "or	%L0, %L0, %M0" "\n\t" "sd	%L0, %2" "\n\t" ".set	mips0" "\n" : "=r" (__tmp) : "0" (__val), "m" (*__mem)); if (0) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else BUG(); } static inline __attribute__((always_inline)) u64 ____raw_readq(const volatile void *mem) { volatile u64 *__mem; u64 __val; __mem = (void *)((unsigned long)(mem)); if (sizeof(u64) != sizeof(u64) || sizeof(u64) == sizeof(long)) __val = *__mem; else if ((cpu_data[0].isa_level & (0x00000004 | 0x00000008 | 0x00000010 | 0x00000080 | 0x00000100))) { unsigned long __flags; if (0) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (__flags) : : "memory"); do { } while (0); } while (0); __asm__ __volatile__( ".set	mips3" "\t\t# __readq" "\n\t" "ld	%L0, %1" "\n\t" "dsra32	%M0, %L0, 0" "\n\t" "sll	%L0, %L0, 0" "\n\t" ".set	mips0" "\n" : "=r" (__val) : "m" (*__mem)); if (0) do { ({ unsigned long __dummy; typeof(__flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(__flags)) { raw_local_irq_restore(__flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(__flags); } } while (0); } else { __val = 0; BUG(); } return (__val); }
# 499 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void writesb(volatile void *mem, const void *addr, unsigned int count) { const volatile u8 *__addr = addr; while (count--) { __mem_writeb(*__addr, mem); __addr++; } } static inline __attribute__((always_inline)) void readsb(volatile void *mem, void *addr, unsigned int count) { volatile u8 *__addr = addr; while (count--) { *__addr = __mem_readb(mem); __addr++; } } static inline __attribute__((always_inline)) void outsb(unsigned long port, const void *addr, unsigned int count) { const volatile u8 *__addr = addr; while (count--) { __mem_outb(*__addr, port); __addr++; } } static inline __attribute__((always_inline)) void insb(unsigned long port, void *addr, unsigned int count) { volatile u8 *__addr = addr; while (count--) { *__addr = __mem_inb(port); __addr++; } }
static inline __attribute__((always_inline)) void writesw(volatile void *mem, const void *addr, unsigned int count) { const volatile u16 *__addr = addr; while (count--) { __mem_writew(*__addr, mem); __addr++; } } static inline __attribute__((always_inline)) void readsw(volatile void *mem, void *addr, unsigned int count) { volatile u16 *__addr = addr; while (count--) { *__addr = __mem_readw(mem); __addr++; } } static inline __attribute__((always_inline)) void outsw(unsigned long port, const void *addr, unsigned int count) { const volatile u16 *__addr = addr; while (count--) { __mem_outw(*__addr, port); __addr++; } } static inline __attribute__((always_inline)) void insw(unsigned long port, void *addr, unsigned int count) { volatile u16 *__addr = addr; while (count--) { *__addr = __mem_inw(port); __addr++; } }
static inline __attribute__((always_inline)) void writesl(volatile void *mem, const void *addr, unsigned int count) { const volatile u32 *__addr = addr; while (count--) { __mem_writel(*__addr, mem); __addr++; } } static inline __attribute__((always_inline)) void readsl(volatile void *mem, void *addr, unsigned int count) { volatile u32 *__addr = addr; while (count--) { *__addr = __mem_readl(mem); __addr++; } } static inline __attribute__((always_inline)) void outsl(unsigned long port, const void *addr, unsigned int count) { const volatile u32 *__addr = addr; while (count--) { __mem_outl(*__addr, port); __addr++; } } static inline __attribute__((always_inline)) void insl(unsigned long port, void *addr, unsigned int count) { volatile u32 *__addr = addr; while (count--) { *__addr = __mem_inl(port); __addr++; } }
# 510 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
static inline __attribute__((always_inline)) void memset_io(volatile void *addr, unsigned char val, int count)
{
 memset((void *) addr, val, count);
}
static inline __attribute__((always_inline)) void memcpy_fromio(void *dst, const volatile void *src, int count)
{
 memcpy(dst, (void *) src, count);
}
static inline __attribute__((always_inline)) void memcpy_toio(volatile void *dst, const void *src, int count)
{
 memcpy((void *) dst, src, count);
}
# 545 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/io.h"
extern void (*_dma_cache_wback_inv)(unsigned long start, unsigned long size);
extern void (*_dma_cache_wback)(unsigned long start, unsigned long size);
extern void (*_dma_cache_inv)(unsigned long start, unsigned long size);
# 36 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h" 2

extern void build_clear_page(void);
extern void build_copy_page(void);
# 47 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h"
extern void clear_page(void * page);
extern void copy_page(void * to, void * from);

extern unsigned long shm_align_mask;

static inline __attribute__((always_inline)) unsigned long pages_do_alias(unsigned long addr1,
 unsigned long addr2)
{
 return (addr1 ^ addr2) & shm_align_mask;
}

struct page;

static inline __attribute__((always_inline)) void clear_user_page(void *addr, unsigned long vaddr,
 struct page *page __attribute__ ((unused)))
{
 extern void (*flush_data_cache_page)(unsigned long addr);

 clear_page(addr);
 if (pages_do_alias((unsigned long) addr, vaddr & (~((1 << 12) - 1))))
  flush_data_cache_page((unsigned long)addr);
}

extern void copy_user_page(void *vto, void *vfrom, unsigned long vaddr,
 struct page *to);
struct vm_area_struct;
extern void copy_user_highpage(struct page *to, struct page *from,
 unsigned long vaddr, struct vm_area_struct *vma);
# 92 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h"
typedef struct { unsigned long pte; } pte_t;



typedef struct page *pgtable_t;
# 118 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h"
typedef struct { unsigned long pgd; } pgd_t;






typedef struct { unsigned long pgprot; } pgprot_t;
# 188 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h"
# 1 "include/asm-generic/memory_model.h" 1
# 189 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h" 2
# 1 "include/asm-generic/page.h" 1
# 9 "include/asm-generic/page.h"
static __inline__ __attribute__((always_inline)) __attribute__((__const__)) int get_order(unsigned long size)
{
 int order;

 size = (size - 1) >> (12 - 1);
 order = -1;
 do {
  size >>= 1;
  order++;
 } while (size);
 return order;
}
# 190 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/page.h" 2
# 15 "include/linux/mm_types.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mmu.h" 1



typedef unsigned long mm_context_t[1];
# 16 "include/linux/mm_types.h" 2






struct address_space;






typedef unsigned long mm_counter_t;
# 39 "include/linux/mm_types.h"
struct page {
 unsigned long flags;

 atomic_t _count;
 union {
  atomic_t _mapcount;



  struct {
   u16 inuse;
   u16 objects;
  };
 };
 union {
     struct {
  unsigned long private;






  struct address_space *mapping;






     };



     struct kmem_cache *slab;
     struct page *first_page;
 };
 union {
  unsigned long index;
  void *freelist;
 };
 struct list_head lru;
# 97 "include/linux/mm_types.h"
};







struct vm_area_struct {
 struct mm_struct * vm_mm;
 unsigned long vm_start;
 unsigned long vm_end;



 struct vm_area_struct *vm_next;

 pgprot_t vm_page_prot;
 unsigned long vm_flags;

 struct rb_node vm_rb;







 union {
  struct {
   struct list_head list;
   void *parent;
   struct vm_area_struct *head;
  } vm_set;

  struct raw_prio_tree_node prio_tree_node;
 } shared;







 struct list_head anon_vma_node;
 struct anon_vma *anon_vma;


 struct vm_operations_struct * vm_ops;


 unsigned long vm_pgoff;

 struct file * vm_file;
 void * vm_private_data;
 unsigned long vm_truncate_count;







};

struct core_thread {
 struct task_struct *task;
 struct core_thread *next;
};

struct core_state {
 atomic_t nr_threads;
 struct core_thread dumper;
 struct completion startup;
};

struct mm_struct {
 struct vm_area_struct * mmap;
 struct rb_root mm_rb;
 struct vm_area_struct * mmap_cache;
 unsigned long (*get_unmapped_area) (struct file *filp,
    unsigned long addr, unsigned long len,
    unsigned long pgoff, unsigned long flags);
 void (*unmap_area) (struct mm_struct *mm, unsigned long addr);
 unsigned long mmap_base;
 unsigned long task_size;
 unsigned long cached_hole_size;
 unsigned long free_area_cache;
 pgd_t * pgd;
 atomic_t mm_users;
 atomic_t mm_count;
 int map_count;
 struct rw_semaphore mmap_sem;
 spinlock_t page_table_lock;

 struct list_head mmlist;







 mm_counter_t _file_rss;
 mm_counter_t _anon_rss;

 unsigned long hiwater_rss;
 unsigned long hiwater_vm;

 unsigned long total_vm, locked_vm, shared_vm, exec_vm;
 unsigned long stack_vm, reserved_vm, def_flags, nr_ptes;
 unsigned long start_code, end_code, start_data, end_data;
 unsigned long start_brk, brk, start_stack;
 unsigned long arg_start, arg_end, env_start, env_end;

 unsigned long saved_auxv[(2*(0 + 18 + 1))];

 cpumask_t cpu_vm_mask;


 mm_context_t context;
# 226 "include/linux/mm_types.h"
 unsigned int faultstamp;
 unsigned int token_priority;
 unsigned int last_interval;

 unsigned long flags;

 struct core_state *core_state;


 rwlock_t ioctx_list_lock;
 struct kioctx *ioctx_list;
# 253 "include/linux/mm_types.h"
 struct file *exe_file;
 unsigned long num_exe_file_vmas;




};
# 62 "include/linux/sched.h" 2



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ptrace.h" 1
# 29 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ptrace.h"
struct pt_regs {


 unsigned long pad0[6];



 unsigned long regs[32];


 unsigned long cp0_status;
 unsigned long hi;
 unsigned long lo;



 unsigned long cp0_badvaddr;
 unsigned long cp0_cause;
 unsigned long cp0_epc;



} __attribute__ ((aligned (8)));
# 74 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ptrace.h"
enum pt_watch_style {
 pt_watch_style_mips32,
 pt_watch_style_mips64
};
struct mips32_watch_regs {
 unsigned int watchlo[8];

 unsigned short watchhi[8];






 unsigned short watch_masks[8];

 unsigned int num_valid;
} __attribute__((aligned(8)));

struct mips64_watch_regs {
 unsigned long long watchlo[8];
 unsigned short watchhi[8];
 unsigned short watch_masks[8];
 unsigned int num_valid;
} __attribute__((aligned(8)));

struct pt_watch_regs {
 enum pt_watch_style style;
 union {
  struct mips32_watch_regs mips32;
  struct mips32_watch_regs mips64;
 };
};
# 116 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ptrace.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/isadep.h" 1
# 117 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ptrace.h" 2

struct task_struct;

extern int ptrace_getregs(struct task_struct *child, __s64 *data);
extern int ptrace_setregs(struct task_struct *child, __s64 *data);

extern int ptrace_getfpregs(struct task_struct *child, __u32 *data);
extern int ptrace_setfpregs(struct task_struct *child, __u32 *data);

extern int ptrace_get_watch_regs(struct task_struct *child,
 struct pt_watch_regs *addr);
extern int ptrace_set_watch_regs(struct task_struct *child,
 struct pt_watch_regs *addr);
# 139 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ptrace.h"
extern void do_syscall_trace(struct pt_regs *regs, int entryexit);

extern void die(const char *, const struct pt_regs *) __attribute__((noreturn));

static inline __attribute__((always_inline)) void die_if_kernel(const char *str, const struct pt_regs *regs)
{
 if (__builtin_expect(!!(!(((regs)->cp0_status & 0x18) == 0x10)), 0))
  die(str, regs);
}
# 66 "include/linux/sched.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cputime.h" 1



# 1 "include/asm-generic/cputime.h" 1






typedef unsigned long cputime_t;
# 24 "include/asm-generic/cputime.h"
typedef u64 cputime64_t;
# 5 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cputime.h" 2
# 67 "include/linux/sched.h" 2

# 1 "include/linux/smp.h" 1
# 14 "include/linux/smp.h"
extern void cpu_idle(void);

struct call_single_data {
 struct list_head list;
 void (*func) (void *info);
 void *info;
 u16 flags;
 u16 priv;
};
# 123 "include/linux/smp.h"
static inline __attribute__((always_inline)) int up_smp_call_function(void (*func)(void *) __attribute__ ((unused)), void *info __attribute__ ((unused)))
{
 return 0;
}
# 136 "include/linux/smp.h"
static inline __attribute__((always_inline)) void smp_send_reschedule(int cpu __attribute__ ((unused))) { }
# 151 "include/linux/smp.h"
static inline __attribute__((always_inline)) void init_call_single_data(void)
{
}
# 182 "include/linux/smp.h"
void smp_setup_processor_id(void);
# 69 "include/linux/sched.h" 2
# 1 "include/linux/sem.h" 1



# 1 "include/linux/ipc.h" 1
# 9 "include/linux/ipc.h"
struct ipc_perm
{
 __kernel_key_t key;
 __kernel_uid_t uid;
 __kernel_gid_t gid;
 __kernel_uid_t cuid;
 __kernel_gid_t cgid;
 __kernel_mode_t mode;
 unsigned short seq;
};


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ipcbuf.h" 1
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ipcbuf.h"
struct ipc64_perm
{
 __kernel_key_t key;
 __kernel_uid_t uid;
 __kernel_gid_t gid;
 __kernel_uid_t cuid;
 __kernel_gid_t cgid;
 __kernel_mode_t mode;
 unsigned short seq;
 unsigned short __pad1;
 unsigned long __unused1;
 unsigned long __unused2;
};
# 22 "include/linux/ipc.h" 2
# 57 "include/linux/ipc.h"
struct ipc_kludge {
 struct msgbuf *msgp;
 long msgtyp;
};
# 82 "include/linux/ipc.h"
# 1 "include/linux/kref.h" 1
# 21 "include/linux/kref.h"
struct kref {
 atomic_t refcount;
};

void kref_set(struct kref *kref, int num);
void kref_init(struct kref *kref);
void kref_get(struct kref *kref);
int kref_put(struct kref *kref, void (*release) (struct kref *kref));
# 83 "include/linux/ipc.h" 2





struct kern_ipc_perm
{
 spinlock_t lock;
 int deleted;
 int id;
 key_t key;
 uid_t uid;
 gid_t gid;
 uid_t cuid;
 gid_t cgid;
 mode_t mode;
 unsigned long seq;
 void *security;
};
# 5 "include/linux/sem.h" 2
# 23 "include/linux/sem.h"
struct semid_ds {
 struct ipc_perm sem_perm;
 __kernel_time_t sem_otime;
 __kernel_time_t sem_ctime;
 struct sem *sem_base;
 struct sem_queue *sem_pending;
 struct sem_queue **sem_pending_last;
 struct sem_undo *undo;
 unsigned short sem_nsems;
};


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sembuf.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sembuf.h"
struct semid64_ds {
 struct ipc64_perm sem_perm;
 __kernel_time_t sem_otime;
 __kernel_time_t sem_ctime;
 unsigned long sem_nsems;
 unsigned long __unused1;
 unsigned long __unused2;
};
# 36 "include/linux/sem.h" 2


struct sembuf {
 unsigned short sem_num;
 short sem_op;
 short sem_flg;
};


union semun {
 int val;
 struct semid_ds *buf;
 unsigned short *array;
 struct seminfo *__buf;
 void *__pad;
};

struct seminfo {
 int semmap;
 int semmni;
 int semmns;
 int semmnu;
 int semmsl;
 int semopm;
 int semume;
 int semusz;
 int semvmx;
 int semaem;
};
# 81 "include/linux/sem.h"
# 1 "include/linux/rcupdate.h" 1
# 39 "include/linux/rcupdate.h"
# 1 "include/linux/percpu.h" 1




# 1 "include/linux/slab.h" 1
# 12 "include/linux/slab.h"
# 1 "include/linux/gfp.h" 1



# 1 "include/linux/mmzone.h" 1
# 14 "include/linux/mmzone.h"
# 1 "include/linux/init.h" 1
# 139 "include/linux/init.h"
typedef int (*initcall_t)(void);
typedef void (*exitcall_t)(void);

extern initcall_t __con_initcall_start[], __con_initcall_end[];
extern initcall_t __security_initcall_start[], __security_initcall_end[];


extern int do_one_initcall(initcall_t fn);
extern char __attribute__ ((__section__(".init.data"))) boot_command_line[];
extern char *saved_command_line;
extern unsigned int reset_devices;


void setup_arch(char **);
void prepare_namespace(void);

extern void (*late_time_init)(void);
# 221 "include/linux/init.h"
struct obs_kernel_param {
 const char *str;
 int (*setup_func)(char *);
 int early;
};
# 249 "include/linux/init.h"
void __attribute__ ((__section__(".init.text"))) __attribute__((__cold__)) __attribute__((no_instrument_function)) parse_early_param(void);
# 15 "include/linux/mmzone.h" 2


# 1 "include/linux/pageblock-flags.h" 1
# 29 "include/linux/pageblock-flags.h"
enum pageblock_bits {
 PB_migrate,
 PB_migrate_end = PB_migrate + 3 - 1,

 NR_PAGEBLOCK_BITS
};
# 60 "include/linux/pageblock-flags.h"
struct page;


unsigned long get_pageblock_flags_group(struct page *page,
     int start_bitidx, int end_bitidx);
void set_pageblock_flags_group(struct page *page, unsigned long flags,
     int start_bitidx, int end_bitidx);
# 18 "include/linux/mmzone.h" 2
# 1 "include/linux/bounds.h" 1
# 19 "include/linux/mmzone.h" 2
# 49 "include/linux/mmzone.h"
extern int page_group_by_mobility_disabled;

static inline __attribute__((always_inline)) int get_pageblock_migratetype(struct page *page)
{
 if (__builtin_expect(!!(page_group_by_mobility_disabled), 0))
  return 0;

 return get_pageblock_flags_group(page, PB_migrate, PB_migrate_end);
}

struct free_area {
 struct list_head free_list[5];
 unsigned long nr_free;
};

struct pglist_data;
# 81 "include/linux/mmzone.h"
enum zone_stat_item {

 NR_FREE_PAGES,
 NR_LRU_BASE,
 NR_INACTIVE_ANON = NR_LRU_BASE,
 NR_ACTIVE_ANON,
 NR_INACTIVE_FILE,
 NR_ACTIVE_FILE,




 NR_UNEVICTABLE = NR_ACTIVE_FILE,
 NR_MLOCK = NR_ACTIVE_FILE,

 NR_ANON_PAGES,
 NR_FILE_MAPPED,

 NR_FILE_PAGES,
 NR_FILE_DIRTY,
 NR_WRITEBACK,
 NR_SLAB_RECLAIMABLE,
 NR_SLAB_UNRECLAIMABLE,
 NR_PAGETABLE,
 NR_UNSTABLE_NFS,
 NR_BOUNCE,
 NR_VMSCAN_WRITE,

 NR_WRITEBACK_TEMP,
# 118 "include/linux/mmzone.h"
 NR_VM_ZONE_STAT_ITEMS };
# 133 "include/linux/mmzone.h"
enum lru_list {
 LRU_INACTIVE_ANON = 0,
 LRU_ACTIVE_ANON = 0 + 1,
 LRU_INACTIVE_FILE = 0 + 2,
 LRU_ACTIVE_FILE = 0 + 2 + 1,



 LRU_UNEVICTABLE = LRU_ACTIVE_FILE,

 NR_LRU_LISTS
};





static inline __attribute__((always_inline)) int is_file_lru(enum lru_list l)
{
 return (l == LRU_INACTIVE_FILE || l == LRU_ACTIVE_FILE);
}

static inline __attribute__((always_inline)) int is_active_lru(enum lru_list l)
{
 return (l == LRU_ACTIVE_ANON || l == LRU_ACTIVE_FILE);
}

static inline __attribute__((always_inline)) int is_unevictable_lru(enum lru_list l __attribute__ ((unused)))
{



 return 0;

}

struct per_cpu_pages {
 int count;
 int high;
 int batch;
 struct list_head list;
};

struct per_cpu_pageset {
 struct per_cpu_pages pcp;







} ;
# 195 "include/linux/mmzone.h"
enum zone_type {
# 230 "include/linux/mmzone.h"
 ZONE_NORMAL,
# 242 "include/linux/mmzone.h"
 ZONE_MOVABLE,
 __MAX_NR_ZONES
};
# 266 "include/linux/mmzone.h"
struct zone {

 unsigned long pages_min, pages_low, pages_high;
# 277 "include/linux/mmzone.h"
 unsigned long lowmem_reserve[2];
# 288 "include/linux/mmzone.h"
 struct per_cpu_pageset pageset[1];




 spinlock_t lock;




 struct free_area free_area[11];






 unsigned long *pageblock_flags;






 spinlock_t lru_lock;
 struct {
  struct list_head list;
  unsigned long nr_scan;
 } lru[NR_LRU_LISTS];
# 326 "include/linux/mmzone.h"
 unsigned long recent_rotated[2];
 unsigned long recent_scanned[2];

 unsigned long pages_scanned;
 unsigned long flags;


 atomic_long_t vm_stat[NR_VM_ZONE_STAT_ITEMS];
# 348 "include/linux/mmzone.h"
 int prev_priority;





 unsigned int inactive_ratio;



# 384 "include/linux/mmzone.h"
 wait_queue_head_t * wait_table;
 unsigned long wait_table_hash_nr_entries;
 unsigned long wait_table_bits;




 struct pglist_data *zone_pgdat;

 unsigned long zone_start_pfn;
# 405 "include/linux/mmzone.h"
 unsigned long spanned_pages;
 unsigned long present_pages;




 const char *name;
} ;

typedef enum {
 ZONE_ALL_UNRECLAIMABLE,
 ZONE_RECLAIM_LOCKED,
 ZONE_OOM_LOCKED,
} zone_flags_t;

static inline __attribute__((always_inline)) void zone_set_flag(struct zone *zone, zone_flags_t flag)
{
 set_bit(flag, &zone->flags);
}

static inline __attribute__((always_inline)) int zone_test_and_set_flag(struct zone *zone, zone_flags_t flag)
{
 return test_and_set_bit(flag, &zone->flags);
}

static inline __attribute__((always_inline)) void zone_clear_flag(struct zone *zone, zone_flags_t flag)
{
 clear_bit(flag, &zone->flags);
}

static inline __attribute__((always_inline)) int zone_is_all_unreclaimable(const struct zone *zone)
{
 return test_bit(ZONE_ALL_UNRECLAIMABLE, &zone->flags);
}

static inline __attribute__((always_inline)) int zone_is_reclaim_locked(const struct zone *zone)
{
 return test_bit(ZONE_RECLAIM_LOCKED, &zone->flags);
}

static inline __attribute__((always_inline)) int zone_is_oom_locked(const struct zone *zone)
{
 return test_bit(ZONE_OOM_LOCKED, &zone->flags);
}
# 538 "include/linux/mmzone.h"
struct zonelist_cache;






struct zoneref {
 struct zone *zone;
 int zone_idx;
};
# 567 "include/linux/mmzone.h"
struct zonelist {
 struct zonelist_cache *zlcache_ptr;
 struct zoneref _zonerefs[((1 << 0) * 2) + 1];



};


struct node_active_region {
 unsigned long start_pfn;
 unsigned long end_pfn;
 int nid;
};




extern struct page *mem_map;
# 599 "include/linux/mmzone.h"
struct bootmem_data;
typedef struct pglist_data {
 struct zone node_zones[2];
 struct zonelist node_zonelists[1];
 int nr_zones;

 struct page *node_mem_map;




 struct bootmem_data *bdata;
# 621 "include/linux/mmzone.h"
 unsigned long node_start_pfn;
 unsigned long node_present_pages;
 unsigned long node_spanned_pages;

 int node_id;
 wait_queue_head_t kswapd_wait;
 struct task_struct *kswapd;
 int kswapd_max_order;
} pg_data_t;
# 640 "include/linux/mmzone.h"
# 1 "include/linux/memory_hotplug.h" 1



# 1 "include/linux/mmzone.h" 1
# 5 "include/linux/memory_hotplug.h" 2

# 1 "include/linux/notifier.h" 1
# 13 "include/linux/notifier.h"
# 1 "include/linux/mutex.h" 1
# 48 "include/linux/mutex.h"
struct mutex {

 atomic_t count;
 spinlock_t wait_lock;
 struct list_head wait_list;
# 61 "include/linux/mutex.h"
};





struct mutex_waiter {
 struct list_head list;
 struct task_struct *task;




};
# 106 "include/linux/mutex.h"
extern void __mutex_init(struct mutex *lock, const char *name,
    struct lock_class_key *key);







static inline __attribute__((always_inline)) int mutex_is_locked(struct mutex *lock)
{
 return ((&lock->count)->counter) != 1;
}
# 135 "include/linux/mutex.h"
extern void mutex_lock(struct mutex *lock);
extern int __attribute__((warn_unused_result)) mutex_lock_interruptible(struct mutex *lock);
extern int __attribute__((warn_unused_result)) mutex_lock_killable(struct mutex *lock);
# 148 "include/linux/mutex.h"
extern int mutex_trylock(struct mutex *lock);
extern void mutex_unlock(struct mutex *lock);
# 14 "include/linux/notifier.h" 2

# 1 "include/linux/srcu.h" 1
# 30 "include/linux/srcu.h"
struct srcu_struct_array {
 int c[2];
};

struct srcu_struct {
 int completed;
 struct srcu_struct_array *per_cpu_ref;
 struct mutex mutex;
};







int init_srcu_struct(struct srcu_struct *sp);
void cleanup_srcu_struct(struct srcu_struct *sp);
int srcu_read_lock(struct srcu_struct *sp) ;
void srcu_read_unlock(struct srcu_struct *sp, int idx) ;
void synchronize_srcu(struct srcu_struct *sp);
long srcu_batches_completed(struct srcu_struct *sp);
# 16 "include/linux/notifier.h" 2
# 50 "include/linux/notifier.h"
struct notifier_block {
 int (*notifier_call)(struct notifier_block *, unsigned long, void *);
 struct notifier_block *next;
 int priority;
};

struct atomic_notifier_head {
 spinlock_t lock;
 struct notifier_block *head;
};

struct blocking_notifier_head {
 struct rw_semaphore rwsem;
 struct notifier_block *head;
};

struct raw_notifier_head {
 struct notifier_block *head;
};

struct srcu_notifier_head {
 struct mutex mutex;
 struct srcu_struct srcu;
 struct notifier_block *head;
};
# 89 "include/linux/notifier.h"
extern void srcu_init_notifier_head(struct srcu_notifier_head *nh);
# 115 "include/linux/notifier.h"
extern int atomic_notifier_chain_register(struct atomic_notifier_head *nh,
  struct notifier_block *nb);
extern int blocking_notifier_chain_register(struct blocking_notifier_head *nh,
  struct notifier_block *nb);
extern int raw_notifier_chain_register(struct raw_notifier_head *nh,
  struct notifier_block *nb);
extern int srcu_notifier_chain_register(struct srcu_notifier_head *nh,
  struct notifier_block *nb);

extern int blocking_notifier_chain_cond_register(
  struct blocking_notifier_head *nh,
  struct notifier_block *nb);

extern int atomic_notifier_chain_unregister(struct atomic_notifier_head *nh,
  struct notifier_block *nb);
extern int blocking_notifier_chain_unregister(struct blocking_notifier_head *nh,
  struct notifier_block *nb);
extern int raw_notifier_chain_unregister(struct raw_notifier_head *nh,
  struct notifier_block *nb);
extern int srcu_notifier_chain_unregister(struct srcu_notifier_head *nh,
  struct notifier_block *nb);

extern int atomic_notifier_call_chain(struct atomic_notifier_head *nh,
  unsigned long val, void *v);
extern int __atomic_notifier_call_chain(struct atomic_notifier_head *nh,
 unsigned long val, void *v, int nr_to_call, int *nr_calls);
extern int blocking_notifier_call_chain(struct blocking_notifier_head *nh,
  unsigned long val, void *v);
extern int __blocking_notifier_call_chain(struct blocking_notifier_head *nh,
 unsigned long val, void *v, int nr_to_call, int *nr_calls);
extern int raw_notifier_call_chain(struct raw_notifier_head *nh,
  unsigned long val, void *v);
extern int __raw_notifier_call_chain(struct raw_notifier_head *nh,
 unsigned long val, void *v, int nr_to_call, int *nr_calls);
extern int srcu_notifier_call_chain(struct srcu_notifier_head *nh,
  unsigned long val, void *v);
extern int __srcu_notifier_call_chain(struct srcu_notifier_head *nh,
 unsigned long val, void *v, int nr_to_call, int *nr_calls);
# 165 "include/linux/notifier.h"
static inline __attribute__((always_inline)) int notifier_from_errno(int err)
{
 return 0x8000 | (0x0001 - err);
}


static inline __attribute__((always_inline)) int notifier_to_errno(int ret)
{
 ret &= ~0x8000;
 return ret > 0x0001 ? 0x0001 - ret : 0;
}
# 258 "include/linux/notifier.h"
extern struct blocking_notifier_head reboot_notifier_list;
# 7 "include/linux/memory_hotplug.h" 2

struct page;
struct zone;
struct pglist_data;
struct mem_section;
# 165 "include/linux/memory_hotplug.h"
static inline __attribute__((always_inline)) void pgdat_resize_lock(struct pglist_data *p __attribute__ ((unused)), unsigned long *f __attribute__ ((unused))) {}
static inline __attribute__((always_inline)) void pgdat_resize_unlock(struct pglist_data *p __attribute__ ((unused)), unsigned long *f __attribute__ ((unused))) {}
static inline __attribute__((always_inline)) void pgdat_resize_init(struct pglist_data *pgdat __attribute__ ((unused))) {}

static inline __attribute__((always_inline)) unsigned zone_span_seqbegin(struct zone *zone __attribute__ ((unused)))
{
 return 0;
}
static inline __attribute__((always_inline)) int zone_span_seqretry(struct zone *zone __attribute__ ((unused)), unsigned iv __attribute__ ((unused)))
{
 return 0;
}
static inline __attribute__((always_inline)) void zone_span_writelock(struct zone *zone __attribute__ ((unused))) {}
static inline __attribute__((always_inline)) void zone_span_writeunlock(struct zone *zone __attribute__ ((unused))) {}
static inline __attribute__((always_inline)) void zone_seqlock_init(struct zone *zone __attribute__ ((unused))) {}

static inline __attribute__((always_inline)) int mhp_notimplemented(const char *func)
{
 _printk("<4>" "%s() called, with CONFIG_MEMORY_HOTPLUG disabled\n", func);
 dump_stack();
 return -89;
}

static inline __attribute__((always_inline)) void register_page_bootmem_info_node(struct pglist_data *pgdat __attribute__ ((unused)))
{
}







extern int walk_memory_resource(unsigned long start_pfn,
   unsigned long nr_pages, void *arg,
   int (*func)(unsigned long, unsigned long, void *));






static inline __attribute__((always_inline)) int is_mem_section_removable(unsigned long pfn __attribute__ ((unused)),
     unsigned long nr_pages __attribute__ ((unused)))
{
 return 0;
}


extern int add_memory(int nid, u64 start, u64 size);
extern int arch_add_memory(int nid, u64 start, u64 size);
extern int remove_memory(u64 start, u64 size);
extern int sparse_add_one_section(struct zone *zone, unsigned long start_pfn,
        int nr_pages);
extern void sparse_remove_one_section(struct zone *zone, struct mem_section *ms);
extern struct page *sparse_decode_mem_map(unsigned long coded_mem_map,
       unsigned long pnum);
# 641 "include/linux/mmzone.h" 2

void get_zone_counts(unsigned long *active, unsigned long *inactive,
   unsigned long *free);
void build_all_zonelists(void);
void wakeup_kswapd(struct zone *zone, int order);
int zone_watermark_ok(struct zone *z, int order, unsigned long mark,
  int classzone_idx, int alloc_flags);
enum memmap_context {
 MEMMAP_EARLY,
 MEMMAP_HOTPLUG,
};
extern int init_currently_empty_zone(struct zone *zone, unsigned long start_pfn,
         unsigned long size,
         enum memmap_context context);




static inline __attribute__((always_inline)) void memory_present(int nid __attribute__ ((unused)), unsigned long start __attribute__ ((unused)), unsigned long end __attribute__ ((unused))) {}
# 671 "include/linux/mmzone.h"
static inline __attribute__((always_inline)) int populated_zone(struct zone *zone)
{
 return (!!zone->present_pages);
}

extern int movable_zone;

static inline __attribute__((always_inline)) int zone_movable_is_highmem(void)
{



 return 0;

}

static inline __attribute__((always_inline)) int is_highmem_idx(enum zone_type idx __attribute__ ((unused)))
{




 return 0;

}

static inline __attribute__((always_inline)) int is_normal_idx(enum zone_type idx)
{
 return (idx == ZONE_NORMAL);
}







static inline __attribute__((always_inline)) int is_highmem(struct zone *zone __attribute__ ((unused)))
{






 return 0;

}

static inline __attribute__((always_inline)) int is_normal(struct zone *zone)
{
 return zone == zone->zone_pgdat->node_zones + ZONE_NORMAL;
}

static inline __attribute__((always_inline)) int is_dma32(struct zone *zone __attribute__ ((unused)))
{



 return 0;

}

static inline __attribute__((always_inline)) int is_dma(struct zone *zone __attribute__ ((unused)))
{



 return 0;

}


struct ctl_table;
struct file;
int min_free_kbytes_sysctl_handler(struct ctl_table *, int, struct file *,
     void *, size_t *, loff_t *);
extern int sysctl_lowmem_reserve_ratio[2 -1];
int lowmem_reserve_ratio_sysctl_handler(struct ctl_table *, int, struct file *,
     void *, size_t *, loff_t *);
int percpu_pagelist_fraction_sysctl_handler(struct ctl_table *, int, struct file *,
     void *, size_t *, loff_t *);
int sysctl_min_unmapped_ratio_sysctl_handler(struct ctl_table *, int,
   struct file *, void *, size_t *, loff_t *);
int sysctl_min_slab_ratio_sysctl_handler(struct ctl_table *, int,
   struct file *, void *, size_t *, loff_t *);

extern int numa_zonelist_order_handler(struct ctl_table *, int,
   struct file *, void *, size_t *, loff_t *);
extern char numa_zonelist_order[];


# 1 "include/linux/topology.h" 1
# 34 "include/linux/topology.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/topology.h" 1
# 11 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/topology.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/topology.h" 1
# 1 "include/asm-generic/topology.h" 1
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/mach-generic/topology.h" 2
# 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/topology.h" 2
# 35 "include/linux/topology.h" 2
# 52 "include/linux/topology.h"
void arch_update_cpu_topology(void);
# 764 "include/linux/mmzone.h" 2







extern struct pglist_data contig_page_data;
# 781 "include/linux/mmzone.h"
extern struct pglist_data *first_online_pgdat(void);
extern struct pglist_data *next_online_pgdat(struct pglist_data *pgdat);
extern struct zone *next_zone(struct zone *zone);
# 805 "include/linux/mmzone.h"
static inline __attribute__((always_inline)) struct zone *zonelist_zone(struct zoneref *zoneref)
{
 return zoneref->zone;
}

static inline __attribute__((always_inline)) int zonelist_zone_idx(struct zoneref *zoneref)
{
 return zoneref->zone_idx;
}

static inline __attribute__((always_inline)) int zonelist_node_idx(struct zoneref *zoneref __attribute__ ((unused)))
{




 return 0;

}
# 838 "include/linux/mmzone.h"
struct zoneref *next_zones_zonelist(struct zoneref *z,
     enum zone_type highest_zoneidx,
     nodemask_t *nodes,
     struct zone **zone);
# 855 "include/linux/mmzone.h"
static inline __attribute__((always_inline)) struct zoneref *first_zones_zonelist(struct zonelist *zonelist,
     enum zone_type highest_zoneidx,
     nodemask_t *nodes,
     struct zone **zone)
{
 return next_zones_zonelist(zonelist->_zonerefs, highest_zoneidx, nodes,
        zone);
}
# 1079 "include/linux/mmzone.h"
void memory_present(int nid, unsigned long start, unsigned long end);
unsigned long __attribute__ ((__section__(".init.text"))) __attribute__((__cold__)) __attribute__((no_instrument_function)) node_memmap_size_bytes(int, unsigned long, unsigned long);
# 5 "include/linux/gfp.h" 2



struct vm_area_struct;
# 108 "include/linux/gfp.h"
static inline __attribute__((always_inline)) int allocflags_to_migratetype(gfp_t gfp_flags)
{
 ({ int __ret_warn_on = !!((gfp_flags & ((( gfp_t)0x80000u)|(( gfp_t)0x100000u))) == ((( gfp_t)0x80000u)|(( gfp_t)0x100000u))); if (__builtin_expect(!!(__ret_warn_on), 0)) warn_on_slowpath("include/linux/gfp.h", 110); __builtin_expect(!!(__ret_warn_on), 0); });

 if (__builtin_expect(!!(page_group_by_mobility_disabled), 0))
  return 0;


 return (((gfp_flags & (( gfp_t)0x100000u)) != 0) << 1) |
  ((gfp_flags & (( gfp_t)0x80000u)) != 0);
}

static inline __attribute__((always_inline)) enum zone_type gfp_zone(gfp_t flags)
{
# 130 "include/linux/gfp.h"
 if ((flags & ((( gfp_t)0x02u) | (( gfp_t)0x100000u))) ==
   ((( gfp_t)0x02u) | (( gfp_t)0x100000u)))
  return ZONE_MOVABLE;




 return ZONE_NORMAL;
}
# 147 "include/linux/gfp.h"
static inline __attribute__((always_inline)) int gfp_zonelist(gfp_t flags)
{
 if (0 && __builtin_expect(!!(flags & (( gfp_t)0x40000u)), 0))
  return 1;

 return 0;
}
# 164 "include/linux/gfp.h"
static inline __attribute__((always_inline)) struct zonelist *node_zonelist(int nid __attribute__ ((unused)), gfp_t flags)
{
 return (&contig_page_data)->node_zonelists + gfp_zonelist(flags);
}


static inline __attribute__((always_inline)) void arch_free_page(struct page *page __attribute__ ((unused)), int order __attribute__ ((unused))) { }


static inline __attribute__((always_inline)) void arch_alloc_page(struct page *page __attribute__ ((unused)), int order __attribute__ ((unused))) { }


struct page *
__alloc_pages_internal(gfp_t gfp_mask, unsigned int order,
         struct zonelist *zonelist, nodemask_t *nodemask);

static inline __attribute__((always_inline)) struct page *
__alloc_pages(gfp_t gfp_mask, unsigned int order,
  struct zonelist *zonelist)
{
 return __alloc_pages_internal(gfp_mask, order, zonelist, ((void *)0));
}

static inline __attribute__((always_inline)) struct page *
__alloc_pages_nodemask(gfp_t gfp_mask, unsigned int order,
  struct zonelist *zonelist, nodemask_t *nodemask)
{
 return __alloc_pages_internal(gfp_mask, order, zonelist, nodemask);
}


static inline __attribute__((always_inline)) struct page *alloc_pages_node(int nid, gfp_t gfp_mask,
      unsigned int order)
{
 if (__builtin_expect(!!(order >= 11), 0))
  return ((void *)0);


 if (nid < 0)
  nid = (((void)(0),0));

 return __alloc_pages(gfp_mask, order, node_zonelist(nid, gfp_mask));
}
# 228 "include/linux/gfp.h"
extern unsigned long __get_free_pages(gfp_t gfp_mask, unsigned int order);
extern unsigned long get_zeroed_page(gfp_t gfp_mask);

void *alloc_pages_exact(size_t size, gfp_t gfp_mask);
void free_pages_exact(void *virt, size_t size);







extern void __free_pages(struct page *page, unsigned int order);
extern void free_pages(unsigned long addr, unsigned int order);
extern void free_hot_page(struct page *page);
extern void free_cold_page(struct page *page);




void page_alloc_init(void);
void drain_zone_pages(struct zone *zone, struct per_cpu_pages *pcp);
void drain_all_pages(void);
void drain_local_pages(void *dummy);
# 13 "include/linux/slab.h" 2
# 84 "include/linux/slab.h"
void __attribute__ ((__section__(".init.text"))) __attribute__((__cold__)) __attribute__((no_instrument_function)) kmem_cache_init(void);
int slab_is_available(void);

struct kmem_cache *kmem_cache_create(const char *, size_t, size_t,
   unsigned long,
   void (*)(void *));
void kmem_cache_destroy(struct kmem_cache *);
int kmem_cache_shrink(struct kmem_cache *);
void kmem_cache_free(struct kmem_cache *, void *);
unsigned int kmem_cache_size(struct kmem_cache *);
const char *kmem_cache_name(struct kmem_cache *);
int kmem_ptr_validate(struct kmem_cache *cachep, const void *ptr);
# 127 "include/linux/slab.h"
void * __attribute__((warn_unused_result)) __krealloc(const void *, size_t, gfp_t);
void * __attribute__((warn_unused_result)) krealloc(const void *, size_t, gfp_t);
void kfree(const void *);
size_t ksize(const void *);
# 156 "include/linux/slab.h"
# 1 "include/linux/slab_def.h" 1
# 19 "include/linux/slab_def.h"
struct cache_sizes {
 size_t cs_size;
 struct kmem_cache *cs_cachep;



};
extern struct cache_sizes malloc_sizes[];

void *kmem_cache_alloc(struct kmem_cache *, gfp_t);
void *__kmalloc(size_t size, gfp_t flags);

static inline __attribute__((always_inline)) void *kmalloc(size_t size, gfp_t flags)
{
 if (__builtin_constant_p(size)) {
  int i = 0;

  if (!size)
   return ((void *)16);






# 1 "include/linux/kmalloc_sizes.h" 1

 if (size <= 32) goto found; else i++;

 if (size <= 64) goto found; else i++;

 if (size <= 96) goto found; else i++;

 if (size <= 128) goto found; else i++;

 if (size <= 192) goto found; else i++;

 if (size <= 256) goto found; else i++;
 if (size <= 512) goto found; else i++;
 if (size <= 1024) goto found; else i++;
 if (size <= 2048) goto found; else i++;
 if (size <= 4096) goto found; else i++;
 if (size <= 8192) goto found; else i++;
 if (size <= 16384) goto found; else i++;
 if (size <= 32768) goto found; else i++;
 if (size <= 65536) goto found; else i++;
 if (size <= 131072) goto found; else i++;

 if (size <= 262144) goto found; else i++;


 if (size <= 524288) goto found; else i++;


 if (size <= 1048576) goto found; else i++;


 if (size <= 2097152) goto found; else i++;


 if (size <= 4194304) goto found; else i++;
# 45 "include/linux/slab_def.h" 2

  return ((void *)0);
found:





  return kmem_cache_alloc(malloc_sizes[i].cs_cachep, flags);
 }
 return __kmalloc(size, flags);
}
# 157 "include/linux/slab.h" 2
# 210 "include/linux/slab.h"
static inline __attribute__((always_inline)) void *kcalloc(size_t n, size_t size, gfp_t flags)
{
 if (size != 0 && n > (~0UL) / size)
  return ((void *)0);
 return __kmalloc(n * size, flags | (( gfp_t)0x8000u));
}
# 228 "include/linux/slab.h"
static inline __attribute__((always_inline)) void *kmalloc_node(size_t size, gfp_t flags, int node __attribute__ ((unused)))
{
 return kmalloc(size, flags);
}

static inline __attribute__((always_inline)) void *__kmalloc_node(size_t size, gfp_t flags, int node __attribute__ ((unused)))
{
 return __kmalloc(size, flags);
}

void *kmem_cache_alloc(struct kmem_cache *, gfp_t);

static inline __attribute__((always_inline)) void *kmem_cache_alloc_node(struct kmem_cache *cachep,
     gfp_t flags, int node __attribute__ ((unused)))
{
 return kmem_cache_alloc(cachep, flags);
}
# 293 "include/linux/slab.h"
static inline __attribute__((always_inline)) void *kmem_cache_zalloc(struct kmem_cache *k, gfp_t flags)
{
 return kmem_cache_alloc(k, flags | (( gfp_t)0x8000u));
}






static inline __attribute__((always_inline)) void *kzalloc(size_t size, gfp_t flags)
{
 return kmalloc(size, flags | (( gfp_t)0x8000u));
}







static inline __attribute__((always_inline)) void *kzalloc_node(size_t size, gfp_t flags, int node)
{
 return kmalloc_node(size, flags | (( gfp_t)0x8000u), node);
}
# 6 "include/linux/percpu.h" 2



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/percpu.h" 1



# 1 "include/asm-generic/percpu.h" 1
# 5 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/percpu.h" 2
# 10 "include/linux/percpu.h" 2
# 91 "include/linux/percpu.h"
static inline __attribute__((always_inline)) __attribute__((always_inline)) void *__percpu_alloc_mask(size_t size, gfp_t gfp, cpumask_t *mask __attribute__ ((unused)))
{
 return kzalloc(size, gfp);
}

static inline __attribute__((always_inline)) void percpu_free(void *__pdata)
{
 kfree(__pdata);
}
# 40 "include/linux/rcupdate.h" 2
# 50 "include/linux/rcupdate.h"
struct rcu_head {
 struct rcu_head *next;
 void (*func)(struct rcu_head *head);
};


# 1 "include/linux/rcuclassic.h" 1
# 49 "include/linux/rcuclassic.h"
struct rcu_ctrlblk {
 long cur;
 long completed;
 long pending;






 int signaled;

 spinlock_t lock ;
 cpumask_t cpumask;

} ;


static inline __attribute__((always_inline)) int rcu_batch_before(long a, long b)
{
 return (a - b) < 0;
}


static inline __attribute__((always_inline)) int rcu_batch_after(long a, long b)
{
 return (a - b) > 0;
}


struct rcu_data {

 long quiescbatch;
 int passed_quiesc;
 int qs_pending;
# 100 "include/linux/rcuclassic.h"
 long batch;
 struct rcu_head *nxtlist;
 struct rcu_head **nxttail[3];
 long qlen;
 struct rcu_head *donelist;
 struct rcu_head **donetail;
 long blimit;
 int cpu;
 struct rcu_head barrier;
};

extern __typeof__(struct rcu_data) per_cpu__rcu_data;
extern __typeof__(struct rcu_data) per_cpu__rcu_bh_data;







static inline __attribute__((always_inline)) void rcu_qsctr_inc(int cpu)
{
 struct rcu_data *rdp = &(*((void)(cpu), &per_cpu__rcu_data));
 rdp->passed_quiesc = 1;
}
static inline __attribute__((always_inline)) void rcu_bh_qsctr_inc(int cpu)
{
 struct rcu_data *rdp = &(*((void)(cpu), &per_cpu__rcu_bh_data));
 rdp->passed_quiesc = 1;
}

extern int rcu_pending(int cpu);
extern int rcu_needs_cpu(int cpu);
# 173 "include/linux/rcuclassic.h"
extern void __rcu_init(void);

extern void rcu_check_callbacks(int cpu, int user);
extern void rcu_restart_cpu(int cpu);

extern long rcu_batches_completed(void);
extern long rcu_batches_completed_bh(void);
# 57 "include/linux/rcupdate.h" 2
# 194 "include/linux/rcupdate.h"
struct rcu_synchronize {
 struct rcu_head head;
 struct completion completion;
};

extern void wakeme_after_rcu(struct rcu_head *head);
# 242 "include/linux/rcupdate.h"
extern void call_rcu(struct rcu_head *head,
         void (*func)(struct rcu_head *head));
# 263 "include/linux/rcupdate.h"
extern void call_rcu_bh(struct rcu_head *head,
   void (*func)(struct rcu_head *head));


extern void synchronize_rcu(void);
extern void rcu_barrier(void);
extern void rcu_barrier_bh(void);
extern void rcu_barrier_sched(void);


extern void rcu_init(void);
extern int rcu_needs_cpu(int cpu);
# 82 "include/linux/sem.h" 2

struct task_struct;


struct sem {
 int semval;
 int sempid;
};


struct sem_array {
 struct kern_ipc_perm sem_perm;
 time_t sem_otime;
 time_t sem_ctime;
 struct sem *sem_base;
 struct list_head sem_pending;
 struct list_head list_id;
 unsigned long sem_nsems;
};


struct sem_queue {
 struct list_head list;
 struct task_struct *sleeper;
 struct sem_undo *undo;
 int pid;
 int status;
 struct sembuf *sops;
 int nsops;
 int alter;
};




struct sem_undo {
 struct list_head list_proc;

 struct rcu_head rcu;
 struct sem_undo_list *ulp;
 struct list_head list_id;
 int semid;
 short * semadj;
};




struct sem_undo_list {
 atomic_t refcnt;
 spinlock_t lock;
 struct list_head list_proc;
};

struct sysv_sem {
 struct sem_undo_list *undo_list;
};



extern int copy_semundo(unsigned long clone_flags, struct task_struct *tsk);
extern void exit_sem(struct task_struct *tsk);
# 70 "include/linux/sched.h" 2
# 1 "include/linux/signal.h" 1



# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/signal.h" 1
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/signal.h"
typedef struct {
 unsigned long sig[(128 / (sizeof(unsigned long) * 8))];
} sigset_t;

typedef unsigned long old_sigset_t;
# 112 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/signal.h"
# 1 "include/asm-generic/signal.h" 1
# 17 "include/asm-generic/signal.h"
typedef void __signalfn_t(int);
typedef __signalfn_t *__sighandler_t;

typedef void __restorefn_t(void);
typedef __restorefn_t *__sigrestore_t;
# 113 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/signal.h" 2

struct sigaction {
 unsigned int sa_flags;
 __sighandler_t sa_handler;
 sigset_t sa_mask;
};

struct k_sigaction {
 struct sigaction sa;
};


typedef struct sigaltstack {
 void *ss_sp;
 size_t ss_size;
 int ss_flags;
} stack_t;


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sigcontext.h" 1
# 20 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sigcontext.h"
struct sigcontext {
 unsigned int sc_regmask;
 unsigned int sc_status;
 unsigned long long sc_pc;
 unsigned long long sc_regs[32];
 unsigned long long sc_fpregs[32];
 unsigned int sc_acx;
 unsigned int sc_fpc_csr;
 unsigned int sc_fpc_eir;
 unsigned int sc_used_math;
 unsigned int sc_dsp;
 unsigned long long sc_mdhi;
 unsigned long long sc_mdlo;
 unsigned long sc_hi1;
 unsigned long sc_lo1;
 unsigned long sc_hi2;
 unsigned long sc_lo2;
 unsigned long sc_hi3;
 unsigned long sc_lo3;
};
# 133 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/signal.h" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/siginfo.h" 1
# 23 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/siginfo.h"
struct siginfo;
# 35 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/siginfo.h"
# 1 "include/asm-generic/siginfo.h" 1






typedef union sigval {
 int sival_int;
 void *sival_ptr;
} sigval_t;
# 253 "include/asm-generic/siginfo.h"
typedef struct sigevent {
 sigval_t sigev_value;
 int sigev_signo;
 int sigev_notify;
 union {
  int _pad[((64 - (sizeof(long) + 2*sizeof(int))) / sizeof(int))];
   int _tid;

  struct {
   void (*_function)(sigval_t);
   void *_attribute;
  } _sigev_thread;
 } _sigev_un;
} sigevent_t;







struct siginfo;
void do_schedule_next_timer(struct siginfo *info);
# 292 "include/asm-generic/siginfo.h"
extern int copy_siginfo_to_user(struct siginfo *to, struct siginfo *from);
# 36 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/siginfo.h" 2

typedef struct siginfo {
 int si_signo;
 int si_code;
 int si_errno;
 int __pad0[128 / sizeof(int) - ((128 - (3 * sizeof(int))) / sizeof(int)) - 3];

 union {
  int _pad[((128 - (3 * sizeof(int))) / sizeof(int))];


  struct {
   pid_t _pid;
   uid_t _uid;
  } _kill;


  struct {
   timer_t _tid;
   int _overrun;
   char _pad[sizeof( uid_t) - sizeof(int)];
   sigval_t _sigval;
   int _sys_private;
  } _timer;


  struct {
   pid_t _pid;
   uid_t _uid;
   sigval_t _sigval;
  } _rt;


  struct {
   pid_t _pid;
   uid_t _uid;
   int _status;
   clock_t _utime;
   clock_t _stime;
  } _sigchld;


  struct {
   pid_t _pid;
   clock_t _utime;
   int _status;
   clock_t _stime;
  } _irix_sigchld;


  struct {
   void *_addr;



  } _sigfault;


  struct {
   long _band;
   int _fd;
  } _sigpoll;
 } _sifields;
} siginfo_t;
# 119 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/siginfo.h"
static inline __attribute__((always_inline)) void copy_siginfo(struct siginfo *to, struct siginfo *from)
{
 if (from->si_code < 0)
  memcpy(to, from, sizeof(*to));
 else

  memcpy(to, from, 3*sizeof(int) + sizeof(from->_sifields._sigchld));
}
# 134 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/signal.h" 2
# 5 "include/linux/signal.h" 2
# 14 "include/linux/signal.h"
struct sigqueue {
 struct list_head list;
 int flags;
 siginfo_t info;
 struct user_struct *user;
};




struct sigpending {
 struct list_head list;
 sigset_t signal;
};
# 38 "include/linux/signal.h"
static inline __attribute__((always_inline)) void sigaddset(sigset_t *set, int _sig)
{
 unsigned long sig = _sig - 1;
 if ((128 / (sizeof(unsigned long) * 8)) == 1)
  set->sig[0] |= 1UL << sig;
 else
  set->sig[sig / (sizeof(unsigned long) * 8)] |= 1UL << (sig % (sizeof(unsigned long) * 8));
}

static inline __attribute__((always_inline)) void sigdelset(sigset_t *set, int _sig)
{
 unsigned long sig = _sig - 1;
 if ((128 / (sizeof(unsigned long) * 8)) == 1)
  set->sig[0] &= ~(1UL << sig);
 else
  set->sig[sig / (sizeof(unsigned long) * 8)] &= ~(1UL << (sig % (sizeof(unsigned long) * 8)));
}

static inline __attribute__((always_inline)) int sigismember(sigset_t *set, int _sig)
{
 unsigned long sig = _sig - 1;
 if ((128 / (sizeof(unsigned long) * 8)) == 1)
  return 1 & (set->sig[0] >> sig);
 else
  return 1 & (set->sig[sig / (sizeof(unsigned long) * 8)] >> (sig % (sizeof(unsigned long) * 8)));
}

static inline __attribute__((always_inline)) int sigfindinword(unsigned long word)
{
 return __ffs(~(~word));
}



static inline __attribute__((always_inline)) int sigisemptyset(sigset_t *set)
{
 extern void _NSIG_WORDS_is_unsupported_size(void);
 switch ((128 / (sizeof(unsigned long) * 8))) {
 case 4:
  return (set->sig[3] | set->sig[2] |
   set->sig[1] | set->sig[0]) == 0;
 case 2:
  return (set->sig[1] | set->sig[0]) == 0;
 case 1:
  return set->sig[0] == 0;
 default:
  _NSIG_WORDS_is_unsupported_size();
  return 0;
 }
}
# 119 "include/linux/signal.h"
static inline __attribute__((always_inline)) void sigorsets(sigset_t *r, const sigset_t *a, const sigset_t *b) { extern void _NSIG_WORDS_is_unsupported_size(void); unsigned long a0, a1, a2, a3, b0, b1, b2, b3; switch ((128 / (sizeof(unsigned long) * 8))) { case 4: a3 = a->sig[3]; a2 = a->sig[2]; b3 = b->sig[3]; b2 = b->sig[2]; r->sig[3] = ((a3) | (b3)); r->sig[2] = ((a2) | (b2)); case 2: a1 = a->sig[1]; b1 = b->sig[1]; r->sig[1] = ((a1) | (b1)); case 1: a0 = a->sig[0]; b0 = b->sig[0]; r->sig[0] = ((a0) | (b0)); break; default: _NSIG_WORDS_is_unsupported_size(); } }


static inline __attribute__((always_inline)) void sigandsets(sigset_t *r, const sigset_t *a, const sigset_t *b) { extern void _NSIG_WORDS_is_unsupported_size(void); unsigned long a0, a1, a2, a3, b0, b1, b2, b3; switch ((128 / (sizeof(unsigned long) * 8))) { case 4: a3 = a->sig[3]; a2 = a->sig[2]; b3 = b->sig[3]; b2 = b->sig[2]; r->sig[3] = ((a3) & (b3)); r->sig[2] = ((a2) & (b2)); case 2: a1 = a->sig[1]; b1 = b->sig[1]; r->sig[1] = ((a1) & (b1)); case 1: a0 = a->sig[0]; b0 = b->sig[0]; r->sig[0] = ((a0) & (b0)); break; default: _NSIG_WORDS_is_unsupported_size(); } }


static inline __attribute__((always_inline)) void signandsets(sigset_t *r, const sigset_t *a, const sigset_t *b) { extern void _NSIG_WORDS_is_unsupported_size(void); unsigned long a0, a1, a2, a3, b0, b1, b2, b3; switch ((128 / (sizeof(unsigned long) * 8))) { case 4: a3 = a->sig[3]; a2 = a->sig[2]; b3 = b->sig[3]; b2 = b->sig[2]; r->sig[3] = ((a3) & ~(b3)); r->sig[2] = ((a2) & ~(b2)); case 2: a1 = a->sig[1]; b1 = b->sig[1]; r->sig[1] = ((a1) & ~(b1)); case 1: a0 = a->sig[0]; b0 = b->sig[0]; r->sig[0] = ((a0) & ~(b0)); break; default: _NSIG_WORDS_is_unsupported_size(); } }
# 149 "include/linux/signal.h"
static inline __attribute__((always_inline)) void signotset(sigset_t *set) { extern void _NSIG_WORDS_is_unsupported_size(void); switch ((128 / (sizeof(unsigned long) * 8))) { case 4: set->sig[3] = (~(set->sig[3])); set->sig[2] = (~(set->sig[2])); case 2: set->sig[1] = (~(set->sig[1])); case 1: set->sig[0] = (~(set->sig[0])); break; default: _NSIG_WORDS_is_unsupported_size(); } }




static inline __attribute__((always_inline)) void sigemptyset(sigset_t *set)
{
 switch ((128 / (sizeof(unsigned long) * 8))) {
 default:
  memset(set, 0, sizeof(sigset_t));
  break;
 case 2: set->sig[1] = 0;
 case 1: set->sig[0] = 0;
  break;
 }
}

static inline __attribute__((always_inline)) void sigfillset(sigset_t *set)
{
 switch ((128 / (sizeof(unsigned long) * 8))) {
 default:
  memset(set, -1, sizeof(sigset_t));
  break;
 case 2: set->sig[1] = -1;
 case 1: set->sig[0] = -1;
  break;
 }
}



static inline __attribute__((always_inline)) void sigaddsetmask(sigset_t *set, unsigned long mask)
{
 set->sig[0] |= mask;
}

static inline __attribute__((always_inline)) void sigdelsetmask(sigset_t *set, unsigned long mask)
{
 set->sig[0] &= ~mask;
}

static inline __attribute__((always_inline)) int sigtestsetmask(sigset_t *set, unsigned long mask)
{
 return (set->sig[0] & mask) != 0;
}

static inline __attribute__((always_inline)) void siginitset(sigset_t *set, unsigned long mask)
{
 set->sig[0] = mask;
 switch ((128 / (sizeof(unsigned long) * 8))) {
 default:
  memset(&set->sig[1], 0, sizeof(long)*((128 / (sizeof(unsigned long) * 8))-1));
  break;
 case 2: set->sig[1] = 0;
 case 1: ;
 }
}

static inline __attribute__((always_inline)) void siginitsetinv(sigset_t *set, unsigned long mask)
{
 set->sig[0] = ~mask;
 switch ((128 / (sizeof(unsigned long) * 8))) {
 default:
  memset(&set->sig[1], -1, sizeof(long)*((128 / (sizeof(unsigned long) * 8))-1));
  break;
 case 2: set->sig[1] = -1;
 case 1: ;
 }
}



static inline __attribute__((always_inline)) void init_sigpending(struct sigpending *sig)
{
 sigemptyset(&sig->signal);
 INIT_LIST_HEAD(&sig->list);
}

extern void flush_sigqueue(struct sigpending *queue);


static inline __attribute__((always_inline)) int valid_signal(unsigned long sig)
{
 return sig <= 128 ? 1 : 0;
}

extern int next_signal(struct sigpending *pending, sigset_t *mask);
extern int group_send_sig_info(int sig, struct siginfo *info, struct task_struct *p);
extern int __group_send_sig_info(int, struct siginfo *, struct task_struct *);
extern long do_sigpending(void *, unsigned long);
extern int sigprocmask(int, sigset_t *, sigset_t *);
extern int show_unhandled_signals;

struct pt_regs;
extern int get_signal_to_deliver(siginfo_t *info, struct k_sigaction *return_ka, struct pt_regs *regs, void *cookie);
extern void exit_signals(struct task_struct *tsk);

extern struct kmem_cache *sighand_cachep;

int unhandled_signal(struct task_struct *tsk, int sig);
# 373 "include/linux/signal.h"
void signals_init(void);
# 71 "include/linux/sched.h" 2
# 1 "include/linux/fs_struct.h" 1



# 1 "include/linux/path.h" 1



struct dentry;
struct vfsmount;

struct path {
 struct vfsmount *mnt;
 struct dentry *dentry;
};

extern void path_get(struct path *);
extern void path_put(struct path *);
# 5 "include/linux/fs_struct.h" 2

struct fs_struct {
 atomic_t count;
 rwlock_t lock;
 int umask;
 struct path root, pwd;
};







extern struct kmem_cache *fs_cachep;

extern void exit_fs(struct task_struct *);
extern void set_fs_root(struct fs_struct *, struct path *);
extern void set_fs_pwd(struct fs_struct *, struct path *);
extern struct fs_struct *copy_fs_struct(struct fs_struct *);
extern void put_fs_struct(struct fs_struct *);
# 72 "include/linux/sched.h" 2


# 1 "include/linux/pid.h" 1





enum pid_type
{
 PIDTYPE_PID,
 PIDTYPE_PGID,
 PIDTYPE_SID,
 PIDTYPE_MAX
};
# 50 "include/linux/pid.h"
struct upid {

 int nr;
 struct pid_namespace *ns;
 struct hlist_node pid_chain;
};

struct pid
{
 atomic_t count;
 unsigned int level;

 struct hlist_head tasks[PIDTYPE_MAX];
 struct rcu_head rcu;
 struct upid numbers[1];
};

extern struct pid init_struct_pid;

struct pid_link
{
 struct hlist_node node;
 struct pid *pid;
};

static inline __attribute__((always_inline)) struct pid *get_pid(struct pid *pid)
{
 if (pid)
  atomic_add(1, (&pid->count));
 return pid;
}

extern void put_pid(struct pid *pid);
extern struct task_struct *pid_task(struct pid *pid, enum pid_type);
extern struct task_struct *get_pid_task(struct pid *pid, enum pid_type);

extern struct pid *get_task_pid(struct task_struct *task, enum pid_type type);





extern void attach_pid(struct task_struct *task, enum pid_type type,
   struct pid *pid);
extern void detach_pid(struct task_struct *task, enum pid_type);
extern void change_pid(struct task_struct *task, enum pid_type,
   struct pid *pid);
extern void transfer_pid(struct task_struct *old, struct task_struct *new,
    enum pid_type);

struct pid_namespace;
extern struct pid_namespace init_pid_ns;
# 112 "include/linux/pid.h"
extern struct pid *find_pid_ns(int nr, struct pid_namespace *ns);
extern struct pid *find_vpid(int nr);




extern struct pid *find_get_pid(int nr);
extern struct pid *find_ge_pid(int nr, struct pid_namespace *);
int next_pidmap(struct pid_namespace *pid_ns, int last);

extern struct pid *alloc_pid(struct pid_namespace *ns);
extern void free_pid(struct pid *pid);
# 135 "include/linux/pid.h"
static inline __attribute__((always_inline)) struct pid_namespace *ns_of_pid(struct pid *pid)
{
 struct pid_namespace *ns = ((void *)0);
 if (pid)
  ns = pid->numbers[pid->level].ns;
 return ns;
}
# 154 "include/linux/pid.h"
static inline __attribute__((always_inline)) pid_t pid_nr(struct pid *pid)
{
 pid_t nr = 0;
 if (pid)
  nr = pid->numbers[0].nr;
 return nr;
}

pid_t pid_nr_ns(struct pid *pid, struct pid_namespace *ns);
pid_t pid_vnr(struct pid *pid);
# 75 "include/linux/sched.h" 2


# 1 "include/linux/proportions.h" 1
# 12 "include/linux/proportions.h"
# 1 "include/linux/percpu_counter.h" 1
# 78 "include/linux/percpu_counter.h"
struct percpu_counter {
 s64 count;
};

static inline __attribute__((always_inline)) int percpu_counter_init(struct percpu_counter *fbc, s64 amount)
{
 fbc->count = amount;
 return 0;
}



static inline __attribute__((always_inline)) void percpu_counter_destroy(struct percpu_counter *fbc __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void percpu_counter_set(struct percpu_counter *fbc, s64 amount)
{
 fbc->count = amount;
}




static inline __attribute__((always_inline)) void
percpu_counter_add(struct percpu_counter *fbc, s64 amount)
{
 do { } while (0);
 fbc->count += amount;
 do { } while (0);
}

static inline __attribute__((always_inline)) s64 percpu_counter_read(struct percpu_counter *fbc)
{
 return fbc->count;
}

static inline __attribute__((always_inline)) s64 percpu_counter_read_positive(struct percpu_counter *fbc)
{
 return fbc->count;
}

static inline __attribute__((always_inline)) s64 percpu_counter_sum_positive(struct percpu_counter *fbc)
{
 return percpu_counter_read_positive(fbc);
}

static inline __attribute__((always_inline)) s64 percpu_counter_sum(struct percpu_counter *fbc)
{
 return percpu_counter_read(fbc);
}



static inline __attribute__((always_inline)) void percpu_counter_inc(struct percpu_counter *fbc)
{
 percpu_counter_add(fbc, 1);
}

static inline __attribute__((always_inline)) void percpu_counter_dec(struct percpu_counter *fbc)
{
 percpu_counter_add(fbc, -1);
}

static inline __attribute__((always_inline)) void percpu_counter_sub(struct percpu_counter *fbc, s64 amount)
{
 percpu_counter_add(fbc, -amount);
}
# 13 "include/linux/proportions.h" 2



struct prop_global {





 int shift;






 struct percpu_counter events;
};






struct prop_descriptor {
 int index;
 struct prop_global pg[2];
 struct mutex mutex;
};

int prop_descriptor_init(struct prop_descriptor *pd, int shift);
void prop_change_shift(struct prop_descriptor *pd, int new_shift);





struct prop_local_percpu {



 struct percpu_counter events;




 int shift;
 unsigned long period;
 spinlock_t lock;
};

int prop_local_init_percpu(struct prop_local_percpu *pl);
void prop_local_destroy_percpu(struct prop_local_percpu *pl);
void __prop_inc_percpu(struct prop_descriptor *pd, struct prop_local_percpu *pl);
void prop_fraction_percpu(struct prop_descriptor *pd, struct prop_local_percpu *pl,
  long *numerator, long *denominator);

static inline __attribute__((always_inline))
void prop_inc_percpu(struct prop_descriptor *pd, struct prop_local_percpu *pl)
{
 unsigned long flags;

 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory"); do { } while (0); } while (0);
 __prop_inc_percpu(pd, pl);
 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(flags)) { raw_local_irq_restore(flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(flags); } } while (0);
}
# 89 "include/linux/proportions.h"
void __prop_inc_percpu_max(struct prop_descriptor *pd,
      struct prop_local_percpu *pl, long frac);






struct prop_local_single {



 unsigned long events;





 unsigned long period;
 int shift;
 spinlock_t lock;
};





int prop_local_init_single(struct prop_local_single *pl);
void prop_local_destroy_single(struct prop_local_single *pl);
void __prop_inc_single(struct prop_descriptor *pd, struct prop_local_single *pl);
void prop_fraction_single(struct prop_descriptor *pd, struct prop_local_single *pl,
  long *numerator, long *denominator);

static inline __attribute__((always_inline))
void prop_inc_single(struct prop_descriptor *pd, struct prop_local_single *pl)
{
 unsigned long flags;

 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory"); do { } while (0); } while (0);
 __prop_inc_single(pd, pl);
 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(flags)) { raw_local_irq_restore(flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(flags); } } while (0);
}
# 78 "include/linux/sched.h" 2
# 1 "include/linux/seccomp.h" 1
# 24 "include/linux/seccomp.h"
typedef struct { } seccomp_t;



static inline __attribute__((always_inline)) long prctl_get_seccomp(void)
{
 return -22;
}

static inline __attribute__((always_inline)) long prctl_set_seccomp(unsigned long arg2 __attribute__ ((unused)))
{
 return -22;
}
# 79 "include/linux/sched.h" 2

# 1 "include/linux/rtmutex.h" 1
# 16 "include/linux/rtmutex.h"
# 1 "include/linux/plist.h" 1
# 80 "include/linux/plist.h"
struct plist_head {
 struct list_head prio_list;
 struct list_head node_list;



};

struct plist_node {
 int prio;
 struct plist_head plist;
};
# 127 "include/linux/plist.h"
static inline __attribute__((always_inline)) void
plist_head_init(struct plist_head *head, spinlock_t *lock __attribute__ ((unused)))
{
 INIT_LIST_HEAD(&head->prio_list);
 INIT_LIST_HEAD(&head->node_list);



}






static inline __attribute__((always_inline)) void plist_node_init(struct plist_node *node, int prio)
{
 node->prio = prio;
 plist_head_init(&node->plist, ((void *)0));
}

extern void plist_add(struct plist_node *node, struct plist_head *head);
extern void plist_del(struct plist_node *node, struct plist_head *head);
# 195 "include/linux/plist.h"
static inline __attribute__((always_inline)) int plist_head_empty(const struct plist_head *head)
{
 return list_empty(&head->node_list);
}





static inline __attribute__((always_inline)) int plist_node_empty(const struct plist_node *node)
{
 return plist_head_empty(&node->plist);
}
# 234 "include/linux/plist.h"
static inline __attribute__((always_inline)) struct plist_node* plist_first(const struct plist_head *head)
{
 return ({ const typeof( ((struct plist_node *)0)->plist.node_list ) *__mptr = (head->node_list.next); (struct plist_node *)( (char *)__mptr - __builtin_offsetof(struct plist_node,plist.node_list) );})
                                        ;
}
# 17 "include/linux/rtmutex.h" 2
# 26 "include/linux/rtmutex.h"
struct rt_mutex {
 spinlock_t wait_lock;
 struct plist_head wait_list;
 struct task_struct *owner;






};

struct rt_mutex_waiter;
struct hrtimer_sleeper;






 static inline __attribute__((always_inline)) int rt_mutex_debug_check_no_locks_freed(const void *from __attribute__ ((unused)),
             unsigned long len __attribute__ ((unused)))
 {
 return 0;
 }
# 80 "include/linux/rtmutex.h"
static inline __attribute__((always_inline)) int rt_mutex_is_locked(struct rt_mutex *lock)
{
 return lock->owner != ((void *)0);
}

extern void __rt_mutex_init(struct rt_mutex *lock, const char *name);
extern void rt_mutex_destroy(struct rt_mutex *lock);

extern void rt_mutex_lock(struct rt_mutex *lock);
extern int rt_mutex_lock_interruptible(struct rt_mutex *lock,
      int detect_deadlock);
extern int rt_mutex_timed_lock(struct rt_mutex *lock,
     struct hrtimer_sleeper *timeout,
     int detect_deadlock);

extern int rt_mutex_trylock(struct rt_mutex *lock);

extern void rt_mutex_unlock(struct rt_mutex *lock);
# 81 "include/linux/sched.h" 2



# 1 "include/linux/resource.h" 1





struct task_struct;
# 24 "include/linux/resource.h"
struct rusage {
 struct timeval ru_utime;
 struct timeval ru_stime;
 long ru_maxrss;
 long ru_ixrss;
 long ru_idrss;
 long ru_isrss;
 long ru_minflt;
 long ru_majflt;
 long ru_nswap;
 long ru_inblock;
 long ru_oublock;
 long ru_msgsnd;
 long ru_msgrcv;
 long ru_nsignals;
 long ru_nvcsw;
 long ru_nivcsw;
};

struct rlimit {
 unsigned long rlim_cur;
 unsigned long rlim_max;
};
# 71 "include/linux/resource.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/resource.h" 1
# 33 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/resource.h"
# 1 "include/asm-generic/resource.h" 1
# 34 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/resource.h" 2
# 72 "include/linux/resource.h" 2

int getrusage(struct task_struct *p, int who, struct rusage *ru);
# 85 "include/linux/sched.h" 2
# 1 "include/linux/timer.h" 1




# 1 "include/linux/ktime.h" 1
# 46 "include/linux/ktime.h"
union ktime {
 s64 tv64;

 struct {

 s32 sec, nsec;



 } tv;

};

typedef union ktime ktime_t;
# 151 "include/linux/ktime.h"
static inline __attribute__((always_inline)) ktime_t ktime_set(const long secs, const unsigned long nsecs)
{
 return (ktime_t) { .tv = { .sec = secs, .nsec = nsecs } };
}
# 163 "include/linux/ktime.h"
static inline __attribute__((always_inline)) ktime_t ktime_sub(const ktime_t lhs, const ktime_t rhs)
{
 ktime_t res;

 res.tv64 = lhs.tv64 - rhs.tv64;
 if (res.tv.nsec < 0)
  res.tv.nsec += 1000000000L;

 return res;
}
# 181 "include/linux/ktime.h"
static inline __attribute__((always_inline)) ktime_t ktime_add(const ktime_t add1, const ktime_t add2)
{
 ktime_t res;

 res.tv64 = add1.tv64 + add2.tv64;
# 194 "include/linux/ktime.h"
 if (res.tv.nsec >= 1000000000L)
  res.tv64 += (u32)-1000000000L;

 return res;
}
# 207 "include/linux/ktime.h"
extern ktime_t ktime_add_ns(const ktime_t kt, u64 nsec);
# 216 "include/linux/ktime.h"
extern ktime_t ktime_sub_ns(const ktime_t kt, u64 nsec);







static inline __attribute__((always_inline)) ktime_t timespec_to_ktime(const struct timespec ts)
{
 return (ktime_t) { .tv = { .sec = (s32)ts.tv_sec,
          .nsec = (s32)ts.tv_nsec } };
}







static inline __attribute__((always_inline)) ktime_t timeval_to_ktime(const struct timeval tv)
{
 return (ktime_t) { .tv = { .sec = (s32)tv.tv_sec,
       .nsec = (s32)tv.tv_usec * 1000 } };
}







static inline __attribute__((always_inline)) struct timespec ktime_to_timespec(const ktime_t kt)
{
 return (struct timespec) { .tv_sec = (time_t) kt.tv.sec,
       .tv_nsec = (long) kt.tv.nsec };
}







static inline __attribute__((always_inline)) struct timeval ktime_to_timeval(const ktime_t kt)
{
 return (struct timeval) {
  .tv_sec = (time_t) kt.tv.sec,
  .tv_usec = (suseconds_t) (kt.tv.nsec / 1000L) };
}







static inline __attribute__((always_inline)) s64 ktime_to_ns(const ktime_t kt)
{
 return (s64) kt.tv.sec * 1000000000L + kt.tv.nsec;
}
# 287 "include/linux/ktime.h"
static inline __attribute__((always_inline)) int ktime_equal(const ktime_t cmp1, const ktime_t cmp2)
{
 return cmp1.tv64 == cmp2.tv64;
}

static inline __attribute__((always_inline)) s64 ktime_to_us(const ktime_t kt)
{
 struct timeval tv = ktime_to_timeval(kt);
 return (s64) tv.tv_sec * 1000000L + tv.tv_usec;
}

static inline __attribute__((always_inline)) s64 ktime_us_delta(const ktime_t later, const ktime_t earlier)
{
       return ktime_to_us(ktime_sub(later, earlier));
}

static inline __attribute__((always_inline)) ktime_t ktime_add_us(const ktime_t kt, const u64 usec)
{
 return ktime_add_ns(kt, usec * 1000);
}

static inline __attribute__((always_inline)) ktime_t ktime_sub_us(const ktime_t kt, const u64 usec)
{
 return ktime_sub_ns(kt, usec * 1000);
}

extern ktime_t ktime_add_safe(const ktime_t lhs, const ktime_t rhs);
# 325 "include/linux/ktime.h"
extern void ktime_get_ts(struct timespec *ts);




static inline __attribute__((always_inline)) ktime_t ns_to_ktime(u64 ns)
{
 static const ktime_t ktime_zero = { .tv64 = 0 };
 return ktime_add_ns(ktime_zero, ns);
}
# 6 "include/linux/timer.h" 2

# 1 "include/linux/debugobjects.h" 1






enum debug_obj_state {
 ODEBUG_STATE_NONE,
 ODEBUG_STATE_INIT,
 ODEBUG_STATE_INACTIVE,
 ODEBUG_STATE_ACTIVE,
 ODEBUG_STATE_DESTROYED,
 ODEBUG_STATE_NOTAVAILABLE,
 ODEBUG_STATE_MAX,
};

struct debug_obj_descr;
# 26 "include/linux/debugobjects.h"
struct debug_obj {
 struct hlist_node node;
 enum debug_obj_state state;
 void *object;
 struct debug_obj_descr *descr;
};
# 45 "include/linux/debugobjects.h"
struct debug_obj_descr {
 const char *name;

 int (*fixup_init) (void *addr, enum debug_obj_state state);
 int (*fixup_activate) (void *addr, enum debug_obj_state state);
 int (*fixup_destroy) (void *addr, enum debug_obj_state state);
 int (*fixup_free) (void *addr, enum debug_obj_state state);
};
# 66 "include/linux/debugobjects.h"
static inline __attribute__((always_inline)) void
debug_object_init (void *addr __attribute__ ((unused)), struct debug_obj_descr *descr __attribute__ ((unused))) { }
static inline __attribute__((always_inline)) void
debug_object_init_on_stack(void *addr __attribute__ ((unused)), struct debug_obj_descr *descr __attribute__ ((unused))) { }
static inline __attribute__((always_inline)) void
debug_object_activate (void *addr __attribute__ ((unused)), struct debug_obj_descr *descr __attribute__ ((unused))) { }
static inline __attribute__((always_inline)) void
debug_object_deactivate(void *addr __attribute__ ((unused)), struct debug_obj_descr *descr __attribute__ ((unused))) { }
static inline __attribute__((always_inline)) void
debug_object_destroy (void *addr __attribute__ ((unused)), struct debug_obj_descr *descr __attribute__ ((unused))) { }
static inline __attribute__((always_inline)) void
debug_object_free (void *addr __attribute__ ((unused)), struct debug_obj_descr *descr __attribute__ ((unused))) { }

static inline __attribute__((always_inline)) void debug_objects_early_init(void) { }
static inline __attribute__((always_inline)) void debug_objects_mem_init(void) { }





static inline __attribute__((always_inline)) void
debug_check_no_obj_freed(const void *address __attribute__ ((unused)), unsigned long size __attribute__ ((unused))) { }
# 8 "include/linux/timer.h" 2

struct tvec_base;

struct timer_list {
 struct list_head entry;
 unsigned long expires;

 void (*function)(unsigned long);
 unsigned long data;

 struct tvec_base *base;





};

extern struct tvec_base boot_tvec_bases;
# 40 "include/linux/timer.h"
void init_timer(struct timer_list *timer);
void init_timer_deferrable(struct timer_list *timer);





static inline __attribute__((always_inline)) void destroy_timer_on_stack(struct timer_list *timer __attribute__ ((unused))) { }
static inline __attribute__((always_inline)) void init_timer_on_stack(struct timer_list *timer)
{
 init_timer(timer);
}


static inline __attribute__((always_inline)) void setup_timer(struct timer_list * timer,
    void (*function)(unsigned long),
    unsigned long data)
{
 timer->function = function;
 timer->data = data;
 init_timer(timer);
}

static inline __attribute__((always_inline)) void setup_timer_on_stack(struct timer_list *timer,
     void (*function)(unsigned long),
     unsigned long data)
{
 timer->function = function;
 timer->data = data;
 init_timer_on_stack(timer);
}
# 82 "include/linux/timer.h"
static inline __attribute__((always_inline)) int timer_pending(const struct timer_list * timer)
{
 return timer->entry.next != ((void *)0);
}

extern void add_timer_on(struct timer_list *timer, int cpu);
extern int del_timer(struct timer_list * timer);
extern int __mod_timer(struct timer_list *timer, unsigned long expires);
extern int mod_timer(struct timer_list *timer, unsigned long expires);
# 102 "include/linux/timer.h"
extern unsigned long next_timer_interrupt(void);





extern unsigned long get_next_timer_interrupt(unsigned long now);
# 136 "include/linux/timer.h"
static inline __attribute__((always_inline)) void init_timer_stats(void)
{
}

static inline __attribute__((always_inline)) void timer_stats_timer_set_start_info(struct timer_list *timer __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void timer_stats_timer_clear_start_info(struct timer_list *timer __attribute__ ((unused)))
{
}
# 163 "include/linux/timer.h"
static inline __attribute__((always_inline)) void add_timer(struct timer_list *timer)
{
 __BUG_ON((unsigned long)(timer_pending(timer)));
 __mod_timer(timer, timer->expires);
}
# 179 "include/linux/timer.h"
extern void init_timers(void);
extern void run_local_timers(void);
struct hrtimer;
extern enum hrtimer_restart it_real_fn(struct hrtimer *);

unsigned long __round_jiffies(unsigned long j, int cpu);
unsigned long __round_jiffies_relative(unsigned long j, int cpu);
unsigned long round_jiffies(unsigned long j);
unsigned long round_jiffies_relative(unsigned long j);

unsigned long __round_jiffies_up(unsigned long j, int cpu);
unsigned long __round_jiffies_up_relative(unsigned long j, int cpu);
unsigned long round_jiffies_up(unsigned long j);
unsigned long round_jiffies_up_relative(unsigned long j);
# 86 "include/linux/sched.h" 2
# 1 "include/linux/hrtimer.h" 1
# 26 "include/linux/hrtimer.h"
struct hrtimer_clock_base;
struct hrtimer_cpu_base;




enum hrtimer_mode {
 HRTIMER_MODE_ABS,
 HRTIMER_MODE_REL,
};




enum hrtimer_restart {
 HRTIMER_NORESTART,
 HRTIMER_RESTART,
};
# 59 "include/linux/hrtimer.h"
enum hrtimer_cb_mode {
 HRTIMER_CB_SOFTIRQ,
 HRTIMER_CB_IRQSAFE_PERCPU,
 HRTIMER_CB_IRQSAFE_UNLOCKED,
};
# 124 "include/linux/hrtimer.h"
struct hrtimer {
 struct rb_node node;
 ktime_t _expires;
 ktime_t _softexpires;
 enum hrtimer_restart (*function)(struct hrtimer *);
 struct hrtimer_clock_base *base;
 unsigned long state;
 struct list_head cb_entry;
 enum hrtimer_cb_mode cb_mode;





};
# 147 "include/linux/hrtimer.h"
struct hrtimer_sleeper {
 struct hrtimer timer;
 struct task_struct *task;
};
# 164 "include/linux/hrtimer.h"
struct hrtimer_clock_base {
 struct hrtimer_cpu_base *cpu_base;
 clockid_t index;
 struct rb_root active;
 struct rb_node *first;
 ktime_t resolution;
 ktime_t (*get_time)(void);
 ktime_t softirq_time;

 ktime_t offset;

};
# 196 "include/linux/hrtimer.h"
struct hrtimer_cpu_base {
 spinlock_t lock;
 struct hrtimer_clock_base clock_base[2];
 struct list_head cb_pending;

 ktime_t expires_next;
 int hres_active;
 unsigned long nr_events;

};

static inline __attribute__((always_inline)) void hrtimer_set_expires(struct hrtimer *timer, ktime_t time)
{
 timer->_expires = time;
 timer->_softexpires = time;
}

static inline __attribute__((always_inline)) void hrtimer_set_expires_range(struct hrtimer *timer, ktime_t time, ktime_t delta)
{
 timer->_softexpires = time;
 timer->_expires = ktime_add_safe(time, delta);
}

static inline __attribute__((always_inline)) void hrtimer_set_expires_range_ns(struct hrtimer *timer, ktime_t time, unsigned long delta)
{
 timer->_softexpires = time;
 timer->_expires = ktime_add_safe(time, ns_to_ktime(delta));
}

static inline __attribute__((always_inline)) void hrtimer_set_expires_tv64(struct hrtimer *timer, s64 tv64)
{
 timer->_expires.tv64 = tv64;
 timer->_softexpires.tv64 = tv64;
}

static inline __attribute__((always_inline)) void hrtimer_add_expires(struct hrtimer *timer, ktime_t time)
{
 timer->_expires = ktime_add_safe(timer->_expires, time);
 timer->_softexpires = ktime_add_safe(timer->_softexpires, time);
}

static inline __attribute__((always_inline)) void hrtimer_add_expires_ns(struct hrtimer *timer, u64 ns)
{
 timer->_expires = ktime_add_ns(timer->_expires, ns);
 timer->_softexpires = ktime_add_ns(timer->_softexpires, ns);
}

static inline __attribute__((always_inline)) ktime_t hrtimer_get_expires(const struct hrtimer *timer)
{
 return timer->_expires;
}

static inline __attribute__((always_inline)) ktime_t hrtimer_get_softexpires(const struct hrtimer *timer)
{
 return timer->_softexpires;
}

static inline __attribute__((always_inline)) s64 hrtimer_get_expires_tv64(const struct hrtimer *timer)
{
 return timer->_expires.tv64;
}
static inline __attribute__((always_inline)) s64 hrtimer_get_softexpires_tv64(const struct hrtimer *timer)
{
 return timer->_softexpires.tv64;
}

static inline __attribute__((always_inline)) s64 hrtimer_get_expires_ns(const struct hrtimer *timer)
{
 return ktime_to_ns(timer->_expires);
}

static inline __attribute__((always_inline)) ktime_t hrtimer_expires_remaining(const struct hrtimer *timer)
{
    return ktime_sub(timer->_expires, timer->base->get_time());
}


struct clock_event_device;

extern void clock_was_set(void);
extern void hres_timers_resume(void);
extern void hrtimer_interrupt(struct clock_event_device *dev);




static inline __attribute__((always_inline)) ktime_t hrtimer_cb_get_time(struct hrtimer *timer)
{
 return timer->base->get_time();
}

static inline __attribute__((always_inline)) int hrtimer_is_hres_active(struct hrtimer *timer)
{
 return timer->base->cpu_base->hres_active;
}

extern void hrtimer_peek_ahead_timers(void);
# 335 "include/linux/hrtimer.h"
extern ktime_t ktime_get(void);
extern ktime_t ktime_get_real(void);


extern __typeof__(struct tick_device) per_cpu__tick_cpu_device;





extern void hrtimer_init(struct hrtimer *timer, clockid_t which_clock,
    enum hrtimer_mode mode);







static inline __attribute__((always_inline)) void hrtimer_init_on_stack(struct hrtimer *timer,
      clockid_t which_clock,
      enum hrtimer_mode mode)
{
 hrtimer_init(timer, which_clock, mode);
}
static inline __attribute__((always_inline)) void destroy_hrtimer_on_stack(struct hrtimer *timer __attribute__ ((unused))) { }



extern int hrtimer_start(struct hrtimer *timer, ktime_t tim,
    const enum hrtimer_mode mode);
extern int hrtimer_start_range_ns(struct hrtimer *timer, ktime_t tim,
   unsigned long range_ns, const enum hrtimer_mode mode);
extern int hrtimer_cancel(struct hrtimer *timer);
extern int hrtimer_try_to_cancel(struct hrtimer *timer);

static inline __attribute__((always_inline)) int hrtimer_start_expires(struct hrtimer *timer,
      enum hrtimer_mode mode)
{
 unsigned long delta;
 ktime_t soft, hard;
 soft = hrtimer_get_softexpires(timer);
 hard = hrtimer_get_expires(timer);
 delta = ktime_to_ns(ktime_sub(hard, soft));
 return hrtimer_start_range_ns(timer, soft, delta, mode);
}

static inline __attribute__((always_inline)) int hrtimer_restart(struct hrtimer *timer)
{
 return hrtimer_start_expires(timer, HRTIMER_MODE_ABS);
}


extern ktime_t hrtimer_get_remaining(const struct hrtimer *timer);
extern int hrtimer_get_res(const clockid_t which_clock, struct timespec *tp);

extern ktime_t hrtimer_get_next_event(void);





static inline __attribute__((always_inline)) int hrtimer_active(const struct hrtimer *timer)
{
 return timer->state != 0x00;
}




static inline __attribute__((always_inline)) int hrtimer_is_queued(struct hrtimer *timer)
{
 return timer->state &
  (0x01 | 0x04);
}





static inline __attribute__((always_inline)) int hrtimer_callback_running(struct hrtimer *timer)
{
 return timer->state & 0x02;
}


extern u64
hrtimer_forward(struct hrtimer *timer, ktime_t now, ktime_t interval);


static inline __attribute__((always_inline)) u64 hrtimer_forward_now(struct hrtimer *timer,
          ktime_t interval)
{
 return hrtimer_forward(timer, timer->base->get_time(), interval);
}


extern long hrtimer_nanosleep(struct timespec *rqtp,
         struct timespec *rmtp,
         const enum hrtimer_mode mode,
         const clockid_t clockid);
extern long hrtimer_nanosleep_restart(struct restart_block *restart_block);

extern void hrtimer_init_sleeper(struct hrtimer_sleeper *sl,
     struct task_struct *tsk);

extern int schedule_hrtimeout_range(ktime_t *expires, unsigned long delta,
      const enum hrtimer_mode mode);
extern int schedule_hrtimeout(ktime_t *expires, const enum hrtimer_mode mode);


extern void hrtimer_run_queues(void);
extern void hrtimer_run_pending(void);


extern void __attribute__ ((__section__(".init.text"))) __attribute__((__cold__)) __attribute__((no_instrument_function)) hrtimers_init(void);


extern u64 ktime_divns(const ktime_t kt, s64 div);





extern void sysrq_timer_list_show(void);
# 489 "include/linux/hrtimer.h"
static inline __attribute__((always_inline)) void timer_stats_account_hrtimer(struct hrtimer *timer __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void timer_stats_hrtimer_set_start_info(struct hrtimer *timer __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void timer_stats_hrtimer_clear_start_info(struct hrtimer *timer __attribute__ ((unused)))
{
}
# 87 "include/linux/sched.h" 2
# 1 "include/linux/task_io_accounting.h" 1
# 11 "include/linux/task_io_accounting.h"
struct task_io_accounting {
# 45 "include/linux/task_io_accounting.h"
};
# 88 "include/linux/sched.h" 2
# 1 "include/linux/kobject.h" 1
# 21 "include/linux/kobject.h"
# 1 "include/linux/sysfs.h" 1
# 20 "include/linux/sysfs.h"
struct kobject;
struct module;






struct attribute {
 const char *name;
 struct module *owner;
 mode_t mode;
};

struct attribute_group {
 const char *name;
 mode_t (*is_visible)(struct kobject *,
           struct attribute *, int);
 struct attribute **attrs;
};
# 63 "include/linux/sysfs.h"
struct vm_area_struct;

struct bin_attribute {
 struct attribute attr;
 size_t size;
 void *private;
 ssize_t (*read)(struct kobject *, struct bin_attribute *,
   char *, loff_t, size_t);
 ssize_t (*write)(struct kobject *, struct bin_attribute *,
    char *, loff_t, size_t);
 int (*mmap)(struct kobject *, struct bin_attribute *attr,
      struct vm_area_struct *vma);
};

struct sysfs_ops {
 ssize_t (*show)(struct kobject *, struct attribute *,char *);
 ssize_t (*store)(struct kobject *,struct attribute *,const char *, size_t);
};

struct sysfs_dirent;



int sysfs_schedule_callback(struct kobject *kobj, void (*func)(void *),
       void *data, struct module *owner);

int __attribute__((warn_unused_result)) sysfs_create_dir(struct kobject *kobj);
void sysfs_remove_dir(struct kobject *kobj);
int __attribute__((warn_unused_result)) sysfs_rename_dir(struct kobject *kobj, const char *new_name);
int __attribute__((warn_unused_result)) sysfs_move_dir(struct kobject *kobj,
    struct kobject *new_parent_kobj);

int __attribute__((warn_unused_result)) sysfs_create_file(struct kobject *kobj,
       const struct attribute *attr);
int __attribute__((warn_unused_result)) sysfs_chmod_file(struct kobject *kobj, struct attribute *attr,
      mode_t mode);
void sysfs_remove_file(struct kobject *kobj, const struct attribute *attr);

int __attribute__((warn_unused_result)) sysfs_create_bin_file(struct kobject *kobj,
           struct bin_attribute *attr);
void sysfs_remove_bin_file(struct kobject *kobj, struct bin_attribute *attr);

int __attribute__((warn_unused_result)) sysfs_create_link(struct kobject *kobj, struct kobject *target,
       const char *name);
int __attribute__((warn_unused_result)) sysfs_create_link_nowarn(struct kobject *kobj,
       struct kobject *target,
       const char *name);
void sysfs_remove_link(struct kobject *kobj, const char *name);

int __attribute__((warn_unused_result)) sysfs_create_group(struct kobject *kobj,
        const struct attribute_group *grp);
int sysfs_update_group(struct kobject *kobj,
         const struct attribute_group *grp);
void sysfs_remove_group(struct kobject *kobj,
   const struct attribute_group *grp);
int sysfs_add_file_to_group(struct kobject *kobj,
   const struct attribute *attr, const char *group);
void sysfs_remove_file_from_group(struct kobject *kobj,
   const struct attribute *attr, const char *group);

void sysfs_notify(struct kobject *kobj, const char *dir, const char *attr);
void sysfs_notify_dirent(struct sysfs_dirent *sd);
struct sysfs_dirent *sysfs_get_dirent(struct sysfs_dirent *parent_sd,
          const unsigned char *name);
struct sysfs_dirent *sysfs_get(struct sysfs_dirent *sd);
void sysfs_put(struct sysfs_dirent *sd);
void sysfs_printk_last_file(void);
int __attribute__((warn_unused_result)) sysfs_init(void);
# 22 "include/linux/kobject.h" 2
# 34 "include/linux/kobject.h"
extern char uevent_helper[];


extern u64 uevent_seqnum;
# 49 "include/linux/kobject.h"
enum kobject_action {
 KOBJ_ADD,
 KOBJ_REMOVE,
 KOBJ_CHANGE,
 KOBJ_MOVE,
 KOBJ_ONLINE,
 KOBJ_OFFLINE,
 KOBJ_MAX
};

struct kobject {
 const char *name;
 struct list_head entry;
 struct kobject *parent;
 struct kset *kset;
 struct kobj_type *ktype;
 struct sysfs_dirent *sd;
 struct kref kref;
 unsigned int state_initialized:1;
 unsigned int state_in_sysfs:1;
 unsigned int state_add_uevent_sent:1;
 unsigned int state_remove_uevent_sent:1;
};

extern int kobject_set_name(struct kobject *kobj, const char *name, ...)
       __attribute__((format(printf, 2, 3)));

static inline __attribute__((always_inline)) const char *kobject_name(const struct kobject *kobj)
{
 return kobj->name;
}

extern void kobject_init(struct kobject *kobj, struct kobj_type *ktype);
extern int __attribute__((warn_unused_result)) kobject_add(struct kobject *kobj,
        struct kobject *parent,
        const char *fmt, ...);
extern int __attribute__((warn_unused_result)) kobject_init_and_add(struct kobject *kobj,
          struct kobj_type *ktype,
          struct kobject *parent,
          const char *fmt, ...);

extern void kobject_del(struct kobject *kobj);

extern struct kobject * __attribute__((warn_unused_result)) kobject_create(void);
extern struct kobject * __attribute__((warn_unused_result)) kobject_create_and_add(const char *name,
      struct kobject *parent);

extern int __attribute__((warn_unused_result)) kobject_rename(struct kobject *, const char *new_name);
extern int __attribute__((warn_unused_result)) kobject_move(struct kobject *, struct kobject *);

extern struct kobject *kobject_get(struct kobject *kobj);
extern void kobject_put(struct kobject *kobj);

extern char *kobject_get_path(struct kobject *kobj, gfp_t flag);

struct kobj_type {
 void (*release)(struct kobject *kobj);
 struct sysfs_ops *sysfs_ops;
 struct attribute **default_attrs;
};

struct kobj_uevent_env {
 char *envp[32];
 int envp_idx;
 char buf[2048];
 int buflen;
};

struct kset_uevent_ops {
 int (*filter)(struct kset *kset, struct kobject *kobj);
 const char *(*name)(struct kset *kset, struct kobject *kobj);
 int (*uevent)(struct kset *kset, struct kobject *kobj,
        struct kobj_uevent_env *env);
};

struct kobj_attribute {
 struct attribute attr;
 ssize_t (*show)(struct kobject *kobj, struct kobj_attribute *attr,
   char *buf);
 ssize_t (*store)(struct kobject *kobj, struct kobj_attribute *attr,
    const char *buf, size_t count);
};

extern struct sysfs_ops kobj_sysfs_ops;
# 151 "include/linux/kobject.h"
struct kset {
 struct list_head list;
 spinlock_t list_lock;
 struct kobject kobj;
 struct kset_uevent_ops *uevent_ops;
};

extern void kset_init(struct kset *kset);
extern int __attribute__((warn_unused_result)) kset_register(struct kset *kset);
extern void kset_unregister(struct kset *kset);
extern struct kset * __attribute__((warn_unused_result)) kset_create_and_add(const char *name,
      struct kset_uevent_ops *u,
      struct kobject *parent_kobj);

static inline __attribute__((always_inline)) struct kset *to_kset(struct kobject *kobj)
{
 return kobj ? ({ const typeof( ((struct kset *)0)->kobj ) *__mptr = (kobj); (struct kset *)( (char *)__mptr - __builtin_offsetof(struct kset,kobj) );}) : ((void *)0);
}

static inline __attribute__((always_inline)) struct kset *kset_get(struct kset *k)
{
 return k ? to_kset(kobject_get(&k->kobj)) : ((void *)0);
}

static inline __attribute__((always_inline)) void kset_put(struct kset *k)
{
 kobject_put(&k->kobj);
}

static inline __attribute__((always_inline)) struct kobj_type *get_ktype(struct kobject *kobj)
{
 return kobj->ktype;
}

extern struct kobject *kset_find_obj(struct kset *, const char *);


extern struct kobject *kernel_kobj;

extern struct kobject *mm_kobj;

extern struct kobject *hypervisor_kobj;

extern struct kobject *power_kobj;

extern struct kobject *firmware_kobj;


int kobject_uevent(struct kobject *kobj, enum kobject_action action);
int kobject_uevent_env(struct kobject *kobj, enum kobject_action action,
   char *envp[]);

int add_uevent_var(struct kobj_uevent_env *env, const char *format, ...)
 __attribute__((format (printf, 2, 3)));

int kobject_action_type(const char *buf, size_t count,
   enum kobject_action *type);
# 89 "include/linux/sched.h" 2
# 1 "include/linux/latencytop.h" 1
# 33 "include/linux/latencytop.h"
static inline __attribute__((always_inline)) void
account_scheduler_latency(struct task_struct *task __attribute__ ((unused)), int usecs __attribute__ ((unused)), int inter __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void clear_all_latency_tracing(struct task_struct *p __attribute__ ((unused)))
{
}
# 90 "include/linux/sched.h" 2
# 1 "include/linux/cred.h" 1
# 91 "include/linux/sched.h" 2



struct mem_cgroup;
struct exec_domain;
struct futex_pi_state;
struct robust_list_head;
struct bio;
# 116 "include/linux/sched.h"
extern unsigned long avenrun[];
# 130 "include/linux/sched.h"
extern unsigned long total_forks;
extern int nr_threads;
extern __typeof__(unsigned long) per_cpu__process_counts;
extern int nr_processes(void);
extern unsigned long nr_running(void);
extern unsigned long nr_uninterruptible(void);
extern unsigned long nr_active(void);
extern unsigned long nr_iowait(void);

struct seq_file;
struct cfs_rq;
struct task_group;






static inline __attribute__((always_inline)) void
proc_sched_show_task(struct task_struct *p __attribute__ ((unused)),
                     struct seq_file *m __attribute__ ((unused))) {
}

static inline __attribute__((always_inline)) void proc_sched_set_task(struct task_struct *p __attribute__ ((unused))) {
}

static inline __attribute__((always_inline)) void print_cfs_rq(struct seq_file *m __attribute__ ((unused)),
             int cpu __attribute__ ((unused)),
             struct cfs_rq *cfs_rq __attribute__ ((unused))) {
}


extern unsigned long long time_sync_thresh;
# 240 "include/linux/sched.h"
extern rwlock_t tasklist_lock;
extern spinlock_t mmlist_lock;

struct task_struct;

extern void sched_init(void);
extern void sched_init_smp(void);
extern void schedule_tail(struct task_struct *prev);
extern void init_idle(struct task_struct *idle, int cpu);
extern void init_idle_bootup_task(struct task_struct *idle);

extern int runqueue_is_locked(void);
extern void task_rq_unlock_wait(struct task_struct *p);

extern cpumask_t nohz_cpu_mask;



static inline __attribute__((always_inline)) int select_nohz_load_balancer(int cpu __attribute__ ((unused)))
{
 return 0;
}


extern unsigned long rt_needs_cpu(int cpu);




extern void show_state_filter(unsigned long state_filter);

static inline __attribute__((always_inline)) void show_state(void)
{
 show_state_filter(0);
}

extern void show_regs(struct pt_regs *);






extern void show_stack(struct task_struct *task, unsigned long *sp);

void io_schedule(void);
long io_schedule_timeout(long timeout);

extern void cpu_init (void);
extern void trap_init(void);
extern void account_process_tick(struct task_struct *task, int user);
extern void update_process_times(int user);
extern void scheduler_tick(void);

extern void sched_show_task(struct task_struct *p);


extern void softlockup_tick(void);
extern void touch_softlockup_watchdog(void);
extern void touch_all_softlockup_watchdogs(void);
extern unsigned int softlockup_panic;
extern unsigned long sysctl_hung_task_check_count;
extern unsigned long sysctl_hung_task_timeout_secs;
extern unsigned long sysctl_hung_task_warnings;
extern int softlockup_thresh;
# 325 "include/linux/sched.h"
extern char __sched_text_start[], __sched_text_end[];


extern int in_sched_functions(unsigned long addr);


extern signed long schedule_timeout(signed long timeout);
extern signed long schedule_timeout_interruptible(signed long timeout);
extern signed long schedule_timeout_killable(signed long timeout);
extern signed long schedule_timeout_uninterruptible(signed long timeout);
 void schedule(void);

struct nsproxy;
struct user_namespace;




extern int sysctl_max_map_count;

# 1 "include/linux/aio.h" 1




# 1 "include/linux/workqueue.h" 1
# 14 "include/linux/workqueue.h"
struct workqueue_struct;

struct work_struct;
typedef void (*work_func_t)(struct work_struct *work);







struct work_struct {
 atomic_long_t data;



 struct list_head entry;
 work_func_t func;



};



struct delayed_work {
 struct work_struct work;
 struct timer_list timer;
};

struct execute_work {
 struct work_struct work;
};
# 150 "include/linux/workqueue.h"
extern struct workqueue_struct *
__create_workqueue_key(const char *name, int singlethread,
         int freezeable, int rt, struct lock_class_key *key,
         const char *lock_name);
# 181 "include/linux/workqueue.h"
extern void destroy_workqueue(struct workqueue_struct *wq);

extern int queue_work(struct workqueue_struct *wq, struct work_struct *work);
extern int queue_work_on(int cpu, struct workqueue_struct *wq,
   struct work_struct *work);
extern int queue_delayed_work(struct workqueue_struct *wq,
   struct delayed_work *work, unsigned long delay);
extern int queue_delayed_work_on(int cpu, struct workqueue_struct *wq,
   struct delayed_work *work, unsigned long delay);

extern void flush_workqueue(struct workqueue_struct *wq);
extern void flush_scheduled_work(void);

extern int schedule_work(struct work_struct *work);
extern int schedule_work_on(int cpu, struct work_struct *work);
extern int schedule_delayed_work(struct delayed_work *work, unsigned long delay);
extern int schedule_delayed_work_on(int cpu, struct delayed_work *work,
     unsigned long delay);
extern int schedule_on_each_cpu(work_func_t func);
extern int current_is_keventd(void);
extern int keventd_up(void);

extern void init_workqueues(void);
int execute_in_process_context(work_func_t fn, struct execute_work *);

extern int flush_work(struct work_struct *work);

extern int cancel_work_sync(struct work_struct *work);







static inline __attribute__((always_inline)) int cancel_delayed_work(struct delayed_work *work)
{
 int ret;

 ret = del_timer(&work->timer);
 if (ret)
  clear_bit(0, ((unsigned long *)(&(&work->work)->data)));
 return ret;
}

extern int cancel_delayed_work_sync(struct delayed_work *work);


static inline __attribute__((always_inline))
void cancel_rearming_delayed_workqueue(struct workqueue_struct *wq __attribute__ ((unused)),
     struct delayed_work *work)
{
 cancel_delayed_work_sync(work);
}


static inline __attribute__((always_inline))
void cancel_rearming_delayed_work(struct delayed_work *work)
{
 cancel_delayed_work_sync(work);
}


static inline __attribute__((always_inline)) long work_on_cpu(unsigned int cpu __attribute__ ((unused)), long (*fn)(void *), void *arg)
{
 return fn(arg);
}
# 6 "include/linux/aio.h" 2
# 1 "include/linux/aio_abi.h" 1
# 32 "include/linux/aio_abi.h"
typedef unsigned long aio_context_t;

enum {
 IOCB_CMD_PREAD = 0,
 IOCB_CMD_PWRITE = 1,
 IOCB_CMD_FSYNC = 2,
 IOCB_CMD_FDSYNC = 3,




 IOCB_CMD_NOOP = 6,
 IOCB_CMD_PREADV = 7,
 IOCB_CMD_PWRITEV = 8,
};
# 57 "include/linux/aio_abi.h"
struct io_event {
 __u64 data;
 __u64 obj;
 __s64 res;
 __s64 res2;
};
# 78 "include/linux/aio_abi.h"
struct iocb {

 __u64 aio_data;
 __u32 aio_reserved1, aio_key;



 __u16 aio_lio_opcode;
 __s16 aio_reqprio;
 __u32 aio_fildes;

 __u64 aio_buf;
 __u64 aio_nbytes;
 __s64 aio_offset;


 __u64 aio_reserved2;


 __u32 aio_flags;





 __u32 aio_resfd;
};
# 7 "include/linux/aio.h" 2
# 1 "include/linux/uio.h" 1
# 16 "include/linux/uio.h"
struct iovec
{
 void *iov_base;
 __kernel_size_t iov_len;
};



struct kvec {
 void *iov_base;
 size_t iov_len;
};
# 45 "include/linux/uio.h"
static inline __attribute__((always_inline)) size_t iov_length(const struct iovec *iov, unsigned long nr_segs)
{
 unsigned long seg;
 size_t ret = 0;

 for (seg = 0; seg < nr_segs; seg++)
  ret += iov[seg].iov_len;
 return ret;
}

unsigned long iov_shorten(struct iovec *iov, unsigned long nr_segs, size_t to);
# 8 "include/linux/aio.h" 2






struct kioctx;
# 86 "include/linux/aio.h"
struct kiocb {
 struct list_head ki_run_list;
 unsigned long ki_flags;
 int ki_users;
 unsigned ki_key;

 struct file *ki_filp;
 struct kioctx *ki_ctx;
 int (*ki_cancel)(struct kiocb *, struct io_event *);
 ssize_t (*ki_retry)(struct kiocb *);
 void (*ki_dtor)(struct kiocb *);

 union {
  void *user;
  struct task_struct *tsk;
 } ki_obj;

 __u64 ki_user_data;
 wait_queue_t ki_wait;
 loff_t ki_pos;

 void *private;

 unsigned short ki_opcode;
 size_t ki_nbytes;
 char *ki_buf;
 size_t ki_left;
 struct iovec ki_inline_vec;
  struct iovec *ki_iovec;
  unsigned long ki_nr_segs;
  unsigned long ki_cur_seg;

 struct list_head ki_list;






 struct file *ki_eventfd;
};
# 148 "include/linux/aio.h"
struct aio_ring {
 unsigned id;
 unsigned nr;
 unsigned head;
 unsigned tail;

 unsigned magic;
 unsigned compat_features;
 unsigned incompat_features;
 unsigned header_length;


 struct io_event io_events[0];
};




struct aio_ring_info {
 unsigned long mmap_base;
 unsigned long mmap_size;

 struct page **ring_pages;
 spinlock_t ring_lock;
 long nr_pages;

 unsigned nr, tail;

 struct page *internal_pages[8];
};

struct kioctx {
 atomic_t users;
 int dead;
 struct mm_struct *mm;


 unsigned long user_id;
 struct kioctx *next;

 wait_queue_head_t wait;

 spinlock_t ctx_lock;

 int reqs_active;
 struct list_head active_reqs;
 struct list_head run_list;


 unsigned max_reqs;

 struct aio_ring_info ring_info;

 struct delayed_work wq;
};


extern unsigned aio_max_size;


extern ssize_t wait_on_sync_kiocb(struct kiocb *iocb);
extern int aio_put_req(struct kiocb *iocb);
extern void kick_iocb(struct kiocb *iocb);
extern int aio_complete(struct kiocb *iocb, long res, long res2);
struct mm_struct;
extern void exit_aio(struct mm_struct *mm);
# 227 "include/linux/aio.h"
static inline __attribute__((always_inline)) struct kiocb *list_kiocb(struct list_head *h)
{
 return ({ const typeof( ((struct kiocb *)0)->ki_list ) *__mptr = (h); (struct kiocb *)( (char *)__mptr - __builtin_offsetof(struct kiocb,ki_list) );});
}


extern unsigned long aio_nr;
extern unsigned long aio_max_nr;
# 346 "include/linux/sched.h" 2

extern unsigned long
arch_get_unmapped_area(struct file *, unsigned long, unsigned long,
         unsigned long, unsigned long);
extern unsigned long
arch_get_unmapped_area_topdown(struct file *filp, unsigned long addr,
     unsigned long len, unsigned long pgoff,
     unsigned long flags);
extern void arch_unmap_area(struct mm_struct *, unsigned long);
extern void arch_unmap_area_topdown(struct mm_struct *, unsigned long);
# 393 "include/linux/sched.h"
extern void set_dumpable(struct mm_struct *mm, int value);
extern int get_dumpable(struct mm_struct *mm);
# 424 "include/linux/sched.h"
struct sighand_struct {
 atomic_t count;
 struct k_sigaction action[128];
 spinlock_t siglock;
 wait_queue_head_t signalfd_wqh;
};

struct pacct_struct {
 int ac_flag;
 long ac_exitcode;
 unsigned long ac_mem;
 cputime_t ac_utime, ac_stime;
 unsigned long ac_minflt, ac_majflt;
};
# 450 "include/linux/sched.h"
struct task_cputime {
 cputime_t utime;
 cputime_t stime;
 unsigned long long sum_exec_runtime;
};
# 468 "include/linux/sched.h"
struct thread_group_cputime {
 struct task_cputime *totals;
};
# 479 "include/linux/sched.h"
struct signal_struct {
 atomic_t count;
 atomic_t live;

 wait_queue_head_t wait_chldexit;


 struct task_struct *curr_target;


 struct sigpending shared_pending;


 int group_exit_code;





 int notify_count;
 struct task_struct *group_exit_task;


 int group_stop_count;
 unsigned int flags;


 struct list_head posix_timers;


 struct hrtimer real_timer;
 struct pid *leader_pid;
 ktime_t it_real_incr;


 cputime_t it_prof_expires, it_virt_expires;
 cputime_t it_prof_incr, it_virt_incr;





 struct thread_group_cputime cputime;


 struct task_cputime cputime_expires;

 struct list_head cpu_timers[3];
# 535 "include/linux/sched.h"
 union {
  pid_t pgrp __attribute__((deprecated));
  pid_t __pgrp;
 };

 struct pid *tty_old_pgrp;

 union {
  pid_t session __attribute__((deprecated));
  pid_t __session;
 };


 int leader;

 struct tty_struct *tty;







 cputime_t cutime, cstime;
 cputime_t gtime;
 cputime_t cgtime;
 unsigned long nvcsw, nivcsw, cnvcsw, cnivcsw;
 unsigned long min_flt, maj_flt, cmin_flt, cmaj_flt;
 unsigned long inblock, oublock, cinblock, coublock;
 struct task_io_accounting ioac;
# 575 "include/linux/sched.h"
 struct rlimit rlim[16];
# 584 "include/linux/sched.h"
 struct pacct_struct pacct;
# 593 "include/linux/sched.h"
};
# 617 "include/linux/sched.h"
static inline __attribute__((always_inline)) int signal_group_exit(const struct signal_struct *sig)
{
 return (sig->flags & 0x00000008) ||
  (sig->group_exit_task != ((void *)0));
}




struct user_struct {
 atomic_t __count;
 atomic_t processes;
 atomic_t files;
 atomic_t sigpending;

 atomic_t inotify_watches;
 atomic_t inotify_devs;


 atomic_t epoll_watches;





 unsigned long locked_shm;







 struct hlist_node uidhash_node;
 uid_t uid;
# 660 "include/linux/sched.h"
};

extern int uids_sysfs_init(void);

extern struct user_struct *find_user(uid_t);

extern struct user_struct root_user;


struct backing_dev_info;
struct reclaim_state;
# 723 "include/linux/sched.h"
static inline __attribute__((always_inline)) int sched_info_on(void)
{






 return 0;

}

enum cpu_idle_type {
 CPU_IDLE,
 CPU_NOT_IDLE,
 CPU_NEWLY_IDLE,
 CPU_MAX_IDLE_TYPES
};
# 882 "include/linux/sched.h"
struct sched_domain_attr;

static inline __attribute__((always_inline)) void
partition_sched_domains(int ndoms_new __attribute__ ((unused)), cpumask_t *doms_new __attribute__ ((unused)),
   struct sched_domain_attr *dattr_new __attribute__ ((unused)))
{
}


struct io_context;


struct group_info {
 int ngroups;
 atomic_t usage;
 gid_t small_block[32];
 int nblocks;
 gid_t *blocks[0];
};
# 917 "include/linux/sched.h"
extern struct group_info *groups_alloc(int gidsetsize);
extern void groups_free(struct group_info *group_info);
extern int set_current_groups(struct group_info *group_info);
extern int groups_search(struct group_info *group_info, gid_t grp);







static inline __attribute__((always_inline)) void prefetch_stack(struct task_struct *t __attribute__ ((unused))) { }


struct audit_context;
struct mempolicy;
struct pipe_inode_info;
struct uts_namespace;

struct rq;
struct sched_domain;

struct sched_class {
 const struct sched_class *next;

 void (*enqueue_task) (struct rq *rq, struct task_struct *p, int wakeup);
 void (*dequeue_task) (struct rq *rq, struct task_struct *p, int sleep);
 void (*yield_task) (struct rq *rq);

 void (*check_preempt_curr) (struct rq *rq, struct task_struct *p, int sync);

 struct task_struct * (*pick_next_task) (struct rq *rq);
 void (*put_prev_task) (struct rq *rq, struct task_struct *p);
# 973 "include/linux/sched.h"
 void (*set_curr_task) (struct rq *rq);
 void (*task_tick) (struct rq *rq, struct task_struct *p, int queued);
 void (*task_new) (struct rq *rq, struct task_struct *p);

 void (*switched_from) (struct rq *this_rq, struct task_struct *task,
          int running);
 void (*switched_to) (struct rq *this_rq, struct task_struct *task,
        int running);
 void (*prio_changed) (struct rq *this_rq, struct task_struct *task,
        int oldprio, int running);




};

struct load_weight {
 unsigned long weight, inv_weight;
};
# 1003 "include/linux/sched.h"
struct sched_entity {
 struct load_weight load;
 struct rb_node run_node;
 struct list_head group_node;
 unsigned int on_rq;

 u64 exec_start;
 u64 sum_exec_runtime;
 u64 vruntime;
 u64 prev_sum_exec_runtime;

 u64 last_wakeup;
 u64 avg_overlap;
# 1058 "include/linux/sched.h"
};

struct sched_rt_entity {
 struct list_head run_list;
 unsigned long timeout;
 unsigned int time_slice;
 int nr_cpus_allowed;

 struct sched_rt_entity *back;







};

struct task_struct {
 volatile long state;
 void *stack;
 atomic_t usage;
 unsigned int flags;
 unsigned int ptrace;

 int lock_depth;







 int prio, static_prio, normal_prio;
 unsigned int rt_priority;
 const struct sched_class *sched_class;
 struct sched_entity se;
 struct sched_rt_entity rt;
# 1110 "include/linux/sched.h"
 unsigned char fpu_counter;
 s8 oomkilladj;




 unsigned int policy;
 cpumask_t cpus_allowed;
# 1128 "include/linux/sched.h"
 struct list_head tasks;

 struct mm_struct *mm, *active_mm;


 struct linux_binfmt *binfmt;
 int exit_state;
 int exit_code, exit_signal;
 int pdeath_signal;

 unsigned int personality;
 unsigned did_exec:1;
 pid_t pid;
 pid_t tgid;
# 1152 "include/linux/sched.h"
 struct task_struct *real_parent;
 struct task_struct *parent;



 struct list_head children;
 struct list_head sibling;
 struct task_struct *group_leader;






 struct list_head ptraced;
 struct list_head ptrace_entry;


 struct pid_link pids[PIDTYPE_MAX];
 struct list_head thread_group;

 struct completion *vfork_done;
 int *set_child_tid;
 int *clear_child_tid;

 cputime_t utime, stime, utimescaled, stimescaled;
 cputime_t gtime;
 cputime_t prev_utime, prev_stime;
 unsigned long nvcsw, nivcsw;
 struct timespec start_time;
 struct timespec real_start_time;

 unsigned long min_flt, maj_flt;

 struct task_cputime cputime_expires;
 struct list_head cpu_timers[3];


 uid_t uid,euid,suid,fsuid;
 gid_t gid,egid,sgid,fsgid;
 struct group_info *group_info;
 kernel_cap_t cap_effective, cap_inheritable, cap_permitted, cap_bset;
 struct user_struct *user;
 unsigned securebits;





 char comm[16];




 int link_count, total_link_count;


 struct sysv_sem sysvsem;



 unsigned long last_switch_timestamp;
 unsigned long last_switch_count;


 struct thread_struct thread;

 struct fs_struct *fs;

 struct files_struct *files;

 struct nsproxy *nsproxy;

 struct signal_struct *signal;
 struct sighand_struct *sighand;

 sigset_t blocked, real_blocked;
 sigset_t saved_sigmask;
 struct sigpending pending;

 unsigned long sas_ss_sp;
 size_t sas_ss_size;
 int (*notifier)(void *priv);
 void *notifier_data;
 sigset_t *notifier_mask;



 struct audit_context *audit_context;




 seccomp_t seccomp;


    u32 parent_exec_id;
    u32 self_exec_id;

 spinlock_t alloc_lock;


 spinlock_t pi_lock;



 struct plist_head pi_waiters;

 struct rt_mutex_waiter *pi_blocked_on;
# 1291 "include/linux/sched.h"
 void *journal_info;


 struct bio *bio_list, **bio_tail;


 struct reclaim_state *reclaim_state;

 struct backing_dev_info *backing_dev_info;

 struct io_context *io_context;

 unsigned long ptrace_message;
 siginfo_t *last_siginfo;
 struct task_io_accounting ioac;
# 1323 "include/linux/sched.h"
 struct robust_list_head *robust_list;



 struct list_head pi_state_list;
 struct futex_pi_state *pi_state_cache;





 atomic_t fs_excl;
 struct rcu_head rcu;




 struct pipe_inode_info *splice_pipe;






 struct prop_local_single dirties;




    unsigned int pg_faults;




 unsigned long timer_slack_ns;
 unsigned long default_timer_slack_ns;

 struct list_head *scm_work_list;

 __u32 netmark;
};
# 1384 "include/linux/sched.h"
static inline __attribute__((always_inline)) int rt_prio(int prio)
{
 if (__builtin_expect(!!(prio < 100), 0))
  return 1;
 return 0;
}

static inline __attribute__((always_inline)) int rt_task(struct task_struct *p)
{
 return rt_prio(p->prio);
}

static inline __attribute__((always_inline)) void set_task_session(struct task_struct *tsk, pid_t session)
{
 tsk->signal->__session = session;
}

static inline __attribute__((always_inline)) void set_task_pgrp(struct task_struct *tsk, pid_t pgrp)
{
 tsk->signal->__pgrp = pgrp;
}

static inline __attribute__((always_inline)) struct pid *task_pid(struct task_struct *task)
{
 return task->pids[PIDTYPE_PID].pid;
}

static inline __attribute__((always_inline)) struct pid *task_tgid(struct task_struct *task)
{
 return task->group_leader->pids[PIDTYPE_PID].pid;
}

static inline __attribute__((always_inline)) struct pid *task_pgrp(struct task_struct *task)
{
 return task->group_leader->pids[PIDTYPE_PGID].pid;
}

static inline __attribute__((always_inline)) struct pid *task_session(struct task_struct *task)
{
 return task->group_leader->pids[PIDTYPE_SID].pid;
}

struct pid_namespace;
# 1442 "include/linux/sched.h"
static inline __attribute__((always_inline)) pid_t task_pid_nr(struct task_struct *tsk)
{
 return tsk->pid;
}

pid_t task_pid_nr_ns(struct task_struct *tsk, struct pid_namespace *ns);

static inline __attribute__((always_inline)) pid_t task_pid_vnr(struct task_struct *tsk)
{
 return pid_vnr(task_pid(tsk));
}


static inline __attribute__((always_inline)) pid_t task_tgid_nr(struct task_struct *tsk)
{
 return tsk->tgid;
}

pid_t task_tgid_nr_ns(struct task_struct *tsk, struct pid_namespace *ns);

static inline __attribute__((always_inline)) pid_t task_tgid_vnr(struct task_struct *tsk)
{
 return pid_vnr(task_tgid(tsk));
}


static inline __attribute__((always_inline)) pid_t task_pgrp_nr(struct task_struct *tsk)
{
 return tsk->signal->__pgrp;
}

pid_t task_pgrp_nr_ns(struct task_struct *tsk, struct pid_namespace *ns);

static inline __attribute__((always_inline)) pid_t task_pgrp_vnr(struct task_struct *tsk)
{
 return pid_vnr(task_pgrp(tsk));
}


static inline __attribute__((always_inline)) pid_t task_session_nr(struct task_struct *tsk)
{
 return tsk->signal->__session;
}

pid_t task_session_nr_ns(struct task_struct *tsk, struct pid_namespace *ns);

static inline __attribute__((always_inline)) pid_t task_session_vnr(struct task_struct *tsk)
{
 return pid_vnr(task_session(tsk));
}
# 1502 "include/linux/sched.h"
static inline __attribute__((always_inline)) int pid_alive(struct task_struct *p)
{
 return p->pids[PIDTYPE_PID].pid != ((void *)0);
}







static inline __attribute__((always_inline)) int is_global_init(struct task_struct *tsk)
{
 return tsk->pid == 1;
}





extern int is_container_init(struct task_struct *tsk);

extern struct pid *cad_pid;

extern void free_task(struct task_struct *tsk);


extern void __put_task_struct(struct task_struct *t);

static inline __attribute__((always_inline)) void put_task_struct(struct task_struct *t)
{
 if ((atomic_sub_return(1, (&t->usage)) == 0))
  __put_task_struct(t);
}

extern cputime_t task_utime(struct task_struct *p);
extern cputime_t task_stime(struct task_struct *p);
extern cputime_t task_gtime(struct task_struct *p);
# 1603 "include/linux/sched.h"
static inline __attribute__((always_inline)) int set_cpus_allowed_ptr(struct task_struct *p __attribute__ ((unused)),
           const cpumask_t *new_mask)
{
 if (!test_bit((0), (*new_mask).bits))
  return -22;
 return 0;
}

static inline __attribute__((always_inline)) int set_cpus_allowed(struct task_struct *p, cpumask_t new_mask)
{
 return set_cpus_allowed_ptr(p, &new_mask);
}

extern unsigned long long sched_clock(void);

extern void sched_clock_init(void);
extern u64 sched_clock_cpu(int cpu);


static inline __attribute__((always_inline)) void sched_clock_tick(void)
{
}

static inline __attribute__((always_inline)) void sched_clock_idle_sleep_event(void)
{
}

static inline __attribute__((always_inline)) void sched_clock_idle_wakeup_event(u64 delta_ns __attribute__ ((unused)))
{
}
# 1643 "include/linux/sched.h"
extern unsigned long long cpu_clock(int cpu);

extern unsigned long long
task_sched_runtime(struct task_struct *task);
extern unsigned long long thread_group_sched_runtime(struct task_struct *task);
# 1656 "include/linux/sched.h"
extern void sched_clock_idle_sleep_event(void);
extern void sched_clock_idle_wakeup_event(u64 delta_ns);




static inline __attribute__((always_inline)) void idle_task_exit(void) {}


extern void sched_idle_next(void);




static inline __attribute__((always_inline)) void wake_up_idle_cpu(int cpu __attribute__ ((unused))) { }
# 1688 "include/linux/sched.h"
extern unsigned int sysctl_sched_rt_period;
extern int sysctl_sched_rt_runtime;

int sched_rt_handler(struct ctl_table *table, int write,
  struct file *filp, void *buffer, size_t *lenp,
  loff_t *ppos);

extern unsigned int sysctl_sched_compat_yield;


extern int rt_mutex_getprio(struct task_struct *p);
extern void rt_mutex_setprio(struct task_struct *p, int prio);
extern void rt_mutex_adjust_pi(struct task_struct *p);
# 1709 "include/linux/sched.h"
extern void set_user_nice(struct task_struct *p, long nice);
extern int task_prio(const struct task_struct *p);
extern int task_nice(const struct task_struct *p);
extern int can_nice(const struct task_struct *p, const int nice);
extern int task_curr(const struct task_struct *p);
extern int idle_cpu(int cpu);
extern int sched_setscheduler(struct task_struct *, int, struct sched_param *);
extern int sched_setscheduler_nocheck(struct task_struct *, int,
          struct sched_param *);
extern struct task_struct *idle_task(int cpu);
extern struct task_struct *curr_task(int cpu);
extern void set_curr_task(int cpu, struct task_struct *p);

void yield(void);




extern struct exec_domain default_exec_domain;

union thread_union {
 struct thread_info thread_info;
 unsigned long stack[((1UL << 12) << (2))/sizeof(long)];
};


static inline __attribute__((always_inline)) int kstack_end(void *addr)
{



 return !(((unsigned long)addr+sizeof(void*)-1) & (((1UL << 12) << (2))-sizeof(void*)));
}


extern union thread_union init_thread_union;
extern struct task_struct init_task;

extern struct mm_struct init_mm;

extern struct pid_namespace init_pid_ns;
# 1765 "include/linux/sched.h"
extern struct task_struct *find_task_by_pid_type_ns(int type, int pid,
  struct pid_namespace *ns);

extern struct task_struct *find_task_by_vpid(pid_t nr);
extern struct task_struct *find_task_by_pid_ns(pid_t nr,
  struct pid_namespace *ns);

extern void __set_special_pids(struct pid *pid);


extern struct user_struct * alloc_uid(struct user_namespace *, uid_t);
static inline __attribute__((always_inline)) struct user_struct *get_uid(struct user_struct *u)
{
 atomic_add(1, (&u->__count));
 return u;
}
extern void free_uid(struct user_struct *);
extern void switch_uid(struct user_struct *);
extern void release_uids(struct user_namespace *ns);



extern void do_timer(unsigned long ticks);

extern int wake_up_state(struct task_struct *tsk, unsigned int state);
extern int wake_up_process(struct task_struct *tsk);
extern void wake_up_new_task(struct task_struct *tsk,
    unsigned long clone_flags);



 static inline __attribute__((always_inline)) void kick_process(struct task_struct *tsk __attribute__ ((unused))) { }

extern void sched_fork(struct task_struct *p, int clone_flags);
extern void sched_dead(struct task_struct *p);

extern int in_group_p(gid_t);
extern int in_egroup_p(gid_t);

extern void proc_caches_init(void);
extern void flush_signals(struct task_struct *);
extern void ignore_signals(struct task_struct *);
extern void flush_signal_handlers(struct task_struct *, int force_default);
extern int dequeue_signal(struct task_struct *tsk, sigset_t *mask, siginfo_t *info);

static inline __attribute__((always_inline)) int dequeue_signal_lock(struct task_struct *tsk, sigset_t *mask, siginfo_t *info)
{
 unsigned long flags;
 int ret;

 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); do { do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); __asm__ __volatile__( "raw_local_irq_save\t%0" : "=r" (flags) : : "memory"); do { } while (0); } while (0); do { do { } while (0); (void)0; (void)(&tsk->sighand->siglock); } while (0); } while (0); } while (0);
 ret = dequeue_signal(tsk, mask, info);
 do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); do { do { ({ unsigned long __dummy; typeof(flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(flags)) { raw_local_irq_restore(flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(flags); } } while (0); do { do { } while (0); (void)0; (void)(&tsk->sighand->siglock); } while (0); } while (0); } while (0);

 return ret;
}

extern void block_all_signals(int (*notifier)(void *priv), void *priv,
         sigset_t *mask);
extern void unblock_all_signals(void);
extern void release_task(struct task_struct * p);
extern int send_sig_info(int, struct siginfo *, struct task_struct *);
extern int force_sigsegv(int, struct task_struct *);
extern int force_sig_info(int, struct siginfo *, struct task_struct *);
extern int __kill_pgrp_info(int sig, struct siginfo *info, struct pid *pgrp);
extern int kill_pid_info(int sig, struct siginfo *info, struct pid *pid);
extern int kill_pid_info_as_uid(int, struct siginfo *, struct pid *, uid_t, uid_t, u32);
extern int kill_pgrp(struct pid *pid, int sig, int priv);
extern int kill_pid(struct pid *pid, int sig, int priv);
extern int kill_proc_info(int, struct siginfo *, pid_t);
extern int do_notify_parent(struct task_struct *, int);
extern void force_sig(int, struct task_struct *);
extern void force_sig_specific(int, struct task_struct *);
extern int send_sig(int, struct task_struct *, int);
extern void zap_other_threads(struct task_struct *p);
extern struct sigqueue *sigqueue_alloc(void);
extern void sigqueue_free(struct sigqueue *);
extern int send_sigqueue(struct sigqueue *, struct task_struct *, int group);
extern int do_sigaction(int, struct k_sigaction *, struct k_sigaction *);
extern int do_sigaltstack(const stack_t *, stack_t *, unsigned long);

static inline __attribute__((always_inline)) int kill_cad_pid(int sig, int priv)
{
 return kill_pid(cad_pid, sig, priv);
}






static inline __attribute__((always_inline)) int is_si_special(const struct siginfo *info)
{
 return info <= ((struct siginfo *) 2);
}



static inline __attribute__((always_inline)) int on_sig_stack(unsigned long sp)
{
 return (sp - get_current()->sas_ss_sp < get_current()->sas_ss_size);
}

static inline __attribute__((always_inline)) int sas_ss_flags(unsigned long sp)
{
 return (get_current()->sas_ss_size == 0 ? 2
  : on_sig_stack(sp) ? 1 : 0);
}




extern struct mm_struct * mm_alloc(void);


extern void __mmdrop(struct mm_struct *);
static inline __attribute__((always_inline)) void mmdrop(struct mm_struct * mm)
{
 if (__builtin_expect(!!((atomic_sub_return(1, (&mm->mm_count)) == 0)), 0))
  __mmdrop(mm);
}


extern void mmput(struct mm_struct *);

extern struct mm_struct *get_task_mm(struct task_struct *task);

extern void mm_release(struct task_struct *, struct mm_struct *);

extern struct mm_struct *dup_mm(struct task_struct *tsk);

extern int copy_thread(int, unsigned long, unsigned long, unsigned long, struct task_struct *, struct pt_regs *);
extern void flush_thread(void);
extern void exit_thread(void);

extern void exit_files(struct task_struct *);
extern void __cleanup_signal(struct signal_struct *);
extern void __cleanup_sighand(struct sighand_struct *);

extern void exit_itimers(struct signal_struct *);
extern void flush_itimer_signals(void);

extern void do_group_exit(int);

extern void daemonize(const char *, ...);
extern int allow_signal(int);
extern int disallow_signal(int);

extern int do_execve(char *, char * *, char * *, struct pt_regs *);
extern long do_fork(unsigned long, unsigned long, struct pt_regs *, unsigned long, int *, int *);
struct task_struct *fork_idle(int);

extern void set_task_comm(struct task_struct *tsk, char *from);
extern char *get_task_comm(char *to, struct task_struct *tsk);




static inline __attribute__((always_inline)) unsigned long wait_task_inactive(struct task_struct *p __attribute__ ((unused)),
            long match_state __attribute__ ((unused)))
{
 return 1;
}
# 1954 "include/linux/sched.h"
static inline __attribute__((always_inline)) int has_group_leader_pid(struct task_struct *p)
{
 return p->pid == p->tgid;
}

static inline __attribute__((always_inline))
int same_thread_group(struct task_struct *p1, struct task_struct *p2)
{
 return p1->tgid == p2->tgid;
}

static inline __attribute__((always_inline)) struct task_struct *next_thread(const struct task_struct *p)
{
 return ({ const typeof( ((struct task_struct *)0)->thread_group ) *__mptr = (({ typeof(p->thread_group.next) _________p1 = (*(volatile typeof(p->thread_group.next) *)&(p->thread_group.next)); do { } while(0); (_________p1); })); (struct task_struct *)( (char *)__mptr - __builtin_offsetof(struct task_struct,thread_group) );})
                                      ;
}

static inline __attribute__((always_inline)) int thread_group_empty(struct task_struct *p)
{
 return list_empty(&p->thread_group);
}
# 1989 "include/linux/sched.h"
static inline __attribute__((always_inline)) void task_lock(struct task_struct *p)
{
 do { do { } while (0); (void)0; (void)(&p->alloc_lock); } while (0);
}

static inline __attribute__((always_inline)) void task_unlock(struct task_struct *p)
{
 do { do { } while (0); (void)0; (void)(&p->alloc_lock); } while (0);
}

extern struct sighand_struct *lock_task_sighand(struct task_struct *tsk,
       unsigned long *flags);

static inline __attribute__((always_inline)) void unlock_task_sighand(struct task_struct *tsk,
      unsigned long *flags)
{
 do { ({ unsigned long __dummy; typeof(*flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); do { do { ({ unsigned long __dummy; typeof(*flags) __dummy2; (void)(&__dummy == &__dummy2); 1; }); if (raw_irqs_disabled_flags(*flags)) { raw_local_irq_restore(*flags); do { } while (0); } else { do { } while (0); raw_local_irq_restore(*flags); } } while (0); do { do { } while (0); (void)0; (void)(&tsk->sighand->siglock); } while (0); } while (0); } while (0);
}






static inline __attribute__((always_inline)) void setup_thread_stack(struct task_struct *p, struct task_struct *org)
{
 *((struct thread_info *)(p)->stack) = *((struct thread_info *)(org)->stack);
 ((struct thread_info *)(p)->stack)->task = p;
}

static inline __attribute__((always_inline)) unsigned long *end_of_stack(struct task_struct *p)
{
 return (unsigned long *)(((struct thread_info *)(p)->stack) + 1);
}



static inline __attribute__((always_inline)) int object_is_on_stack(void *obj)
{
 void *stack = ((get_current())->stack);

 return (obj >= stack) && (obj < (stack + ((1UL << 12) << (2))));
}

extern void thread_info_cache_init(void);




static inline __attribute__((always_inline)) void set_tsk_thread_flag(struct task_struct *tsk, int flag)
{
 set_ti_thread_flag(((struct thread_info *)(tsk)->stack), flag);
}

static inline __attribute__((always_inline)) void clear_tsk_thread_flag(struct task_struct *tsk, int flag)
{
 clear_ti_thread_flag(((struct thread_info *)(tsk)->stack), flag);
}

static inline __attribute__((always_inline)) int test_and_set_tsk_thread_flag(struct task_struct *tsk, int flag)
{
 return test_and_set_ti_thread_flag(((struct thread_info *)(tsk)->stack), flag);
}

static inline __attribute__((always_inline)) int test_and_clear_tsk_thread_flag(struct task_struct *tsk, int flag)
{
 return test_and_clear_ti_thread_flag(((struct thread_info *)(tsk)->stack), flag);
}

static inline __attribute__((always_inline)) int test_tsk_thread_flag(struct task_struct *tsk, int flag)
{
 return test_ti_thread_flag(((struct thread_info *)(tsk)->stack), flag);
}

static inline __attribute__((always_inline)) void set_tsk_need_resched(struct task_struct *tsk)
{
 set_tsk_thread_flag(tsk,2);
}

static inline __attribute__((always_inline)) void clear_tsk_need_resched(struct task_struct *tsk)
{
 clear_tsk_thread_flag(tsk,2);
}

static inline __attribute__((always_inline)) int test_tsk_need_resched(struct task_struct *tsk)
{
 return __builtin_expect(!!(test_tsk_thread_flag(tsk,2)), 0);
}

static inline __attribute__((always_inline)) int signal_pending(struct task_struct *p)
{
 return __builtin_expect(!!(test_tsk_thread_flag(p,1)), 0);
}

extern int __fatal_signal_pending(struct task_struct *p);

static inline __attribute__((always_inline)) int fatal_signal_pending(struct task_struct *p)
{
 return signal_pending(p) && __fatal_signal_pending(p);
}

static inline __attribute__((always_inline)) int signal_pending_state(long state, struct task_struct *p)
{
 if (!(state & (1 | 128)))
  return 0;
 if (!signal_pending(p))
  return 0;

 return (state & 1) || __fatal_signal_pending(p);
}

static inline __attribute__((always_inline)) int need_resched(void)
{
 return __builtin_expect(!!(test_ti_thread_flag(__current_thread_info, 2)), 0);
}
# 2112 "include/linux/sched.h"
extern int _cond_resched(void);






static inline __attribute__((always_inline)) int cond_resched(void)
{
 return _cond_resched();
}

extern int cond_resched_lock(spinlock_t * lock);
extern int cond_resched_softirq(void);
static inline __attribute__((always_inline)) int cond_resched_bkl(void)
{
 return _cond_resched();
}






static inline __attribute__((always_inline)) int spin_needbreak(spinlock_t *lock __attribute__ ((unused)))
{



 return 0;

}





extern int thread_group_cputime_alloc(struct task_struct *);
extern void thread_group_cputime(struct task_struct *, struct task_cputime *);

static inline __attribute__((always_inline)) void thread_group_cputime_init(struct signal_struct *sig)
{
 sig->cputime.totals = ((void *)0);
}

static inline __attribute__((always_inline)) int thread_group_cputime_clone_thread(struct task_struct *curr)
{
 if (curr->signal->cputime.totals)
  return 0;
 return thread_group_cputime_alloc(curr);
}

static inline __attribute__((always_inline)) void thread_group_cputime_free(struct signal_struct *sig)
{
 percpu_free((sig->cputime.totals));
}







extern void recalc_sigpending_and_wake(struct task_struct *t);
extern void recalc_sigpending(void);

extern void signal_wake_up(struct task_struct *t, int resume_stopped);
# 2194 "include/linux/sched.h"
static inline __attribute__((always_inline)) unsigned int task_cpu(const struct task_struct *p __attribute__ ((unused)))
{
 return 0;
}

static inline __attribute__((always_inline)) void set_task_cpu(struct task_struct *p __attribute__ ((unused)), unsigned int cpu __attribute__ ((unused)))
{
}



extern void arch_pick_mmap_layout(struct mm_struct *mm);






static inline __attribute__((always_inline)) void
__trace_special(void *__tr __attribute__ ((unused)), void *__data __attribute__ ((unused)),
  unsigned long arg1 __attribute__ ((unused)), unsigned long arg2 __attribute__ ((unused)), unsigned long arg3 __attribute__ ((unused)))
{
}


extern long sched_setaffinity(pid_t pid, const cpumask_t *new_mask);
extern long sched_getaffinity(pid_t pid, cpumask_t *mask);

extern int sched_mc_power_savings, sched_smt_power_savings;

extern void normalize_rt_tasks(void);
# 2271 "include/linux/sched.h"
static inline __attribute__((always_inline)) void add_rchar(struct task_struct *tsk __attribute__ ((unused)), ssize_t amt __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void add_wchar(struct task_struct *tsk __attribute__ ((unused)), ssize_t amt __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void inc_syscr(struct task_struct *tsk __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void inc_syscw(struct task_struct *tsk __attribute__ ((unused)))
{
}
# 2296 "include/linux/sched.h"
static inline __attribute__((always_inline)) void mm_update_next_owner(struct mm_struct *mm __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void mm_init_owner(struct mm_struct *mm __attribute__ ((unused)), struct task_struct *p __attribute__ ((unused)))
{
}
# 12 "arch/mips/kernel/signal.c" 2
# 1 "include/linux/mm.h" 1
# 10 "include/linux/mm.h"
# 1 "include/linux/mmdebug.h" 1



# 1 "include/linux/autoconf.h" 1
# 5 "include/linux/mmdebug.h" 2
# 11 "include/linux/mm.h" 2



# 1 "include/linux/debug_locks.h" 1





struct task_struct;

extern int debug_locks;
extern int debug_locks_silent;




extern int debug_locks_off(void);
# 40 "include/linux/debug_locks.h"
struct task_struct;
# 49 "include/linux/debug_locks.h"
static inline __attribute__((always_inline)) void debug_show_all_locks(void)
{
}

static inline __attribute__((always_inline)) void __debug_show_held_locks(struct task_struct *task __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void debug_show_held_locks(struct task_struct *task __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void
debug_check_no_locks_freed(const void *from __attribute__ ((unused)), unsigned long len __attribute__ ((unused)))
{
}

static inline __attribute__((always_inline)) void
debug_check_no_locks_held(struct task_struct *task __attribute__ ((unused)))
{
}
# 15 "include/linux/mm.h" 2


struct mempolicy;
struct anon_vma;
struct file_ra_state;
struct user_struct;
struct writeback_control;


extern unsigned long max_mapnr;


extern unsigned long num_physpages;
extern void * high_memory;
extern int page_cluster;


extern int sysctl_legacy_va_layout;




extern unsigned long mmap_min_addr;


# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h" 1
# 12 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-32.h" 1
# 17 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-32.h"
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fixmap.h" 1
# 47 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fixmap.h"
enum fixed_addresses {

 FIX_CMAP_BEGIN,



 FIX_CMAP_END = FIX_CMAP_BEGIN + 8,






 __end_of_fixed_addresses
};
# 81 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fixmap.h"
extern void __this_fixmap_does_not_exist(void);






static inline __attribute__((always_inline)) unsigned long fix_to_virt(const unsigned int idx)
{
# 99 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fixmap.h"
 if (idx >= __end_of_fixed_addresses)
  __this_fixmap_does_not_exist();

        return (((unsigned long)(long)(int)0xfffe0000) - ((idx) << 12));
}

static inline __attribute__((always_inline)) unsigned long virt_to_fix(const unsigned long vaddr)
{
 __BUG_ON((unsigned long)(vaddr >= ((unsigned long)(long)(int)0xfffe0000) || vaddr < (((unsigned long)(long)(int)0xfffe0000) - (__end_of_fixed_addresses << 12))));
 return ((((unsigned long)(long)(int)0xfffe0000) - ((vaddr)&(~((1 << 12) - 1)))) >> 12);
}




extern void fixrange_init(unsigned long start, unsigned long end,
        pgd_t *pgd_base);
# 18 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-32.h" 2

# 1 "include/asm-generic/pgtable-nopmd.h" 1





# 1 "include/asm-generic/pgtable-nopud.h" 1
# 13 "include/asm-generic/pgtable-nopud.h"
typedef struct { pgd_t pgd; } pud_t;
# 25 "include/asm-generic/pgtable-nopud.h"
static inline __attribute__((always_inline)) int pgd_none(pgd_t pgd __attribute__((unused))) { return 0; }
static inline __attribute__((always_inline)) int pgd_bad(pgd_t pgd __attribute__((unused))) { return 0; }
static inline __attribute__((always_inline)) int pgd_present(pgd_t pgd __attribute__((unused))) { return 1; }
static inline __attribute__((always_inline)) void pgd_clear(pgd_t *pgd __attribute__((unused))) { }
# 38 "include/asm-generic/pgtable-nopud.h"
static inline __attribute__((always_inline)) pud_t * pud_offset(pgd_t * pgd, unsigned long address __attribute__((unused)))
{
 return (pud_t *)pgd;
}
# 7 "include/asm-generic/pgtable-nopmd.h" 2

struct mm_struct;
# 17 "include/asm-generic/pgtable-nopmd.h"
typedef struct { pud_t pud; } pmd_t;
# 29 "include/asm-generic/pgtable-nopmd.h"
static inline __attribute__((always_inline)) int pud_none(pud_t pud __attribute__((unused))) { return 0; }
static inline __attribute__((always_inline)) int pud_bad(pud_t pud __attribute__((unused))) { return 0; }
static inline __attribute__((always_inline)) int pud_present(pud_t pud __attribute__((unused))) { return 1; }
static inline __attribute__((always_inline)) void pud_clear(pud_t *pud __attribute__((unused))) { }
# 43 "include/asm-generic/pgtable-nopmd.h"
static inline __attribute__((always_inline)) pmd_t * pmd_offset(pud_t * pud, unsigned long address __attribute__((unused)))
{
 return (pmd_t *)pud;
}
# 59 "include/asm-generic/pgtable-nopmd.h"
static inline __attribute__((always_inline)) void pmd_free(struct mm_struct *mm __attribute__((unused)), pmd_t *pmd __attribute__((unused)))
{
}
# 20 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-32.h" 2




extern void add_wired_entry(unsigned long entrylo0, unsigned long entrylo1,
          unsigned long entryhi, unsigned long pagemask);
# 34 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-32.h"
extern int add_temporary_entry(unsigned long entrylo0, unsigned long entrylo1,
          unsigned long entryhi, unsigned long pagemask);
# 86 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable-32.h"
extern void load_pgd(unsigned long pg_dir);

extern pte_t invalid_pte_table[(1UL << 12)/sizeof(pte_t)];




static inline __attribute__((always_inline)) int pmd_none(pmd_t pmd)
{
 return ((((((pmd).pud).pgd).pgd))) == (unsigned long) invalid_pte_table;
}



static inline __attribute__((always_inline)) int pmd_present(pmd_t pmd)
{
 return ((((((pmd).pud).pgd).pgd))) != (unsigned long) invalid_pte_table;
}

static inline __attribute__((always_inline)) void pmd_clear(pmd_t *pmdp)
{
 ((((((*pmdp).pud).pgd).pgd))) = ((unsigned long) invalid_pte_table);
}
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h" 2
# 21 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
struct mm_struct;
struct vm_area_struct;
# 66 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
extern unsigned long _page_cachable_default;






extern unsigned long empty_zero_page;
extern unsigned long zero_page_mask;




extern void paging_init(void);
# 135 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
static inline __attribute__((always_inline)) void set_pte(pte_t *ptep, pte_t pteval)
{
 *ptep = pteval;

 if (((pteval).pte) & (1<<6)) {
  pte_t *buddy = ((pte_t *)((unsigned long)(ptep) ^ sizeof(pte_t)));




  if ((!(((*buddy).pte) & ~(1<<6))))
   ((*buddy).pte) = ((*buddy).pte) | (1<<6);
 }

}


static inline __attribute__((always_inline)) void pte_clear(struct mm_struct *mm __attribute__((unused)), unsigned long addr __attribute__((unused)), pte_t *ptep)
{


 if (((*((pte_t *)((unsigned long)(ptep) ^ sizeof(pte_t)))).pte) & (1<<6))
  set_pte(ptep, ((pte_t) { ((1<<6)) } ));
 else

  set_pte(ptep, ((pte_t) { (0) } ));
}
# 186 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
extern pgd_t swapper_pg_dir[];
# 249 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
static inline __attribute__((always_inline)) int pte_write(pte_t pte) { return ((pte).pte) & (1<<2); }
static inline __attribute__((always_inline)) int pte_dirty(pte_t pte) { return ((pte).pte) & (1<<4); }
static inline __attribute__((always_inline)) int pte_young(pte_t pte) { return ((pte).pte) & (1<<3); }
static inline __attribute__((always_inline)) int pte_file(pte_t pte) { return ((pte).pte) & (1<<4); }

static inline __attribute__((always_inline)) pte_t pte_wrprotect(pte_t pte)
{
 ((pte).pte) &= ~((1<<2) | (1<<8));
 return pte;
}

static inline __attribute__((always_inline)) pte_t pte_mkclean(pte_t pte)
{
 ((pte).pte) &= ~((1<<4)|(1<<8));
 return pte;
}

static inline __attribute__((always_inline)) pte_t pte_mkold(pte_t pte)
{
 ((pte).pte) &= ~((1<<3)|(1<<7));
 return pte;
}

static inline __attribute__((always_inline)) pte_t pte_mkwrite(pte_t pte)
{
 ((pte).pte) |= (1<<2);
 if (((pte).pte) & (1<<4))
  ((pte).pte) |= (1<<8);
 return pte;
}

static inline __attribute__((always_inline)) pte_t pte_mkdirty(pte_t pte)
{
 ((pte).pte) |= (1<<4);
 if (((pte).pte) & (1<<2))
  ((pte).pte) |= (1<<8);
 return pte;
}

static inline __attribute__((always_inline)) pte_t pte_mkyoung(pte_t pte)
{
 ((pte).pte) |= (1<<3);
 if (((pte).pte) & (1<<1))
  ((pte).pte) |= (1<<7);
 return pte;
}

static inline __attribute__((always_inline)) int pte_special(pte_t pte __attribute__((unused))) { return 0; }
static inline __attribute__((always_inline)) pte_t pte_mkspecial(pte_t pte) { return pte; }
# 307 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
static inline __attribute__((always_inline)) pgprot_t pgprot_noncached(pgprot_t _prot)
{
 unsigned long prot = ((_prot).pgprot);

 prot = (prot & ~(7<<9)) | (2<<9);

 return ((pgprot_t) { (prot) } );
}
# 332 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
static inline __attribute__((always_inline)) pte_t pte_modify(pte_t pte, pgprot_t newprot)
{
 return ((pte_t) { ((((pte).pte) & ((~((1 << 12) - 1)) | (1<<3) | (1<<4) | (7<<9))) | ((newprot).pgprot)) } );
}



extern void __update_tlb(struct vm_area_struct *vma, unsigned long address,
 pte_t pte);
extern void __update_cache(struct vm_area_struct *vma, unsigned long address,
 pte_t pte);

static inline __attribute__((always_inline)) void update_mmu_cache(struct vm_area_struct *vma,
 unsigned long address, pte_t pte)
{
 __update_tlb(vma, address, pte);
 __update_cache(vma, address, pte);
}
# 370 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h"
# 1 "include/asm-generic/pgtable.h" 1
# 94 "include/asm-generic/pgtable.h"
struct mm_struct;
static inline __attribute__((always_inline)) void ptep_set_wrprotect(struct mm_struct *mm __attribute__ ((unused)), unsigned long address __attribute__((unused)), pte_t *ptep)
{
 pte_t old_pte = *ptep;
 set_pte(ptep, pte_wrprotect(old_pte));
}
# 162 "include/asm-generic/pgtable.h"
void pgd_clear_bad(pgd_t *);
void pud_clear_bad(pud_t *);
void pmd_clear_bad(pmd_t *);

static inline __attribute__((always_inline)) int pgd_none_or_clear_bad(pgd_t *pgd)
{
 if (pgd_none(*pgd))
  return 1;
 if (__builtin_expect(!!(pgd_bad(*pgd)), 0)) {
  pgd_clear_bad(pgd);
  return 1;
 }
 return 0;
}

static inline __attribute__((always_inline)) int pud_none_or_clear_bad(pud_t *pud)
{
 if (pud_none(*pud))
  return 1;
 if (__builtin_expect(!!(pud_bad(*pud)), 0)) {
  pud_clear_bad(pud);
  return 1;
 }
 return 0;
}

static inline __attribute__((always_inline)) int pmd_none_or_clear_bad(pmd_t *pmd)
{
 if (pmd_none(*pmd))
  return 1;
 if (__builtin_expect(!!((((((((*pmd).pud).pgd).pgd))) & ~(~((1 << 12) - 1)))), 0)) {
  pmd_clear_bad(pmd);
  return 1;
 }
 return 0;
}

static inline __attribute__((always_inline)) pte_t __ptep_modify_prot_start(struct mm_struct *mm __attribute__ ((unused)),
          unsigned long addr __attribute__ ((unused)),
          pte_t *ptep)
{





 return ({ pte_t __pte = *(ptep); pte_clear((mm), (addr), (ptep)); __pte; });
}

static inline __attribute__((always_inline)) void __ptep_modify_prot_commit(struct mm_struct *mm __attribute__ ((unused)),
          unsigned long addr __attribute__((unused)),
          pte_t *ptep, pte_t pte)
{




 set_pte(ptep, pte);
}
# 237 "include/asm-generic/pgtable.h"
static inline __attribute__((always_inline)) pte_t ptep_modify_prot_start(struct mm_struct *mm,
        unsigned long addr,
        pte_t *ptep)
{
 return __ptep_modify_prot_start(mm, addr, ptep);
}





static inline __attribute__((always_inline)) void ptep_modify_prot_commit(struct mm_struct *mm,
        unsigned long addr,
        pte_t *ptep, pte_t pte)
{
 __ptep_modify_prot_commit(mm, addr, ptep, pte);
}
# 371 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/pgtable.h" 2
# 41 "include/linux/mm.h" 2
# 57 "include/linux/mm.h"
extern struct kmem_cache *vm_area_cachep;






struct vm_list_struct {
 struct vm_list_struct *next;
 struct vm_area_struct *vma;
};
# 143 "include/linux/mm.h"
extern pgprot_t protection_map[16];
# 158 "include/linux/mm.h"
struct vm_fault {
 unsigned int flags;
 unsigned long pgoff;
 void *virtual_address;

 struct page *page;




};






struct vm_operations_struct {
 void (*open)(struct vm_area_struct * area);
 void (*close)(struct vm_area_struct * area);
 int (*fault)(struct vm_area_struct *vma, struct vm_fault *vmf);



 int (*page_mkwrite)(struct vm_area_struct *vma, struct page *page);




 int (*access)(struct vm_area_struct *vma, unsigned long addr,
        void *buf, int len, int write);
# 214 "include/linux/mm.h"
};

struct mmu_gather;
struct inode;
# 226 "include/linux/mm.h"
# 1 "include/linux/page-flags.h" 1
# 72 "include/linux/page-flags.h"
enum pageflags {
 PG_locked,
 PG_error,
 PG_referenced,
 PG_uptodate,
 PG_dirty,
 PG_lru,
 PG_active,
 PG_slab,
 PG_owner_priv_1,
 PG_arch_1,
 PG_reserved,
 PG_private,
 PG_writeback,

 PG_head,
 PG_tail,



 PG_swapcache,
 PG_mappedtodisk,
 PG_reclaim,
 PG_buddy,
 PG_swapbacked,







 __NR_PAGEFLAGS,


 PG_checked = PG_owner_priv_1,


 PG_pinned = PG_owner_priv_1,
 PG_savepinned = PG_dirty,


 PG_slob_page = PG_active,
 PG_slob_free = PG_private,


 PG_slub_frozen = PG_active,
 PG_slub_debug = PG_error,
};
# 181 "include/linux/page-flags.h"
struct page;

static inline __attribute__((always_inline)) int PageLocked(struct page *page) { return test_bit(PG_locked, &page->flags); }
static inline __attribute__((always_inline)) int PageError(struct page *page) { return test_bit(PG_error, &page->flags); } static inline __attribute__((always_inline)) void SetPageError(struct page *page) { set_bit(PG_error, &page->flags); } static inline __attribute__((always_inline)) void ClearPageError(struct page *page) { clear_bit(PG_error, &page->flags); }
static inline __attribute__((always_inline)) int PageReferenced(struct page *page) { return test_bit(PG_referenced, &page->flags); } static inline __attribute__((always_inline)) void SetPageReferenced(struct page *page) { set_bit(PG_referenced, &page->flags); } static inline __attribute__((always_inline)) void ClearPageReferenced(struct page *page) { clear_bit(PG_referenced, &page->flags); } static inline __attribute__((always_inline)) int TestClearPageReferenced(struct page *page) { return test_and_clear_bit(PG_referenced, &page->flags); }
static inline __attribute__((always_inline)) int PageDirty(struct page *page) { return test_bit(PG_dirty, &page->flags); } static inline __attribute__((always_inline)) void SetPageDirty(struct page *page) { set_bit(PG_dirty, &page->flags); } static inline __attribute__((always_inline)) void ClearPageDirty(struct page *page) { clear_bit(PG_dirty, &page->flags); } static inline __attribute__((always_inline)) int TestSetPageDirty(struct page *page) { return test_and_set_bit(PG_dirty, &page->flags); } static inline __attribute__((always_inline)) int TestClearPageDirty(struct page *page) { return test_and_clear_bit(PG_dirty, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageDirty(struct page *page) { __clear_bit(PG_dirty, &page->flags); }
static inline __attribute__((always_inline)) int PageLRU(struct page *page) { return test_bit(PG_lru, &page->flags); } static inline __attribute__((always_inline)) void SetPageLRU(struct page *page) { set_bit(PG_lru, &page->flags); } static inline __attribute__((always_inline)) void ClearPageLRU(struct page *page) { clear_bit(PG_lru, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageLRU(struct page *page) { __clear_bit(PG_lru, &page->flags); }
static inline __attribute__((always_inline)) int PageActive(struct page *page) { return test_bit(PG_active, &page->flags); } static inline __attribute__((always_inline)) void SetPageActive(struct page *page) { set_bit(PG_active, &page->flags); } static inline __attribute__((always_inline)) void ClearPageActive(struct page *page) { clear_bit(PG_active, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageActive(struct page *page) { __clear_bit(PG_active, &page->flags); }
 static inline __attribute__((always_inline)) int TestClearPageActive(struct page *page) { return test_and_clear_bit(PG_active, &page->flags); }
static inline __attribute__((always_inline)) int PageSlab(struct page *page) { return test_bit(PG_slab, &page->flags); } static inline __attribute__((always_inline)) void __SetPageSlab(struct page *page) { __set_bit(PG_slab, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageSlab(struct page *page) { __clear_bit(PG_slab, &page->flags); }
static inline __attribute__((always_inline)) int PageChecked(struct page *page) { return test_bit(PG_checked, &page->flags); } static inline __attribute__((always_inline)) void SetPageChecked(struct page *page) { set_bit(PG_checked, &page->flags); } static inline __attribute__((always_inline)) void ClearPageChecked(struct page *page) { clear_bit(PG_checked, &page->flags); }
static inline __attribute__((always_inline)) int PagePinned(struct page *page) { return test_bit(PG_pinned, &page->flags); } static inline __attribute__((always_inline)) void SetPagePinned(struct page *page) { set_bit(PG_pinned, &page->flags); } static inline __attribute__((always_inline)) void ClearPagePinned(struct page *page) { clear_bit(PG_pinned, &page->flags); } static inline __attribute__((always_inline)) int TestSetPagePinned(struct page *page) { return test_and_set_bit(PG_pinned, &page->flags); } static inline __attribute__((always_inline)) int TestClearPagePinned(struct page *page) { return test_and_clear_bit(PG_pinned, &page->flags); }
static inline __attribute__((always_inline)) int PageSavePinned(struct page *page) { return test_bit(PG_savepinned, &page->flags); } static inline __attribute__((always_inline)) void SetPageSavePinned(struct page *page) { set_bit(PG_savepinned, &page->flags); } static inline __attribute__((always_inline)) void ClearPageSavePinned(struct page *page) { clear_bit(PG_savepinned, &page->flags); };
static inline __attribute__((always_inline)) int PageReserved(struct page *page) { return test_bit(PG_reserved, &page->flags); } static inline __attribute__((always_inline)) void SetPageReserved(struct page *page) { set_bit(PG_reserved, &page->flags); } static inline __attribute__((always_inline)) void ClearPageReserved(struct page *page) { clear_bit(PG_reserved, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageReserved(struct page *page) { __clear_bit(PG_reserved, &page->flags); }
static inline __attribute__((always_inline)) int PagePrivate(struct page *page) { return test_bit(PG_private, &page->flags); } static inline __attribute__((always_inline)) void SetPagePrivate(struct page *page) { set_bit(PG_private, &page->flags); } static inline __attribute__((always_inline)) void ClearPagePrivate(struct page *page) { clear_bit(PG_private, &page->flags); } static inline __attribute__((always_inline)) void __ClearPagePrivate(struct page *page) { __clear_bit(PG_private, &page->flags); }
 static inline __attribute__((always_inline)) void __SetPagePrivate(struct page *page) { __set_bit(PG_private, &page->flags); }
static inline __attribute__((always_inline)) int PageSwapBacked(struct page *page) { return test_bit(PG_swapbacked, &page->flags); } static inline __attribute__((always_inline)) void SetPageSwapBacked(struct page *page) { set_bit(PG_swapbacked, &page->flags); } static inline __attribute__((always_inline)) void ClearPageSwapBacked(struct page *page) { clear_bit(PG_swapbacked, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageSwapBacked(struct page *page) { __clear_bit(PG_swapbacked, &page->flags); }

static inline __attribute__((always_inline)) int PageSlobPage(struct page *page) { return test_bit(PG_slob_page, &page->flags); } static inline __attribute__((always_inline)) void __SetPageSlobPage(struct page *page) { __set_bit(PG_slob_page, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageSlobPage(struct page *page) { __clear_bit(PG_slob_page, &page->flags); }
static inline __attribute__((always_inline)) int PageSlobFree(struct page *page) { return test_bit(PG_slob_free, &page->flags); } static inline __attribute__((always_inline)) void __SetPageSlobFree(struct page *page) { __set_bit(PG_slob_free, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageSlobFree(struct page *page) { __clear_bit(PG_slob_free, &page->flags); }

static inline __attribute__((always_inline)) int PageSlubFrozen(struct page *page) { return test_bit(PG_slub_frozen, &page->flags); } static inline __attribute__((always_inline)) void __SetPageSlubFrozen(struct page *page) { __set_bit(PG_slub_frozen, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageSlubFrozen(struct page *page) { __clear_bit(PG_slub_frozen, &page->flags); }
static inline __attribute__((always_inline)) int PageSlubDebug(struct page *page) { return test_bit(PG_slub_debug, &page->flags); } static inline __attribute__((always_inline)) void __SetPageSlubDebug(struct page *page) { __set_bit(PG_slub_debug, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageSlubDebug(struct page *page) { __clear_bit(PG_slub_debug, &page->flags); }





static inline __attribute__((always_inline)) int PageWriteback(struct page *page) { return test_bit(PG_writeback, &page->flags); } static inline __attribute__((always_inline)) int TestSetPageWriteback(struct page *page) { return test_and_set_bit(PG_writeback, &page->flags); } static inline __attribute__((always_inline)) int TestClearPageWriteback(struct page *page) { return test_and_clear_bit(PG_writeback, &page->flags); }
static inline __attribute__((always_inline)) int PageBuddy(struct page *page) { return test_bit(PG_buddy, &page->flags); } static inline __attribute__((always_inline)) void __SetPageBuddy(struct page *page) { __set_bit(PG_buddy, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageBuddy(struct page *page) { __clear_bit(PG_buddy, &page->flags); }
static inline __attribute__((always_inline)) int PageMappedToDisk(struct page *page) { return test_bit(PG_mappedtodisk, &page->flags); } static inline __attribute__((always_inline)) void SetPageMappedToDisk(struct page *page) { set_bit(PG_mappedtodisk, &page->flags); } static inline __attribute__((always_inline)) void ClearPageMappedToDisk(struct page *page) { clear_bit(PG_mappedtodisk, &page->flags); }


static inline __attribute__((always_inline)) int PageReclaim(struct page *page) { return test_bit(PG_reclaim, &page->flags); } static inline __attribute__((always_inline)) void SetPageReclaim(struct page *page) { set_bit(PG_reclaim, &page->flags); } static inline __attribute__((always_inline)) void ClearPageReclaim(struct page *page) { clear_bit(PG_reclaim, &page->flags); } static inline __attribute__((always_inline)) int TestClearPageReclaim(struct page *page) { return test_and_clear_bit(PG_reclaim, &page->flags); }
static inline __attribute__((always_inline)) int PageReadahead(struct page *page) { return test_bit(PG_reclaim, &page->flags); } static inline __attribute__((always_inline)) void SetPageReadahead(struct page *page) { set_bit(PG_reclaim, &page->flags); } static inline __attribute__((always_inline)) void ClearPageReadahead(struct page *page) { clear_bit(PG_reclaim, &page->flags); }
# 224 "include/linux/page-flags.h"
static inline __attribute__((always_inline)) int PageHighMem(struct page *page __attribute__ ((unused))) { return 0; }



static inline __attribute__((always_inline)) int PageSwapCache(struct page *page) { return test_bit(PG_swapcache, &page->flags); } static inline __attribute__((always_inline)) void SetPageSwapCache(struct page *page) { set_bit(PG_swapcache, &page->flags); } static inline __attribute__((always_inline)) void ClearPageSwapCache(struct page *page) { clear_bit(PG_swapcache, &page->flags); }
# 244 "include/linux/page-flags.h"
static inline __attribute__((always_inline)) int PageMlocked(struct page *page __attribute__ ((unused))) { return 0; }
 static inline __attribute__((always_inline)) void SetPageMlocked(struct page *page __attribute__ ((unused))) { } static inline __attribute__((always_inline)) int TestClearPageMlocked(struct page *page __attribute__ ((unused))) { return 0; }

static inline __attribute__((always_inline)) int PageUnevictable(struct page *page __attribute__ ((unused))) { return 0; } static inline __attribute__((always_inline)) int TestClearPageUnevictable(struct page *page __attribute__ ((unused))) { return 0; }
 static inline __attribute__((always_inline)) void SetPageUnevictable(struct page *page __attribute__ ((unused))) { } static inline __attribute__((always_inline)) void ClearPageUnevictable(struct page *page __attribute__ ((unused))) { }
 static inline __attribute__((always_inline)) void __ClearPageUnevictable(struct page *page __attribute__ ((unused))) { }





static inline __attribute__((always_inline)) int PageUncached(struct page *page __attribute__ ((unused))) { return 0; }


static inline __attribute__((always_inline)) int PageUptodate(struct page *page)
{
 int ret = test_bit(PG_uptodate, &(page)->flags);
# 270 "include/linux/page-flags.h"
 if (ret)
  __asm__ __volatile__("		\n" : : :"memory");

 return ret;
}

static inline __attribute__((always_inline)) void __SetPageUptodate(struct page *page)
{
 __asm__ __volatile__("		\n" : : :"memory");
 __set_bit(PG_uptodate, &(page)->flags);
}

static inline __attribute__((always_inline)) void SetPageUptodate(struct page *page)
{
# 296 "include/linux/page-flags.h"
 __asm__ __volatile__("		\n" : : :"memory");
 set_bit(PG_uptodate, &(page)->flags);

}

static inline __attribute__((always_inline)) void ClearPageUptodate(struct page *page) { clear_bit(PG_uptodate, &page->flags); }

extern void cancel_dirty_page(struct page *page, unsigned int account_size);

int test_clear_page_writeback(struct page *page);
int test_set_page_writeback(struct page *page);

static inline __attribute__((always_inline)) void set_page_writeback(struct page *page)
{
 test_set_page_writeback(page);
}
# 320 "include/linux/page-flags.h"
static inline __attribute__((always_inline)) int PageHead(struct page *page) { return test_bit(PG_head, &page->flags); } static inline __attribute__((always_inline)) void __SetPageHead(struct page *page) { __set_bit(PG_head, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageHead(struct page *page) { __clear_bit(PG_head, &page->flags); }
static inline __attribute__((always_inline)) int PageTail(struct page *page) { return test_bit(PG_tail, &page->flags); } static inline __attribute__((always_inline)) void __SetPageTail(struct page *page) { __set_bit(PG_tail, &page->flags); } static inline __attribute__((always_inline)) void __ClearPageTail(struct page *page) { __clear_bit(PG_tail, &page->flags); }

static inline __attribute__((always_inline)) int PageCompound(struct page *page)
{
 return page->flags & ((1L << PG_head) | (1L << PG_tail));

}
# 227 "include/linux/mm.h" 2
# 244 "include/linux/mm.h"
static inline __attribute__((always_inline)) int put_page_testzero(struct page *page)
{
 do { } while (0);
 return (atomic_sub_return(1, (&page->_count)) == 0);
}





static inline __attribute__((always_inline)) int get_page_unless_zero(struct page *page)
{
 return atomic_add_unless((&page->_count), 1, 0);
}


struct page *vmalloc_to_page(const void *addr);
unsigned long vmalloc_to_pfn(const void *addr);







static inline __attribute__((always_inline)) int is_vmalloc_addr(const void *x)
{

 unsigned long addr = (unsigned long)x;

 return addr >= (0xc0000000UL) && addr < ((((unsigned long)(long)(int)0xfffe0000) - (__end_of_fixed_addresses << 12))-2*(1UL << 12));



}

static inline __attribute__((always_inline)) struct page *compound_head(struct page *page)
{
 if (__builtin_expect(!!(PageTail(page)), 0))
  return page->first_page;
 return page;
}

static inline __attribute__((always_inline)) int page_count(struct page *page)
{
 return ((&compound_head(page)->_count)->counter);
}

static inline __attribute__((always_inline)) void get_page(struct page *page)
{
 page = compound_head(page);
 do { } while (0);
 atomic_add(1, (&page->_count));
}

static inline __attribute__((always_inline)) struct page *virt_to_head_page(const void *x)
{
 struct page *page = (mem_map + ((((virt_to_phys(x)) >> 12)) - ((((0UL)) + (1UL << 12)-1) >> 12)));
 return compound_head(page);
}





static inline __attribute__((always_inline)) void init_page_count(struct page *page)
{
 ((&page->_count)->counter = (1));
}

void put_page(struct page *page);
void put_pages_list(struct list_head *pages);

void split_page(struct page *page, unsigned int order);






typedef void compound_page_dtor(struct page *);

static inline __attribute__((always_inline)) void set_compound_page_dtor(struct page *page,
      compound_page_dtor *dtor)
{
 page[1].lru.next = (void *)dtor;
}

static inline __attribute__((always_inline)) compound_page_dtor *get_compound_page_dtor(struct page *page)
{
 return (compound_page_dtor *)page[1].lru.next;
}

static inline __attribute__((always_inline)) int compound_order(struct page *page)
{
 if (!PageHead(page))
  return 0;
 return (unsigned long)page[1].lru.prev;
}

static inline __attribute__((always_inline)) void set_compound_order(struct page *page, unsigned long order)
{
 page[1].lru.prev = (void *)order;
}
# 494 "include/linux/mm.h"
static inline __attribute__((always_inline)) enum zone_type page_zonenum(struct page *page)
{
 return (page->flags >> (((((sizeof(unsigned long)*8) - 0) - 0) - 1) * (1 != 0))) & ((1UL << 1) - 1);
}
# 507 "include/linux/mm.h"
static inline __attribute__((always_inline)) int page_zone_id(struct page *page)
{
 return (page->flags >> ((((((sizeof(unsigned long)*8) - 0) - 0) < ((((sizeof(unsigned long)*8) - 0) - 0) - 1))? (((sizeof(unsigned long)*8) - 0) - 0) : ((((sizeof(unsigned long)*8) - 0) - 0) - 1)) * ((0 + 1) != 0))) & ((1UL << (0 + 1)) - 1);
}

static inline __attribute__((always_inline)) int zone_to_nid(struct zone *zone __attribute__ ((unused)))
{



 return 0;

}




static inline __attribute__((always_inline)) int page_to_nid(struct page *page)
{
 return (page->flags >> ((((sizeof(unsigned long)*8) - 0) - 0) * (0 != 0))) & ((1UL << 0) - 1);
}


static inline __attribute__((always_inline)) struct zone *page_zone(struct page *page)
{
 return &(&contig_page_data)->node_zones[page_zonenum(page)];
}
# 542 "include/linux/mm.h"
static inline __attribute__((always_inline)) void set_page_zone(struct page *page, enum zone_type zone)
{
 page->flags &= ~(((1UL << 1) - 1) << (((((sizeof(unsigned long)*8) - 0) - 0) - 1) * (1 != 0)));
 page->flags |= (zone & ((1UL << 1) - 1)) << (((((sizeof(unsigned long)*8) - 0) - 0) - 1) * (1 != 0));
}

static inline __attribute__((always_inline)) void set_page_node(struct page *page, unsigned long node)
{
 page->flags &= ~(((1UL << 0) - 1) << ((((sizeof(unsigned long)*8) - 0) - 0) * (0 != 0)));
 page->flags |= (node & ((1UL << 0) - 1)) << ((((sizeof(unsigned long)*8) - 0) - 0) * (0 != 0));
}

static inline __attribute__((always_inline)) void set_page_section(struct page *page, unsigned long section)
{
 page->flags &= ~(((1UL << 0) - 1) << (((sizeof(unsigned long)*8) - 0) * (0 != 0)));
 page->flags |= (section & ((1UL << 0) - 1)) << (((sizeof(unsigned long)*8) - 0) * (0 != 0));
}

static inline __attribute__((always_inline)) void set_page_links(struct page *page, enum zone_type zone,
 unsigned long node, unsigned long pfn)
{
 set_page_zone(page, zone);
 set_page_node(page, node);
 set_page_section(page, ((pfn) >> 0));
}





static inline __attribute__((always_inline)) unsigned long round_hint_to_min(unsigned long hint)
{






 return hint;
}




# 1 "include/linux/vmstat.h" 1





# 1 "include/linux/mm.h" 1
# 7 "include/linux/vmstat.h" 2
# 31 "include/linux/vmstat.h"
enum vm_event_item { PGPGIN, PGPGOUT, PSWPIN, PSWPOUT,
  PGALLOC_NORMAL , PGALLOC_MOVABLE,
  PGFREE, PGACTIVATE, PGDEACTIVATE,
  PGFAULT, PGMAJFAULT,
  PGREFILL_NORMAL , PGREFILL_MOVABLE,
  PGSTEAL_NORMAL , PGSTEAL_MOVABLE,
  PGSCAN_KSWAPD_NORMAL , PGSCAN_KSWAPD_MOVABLE,
  PGSCAN_DIRECT_NORMAL , PGSCAN_DIRECT_MOVABLE,
  PGINODESTEAL, SLABS_SCANNED, KSWAPD_STEAL, KSWAPD_INODESTEAL,
  PAGEOUTRUN, ALLOCSTALL, PGROTATED,
# 54 "include/linux/vmstat.h"
  NR_VM_EVENT_ITEMS
};

extern int sysctl_stat_interval;
# 70 "include/linux/vmstat.h"
struct vm_event_state {
 unsigned long event[NR_VM_EVENT_ITEMS];
};

extern __typeof__(struct vm_event_state) per_cpu__vm_event_states;

static inline __attribute__((always_inline)) void __count_vm_event(enum vm_event_item item)
{
 per_cpu__vm_event_states.event[item]++;
}

static inline __attribute__((always_inline)) void count_vm_event(enum vm_event_item item)
{
 (*({ extern int simple_identifier_vm_event_states(void); do { } while (0); &per_cpu__vm_event_states; })).event[item]++;
 do { } while (0);
}

static inline __attribute__((always_inline)) void __count_vm_events(enum vm_event_item item, long delta)
{
 per_cpu__vm_event_states.event[item] += delta;
}

static inline __attribute__((always_inline)) void count_vm_events(enum vm_event_item item, long delta)
{
 (*({ extern int simple_identifier_vm_event_states(void); do { } while (0); &per_cpu__vm_event_states; })).event[item] += delta;
 do { } while (0);
}

extern void all_vm_events(unsigned long *);

extern void vm_events_fold_cpu(int cpu);
# 138 "include/linux/vmstat.h"
extern atomic_long_t vm_stat[NR_VM_ZONE_STAT_ITEMS];

static inline __attribute__((always_inline)) void zone_page_state_add(long x, struct zone *zone,
     enum zone_stat_item item)
{
 atomic_long_add(x, &zone->vm_stat[item]);
 atomic_long_add(x, &vm_stat[item]);
}

static inline __attribute__((always_inline)) unsigned long global_page_state(enum zone_stat_item item)
{
 long x = atomic_long_read(&vm_stat[item]);




 return x;
}

static inline __attribute__((always_inline)) unsigned long zone_page_state(struct zone *zone,
     enum zone_stat_item item)
{
 long x = atomic_long_read(&zone->vm_stat[item]);




 return x;
}

extern unsigned long global_lru_pages(void);

static inline __attribute__((always_inline)) unsigned long zone_lru_pages(struct zone *zone)
{
 return (zone_page_state(zone, NR_ACTIVE_ANON)
  + zone_page_state(zone, NR_ACTIVE_FILE)
  + zone_page_state(zone, NR_INACTIVE_ANON)
  + zone_page_state(zone, NR_INACTIVE_FILE));
}
# 220 "include/linux/vmstat.h"
static inline __attribute__((always_inline)) void zap_zone_vm_stats(struct zone *zone)
{
 memset(zone->vm_stat, 0, sizeof(zone->vm_stat));
}

extern void inc_zone_state(struct zone *, enum zone_stat_item);
# 248 "include/linux/vmstat.h"
static inline __attribute__((always_inline)) void __mod_zone_page_state(struct zone *zone,
   enum zone_stat_item item, int delta)
{
 zone_page_state_add(delta, zone, item);
}

static inline __attribute__((always_inline)) void __inc_zone_state(struct zone *zone, enum zone_stat_item item)
{
 atomic_long_inc(&zone->vm_stat[item]);
 atomic_long_inc(&vm_stat[item]);
}

static inline __attribute__((always_inline)) void __inc_zone_page_state(struct page *page,
   enum zone_stat_item item)
{
 __inc_zone_state(page_zone(page), item);
}

static inline __attribute__((always_inline)) void __dec_zone_state(struct zone *zone, enum zone_stat_item item)
{
 atomic_long_dec(&zone->vm_stat[item]);
 atomic_long_dec(&vm_stat[item]);
}

static inline __attribute__((always_inline)) void __dec_zone_page_state(struct page *page,
   enum zone_stat_item item)
{
 __dec_zone_state(page_zone(page), item);
}
# 286 "include/linux/vmstat.h"
static inline __attribute__((always_inline)) void refresh_cpu_vm_stats(int cpu __attribute__ ((unused))) { }
# 587 "include/linux/mm.h" 2

static inline __attribute__((always_inline)) __attribute__((always_inline)) void *lowmem_page_address(struct page *page)
{
 return ((void *)((unsigned long)(((unsigned long)((page) - mem_map) + ((((0UL)) + (1UL << 12)-1) >> 12)) << 12) + ((0x80000000UL) + (0UL)) - (0UL)));
}
# 629 "include/linux/mm.h"
extern struct address_space swapper_space;
static inline __attribute__((always_inline)) struct address_space *page_mapping(struct page *page)
{
 struct address_space *mapping = page->mapping;

 do { } while (0);

 if (__builtin_expect(!!(PageSwapCache(page)), 0))
  mapping = &swapper_space;
 else

 if (__builtin_expect(!!((unsigned long)mapping & 1), 0))
  mapping = ((void *)0);
 return mapping;
}

static inline __attribute__((always_inline)) int PageAnon(struct page *page)
{
 return ((unsigned long)page->mapping & 1) != 0;
}





static inline __attribute__((always_inline)) unsigned long page_index(struct page *page)
{
 if (__builtin_expect(!!(PageSwapCache(page)), 0))
  return ((page)->private);
 return page->index;
}






static inline __attribute__((always_inline)) void reset_page_mapcount(struct page *page)
{
 ((&(page)->_mapcount)->counter = (-1));
}

static inline __attribute__((always_inline)) int page_mapcount(struct page *page)
{
 return ((&(page)->_mapcount)->counter) + 1;
}




static inline __attribute__((always_inline)) int page_mapped(struct page *page)
{
 return ((&(page)->_mapcount)->counter) >= 0;
}
# 704 "include/linux/mm.h"
extern void show_free_areas(void);


extern int shmem_lock(struct file *file, int lock, struct user_struct *user);







struct file *shmem_file_setup(char *name, loff_t size, unsigned long flags);

int shmem_zero_setup(struct vm_area_struct *);
# 727 "include/linux/mm.h"
extern int can_do_mlock(void);
extern int user_shm_lock(size_t, struct user_struct *);
extern void user_shm_unlock(size_t, struct user_struct *);




struct zap_details {
 struct vm_area_struct *nonlinear_vma;
 struct address_space *check_mapping;
 unsigned long first_index;
 unsigned long last_index;
 spinlock_t *i_mmap_lock;
 unsigned long truncate_count;
};

struct page *vm_normal_page(struct vm_area_struct *vma, unsigned long addr,
  pte_t pte);

int zap_vma_ptes(struct vm_area_struct *vma, unsigned long address,
  unsigned long size);
unsigned long zap_page_range(struct vm_area_struct *vma, unsigned long address,
  unsigned long size, struct zap_details *);
unsigned long unmap_vmas(struct mmu_gather **tlb,
  struct vm_area_struct *start_vma, unsigned long start_addr,
  unsigned long end_addr, unsigned long *nr_accounted,
  struct zap_details *);
# 765 "include/linux/mm.h"
struct mm_walk {
 int (*pgd_entry)(pgd_t *, unsigned long, unsigned long, struct mm_walk *);
 int (*pud_entry)(pud_t *, unsigned long, unsigned long, struct mm_walk *);
 int (*pmd_entry)(pmd_t *, unsigned long, unsigned long, struct mm_walk *);
 int (*pte_entry)(pte_t *, unsigned long, unsigned long, struct mm_walk *);
 int (*pte_hole)(unsigned long, unsigned long, struct mm_walk *);
 struct mm_struct *mm;
 void *private;
};

int walk_page_range(unsigned long addr, unsigned long end,
  struct mm_walk *walk);
void free_pgd_range(struct mmu_gather *tlb, unsigned long addr,
  unsigned long end, unsigned long floor, unsigned long ceiling);
int copy_page_range(struct mm_struct *dst, struct mm_struct *src,
   struct vm_area_struct *vma);
void unmap_mapping_range(struct address_space *mapping,
  loff_t const holebegin, loff_t const holelen, int even_cows);
int generic_access_phys(struct vm_area_struct *vma, unsigned long addr,
   void *buf, int len, int write);

static inline __attribute__((always_inline)) void unmap_shared_mapping_range(struct address_space *mapping,
  loff_t const holebegin, loff_t const holelen)
{
 unmap_mapping_range(mapping, holebegin, holelen, 0);
}

extern int vmtruncate(struct inode * inode, loff_t offset);
extern int vmtruncate_range(struct inode * inode, loff_t offset, loff_t end);


extern int handle_mm_fault(struct mm_struct *mm, struct vm_area_struct *vma,
   unsigned long address, int write_access);
# 809 "include/linux/mm.h"
extern int make_pages_present(unsigned long addr, unsigned long end);
extern int access_process_vm(struct task_struct *tsk, unsigned long addr, void *buf, int len, int write);

int get_user_pages(struct task_struct *tsk, struct mm_struct *mm, unsigned long start,
  int len, int write, int force, struct page **pages, struct vm_area_struct **vmas);

extern int try_to_release_page(struct page * page, gfp_t gfp_mask);
extern void do_invalidatepage(struct page *page, unsigned long offset);

int __set_page_dirty_nobuffers(struct page *page);
int __set_page_dirty_no_writeback(struct page *page);
int redirty_page_for_writepage(struct writeback_control *wbc,
    struct page *page);
int set_page_dirty(struct page *page);
int set_page_dirty_lock(struct page *page);
int clear_page_dirty_for_io(struct page *page);

extern unsigned long move_page_tables(struct vm_area_struct *vma,
  unsigned long old_addr, struct vm_area_struct *new_vma,
  unsigned long new_addr, unsigned long len);
extern unsigned long do_mremap(unsigned long addr,
          unsigned long old_len, unsigned long new_len,
          unsigned long flags, unsigned long new_addr);
extern int mprotect_fixup(struct vm_area_struct *vma,
     struct vm_area_struct **pprev, unsigned long start,
     unsigned long end, unsigned long newflags);
# 846 "include/linux/mm.h"
int get_user_pages_fast(unsigned long start, int nr_pages, int write,
   struct page **pages);
# 864 "include/linux/mm.h"
struct shrinker {
 int (*shrink)(int nr_to_scan, gfp_t gfp_mask);
 int seeks;


 struct list_head list;
 long nr;
};

extern void register_shrinker(struct shrinker *);
extern void unregister_shrinker(struct shrinker *);

int vma_wants_writenotify(struct vm_area_struct *vma);

extern pte_t *get_locked_pte(struct mm_struct *mm, unsigned long addr, spinlock_t **ptl);


static inline __attribute__((always_inline)) int __pud_alloc(struct mm_struct *mm __attribute__ ((unused)), pgd_t *pgd __attribute__ ((unused)),
      unsigned long address __attribute__ ((unused)))
{
 return 0;
}





static inline __attribute__((always_inline)) int __pmd_alloc(struct mm_struct *mm __attribute__ ((unused)), pud_t *pud __attribute__ ((unused)),
      unsigned long address __attribute__ ((unused)))
{
 return 0;
}




int __pte_alloc(struct mm_struct *mm, pmd_t *pmd, unsigned long address);
int __pte_alloc_kernel(pmd_t *pmd, unsigned long address);






static inline __attribute__((always_inline)) pud_t *pud_alloc(struct mm_struct *mm, pgd_t *pgd, unsigned long address)
{
 return (__builtin_expect(!!(pgd_none(*pgd)), 0) && __pud_alloc(mm, pgd, address))?
  ((void *)0): pud_offset(pgd, address);
}

static inline __attribute__((always_inline)) pmd_t *pmd_alloc(struct mm_struct *mm, pud_t *pud, unsigned long address)
{
 return (__builtin_expect(!!(pud_none(*pud)), 0) && __pmd_alloc(mm, pud, address))?
  ((void *)0): pmd_offset(pud, address);
}
# 943 "include/linux/mm.h"
static inline __attribute__((always_inline)) void pgtable_page_ctor(struct page *page)
{
 do {} while (0);
 __inc_zone_page_state(page, NR_PAGETABLE);
}

static inline __attribute__((always_inline)) void pgtable_page_dtor(struct page *page)
{
 do {} while (0);
 __dec_zone_page_state(page, NR_PAGETABLE);
}
# 981 "include/linux/mm.h"
extern void free_area_init(unsigned long * zones_size);
extern void free_area_init_node(int nid, unsigned long * zones_size,
  unsigned long zone_start_pfn, unsigned long *zholes_size);
# 1012 "include/linux/mm.h"
extern void free_area_init_nodes(unsigned long *max_zone_pfn);
extern void add_active_range(unsigned int nid, unsigned long start_pfn,
     unsigned long end_pfn);
extern void remove_active_range(unsigned int nid, unsigned long start_pfn,
     unsigned long end_pfn);
extern void push_node_boundaries(unsigned int nid, unsigned long start_pfn,
     unsigned long end_pfn);
extern void remove_all_active_ranges(void);
extern unsigned long absent_pages_in_range(unsigned long start_pfn,
      unsigned long end_pfn);
extern void get_pfn_range_for_nid(unsigned int nid,
   unsigned long *start_pfn, unsigned long *end_pfn);
extern unsigned long find_min_pfn_with_active_regions(void);
extern void free_bootmem_with_active_regions(int nid,
      unsigned long max_low_pfn);
typedef int (*work_fn_t)(unsigned long, unsigned long, void *);
extern void work_with_active_regions(int nid, work_fn_t work_fn, void *data);
extern void sparse_memory_present_with_active_regions(int nid);
# 1040 "include/linux/mm.h"
extern int __attribute__ ((__section__(".meminit.text"))) __attribute__((__cold__)) early_pfn_to_nid(unsigned long pfn);






extern void set_dma_reserve(unsigned long new_dma_reserve);
extern void memmap_init_zone(unsigned long, int, unsigned long,
    unsigned long, enum memmap_context);
extern void setup_per_zone_pages_min(void);
extern void mem_init(void);
extern void show_mem(void);
extern void si_meminfo(struct sysinfo * val);
extern void si_meminfo_node(struct sysinfo *val, int nid);
extern int after_bootmem;




static inline __attribute__((always_inline)) void setup_per_cpu_pageset(void) {}



void vma_prio_tree_add(struct vm_area_struct *, struct vm_area_struct *old);
void vma_prio_tree_insert(struct vm_area_struct *, struct prio_tree_root *);
void vma_prio_tree_remove(struct vm_area_struct *, struct prio_tree_root *);
struct vm_area_struct *vma_prio_tree_next(struct vm_area_struct *vma,
 struct prio_tree_iter *iter);





static inline __attribute__((always_inline)) void vma_nonlinear_insert(struct vm_area_struct *vma,
     struct list_head *list)
{
 vma->shared.vm_set.parent = ((void *)0);
 list_add_tail(&vma->shared.vm_set.list, list);
}


extern int __vm_enough_memory(struct mm_struct *mm, long pages, int cap_sys_admin);
extern void vma_adjust(struct vm_area_struct *vma, unsigned long start,
 unsigned long end, unsigned long pgoff, struct vm_area_struct *insert);
extern struct vm_area_struct *vma_merge(struct mm_struct *,
 struct vm_area_struct *prev, unsigned long addr, unsigned long end,
 unsigned long vm_flags, struct anon_vma *, struct file *, unsigned long,
 struct mempolicy *);
extern struct anon_vma *find_mergeable_anon_vma(struct vm_area_struct *);
extern int split_vma(struct mm_struct *,
 struct vm_area_struct *, unsigned long addr, int new_below);
extern int insert_vm_struct(struct mm_struct *, struct vm_area_struct *);
extern void __vma_link_rb(struct mm_struct *, struct vm_area_struct *,
 struct rb_node **, struct rb_node *);
extern void unlink_file_vma(struct vm_area_struct *);
extern struct vm_area_struct *copy_vma(struct vm_area_struct **,
 unsigned long addr, unsigned long len, unsigned long pgoff);
extern void exit_mmap(struct mm_struct *);

extern int mm_take_all_locks(struct mm_struct *mm);
extern void mm_drop_all_locks(struct mm_struct *mm);



extern void added_exe_file_vma(struct mm_struct *mm);
extern void removed_exe_file_vma(struct mm_struct *mm);
# 1115 "include/linux/mm.h"
extern int may_expand_vm(struct mm_struct *mm, unsigned long npages);
extern int install_special_mapping(struct mm_struct *mm,
       unsigned long addr, unsigned long len,
       unsigned long flags, struct page **pages);

extern unsigned long get_unmapped_area(struct file *, unsigned long, unsigned long, unsigned long, unsigned long);

extern unsigned long do_mmap_pgoff(struct file *file, unsigned long addr,
 unsigned long len, unsigned long prot,
 unsigned long flag, unsigned long pgoff);
extern unsigned long mmap_region(struct file *file, unsigned long addr,
 unsigned long len, unsigned long flags,
 unsigned int vm_flags, unsigned long pgoff,
 int accountable);

static inline __attribute__((always_inline)) unsigned long do_mmap(struct file *file, unsigned long addr,
 unsigned long len, unsigned long prot,
 unsigned long flag, unsigned long offset)
{
 unsigned long ret = -22;
 if ((offset + (((len)+((typeof(len))((1UL << 12))-1))&~((typeof(len))((1UL << 12))-1))) < offset)
  goto out;
 if (!(offset & ~(~((1 << 12) - 1))))
  ret = do_mmap_pgoff(file, addr, len, prot, flag, offset >> 12);
out:
 return ret;
}

extern int do_munmap(struct mm_struct *, unsigned long, size_t);

extern unsigned long do_brk(unsigned long, unsigned long);


extern unsigned long page_unuse(struct page *);
extern void truncate_inode_pages(struct address_space *, loff_t);
extern void truncate_inode_pages_range(struct address_space *,
           loff_t lstart, loff_t lend);


extern int filemap_fault(struct vm_area_struct *, struct vm_fault *);


int write_one_page(struct page *page, int wait);





int do_page_cache_readahead(struct address_space *mapping, struct file *filp,
   unsigned long offset, unsigned long nr_to_read);
int force_page_cache_readahead(struct address_space *mapping, struct file *filp,
   unsigned long offset, unsigned long nr_to_read);

void page_cache_sync_readahead(struct address_space *mapping,
          struct file_ra_state *ra,
          struct file *filp,
          unsigned long offset,
          unsigned long size);

void page_cache_async_readahead(struct address_space *mapping,
    struct file_ra_state *ra,
    struct file *filp,
    struct page *pg,
    unsigned long offset,
    unsigned long size);

unsigned long max_sane_readahead(unsigned long nr);


extern int expand_stack(struct vm_area_struct *vma, unsigned long address);



extern int expand_stack_downwards(struct vm_area_struct *vma,
      unsigned long address);


extern struct vm_area_struct * find_vma(struct mm_struct * mm, unsigned long addr);
extern struct vm_area_struct * find_vma_prev(struct mm_struct * mm, unsigned long addr,
          struct vm_area_struct **pprev);



static inline __attribute__((always_inline)) struct vm_area_struct * find_vma_intersection(struct mm_struct * mm, unsigned long start_addr, unsigned long end_addr)
{
 struct vm_area_struct * vma = find_vma(mm,start_addr);

 if (vma && end_addr <= vma->vm_start)
  vma = ((void *)0);
 return vma;
}

static inline __attribute__((always_inline)) unsigned long vma_pages(struct vm_area_struct *vma)
{
 return (vma->vm_end - vma->vm_start) >> 12;
}

pgprot_t vm_get_page_prot(unsigned long vm_flags);
struct vm_area_struct *find_extend_vma(struct mm_struct *, unsigned long addr);
int remap_pfn_range(struct vm_area_struct *, unsigned long addr,
   unsigned long pfn, unsigned long size, pgprot_t);
int vm_insert_page(struct vm_area_struct *, unsigned long addr, struct page *);
int vm_insert_pfn(struct vm_area_struct *vma, unsigned long addr,
   unsigned long pfn);
int vm_insert_mixed(struct vm_area_struct *vma, unsigned long addr,
   unsigned long pfn);

struct page *follow_page(struct vm_area_struct *, unsigned long address,
   unsigned int foll_flags);





typedef int (*pte_fn_t)(pte_t *pte, pgtable_t token, unsigned long addr,
   void *data);
extern int apply_to_page_range(struct mm_struct *mm, unsigned long address,
          unsigned long size, pte_fn_t fn, void *data);


void vm_stat_account(struct mm_struct *, unsigned long, struct file *, long);
# 1256 "include/linux/mm.h"
static inline __attribute__((always_inline)) void
kernel_map_pages(struct page *page __attribute__ ((unused)), int numpages __attribute__ ((unused)), int enable __attribute__ ((unused))) {}
static inline __attribute__((always_inline)) void enable_debug_pagealloc(void)
{
}





extern struct vm_area_struct *get_gate_vma(struct task_struct *tsk);




int in_gate_area_no_task(unsigned long addr);



int drop_caches_sysctl_handler(struct ctl_table *, int, struct file *,
     void *, size_t *, loff_t *);
unsigned long shrink_slab(unsigned long scanned, gfp_t gfp_mask,
   unsigned long lru_pages);




extern int randomize_va_space;


const char * arch_vma_name(struct vm_area_struct *vma);
void print_vma_addr(char *prefix, unsigned long rip);

struct page *sparse_mem_map_populate(unsigned long pnum, int nid);
pgd_t *vmemmap_pgd_populate(unsigned long addr, int node);
pud_t *vmemmap_pud_populate(pgd_t *pgd, unsigned long addr, int node);
pmd_t *vmemmap_pmd_populate(pud_t *pud, unsigned long addr, int node);
pte_t *vmemmap_pte_populate(pmd_t *pmd, unsigned long addr, int node);
void *vmemmap_alloc_block(unsigned long size, int node);
void vmemmap_verify(pte_t *, int, unsigned long, unsigned long);
int vmemmap_populate_basepages(struct page *start_page,
      unsigned long pages, int node);
int vmemmap_populate(struct page *start_page, unsigned long pages, int node);
void vmemmap_populate_print_last(void);
# 13 "arch/mips/kernel/signal.c" 2
# 1 "include/linux/personality.h" 1
# 10 "include/linux/personality.h"
struct exec_domain;
struct pt_regs;

extern int register_exec_domain(struct exec_domain *);
extern int unregister_exec_domain(struct exec_domain *);
extern int __set_personality(unsigned long);
# 24 "include/linux/personality.h"
enum {
 ADDR_NO_RANDOMIZE = 0x0040000,
 FDPIC_FUNCPTRS = 0x0080000,


 MMAP_PAGE_ZERO = 0x0100000,
 ADDR_COMPAT_LAYOUT = 0x0200000,
 READ_IMPLIES_EXEC = 0x0400000,
 ADDR_LIMIT_32BIT = 0x0800000,
 SHORT_INODE = 0x1000000,
 WHOLE_SECONDS = 0x2000000,
 STICKY_TIMEOUTS = 0x4000000,
 ADDR_LIMIT_3GB = 0x8000000,
};
# 51 "include/linux/personality.h"
enum {
 PER_LINUX = 0x0000,
 PER_LINUX_32BIT = 0x0000 | ADDR_LIMIT_32BIT,
 PER_LINUX_FDPIC = 0x0000 | FDPIC_FUNCPTRS,
 PER_SVR4 = 0x0001 | STICKY_TIMEOUTS | MMAP_PAGE_ZERO,
 PER_SVR3 = 0x0002 | STICKY_TIMEOUTS | SHORT_INODE,
 PER_SCOSVR3 = 0x0003 | STICKY_TIMEOUTS |
      WHOLE_SECONDS | SHORT_INODE,
 PER_OSR5 = 0x0003 | STICKY_TIMEOUTS | WHOLE_SECONDS,
 PER_WYSEV386 = 0x0004 | STICKY_TIMEOUTS | SHORT_INODE,
 PER_ISCR4 = 0x0005 | STICKY_TIMEOUTS,
 PER_BSD = 0x0006,
 PER_SUNOS = 0x0006 | STICKY_TIMEOUTS,
 PER_XENIX = 0x0007 | STICKY_TIMEOUTS | SHORT_INODE,
 PER_LINUX32 = 0x0008,
 PER_LINUX32_3GB = 0x0008 | ADDR_LIMIT_3GB,
 PER_IRIX32 = 0x0009 | STICKY_TIMEOUTS,
 PER_IRIXN32 = 0x000a | STICKY_TIMEOUTS,
 PER_IRIX64 = 0x000b | STICKY_TIMEOUTS,
 PER_RISCOS = 0x000c,
 PER_SOLARIS = 0x000d | STICKY_TIMEOUTS,
 PER_UW7 = 0x000e | STICKY_TIMEOUTS | MMAP_PAGE_ZERO,
 PER_OSF4 = 0x000f,
 PER_HPUX = 0x0010,
 PER_MASK = 0x00ff,
};
# 86 "include/linux/personality.h"
typedef void (*handler_t)(int, struct pt_regs *);

struct exec_domain {
 const char *name;
 handler_t handler;
 unsigned char pers_low;
 unsigned char pers_high;
 unsigned long *signal_map;
 unsigned long *signal_invmap;
 struct map_segment *err_map;
 struct map_segment *socktype_map;
 struct map_segment *sockopt_map;
 struct map_segment *af_map;
 struct module *module;
 struct exec_domain *next;
};
# 14 "arch/mips/kernel/signal.c" 2





# 1 "include/linux/ptrace.h" 1
# 83 "include/linux/ptrace.h"
extern long arch_ptrace(struct task_struct *child, long request, long addr, long data);
extern struct task_struct *ptrace_get_task_struct(pid_t pid);
extern int ptrace_traceme(void);
extern int ptrace_readdata(struct task_struct *tsk, unsigned long src, char *dst, int len);
extern int ptrace_writedata(struct task_struct *tsk, char *src, unsigned long dst, int len);
extern int ptrace_attach(struct task_struct *tsk);
extern int ptrace_detach(struct task_struct *, unsigned int);
extern void ptrace_disable(struct task_struct *);
extern int ptrace_check_attach(struct task_struct *task, int kill);
extern int ptrace_request(struct task_struct *child, long request, long addr, long data);
extern void ptrace_notify(int exit_code);
extern void __ptrace_link(struct task_struct *child,
     struct task_struct *new_parent);
extern void __ptrace_unlink(struct task_struct *child);



extern int __ptrace_may_access(struct task_struct *task, unsigned int mode);

extern bool ptrace_may_access(struct task_struct *task, unsigned int mode);

static inline __attribute__((always_inline)) int ptrace_reparented(struct task_struct *child)
{
 return child->real_parent != child->parent;
}
static inline __attribute__((always_inline)) void ptrace_link(struct task_struct *child,
          struct task_struct *new_parent)
{
 if (__builtin_expect(!!(child->ptrace), 0))
  __ptrace_link(child, new_parent);
}
static inline __attribute__((always_inline)) void ptrace_unlink(struct task_struct *child)
{
 if (__builtin_expect(!!(child->ptrace), 0))
  __ptrace_unlink(child);
}

int generic_ptrace_peekdata(struct task_struct *tsk, long addr, long data);
int generic_ptrace_pokedata(struct task_struct *tsk, long addr, long data);







static inline __attribute__((always_inline)) int task_ptrace(struct task_struct *task)
{
 return task->ptrace;
}
# 147 "include/linux/ptrace.h"
static inline __attribute__((always_inline)) int ptrace_event(int mask, int event, unsigned long message)
{
 if (mask && __builtin_expect(!!(!(get_current()->ptrace & mask)), 1))
  return 0;
 get_current()->ptrace_message = message;
 ptrace_notify((event << 8) | 5);
 return 1;
}
# 166 "include/linux/ptrace.h"
static inline __attribute__((always_inline)) void ptrace_init_task(struct task_struct *child, bool ptrace)
{
 INIT_LIST_HEAD(&child->ptrace_entry);
 INIT_LIST_HEAD(&child->ptraced);
 child->parent = child->real_parent;
 child->ptrace = 0;
 if (__builtin_expect(!!(ptrace), 0)) {
  child->ptrace = get_current()->ptrace;
  ptrace_link(child, get_current()->parent);
 }
}







static inline __attribute__((always_inline)) void ptrace_release_task(struct task_struct *task)
{
 __BUG_ON((unsigned long)(!list_empty(&task->ptraced)));
 ptrace_unlink(task);
 __BUG_ON((unsigned long)(!list_empty(&task->ptrace_entry)));
}
# 235 "include/linux/ptrace.h"
static inline __attribute__((always_inline)) void user_enable_single_step(struct task_struct *task)
{
 BUG();
}
# 249 "include/linux/ptrace.h"
static inline __attribute__((always_inline)) void user_disable_single_step(struct task_struct *task)
{
}
# 275 "include/linux/ptrace.h"
static inline __attribute__((always_inline)) void user_enable_block_step(struct task_struct *task)
{
 BUG();
}
# 316 "include/linux/ptrace.h"
extern int task_current_syscall(struct task_struct *target, long *callno,
    unsigned long args[6], unsigned int maxargs,
    unsigned long *sp, unsigned long *pc);
# 20 "arch/mips/kernel/signal.c" 2
# 1 "include/linux/unistd.h" 1






# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/unistd.h" 1
# 8 "include/linux/unistd.h" 2
# 21 "arch/mips/kernel/signal.c" 2

# 1 "include/linux/uaccess.h" 1




# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h" 1
# 197 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
struct __large_struct { unsigned long buf[100]; };
# 211 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
extern void __get_user_unknown(void);
# 373 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
extern void __put_user_unknown(void);
# 472 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
extern void __get_user_unaligned_unknown(void);
# 636 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
extern void __put_user_unaligned_unknown(void);
# 659 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
extern size_t __copy_user(void *__to, const void *__from, size_t __n);
# 726 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
extern size_t __copy_user_inatomic(void *__to, const void *__from, size_t __n);
# 973 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
static inline __attribute__((always_inline)) __kernel_size_t
__clear_user(void *addr, __kernel_size_t size)
{
 __kernel_size_t res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "move\t$5, $0\n\t"
  "move\t$6, %2\n\t"
  "jal\t" "__bzero" "\n\t"
  "move\t%0, $6"
  : "=r" (res)
  : "r" (addr), "r" (size)
  : "$4", "$5", "$6", "$8", "$9", "$31");

 return res;
}
# 1022 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
static inline __attribute__((always_inline)) long
__strncpy_from_user(char *__to, const char *__from, long __len)
{
 long res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "move\t$5, %2\n\t"
  "move\t$6, %3\n\t"
  "jal\t" "__strncpy_from_user_nocheck_asm" "\n\t"
  "move\t%0, $2"
  : "=r" (res)
  : "r" (__to), "r" (__from), "r" (__len)
  : "$2", "$3", "$4", "$5", "$6", "$8", "$31", "memory");

 return res;
}
# 1059 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
static inline __attribute__((always_inline)) long
strncpy_from_user(char *__to, const char *__from, long __len)
{
 long res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "move\t$5, %2\n\t"
  "move\t$6, %3\n\t"
  "jal\t" "__strncpy_from_user_asm" "\n\t"
  "move\t%0, $2"
  : "=r" (res)
  : "r" (__to), "r" (__from), "r" (__len)
  : "$2", "$3", "$4", "$5", "$6", "$8", "$31", "memory");

 return res;
}


static inline __attribute__((always_inline)) long __strlen_user(const char *s)
{
 long res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "jal\t" "__strlen_user_nocheck_asm" "\n\t"
  "move\t%0, $2"
  : "=r" (res)
  : "r" (s)
  : "$2", "$4", "$8", "$31");

 return res;
}
# 1109 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
static inline __attribute__((always_inline)) long strlen_user(const char *s)
{
 long res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "jal\t" "__strlen_user_asm" "\n\t"
  "move\t%0, $2"
  : "=r" (res)
  : "r" (s)
  : "$2", "$4", "$8", "$31");

 return res;
}


static inline __attribute__((always_inline)) long __strnlen_user(const char *s, long n)
{
 long res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "move\t$5, %2\n\t"
  "jal\t" "__strnlen_user_nocheck_asm" "\n\t"
  "move\t%0, $2"
  : "=r" (res)
  : "r" (s), "r" (n)
  : "$2", "$4", "$5", "$8", "$31");

 return res;
}
# 1157 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/uaccess.h"
static inline __attribute__((always_inline)) long strnlen_user(const char *s, long n)
{
 long res;

 do { do { } while (0); } while (0);
 __asm__ __volatile__(
  "move\t$4, %1\n\t"
  "move\t$5, %2\n\t"
  "jal\t" "__strnlen_user_asm" "\n\t"
  "move\t%0, $2"
  : "=r" (res)
  : "r" (s), "r" (n)
  : "$2", "$4", "$5", "$8", "$31");

 return res;
}

struct exception_table_entry
{
 unsigned long insn;
 unsigned long nextinsn;
};

extern int fixup_exception(struct pt_regs *regs);
# 6 "include/linux/uaccess.h" 2
# 16 "include/linux/uaccess.h"
static inline __attribute__((always_inline)) void pagefault_disable(void)
{
 do { (__current_thread_info->preempt_count) += (1); } while (0);




 __asm__ __volatile__("": : :"memory");
}

static inline __attribute__((always_inline)) void pagefault_enable(void)
{




 __asm__ __volatile__("": : :"memory");
 do { (__current_thread_info->preempt_count) -= (1); } while (0);



 __asm__ __volatile__("": : :"memory");
 do { } while (0);
}



static inline __attribute__((always_inline)) unsigned long __copy_from_user_inatomic_nocache(void *to,
    const void *from, unsigned long n)
{
 return ({ void *__cu_to; const void *__cu_from; long __cu_len; __cu_to = (to); __cu_from = (from); __cu_len = (n); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user_inatomic" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; });
}

static inline __attribute__((always_inline)) unsigned long __copy_from_user_nocache(void *to,
    const void *from, unsigned long n)
{
 return ({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (to); __cu_from = (from); __cu_len = (n); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; });
}
# 96 "include/linux/uaccess.h"
extern long probe_kernel_read(void *dst, void *src, size_t size);
# 107 "include/linux/uaccess.h"
extern long probe_kernel_write(void *dst, void *src, size_t size);
# 23 "arch/mips/kernel/signal.c" 2

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/abi.h" 1
# 15 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/abi.h"
struct mips_abi {
 int (* const setup_frame)(struct k_sigaction * ka,
                           struct pt_regs *regs, int signr,
                           sigset_t *set);
 int (* const setup_rt_frame)(struct k_sigaction * ka,
                        struct pt_regs *regs, int signr,
                        sigset_t *set, siginfo_t *info);
 const unsigned long restart;
};
# 25 "arch/mips/kernel/signal.c" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/asm.h" 1
# 26 "arch/mips/kernel/signal.c" 2

# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cacheflush.h" 1
# 32 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cacheflush.h"
extern void (*flush_cache_all)(void);
extern void (*__flush_cache_all)(void);
extern void (*flush_cache_mm)(struct mm_struct *mm);

extern void (*flush_cache_range)(struct vm_area_struct *vma,
 unsigned long start, unsigned long end);
extern void (*flush_cache_page)(struct vm_area_struct *vma, unsigned long page, unsigned long pfn);
extern void __flush_dcache_page(struct page *page);

static inline __attribute__((always_inline)) void flush_dcache_page(struct page *page)
{
 if ((cpu_data[0].dcache.flags & 0x00000004) || !(cpu_data[0].icache.flags & 0x00000008))
  __flush_dcache_page(page);

}





extern void __flush_anon_page(struct page *, unsigned long);
static inline __attribute__((always_inline)) void flush_anon_page(struct vm_area_struct *vma __attribute__((unused)),
 struct page *page, unsigned long vmaddr)
{
 if ((cpu_data[0].dcache.flags & 0x00000004) && PageAnon(page))
  __flush_anon_page(page, vmaddr);
}

static inline __attribute__((always_inline)) void flush_icache_page(struct vm_area_struct *vma __attribute__((unused)),
 struct page *page __attribute__((unused)))
{
}

extern void (*flush_icache_range)(unsigned long start, unsigned long end);
extern void (*local_flush_icache_range)(unsigned long start, unsigned long end);

extern void (*__flush_cache_vmap)(void);

static inline __attribute__((always_inline)) void flush_cache_vmap(unsigned long start __attribute__((unused)), unsigned long end __attribute__((unused)))
{
 if ((cpu_data[0].dcache.flags & 0x00000004))
  __flush_cache_vmap();
}

extern void (*__flush_cache_vunmap)(void);

static inline __attribute__((always_inline)) void flush_cache_vunmap(unsigned long start __attribute__((unused)), unsigned long end __attribute__((unused)))
{
 if ((cpu_data[0].dcache.flags & 0x00000004))
  __flush_cache_vunmap();
}

extern void copy_to_user_page(struct vm_area_struct *vma,
 struct page *page, unsigned long vaddr, void *dst, const void *src,
 unsigned long len);

extern void copy_from_user_page(struct vm_area_struct *vma,
 struct page *page, unsigned long vaddr, void *dst, const void *src,
 unsigned long len);

extern void (*flush_cache_sigtramp)(unsigned long addr);
extern void (*flush_icache_all)(void);
extern void (*local_flush_data_cache_page)(void * addr);
extern void (*flush_data_cache_page)(unsigned long addr);
# 111 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/cacheflush.h"
unsigned long run_uncached(void *func);

extern void *kmap_coherent(struct page *page, unsigned long addr);
extern void kunmap_coherent(void);
# 28 "arch/mips/kernel/signal.c" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fpu.h" 1
# 28 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fpu.h"
struct sigcontext;
struct sigcontext32;

extern int (*save_fp_context)(struct sigcontext *sc);
extern int (*restore_fp_context)(struct sigcontext *sc);

extern int (*save_fp_context32)(struct sigcontext32 *sc);
extern int (*restore_fp_context32)(struct sigcontext32 *sc);

extern void fpu_emulator_init_fpu(void);
extern int fpu_emulator_save_context(struct sigcontext *sc);
extern int fpu_emulator_restore_context(struct sigcontext *sc);
extern void _init_fpu(void);
extern void _save_fp(struct task_struct *);
extern void _restore_fp(struct task_struct *);
# 71 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/fpu.h"
static inline __attribute__((always_inline)) int __is_fpu_owner(void)
{
 return test_ti_thread_flag(__current_thread_info, 16);
}

static inline __attribute__((always_inline)) int is_fpu_owner(void)
{
 return (cpu_data[0].options & 0x00000020) && __is_fpu_owner();
}

static inline __attribute__((always_inline)) void __own_fpu(void)
{
 do { set_c0_status(0x20000000); enable_fpu_hazard(); } while (0);
 (((struct pt_regs *)((unsigned long)((get_current())->stack) + ((1UL << 12) << (2)) - 32) - 1)->cp0_status) |= 0x20000000;
 set_ti_thread_flag(__current_thread_info, 16);
}

static inline __attribute__((always_inline)) void own_fpu_inatomic(int restore)
{
 if ((cpu_data[0].options & 0x00000020) && !__is_fpu_owner()) {
  __own_fpu();
  if (restore)
   _restore_fp(get_current());
 }
}

static inline __attribute__((always_inline)) void own_fpu(int restore)
{
 do { } while (0);
 own_fpu_inatomic(restore);
 do { } while (0);
}

static inline __attribute__((always_inline)) void lose_fpu(int save)
{
 do { } while (0);
 if (is_fpu_owner()) {
  if (save)
   _save_fp(get_current());
  (((struct pt_regs *)((unsigned long)((get_current())->stack) + ((1UL << 12) << (2)) - 32) - 1)->cp0_status) &= ~0x20000000;
  clear_ti_thread_flag(__current_thread_info, 16);
  do { clear_c0_status(0x20000000); disable_fpu_hazard(); } while (0);
 }
 do { } while (0);
}

static inline __attribute__((always_inline)) void init_fpu(void)
{
 do { } while (0);
 if ((cpu_data[0].options & 0x00000020)) {
  __own_fpu();
  _init_fpu();
 } else {
  fpu_emulator_init_fpu();
 }
 do { } while (0);
}

static inline __attribute__((always_inline)) void save_fp(struct task_struct *tsk)
{
 if ((cpu_data[0].options & 0x00000020))
  _save_fp(tsk);
}

static inline __attribute__((always_inline)) void restore_fp(struct task_struct *tsk)
{
 if ((cpu_data[0].options & 0x00000020))
  _restore_fp(tsk);
}

static inline __attribute__((always_inline)) fpureg_t *get_fpu_regs(struct task_struct *tsk)
{
 if (tsk == get_current()) {
  do { } while (0);
  if (is_fpu_owner())
   _save_fp(get_current());
  do { } while (0);
 }

 return tsk->thread.fpu.fpr;
}
# 29 "arch/mips/kernel/signal.c" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sim.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sim.h"
# 1 "include/asm/asm-offsets.h" 1
# 14 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/sim.h" 2
# 30 "arch/mips/kernel/signal.c" 2
# 1 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ucontext.h" 1
# 13 "/home/jpluschke/FBox/test/GPL_test/7390_05.20-21864/GPL/linux-2.6.28/arch/mips/include/asm/ucontext.h"
struct ucontext {
 unsigned long uc_flags;
 struct ucontext *uc_link;
 stack_t uc_stack;
 struct sigcontext uc_mcontext;
 sigset_t uc_sigmask;
};
# 31 "arch/mips/kernel/signal.c" 2



# 1 "arch/mips/kernel/signal-common.h" 1
# 27 "arch/mips/kernel/signal-common.h"
extern void *get_sigframe(struct k_sigaction *ka, struct pt_regs *regs,
     size_t frame_size);



extern int install_sigtramp(unsigned int *tramp, unsigned int syscall);


extern int fpcsr_pending(unsigned int *fpcsr);
# 35 "arch/mips/kernel/signal.c" 2
# 43 "arch/mips/kernel/signal.c"
struct sigframe {
 u32 sf_ass[4];
 u32 sf_code[2];
 struct sigcontext sf_sc;
 sigset_t sf_mask;
};

struct rt_sigframe {
 u32 rs_ass[4];
 u32 rs_code[2];
 struct siginfo rs_info;
 struct ucontext rs_uc;
};
# 80 "arch/mips/kernel/signal.c"
static int protected_save_fp_context(struct sigcontext *sc)
{
 int err;
 while (1) {
  pagefault_disable();
  own_fpu_inatomic(1);
  err = save_fp_context(sc);
  pagefault_enable();
  if (__builtin_expect(!!(!err), 1))
   break;

  err = ({ __typeof__(*((&sc->sc_fpregs[0]))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&sc->sc_fpregs[0]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[0])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[0])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[0])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_fpregs[0])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; }) |
   ({ __typeof__(*((&sc->sc_fpregs[31]))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&sc->sc_fpregs[31]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[31])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[31])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[31])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_fpregs[31])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; }) |
   ({ __typeof__(*((&sc->sc_fpc_csr))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&sc->sc_fpc_csr))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpc_csr)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpc_csr)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_fpc_csr)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_fpc_csr)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  if (err)
   break;
 }
 return err;
}

static int protected_restore_fp_context(struct sigcontext *sc)
{
 int err, tmp;
 while (1) {
  pagefault_disable();
  own_fpu_inatomic(0);
  err = restore_fp_context(sc);
  pagefault_enable();
  if (__builtin_expect(!!(!err), 1))
   break;

  err = ({ int __gu_err; do { switch (sizeof(*(&sc->sc_fpregs[0]))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[0])))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpregs[0])))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[0])))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpregs[0])))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[0])))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpregs[0])))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_fpregs[0]))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_fpregs[0])), "i" (-14)); (((tmp))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }) |
   ({ int __gu_err; do { switch (sizeof(*(&sc->sc_fpregs[31]))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[31])))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpregs[31])))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[31])))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpregs[31])))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpregs[31])))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpregs[31])))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_fpregs[31]))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_fpregs[31])), "i" (-14)); (((tmp))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }) |
   ({ int __gu_err; do { switch (sizeof(*(&sc->sc_fpc_csr))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpc_csr)))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpc_csr)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpc_csr)))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpc_csr)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_fpc_csr)))), "i" (-14)); (((tmp))) = (__typeof__(*((&sc->sc_fpc_csr)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_fpc_csr))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_fpc_csr)), "i" (-14)); (((tmp))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
  if (err)
   break;
 }
 return err;
}

int setup_sigcontext(struct pt_regs *regs, struct sigcontext *sc)
{
 int err = 0;
 int i;
 unsigned int used_math;

 err |= ({ __typeof__(*((&sc->sc_pc))) __pu_val; int __pu_err = 0; __pu_val = ((regs->cp0_epc)); switch (sizeof(*(&sc->sc_pc))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_pc)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_pc)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_pc)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_pc)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });

 err |= ({ __typeof__(*((&sc->sc_regs[0]))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&sc->sc_regs[0]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_regs[0])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_regs[0])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_regs[0])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_regs[0])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 for (i = 1; i < 32; i++)
  err |= ({ __typeof__(*((&sc->sc_regs[i]))) __pu_val; int __pu_err = 0; __pu_val = ((regs->regs[i])); switch (sizeof(*(&sc->sc_regs[i]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_regs[i])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_regs[i])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_regs[i])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_regs[i])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });




 err |= ({ __typeof__(*((&sc->sc_mdhi))) __pu_val; int __pu_err = 0; __pu_val = ((regs->hi)); switch (sizeof(*(&sc->sc_mdhi))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_mdhi)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_mdhi)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_mdhi)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_mdhi)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 err |= ({ __typeof__(*((&sc->sc_mdlo))) __pu_val; int __pu_err = 0; __pu_val = ((regs->lo)); switch (sizeof(*(&sc->sc_mdlo))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_mdlo)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_mdlo)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_mdlo)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_mdlo)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 if ((cpu_data[0].ases & 0x00000010)) {
  err |= ({ __typeof__(*((&sc->sc_hi1))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned long __treg; __asm__ __volatile__( "	.set	push			\n" "	.set	noat			\n" "	# mfhi	%0, $ac1		\n" "	.word	0x00200810		\n" "	move	%0, $1			\n" "	.set	pop			\n" : "=r" (__treg)); __treg; }))); switch (sizeof(*(&sc->sc_hi1))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi1)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi1)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi1)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_hi1)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&sc->sc_lo1))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned long __treg; __asm__ __volatile__( "	.set	push			\n" "	.set	noat			\n" "	# mflo	%0, $ac1		\n" "	.word	0x00200812		\n" "	move	%0, $1			\n" "	.set	pop			\n" : "=r" (__treg)); __treg; }))); switch (sizeof(*(&sc->sc_lo1))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo1)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo1)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo1)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_lo1)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&sc->sc_hi2))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned long __treg; __asm__ __volatile__( "	.set	push			\n" "	.set	noat			\n" "	# mfhi	%0, $ac2		\n" "	.word	0x00400810		\n" "	move	%0, $1			\n" "	.set	pop			\n" : "=r" (__treg)); __treg; }))); switch (sizeof(*(&sc->sc_hi2))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi2)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi2)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi2)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_hi2)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&sc->sc_lo2))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned long __treg; __asm__ __volatile__( "	.set	push			\n" "	.set	noat			\n" "	# mflo	%0, $ac2		\n" "	.word	0x00400812		\n" "	move	%0, $1			\n" "	.set	pop			\n" : "=r" (__treg)); __treg; }))); switch (sizeof(*(&sc->sc_lo2))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo2)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo2)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo2)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_lo2)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&sc->sc_hi3))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned long __treg; __asm__ __volatile__( "	.set	push			\n" "	.set	noat			\n" "	# mfhi	%0, $ac3		\n" "	.word	0x00600810		\n" "	move	%0, $1			\n" "	.set	pop			\n" : "=r" (__treg)); __treg; }))); switch (sizeof(*(&sc->sc_hi3))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi3)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi3)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_hi3)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_hi3)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&sc->sc_lo3))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned long __treg; __asm__ __volatile__( "	.set	push			\n" "	.set	noat			\n" "	# mflo	%0, $ac3		\n" "	.word	0x00600812		\n" "	move	%0, $1			\n" "	.set	pop			\n" : "=r" (__treg)); __treg; }))); switch (sizeof(*(&sc->sc_lo3))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo3)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo3)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_lo3)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_lo3)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&sc->sc_dsp))) __pu_val; int __pu_err = 0; __pu_val = ((({ unsigned int __res; __asm__ __volatile__( "	.set	push				\n" "	.set	noat				\n" "	# rddsp $1, %x1				\n" "	.word	0x7c000cb8 | (%x1 << 16)	\n" "	move	%0, $1				\n" "	.set	pop				\n" : "=r" (__res) : "i" (0x3ff)); __res; }))); switch (sizeof(*(&sc->sc_dsp))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_dsp)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_dsp)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_dsp)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_dsp)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 }

 used_math = !!((get_current())->flags & 0x00002000);
 err |= ({ __typeof__(*((&sc->sc_used_math))) __pu_val; int __pu_err = 0; __pu_val = ((used_math)); switch (sizeof(*(&sc->sc_used_math))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_used_math)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_used_math)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&sc->sc_used_math)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&sc->sc_used_math)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });

 if (used_math) {




  err |= protected_save_fp_context(sc);
 }
 return err;
}

int fpcsr_pending(unsigned int *fpcsr)
{
 int err, sig = 0;
 unsigned int csr, enabled;

 err = ({ int __gu_err; do { switch (sizeof(*(fpcsr))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((fpcsr)))), "i" (-14)); (((csr))) = (__typeof__(*((fpcsr)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((fpcsr)))), "i" (-14)); (((csr))) = (__typeof__(*((fpcsr)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((fpcsr)))), "i" (-14)); (((csr))) = (__typeof__(*((fpcsr)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((fpcsr))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((fpcsr)), "i" (-14)); (((csr))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
 enabled = 0x00020000 | ((csr & 0x00000f80) << 5);




 if (csr & enabled) {
  csr &= ~enabled;
  err |= ({ __typeof__(*((fpcsr))) __pu_val; int __pu_err = 0; __pu_val = ((csr)); switch (sizeof(*(fpcsr))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((fpcsr)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((fpcsr)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((fpcsr)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((fpcsr)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  sig = 8;
 }
 return err ?: sig;
}

static int
check_and_restore_fp_context(struct sigcontext *sc)
{
 int err, sig;

 err = sig = fpcsr_pending(&sc->sc_fpc_csr);
 if (err > 0)
  err = 0;
 err |= protected_restore_fp_context(sc);
 return err ?: sig;
}

int restore_sigcontext(struct pt_regs *regs, struct sigcontext *sc)
{
 unsigned int used_math;
 unsigned long treg;
 int err = 0;
 int i;


 __current_thread_info->restart_block.fn = do_no_restart_syscall;

 err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_pc))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_pc)))), "i" (-14)); (((regs->cp0_epc))) = (__typeof__(*((&sc->sc_pc)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_pc)))), "i" (-14)); (((regs->cp0_epc))) = (__typeof__(*((&sc->sc_pc)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_pc)))), "i" (-14)); (((regs->cp0_epc))) = (__typeof__(*((&sc->sc_pc)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_pc))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_pc)), "i" (-14)); (((regs->cp0_epc))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });




 err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_mdhi))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_mdhi)))), "i" (-14)); (((regs->hi))) = (__typeof__(*((&sc->sc_mdhi)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_mdhi)))), "i" (-14)); (((regs->hi))) = (__typeof__(*((&sc->sc_mdhi)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_mdhi)))), "i" (-14)); (((regs->hi))) = (__typeof__(*((&sc->sc_mdhi)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_mdhi))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_mdhi)), "i" (-14)); (((regs->hi))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
 err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_mdlo))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_mdlo)))), "i" (-14)); (((regs->lo))) = (__typeof__(*((&sc->sc_mdlo)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_mdlo)))), "i" (-14)); (((regs->lo))) = (__typeof__(*((&sc->sc_mdlo)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_mdlo)))), "i" (-14)); (((regs->lo))) = (__typeof__(*((&sc->sc_mdlo)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_mdlo))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_mdlo)), "i" (-14)); (((regs->lo))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
 if ((cpu_data[0].ases & 0x00000010)) {
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_hi1))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi1)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi1)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi1)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi1)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi1)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi1)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_hi1))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_hi1)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mthi	$1, $ac1				\n" "	.word	0x00200811				\n" "	.set	pop					\n" : : "r" (treg)); } while (0);
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_lo1))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo1)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo1)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo1)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo1)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo1)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo1)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_lo1))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_lo1)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mtlo	$1, $ac1				\n" "	.word	0x00200813				\n" "	.set	pop					\n" : : "r" (treg)); } while (0);
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_hi2))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi2)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi2)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi2)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi2)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi2)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi2)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_hi2))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_hi2)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mthi	$1, $ac2				\n" "	.word	0x00201011				\n" "	.set	pop					\n" : : "r" (treg)); } while (0);
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_lo2))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo2)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo2)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo2)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo2)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo2)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo2)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_lo2))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_lo2)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mtlo	$1, $ac2				\n" "	.word	0x00201013				\n" "	.set	pop					\n" : : "r" (treg)); } while (0);
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_hi3))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi3)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi3)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi3)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi3)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_hi3)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_hi3)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_hi3))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_hi3)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mthi	$1, $ac3				\n" "	.word	0x00201811				\n" "	.set	pop					\n" : : "r" (treg)); } while (0);
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_lo3))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo3)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo3)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo3)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo3)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_lo3)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_lo3)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_lo3))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_lo3)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# mtlo	$1, $ac3				\n" "	.word	0x00201813				\n" "	.set	pop					\n" : : "r" (treg)); } while (0);
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_dsp))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_dsp)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_dsp)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_dsp)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_dsp)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_dsp)))), "i" (-14)); (((treg))) = (__typeof__(*((&sc->sc_dsp)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_dsp))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_dsp)), "i" (-14)); (((treg))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; }); do { __asm__ __volatile__( "	.set	push					\n" "	.set	noat					\n" "	move	$1, %0					\n" "	# wrdsp $1, %x1					\n" "	.word	0x7c2004f8 | (%x1 << 11)		\n" "	.set	pop					\n" : : "r" (treg), "i" (0x3ff)); } while (0);
 }

 for (i = 1; i < 32; i++)
  err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_regs[i]))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_regs[i])))), "i" (-14)); (((regs->regs[i]))) = (__typeof__(*((&sc->sc_regs[i])))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_regs[i])))), "i" (-14)); (((regs->regs[i]))) = (__typeof__(*((&sc->sc_regs[i])))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_regs[i])))), "i" (-14)); (((regs->regs[i]))) = (__typeof__(*((&sc->sc_regs[i])))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_regs[i]))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_regs[i])), "i" (-14)); (((regs->regs[i]))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });

 err |= ({ int __gu_err; do { switch (sizeof(*(&sc->sc_used_math))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_used_math)))), "i" (-14)); (((used_math))) = (__typeof__(*((&sc->sc_used_math)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_used_math)))), "i" (-14)); (((used_math))) = (__typeof__(*((&sc->sc_used_math)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&sc->sc_used_math)))), "i" (-14)); (((used_math))) = (__typeof__(*((&sc->sc_used_math)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&sc->sc_used_math))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&sc->sc_used_math)), "i" (-14)); (((used_math))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
 do { (get_current())->flags &= ~0x00002000, (get_current())->flags |= (used_math) ? 0x00002000 : 0; } while (0);

 if (used_math) {

  if (!err)
   err = check_and_restore_fp_context(sc);
 } else {

  lose_fpu(0);
 }

 return err;
}

void *get_sigframe(struct k_sigaction *ka, struct pt_regs *regs,
     size_t frame_size)
{
 unsigned long sp;


 sp = regs->regs[29];






 sp -= 32;


 if ((ka->sa.sa_flags & 0x08000000) && (sas_ss_flags (sp) == 0))
  sp = get_current()->sas_ss_sp + get_current()->sas_ss_size;

 return (void *)((sp - frame_size) & (0 ? ~(cpu_data[0].icache.linesz-1) : ~7));
}

int install_sigtramp(unsigned int *tramp, unsigned int syscall)
{
 int err;
# 269 "arch/mips/kernel/signal.c"
 err = ({ __typeof__(*((tramp + 0))) __pu_val; int __pu_err = 0; __pu_val = ((0x24020000 + syscall)); switch (sizeof(*(tramp + 0))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 0)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 0)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 0)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 0)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 err |= ({ __typeof__(*((tramp + 1))) __pu_val; int __pu_err = 0; __pu_val = ((0x0000000c)); switch (sizeof(*(tramp + 1))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 1)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 1)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 1)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 1)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 if (0) {
  err |= ({ __typeof__(*((tramp + 2))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(tramp + 2))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 2)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 2)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 2)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 2)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((tramp + 3))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(tramp + 3))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 3)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 3)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 3)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 3)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((tramp + 4))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(tramp + 4))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 4)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 4)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 4)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 4)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((tramp + 5))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(tramp + 5))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 5)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 5)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 5)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 5)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((tramp + 6))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(tramp + 6))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 6)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 6)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 6)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 6)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((tramp + 7))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(tramp + 7))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 7)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 7)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((tramp + 7)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((tramp + 7)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 }
 flush_cache_sigtramp((unsigned long) tramp);

 return err;
}






 int sys_sigsuspend( struct pt_regs regs)
{
 sigset_t newset;
 sigset_t *uset;

 uset = (sigset_t *) regs.regs[4];
 if (({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&newset); __cu_from = (uset); __cu_len = (sizeof(sigset_t)); if (__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(__cu_from)) | (((unsigned long)(__cu_from)) + ((__cu_len))) | ((__builtin_constant_p((__cu_len)) && (signed long) ((__cu_len)) > 0) ? 0 : ((__cu_len)))))) == 0)), 1)) __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; }))
  return -14;
 sigdelsetmask(&newset, ~(~((1UL << ((9) - 1)) | (1UL << ((23) - 1)))));

 do { do { raw_local_irq_disable(); do { } while (0); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);
 get_current()->saved_sigmask = get_current()->blocked;
 get_current()->blocked = newset;
 recalc_sigpending();
 do { do { do { } while (0); raw_local_irq_enable(); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);

 get_current()->state = 1;
 schedule();
 set_ti_thread_flag(__current_thread_info, 9);
 return -514;
}


 int sys_rt_sigsuspend( struct pt_regs regs)
{
 sigset_t newset;
 sigset_t *unewset;
 size_t sigsetsize;


 sigsetsize = regs.regs[5];
 if (sigsetsize != sizeof(sigset_t))
  return -22;

 unewset = (sigset_t *) regs.regs[4];
 if (({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&newset); __cu_from = (unewset); __cu_len = (sizeof(newset)); if (__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(__cu_from)) | (((unsigned long)(__cu_from)) + ((__cu_len))) | ((__builtin_constant_p((__cu_len)) && (signed long) ((__cu_len)) > 0) ? 0 : ((__cu_len)))))) == 0)), 1)) __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; }))
  return -14;
 sigdelsetmask(&newset, ~(~((1UL << ((9) - 1)) | (1UL << ((23) - 1)))));

 do { do { raw_local_irq_disable(); do { } while (0); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);
 get_current()->saved_sigmask = get_current()->blocked;
 get_current()->blocked = newset;
 recalc_sigpending();
 do { do { do { } while (0); raw_local_irq_enable(); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);

 get_current()->state = 1;
 schedule();
 set_ti_thread_flag(__current_thread_info, 9);
 return -514;
}


 int sys_sigaction(int sig, const struct sigaction *act,
 struct sigaction *oact)
{
 struct k_sigaction new_ka, old_ka;
 int ret;
 int err = 0;

 if (act) {
  old_sigset_t mask;

  if (!__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(act)) | (((unsigned long)(act)) + ((sizeof(*act)))) | ((__builtin_constant_p((sizeof(*act))) && (signed long) ((sizeof(*act))) > 0) ? 0 : ((sizeof(*act))))))) == 0)), 1))
   return -14;
  err |= ({ int __gu_err; do { switch (sizeof(*(&act->sa_handler))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_handler)))), "i" (-14)); (((new_ka.sa.sa_handler))) = (__typeof__(*((&act->sa_handler)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_handler)))), "i" (-14)); (((new_ka.sa.sa_handler))) = (__typeof__(*((&act->sa_handler)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_handler)))), "i" (-14)); (((new_ka.sa.sa_handler))) = (__typeof__(*((&act->sa_handler)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&act->sa_handler))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&act->sa_handler)), "i" (-14)); (((new_ka.sa.sa_handler))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
  err |= ({ int __gu_err; do { switch (sizeof(*(&act->sa_flags))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_flags)))), "i" (-14)); (((new_ka.sa.sa_flags))) = (__typeof__(*((&act->sa_flags)))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_flags)))), "i" (-14)); (((new_ka.sa.sa_flags))) = (__typeof__(*((&act->sa_flags)))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_flags)))), "i" (-14)); (((new_ka.sa.sa_flags))) = (__typeof__(*((&act->sa_flags)))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&act->sa_flags))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&act->sa_flags)), "i" (-14)); (((new_ka.sa.sa_flags))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
  err |= ({ int __gu_err; do { switch (sizeof(*(&act->sa_mask.sig[0]))) { case 1: { long __gu_tmp; __asm__ __volatile__( "1:	" "lb" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_mask.sig[0])))), "i" (-14)); (((mask))) = (__typeof__(*((&act->sa_mask.sig[0])))) __gu_tmp; }; break; case 2: { long __gu_tmp; __asm__ __volatile__( "1:	" "lh" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_mask.sig[0])))), "i" (-14)); (((mask))) = (__typeof__(*((&act->sa_mask.sig[0])))) __gu_tmp; }; break; case 4: { long __gu_tmp; __asm__ __volatile__( "1:	" "lw" "	%1, %3				\n" "2:							\n" "	.section .fixup,\"ax\"				\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section __ex_table,\"a\"			\n" "	"".word" "\t1b, 3b				\n" "	.previous					\n" : "=r" (__gu_err), "=r" (__gu_tmp) : "0" (0), "o" ((*(struct __large_struct *)((&act->sa_mask.sig[0])))), "i" (-14)); (((mask))) = (__typeof__(*((&act->sa_mask.sig[0])))) __gu_tmp; }; break; case 8: { union { unsigned long long l; __typeof__(*((&act->sa_mask.sig[0]))) t; } __gu_tmp; __asm__ __volatile__( "1:	lw	%1, (%3)				\n" "2:	lw	%D1, 4(%3)				\n" "3:	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	move	%1, $0					\n" "	move	%D1, $0					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous					\n" : "=r" (__gu_err), "=&r" (__gu_tmp.l) : "0" (0), "r" ((&act->sa_mask.sig[0])), "i" (-14)); (((mask))) = __gu_tmp.t; }; break; default: __get_user_unknown(); break; } } while (0); __gu_err; });
  if (err)
   return -14;

  siginitset(&new_ka.sa.sa_mask, mask);
 }

 ret = do_sigaction(sig, act ? &new_ka : ((void *)0), oact ? &old_ka : ((void *)0));

 if (!ret && oact) {
  if (!__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(oact)) | (((unsigned long)(oact)) + ((sizeof(*oact)))) | ((__builtin_constant_p((sizeof(*oact))) && (signed long) ((sizeof(*oact))) > 0) ? 0 : ((sizeof(*oact))))))) == 0)), 1))
   return -14;
  err |= ({ __typeof__(*((&oact->sa_flags))) __pu_val; int __pu_err = 0; __pu_val = ((old_ka.sa.sa_flags)); switch (sizeof(*(&oact->sa_flags))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_flags)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_flags)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_flags)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&oact->sa_flags)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&oact->sa_handler))) __pu_val; int __pu_err = 0; __pu_val = ((old_ka.sa.sa_handler)); switch (sizeof(*(&oact->sa_handler))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_handler)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_handler)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_handler)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&oact->sa_handler)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((oact->sa_mask.sig))) __pu_val; int __pu_err = 0; __pu_val = ((old_ka.sa.sa_mask.sig[0])); switch (sizeof(*(oact->sa_mask.sig))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((oact->sa_mask.sig)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((oact->sa_mask.sig)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((oact->sa_mask.sig)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((oact->sa_mask.sig)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&oact->sa_mask.sig[1]))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&oact->sa_mask.sig[1]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[1])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[1])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[1])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&oact->sa_mask.sig[1])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&oact->sa_mask.sig[2]))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&oact->sa_mask.sig[2]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[2])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[2])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[2])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&oact->sa_mask.sig[2])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  err |= ({ __typeof__(*((&oact->sa_mask.sig[3]))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&oact->sa_mask.sig[3]))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[3])))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[3])))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&oact->sa_mask.sig[3])))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&oact->sa_mask.sig[3])), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
  if (err)
   return -14;
 }

 return ret;
}


 int sys_sigaltstack( struct pt_regs regs)
{
 const stack_t *uss = (const stack_t *) regs.regs[4];
 stack_t *uoss = (stack_t *) regs.regs[5];
 unsigned long usp = regs.regs[29];

 return do_sigaltstack(uss, uoss, usp);
}


 void sys_sigreturn( struct pt_regs regs)
{
 struct sigframe *frame;
 sigset_t blocked;
 int sig;

 frame = (struct sigframe *) regs.regs[29];
 if (!__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(frame)) | (((unsigned long)(frame)) + ((sizeof(*frame)))) | ((__builtin_constant_p((sizeof(*frame))) && (signed long) ((sizeof(*frame))) > 0) ? 0 : ((sizeof(*frame))))))) == 0)), 1))
  goto badframe;
 if (({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&blocked); __cu_from = (&frame->sf_mask); __cu_len = (sizeof(blocked)); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; }))
  goto badframe;

 sigdelsetmask(&blocked, ~(~((1UL << ((9) - 1)) | (1UL << ((23) - 1)))));
 do { do { raw_local_irq_disable(); do { } while (0); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);
 get_current()->blocked = blocked;
 recalc_sigpending();
 do { do { do { } while (0); raw_local_irq_enable(); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);

 sig = restore_sigcontext(&regs, &frame->sf_sc);
 if (sig < 0)
  goto badframe;
 else if (sig)
  force_sig(sig, get_current());




 __asm__ __volatile__(
  "move\t$29, %0\n\t"
  "j\tsyscall_exit"
  :
  :"r" (&regs));


badframe:
 force_sig(11, get_current());
}


 void sys_rt_sigreturn( struct pt_regs regs)
{
 struct rt_sigframe *frame;
 sigset_t set;
 stack_t st;
 int sig;

 frame = (struct rt_sigframe *) regs.regs[29];
 if (!__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(frame)) | (((unsigned long)(frame)) + ((sizeof(*frame)))) | ((__builtin_constant_p((sizeof(*frame))) && (signed long) ((sizeof(*frame))) > 0) ? 0 : ((sizeof(*frame))))))) == 0)), 1))
  goto badframe;
 if (({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&set); __cu_from = (&frame->rs_uc.uc_sigmask); __cu_len = (sizeof(set)); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; }))
  goto badframe;

 sigdelsetmask(&set, ~(~((1UL << ((9) - 1)) | (1UL << ((23) - 1)))));
 do { do { raw_local_irq_disable(); do { } while (0); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);
 get_current()->blocked = set;
 recalc_sigpending();
 do { do { do { } while (0); raw_local_irq_enable(); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);

 sig = restore_sigcontext(&regs, &frame->rs_uc.uc_mcontext);
 if (sig < 0)
  goto badframe;
 else if (sig)
  force_sig(sig, get_current());

 if (({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&st); __cu_from = (&frame->rs_uc.uc_stack); __cu_len = (sizeof(st)); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( ".set\tnoreorder\n\t" "jal\t" "__copy_user" "\n\t" ".set\tnoat\n\t" "addu" "\t$1, %1, %2\n\t" ".set\tat\n\t" ".set\treorder" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; }))
  goto badframe;


 do_sigaltstack((stack_t *)&st, ((void *)0), regs.regs[29]);




 __asm__ __volatile__(
  "move\t$29, %0\n\t"
  "j\tsyscall_exit"
  :
  :"r" (&regs));


badframe:
 force_sig(11, get_current());
}


static int setup_frame(struct k_sigaction * ka, struct pt_regs *regs,
 int signr, sigset_t *set)
{
 struct sigframe *frame;
 int err = 0;

 frame = get_sigframe(ka, regs, sizeof(*frame));
 if (!__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(frame)) | (((unsigned long)(frame)) + ((sizeof (*frame)))) | ((__builtin_constant_p((sizeof (*frame))) && (signed long) ((sizeof (*frame))) > 0) ? 0 : ((sizeof (*frame))))))) == 0)), 1))
  goto give_sigsegv;

 err |= install_sigtramp(frame->sf_code, (4000 + 119));

 err |= setup_sigcontext(regs, &frame->sf_sc);
 err |= ({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&frame->sf_mask); __cu_from = (set); __cu_len = (sizeof(*set)); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( "jal\t" "__copy_user" "\n\t" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; });
 if (err)
  goto give_sigsegv;
# 503 "arch/mips/kernel/signal.c"
 regs->regs[ 4] = signr;
 regs->regs[ 5] = 0;
 regs->regs[ 6] = (unsigned long) &frame->sf_sc;
 regs->regs[29] = (unsigned long) frame;
 regs->regs[31] = (unsigned long) frame->sf_code;
 regs->cp0_epc = regs->regs[25] = (unsigned long) ka->sa.sa_handler;



                                             ;
 return 0;

give_sigsegv:
 force_sigsegv(signr, get_current());
 return -14;
}


static int setup_rt_frame(struct k_sigaction * ka, struct pt_regs *regs,
 int signr, sigset_t *set, siginfo_t *info)
{
 struct rt_sigframe *frame;
 int err = 0;

 frame = get_sigframe(ka, regs, sizeof(*frame));
 if (!__builtin_expect(!!((((signed long)(((__current_thread_info->addr_limit).seg) & (((unsigned long)(frame)) | (((unsigned long)(frame)) + ((sizeof (*frame)))) | ((__builtin_constant_p((sizeof (*frame))) && (signed long) ((sizeof (*frame))) > 0) ? 0 : ((sizeof (*frame))))))) == 0)), 1))
  goto give_sigsegv;

 err |= install_sigtramp(frame->rs_code, (4000 + 193));


 err |= copy_siginfo_to_user(&frame->rs_info, info);


 err |= ({ __typeof__(*((&frame->rs_uc.uc_flags))) __pu_val; int __pu_err = 0; __pu_val = ((0)); switch (sizeof(*(&frame->rs_uc.uc_flags))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_flags)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_flags)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_flags)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&frame->rs_uc.uc_flags)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 err |= ({ __typeof__(*((&frame->rs_uc.uc_link))) __pu_val; int __pu_err = 0; __pu_val = ((((void *)0))); switch (sizeof(*(&frame->rs_uc.uc_link))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_link)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_link)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_link)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&frame->rs_uc.uc_link)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; });
 err |= ({ __typeof__(*((&frame->rs_uc.uc_stack.ss_sp))) __pu_val; int __pu_err = 0; __pu_val = (((void *)get_current()->sas_ss_sp)); switch (sizeof(*(&frame->rs_uc.uc_stack.ss_sp))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_sp)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_sp)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_sp)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&frame->rs_uc.uc_stack.ss_sp)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; })
                                                ;
 err |= ({ __typeof__(*((&frame->rs_uc.uc_stack.ss_flags))) __pu_val; int __pu_err = 0; __pu_val = ((sas_ss_flags(regs->regs[29]))); switch (sizeof(*(&frame->rs_uc.uc_stack.ss_flags))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_flags)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_flags)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_flags)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&frame->rs_uc.uc_stack.ss_flags)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; })
                                                   ;
 err |= ({ __typeof__(*((&frame->rs_uc.uc_stack.ss_size))) __pu_val; int __pu_err = 0; __pu_val = ((get_current()->sas_ss_size)); switch (sizeof(*(&frame->rs_uc.uc_stack.ss_size))) { case 1: { __asm__ __volatile__( "1:	" "sb" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_size)))), "i" (-14)); }; break; case 2: { __asm__ __volatile__( "1:	" "sh" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_size)))), "i" (-14)); }; break; case 4: { __asm__ __volatile__( "1:	" "sw" "	%z2, %3		# __put_user_asm\n" "2:							\n" "	.section	.fixup,\"ax\"			\n" "3:	li	%0, %4					\n" "	j	2b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 3b				\n" "	.previous					\n" : "=r" (__pu_err) : "0" (0), "Jr" (__pu_val), "o" ((*(struct __large_struct *)((&frame->rs_uc.uc_stack.ss_size)))), "i" (-14)); }; break; case 8: { __asm__ __volatile__( "1:	sw	%2, (%3)	# __put_user_asm_ll32	\n" "2:	sw	%D2, 4(%3)				\n" "3:							\n" "	.section	.fixup,\"ax\"			\n" "4:	li	%0, %4					\n" "	j	3b					\n" "	.previous					\n" "	.section	__ex_table,\"a\"		\n" "	" ".word" "	1b, 4b				\n" "	" ".word" "	2b, 4b				\n" "	.previous" : "=r" (__pu_err) : "0" (0), "r" (__pu_val), "r" ((&frame->rs_uc.uc_stack.ss_size)), "i" (-14)); }; break; default: __put_user_unknown(); break; } __pu_err; })
                                                  ;
 err |= setup_sigcontext(regs, &frame->rs_uc.uc_mcontext);
 err |= ({ void *__cu_to; const void *__cu_from; long __cu_len; do { do { } while (0); } while (0); __cu_to = (&frame->rs_uc.uc_sigmask); __cu_from = (set); __cu_len = (sizeof(*set)); __cu_len = ({ register void *__cu_to_r __asm__("$4"); register const void *__cu_from_r __asm__("$5"); register long __cu_len_r __asm__("$6"); __cu_to_r = (__cu_to); __cu_from_r = (__cu_from); __cu_len_r = (__cu_len); __asm__ __volatile__( "jal\t" "__copy_user" "\n\t" : "+r" (__cu_to_r), "+r" (__cu_from_r), "+r" (__cu_len_r) : : "$8", "$9", "$10", "$11", "$12", "$15", "$24", "$31", "$0", "memory"); __cu_len_r; }); __cu_len; });

 if (err)
  goto give_sigsegv;
# 561 "arch/mips/kernel/signal.c"
 regs->regs[ 4] = signr;
 regs->regs[ 5] = (unsigned long) &frame->rs_info;
 regs->regs[ 6] = (unsigned long) &frame->rs_uc;
 regs->regs[29] = (unsigned long) frame;
 regs->regs[31] = (unsigned long) frame->rs_code;
 regs->cp0_epc = regs->regs[25] = (unsigned long) ka->sa.sa_handler;



                                             ;

 return 0;

give_sigsegv:
 force_sigsegv(signr, get_current());
 return -14;
}

struct mips_abi mips_abi = {

 .setup_frame = setup_frame,

 .setup_rt_frame = setup_rt_frame,
 .restart = (4000 + 253)
};

static int handle_signal(unsigned long sig, siginfo_t *info,
 struct k_sigaction *ka, sigset_t *oldset, struct pt_regs *regs)
{
 int ret;

 switch(regs->regs[0]) {
 case 516:
 case 514:
  regs->regs[2] = 4;
  break;
 case 512:
  if (!(ka->sa.sa_flags & 0x10000000)) {
   regs->regs[2] = 4;
   break;
  }

 case 513:
  regs->regs[7] = regs->regs[26];
  regs->cp0_epc -= 8;
 }

 regs->regs[0] = 0;

 if (((ka)->sa.sa_flags & 0x00000008))
  ret = get_current()->thread.abi->setup_rt_frame(ka, regs, sig, oldset, info);
 else
  ret = get_current()->thread.abi->setup_frame(ka, regs, sig, oldset);

 do { do { raw_local_irq_disable(); do { } while (0); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);
 sigorsets(&get_current()->blocked, &get_current()->blocked, &ka->sa.sa_mask);
 if (!(ka->sa.sa_flags & 0x40000000))
  sigaddset(&get_current()->blocked, sig);
 recalc_sigpending();
 do { do { do { } while (0); raw_local_irq_enable(); } while (0); do { do { } while (0); (void)0; (void)(&get_current()->sighand->siglock); } while (0); } while (0);

 return ret;
}

static void do_signal(struct pt_regs *regs)
{
 struct k_sigaction ka;
 sigset_t *oldset;
 siginfo_t info;
 int signr;






 if (!(((regs)->cp0_status & 0x18) == 0x10))
  return;

 if (test_ti_thread_flag(__current_thread_info, 9))
  oldset = &get_current()->saved_sigmask;
 else
  oldset = &get_current()->blocked;

 signr = get_signal_to_deliver(&info, &ka, regs, ((void *)0));
 if (signr > 0) {

  if (handle_signal(signr, &info, &ka, oldset, regs) == 0) {






   if (test_ti_thread_flag(__current_thread_info, 9))
    clear_ti_thread_flag(__current_thread_info, 9);
  }

  return;
 }






 if (regs->regs[0]) {
  if (regs->regs[2] == 514 ||
      regs->regs[2] == 512 ||
      regs->regs[2] == 513) {
   regs->regs[7] = regs->regs[26];
   regs->cp0_epc -= 8;
  }
  if (regs->regs[2] == 516) {
   regs->regs[2] = get_current()->thread.abi->restart;
   regs->regs[7] = regs->regs[26];
   regs->cp0_epc -= 4;
  }
  regs->regs[0] = 0;
 }





 if (test_ti_thread_flag(__current_thread_info, 9)) {
  clear_ti_thread_flag(__current_thread_info, 9);
  sigprocmask(3, &get_current()->saved_sigmask, ((void *)0));
 }
}





 void do_notify_resume(struct pt_regs *regs, void *unused,
 __u32 thread_info_flags)
{

 if (thread_info_flags & ((1<<1) | (1<<9)))
  do_signal(regs);
}
