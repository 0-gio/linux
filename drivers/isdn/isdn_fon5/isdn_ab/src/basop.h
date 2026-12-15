#ifndef BASOP_H_INCLUDED
#define BASOP_H_INCLUDED

#if !defined(__KERNEL__)
#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
#endif/*--- #if !defined(__KERNEL__) ---*/

#ifdef WIN32
#include <assert.h>
#endif

#include "typedef.h"

#define MAX_32 (__int32)0x7fffffffL
#define MIN_32 (__int32)0x80000000L

#define MAX_16 (__int16)0x7fff
#define MIN_16 -32768 //(__int16)0x8000


#if defined(__mips_dsp)
typedef short v2q15 __attribute__ ((vector_size(4)));
#endif/*--- #if defined(__mips_dsp) ---*/
/*
**
** implementation of inline functions
**
*/
#if defined(MIPSEL) || defined(MIPSEB)
#define BASOP_MIPS_OPTIMIZE
#endif/*--- #if defined(MIPSEL) || defined(MIPSEB) ---*/

/*___________________________________________________________________________
 |                                                                           |
 |   Functions                                                               |
 |___________________________________________________________________________|
*/


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : sature                                                  |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Limit the 32 bit input to the range of a 16 bit word.                  |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1                                                                 |
 |            32 bit long signed integer (__int32) whose value falls in the  |
 |            range : 0x8000 0000 <= L_var1 <= 0x7fff ffff.                  |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |            16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 sature(__int32 L_var1)
{
    __int16 var_out;
#if defined(__mips_dsp)
    var_out = __builtin_mips_shll_s_w(L_var1, 16) >> 16;
#elif defined(__armv6_dsp)
    register __int32 erg;
	asm __volatile__("ssat %0, #16, %1\n\t"
	    : "=r" (erg)
	    : "r" (L_var1)
	    : "cc");
        return (__int16)erg;
#else
	if(likely(L_var1 <= 0X00007fffL)) {
		if (likely(L_var1 >= (__int32)0xffff8000L)) {
			var_out = (__int16)L_var1;
		}
		else {
            var_out = MIN_16;
		}
	}
	else {
        var_out = MAX_16;
	}
#endif
    return(var_out);
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : add                                                     |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Performs the addition (var1+var2) with overflow control and saturation;|
 |    the 16 bit result is set at +32767 when overflow occurs or at -32768   |
 |    when underflow occurs.                                                 |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/
/*def*/static inline __int16 add(__int16 var1,__int16 var2)
{
#if defined(__mips_dsp)
    return (__int16)(int)__builtin_mips_addq_s_ph((v2q15)(int)var1, (v2q15)(int)var2);
#elif defined(__armv6_dsp)
    register __int32 erg;
    register __int32 _var1 = (__int32)var1 << 16;
    register __int32 _var2 = (__int32)var2 << 16;
	asm __volatile__(	"qadd %0, %1, %2\n\t"
	    : "=r" (erg)
	    : "r" (_var1), "r" (_var2)
	    : "cc");
        return (__int16)(erg >> 16);
#else/*--- #if defined(__mips_dsp) ---*/
    return sature((__int32) var1 + (__int32) var2);
#endif/*--- #else ---*//*--- #if defined(__mips_dsp) ---*/
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : sub                                                     |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Performs the subtraction (var1+var2) with overflow control and satu-   |
 |    ration; the 16 bit result is set at +32767 when overflow occurs or at  |
 |    -32768 when underflow occurs.                                          |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 sub(__int16 var1,__int16 var2)
{
#if defined(__mips_dsp)
    return (__int16)(int)__builtin_mips_subq_s_ph((v2q15)(int)var1, (v2q15)(int)var2);
#elif defined(__armv6_dsp)
    register __int32 erg;
    register __int32 _var1 = (__int32)var1 << 16;
    register __int32 _var2 = (__int32)var2 << 16;
	asm __volatile__(	"qsub %0, %1, %2\n\t"
	    : "=r" (erg)
	    : "r" (_var1), "r" (_var2)
	    : "cc");
        return (__int16)(erg >> 16);
#else/*--- #if defined(__mips_dsp) ---*/
    return sature((__int32) var1 - (__int32) var2);
#endif/*--- #else ---*//*--- #if defined(__mips_dsp) ---*/
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : abs_s                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Absolute value of var1; abs_s(-32768) = 32767.                         |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0x0000 0000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/
/*def*/static inline __int16 abs_s(__int16 var1)
{
    __int16 var_out;
#if defined(__mips_dsp)
    return (__int16) (int)(__builtin_mips_absq_s_ph((v2q15)(int)var1));
#else/*--- #if defined(__mips_dsp) ---*/

	if(var1 >= 0) {
		var_out = var1;
	}
	else if(likely(var1 != MIN_16)) {
		var_out = -var1;
	}
	else {
		var_out = MAX_16;
	}
#endif/*--- #else ---*//*--- #if defined(__mips_dsp) ---*/
    return(var_out);
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : shl                                                     |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Arithmetically shift the 16 bit input var1 left var2 positions.Zero fill|
 |   the var2 LSB of the result. If var2 is negative, arithmetically shift   |
 |   var1 right by -var2 with sign extension. Saturate the result in case of |
 |   underflows or overflows.                                                |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 shl(__int16 var1,int var2)
{
    __int16 var_out;

	if(likely(var2 >= 0)) {
#if defined(__mips_dsp)
        if(var2 > 15) var2 = 15;
        var_out = __builtin_mips_shll_s_w(var1, var2 + 16) >> 16;
#else/*--- #if defined(__mips_dsp) ---*/
        __int32 L_result;
        L_result = ((__int32) var1) << var2;
        if (likely(((var2 <= 15) || (var1 == 0)) && (L_result == (__int32)((__int16) L_result)))) {
            var_out = (__int16) L_result;
        }
        else {
            var_out = (var1 > 0) ? MAX_16 : MIN_16;
        }
#endif
	}
	else {
        if(unlikely(var2 < -16))
            var2 = -16;
        var_out = (__int16)(var1 >> -var2);
	}
    return var_out;
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : shr                                                     |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Arithmetically shift the 16 bit input var1 right var2 positions with    |
 |   sign extension. If var2 is negative, arithmetically shift var1 left by  |
 |   -var2 with sign extension. Saturate the result in case of underflows or |
 |   overflows.                                                              |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 shr(__int16 var1,int var2) {
    __int16 var_out;

	if(likely(var2 >= 0)) {
        if(unlikely(var2 >= 15))
            var_out = (Word16)((var1 < 0) ? -1 : 0);
        else
            var_out = (__int16)(var1 >> var2);
	} else {
#ifdef WIN32
        assert(var2 >= -16);
#if 0
        if (unlikely(var2 < -16))
            var2 = -16;
#endif
#endif
#if defined(__mips_dsp)
        var2 = -var2;
        if(var2 > 15) var2 = 15;
        var_out = __builtin_mips_shll_s_w(var1, var2 + 16) >> 16;
#else/*--- #if defined(__mips_dsp) ---*/
        __int32 L_result;
        L_result = ((__int32) var1) << (-var2);
        if (likely(((-var2 <= 15) || (var1 == 0)) && (L_result == (__int32)((__int16) L_result)))) {
            var_out = (__int16) L_result;
        } else {
            var_out = (var1 > 0) ? MAX_16 : MIN_16;
        }
#endif
	}
    return var_out;
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : mult                                                    |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Performs the multiplication of var1 by var2 and gives a 16 bit result  |
 |    which is scaled i.e.:                                                  |
 |             mult(var1,var2) = shr((var1 times var2),15) and               |
 |             mult(-32768,-32768) = 32767.                                  |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 mult(__int16 var1, __int16 var2)
{
#if defined(__mips_dsp)
    return ((int)__builtin_mips_muleq_s_w_phr((v2q15)(int)var1, (v2q15)(int)var2) >> 16);
#elif defined(__armv6_dsp)
    register __int32 erg;
    register __int32 _var1 = (__int32)var1;
    register __int32 _var2 = (__int32)var2;
	asm __volatile__(	"smulbb %0, %1, %2\n\t"
                        "ssat %0, #16, %0, asr #15\n\t"
	    : "=r" (erg)
	    : "r" (_var1), "r" (_var2)
	    : "cc");
        return (__int16)erg;
#else/*--- #if defined(__mips_dsp) ---*/
	Word32 prod = ((__int32)var1 * (__int32)var2);
	if(likely(prod != 0x40000000)) {
		return (Word16) (prod>>15);
	}
	else {
		return MAX_16;
	}
#endif/*--- #else ---*//*--- #if defined(__mips_dsp) ---*/
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : mac                                                     |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Performs the multiplication of var1 by var2 and add acc                |
 |     gives a 16 bit result                                                 | 
 |    which is scaled i.e.:                                                  |
 |             mult(var1,var2) = saturate((var1 times var2),15) and               |
 |             mult(-32768,-32768) = 32767.                                  |
 |      than add var3 saturated                                              |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/
/*def*/static inline __int16 mac(__int16 var3, __int16 var1, __int16 var2)
{
#if defined(__armv6_dsp)
    register __int32 erg;
    register __int32 _var1 = (__int32)var1;
    register __int32 _var2 = (__int32)var2;
    register __int32 _var3 = (__int32)var3;
	asm __volatile__(	"smulbb %0, %1, %2\n\t"
                        "ssat %0, #16, %0, asr #15\n\t"
                        : "=r" (erg)
                        : "r" (_var1), "r" (_var2), "r" (_var3)
                        : "cc");
	asm __volatile__(	"qadd %0, %1, %2\n\t"
                        "ssat %0, #16, %0\n\t"
                        : "=r" (erg)
                        : "r" (_var3), "r" (erg)
                        : "cc");
                        return (__int16)erg;
#else/*--- #if defined(__armv6_dsp) ---*/
    return add(var3, mult(var1,var2));
#endif/*--- #else ---*//*--- #if defined(__mips_dsp) ---*/
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_mult                                                  |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   L_mult is the 32 bit result of the multiplication of var1 times var2    |
 |   with one shift left i.e.:                                               |
 |        L_mult(var1,var2) = shl((var1 times var2),1) and                   |
 |        L_mult(-32768,-32768) = 2147483647.                                |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_mult(__int16 var1,__int16 var2)
{
#if defined(__mips_dsp)
    return __builtin_mips_muleq_s_w_phr((v2q15)(__int32)var1, (v2q15)(__int32)var2);
#elif defined(__armv6_dsp)
    register __int32 erg;
    register __int32 _var1 = (__int32)var1;
    register __int32 _var2 = (__int32)var2;
	asm __volatile__(	"smulbb %0, %1, %2\n\t"
                        "qadd %0, %0, %0\n\t"
	    : "=r" (erg)
	    : "r" (_var1), "r" (_var2)
	    : "cc");
        return erg;
#else/*--- #if defined(__mips_dsp) ---*/
	__int32 L_var_out = (__int32)var1 * (__int32)var2;
	if (likely(L_var_out != (__int32)0x40000000L)) {
		return L_var_out<<1;
	}
	else {
		return MAX_32;
	}
#endif
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : negate                                                  |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Negate var1 with saturation, saturate in the case where input is -32768:|
 |                negate(var1) = sub(0,var1).                                |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 negate(__int16 var1)
{
    return (__int16) (likely(var1 != MIN_16) ? -var1 : MAX_16 );
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : extract_h                                               |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Return the 16 MSB of L_var1.                                            |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1                                                                 |
 |             32 bit long signed integer (__int32 ) whose value falls in the |
 |             range : 0x8000 0000 <= L_var1 <= 0x7fff ffff.                 |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 extract_h(__int32 L_var1)
{
    return (__int16) (L_var1 >> 16);
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : extract_l                                               |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Return the 16 LSB of L_var1.                                            |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1                                                                 |
 |             32 bit long signed integer (__int32 ) whose value falls in the |
 |             range : 0x8000 0000 <= L_var1 <= 0x7fff ffff.                 |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/
/*def*/static inline __int16 extract_l(__int32 L_var1) 
{ 
	return (__int16) L_var1; 
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : round                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Round the lower 16 bits of the 32 bit input number into its MS 16 bits  |
 |   with saturation. Shift the resulting bits right by 16 and return the 16 |
 |   bit number:                                                             |
 |               round(L_var1) = extract_h(L_add(L_var1,32768))              |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1                                                                 |
 |             32 bit long signed integer (__int32 ) whose value falls in the |
 |             range : 0x8000 0000 <= L_var1 <= 0x7fff ffff.                 |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 notbuiltin_round(__int32 L_var1)
{
    __int32 L_arrondi;

	//to make inlining of L_add work
	L_arrondi = L_var1 + (__int32)0x00008000L;

    if (unlikely((L_var1 >= 0)&&(L_arrondi < 0)))
		return MAX_16;

	return (__int16)(L_arrondi >> 16);
}
#define round(x) notbuiltin_round(x)


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_mac                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Multiply var1 by var2 and shift the result left by 1. Add the 32 bit    |
 |   result to L_var3 with saturation, return a 32 bit result:               |
 |        L_mac(L_var3,var1,var2) = L_add(L_var3,(L_mult(var1,var2)).        |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var3   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_mac(__int32 L_var3, __int16 var1, __int16 var2)
{
    register __int32 L_var_out;
    register __int32 L_produit;
    L_produit = L_mult(var1, var2);
#if defined(__mips_dsp)
    L_var_out =  __builtin_mips_addq_s_w(L_var3, L_produit);
#elif defined(__armv6_dsp)
    {
    register __int32 _var1 = L_produit;
    register __int32 _var2 = L_var3;
	asm __volatile__(	"qadd %0, %1, %2\n\t"
	    : "=r" (L_var_out)
	    : "r" (_var1), "r" (_var2)
	    : "cc");
        return L_var_out;
    }
#else/*--- #if defined(__mips_dsp) ---*/
	L_var_out = L_var3 + L_produit;

    if ((L_var3 ^ L_produit) >= 0) {
        if (unlikely((L_var_out ^ L_var3) < 0)) {
            L_var_out = (L_var3 < 0L) ? MIN_32 : MAX_32;
        }
    }

#endif
	return(L_var_out);
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_msu                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Multiply var1 by var2 and shift the result left by 1. Subtract the 32   |
 |   bit result to L_var3 with saturation, return a 32 bit result:           |
 |        L_msu(L_var3,var1,var2) = L_sub(L_var3,(L_mult(var1,var2)).        |
 |                                                                           |
 |   Complexity weight : 1                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var3   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_msu(__int32 L_var3, __int16 var1, __int16 var2)
{
    register __int32 L_var_out;
    register __int32 L_produit;

    L_produit = L_mult(var1, var2);
#if defined(__mips_dsp)
    L_var_out =  __builtin_mips_subq_s_w(L_var3, L_produit);
#elif defined(__armv6_dsp)
    {
    register __int32 _var1 = L_produit;
    register __int32 _var2 = L_var3;
	asm __volatile__(	"qsub %0, %1, %2\n\t"
	    : "=r" (L_var_out)
	    : "r" (_var2), "r" (_var1)
	    : "cc");
        return L_var_out;
    }
#else/*--- #if defined(__mips_dsp) ---*/
    L_var_out = L_var3 - L_produit;

    if ((L_var3 ^ L_produit) < 0) {
        if (unlikely((L_var_out ^ L_var3) < 0)) {
			L_var_out = (L_var3 < 0L) ? MIN_32 : MAX_32;
       }
    }
#endif
	return(L_var_out);
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_add                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   32 bits addition of the two 32 bits variables (L_var1+L_var2) with      |
 |   overflow control and saturation; the result is set at +214783647 when   |
 |   overflow occurs or at -214783648 when underflow occurs.                 |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |    L_var2   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_add(__int32 L_var1, __int32 L_var2)
{
#if defined(__mips_dsp)
    return __builtin_mips_addq_s_w( L_var1,  L_var2);
#elif defined(__armv6_dsp)
    register __int32 erg;
	asm __volatile__(	"qadd %0, %1, %2\n\t"
                        : "=r" (erg)
                        : "r" (L_var1), "r" (L_var2)
                        : "cc");
        return erg;
#else/*--- #if defined(__mips_dsp) ---*/
    __int32 L_var_out = L_var1 + L_var2;

    if ((L_var1 ^ L_var2) >= 0) {
        if (unlikely((L_var_out ^ L_var1) < 0)) {
            L_var_out = (L_var1 < 0L) ? MIN_32 : MAX_32;
        }
    }
    return(L_var_out);
#endif
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_sub                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   32 bits subtraction of the two 32 bits variables (L_var1-L_var2) with   |
 |   overflow control and saturation; the result is set at +214783647 when   |
 |   overflow occurs or at -214783648 when underflow occurs.                 |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |    L_var2   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_sub(__int32 L_var1, __int32 L_var2)
{
#if defined(__mips_dsp)
    return __builtin_mips_subq_s_w( L_var1,  L_var2);
#elif defined(__armv6_dsp)
    register __int32 erg;
	asm __volatile__(	"qsub %0, %1, %2\n\t"
	    : "=r" (erg)
	    : "r" (L_var1), "r" (L_var2)
	    : "cc");
        return erg;
#else/*--- #if defined(__mips_dsp) ---*/
    __int32 L_var_out = L_var1 - L_var2;

    if ((L_var1 ^ L_var2) < 0) {
        if (unlikely((L_var_out ^ L_var1) < 0)) {
			L_var_out = (L_var1 < 0L) ? MIN_32 : MAX_32;
       }
    }
    return(L_var_out);
#endif
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_negate                                                |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Negate the 32 bit variable L_var1 with saturation; saturate in the case |
 |   where input is -2147483648 (0x8000 0000).                               |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_negate(__int32 L_var1)
{
    return likely(L_var1 != MIN_32) ? -L_var1 : MAX_32;
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : mult_r                                                  |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Same as mult with rounding, i.e.:                                       |
 |     mult_r(var1,var2) = shr(((var1*var2) + 16384),15) and                 |
 |     mult_r(-32768,-32768) = 32767.                                        |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int16 mult_r(__int16 var1, __int16 var2)
{
    Word32 L_produit_arr = ((Word32) var1 * (Word32)var2 + 0x00004000) >> 15;

	return (Word16) (likely(L_produit_arr != 0x00008000) ? L_produit_arr : MAX_16 );
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_shl                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Arithmetically shift the 32 bit input L_var1 left var2 positions. Zero  |
 |   fill the var2 LSB of the result. If var2 is negative, L_var1 right by   |
 |   -var2 arithmetically shift with sign extension. Saturate the result in  |
 |   case of underflows or overflows.                                        |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_shl(__int32 L_var1, int var2)
{
    if(unlikely(var2 <= 0)) {
        if(unlikely(var2 <= -32))
            return (L_var1 < 0L) ? -1 : 0;
        else
            return L_var1 >> (-var2);
    }
#if defined(__mips_dsp)
        if(var2 > 31) var2 = 31;
        return __builtin_mips_shll_s_w(L_var1, var2);
#else/*--- #if defined(__mips_dsp) ---*/
	if(unlikely(var2 > 31))  var2 = 31;
	if(unlikely(L_var1<=-(1<<(31-var2)))) return MIN_32;
	if(unlikely((1<<(31-var2))<=L_var1)) return MAX_32;
	return L_var1 << var2;
#endif
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_shr                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Arithmetically shift the 32 bit input L_var1 right var2 positions with  |
 |   sign extension. If var2 is negative, arithmetically shift L_var1 left   |
 |   by -var2 and zero fill the var2 LSB of the result. Saturate the result  |
 |   in case of underflows or overflows.                                     |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1   32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var3 <= 0x7fff ffff.                 |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= L_var_out <= 0x7fff ffff.              |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_shr(__int32 L_var1, int var2)
{
	__int32 L_var_out;

	if (var2 < 0) {
#if defined(__mips_dsp)
        var2 = -var2;
        if(var2 > 31) var2 = 31;
        return __builtin_mips_shll_s_w(L_var1, var2);
#else/*--- #if defined(__mips_dsp) ---*/
		if(unlikely(-var2 > 31)) var2 = -31;
		if(unlikely(L_var1<=-(1<<(31+var2)))) { return MIN_32; }
		if(unlikely((1<<(31+var2))<=L_var1)) {  return MAX_32; }
		return L_var1 << -var2;
#endif
	}
	else if (unlikely(var2 > 31)) {
		L_var_out = (L_var1 < 0L) ? -1 : 0;
	}
	else {
		L_var_out = L_var1 >> var2;
	}

	return(L_var_out);
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_deposit_h                                             |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Deposit the 16 bit var1 into the 16 MS bits of the 32 bit output. The   |
 |   16 LS bits of the output are zeroed.                                    |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= var_out <= 0x7fff 0000.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_deposit_h(__int16 var1)
{
    return (__int32) var1 << 16;
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_deposit_l                                             |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Deposit the 16 bit var1 into the 16 LS bits of the 32 bit output. The   |
 |   16 MS bits of the output are sign extended.                             |
 |                                                                           |
 |   Complexity weight : 2                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0xFFFF 8000 <= var_out <= 0x0000 7fff.                |
 |___________________________________________________________________________|
*/

/*def*/static inline __int32 L_deposit_l(__int16 var1)
{
    return (__int32) var1;
}


/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : L_abs                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |    Absolute value of L_var1; Saturate in case where the input is          |
 |                                                               -214783648  |
 |                                                                           |
 |   Complexity weight : 3                                                   |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1                                                                 |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= var1 <= 0x7fff ffff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    L_var_out                                                              |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x0000 0000 <= var_out <= 0x7fff ffff.                |
 |___________________________________________________________________________|
*/
/*def*/static inline __int32 L_abs(__int32 L_var1)
{
#if defined(__mips_dsp)
    return __builtin_mips_absq_s_w(L_var1);
#else/*--- #if defined(__mips_dsp) ---*/
	if(L_var1 >= 0) {
		return L_var1;
	}
	else if(likely(L_var1 != MIN_32)) {
		return -L_var1;
	}
	else {
		return MAX_32;
	}
#endif
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : norm_s                                                  |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Produces the number of left shift needed to normalize the 16 bit varia- |
 |   ble var1 for positive values on the interval with minimum of 16384 and  |
 |   maximum of 32767, and for negative values on the interval with minimum  |
 |   of -32768 and maximum of -16384; in order to normalize the result, the  |
 |   following operation must be done :                                      |
 |                    norm_var1 = shl(var1,norm_s(var1)).                    |
 |                                                                           |
 |   Complexity weight : 15                                                  |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0xffff 8000 <= var1 <= 0x0000 7fff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0x0000 0000 <= var_out <= 0x0000 000f.                |
 |___________________________________________________________________________|
*/
#if defined(BASOP_MIPS_OPTIMIZE)
/*def*/static inline int norm_s(__int16 var1)
{
    __int32 var_out;
	__int32 L_var1 = var1;

    if (unlikely(L_var1 == 0))
        return 0;

    if (L_var1 < 0)
        L_var1 = ~L_var1;

    asm ("CLZ %0, %1" : "=r" (var_out) : "r" (L_var1) );
    return var_out - 17;
}
#else
int norm_s(__int16 var1);
#endif

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : div_s                                                   |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Produces a result which is the fractional integer division of var1 by  |
 |   var2; var1 and var2 must be positive and var2 must be greater or equal  |
 |   to var1; the result is positive (leading bit equal to 0) and truncated  |
 |   to 16 bits.                                                             |
 |   If var1 = var2 then div(var1,var2) = 32767.                             |
 |                                                                           |
 |   Complexity weight : 18                                                  |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    var1                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0x0000 0000 <= var1 <= var2 and var2 != 0.            |
 |                                                                           |
 |    var2                                                                   |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : var1 <= var2 <= 0x0000 7fff and var2 != 0.            |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0x0000 0000 <= var_out <= 0x0000 7fff.                |
 |             It's a Q15 value (point between b15 and b14).                 |
 |___________________________________________________________________________|
*/
/*def*/static inline __int16 div_s(__int16 var1, __int16 var2)
{
	if(unlikely(var1==var2)) return MAX_16;
	return (Word16) ( (var1<<15)/var2 );
}

/*___________________________________________________________________________
 |                                                                           |
 |   Function Name : norm_l                                                  |
 |                                                                           |
 |   Purpose :                                                               |
 |                                                                           |
 |   Produces the number of left shift needed to normalize the 32 bit varia- |
 |   ble l_var1 for positive values on the interval with minimum of          |
 |   1073741824 and maximum of 2147483647, and for negative values on the in-|
 |   terval with minimum of -2147483648 and maximum of -1073741824; in order |
 |   to normalize the result, the following operation must be done :         |
 |                   norm_L_var1 = L_shl(L_var1,norm_l(L_var1)).             |
 |                                                                           |
 |   Complexity weight : 30                                                  |
 |                                                                           |
 |   Inputs :                                                                |
 |                                                                           |
 |    L_var1                                                                 |
 |             32 bit long signed integer (__int32) whose value falls in the  |
 |             range : 0x8000 0000 <= var1 <= 0x7fff ffff.                   |
 |                                                                           |
 |   Outputs :                                                               |
 |                                                                           |
 |    none                                                                   |
 |                                                                           |
 |   Return Value :                                                          |
 |                                                                           |
 |    var_out                                                                |
 |             16 bit short signed integer (__int16) whose value falls in the |
 |             range : 0x0000 0000 <= var_out <= 0x0000 001f.                |
 |___________________________________________________________________________|
*/
#if defined(BASOP_MIPS_OPTIMIZE)
/*def*/static inline int norm_l(__int32 L_var1)
{
    int var_out;

    if (unlikely(L_var1 == 0L))
        return 0;

    if (L_var1 < 0L)
        L_var1 = ~L_var1;

	asm ("CLZ %0, %1" : "=r" (var_out) : "r" (L_var1) );
    return --var_out;
}
#else
int norm_l(__int32 L_var1);
#endif

// like norm_l, but L_var1 must be positive
#if defined(BASOP_MIPS_OPTIMIZE)
/*def*/static inline int norm_l_p(__int32 L_var1)
{
    int var_out;

	if(unlikely(L_var1==0)) return 0;

	asm ("CLZ %0, %1" : "=r" (var_out) : "r" (L_var1) );
    return --var_out;
}
#else
int norm_l_p(__int32 L_var1);
#endif

/*
   Additional operators
*/
/*def*/static inline __int32   L_mls( __int32 Lv, __int16 v )
{
   return L_mac(((unsigned __int16)Lv * (__int32)v) >> 15, v, extract_h(Lv));
}
/*__________________________________________________________________________
|                                                                           |
|   Function Name : div_l                                                   |
|                                                                           |
|   Purpose :                                                               |
|                                                                           |
|   Produces a result which is the fractional integer division of L_var1 by|
|   var2; L_var1 and var2 must be positive and var2 << 16 must be greater or|
|   equal to L_var1; the result is positive (leading bit equal to 0) and    |
|   truncated to 16 bits.                                                   |
|   If L_var1 == var2 << 16 then div_l(L_var1,var2) = 32767.                |
|                                                                           |
|   Complexity weight : 20                                                  |
|                                                                           |
|   Inputs :                                                                |
|                                                                           |
|    L_var1                                                                 |
|             32 bit long signed integer (__int32) whose value falls in the  |
|             range : 0x0000 0000 <= var1 <= (var2 << 16)  and var2 != 0.   |
|             L_var1 must be considered as a Q.31 value                     |
|                                                                           |
|    var2                                                                   |
|             16 bit short signed integer (__int16) whose value falls in the |
|             range : var1 <= (var2<< 16) <= 0x7fff0000 and var2 != 0.      |
|             var2 must be considered as a Q.15 value                       |
|                                                                           |
|   Outputs :                                                               |
|                                                                           |
|    none                                                                   |
|                                                                           |
|   Return Value :                                                          |
|                                                                           |
|    var_out                                                                |
|             16 bit short signed integer (__int16) whose value falls in the |
|             range : 0x0000 0000 <= var_out <= 0x0000 7fff.                |
|             It's a Q15 value (point between b15 and b14).                 |
|___________________________________________________________________________|
*/


/*def*/static inline __int16 div_l( __int32  L_num, __int16 den ){
	if(unlikely(L_num == (den<<16))) return MAX_16;
	return (__int16) ((L_num>>1)/den);
}

/*def*/static inline __int16 i_mult( __int16  a, __int16 b ){
	return (__int16)(a*b);
}

/*def*/static inline __int16 shr_r(__int16 var1,int var2)
{
    __int16 var_out = (__int16)(var1 >> var2);
#ifdef WIN32
    assert(0 <= var2  && var2 <= 15);
#endif

    if(likely(var2 > 0  &&  (var1 & ( (__int16)1 << (var2-1) ))))
		var_out++;

    return var_out;
}

/*def*/static inline __int32 L_shr_r(__int32 L_var1,int var2)
{
    //var2 is always positive (between 0 and 30)

	__int32 L_var_out;
#ifdef WIN32
    assert(0 <= var2  && var2 <= 31);
#endif
	L_var_out = L_var1 >> var2;

	if (likely((L_var1 & ( (__int32)1 << (var2-1) )))) {
		L_var_out++;
	}

	return(L_var_out);
}

/*                                                    */
/* Special overflow versions of some basic operations */
/*                                                    */

/*def*/static inline __int32 L_add_o(__int32 L_var1, __int32 L_var2, Flag * Overflow)
{
	__int32 L_var_out;

	L_var_out = L_var1 + L_var2;

	if ((L_var1 ^ L_var2) >= 0) {
		if (unlikely((L_var_out ^ L_var1) < 0)) {
			L_var_out = (L_var1 < 0) ? MIN_32 : MAX_32;
			*Overflow = 1;
		}
	}
	return(L_var_out);
}

/*def*/static inline __int32 L_sub_o(__int32 L_var1, __int32 L_var2, Flag * Overflow)
{
	__int32 L_var_out;

	L_var_out = L_var1 - L_var2;

	if ((L_var1 ^ L_var2) < 0) {
		if (unlikely((L_var_out ^ L_var1) < 0)) {
			L_var_out = (L_var1 < 0L) ? MIN_32 : MAX_32;
			*Overflow = 1;
		}
	}
	return(L_var_out);
}


/*def*/static inline __int32 L_mult_o(__int16 var1,__int16 var2, Flag * Overflow)
  {
   __int32 L_var_out;

   L_var_out = (__int32)var1 * (__int32)var2;
   if (likely(L_var_out != (__int32)0x40000000L))
     {
      L_var_out *= 2;
     }
   else
     {
      *Overflow = 1;
      L_var_out = MAX_32;
     }

   return(L_var_out);
  }


/*def*/static inline __int32 L_mac_o(__int32 L_var3, __int16 var1, __int16 var2, Flag * Overflow)
  {
   __int32 L_var_out;
   __int32 L_produit;

   L_produit = L_mult_o(var1,var2, Overflow);
   L_var_out = L_add_o(L_var3,L_produit, Overflow);
   return(L_var_out);
  }

/*def*/static inline __int32 L_msu_o(__int32 L_var3, __int16 var1, __int16 var2, Flag * Overflow)
  {
   __int32 L_var_out;
   __int32 L_produit;

   L_produit = L_mult_o(var1,var2, Overflow);
   L_var_out = L_sub_o(L_var3,L_produit, Overflow);
   return(L_var_out);
  }

/*def*/static inline __int32 L_shl_o(__int32 L_var1, int var2, Flag * Overflow)
{
	if(unlikely(var2 <= 0)) return L_var1 >> (-var2);
	if(unlikely(var2 > 31)) { *Overflow = 1; return MAX_32;}
	if(unlikely(L_var1<=-(1<<(31-var2)))) { *Overflow = 1; return MIN_32;}
	if(unlikely((1<<(31-var2))<L_var1)) { *Overflow = 1; return MAX_32;}
	return L_var1 << var2;
}

/*def*/static inline __int16 sature_o(__int32 L_var1, Flag * Overflow)
  {
   __int16 var_out;

   if (unlikely(L_var1 > 0X00007fffL))
     {
      *Overflow = 1;
      var_out = MAX_16;
     }
   else if (unlikely(L_var1 < (__int32)0xffff8000L))
     {
      *Overflow = 1;
      var_out = MIN_16;
     }
   else
     {
      var_out = extract_l(L_var1);
     }

   return(var_out);
  }


/*def*/static inline __int16 add_o(__int16 var1,__int16 var2, Flag * Overflow)
  {
   return sature_o((__int32) var1 + var2, Overflow);
  }

/*def*/static inline __int16 sub_o(__int16 var1,__int16 var2, Flag * Overflow)
  {
   return sature_o((__int32) var1 - var2, Overflow);
  }

/*def*/static inline __int16 round_o(__int32 L_var1, Flag * Overflow)
  {
   return extract_h(L_add_o(L_var1, (__int32)0x00008000, Overflow));
  }

/*def*/static inline __int16 shr_o(__int16 var1,int var2, Flag * Overflow)
{
	__int16 var_out;

	if (var2 < 0) {
		__int32 resultat = ((__int32) var1) << (-var2);
		if (unlikely(((-var2) > 15 && var1 != 0) || (resultat != (__int32)((__int16) resultat)))) {
			*Overflow = 1;
			var_out = (var1 > 0) ? MAX_16 : MIN_16;
		}
		else {
			var_out = extract_l(resultat);
		}
	}
	else {
		var_out = (__int16)(var1 >> var2);
	}

	return var_out;
}
#endif
