/******************************************************************************
**
** FILE NAME    : ifx_pmcu.h
** PROJECT      : IFX UEIP
** MODULES      : PMCU header file
**
** DATE         : 30 NOV 2009
** AUTHOR       : Lin Mars
** DESCRIPTION  : Power management control unit driver
** COPYRIGHT    :   Copyright (c) 2006
**      Infineon Technologies AG
**      Am Campeon 1-12, 85579 Neubiberg, Germany
**
**    This program is free software; you can redistribute it and/or modify
**    it under the terms of the GNU General Public License as published by
**    the Free Software Foundation; either version 2 of the License, or
**    (at your option) any later version.
**
** HISTORY
** $Date        $Author         $Comment
** 30 NOV 2009  Lin Mars        The first UEIP release
*******************************************************************************/
#ifndef _IFX_PMCU_H_
#define _IFX_PMCU_H_

/**
  \file ifx_pmcu.h
  \brief header file for PMCU driver
*/

/*!
  \defgroup API IFX API
*/
/**
  \defgroup IFX_PMCU
  \ingroup API
  \brief ifx pmcu driver module
*/

/*!
  \defgroup IFX_PMCU_DEFINITIONS
  \ingroup IFX_PMCU
  \brief definitions for ifx pmcu driver 
*/
/*@{*/

/* PMCU Driver ioctl identifier */
enum {
	IFX_PMCU_IOCTL_STATE_SET = 0,
	IFX_PMCU_IOCTL_STATE_GET = 1,
	IFX_PMCU_IOCTL_INFO_GET = 2,
	IFX_PMCU_IOCTL_MAX = 3,
};

/*! \enum  IFX_PMCU_MODULE_t  
    \brief Definition of the modules
 */
typedef enum
{
	IFX_PMCU_MODULE_PMCU = -1,
	IFX_PMCU_MODULE_CPU = 0,
	IFX_PMCU_MODULE_ETH = 1,
	IFX_PMCU_MODULE_USB = 2,
	IFX_PMCU_MODULE_DSL = 3,
	IFX_PMCU_MODULE_WLAN = 4,
	IFX_PMCU_MODULE_DECT = 5,
	IFX_PMCU_MODULE_FXS = 6,
	IFX_PMCU_MODULE_FXO = 7,
	IFX_PMCU_MODULE_VE = 8,
	IFX_PMCU_MODULE_PPE = 9,
	IFX_PMCU_MODULE_SWITCH = 10,
	IFX_PMCU_MODULE_UART = 11,
	IFX_PMCU_MODULE_SPI = 12,
	IFX_PMCU_MODULE_SDIO = 13,
	IFX_PMCU_MODULE_PCI = 14,
	IFX_PMCU_MODULE_VLYNQ = 15,
	IFX_PMCU_MODULE_DEU = 16,
	IFX_PMCU_MODULE_CPU_PS = 17,
	IFX_PMCU_MODULE_GPTC = 18,
	IFX_PMCU_MODULE_USIF_UART = 19,		/* VR9 usage */
	IFX_PMCU_MODULE_USIF_SPI = 20,		/* VR9 usage */
	IFX_PMCU_MODULE_PCIE = 21,		/* VR9 usage */
	IFX_PMCU_MODULE_ID_MAX = 22,
} IFX_PMCU_MODULE_t;

#define MAX_PMCU_MODULE		IFX_PMCU_MODULE_ID_MAX
#define MAX_PMCU_SUB_MODULE	6

/*! \enum  IFX_PMCU_STATE_t  
    \brief Definition of power management state
 */
typedef enum
{
	IFX_PMCU_STATE_INVALID = -1,	/*!< State Invalid. */
	IFX_PMCU_STATE_D0 = 0,		/*!< State D0. Fully on */
	IFX_PMCU_STATE_D1 = 1,		/*!< State D1. Device dependent */
	IFX_PMCU_STATE_D2 = 2,		/*!< State D2. Device dependent */
	IFX_PMCU_STATE_D3 = 3,		/*!< State D3. Off */
} IFX_PMCU_STATE_t;

/*! \enum  IFX_PMCU_EVENT_t  
    \brief Event passed to the PMCU
 */
typedef enum
{
	IFX_PMCU_EVENT_NONE = 0,	/*!< No event to be reported */
	IFX_PMCU_EVENT_STATE = 1,	/*!< State change */
	IFX_PMCU_EVENT_ACTIVATED = 2,	/*!< Module activated */
	IFX_PMCU_EVENT_DEACTIVATED = 3,	/*!< Module deactivated */
	IFX_PMCU_EVENT_EXT1 = 4,	/*!< Device dependent event EXT1 */
	IFX_PMCU_EVENT_EXT2 = 5,	/*!< Device dependent event EXT2 */
} IFX_PMCU_EVENT_t;

/*! \enum  IFX_PMCU_RETURN_t  
    \brief Return value for PMCU functions and callbacks
 */
typedef enum
{
	IFX_PMCU_RETURN_SUCCESS = 0,	/*!< Operation success */
	IFX_PMCU_RETURN_DENIED = 1,	/*!< Operation denied */
	IFX_PMCU_RETURN_ERROR = 2,	/*!< Error condition */
} IFX_PMCU_RETURN_t;

/*! \enum  IFX_PMCU_MODULE_STATE_t
    \brief Structure used to set a state.
 */
typedef struct
{
	IFX_PMCU_MODULE_t pmcuModule;	/*!< Module */
	int pmcuModuleNr;		/*!< Module number (if applicable) */
	IFX_PMCU_STATE_t pmcuState;	/*!< Module State */
} IFX_PMCU_MODULE_STATE_t;

/*! \enum  IFX_PMCU_MODULE_INFO_t
    \brief Structure used to report an information to the PMCU
 */
typedef struct
{
	IFX_PMCU_MODULE_t pmcuModule;	/*!< Module */
	int pmcuModuleNr;		/*!< Module number (if applicable) */
	IFX_PMCU_STATE_t pmcuState;	/*!< Current module state */
	IFX_PMCU_EVENT_t pmcuEvent;	/*!< Event */
} IFX_PMCU_MODULE_INFO_t;

/*! \enum  IFX_PMCU_REGISTER_t
    \brief Structure used to register/unregister a driver to the PMCU
 */
typedef struct
{
	IFX_PMCU_MODULE_t pmcuModule;							/*!< Module */
	int pmcuModuleNr;								/*!< Module number (if applicable) */
	IFX_PMCU_RETURN_t (*ifx_pmcu_state_req) (IFX_PMCU_STATE_t pmcuState);		/*!< Callback used to change module's power stats */
	IFX_PMCU_RETURN_t (*ifx_pmcu_state_get) (IFX_PMCU_STATE_t *pmcuState);		/*!< Callback used to get module's power state */
	IFX_PMCU_RETURN_t (*ifx_pmcu_destroy) (void);					/*!< Callback used to inform module that PMCU driver is unloaded */
	IFX_PMCU_RETURN_t (*pre) (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t newState, IFX_PMCU_STATE_t oldState);	/*!< Callback to be called before module changes his state to new */
	IFX_PMCU_RETURN_t (*post) (IFX_PMCU_MODULE_t pmcuModule, IFX_PMCU_STATE_t newState, IFX_PMCU_STATE_t oldState);	/*!< Callback to be called after module changes his state to new state */
} IFX_PMCU_REGISTER_t;

/*@}*/ /* IFX_PMCU_DEFINITIONS */

#ifdef __KERNEL__
/*!
  \defgroup IFX_PMCU_KERNEL
  \ingroup IFX_PMCU
  \brief PMCU kernel API for device drivers
*/
/*@{*/

#if 0	// PMCU V1 API
/**
 * \fn IFX_return_t ifx_pmcu_info (IFX_PMCU_MODULE_INFO_t* pmcuInfo)
 * \brief Report an information to PMCU.
 * 
 * \param   pmcuInfo      Information to be reported
 * \return  IFX_SUCCESS   successful
 * \return  IFX_ERROR     error
 * \ingroup IFX_PMCU_KERNEL
 */
IFX_return_t ifx_pmcu_info (IFX_PMCU_MODULE_INFO_t* pmcuInfo);
#endif

/**
 * \fn IFX_return_t ifx_pmcu_state (IFX_PMCU_MODULE_STATE_t* pmcuState)
 * \brief Request module state change to PMCU.
 * 
 * \param   pmcuState     Information for requesting state change
 * \return  IFX_SUCCESS   successful
 * \return  IFX_ERROR     error
 * \ingroup IFX_PMCU_KERNEL
 */
IFX_return_t ifx_pmcu_state_req (IFX_PMCU_MODULE_STATE_t pmcuState);

/**
 * \fn IFX_return_t ifx_pmcu_register (IFX_PMCU_REGISTER_t* pmcuRegister)
 * \brief Register a device driver to the PMCU
 * 
 * \param   pmcuRegister  Registration Information
 * \return  IFX_SUCCESS   successful
 * \return  IFX_ERROR     error
 * \ingroup IFX_PMCU_KERNEL
 */
IFX_return_t ifx_pmcu_register (IFX_PMCU_REGISTER_t* pmcuRegister);

/**
 * \fn IFX_return_t ifx_pmcu_register (IFX_PMCU_REGISTER_t* pmcuRegister)
 * \brief Unregister a device driver to the PMCU
 * 
 * \param   pmcuUnregister  Unregistration Information. Only module name is required.
 * \return  IFX_SUCCESS     successful
 * \return  IFX_ERROR       error
 * \ingroup IFX_PMCU_KERNEL
 */
IFX_return_t ifx_pmcu_unregister (IFX_PMCU_REGISTER_t* pmcuUnregister);

/*@}*/ /* IFX_PMCU_KERNEL */

#else
/*!
  \defgroup IFX_PMCU_USER
  \ingroup IFX_PMCU
  \brief PMCU User API for application software
*/
/*@{*/

/**
 * \fn static inline int IFX_PMCU_STATE_SET(int fd, IFX_PMCU_MODULE_STATE_t *param)
 * \brief Set current module state.
 * 
 * \param   fd            file descriptor
 * \param   param         Pointer to structure #IFX_PMCU_MODULE_STATE_t
 * \return  IFX_SUCCESS   successful
 * \return  IFX_ERROR     error
 * \ingroup IFX_PMCU_USER
 */
static inline int IFX_PMCU_STATE_SET(int fd, IFX_PMCU_MODULE_STATE_t *param)
{
	return (ioctl((IFX_int32_t)fd, IFX_PMCU_IOCTL_STATE_SET, (IFX_int32_t)param));
}

/**
 * \fn static inline int IFX_PMCU_STATE_GET(int fd, IFX_PMCU_MODULE_STATE_t *param)
 * \brief Get current module state.
 * 
 * \param   fd            file descriptor
 * \param   param         Pointer to structure #IFX_PMCU_MODULE_STATE_t
 * \return  IFX_SUCCESS   successful
 * \return  IFX_ERROR     error
 * \ingroup IFX_PMCU_USER
 */
static inline int IFX_PMCU_STATE_GET(int fd, IFX_PMCU_MODULE_STATE_t *param)
{
	return (ioctl((IFX_int32_t)fd, IFX_PMCU_IOCTL_STATE_GET, (IFX_int32_t)param));
}

/**
 * \fn static inline int IFX_PMCU_INFO_GET(int fd, IFX_PMCU_MODULE_STATE_t *param)
 * \brief Get current module information.
 * 
 * \param   fd            file descriptor
 * \param   param         Pointer to structure #IFX_PMCU_MODULE_STATE_t
 * \return  IFX_SUCCESS   successful
 * \return  IFX_ERROR     error
 * \ingroup IFX_PMCU_USER
 */
static inline int IFX_PMCU_INFO_GET(int fd, IFX_PMCU_MODULE_INFO_t *param)
{
	return (ioctl((IFX_int32_t)fd, IFX_PMCU_IOCTL_INFO_GET, (IFX_int32_t)param));
}

/*@}*/ /* IFX_PMCU_USER */
#endif	/* __KERNEL__ */

#endif	/* _IFX_PMCU_H_ */
