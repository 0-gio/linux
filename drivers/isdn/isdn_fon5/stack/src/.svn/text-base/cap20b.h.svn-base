/*---------------------------------------------------------------------------*\

 * $Id: cap20b.h 1.8 2004/06/02 07:55:27Z MPlein Exp $

 * $Log: cap20b.h $
 * Revision 1.8  2004/06/02 07:55:27Z  MPlein
 * -MP: DTRANSP_OVER_B
 * Revision 1.7  1999/06/11 09:21:07Z  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.6  1998/02/11 12:40:42  HJOrtmann
 * - HJO/MP: first try: bei DEAKT_REQ B-Kanal 'zumachen' (NCCI-State)
 * Revision 1.5  1996/10/10 18:22:04  HJORTMANN
 * - HJO: PLCI/NCCI Freigabe synchronisiert D/B3<-->CAPI
 * Revision 1.4  1996/09/05 17:52:55  HJORTMANN
 * - HJO: capi20 included
 * Revision 1.3  1996/06/10 10:31:31  DFRIEDEL
 * - Diego: Integration Fax in E1
 *          Keine B3_Enqueue Funktionsreferenz mehr
 * Revision 1.2  1996/04/17 10:49:25  HJORTMANN
 * -HJO: PLCI/NCCI erhalten ja eigenes adr-Feld (mehrere NCCIs pro PLCI)
 * Revision 1.1  1996/03/08 16:21:39  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#ifndef _CAP20B_H_
#define _CAP20B_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "capi20.h"

typedef enum {
    CAP_NCCI_STATE_0,
    CAP_NCCI_STATE_1,
    CAP_NCCI_STATE_2,
    CAP_NCCI_STATE_3,
    CAP_NCCI_STATE_4,
    CAP_NCCI_STATE_5,
    CAP_NCCI_STATE_ACT,
    CAP_NCCI_STATE_IN_DEAKT,
    CAP_NCCI_STATE_IN_RELEASE
} CAP_NCCISTATE;

typedef struct __cap20_ncci {
    _cdword     ApplAdr;
    CAP_NCCISTATE   State;
    BCHAN       BChan;
    PLCI        plci;
    _cword      ApplId;
} _cap20_ncci;

#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
extern _cap20_ncci  *CAP20_N;

#define CAP_NCCIAdr(n)      CAP20_N[n].ApplAdr
#define CAP_NCCIState(n)    CAP20_N[n].State
#define CAP_NCCIBCH(n)      CAP20_N[n].BChan
#define CAP_NCCIPLCI(n)     CAP20_N[n].plci
#define CAP_NCCIApplId(n)   CAP20_N[n].ApplId
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define CAP_FLAGS_QBIT      0x01
#define CAP_FLAGS_MBIT      0x02
#define CAP_FLAGS_DBIT      0x04
#define CAP_FLAGS_EXPBIT    0x08
#define CAP_FLAGS_FRAMINGERROR  0x80
#define CAP_CHECKFLAGS(f)   ( (f) & ~0x8F )


#if ((! defined(NO_BCHANNEL)) || defined(DTRANSP_OVER_B))
extern BOOL CAPI_BActiv(PLCI plci);
extern void CAPI_BFinitNCCI(NCCI ncci);
extern void CAP_BDoDisconnectB3Resp(NCCI ncci);
extern void CAP_BDeactivateBChan (BCHAN BCh);
#endif

#ifdef __cplusplus
}
#endif

#endif
