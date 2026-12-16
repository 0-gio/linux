/*--------------------------------------------------------------------------------------*\

    $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/m3_gsmcodes.h 1.1 2004/01/26 12:01:53Z mpommerenke Exp $

    $Id: m3_gsmcodes.h 1.1 2004/01/26 12:01:53Z mpommerenke Exp $

    $Log: m3_gsmcodes.h $
    Revision 1.1  2004/01/26 12:01:53Z  mpommerenke
    Initial revision
    Revision 1.4  2001/08/14 12:57:35Z  broesicke
    Zwischenstand
    Revision 1.3  2001/08/10 13:19:12Z  broesicke
    Zwischenstand 10.08.01
    Revision 1.2  2001/06/19 07:02:44Z  broesicke
    Zwischenstand für Abgleich mit R. Schieck
    Revision 1.1  2001/06/07 08:28:22Z  broesicke
    Initial revision
    Revision 1.2  2001/04/04 08:16:51Z  broesicke
    Pin-Verification
    Revision 1.1  2001/03/27 14:37:46Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _M3_GSMCODES_H_
#define _M3_GSMCODES_H_

#ifndef NDEBUG
#define DEBUG_M3_GSMCODES
#endif /* NDEBUG */

/*
** The length of the country list.
*/
#define MSAP_COUNTRY_LIST_LENGTH 57

/*
** The length of the PLMN list.
*/
#define MSAP_PLMN_LIST_LENGTH 76

/*
** The maximum and minimum values for Mobile Country Code.
*/
#define MSAP_MIN_KNOWN_MCC 202
#define MSAP_MAX_KNOWN_MCC 800

/*
** Define the mnc value of an invalid PLMN.
*/
#define MSAP_MNC_DELETED 255

/*
** Define the mcc value of an invalid PLMN.
*/
#define MSAP_MCC_DELETED 65535
#define MSAP_CC_DELETED 0xFFFF
#define MSAP_PREF_PLMN_LIST_END_MARKER 0xFFFF
#define MSAP_PREF_PLMN_LIST_DELETED 0x7FFF
#define MSAP_PLMN_SHORT_NAME_LENGTH 6
#define MSAP_COUNTRY_NAME_LENGTH 3
#define MSAP_THE_UNKNOWN_COUNTRY ""
#define MSAP_MCC_UNKNOWN 0
#define MSAP_CC_UNKNOWN 0

typedef struct t_msap_country_item_tag {
    _cword  mcc; /*Mobile Country Code*/
    _cword  cc;  /* Country Code */
    char    *country_name;
} t_msap_country;

typedef struct t_msap_plmn_item_tag {
    _cbyte  mnc;
    char    *plmn_name;
    char    *short_plmn_name;
    _cword  ref_2_country_table;
} t_msap_plmn_item;

typedef t_msap_plmn_item * t_msap_plmn_item_ptr;

/*-------------------------------------------------------------------------------------*\
 * exported functions
\*-------------------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif 

const char *GetCountryName(_cword Mcc);
const char *GetNetworkName(_cword Mnc, _cword Mcc);


_cbool msap_stm_get_PLMN_name_by_id(T_MI_PLMN   i1_plmn_id,
				 	                char      **o1_plmn_name,
					                char      **o2_short_plmn_name,
					                char      **o3_country_name,
					                _cint      *o4_mcc,
					                _cint      *o5_mnc);

int GetPlmnName(T_MI_PLMN Plmn, char PlmnName[], int MaxSize);
int GetPlmn(char *PlmnName, T_MI_PLMN *Plmn);
_cword BuildMcc(_cword nMcc);
int LongToBcd(unsigned long Src, int DestDigits, char DestBuffer[]);    

extern unsigned char GetBCDVal( unsigned char c );
extern unsigned PackUserData( const char *SmsText, unsigned char *UserData );
extern unsigned UnpackUserData( unsigned char *UserData, unsigned char UserDataLen, char *SmsText );



#ifdef __cplusplus
}
#endif 


#endif /* _M3_GSMCODES_H_ */