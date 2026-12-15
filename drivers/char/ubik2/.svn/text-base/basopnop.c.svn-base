#undef __mips_dsp
#undef __armv6_dsp

#include <string.h>

#include "basop.h"
#include "basopG722.h"

static __int16 abs_sfunc(__int16 var1)                                                       { return var1; }
static __int32 L_absfunc(__int32 L_var1)                                                     { return L_var1; }
static __int16 addfunc(__int16 var1, __int16 var2 __attribute__((unused)))                   { return var1; } 
static __int16 subfunc(__int16 var1, __int16 var2 __attribute__((unused)))                   { return var1; }
static __int32 L_addfunc(__int32 L_var1, __int32 L_var2 __attribute__((unused)))             { return L_var1;}
static __int32 L_subfunc(__int32 L_var1, __int32 L_var2 __attribute__((unused)))             { return (__int16)L_var1; }
static __int16 shlfunc(__int16 var1,int var2 __attribute__((unused)))                        { return var1; }
static __int16 shrfunc(__int16 var1,int var2 __attribute__((unused)))                        { return var1; }
static __int32 L_shlfunc(__int32 L_var1, int var2 __attribute__((unused)))                   { return L_var1; }
static __int32 L_shrfunc(__int32 L_var1, int var2 __attribute__((unused)))                   { return L_var1; }
static __int32 L_msufunc(__int32 L_var3, __int16 var1 __attribute__((unused)), __int16 var2 __attribute__((unused))) { return L_var3; }
static __int32 L_macfunc(__int32 L_var3, __int16 var1 __attribute__((unused)), __int16 var2 __attribute__((unused))) { return L_var3; }
static __int32 L_multfunc(__int16 var1,__int16 var2 __attribute__((unused)))                 { return var1; }
static __int16 multfunc(__int16 var1, __int16 var2 __attribute__((unused)))                  { return var1; }
static __int16 macfunc(__int16 var3, __int16 var1 __attribute__((unused)), __int16 var2 __attribute__((unused))) { return var3; }
static __int16 saturefunc(__int32 L_var3) { return L_var3; }

static Word16 g722_filtezfunc(Word16 dlt[] __attribute__((unused)), Word16 bl[] __attribute__((unused))) { return 0;};
static void g722_upzerofunc (Word16 dlt [], Word16 bl []) { return;};
static Word16 g722_filtepfunc (Word16 rlt[], Word16 al[]) { return 0;}
static void g722_uppol1func(Word16 al[], Word16 plt[]) { return; }
static void g722_uppol2func(Word16 al[], Word16 plt[]) { return; }
static Word16 g722_quantlfunc (Word16 el, Word16 detl) { return 0;}
static void g722_qmf_filterfunc(Word32 *paccuma, Word32 *paccumb, Word16 delayx[]) { return; }

#define L_addspeedfunc  L_addfunc
#define addspeedfunc    addfunc
#define shlspeedfunc    shlfunc
#define L_shlspeedfunc  L_shlfunc
#define L_macspeedfunc  L_macfunc
#define L_multspeedfunc L_multfunc
#define multspeedfunc   multfunc
#define macspeedfunc    macfunc

#define ACTUAL  nop
#include "basoptest.h"
