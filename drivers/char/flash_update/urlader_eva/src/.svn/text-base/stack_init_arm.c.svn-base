/*-------------------------------------------------------------------------------------*\
 *  linux/arch/armnommu/mach-avm/stack_init.c
 *
 *  Copyright (C) 2005 AVM Berlin
 *  mbahr@avm.de
 *
 *  uClinux kernel startup code for ubik2
 *  which has no proper bootloader for linux startup
 *  because of XIP.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
\*-------------------------------------------------------------------------------------*/

#include "arm.h"

#if defined(ARM1176)
/*--- hier muss der Stack etwas kleiner sein - wir haben nur 2kB ---*/
#define IRQ_STACK_POINTER_SIZE      0x400
#define FIRQ_STACK_POINTER_SIZE     0x400
#define ABORT_STACK_POINTER_SIZE    0x400
#define UNDEF_STACK_POINTER_SIZE    0x400
#define SVCDEF_STACK_POINTER_SIZE   0x1C00
#else
#define IRQ_STACK_POINTER_SIZE      0x800
#define FIRQ_STACK_POINTER_SIZE     0x800
#define ABORT_STACK_POINTER_SIZE    0x800
#define UNDEF_STACK_POINTER_SIZE    0x800
#define SVCDEF_STACK_POINTER_SIZE   0x1C00
#endif


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Stacks_IrqInit(unsigned int Stack) {
    unsigned int Mode;

    /*---------------------------------------------------------------------------------*\
        IRQ Stack Pointer
    \*---------------------------------------------------------------------------------*/
    Stack += IRQ_STACK_POINTER_SIZE;
    Mode  = IRQ_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0\n\t"
             "mov     sp, %1\n\t" : /*--- no Output ---*/
                                  :  "r"(Mode), "r"(Stack)
            );
    Mode  = SVC_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0": /*--- no Output ---*/
                                 : "r"(Mode));
    return Stack;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Stacks_FIrqInit(unsigned int Stack) {
    unsigned int Mode;
    /*---------------------------------------------------------------------------------*\
        FIRQ Stack Pointer
    \*---------------------------------------------------------------------------------*/
    Stack += FIRQ_STACK_POINTER_SIZE;
    Mode  = FIQ_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0\n\t"
             "mov     sp, %1\n\t" :/*--- no Output ---*/
                                  :  "r"(Mode), "r"(Stack)
            );
    Mode  = SVC_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0": /*--- no Output ---*/
                                 : "r"(Mode));
    return Stack;
}
 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Stacks_AbortInit(unsigned int Stack) {
    unsigned int Mode;
    /*---------------------------------------------------------------------------------*\
        ABORT Stack Pointer
    \*---------------------------------------------------------------------------------*/
    Stack += ABORT_STACK_POINTER_SIZE;
    Mode  = ABT_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0\n\t"
             "mov     sp, %1\n\t" :  /*--- no Output ---*/
                                  :  "r"(Mode), "r"(Stack)
            );
    Mode  = SVC_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0":  /*--- no Output ---*/
                                 : "r"(Mode));
    return Stack;
}
 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Stacks_UndefInit(unsigned int Stack) {
    unsigned int Mode;

    /*---------------------------------------------------------------------------------*\
        UNDEF Stack Pointer
    \*---------------------------------------------------------------------------------*/
    Stack += UNDEF_STACK_POINTER_SIZE;
    Mode  = UND_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0\n\t"
             "mov     sp, %1\n\t" : /*--- no Output ---*/
                                  : "r"(Mode), "r"(Stack)
            );
    Mode  = SVC_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0": /*--- no Output ---*/
                                 : "r"(Mode));
    return Stack;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
unsigned int Stacks_SVCInit(unsigned int Stack) {
    unsigned int Mode;

    /*---------------------------------------------------------------------------------*\
        SVC Stack Pointer
    \*---------------------------------------------------------------------------------*/
    Stack += SVCDEF_STACK_POINTER_SIZE;
    Mode  = SVC_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0\n\t"
             "mov     sp, %1\n\t" : /*--- no Output ---*/
                                  : "r"(Mode), "r"(Stack)
            );
    Mode  = SVC_MODE | PSR_F_BIT | PSR_I_BIT;
    __asm__ ("msr     CPSR_c, %0": /*--- no Output ---*/
                                 : "r"(Mode));
    return Stack;
}

