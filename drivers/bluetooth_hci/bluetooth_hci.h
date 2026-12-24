/*-----------------------------------------------------------------------------------------------*\
 *
 *  $id$
 *
 *  $Log: bluetooth_hci.h $
 *  Revision 1.2  2004/03/24 09:18:41Z  ddorau
 *  Revision 1.1  2004/02/24 15:52:36Z  mpommerenke
 *  Initial revision
 *  Revision 1.5  2004/01/29 09:02:49Z  ddorau
 *  Revision 1.4  2004/01/20 16:12:11Z  ddorau
 *  Revision 1.2  2003/12/22 08:57:58Z  mpommerenke
 *
\*-----------------------------------------------------------------------------------------------*/
#ifndef _MANU_H_
#define _MANU_H_

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#define MODULE_NAME     "bluetooth_hci"
#define MANU_DEBUG      


/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#if defined(MANU_DEBUG)
#define DEB_ERR(args...)     if (debug > 0) printk(KERN_ERR args)
#define DEB_WARN(args...)    if (debug > 1) printk(KERN_WARN args)
#define DEB_INFO(args...)    if (debug > 2) printk(KERN_INFO args)
#define DEB_TRC(args...)   if (debug > 3) printk(KERN_INFO args)
#else /*--- #if defined(MANU_DEBUG) ---*/
#define DEB_ERR(args...)
#define DEB_WARN(args...)
#define DEB_INFO(args...)
#define DEB_TRC(args...)
#endif /*--- #else ---*/ /*--- #if defined(MANU_DEBUG) ---*/

#include <asm/ioctl.h>
#endif /*--- #if defined(__KERNEL__) ---*/

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
#if defined(__KERNEL__)
#endif /*--- #if defined(__KERNEL__) ---*/
#endif /*--- #ifndef _MANU_H_ ---*/
