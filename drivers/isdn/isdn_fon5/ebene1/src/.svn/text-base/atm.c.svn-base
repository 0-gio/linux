/*---------------------------------------------------------------------------*\
 *
 *  $Id: atm.c 1.1 2004/01/26 12:22:21Z mpommerenke Exp $
 *
 *  $Log: atm.c $
 *  Revision 1.1  2004/01/26 12:22:21Z  mpommerenke
 *  Initial revision
 *  Revision 1.11  2003/01/20 10:04:18Z  NPansch
 *  - NP: Bugfix: USHORT
 *  Revision 1.10  2003/01/20 08:26:20Z  NPansch
 *  - NP/RR: optimierte AAL5-CRC-Berechnung
 *  Revision 1.9  2003/01/07 10:05:25Z  NPansch
 *  - NP/RR: Warnings beseitigt
 *  Revision 1.8  2002/04/29 09:51:19Z  NPansch
 *  - NP: neue ATM-Lib-Versionsnummer
 *  Revision 1.7  2002/04/29 08:32:20Z  NPansch
 *  - NP: MBuf-Modul entfernt (jetzt nur noch in der Stack-Lib)
 *  Revision 1.6  2002/02/28 10:43:35Z  NPansch
 *  - NP: Anpassung für Linux (case-sensitives include)
 *  Revision 1.5  2001/11/19 16:01:56Z  NPansch
 *  - NP/RR: ATM-Lib Version 1.00.07
 *  Revision 1.4  2001/07/25 11:25:27Z  NPansch
 *  - NP/RR: BugFix bzgl. CPCS-UU-Feld im AAL5-Trailer
 *  Revision 1.3  2001/05/31 13:49:58Z  NPansch
 *  - NP: Timer und "WAZ control channel" ergänzt
 *  Revision 1.2  2001/04/05 14:41:18Z  NPansch
 *  - NP/RR: Umbau der ATM-Manufacturer-Funktion;
 *        Trennen der ADSL-LM-Infos aus dem Datenpfad
 *  Revision 1.1  2001/03/14 15:14:56Z  NPansch
 *  Initial revision
 *
\*---------------------------------------------------------------------------*/

/* 
 * $Id: atm.c 1.1 2004/01/26 12:22:21Z mpommerenke Exp $
 *
 * $Log: atm.c $
 * Revision 1.1  2004/01/26 12:22:21Z  mpommerenke
 * Initial revision
 * Revision 1.11  2003/01/20 10:04:18Z  NPansch
 * - NP: Bugfix: USHORT
 * Revision 1.18  2003/01/20 09:57:40  roland
 * Fix: AAL5-CRC-Brechnung. USHORT ist in der ATMlib-Umgebung mit 32 bit definiert.
 *
 * Revision 1.17  2003/01/20 08:09:55  roland
 * optimierte AAL5-Checksummenberechnung. (von Werner H.)
 *
 * Revision 1.16  2003/01/06 12:58:00  stocki
 * - WAZ raus, Compiler-Warnungen reduziert
 *
 * Revision 1.15  2002/04/29 09:20:58  roland
 * Doppelte Instanz des MBUF entfernt (Capi4ATM und Capi4PPPoE).
 * Version 1.00.08
 *
 * Revision 1.14  2001/11/19 15:38:18  roland
 * Version: 1.00.07
 * - per defines ein-/ausschaltbar: WAZ, Packetdump auf dbgview
 *   celldump auf dbgview, Performance-Messung auf dbgview.
 * - Bugfix bei OAM-AIS
 * - div.  Aufraeumarbeiten
 *
 * Revision 1.13  2001/07/25 11:12:20  roland
 * Version 1.00.06: Das Feld CPCS_UU im AAL5-Trailer wird jetzt immer
 * auf 0 gesetzt. Damit laufen wir auch gegen die neuen Siemens 2.0 Anschlüsse,
 * die dieses Feld ofenbar auswerten.
 *
 * Revision 1.12  2001/05/30 08:53:26  roland
 * Die Version 1.00.05:
 * Weitere Funktionen/Callbacks zur E1: Timer, ATM_Open_Controlchannel
 * und ATM_Close_Controlchannel fuer WAZ (VCC 191/32).
 * Vorbereitung WAZ-Bearbeitung.
 *
 * Revision 1.11  2001/04/09 15:10:04  roland
 * Step 1 zur Umstellung ATM von Fest- auf Waehlverbindung
 * 1.  Header ADSLLinemanagement.h - damit Kompatibilitaet zum iwatch
 * 2.  veraenderte Capi-Manufacturer Schnittstelle:
 * 2.1 Es werden keine Manu-Req und Manu-Ind mehr durch das ATM-Modul durchgeschleift,
 *     damit ist auch die Unterscheidung von verschiedenen Datentypen (DATA, CONTROL) obsolet
 * 2.2 Damit entfaellt auch die ApplID-Verwaltung
 * 2.3 ATMlib gibt die Statistiken nicht mehr als Indication hoch, sondern als return des Requests
 * 3.  OAM:
 * 3.1 Bugfix: OAM F4 und OAM F5 Statistic: gesendete OAM-Zellen wurden nicht hochgezaehlt
 * 3.2 OAM AIS wird mit OAM RDI quittiert - siehe UR2 Spec.
 *
 * Revision 1.10  2001/02/01 15:14:45  roland
 * Die Version 1.00.03
 * 1) Bugfix in der Statistik: RFC2364_headermismatches
 * 2) Laengenbegrenzung fuer CAPI-Manufacturer-Ind. auf 2000 Byte hochgesetzt,
 *    jetzt kommen auch die LM-Carriers von der V4 wieder oben an :-)
 * 3) VCC_TYPE_TRANSPARARENT hinzu.
 *
 * Revision 1.9  2001/01/23 08:20:39  roland
 * Die Version 1.00.02: Unbenutzter Code entfernt (Dump-Routinen). Code jetzt
 * kuerzer, uebersichtlicher und schneller.
 *
 * Revision 1.8  2000/12/11 14:31:41  roland
 * Transmithandler ATM_TxDataReq(..) liefert jetzt Rueckgabewerte.
 *
 * Revision 1.7  2000/12/11 12:31:02  stocki
 * Die Version 1.00.01:
 * 1) FIX - Manufacturer-INDs auch ohne angemeldete Appl-ID
 * 2) NEU - Code lesbarer - so hoffen wir
 * 3) NEU - mehr als eine ApplID bei der Manu-Schnittstelle
 * 4) NEU - Fehlerstatistiken erweitert
 * 5) NEU - Überprüfung der Schnittstelle zu Nils erweitert
 * 6) NEU - Herausnahme von unbenutztem Code (primär Dump-Routinen)
 *
 * Revision 1.6  2000/12/11 10:24:01  roland
 * Bugfix: Kein BSOD, wenn ein Nullpointer von der E1 uebergeben wird.
 * (Funktion: ATM_TxIrqHandler)
 *
 * Revision 1.5  2000/12/07 11:41:44  roland
 * Erster Versuch die im ATM-Stack verwalteten Statistiken bei entsprechenden
 * Capi-Manufacturer-Requests nach oben zu liefern.
 *
 * Revision 1.4  2000/12/07 06:11:25  stocki
 * Kommentar hinzugefügt, auf der Suche nach ´nem MANUFACTURER_BUG
 *
 */


#ifdef ATM

#include "basetype.h"
#include "atm.h"
#include "mbuf.h"
#include "adsllinemanagement.h"

#ifdef _MSC_VER
#pragma warning(disable:4100) /* Warnung unterdrücken: Unreferenzierter formaler Parameter */
#pragma warning(disable:4244) /* Konvertierung von 'int ' in 'unsigned char ', moeglicher Datenverlust  */
#pragma warning(disable:4127) /* Bedingter Ausdruck ist konstant */
#pragma warning(disable:4761) /* Größenkonflikt im Argument. Konvertierung vorgenommen */
#endif

//#define ATMDEBUG   
//#define PACKETDUMP	// Packetdump auf Dbgview
//#define CELLDUMP	// ATM-Zellen auf Dbgview
/*--- #define PERFORMANCE_COUNTER // Debugs mit Timestamps ausgeben ---*/
void CA_PRINTF (char *, ...);
void CA_PUTS (char *);
#ifdef PERFORMANCE_COUNTER 
// only 4 TEST
typedef union _LARGE_INTEGER { 
  struct {
      unsigned long LowPart; 
      long   HighPart; 
  };
  long QuadPart[2];
} LARGE_INTEGER, *PLARGE_INTEGER; 
#endif
#ifdef PERFORMANCE_COUNTER 
extern void KeQueryTickCount (
    __int64 *CurrentCount
    );
extern LARGE_INTEGER KeQueryPerformanceCounter(
	PLARGE_INTEGER res
	);

extern unsigned long 
  KeQueryTimeIncrement(void );
extern void DbgPrint (char *, ...);

#endif


static char *version = "[ATMLIB=v2.00.02 2003-01-20]";
/* --------------------------------------------------------------- */
/* -------- Common defines --------------------------------------- */
/* --------------------------------------------------------------- */

#ifndef BYTE
#define BYTE	unsigned char
#endif
#ifndef USHORT
#define USHORT	unsigned short
#endif
#ifndef ULONG
#define ULONG	unsigned long
#endif

#ifndef __cplusplus
#ifdef _MSC_VER
#define inline __inline
#endif
#endif

#ifndef offsetof
#define offsetof(type,field)    ((size_t)&((type *)0)->field)
#endif

#ifndef DIM
#define	DIM(array)	(sizeof(array)-(sizeof((array)[0])))
#endif

#ifndef FALSE
#define FALSE	(0)
#endif
#ifndef TRUE
#define TRUE	(!FALSE)
#endif


/* --------------------------------------------------------------- */
/* -------- Packet handling--------------------------------------- */
/* --------------------------------------------------------------- */

typedef struct mbuf PACKET;

#define PACKETALLOC(size)				Mbuf_MALLOC(size)
#define PACKETFREE(p)					Mbuf_FREE(p)
#define PACKETRESIZE(p, front, back)	Mbuf_RESIZE(p, front, back)
#define PACKETDATA(p)					((BYTE *)Mbuf_CPTR(p,0))
#define PACKETLEN(p)					Mbuf_CLEN(p)

/* --------------------------------------------------------------- */
/* -------- types ------------------------------------------------ */
/* --------------------------------------------------------------- */

#define VPI_WAZ					191

struct RFC1483_LLC_header {
	BYTE	llc[3];
	BYTE	oui[3];
	BYTE	pif[2];
	BYTE	pad[2];
};

struct RFC2364_LLC_header {
	BYTE	dsap;
	BYTE	ssap;
	BYTE	ui;
	BYTE	nlpid;
};


struct ATM_virtual_connection {
    struct ATM_virtual_connection *next;
    void (*handle_reassembled_packet)(
			struct ATM_virtual_connection *vc, BYTE *buff, unsigned int len
									 );
	BYTE	 vpi;
	USHORT	 vci;
	int      type;
	unsigned maxpacketsiz;
    /* receiver */
	PACKET  *rcvpkt;
	int      rcverror; /* skip to next packet start */
	/* OAM */
    unsigned corr;	/* correlation tag for LB */
	VCC_STATISTIC vcc_stat;
};
#define ATM_CONTROL_LENGTH	4
#define ATM_DATA_LENGTH		48
#define ATM_CELL_LENGTH		(ATM_DATA_LENGTH+5)
typedef struct _atmcells {
	BYTE	     data[ATM_CELL_LENGTH];
} ATMCELLS;

#define ATM_ROUNDROBIN_SIZE	64
typedef struct _atmtxdata{
// Datenpfad
	unsigned int atmhead;
	unsigned int atmtail;
	unsigned int locked4data;
	ATMCELLS     atmcells[ATM_ROUNDROBIN_SIZE];
} ATMTxDATA;

// =======================================================================================
/* 
 * cell types, do not change numbers
 */
#define ATM_IDLE_CELL					 0
#define ATM_META_SIGNALLING				 1
#define ATM_GENERAL_BROADCAST_SIGNALING	 2
#define ATM_P2P_SIGNALING				 3
#define ATM_INVALID_PATTERN				 4
#define ATM_SEGMENT_OAM_F4				 5
#define ATM_END2END_OAM_F4				 6
#define ATM_SEGMENT_OAM_F5				 7
#define ATM_END2END_OAM_F5				 8
#define ATM_RESERVED_TRAFFIC			 9
#define ATM_RESERVED_FUTURE				10
#define ATM_USER_DATA					11

/* --------------------------------------------------------------- */
/*
 * OAM type                    Coding   Function                Coding
 * --------------------------+--------+-----------------------+--------
 * Fault management            0001     AIS                     0000
 *                             0001     RDI                     0001
 *                             0001     CC                      0100
 *                             0001     LB                      1000
 *
 * Performance management      0010     FPM                     0000
 *                             0010     Backward reporting      0001
 *
 * APS Coordination protocol   0101     Group protection        0000
 *                             0101     Individual protection   0001
 *
 * Activation/decativation     1000     FPM and associated BR   0000
 *                             1000     CC                      0001
 *                             1000     FPM                     0010
 *
 * System management           1111     (Note)
 */

#define OAM_FAULT           0x10
#define	OAM_FAULT_AIS		0x10	/* Alarm Indication Signal */
#define	OAM_FAULT_RDI		0x11	/* Remote Defect Indication */
#define	OAM_FAULT_CC		0x14	/* Continuity Check */
#define	OAM_FAULT_LB		0x18	/* Loop back */

#define OAM_PERF            0x20
#define	OAM_PERF_FPM		0x20	/* Forward performance management */
#define	OAM_PERF_BR			0x21	/* Backward reporting */

#define OAM_APSC			0x50
#define	OAM_APSC_GP			0x50	/* Group protection */
#define	OAM_APSC_IP			0x51	/* Individual protection */

#define OAM_ACTDEACT        0x80
#define	OAM_ACTDEACT_FPMBR	0x80	/* FPM and assiciated BR */
#define	OAM_ACTDEACT_CC		0x81	/* Continuity Check */
#define	OAM_ACTDEACT_FPM	0x82	/* FPM */

#define OAM_SYSTEM          0xf0

static int atm_send_oam_fault(ATM_VCC *vc, int type, int faulttype);

#define OAM_ACT_ACTIVATE_REQ		0x01
#define OAM_ACT_ACTIVATE_ACK		0x02
#define OAM_ACT_ACTIVATE_NAK		0x03
#define OAM_ACT_DEACTIVATE_REQ		0x04
#define OAM_ACT_DEACTIVATE_ACK		0x05

#define OAM_ACT_DIR_B				0x01
#define OAM_ACT_DIR_A				0x02
#define OAM_ACT_DIR_BOTH			0x03

#define OAM_PMSIZE_0				0x0	/* 0000 */
#define OAM_PMSIZE_32768			0x7	/* 0111 */
#define OAM_PMSIZE_16384			0xB	/* 1011 */
#define OAM_PMSIZE_8192				0x3	/* 0011 */
#define OAM_PMSIZE_4096				0x5	/* 0101 */
#define OAM_PMSIZE_2048				0x9	/* 1001 */
#define OAM_PMSIZE_1024				0x1	/* 0001 */
#define OAM_PMSIZE_512				0x2	/* 0010 */
#define OAM_PMSIZE_256				0x4	/* 0100 */
#define OAM_PMSIZE_128				0x8	/* 1000 */

#define AAL5_CELL					1
#define OAM_CELL					2
/* --------------------------------------------------------------- */
/* -------- global variables ------------------------------------- */
/* --------------------------------------------------------------- */

static void (*output_atmcell_func)(BYTE p[ATM_CELL_LENGTH], int Type);
static void (*TxTrigger_func)(void);
static void (*starttimer_func)(unsigned int Time, unsigned char Context);
static void (*stoptimer_func)(void);

static ATM_VCC *vclist;
static ATM_STATISTIC atm_stat;
static ATMTxDATA atmtxdata;
static int	DumpATMCells = 0; // for DEBUG purposes
static unsigned int Packetcounter;
static unsigned int Cellcounter;
static unsigned char context;
/* --------------------------------------------------------------- */
/* -------- forward declarations --------------------------------- */
/* --------------------------------------------------------------- */

struct atmhead;

static void AAL5_process_cell(ATM_VCC *vc, struct atmhead *hp, BYTE p[ATM_DATA_LENGTH]);
static void atm_buffer_cell(BYTE buf[ATM_CELL_LENGTH], int Type );
/* --------------------------------------------------------------- */
/* -------- Bytesex ---------------------------------------------- */
/* --------------------------------------------------------------- */

#undef constant_htons
#undef htons
#undef htonl
#undef ntohs
#undef ntohl

#ifdef BIG_ENDIAN

#define constant_htons(x)   (USHORT)(x)
#define htons(x)            (USHORT)(x)
#define htonl(x)            (ULONG)(x)

#else

#define constant_htons(x)   (USHORT)((((x)&0xff00)>>8)|(((x)&0xff)<<8))

static inline USHORT ntohs(USHORT x)
{
    union { USHORT s; BYTE c[2]; } s, d;
    s.s = x;
    d.c[0] = s.c[1];
    d.c[1] = s.c[0];
    return d.s;
}

static inline ULONG ntohl(ULONG x)
{
    union { ULONG l; BYTE c[4]; } s, d;
    s.l = x;
    d.c[0] = s.c[3];
    d.c[1] = s.c[2];
    d.c[2] = s.c[1];
    d.c[3] = s.c[0];
    return d.l;
}
#endif

#define htons(x)            ntohs(x)
#define htonl(x)            ntohl(x)

/* --------------------------------------------------------------- */
/* -------- atmprintf -------------------------------------------- */
/* --------------------------------------------------------------- */

#ifdef ATMDEBUG
#define atmprintf CA_PRINTF
#else
#define atmprintf
#endif

/* --------------------------------------------------------------- */

struct AAL5_trailer {
	BYTE	cpcs_uu;
	BYTE	cpi;
	USHORT	len;		/* length of AAL5Header + Data */
	ULONG	crc;
};

#define AAL5_MTU	1500
#define	AAL5_HLEN	(sizeof(struct RFC1483_LLC_header))
#define	AAL5_TLEN	(sizeof(struct AAL5_trailer))
#define	AAL5_MAXPAD	(48-AAL5_TLEN)
#define	AAL5_ETH_MAX_PACKET_SIZE (AAL5_HLEN+AAL5_MTU+AAL5_MAXPAD+AAL5_TLEN)

/* --------------------------------------------------------------- */
/* -------- virtual connection functions ------------------------- */
/* --------------------------------------------------------------- */
#if defined (PACKETDUMP) || defined (CELLDUMP)
static BYTE ret[3]={0,0,0};
static BYTE * _b2asc (BYTE b){
	BYTE *tab="0123456789ABCDEF";
	memset(ret,0, sizeof (ret));
	ret[0] = tab[b/16];
	ret[1] = tab[b%16];
	return ret;
}
#endif

#ifdef PACKETDUMP
static void packetdump(char *dir, BYTE *buff, int len) {
	char printbuf[2048];
	unsigned int i;

	memset(printbuf, 0, 2048);
	for (i=0; i<len && i<sizeof(printbuf); i++) {
		if (i!=0 && i%16==0)        strcat(printbuf,"\nCellDump                       ");
		else if (i!=0 && (i%4==0) ) strcat(printbuf, " ");
		strcat(printbuf,_b2asc(buff[i]));
	}
	strcat(printbuf,"\n");
	CA_PRINTF("\nCellDump[%03d] [%s][%3d][#%02X] ",Packetcounter++, dir, len, buff[7] );
	CA_PUTS(printbuf);
}
#endif

#ifdef CELLDUMP
static void atmcelldump(char *dir, BYTE *p, BYTE vpi, USHORT vci) {
	char printbuf[1024];
	int i;

	memset(printbuf, 0, sizeof(printbuf));
	for (i=0; i<53 && i<sizeof(printbuf); i++) {
		if (i!=0 && i%16==0)        strcat(printbuf,"\nATMCELL                          ");
		else if (i!=0 && (i%4==0) ) strcat(printbuf, " ");
		strcat(printbuf,_b2asc(p[i]));
	}
	strcat(printbuf,"\n");
	CA_PRINTF("\nATMCELL [%03d] [%s][VCC %3d/%d] ",Cellcounter++, dir, vpi, vci );
	CA_PUTS(printbuf);
}
#endif

void ATM_Timer (unsigned char xxcontext) {
}

ATM_VCC *ATM_Open(
	BYTE vpi,
	USHORT vci,
	int vcctype,
	void (*handle_reassembled_packet)(ATM_VCC *vc, BYTE *buff, unsigned int len)
		      )
{
	ATM_VCC **pp, *vc;
	VCC_STATISTIC *vs;
	atmprintf("ATM_OPEN");

	if ((vc = (ATM_VCC *)(*ATM_malloc_func)(sizeof(ATM_VCC))) == 0)
		return 0;
    memset(vc, 0, sizeof(ATM_VCC));
	vc->vpi = vpi;
	vc->vci = vci;
	vc->type = vcctype;
	if (vcctype == VCC_TYPE_ETH) {
		vc->maxpacketsiz = AAL5_ETH_MAX_PACKET_SIZE;
	} else {
		vc->maxpacketsiz = 32000;
	}
	vc->handle_reassembled_packet = handle_reassembled_packet;
	vs = &vc->vcc_stat;
	vs->vpi = vpi;
	vs->vci = vci;
	for (pp = &vclist; *pp; pp = &(*pp)->next) ;
	*pp = vc;
	
	return vc;
}


void ATM_Close(ATM_VCC *vc)
{
	ATM_VCC **pp;
	for (pp = &vclist; *pp; pp = &(*pp)->next) {
		if (*pp == vc) {
		   *pp = (*pp)->next;
		   if (ATM_free_func) (*ATM_free_func)(vc);
		   return ;
		}
	}
	return ;
}

static ATM_VCC *atm_find_vcc(BYTE vpi, USHORT vci)
{
	ATM_VCC *p;
	for (p = vclist; p; p = p->next) {
		if (p->vpi == vpi) {
			if (p->vci == vci)
			   return p;
			if (vci == 3 || vci == 4)
			   return p;
		}
	}
	return 0;
}


/* --------------------------------------------------------------- */
/* -------- ATM cell header functions ---------------------------- */
/* --------------------------------------------------------------- */

struct atmhead {
	BYTE	gfc;
	BYTE	vpi;
	USHORT	vci;
	BYTE	pt;
	BYTE	clp;
	BYTE	hec;
};

static void atmheader_decode(BYTE *p, struct atmhead *hp)
{
	hp->gfc = p[0] >> 4;
	hp->vpi = ((p[0] & 0xf) << 4) | (p[1] >> 4);
	hp->vci = ((p[1] & 0xf) << 12) | (p[2] << 4) | (p[3] >> 4);
	hp->pt  = (p[3] & 0xf) >> 1;
	hp->clp = p[3] & 1;
	hp->hec = p[4];
}

/*
 * crc computation for ATM header with polynomial x**8 + x**2 + x + 1  
 */
static inline BYTE update_hec_crc(BYTE hec, BYTE c)
{
    int j;

    hec ^= c;
    for (j=8; j--;) {
        if (hec & 0x80) hec = (hec << 1) ^ 0x07;    /* ^ polynom */
        else hec <<= 1;
    }
    return hec;
}

static BYTE inline atmheader_crc (BYTE *atmheader)
{
	BYTE hec = 0;
	int i;

	for (i=0; i < 4; i++) 
		hec = update_hec_crc(hec,atmheader[i]);
	
	hec ^= 0x55;
	return hec;
}

static int atmheader_hec_ok(BYTE *p)
{
	return  p[4] == atmheader_crc(p);
}

static void atmheader_encode(struct atmhead *hp, BYTE *p)
{
	p[0]  = (hp->gfc & 0xf) << 4;
	p[0] |= (hp->vpi & 0xff) >> 4;
	p[1]  = (hp->vpi & 0x0f) << 4;
	p[1] |= (hp->vci & 0xf000) >> 12;
	p[2]  = (hp->vci & 0x0ff0) >> 4;
	p[3]  = (hp->vci & 0x000f) << 4;
	p[3] |= (hp->pt  & 0x7) << 1;
	p[3] |= (hp->clp & 0x1);
    p[4] = atmheader_crc (p);
}

/* --------------------------------------------------------------- */
/* -------- ATM cell header type detection ----------------------- */
/* --------------------------------------------------------------- */

/*
 *                          GFC     VPI         VCI                 PT  CLP
 * Unassigned Cell          0000    0000 0000   0000 0000 0000 0000 xxx 0
 * Meta-signalling          0000    0000 0000   0000 0000 0000 0001 0a0 c
 * Meta-signalling          0000    yyyy yyyy   0000 0000 0000 0001 0a0 c
 * General Broadcat Sig.    0000    0000 0000   0000 0000 0000 0010 0aa c
 * General Broadcat Sig.    0000    yyyy yyyy   0000 0000 0000 0010 0aa c
 * Point-to-point Sig.      0000    0000 0000   0000 0000 0000 0101 0aa c
 * Point-to-point Sig.      0000    yyyy yyyy   0000 0000 0000 0101 0aa c
 * Invalid Pattern          xxxx    0000 0000   0000 0000 0000 0101 xxx 1
 * Segment OAM F4           0000    aaaa aaaa   0000 0000 0000 0011 0a0 a
 * End-to-End OAM F4        0000    aaaa aaaa   0000 0000 0000 0100 0a0 a
 *
 * a - Available for use by the appropriate ATM later function
 * x - Don't care bits
 * y - VPI other than 0000 0000
 * c - Originating signaling entity set the CLP bit to 0
 *
 * PT coding
 * 000		User data cell, congestion not expeienced, SDU-type=0
 * 001		User data cell, congestion not expeienced, SDU-type=1
 * 010		User data cell, congestion expeienced, SDU-type=0
 * 011		User data cell, congestion expeienced, SDU-type=1
 * 100		Segment OAM F5 flow related cell
 * 101		End-To-End OAM F5 flow related cell
 * 110		Reserved for future trafic control and resource management
 * 111		Reserved for future functions
 */


static void atm_process_idle(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_meta_signaling(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_general_broadcast_signaling(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_p2p_signaling(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_invalid_pattern(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_segment_oam_f4(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_end2end_oam_f4(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_segment_oam_f5(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_end2end_oam_f5(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_reserved_1(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_reserved_2(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);
static void atm_process_userdata(struct atmhead *, BYTE p[ATM_DATA_LENGTH]);


struct atm_cell_info {
	char *name;
	void (*process)(struct atmhead *hp, BYTE payload[ATM_DATA_LENGTH]);
} atmcellinfo[] = {
	{ "idle",
	   atm_process_idle,
	},
    { "meta signaling",
	   atm_process_meta_signaling,
	},
	{ "general broadcast signaling",
	   atm_process_general_broadcast_signaling,
	},
	{ "p2p signaling",
	   atm_process_p2p_signaling,
	},
    { "invalid pattern",
	   atm_process_invalid_pattern,
	},
    { "segment OAM F4",
	   atm_process_segment_oam_f4,
	},
    { "end2end OAM F4",
	   atm_process_end2end_oam_f4,
	},
    { "segment OAM F5",
	   atm_process_segment_oam_f5,
	},
    { "end2end OAM F5",
	   atm_process_end2end_oam_f5,
	},
    /* "Reserved for future trafic control and resource management" */
    { "Reserved 1",
	   atm_process_reserved_1,
	},
    /* "Reserved for future functions" */
    { "Reserved 2",
	   atm_process_reserved_2,
	},
    { "user data",
	   atm_process_userdata,
	}
};

static int atmcell_type(struct atmhead *hp)
{
	if (hp->gfc == 0 && hp->vpi == 0 && hp->vci == 0 && hp->clp)
		return ATM_IDLE_CELL;
	if (hp->gfc == 0 && hp->vci == 1 && (hp->pt & 5) == 0)
		return ATM_META_SIGNALLING;
	if (hp->gfc == 0 && hp->vci == 2 && (hp->pt & 4) == 0)
		return ATM_GENERAL_BROADCAST_SIGNALING;
	if (hp->gfc == 0 && hp->vci == 5 && (hp->pt & 4) == 0)
		return ATM_P2P_SIGNALING;
	if (hp->vpi == 0 && hp->vci == 5 && hp->clp)
		return ATM_INVALID_PATTERN;
	if (hp->gfc == 0 && hp->vci == 3 && (hp->pt & 5) == 0)
		return ATM_SEGMENT_OAM_F4;
	if (hp->gfc == 0 && hp->vci == 4 && (hp->pt & 5) == 0)
		return ATM_END2END_OAM_F4;
	if (hp->pt == 4)
		return ATM_SEGMENT_OAM_F5;
	if (hp->pt == 5)
		return ATM_END2END_OAM_F5;
	if (hp->pt == 6)
		return ATM_RESERVED_TRAFFIC;
	if (hp->pt == 7)
		return ATM_RESERVED_FUTURE;
	return ATM_USER_DATA;
}


/* --------------------------------------------------------------- */
/* -------- ATM OAM checksum ------------------------------------- */
/* --------------------------------------------------------------- */

#define OAM_PAYLOADSIZE	48

static USHORT OAM_crcTable[256];

static void OAM_init( ) 
{
    USHORT crc, poly;
    int i, j;

	poly = 0x633;
    for (i=0; i<256; i++) {
       crc = ((USHORT)i << 2);
       for (j=0; j<8; j++) {
		   if ((crc <<= 1) & 0x400) 
			   crc ^= poly;
      }
      OAM_crcTable[i] = crc;
    }
}

static USHORT OAM_calc_crc (BYTE *pdata, USHORT len)
{
    USHORT crc;
    USHORT i;
    crc = 0;

    for (i=0; i < len; i++)
       crc =   ((crc<<8)&0x3ff)
	         ^ OAM_crcTable[(crc >> 2) & 0xff]
			 ^ pdata[i];
    return crc;
}

static int OAM_crc_ok(BYTE *p)
{
	return OAM_calc_crc(p, OAM_PAYLOADSIZE) == 0;
}

/* --------------------------------------------------------------- */
/* -------- ATM OAM sending functions ---------------------------- */
/* --------------------------------------------------------------- */

static int atm_send_oam(BYTE atmcell[ATM_CELL_LENGTH])
{
	BYTE *p = &atmcell[5];
	USHORT crc;

	p[46] = 0;
	p[47] = 0;
    crc = OAM_calc_crc (p, OAM_PAYLOADSIZE);
	p[46] ^= (BYTE)(crc >> 8);
	p[47] ^= (BYTE)(crc & 0xff);
    if (output_atmcell_func) {
		atm_stat.sent_cells++;
#ifdef CELLDUMP
{
		struct atmhead h;
		atmheader_decode(atmcell, &h);
		atmcelldump("OAM>", atmcell, h.vpi, h.vci);
}
#endif
		(*output_atmcell_func)(atmcell, OAM_CELL);
	}
	return 0;
}

/* --------------------------------------------------------------- */
/* -------- ATM cell processing ---------------------------------- */
/* --------------------------------------------------------------- */


static void
atm_process_idle(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_idlecells++;
}

/* --------------------------------------------------------------- */


static void
atm_process_meta_signaling(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_meta_signallings++;
}

/* --------------------------------------------------------------- */


static void
atm_process_general_broadcast_signaling(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_general_broadcast_signallings++;
}

/* --------------------------------------------------------------- */


static void
atm_process_p2p_signaling(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_p2p_signallings++;
}

/* --------------------------------------------------------------- */


static void
atm_process_invalid_pattern(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_invalid_patterns++;
}

/* --------------------------------------------------------------- */


static void
atm_process_oam_fault(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	BYTE atmcell[ATM_CELL_LENGTH];
    ATM_VCC *vc;
	ULONG *ps = 0;

	if ((vc = atm_find_vcc(hp->vpi, hp->vci)) == 0) 
		return; 

	if (hp->gfc == 0 && hp->vci == 3 && (hp->pt & 5) == 0) // Statistic
		ps = &atm_stat.sent_segment_oam_f4;
	if (hp->gfc == 0 && hp->vci == 4 && (hp->pt & 5) == 0)
		ps = &atm_stat.sent_end2end_oam_f4;
	if (hp->pt == 4)
		ps = &atm_stat.sent_segment_oam_f5;
	if (hp->pt == 5)
		ps = &atm_stat.sent_end2end_oam_f5;
	
	if (p[0] == OAM_FAULT_LB) {
		if (p[1] == 0) { /* Loopback indication == 0 => answer */
	        return;
		}
	    atmheader_encode(hp, atmcell);
		memcpy (&atmcell[5], p, ATM_DATA_LENGTH);
		atmcell[5+1] = 0;
        (void)atm_send_oam(atmcell);
		if (ps) (*ps)++;
		return;
	}
	if (p[0] == OAM_FAULT_AIS) {  /* nach UR2 muss AIS mit RDI beantwortet werden */
	    atmheader_encode(hp, atmcell);
		memset(&atmcell[5], 0x6a, ATM_DATA_LENGTH);
		atmcell[5] = OAM_FAULT_RDI;
        (void)atm_send_oam(atmcell);
		if (ps) (*ps)++;
		return;
	}
	
	/* ignore */
}

/* --------------------------------------------------------------- */

static void
atm_process_oam_pref(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	/* ignore */
}

static void
atm_process_oam_apsc(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	/* ignore */
}

/* --------------------------------------------------------------- */

	/*
	 * Message ID values:
	 * Message                    Command/Response  Value
	 * ----------------------------------------------------------
	 * ACTIVATE                   Command           000001 0x01
	 * ACTIVATION CONFIRMED       Response          000010 0x02
	 * ACTIVATION REQUEST DENIED  Response          000011 0x03
	 * DEACTIVATE                 Command           000101 0x05
	 * DEACTIVATION CONFIRMED     Response          000110 0x06
	 */

static void
atm_process_oam_act(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
    BYTE atmcell[ATM_CELL_LENGTH];
    ATM_VCC *vc;
	ULONG *ps = 0;

    if ((vc = atm_find_vcc(hp->vpi, hp->vci)) == 0)
	   return;
	if (hp->gfc == 0 && hp->vci == 3 && (hp->pt & 5) == 0) // Statistic
		ps = &atm_stat.sent_segment_oam_f4;
	if (hp->gfc == 0 && hp->vci == 4 && (hp->pt & 5) == 0)
		ps = &atm_stat.sent_end2end_oam_f4;
	if (hp->pt == 4)
		ps = &atm_stat.sent_segment_oam_f5;
	if (hp->pt == 5)
		ps = &atm_stat.sent_end2end_oam_f5;

	switch (p[0]) {
	   case OAM_ACTDEACT_FPMBR:
       case OAM_ACTDEACT_CC:
       case OAM_ACTDEACT_FPM:
		   if ((p[1] >> 2) == OAM_ACT_ACTIVATE_REQ) {
	          atmheader_encode(hp, atmcell);
		      memcpy (&atmcell[5], p, ATM_DATA_LENGTH);
			  atmcell[5+1] = (OAM_ACT_ACTIVATE_NAK<<2)|(p[1]&3);
              (void)atm_send_oam(atmcell);
			  if (ps) (*ps)++;
			  return;
		   }
		   /* ignore */
		   return;
	   default:
		   /* ignore */
		   return;
    }
}

/* --------------------------------------------------------------- */


static void
atm_process_oam(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	if (!OAM_crc_ok(p)) {
	   atmprintf("atm_process_oam: checksum failure\n");
	   return;
	}

	switch (p[0] & 0xf0) {
       case OAM_FAULT:    atm_process_oam_fault(hp,p); return;
       case OAM_PERF:     atm_process_oam_pref(hp,p); return;
	   case OAM_APSC:     atm_process_oam_apsc(hp,p); return;
       case OAM_ACTDEACT: atm_process_oam_act(hp,p); return;

       case OAM_SYSTEM:
	   default:
		   /* ignore */
	       break;
	}
}

/* --------------------------------------------------------------- */

static void
atm_process_segment_oam_f4(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_segment_oam_f4++;
	atm_process_oam(hp, p);
}

/* --------------------------------------------------------------- */

static void
atm_process_end2end_oam_f4(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_end2end_oam_f4++;
	atm_process_oam(hp, p);
}

/* --------------------------------------------------------------- */

static void
atm_process_segment_oam_f5(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_segment_oam_f5++;
	atm_process_oam(hp, p);
}

/* --------------------------------------------------------------- */

static void
atm_process_end2end_oam_f5(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_end2end_oam_f5++;
	atm_process_oam(hp, p);
}

/* --------------------------------------------------------------- */


static void
atm_process_reserved_1(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_reserved_traffic++;

}

/* --------------------------------------------------------------- */


static void
atm_process_reserved_2(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	atm_stat.rcvd_reserved_future++;
}

/* --------------------------------------------------------------- */


static void
atm_process_userdata(struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
    ATM_VCC *vc;

	atm_stat.rcvd_usercells++;
    if ((vc = atm_find_vcc(hp->vpi, hp->vci)) == 0) {
		atm_stat.rcvd_unassigned_vcc_cells++;
		//atmprintf( "cell ignored\n");
		//CA_PRINTF("ATM:Unassigned cell Vpi/Vci %d %d\n", hp->vpi, hp->vci);
		return;
	}
	AAL5_process_cell(vc, hp, p);
}

/* --------------------------------------------------------------- */
/* -------- ATM AAL5 processing ---------------------------------- */
/* --------------------------------------------------------------- */

static void process_packet(ATM_VCC *vc, PACKET *p);


static ULONG AAL5_crcTable[256];

static void
AAL5_init( ) 
{
    ULONG crc, poly;
    int i, j;

    poly = 0x04c11db7UL;
    for (i=0; i<256; i++) {
       crc = i << 24;
       for (j=8; j>0; j--) {
           if (crc&0x80000000UL) 
              crc = (crc << 1) ^ poly;
           else 
              crc <<= 1;
      }
      AAL5_crcTable[i] = crc;
    }
}
#if 0
static ULONG
AAL5_calc_crc (BYTE *pdata, USHORT len)
{
    ULONG crc;
    USHORT i;
    crc = 0xffffffff;
//printf("aal5_calc_crc: len=%d\n", len);
    for (i=0; i < len; i++)
       crc = (crc<<8) ^ AAL5_crcTable[ ((crc >> 24) ^ pdata[i]) & 0xff ];

    return htonl(crc^0xffffffff);
}
#endif
static ULONG
AAL5_calc_crc (BYTE *pdata, USHORT len) /* optimierte Version von Werner H. */
{	ULONG crc = 0xffffffff;
	unsigned short * pw = (unsigned short*)pdata;
	for (; len > sizeof(*pw) - 1; len -= sizeof *pw) {
		const unsigned short w = *pw++;
		crc = (crc << 8) ^ AAL5_crcTable[ (crc >> 24) ^ (BYTE)(w) ];
		crc = (crc << 8) ^ AAL5_crcTable[ (crc >> 24) ^ (w >>  8) ];
	}
	pdata = (BYTE*)pw;
	if(len) {
		crc = (crc << 8) ^ AAL5_crcTable[ (crc >> 24) ^ *pdata ];
	}

	return htonl(crc^0xffffffff);
}

static struct AAL5_trailer *
AAL5_get_trailer(PACKET *p)
{
    BYTE *pdata = PACKETDATA(p);
	USHORT len = PACKETLEN(p);
    return (struct AAL5_trailer *) (pdata+len-sizeof(struct AAL5_trailer));
}

/*
 * Get Length of (AAL5_Header + Data)
 */

static USHORT
AAL5_get_len(PACKET *p)
{
	struct AAL5_trailer *pt;
	pt = AAL5_get_trailer(p);
	return ntohs(pt->len);
}

static int
AAL5_crc_ok(PACKET *p)
{
	struct AAL5_trailer *pt;
	USHORT len ;
	unsigned long crc;
	
	if (!p) 
		return -1;
	len = PACKETLEN(p) - sizeof(pt->crc);
	pt = (struct AAL5_trailer *) (PACKETDATA(p)+PACKETLEN(p)-sizeof(struct AAL5_trailer));
	crc = AAL5_calc_crc(PACKETDATA(p), len); 
	if (pt->crc != crc) {
	   atmprintf("ERROR: AAL5: checksum wrong, calced=0x%x crc=0x%x len=%d\n", crc, ntohl(pt->crc), len);
	}
	return (pt->crc == crc); 
}


static void
AAL5_process_cell(ATM_VCC *vc, struct atmhead *hp, BYTE p[ATM_DATA_LENGTH])
{
	PACKET *pkt = vc->rcvpkt;
	BYTE *dest;
	int aal5len;
	int stripback;
	VCC_STATISTIC *vs = &vc->vcc_stat;

atmprintf("AAL5_process_cell\n");
	vs->rcvd_cells++;
	if (vc->rcverror) {
		if ((hp->pt & 1) == 0) {
		  atmprintf( "INFO: AAL5: ignoring cell\n");
	   } else {
		  atmprintf( "INFO: AAL5: ignoring cell, resync okay\n");
	      vs->resyncs++;
		  vc->rcverror = 0;
	   }
	   return;
	}
	if (pkt == 0) {
		if ((pkt = PACKETALLOC(2048)) == 0) {
			vs->internal_packeterrors++;
			atmprintf( "FATAL: AAL5: packet alloc failed\n");
			return;
		}
		if ((pkt = PACKETRESIZE(pkt, 0, -2000)) == 0) {
			vs->internal_packeterrors++;
			atmprintf( "FATAL: AAL5: packet resize failed\n");
			return;
		}
#ifdef PERFORMANCE_COUNTER 
{
LARGE_INTEGER t;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
DbgPrint("%I64u *IN* ATM << Rx 1.Cell StartTrigger \n", *((__int64*)p));
}
#endif			  

	} else if (PACKETLEN(pkt)+ATM_DATA_LENGTH > vc->maxpacketsiz) {
		vs->AAL5_size_errors++;
		atmprintf( "ERROR: AAL5: packet will be too big (%d)\n", PACKETLEN(pkt)+ATM_DATA_LENGTH);
		vc->rcverror = 1;
	    vc->rcvpkt = 0;
		PACKETFREE(pkt);
		return;
	} else {
	    if ((pkt = PACKETRESIZE(pkt, 0, ATM_DATA_LENGTH)) == 0) {
		   vs->internal_packeterrors++;
		   atmprintf( "FATAL: AAL5: packet resize failed\n");
		   return;
	    }
	}
#if 0
{
LARGE_INTEGER t;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
DbgPrint("%I64u *IN* ATM << Cell\n", *((__int64*)p));
}
#endif			  
	vc->rcvpkt = pkt;
	dest = PACKETDATA(pkt)+PACKETLEN(pkt)-ATM_DATA_LENGTH;
	memcpy(dest, p, ATM_DATA_LENGTH);
	if ((hp->pt & 1) == 0) /* wait for next cell */
	   return;

    if (!AAL5_crc_ok(pkt)) {
	   // atmprintf( "ERROR: AAL5 checksum wrong\n");
	   vs->AAL5_crc_errors++;
	   PACKETFREE(pkt);
	   vc->rcvpkt = 0;
	   return;
	}
	aal5len = AAL5_get_len(pkt);
    if (aal5len + sizeof(struct AAL5_trailer) > PACKETLEN(pkt)) {
	   atmprintf( "ERROR: AAL5: size mismatch psize=%d realsize=%d\n",
					aal5len + sizeof(struct AAL5_trailer), PACKETLEN(pkt));
	   PACKETFREE(pkt);
	   vc->rcvpkt = 0;
	   vs->AAL5_len_errors++;
	   return;
	}
	vc->rcvpkt = 0;
	stripback = PACKETLEN(pkt) - aal5len;
    pkt = PACKETRESIZE(pkt, 0, - stripback);
    process_packet(vc, pkt);
}

/* --------------------------------------------------------------- */

static int
AAL5_splitup_packet(ATM_VCC *vc, PACKET *p)
{
	BYTE *pdata = PACKETDATA(p);
	BYTE atmcell[ATM_CELL_LENGTH];  
	struct	atmhead h;
	int cnt, i;

	VCC_STATISTIC *vs = &vc->vcc_stat;

	h.gfc =	0;
	h.vpi = vc->vpi; /* VPI_DSL 130 */
	h.vci =	vc->vci; /* VCI_DSL 32 */
	h.pt  =	0; /* 0 = normal, 4 = last block */ 
	h.clp = 0;
	h.hec = 0;
	cnt = PACKETLEN(p)/ATM_DATA_LENGTH;
	for (i = 1; i <= cnt;i++) {

		if (i == cnt) h.pt = 1;
	    atmheader_encode(&h, atmcell);
		memcpy (&atmcell[5], pdata , ATM_DATA_LENGTH);
		if (output_atmcell_func) {
			atm_stat.sent_cells++;
			atm_stat.sent_usercells++;
			vs->sent_cells++;
#ifdef CELLDUMP
			atmcelldump("SEND", atmcell, h.vpi, h.vci);
#endif
			if (h.vpi==191 && h.vci==32) (*output_atmcell_func)(atmcell, OAM_CELL); // WAZ
			else (*output_atmcell_func)(atmcell, AAL5_CELL);
		}
		pdata += ATM_DATA_LENGTH;
	} 
	PACKETFREE(p);
	return 0;
}	
	

static void atm_strip_rfc1483_llc_header(PACKET *p)
{
	PACKETRESIZE(p, - (int)(sizeof(struct RFC1483_LLC_header)), 0);
}


static int atm_check_rfc1493_llc_header(PACKET *p)
{
	struct RFC1483_LLC_header *hp = (struct RFC1483_LLC_header *)PACKETDATA(p);

	if (   hp->llc[0] != 0xAA
	    || hp->llc[1] != 0xAA
	    || hp->llc[2] != 0x03
		)
		return -1;
	if (   hp->oui[0] != 0x00
	    || hp->oui[1] != 0x80
	    || hp->oui[2] != 0xC2
		)
		return -2;
	if (   hp->pif[0] != 0x00
		|| (hp->pif[1] != 0x01 && hp->pif[1] != 0x07)
		)
		return -3;
	if (   hp->pad[0] != 0x00
	    || hp->pad[1] != 0x00
		)
		return -4;
	return 0;
}

static void atm_strip_rfc2364_llc_header(PACKET *p)
{
	PACKETRESIZE(p, - (int)(sizeof(struct RFC2364_LLC_header)), 0);
}


static int atm_check_rfc2364_llc_header(PACKET *p)
{
	struct RFC2364_LLC_header *hp = (struct RFC2364_LLC_header *)PACKETDATA(p);

	if (   hp->dsap != 0xFE
	    || hp->ssap != 0xFE
	    || hp->ui != 0x03
	    || hp->nlpid != 0xCF
		)
		return -1;
	return 0;
}

static int
AAL5_send_packet(ATM_VCC *vc, PACKET *p, BYTE uu)
{
	struct AAL5_trailer t;
	int orglen;  
	int fillcnt, rest;  // Fillcnt = Pads
	BYTE *pdata;
	ULONG crc;
	VCC_STATISTIC *vs = &vc->vcc_stat;

	if ((orglen = PACKETLEN(p)) == 0) {
		atmprintf( "Failed: AAL5_send_packet orglen %d\n", orglen);
		PACKETFREE(p);
		return -2;
	}
#ifdef PACKETDUMP
	packetdump("SEND", PACKETDATA(p), PACKETLEN(p) );
#endif
	rest = (orglen + sizeof(struct AAL5_trailer)) % ATM_DATA_LENGTH;
	fillcnt = rest ? ATM_DATA_LENGTH - rest : 0 ;
	p = Mbuf_RESIZE (p, 0, fillcnt+sizeof(struct AAL5_trailer));
	if (!p) {
		atmprintf( "FATAL: AAL5: send_packet: RESIZE failed\n");
		vs->lost_packets++;
		return -1;
	}
	t.cpcs_uu = uu;	/* now build trailer: */
	t.cpi = 0;
	t.len = ntohs(orglen);
	t.crc = 0;	/* nur vorbelegen */
	pdata = PACKETDATA(p);
	memset(&pdata[orglen], 0, fillcnt);
	memcpy(&pdata[orglen+fillcnt], &t, sizeof(struct AAL5_trailer) );
	crc = AAL5_calc_crc(&pdata[0], PACKETLEN(p)-sizeof (ULONG)); /* Checksumme ueber PDU */
	*((ULONG *)&pdata[PACKETLEN(p)-sizeof(ULONG)]) = crc;

	if (AAL5_splitup_packet(vc, p)) { /* Segmentiere in ATM_CELL_LENGTH Bytes ATM-Zellen  */
		atmprintf("FATAL: AAL5: splitup_packet failed\n");
		vs->lost_packets++;
		return -3;
	}
	vs->sent_packets++;
	return 0;
}

/* ------------------------------------------------------------------------
 * baut AAL5 Payload zusammen:
 *	(siehe RFC1483 und 2364)
 * +----------------------------------------------------------------------+
 * |LLC  |  PPP-Infofield...                     |  Pad ..| AAL5 Trailer  |
 * +----------------------------------------------------------------------+
 */
static struct RFC1483_LLC_header RFC1483_ETH_LLC_header = {
	0xAA, 0xAA, 0x03,
	0x00, 0x80, 0xC2,
	0x00, 0x07,
	0x00, 0x00
};

static int
RFC1483_eth_send_packet(ATM_VCC *vc, PACKET *p, BYTE uu)
{
	BYTE *pdata;

	p = Mbuf_RESIZE (p, sizeof (struct RFC1483_LLC_header), 0);
	if (!p) {
		atmprintf( "FATAL: RFC1483: send_packet: RESIZE failed\n");
		return -1;
	}

	pdata = PACKETDATA(p);
	memcpy(&pdata[0], &RFC1483_ETH_LLC_header, sizeof(struct RFC1483_LLC_header));
    return AAL5_send_packet(vc, p, uu);
}

static struct RFC2364_LLC_header RFC2364_PPP_LLC_header = {
	0xFE, 0xFE, 0x03,
	0xCF
};


static int
RFC2364_ppp_send_packet(ATM_VCC *vc, PACKET *p, BYTE uu)
{
	BYTE *pdata;

	p = Mbuf_RESIZE (p, sizeof (struct RFC2364_LLC_header), 0);
	if (!p) {
		atmprintf( "FATAL: RFC2364: send_packet: RESIZE failed\n");
		return -1;
	}

	pdata = PACKETDATA(p);
	memcpy(&pdata[0], &RFC2364_PPP_LLC_header, sizeof(struct RFC2364_LLC_header));
    return AAL5_send_packet(vc, p, uu);
}


//int atm_send_packet(ATM_VCC *vc, PACKET *p, BYTE uu)
int ATM_TxDataReq(ATM_VCC *vc, BYTE *buf, unsigned int len)
{
//	BYTE uu = buf[7];
	BYTE uu = 0;
	PACKET *p;
#ifdef PERFORMANCE_COUNTER 
{
LARGE_INTEGER t;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
DbgPrint("%I64u  *OUT* >>ATM Tx\n", *((__int64*)p));
}
#endif

	atmprintf("atm_send_packet(%d)\n", len);
	if (!len)  {atm_stat.tx_internal_error_value++; return -2;}
	if (vc->type == VCC_TYPE_TRANSPARENT) {
		if (len != ATM_CELL_LENGTH) {atm_stat.tx_internal_error_value++; return -2;}
		if (output_atmcell_func) {
			atm_stat.sent_cells++;
			(*output_atmcell_func)(buf, OAM_CELL);
		}
		return 0;
	}
	p = PACKETALLOC(len);
    assert(p != NULL);
	if (!p) { atm_stat.tx_internal_error_value++; return -1; }
	memcpy(PACKETDATA(p), buf, len); 
	switch (vc->type) {
	case VCC_TYPE_AAL5: return AAL5_send_packet(vc, p, uu);
	case VCC_TYPE_ETH:  return RFC1483_eth_send_packet(vc, p, uu);
	case VCC_TYPE_PPP:  return RFC2364_ppp_send_packet(vc, p, uu);
	case VCC_TYPE_PPP_SIMPLE: return AAL5_send_packet(vc, p, uu);
	}
	atm_stat.tx_internal_error_value++;
    assert (FALSE);
	return -4;
}


static void process_packet(ATM_VCC *vc, PACKET *p)
{
	VCC_STATISTIC *vs = &vc->vcc_stat;

	if (vc) {
atmprintf("process_packet\n");
	   switch (vc->type) {
	      case VCC_TYPE_AAL5: 
	          if (vc && vc->handle_reassembled_packet)
	             (*vc->handle_reassembled_packet)(vc, PACKETDATA(p), PACKETLEN(p));
			  break;
	      case VCC_TYPE_ETH:
			  if (atm_check_rfc1493_llc_header(p) != 0) {
				 atmprintf("Warning: LLC header mismatch\n");
				 vs->RFC1493_headermismatches++;
			  }
#ifdef PERFORMANCE_COUNTER 
{
LARGE_INTEGER t;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
DbgPrint("%I64u *IN* ATM << Rx\n", *((__int64*)p));
}
#endif	
			  atm_strip_rfc1483_llc_header(p);
	          if (vc && vc->handle_reassembled_packet)
	             (*vc->handle_reassembled_packet)(vc, PACKETDATA(p), PACKETLEN(p));
			  break;
	      case VCC_TYPE_PPP:
			  if (atm_check_rfc2364_llc_header(p) != 0) 
				  vs->RFC2364_headermismatches++;
			  atm_strip_rfc2364_llc_header(p);
												/* fall */
		  case VCC_TYPE_PPP_SIMPLE:
	          if (vc && vc->handle_reassembled_packet)
	             (*vc->handle_reassembled_packet)(vc, PACKETDATA(p), PACKETLEN(p));
			  break;
	   }
	   vs->rcvd_packets++;
	}
	PACKETFREE(p);
}

/* --------------------------------------------------------------- */


void ATM_RxIrqHandler(unsigned char *p)
{
	struct atmhead h;
    int atmtype;
	ATM_VCC *vc = vclist;

	if (!vc) return;
	if (!p) { atm_stat.rx_internal_error_value++; return; }

	atm_stat.rcvd_cells++;
		
	if (vc->type == VCC_TYPE_TRANSPARENT) {
		if (vc->handle_reassembled_packet) (*vc->handle_reassembled_packet)(vc, p, ATM_CELL_LENGTH );
		return;	
	}
#if 0
	dumpcell(p, 0);		
#endif
	atmheader_decode(p, &h);
	if (!atmheader_hec_ok(p)) {
		atm_stat.rcvd_hec_errors++;
		atmprintf( "atm_process_cell:ERROR: hec is wrong\n");
		return;
	}
#ifdef CELLDUMP
	atmcelldump("RECV", p, h.vpi, h.vci);
#endif
	atmtype = atmcell_type(&h);
	if (atmtype < 0 || atmtype >= DIM(atmcellinfo)) {
		atm_stat.rcvd_illegal_cells++;	
		atmprintf( "atm_process_cell: ERROR: illegal cell\n");
		return;
	}
#ifdef PERFORMANCE_COUNTER 
{
LARGE_INTEGER t;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
DbgPrint("%I64u *IN* ATM cell\n", *((__int64*)p));
}
#endif			  

	atmcellinfo[atmtype].process(&h,p+5);
}


void ATM_Init(
	void *(*malloc_func_arg)(size_t size),
	void (*free_func_arg)(void *ptr),
	void (*TxTrigger)(void),
	void (*SetTimer)(unsigned Time, unsigned char Context),
	void (*StopTimer)(void)
	)
{
	CA_PRINTF("ATM: ======= VERSION: %s ========\n", version);
	OAM_init();
    AAL5_init();
    output_atmcell_func = atm_buffer_cell;
    ATM_malloc_func = malloc_func_arg;
    ATM_free_func = free_func_arg;
	starttimer_func = SetTimer;
	stoptimer_func = StopTimer;
	TxTrigger_func = TxTrigger;
	memset(&atm_stat, 0, sizeof (ATM_STATISTIC)); 
	memset(&atmtxdata, 0, sizeof (ATMTxDATA));
}

void ATM_DeInit(void) 
{
	ATM_VCC **pp, *vc;
	for (pp = &vclist; *pp; ) {
		vc = *pp;   
		*pp = (*pp)->next;
		if (ATM_free_func) (*ATM_free_func)(vc);
	}
    output_atmcell_func = 0;
    ATM_malloc_func = 0;
    ATM_free_func = 0;
	TxTrigger_func = 0;
	starttimer_func = 0;
	stoptimer_func = 0;
}

// =============================================================================================
//			 Dies sind die Interface_Routinen fuer das CAPI
// =============================================================================================

static void atm_buffer_cell(BYTE buf[ATM_CELL_LENGTH], int Type) {
	ATMTxDATA *atx = &atmtxdata;
	ATMCELLS  *c=  &atx->atmcells[atx->atmhead]; 

	if (Type == OAM_CELL ) { // OAM oder special cells
		memcpy(c->data, buf, ATM_CELL_LENGTH);
		atx->atmhead = (atx->atmhead+1) & (ATM_ROUNDROBIN_SIZE -1);
		if(TxTrigger_func) 
			(*TxTrigger_func)();
		return;
	}
	// Userdata: Wenn bei AAL5 LastCell signalisiert wird, wird der Buffer gelockt.
	// Die ATM-Cellen muessen dann erst abgeholt werden.
	if (atx->locked4data) {
		atm_stat.tx_internal_error_value++;
		return;
	}

	memcpy(c->data, buf, ATM_CELL_LENGTH);
	atx->atmhead = (atx->atmhead+1) & (ATM_ROUNDROBIN_SIZE -1);
	if  ( (buf[3] & 0xf) >> 1 & 0x01) {	// PT: AAL5 last cell indication
		atx->locked4data = 1;
#ifdef PERFORMANCE_COUNTER 
{
LARGE_INTEGER t;
int cellcnt=0;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
if (atx->atmhead > atx->atmtail) cellcnt =  atx->atmhead - atx->atmtail;
else cellcnt=atx->atmhead+ATM_ROUNDROBIN_SIZE-atx->atmtail;
DbgPrint("%I64u *OUT* ATM >> atm_buffer_cell - Packet ist bereitgestellt\n          No. of Cells=%d\n", *((__int64*)p), cellcnt);
}
#endif			  
	
	}
}

// -------------------------------------------------------------------
_cstruct ATM_ManuRequest(_cstruct Req)
{
	BYTE *p = Req;
	USHORT len;

    atmprintf("ATM_MANU_REQ:  len = %d type=%d\n", Req[0], *((ULONG *)&Req[1]) );

	if (!Req[0])  return Req;
    if (Req[0] < 0xFF) { /* Laenge des Buffers auslesen */
		len = Req[0];
		p++;
	} else {
		len = (Req[2] << 8) | Req[1];
		p += 3;	
	}
	/* _cstruct: Byte 0: Laenge, wenn < 255
	 *			 ( Byte 1: Laenge Lowbyte )
	 *			 ( Byte 2: Laenge Highbyte )
	 *			 anschliessend 4 Byte ID
	 *			 Payload (=Statistik)
     */
	if (*(ULONG *)p == LM_ATM_STATISTIC ) {
		if (len < (sizeof (ATM_STATISTIC)+sizeof(ULONG)) ) { 
			Req[0] = 0; /* Fehler: uebergebener Buffer zu klein */
			return Req;
		}
		p = &Req[0];
		if ((sizeof(ATM_STATISTIC)+sizeof(ULONG)) < 255) {
	        *p++ = sizeof(ATM_STATISTIC)+sizeof(ULONG);
	    }  else   {
	        *p++ = 0xFF;
		    *p++ = (sizeof(ATM_STATISTIC)+sizeof(ULONG)) & 0xFF;
			*p++ = ((sizeof(ATM_STATISTIC)+sizeof(ULONG)) >> 8) & 0xFF;
		}
		*(ULONG *)p = LM_ATM_STATISTIC;
		memcpy(p+sizeof(ULONG), &atm_stat, sizeof(ATM_STATISTIC));
		return Req;
	}

	else if (*(ULONG *)p == LM_VCC_STATISTIC) {
		/* ACHTUNG: es wird jetzt nur die Statistik des ersten VCC zurueckgegeben. Es können aber
		 * aber mehrere VCC existieren.
		 */

		ATM_VCC *vc = 0;
		ATM_VCC **pp;

		for (pp = &vclist; *pp; pp = &(*pp)->next) {
			if ( (*pp)->vpi != VPI_WAZ ) {
				vc = *pp;
				break;
			}
		}
		if (!vc || len < sizeof (VCC_STATISTIC)+sizeof(ULONG) ) {
			Req[0] = 0; /* Fehler: WAZuebergebener Buffer zu klein */
			return Req;
		}
		p = &Req[0];
		if ((sizeof(VCC_STATISTIC)+sizeof(ULONG)) < 255) {
	        *p++ = sizeof(VCC_STATISTIC)+sizeof(ULONG);
	    }  else   {
	        *p++ = 0xFF;
		    *p++ = (sizeof(VCC_STATISTIC)+sizeof(ULONG)) & 0xFF;
			*p++ = ((sizeof(VCC_STATISTIC)+sizeof(ULONG)) >> 8) & 0xFF;
		}
		*(ULONG *)p = LM_VCC_STATISTIC;
		memcpy(p+sizeof(ULONG), &vc->vcc_stat, sizeof(VCC_STATISTIC));
		return Req;
	} 
	else {
		Req[0] = 0; /* Fehler */
		return Req;
	}
}

// -------------------------------------------------------------------

/* 
 * Uebergabe der ATM-Zellen an die CAPI
 * Return: -1 keine Zellen mehr vorhanden
 *          0 Zelle wird uebergeben, weitere Zellen vorhanden
 *          1 Zelle wird uebergeben, keine weitere Zellen vorhanden
 */

int ATM_TxIrqHandler (unsigned char * Data) {

	ATMTxDATA   *atx = &atmtxdata;
	ATMCELLS    *c   = &atx->atmcells[atx->atmtail];
	
	if (!Data) { atm_stat.tx_internal_error_value++; return -1; }

	if (atx->atmhead == atx->atmtail) { 
		atx->locked4data = 0;
		return -1; // keine Daten
	}
	memcpy(Data, c->data, ATM_CELL_LENGTH);
	atx->atmtail = (atx->atmtail+1) & (ATM_ROUNDROBIN_SIZE -1);
	if (atx->atmhead == atx->atmtail) {
		atx->locked4data = 0;
#ifdef PERFORMANCE_COUNTER 
{
LARGE_INTEGER t;
void *p=&t;
t=KeQueryPerformanceCounter(NULL);
DbgPrint("%I64u *OUT* ATM >> ATM_TxIrqHandler Packet ist abgeholt - buffer now released\n", *((__int64*)p));
}
#endif			  

		return 1;
	}
	return 0;		
	
}

#else
#ifndef __linux__
#pragma warning(disable:4206)    /* Warnung bezgl. leerer Datei unterdrücken */
#endif/*--- #ifndef __linux__ ---*/
#endif /*--- #ifdef ATM ---*/
