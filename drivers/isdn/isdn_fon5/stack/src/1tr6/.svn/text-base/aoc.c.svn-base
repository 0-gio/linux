/*---------------------------------------------------------------------------*\

 * $Id: aoc.c 1.3 2000/07/10 14:22:59Z HJOrtmann Exp $

 * $Log: aoc.c $
 * Revision 1.3  2000/07/10 14:22:59Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.2  2000/02/02 14:47:41Z  HJOrtmann
 * - HJO/MP: system includes via '<>'
 * Revision 1.1  1996/03/08 16:22:23  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"

#define INVOKE                  0xA1
#define LINKED_IDENTIFIER_TAG   0x80
#define OPERATION_VALUE_TAG     0x02
#define SEQUENCE                0x30
#define INTEGER                 0x02

#define len(p)          ( *((p) + 1) )
#define next(p)         ( (p) + len(p) + 2 )
BYTE    *value(BYTE *p) { if (len(p) == 0) return NULL; return p + 2; }

static unsigned AMOUNT_SUMME;
static unsigned UNITS_SUMME;

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
USHORT Multiply(BYTE Index, ULONG Amount) {
    switch (Index) {
    case 0: return Amount / 1000;
    case 1: return Amount / 100;
    case 2: return Amount / 10;
    case 3: return Amount;
    case 4: return Amount * 10;
    case 5: return Amount * 100;
    case 6: return Amount * 1000;
    default: assert (0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DECODE_Amount(BYTE *p, int length) {
    BYTE    *q;
    int     x;
    ULONG   amount = 0;

    q = value(p);
    for (x=0; x<len(q); x++) {
        amount = (amount << 8) + *value(q+x);
    }
    q = next(q);
    AMOUNT_SUMME += Multiply(*value(q), amount);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DECODE_Currency(BYTE *p, int length) {
    BYTE    *q;
    q = value(p);
    q = next(q);
    DECODE_Amount(value(q), len(q));
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DECODE_RecordedUnitsList(BYTE *p, int length) {
    BYTE    *q;
    BYTE    *s;
    ULONG   units = 0;
    int     x;

    s = p;
    do {
        q = value(s);
        if (*q == INTEGER) {
            for (x=0; x<len(q); x++)
                units = (units << 8) + *value(q+x);
            UNITS_SUMME += units;
        }
        s = next(s);
    } while (s < p + length);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DECODE_AOCxCurrency(BYTE *p, int length)  {
    BYTE    *q;

    if (length == 0) return;

    if (*p == SEQUENCE) {
        q = value(p);
        DECODE_Currency(value(q), len(q));
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void DECODE_AOCxChargingUnit(BYTE *p, int length)  {
    BYTE    *q;

    if (length == 0) return;

    if (*p == SEQUENCE) {
        q = value(p);
        DECODE_RecordedUnitsList(value(q), len(q));
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static BOOL DECODE_InvokeComponent(BYTE *component, int c_length) {
    BYTE    *p;

    if (c_length < 6) {
        /*----- Invoke component too short -----*/
        return FALSE;
    }
    p = component;
    /*----- Invoke Identifier berspringen -----*/
    p = next(p);

    /*----- Linked Identifier wenn vorhanden berspringen -----*/
    if (*p == LINKED_IDENTIFIER_TAG) {
        p = next(p);
    }
    if (*p != OPERATION_VALUE_TAG) {
        /*----- OPERATION_VALUE_TAG not found -----*/
        return FALSE;
    }
    if (len(p) > 1) {
        /*----- Operation value length greater than one Byte -----*/
        return FALSE;
    }
    p = value(p);
    switch (*p) {
        case 33:
        case 35:
                DECODE_AOCxCurrency(p+1, c_length - (p-component) - 1);
                break;
        case 34:
        case 36:
                DECODE_AOCxChargingUnit(p+1, c_length - (p-component) - 1);
                break;
    }
    return TRUE;
}


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
BOOL DECODE_FacilityChargingInfo(BYTE *facility, int f_length, USHORT *asum, USHORT *usum) {
    BYTE    *p;

    AMOUNT_SUMME = 0;
    UNITS_SUMME = 0;
    *asum = 0;
    *usum = 0;

    if (f_length < 3) return FALSE;
    if ((*facility & 0x9F) != 0x91) {
        /*----- Unknown service discriminator -----*/
        return FALSE;
    }
    p = facility + 1;  /*----- component tag -----*/
    do {
        if ( (p + 1) >= (facility + f_length) ) {
            /*----- too short for legal component -----*/
            return FALSE;
        }
        if (*p == INVOKE) {
            /*----- Invoke component tag found -----*/
            if (!DECODE_InvokeComponent(value(p), len(p))) {
                /*----- Error in Invoke component -----*/
                return FALSE;
            }
        }
        p = next(p);
    } while (p < facility + f_length);

    *asum = AMOUNT_SUMME;
    *usum = UNITS_SUMME;
    return TRUE;
}
