
#define EXPORT_MODULE
#include "datastruct.h"
#undef EXPORT_MODULE

//#include <stdlib.h>
//#include <assert.h>

const hunion_t HU_NULL = { 0 };

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

datastruct_t *DataStructAlloc (unsigned BufLen) {
    datastruct_t *pData = malloc (sizeof (datastruct_t));
    if (pData) {
        if (infoError (DataStructInitAlloc (pData, BufLen))) {
            free (pData);
            pData = 0;
        }
    }
    return pData;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void DataStructInitPointer (datastruct_t *pData, uint8_t *Pointer, unsigned Len) {
    assert (pData != 0);
    memzero (pData, sizeof (datastruct_t));
    pData->Pointer = Pointer;
    pData->MaxLen  = pData->BufLen = Len;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t DataStructInitAlloc (datastruct_t *pData, unsigned BufLen) {
    assert (pData != 0);
    memzero (pData, sizeof (datastruct_t));
    if (BufLen) {
        pData->Pointer = malloc (BufLen);
        if (!pData->Pointer) {
            return iErr_NoMemory;
        }
        pData->MaxLen = pData->BufLen = BufLen;
    }
    return i_Okay;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t DataStructResize (datastruct_t *pData, unsigned NewBufLen) {
    uint8_t *pNewBuffer = malloc (NewBufLen);
    assert (pData != 0);
    assert (NewBufLen > 0);
    assert ((pData->Pointer != 0) || (pData->Len == 0));
    if (!pNewBuffer) {
        return iErr_NoMemory;
    }
    if (pData->Len > NewBufLen) {
        pData->Len = NewBufLen;
    }
    if (pData->Pos > NewBufLen) {
        pData->Pos = NewBufLen;
    }
    if (pData->MaxLen > NewBufLen) {
        pData->MaxLen = NewBufLen;
    }
    memcpy (pNewBuffer, pData->Pointer, pData->Len);
    free (pData->Pointer);
    pData->Pointer = pNewBuffer;
    pData->BufLen  = NewBufLen;
    return i_Okay;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

void DataStructFreePointer (datastruct_t *pData) {
    if (pData && pData->Pointer) {
        free (pData->Pointer);
        pData->Pointer = 0;
        pData->BufLen  = 0;
        pData->MaxLen  = 0;
        pData->Len     = 0;
        pData->Pos     = 0;
    }
}

void DataStructFree (datastruct_t **ppData) {
    if (*ppData) {
        DataStructFreePointer (*ppData);
        free (*ppData);
        *ppData = 0;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

sinfo_t StringDup (char **pDestStr, const char *SrcStr) {
    assert (pDestStr != 0);
    if (SrcStr) {
        if (*pDestStr && (strcmp (*pDestStr, SrcStr) == 0)) {
            return iWrn_NothingToDo;
        } else {
            char *newstr = strdup (SrcStr);
            if (!newstr) {
                return iErr_NoMemory;
            }
            if (*pDestStr) {
                free (*pDestStr);
            }
            *pDestStr = newstr;
        }
    } else if (*pDestStr) {
        free (*pDestStr);
        *pDestStr = 0;
    } else {
        return iWrn_NothingToDo;
    }
    return i_Okay;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

uint64_t GetMSecTime (void) {
    return ((uint64_t)jiffies) * (1000 / HZ);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
