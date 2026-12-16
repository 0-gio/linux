/*-------------------------------------------------------------------------*\
 * $Id: d2_mini.h 1.3 2003/10/21 09:14:00Z Mplein Exp $
 * $Log: d2_mini.h $
 * Revision 1.3  2003/10/21 09:14:00Z  Mplein
 * -MP: Kosmetik
 * Revision 1.2  2003/10/13 11:04:10Z  strevisany
 * - ST: jetzt laeuft es
 * Revision 1.1  2003/10/09 10:03:30Z  Mplein
 * Initial revision
\*-------------------------------------------------------------------------*/
#ifndef _D2_MINI_H_
#define _D2_MINI_H_
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FRITZX)
extern void D2_BootloaderSaveFrameInfo
       ( unsigned char       TeiValue,
         unsigned char       NrValue
       );
#endif /* defined(FRITZX) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FRITZX)
unsigned int D2_BootloaderGetFrameInfo(void);
#endif /* defined(FRITZX) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FRITZX) && defined(BOOT)
extern void D2_BootloaderRxHandler
       ( unsigned char       *IncomingBuffer,
         unsigned int        Count
       );
#endif /* defined(FRITZX) && defined(BOOT) */
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#if defined(FRITZX) && defined(BOOT)
extern void D2_BootloaderSendDisc(void);
#endif /* defined(FRITZX) && defined(BOOT) */

#endif /* _D2_MINI_H_ */
