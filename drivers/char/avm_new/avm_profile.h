#ifndef __avm_profile_h__

#if defined(CONFIG_MIPS_MT_SMTC)
#define VPE_NR_CPUS NR_CPUS

#else/*--- #if defined(CONFIG_MIPS_MT_SMTC) ---*/
#define VPE_NR_CPUS  1 
#endif/*--- #else ---*//*--- #if defined(CONFIG_MIPS_MT_SMTC) ---*/

extern int profilestat_category(char *txtbuf, int txtbuf_len, unsigned int cpu_offset, unsigned int cpus, unsigned int full);
extern int profilestat_totalcall(char *txtbuf, int txtbuf_len, unsigned int cpu_offset, unsigned int cpus, unsigned int weight);
extern int get_user_info(char *buf, unsigned int maxbuflen, pid_t pid, unsigned long addr);
extern int __get_userinfo(char *buf, unsigned int maxbuflen, struct mm_struct *mmm, unsigned long addr);
#endif/*--- #ifndef __avm_profile_h__ ---*/
