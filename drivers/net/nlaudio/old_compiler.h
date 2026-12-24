#ifndef _COMPILER_H_
#define _COMPILER_H_

/**
 * AVM/JBR 20081106 compiler.h
 * Compiler and language specific defines go in here.
 */

#if !defined(UNUSED)
#if defined(__GNUC__)
# define UNUSED(x) x __attribute__((unused))
#else
# define UNUSED(x) x
#endif
#endif

#if !defined(__unused)
#if defined(__GNUC__)
# define __unused __attribute__((unused))
#else
# define __unused
#endif
#endif

#if defined(WIN32)
# define __func__  __FUNCTION__
#endif

#ifdef __cplusplus
#define NULL 0
#endif

/**
 * EXPORT_SYMBOL Mark function as export.
 * @_x: Function name
 *
 * This macro is used to control visibility of exported symbols. That is, by
 * default all symbols are stripped from the binaries and only symbols declared
 * with this macro are exported.
 * Remark: Indeed this macros nothing. It's just used to mark the symbols for
 *         an external parser which builds a whitelist.
 */
#define EXPORT_SYMBOL(_x)

#endif /* _COMPILER_H_ */
