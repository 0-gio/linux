#ifndef FAXPARAM_H
#define FAXPARAM_H

/*---------------------------------------------------------------------*/
/*----- NCPD / NCPI Parameter -----------------------------------------*/
/*---------------------------------------------------------------------*/
#define BAUD_MAX	0
#define BAUD_2400	1
#define BAUD_4800	2
#define BAUD_7200	3
#define BAUD_9600	4
#define BAUD_12000	5
#define BAUD_14400	6

#define SFF_FORMAT	0
#define FAX_FORMAT	1
#define PCX_FORMAT	2
#define DCX_FORMAT	3
#define TIF_FORMAT	4
#define ASC_FORMAT	5
#define EXT_FORMAT	6
#define JPEG_FORMAT	19
#define TRANS_FORMAT	7
#define DATEV_CONDENSED_20    253
#define DATEV_20	      254
#define DATEV_CONDENSED       255

/*---------------------------------------------------------------------*/
/*----- FehlerCodes ---------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define ErrNoRemoteFax	  0x11	/* Gegenstelle kein FAX 		*/
#define ErrTrainFailed	  0x12	/* Training erfolglos			*/
#define ErrRemoteQual	  0x12	/* Ablehnung Gegenseite wg bad Leitung	*/
#define ErrRemoteNotSupp  0x13	/* Transfermode / Polling not supported */
#define ErrRemoteFac	  0x13	/* Modus von Gegenstelle nicht supported*/
#define ErrLineBroken	  0x14	/* Verbindungsabbruch			*/
#define ErrRemoteErr	  0x15	/* Kommandowiederholung erfolglos	*/
#define ErrTXDataUnderRun 0x16	/* SendeDaten zu langsam an Faxmodul	*/
#define ErrRXDataOverflow 0x17	/* Empfangsdaten šberlauf		*/
#define ErrLocalAbort	  0x18	/* lokaler Abbruch durch Benutzer	*/
#define ErrUserBreak	  0x18	/* lokaler Abbruch durch Benutzer	*/

#define ErrFaxInUse	  0x0a	/* lokales Faxmodul belegt		*/
/*---------------------------------------------------------------------*/
/*---- CAPI 1.1 -------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#if 0
#define ErrNotSupported 0x4000
#define ErrNoRemoteFax	0x4001	/* Gegenstelle kein FAX 		*/
#define ErrFaxInUse	0x4002	/* lokales Faxmodul belegt		*/
#define ErrRemoteQual	0x4003	/* Ablehnung Gegenseite wg bad Leitung	*/
#define ErrTrainFailed	0x4004	/* Training erfolglos			*/
#define ErrDataUnderRun 0x4005	/* SendeDaten zu langsam an Faxmodul	*/
#define ErrFaxLocked	0x4006	/* FaxModul gesperrt wg Fehlversuchen	*/
#define ErrUserBreak	0x4007	/* lokaler Abbruch durch Benutzer	*/
#define ErrRemoteErr	0x4008	/* Kommandowiederholung erfolglos	*/
#define ErrLineBroken	0x400a	/* Verbindungsabbruch			*/
#define ErrRemoteFac	0x400b	/* Modus von Gegenstelle nicht supported*/
#define Err5Sec 	0x400c	/* Zeile l„nger als 5 sec		*/
#define Err6SecNoC	0x400d	/* 6 Sek kein Carrier bei Faxempfang	*/
#endif

#endif
