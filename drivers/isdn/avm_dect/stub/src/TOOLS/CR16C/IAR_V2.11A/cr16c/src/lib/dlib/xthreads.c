/* xthreads.c Initialization function for thread-local storage in a structure. 
*/
/* Copyright (C) 2005 IAR Systems.  All rights reserved. */
#include <yvals.h>

#if 1

#if _DLIB_THREAD_SUPPORT == 3

#include <stdlib.h>
#include <xtime.h>

#pragma language = extended 

void *_Allocate_TLS(void)
{
  /* Determine size of area to allocate */
  int size =   (_INIT_MEM *) __segment_end("__TLS_INIT") 
             - (_INIT_MEM *) __segment_begin("__TLS_INIT");
  /* Allocate it on the specified heap */
  char _DLIB_TLS_MEMORY *p = 
    (char _DLIB_TLS_MEMORY *) _GLUE(_DLIB_TLS_MEMORY,malloc)(size);
  /* Initialize it */
  _INIT_MEM *q = __segment_begin("__TLS_INIT");
  for (int i = 0; i < size; ++i)
  {
    *p++ = *q++;
  }
  return p;
}

typedef Dstrule *_Isdst_rules_t;
_TLS_DATA_DECL(_Isdst_rules_t, _Isdst_rules);

void _Deallocate_TLS(void *p)
{
  free(_TLS_REFERENCE(_Isdst_rules_t, _Isdst_rules, p));
  _GLUE(_DLIB_TLS_MEMORY,free)(p);
}

#endif /* _DLIB_THREAD_SUPPORT == 3 */
#else

#include <locale.h>
#include <string.h>

#include <xtls.h>
#include <xmtloc.h>
#include <xtime.h>
#include <xencoding.h>

#if _DLIB_THREAD_SUPPORT == 3

#if _DLIB_FULL_LOCALE_SUPPORT
#include <limits.h>
static void 
_Initialize_TLS_lconv(struct lconv *p)
{
  p->currency_symbol = "";
  p->int_curr_symbol = "";
  p->mon_decimal_point = "";
  p->mon_grouping = "";
  p->mon_thousands_sep = "";
  p->negative_sign = "";
  p->positive_sign = "";
  p->frac_digits = CHAR_MAX;
  p->n_cs_precedes = CHAR_MAX;
  p->n_sep_by_space = CHAR_MAX;
  p->n_sign_posn = CHAR_MAX;
  p->p_cs_precedes = CHAR_MAX;
  p->p_sep_by_space = CHAR_MAX;
  p->p_sign_posn = CHAR_MAX;
  p->int_frac_digits = CHAR_MAX;
  p->decimal_point = ".";
  p->grouping = "";
  p->thousands_sep = "";
  p->_Frac_grouping = "";
  p->_Frac_sep = "";
  p->_False = "false";
  p->_True = "true";
  p->_No = "";
  p->_Yes = "";
}

static void 
_Initialize_TLS_Locale_profile(struct _Locale_Profile_t *p)
{
  #if _NCAT != 6
    #error "_NCAT not 6, change the initialization"
  #endif /* _NCAT != 6 */
  p->_Array[0] = _LocaleC_id;
  p->_Array[1] = _LocaleC_id;
  p->_Array[2] = _LocaleC_id;
  p->_Array[3] = _LocaleC_id;
  p->_Array[4] = _LocaleC_id;
  p->_Array[5] = _LocaleC_id;
  p->_Encoding = _EncodingSb_Id;
}
#endif /* _DLIB_FULL_LOCALE_SUPPORT */

void 
_Initialize_TLS(struct __TLS *p)
{
  int i;
  for (i = 0; i < sizeof(struct __TLS); ++i)
  {
    *(char *)p = 0;
  }
  p->_TzoneStr = "";
  p->_IsdstStr = "";
  p->_Randseed = 1; 
  p->_Strtok_ssave = "";
  #if _DLIB_FULL_LOCALE_SUPPORT
    _Initialize_TLS_lconv(&p->_Locale_lconv);
    _Initialize_TLS_Locale_profile(&p->_Locale_Profile);
  #endif /* _DLIB_FULL_LOCALE_SUPPORT */
}

struct __TLS *
_Allocate_TLS(void)
{
  struct __TLS *p = (struct __TLS *) malloc(sizeof(struct __TLS));
  _Initialize_TLS(p);
  return p;
}

void 
_Destruct_TLS(struct __TLS *p)
{
  free(p->_Isdst_rules);
}

void 
_Deallocate_TLS(struct __TLS *p)
{
  _Destruct_TLS(p);
  free(p);
}

#endif /* _DLIB_THREAD_SUPPORT == 3 */

#endif
