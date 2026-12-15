/*---------------------------------------------------------------------------*\

 * $Id: d3_hndlr.h 1.6 1999/08/04 15:41:56Z HJOrtmann Exp $

 * $Log: d3_hndlr.h $
 * Revision 1.6  1999/08/04 15:41:56Z  HJOrtmann
 * - HJO/SvenT: D3 Timermodell wg. C4 u.a.
 * Revision 1.5  1999/06/09 14:35:34  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.4  1999/05/31 12:40:33  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.3  1999/03/01 16:36:53  HJOrtmann
 * - HJO: guard against multiple inclusion
 * Revision 1.2  1998/10/06 13:53:58  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.1  1996/03/08 16:21:47  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef D3_HNDLR_INC
#define D3_HNDLR_INC

#ifdef __cplusplus
extern "C" {
#endif

extern void D3_HandlerInit(void);
extern void D3_Handler(void);
extern void D3_SETTIMER(int State);
extern void D3_SETTIMER_EXPLICIT(int State, int TimerValue);
extern void D3_ProtocolInit(void);

extern void *pD3_CAPIParam;
#define     D3_CAPIParam            ( *((D3_SETUP_INFO *)pD3_CAPIParam) )

#ifdef __cplusplus
}
#endif

#endif /* D3_HNDLR_INC */
