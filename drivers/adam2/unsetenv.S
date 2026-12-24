/* $Id: unsetenv.S,v 1.1.1.1 2003/06/23 22:18:37 jharrell Exp $
 *  
 *   Copyright(C) Texas Instruments, 2000-2001
*/               

#include <asm/asm.h>
#include <asm/regdef.h>

#include "quick.h"
        
        .text

        .set noreorder
        .set noat
        
	quick_link (adam2_unsetenv, 0, 15)
        
        .set at
