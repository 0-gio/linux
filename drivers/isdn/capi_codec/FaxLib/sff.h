/*---------------------------------------------------------------------*/
/*----- HDLC Blockdefinitionen ----------------------------------------*/
/*---------------------------------------------------------------------*/
#ifndef SFF_H
#define SFF_H
#define SFFID		"Sfff"	/* 0x66666653l */
#define STANDARD_VER_RES	0	/*  98 lpi  Standard */
#define FEIN_VER_RES		1	/* 196 lpi  Fein     */
#define HOCHFEIN_VER_RES	2	/* 392 lpi  Hochfein */
#define STANDARD_HOR_RES	0	/* 203 dpi  Standard */
#define MH_CODING		0
#define WHITE                   0
#define BLACK                   1

#define SFF_FORMAT	0
#define FAX_FORMAT	1
#define PCX_FORMAT	2
#define DCX_FORMAT	3
#define TIF_FORMAT	4
#define ASC_FORMAT	5
#define EXT_FORMAT	6
#define JPEG_FORMAT	19
#define TRANS_FORMAT	7

typedef struct ssf_page
{	unsigned char	vert_res;
	unsigned char	horiz_res;
	unsigned char	coding;
	unsigned char	specials;
	unsigned short	xsize;
	unsigned short	ysize;
	unsigned char	prevPage[4];
	unsigned char	nextPage[4];
} SFF_PAGE;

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

void WriteToFile		( T3x *tp, unsigned char *bb, size_t len );
void WriteByteToFile	( T3x *tp, int bb );
void WriteToFileFinish	( T3x *tp );
void generateSFFbuff	( T3x *tp, unsigned char *bb, int len );
void generateSFFbuffOrJPEG	( T3x *tp, unsigned char *bb, int len );

void DecodeECM_1D( 		T3x *tp, unsigned char *bb, int len );
void DecodeECM_T6( 		T3x *tp, unsigned char *bb, int len );
void DecodeECM_2DnoT6(	T3x *tp, unsigned char *bb, int len );
void EnqJPEG(			T3x *tp, unsigned char *bb, int len );
#endif
