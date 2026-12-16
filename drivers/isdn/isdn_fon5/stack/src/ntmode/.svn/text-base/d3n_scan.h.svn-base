
#ifndef _d3n_scan_h_
#define _d3n_scan_h_

#include "basetype.h"
#include "d3n_const.h"

/*---------------------------------------------------------------------------*/
#define IE_IDENTIFIER(x)              ( (x) [0] )
#define IE_LEN(x)                     ( (x) [1] )

#define IE_CAU_Coding(x)              ( (x) [IE_HEADERLEN + 0] )
#define IE_CAU_Recomm(x)              ( (x) [IE_HEADERLEN + 1] )
#define IE_CAU_Cause(x)               ( (x) [IE_HEADERLEN + 2] )
#define IE_CHI_Ident(x)               ( (x) [IE_HEADERLEN + 0] )
#define IE_CHI_Channel(x)             ( (x) [IE_HEADERLEN + 0] & 0x03)
#define IE_CHI_Exclusive(x)           ( (x) [IE_HEADERLEN + 0] & 0x08)
#define IE_CALLED_Type(x)	          ( (x) [IE_HEADERLEN + 0] )
#define IE_CALLED_Number(x)	        ( & (x) [IE_HEADERLEN + 1] )
#define IE_CALLING_Type(x)	          ( (x) [IE_HEADERLEN + 0] )
#define IE_CALLING_Pres(x)	          ( (x) [IE_HEADERLEN + 1] )
#define IE_CALLING_Number(x)	    ( & (x) [IE_HEADERLEN + 2] )
#define IE_CONNECTED_Type(x)	      ( (x) [IE_HEADERLEN + 0] )
#define IE_CONNECTED_Pres(x)	      ( (x) [IE_HEADERLEN + 1] )
#define IE_CONNECTED_Number(x)	    ( & (x) [IE_HEADERLEN + 2] )
/* für alle Subaddressen */
#define IE_SUBADDRESS_Type(x)         ( (x) [IE_HEADERLEN + 0] )
#define IE_SUBADDRESS_Address(x)    ( & (x) [IE_HEADERLEN + 1] )
#define IE_PRO_Coding(x)              ( (x) [IE_HEADERLEN + 0] )
#define IE_PRO_Desc(x)                ( (x) [IE_HEADERLEN + 1] )
#define IE_BC_Info(x)               ( ( (x) [IE_HEADERLEN + 0] ) & 0x1F)
#define IE_HLC_Ident(x)             ( ( (x) [IE_HEADERLEN + 1] ) & 0x7F)
#define IE_CALL_STATE_Info(x)       ( ( (x) [IE_HEADERLEN + 0] ) & 0x3F)
#define IE_RESTART_IND_Class(x)     ( ( (x) [IE_HEADERLEN + 0] ) & 0x07)
#define IE_FAC_Info(x)              ( & (x) [IE_HEADERLEN + 0] )
#define IE_DISPLAY_Info(x)          ( & (x) [IE_HEADERLEN + 0] )
#define IE_UU_Info(x)               ( & (x) [IE_HEADERLEN + 0] )
#define IE_KEYPAD_Info(x)           ( & (x) [IE_HEADERLEN + 0] )
#define IE_NOTIFY_Desc(x)           ( & (x) [IE_HEADERLEN + 0] )

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned CheckBC            (BYTE *InfoElement);
unsigned CheckCALL_ID       (BYTE *InfoElement);
unsigned CheckCALL_STATE    (BYTE *InfoElement);
unsigned CheckCALLED        (BYTE *InfoElement);
unsigned CheckSUBADDRESS    (BYTE *InfoElement);
unsigned CheckCALLING       (BYTE *InfoElement);
unsigned CheckCAUSE         (BYTE *InfoElement);
unsigned CheckCHI           (BYTE *InfoElement);
unsigned CheckCONN          (BYTE *InfoElement);
unsigned CheckDATE          (BYTE *InfoElement);
unsigned CheckDISP          (BYTE *InfoElement);
unsigned CheckFAC           (BYTE *InfoElement);
unsigned CheckHLC           (BYTE *InfoElement);
unsigned CheckKEYPAD        (BYTE *InfoElement);
unsigned CheckLLC           (BYTE *InfoElement);
unsigned CheckNOT           (BYTE *InfoElement);
unsigned CheckPRO           (BYTE *InfoElement);
unsigned CheckREDIRECTING   (BYTE *InfoElement);
unsigned CheckREDIRECTION   (BYTE *InfoElement);
unsigned CheckREST          (BYTE *InfoElement);
unsigned CheckSEND_COMP     (BYTE *InfoElement);
unsigned CheckUU            (BYTE *InfoElement);


/* D3N_ScanMsg results, Bitmaske */
enum D3N_ScanResult_t_ {
    D3N_SCAN_OK = 0,
    D3N_SCAN_IGNORE_MSG = 1,
    D3N_SCAN_UNKNOWN_MSG = 2,
    D3N_SCAN_UNKNOWN_ELEMENT = 4,
    D3N_SCAN_INVALID_ELEMENT = 8,
    D3N_SCAN_INVALID_MANDATORY_ELEMENT = 16,
    D3N_SCAN_MISSING_MANDATORY_ELEMENT = 32
};
typedef enum D3N_ScanResult_t_ D3N_ScanResult_t;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned D3N_ScanMsg(unsigned MsgLen, BYTE *Msg, D3N_MSGDATA *d3md);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char ExtractCauseValue(unsigned char *CAUSE);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned char ExtractChannelValue(unsigned char *CHI);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_ChannelUsage_t ExtractChannelUsage(BYTE *CHI);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ExtractCallStateValue(unsigned char *CALL_STATE);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned ExtractRestartIndicatorClass(unsigned char *REST);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned InfoElementSize(BYTE *IE);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------*/
#if !defined(NDEBUG)
#include "d3n_scan_debug.h"
#endif

/*---------------------------------------------------------------------------*/
#endif /* #ifndef _d3n_scan_h_ */

