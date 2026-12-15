#include "arm.h"
#include "hw.h"

/*------------------------------------------------------------------------------------------*\
 * the actual reset code
 * r0 - DATA_END
 * r1 - pDatabuffer - hier das Ende des in den RAM kopierten Urladers
 *
 * der ReturnFrame muss ueber R2 geladen werden - r0 und r1 sind schon belegt
 * r0, r1, r2 werden zur Parameteruebergabe benutzt und muessen nicht gesichert werden
\*------------------------------------------------------------------------------------------*/
.globl flash_entry
flash_entry:
        ldr     r2, LCreturn
        stmia   r2!,{r3-r11,ip,sp,lr}      /*--- Save registers on ReturnFrame ---*/

/*------------------------------------------------------------------------------------------*\
 * Stack aufsetzen
\*------------------------------------------------------------------------------------------*/
        ldr     sp, LCstack                     /*--- set stack ---*/
        add     sp, #SYS_STACK_SIZE
        stmdb   sp!, {r0, r1}
        
        adr     r0, LCbss
        ldmia   r0, {r0, r1}
        mov 	r2, #0		                    /*--- clear ---*/
1:      str	    r2, [r0],#4		                /*--- clear loop... ---*/
        cmp	    r0, r1
        ble	    1b

        mov     fp, #0
        ldmia   sp!, {r0, r1}
        bl      main_flash
    
        ldr     r2, LCreturn
        ldmia   r2!,{r3-r11,ip,sp,lr}      /*--- restore registers from ReturnFrame ---*/
        mov     pc, lr

_start_armboot: .word main_flash

/*------------------------------------------------------------------------------------------*\
 * These are defined in the board-specific linker script.
\*------------------------------------------------------------------------------------------*/
.comm   ReturnFrame,32*4                    /*--- wird in COMMON abgelegt ---*/
LCreturn:   .word   ReturnFrame             /*--- 32- Dwords Speicher für die Register ---*/
LCstack:    .word   _freemem_load           /*--- platz fuer stack ---*/
LCcode:     .word   MTD_START_2             /*--- src-address ---*/
            .word   RAM_START               /*--- dest-start-address ---*/
            .word   DATA_END                /*--- dest-end-address ---*/
LCbss:      .word   sbss_load
            .word   ebss_load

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

