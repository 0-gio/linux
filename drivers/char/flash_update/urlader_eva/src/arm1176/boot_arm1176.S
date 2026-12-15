/*
 *  armboot - Startup Code for ARM926EJS CPU-core
 *
 *  Copyright (c) 2003  Texas Instruments
 *
 *  ----- Adapted for OMAP1610 OMAP730 from ARM925t code ------
 *
 *  Copyright (c) 2001	Marius Gröger <mag@sysgo.de>
 *  Copyright (c) 2002	Alex Züpke <azu@sysgo.de>
 *  Copyright (c) 2002	Gary Jennejohn <gj@denx.de>
 *  Copyright (c) 2003	Richard Woodruff <r-woodruff2@ti.com>
 *  Copyright (c) 2003	Kshitij <kshitij@ti.com>
 *
 * See file CREDITS for list of people who contributed to this
 * project.
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of
 * the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston,
 * MA 02111-1307 USA
 */

#include "arm.h"
#include "hw.h"

/*------------------------------------------------------------------------------------------*\
 * the actual reset code
\*------------------------------------------------------------------------------------------*/
.globl _start
_start:
	b	reset
	ldr	pc, _undefined_instruction
	ldr	pc, _software_interrupt
	ldr	pc, _prefetch_abort
	ldr	pc, _data_abort
	ldr	pc, _not_used
	ldr	pc, _irq
	ldr	pc, _fiq

_undefined_instruction:
	.word Undef_Function
_software_interrupt:
	.word _start
_prefetch_abort:
	.word Prefetch_Abort_Function
_data_abort:
	.word Data_Abort_Function
_not_used:
	.word _start
_irq:
	.word _start
_fiq:
	.word _start

	.balignl 16,0xdeadbeef

reset:
        mov	    r12, r0
        mov	    r0, #(PSR_F_BIT | PSR_I_BIT | SVC_MODE)	@ make sure svc mode
        orr     r0, r0, #(1<<8)
        msr	    cpsr_c, r0			                    @ and all irqs disabled
        mov     sp, #0x2000                             @ temp. Stack 

	    bl	    cpu_init_crit
	    bl	    lowlevel_init	                /* go setup pll,mux,memory */
/*------------------------------------------------------------------------------------------*\
 * we do sys-critical inits only at reboot, not when booting from ram!
\*------------------------------------------------------------------------------------------*/
        bl      run_in_ram

        adr     r0, LCcode
        ldmia   r0, {r0-r2}                 /*--- dest. address [r1] end dest. address [r2] ---*/
copy_loop:
	    ldmia	r0!, {r3-r10}		        /* copy from source address [r0]    */
	    stmia	r1!, {r3-r10}		        /* copy to   target address [r1]    */
	    cmp	    r1, r2			            /* until source end addreee [r2]    */
	    ble	    copy_loop
        nop

/*-------------------------------------------------------------------------------------*\
    Code an Ziel (SDRAM) anspringen
\*-------------------------------------------------------------------------------------*/
        b       jump_to_ram

    .globl  clear_bss    
clear_bss:
        adr     r0, LCbss
        ldmia   r0, {r0, r1}
        mov 	r2, #0		                /* clear                            */
1:      str	    r2, [r0],#4		            /* clear loop...                    */
        cmp	    r0, r1
        ble	    1b

/*------------------------------------------------------------------------------------------*\
 * Stacks aufsetzen
\*------------------------------------------------------------------------------------------*/
#ifdef NDEBUG
        mov     r0, #0x400
        BL      Stacks_IrqInit
        BL      Stacks_FIrqInit
        BL      Stacks_AbortInit
        BL      Stacks_UndefInit
        /*--- BL      Stacks_SVCInit ---*/
#endif

        ldr     r0, LCstack                             @ set Stack 
        add     r0, #SYS_STACK_SIZE
        mov     sp, r0

        BL      Vectors_Init
 
        mov     fp, #0
        mov     r0, #0                      /*--- c_entry den Bootstatus übergeben!!! ---*/
        ldr 	pc, _start_armboot          

_start_armboot: .word c_entry

/*------------------------------------------------------------------------------------------*\
 * These are defined in the board-specific linker script.
\*------------------------------------------------------------------------------------------*/
LCstack:    .word   __stack_mem
LCcode:     .word   MTD_START_2             /*--- src-address ---*/
            .word   RAM_START               /*--- dest-start-address ---*/
            .word   DATA_END                /*--- dest-end-address ---*/
LCbss:      .word   __bss_start
            .word   __bss_end

/*------------------------------------------------------------------------------------------*\
 * CPU_init_critical registers
 * setup important registers
 * setup memory timing
\*------------------------------------------------------------------------------------------*/
cpu_init_crit:
	/*
	 * flush v4 I/D caches
	 */
	mov	r0, #0
	mcr	p15, 0, r0, c7, c7, 0	    /* flush v3/v4 cache */
	mcr	p15, 0, r0, c8, c7, 0	    /* flush v4 TLB */

	/*
	 * disable MMU stuff and caches
	 */
	mrc	p15, 0, r0, c1, c0, 0
	bic	r0, r0, #0x00003300	        /* clear bits 13, 9:8 (--V- --RS) */
	/*--- bic	r0, r0, #0x00000087 ---*/	        /* clear bits 7, 2:0 (B--- -CAM) */
	orr	r0, r0, #0x00000002	        /* set bit 2 (A) Align */
	orr	r0, r0, #0x00001000	        /* set bit 12 (I) I-Cache */
	mcr	p15, 0, r0, c1, c0, 0

	mov	pc, lr		/* back to my caller */

/*------------------------------------------------------------------------------------------*\
  Exceptions
 
   Register Stack Frame
    SP+64 unsigned int PC;
    SP+60 unsigned int LR;
    SP+56 unsigned int SP;
    SP+52 unsigned int IP;
    SP+48 unsigned int V8;
    SP+44 unsigned int V7;
    SP+40 unsigned int V6;
    SP+36 unsigned int V5;
    SP+32 unsigned int V4;
    SP+28 unsigned int V3;
    SP+24 unsigned int V2;
    SP+20 unsigned int V1;
    SP+16 unsigned int A4;
    SP+12 unsigned int A3;
    SP+8  unsigned int A2;
    SP+4  unsigned int A1;
    SP+0  unsigned int CPSR;
\*------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
        .globl Prefetch_Abort_Function
Prefetch_Abort_Function:
        SUB     sp, sp, #(4 * 3)            /*--- save space for: lr sp pc ---*/
        STMDB   sp!,{a1-a4,v1-v8,ip}        /*--- Save registers on temporary SVC stack ---*/

        MRS     a2, SPSR                    /*--- for stackframe ---*/
        STMDB   sp!,{a2}
                                            /*--- waren wir vorher im USER Mode ---> nein ! ---*/
#if THUMB
        BIC     a2, a2, #0x20               /*--- disable Thumb Mode, darf jetzt nicht sein ---*/
#endif
        MSR     CPSR_c, a2                  /*--- in aktuelle schreiben, also alter CPU Mode ---*/
        
        MOV     a3, sp                      /*--- sp des vorigen modes (also nicht aktueller) ---*/
        MOV     a4, lr                      /*--- lr des vorigen modes (also nicht aktueller) ---*/

        BIC     a2, a2, #0x1F
        ORR     a2, a2, #0x17               /*--- zurück zum ABORT Mode ---*/
        MSR     CPSR_c, a2                  /*--- in aktuelle schreiben, also neuer CPU Mode ---*/

        STR     lr, [sp, #64]               /*--- unser lr ist pc des unterbrochenen ---*/
        STR     a4, [sp, #60]               /*--- pc des unterbrochenen ---*/
        STR     a3, [sp, #56]               /*--- sp des unterbrochenen ---*/
#if THUMB
        LDR     a1, [sp, #0]                /*--- lade spsr des unterbrochenen vom stack ---*/
        TSTS    a1, #0x20                   /*--- waren wir im thumb mode ---*/
        BEQ     0f                         

        LDRH    a1, [lr, #-8]               /*--- get Undef instuction, in Thumb 16 Bit !! (param 1) ---*/
        SUB     a2, lr, #4                  /*--- get addresss of instruction (param 2) ---*/
        B       1f
0:
#endif
        LDR     a1, [lr, #-4]               /*--- get Undef instuction ---*/
        SUB     a2, lr, #4
#if THUMB
1:
#endif
        MRC     p15, 0, a3, c5, c0 ,0       /*--- MMU: c5=Fault Status (param 3) ---*/
        MOV     a4, sp                      /*--- stackpointer (param 4) ---*/
        BL      Prefetch_Abort_Handler
        B       _start                      /*--- Reboot ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
        .globl Data_Abort_Function
Data_Abort_Function:
        SUB     sp, sp, #(4 * 3)            @ save space for: lr sp pc
        STMDB   sp!,{a1-a4,v1-v8,ip}        @ Save registers on temporary SVC stack

        MRS     a2, SPSR                    @ for stackframe
        STMDB   sp!,{a2}
                                            @ waren wir vorher im USER Mode ---> nein !
#if THUMB
        BIC     a2, a2, #0x20               @ disable Thumb Mode, darf jetzt nicht sein
#endif
        MSR     CPSR_c, a2                  @ in aktuelle schreiben, also alter CPU Mode
        
        MOV     a3, sp                      @ sp des vorigen modes (also nicht aktueller)
        MOV     a4, lr                      @ lr des vorigen modes (also nicht aktueller)

        BIC     a2, a2, #0x1F
        ORR     a2, a2, #0x17               @ zurück zum ABORT Mode
        MSR     CPSR_c, a2                  @ in aktuelle schreiben, also neuer CPU Mode

        STR     lr, [sp, #64]               @ unser lr ist pc des unterbrochenen
        STR     a4, [sp, #60]               @ pc des unterbrochenen
        STR     a3, [sp, #56]               @ sp des unterbrochenen
#if THUMB
        LDR     a1, [sp, #0]                @ lade spsr des unterbrochenen vom stack
        TSTS    a1, #0x20                   @ waren wir im thumb mode
        BEQ     0f                          @ 

        LDRH    a2, [lr, #-8]               @ get Undef instuction, in Thumb 16 Bit !!
        BIC     a2, lr, #4                  @ maskiere Undef instruction aus
        B       1f 
0:
#endif
        LDR     a1, [lr, #-8]               @ get Undef instuction
        SUB     a2, lr, #4                  @ get address of aborted instruction (param 2)
#if THUMB
1:
#endif

        MRC     p15, 0, a3, c5, c0 ,0       @ MMU: c5=Fault Status (param 3)
        MOV     a4, sp                      @ register/stack pointer in a4
        BL      Data_Abort_Handler          @ a1 is param for Monitor(unsigned int param)
        B       _start                      @ Reboot

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
        .globl Undef_Function
Undef_Function:
        SUB     sp, sp, #(4 * 3)            @ save space for: lr sp pc
        STMDB   sp!,{a1-a4,v1-v8,ip}        @ Save registers on temporary SVC stack

        MRS     a2, SPSR                    @ for stackframe
        STMDB   sp!,{a2}
                                            @ waren wir vorher im USER Mode ---> nein !
#if THUMB
        BIC     a2, a2, #0x20               @ disable Thumb Mode, darf jetzt nicht sein
#endif
        MSR     CPSR_c, a2                  @ in aktuelle schreiben, also alter CPU Mode
        
        MOV     a3, sp                      @ sp des vorigen modes (also nicht aktueller)
        MOV     a4, lr                      @ lr des vorigen modes (also nicht aktueller)

        BIC     a2, a2, #0x1F
        ORR     a2, a2, #0x1B               @ zurück zum UNDEF Mode
        MSR     CPSR_c, a2                  @ in aktuelle schreiben, also neuer CPU Mode

        STR     lr, [sp, #64]               @ unser lr ist pc des unterbrochenen
        STR     a4, [sp, #60]               @ pc des unterbrochenen
        STR     a3, [sp, #56]               @ sp des unterbrochenen
#if THUMB
        LDR     a1, [sp, #0]                @ lade spsr des unterbrochenen vom stack
        TSTS    a1, #0x20                   @ waren wir im thumb mode
        BEQ     0f                          @ 

        LDRH    a2, [lr, #-2]               @ get Undef instuction, in Thumb 16 Bit !!
        BIC     a2, a2, #0xf800             @ maskiere Undef instruction aus
        B       1f 
0:
#endif
        LDR     a2, [lr, #-4]               @ get Undef instuction
        BIC     a2, a2, #0xFF000000         @ mask lower 24 Bit of Undef instruction
        MOV     a2, a2, LSR #8
#if THUMB
1:
#endif
        MOV     a3, sp
        BL      Undef_Abort_Handler                    
        B       _start                      @ Reboot

/*------------------------------------------------------------------------------------------*\
 * die funktion in a1 wird ausgeführt, wenn diese zurückkehrt werden die Register
 * restauriert
 * r0   startadresse des Kernels
 * r1   init_tags
 * r2   address environment
 *
 * der kernel erwartet:
 * r0  = 0
 * r1  = machine Number (660)
 * r2  = address of init_tags
\*------------------------------------------------------------------------------------------*/
    .globl  ExeAt
ExeAt:
        STMDB   sp!,{r0-r11,ip,lr}          /*--- Save registers on temporary SVC stack ---*/

        MOV     r4, r0                      /*--- Variablen umkopieren ---*/
        MOV     r0, #0                      /*--- erwartet der kernel ---*/

        LDR     r2, [r1, #12]               /*--- load Adress of init_tags to R2 ---*/

        ADR     r1, machine_number
        LDR     r1, [r1, #0]                /*--- machine- number ---*/

        MOV     lr, pc                      /*--- linkregister für den Rücksprung setzen ---*/
        MOV     pc, r4                      /*--- start kernel ---*/

        LDMIA   sp!,{r0-r11,ip,lr}          /*--- restore registers ---*/
 
        MOV     pc, lr                      /*--- return ---*/

machine_number: .word   MACHINE_NUMBER

/*------------------------------------------------------------------------------------------*\
 * test flush & invalidate DCache
\*------------------------------------------------------------------------------------------*/
    .globl  FlushDCache
FlushDCache:
#ifdef USE_MMU
    mrc p15, 0, r15, c7, c14, 2
    bne FlushDCache
#endif
    mov pc, lr

/*------------------------------------------------------------------------------------------*\
 * dcache_i - Invalidate data cache
 *        Syntax:
 *                void dcache_i( void *address,	    - Starting address          (register r0)
 *			                     unsigned len )		- # of bytes to invalidate  (register r1)
 * Description:
 *      This function invalidates the data cache lines containing bytes in the
 *	    range of address to address+(len-1). The address is modified to start on a cache-line boundary.
\*------------------------------------------------------------------------------------------*/
.align  
.globl dcache_i  
dcache_i:
    ADD			r2, r0, r1			            /* r2 is one-byte past ending address */
    BIC			r0, r0, #(CACHE_LINE_SIZE-1)	/* align address to 32-byte boundary */
lbl1:	
    CMP			r0, r2			                /* while address < ending address */
    MCRLT		p15, 0, r0, c7, c6, 1	        /*   invalidate DCache single entry (MVA) */
    ADDLT		r0, r0, #CACHE_LINE_SIZE        /*  inc address to next cache line */
    BLT			lbl1
    MOV			pc, lr                          /* return */		

/*------------------------------------------------------------------------------------------*\
 * dcache_wb - Write-back (clean) dirty data cache
 *          Syntax:  void dcache_wb( void *address,		- Starting address          (register r0)
 *			                         unsigned len )		- # of bytes to invalidate  (register r1)
 * Description:
 *      This function writes back (cleans) the dirty data cache lines containing
 *		bytes in the range of address to address+(len-1). The address is modified to start on a cache-line boundary.
\*------------------------------------------------------------------------------------------*/
.align
.global dcache_wb
dcache_wb:
    ADD			r2, r0, r1			            /* r2 is one-byte past ending address */
    BIC			r0, r0, #(CACHE_LINE_SIZE-1)    /* align address to 32-byte boundary */
lbl2:	
    CMP			r0, r2				            /* while address < ending address */
    MCRLT		p15, 0, r0, c7, c10, 1		    /*   clean DCache single entry (MVA) */
    ADDLT		r0, r0, #CACHE_LINE_SIZE	    /*   inc address to next cache line */
    BLT			lbl2
    MOV			pc, lr				            /* return		*/

/*------------------------------------------------------------------------------------------*\
 * dcache_wbi - Write-back (clean) then invalidate dirty data cache
 *        Syntax:   void dcache_wbi( void *address,		- Starting address          (register r0)
 *			                         unsigned len )		- # of bytes to invalidate  (register r1)
 * Description:
 *      This function writes back (cleans) and then invalidates the dirty data
 *		cache lines containing bytes in the range of address to address+(len-1).
 *		The address is modified to start on a cache-line boundary.
\*------------------------------------------------------------------------------------------*/
.align
    .globl dcache_wbi
dcache_wbi:	
    ADD			r2, r0, r1			                /* r2 is one-byte past ending address */
    BIC			r0, r0, #(CACHE_LINE_SIZE-1)	    /* align address to 32-byte boundary */
lbl3:	CMP			r0, r2			                /* while address < ending address */
    MCRLT		p15, 0, r0, c7, c14, 1	            /*   clean and invalidate DCache entry (MVA) */
    ADDLT		r0, r0, #CACHE_LINE_SIZE            /*   inc address to next cache line */
    BLT			lbl3
    MOV			pc, lr                              /* return */		

/*------------------------------------------------------------------------------------------*\
 * reservierter Speicherplatz für die Configvariablen - liegen im Flash an 0x48000580
\*------------------------------------------------------------------------------------------*/
    .globl addr_tab_urlader_config
addr_tab_urlader_config:
    .word   1                               /*--- versionsnummer ---*/
    .word   default_urlader_config
    .word   0                               /*--- END_FLASHFILE wird beim ARM nicht benötigt ---*/
    .word   RAM_START

    .globl  prefill
    .org    0x580
prefill:
    .rept   URLADER_CONFIG_SIZE
    .byte   0xff                            /*--- URLADER_CONFIG_SIZE - Bytes für die Konfiguration reservieren ---*/
    .endr

    .word   addr_tab_urlader_config

urlader_config_II:  
    .rept   URLADER_CONFIG_II_SIZE          /*--- WLAN und DECT Config ---*/
    .byte   0xff
    .endr

/*------------------------------------------------------------------------------------------*\
 * hier darf kein weiterer Code hinzukommen! Andernfalls muss make_default_config angepasst
 * werden, dort aendert sich der Offset der default_config
\*------------------------------------------------------------------------------------------*/
run_in_ram:
    ldr     r0, =TestLabel
    mov     r1, pc
    cmp     r0, r1
TestLabel:
    beq     clear_bss
    bx      lr


/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
    .globl  jump_to_ram
jump_to_ram:
    ldr     r0, =RAM_Startup
    mov     pc, r0
RAM_Startup:
    nop
    nop
    nop
    nop
    b       clear_bss


