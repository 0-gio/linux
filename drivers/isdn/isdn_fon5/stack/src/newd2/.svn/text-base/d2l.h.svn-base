/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2l.h 1.8 2006/10/16 11:25:22Z broesicke Exp $

    $Id: d2l.h 1.8 2006/10/16 11:25:22Z broesicke Exp $

    $Log: d2l.h $
    Revision 1.8  2006/10/16 11:25:22Z  broesicke
    Revision 1.7  2006/06/12 12:10:08Z  broesicke
    Makros zur Kodierung/Dekodierung von Kontroller/TEI-handle
    Revision 1.6  2006/06/02 08:12:16Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.5  2005/07/11 12:01:02Z  strevisany
    Revision 1.4  2005/06/29 08:38:44Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:32Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/21 15:10:23Z  broesicke
    SVN Abgleich
    Revision 1.1  2005/03/17 09:50:33Z  broesicke
    Initial revision
    Revision 1.4  2005/03/12 19:37:09Z  strevisany
    Revision 1.3  2005/02/10 10:11:50Z  MPlein
    Neu von Bernd/Nils
    Revision 1.9  2004/12/22 07:47:39Z  broesicke
    LAPB
    Revision 1.8  2004/12/10 11:45:33Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.7  2004/12/03 09:27:52Z  broesicke
    Revision 1.6  2004/11/18 14:14:00Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.5  2004/10/29 09:26:23Z  broesicke
    network side, TEI verify
    Revision 1.4  2004/10/21 09:55:13Z  broesicke
    Revision 1.3  2004/06/17 08:29:37Z  broesicke
    Revision 1.2  2004/06/01 11:49:31Z  broesicke
    DEFINES für Schnittstellenimplementierung entfernt
    Revision 1.1  2004/05/24 08:35:24Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/**************************************************************************************\
 *
 * interface header to D3/D1
 *
\**************************************************************************************/

#ifndef D2L_H
#define D2L_H

#ifdef __cplusplus
extern "C" {
#endif
typedef unsigned int  D2_HANDLE;
#define INVALID_D2N_HANDLE      (( D2_HANDLE ) -1 )
#define BROADCAST_D2N_HANDLE    127

#define CALLBACK

/* in handle sind kodiert: 
 * Bit 00..23 Handle auf die D2N- Instanz (je TEI eines Controllers)  
 * Bit 24..31 Controller Nummer
 * */ 
#define CTRLR_OFFS                          24
#define CTRLR_MASK                          ( unsigned int )( 0xffU << CTRLR_OFFS )                  /* Controller is coded in bit 24..31 */ 

#define D2L_GET_CTRLR(handle)               (((( handle ) & CTRLR_MASK ) >> CTRLR_OFFS ))
#define D2L_GET_D2N(handle)                 (( handle ) & ~(( unsigned int ) CTRLR_MASK ))
#define D2L_BUILD_HANDLE(ctrlr, d2n_handle)  (unsigned int)((( d2n_handle ) & ~( CTRLR_MASK )) | ((( ctrlr ) << CTRLR_OFFS ) & CTRLR_MASK ))

#define BUILD_D2_HANDLE( p_d2n )        (((( ctrlr_mgmt_t * ) (p_d2n)->p_parent )->d3_ctrlr << 24 ) | (p_d2n)->handle )

/* low part of reason as returned by CAPI on DISCONNECT_IND */
typedef enum
{
    REL_REASON_LAYER_1 = 1,
    REL_REASON_LAYER_2 = 2
} e_rel_reason;

/* errors reported to D3 */
typedef enum
{
    EI_D2_PROTOCOLL_ERR = 1,
    EI_D2_LEAN_FRM_EXCEPT,
    EI_D1_ACTIVATION_TIMEOUT,
    EI_D1_FRM_SENDING_FAILED,
    EI_IQUEUE_FULL,
    EI_UNSPECIFIED
} e_d2d3_error_ind;

/*-------------------------------------------------------------------------------------*\
 * handling of block activity
\*-------------------------------------------------------------------------------------*/
#if !defined(C_PASSIV)
BOOL d2l_get_d1_state( void );
BYTE D2_GetState( unsigned Controller );
#endif 

#ifdef __cplusplus
}
#endif
#endif /* D2L_H */
