/*--------------------------------------------------------------------------------*\
 * c55x_load.c
\*--------------------------------------------------------------------------------*/
#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
int c55xinit(char *hexfile);
void c55xexit(void);
void c55xregistercompletetrigger(unsigned int c55x_completed(void));
void c55xunregistercompletetrigger(void);
unsigned long c55xtohostaddr(unsigned long addr, unsigned int cachable_len);
int c55xsuspendresume(unsigned int resume);
int c55xmaininit(char *hexfile);
void c55xmainexit(void);
struct  _pcmlink_dsp_mips *c55xsharedmem(void);
void c55xdectframe_gpioinit(unsigned int unreset);
unsigned int c55xdectframe_gpioread(void);

void dsp_checkhw(void);
#endif/*--- #else ---*//*--- #if defined(CONFIG_MIPS_UR8) ---*/

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5)
/*--------------------------------------------------------------------------------*\
 * Export-Fkt. aus c55_link.c
\*--------------------------------------------------------------------------------*/
int C55Link_PreInit(unsigned int flag);
void C55Link_Init(void);
void C55Link_Activate(unsigned int (*rxtxcomplete)(void));
/*---  * muss regelmaessig z.B. per Timerrequest getriggert werden! (context = 0) ---*/
void C55Link_Poll(unsigned context);
void C55Link_Deactivate(void);
void C55Link_Exit(void);
void C55Link_PostExit(void);
int  C55Link_SuspendResume(unsigned int resume);
void C55Link_ReinitPCMBus(void);
void C55Link_StatusPCMBus(char *prefix, unsigned int checktdm);
struct _pcmlink_dsp_mips *C55Link_SharedMemory(void);
unsigned long C55Link_DSP_HOST_ADDR(unsigned long addr, unsigned int cachable);
#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/
