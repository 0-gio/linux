/*--------------------------------------------------------------------------*\
 *
 * $Id: address.c 1.7 2006/02/16 18:00:21Z strevisany Exp $
 *
 * $Log: address.c $
 * Revision 1.7  2006/02/16 18:00:21Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.6  2006/01/16 13:21:39Z  strevisany
 * Revision 1.5  2000/01/10 15:28:00Z  HJOrtmann
 * - HJO: 3.08-11 mit korrigiertem Facility-Verhalten
 * Revision 1.4  1999/09/14 10:35:28Z  MPommerenke
 * - MaPom/Klinde: MCID ergänzt
 * Revision 1.3  1999/08/02 14:13:58Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.2  1999/06/02 10:47:54Z  HJOrtmann
 * - HJO/KL: ?!
 *
\*--------------------------------------------------------------------------*/
/*--- #include <memory.h> ---*/
#include "basetype.h"
#include "asn1.h"
#include "address.h"

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPartyNumber(ADDR_TAddressData *ad, BYTE __far *dest) {

    if (dest == NULL) return 0;
    if (ad->NumberDigits[0] > 20)
        ad->NumberDigits[0] = 20;

    dest[0] = (BYTE)(ad->PartyNumber | ASN1_CONTEXTSPECIFIC);
    switch (ad->PartyNumber) {
    case PN_UnknownPartyNumber:
    case PN_DataPartyNumber:
    case PN_TelexPartyNumber:
    case PN_NationalStandardPartyNumber:
        _fmemcpy(dest + 1, ad->NumberDigits, ad->NumberDigits[0] + 1);
        break;
    case PN_PublicPartyNumber:
        dest[0] |= ASN1_CONSTRUCTED;
        dest[2] = ASN1_ENUMERATED;
        dest[3] = 1;                    /*----- L„nge -----*/
        dest[4] = (BYTE)ad->PublicTypeOfNumber;

        dest[5] = ASN1_NUMERICSTRING;
        _fmemcpy(dest + 6, ad->NumberDigits, ad->NumberDigits[0] + 1);
        dest[1] = (BYTE)(dest[6] + 2 + 3);  /*----- L„nge PartyNumber -----*/
        break;
    case PN_PrivatePartyNumber:
        dest[0] |= ASN1_CONSTRUCTED;
        dest[2] = ASN1_ENUMERATED;
        dest[3] = 1;                    /*----- L„nge -----*/
        dest[4] = (BYTE)ad->PrivateTypeOfNumber;

        dest[5] = ASN1_NUMERICSTRING;
        _fmemcpy(dest + 6, ad->NumberDigits, ad->NumberDigits[0] + 1);
        dest[1] = (BYTE)(dest[6] + 2 + 3);  /*----- L„nge PartyNumber -----*/
        break;
    }
    return dest[1] + 2;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPartySubaddress(ADDR_TAddressData *ad, BYTE __far *dest) {
    BYTE __far *p;

    if (dest == NULL) return 0;
    if (ad->Subaddress[0] > 20)
        ad->Subaddress[0] = 20;

    dest[0] = (BYTE)ad->PartySubaddress;
    switch (ad->PartySubaddress) {
    case PS_NSAPSubaddress:
        _fmemcpy(dest + 1, ad->Subaddress, ad->Subaddress[0] + 1);
        break;
    case PS_UserSpecifiedSubaddress:
        dest[2] = 4;    /*----- Tag: octet string -----*/
        _fmemcpy(dest + 3, ad->Subaddress, ad->Subaddress[0] + 1);
        dest[1] = (BYTE)(dest[3] + 2);    /*----- L„nge -----*/

        if (ad->AddOddCountIndicator) {
            p = dest + 2 + dest[1];
            p[0] = ASN1_BOOLEAN;   /*----- Tag: boolean -----*/
            p[1] = 1;   /*----- L„nge -----*/
            p[2] = (BYTE)ad->OddCountIndicator;
            dest[1] += 3;
        }
        break;
    }
    return dest[1] + 2;
}

/*--------------------------------------------------------------------------*\
  fr Address und AddressScreened
\*--------------------------------------------------------------------------*/
int ADDR_BuildAddress(ADDR_TAddressData *ad, BYTE __far *dest) {
    BYTE __far *p;

    if (dest == NULL) return 0;
    p = dest + 2;
    dest[0] = (BYTE)(ASN1_SEQUENCE | ASN1_CONSTRUCTED);   /*----- Tag: Sequence -----*/
    dest[1] = (BYTE)ADDR_BuildPartyNumber(ad, p);
    p += dest[1];

    if (ad->AddScreeningIndicator) {
        /*----- ScreeningIndicator hinzufgen -----*/
        p[0] = ASN1_ENUMERATED;      /*----- Tag: enum -----*/
        p[1] = 1;       /*----- L„nge -----*/
        p[2] = (BYTE)ad->ScreeningIndicator;
        dest[1] += 3;
        p += 3;
    }
    if (ad->AddPartySubaddress) {
        /*----- PartySubaddress hinzufgen -----*/
        dest[1] = (BYTE)(dest[1] + ADDR_BuildPartySubaddress(ad, p));
    }
    return dest[1] + 2;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedAddressScreened(ADDR_TAddressData *ad, BYTE __far *dest) {

    if (dest == NULL) return 0;
    switch (ad->PresentationIndicator) {
    case PI_PresentationAllowed:
    case PI_PresentationRestrictedNumber:
        ad->AddScreeningIndicator = 1;
        ADDR_BuildAddress(ad, dest);
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED);
        break;
    case PI_PresentationRestricted:
    case PI_NumberNotAvailableDueToInterworking:
        dest[1] = 0;
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC);
        break;
    }
    return dest[1] + 2;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedAddressUnscreened(ADDR_TAddressData *ad, BYTE __far *dest) {

    if (dest == NULL) return 0;
    switch (ad->PresentationIndicator) {
    case PI_PresentationAllowed:
    case PI_PresentationRestrictedNumber:
        ad->AddScreeningIndicator = 0;
        ADDR_BuildAddress(ad, dest);
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED);
        break;
    case PI_PresentationRestricted:
    case PI_NumberNotAvailableDueToInterworking:
        dest[1] = 0;
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC);
        break;
    }
    return dest[1] + 2;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedNumberScreened(ADDR_TAddressData *ad, BYTE __far *dest) {

    if (dest == NULL) return 0;
    switch (ad->PresentationIndicator) {
    case PI_PresentationAllowed:
    case PI_PresentationRestrictedNumber:
        ad->AddScreeningIndicator = 1;
        ad->AddPartySubaddress = 0;
        ADDR_BuildAddress(ad, dest);
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED);
        break;
    case PI_PresentationRestricted:
    case PI_NumberNotAvailableDueToInterworking:
        dest[1] = 0;
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC);
        break;
    }
    return dest[1] + 2;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedNumberUnscreened(ADDR_TAddressData *ad, BYTE __far *dest) {

    if (dest == NULL) return 0;
    switch (ad->PresentationIndicator) {
    case PI_PresentationAllowed:
    case PI_PresentationRestrictedNumber:
/*----- An dieser Stelle muá die PartyNumber eingetragen werden -----*/
/*----- allerdings eine Ebene tiefer als in den anderen Funktionen -----*/
/*----- da nicht IMPLICIT das Tag berschrieben werden kann, da sonst -----*/
/*----- der PartyNumber Typ nicht mehr erkannt wrde -----*/
/*----- die Funktion BuildAddress ohne SI & PS erledigt genau das -----*/
        ad->AddScreeningIndicator = 0;
        ad->AddPartySubaddress = 0;
        ADDR_BuildAddress(ad, dest);
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC | ASN1_CONSTRUCTED);
        break;
    case PI_PresentationRestricted:
    case PI_NumberNotAvailableDueToInterworking:
        dest[1] = 0;
        dest[0] = (BYTE)(ad->PresentationIndicator | ASN1_CONTEXTSPECIFIC);
        break;
    }
    return dest[1] + 2;
}

/*##########################################################################*\
  ##########################################################################
  ##########################################################################
  ##########################################################################
  ##########################################################################
  ##########################################################################
\*##########################################################################*/


/*--------------------------------------------------------------------------*\
  PartyNumber(ETSI) -> FacilityPartyNumber(CAPI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertPartyNumber(BYTE *pn, BYTE *dest) {
    BYTE *q;

    if (dest == NULL) return 0;
    dest[1] = (BYTE)(*pn & 0x1F); /*----- type of facility party number -----*/
    dest[2] = 0; /*----- type of number & numbering plan identification -----*/
    switch (*pn & 0x1F) {
    case 0:
    case 3:
    case 4:
    case 8:
        /*----- Numberdigits -----*/
        dest[0] = (BYTE)( (ASN1_Len(pn) > 20) ? 23:ASN1_Len(pn) + 3 );
        dest[3] = 0x80;
        memcpy(&dest[4], ASN1_Value(pn), (ASN1_Len(pn) > 20) ? 20:ASN1_Len(pn));
        break;
    case 1:
    case 5:
        q = ASN1_Value(pn);  /*----- zeigt auf public/private type of number -----*/
        dest[2] |= (*ASN1_Value(q) << 4);
        dest[3] = 0x80;
        q = ASN1_Next(q);    /*----- zeigt auf number digits -----*/
        dest[0] = (BYTE)( (ASN1_Len(q) > 20) ? 23:ASN1_Len(q) + 3 );
        memcpy(&dest[4], ASN1_Value(q), (ASN1_Len(q) > 20) ? 20:ASN1_Len(q));
        break;
    }
    return dest[0] + 1;
}

/*--------------------------------------------------------------------------*\
  PartySubaddress(ETSI) -> CalledPartySubaddress(CAPI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertPartySubaddress(BYTE *ps, BYTE *dest) {
    BYTE *q;

    if (dest == NULL) return 0;
    if (*ps == PS_UserSpecifiedSubaddress) {
        dest[1] = 0xA0;
        q = ASN1_Value(ps);   /*----- zeigt auf SubaddressInformation -----*/
        dest[0] = (BYTE)( (ASN1_Len(q) > 20) ? 21:ASN1_Len(q) + 1 );
        memcpy(&dest[2], ASN1_Value(q), (ASN1_Len(q) > 20) ? 20:ASN1_Len(q));
        q = ASN1_Next(q);    /*----- zeigt auf oddCountIndicator wenn vorhanden -----*/
        if ( (q < ASN1_Next(ps)) && (*q != 0) ) {
            /*----- oddCountIndicator ist vorhanden -----*/
            if (*ASN1_Value(q) != 0)
                dest[1] |= 0x08;
        }
    }
    else {
        /*----- NSAP Subaddress -----*/
        dest[1] = 0x80;
        dest[0] = (BYTE)( (ASN1_Len(ps) > 20) ? 21:ASN1_Len(ps) + 1 );
        memcpy(&dest[2], ASN1_Value(ps), (ASN1_Len(ps) > 20) ? 20:ASN1_Len(ps));

    }
    return dest[0] + 1;
}

/*--------------------------------------------------------------------------*\
  Address(ETSI) -> FacilityPartyNumber & CalledPartySubaddress (CAPI)
\*--------------------------------------------------------------------------*/
void ADDR_ConvertAddress(BYTE *adr, BYTE *num, BYTE *sub) {
    BYTE *p;

    p = ASN1_Value(adr); /*----- zeigt auf PartyNumber -----*/
    ADDR_ConvertPartyNumber(p, num);

    p = ASN1_Next(p);    /*----- zeigt auf PartySubaddress falls vorhanden -----*/
    if (sub != 0) {
        if ( (p < ASN1_Next(adr)) && (*p != 0) ) {
            /*----- PartySubaddress ist vorhanden -----*/
            ADDR_ConvertPartySubaddress(p, sub);
        }
        else
            *sub = 0;
    }
}

/*--------------------------------------------------------------------------*\
  AddressScreened(ETSI) -> FacilityPartyNumber & CalledPartySubaddress (CAPI)
\*--------------------------------------------------------------------------*/
void ADDR_ConvertAddressScreened(BYTE *adr, BYTE *num, BYTE *sub) {
    BYTE *p;

    p = ASN1_Value(adr); /*----- zeigt auf PartyNumber -----*/
    ADDR_ConvertPartyNumber(p, num);

    p = ASN1_Next(p);    /*----- zeigt auf ScreeningIndicator -----*/
    if (num != 0)
        num[3] |= *ASN1_Value(p);

    p = ASN1_Next(p);    /*----- zeigt auf PartySubaddress falls vorhanden -----*/
    if (sub != 0) {
        if ( (p < ASN1_Next(adr)) && (*p != 0) ) {
            /*----- PartySubaddress ist vorhanden -----*/
            ADDR_ConvertPartySubaddress(p, sub);
        }
        else
            sub[0] = 0;
    }
}

/*--------------------------------------------------------------------------*\
  PresentedAddressScreened(ETSI) -> FacilityPartyNumber & CalledPartySubaddress (CAPI)
\*--------------------------------------------------------------------------*/
void ADDR_ConvertPresentedAddressScreened(BYTE *adr, BYTE *num, BYTE *sub) {
    switch(*adr & 0x1F) {
    case 0: /*----- presentationAllowedAddress -----*/
        ADDR_ConvertAddressScreened(adr, num, sub);
        break;
    case 1: /*----- presentationRestricted -----*/
    case 2: /*----- numberNotAvailableDueToInterworking -----*/
        if (num != 0)
            num[0] = 0;
        if (sub != 0)
            sub[0] = 0;
        break;
    case 3: /*----- presentationRestrictedAddress -----*/
        ADDR_ConvertAddressScreened(adr, num, sub);
        if (num != 0)
            num[3] |= (3 << 5);
        break;
    }
}

/*--------------------------------------------------------------------------*\
  PresentedNumberUnscreened(ETSI) -> FacilityPartyNumber (CAPI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertPresentedNumberUnscreened(BYTE *pnu, BYTE *num) {
    if (num == NULL) return 0;
    switch(*pnu & 0x1F) {
    case 0: /*----- presentationAllowedNumber -----*/
        /* Achtung, Kodierung ist hier EXPLICIT, nicht IMPLICIT */
        /* daher Verschachtelung eine Ebene tiefer */
        ADDR_ConvertPartyNumber(ASN1_Value(pnu), num);
        break;
    case 1: /*----- presentationRestricted -----*/
    case 2: /*----- numberNotAvailableDueToInterworking -----*/
        num[0] = 0;
        break;
    case 3: /*----- presentationRestrictedNumber -----*/
        /* Achtung, Kodierung ist hier EXPLICIT, nicht IMPLICIT */
        /* daher Verschachtelung eine Ebene tiefer */
        ADDR_ConvertPartyNumber(ASN1_Value(pnu), num);
        num[3] |= (3 << 5);
        break;
    }
    return num[0] + 1;
}

/*--------------------------------------------------------------------------*\
  FacilityPartyNumber (CAPI) -> PartyNumber(ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertFacilityPartyNumber(BYTE *num, BYTE *pnu) {
    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];
    int                 len;

    if ((num == NULL) || (num[0] < 4) || (pnu == NULL)) return 0;
    memset(&ad, 0, sizeof(ad));
    ad.PartyNumber = (ADDR_TPartyNumber)num[1];
    ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((num[2] & 0x70) >> 4);
    AddressDigits[0] = (BYTE)(num[0] - 3);
    if (AddressDigits[0] > 20)
        AddressDigits[0] = 20;
    memcpy(&AddressDigits[1], &num[4], AddressDigits[0]);
    ad.NumberDigits = AddressDigits;
    len = ADDR_BuildPartyNumber(&ad, pnu);
    return len;
}

/*--------------------------------------------------------------------------*\
  CalledPartySubaddress (CAPI) -> PartySubaddress (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertCalledPartySubaddress(BYTE *cpsub, BYTE *psub)
{
    ADDR_TAddressData   ad;
    BYTE                SubaddressDigits[21];

    if ((cpsub == NULL) || (cpsub[0] <= 1)) return 0;
    memset(&ad, 0, sizeof(ad));

    if ((cpsub[1] & 0x70) == 0) {
        ad.PartySubaddress = PS_NSAPSubaddress;
    } else {
        ad.PartySubaddress = PS_UserSpecifiedSubaddress;
        ad.AddOddCountIndicator = 1;
        ad.OddCountIndicator = (cpsub[1] & 0x08) != 0;
    }
    SubaddressDigits[0] = (BYTE)(cpsub[0] - 1);
    if (SubaddressDigits[0] > 20)
        SubaddressDigits[0] = 20;
    memcpy(&SubaddressDigits[1], &cpsub[1], SubaddressDigits[0]);
    ad.Subaddress = SubaddressDigits;

    return ADDR_BuildPartySubaddress(&ad, psub);
}

/*--------------------------------------------------------------------------*\
  FacilityPartyNumber & CalledPartySubaddress (CAPI) -> Address (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertFacilityPartyNumberAndSubaddress(BYTE *num, BYTE *sub, BYTE *address)
{
    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];
    BYTE                SubaddressDigits[21];

    if ((num == NULL) || (num[0] < 4) || (address == NULL)) return 0;
    memset(&ad, 0, sizeof(ad));
    ad.PartyNumber = (ADDR_TPartyNumber)num[1];
    if (ad.PartyNumber == PN_PublicPartyNumber) {
        ad.PublicTypeOfNumber = (ADDR_TPublicTypeOfNumber)((num[2] & 0x70) >> 4);
    }    
    AddressDigits[0] = (BYTE)(num[0] - 3);
    if (AddressDigits[0] > 20)
        AddressDigits[0] = 20;
    memcpy(&AddressDigits[1], &num[4], AddressDigits[0]);
    ad.NumberDigits = AddressDigits;

    if ((sub != NULL) && (sub[0] > 1)) {
		ad.AddPartySubaddress = 1;
        if ((sub[1] & 0x70) == 0) {
            ad.PartySubaddress = PS_NSAPSubaddress;
        } else {
            ad.PartySubaddress = PS_UserSpecifiedSubaddress;
            ad.AddOddCountIndicator = 1;
            ad.OddCountIndicator = (sub[1] & 0x08) != 0;
        }
        SubaddressDigits[0] = (BYTE)(sub[0] - 1);
        if (SubaddressDigits[0] > 20)
            SubaddressDigits[0] = 20;
        memcpy(&SubaddressDigits[1], &sub[2], SubaddressDigits[0]);
        ad.Subaddress = SubaddressDigits;
    }
    return ADDR_BuildAddress(&ad, address);
}

/*--------------------------------------------------------------------------*\
  FacilityPartyNumber & CalledPartySubaddress (CAPI) -> PresentedAddressScreened (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_GeneratePresentedAddressScreened(BYTE *num, BYTE *sub, BYTE *address)
{
    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];
    BYTE                SubaddressDigits[21];

    if ((num == NULL) || (num[0] < 4) || (address == NULL)) return 0;
    memset(&ad, 0, sizeof(ad));
    ad.PartyNumber = (ADDR_TPartyNumber)num[1];
    if (ad.PartyNumber == PN_PublicPartyNumber) {
        ad.PublicTypeOfNumber    = (ADDR_TPublicTypeOfNumber)((num[2] & 0x70) >> 4);
        ad.ScreeningIndicator    = (ADDR_TScreeningIndicator)(num[3] & 0x03);
        ad.PresentationIndicator = (ADDR_TPresentationIndicator)((num[3] & 0x60) >> 5);
    }    
    AddressDigits[0] = (BYTE)(num[0] - 3);
    if (AddressDigits[0] > 20)
        AddressDigits[0] = 20;
    memcpy(&AddressDigits[1], &num[4], AddressDigits[0]);
    ad.NumberDigits = AddressDigits;

    if ((sub != NULL) && (sub[0] > 1)) {
        if ((sub[1] & 0x70) == 0) {
            ad.PartySubaddress = PS_NSAPSubaddress;
        } else {
            ad.PartySubaddress = PS_UserSpecifiedSubaddress;
            ad.AddOddCountIndicator = 1;
            ad.OddCountIndicator = (sub[1] & 0x08) != 0;
        }
        SubaddressDigits[0] = (BYTE)(sub[0] - 1);
        if (SubaddressDigits[0] > 20)
            SubaddressDigits[0] = 20;
        memcpy(&SubaddressDigits[1], &sub[1], SubaddressDigits[0]);
        ad.Subaddress = SubaddressDigits;
    }
    return ADDR_BuildPresentedAddressScreened(&ad, address);
}

/*--------------------------------------------------------------------------*\
  FacilityPartyNumber (CAPI) -> PresentedNumberUnscreened (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_GeneratePresentedNumberUnscreened(BYTE *num, BYTE *pnu)
{
    ADDR_TAddressData   ad;
    BYTE                AddressDigits[21];

    if ((num == NULL) || (num[0] < 4) || (pnu == NULL)) return 0;
    memset(&ad, 0, sizeof(ad));
    ad.PartyNumber = (ADDR_TPartyNumber)num[1];
    if (ad.PartyNumber == PN_PublicPartyNumber) {
        ad.PublicTypeOfNumber    = (ADDR_TPublicTypeOfNumber)((num[2] & 0x70) >> 4);
        ad.PresentationIndicator = (ADDR_TPresentationIndicator)((num[3] & 0x60) >> 5);
    }    
    AddressDigits[0] = (BYTE)(num[0] - 3);
    if (AddressDigits[0] > 20)
        AddressDigits[0] = 20;
    memcpy(&AddressDigits[1], &num[4], AddressDigits[0]);
    ad.NumberDigits = AddressDigits;

    return ADDR_BuildPresentedNumberUnscreened(&ad, pnu);
}

