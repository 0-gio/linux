/*--------------------------------------------------------------------------*\
    Modul : fac_new.h  created at  Wed 21-Jan-2004 13:58:13 by klinde
    $Id: d3n_facility.h 1.10 2006/10/16 17:09:44Z strevisany Exp $
    $Log: d3n_facility.h $
    Revision 1.10  2006/10/16 17:09:44Z  strevisany
    Revision 1.9  2006/02/16 18:00:36Z  strevisany
    - CF fuer NT-Mode geht
    Revision 1.8  2006/01/26 14:46:09Z  strevisany
    Revision 1.7  2006/01/16 13:21:42Z  strevisany
    Revision 1.6  2005/08/25 08:43:26Z  strevisany
    - Troja jetzt auch mit Nachfrage
    Revision 1.5  2005/08/05 15:08:52Z  strevisany
    Revision 1.4  2005/08/03 08:26:13Z  strevisany
    Revision 1.3  2005/07/04 09:44:59Z  strevisany
    Revision 1.2  2005/05/18 13:32:46Z  strevisany
    Revision 1.1  2005/03/03 13:29:45Z  klinde
    Initial revision
\*--------------------------------------------------------------------------*/

#ifndef _d3n_facility_h_
#define _d3n_facility_h_

#include "d3data.h"
#include "basetype.h"
#include "d3n_debug.h"
#include "d3n_const.h"
#include "d3n_interface.h"
#include "d3n_liste.h"

#if defined(SUPPL_SERVICES_NT)
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
enum D3N_SupplServices_t_ {
    D3N_FAC_AOC,
    D3N_FAC_3PTY,
    D3N_FAC_CCBS,
    D3N_FAC_CCNR,
    D3N_FAC_CF,
    D3N_FAC_ECT,
    D3N_FAC_MCID,
    D3N_FAC_MWI,
    D3N_FAC_CNIP,
    D3N_FAC_none, /* zur Kodierung von generally applicable errors z.B. */
    D3N_FAC_NumSupplServices, /* Anzahl gültiger Einträge */

    D3N_FAC_unknown
};
typedef enum D3N_SupplServices_t_ D3N_SupplServices_t;

/*--------------------------------------------------------------------------*/
typedef struct D3N_FacilityData_t_ {
    D3N_ControllerData_t *ControllerData;
    int                 InvokeID;
    int                 LinkedID;
    unsigned            LinkedIDInUse;
    D3N_SupplServices_t SupplService;
    unsigned            Operation;
    unsigned            Error;
    D2_HANDLE           d2handle;
    unsigned            CallReference;
    unsigned            CallHandle;
    D3N_TimerData_t     TimerData;
    union {
        struct {
            unsigned    HeldCallHandle;
            unsigned    ActiveCallHandle;
        } pty3;
        struct {
            unsigned    HeldCallHandle;
            unsigned    ActiveCallHandle;
        } ect;
        struct {
            unsigned    CallLinkageID;
            D3N_SupplServices_t SupplService; /* wars CCBS oder CCNR */
        } ccbs;
    } params;
} D3N_FacilityData_t;

/*--------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------*/
typedef D3N_Error (*InvokeCallback)      (D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Argument, BYTE *Ende);
typedef D3N_Error (*ReturnResultCallback)(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Result,   BYTE *Ende);
typedef void      (*ReturnErrorCallback) (D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, BYTE *Error,    BYTE *Ende);
typedef void      (*RejectCallback)      (D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, D3N_CallData_t *Call, D3N_FacilityData_t *FacilityData, unsigned ProblemType, unsigned ProblemValue);
typedef void      (*TimerCallback)       (D3N_FacilityData_t *FacilityData);

/*--------------------------------------------------------------------------*/
/* Basic Service ist  definiert als ENUMERATED */
enum D3N_FAC_BasicService_t_ {
    D3N_FAC_BS_allServices                     = 0,
    D3N_FAC_BS_speech                          = 1,
    D3N_FAC_BS_unrestrictedDigitalInformation  = 2,
    D3N_FAC_BS_audio3k1Hz                      = 3,
    D3N_FAC_BS_unrestrictedDigitalInformationWithTonesAndAnnouncements = 4,
    D3N_FAC_BS_multirate                       = 5,
    D3N_FAC_BS_telephony3k1Hz                  = 32,
    D3N_FAC_BS_teletex                         = 33,
    D3N_FAC_BS_telefaxGroup4Class1             = 34,
    D3N_FAC_BS_videotexSyntaxBased             = 35,
    D3N_FAC_BS_videotelephony                  = 36,
    D3N_FAC_BS_telefaxGroup2And3               = 37,
    D3N_FAC_BS_telephony7kHz                   = 38,
    D3N_FAC_BS_euroFileTransfer                = 39,
    D3N_FAC_BS_fileTransferAndAccessManagement = 40,
    D3N_FAC_BS_videoconference                 = 41,
    D3N_FAC_BS_audioGraphicConference          = 42
};
typedef enum D3N_FAC_BasicService_t_ D3N_FAC_BasicService_t;

/*--------------------------------------------------------------------------*/
enum D3N_FAC_GenerallyApplicableErrors_t_ {
    D3N_FAC_notSubscribed,
    D3N_FAC_notAvailable = 3,
    D3N_FAC_notImplemented = 4,
    D3N_FAC_invalidServedUserNr = 6,
    D3N_FAC_invalidCallState = 7,
    D3N_FAC_basicServiceNotProvided = 8,
    D3N_FAC_notIncomingCall = 9,
    D3N_FAC_supplementaryServiceInteractionNotAllowed = 10,
    D3N_FAC_resourceUnavailable = 11
};

/*--------------------------------------------------------------------------*/
/* Component Kodierungen */
enum D3N_FAC_ComponentType_t_ {
    D3N_FAC_InvalidComponent = 0,
    D3N_FAC_InvokeComponent = 1,
    D3N_FAC_ReturnResultComponent = 2,
    D3N_FAC_ReturnErrorComponent = 3,
    D3N_FAC_RejectComponent = 4
};
typedef enum D3N_FAC_ComponentType_t_ D3N_FAC_ComponentType_t;
/*--------------------------------------------------------------------------*/
/* Problem Kodierungen, verwendbar im Reject */
enum D3N_FAC_ProblemType_t_ {
    D3N_FAC_GeneralProblem,
    D3N_FAC_InvokeProblem,
    D3N_FAC_ReturnResultProblem,
    D3N_FAC_ReturnErrorProblem
};
typedef enum D3N_FAC_ProblemType_t_ D3N_FAC_ProblemType_t;
/*--------------------------------------------------------------------------*/
enum D3N_FAC_GeneralProblem_t_ {
    D3N_FAC_unrecognizedComponent,
    D3N_FAC_mistypedComponent,
    D3N_FAC_badlyStructuredComponent
};
typedef enum D3N_FAC_GeneralProblem_t_ D3N_FAC_GeneralProblem_t;
/*--------------------------------------------------------------------------*/
enum D3N_FAC_InvokeProblem_t_ {
    D3N_FAC_duplicateInvocation,
    D3N_FAC_unrecognizedOperation,
    D3N_FAC_mistypedArgument,
    D3N_FAC_resourceLimitation,
    D3N_FAC_initiatorReleasing,
    D3N_FAC_unrecognizedLinkedID,
    D3N_FAC_linkedResponseUnexpected,
    D3N_FAC_unexpectedChildOperation
};
typedef enum D3N_FAC_InvokeProblem_t_ D3N_FAC_InvokeProblem_t;
/*--------------------------------------------------------------------------*/
enum D3N_FAC_ReturnResultProblem_t_ {
    D3N_FAC_unrecognizedInvocation,
    D3N_FAC_resultResponseUnexpected,
    D3N_FAC_mistypedResult
};
typedef enum D3N_FAC_ReturnResultProblem_t_ D3N_FAC_ReturnResultProblem_t;
/*--------------------------------------------------------------------------*/
enum D3N_FAC_ReturnErrorProblem_t_ {
    D3N_FAC_unrecognizedInvocation_,
    D3N_FAC_errorResponseUnexpected,
    D3N_FAC_unrecognizedError,
    D3N_FAC_unexpectedError,
    D3N_FAC_mistypedParameter
};
typedef enum D3N_FAC_ReturnErrorProblem_t_ D3N_FAC_ReturnErrorProblem_t;

/*--------------------------------------------------------------------------*/
#define EncodeProblem(Type, Value)  ((Type << 8) | Value)


/*---------------------------------------------------------------------------*\
 * Initialisierungen die nicht fehlschlagen können
\*---------------------------------------------------------------------------*/
void D3N_FacilityInit(void);
/*---------------------------------------------------------------------------*\
 * Initialisierungen mit Funktionen die Fehler liefern können
\*---------------------------------------------------------------------------*/
unsigned D3N_FacilityInit_phase2(void);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void D3N_FacilityExit(void);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *AllocFacilityData(D3N_ControllerData_t *cd, int InvokeID);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned FreeFacilityData(D3N_FacilityData_t *FacilityData);
/*---------------------------------------------------------------------------*\
  Wird aufgerufen wenn ein Call freigegeben wird um eventuelle Facilitydaten wegzuräumen
\*---------------------------------------------------------------------------*/
void D3N_FAC_CallRemoved(unsigned CallHandle, D2_HANDLE d2handle);
/*---------------------------------------------------------------------------*\
  Wird aufgerufen wenn ein d2handle freigegeben wird um eventuelle Facilitydaten wegzuräumen
\*---------------------------------------------------------------------------*/
void D3N_FAC_D2handleRemoved(D2_HANDLE d2handle);
/*---------------------------------------------------------------------------*\
  Wird aufgerufen bei RESTART
\*---------------------------------------------------------------------------*/
void D3N_FAC_CleanupInterface(D3N_ControllerData_t *ControllerData);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3_SupplServiceSETUP_INFO *D3N_FAC_AllocSupplServiceSetupInfo(D3_SupplServiceTyp SupplServiceTyp);

/*---------------------------------------------------------------------------*\
 * FacilityDaten über die InvokeID finden
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *D3N_FindFacilityDataByInvokeIDAndD2Handle(int InvokeID, D2_HANDLE d2handle);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_FacilityData_t *D3N_FindFacilityDataByOperationAndCallHandle(D3N_SupplServices_t SupplService, 
                                                        unsigned Operation, unsigned CallHandle);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned IsValidFacilityData(D3N_ControllerData_t *cd, D3N_FacilityData_t *FacilityData);

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
D3N_Error D3N_HandleFacilities(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, 
                               D2_HANDLE d2handle, D3N_CallData_t *Call );
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleFacility(D3N_ControllerData_t *ControllerData, D3N_MSGDATA *d3msgdata, 
                             D2_HANDLE d2handle, D3N_CallData_t *Call, BYTE *Facility);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
D3N_Error D3N_HandleFacilityTimer(D3N_FacilityData_t *FacilityData);


/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
int D3N_NextInvokeID(void);                                  /* wird im D3Handler aufgerufen */
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CodeInvokeComponentHeader(unsigned char *TxBuffer, int InvokeID, 
                                         D3N_SupplServices_t SupplServiceType, unsigned OperationValue);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CodeReturnResultComponentHeader(unsigned char *TxBuffer, int InvokeID, 
                                         D3N_SupplServices_t SupplServiceType, unsigned OperationValue);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned char *CodeReturnErrorComponentHeader(unsigned char *TxBuffer, int InvokeID, 
                                         D3N_SupplServices_t SupplServiceType, unsigned ErrorValue);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CodeComponentLength(unsigned char *TxBuffer, unsigned char *Ende);
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
void CodeReturnResultComponentLength(unsigned char *TxBuffer, unsigned char *Ende);

/*---------------------------------------------------------------------------*\
  kodiert eine Länge nach ASN1 an Stelle 'inslen' und gibt die Anzahl
  an Bytes zurück um die die Daten nach hinten gerückt werden mußten damit
  die Länge paßt. Es wird davon ausgegangen das schon ein Byte Platz 
  reserviert ist an Stelle 'inslen'
  Nach hinten gerückt wird der Speicher von inslen+1 bis ende (exklusive),
  das heißt, ende zeigt auf das erste nicht mehr zu verrückende Byte
\*---------------------------------------------------------------------------*/
unsigned D3N_FAC_InsertLength(BYTE *inslen, BYTE *ende);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned Send_FAC_REJECT(D2_HANDLE d2handle, D3N_CallData_t *Call, int InvokeID, unsigned InvokeIDUsed, 
                         unsigned ProblemType, unsigned ProblemValue);
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void Convert_FacilityPartyNumber_to_CalledPartyNumber(BYTE *FacilityPartyNumber, BYTE *CalledPartyNumber);

#if defined (CCBS_NT) || defined (CCNR_NT)
/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/
unsigned UnpackQ931InfoElement(BYTE *Q931Info, D3_CCBSCallDetails *pInfo);
#endif /* #if defined (CCBS_NT) || defined (CCNR_NT) */
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned GetStructLen(unsigned char *Struct);

#if !defined(NDEBUG)
#include "d3n_facility_debug.h"
#endif

/*---------------------------------------------------------------------------*/
#else /* #if defined(SUPPL_SERVICES_NT) */

#define D3N_FacilityInit()
#define D3N_FacilityInit_phase2()   0
#define D3N_FacilityExit()
#define D3N_HandleFacilities(controllerdata, d3msgdata, d2handle, Call)

#endif /* #else #if defined(SUPPL_SERVICES_NT) */

/*--------------------------------------------------------------------------*\
\*--------------------------------------------------------------------------*/

#endif  /* #ifndef _d3n_facility_h_ */
