#ifndef _logging_h
#define _logging_h

/**
 * AVM/(JBR|RST) 208,2009 logging.h
 *
 * Logging functions, to be used in kernel- and userspace
 */

#ifndef __KERNEL__
#include <stdio.h>
#endif

/* TODO: this should go into config.h */
#define LOGPREFIX "nlaudio:"

//#ifndef LOGLEVEL
//#warning "LOGLEVEL not defined. Defaulting to 1"
#define LOGLEVEL 1
//#endif

/*
 * Use NOTRACE to disable trace-messages in certain modules.
 */
#if LOGLEVEL > 4 && !defined(NOTRACE)
#if defined(__GNUC__)
#if defined(__KERNEL__)
#define print_trace(_fmt, ...) printk(LOGPREFIX "TRC:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define print_trace(_fmt, ...) fprintf(stderr, LOGPREFIX "TRC:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif /* __KERNEL__ */
#else  /* __GNUC__ */
#define print_trace(_fmt, ...) fprintf(stderr, LOGPREFIX "TRC:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, __VA_ARGS__)
#endif
#else
#define print_trace(_fmt, ...) do {} while(0)
#endif

#if LOGLEVEL > 3 && !defined(NODEBUG)
#if defined(__GNUC__)
#if defined(__KERNEL__)
#define print_debug(_fmt, ...) printk(LOGPREFIX "DBG:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define print_debug(_fmt, ...) fprintf(stderr, LOGPREFIX "DBG:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif /* __KERNEL__ */
#else  /* __GNUC__ */
#define print_debug(_fmt, ...) fprintf(stderr, LOGPREFIX "DBG:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, __VA_ARGS__)
#endif
#else
#define print_debug(_fmt, ...) do {} while(0)
#endif

#if LOGLEVEL > 2
#if defined(__GNUC__)
#if defined(__KERNEL__)
#define print_info(_fmt, ...) printk(LOGPREFIX "INF:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define print_info(_fmt, ...)  fprintf(stderr, LOGPREFIX "INF:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif /* __KERNEL__ */
#else  /* __GNUC__ */
#define print_info(_fmt, ...)  fprintf(stderr, LOGPREFIX "INF:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, __VA_ARGS__)
#endif
#else
#define print_info(_fmt, ...) do {} while(0)
#endif

#if LOGLEVEL > 1
#if defined(__GNUC__)
#if defined(__KERNEL__)
#define print_warn(_fmt, ...) printk(LOGPREFIX "WRN:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define print_warn(_fmt, ...)  fprintf(stderr, LOGPREFIX "WRN:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif /* __KERNEL__ */
#else  /* __GNUC__ */
#define print_warn(_fmt, ...)  fprintf(stderr, LOGPREFIX "WRN:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, __VA_ARGS__)
#endif
#else
#define print_warn(_fmt, ...) do {} while(0)
#endif

#if LOGLEVEL > 0
#if defined(__GNUC__)
#if defined(__KERNEL__)
#define print_error(_fmt, ...) printk(LOGPREFIX "ERR:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#else
#define print_error(_fmt, ...)  fprintf(stderr, LOGPREFIX "ERR:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, ##__VA_ARGS__)
#endif /* __KERNEL__ */
#else  /* __GNUC__ */
#define print_error(_fmt, ...)  fprintf(stderr, LOGPREFIX "ERR:%s:%d: " _fmt "\n", __FUNCTION__, __LINE__, __VA_ARGS__)
#endif
#else
#define print_error(_fmt, ...) do {} while(0)
#endif

#if LOGLEVEL > 0
#if defined(__GNUC__)
#if defined(__KERNEL__)
#define print_raw(_fmt, ...) printk(LOGPREFIX _fmt "\n", ##__VA_ARGS__)
#else
#define print_raw(_fmt, ...)  fprintf(stderr, LOGPREFIX _fmt "\n", ##__VA_ARGS__)
#endif /* __KERNEL__ */
#else  /* __GNUC__ */
#define print_raw(_fmt, ...)  fprintf(stderr, LOGPREFIX _fmt "\n", __VA_ARGS__)
#endif
#else
#define print_raw(_fmt, ...) do {} while(0)
#endif

#endif /* _logging_h */
