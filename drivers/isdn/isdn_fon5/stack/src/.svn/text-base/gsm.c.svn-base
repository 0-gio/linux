/*---------------------------------------------------------------------------*\

 * $Id: gsm.c 1.14 2006/02/16 18:00:26Z strevisany Exp $

 * $Log: gsm.c $
 * Revision 1.14  2006/02/16 18:00:26Z  strevisany
 * - CF fuer NT-Mode geht
 * Revision 1.13  2004/04/27 12:38:29Z  klinde
 * Änderungen für Linux-Umgebung
 * Revision 1.12  2000/07/10 14:22:48Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.11  2000/02/02 13:07:22Z  MPommerenke
 * - MaPom: änderungen wegen GSM:HSCSD
 * Revision 1.10  1999/09/10 14:12:01Z  HJOrtmann
 * - HJO/MaPom: Patchvalues wg. C4 pro Interface
 * Revision 1.9  1999/03/02 13:02:09  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.8  1999/01/06 13:17:05  HJOrtmann
 * - HJO/MaPom: jetzt richtig
 * Revision 1.7  1999/01/06 10:35:38  HJOrtmann
 * - HJO/MP: ISO3309 mit (nochmals) neuem CrC und m1..m3
 * Revision 1.6  1998/08/26 13:56:00  HJOrtmann
 * - HJO: wg. CAPIPort und NDISWAN auch 'M' zulassen
 * Revision 1.5  1998/04/02 11:32:51  HJOrtmann
 * - HJO: ab sofort KEINE automatische Erkennung ausgehender Rufe GSM
 *        (nur noch durch Anhängen von 'm' oder umkonfigurieren)
 * Revision 1.4  1997/03/14 14:48:42  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.3  1996/12/11 13:37:05  HJORTMANN
 * - HJO/MaPom: BC fr FaxG3 nicht „ndern
 * Revision 1.2  1996/10/28 16:20:00  HJORTMANN
 * - HJO/MAPOM: Integration GSM
 * Revision 1.1  1996/10/25 10:09:27  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/

#include "basetype.h"
#include "gsm.h"
#include "dconsts.h"
#include "patch.h"
#include "cap20_pr.h"
#include "lower.h"

#if defined(GSM)

#if !defined(T1) || defined(T1_T)

static char MobileTelefonTable[20][12] = {
	"0171",  "0172",  "0177",
	"00171", "00172", "00177",
	"90171", "90172", "90177",
	""
};


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int GSM_SwitchToPatchMobileMode(unsigned int Interface, unsigned int MobileMode) {
    if((*GET_PATCH_VALUE(Interface, PATCH_GSM_INDEX) == '1') && (MobileMode == ISO3309_MODE_OFF)) {
		return ISO3309_MODE_DEFAULT;
    }
    if(*GET_PATCH_VALUE(Interface, PATCH_GSM_INDEX) == '2') {
		return ISO3309_MODE_OFF;
    }
    if(*GET_PATCH_VALUE(Interface, PATCH_GSM_INDEX) == '3') {
        return ISO3309_MODE_PPP_CRC_HSCSD;
    }
    return MobileMode; /*--- return without change ---*/
}



/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int GSM_IsIncommingCallMobile(unsigned char BC[], unsigned char LLC[]) {
	switch(GSM_AnalyseBC_LLC(LLC)) {
        case CALL_TYPE__GSM9600:
            return ISO3309_MODE_DEFAULT;
        case CALL_TYPE__GSM38400:
            return ISO3309_MODE_PPP_CRC_HSCSD;
        case CALL_TYPE__NORMAL:
            break;
    }
    switch(GSM_AnalyseBC_LLC(BC)) {
        case CALL_TYPE__GSM9600:
            return ISO3309_MODE_DEFAULT;
        case CALL_TYPE__GSM38400:
            return ISO3309_MODE_PPP_CRC_HSCSD;
        case CALL_TYPE__NORMAL:
            break;
    }
	return ISO3309_MODE_OFF;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
extern void Fr_SetCrcType(unsigned int Mode);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int GSM_IsOutgoingCallMobile(unsigned int Controller, unsigned char *CalledPartyNumber) {
	int cnt;

	if (CalledPartyNumber[0] == 0) return FALSE;

    /*--- ein 'm' am Ende der Telefonnummer angehängt ---*/
	if ((CalledPartyNumber[CalledPartyNumber[0]] == 'm') ||
	    (CalledPartyNumber[CalledPartyNumber[0]] == 'M'))
	{
	    CalledPartyNumber[CalledPartyNumber[0]] = '\0';
	    CalledPartyNumber[0]--;
	    return ISO3309_MODE_DEFAULT;
	}

    /*--- ein 'm' und eine Ziffer [1-3] am Ende der Telefonnummer angehängt ---*/
    if(CalledPartyNumber[0] >= 2) {
        if ((CalledPartyNumber[CalledPartyNumber[0] - 1] == 'm') ||
            (CalledPartyNumber[CalledPartyNumber[0] - 1] == 'M'))
        {
            unsigned char Param;
            Param = CalledPartyNumber[CalledPartyNumber[0]]; /*--- hier steht die ziffer ---*/
            CalledPartyNumber[CalledPartyNumber[0] - 1] = '\0';
            CalledPartyNumber[0] -= 2;
            switch(Param) {
                case '1':
                    return ISO3309_MODE_NEW_CRC_LOW_BYTE_FIRST;
                case '2':
                    return ISO3309_MODE_NEW_CRC_HIGH_BYTE_FIRST;
                case '3':
                    return ISO3309_MODE_OLD_CRC_HIGH_BYTE_FIRST;
                case '4':
                    return ISO3309_MODE_PPP_CRC_HSCSD;
            }
	        return ISO3309_MODE_DEFAULT;
        }
    }

	if (*GET_PATCH_VALUE(Controller, PATCH_GSMTABLE_INDEX) == '1') {
		for (cnt = 0 ; MobileTelefonTable[cnt][0]; cnt++) {
		    if (strlen(MobileTelefonTable[cnt]) > CalledPartyNumber[0])
			continue;
		    if (!memcmp(MobileTelefonTable[cnt], (char *)&(CalledPartyNumber[2]), strlen(MobileTelefonTable[cnt]))) {
			return ISO3309_MODE_DEFAULT;
		    }
		}
	}

    return ISO3309_MODE_OFF;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char MobileV110BC[]       = { 0x06, 0x88, 0x90, 0x21, 0x48, 0x46, 0xBB };
static unsigned char MobileV110BC38400[]  = { 0x06, 0x88, 0x90, 0x21, 0x4D, 0x06, 0xBB };
#if defined (MODEM)
static unsigned char MobileModemBC[]      = { 0x07, 0x88, 0x90, 0x21, 0x48, 0x46, 0x3B, 0xDC };
#endif

unsigned char *GSM_GetMobileBC(int B1Proto, _cstruct BC, unsigned int Typ) {
    switch(B1Proto) {
	case CAP20_B1_HDLC64:
	case CAP20_B1_V110:
	case CAP20_B1_V110sync:
	case CAP20_B1_ISO3309:
	    return Typ == ISO3309_MODE_PPP_CRC_HSCSD ? MobileV110BC38400 : MobileV110BC;
	    break;
#	if defined (MODEM)
	case CAP20_B1_MODEM:
	    return MobileModemBC;
	    break;
#	endif
    }
    return BC;
}
#endif	/*----- !defined(T1) || defined(T1_T) -----*/

#if !defined(T1_B)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int GSM_AnalyseBC_LLC(unsigned char *ID) {
	int anz;
	if(!ID || !*ID)
		return CALL_TYPE__NORMAL; /*---- kein string zum analysieren also nicht Mobile ----*/

	if((anz = *ID) == 0) {
		return CALL_TYPE__NORMAL;
	}

	/*---- Octet 3 ----*/
	++ID;
	if(--anz < 0) {
		return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
	}
	if((*ID & 0x7F) != 0x08) {
		return CALL_TYPE__NORMAL; /*---- nur 0x88 zulassen ----*/
	}
	/*---- Octet 4 ----*/
	++ID;
	if(--anz < 0) {
		return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
	}
	if((*ID & 0x7F) != 0x10) {
		return CALL_TYPE__NORMAL; /*---- nur 0x90 zulassen ----*/
	}
	if(!(*ID & 0x80)) {
		/*---- Octet 4a ----*/
		++ID;
		if(--anz < 0) {
			return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
		}

		return CALL_TYPE__NORMAL;
	}
	/*---- Octet 5 ----*/
	++ID;
	if(--anz < 0) {
		return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
	}
	switch(*ID & 0x1F) {
		case 0x01:	/*---- V.110/X.30 ----*/
			break;
		case 0x02:	/*---- µ-law ----*/
		case 0x03:	/*---- A-law ----*/
		case 0x04:	/*---- 32kbit ADPCM ----*/
		case 0x05:	/*---- 7khz Audio ----*/
		case 0x06:	/*---- 386 khz Video ----*/
		case 0x07:	/*---- no standard rate adaption ----*/
		case 0x08:	/*---- V.120 ----*/
		case 0x09:	/*---- X.31 ----*/
		default:
			return CALL_TYPE__NORMAL;
	}
	if(!(*ID & 0x80)) {
		/*---- Octet 5a ----*/
		++ID;
		if(--anz < 0) {
			return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
		}
		if((*ID & 0x40) == 0) {
			return CALL_TYPE__NORMAL; /*---- wir woll nur asynchron ----*/
		}
		/*---- ID & 0x20: ist egal, (in-band negotiation) ----*/
		switch(*ID & 0x1F) {
			case 0x00: /*---- E-Bits, kann hier nicht geprüft werden, nehme OK an ----*/
			case 0x03: /*---- 2400 Baud ----*/
			case 0x05: /*---- 4800 Baud ----*/
				return CALL_TYPE__NORMAL; /*---- kommt vieleicht später mal in frage ----*/
			case 0x08: /*---- 9600 Baud ----*/
				break;
            case 0x0D: /*---- 38400 Baud, anhame HSCSD ----*/
                return CALL_TYPE__GSM38400; 
			case 0x01: /*---- 600 Baud ----*/
			case 0x02: /*---- 1200 Baud ----*/
			case 0x04: /*---- 3600 Baud ----*/
			case 0x06: /*---- 7200 Baud ----*/
			case 0x07: /*---- 8000 Baud ----*/
			case 0x09: /*---- 14400 Baud ----*/
			case 0x0A: /*---- 16000 Baud ----*/
			case 0x0B: /*---- 19200 Baud ----*/
			case 0x0C: /*---- 32000 Baud ----*/
			case 0x0E: /*---- 48000 Baud ----*/
			case 0x0F: /*---- 56000 Baud ----*/
			case 0x10: /*---- 64000 Baud ----*/
			default:
				return CALL_TYPE__NORMAL;
		}
		if(!(*ID & 0x80)) {
			/*---- Octet 5b ----*/
			++ID;
			if(--anz < 0) {
				return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
			}
			switch(*ID & 0x60) { /*---- intermidiat rate ----*/
				case 0x00: /*---- not used ----*/
				case 0x40: /*---- 16 kbits, full rate ----*/
				case 0x20: /*---- 8 kbits, half rate ----*/
					break;
				case 0x60: /*---- 32 kbits ----*/
					return CALL_TYPE__NORMAL;
			}
			/*---- ID & 0x10: network independed clock on Tx, egal ----*/
			/*---- ID & 0x08: network independed clock on Rx, egal ----*/
			/*---- ID & 0x04: flow controll on Tx, immer dabei ----*/
			/*---- ID & 0x02: flow controll on Rx, immer dabei ----*/
			/*---- ID & 0x01: nicht benutzt ----*/
			if(!(*ID & 0x80)) {
				/*---- Octet 5c ----*/
				++ID;
				if(--anz < 0) {
					return CALL_TYPE__NORMAL; /*---- keine Daten mehr  ----*/
				}
				switch(*ID & 0x60) { /*---- stop bits ----*/
					case 0x00: /*---- not used ----*/
					case 0x20: /*---- 1 Bit ----*/
						break;
					case 0x40: /*---- 1.5 Bits ----*/
					case 0x60: /*---- 2 Bits ----*/
						return CALL_TYPE__NORMAL;
				}
				switch(*ID & 0x18) { /*---- data bits ----*/
					case 0x00: /*---- not used ----*/
						break;
					case 0x08: /*---- 5 Bits ----*/
						return CALL_TYPE__NORMAL;
					case 0x10: /*---- 7 Bits ----*/
						return CALL_TYPE__NORMAL; /*---- könnte man noch einmal diskutieren ----*/ 
					case 0x18: /*---- 8 Bits ----*/
						break;
				}
				switch(*ID & 0x07) { /*---- parity ----*/
					case 0x00: /*---- odd ----*/
					case 0x02: /*---- even ----*/
						return CALL_TYPE__NORMAL;
					case 0x03: /*---- none ----*/
						break;
					case 0x04: /*---- forced to 0 ----*/
					case 0x05: /*---- forced to 1 ----*/
						return CALL_TYPE__NORMAL;
				}
				if(!(*ID & 0x80)) {
					/*---- Octet 5d ----*/
					++ID;
					if(--anz < 0) {
						return CALL_TYPE__GSM9600; /*---- keine Daten mehr, aber ok  ----*/
					}
					if((*ID & 0x40) == 0) {
						return CALL_TYPE__NORMAL; /*---- wir wollen nicht half duplex ----*/
					}
					switch(*ID & 0x3F) {
						case 0x11: /*---- V.21 ----*/
						case 0x12: /*---- V.22 ----*/
						case 0x13: /*---- V.22 bis ----*/
						case 0x14: /*---- V.23 ----*/
						case 0x15: /*---- V.26 ----*/
						case 0x16: /*---- V.26 bis ----*/
						case 0x17: /*---- V.26 ter ----*/
						case 0x18: /*---- V.27 ----*/
						case 0x19: /*---- V.27 bis ----*/
						case 0x1A: /*---- V.27 ter ----*/
						case 0x1B: /*---- V.29 ----*/
						case 0x1C: /*---- V.32 ----*/
						default:
							break;
					}
				} /*--- end of Octet 5c ---*/
			} /*--- end of Octet 5c ---*/
		} /*--- end of Octet 5b ---*/
	} /*--- end of Octet 5a ---*/
	return CALL_TYPE__GSM9600; /*---- weitere werten wir nicht aus ----*/
}
#endif	/*----- (T1_B) -----*/





#else  /*---- #if defined(GSM) ----*/
#if !defined(__linux__) 
static int		     GSM_NURWEGENDEMCOMPILER;
#endif/*--- #if !defined(__linux__) ---*/ 
#endif /*---- #if defined(GSM) ----*/
