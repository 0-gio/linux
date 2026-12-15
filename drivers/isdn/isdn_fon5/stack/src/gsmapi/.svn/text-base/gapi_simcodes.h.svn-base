/*--------------------------------------------------------------------------------------*\

  $Header: //avm-fs01/entwicklung/basis/generierung/isdn protokollstacks/src/rcs/gsmapi/gapi_simcodes.h 1.1 2004/01/26 12:01:49Z mpommerenke Exp $

  $Id: gapi_simcodes.h 1.1 2004/01/26 12:01:49Z mpommerenke Exp $

  $Log: gapi_simcodes.h $
  Revision 1.1  2004/01/26 12:01:49Z  mpommerenke
  Initial revision
  Revision 1.5  2001/08/10 13:19:11Z  broesicke
  Zwischenstand 10.08.01
  Revision 1.4  2001/07/26 12:35:20Z  broesicke
  Update Sim Data implementiert
  Revision 1.3  2001/06/26 11:42:13Z  broesicke
  Zwischenstand ReadSimData
  Revision 1.2  2001/06/19 07:02:37Z  broesicke
  Zwischenstand für Abgleich mit R. Schieck
  Revision 1.1  2001/06/07 08:28:14Z  broesicke
  Initial revision
  Revision 1.2  2001/05/18 08:43:48Z  broesicke
  SI_GENERIC_CMD
  Revision 1.1  2001/05/15 09:01:37Z  broesicke
  Initial revision

\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
 * Codes wich are used to access the files on the sim
\*-------------------------------------------------------------------------------------*/

#ifndef _GAPI_SIMCODES_H_
#define _GAPI_SIMCODES_H_

#ifndef NDEBUG
#define DEBUG_GAPI_SIMCODES
#endif /* NDEBUG */

/*-------------------------------------------------------------------------------------*\
 * commands for the sim
\*-------------------------------------------------------------------------------------*/

enum _SimCmdTableIdx {
	CMD_SELECT,
	CMD_STATUS,
	CMD_READ_BINARY,
	CMD_UPDATE_BINARY,
	CMD_READ_RECORD,
	CMD_UPDATE_RECORD,
	CMD_SEEK,
	CMD_INCREASE,
	CMD_VERIFY_CHV,
	CMD_CHANGE_CHV,
	CMD_DISABLE_CHV,
	CMD_ENABLE_CHV,
	CMD_UNBLOCK_CHV,
	CMD_INVALIDATE,
	CMD_REHABILITATE,
	CMD_GSM_ALGORITHM,
	CMD_SLEEP,
	CMD_GET_RESPONSE,
	CMD_TERMINAL_PROFILE,
	CMD_ENVELOPE,
	CMD_FETCH,
	CMD_TERMINAL_RESPONSE,

	CMD_END_OF_TABLE
};

/*-------------------------------------------------------------------------------------*\
 * coding of parameter P2 (mode) for READ RECORD 
\*-------------------------------------------------------------------------------------*/

#define NEXT_RECORD		02
#define PREVIOUS_RECORD 03
#define ABSOLUTE_MODE	04


/*-------------------------------------------------------------------------------------*\
 * type for table of reference EF -> DF
\*-------------------------------------------------------------------------------------*/

#pragma pack(push, pack_gapi_simcodes, 1)

/*--- Types of files, see GSM 11.11,9.3 ---*/
enum _EleFileTypes 
{
	EF_TRANSPARENT	=  0, 
	EF_LINEAR_FIXED =  1,
	EF_CYCLIC		=  3,
	EF_NO_TYPE		= 0xFF
};

typedef struct {
	unsigned short EF;
	unsigned short DF;
	enum _EFType   FileType;
} tEFChar;

/*-------------------------------------------------------------------------------------*\
 * Constants for command interface
\*-------------------------------------------------------------------------------------*/

#define SI_CMD_CLASS_GSM 0xA0

typedef enum {
	SIM_CMD_NONE,
	SIM_CMD_SEND,
	SIM_CMD_RECEIVE,
	SIM_CMD_SEND_RECEIVE
} T_SIM_CMD_TYPE;


typedef struct {
	enum _SimCmdTableIdx SimCmdTableIdx;
	unsigned char	InstructionCode;
	unsigned char	P1;
	unsigned char	P2;
	unsigned char	P3;
	T_SIM_CMD_TYPE	Type;
} T_SIM_CMD;

/*-------------------------------------------------------------------------------------*\
 * types for accessing the header and the trailer
\*-------------------------------------------------------------------------------------*/
typedef struct _GAPI_CMD_APDU_HEADER {				/*--- header content of an APDU command to Sim ---*/
	unsigned char	ClassOfInstructions;
	unsigned char	InstructionCode;
	unsigned char	P1;
	unsigned char	P2;
	unsigned char	LengthOfData;
} GAPI_CMD_APDU_HEADER;

typedef struct _GAPI_RSP_APDU_TRAILER {			/*--- trailer content of an APDU response from Sim ---*/
	unsigned char	StatusWord1;
	unsigned char	StatusWord2;
} GAPI_RSP_APDU_TRAILER;

#pragma pack(pop, pack_gapi_simcodes, 1)

/*-------------------------------------------------------------------------------------*\
 * exported functions
\*-------------------------------------------------------------------------------------*/

#ifdef __cplusplus
extern "C"
{
#endif 

extern int GetApduHeader( GAPI_CMD_APDU_HEADER *CmdApduHeader, 
			  enum _SimCmdTableIdx SimCmdTableIdx,
			  unsigned char P1,
			  unsigned char P2,
			  unsigned char Length
			  );

extern unsigned GetParentFileId( unsigned EleFileId );
extern unsigned CheckElementaryFileId( unsigned short EleFileId );
extern unsigned CheckDedicatedFileId( unsigned short DedFileId );
extern unsigned GetTypeEleFile( unsigned EleFileId );


#ifdef __cplusplus
}
#endif

#endif /* _GAPI_SIMCODES_H_ */