/*---------------------------------------------------------------------------*\

 * $Id: tiirq.h 1.2 1999/06/09 14:35:35Z MPommerenke Exp $

 * $Log: tiirq.h $
 * Revision 1.2  1999/06/09 14:35:35Z  MPommerenke
 * - MaPom: "Header file not guarded against multiple inclusion" 
 * Revision 1.1  1996/03/08 16:22:08  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef TIIRQ_H_
#define TIIRQ_H_


#ifdef __cplusplus
extern "C" {
#endif

/*----------------------------------------------------------------------------*\
 * (De) Installiert Timer-IR-Handler (ben”tigt extern void TI_IRQ(void) )
\*----------------------------------------------------------------------------*/
extern	int _TI_INSTALL (void);
extern	int _TI_DEINSTALL (void);


#ifdef __cplusplus
}
#endif
#endif /*--- #ifndef TIIRQ_H_ ---*/
