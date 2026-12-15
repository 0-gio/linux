/*---------------------------------------------------------------------------*\

 * $Id: map_trns.c 1.37 2004/08/06 10:57:40Z MPlein Exp $

 * $Log: map_trns.c $
 * Revision 1.37  2004/08/06 10:57:40Z  MPlein
 * -MP: Plattform 64 Bit
 * Revision 1.36  2004/04/27 12:38:28Z  klinde
 * Änderungen für Linux-Umgebung
 * Revision 1.35  2000/07/10 14:22:52Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.34  2000/03/27 10:42:34Z  OStoyke
 * DFriedel/OStoyke: Linux-Anpassungen (Slash)
 * Revision 1.33  1999/09/07 14:09:07Z  MPommerenke
 * - MaPom: RTOS immer bei vorhandenem OS (transputer Nucleus)
 * Revision 1.32  1999/09/06 14:27:20Z  MPommerenke
 * - MaPom: defines für C4 in RTOS/C4 geändert
 * Revision 1.31  1999/06/04 10:21:07Z  HJOrtmann
 * - HJO/MaPom: C4 Anpassungen
 * Revision 1.30  1999/03/02 13:02:10  HJOrtmann
 * - HJO: verstärkte Compilerunabhängigkeit; Warnungen reduziert
 * Revision 1.29  1999/02/25 13:49:31  HJOrtmann
 * - HJO: warnings reduziert
 * Revision 1.28  1999/02/25 13:25:19  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.27  1998/09/28 10:38:20  HJOrtmann
 * - HJO: CAPI1.1 wählt in Zukunft mit 'unkown numbering plan'
 * Revision 1.26  1998/09/01 11:52:59  HJOrtmann
 * - HJO: ManufacturerReq ab sofort immer unter CAPI 1.1
 * Revision 1.25  1998/08/28 08:01:33  HJOrtmann
 * - HJO/MPlein: Festverbindungen für CAPI1.1 (nur PICO)
 * Revision 1.24  1997/12/19 11:41:28  HJOrtmann
 * - HJO: Compiler warnings reduziert
 * Revision 1.23  1997/03/14 14:48:50  HJORTMANN
 * - HJO: Besserer Sytaxcheck durch Umstellung auf INMOS Compiler
 *        (keine inhaltlichen Žnderungen)
 * Revision 1.22  1997/01/30 15:00:00  HJORTMANN
 * - HJO: Žnderung wg. unterschiedlicher Memorymodelle (first try)
 * Revision 1.21  1997/01/09 14:52:35  DFRIEDEL
 * - Diego: CA_MAP_ManuData11 cast um __far erg„nzt
 * Revision 1.20  1996/12/12 15:51:23  HJORTMANN
 * - HJO: CauseMapping 1Tr6-->DSS1 korrigiert
 * Revision 1.19  1996/12/12 15:30:53  HJORTMANN
 * - HJO: CauseMapping DSS1 --> 1TR6 berarbeitet nach 1TR67
 * Revision 1.18  1996/12/12 10:28:46  HJORTMANN
 * - HJO: Rejectwert bei CONNECT_RESP untersttzt
 * Revision 1.17  1996/11/15 17:09:31  DFRIEDEL
 * - Diego/Jochen: CallerAddress_11 korrigiert, ein Byte berschrieben
 * Revision 1.16  1996/10/31 10:46:59  HJORTMANN
 * - HJO: CallingPartyNumber nach 1TR67 modifizieren (fhrende 0-en)
 * Revision 1.15  1996/10/30 18:45:14  HJORTMANN
 * - HJO: T1 Anpassungen wg. 1TR6
 * Revision 1.14  1996/09/09 15:09:31  HJORTMANN
 *  -HJO: Warninglevel auch fr DEBUG Version
 * Revision 1.13  1996/09/09 10:48:44  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.12  1996/09/06 10:03:07  HJORTMANN
 * - HJO: MSN Behandlung wieder mal neu
 * Revision 1.11  1996/08/07 16:20:45  DFRIEDEL
 * - Diego: Fr SELECT_B_PROTOCOL_CONF mssen PLCI/NCCI in c11 vorbelegt
 *          werden, damit gltige Werte geliefert werden
 * Revision 1.10  1996/07/23 11:36:17  HJORTMANN
 * - HJO: Cause Mapping (wg. 1TR6) immer zur Verfgung stellen
 * Revision 1.9  1996/07/23 10:09:01  HJORTMANN
 * - KL/HJO: CAPI20_ONLY erm”glicht
 * Revision 1.8  1996/05/28 17:41:43  HJORTMANN
 * - HJO: 56kBit Problematik incomming/outgoing auf CIP 8 / V110sync abbilden
 * Revision 1.7  1996/05/28 11:05:30  HJORTMANN
 * - HJO: Synchronisation nach Absturz Netzwerk...
 * Revision 1.8  1996/05/24 16:10:13  HJORTMANN
 * - HJO: erster Versuch: mappen von D3Trace Anforderung fr Stocki
 * Revision 1.7  1996/05/23 13:37:23  HJORTMANN
 * - HJO: DDI fr CAPI 1.1 Anwendungen
 * Revision 1.6  1996/05/10 08:54:48  HJORTMANN
 * -HJO: NT1 Flag in Infomask bercksichtigen
 * Revision 1.5  1996/04/15 14:19:41  Diego
 * - Diego, HJO: C2.0 0x3304 -> 0x3400
 * Revision 1.4  1996/04/15 11:26:14  Diego
 * - Diego, HJO: MSN-match bercksichtigt alle Eintr„ge
 * Revision 1.3  1996/04/02 19:58:43  Diego
 * - Diego: Info-Cause mit 0x34xx
 * Revision 1.2  1996/03/14 14:16:14  Diego
 * - Diego: Anpassung an Medium Memory Model durch Bercksichtigung von __far
 *          und Aufruf der entsprechenden _fxxx Funktionen
 * Revision 1.1  1996/03/08 16:21:59  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*\
    šbersetzt CAPI 2.0 Parameter in CAPI 1.1 Parameter und umgekehrt.
    Alle Struct-Parameter bekommen mit malloc einen eigenen Speicherbereich
    zugewiesen sofern sie ungleich NULL sind. D.h. nach senden der CAPI-
    Message mssen die Datenbereiche mit free freigegeben werden.
\*--------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

#include "basetype.h"

#if defined(RTOS)
#  define USE_SPRINTF
#endif

#include "utils/lower.h"
#include "capi20.h"
#include "cap20.h"
#include "map_trns.h"
#include "map_adap.h"
#include "bconsts.h"

/*---------------------------------------------------------------------------*\
 * Causes 113..126 in Maptabelle fr special purpose mapping (kein 1TR67!)
\*---------------------------------------------------------------------------*/
static BYTE CAUSE_TO_1TR6[128] = {
    /*0    1    2    3    4    5    6    7    8    9   10   11   12   13   14   15*/
    0x00,0xB5,0xB5,0xB5,0x00,0x00,0x8A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0xBB,0xBA,0xBA,0x00,0xBE,0xB8,0x00,0x00,0x00,0xBE,0xB9,0xB5,0x90,0x00,0x00,
    0x00,0x00,0xBB,0x00,0x00,0x00,0xD9,0x00,0x00,0xB9,0xD9,0x00,0x8A,0x00,0x00,0xF1,
    0x00,0x00,0x91,0x00,0x00,0xA0,0x00,0xA4,0x00,0x83,0xD9,0x00,0x00,0x00,0x00,0xB5,
    0x00,0x83,0x00,0x00,0x00,0x90,0x83,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x83,
    0x00,0x81,0x00,0x87,0x88,0xF0,0x87,0xA2,0xBA,0x00,0x00,0xB5,0x00,0x00,0x00,0xF0,
    0xF0,0xF0,0x00,0xF0,0xF0,0x00,0xF0,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF0,
    0x00,0xE0,0xE4,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xB5
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE CAUSE_TO_DSS1[128] = {
    /*0    1    2    3    4    5    6    7    8    9   10   11   12   13   14   15*/
    0x9F,0x9F,0x9F,0xC1,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,
    0xC5,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,
    0x9F,0xA2,0xD8,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0xBF,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,
    0x9F,0x9F,0x9F,0x9F,0x9F,0x83,0x9F,0x9F,0x96,0x9B,0x92,0x91,0x9F,0x83,0x95,0x9F,
    0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,
    0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0xA2,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,
    0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,
    0x9F,0xEF,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F,0x9F
};

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_MAP_CauseTo1TR6 (int ETScause) {
    return CAUSE_TO_1TR6[ETScause & 0x7F];
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
int CA_MAP_CauseToDSS1 (int TR6cause) {
    return CAUSE_TO_DSS1[TR6cause & 0x7F];
}

#if !defined(T1) || defined(T1_T)
#if !defined (CAPI20_ONLY)
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static BYTE _CalledPartyNumberHeader[]	= { '[','C','d','P','N','=',0x80,']'};
static BYTE _CallingPartyNumberHeader[] = { '[','C','g','P','N','=',0x01, 0x80, ']'};

#define     CalledPartyNumberHeader	(&_CalledPartyNumberHeader[6])
#define     CallingPartyNumberHeader	(&_CallingPartyNumberHeader[6])
#undef	    isdigit
#define     isdigit(x)			(((x) >= '0') && ((x) <= '9'))
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned long Controller_20(unsigned char Controller_11) {
    return (unsigned long) (int)(((int)Controller_11 >> 1) + 1);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *BChannelinfo_20(unsigned char BChannel_11) {
    unsigned char  *BInfo;

    BInfo = (unsigned char *)CA_MALLOC(3);
    assert (BInfo != NULL);
    if (BInfo == NULL) {
	return NULL;
    }
    BInfo[0] = 2;
    * ((_cword *)(&BInfo[1])) = (_cword) ((BChannel_11 & 0x03) ? 0 : 2);
    return BInfo;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned long InfoMask_20(unsigned long InfoMask_11) {
    unsigned long IMask;

    IMask = InfoMask_11 & 0x0000000E;
    if (InfoMask_11 & 0x01) IMask |= 0x40;
    if (InfoMask_11 & 0x10) IMask |= 0x01;
    if (InfoMask_11 & 0x40) IMask |= 0x80;
    return IMask;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short CIPValue_20(unsigned char OutgoingService_11,
				  unsigned char OutgoingServiceAdd_11) {

    static const unsigned char CIP[17][5] = { 0, 0, 0, 0, 0, /*0*/
					     16,16, 4,26,16, /*1*/
					     17,17,17, 4, 4, /*2*/
					      2, 2, 2, 2, 2, /*3*/
					     18,18,18,18,18, /*4*/
					      2, 2, 2, 2, 2, /*5*/
					      0, 0, 0, 0, 0, /*6*/
					      2, 2, 2, 2, 2, /*7*/
					      2, 2, 2, 2, 2, /*8*/
					     21,21,21,21,21, /*9*/
					     19,19,19,19,19, /*10*/
					      0, 0, 0, 0, 0, /*11*/
					      0, 0, 0, 0, 0, /*12*/
					      0, 0, 0, 0, 0, /*13*/
					      0, 0, 0, 0, 0, /*14*/
					     22,22,22,22,22, /*15*/
					     27,27,27,28,27};/*16*/

					  /*  0  1  2  3  4  */
    if (OutgoingService_11 > 16)
	OutgoingService_11 = 0;
    if (OutgoingServiceAdd_11 > 4)
	OutgoingServiceAdd_11 = 0;

    return (unsigned short)CIP[OutgoingService_11][OutgoingServiceAdd_11];
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *CallingPartyNumber_20(unsigned char SourceEAZ_11) {
    unsigned char *cpn;
    unsigned char *cpn1;

    if ( ! isdigit(SourceEAZ_11)) return NULL;

    SourceEAZ_11 -= '0';
    if (MSNTable[SourceEAZ_11][0] != 0) {  /*----- MSN eingetragen -----*/
        cpn = (unsigned char *)CA_MALLOC(MSNTable[SourceEAZ_11][0] + 3);
        assert (cpn != NULL);
	if (cpn == NULL) {
	    return NULL;
	}
	cpn1 = cpn;
	if (CallingPartyNumberHeader[0] & 0x80) {
	    *cpn++ = (unsigned char)(MSNTable[SourceEAZ_11][0] + 1);
	    *cpn++ = CallingPartyNumberHeader[0];
	}
	else {
	    *cpn++ = (unsigned char)(MSNTable[SourceEAZ_11][0] + 2);
	    *cpn++ = CallingPartyNumberHeader[0];
	    *cpn++ = CallingPartyNumberHeader[1];
	}
	memcpy (cpn, &MSNTable[SourceEAZ_11][1], MSNTable[SourceEAZ_11][0]);
	return cpn1;
    }
    return NULL;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *CalledPartyNumber_20(unsigned char __far *DestinationAddress_11) {
    unsigned char *cpn;

    if (DestinationAddress_11 == NULL) return NULL;
    if (DestinationAddress_11[0] <= 1) return NULL;

    cpn = (unsigned char *)CA_MALLOC(DestinationAddress_11[0] + 1);
    assert (cpn != NULL);
    if (cpn == NULL) {
	return NULL;
    }
    _fmemcpy(cpn, DestinationAddress_11, DestinationAddress_11[0] + 1);
    cpn[1] = *CalledPartyNumberHeader;
    return cpn;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned long PLCI_20(unsigned short PLCI11) {
    unsigned short PLCI20;

    PLCI20 = (unsigned short) (PLCI11 & 0x01 ? 0x80 : 0);
    PLCI11 >>= 1;
    PLCI20 |= ((PLCI11 & 0x00000003) + 1);
    PLCI11 <<= 6;
    PLCI20 |= PLCI11 & 0x00003F00;
    return PLCI20;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned long NCCI_20(unsigned short NCCI_11) {
    unsigned long NCCI11;
    unsigned long NCCI20;

    NCCI11 = NCCI_11;   /*----- Long Variable zuweisen wegen Bitshiften -----*/

    NCCI20 = NCCI11 & 0x01 ? 0x80 : 0;
    NCCI11 >>= 1;
    NCCI20 |= ((NCCI11 & 0x00000003) + 1);
    NCCI11 <<= 6;
    NCCI20 |= NCCI11 & 0x00003F00;
    NCCI11 <<= 2;
    NCCI20 |= NCCI11 & 0x007F0000;

    return NCCI20;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned long CIPMask_20(unsigned short ServicedSIMask_11) {
    static const unsigned long BitArray[16] = {0x18000000, 0x04010232,
					       0x00020010, 0x00000104,
					       0x000C0000, 0x00000104,
					       0x00000000, 0x00000104,
					       0x00000104, 0x00300000,
					       0x00080000, 0x00000000,
					       0x00000000, 0x00000000,
					       0x00000000, 0x00400000};
    int x;
    unsigned long CMask;
    unsigned short Bit;

    if ((ServicedSIMask_11 == 0xFFFF) || (ServicedSIMask_11 == 0xE7BF))
	return 0x1FFF03FF; /*----- Alle Dienste annehmen -----*/

    CMask = 0;
    Bit = 1;
    for (x=0; x<16; x++) {
	if (ServicedSIMask_11 & Bit)
	    CMask |= BitArray[x];
	Bit <<= 1;
    }
    return CMask;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *Useruserdata_20(unsigned char __far *UserData_11) {
    unsigned char *Data;

    if (UserData_11 == NULL) return NULL;
    if (UserData_11[0] <= 0) return NULL;

    Data = (unsigned char *)CA_MALLOC(UserData_11[0] + 2);
    assert (Data != NULL);
    if (Data == NULL) {
	return NULL;
    }
    Data[0] = (unsigned char)(UserData_11[0] + 1);
    Data[1] = 0x00;  /*----- Protocol discriminator: User-specific protocol -----*/
    _fmemcpy(&Data[2], &UserData_11[1], UserData_11[0]);
    return Data;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short B1protocol_20(unsigned char B2protocol_11) {
    static const unsigned char B1Prot[11] = { 0, 0, 0, 1, 0, 0, 4, 0, 2, 3, 3 };
				      /*----- 0  1  2  3  4  5	6  7  8  9 10 -----*/
    if (B2protocol_11 > 10)
	return 0;

    return B1Prot[B2protocol_11];
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short B2protocol_20(unsigned char B2protocol_11) {
    static const unsigned char B2Prot[11] = { 0, 0, 1, 1, 2, 0, 4, 3, 1, 2, 0 };
				      /*----- 0  1  2  3  4  5	6  7  8  9 10 -----*/
    if (B2protocol_11 > 10)
	return 0;

    return B2Prot[B2protocol_11];
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short B3protocol_20(unsigned char B3protocol_11) {
    static const unsigned char B3Prot[6] = { 0, 1, 2, 1, 0, 4 };

    if (B3protocol_11 > 5)
	return 0;

    return B3Prot[B3protocol_11];
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *B1configuration_20(unsigned short B1protocol_20,
                                         unsigned char __far *DLPD_11,
                                         unsigned char __far *NCPD_11) {

    static const unsigned short UserRate[16] = { 1200, 1200, 1200, 2400,
						 4800, 9600,14400,19200,
						48000,56000,56000,    0,
						    0,	  0,	0,56000};

    static const unsigned short FaxRate[6] = {14400, 2400, 4800,
					       7200, 9600,14400};

    static const unsigned char *Preset1 = (unsigned char *)"\x08\x00\x4B\x08\x00\x00\x00\x00\x00";
    unsigned char   *B1Conf;
    unsigned char    V110UserRate;


    switch (B1protocol_20) {

    case 2: /*----- V.110 asynchron -----*/
        B1Conf = (unsigned char *)CA_MALLOC(9);
        assert (B1Conf != NULL);
	if (B1Conf == NULL) {
	    return NULL;
	}
	if (DLPD_11 == NULL) { /*----- V.110 User-Rate nicht vorhanden -----*/
	    memcpy(B1Conf, Preset1, 9);
	    return B1Conf;  /*----- CAPI11 default senden -----*/
	}
	if (DLPD_11[0] < 7) { /*----- V.110 User-Rate nicht vorhanden -----*/
	    memcpy(B1Conf, Preset1, 9);
	    return B1Conf;  /*----- CAPI11 default senden -----*/
	}
	V110UserRate = DLPD_11[7];
	B1Conf[0] = 8;	 /*----- L„nge -----*/

	if ((V110UserRate & 0xC7) == 0x40)    /*----- adaptiv -----*/
	    *(unsigned short *)&B1Conf[1] = 0;
	else
	    *(unsigned short *)&B1Conf[1] = UserRate[V110UserRate & 0x07];

	if ((V110UserRate & 0x20) == 0)        /*----- Data Bits -----*/
	    *(unsigned short *)&B1Conf[3] = 8;
	else
	    *(unsigned short *)&B1Conf[3] = 7;

	*(unsigned short *)&B1Conf[7] = (unsigned short)((V110UserRate & 0x10) >> 4); /*----- Stop Bits -----*/
	*(unsigned short *)&B1Conf[5] = (unsigned short)((V110UserRate & 0x08) >> 2); /*----- Parity -----*/

	return B1Conf;

    case 3: /*----- V.110 synchron -----*/
	if (DLPD_11 == NULL)
	    return NULL;

	if (DLPD_11[0] < 7)
	    return NULL;

        B1Conf = (unsigned char *)CA_MALLOC(9);
        assert (B1Conf != NULL);
	if (B1Conf == NULL) {
	    return NULL;
	}
	V110UserRate = B1Conf[7];
	B1Conf[0] = 8;	 /*----- L„nge -----*/
	*(unsigned short *)&B1Conf[1] = UserRate[V110UserRate & 0x0F]; /*----- maximum bit rate -----*/

	return B1Conf;

    case 4: /*----- T.30 Fax group 3 -----*/
	if (NCPD_11 == NULL)
	    return NULL;

        if (NCPD_11[0] == 0)
	    return NULL;

        B1Conf = (unsigned char *)CA_MALLOC(9);
        assert (B1Conf != NULL);
	if (B1Conf == NULL) {
	    return NULL;
	}
	B1Conf[0] = 8;	 /*----- L„nge -----*/
	*(unsigned short *)&B1Conf[1] = FaxRate[NCPD_11[2]]; /*----- maximum bit rate -----*/
	*(unsigned short *)&B1Conf[3] = NCPD_11[4]; /*----- transmit level -----*/
	*(unsigned long  *)&B1Conf[5] = 0;  /*----- 4 Byte l”schen -----*/

	return B1Conf;
    }
    return NULL;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *B2configuration_20(unsigned short B2protocol_20,
                                         unsigned char __far *DLPD_11) {
    unsigned char *B2Conf;
    int     size;

    if (DLPD_11 == NULL) return NULL;
    if (DLPD_11[0] <= 0) return NULL;

    switch (B2protocol_20) {
    case 0: /*----- ISO 7776 (X.75 SLP) -----*/
    case 2: /*----- SDLC -----*/
    case 3: /*----- LAPD -----*/
	if (DLPD_11[0] < 7) size = 6;	/*----- falls Struktur nicht vollst„ndig -----*/
	else size = 1+1+1+1+1+DLPD_11[7]+1;
        B2Conf = (unsigned char *)CA_MALLOC(size);
        assert (B2Conf != NULL);
	if (B2Conf == NULL) {
	    return NULL;
	}
	B2Conf[0] = (unsigned char)(size - 1);	 /*----- L„nge -----*/
        _fmemcpy(&B2Conf[1], &DLPD_11[3], B2Conf[0]); /*----- DLPD_11 kopieren -----*/
	return B2Conf;
    }
    return NULL;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *B3configuration_20(unsigned short B3protocol_20,
                                         unsigned char __far *NCPD_11,
                                         unsigned short ApplID) {
    unsigned char *B3Conf;

    switch (B3protocol_20) {
    case 1: /*----- T.90NL -----*/
    case 2: /*----- ISO 8208 -----*/
    case 3: /*----- X.25 DCE -----*/
        B3Conf = (unsigned char *)CA_MALLOC(17);
        assert (B3Conf != NULL);
	if (B3Conf == NULL) {
	    return NULL;
	}
        B3Conf[0] = 16;   /*----- L„nge -----*/
        if ((NCPD_11 == NULL) || (NCPD_11[0] <= 0) ) {
            static unsigned short DefaultNCPD11[8]={0,0,1,1,0,0,8,2};
            memcpy(&B3Conf[1], DefaultNCPD11, 16);
        }
        else {
            /*----- nur 12 Bytes, da nur die ersten 6 Parameter kompatibel sind -----*/
            _fmemcpy (&B3Conf[1], &NCPD_11[1], min (NCPD_11[0], 12));
            /*----- modulo-mode -----*/
            if (NCPD_11[0] >= 13) {
                *(unsigned short *)&B3Conf[13] = (unsigned short)NCPD_11[13];
            }
        }
	*(unsigned short *)&B3Conf[15] = (unsigned short)min (7, CA_WINDOWSIZE(ApplID));
        assert (*(unsigned short *)&B3Conf[15] != 0);
	return B3Conf;
    case 4:/*----- T.30 Fax group 3 -----*/
        if (NCPD_11 == NULL) return NULL;
        if (NCPD_11[0] <= 0) return NULL;

        B3Conf = (unsigned char *)CA_MALLOC(NCPD_11[0] + 1);
        assert (B3Conf != NULL);
	if (B3Conf == NULL) {
	    return NULL;
	}
        _fmemcpy(B3Conf, NCPD_11, NCPD_11[0] + 1);  /*----- NCPD_11 kopieren -----*/
	B3Conf[2] = 0;	  /*----- max_speed wegpatchen (Byte 1+2 = resolution) -----*/
	B3Conf[4] = 0;	  /*----- xmit_level wegpatchen (Byte 3+4 = format) -----*/
	return B3Conf;	  /*----- Rest stimmt -----*/
    }
    return NULL;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_AssembleBProtocol_20(_cmsg *c20) {
    int plci;

    assert (c20 != NULL);
    plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
    c20->B1protocol	    = B1protocol_20(PLCIdata[plci].B2protocol_11);
    c20->B2protocol	    = B2protocol_20(PLCIdata[plci].B2protocol_11);
    c20->B3protocol	    = B3protocol_20(PLCIdata[plci].B3protocol_11);
    c20->B1configuration    = B1configuration_20(c20->B1protocol, PLCIdata[plci].DLPD_11, PLCIdata[plci].NCPD_11);
    c20->B2configuration    = B2configuration_20(c20->B2protocol, PLCIdata[plci].DLPD_11);
    c20->B3configuration    = B3configuration_20(c20->B3protocol, PLCIdata[plci].NCPD_11, c20->ApplId);


    /*----- 56kBit mappen -----*/
    if (PLCIdata[plci].Is56kBit) {
	if (c20->B1protocol== 0) {
	    c20->B1protocol = 3;
	}
    }

}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CA_MAP_NCPI_20(unsigned char __far *NCPI_11, int plci) {
    unsigned char   *NCPI_20;
    unsigned short   B3prot_20;

    if (NCPI_11 == NULL) return NULL;
    if (NCPI_11[0] <= 0) return NULL;

    assert((plci >= 0) && (plci < CAP_MAX_PLCI));

    B3prot_20 = B3protocol_20(PLCIdata[plci].B3protocol_11);

    switch (B3prot_20) {
    case 2: /*----- ISO 8208 -----*/
    case 3: /*----- X.25 DCE -----*/
        NCPI_20 = (unsigned char *)CA_MALLOC(NCPI_11[0] + 4);
        assert (NCPI_20 != NULL);
	if (NCPI_20 == NULL) {
	    return NULL;
	}
	/*----- NCPI_20 = 3 Null-Bytes + NCPI_11 -----*/
        *(long *)NCPI_20 = 0;           /*----- die ersten 4 Byte mit Null fllen -----*/
	NCPI_20[0] = (unsigned char)(NCPI_11[0] + 3); /*----- L„nge -----*/

        _fmemcpy(&NCPI_20[4], &NCPI_11[1], NCPI_11[0]);   /*----- NCPI_11 anh„ngen -----*/
	return NCPI_20;
    case 4: /*----- T.30 Fax group 3 -----*/
        NCPI_20 = (unsigned char *)CA_MALLOC(1+2+2+2+2+NCPI_11[5]+1);
        assert (NCPI_20 != NULL);
	if (NCPI_20 == NULL) {
	    return NULL;
	}
        NCPI_20[0] = (unsigned char)(2+2+2+2+NCPI_11[5]+1); /*- L„nge --*/
        *(unsigned short *)&NCPI_20[1] = NCPI_11[2];    /*-- rate --*/
        *(unsigned short *)&NCPI_20[3] = NCPI_11[1];    /*-- resolution --*/
        *(unsigned short *)&NCPI_20[5] = NCPI_11[3];    /*-- format --*/
        *(unsigned short *)&NCPI_20[7] = NCPI_11[4];    /*-- pages --*/
        _fmemcpy(&NCPI_20[9], &NCPI_11[5], NCPI_11[5] + 1);  /*-- receive id --*/
	return NCPI_20;
    }
    return NULL;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short Flags_20(unsigned short Flags_11) {

    return (unsigned short) (Flags_11 & 0x0007);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short Reject_20(unsigned char Reject_11) {
    /*----- fr CONNECT_RESP ok, fr CONNECT_B3_RESP nicht sch„dlich... -----*/
    switch (Reject_11 & ~0x80) {
    case 0:    return 0;
    case 0x58: return 1;
    case 0x3B: return 3;
    case 0x39: return 8;
    case 0x3E: return 7;
    }
    return 2;
}


/*##########################################################################*\
#####################					######################
#####################					######################
#####################					######################
\*##########################################################################*/


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void TranslateRequest_c11_to_c20(CAPI11data *c11, _cmsg *c20) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c11->Command) {
    case C11_CONNECT:
        c20->adr.adrController      = Controller_20(c11->Controller);
	c20->InfoMask		    = InfoMask_20(c11->InfoMask);
	c20->CIPValue		    = CIPValue_20(c11->OutgoingService, c11->OutgoingServiceAdd);
	c20->CallingPartyNumber     = CallingPartyNumber_20(c11->SourceEAZ);

	if (c11->DestinationAddress && 
	    _fmemcmp (c11->DestinationAddress, "\x08""FV:", 4) == 0)
	{
	    /*--- Mapping Festverbindung ---*/
	    int ch;
	    c20->BChannelinformation    = (unsigned char *)CA_MALLOC(36);
            assert (c20->BChannelinformation != NULL);
            if (c20->BChannelinformation != NULL) {
	        c20->BChannelinformation[0] = 35;
	        *((_cword *)(&c20->BChannelinformation[1])) = 3;
	        *((_cword *)(&c20->BChannelinformation[3]))
		    = (_cword)(c11->DestinationAddress[4] == '1' ? 1 : 0);
	        /*--- D Channel immer ---*/
	        c20->BChannelinformation[5] = 0xff;
	        for (ch = 0; ch < B_MAXCHANNEL; ch++) {
                    c20->BChannelinformation[6 + ch]
                        = (BYTE) (( c11->DestinationAddress[5 + (ch >> 3)]
                            & (1 << (7 - (ch & 0x07)))
                          ) ? 0xff : 0x00);
	        }
	    }
	}
	else 
	{
	    c20->BChannelinformation    = BChannelinfo_20(c11->BChannel);
	    c20->CalledPartyNumber	= CalledPartyNumber_20(c11->DestinationAddress);
	}
	break;
    case C11_CONNECT_INFO:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	c20->CalledPartyNumber	    = CalledPartyNumber_20(c11->DestinationAddress);
	break;
    case C11_DISCONNECT:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	break;
    case C11_LISTEN:
        c20->adr.adrController      = Controller_20(c11->Controller);
	c20->InfoMask		    = InfoMask_20(c11->InfoMask);
	c20->CIPmask		    = CIPMask_20(c11->ServicedSIMask);
	break;
    case C11_GET_PARAMS:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
        /*----- keine Umsetzungen, da Nachricht lokal beantwortet wird -----*/
	break;
    case C11_INFO:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	c20->InfoMask		    = InfoMask_20(c11->InfoMask);
	break;
    case C11_DATA:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	c20->Useruserdata	    = Useruserdata_20(c11->UserData);
	break;
    case C11_SELECT_B2_PROTOCOL:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	break;
    case C11_SELECT_B3_PROTOCOL:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	break;
    case C11_LISTEN_B3:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	break;
    case C11_CONNECT_B3: {
	int	plci;

        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
        plci = CA_MAP_GetPLCI(c20->adr.adrPLCI);
	assert (plci != -1);
        c20->NCPI                   = CA_MAP_NCPI_20(c11->NCPI, plci);
	break;
    }
    case C11_DISCONNECT_B3: {
	int ncci;
	int plci;

        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
        ncci = CA_MAP_GetNCCI(c20->adr.adrNCCI);
        if (ncci != -1) {
            plci = CA_MAP_GetPLCI(NCCIdata[ncci].pPLCIstruct->PLCI_20);
	    if (plci != -1) {
		c20->NCPI	    = CA_MAP_NCPI_20(c11->NCPI, plci);
	    }
        }
	break;
    }
    case C11_GET_B3_PARAMS:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
	break;
    case C11_DATA_B3:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
	c20->DataLength 	    = c11->DataLength;
	c20->Data		    = (_cdword)c11->Data;
	c20->DataHandle 	    = c11->Number;
	c20->Flags		    = Flags_20(c11->Flags);
	break;
    case C11_RESET_B3:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
	break;
    case C11_MANUFACTURER:
        c20->adr.adrController      = Controller_20(c11->Controller);
	break;
    default:
        assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void TranslateResponse_c11_to_c20(CAPI11data *c11, _cmsg *c20) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c11->Command) {
    case C11_CONNECT:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	c20->Reject		    = Reject_20(c11->Reject);
	break;
    case C11_CONNECT_ACTIVE:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
	break;
    case C11_DISCONNECT:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
        break;
    case C11_INFO:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
        break;
    case C11_DATA:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
        break;
    case C11_CONNECT_B3: {
	int ncci;
	int plci;

        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
        ncci = CA_MAP_GetNCCI(c20->adr.adrNCCI);
	assert (ncci != -1);
        plci = CA_MAP_GetPLCI(NCCIdata[ncci].pPLCIstruct->PLCI_20);
	assert (plci != -1);
	c20->Reject		    = Reject_20(c11->Reject);
        c20->NCPI                   = CA_MAP_NCPI_20(c11->NCPI, plci);
	break;
    }
    case C11_CONNECT_B3_ACTIVE:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
        break;
    case C11_DISCONNECT_B3:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
        break;
    case C11_DATA_B3:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
	c20->DataHandle 	    = c11->Number;
	break;
    case C11_RESET_B3:
        c20->adr.adrNCCI            = NCCI_20(c11->MAP_NCCI);
        break;
    case C11_HANDSET:
        c20->adr.adrPLCI            = PLCI_20(c11->MAP_PLCI);
        break;
    case C11_MANUFACTURER:
        c20->adr.adrController      = Controller_20(c11->Controller);
	break;
    default:
        assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_Translate_c11_to_c20(CAPI11data *c11, _cmsg *c20) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    c20->ApplId        = c11->ApplID;
    c20->Messagenumber = c11->Messagenumber;

    switch (c11->Subcommand) {
    case C11_REQUEST:
	TranslateRequest_c11_to_c20(c11, c20);
	break;
    case C11_RESPONSE:
	TranslateResponse_c11_to_c20(c11, c20);
	break;
    default:
        assert (1 == 0);
    }
}



/*##########################################################################*\
#####################					######################
#####################	 Umwandlung von 2.0 nach 1.1	######################
#####################					######################
\*##########################################################################*/



/*--------------------------------------------------------------------------*\
    1.1 Controllernummern: 0, 2, 4, 6
    2.0 Controllernummern: 1, 2, 3, 4
\*--------------------------------------------------------------------------*/
unsigned char CA_MAP_Controller_11(unsigned long Controller_20) {
    return (unsigned char)((Controller_20 - 1) << 1);
}

/*--------------------------------------------------------------------------*\
    CAPI 2.0 Useruserdata Element aus Additional Information wird
    (noch) NICHT umgesetzt in CAPI 1.1 UserData in DATA_IND
\*--------------------------------------------------------------------------*/
#if 0
static unsigned char __far *UserData_11(unsigned char __far *Useruserdata_20) {
    unsigned char __far *Data;

    if (Useruserdata_20 == NULL) return NULL;
    if (Useruserdata_20[0] <= 0) return NULL;

    Data = (unsigned char __far *)CA_MALLOC(Useruserdata_20[0]);
    assert (Data != NULL);
    if (Data == NULL) {
	return NULL;
    }
    Data[0] = (unsigned char)(Useruserdata_20[0] - 1);	-----*/L„nge
    memcpy(&Data[1], &Useruserdata_20[2], Useruserdata_20[0] - 1);
    return Data;
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short PLCI_11(unsigned long PLCI_20) {
    unsigned short PLCI11;
    PLCI11 = (unsigned short)((((PLCI_20 - 1) & 0x00000003)) << 1);
    if (PLCI_20 & 0x80) PLCI11 |= 0x01;
    PLCI_20 >>= 5;
    PLCI11 |= (unsigned short)(PLCI_20 & 0x000001F8);        /*----- 6 Bit PLCI -----*/
    return PLCI11;
}

/*--------------------------------------------------------------------------*\
 * auch vom IRQ aufgerufen
\*--------------------------------------------------------------------------*/
unsigned short CA_MAP_NCCI_11(unsigned long NCCI_20) {
    unsigned short NCCI11;
    NCCI11 = (unsigned short)((((NCCI_20 - 1) & 0x00000003)) << 1);
    if (NCCI_20 & 0x80) NCCI11 |= 0x01;
    NCCI_20 >>= 5;
    NCCI11 |= (unsigned short)(NCCI_20 & 0x000001F8);        /*----- 6 Bit PLCI -----*/
    NCCI_20 >>= 2;
    NCCI11 |= (unsigned short)(NCCI_20 & 0x0000FE00);	     /*----- 7 Bit NCCI -----*/
    return NCCI11;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char RequestedService_11(unsigned short CIPValue_20) {

    static const unsigned char SI[32] = { 7, 1, 7, 7, 1, 1, 7, 7,  /*0-7*/
					  7, 1, 0, 0, 0, 0, 0, 0,  /*8-15*/
					  1, 2, 4,10, 9, 9,15, 7,  /*16-23*/
					  7, 7, 1,16,16, 0, 0, 0}; /*24-31*/

    assert ((CIPValue_20 >=0) && (CIPValue_20 <= 31));
    return SI[CIPValue_20];
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char RequestedServiceAdd_11(unsigned short CIPValue_20) {

    static const unsigned char SI[32] = { 0, 0, 0, 0, 2, 3, 0, 0,  /*0-7*/
					  0, 3, 0, 0, 0, 0, 0, 0,  /*8-15*/
					  1, 2, 0, 0, 9, 0, 0, 0,  /*16-23*/
					  0, 0, 3, 2, 3, 0, 0, 0}; /*24-31*/

    assert ((CIPValue_20 >=0) && (CIPValue_20 <= 31));
    return SI[CIPValue_20];
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char RequestedEAZ_11(unsigned char __far *CalledPartyNumber_20) {
    unsigned    max, x, len, act;
    const char  *p1;
    const char  __far *p2;

    if (CalledPartyNumber_20 == NULL) return '0';
    if (CalledPartyNumber_20[0] < 2) return '0';

    for (x = 1, max = 0, act = 0; x < 10; x++) {
        if (MSNTable[x][0] > 0) {
            p1 = &MSNTable[x][MSNTable[x][0]];
	    p2 = (const char __far *)CalledPartyNumber_20 + CalledPartyNumber_20[0];
            /*----- Vergleich vom Ende her -----*/
            for (len = 0; *p1 == *p2; p1--, p2--, len++) {
                if (p1 <= &MSNTable[x][0]) break;
		if (p2 <= (const char __far *)CalledPartyNumber_20+1) break;
            }
	    if ( (p1 <= &MSNTable[x][0]) || (p2 <= (const char __far *)CalledPartyNumber_20+1) ) {
		/*----- Rufnummer hat gematched, also: -----*/
		if (len > max) {
		    /*----- besserer match, merken! -----*/
		    max = len;
		    act = x;
		}
            }
        }
    }
    return (char)(act + '0');
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *CallerAddress_11(unsigned char __far *CallingPartyNumber_20) {
    unsigned char *ca;
    unsigned char *dest;

    if (CallingPartyNumber_20 == NULL) return NULL;
    if (CallingPartyNumber_20[0] <= 1) return NULL;

    ca = (unsigned char *)CA_MALLOC(CallingPartyNumber_20[0] + 2);
    assert (ca != NULL);
    if (ca == NULL) {
	return NULL;
    }
    ca[0] = (unsigned char)(CallingPartyNumber_20[0] - 1);
    ca[1] = (BYTE)(CallingPartyNumber_20[1] & 0x70);
    dest = &ca[2];
    switch (ca[1]) {
    case 0x10:	/*----- international number, add '00' -----*/
	ca[0]++;
	*dest++ = '0';
	/*----- kein break -----*/
    case 0x20:	/*----- national number, add '0' -----*/
	ca[0]++;
	*dest++ = '0';
	break;
    }
    ca[1] |= 0x81;
    _fmemcpy(dest, &CallingPartyNumber_20[3], CallingPartyNumber_20[0] - 2);
    return ca;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *ConnectedAddress_11(unsigned char __far *ConnectedNumber_20) {
    unsigned char *ca;

    if (ConnectedNumber_20 == NULL) return NULL;
    if (ConnectedNumber_20[0] <= 1) return NULL;

    ca = (unsigned char *)CA_MALLOC(ConnectedNumber_20[0]);
    assert (ca != NULL);
    if (ca == NULL) {
	return NULL;
    }
    ca[0] = (unsigned char)(ConnectedNumber_20[0] - 1); /*----- L„nge -----*/
    ca[1] = 0x81;
    _fmemcpy(&ca[2], &ConnectedNumber_20[3], ConnectedNumber_20[0] - 2);
    return ca;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *CalledAddress_11(unsigned char __far *ConnectedNumber_20) {
    unsigned char *ca;

    if (ConnectedNumber_20 == NULL) return NULL;
    if (ConnectedNumber_20[0] <= 1) return NULL;

    ca = (unsigned char *)CA_MALLOC(ConnectedNumber_20[0]+1);
    assert (ca != NULL);
    if (ca == NULL) {
	return NULL;
    }

    _fmemcpy(ca, ConnectedNumber_20, ConnectedNumber_20[0]+1);
    ca[1] = 0x81;

    return ca;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CA_MAP_NCPI_11(unsigned char __far *NCPI_20, int plci) {
    unsigned char  *NCPI_11;
    unsigned short  B3prot_20;

    if (NCPI_20 == NULL) return NULL;
    if (NCPI_20[0] <= 0) return NULL;

    assert(plci != -1);
    if (plci == -1) return NULL;

    B3prot_20 = B3protocol_20(PLCIdata[plci].B3protocol_11);

    switch (B3prot_20) {
    case 2: /*----- ISO 8208 -----*/
    case 3: /*----- X.25 DCE -----*/
        NCPI_11 = (unsigned char *)CA_MALLOC(NCPI_20[0] - 2);
        assert (NCPI_11 != NULL);
	if (NCPI_11 == NULL) {
	    return NULL;
	}
	NCPI_11[0] = (unsigned char)(NCPI_20[0] - 3); /*----- L„nge -----*/
        _fmemcpy(&NCPI_11[1], &NCPI_20[4], NCPI_20[0] - 3);
	return NCPI_11;

    case 4: /*----- T.30 Fax group 3 -----*/
        NCPI_11 = (unsigned char *)CA_MALLOC(5 + NCPI_20[9] + 1 + 1);
        assert (NCPI_11 != NULL);
	if (NCPI_11 == NULL) {
	    return NULL;
	}
	NCPI_11[0] = (unsigned char)(4 + NCPI_20[9] + 1 + 1); /*----- L„nge -----*/
	NCPI_11[1] = NCPI_20[3];    /*----- resolution -----*/
        switch (*((unsigned short __far *)&NCPI_20[1])) {  /*----- speed -----*/
        case 2400: NCPI_11[2] = 1; break;
        case 4800: NCPI_11[2] = 2; break;
        case 7200: NCPI_11[2] = 3; break;
        case 9600: NCPI_11[2] = 4; break;
        case 14400:NCPI_11[2] = 5; break;
        default:   NCPI_11[2] = 0; break;
        }
	NCPI_11[3] = NCPI_20[5];    /*----- format -----*/
	NCPI_11[4] = NCPI_20[7];    /*----- pages -----*/
        _fmemcpy(&NCPI_11[5], &NCPI_20[9], NCPI_20[9] + 1);/*---- receive id -----*/
	NCPI_11[5 + NCPI_20[9] + 1] = 0;		/*----- bad_pages -----*/
	return NCPI_11;
    }
    return NULL;
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned short Flags_11(unsigned short Flags_20) {

    return (unsigned short) (Flags_20 & 0x0007);
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned short CA_MAP_Info_11(int Info_20, int Adr)
{
    switch (Info_20) {
    case 0x0000: return 0x0000;   /* ok */
    case 0x0001: return 0x0000;   /* NCPI not supported by current protocol, NCPI ignored */
    case 0x0002: return 0x0000;   /* Flags not supported by current protocol, flags ignored */
    case 0x0003: return 0x0000;   /* Alert already sent by another application */

/*-- error information concerning resource / coding problems -----*/
    case 0x2001:                  /* Message not supported in current state */
    case 0x2002:                  /* Illegal Controller / PLCI / NCCI */
		 return (unsigned short) (0x2001 + Adr);
    case 0x2003: return 0x320E;   /* Out of PLCI */
    case 0x2004: return 0x320F;   /* Out of NCCI */
    case 0x2005: return 0x3201;   /* Out of LISTEN */
    case 0x2006: return 0x3201;   /* Out of FAX resources (protocol T.30) */
    case 0x2007: return 0x3201;   /* Illegal message parameter coding */

/*-- error information concerning requested services  -----*/
    case 0x3001: return 0x3206;   /* B1 protocol not supported */
    case 0x3002: return 0x3206;   /* B2 protocol not supported */
    case 0x3003: return 0x3208;   /* B3 protocol not supported */
    case 0x3004: return 0x3206;   /* B1 protocol parameter not supported */
    case 0x3005: return 0x3206;   /* B2 protocol parameter not supported */
    case 0x3006: return 0x3208;   /* B3 protocol parameter not supported */
    case 0x3007: return 0x3208;   /* B protocol combination not supported */
    case 0x3008: return 0x320C;   /* NCPI not supported */
    case 0x3009: return 0x3201;   /* CIP Value unknown */
    case 0x300A: return 0x310A;   /* Flags not supported (reserved bits) */
    case 0x300B: return 0x3201;   /* Facility not supported */
    case 0x300C: return 0x320D;   /* Data length not supported by current protocol */
    case 0x300D: return 0x3201;   /* Reset procedure not supported by current protocol */

/*-- informations about the clearing of a physical connection -----*/
    case 0x3301: return 0x3301;   /* Protocol error layer 1 (broken line or B-channel removed by signalling protocol) */
    case 0x3302: return 0x3302;   /* Protocol error layer 2 */
    case 0x3303: return 0x3303;   /* Protocol error layer 3 */
    case 0x3304: return 0x3400;   /* Another application got that call */
/*-- T.30 specific reasons -----*/
    case 0x3311: return 0x4001;   /* Connecting not successful (remote station is no FAX G3 machine) */
    case 0x3312: return 0x4004;   /* Connecting not successful (training error) */
    case 0x3313: return 0x400b;   /* Disconnected before transfer (remote station does not support transfer mode, e.g. resolution) */
    case 0x3314: return 0x4009;   /* Disconnected during transfer (remote abort) */
    case 0x3315: return 0x4008;   /* Disconnected during transfer (remote procedure error, e.g. unsuccessful repetition of T.30 commands) */
    case 0x3316: return 0x4005;   /* Disconnected during transfer (local tx data underrun) */
    case 0x3317: return 0x4004;   /* Disconnected during transfer (local rx data overflow) */
    case 0x3318: return 0x4007;   /* Disconnected during transfer (local abort) */
    case 0x3319: return 0x4006;   /* Illegal parameter coding (e.g. SFF coding error) */
    }
    if ((Info_20 & 0xFF00) != 0x3400) return 0x3201;  /* unknown */
    return (unsigned short) (0x3400 | CA_MAP_CauseTo1TR6(Info_20));
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned char *CA_MAP_ManuData_11(unsigned char __far *ManuData_20) {
    unsigned char *ManuData_11;
    int len = (ManuData_20[0] == 0xff) ? (*((unsigned short __far *)(ManuData_20+1)) + 2) : ManuData_20[0] + 1;
    ManuData_11 = (unsigned char *)CA_MALLOC(len);
    if (!ManuData_11) return NULL;
    _fmemcpy (ManuData_11, ManuData_20, len);
    return ManuData_11;
}

#ifndef USE_SPRINTF
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *_utoa (unsigned int Num, char *buf, unsigned int radix) {
    static char Digit[16] =  {
        '0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
        'A', 'B', 'C', 'D', 'E', 'F'
    };
    if (Num < radix) {
        *buf = Digit[Num];
        return buf + 1;
    } else {
        int Rest = Num % radix;
        char *local = _utoa (Num / radix, buf, radix);
        *local = Digit[Rest];
        return local + 1;
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static char *itoa (unsigned Num, char *buf, int radix) {
    char *end;
    end     = _utoa ((unsigned int)Num, buf, (unsigned int)radix);
    *end    = '\0';
    return buf;
}
#endif

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static unsigned char *InfoElements_11 (unsigned short *InfoNumber_11,
                                       unsigned short InfoNumber_20,
                                       unsigned char __far *InfoElement_20) {

    unsigned char *InfoE_11;
    char s[80];
#   ifdef USE_SPRINTF
    unsigned long p;
#   else
    int  len;
#   endif

    switch (InfoNumber_20) {
    case 0x4000:    /*----- charging info units -----*/
    case 0x4001:    /*----- charging info currency -----*/
        *InfoNumber_11 = 0x0602;
#       ifdef USE_SPRINTF
        memcpy (&p, InfoElement_20+1, sizeof(unsigned long));
	sprintf (s, "1%c%u", (InfoNumber_20 & 0x01) ? 0x02 : 0x01, (unsigned)p);
        s[0] = strlen(&s[1]);
        InfoE_11 = (unsigned char *)CA_MALLOC(strlen(s));
        assert (InfoE_11 != NULL);
        if (InfoE_11 == NULL) return NULL;
        memcpy (InfoE_11, s, strlen(s) );
        return InfoE_11;
#       else
        itoa ((unsigned) *((unsigned long __far *)(InfoElement_20+1)), s, 10);
        len = (int)strlen(s);
        InfoE_11 = (unsigned char *)CA_MALLOC(len + 2);
        assert (InfoE_11 != NULL);
        if (InfoE_11 == NULL) return NULL;
	InfoE_11[0] = (BYTE)(len+1);
	InfoE_11[1] = (BYTE)((InfoNumber_20 & 0x01) ? 0x02 : 0x01);
        memcpy (InfoE_11 + 2, s, strlen(s) );
        return InfoE_11;
#       endif

    case 0x29:  /*----- date/time -----*/
#       ifdef USE_SPRINTF
        *InfoNumber_11 = 0x0603;
        sprintf (s, "1%02u.%02u.%02u-%02u:%02u",
            InfoElement_20[3],
            InfoElement_20[2],
            InfoElement_20[1],
            InfoElement_20[4],
            InfoElement_20[5]);
        s[0] = strlen(&s[1]);
        InfoE_11 = (unsigned char *)CA_MALLOC(strlen(s));
        assert (InfoE_11 != NULL);
        if (InfoE_11 == NULL) return NULL;
        memcpy (InfoE_11, s, strlen(s) );
        return InfoE_11;
#       else
        return NULL;
#       endif
    case 0x28:  /*----- display -----*/
        *InfoNumber_11 = 0x0028;
        break;
    case 0x7E:  /*----- user/user -----*/
        *InfoNumber_11 = 0x007E;
        break;
    case 0x70:	/*----- Called party number -----*/
	*InfoNumber_11 = 0x0070;
	return CalledAddress_11(InfoElement_20);
    case 0x08:  /*----- cause -----*/
        *InfoNumber_11 = 0x0008;
        InfoE_11 = (unsigned char *)CA_MALLOC(3);
        assert (InfoE_11 != NULL);
        if (InfoE_11 == NULL) return NULL;
        InfoE_11[0] = 2;
        InfoE_11[1] = (BYTE) (CA_MAP_Info_11( 0x3480 |
                                ((InfoElement_20[1] & 0x80) ?
                                InfoElement_20[2] : InfoElement_20[3]), 0));
        InfoE_11[1] |= 0x80;
        switch (InfoElement_20[1] & 0x0f) {
            case 1:
            case 5: InfoE_11[2] = 0xC5; break;
            case 0: InfoE_11[2] = 0xCF; break;
            default:InfoE_11[2] = 0xC4; break;
        }
        return InfoE_11;
    default:
        return NULL;
    }
    InfoE_11 = (unsigned char *)CA_MALLOC(InfoElement_20[0] + 1);
    assert (InfoE_11 != NULL);
    if (InfoE_11 == NULL) return NULL;
    _fmemcpy(InfoE_11, InfoElement_20, InfoElement_20[0] + 1);
    return InfoE_11;
}


/*##########################################################################*\
#####################					######################
#####################             20 --> 11             ######################
#####################					######################
\*##########################################################################*/


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void TranslateConfirmation_c20_to_c11(_cmsg *c20, CAPI11data *c11) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c20->Command) {
    case C20_ALERT:

/*----- Kann nicht auftreten, da ALERT_REQ in CAPI 1.1 nicht existiert -----*/

	break;
    case C20_CONNECT:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->Info                   = CA_MAP_Info_11(c20->Info, 0);
	break;
    case C20_CONNECT_B3:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        c11->MAP_PLCI               = PLCI_11((unsigned short)(c20->adr.adrNCCI & 0x0000FFFF));
        c11->Info                   = CA_MAP_Info_11(c20->Info, 1);
	break;
    case C20_DATA_B3:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
	c11->Number		    = c20->DataHandle;
        c11->Info                   = CA_MAP_Info_11(c20->Info, 2);
	break;
    case C20_DISCONNECT_B3:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        c11->Info                   = CA_MAP_Info_11(c20->Info, 2);
	break;
    case C20_DISCONNECT:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->Info                   = CA_MAP_Info_11(c20->Info, 1);
	break;
    case C20_FACILITY:
        /*----- c11->MAP_NCCI               = NCCI_11(c20->adr.adrNCCI); -----*/
        /*----- c11->Info                   = CA_MAP_Info_11(c20->Info); -----*/
	/*----- c11-> = c20->FacilityConfirmationParameter;  ????? -----*/
	assert (1 == 0);

/*----- Kann nicht auftreten, da FACILITY_REQ in CAPI 1.1 nicht existiert -----*/

	break;
    case C20_INFO:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->Info                   = CA_MAP_Info_11(c20->Info, 1);
	break;
    case C20_LISTEN:
        c11->Controller             = CA_MAP_Controller_11(c20->adr.adrController);
        c11->Info                   = CA_MAP_Info_11(c20->Info, 0);
	break;
    case C20_MANUFACTURER:
        c11->Controller             = CA_MAP_Controller_11(c20->adr.adrController);
	c11->Ident		    = 0x4711;
	c11->Params		    = CA_MAP_ManuData_11(c20->ManuData);
	break;
    case C20_RESET_B3:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        c11->Info                   = CA_MAP_Info_11(c20->Info, 2);
	break;
    case C20_SELECT_B_PROTOCOL:
        /*----- PLCI und NCCI, da Umsetzung in C11_CONNECT_B3_CONF m”glich ist -----*/
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        /*----- c11->Info                   = CA_MAP_Info_11(c20->Info); -----*/
	break;
    default:
	assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
static void TranslateIndication_c20_to_c11(_cmsg *c20, CAPI11data *c11) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    switch (c20->Command) {
    case C20_CONNECT:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->Controller             = CA_MAP_Controller_11(c20->adr.adrPLCI & 0x000000FF);
	c11->RequestedService	    = RequestedService_11(c20->CIPValue);
	c11->RequestedServiceAdd    = RequestedServiceAdd_11(c20->CIPValue);
	c11->RequestedEAZ	    = RequestedEAZ_11(c20->CalledPartyNumber);
	c11->CallerAddress	    = CallerAddress_11(c20->CallingPartyNumber);
	break;
    case C20_CONNECT_ACTIVE:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
	c11->ConnectedAddressNear   = ConnectedAddress_11(c20->ConnectedNumber);
	break;
    case C20_CONNECT_B3_ACTIVE: {
	int plci;

        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        plci = CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF);
	assert (plci != -1);
        c11->NCPI                   = CA_MAP_NCPI_11(c20->NCPI, plci);
	break;
    }
    case C20_CONNECT_B3: {
	int plci;

        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        c11->MAP_PLCI               = PLCI_11((unsigned short)(c20->adr.adrNCCI & 0x0000FFFF));
        plci = CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF);
	assert (plci != -1);
        c11->NCPI                   = CA_MAP_NCPI_11(c20->NCPI, plci);
	break;
    }
    case C20_CONNECT_B3_T90_ACTIVE: {
	int plci;

        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        plci = CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF);
	assert (plci != -1);
        c11->NCPI                   = CA_MAP_NCPI_11(c20->NCPI, plci);
	break;
    }
    case C20_DATA_B3:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
	c11->DataLength 	    = c20->DataLength;
	c11->Data		    = (void*)c20->Data;
	c11->Number		    = c20->DataHandle;
	c11->Flags		    = Flags_11(c20->Flags);
	break;
    case C20_DISCONNECT_B3: {
	int plci;

        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
        c11->Info                   = CA_MAP_Info_11(c20->Reason_B3, 2);
        plci = CA_MAP_GetPLCI(c20->adr.adrNCCI & 0x0000FFFF);
	assert (plci != -1);
        c11->NCPI                   = CA_MAP_NCPI_11(c20->NCPI, plci);
	break;
    }
    case C20_DISCONNECT:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->Info                   = CA_MAP_Info_11(c20->Reason, 1);
	break;
    case C20_FACILITY:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
	/*----- c11-> = c20->FacilityIndicationParameter; ????? -----*/
	break;
    case C20_INFO:
        c11->MAP_PLCI               = PLCI_11((unsigned short)c20->adr.adrPLCI);
        c11->InfoElement            = InfoElements_11(&c11->InfoNumber, c20->InfoNumber, c20->InfoElement);
	break;
    case C20_MANUFACTURER:
        c11->Controller             = CA_MAP_Controller_11(c20->adr.adrController);
	c11->Ident		    = 0x4711;
	c11->Params		    = CA_MAP_ManuData_11(c20->ManuData);
	break;
    case C20_RESET_B3:
        c11->MAP_NCCI               = CA_MAP_NCCI_11(c20->adr.adrNCCI);
	break;
    default:
        assert (1 == 0);
    }
}

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CA_MAP_Translate_c20_to_c11(_cmsg *c20, CAPI11data *c11) {

    assert (c11 != NULL);
    assert (c20 != NULL);

    c11->ApplID        = c20->ApplId;
    /*----- c11->Command       = c20->Command; -----*/
    /*----- c11->Subcommand    = c20->Subcommand; -----*/
    c11->Messagenumber = c20->Messagenumber;

    switch (c20->Subcommand) {
    case C20_CONFIRMATION:
	TranslateConfirmation_c20_to_c11(c20, c11);
	break;
    case C20_INDICATION:
	TranslateIndication_c20_to_c11(c20, c11);
	break;
    default:
	assert (1 == 0);
    }
}


#endif /* !defined (CAPI20_ONLY) */
#endif /*  !defined(T1) || defined(T1_T) */

#ifdef __cplusplus
}
#endif
