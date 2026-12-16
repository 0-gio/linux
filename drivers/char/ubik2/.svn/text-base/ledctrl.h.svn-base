/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __ledctrl_h__
#define __ledctrl_h__

#if defined(CONFIG_MIPS_UR8)
int LEDCtrl_Handler(void *ll_handle);
int LEDCtrlLink_PreInit(unsigned int flag);
void LEDCtrlLink_Init(void);
void LEDCtrlLink_Activate(unsigned int (*rxtxcomplete)(void));
void LEDCtrlLink_Deactivate(void);
void LEDCtrlLink_Exit(void);
void LEDCtrlLink_Poll(unsigned context);
void LEDCtrlLink_PostExit(void);
int  LEDCtrlLink_SuspendResume(unsigned int resume);
void LEDCtrlLink_StatusPCMBus(char *prefix, unsigned int checktdm);

/*--- die C55-Loesung ---*/
int C55LEDCtrl_Handler(void *ll_handle);
int C55LEDCtrlLink_PreInit(unsigned int flag);
void C55LEDCtrlLink_Init(void);
void C55LEDCtrlLink_Activate(unsigned int (*rxtxcomplete)(void));
void C55LEDCtrlLink_Deactivate(void);
void C55LEDCtrlLink_Exit(void);
void C55LEDCtrlLink_Poll(unsigned context);
void C55LEDCtrlLink_PostExit(void);
int  C55LEDCtrlLink_SuspendResume(unsigned int resume);
void C55LEDCtrlLink_ReinitPCMBus(void);
void C55LEDCtrlLink_StatusPCMBus(char *prefix, unsigned int checktdm);
struct _pcmlink_dsp_mips *C55LEDCtrlLink_SharedMemory(void);
unsigned long C55LEDCtrlLink_DSP_HOST_ADDR(unsigned long addr, unsigned int cacheable);

#endif/*--- #if defined(CONFIG_MIPS_UR8) ---*/

#endif/*--- #ifndef __ledctrl_h__ ---*/
