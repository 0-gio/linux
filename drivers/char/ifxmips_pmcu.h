/******************************************************************************

                               Copyright (c) 2010
                            Lantiq Deutschland GmbH
                     Am Campeon 3; 85579 Neubiberg, Germany

  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

******************************************************************************/
#ifndef _IFXMIPS_PMCU_H_
#define _IFXMIPS_PMCU_H_

/** IFX_PMCU_MODULE_ID_MAX defined in IFX_PMCU_MODULE_t  */
#define MAX_PMCU_MODULE       IFX_PMCU_MODULE_ID_MAX

/** max number of instances per module (right now free definition) */
#define MAX_PMCU_SUB_MODULE   6

/*=============================================================================*/
/* PMCU internal ENUMERATION                                                   */
/*=============================================================================*/
/** IFX_PMCU_REQ_ID_t
    Status of a powerState REQUEST
*/
typedef enum
{
   /** no pending powerState request pending in the ringBuffer */
   IFX_PMCU_NO_PENDING_REQ     = 0,
   /** powerState request pending in the ringBuffer */
   IFX_PMCU_PENDING_REQ        = 1,
   /** unknown powerState request in buffer or buffer overflow */
   IFX_PMCU_PENDING_REQ_ERROR  = -1,
} IFX_PMCU_REQ_ID_t;


/*=============================================================================*/
/* PMCU internal STRUCTURES                                                    */
/*=============================================================================*/
/** IFX_PMCU_REQ_STATE_t
    struct used in REQUEST ringBuffer to keep all relevant info's for one
    powerState request
*/
typedef struct ifx_pmcu_req_state_t
{
   IFX_PMCU_MODULE_STATE_t moduleState;
   IFX_PMCU_REQ_ID_t       reqId;
}IFX_PMCU_REQ_STATE_t;


/** IFX_PMCU_REGISTRY_INFO_t
    Status of the module registration
*/
typedef enum
{
   /** module not registered at all */
   IFX_PMCU_MODULE_NOT_REGISTRED = 0,
   /** module not registered at the moment */
   IFX_PMCU_MODULE_UNREGISTERED  = 1,
   /** module registered */
   IFX_PMCU_MODULE_REGISTERED    = 2,
} IFX_PMCU_REGISTRY_INFO_t;


/** IFX_PMCU_MAP_t
   Structure used to hold the complete register, dependency and powerState information
   of the registered modules
*/
typedef struct
{
   /** array of IFX_PMCU_REGISTER_t elements for each instance of the module */
   IFX_PMCU_REGISTER_t       pmcuRegister[MAX_PMCU_SUB_MODULE];
   /** array of latest requested and accepted powerState for each instance of a module */
   IFX_PMCU_STATE_t          pmcuNewState[MAX_PMCU_SUB_MODULE];
   /** array of previous accepted powerState for each instance of a module */
   IFX_PMCU_STATE_t          pmcuOldState[MAX_PMCU_SUB_MODULE];
   /** registry info for each instance of a module */
   IFX_PMCU_REGISTRY_INFO_t  registryInfo[MAX_PMCU_SUB_MODULE];
   /** not used right now */
   IFX_uint32_t              dbgFlag;
   /** modules name */
   IFX_char_t                *pmcuModuleName;
} IFX_PMCU_MAP_t;



/*=============================================================================*/
/* PMCU internal FUNCTION PROTOTYPES                                           */
/*=============================================================================*/
/**
   Function is used to put a incoming powerState request into the request
   ringBuffer reqBuffer[]. This buffer collect all powerState requests until
   the next interrupt trigger the PMCU tasklet, which process all request's
   stored in reqBuffer[].

   \param[in]   req  request information (module, powerState, reqID)

   \return Returns value as follows:
     - IFX_PMCU_RETURN_SUCCESS: if successful
     - IFX_PMCU_RETURN_ERROR: in case of an error

     \ingroup IFX_PMCU_KERNEL
*/
static IFX_PMCU_RETURN_t ifx_pmcu_put_req( IFX_PMCU_REQ_STATE_t req );

/**
   Function is used to get a powerState request from the request
   ringBuffer reqBuffer[] for further processing.

   \param[in]   req  request information (module, powerState, reqID)

   \return Returns value as follows:
     - IFX_PMCU_RETURN_SUCCESS: if successful
     - IFX_PMCU_RETURN_ERROR: in case of an error

     \ingroup IFX_PMCU_KERNEL
*/
static IFX_PMCU_REQ_STATE_t ifx_pmcu_get_req( IFX_void_t );

/**
   Recursive function to parse all dependency list's and create a accumulated list
   of modules and their necessary powerStates, for the requested powerState/module.
   The accumulated list is a static array called mcAccuDepList[].

   \param[in]   pmcuModuleState  (module, subNr, newState)

   \return Returns value as follows:
     - IFX_PMCU_RETURN_SUCCESS: if successful
     - IFX_PMCU_RETURN_ERROR: in case of an error

     \ingroup IFX_PMCU_KERNEL
*/
static IFX_PMCU_RETURN_t ifx_pmcu_parse_deplist (IFX_PMCU_MODULE_STATE_t pmcuModuleState);

/**
   Apply all callbacks registered to be executed before a state change for pmcuModule.
   The input for this function is the accumulated dependency list pmcAccuDepList[] which 
   is filled by ifx_pmcu_parse_deplist().

   \param[out]  pmcuPreCallIndex index to the last element inside the ifx_pmcu_preCall[][] array

   \return Returns value as follows:
     - IFX_PMCU_RETURN_SUCCESS: if successful
     - IFX_PMCU_RETURN_ERROR: in case of an error
     - IFX_PMCU_RETURN_DENIED in case that the powerState change was rejected

     \ingroup IFX_PMCU_KERNEL
*/
static IFX_PMCU_RETURN_t ifx_pmcu_prechange (IFX_int8_t* pmcuPreCallIndex);


/**
   Apply all callbacks registered to be executed if a state change is requested and accepted.

   \param[in]   pmcuModuleState  (module, subNr, newState)
   \param[out]  pmcuPreCallIndex index to the last element inside the ifx_pmcu_preCall[][] array

   \return Returns value as follows:
     - IFX_PMCU_RETURN_SUCCESS: if successful
     - IFX_PMCU_RETURN_ERROR: in case of an error

   \ingroup IFX_PMCU_KERNEL
*/
static IFX_PMCU_RETURN_t ifx_pmcu_statechange (IFX_PMCU_MODULE_STATE_t pmcuModuleState, IFX_int8_t* pmcuPreCallIndex);

/**
   Apply all callbacks registered to be executed after a state change for pmcuModule was done,
   or a request was denied.

   \param[in]   pmcuModuleState  (module, subNr, newState)
   \param[out]  pmcuPreCallIndex index to the last element inside the ifx_pmcu_preCall[][] array

   \return Returns value as follows:
     - IFX_PMCU_RETURN_SUCCESS: if successful
     - IFX_PMCU_RETURN_ERROR: in case of an error

   \ingroup IFX_PMCU_KERNEL
*/
static IFX_PMCU_RETURN_t ifx_pmcu_postchange (IFX_PMCU_MODULE_STATE_t pmcuModuleState, IFX_int8_t* pmcuPreCallIndex);

#endif   /* _IFXMIPS_PMCU_H_ */

