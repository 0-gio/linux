/*=====================================================================*\
	NCPI
	 0	Länge
	 1	Auflösung
	 2	Speed
	 3	Format
	 4	Pages
	 5	Länge StationID = 20
	 6..25	StationID
	26	Anzahl Bad Pages
	27..	Bad Pages
	INFO
\*=====================================================================*/
#ifndef NCPS_H
#define NCPS_H
#ifdef CAPI11
typedef struct faxpar
{
	unsigned char	p[40];
	int	Info;
} FaxPar;

#define MAXBADPAGES 10
typedef struct applPar
{
	unsigned char	parameterlength;
	unsigned char	resolution;
	unsigned char	max_speed;
	unsigned char	format;
	unsigned char	xmit_level;
	unsigned char	stationID[20];
	unsigned char	headLine[32];
	unsigned char	inUse;
} ApplPar;
#else
#define MAXBADPAGES 64
typedef struct FAX_NCPD
{
	int	resolution;
	int	LastResolutionSended;
	int	max_speed;
	int	speed;
	int	format;
	int	xmit_level;
	int	pages;
	char stationID[20+4];
	int	 stationIDLen;
	char headLine[64];
	int	 headLineLen;
	char receivedID[20+4];
	int	 receivedIDLen;
	int	 txPolling;
	int	 rxPolling;
	int	 pollBit;
	int	 RichtungsUmkehr;
	int	 B3proto;
#if 0
	char	badPages[ MAXBADPAGES ];
	int	numBadPages;
#endif
	int	Info;
	int	Initiator;
	int useECM, useT6, use2D, useJBIG, useJPEG;
	int remECM, remT6, rem2D, remJBIG, remJPEG;
	int actECM, actT6, act2D, actJBIG, actJPEG;
	int FillFrames;
#ifdef RD_64KB
	int RemoteIsAVMcontroller;
#endif
	int	inUse;
} FAX_NCPD;

extern	FAX_NCPD	NCPDs[ MAX_CHANNELS ];
#define NCPDheadLineLen(a)	 NCPDs[(a)].headLineLen
#define NCPDgetHeadline(a)	 NCPDs[(a)].headLine
#define NCPDgetStationID(a)	 NCPDs[(a)].stationID
#define NCPDgetLastResolution(a) NCPDs[(a)].LastResolutionSended
#define NCPDgetResolution(a)	 NCPDs[(a)].resolution
#define NCPDtxPolling(a)	 NCPDs[(a)].txPolling
#define NCPDrxPolling(a)	 NCPDs[(a)].rxPolling
#define NCPDpollBit(a)		 NCPDs[(a)].pollBit
#define NCPDgetPages(a) 	 NCPDs[(a)].pages
#define NCPDgetSpeed(a) 	 NCPDs[(a)].speed

/*----- Appl Einstellungen --------------------------------------------*/
#define NCPDuseECM(a) 		NCPDs[(a)].useECM
#define NCPDuse2D(a) 		NCPDs[(a)].use2D
#define NCPDuseT6(a) 		NCPDs[(a)].useT6
#define NCPDuseJPEG(a) 		NCPDs[(a)].useJPEG
#define NCPDuseJBIG(a) 		NCPDs[(a)].useJBIG

/*----- Remote Einstellungen ------------------------------------------*/
#define NCPDremECM(a) 		NCPDs[(a)].remECM
#define NCPDrem2D(a)		NCPDs[(a)].rem2D
#define NCPDremT6(a)		NCPDs[(a)].remT6
#define NCPDremJPEG(a)		NCPDs[(a)].remJPEG
#define NCPDremJBIG(a)		NCPDs[(a)].remJBIG

/*----- Aktuelle Einstellungen ----------------------------------------*/
#define NCPDactECM(a) 		NCPDs[(a)].actECM
#define NCPDact2D(a)		NCPDs[(a)].act2D
#define NCPDactT6(a)		NCPDs[(a)].actT6
#define NCPDactJPEG(a)		NCPDs[(a)].actJPEG
#define NCPDactJBIG(a)		NCPDs[(a)].actJBIG

#define NCPDFileFormat(a)		NCPDs[(a)].format
#define NCPDsetReversedDir(a)	NCPDs[(a)].RichtungsUmkehr
#define NCPDgetReversedDir(a)	NCPDs[(a)].RichtungsUmkehr
#define NCPDsetPollBit(a)	 NCPDs[(a)].pollBit = 1
#define NCPDsetLastResolution(a,b)  NCPDs[(a)].LastResolutionSended=b
#define NCPDsetPages(a,b)	 NCPDs[(a)].pages = b
#define NCPDsetResolution(a,b)	 NCPDs[(a)].resolution = b
#define NCPDsetBaudRate(a,b)	NCPDs[(a)].speed = b
#define NCPD_FILLFRAMES(a)		NCPDs[(a)].FillFrames
#define	NCPDremoteIsAVMcontroller(a) 	NCPDs[(a)].RemoteIsAVMcontroller


#endif
#endif
