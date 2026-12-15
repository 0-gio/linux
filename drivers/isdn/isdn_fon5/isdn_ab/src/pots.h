/****************************************************************************
 * $Id: pots.h 1.8 2005/07/11 12:01:48Z strevisany Exp $

 * $Log: pots.h $
 * Revision 1.8  2005/07/11 12:01:48Z  strevisany
 * Revision 1.7  2005/07/06 10:59:59Z  strevisany
 * - CLIP-Erkennung für Microvoip
 * Revision 1.6  2005/03/14 12:49:28Z  strevisany
 * Revision 1.4  2005/02/25 12:03:52Z  strevisany
 * Revision 1.3  2005/02/24 15:54:49Z  strevisany
 ****************************************************************************/

#ifndef _pots_h_
#define _pots_h_

#ifdef __cplusplus
extern "C" {
#endif

/*=========================Lokale defines===================================*/
/*=========================Funktionen=======================================*/
extern void HandlePOTS(void);
extern void Set_POTS_OHState(int Slot, int Offhook);
extern void Set_POTS_Timeslot(int Slot, char R_Timeslot, char X_Timeslot);
extern void Dial_POTS(int Slot, char *number, int len);
#define POTS_Set_Timeslot(rx, tx) Set_POTS_Timeslot(0, rx, tx);
#define POTS_ReleaseReq() Set_POTS_OHState(0,0);
#define POTS_RejectReq() Set_POTS_OHState(0,-1);
#define POTS_EstablishReq_outgoing() Set_POTS_OHState(0,1);
#define POTS_EstablishReq_Incomming() Set_POTS_OHState(0,2);
#define POTS_DialNumber(nr, len) Dial_POTS(0, nr, len);
/*==========================================================================*\
 vom pots_d3 bereitgestellte callbacks
\*==========================================================================*/
#if defined(__linux__)
extern void POTS_EstablishConf(unsigned Cause);
extern unsigned POTS_IncomingInd(char *Rufnummer);
extern unsigned POTS_IncomingCLID(int BChan, char *Rufnummer);
#endif
#if defined(_USE_FPGA_)
extern void Test_POTS_CLIP_And_Busy(int Slot, unsigned int Chan, unsigned char *fifo, int len);
#endif
/*==========================================================================*/
#ifdef __cplusplus
}
#endif
#endif
