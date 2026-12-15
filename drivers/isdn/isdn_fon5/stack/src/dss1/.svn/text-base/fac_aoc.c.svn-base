/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_aoc.c 1.19 2005/10/28 09:16:37Z strevisany Exp $
 *
 * $Log: fac_aoc.c $
 * Revision 1.19  2005/10/28 09:16:37Z  strevisany
 * - limits.h nicht mehr für linux, für alle anderen auch nicht?
 * Revision 1.18  2000/07/10 14:23:04Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.17  2000/02/15 10:40:25Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.16  1999/11/03 13:45:04Z  HJOrtmann
 * - HJO/KL: und noch ein paar Syntaxe
 * Revision 1.15  1999/11/03 13:21:45Z  HJOrtmann
 * - HJO/KL: bessere Abprüfung für Facilities
 * Revision 1.14  1999/11/03 10:06:09Z  HJOrtmann
 * - HJO/KL: Abfragen ASN1 Codierung fehlertoleranter
 * Revision 1.13  1999/09/29 12:51:54Z  HJOrtmann
 * - HJO/KL: Bugfix NULL-Tag
 * Revision 1.12  1999/07/28 13:47:53Z  HJOrtmann
 * - HJO/KL: unbestimmte Längenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.11  1999/06/29 14:48:22Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert, ASN1_DecodeInteger
 * Revision 1.10  1999/06/11 09:21:18  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.9  1999/05/31 12:40:37  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.8  1998/11/18 16:28:33  HJOrtmann
 * - HJO/KL: Gebühren neu nach CAPI Erweiterung
 * Revision 1.7  1998/10/06 13:54:02  HJOrtmann
 * - HJO/KL: CAPI <--> D3 Parameter dynamisch anlegen
 * Revision 1.6  1998/07/20 10:30:35  HJOrtmann
 * - HJO/KL: Multiplier funktioniert jetzt (currency)
 * Revision 1.5  1998/04/27 09:52:42  HJOrtmann
 * - HJO/KL: Umrechnung DM/Pf im CAPI vornehmen
 * Revision 1.4  1998/02/27 09:50:05  HJOrtmann
 * - HJO/KL: Reset der Gebühren nicht vergessen
 * Revision 1.3  1998/02/24 10:02:14  HJOrtmann
 * - HJO: bei PICO nur Gebühren, keine SupplServices
 * Revision 1.2  1998/02/13 10:28:59  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:18  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/

#include "basetype.h"
/*--- #include <limits.h> ---*/
/*--- #include <memory.h> ---*/
#include "fac_aoc.h"
#include "asn1.h"
#include "d3data.h"
#include "lower.h"

static int32            UNITS_SUMME;
static int32            AMOUNT_SUMME;
static int32            EXTENDED_AMOUNT_SUMME;
static AOCMULTIPLIER    MULT;
static char             CURRENCY_SIGN[CAP20_AOC_CURRENCY_SIGN_LEN + 1];  /* erstes Byte L„nge */

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int32 Multiply(BYTE Index, int32 Amount) {
    /* Faktor 100 mitberücksichtigen, da CAPI in 'Pfennigen' rechnet */
    int32 ret;

    switch (Index) {
    case 0: ret = (int32)Amount / 10;
            MULT = aoc_mult_oneThousandth;
            break;
    case 1: ret = (int32)Amount;
            MULT = aoc_mult_oneHundredth;
            break;
    case 2: ret = (int32)Amount * 10;
            MULT = aoc_mult_oneTenth;
            break;
    case 3: ret = (int32)Amount * 100;
            MULT = aoc_mult_one;
            break;
    case 4: ret = (int32)Amount * 1000;
            MULT = aoc_mult_ten;
            break;
    case 5: ret = (int32)Amount * 10000;
            MULT = aoc_mult_hundred;
            break;
    case 6: ret = (int32)Amount * 100000;
            MULT = aoc_mult_thousand;
            break;
    default: ret = 0;
            MULT = aoc_mult_one;
            break;
    }
    return (int32) ret;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_Amount(BYTE *p) {
    int32   amount = 0;
    BYTE   *pMultiplier;

    if (p == 0) return FALSE;
    p = ASN1_Value(p);
    if (p == 0) return 0;
    /* currencyAmount */
    if ( *p != (ASN1_CONTEXTSPECIFIC | 1) ) return FALSE;
    amount = (int32)ASN1_DecodeInteger(ASN1_Value(p), ASN1_Len(p));
    EXTENDED_AMOUNT_SUMME = amount;
    p = ASN1_Next(p);
    if (p == 0) return 0;
    /* multiplier */
    if ( *p != (ASN1_CONTEXTSPECIFIC | 2) ) return FALSE;
    pMultiplier = ASN1_Value(p);
    if (pMultiplier == 0) return 0;
    AMOUNT_SUMME = Multiply(*pMultiplier, amount);
    return TRUE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_RecordedCurrency(BYTE *p) {
    unsigned    l;

    if (p == 0) return FALSE;
    p = ASN1_Value(p);
    if (p == 0) return 0;
    if ( *p != (ASN1_CONTEXTSPECIFIC | 1) ) return FALSE;
    /* rCurrency */
    l = ASN1_Len(p);
    if (l == 0) return 0;
    if (l > CAP20_AOC_CURRENCY_SIGN_LEN)
        l = CAP20_AOC_CURRENCY_SIGN_LEN;
    memcpy( CURRENCY_SIGN + 1, ASN1_Value(p), l );
    CURRENCY_SIGN[0] = (char)l;
    p = ASN1_Next(p);
    if (p == 0) return 0;
    if ( *p != (ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 2) ) return FALSE;
    /* rAmount */
    return DECODE_Amount(p);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_RecordedUnitsList(BYTE *p) {
    BYTE    *q, *r, *ende;

    if (p == 0) return FALSE;
    if (ASN1_Len(p) == 0) return FALSE;
    ende = ASN1_Next(p);
    if (ende == 0) return 0;
    q = ASN1_Value(p);
    if (q == 0) return 0;
    /* q zeigt auf erste RecordedUnits-Struktur */
    do {
        /* hier RecordedUnits Dekodierung */
        r = ASN1_Value(q);
        if (r == 0) return 0;
        if (*r == ASN1_NULL) {
            /* notAvailable */
            return FALSE;
        }
        if (*r == ASN1_INTEGER) {
            /* recordedNumberOfUnits */
            UNITS_SUMME += (unsigned)ASN1_DecodeInteger(ASN1_Value(r), ASN1_Len(r));
        }
        q = ASN1_Next(q);
        if (q == 0) return 0;
    } while ((q < ende) && (*q != 0));
    return TRUE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_AOCDCurrency(BYTE *p)  {

    assert (p != 0);
    if (*p == ASN1_NULL) {
        /* chargeNotAvailable */
        return FALSE;
    }
    /* AOCDCurrencyInfo */
    if ( *p == (ASN1_CONTEXTSPECIFIC | 1) ) {
        /* freeOfCharge */
        return FALSE;
    }
    if ( *p == (ASN1_SEQUENCE | ASN1_CONSTRUCTED) ) {
        /* specificCurrency */
        p = ASN1_Value(p);
        if (p == 0) return 0;
        /* recordedCurrency */
        if ( *p == (ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1) ) {
            return DECODE_RecordedCurrency(p);
        }
    }
    return FALSE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_AOCDChargingUnit(BYTE *p)  {

    assert (p != 0);
    if (*p == ASN1_NULL) {
        /* chargeNotAvailable */
        return FALSE;
    }
    /* AOCDChargingUnitInfo */
    if ( *p == (ASN1_CONTEXTSPECIFIC | 1) ) {
        /* freeOfCharge */
        return FALSE;
    }
    if ( *p == (ASN1_SEQUENCE | ASN1_CONSTRUCTED) ) {
        /* specificChargingUnits */
        p = ASN1_Value(p);
        if (p == 0) return 0;
        /* recordedUnitsList */
        if ( *p == (ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1) ) {
            return DECODE_RecordedUnitsList(p);
        }
    }
    return FALSE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_AOCECurrency(BYTE *p)  {

    assert (p != 0);
    if (*p == ASN1_NULL) {
        /* chargeNotAvailable */
        return FALSE;
    }
    /* AOCECurrencyInfo */
    p = ASN1_Value(p);
    if (p == 0) return 0;
    /* p zeigt auf CHOICE */
    if ( *p == (ASN1_CONTEXTSPECIFIC | 1) ) {
        /* freeOfCharge */
        return FALSE;
    }
    if ( *p == (ASN1_SEQUENCE | ASN1_CONSTRUCTED) ) {
        /* specificCurrency */
        p = ASN1_Value(p);
        if (p == 0) return 0;
        /* recordedCurrency */
        if ( *p == (ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1) ) {
            return DECODE_RecordedCurrency(p);
        }
    }
    return FALSE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static int DECODE_AOCEChargingUnit(BYTE *p)  {

    assert (p != 0);
    if (*p == ASN1_NULL) {
        /* chargeNotAvailable */
        return FALSE;
    }
    /* AOCEChargingUnitInfo */
    p = ASN1_Value(p);
    if (p == 0) return 0;
    /* p zeigt auf CHOICE */
    if ( *p == (ASN1_CONTEXTSPECIFIC | 1) ) {
        /* freeOfCharge */
        return FALSE;
    }
    if ( *p == (ASN1_SEQUENCE | ASN1_CONSTRUCTED) ) {
        /* specificChargingUnits */
        p = ASN1_Value(p);
        if (p == 0) return 0;
        /* recordedUnitsList */
        if ( *p == (ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED | 1) ) {
            return DECODE_RecordedUnitsList(p);
        }
    }
    return FALSE;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int AOC_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende, D3_INFO *pD3Info) {

    assert (p != 0);
    if (p == 0) return FALSE;	/*--- darf nicht vorkommen... ---*/

    switch (OperationValue) {
    case 33:
        if (! DECODE_AOCDCurrency(p)) goto cleanup;
        break;
    case 34:
        if (! DECODE_AOCDChargingUnit(p)) goto cleanup;
        break;
    case 35:
        if (! DECODE_AOCECurrency(p)) goto cleanup;
        break;
    case 36:
        if (! DECODE_AOCEChargingUnit(p)) goto cleanup;
        break;
    default:
	goto cleanup;
    }
    pD3Info->ChargingAvailable = TRUE;
    pD3Info->ChargingUnits = UNITS_SUMME;
    pD3Info->ChargingCurrency = AMOUNT_SUMME;
    pD3Info->ExtendedCharges = EXTENDED_AMOUNT_SUMME;
    pD3Info->ExtendedMultiplier = MULT;
    memcpy( pD3Info->ExtendedCurrencySign, CURRENCY_SIGN, CURRENCY_SIGN[0] + 1 );

cleanup:
    CURRENCY_SIGN[0] = 0;
    MULT = aoc_mult_one;
    EXTENDED_AMOUNT_SUMME = 0;
    AMOUNT_SUMME = 0;
    UNITS_SUMME = 0;
    NOT_USED(ende);
    return TRUE;
}
