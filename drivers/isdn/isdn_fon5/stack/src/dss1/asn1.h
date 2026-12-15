/*--------------------------------------------------------------------------*\
 *
 * $Id: asn1.h 1.7 2006/02/16 18:00:22Z strevisany Exp $
 *
 * $Log: asn1.h $
 * Revision 1.7  2006/02/16 18:00:22Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.6  2000/02/15 10:40:23Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.5  1999/06/29 14:42:29Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.4  1999/05/31 12:40:34  HJOrtmann
 * - HJO/KL: CCBS/CF/CD mit SUPPLSERVICE_REQ
 * Revision 1.3  1999/02/08 15:01:53  HJOrtmann
 * - HJO/KL: ASN.1 mit Unterst¸tzung L‰nge > 127
 *           (L‰ngenangabe in mehr als einem Byte kodiert)
 * Revision 1.2  1998/02/13 10:28:58  HJOrtmann
 * - HJO/KL: ECT fest step
 * Revision 1.1  1998/02/12 14:11:14  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
#ifndef _asn1_h_
#define _asn1_h_

#include "basetype.h"


#if !defined(NDEBUG)
/*----- #define DEBUG -----*/
#endif

/*------------------------------------------*/
#define ASN1_BOOLEAN            1
#define ASN1_INTEGER            2
#define ASN1_BITSTRING          3
#define ASN1_OCTETSTRING        4
#define ASN1_NULL               5
#define ASN1_OBJECTIDENTIFIER   6
#define ASN1_OBJECTDESCRIPTOR   7
#define ASN1_EXTERNAL           8
#define ASN1_REAL               9
#define ASN1_ENUMERATED         10
#define ASN1_SEQUENCE           16
#define ASN1_SET                17

            /* String Typen */
#define ASN1_NUMERICSTRING      18
#define ASN1_PRINTABLESTRING    19
#define ASN1_TELETEXSTRING      20
#define ASN1_VIDEOTEXSTRING     21
#define ASN1_IA5STRING          22
#define ASN1_GRAPHICSTRING      25
#define ASN1_VISIBLESTRING      26
#define ASN1_GENERALSTRING      27

            /* class of tag */
#define ASN1_UNIVERSAL          0
#define ASN1_APPLICATION        0x40
#define ASN1_CONTEXTSPECIFIC    0x80
#define ASN1_PRIVATE            0xc0

            /* primitive / constructed */
#define ASN1_PRIMITIVE          0
#define ASN1_CONSTRUCTED        0x20


/*--------------------------------------------------------------------------*\
    gibt Zeiger auf das Element nach p zurÅck
\*--------------------------------------------------------------------------*/
BYTE *ASN1_Next(BYTE *p);

/*--------------------------------------------------------------------------*\
    gibt Zeiger auf den Inhalt von p zurÅck oder NULL, wenn die LÑnge == 0 ist
\*--------------------------------------------------------------------------*/
BYTE *ASN1_Value(BYTE *p);

/*--------------------------------------------------------------------------*\
    gibt die LÑnge des Inhalts des TLV-Tripels an auf das p zeigt
\*--------------------------------------------------------------------------*/
unsigned ASN1_Len(BYTE *p);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
long ASN1_DecodeInteger(BYTE *p, int length);

/*--------------------------------------------------------------------------*\
  p:      Pointer ab dem geschrieben wird
  number: die zu kodierende Zahl
  tag:    die Tagvalue die verwendet werden soll (z.B. ASN1_INTEGER,
          ASN1_ENUMERATED usw.). Tagvalues findet man in asn1.h
  RÅckgabewert: GesamtlÑnge der Kodierung (incl. Tag und LÑngenbyte)
\*--------------------------------------------------------------------------*/
int ASN1_CodeInteger(BYTE *p, long number, int tag);

/*--------------------------------------------------------------------------*\
    kodiert eine ASN1 L‰nge (f¸r L‰ngenerweiterung) und gibt die Anzahl der 
    kodierten Bytes zur¸ck
\*--------------------------------------------------------------------------*/
unsigned ASN1_CodeLength(BYTE *p, unsigned len);

/*--------------------------------------------------------------------------*\
    gibt die Anzahl Bytes zur¸ck die 'len' kodiert als ASN1-L‰nge brauchen w¸rde
\*--------------------------------------------------------------------------*/
unsigned ASN1_GetSizeOfLength(unsigned len);

/*--------------------------------------------------------------------------*\
    Start zeigt auf das erste Byte des Facilities, Ende zeigt auf das erste
    Byte hinter dem Facility.
    Sind beide Werte 0 wird die öberprÅfung deaktiviert.
\*--------------------------------------------------------------------------*/
void ASN1_SetBoundaries(BYTE *Start, BYTE *Ende);


#endif  /* _asn1_h_ */
