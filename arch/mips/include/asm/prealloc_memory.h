#ifndef _ARCH_ASM_PREALLOC_MEMORY_H_
#define _ARCH_ASM_PREALLOC_MEMORY_H_

// ============================== 
// Hinweis in eigener Sache:
// =========================
// Der unten folgende Block exitiert auch in der Datei 'include/linux/env.h'.
// Das ist gewollt, um Abhaengigkeiten zu den WLAN-Tools zu erfuellen.
#if defined(CONFIG_MIPS_UR8_C55_MEMORY) && (CONFIG_MIPS_UR8_C55_MEMORY > 0)
int prom_c55_get_base_memory(unsigned int *base, unsigned int *len);
#else
static inline int prom_c55_get_base_memory(unsigned int *base __attribute__ ((unused)), unsigned int *len __attribute__ ((unused))) { return -1; } 
#endif

#if defined(CONFIG_MIPS_UR8_WLAN_MEMORY) && (CONFIG_MIPS_UR8_WLAN_MEMORY > 0)
int prom_wlan_get_base_memory(unsigned int *base, unsigned int *len);
#else
static inline int prom_wlan_get_base_memory(unsigned int *base __attribute__ ((unused)), unsigned int *len __attribute__ ((unused))) { return -1; } 
#endif
// ============================== 
#endif /*--- #ifndef _ARCH_ASM_PREALLOC_MEMORY_H_ ---*/

