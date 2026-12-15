/****************************************************************************
                               Copyright  2009
                            Infineon Technologies AG
                     Am Campeon 1-12; 81726 Munich, Germany
  For licensing information, see the file 'LICENSE' in the root folder of
  this software module.

 *****************************************************************************
   \file ifx_ethsw_linux.c
   \remarks implement IOCTL wrapper function 
 *****************************************************************************/

#include <linux/module.h>
#include <linux/fs.h>
#include <linux/string.h>
#include <switch_api/ifx_ethsw_kernel_api.h>
#include "switch_api/ifx_ethsw_linux.h"

/********************/
/* Global Variables */
/********************/
IFX_ETHSW_IOCTL_WRAPPER_CTX_t *pIOCTL_Wrapper_Ctx;
IFX_boolean_t KernelAPI_AccessFlag = IFX_FALSE;

unsigned int g_debug=0;
module_param(g_debug, uint, 0);

/******************************/
/* Local Macros & Definitions */
/******************************/
#define IFX_ETHSW_SWITCH_DEV_NAME "switch_api"

/************************/
/* Function Declaration */
/************************/
static int IFX_ETHSW_Open( struct inode *inode, struct file *filp );
static int IFX_ETHSW_Release( struct inode *inode, struct file *filp );
static int IFX_ETHSW_Ioctl(struct inode *inode, struct file *filp, unsigned int nCmd, unsigned long nArg);

/*****************/
/* Function Body */
/*****************/
/**
   This is the switch ioctl wrapper function.

   \param pHandle This parameter is a pointer to the ioctl handle context.
   \param command This is ioctl command.
   \param arg This ioctl parameter pass from user space.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
   - An error code in case an error occurred.
*/
IFX_return_t IFX_ETHSW_LowLevelCommandSearch (void *pHandle, int command, int arg)
{
   IFX_ETHSW_ioctlHandle_t *pDrv = (IFX_ETHSW_ioctlHandle_t*) pHandle;
   IFX_ETHSW_lowLevelFkts_t *pLlTable = pDrv->pLlTable;

#ifdef DEBUG
    IFXOS_PRINT_INT_RAW("DEBUG> %s[%d]: IOC_TYPE=%x, IOC_NR=%x \n",__func__,__LINE__,
            _IOC_TYPE(command), _IOC_NR(command));
#endif
   do {
      if (_IOC_TYPE(command) == pLlTable->nType)
      {
         /* This table contains the low-level function for the IOCTL commands
            with the same MAGIC-Type numer. */
         IFX_ll_fkt     fkt;
         IFX_uint32_t   size;
         IFX_return_t   retvalue;
         IFX_uint32_t   cmdNr = _IOC_NR(command);

         if (cmdNr >= pLlTable->nNumFkts)
         {
#ifdef DEBUG
            IFXOS_PRINT_INT_RAW("DEBUG> %s[%d]: cmdNr=%d, nNumFkts=%d \n",__func__,__LINE__,
                cmdNr, pLlTable->nNumFkts);
#endif
            /* Number out of range. No function available for this
               command number. */
            return IFX_ERROR;
         }

         fkt = pLlTable->pFkts[cmdNr];
         if (fkt == IFX_NULL)
            /* No low-level function given for this command. */
            return IFX_ERROR;

         /* Copy parameter from userspace. */
         size = _IOC_SIZE(command);
         if (size > PARAM_BUFFER_SIZE)
            /* Local temporary buffer to store the parameter is to small. */
            return IFX_ERROR;
         
        if ( KernelAPI_AccessFlag == IFX_FALSE )
        {
            //printk("Switch API: %d\n", KernelAPI_AccessFlag);

            copy_from_user((void *)(pDrv->paramBuffer),(const void __user *) arg, (unsigned long)size);
            /* Now call the low-level function with the right low-level context
            handle and the local copy of the parameter structure of 'arg'. */
#ifdef DEBUG_LINUX_WRAPPER
            IFXOS_PRINT_INT_RAW("pDrv=%p, pDrv->pLlHandle=%p\n", pDrv, pDrv->pLlHandle);
#endif
            retvalue = fkt(pDrv->pLlHandle, (IFX_uint32_t)pDrv->paramBuffer);

            /* Copy parameter to userspace. */
            if (_IOC_DIR(command) & _IOC_READ)
            {
            /* Todo: */
            // special case
            //if ( command == IFX_PSB6970_QOS_MFC_ALL_GET)
            //{
            //    IFX_PSB6970_QoS_MfcAll_t *ptr;
            //    ptr = (IFX_PSB6970_QoS_MfcAll_t *)pDrv->paramBuffer;
            //    copy_to_user((void __user *)(arg + sizeof(IFX_PSB6970_QoS_MfcCfg_t)), (const void *)(ptr->pFilter), sizeof(IFX_PSB6970_QoS_MfcCfg_t));
            //    ptr->pFilter = (IFX_PSB6970_QoS_MfcCfg_t *)(arg + sizeof(IFX_PSB6970_QoS_MfcCfg_t));
            //}
            /* Only copy back to userspace if really required */
            copy_to_user((void __user *)arg, (const void *)(pDrv->paramBuffer), (unsigned long)size);
            }
        }
        else
        {
            //printk("Kernel API: %d\n", KernelAPI_AccessFlag);
            memcpy((void *)(pDrv->paramBuffer),(const void *) arg, (unsigned long)size);
            retvalue = fkt(pDrv->pLlHandle, (IFX_uint32_t)pDrv->paramBuffer);
            memcpy((void *)arg, (const void *)(pDrv->paramBuffer), (unsigned long)size);
        }
         
         return retvalue;      
      }
      /* If command was not found in the current table index, look for the next
         linked table. Search till it is found or we run out of tables. */
      pLlTable = pLlTable->pNext;
   } while (pLlTable != IFX_NULL);

#ifdef DEBUG
    IFXOS_PRINT_INT_RAW("DEBUG> %s[%d]: No supported command low-level function found.\n",__func__,__LINE__);
#endif
   /* No supported command low-level function found. */
   return IFX_ERROR;
}

/** The driver callbacks that will be registered with the kernel*/
static struct file_operations swapi_fops =
{
#ifdef MODULE
owner:
        THIS_MODULE,
#endif
        ioctl:
                IFX_ETHSW_Ioctl,
        open:
                IFX_ETHSW_Open,
        release:
                IFX_ETHSW_Release
};

/**
   This is the switch ioctl wrapper function.

   \param *inode Pointer to struct inode
   \param *filp Pointer to struct file
   \param nCmd This is ioctl command.
   \param nArg This ioctl parameter pass from user space. 

   \return Return value as follows:
   - IFX_SUCCESS: if successful
   - An error code in case an error occurred.
*/
static int IFX_ETHSW_Ioctl(struct inode *inode, struct file *filp,
                unsigned int nCmd, unsigned long nArg)

{
    IFX_ETHSW_devoneData_t *p;
    IFX_int32_t ret;
    IFX_ETHSW_IOCTL_WRAPPER_CTX_t *pDev;
    p = filp->private_data;
    pDev=pIOCTL_Wrapper_Ctx;

//#ifdef DEBUG_LINUX_WRAPPER
#ifdef DEBUG
    IFXOS_PRINT_INT_RAW("DEBUG> Minor number = %d\n", p->minor_number);
#endif

    if ( KernelAPI_AccessFlag == IFX_TRUE )
    {
        IFXOS_PRINT_INT_RAW("\nKernel API is now processing.\n\n" );
        return IFX_ERROR;
    }
    
#if 0
    if ( p->minor_number >= pDev->nExternalSwitchNum)
    {
        IFXOS_PRINT_INT_RAW("\nNot support minor number %d\n\n", p->minor_number );
        return IFX_ERROR;
    }
#endif
    if ( p->minor_number == 0 )
    {
        if ( pDev->bInternalSwitch == IFX_TRUE )
            pDev->pIoctlHandle->pLlHandle = pDev->pEthSWDev[0];
        else 
        {
            IFXOS_PRINT_INT_RAW("\nNot support internal switch\n\n" );
            return IFX_ERROR;
        }
    }
    else
    {
        if ( p->minor_number <= pDev->nExternalSwitchNum )
            pDev->pIoctlHandle->pLlHandle = pDev->pEthSWDev[p->minor_number];
        else 
        {
            IFXOS_PRINT_INT_RAW("\nNot support external switch number = %d\n\n", p->minor_number );
            return IFX_ERROR;
        }
    }
    ret = IFX_ETHSW_LowLevelCommandSearch (pDev->pIoctlHandle, nCmd, nArg);

    return ret;
}

/**
   This is the switch char device open function.

   \param inode Pointer to struct inode.
   \param filp Pointer to struct file.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
static int IFX_ETHSW_Open( struct inode *inode, struct file *filp )
{
    unsigned int minorNum, majorNum; 
    IFX_ETHSW_devoneData_t *p;

    if ( KernelAPI_AccessFlag == IFX_TRUE )
    {
        IFXOS_PRINT_INT_RAW("\nKernel API is now processing.\n\n" );
        return IFX_ERROR;
    }

    minorNum = MINOR(inode->i_rdev);
    majorNum = MAJOR(inode->i_rdev);

    p = kmalloc(sizeof(IFX_ETHSW_devoneData_t), GFP_KERNEL);
    if (p == IFX_NULL)
    {
          IFXOS_PRINT_INT_RAW(KERN_INFO "IFX_ETHSW_Open: kmalloc failed\n\r");
          return IFX_ERROR;
    }
    p->minor_number = minorNum;
    filp->private_data = p;
    return IFX_SUCCESS;
}

/**
   This is the switch char device release function.

   \param inode Pointer to struct inode.
   \param filp Pointer to struct file.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
static int IFX_ETHSW_Release( struct inode *inode, struct file *filp )
{
    if (filp->private_data) {
        kfree(filp->private_data);
        filp->private_data = NULL;
    }
    return IFX_SUCCESS;
}

/**
   This is the switch char device register function.

   \param Major Manor number.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_Drv_Register(IFX_uint32_t Major)
{
    IFX_int32_t result = 0;
    result = register_chrdev (Major, IFX_ETHSW_SWITCH_DEV_NAME, &swapi_fops); // xxx
    if (result < 0) 
    {
            IFXOS_PRINT_INT_RAW (KERN_INFO "SWAPI: Register Char Dev failed!\n");
            unregister_chrdev(Major, IFX_ETHSW_SWITCH_DEV_NAME);
            return  IFX_ERROR;
    }
    else 
    {
            IFXOS_PRINT_INT_RAW (KERN_INFO "SWAPI: Registered character device [%s] with major no [%d]\n", 
                            IFX_ETHSW_SWITCH_DEV_NAME, Major);
    }
    return IFX_SUCCESS;

}

/**
   This is the switch char device unregister function.

   \param Major Manor number.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_Drv_UnRegister (IFX_uint32_t Major)
{
    unregister_chrdev(Major, IFX_ETHSW_SWITCH_DEV_NAME);
    IFXOS_PRINT_INT_RAW (KERN_INFO "SWAPI: No Return Value, suppose 'Successfully Unregistered character device' \n" );
    return IFX_SUCCESS;
}

/**
   This is the switch ioctl wrapper init function.

   \param pInit Pointer to init data structure

   \return Return value as follows:
   - pDev: if successful
*/
IFX_void_t *IFX_ETHSW_IOCTL_WrapperInit(IFX_ETHSW_IOCTL_wrapperInit_t *pInit)
{
    IFX_ETHSW_IOCTL_WRAPPER_CTX_t *pDev;
    IFX_uint8_t i;

    pDev = (IFX_ETHSW_IOCTL_WRAPPER_CTX_t*) kmalloc (sizeof (IFX_ETHSW_IOCTL_WRAPPER_CTX_t), GFP_KERNEL);
    pDev->bInternalSwitch = IFX_FALSE;
    pDev->nExternalSwitchNum = 0;
    pDev->pIoctlHandle = (IFX_ETHSW_ioctlHandle_t*) kmalloc (sizeof (IFX_ETHSW_ioctlHandle_t), GFP_KERNEL);
    pDev->pIoctlHandle->pLlTable = pInit->pLlTable;
    for (i=0; i<IFX_ETHSW_DEV_MAX; i++)
    {
        pDev->pEthSWDev[i] = IFX_NULL;
    }

    pIOCTL_Wrapper_Ctx = pDev;

    return pDev;
}

/**
   This is the switch ioctl wrapper add device function.

   \param pIoctlDev Pointer to ioctl wrapper context. 
   \param pCoreDev Pointer to low level device context.
   \param eDevType Device type. 
   \param eMinorNum Minor number.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_IOCTL_WrapperDeviceAdd(IFX_ETHSW_IOCTL_WRAPPER_CTX_t *pIoctlDev, IFX_void_t *pCoreDev, IFX_uint8_t nMinorNum)
{
    pIoctlDev->pEthSWDev[nMinorNum] = pCoreDev;
    if ( nMinorNum == 0)
        pIoctlDev->bInternalSwitch = IFX_TRUE; 
    else if ( nMinorNum > 0)
        pIoctlDev->nExternalSwitchNum++; 
    
#ifdef DEBUG_LINUX_WRAPPER
    IFXOS_PRINT_INT_RAW("\n Device Number  = %d\n\n", nMinorNum);
#endif

    return IFX_SUCCESS;
}

/**
   This is the switch ioctl wrapper cleanup function.

   \return Return value as follows:
   - IFX_SUCCESS: if successful
*/
IFX_return_t IFX_ETHSW_IOCTL_WrapperCleanUp(IFX_void_t)
{
    IFX_ETHSW_IOCTL_WRAPPER_CTX_t *pDev = pIOCTL_Wrapper_Ctx;

    if (pDev->pIoctlHandle != IFX_NULL)
    {
        kfree(pDev->pIoctlHandle);
        pDev->pIoctlHandle = IFX_NULL;
    }


    if (pDev != IFX_NULL)
    {
        kfree(pDev);
        pDev = IFX_NULL;
    }

    return IFX_SUCCESS;
}

IFX_ETHSW_HANDLE ifx_ethsw_kopen(char *name)
{
    IFX_ETHSW_IOCTL_WRAPPER_CTX_t *pDev;

    //int minor_number;

    // process /dev/switch/minor string
    char *needle = "/";
    char *buf = strstr(name, needle);
    pDev=pIOCTL_Wrapper_Ctx;

    buf[0]='\0';
    name=buf+strlen(needle); // pointer to dev
    buf = strstr(name, needle);
    buf[0]='\0';
    name=buf+strlen(needle); // pointer to switch
    buf = strstr(name, needle);
    buf[0]='\0';
    name=buf+strlen(needle); // pointer to minor
    
    //minor_number = atoi(name);

    if ( KernelAPI_AccessFlag == IFX_TRUE )
    {
        IFXOS_PRINT_INT_RAW("\nKernel API is now processing.\n\n" );
        return IFX_ERROR;
    }

    // FIX ME
    if (strcmp(name, "0") == 0 )
    {
        if ( pDev->bInternalSwitch == IFX_TRUE )
            pDev->pIoctlHandle->pLlHandle = pDev->pEthSWDev[0];
        else 
        {
            IFXOS_PRINT_INT_RAW("\nNot support internal switch\n\n" );
            return IFX_ERROR;
        }
    }
    else if (strcmp(name, "1") == 0 )
        pDev->pIoctlHandle->pLlHandle = pDev->pEthSWDev[1];
    else
    {
        IFXOS_PRINT_INT_RAW("\nNot support external switch number = %s\n\n", name);
        return IFX_ERROR;
    }
    
    KernelAPI_AccessFlag = IFX_TRUE;

    return (IFX_ETHSW_HANDLE)pDev->pIoctlHandle;
}

int ifx_ethsw_kioctl(IFX_ETHSW_HANDLE handle, unsigned int command, unsigned int arg)
{
    IFX_int32_t ret;

    ret = IFX_ETHSW_LowLevelCommandSearch ((void *)handle, command, arg);

    return ret;
}

int ifx_ethsw_kclose(IFX_ETHSW_HANDLE handle)
{
    IFX_ETHSW_ioctlHandle_t *pDrv = (IFX_ETHSW_ioctlHandle_t*) handle;

    pDrv->pLlHandle = IFX_NULL;

    KernelAPI_AccessFlag = IFX_FALSE;

    return IFX_SUCCESS;
}

EXPORT_SYMBOL(ifx_ethsw_kopen);
EXPORT_SYMBOL(ifx_ethsw_kioctl);
EXPORT_SYMBOL(ifx_ethsw_kclose);
