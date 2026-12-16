/*---------------------------------------------------------------------------*\
 *
 * $Id: linemanagement.h 1.1 2003/07/31 08:59:13Z NPansch Exp $
 *
 * $Log: linemanagement.h $
 * Revision 1.1  2003/07/31 08:59:13Z  NPansch
 * Initial revision
 *
\*---------------------------------------------------------------------------*/

/*===========================================================================*\
	LMAA - Line Management for AVM ADSL ;-)
	---------------------------------------

	Aufbau der Line Management Kommunikation (bis v1.04): 
		+-------------+------------------------+-------------------------+
		| MSG_PC_COMM | <LineManagementHeader> |        <Struktur>       |
		+ - - - - - - + - - - - - - - - - - - -+ - - - - - - - - - - - - +
		|   4 Byte    |         4 Byte         | sizeof(<Struktur>) Byte |
		+-------------+------------------------+-------------------------+
		Ein Request erfolgt wie oben, allerdings ohne die <Struktur>.

	Autonom gesendete Strukturen:
		LmIdent:			bei Erreichen von Showtime
		LmParameters:		bei Erreichen von Showtime
		LmCarriers:			bei Erreichen von Showtime
		LmStatistic:		bei Retrain
		LmState:			bei jeder Statusaenderung
		LmDebug:			beliebig (je nach Notwendigkeit)

	Version		Date			Comment
	1.00		01.12.2000		erste offizielle Version
	1.01		06.12.2000		struct LmCarriers um fPilotUS, fPilotDS
								ergaenzt
	1.02		10.01.2001		struct LmParameterAndIds geaendert
	1.03		01.02.2001		struct LmCarriers um SNR (DS) erweitert
	1.04		26.03.2001		struct LmCarriers um Min/MaxCarrier erweitert;
								struct LmParameterAndIds geaendert
	1.05		03.04.2001		umgestellt auf neue Protokollspezifikation

	Created:		13.11.2000	by	-sb-
	Last Update:	12.06.2001	by	-sb-
\*===========================================================================*/
#ifndef LINEMANAGEMENT_H
#define LINEMANAGEMENT_H

/*---------- Modem Line Failures bits 31..28 (jeweils 1 bit) ----------------*/
#define MLF_HER		(1UL<<31)	/* Hardware Error: vin_err || vout_err || iic_ssi_err */
#define MLF_LOS		(1UL<<30)	/* Loss Of Signal */
#define MLF_LOF		(1UL<<29)	/* Loss Of Frame */
#define MLF_LPR		(1UL<<28)	/* Loss Of Power */

/*---------- Modem Line bit 27 ----------------------------------------------*/
#define ATM_OPEN	(1UL<<27)	/* ATM Open */

/*---------- Modem Line bits 26..8 ------------------------------------------*/
/* werden bisher nicht genutzt */

/*---------- Modem Line States bits 7..0 (alle 8 bit) -----------------------*/
#define   MODEM_STARTED						1
#define   MODEM_SYNCED						2
#define   MODEM_SELFTEST_FAILED				3
#define   MODEM_RETRAIN						4
#define   MODEM_KABELRAUS					5
#define   MODEM_DATAPHASE					8

#define   MODEM_RETRAIN_OPTIONS_FAILED      16
#define   MODEM_RETRAIN_TIMEOUT             17
#define   MODEM_RETRAIN_WRONG_CRC           18
#define   MODEM_RETRAIN_LOF                 19
#define   MODEM_RETRAIN_LOS                 20
#define   MODEM_RETRAIN_BITSRATE_TOO_HIGH   21
#define   MODEM_RETRAIN_SELFTEST            22

/*---------- defines zur Identifizierung der Anomaly Counter ----------------*/
#define LOCALCNT_CRC_I		localAnomalyCnt[0]
#define LOCALCNT_FEC_I		localAnomalyCnt[1]
#define LOCALCNT_CRC_F		localAnomalyCnt[2]
#define LOCALCNT_FEC_F		localAnomalyCnt[3]
#define LOCALCNT_LOS		localAnomalyCnt[4]
#define LOCALCNT_SEF		localAnomalyCnt[5]
#define LOCALCNT_NCD_I		localAnomalyCnt[6]
#define LOCALCNT_NCD_F		localAnomalyCnt[7]
#define LOCALCNT_HEC_I		localAnomalyCnt[8]
#define LOCALCNT_HEC_F		localAnomalyCnt[9]

#define REMOTECNT_CRC_I		remoteAnomalyCnt[0]
#define REMOTECNT_FEC_I		remoteAnomalyCnt[1]
#define REMOTECNT_CRC_F		remoteAnomalyCnt[2]
#define REMOTECNT_FEC_F		remoteAnomalyCnt[3]
#define REMOTECNT_LOS		remoteAnomalyCnt[4]
#define REMOTECNT_SEF		remoteAnomalyCnt[5]
#define REMOTECNT_NCD_I		remoteAnomalyCnt[6]
#define REMOTECNT_NCD_F		remoteAnomalyCnt[7]
#define REMOTECNT_HEC_I		remoteAnomalyCnt[8]
#define REMOTECNT_HEC_F		remoteAnomalyCnt[9]



/*---------------------------------------------------------------------------*/
#define DSL_CMD_OPEN		0x0100
#define DSL_CMD_CLOSE		0x0101
#define DSL_CMD_STATUS		0x0102
#define DSL_CMD_MACADR		0x0103
#define DSL_CMD_DYING_GASP	0x0104

/*---------------------------------------------------------------------------*/
#define TXCMD_STATUS		  1
#define TXCMD_OPEN			  2
#define TXCMD_CLOSE			  4
#define TXCMD_MACADR		  8
#define TXCMD_OPEN_ADSL		 16
#define TXCMD_CLOSE_ADSL	 32

/*---------- Services -------------------------------------------------------*/
#define LM_RELEASE			0x00
#define LM_LISTEN			0x01
#define LM_REQ_IDENT		0x02
#define LM_REQ_PARAMETERS	0x03
#define LM_REQ_CARRIERS		0x04
#define LM_REQ_STATISTIC	0x05
#define LM_REQ_ALL			0x07

/*---------- Used Standards -------------------------------------------------*/
#define NORM_ANSI_POTS		1
#define NORM_ANSI_ISDN		2
#define NORM_GDMT_ANNEXA	3
#define NORM_GDMT_ANNEXB	4
#define PROP_ALCATEL		5
#define PROP_TI				6
//#define PROP_ADI			7

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
typedef struct _LmState {
    unsigned int Status : 8;            /*--- Status ---*/
    unsigned int ReservedToNull : 8;    /*--- 8- 15  muessen 0 sein ---*/
    unsigned int Reserved : 11;         /*--- 15 - 26  werden bisher nicht genutzt ---*/
    unsigned int ATMOpen : 1;           /*--- (1UL<<27)   ATM Open ---*/
    unsigned int LossOfPower : 1;       /*--- (1UL<<28)   Loss Of Power ---*/
    unsigned int LossOfFrame : 1;       /*--- (1UL<<29)   Loss Of Frame ---*/
    unsigned int LossOfSignal : 1;      /*--- (1UL<<30)   Loss Of Signal ---*/
    unsigned int HardwareError : 1;     /*--- (1UL<<31)   Hardware Error: vin_err || vout_err || iic_ssi_err ---*/
} t_LmState;

/*---------------------------------------------------------------------------*/
typedef struct _LmIdent
/*---------------------------------------------------------------------------*/
{
	/* werden am Anfang einmal ausgehandelt */
	unsigned short	UsedStandard;
	unsigned char	remoteVendorId[8];		/* hex */
	unsigned char	remoteVersionNumber[2];	/* hex */
	unsigned char	localVendorId[8];		/* hex */
	unsigned char	localVersionNumber[4];	/* hex */
	unsigned char	localSerialNumber[32];	/* hex */
} t_LmIdent;

/*---------------------------------------------------------------------------*/
typedef struct _LmParameters
/*---------------------------------------------------------------------------*/
{
	/* werden am Anfang einmal ausgehandelt */
	unsigned short	AttainableKBitrateUS;			/* in KBit/s */
	unsigned short	AttainableKBitrateDS;			/* in KBit/s */
	short			UsedOptionUS;					/* [-1,3] */
	short			UsedOptionDS;					/* [-1,3] */
	unsigned char	US_FastUsed[4];					/* bool */
	unsigned short	US_DatabytesPerSymbol[4];		/* dezimal */
	unsigned char	US_CheckbytesPerCodeword[4];	/* dezimal */
	unsigned char	US_SymbolsPerCodeword[4];		/* dezimal */
	unsigned short	US_InterleaveDepth[4];			/* dezimal */
	unsigned char	DS_FastUsed[4];					/* bool */
	unsigned short	DS_DatabytesPerSymbol[4];		/* dezimal */
	unsigned char	DS_CheckbytesPerCodeword[4];	/* dezimal */
	unsigned char	DS_SymbolsPerCodeword[4];		/* dezimal */
	unsigned short	DS_InterleaveDepth[4];			/* dezimal */
} t_LmParameters;

/*---------------------------------------------------------------------------*/
typedef struct _LmCarriers
/*---------------------------------------------------------------------------*/
{
	unsigned short	fPilotUS;	/* Freq des US-Pilots [1, 63], 0: kein Pilot */
	unsigned short	fPilotDS;	/* Freq des DS-Pilots [1,255], 0: kein Pilot */
	/* koennen sich in der Datenphase durch AOC-Bitswap aendern */
	unsigned char	bitsPerCarrierUS[64];	/* dezimal 0,2,3,..,15 */
	unsigned char	bitsPerCarrierDS[256];	/* dezimal 0,2,3,..,15 */
	unsigned int	nsrPerCarrierDS[256];
	     /* SNRnormiert[i] = 10*log10(nsrPerCarrierDS[0]/nsrPerCarrierDS[i]) */
} t_LmCarriers;

/*---------------------------------------------------------------------------*/
typedef struct _AtmOamStatistic
/*---------------------------------------------------------------------------*/
{
	/*---------- OAM Cell Counter -------------------------------------------*/
	unsigned int	OAM_F4_Segment_Rx;         /* zellenorientierter Zaehler */
	unsigned int	OAM_F4_Segment_Tx;
	unsigned int	OAM_F5_Segment_Rx;
	unsigned int	OAM_F5_Segment_Tx;
	unsigned int	OAM_F4_End2End_Rx;
	unsigned int	OAM_F4_End2End_Tx;
	unsigned int	OAM_F5_End2End_Rx;
	unsigned int	OAM_F5_End2End_Tx;
} t_AtmOamStatistic;

/*---------------------------------------------------------------------------*/
typedef struct _LmStatistic
/*---------------------------------------------------------------------------*/
{
	/* aendern sich in der Datenphase */
	short			SNRmargin;                /* in 0.5 dB => [-64,+63.5] dB */
	unsigned short	Attenuation;              /* in 0.5 dB => [+ 0,+63.5] dB */
	/*---------- ATM Cell Counter -------------------------------------------*/
	unsigned int	IdleCellsSended;            /* zellenorientierte Zaehler */
	unsigned int	IdleCellsReceived;
	unsigned int	DataCellsSended;
	unsigned int	DataCellsReceived;
	/*---------- Anomaly Counter --------------------------------------------*/
	unsigned int	remoteAnomalyCnt[10];   /* superframeorientierte Zaehler */
	unsigned int	localAnomalyCnt[10];
	/*---------- ATM OAM Cell Counter ---------------------------------------*/
	t_AtmOamStatistic	AtmOamCellCnt;
} t_LmStatistic;

/*---------------------------------------------------------------------------*/
typedef struct _LmDebug
/*---------------------------------------------------------------------------*/
{
	/* aendert sich in der Datenphase */
	int	ReservedForDebug[10];
} t_LmDebug;


#endif /* !LINEMANAGEMENT_H */

/*===== end of file =====*/
