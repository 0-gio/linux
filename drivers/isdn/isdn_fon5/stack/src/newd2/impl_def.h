/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/impl_def.h 1.7 2006/10/16 11:25:24Z broesicke Exp $

    $Id: impl_def.h 1.7 2006/10/16 11:25:24Z broesicke Exp $

    $Log: impl_def.h $
    Revision 1.7  2006/10/16 11:25:24Z  broesicke
    Revision 1.6  2006/02/16 18:00:33Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.5  2005/07/11 12:01:05Z  strevisany
    Revision 1.4  2005/06/29 08:38:47Z  broesicke
    SVN-Abgleich
    Revision 1.3  2005/04/25 06:43:36Z  strevisany
    - CR/LF abgeglichen
    Revision 1.2  2005/03/17 12:04:17Z  broesicke
    Revision 1.1  2005/03/17 09:50:39Z  broesicke
    Initial revision
    Revision 1.3  2005/03/16 06:53:35Z  broesicke
    dtrace
    Revision 1.2  2005/02/10 10:12:02Z  MPlein
    Neu von Bernd/Nils
    Revision 1.10  2004/12/22 07:47:40Z  broesicke
    LAPB
    Revision 1.9  2004/12/14 10:45:09Z  broesicke
    IMPL_DEFS als unsigned
    Revision 1.8  2004/11/18 14:14:09Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.7  2004/10/29 09:26:25Z  broesicke
    network side, TEI verify
    Revision 1.6  2004/10/21 09:55:14Z  broesicke
    Revision 1.5  2004/07/29 10:29:33Z  broesicke
    Revision 1.4  2004/07/28 06:02:22Z  broesicke
    Revision 1.3  2004/07/28 05:57:14Z  broesicke
    Revision 1.2  2004/07/23 08:57:54Z  broesicke
    Revision 1.1  2004/05/24 08:35:29Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

/**************************************************************************************\
 *
 * definition of functionality to compile
 *
\**************************************************************************************/

#ifndef _IMPL_DEF_H
#define _IMPL_DEF_H

#ifdef __cplusplus
extern "C" {
#endif

#define ON 1
#define OFF 0

#define DO_DTRACE
#if defined(K1197) && (K1197 == ON)
#if defined(LAPB) || defined(D2L_NT)
#error wrong version 
#endif
#define K1197_WRONG ON              /* cases violating spec. but are required for succesfull test */
#define REASSIGN_ON_REMOVE_TEI 1
#else
#define K1197_WRONG OFF              /* cases violating spec. but are required for succesfull test */
#define REASSIGN_ON_REMOVE_TEI 0
#endif

#define IQUEUE_STATIC ON                /* use static buffer for IQUEUE */
#define FRMR_ON_INVALID_NR_IN_S7 OFF

#define	IMPL_TIMER					( 1U << 0 )
#define IMPL_OWN_REC_BUSY			( 1U << 1 )
#define	IMPL_FRM_FRMR_RSP_RX        ( 1U << 2 )   /* handle incomming FRMR */
#define IMPL_FRM_FRMR_RSP_TX        ( 1U << 3 )   /* sending FRMR */
#define IMPL_FRM_XID                ( 1U << 4 )
#define	IMPL_ESTAB_IN_MFE			( 1U << 5 )   /* wether to handle DL_ESTABLISH_REQ in state 7 */ 
#define IMPL_PERSISTENT_DEACT       ( 1U << 6 )
#define	IMPL_TEI_VERIFY	            ( 1U << 7 )

#define IMPL_FIX_TEI                ( 1U << 9 )
#define IMPL_NONESS_EVENTS          ( 1U << 10 )  /* handle also non essential events */ 
#define IMPL_TEI_ASSIGN_AWAITING    ( 1U << 11 )  /* handle this state */
#define IMPL_MDL_ERROR_IND          ( 1U << 12 )  /* do MDL_ERROR_IND */
#define IMPL_UI_DATA_REQ            ( 1U << 13 )  /* UI Data from D3 only for network side */

#define IMPL_ALL                    ( 0xffffffffU )

#define BASI ( \
        IMPL_ALL & \
        ~IMPL_PERSISTENT_DEACT  & \
        ~IMPL_OWN_REC_BUSY & \
        ~IMPL_FRM_XID & \
        ~IMPL_FIX_TEI )
    
#if defined(LAPB)

#define VERSION_DEF "LAPB"

#define IMPLEMENTATION ( \
        BASI & \
        ~IMPL_UI_DATA_REQ )

#else /* LAPB */ 

#if defined(D2L_NT)

#define VERSION_DEF "LAPD NT"

#define IMPLEMENTATION ( \
        (BASI & \
        ~IMPL_FRM_FRMR_RSP_TX & \
        ~IMPL_FRM_FRMR_RSP_RX) | \
        IMPL_FIX_TEI )

/* close D1 if no D2 connection is active */ 
#if ( CONFIG_FBOX_UBIK2 != 5 )
#define D1_CLOSE_ON_INACTIVITY
#endif
        
#else

#if (K1197 == ON)
    
#define VERSION_DEF "LAPD TE (K1197)"

#define IMPLEMENTATION ( \
        BASI & \
        ~IMPL_FRM_FRMR_RSP_TX & \
        ~IMPL_FRM_FRMR_RSP_RX & \
        ~IMPL_UI_DATA_REQ & \
        ~IMPL_TEI_VERIFY )

#else
        
#define VERSION_DEF "LAPD TE"

#define IMPLEMENTATION ( \
        BASI & \
        ~IMPL_FRM_FRMR_RSP_TX & \
        ~IMPL_FRM_FRMR_RSP_RX & \
        ~IMPL_UI_DATA_REQ )

#endif /* K1197 */ 
#endif /* D2L_NT */ 
#endif /* LAPB */ 

#define ISIMPL(x) ( IMPLEMENTATION & IMPL_##x )

// #if ISIMPL( OWN_REC_BUSY ) || ISIMPL( FRM_XID ) || ISIMPL( FIX_TEI )
#if ISIMPL( OWN_REC_BUSY ) || ISIMPL( FRM_XID )
#error IMPLEMENTATION NOT TESTED
#endif
#if defined(LAPB) && 0
#error LAPB not tested
#endif

#ifdef __cplusplus
}
#endif
#endif /* define _IMPL_DEF_H ---*/
