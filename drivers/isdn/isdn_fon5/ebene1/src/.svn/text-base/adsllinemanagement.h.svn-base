/*===========================================================================*\
	LMAA - Line Management for AVM ADSL ;-)
	---------------------------------------

	Aufbau der Line Management Kommunikation: 
		+-------------+------------------------+-------------------------+
		| MSG_PC_COMM | <LineManagementHeader> |        <Struktur>       |
		+ - - - - - - + - - - - - - - - - - - -+ - - - - - - - - - - - - +
		|   4 Byte    |         4 Byte         | sizeof(<Struktur>) Byte |
		+-------------+------------------------+-------------------------+
		Ein Request erfolgt wie oben, allerdings ohne die <Struktur>.

	Autonom gesendete Strukturen:
		LmParameterAndIds:	bei Erreichen von Showtime
		LmCarriers:			bei Erreichen von Showtime
		LmStatistic:		bei Retrain
		LmState:			bei jeder Statusaenderung
		LmAtmStatistic:     nie
		LmVccStatistic:     nie
		LmDebug:			beliebig (je nach Notwendigkeit)

	Version		Date			Comment
	1.00		01.12.2000		erste offizielle Version
	1.01		06.12.2000		struct LmCarriers um fPilotUS, fPilotDS
								ergaenzt
	1.02		10.01.2001		struct LmParameterAndIds geaendert
	1.03		11.01.2001		die Erweiterung von Roland wieder im Bauch
	1.03		01.02.2001		struct LmCarriers um SNR (DS) erweitert

	Created:		13.11.2000	by	-sb-
	Last Update:	01.02.2001	by	-sb-
\*===========================================================================*/
#ifndef LINEMANAGEMENT_H
#define LINEMANAGEMENT_H

/*---------- Line Management Header -----------------------------------------*/
#define LM_PARAMETER_IDS	1
#define LM_CARRIERS			2
#define LM_STATISTIC		3
#define LM_STATE			4

#define LM_ATM_STATISTIC	8   // globale Statistik im ATM-Stack
#define LM_VCC_STATISTIC	9	// VCC-Statistik im ATM-Stack
#define LM_DEBUG			10

/*---------- Modem Line Failures bits 31..24 (jeweils 1 bit) ----------------*/
#define MLF_HER		(1UL<<31)	/* Hardware Error: vin_err || vout_err || iic_ssi_err */
#define MLF_LOS		(1UL<<30)	/* Loss Of Signal */
#define MLF_LOF		(1UL<<29)	/* Loss Of Frame */
#define MLF_LPR		(1UL<<28)	/* Loss Of Power */
#define MLF_NCD_I	(1UL<<27)	/* No Cell Delineation failure interleave buffer */
#define MLF_NCD_F	(1UL<<26)	/* No Cell Delineation failure fast buffer */
#define MLF_LCD_I	(1UL<<25)	/* Loss of Cell Delineation failure interleave buffer */
#define MLF_LCD_F	(1UL<<24)	/* Loss of Cell Delineation failure fast buffer */

/*---------- Modem Line bits 23..8 ------------------------------------------*/
/* werden bisher nicht genutzt */

/*---------- Modem Line States bits 7..0 (alle 8 bit) -----------------------*/
#define   MODEM_STARTED						1
#define   MODEM_SYNCED						2
#define   MODEM_SELFTEST_FAILED				3
#define   MODEM_RETRAIN						4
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
struct LmParameterAndIds
/*---------------------------------------------------------------------------*/
{
	/* werden am Anfang einmal ausgehandelt */
	unsigned int	KBitrateUS;				/* in KBit/s */
	unsigned int	KBitrateDS;				/* in KBit/s */
	unsigned int	AttainableKBitrateUS;	/* in KBit/s */
	unsigned int	AttainableKBitrateDS;	/* in KBit/s */
	unsigned int 	TrellisUsed;			/* bool */
	unsigned int	EchoCancellationUsed;	/* bool */
#if 0
	unsigned int	usedConfiguration;		/* & 0x0f = 0x01,0x02,0x04,0x08 option upstream   */
											/* & 0xf0 = 0x10,0x20,0x40,0x80 option downstream */
	unsigned char	proposedConfigurationData[4][30];	/* dezimal */
#else
	unsigned int	US_FastUsed;				/* bool */
	unsigned int	US_DatabytesPerSymbol;		/* dezimal */
	unsigned int	US_CheckbytesPerCodeword;	/* dezimal */
	unsigned int	US_SymbolsPerCodeword;		/* dezimal */
	unsigned int	US_InterleaveDepth;			/* dezimal */
	unsigned int	DS_FastUsed;				/* bool */
	unsigned int	DS_DatabytesPerSymbol;		/* dezimal */
	unsigned int	DS_CheckbytesPerCodeword;	/* dezimal */
	unsigned int	DS_SymbolsPerCodeword;		/* dezimal */
	unsigned int	DS_InterleaveDepth;			/* dezimal */
#endif
	unsigned int	remoteVendorId;			/* hex */
	unsigned int	remoteVersionNumber;	/* hex */

	unsigned int	localVendorId;			/* hex */
	unsigned int	localVersionNumber;		/* hex */
	unsigned char	localSerialNumber[32];	/* hex */
};

/*---------------------------------------------------------------------------*/
struct LmCarriers
/*---------------------------------------------------------------------------*/
{
	unsigned int	fPilotUS;	/* Freq des US-Pilots [1, 63], 0: kein Pilot */
	unsigned int	fPilotDS;	/* Freq des DS-Pilots [1,255], 0: kein Pilot */
	/* koennen sich in der Datenphase durch AOC-Bitswap aendern */
	unsigned char	bitsPerCarrierUS[64];	/* dezimal 0,2,3,..,15 */
	unsigned char	bitsPerCarrierDS[256];	/* dezimal 0,2,3,..,15 */
	unsigned long	nsrPerCarrierDS[256];
	     /* SNRnormiert[i] = 20*log10(nsrPerCarrierDS[0]/nsrPerCarrierDS[i]) */
};

/*---------------------------------------------------------------------------*/
struct LmStatistic
/*---------------------------------------------------------------------------*/
{
	/* aendern sich in der Datenphase */
	int				SNRmargin;				/* in 0.5 dB => [-64,+63.5] dB */
	unsigned int	Attenuation;			/* in 0.5 dB => [+ 0,+63.5] dB */
	/*---------- ATM Cell Counter -------------------------------------------*/
	unsigned long	IdleCellsSended;		/* zellenorientierter Zaehler */
	unsigned long	IdleCellsReceived;		/* zellenorientierter Zaehler */
	unsigned long	DataCellsSended;		/* zellenorientierter Zaehler */
	unsigned long	DataCellsReceived;		/* zellenorientierter Zaehler */
	/*---------- Anomaly Counter --------------------------------------------*/
	unsigned long	remoteAnomalyCnt[10];	/* superframeorientierte Zaehler */
	unsigned long	localAnomalyCnt[10];	/* superframeorientierte Zaehler */
};

/*---------------------------------------------------------------------------*/
struct LmState
/*---------------------------------------------------------------------------*/
{
	/* aendert sich in der Datenphase */
	unsigned long	ModemStateAndFailures;
};

/*---------------------------------------------------------------------------*/
struct LmDebug
/*---------------------------------------------------------------------------*/
{
	/* aendert sich in der Datenphase */
	long	ReservedForDebug[10];
};

// -------------------------------------------------------------------------------
// globale ATM - Statistik im ATM-Stack
// -------------------------------------------------------------------------------

typedef struct ATM_Statistic {
	unsigned long rcvd_cells;				// alle empfangenen Zellen
	unsigned long rcvd_usercells;			// Celltypes: 
	unsigned long rcvd_idlecells;
	unsigned long rcvd_meta_signallings;
	unsigned long rcvd_general_broadcast_signallings;
	unsigned long rcvd_p2p_signallings;
	unsigned long rcvd_invalid_patterns;
	unsigned long rcvd_segment_oam_f4;
	unsigned long rcvd_end2end_oam_f4;
	unsigned long rcvd_segment_oam_f5;
	unsigned long rcvd_end2end_oam_f5;
	unsigned long rcvd_reserved_traffic;
	unsigned long rcvd_reserved_future;
	unsigned long rcvd_illegal_cells;
	unsigned long rcvd_hec_errors;			// ATM-Checksummenfehler
	unsigned long rcvd_unassigned_vcc_cells;// Zellen, die keinem VCC zugeordnet werden koennen
	unsigned long sent_cells;				// alle gesendeten Zellen
	unsigned long sent_usercells;			// Celltypes:
	unsigned long sent_meta_signallings;
	unsigned long sent_general_broadcast_signallings;
	unsigned long sent_p2p_signallings;
	unsigned long sent_segment_oam_f4;
	unsigned long sent_end2end_oam_f4;
	unsigned long sent_segment_oam_f5;
	unsigned long sent_end2end_oam_f5;
	unsigned long rx_internal_error_value;
	unsigned long tx_internal_error_value;
} ATM_STATISTIC;


// -------------------------------------------------------------------------------
// Statistik pro virtueller ATM-Connection (VCC)
// -------------------------------------------------------------------------------

typedef struct VCC_Statistic {
	unsigned short vpi;
	unsigned short vci;
	unsigned long rcvd_cells;				// alle empfangenen Zellen auf diesem VCC
	unsigned long sent_cells;				// alle gesendeten Zellen auf diesem VCC
	unsigned long rcvd_packets;			// alle empfangenen Pakete auf diesem VCC
	unsigned long sent_packets;				// alle gesendeteten Pakete auf diesem VCC 
	unsigned long lost_packets;		
	unsigned long internal_packeterrors;	// interne Packet-Fehler
	unsigned long resyncs;					// triggern auf neuen Paketbeginn
	unsigned long AAL5_crc_errors;
	unsigned long AAL5_len_errors;			// uebergebene Laenge stimmt nicht mit Paketlaenge ueberein
	unsigned long AAL5_size_errors;			// Packet groesser Max-Size
	unsigned long RFC1493_headermismatches;	
	unsigned long RFC2364_headermismatches;
} VCC_STATISTIC;

/*
 *	ToDo: OAM - Statistik
 */

#endif /* !LINEMANAGEMENT_H */

/*===== end of file =====*/
