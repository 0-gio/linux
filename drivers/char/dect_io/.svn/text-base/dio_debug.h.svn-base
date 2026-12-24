#ifndef _DECT_UICP_DEBUG_H_
#define _DECT_UICP_DEBUG_H_

#if defined(DEB_ERR)
#undef DEB_ERR
#endif
#if defined(DEB_WARN)
#undef DEB_WARN
#endif
#if defined(DEB_INFO)
#undef DEB_INFO
#endif
#if defined(DEB_TRC)
#undef DEB_TRC
#endif
#define DEB_ERR(a...) printk(KERN_ERR a);
#define DEB_WARN(a...) printk(KERN_WARNING a);
/*--- #define DEB_INFO(a...) printk (KERN_INFO a); ---*/
#define DEB_INFO(a...)
/*--- #define DEB_TRC(a...) printk (KERN_DEBUG a); ---*/
#define DEB_TRC(a...)

#endif
