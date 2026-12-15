#include "basop.h"

#if !defined(BASOP_MIPS_OPTIMIZE)
#ifndef MIPSEL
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
int norm_l(__int32 L_var1)
{
    __int32 var_out;

    if (L_var1 == 0L)
        return 0;
    
    if (L_var1 < 0L) {
        if (L_var1 == -1)
            return 31;
        L_var1 = ~L_var1;
    }
    for(var_out = 0;L_var1 < (__int32)0x40000000L;var_out++) {
        L_var1 <<= 1L;
    }

    return var_out;
}

// L_var 1 must be positive !
int norm_l_p(__int32 L_var1)
{
    __int32 var_out;

#ifdef WIN32
    assert(L_var1 >= 0);
#endif

    if(L_var1 == 0) return 0;

	for(var_out = 0;L_var1 < (__int32)0x40000000L;var_out++) {
        L_var1 <<= 1L;
    }

    return var_out;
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
int norm_s(__int16 var1)
{
    __int16 var_out;

    if (var1 == (__int16)0) {
        var_out = (__int16)0;
    }
    else {
        if (var1 == (__int16) -1) {
            var_out = (__int16)15;
        }
        else {
            if (var1 < (__int16)0) {
                var1 = ~var1;
            }

            for(var_out = (__int16)0; var1 < (__int16)0x4000; var_out++) {
                var1 <<= 1;
            }
        }
    }

    return var_out ;
}
#endif
#endif/*--- #if !defined(BASOP_MIPS_OPTIMIZE) ---*/
