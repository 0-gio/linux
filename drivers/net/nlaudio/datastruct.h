#ifndef _DATASTRUCT_H_
#define _DATASTRUCT_H_

#include "listqueue.h"

#ifdef __cplusplus
extern "C" {
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

typedef int32_t sinfo_t;

#ifndef i_Okay
#define infoSuccess(i)          ((i) >= 0)
#define infoWarning(i)          ((i) > 0)
#define infoError(i)            ((i) < 0)

#define i_Okay                  ((sinfo_t)0x00)
#define i_Pending               ((sinfo_t)0x01)
#endif
#define i_Full                  ((sinfo_t)0x02)
#define i_Empty                 ((sinfo_t)0x03)

#define iWrn_AuthRequired       ((sinfo_t)0x04)
#define iWrn_NothingToDo        ((sinfo_t)0x05)

#define iErr_False              ((sinfo_t)(0x01 | 0x80000000))
#define iErr_Unspecified        ((sinfo_t)(0x02 | 0x80000000))
#define iErr_NoMemory           ((sinfo_t)(0x03 | 0x80000000))
#define iErr_Timeout            ((sinfo_t)(0x04 | 0x80000000))
#define iErr_OutOfDate          ((sinfo_t)(0x05 | 0x80000000))
#define iErr_OutOfResource      ((sinfo_t)(0x06 | 0x80000000))
#define iErr_OutOfRange         ((sinfo_t)(0x07 | 0x80000000))
#define iErr_ToSmall            ((sinfo_t)(0x08 | 0x80000000))
#define iErr_ToGreat            ((sinfo_t)(0x09 | 0x80000000))
#define iErr_NotFound           ((sinfo_t)(0x0a | 0x80000000))
#define iErr_DataInvalid        ((sinfo_t)(0x0b | 0x80000000))
#define iErr_ResourceUnavail    ((sinfo_t)(0x0c | 0x80000000))
#define iErr_ResourceBusy       ((sinfo_t)(0x0d | 0x80000000))
#define iErr_ResourceInvalid    ((sinfo_t)(0x0e | 0x80000000))
#define iErr_ParameterInvalid   ((sinfo_t)(0x0f | 0x80000000))
#define iErr_StateInvalid       ((sinfo_t)(0x10 | 0x80000000))
#define iErr_FeatureUnavail     ((sinfo_t)(0x11 | 0x80000000))
#define iErr_NothingAvail       ((sinfo_t)(0x12 | 0x80000000))
#define iErr_Closed             ((sinfo_t)(0x13 | 0x80000000))
#define iErr_AuthRequired       ((sinfo_t)(0x14 | 0x80000000))
#define iErr_AuthFailed         ((sinfo_t)(0x15 | 0x80000000))
#define iErr_ResourceInUse      ((sinfo_t)(0x16 | 0x80000000))
#define iErr_WrongVersion       ((sinfo_t)(0x17 | 0x80000000))

#define calc_info_warning(v)    ((sinfo_t)((v) + 100))
#define calc_info_error(v)      ((sinfo_t)(((v) + 100) | 0x80000000))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#define IllegalHandle  0

typedef struct datastruct_t   datastruct_t;
typedef struct rpc_sockdata_t rpc_sockdata_t;

typedef union {
    void           *ptr;
    const char     *str;
    uint8_t        *data;
    datastruct_t   *ds;
    struct lq_Item *lqi;
    struct lq_List *lql;
    struct csock   *csock;
    rpc_sockdata_t *rsock;
    uint8_t         byte;
    uint32_t        u;
    int32_t         s;
    uint16_t        uw;
    int16_t         sw;
    handle_t        h;
} hunion_t;

extern const hunion_t HU_NULL;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

struct datastruct_t {
    lq_Item       ListItem;
    uint8_t      *Pointer;      // Pointer auf den Buffer
    unsigned      Pos;          // Position im gefüllten Bereich
    unsigned      Len;          // Länge des gefüllten Bereiches
    unsigned      MaxLen;       // Länge bis wohin gefüllt wird
    unsigned      BufLen;       // Länge des Buffers
    hunion_t      Handle;
    void        (*Callback)(datastruct_t *, sinfo_t);
};

/*---------------------------------------------------------------------------*\
    Die Init-Routinen setzen Pointer, MaxLen & Len auf die übergebenen Werte
    und den Rest auf Null.
\*---------------------------------------------------------------------------*/

IMPORT datastruct_t *DataStructAlloc       (unsigned BufLen);
IMPORT void          DataStructInitPointer (datastruct_t *pData, uint8_t *Pointer, unsigned Len);
IMPORT sinfo_t       DataStructInitAlloc   (datastruct_t *pData, unsigned BufLen);
IMPORT sinfo_t       DataStructResize      (datastruct_t *pData, unsigned NewBufLen);
IMPORT void          DataStructFreePointer (datastruct_t *pData);    // Free ONLY(!) Pointer
IMPORT void          DataStructFree        (datastruct_t **pData);   // Free ALL(!)
                                                                     // incl. NULL check

/*---------------------------------------------------------------------------*\
    Zugriffsmakros
\*---------------------------------------------------------------------------*/

#define dsPosPtr(dsp)   ((dsp)->Pointer + (dsp)->Pos)
#define dsLenPtr(dsp)   ((dsp)->Pointer + (dsp)->Len)
#define dsMaxPtr(dsp)   ((dsp)->Pointer + (dsp)->MaxLen)

#define dsFreeLen(dsp)  ((dsp)->MaxLen - (dsp)->Len)    // Menge die noch gefüllt werden kann
#define dsProcLen(dsp)  ((dsp)->Len - (dsp)->Pos)       // Menge der Daten du noch abgearbeitet(processed) werden muß

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#ifndef memzero
#define memzero(p,l) memset ((p), 0, (l))
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

IMPORT sinfo_t       StringDup (char **pDestStr, const char *SrcStr);
// Verbessertes strdup:
// - *pDestStr und SrcStr dürfen auch NULL-Pointer sein,
// - im Fehlerfall bleibt *pDestStr unverändert
// - im Erfolgsfall wird vorheriger *pDestStr Speicher freigegeben
// - prüft ob die Strings identisch sind => iWrn_NothingToDo

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

uint64_t GetMSecTime (void);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifndef __KERNEL__

    #ifndef htobe16         // in endian.h fehlen die entsprechenden Makros => werden hier nach erzeugt
        #include <byteswap.h>

        #if __BYTE_ORDER == __LITTLE_ENDIAN
            #define htole16(x) (x)
            #define htole32(x) (x)
            #define htole64(x) (x)
            #define htobe16(x) __bswap_16 (x)
            #define htobe32(x) __bswap_32 (x)
            #define htobe64(x) __bswap_64 (x)
        #elif __BYTE_ORDER == __BIG_ENDIAN
            #define htole16(x) __bswap_16 (x)
            #define htole32(x) __bswap_32 (x)
            #define htole64(x) __bswap_64 (x)
            #define htobe16(x) (x)
            #define htobe64(x) (x)
            #define htobe32(x) (x)
        #else
            #error __BYTE_ORDER not (correctly) defined!
        # endif

        #define be16toh(x) htobe16(x)
        #define le16toh(x) htole16(x)
        #define be32toh(x) htobe32(x)
        #define le32toh(x) htole32(x)
        #define be64toh(x) htobe64(x)
        #define le64toh(x) htole64(x)

    #endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#else // __KERNEL__

    //#include <linux/byteorder.h>

    #define htole16(x) cpu_to_le16(x)
    #define htole32(x) cpu_to_le32(x)
    #define htole64(x) cpu_to_le64(x)
    #define htobe16(x) cpu_to_be16(x)
    #define htobe32(x) cpu_to_be32(x)
    #define htobe64(x) cpu_to_be64(x)

    #define le16toh(x) le16_to_cpu(x)
    #define le32toh(x) le32_to_cpu(x)
    #define le64toh(x) le64_to_cpu(x)
    #define be16toh(x) be16_to_cpu(x)
    #define be32toh(x) be32_to_cpu(x)
    #define be64toh(x) be64_to_cpu(x)

#endif // __KERNEL__
/*---------------------------------------------------------------------------*\
    Routinen zum Zugriff auf Streams weil manche CPUs Probleme mit
    unaligned Speicherzugriff haben
\*---------------------------------------------------------------------------*/

static uint16_t get16 (void *ptr);
static uint32_t get32 (void *ptr);
static uint64_t get64 (void *ptr);

static void     set16 (void *ptr, uint16_t value);
static void     set32 (void *ptr, uint32_t value);
static void     set64 (void *ptr, uint64_t value);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

__inline__ uint16_t get16 (void *ptr) {
    uint16_t fret;
    memcpy (&fret, ptr, sizeof (fret));
    return fret;
}

__inline__ uint32_t get32 (void *ptr) {
    uint32_t fret;
    memcpy (&fret, ptr, sizeof (fret));
    return fret;
}

__inline__ uint64_t get64 (void *ptr) {
    uint64_t fret;
    memcpy (&fret, ptr, sizeof (fret));
    return fret;
}

__inline__ void set16 (void *ptr, uint16_t value) {
    memcpy (ptr, &value, sizeof (value));
}

__inline__ void set32 (void *ptr, uint32_t value) {
    memcpy (ptr, &value, sizeof (value));
}

__inline__ void set64 (void *ptr, uint64_t value) {
    memcpy (ptr, &value, sizeof (value));
}

/*---------------------------------------------------------------------------*\
    Helper-Makros die Konvertierung und Stream-Zugriff vereinen
\*---------------------------------------------------------------------------*/

#define le16toh_p(ptr)      le16toh(get16(ptr))
#define le32toh_p(ptr)      le32toh(get32(ptr))
#define le64toh_p(ptr)      le64toh(get64(ptr))
#define be16toh_p(ptr)      be16toh(get16(ptr))
#define be32toh_p(ptr)      be32toh(get32(ptr))
#define be64toh_p(ptr)      be64toh(get64(ptr))

#define htole16_p(ptr,val)  set16((ptr), htole16(val))
#define htole32_p(ptr,val)  set32((ptr), htole32(val))
#define htole64_p(ptr,val)  set64((ptr), htole64(val))
#define htobe16_p(ptr,val)  set16((ptr), htobe16(val))
#define htobe32_p(ptr,val)  set32((ptr), htobe32(val))
#define htobe64_p(ptr,val)  set64((ptr), htobe64(val))

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

#ifdef __cplusplus
}
#endif

#endif
