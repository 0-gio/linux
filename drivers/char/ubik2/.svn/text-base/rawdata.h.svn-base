/*--------------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------------*/
#ifndef __rawdata_h__
#define __rawdata_h__

#if defined(PCMLINK_DUMP)

int RawDataLink_Handler(void *ll_handle);
int RawDataLink_PreInit(unsigned int flag);
void RawDataLink_Init(void);
void RawDataLink_Activate(unsigned int (*rxtxcomplete)(void));
void RawDataLink_Deactivate(void);
void RawDataLink_Exit(void);
void RawDataLink_PostExit(void);
void RawDataLink_Poll(unsigned context);
int RawData_Handler(void *ll_handle);
int  RawDataLink_SuspendResume(unsigned int resume);
#endif/*--- #if defined(PCMLINK_DUMP) ---*/

#endif/*--- #ifndef __rawdata_h__ ---*/
