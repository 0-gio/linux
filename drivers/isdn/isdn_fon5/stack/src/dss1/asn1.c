/*--------------------------------------------------------------------------*\
 *
 * $Id: asn1.c 1.15 2006/02/24 12:19:00Z strevisany Exp $
 *
 * $Log: asn1.c $
 * Revision 1.15  2006/02/24 12:19:00Z  strevisany
 * Revision 1.14  2006/02/16 18:00:21Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.13  2005/07/04 09:44:56Z  strevisany
 * Revision 1.12  2004/08/06 10:48:28Z  MPlein
 * -MP: Plattform 64-Bit
 * Revision 1.11  2000/07/10 14:23:01Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.10  2000/02/15 10:40:23Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.9  1999/11/03 13:21:45Z  HJOrtmann
 * - HJO/KL: bessere Abpr¸fung f¸r Facilities
 * Revision 1.8  1999/11/03 10:06:09Z  HJOrtmann
 * - HJO/KL: Abfragen ASN1 Codierung fehlertoleranter
 * Revision 1.7  1999/07/28 13:47:52Z  HJOrtmann
 * - HJO/KL: unbestimmte L‰ngenangabe, CIP bei CCBS, CF fix (leeres IntResult)
 * Revision 1.6  1999/06/29 14:42:10Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.5  1999/06/09 13:09:51  MPommerenke
 * - KLinde/HJO/Mapom/Sven: add: indefinite length format
 * Revision 1.4  1999/05/31 12:40:34  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.3  1999/02/08 15:01:53  HJOrtmann
 * - HJO/KL: ASN.1 mit Unterst¸tzung L‰nge > 127
 *           (L‰ngenangabe in mehr als einem Byte kodiert)
 * Revision 1.2  1998/02/13 10:28:53  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:46  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
#include "basetype.h"
#include "lower.h"
#include "asn1.h"


#undef DEBUG

#define SIZEOFTAG   1
static  int     bCheckIsActive = 0;
static  BYTE    *FacilityStart;
static  BYTE    *FacilityEnde;

/*--------------------------------------------------------------------------*\
  der Zeiger p in den folgenden Funktionen zeigt immer auf das erste Byte
  eines "TLV-Tripels":

  ----------------
  Tag
  ----------------
  Length
  ----------------
  Value:    Tag
            ------
            Length
            ------
            Value
  ----------------

  Die LÑnge des Tag's wird als ein Byte angenommen, obwohl nach ASN1 auch
  lÑngere Tags mîglich sind. LÑngere Tag's sind bisher nicht in den
  Spezifikationen aufgetaucht.
  Length kann mit einem Byte Werte von 0 bis 127 darstellen, sonst mu· von
  der Erweiterung gebrauch gemacht werden. Das oberste Bit wird gesetzt, dann
  gelten die unteren Bits als die Anzahl der nachfolgenden Bytes welche die
  LÑnge darstellen. Das LÑngenerweiterungsformat ist zum ersten Mal in der
  Call Forwarding Spezifikation aufgetaucht. Deshalb wurde die Funktion
  SizeOfLength eingefÅhrt.
  Value ist der Nutzdatenbereich des Tripels. AbhÑngig davon, ob im Tag das
  primitive/constructed Bit gesetzt ist (Bit 6 bei einer Numerierung von
  1 bis 8) enthÑlt Value ein weiteres TLV-Tripel oder einen endgÅltigen Wert.

\*--------------------------------------------------------------------------*/


/*--------------------------------------------------------------------------*\
 * Annahme: (p + SIZEOFTAG) ist noch im g¸ltigen Speicherbereich !
\*--------------------------------------------------------------------------*/
static int SizeOfLength(BYTE *p) {
    assert (p != 0);
    /* p < FacilityStart wird in den aufrufenden Funktionen schon abgeprÅft */
    p += SIZEOFTAG;     /*----- Tag Åberspringen -----*/
    if (bCheckIsActive)
        if (p > FacilityEnde) return 0;
    if ( (*p & 0x80) == 0 ) {
        /*----- oberstes Bit gelîscht: LÑnge besteht aus einem Byte -----*/
        return 1;
    }
    else {
        /*----- oberstes Bit gesetzt: die unteren Bits enthalten die Anzahl -----*/
        /*----- der nachfolgenden Bytes die die LÑnge ergeben -----*/
        return ( (*p & 0x7F) + 1 );
    }
}

/*--------------------------------------------------------------------------*\
    gibt Zeiger auf das Element nach p zurÅck
\*--------------------------------------------------------------------------*/
BYTE *ASN1_Next(BYTE *p) {
    BYTE *rval;

    if (bCheckIsActive) {
#       if defined (DEBUG)
        CA_PRINTF("ASN1_Next  Start=%x  p=%x  Ende=%x\n",
               (unsigned)FacilityStart, (unsigned)p, (unsigned)FacilityEnde);
#       endif
        if ( (p < FacilityStart) || (p >= FacilityEnde) ) return 0;
    }
    rval = p + SIZEOFTAG + SizeOfLength(p) + ASN1_Len(p);
    if (bCheckIsActive)
        if ( (rval < FacilityStart) || (rval > FacilityEnde) ) return 0;
    return rval;
}

/*--------------------------------------------------------------------------*\
    gibt Zeiger auf den Inhalt von p zurÅck oder NULL, wenn die LÑnge == 0 ist
\*--------------------------------------------------------------------------*/
BYTE *ASN1_Value(BYTE *p) {
    BYTE *rval;

    if (bCheckIsActive) {
#       if defined (DEBUG)
        CA_PRINTF("ASN1_Value Start=%x  p=%x  Ende=%x\n",
               (unsigned)FacilityStart, (unsigned)p, (unsigned)FacilityEnde);
#       endif
        if ( (p < FacilityStart) || (p >= FacilityEnde) ) return 0;
    }
    if (ASN1_Len(p) == 0) return 0;
    rval = p + SIZEOFTAG + SizeOfLength(p);
    if (bCheckIsActive)
        if ( (rval < FacilityStart) || (rval >= FacilityEnde) ) return 0;
    return rval;
}

/*--------------------------------------------------------------------------*\
    gibt die LÑnge des Inhalts des TLV-Tripels an auf das p zeigt
\*--------------------------------------------------------------------------*/
unsigned ASN1_Len(BYTE *p) {
    if (bCheckIsActive) {
#       if defined (DEBUG)
        CA_PRINTF("ASN1_Len   Start=%x  p=%x  Ende=%x\n",
               (unsigned)FacilityStart, (unsigned)p, (unsigned)FacilityEnde);
#       endif
        if (p < FacilityStart) return 0;
    }
    p += SIZEOFTAG;
    if (bCheckIsActive)
        if (p >= FacilityEnde) return 0;
    if ( (*p & 0x80) == 0 ) {
        /*----- oberstes Bit gelîscht: LÑnge besteht aus einem Byte -----*/
        return *p;
    }
    else if (*p == 0x80) { /*----- indefinite form (0x00 0x00 == Ende) -----*/
        BYTE *q;

        p++; /* Hinter das 0x80 LÑngenbyte springen */
        q = p;
        if (bCheckIsActive)
            if (q+1 >= FacilityEnde) return 0;
        while ( (*q != 0) || (*(q+1) != 0) ) {
            q = ASN1_Next(q);
            if (bCheckIsActive)
                if ( (q == 0) || (q+1 >= FacilityEnde) ) return 0;
        }
        return (unsigned)(q - p + 2);
    }
    else {
        unsigned x, size, len;

        /*----- oberstes Bit gesetzt: die unteren Bits enthalten die Anzahl -----*/
        /*----- der nachfolgenden Bytes die die LÑnge ergeben -----*/
        size = *p & 0x7f;
        p++;
        if (bCheckIsActive)
            if ((p + size) >= FacilityEnde) return 0;
        if (size > sizeof(unsigned)) return 0;
        assert ( size <= sizeof(unsigned) );
        len = 0;
        for (x=0; x<size; x++) {
            len <<= 8;
            len |= *p;
            p++;
        }
        return len;
    }
}

#define ASN1_MAX_INT_LENGTH     sizeof(long)
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
long ASN1_DecodeInteger(BYTE *p, int length) {
    long integer;
    int x;

    if (bCheckIsActive)
        if ( (p < FacilityStart) || ((p + length) > FacilityEnde) ) return 0;
    if (p == 0) return 0;
    if ( (length == 0) || (length > (int)ASN1_MAX_INT_LENGTH) ) return 0;
    if (*p & 0x80)     /* ist oberstes Bit gesetzt ? -----*/
        integer = -1;   /* mit 0xffffffff vorbelegen wegen des Vorzeichens */
    else
        integer = 0;

    for (x=0; x<length; x++) {
        integer <<= 8;
        integer |= *p;
        p++;
    }
    return integer;
}

/*--------------------------------------------------------------------------*\
  p:      Pointer ab dem geschrieben wird
  number: die zu kodierende Zahl
  tag:    die Tagvalue die verwendet werden soll (z.B. ASN1_INTEGER,
          ASN1_ENUMERATED usw.). Tagvalues findet man in asn1.h
  RÅckgabewert: GesamtlÑnge der Kodierung (incl. Tag und LÑngenbyte)
\*--------------------------------------------------------------------------*/
int ASN1_CodeInteger(BYTE *p, long number, int tag) {
    int     length, x;
    BYTE    b[ASN1_MAX_INT_LENGTH];

    assert (p != 0);
    if (p == 0) return 0;

    for (x=0; x<(int)ASN1_MAX_INT_LENGTH; x++) {
        b[x] = (BYTE)(number & 0xff);
        number >>= 8;
    }
    length = ASN1_MAX_INT_LENGTH - 1;
    while (( (b[length] == 0xff) && ((b[length-1] & 0x80) != 0) ) ||
           ( (b[length] == 0x00) && ((b[length-1] & 0x80) == 0) )) {

        length--;
        if (length == 0) break;
    }
    length++;
    *(p++) = (BYTE)tag;
    *(p++) = (BYTE)length;
    x = length - 1;
    while (x >= 0) {
        *(p++) = b[x];
        x--;
    }
    return length + 2;
}

/*--------------------------------------------------------------------------*\
    gibt die Anzahl Bytes zur¸ck die 'len' kodiert als ASN1-L‰nge brauchen w¸rde
\*--------------------------------------------------------------------------*/
unsigned ASN1_GetSizeOfLength(unsigned len) {
#   if defined (DEBUG)
    unsigned test = len;
#   endif
    unsigned u;
    
    if (len <= 0x7F)
        return 1;
    
    u = 2;
    while ((len >>= 8u) != 0) /* ein Byte nach rechts schieben und sehen ob noch was ¸brigbleibt */
        u++;
    
#   if defined (DEBUG)
    CA_PRINTF("ASN1_GetSizeOfLength:   len(%u) sizeof(%u)\n", test, u);
#   endif

    return u;
}

/*--------------------------------------------------------------------------*\
    kodiert eine ASN1 L‰nge (f¸r L‰ngenerweiterung) und gibt die Anzahl der 
    kodierten Bytes zur¸ck
\*--------------------------------------------------------------------------*/
unsigned ASN1_CodeLength(BYTE *p, unsigned len) {
    unsigned test;
    unsigned u;
    
    if (bCheckIsActive) {
#       if defined (DEBUG)
        CA_PRINTF("ASN1_CodeLength   Start=%x  p=%x  Ende=%x\n",
               (unsigned)FacilityStart, (unsigned)p, (unsigned)FacilityEnde);
#       endif
        if (p < FacilityStart) return 0;
    }
    if (len <= 0x7F) {
        *p = (BYTE)len;
        return 1;
    }             
    test = len;
    u = 1;
    while ((test >>= 8u) != 0) /* ein Byte nach rechts schieben und sehen ob noch was ¸brigbleibt */
        u++;

#   if defined (DEBUG)
    CA_PRINTF("ASN1_CodeLength   len(%u) sizeof(%u)\n", len, u);
#   endif
    
    *p = (BYTE)(0x80 | u);
    do {
        *(p + u) = (BYTE)(len & 0xFFu);
        len >>= 8u;
        u--;
    } while (u > 0);
    return (*p & 0x7F) + 1;
}

/*--------------------------------------------------------------------------*\
    Start zeigt auf das erste Byte des Facilities, Ende zeigt auf das erste
    Byte hinter dem Facility.
    Bei Start == 0 wird die öberprÅfung deaktiviert.
\*--------------------------------------------------------------------------*/
void ASN1_SetBoundaries(BYTE *Start, BYTE *Ende) {

    if (Start == 0) {
        bCheckIsActive = 0;
        return;
    }
    FacilityStart = Start;
    FacilityEnde = Ende;
    bCheckIsActive = 1;
}
