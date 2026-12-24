/*---------------------------------------------------------------------------*\

 * $Id: x25_send.h 1.6 2001/01/23 10:18:14Z HJOrtmann Exp $

 * $Log: x25_send.h $
 * Revision 1.6  2001/01/23 10:18:14Z  HJOrtmann
 * - MP: textueller Rundumschlag
 * Revision 1.5  1999/09/06 13:10:54Z  HJOrtmann
 * - HJO/MP: Parameter E3->E2->E3 (f¸r NCCI/sp‰ter PLCI),
 *            DATA_ Messages mit Connection Identifier
 * Revision 1.4  1999/06/09 14:35:36  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion"
 * Revision 1.3  1998/01/16 15:26:27  HJOrtmann
 * - MP: neue E2 (Statusmaschinen), neue Ressourcefreigabe (kein READY_IND mehr)
 * Revision 1.2  1997/06/03 14:25:14  HJOrtmann
 * - HJO/MP: X.25 PVCs
 * Revision 1.1  1996/03/08 16:22:21  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _X25SD_H
#define _X25SD_H

#ifdef X25

/*-------------------------------------------------------------------------*\
 * Lokale Includes
\*-------------------------------------------------------------------------*/
#include "x25_pmac.h"
/*-------------------------------------------------------------------------*\
 * Alle notwendigen Infos fÅr X25_SendPaket
\*-------------------------------------------------------------------------*/
typedef struct
{
    X25T_PaketTyp            Cmd;
    BDATA                    BData;
    BYTE                     Diag;
    BOOL                     Success;
} X25TSd_Info;
/*-------------------------------------------------------------------------*\
 * Macros
\*-------------------------------------------------------------------------*/
#define X25VSd_Cmd           X25Sd_Info.Cmd
#define X25VSd_BData         X25Sd_Info.BData
#define X25VSd_Diag          X25Sd_Info.Diag
#define X25VSd_Success       X25Sd_Info.Success
/*-------------------------------------------------------------------------*\
 * Prototyping
\*-------------------------------------------------------------------------*/
extern X25TSd_Info           X25Sd_Info;
/*-------------------------------------------------------------------------*/
extern BOOL X25Sd_SendPaket(void);
/*-------------------------------------------------------------------------*/
extern BOOL X25Sd_PmSendPaket(void);
/*-------------------------------------------------------------------------*/
extern BOOL X25Sd_RmSendPaket(void);
/*-------------------------------------------------------------------------*/
extern BOOL X25Sd_DmSendPaket(void);
/*-------------------------------------------------------------------------*/
extern BOOL X25Sd_SendExtPaket(void);
/*-------------------------------------------------------------------------*/
extern void X25Sd_SendStatic(void);
/*-------------------------------------------------------------------------*/
extern void X25Sd_SendIFramesAgain(void);
/*-------------------------------------------------------------------------*/
extern void X25Sd_SendNextIFrames
       (BOOL                 InclGesendete);
/*-------------------------------------------------------------------------*/
extern void X25Sd_SendStaticReceiveReady(void);
/*-------------------------------------------------------------------------*/
#define X25MSd_Reject() \
        X25VSd_Cmd = X25C_Rej; \
        X25Sd_SendStatic()
/*-------------------------------------------------------------------------*/
#define X25MSd_ReceiveNotReady() \
        X25VSd_Cmd = X25C_Rnr; \
        X25Sd_SendStatic()
/*-------------------------------------------------------------------------*/
#define X25MSd_ReceiveReady() \
        X25Sd_SendStaticReceiveReady()
/*-------------------------------------------------------------------------*/
#define X25MSd_ResetConf(Diag) \
        X25VSd_Diag = Diag; \
        X25VSd_Cmd = X25C_ResetConf; \
        X25Sd_SendStatic()
/*-------------------------------------------------------------------------*/
#define X25MSd_RestartReq(Diag) \
        X25VSd_Diag = Diag; \
        X25VSd_Cmd = X25C_RestartReqInd; \
        X25VSd_Success = X25Sd_RmSendPaket()
/*-------------------------------------------------------------------------*/
#define X25MSd_RestartConf(Diag) \
        X25VSd_Diag = Diag; \
        X25VSd_Cmd = X25C_RestartConf; \
        X25VSd_Success = X25Sd_RmSendPaket()
/*-------------------------------------------------------------------------*/
#define X25MSd_ClearConf() \
        X25VSd_Cmd = X25C_ClearConf; \
        X25VSd_Success = X25Sd_RmSendPaket()
/*-------------------------------------------------------------------------*/
#define X25MSd_ClearReq(Diag) \
        X25VSd_Cmd = X25C_ClearReqInd;  \
        X25VSd_Diag = Diag; \
        X25VSd_Success = X25Sd_PmSendPaket()
/*-------------------------------------------------------------------------*/
#define X25MSd_CallReq() \
        X25VSd_Cmd = X25C_CallReq_IncomingCall; \
        X25VSd_Success = X25Sd_PmSendPaket()
/*-------------------------------------------------------------------------*/
#define X25MSd_CallAccept() \
        X25VSd_Cmd = X25C_CallConnectedAccepted; \
        X25VSd_Success = X25Sd_PmSendPaket()
/*-------------------------------------------------------------------------*/
#if ! defined(NDEBUG)
#define X25MSd_Diagnostic(Diag) \
        CA_PRINTF( "\n[%x]X25MSd_Diagnostic %x (file %s, line %d)", B3_BChan, \
                   Diag, __FILE__, __LINE__); \
        X25VSd_Cmd = X25C_Diagnostic; \
        X25VSd_Diag = Diag; \
        X25VSd_Success = X25Sd_RmSendPaket()
#else /* ! defined(NDEBUG) */
#define X25MSd_Diagnostic(Diag) \
        X25VSd_Cmd = X25C_Diagnostic; \
        X25VSd_Diag = Diag; \
        X25VSd_Success = X25Sd_RmSendPaket()
#endif /* ! defined(NDEBUG) */
/*-------------------------------------------------------------------------*/
#define X25MSd_ResetReq(Diag) \
        X25VSd_Cmd = X25C_ResetReqInd; \
        X25VSd_Diag = Diag; \
        X25VSd_Success = X25Sd_DmSendPaket()
/*-------------------------------------------------------------------------*/
#define X25MSd_Data(BData) \
        X25VSd_Cmd = X25C_Data; \
        X25VSd_BData = BData; \
        X25VSd_Success = X25Sd_DmSendPaket()


#endif /* X25 */
#endif /* _X25SD_H */
