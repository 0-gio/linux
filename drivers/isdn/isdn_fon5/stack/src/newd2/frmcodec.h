/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/frmcodec.h 1.4 2006/06/02 08:12:20Z strevisany Exp $

    $Id: frmcodec.h 1.4 2006/06/02 08:12:20Z strevisany Exp $

    $Log: frmcodec.h $
    Revision 1.4  2006/06/02 08:12:20Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.3  2005/06/29 08:38:47Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:35Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:38Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:12:02Z  MPlein
    Neu von Bernd/Nils
    Revision 1.3  2004/12/22 07:47:40Z  broesicke
    LAPB
    Revision 1.2  2004/12/10 11:45:34Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.1  2004/11/18 08:25:28Z  broesicke
    Initial revision
    Revision 1.3  2004/06/03 10:49:45Z  broesicke
    angepasst an struct _kanal_transfer *
    Revision 1.2  2004/06/01 11:49:59Z  broesicke
    Revision 1.1  2004/05/24 08:35:29Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef _D2_PARSER_H
#define _D2_PARSER_H

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(LAPB)
#define ADDR_FIELD_LEN 2
#else
#define ADDR_FIELD_LEN 1
#endif

typedef enum _e_frm_error
{
	FRM_ERR_VALID               = 0, 
	FRM_ERR_TYPE_INVALID        = 1 << 1, 
    FRM_ERR_LEN                 = 1 << 2, 
    FRM_ERR_ILLEGAL_INFO        = 1 << 3,
    FRM_ERR_N201                = 1 << 4,
	FRM_ERR_SAPI                = 1 << 5,
    FRM_ERR_ADDR_LEN            = 1 << 6,
    FRM_ERR_MISSING_INFO        = 1 << 7,
    FRM_ERR_CR                  = 1 << 8

} e_frm_error;

#define SET_FRM_ERROR( v, err ) ( v = ( e_frm_error )(  v | err ));
#define IS_FRM_ERROR( v, err ) ( v & err )

/* frame identifier */
#define FRM_I_MASK 0x01
#define FRM_S_MASK 0xFF
#define FRM_U_MASK 0xEF

/* frame types, the bit for P/F is set to 0 */
typedef enum _e_frm_types
{
	FRM_I		= 0, 
	FRM_RR		= 0x01, 
	FRM_RNR		= 0x05, 
	FRM_REJ		= 0x09, 
	FRM_SABME	= 0x6F,	   
	FRM_DM		= 0x0F,    
#if !defined(LAPB)    
	FRM_UI		= 0x03, 
#endif
	FRM_DISC	= 0x43, 
	FRM_UA		= 0x63, 
#if ISIMPL( FRM_FRMR_RSP_TX ) || ISIMPL( FRM_FRMR_RSP_RX )
	FRM_FRMR	= 0x87, 
#endif    
#if ISIMPL( FRM_XID )
	FRM_XID		= 0xAF, 
#endif    
	FRM_TYPE_INVALID	= 0xFF
} e_frm_types;

typedef struct _ctrl
{
	e_frm_types frm_type;
	DWORD ns;
	DWORD nr;
	DWORD pf;
} s_ctrl_data;

/* errors in received frames */
typedef struct _frmr_data
{
	BYTE ctrl[2];	/* ctrl of rej. frm */
	DWORD vs;	
	DWORD vr;	
	DWORD cr;	
	DWORD w;		/* invalid ctrl  */
	DWORD x;		/* w=1! invalid d2 frm with invalid info field, U- S frame with invalid length */
	DWORD y;		/* len > N201 (260 Byte) */
	DWORD z;		/* invalid NR */
} s_frmr_info_data;

/* all information contained in a frame */
typedef struct 
{
	DWORD tei;
	DWORD sapi;
	BOOL  cr;
	s_ctrl_data ctrl;
	e_frm_error frm_error;
#if ISIMPL(FRM_FRMR_RSP_RX) || ISIMPL(FRM_FRMR_RSP_TX)
	s_frmr_info_data frmr_info_data;
#endif
    struct _kanal_transfer  *p_transfer;
} s_frm_data;

/* public functions */
DWORD frm_parser( struct _kanal_transfer *p_transfer, s_frm_data *p_frm_data );
DWORD frm_coder( BYTE *p_buf, s_frm_data *p_frm_data );
DWORD frmr_info_coder( BYTE *p_buf, s_frmr_info_data *p_frmr_info_data );

#ifdef __cplusplus
}
#endif
#endif
