/*---------------------------------------------------------------------------*\

 * $Id: cip.c 1.12 2006/04/19 06:33:22Z strevisany Exp $

 * $Log: cip.c $
 * Revision 1.12  2006/04/19 06:33:22Z  strevisany
 * Revision 1.11  2004/03/15 12:22:17Z  strevisany
 * - SIP-Routing hinzugefuegt
 * Revision 1.10  2000/07/10 14:22:45Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.9  1999/09/10 14:11:55Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.8  1999/07/28 13:47:52Z  HJOrtmann
 * - HJO/KL: unbestimmte Längenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.7  1999/06/07 13:23:15Z  HJOrtmann
 * - HJO: strings als RO behandeln
 * Revision 1.6  1999/05/18 08:14:26  HJOrtmann
 * - HJO/KL: Parameter Outmask kann NULL sein
 * Revision 1.5  1999/03/02 13:02:06  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.4  1998/10/16 13:41:57  HJOrtmann
 * - HJO: bei CIP aus BC: Zusatzinformationen ignorieren
 * Revision 1.3  1998/09/24 11:47:07  HJOrtmann
 * - HJO: AUSTEL/CT1 wie DSS1
 *        NNP Italy: CPN>25 --> overlapped sending, ADRLEN auf 25
 * Revision 1.2  1998/02/04 11:08:39  HJOrtmann
 * - HJO: bei BC --> CIP extension bit ignorieren
 * Revision 1.1  1997/03/24 09:18:19  HJORTMANN
 * Initial revision
 * Revision 1.3  1996/10/28 16:20:01  HJORTMANN
 * - HJO/MAPOM: Integration GSM
 * Revision 1.2  1996/09/09 10:52:46  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.1  1996/08/19 17:40:38  HJORTMANN
 * Initial revision
 * Revision 1.2  1996/06/11 09:09:51  HJORTMANN
 * - HJO: Zulassung DSS1 nach ETS 300 322 (K1197 CTS2)
 * Revision 1.1  1996/03/08 16:22:31  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "capi20.h"
#include "cap20.h"
#include "d3data.h"
#include "d3_scan.h"
#include "cip.h"
#if defined(GSM)
#include "gsm.h"
#endif

static int _BCMAP[] = { 1, 4, 2, 2, 2, 2, 2, 2, 2, 2, 9, 9, 2};
static BYTE *_BC[CIPVALUE_SIP_NT_UNRESTRICTED + 1];
static BYTE *_BC1[CIPVALUE_SIP_NT_UNRESTRICTED + 1];
static BYTE *_HLC[13];

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CIP_Init(void) {

    _BC[0] = (BYTE *)"\x00";
    _BC[2] = (BYTE *)"\x02\x88\x90";
    _BC[3] = (BYTE *)"\x02\x89\x90";
    _BC[5] = (BYTE *)"\x02\x91\x90";
    _BC[6] = (BYTE *)"\x02\x98\x90";
    _BC[7] = (BYTE *)"\x04\x88\xC0\xC6\xE6";
    _BC[8] = (BYTE *)"\x04\x88\x90\x21\x8F";
    _BC[9] = (BYTE *)"\x03\x91\x90\xA5";
    /* SIP */
    _BC[10] = (BYTE *)"\x03\xE0\x90\xA3"; /* CIPVALUE_SIP_NT_SPEECH */
    _BC[11] = (BYTE *)"\x03\xE0\x90\xE3"; /* CIPVALUE_SIP_NT_3_1_KHZ */
    _BC[12] = (BYTE *)"\x02\xE8\x90"; /* CIPVALUE_SIP_NT_UNRESTRICTED */

    /*----- ignore extension bits (BC 1..6) -----*/
    _BC1[0] = (BYTE *)"\x00";
    _BC1[2] = (BYTE *)"\x02\x88\x10";
    _BC1[3] = (BYTE *)"\x02\x89\x10";
    _BC1[5] = (BYTE *)"\x02\x91\x10";
    _BC1[6] = (BYTE *)"\x02\x98\x10";
    _BC1[7] = (BYTE *)"\x04\x88\xC0\xC6\xE6";
    _BC1[8] = (BYTE *)"\x04\x88\x90\x21\x8F";
    _BC1[9] = (BYTE *)"\x03\x91\x90\xA5";
    /* SIP */
    _BC1[10] = (BYTE *)"\x03\xE0\x90\xA3"; /* CIPVALUE_SIP_NT_SPEECH */
    _BC1[11] = (BYTE *)"\x03\xE0\x90\xE3"; /* CIPVALUE_SIP_NT_3_1_KHZ */
    _BC1[12] = (BYTE *)"\x02\xE8\x90"; /* CIPVALUE_SIP_NT_UNRESTRICTED */

    if (U_LAW) {
        _BC[1]  = (BYTE *)"\x03\x80\x90\xA2";
        _BC[4]  = (BYTE *)"\x03\x90\x90\xA2";
        _BC1[1] = (BYTE *)"\x03\x80\x90\x22";
        _BC1[4] = (BYTE *)"\x03\x90\x90\x22";
    } else {
        _BC[1]  = (BYTE *)"\x03\x80\x90\xA3";
        _BC[4]  = (BYTE *)"\x03\x90\x90\xA3";
        _BC1[1] = (BYTE *)"\x03\x80\x90\x23";
        _BC1[4] = (BYTE *)"\x03\x90\x90\x23";
    }
 
    _HLC[0] = (BYTE *)"\x02\x91\x81";
    _HLC[1] = (BYTE *)"\x02\x91\x84";
    _HLC[2] = (BYTE *)"\x02\x91\xA1";
    _HLC[3] = (BYTE *)"\x02\x91\xA4";
    _HLC[4] = (BYTE *)"\x02\x91\xA8";
    _HLC[5] = (BYTE *)"\x02\x91\xB1";
    _HLC[6] = (BYTE *)"\x02\x91\xB2";
    _HLC[7] = (BYTE *)"\x02\x91\xB5";
    _HLC[8] = (BYTE *)"\x02\x91\xB8";
    _HLC[9] = (BYTE *)"\x02\x91\xC1";
    _HLC[10] = (BYTE *)"\x02\x91\x81";
    _HLC[11] = (BYTE *)"\x03\x91\xE0\x01";
    _HLC[12] = (BYTE *)"\x03\x91\xE0\x02";

}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
BOOL CIP2Message (_cword CIP, _cstruct BC, _cstruct HLC) {

    if (CIP == 0) return TRUE;

    if (CIP <= CIPVALUE_SIP_NT_UNRESTRICTED) {
	SCopy (BC, _BC[CIP], CAP20_BC_LEN);
	HLC[0] = 0;
	return TRUE;
    }

    if ((CIP > 15) && (CIP < 29) ) {
	SCopy (BC, _BC[_BCMAP[CIP-16]], CAP20_BC_LEN);
	SCopy (HLC, _HLC[CIP-16], CAP20_HLC_LEN);
	return TRUE;
    }

    return FALSE;
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int Message2CIP  (_cstruct BC, _cstruct HLC, _cdword InMask, _cdword *OutMask) {
    int     i, CIP;
    _cdword mask, dummy;
    BYTE    aHLC[CAP20_HLC_LEN+1];
    BYTE    aBC[CAP20_BC_LEN+1];
    BYTE    **ppHLC, *pBC, *pBC1;
#if defined(GSM)
    int     MobileFound = FALSE;
#endif

    CIP = (InMask & 0x01) ? 0 : -1;
    if (BC[0] == 0) {
        return CIP;
    }
#if !defined(SIP)
    if ( (BC[1] & 0xE0) != 0x80) {
#else
    if ( ((BC[1] & 0xE0) != 0x80) && ((BC[1] & 0xE0) != 0xE0) ) {
#endif
	    /*----- BC coding standard unknown -----*/
	    return -1;
    }
    if ( (BC[2] & 0x7F) != 0x10) {
	    /*----- BC transfer mode / information rate unexpected -----*/
	    return -1;
    }

    if (!OutMask) OutMask = &dummy;

    *OutMask = 0;

    SCopy (aBC, BC, CAP20_BC_LEN);

#if defined(GSM)
    MobileFound = GSM_AnalyseBC_LLC(BC);
    if(MobileFound) {
        memcpy (aBC, _BC[2], _BC[2][0] + 1);
    }
#endif

    for (i=1; i <= CIPVALUE_SIP_NT_UNRESTRICTED; i++) {
	    pBC=_BC[i];
	    pBC1=_BC1[i];
	    /*--- ignore additional information ---*/
	    if ((memcmp (aBC+1, pBC+1,  pBC[0] ) == 0) ||
	        (memcmp (aBC+1, pBC1+1, pBC1[0]) == 0) )
	    {
	        mask = (_cdword) ((_cword)(1 << i));
	        *OutMask |= mask;
	        if (InMask & mask) CIP = i;
	    }
    }

    if (HLC[0]) {
	    SCopy (aHLC, HLC, CAP20_HLC_LEN);
	    for (ppHLC=_HLC, i = 16; i < 29; i++, ppHLC++) {
	        if (memcmp (aHLC, *ppHLC, **ppHLC + 1) == 0) {
		        pBC=_BC[_BCMAP[i-16]];
		        pBC1=_BC1[_BCMAP[i-16]];
		        /*--- exact match ---*/
		        if ((memcmp (aBC, pBC , pBC[0]  + 1) == 0) ||
		            (memcmp (aBC, pBC1, pBC1[0] + 1) == 0) )
		        {
		            mask = (_cdword)1 << i;
		            *OutMask |= mask;
		            if (InMask & mask) CIP = i;
		        }
	        }
	    }
    }
    return CIP;
}
