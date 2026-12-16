/*-------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/rcs/manuusa.c 1.2 2003/02/14 15:52:16Z strevisany Exp $

    $Id: manuusa.c 1.2 2003/02/14 15:52:16Z strevisany Exp $

    $Log: manuusa.c $
    Revision 1.2  2003/02/14 15:52:16Z  strevisany
    - ARM/BLACKFIN/AMD fähig gemacht
    Revision 1.1  2003/01/29 08:25:11Z  blabitzke
    Initial revision

\*-------------------------------------------------------------------------------------*/
#ifndef MANUUSA_C
#define MANUUSA_C

#include "manuusa.h"

/*---------------------------------------------------------------------------*\
    SPID-Managment
\*---------------------------------------------------------------------------*/
# if defined (USA)
static unsigned SpidNotify;
static _cword SpidApplId;

/*---------------------------------------------------------------------------*\
 * Aufbau eines SPID Query Status MANUFACTURER_REQ (AVM, Class 0, Function 2)
 *  _cdword     index   (SPID1 oder SPID2)
 *
 * Aufbau eines SPID Query Status MANUFACTURER_CONF (AVM, Class 0, Function 2)
 *  _cdword     index   (SPID1 oder SPID2)
 *  _cdword     state
 *
\*---------------------------------------------------------------------------*/
_cstruct SpidQueryState (_cstruct Data) {

    unsigned ret, index;

    if (*Data != 0x04) return Data;

    Data++;
    index = (unsigned)((_cword __far*)Data)[0];
    ret = D2_SpidQueryState (index);
    ((_cword __far*)Data)[1] = ret;

    return Data-1;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void Copy (char *dest, const char *src, unsigned len) {

    unsigned l = min (*src, len-1);
    memcpy (dest, src+1, l);
    *(dest + l) = 0;
}

/*---------------------------------------------------------------------------*\
 * Aufbau eines SPID Change MANUFACTURER_REQ (AVM, Class 0, Function 3)
 *  _cdword     index   (SPID1 oder SPID2)
 *  _cstruct    DN      (DN)
 *  _cstruct    SPID    (SPID)
 *
 * Aufbau eines SPID Change MANUFACTURER_CONF (AVM, Class 0, Function 3)
 *  _cdword     index   (SPID1 oder SPID2)
 *  _cdword     state
 *
 *
\*---------------------------------------------------------------------------*/
_cstruct SpidChange (_cword ApplId, _cstruct Data) {

    unsigned    ret, index;
    char    DN[32], SPID[32];
    _cstruct    _Data = Data+1;

    if (*Data < 0x06) return Data;

    SpidApplId = ApplId;
    Data += sizeof (_cbyte) + sizeof (_cword);
    Copy (DN, (const char *)Data, sizeof (DN));
    Data += *Data + 1;
    Copy (SPID, (const char *)Data, sizeof (SPID));

    index = (unsigned)((_cword __far*)_Data)[0];
    ret = D2_SpidChange (index, DN, SPID);
    ((_cword __far*)_Data)[1] = ret;
    SpidNotify = 1;

    _Data--;
    _Data[0] = 4;

    return _Data;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void SpidNotifyResult (unsigned index, unsigned result) {

    if (SpidNotify) {
    _cmsg       cmsg[1];
    char        ManuData[16];
    _cstruct    p = (_cstruct)&ManuData[1];

    ((_cword *)p)[0] = (_cword)index;
    ((_cword *)p)[1] = (_cword)result;
    ManuData[0] = 2*sizeof (_cword);

    MANUFACTURER_IND (cmsg, SpidApplId, 0,
              CAPI_INDEX+1,
              AVM_ID,
              0,
              3,
              (_cstruct)ManuData);

    SpidNotify = 0;
    }
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void CAP_MInit_USA(void)
{
    SpidNotify = 0;
}
#endif  /*----- USA -----*/
#endif /*--- #ifndef MANUUSA_C ---*/

