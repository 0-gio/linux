/*---------------------------------------------------------------------------*\
 * Modul : avmmsgmgr.h created at 04.09.2002 15:42 by MStroh
 *
 * $Id: a_msgmgr.h 1.1 2004/09/14 10:04:51Z NPansch Exp $
 *
 * $Log: a_msgmgr.h $
 * Revision 1.1  2004/09/14 10:04:51Z  NPansch
 * Initial revision
 * Revision 1.3  2003/05/16 11:47:44Z  mstroh
 * Documentation of appl management function
 * Revision 1.2  2003/04/28 07:51:47Z  mstroh
 * correction of the documentation
 * Revision 1.1  2003/04/03 09:31:03Z  mstroh
 * Initial revision
 * Revision 1.1.1.5  2003/04/01 10:25:32Z  mstroh
 * small change documentation for the appl id
 * Revision 1.1.1.4  2003/04/01 09:48:44Z  mstroh
 * partial new documentation
 * Revision 1.1.1.3  2002/12/03 10:06:26Z  mstroh
 * neue Schnitstellendefintion umgesetzt
 * Revision 1.1  2002/09/12 09:20:14Z  mstroh
 * Initial revision
\*---------------------------------------------------------------------------*/
#ifndef _avmmsgmgr_h_
#define _avmmsgmgr_h_

/*---------------------------------------------------------------------------*\
	The declared management functions are used to inform the user of the 
	API that he has to do management actions. The user has to call all the
	management functions every time before he calls any other API function 
	from avmmsgapi.h using the interface handle. That 
	means that the priority of the handling of management events is 
	higher than using the API. 
	
	When a management function is called the associated complete function must 
	be called before the management function can be called again. Before that
	the action is not completed for the os lib. 
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
extern "C" {
#endif

#include "a_msgapi.h"

typedef void* AMA_CONTEXT;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
							INTERFACE
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
typedef enum _AMA_HANDLE_TYPE {
      avmapi_handle_typeinvalid
    , avmapi_handle_typebtapi
    , avmapi_handle_typeccdi
    , avmapi_handle_typemini_capi
    , avmapi_handle_type4
    , avmapi_handle_type5
} AMA_HANDLE_TYPE;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#define AMA_COMPLETE_OK 		0x0
#define AMA_COMPLETE_ERROR		0x1

/*---------------------------------------------------------------------------*\
	This function must be called to select interface types the user wants to
	connect to. New interfaces appearing in the system will be reported to the 
	user with management events (avmapi_interface_management_add). 
	
	E: Call this function after the avmapi_general_activate occured. 
	E: This function can be called for serveral types.
\*---------------------------------------------------------------------------*/
unsigned int AMA_SELECT_INTERFACE_TYPE (AMA_HANDLE_TYPE Type);

/*---------------------------------------------------------------------------*\
	This function unselects the interface types selected with 
	AMA_SELECT_INTERFACE_TYPE.

	E: AMA_SELECT_INTERFACE_TYPE (Type)
	A: No more avmapi_interface_management_add's for the selected type. 
\*---------------------------------------------------------------------------*/
void AMA_UNSELECT_INTERFACE_TYPE (AMA_HANDLE_TYPE Type);

/*---------------------------------------------------------------------------*\
	avmapi_interface_management_add:
		A new interface is present. Before using the handle the user must call 
		AMA_GET_INTERFACE_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx) accepting the 'interface add'. 
		This makes the handle valid. Wenn the user calls
		AMA_GET_INTERFACE_MANAGEMENT_Complete (AMA_COMPLETE_ERROR, Ctx) the 'interface add' is 
		denied and the handle is not valid. 
	
	avmapi_interface_management_query_remove:
		If the user agrees with the request he must call AMA_RELEASE for all
		AMA applids. And he must forget all data related to the registered 
		CAPI applications. After that he must call 
		AMA_GET_INTERFACE_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx)
		accepting the query. An avmapi_interface_management_remove is following. 
		
		If the user does not agree with the request he must call
		AMA_GET_INTERFACE_MANAGEMENT_Complete (AMA_COMPLETE_ERROR, Ctx).
		
	avmapi_interface_management_remove:
		The application must call AMA_INTERFACE_MANAGEMENT_CLOSE_INTERFACE and he must 
		release all resources used for the interface. 
		After that he must call AMA_GET_INTERFACE_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx).
\*---------------------------------------------------------------------------*/
typedef enum _AMA_INTERFACE_MANAGEMENT_ACTION {
	  avmapi_interface_management_invalid
	, avmapi_interface_management_add
	, avmapi_interface_management_query_remove
	, avmapi_interface_management_remove
} AMA_INTERFACE_MANAGEMENT_ACTION;

/*---------------------------------------------------------------------------*\
	To inform the application of the API about changes of the interface state 
	the function AMA_GET_INTERFACE_MANAGEMENT is used. 
	
	E: At least one type has to be selected by calling AMA_SELECT_INTERFACE_TYPE.
	A: != 0: no changes indicated
	A: == 0: *pAction, *pContext,*pHandle and *pType are valid, in the case of _add the 
			 handle is a new handle to be used for the interface. 
	A: After handling the action request the application must call 
		AMA_GET_INTERFACE_MANAGEMENT_Complete acknowledging the action request. 
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_INTERFACE_MANAGEMENT (AMA_INTERFACE_MANAGEMENT_ACTION 	*pAction,
                                         AMA_CONTEXT    *pContext,
										 AMA_HANDLE_TYPE *pType,
                                         AMA_HANDLE     *pHandle);

/*---------------------------------------------------------------------------*\
	Every event in AMA_INTERFACE_MANAGEMENT_ACTION must be acknowledged with
	AMA_GET_INTERFACE_MANAGEMENT_Complete. The query event can be 
	denied choosing nAswer == AMA_COMPLETE_ERROR. 
	
	E: nAnswer == AMA_COMPLETE_OK / AMA_COMPLETE_ERROR
\*---------------------------------------------------------------------------*/
void AMA_GET_INTERFACE_MANAGEMENT_Complete (unsigned int nAnswer,
                                         AMA_CONTEXT Context);

/*---------------------------------------------------------------------------*\
	A: The handle is invalid and cannot be used anymore. 
\*---------------------------------------------------------------------------*/
void AMA_INTERFACE_MANAGEMENT_CLOSE_INTERFACE (AMA_HANDLE Handle);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
								GENERAL
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
	avmapi_general_start:
		This action occurs before avmapi_general_init. The user might make 
		things nessesary before the init call. 
		
	avmapi_general_init:
		The user has to do the initialization of his module (same as CM_Init).
		All resource allocations must be done now. 
		
	avmapi_general_activate:
		The user has to activate the hardware. He is responsible for the 
		synchronisation to the interrupt routine. 
		
	avmapi_general_query_exit:
		This is a question to the user if he aggrees or disagrees with an exit. 
		For example if there are CAPI applications registered he disagrees, if 
		not he agrees. An approval is followed by an avmapi_general_exit. 
		
	avmapi_general_exit:
		The user must call AMA_INTERFACE_MANAGEMENT_CLOSE_INTERFACE and he must 
		release all resources used for the interface. After that he must 
		call AMA_GET_GENERAL_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx).
\*---------------------------------------------------------------------------*/
typedef enum _AMA_GENERAL_MANAGEMENT_ACTION {
	  avmapi_general_invalid
	, avmapi_general_start
	, avmapi_general_init
	, avmapi_general_activate
	, avmapi_general_query_exit
	, avmapi_general_exit
} AMA_GENERAL_MANAGEMENT_ACTION;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_GENERAL_MANAGEMENT (AMA_GENERAL_MANAGEMENT_ACTION 	*pAction,
                                         AMA_CONTEXT    *pContext);
                                         
/*---------------------------------------------------------------------------*\
	Every event in AMA_GENERAL_MANAGEMENT_ACTION must be acknowledged with
	AMA_GET_GENERAL_MANAGEMENT_Complete. The query event can be 
	denied choosing nAswer == AMA_COMPLETE_ERROR. 

	E: nAnswer == AMA_COMPLETE_OK / AMA_COMPLETE_ERROR
\*---------------------------------------------------------------------------*/
void AMA_GET_GENERAL_MANAGEMENT_Complete (unsigned int nAnswer,
                                         AMA_CONTEXT Context);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
									POWER
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
	avmapi_power_query_down:
		If the user agrees with the request he must call AMA_RELEASE for all
		AMA applids. And he must forget all data related to the registered 
		CAPI applications. After that he must call 
		AMA_GET_POWER_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx)
		accepting the query. 
		
		If the user does not agree with the request he must call
		AMA_GET_POWER_MANAGEMENT_Complete (AMA_COMPLETE_ERROR, Ctx).

        *pWakeupEnabled != 0: Wakeup supported and enabled.
        *pWakeupEnabled == 0: Wakeup not enabled. 

	avmapi_power_down:
		The user must call AMA_INTERFACE_MANAGEMENT_CLOSE_INTERFACE and he must 
		release all resources used for the interface. After that he must 
		call AMA_GET_POWER_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx).

        *pWakeupEnabled != 0: Wakeup supported and enabled.
        *pWakeupEnabled == 0: Wakeup not enabled. 

	avmapi_power_up:
        *pWakeupSource != 0: Powerup because of a wakeup.
        *pWakeupSource == 0: PowerUp because of a user aktivty. 
		*pReinitHW: Says that the user must reinitialize the hardware or not. 
\*---------------------------------------------------------------------------*/
typedef enum _AMA_POWER_MANAGEMENT_ACTION {
	  avmapi_power_invalid
	, avmapi_power_query_down
	, avmapi_power_down
	, avmapi_power_up
} AMA_POWER_MANAGEMENT_ACTION;

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_POWER_MANAGEMENT (AMA_POWER_MANAGEMENT_ACTION 	*pAction,
                                         AMA_CONTEXT    *pContext,
										unsigned int *pWakeupEnabled,
                                         unsigned int *pWakeupSource,
                                         unsigned int *pReinitHW);

/*---------------------------------------------------------------------------*\
	Every event in AMA_POWER_MANAGEMENT_ACTION must be acknowledged with
	AMA_GET_POWER_MANAGEMENT_Complete. The query event can be 
	denied choosing nAswer == AMA_COMPLETE_ERROR. 
	
	E: nAnswer == AMA_COMPLETE_OK / AMA_COMPLETE_ERROR
\*---------------------------------------------------------------------------*/
void AMA_GET_POWER_MANAGEMENT_Complete (unsigned int nAnswer,
                                         AMA_CONTEXT Context);


/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
								APPL
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*---------------------------------------------------------------------------*\
	avmapi_appl_register:
		A: == 0: *ppApplData is valid
		A: == 0: *pApplID is valid according to CAPI spec (16 bit only)
	avmapi_appl_release:
		A: == 0: *pApplID is valid
\*---------------------------------------------------------------------------*/
typedef enum _AMA_APPL_MANAGEMENT_ACTION {
	  avmapi_appl_invalid
	, avmapi_appl_register
	, avmapi_appl_release
} AMA_APPL_MANAGEMENT_ACTION;

/*---------------------------------------------------------------------------*\
	This function is used by the user to get the CAPIRegister and CAPIRelease 
	requests of the CAPI applications. 	
\*---------------------------------------------------------------------------*/
unsigned int AMA_GET_APPL_MANAGEMENT (AMA_APPL_MANAGEMENT_ACTION 	*pAction,
                                         AMA_CONTEXT    *pContext,
                                         unsigned **ppApplData, unsigned *pApplId);

/*---------------------------------------------------------------------------*\
	Every event in AMA_APPL_MANAGEMENT_ACTION must be acknowledged with
	AMA_GET_APPL_MANAGEMENT_Complete (AMA_COMPLETE_OK, Ctx) when the user
	completet the CAPIRegister or CAPIRlease. 
	
	E: nAnswer == AMA_COMPLETE_OK
\*---------------------------------------------------------------------------*/
void AMA_GET_APPL_MANAGEMENT_Complete (unsigned int nAnswer, AMA_CONTEXT Context);

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#ifdef __cplusplus
}
#endif

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
#endif // _avmmsgmgr_h_
