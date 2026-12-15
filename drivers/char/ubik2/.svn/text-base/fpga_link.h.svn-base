/*--------------------------------------------------------------------------------*\
 * obsolet, da PCMBus im C55 bzw. VPE-Nutzung
\*--------------------------------------------------------------------------------*/
#ifndef __fpga_link_h__
#define __fpga_link_h__

#if defined(CONFIG_MIPS_UR8) || defined(CONFIG_ARCH_PUMA5) || (defined(CONFIG_LANTIQ) && defined(PCMLINK_FRAME_IRQ)) || defined(CONFIG_MACH_ATHEROS)

#define PCMBUS_ON_HOSTCPU

#include "fpga_memshared.h"
#include "mcsptdm_link.h"

/*--------------------------------------------------------------------------------*\
 * Export-Fkt. für fpga_link.c aus PCM-Bus-spezifischen isdnanalog.c/dectanalog.c
\*--------------------------------------------------------------------------------*/
void fpgadata_init(struct _pcmlink_dsp_mips **pmemshared, struct _mcsptdm_definitions **pmcspdma, unsigned int abmode);
void fpgadata_exit(void);
void fpgadata_restart(unsigned int dmadescriptorcount);
void fpgadata_mask(unsigned int mask, unsigned int reg);
int fpgadata_synced(void);
int fpgadata_handler(void);
void fpgadata_status(char *prefix);

/*--------------------------------------------------------------------------------*\
 * Export-Fkt. aus fpga_link.c
\*--------------------------------------------------------------------------------*/
int FPGALink_PreInit(unsigned int flag);
void FPGALink_Init(void);
void FPGALink_Activate(unsigned int (*rxtxcomplete)(void));
/*---  * muss regelmaessig z.B. per Timerrequest getriggert werden! (context = 0) ---*/
void FPGALink_Poll(unsigned context);
void FPGALink_Deactivate(void);
void FPGALink_Exit(void);
void FPGALink_PostExit(void);
int  FPGALink_SuspendResume(unsigned int resume);
void FPGALink_StatusPCMBus(char *prefix, unsigned int checktdm);
struct _pcmlink_dsp_mips *FPGALink_SharedMemory(void);
void FPGALink_SetBehaviour(unsigned int value);

#else
#undef PCMBUS_ON_HOSTCPU
#endif


#endif/*--- #ifndef __fpga_link_h__ ---*/
