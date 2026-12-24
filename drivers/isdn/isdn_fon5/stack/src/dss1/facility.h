/*--------------------------------------------------------------------------*\
 *
 * $Id: facility.h 1.9 2000/12/01 10:26:28Z HJOrtmann Exp $
 *
 * $Log: facility.h $
 * Revision 1.9  2000/12/01 10:26:28Z  HJOrtmann
 * - KL/ST: CCNR, Bugfix CCBS, MCID
 * Revision 1.8  1999/08/02 14:14:01Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.7  1999/06/29 14:51:58Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.6  1999/05/31 12:40:38  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.5  1998/10/06 13:54:03  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.4  1998/02/23 14:14:07  HJOrtmann
 * Revision 1.3  1998/02/13 13:44:01  HJOrtmann
 * - HJO: Ausgaben nur über DEBUG
 * Revision 1.2  1998/02/13 10:29:01  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:08  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
#ifndef _facility_h_
#define _facility_h_

#ifdef __cplusplus
extern "C" {
#endif

#include "d3data.h"

#if !defined(NDEBUG)
/*----- #define DEBUG -----*/
#endif

typedef enum _D3_FacTOperationClass {
    OC_LOCAL,
    OC_CCBS,
    OC_ECT,
    OC_MWI,
    OC_CCNR,
    EndOfClasses    /* muss letztes Element sein */
} D3_FacTOperationClass;

extern void D3_HandleFacilities(BYTE *Facility, D3_INFO *pD3Info);
extern int D3_NextInvokeID(void);

#ifdef __cplusplus
}
#endif

#endif  /* _facility_h_ */
