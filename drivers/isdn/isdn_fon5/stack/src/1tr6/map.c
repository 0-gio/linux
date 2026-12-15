/*---------------------------------------------------------------------------*\

 * $Id: map.c 1.6 1999/06/07 16:34:06Z HJOrtmann Exp $

 * $Log: map.c $
 * Revision 1.6  1999/06/07 16:34:06Z  HJOrtmann
 * - HJO: 1TR6 und/oder CompilerWarnings
 * Revision 1.5  1999/03/02 13:02:15  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.4  1997/01/28 13:13:55  HJORTMANN
 * - HJO: RESTICTED entfernt; gleiche Protokollbehandlung erwnscht
 * Revision 1.3  1996/10/30 18:03:43  HJORTMANN
 * - HJO: Testausgaben raus
 * Revision 1.2  1996/10/29 16:36:06  HJORTMANN
 * - HJO/MAPOM: Integration GSM
 * Revision 1.1  1996/08/19 17:41:28  HJORTMANN
 * Initial revision
 * Revision 1.2  1996/07/09 18:09:11  DFRIEDEL
 * - Diego: Mapping BC/HLC nach SI/SIAdd nach 1TR67
 *          Untersttzung InfoIndications zus„tzl. Date/Time, Display und
 *          Call Progression
 * 
 * Revision 1.1  1996/03/08 16:22:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "_d3cause.h"
#include "map.h"
#include "cip.h"
#include "utils\lower.h"

#if defined(GSM)
# include "gsm.h"
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Map2SI (BYTE *BC, BYTE *LLC, BYTE *HLC, BYTE *SI, BYTE *SIAdd) {

    unsigned    BCLen, LLCLen, HLCLen;

    BCLen   = (unsigned)((BC && BC[0]) ? BC[1] : 0);
    LLCLen  = (unsigned)((LLC && LLC[0]) ? LLC[1] : 0);
    HLCLen  = (unsigned)((HLC && HLC[0]) ? HLC[1] : 0);
    *SI     = 7;
    *SIAdd  = 0;

    switch (BC[1] & 0x7f) {
    case 0x00:  /*----- speech -----*/
                *SI    = 1;
                *SIAdd = 1;
                break;
    case 0x08:  /*----- unrestricted digital data -----*/
#		if defined(GSM)
		if(GSM_AnalyseBC_LLC(BC) || GSM_AnalyseBC_LLC(LLC)) {
		    *SI = 7; *SIAdd = 0xC5;
		    break;
		}
#		endif
                *SI = 7;
                if (HLCLen > 0) {
                    switch (HLC[2] & 0x7f) {
                    case 0x04:  *SI = 2; *SIAdd = 2;    break;
                    case 0x21:  *SI = 4;                break;
                    case 0x24:  *SI = 10;               break;
                    case 0x31:  *SI = 9;                break;
                    case 0x32:  *SI = 15;               break;
                    case 0x60:  *SI = 16; *SIAdd = 3;   break;
                    }
                }
                break;
    case 0x10:  /*----- 3.1 kHz audio -----*/
                *SI     = 1;
                *SIAdd  = 2;
                if (HLCLen > 0) {
                    if ((HLC[2] & 0x7f) == 0x04) *SI = 2;
                }
                break;
    case 0x11:  /*----- 7 kHz audio -----*/
                *SI     = 1;
                *SIAdd  = 3;
                if (HLCLen > 0) {
                    if ((HLC[2] & 0x7f) == 0x60) {
                        *SI     = 16;
                        *SIAdd  = 1;
                    }
                }
                break;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char *MapSItoBC (BYTE SI, BYTE SIAdd, BOOL Is56) {

    static unsigned char BC_64_TRANSP[]	= { 0x02, 0x88, 0x90 };
    static unsigned char BC_56_USA[]	= { 0x04, 0x88, 0x90, 0x21, 0x8F };
    static unsigned char BC_SPEECH[]	= { 0x03, 0x80, 0x90, 0xA3 };
    static unsigned char BC_31_AUDIO[]	= { 0x03, 0x90, 0x90, 0xA3 };
    static unsigned char BC_70_H230[]	= { 0x03, 0x91, 0x90, 0xA5 };
    static unsigned char BC_64_H230[]	= { 0x03, 0x88, 0x90, 0xA5 };
#   if defined(GSM)
    static unsigned char BC_ISO3309[]	= { 0x06, 0x88, 0x90, 0x21, 0x48, 0x40, 0xBB };
#   endif

    switch(SI) {
    case 0x01:
	switch (SIAdd) {
	case 0x02: return BC_31_AUDIO;
	case 0x03: return BC_70_H230;
	default:   return BC_SPEECH;
	}
    case 0x02:
	/*----- SIAdd 0x02 gegen 1TR67, wg. Fax 3 Mapping -----*/
	if (SIAdd == 0x02) return BC_31_AUDIO;
	return BC_SPEECH;
    case 0x10:
	switch (SIAdd) {
	case 0x01: return BC_70_H230;
	case 0x03: return BC_64_H230;
	default: break;
	}
	break; /*----- return BC_56_USA/BC_64_TRANSP; -----*/
#   if defined(GSM)
    case 0x07:
	if(SIAdd == 0xC5)
	    return BC_ISO3309;
	break;
#   endif
    }
    return Is56 ? BC_56_USA : BC_64_TRANSP;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char *MapSItoLLC (BYTE SI, BYTE SIAdd) {
    static unsigned char LLC_DEFAULT[]	= { 0x00 };
    static unsigned char LLC_X21_xx[]	= { 0x03, 0x88, 0x90, 0xA1 };
    static unsigned char LLC_X21_24[]	= { 0x04, 0x88, 0x90, 0x21, 0x83 };
    static unsigned char LLC_X21_48[]	= { 0x04, 0x88, 0x90, 0x21, 0x85 };
    static unsigned char LLC_X21_96[]	= { 0x04, 0x88, 0x90, 0x21, 0x88 };
    static unsigned char LLC_X21_64[]	= { 0x04, 0x88, 0x90, 0x21, 0x90 };
    static unsigned char LLC_8208[]	= { 0x04, 0x88, 0x90, 0xD1, 0xE7 };
    static unsigned char LLC_T70[]	= { 0x04, 0x88, 0x90, 0xD1, 0xEA };
    static unsigned char LLC_X25_xx[]	= { 0x05, 0x88, 0x90, 0xA1, 0xC6, 0xE7 };
    static unsigned char LLC_X25_24[]	= { 0x06, 0x88, 0x90, 0x21, 0x83, 0xC6, 0xE7 };
    static unsigned char LLC_X25_48[]	= { 0x06, 0x88, 0x90, 0x21, 0x85, 0xC6, 0xE7 };
    static unsigned char LLC_X25_96[]	= { 0x06, 0x88, 0x90, 0x21, 0x88, 0xC6, 0xE7 };
    static unsigned char LLC_X25_49[]	= { 0x06, 0x88, 0x90, 0x21, 0x8E, 0xC6, 0xE7 };
    static unsigned char LLC_X25_64[]	= { 0x06, 0x88, 0x90, 0x21, 0x90, 0xC6, 0xE7 };
    static unsigned char LLC_X25_19[]	= { 0x06, 0x88, 0x90, 0x21, 0x8B, 0xC6, 0xE7 };
    static unsigned char LLC_V110[]	= { 0x06, 0x88, 0x90, 0x21, 0, 0, 0};

#   define V110_5A		  LLC_V110[4]
#   define V110_5B		  LLC_V110[5]
#   define V110_5C		  LLC_V110[6]

    switch(SI) {
    case 0x03:
	switch (SIAdd) {
	case 0x04: return LLC_X21_24;
	case 0x05: return LLC_X21_48;
	case 0x06: return LLC_X21_96;
	case 0x0c: return LLC_X21_64;
	default:   return LLC_X21_xx;
	}
    case 0x08:
	switch (SIAdd) {
	case 0x01: return LLC_X25_24;
	case 0x02: return LLC_X25_48;
	case 0x03: return LLC_X25_96;
	case 0x04: return LLC_X25_49;
	case 0x05: return LLC_X25_64;
	case 0x06: return LLC_X25_19;
	default:   return LLC_X25_xx;
	}
    case 0x04: return LLC_8208;
    case 0x05: return LLC_T70;
    case 0x09: return LLC_8208;
    case 0x0A: return LLC_8208;
    case 0x0F: return LLC_8208;

    case 0x07:
	if ((SIAdd & 0xC0) != 0xC0) return LLC_DEFAULT;

	/*----- Async V.110, X.30 (ECMA 102) -----*/

	V110_5A = 0x40;
	V110_5B = 0x00;
	V110_5C = 0x80;

	/*----- Data Bits -----*/
	if (SIAdd & 0x20) V110_5C |= 0x10;
	else		  V110_5C |= 0x18;

	/*----- StopBits -----*/
	if (SIAdd & 0x10) V110_5C |= 0x60;
	else		  V110_5C |= 0x20;

	/*----- Parity-----*/
	if (SIAdd & 0x08) V110_5C |= 0x02;
	else		  V110_5C |= 0x03;

	/*----- Userrate ----*/
	switch (SIAdd & 0x07)  {
	case 0: V110_5A |= 0x02; V110_5B |= 0x20; break;
	case 1: V110_5A |= 0x18; V110_5B |= 0x20; break;
	case 2: V110_5A |= 0x17; V110_5B |= 0x20; break;
	case 3: V110_5A |= 0x03; V110_5B |= 0x20; break;
	case 4: V110_5A |= 0x05; V110_5B |= 0x20; break;
	case 5: V110_5A |= 0x08; V110_5B |= 0x40; break;
	case 6: V110_5A |= 0x09; V110_5B |= 0x60; break;
	case 7: V110_5A |= 0x0b; V110_5B |= 0x60; break;
	}
	return LLC_V110;

    }
    return LLC_DEFAULT;

#undef V110_5A
#undef V110_5B
#undef V110_5C
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char *MapSItoHLC (BYTE SI, BYTE SIAdd) {
    static unsigned char HLC_DEFAULT[]	= { 0x00 };
    static unsigned char HLC_PHONE[]	= { 0x02, 0x91, 0x81 };
    static unsigned char HLC_FAXG3[]	= { 0x02, 0x91, 0x84 };
    static unsigned char HLC_FAXG4[]	= { 0x02, 0x91, 0xA1 };
    static unsigned char HLC_MIX[]	= { 0x02, 0x91, 0xA4 };
    static unsigned char HLC_TELETEX[]	= { 0x02, 0x91, 0xB1 };
    static unsigned char HLC_BTX[]	= { 0x02, 0x91, 0xB2 };
    static unsigned char HLC_AUDIO[]	= { 0x02, 0x91, 0xE0 };

    switch(SI) {
    case 0x01:
	switch (SIAdd) {
	case 0x01: return HLC_PHONE;
	case 0x03: return HLC_PHONE;
	}
	return HLC_DEFAULT;
    case 0x02:
	switch (SIAdd) {
	case 0x01: return HLC_FAXG3;
	case 0x02: return HLC_FAXG3;
	}
	return HLC_DEFAULT;
    case 0x04: return HLC_FAXG4;
    case 0x09: return HLC_TELETEX;
    case 0x0A: return HLC_MIX;
    case 0x0F: return HLC_BTX;
    case 0x10: return HLC_AUDIO;
    }
    return HLC_DEFAULT;
}

extern _cstruct SCopy (_cstruct Dest, _cstruct Src, int maxlen);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void MapSI2BC (BYTE Service, BYTE ServiceAdd, BYTE *BC, BYTE *LLC, BYTE *HLC) {
    unsigned char *p;

    p = MapSItoBC (Service, ServiceAdd, 0);
    SCopy (BC, (_cstruct)p, 20);
    p = MapSItoLLC (Service, ServiceAdd);
    SCopy (LLC, (_cstruct)p, 20);
    p = MapSItoHLC (Service, ServiceAdd);
    SCopy (HLC, (_cstruct)p, 20);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BuildDateTimeInfoInd (BYTE *DSS1Date, BYTE *TR6Date) {
#   define NUM(x)      ((BYTE)(x - '0'))
    DSS1Date[0] = 5;
    DSS1Date[1] = (BYTE)(NUM(TR6Date[8])*10  + NUM(TR6Date[9]));
    DSS1Date[2] = (BYTE)(NUM(TR6Date[5])*10  + NUM(TR6Date[6]));
    DSS1Date[3] = (BYTE)(NUM(TR6Date[2])*10  + NUM(TR6Date[3]));
    DSS1Date[4] = (BYTE)(NUM(TR6Date[11])*10 + NUM(TR6Date[12]));
    DSS1Date[5] = (BYTE)(NUM(TR6Date[14])*10 + NUM(TR6Date[15]));
#   undef  NUM
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BuildDisplayInfoInd (BYTE *DSS1Display, BYTE *TR6Display) {
    DSS1Display[0] = (BYTE) min (32, TR6Display[1]);
    memcpy (DSS1Display + 1, TR6Display + 2, DSS1Display[0]);
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int  BuildProgressInfoInd (USHORT *DSS1MessageTyp, USHORT TR6MessageTyp) {
    switch (TR6MessageTyp) {
    case 0x01:  /*----- Alert -----*/
    case 0x02:  /*----- Call Sent -----*/
    case 0x0D:  /*----- Setup Ack -----*/
                /*----- Kodierung DSS1/1TR6 identisch -----*/
                *DSS1MessageTyp = TR6MessageTyp;
                return 1;
    default:    /*----- all other -----*/
                return 0;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void BuildChargingUnitsInfoInd (USHORT *ChargingUnits, BYTE *CIF) {
    USHORT  NoOfDigits = (USHORT)(CIF[1] - 1);
    BYTE    *p;
    USHORT  sum = 0;
    USHORT  mult = 1;
    int     i;

    p = CIF + 3;
    for (i = NoOfDigits-1; i >= 0; i--) {
        sum += (((USHORT)*(p + i) - 0x30) * mult);
        mult *= 10;
    }
    *ChargingUnits = sum;
}
