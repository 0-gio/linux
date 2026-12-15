/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/

#if defined(CONFIG_LANTIQ)
/*--------------------------------------------------------------------------------*\
 * Export-Fkt. aus vpe_link.c
\*--------------------------------------------------------------------------------*/
int VPELink_PreInit(unsigned int flag);
void VPELink_Init(void);
void VPELink_Activate(unsigned int (*rxtxcomplete)(void));
/*---  * muss regelmaessig z.B. per Timerrequest getriggert werden! (context = 0) ---*/
void VPELink_Poll(unsigned context);
void VPELink_Deactivate(void);
void VPELink_Exit(void);
void VPELink_PostExit(void);
int  VPELink_SuspendResume(unsigned int resume);
void VPELink_StatusPCMBus(char *prefix, unsigned int checktdm);
struct _pcmlink_dsp_mips *VPELink_SharedMemory(void);
unsigned long VPELink_DSP_HOST_ADDR(unsigned long addr, unsigned int cachable);

void dsp_zerberus(unsigned int enable);
void dsp_checkhw(void);
#endif/*--- #if defined(CONFIG_LANTIQ) ---*/
