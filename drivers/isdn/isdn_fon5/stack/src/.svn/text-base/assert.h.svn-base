/*---------------------------------------------------------------------------*\
 * $Id: assert.h 1.1 2005/02/10 12:59:52Z MPlein Exp $
 * $Log: assert.h $
 * Revision 1.1  2005/02/10 12:59:52Z  MPlein
 * Initial revision
\*---------------------------------------------------------------------------*/

#ifndef _ASSERT_H
#define _ASSERT_H


# if defined (__linux__)
#if (! defined(NDEBUG))
# define assert(exp) (void)( (exp) || (printk("ASSERT: %s %s %d\n", #exp, __FILE__, __LINE__), 0) )
#else /* (! defined(NDEBUG)) */
# define assert(exp) (void)( 0 )
#endif /* (! defined(NDEBUG)) */
# endif /*if defined(__linux__) ---*/

#ifdef __cplusplus
}
#endif

#endif      /*----- _BASETYPE.H_ -----*/
