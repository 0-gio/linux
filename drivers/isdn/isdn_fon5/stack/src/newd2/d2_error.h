/*--------------------------------------------------------------------------------------*\

    $Header: //AVM-fs01/Entwicklung/Basis/Generierung/ISDN Protokollstacks/src/newd2/rcs/d2_error.h 1.4 2006/06/06 10:43:33Z strevisany Exp $

    $Id: d2_error.h 1.4 2006/06/06 10:43:33Z strevisany Exp $

    $Log: d2_error.h $
    Revision 1.4  2006/06/06 10:43:33Z  strevisany
    Revision 1.3  2005/06/29 08:38:43Z  broesicke
    SVN-Abgleich
    Revision 1.2  2005/04/25 06:43:34Z  strevisany
    - CR/LF abgeglichen
    Revision 1.1  2005/03/17 09:50:32Z  broesicke
    Initial revision
    Revision 1.2  2005/02/10 10:11:55Z  MPlein
    Neu von Bernd/Nils
    Revision 1.2  2004/12/22 07:47:40Z  broesicke
    LAPB
    Revision 1.1  2004/11/18 14:15:34Z  broesicke
    Initial revision
    Revision 1.2  2004/10/29 09:26:24Z  broesicke
    network side, TEI verify
    Revision 1.1  2004/05/24 08:35:25Z  broesicke
    Initial revision

\*-------------------------------------------------------------------------------------*/

#ifndef D2_ERRORS_H
#define D2_ERRORS_H

#ifdef __cplusplus
extern "C" {
#endif

enum _system_errors
{
    ERR_MEMORY_ALLOCATION = 1, 
    ERR_PH_LAYER_RESOURCE,
    ERR_IMPLEMENTATION,
    ERR_IQUEUE
};

#define D2L_SYSTEM_ERROR( a, b, c ) d2l_system_error( a, b, c )  /* FIXME: parameter */ 

/* error codes according to Q.921 Table II-1 */
/* coding of error class in MSB */
typedef enum _d2n_error_class
{
    CLASS_UNSOLICETED_FRM = 0x0100,
    CLASS_REEST_FROM_PEER = 0x0200,
    CLASS_RETRANS_FAILED  = 0x0400,
    CLASS_OTHERS          = 0x0800
} e_d2n_error_class;

typedef enum 
{
    ERR_NO_IND            = 0,

    ERR_A_S_FRM_F1          = 0x01 | CLASS_UNSOLICETED_FRM,     
    ERR_B_DM_FRM_F1         = 0x02 | CLASS_UNSOLICETED_FRM,     
    ERR_C_UA_FRM_F1         = 0x04 | CLASS_UNSOLICETED_FRM,     
    ERR_D_UA_FRM_F0         = 0x08 | CLASS_UNSOLICETED_FRM,     
    ERR_E_DM_FRM_F0         = 0x10 | CLASS_UNSOLICETED_FRM,     

    ERR_F_SABME_FRM         = 0x01 | CLASS_REEST_FROM_PEER,     
    
    ERR_G_SABME_FRM         = 0x01 | CLASS_RETRANS_FAILED,      
    ERR_H_DISC_FRM          = 0x02 | CLASS_RETRANS_FAILED,      
    ERR_I_STATUS_INQ        = 0x04 | CLASS_RETRANS_FAILED,      
                                                                
    ERR_J_NR                = 0x01 | CLASS_OTHERS,      
    ERR_K_FRMR_RESP         = 0x02 | CLASS_OTHERS,      
    ERR_L_CTRL_INVALID      = 0x04 | CLASS_OTHERS,      
    ERR_M_ILLEGAL_INFO      = 0x08 | CLASS_OTHERS,
    ERR_N_LEN               = 0x10 | CLASS_OTHERS,
    ERR_O_N201              = 0x20 | CLASS_OTHERS,

#if defined(LAPB)
    ERR_X_LAPB              = 0x80 | CLASS_OTHERS,      /* see 2.3.4.9: LAPB specific frame reject conditions */
#endif    

    ERR_INVALID             = 0xFFFF
} e_mdl_error_ind;

e_mdl_error_ind is_frm_rej_cond( s_frm_data *p_frm_data );

#if ISIMPL( MDL_ERROR_IND )
void mdl_error_ind( s_d2n *p_d2n, e_mdl_error_ind err_code );
#define MDL_ERROR_IND( p_d2n, err_code ) \
    mdl_error_ind( p_d2n, err_code )
#else
#define MDL_ERROR_IND( p_d2n, err_code)
#endif

void d2l_system_error( DWORD error_code, DWORD par1, DWORD par2 );

#ifdef __cplusplus
}
#endif
#endif  /* D2_ERRORS_H */

