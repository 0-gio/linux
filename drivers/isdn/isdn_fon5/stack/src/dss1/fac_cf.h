/*--------------------------------------------------------------------------*\
 *
 * $Id: fac_cf.h 1.7 2006/03/21 12:29:39Z strevisany Exp $
 *
 * $Log: fac_cf.h $
 * Revision 1.7  2006/03/21 12:29:39Z  strevisany
 * Revision 1.6  2000/02/15 10:40:28Z  HJOrtmann
 * - KL: sichere ASN1 Decodierung 
 * Revision 1.5  1999/08/02 14:14:02Z  HJOrtmann
 * - HJO/KL: MWCI Vorbereitung
 * Revision 1.4  1999/06/29 14:49:50Z  MPommerenke
 * - MaPom/Klinde: signed/unsigned probleme korrigiert
 * Revision 1.3  1999/06/11 09:21:19  MPommerenke
 * - Sven/MaPom: Änderung für Fritz!X  / no bchan
 * Revision 1.2  1999/06/09 13:19:20  MPommerenke
 * - KLinde: ordnen der defines
 * Revision 1.1  1999/06/02 09:04:19  HJOrtmann
 * Initial revision
 *
\*--------------------------------------------------------------------------*/
#ifndef _fac_cf_h_
#define _fac_cf_h_

#include "basetype.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined(CF)
#define CF_HandleInv(OperationValue, p, ende, InvokeID, pD3Info) {}

#define CF_HandleRR(OperationValue, p, ende, InvokeID) {}

#define CF_HandleError(OperationValue, p, ende, InvokeID) {}
#else


/*-----------------------------------------------------------*/
typedef enum {
    TOCF_Unconditional      = 0,
    TOCF_Busy               = 1,
    TOCF_NoReply            = 2
} TCF_TypeOfCallForwarding;
/*-----------------------------------------------------------*/
typedef enum {
    FACBS_allServices                     = 0,
    FACBS_speech                          = 1,
    FACBS_unrestrictedDigitalInformation  = 2,
    FACBS_audio3k1Hz                      = 3,
    FACBS_unrestrictedDigitalInformationWithTonesAndAnnouncements = 4,
    FACBS_multirate                       = 5,
    FACBS_telephony3k1Hz                  = 32,
    FACBS_teletex                         = 33,
    FACBS_telefaxGroup4Class1             = 34,
    FACBS_videotexSyntaxBased             = 35,
    FACBS_videotelephony                  = 36,
    FACBS_telefaxGroup2And3               = 37,
    FACBS_telephony7kHz                   = 38,
    FACBS_euroFileTransfer                = 39,
    FACBS_fileTransferAndAccessManagement = 40,
    FACBS_videoconference                 = 41,
    FACBS_audioGraphicConference          = 42
} TFAC_BasicService;

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CF_HandleInv(unsigned OperationValue, BYTE *p, BYTE *ende,
                  int InvokeID, D3_INFO *pD3Info);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned CF_HandleRR(unsigned OperationValue, BYTE *p, BYTE *ende,
                 int InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CF_HandleError(unsigned ErrorValue, BYTE *p, BYTE *ende,
                    int InvokeID);

/*##########################################################################*\
##############################################################################
##############################################################################
\*##########################################################################*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CF_SendActivate_Inv(BYTE *TxBuffer,
                        int   InvokeID,
                        BYTE  TypeOfCF,
                        BYTE  BasicService,
                        BYTE *ServedUserNumber,
                        BYTE *ForwardedToNumber,
                        BYTE *ForwardedToSubaddress);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CF_SendDeactivate_Inv(BYTE *TxBuffer,
                          int   InvokeID,
                          BYTE  TypeOfCF,
                          BYTE  BasicService,
                          BYTE *ServedUserNumber);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CF_SendInterrogationDiversion_Inv(BYTE *TxBuffer,
                                      int   InvokeID,
                                      BYTE  TypeOfCF,
                                      BYTE  BasicService,
                                      BYTE *ServedUserNumber);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CF_SendInterrogateServedUserNumbers_Inv(BYTE *TxBuffer,
                                            int   InvokeID);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int CF_SendCD_Inv(BYTE *TxBuffer,
                  BYTE  PresentationAllowed,
                  BYTE *DeflectedToNumber,
                  BYTE *DeflectedToSubaddress);

#endif

#ifdef __cplusplus
}
#endif

#endif  /* _fac_cf_h_ */
