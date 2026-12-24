/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2_error.c 1.6 2006/10/16 11:25:22Z broesicke Exp $

    $Id: d2_error.c 1.6 2006/10/16 11:25:22Z broesicke Exp $

    $Log: d2_error.c $
    Revision 1.6  2006/10/16 11:25:22Z  broesicke
    Revision 1.5  2006/06/06 10:43:33Z  strevisany
    Revision 1.4  2006/06/02 08:12:18Z  strevisany
    - Controller/Fix-Tei-Erweiterung für D2L
    Revision 1.3  2005/06/29 08:38:43Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:34Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:49:24Z  broesicke
    Initial revision
    Revision 1.3  2005/02/10 10:44:41Z  MPlein
    -BR/MP: Warnings entfernt
    Revision 1.4  2004/12/22 07:47:44Z  broesicke
    LAPB
    Revision 1.3  2004/12/10 11:45:36Z  broesicke
    Änderung Interface D3 <-> D2L <-> D1 wegen MiniVoIP
    Revision 1.2  2004/11/18 14:14:11Z  broesicke
    Anpassung an C_PASSIV-Umgebung
    Revision 1.1  2004/11/18 08:18:23Z  broesicke
    Initial revision
    Revision 1.4  2004/11/18 07:15:04Z  broesicke
    Revision 1.3  2004/11/05 10:30:00Z  broesicke
    Revision 1.2  2004/10/29 09:26:27Z  broesicke
    network side, TEI verify
    Revision 1.1  2004/05/24 08:35:59Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#include "ext.h"
#include "impl_def.h"
#include "x75.h"
#include "d2l.h"
#include "frmcodec.h"
#include "d2l_d3.h"
#include "d2n.h"
#include "lm.h"
#include "eventhdl.h"
#include "lme_tei.h"
#include "d2_error.h"
/*--- #include "d1_intf.h" ---*/

#if ( CONFIG_FBOX_UBIK2 == 5 )
#if defined( min )
#undef min
#endif
#include <linux/kernel.h>
#endif

#include "d2_debug.h"

/*-------------------------------------------------------------------------------------*\
 * 2Do oslib\main.c Integration von SystemError
 * siehe auch hardware\include\hatest.h -> blinkcodes
\*-------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void d2l_system_error( DWORD error_code, DWORD par1 __attribute__((unused)), DWORD par2 )
{
#if defined(LAPB)
    PARAM_NOT_USED(par1);
#endif
    PARAM_NOT_USED(par2);

#if ( CONFIG_FBOX_UBIK2 == 5 )
    panic( "D2L: system err {%s}\n" , get_deb_str( db_table_system_error, ( int ) error_code ));
#else
    DBG( DID_ERR, ( "SYSTEM_ERR {%s}", get_deb_str( db_table_system_error, ( int ) error_code )));
#endif

    switch ( error_code )
    {
    case ERR_MEMORY_ALLOCATION:
        lm_reset( REASON_D2_PROTO_ERR );
        break; 
    case ERR_PH_LAYER_RESOURCE:
        /*lm_reset_d2n( REASON_D1_PROTO_ERR ); */ 
        break;
    case ERR_IMPLEMENTATION:
        lm_reset( REASON_D2_PROTO_ERR );
        break;
    case ERR_IQUEUE:
        lm_reset( REASON_D2_PROTO_ERR );
        break;
    default:
       break;   
    }
}
#if ISIMPL( MDL_ERROR_IND )
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void E1D_FlushTx(BCHAN BChan);
void mdl_error_ind( s_d2n *p_d2n, e_mdl_error_ind err_code )
{
    ASSERT( p_d2n != NULL );

    DBG( DID_ERR, ( "MDL_ERROR: %s", db_mdl_error_ind( p_d2n, err_code )));

    /* see Table II-1: these errors -> REMOVE TEI */
#if !defined(LAPB)
#if defined(D2L_NT) 
    switch ( err_code )
    {
    case ERR_C_UA_FRM_F1:
    case ERR_D_UA_FRM_F0:
        tei_send_remove( p_d2n->p_parent, ( BYTE ) p_d2n->tei );
        d2n_event_hdlr( p_d2n, E_MDL_REMOVE_REQ, NULL );
        break;
    case ERR_G_SABME_FRM:
    case ERR_H_DISC_FRM:
		E1D_FlushTx(((ctrlr_mgmt_t *)(p_d2n->p_parent))->BChan);
        lme_tei_check_start( p_d2n->p_parent, p_d2n->tei );
        break;
	case ERR_I_STATUS_INQ:
		E1D_FlushTx(((ctrlr_mgmt_t *)(p_d2n->p_parent))->BChan);
        break;
    default:
        break;
    }
#else    
    switch ( err_code )
    {
    case ERR_G_SABME_FRM:
    case ERR_H_DISC_FRM:
    case ERR_C_UA_FRM_F1:
    case ERR_D_UA_FRM_F0:
        d2n_event_hdlr( p_d2n, E_MDL_REMOVE_REQ, NULL );
        D2L_RELEASE_IND( p_d2n, 2 ); 
        break;
    default:
        break;
    }
#endif    
#else
#error NOT IMPLEMENTED    /* FIXME */ 
#endif    
}
#endif
/*-------------------------------------------------------------------------------------*\
 * check for frame rejection conditon, see 300 125, 5.8.5. 
\*-------------------------------------------------------------------------------------*/
e_mdl_error_ind is_frm_rej_cond( s_frm_data *p_frm_data )
{
    ASSERT( p_frm_data != NULL );
    
    /* the receipt of an undefined frame (see § 3.6.1, third paragraph); */
    if ( p_frm_data->ctrl.frm_type == FRM_TYPE_INVALID )
        return ERR_L_CTRL_INVALID;
    /* receipt of a frame with an information field which exceeds the maximum established length. */
    if ( p_frm_data->ctrl.frm_type == FRM_I 
#if !defined(LAPB)            
         || p_frm_data->ctrl.frm_type == FRM_UI 
#endif        
       )
    {
         if ( IS_FRM_ERROR( p_frm_data->frm_error,  FRM_ERR_N201 )) 
            return ERR_O_N201;
    }
    if ( IS_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_CR )) 
        return ERR_L_CTRL_INVALID;
    /* receipt of a supervisory or unnumbered frame with incorrect length */
    if ( p_frm_data->ctrl.frm_type != FRM_I )
    {
         if ( IS_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_LEN ) ||
              IS_FRM_ERROR( p_frm_data->frm_error, FRM_ERR_MISSING_INFO )) 
            return ERR_N_LEN;
    }
    return ERR_NO_IND;
}


