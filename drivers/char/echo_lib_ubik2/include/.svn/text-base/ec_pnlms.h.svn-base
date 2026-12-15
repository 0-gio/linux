/*! --------------------------------------------------------------------*\
 * \file:   ec_pnlms.h
 * \author: mbrueggenwirth
 *
 *
 * \brief Echo Canceller: integer Version des PNLMS Algorithmus
 * 
 * Created on 20. Juli 2010, 15:39
 \*---------------------------------------------------------------------*/

#ifndef _EC_PNLMS_H
#define	_EC_PNLMS_H

#ifdef	__cplusplus
extern "C"
{
#endif
#include <stdint.h>

#define PNLMS_TAPS 128


typedef struct pnlms
{
    int32_t Koeffs[PNLMS_TAPS];
    int16_t TDL   [PNLMS_TAPS];
} PNLMS;


void    PNLMS_Init(PNLMS * p);
int16_t PNLMS_Filter(PNLMS * p,int16_t tx);
void    PNLMS_Adapt(PNLMS * p,int16_t err);



#ifdef	__cplusplus
}
#endif

#endif	/* _EC_PNLMS_H */

