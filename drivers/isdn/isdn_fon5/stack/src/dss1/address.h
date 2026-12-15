/*--------------------------------------------------------------------------*\
 *
 * $Id: address.h 1.6 2006/02/16 18:00:21Z strevisany Exp $
 *
 * $Log: address.h $
 * Revision 1.6  2006/02/16 18:00:21Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.5  2006/01/16 13:21:39Z  strevisany
 * Revision 1.4  1999/08/02 14:13:59Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.3  1999/06/02 10:47:54Z  HJOrtmann
 * - HJO/KL: ?!
 *
\*--------------------------------------------------------------------------*/
#ifndef _address_h_
#define _address_h_

#ifdef __cplusplus
extern "C" {
#endif

/*-----------------------------------------------*/

typedef enum {    /* fr PresentedAddress/Number Screened & Unscreened */
    PI_PresentationAllowed                  = 0,
    PI_PresentationRestricted               = 1,
    PI_NumberNotAvailableDueToInterworking  = 2,
    PI_PresentationRestrictedNumber         = 3
} ADDR_TPresentationIndicator;

typedef enum {
    PN_UnknownPartyNumber             = 0,
    PN_PublicPartyNumber              = 1,
    PN_DataPartyNumber                = 3,
    PN_TelexPartyNumber               = 4,
    PN_PrivatePartyNumber             = 5,
    PN_NationalStandardPartyNumber    = 8
} ADDR_TPartyNumber;

typedef enum {
    PS_UserSpecifiedSubaddress      = 0x30,   /*----- Tag: sequence -----*/
    PS_NSAPSubaddress               = 4     /*----- Tag: octet string -----*/
} ADDR_TPartySubaddress;

typedef enum {
    PuTN_Unknown                = 0,
    PuTN_InternationalNumber    = 1,
    PuTN_NationalNumber         = 2,
    PuTN_NetworkSpecificNumber  = 3,
    PuTN_SubscriberNumber       = 4,
    PuTN_AbbreviatedNumber      = 6
} ADDR_TPublicTypeOfNumber;

typedef enum {
    PrTN_Unknown                = 0,
    PrTN_Level2RegionalNumber   = 1,
    PrTN_Level1RegionalNumber   = 2,
    PrTN_PTNSpecificNumber      = 3,
    PrTN_LocalNumber            = 4,
    PrTN_AbbreviatedNumber      = 6
} ADDR_TPrivateTypeOfNumber;

typedef enum {
    SI_UserProvidedNotScreened        = 0,
    SI_UserProvidedVerifiedAndPassed  = 1,
    SI_UserProvidedVerifiedAndFailed  = 2,
    SI_NetworkProvided                = 3
} ADDR_TScreeningIndicator;

typedef BYTE *                  ADDR_TStruct;    /*----- erstes Byte = L„nge -----*/
typedef int                     ADDR_TBool;

/*-----------------------------------------------*/

typedef struct {
    ADDR_TPresentationIndicator  PresentationIndicator;

    ADDR_TPartyNumber            PartyNumber;
    ADDR_TPublicTypeOfNumber     PublicTypeOfNumber;
    ADDR_TPrivateTypeOfNumber    PrivateTypeOfNumber;
    ADDR_TStruct                 NumberDigits;

    ADDR_TBool                   AddScreeningIndicator;
    ADDR_TScreeningIndicator     ScreeningIndicator;

    ADDR_TBool                   AddPartySubaddress;
    ADDR_TPartySubaddress        PartySubaddress;
    ADDR_TStruct                 Subaddress;     /* NSAPSubaddress & SubaddressInformation */
    ADDR_TBool                   AddOddCountIndicator;
    ADDR_TBool                   OddCountIndicator;
} ADDR_TAddressData;

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedAddressScreened(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedAddressUnscreened(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedNumberScreened(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPresentedNumberUnscreened(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildAddress(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPartySubaddress(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int ADDR_BuildPartyNumber(ADDR_TAddressData *AddressData, BYTE __far *DestinationBuffer);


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
int ADDR_ConvertPartyNumber(BYTE *PartyNumber, BYTE *FacilityPartyNumber);

/*--------------------------------------------------------------------------*\
  PartySubaddress(ETSI) -> CalledPartySubaddress(CAPI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertPartySubaddress(BYTE *PartySubaddress, BYTE *CalledPartySubaddress);

/*--------------------------------------------------------------------------*\
  Address(ETSI) -> FacilityPartyNumber & CalledPartySubaddress (CAPI)
\*--------------------------------------------------------------------------*/
void ADDR_ConvertAddress(BYTE *adr, BYTE *num, BYTE *sub);

/*--------------------------------------------------------------------------*\
  AddressScreened(ETSI) -> FacilityPartyNumber & CalledPartySubaddress (CAPI)
\*--------------------------------------------------------------------------*/
void ADDR_ConvertAddressScreened(BYTE *adr, BYTE *num, BYTE *sub);

/*--------------------------------------------------------------------------*\
  PresentedAddressScreened(ETSI) -> FacilityPartyNumber & CalledPartySubaddress (CAPI)
\*--------------------------------------------------------------------------*/
void ADDR_ConvertPresentedAddressScreened(BYTE *adr, BYTE *num, BYTE *sub);

/*--------------------------------------------------------------------------*\
  PresentedNumberUnscreened(ETSI) -> FacilityPartyNumber(CAPI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertPresentedNumberUnscreened(BYTE *pnu, BYTE *num);

/*--------------------------------------------------------------------------*\
  FacilityPartyNumber (CAPI) -> PartyNumber(ETSI)
  tag = 0 : Originales PartyNumberTag wird nicht ver„ndert
  tag != 0: Tag wird in Byte 0 der PartyNumber geschrieben
\*--------------------------------------------------------------------------*/
int ADDR_ConvertFacilityPartyNumber(BYTE *num, BYTE *pnu);

/*--------------------------------------------------------------------------*\
  CalledPartySubaddress (CAPI) -> PartySubaddress (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertCalledPartySubaddress(BYTE *cpsub, BYTE *psub);
/*--------------------------------------------------------------------------*\
  FacilityPartyNumber & CalledPartySubaddress (CAPI) -> Address (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_ConvertFacilityPartyNumberAndSubaddress(BYTE *num, BYTE *sub, BYTE *address);
/*--------------------------------------------------------------------------*\
  FacilityPartyNumber & CalledPartySubaddress (CAPI) -> PresentedAddressScreened (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_GeneratePresentedAddressScreened(BYTE *num, BYTE *sub, BYTE *address);
/*--------------------------------------------------------------------------*\
  FacilityPartyNumber (CAPI) -> PresentedNumberUnscreened (ETSI)
\*--------------------------------------------------------------------------*/
int ADDR_GeneratePresentedNumberUnscreened(BYTE *num, BYTE *pnu);



/*-----------------------------------------------*/
#ifdef __cplusplus
}
#endif

#endif  /* _address_h_ */
