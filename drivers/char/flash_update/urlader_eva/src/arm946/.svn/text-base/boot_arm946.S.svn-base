/*
 *  linux/arch/armnommu/mach-avm/head.S
 *
 *  Copyright (C) 2003 Hyok S. Choi
 *  <hyok.choi@samsung.com>
 *  Copyright (C) 2005 AVM Berlin
 *  mbahr@avm.de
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
 */

#include "arm.h"

/*
 * Kernel startup entry point.
 */
	.type	stext, #function
    .globl	_start
_start:
        B       _Startup
        .word   0xA2348765
        NOP                         @ 0x0000 0008: SWI Vector
        NOP                         @ 0x0000 000C: Prefetch Abort Vector
        NOP                         @ 0x0000 0010: Data Abort Vector
        NOP                         @ unused vector
        NOP                         @ 0x0000 0018: IRQ Vector
        NOP                         @ 0x0000 001C: Fast IRQ Vector
        NOP
        NOP
        B       _Startup

_Startup:        
	    mov	    r12, r0
	    mov	    r0, #PSR_F_BIT | PSR_I_BIT | SVC_MODE	@ make sure svc mode
	    msr	    cpsr_c, r0			                    @ and all irqs disabled

/*-------------------------------------------------------------------------------------*\
       Hardware_Init() (Code hier noch nicht reloziert)
       um Code relativ anzuspringen benutzen wir folgende Ausgangsgleichung:
       relativer PC - gelinkter PC = relative Adresse - gelinkte Adresse
       oder: relative Adresse = relativer PC - gelinkter PC + gelinkte Adresse
\*-------------------------------------------------------------------------------------*/
        MOV     sp, #0x1000         @ temp. Stack an addr 0 stehen 16kB internes RAM
        LDR     a1, =LinkedPc1
        MOV     a2, pc    
        SUB     a2, a2, a1          @ Offset = relativer PC - gelinkter PC
LinkedPc1:
        LDR     a1, =Hardware_Init
        ADD     a1, a2, a1          @ relative Adresse = Offset + gelinkte Adresse 
        MOV     lr, pc
        BX      a1                  @ Returnvalue ist Ramsize 

/*-------------------------------------------------------------------------------------*\
     Code moven falls notwendig
\*-------------------------------------------------------------------------------------*/
        ldr     a2, =TestLabel      @ Dest
        mov     a1, pc              @ Src
        cmp     a2, a1              @ Sind wir schon an der Originalstelle ?
TestLabel:
        beq    NoCodeMove          
                                    @ wenn nein dann alles in das Ram kopieren

        adr		a1, LCcode	        
        ldmia	a1, {a1, a3}		@  Zieladresse , Endadresse
        sub     a3, a3, a1          @ Laenge ermitteln
        ldr		a2, =Move_Code_Pc
        sub     a4, a2, a1          @ Offset
        sub		a4, pc, a4			@ aktuelle Modulstartadresse 
        mov     a2, a4
Move_Code_Pc:
        add		a3, a3, #23			@ ggf. aufrunden
		mov     a3, a3, lsr #2      @ a3 = a3 >> 2 (32Bit Worte)
Move_Code:
        ldr     a4,[a2],#4
        subs    a3,a3,#1
        str     a4,[a1],#4
        bcs     Move_Code

/*-------------------------------------------------------------------------------------*\
       Code an Ziel (SDRAM) anspringen
\*-------------------------------------------------------------------------------------*/
        ldr     a1, =RAM_Startup
        mov     pc, a1
RAM_Startup:
        nop
        nop
        nop
        nop

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
NoCodeMove:
        adr	    r5, LC0
        ldmia	r5, {r5, r8}		

        /*  Copy data sections to their new home.  */


        /*  Clear BSS */
        mov	    v1, #0
1:      cmp	    r5, r8					
        strcc	v1, [r5],#4
        bcc	    1b

/*-------------------------------------------------------------------------------------*\
 * Stacks aufsetzen
\*-------------------------------------------------------------------------------------*/
        mov     r0, #0x1000     @ ab 4 KByte im internen RAM
        BL      Stacks_IrqInit
        BL      Stacks_FIrqInit
        BL      Stacks_AbortInit
        BL      Stacks_UndefInit
        BL      Stacks_SVCInit

        BL      Vectors_Init
        BL      FastInterrupt_Init

/*-------------------------------------------------------------------------------------*\
 * MPU aufsetzen
\*-------------------------------------------------------------------------------------*/
        bl      MPU_Init

        mov     fp, #0
        b	    c_entry

LCcode: .long   __init_begin       
        .long   _edata

LC0:	.long	__bss_zerostart
        .long	__bss_zeroend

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
        MRC     p15, 0, a3, c8, c0 ,0       /*--- MMU: c5=Fault Status (param 3) ---*/
        MOV     a4, sp                      /*--- stackpointer (param 4) ---*/
        BL      Prefetch_Abort_Handler
        B       _start                      /*--- Reboot ---*/

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
        .globl Data_Abort_Function
Data_Abort_Function:
        SUB     sp, sp, #(4 * 3)                       @ save space for: lr sp pc
        STMDB   sp!,{a1-a4,v1-v8,ip}                   @ Save registers on temporary SVC stack

        MRS     a2, SPSR                               @ for stackframe
        STMDB   sp!,{a2}
                                                       @ waren wir vorher im USER Mode ---> nein !
#if THUMB
        BIC     a2, a2, #0x20                          @ disable Thumb Mode, darf jetzt nicht sein
#endif
        MSR     CPSR_c, a2                             @ in aktuelle schreiben, also alter CPU Mode
        
        MOV     a3, sp                                 @ sp des vorigen modes (also nicht aktueller)
        MOV     a4, lr                                 @ lr des vorigen modes (also nicht aktueller)

        BIC     a2, a2, #0x1F
        ORR     a2, a2, #0x17                          @ zurück zum ABORT Mode
        MSR     CPSR_c, a2                             @ in aktuelle schreiben, also neuer CPU Mode

        STR     lr, [sp, #64]                          @ unser lr ist pc des unterbrochenen
        STR     a4, [sp, #60]                          @ pc des unterbrochenen
        STR     a3, [sp, #56]                          @ sp des unterbrochenen
#if THUMB
        LDR     a1, [sp, #0]                           @ lade spsr des unterbrochenen vom stack
        TSTS    a1, #0x20                              @ waren wir im thumb mode
        BEQ     0f                                     @ 

        LDRH    a2, [lr, #-8]                          @ get Undef instuction, in Thumb 16 Bit !!
        BIC     a2, lr, #4                             @ maskiere Undef instruction aus
        B       1f 
0:
#endif
        LDR     a1, [lr, #-8]                          @ get Undef instuction
        SUB     a2, lr, #4                             @ get address of aborted instruction (param 2)
#if THUMB
1:
#endif

        MRC     p15, 0, a3, c8, c0 ,0                  @ MMU: c5=Fault Status (param 3)
        MOV     a4, sp                                 @ register/stack pointer in a4
        BL      Data_Abort_Handler                     @ a1 is param for Monitor(unsigned int param)
        B       _start                                 @ Reboot

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
        .globl Undef_Function
Undef_Function:
        SUB     sp, sp, #(4 * 3)                       @ save space for: lr sp pc
        STMDB   sp!,{a1-a4,v1-v8,ip}                   @ Save registers on temporary SVC stack

        MRS     a2, SPSR                               @ for stackframe
        STMDB   sp!,{a2}
                                                       @ waren wir vorher im USER Mode ---> nein !
#if THUMB
        BIC     a2, a2, #0x20                          @ disable Thumb Mode, darf jetzt nicht sein
#endif
        MSR     CPSR_c, a2                             @ in aktuelle schreiben, also alter CPU Mode
        
        MOV     a3, sp                                 @ sp des vorigen modes (also nicht aktueller)
        MOV     a4, lr                                 @ lr des vorigen modes (also nicht aktueller)

        BIC     a2, a2, #0x1F
        ORR     a2, a2, #0x1B                          @ zurück zum UNDEF Mode
        MSR     CPSR_c, a2                             @ in aktuelle schreiben, also neuer CPU Mode

        STR     lr, [sp, #64]                          @ unser lr ist pc des unterbrochenen
        STR     a4, [sp, #60]                          @ pc des unterbrochenen
        STR     a3, [sp, #56]                          @ sp des unterbrochenen
#if THUMB
        LDR     a1, [sp, #0]                           @ lade spsr des unterbrochenen vom stack
        TSTS    a1, #0x20                              @ waren wir im thumb mode
        BEQ     0f                                     @ 

        LDRH    a2, [lr, #-2]                          @ get Undef instuction, in Thumb 16 Bit !!
        BIC     a2, a2, #0xf800                        @ maskiere Undef instruction aus
        B       1f 
0:
#endif
        LDR     a2, [lr, #-4]                          @ get Undef instuction
        BIC     a2, a2, #0xFF000000                    @ mask lower 24 Bit of Undef instruction
        MOV     a2, a2, LSR #8
#if THUMB
1:
#endif
        MOV     a3, sp
        BL      Undef_Abort_Handler                    
        B       _start                                 @ Reboot

/*------------------------------------------------------------------------------------------*\
 * die funktion in a1 wird ausgeführt, wenn diese zurückkehrt werden die Register
 * restauriert
 * r0   startadresse des Kernels
 * r1   argc
 * r2   argv
 * r3   adresse Environmentvariablen
 *
 * der kernel erwartet:
 * r0  = 0
 * r1  = machine Number (660)
 * r2  = 
\*------------------------------------------------------------------------------------------*/
    .globl  ExeAt
ExeAt:
        STMDB   sp!,{a1-a4,v1-v8,ip,lr}         /*--- Save registers on temporary SVC stack ---*/

        MOV     v1, a1                          /*--- Variablen umkopieren ---*/
        MOV     r0, #0                          /*--- erwartet der kernel ---*/
        MOV     r1, #660                        /*--- machine- number ---*/

        /*--- MOV     a1, a2 ---*/
        /*--- MOV     a2, a3 ---*/

        MOV     lr, pc                          /*--- linkregister für den Rücksprung setzen ---*/
        MOV     pc, v1                          /*--- start kernel ---*/

        LDMIA   sp!,{a1-a4,v1-v8,ip,lr}         /*--- restore registers ---*/
 
        MOV     pc, lr                          /*--- return ---*/


/*------------------------------------------------------------------------------------------*\
 * reservierter Speicherplatz für die Configvariablen - liegen im Flash an 0x20000580
\*------------------------------------------------------------------------------------------*/
    .section .config,"a"    /*--- der sectiontyp muss "a" sein, damit die Daten auch im Bin-file auftauchen ---*/
    .globl  prefill
    /*--- .org  0x580 ---*/
prefill:
    .rept   URLADER_CONFIG_SIZE 
    .byte   0xff            /*--- URLADER_CONFIG_SIZE - Bytes für die Konfiguration reservieren ---*/
    .endr

    .word   addr_tab_urlader_config
    
    .globl addr_tab_urlader_config
addr_tab_urlader_config:
    .word   1                           /*--- versionsnummer ---*/
    .word   default_urlader_config
    .word   0                           /*--- END_FLASHFILE wird beim ARM nicht benötigt ---*/
    .word   RAM_START



