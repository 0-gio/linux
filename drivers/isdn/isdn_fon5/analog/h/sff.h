/*=====================================================================*\
	STRUCTURED FAX FORMAT
\*=====================================================================*/
#ifndef SFF_H
#define SFF_H

/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
/*---------------------------------------------------------------------*/
#define STANDARD_VER_RES	0	/*  98 lpi  Standard */
#define FEIN_VER_RES		1	/* 196 lpi  Fein     */
#define HOCHFEIN_VER_RES	2	/* 392 lpi  Hochfein */

#define STANDARD_HOR_RES	0	/* 203 dpi  Standard */

#define MH_CODING		0

typedef struct ff
{	unsigned char	Kennung[4]; /*unsigned long */
	unsigned char	Version;
	unsigned char	reserved;
	unsigned short	userInfo;
	unsigned short	numPages;
	unsigned short	firstPage;
	unsigned char	lastPage[4];
	unsigned char	fileSize[4];
	unsigned char	ID[8];
} SFF_HEADER;


#define SFFID		"Sfff"	/* 0x66666653l */

/*---------------------------------------------------------------------*/
/*----- PROTOTYPES ----------------------------------------------------*/
/*---------------------------------------------------------------------*/
void	SFFpageHeader	( T30PARAMS *tp, int lastPage );
void	SFFwriteLine	( T30PARAMS *tp, int len, int err, int leer );
#endif
