/*-------------------------------------------------------------------------------------*\

    $Header$

    $Id$

    $Log$

\*-------------------------------------------------------------------------------------*/
#include "_stdio.h"
#include "led.h"
#include "main.h"

char *MonitorRegisterNames[] = {
    "CPSR", "A1", "A2", "A3", "A4", "V1", "V2", "V3", "V4", "V5", "V6", "V7", "V8", "IP", "SP", "LR", "PC"
};

struct RegisterFrame {
    unsigned int CPSR;
    unsigned int A1;
    unsigned int A2;
    unsigned int A3;
    unsigned int A4;
    unsigned int V1;
    unsigned int V2;
    unsigned int V3;
    unsigned int V4;
    unsigned int V5;
    unsigned int V6;
    unsigned int V7;
    unsigned int V8;
    unsigned int IP;
    unsigned int _SP;
    unsigned int LR;
    unsigned int PC;
};

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void dump_exception_regs(unsigned int *Stack) {

    int Count; 

    DebugPrintf("\r\n Registers:");

    for (Count = 0; Count < (sizeof(struct RegisterFrame)/sizeof(int)); Count++) {
        if (Count == 0) {
            DebugPrintf("\r\n%4s: %s%s%s%s%s%s%s%s", MonitorRegisterNames[Count], 
                (Stack[Count] & (1U << 31)) ? "N" : "n",
                (Stack[Count] & (1 << 30)) ? "Z" : "z",
                (Stack[Count] & (1 << 29)) ? "C" : "c",
                (Stack[Count] & (1 << 28)) ? "V" : "v",
                (Stack[Count] & (1 << 7)) ? "I" : "i",
                (Stack[Count] & (1 << 6)) ? "F" : "f",
                (Stack[Count] & (1 << 5)) ? "T" : "t",

                (Stack[Count] & 0x1F) == 0x10 ? "User" :
                (Stack[Count] & 0x1F) == 0x11 ? "FIQ" :
                (Stack[Count] & 0x1F) == 0x12 ? "IRQ" :
                (Stack[Count] & 0x1F) == 0x13 ? "SVC" :
                (Stack[Count] & 0x1F) == 0x17 ? "Abort" :
                (Stack[Count] & 0x1F) == 0x1B ? "Undef" :
                (Stack[Count] & 0x1F) == 0x1F ? "System" : "unknown");
        } else {
            DebugPrintf("\r\n%4s: %08X ", MonitorRegisterNames[Count], Stack[Count]);
        }
    }

    DebugPrintf("\r\n User Stack (%#x):", (unsigned int)Stack);
    for(Count = (unsigned int)Stack ; Count <= (unsigned int)Stack  + (0x20 * 4); Count+=sizeof(unsigned int))
        DebugPrintf("\r\n%#08X: %#08X ", Count,  *((unsigned int *)Count));

#ifndef ARM_UART_LOADER
    led_set(ALL_LED, LED_ON);
#endif

#ifdef NDEBUG
    delay(4800000);        /*--- im Release wird ca. 10s gewartet ---*/
#else
    while (1);              /*--- wir warten im DebugModus ---*/
#endif
}

/*------------------------------------------------------------------------------------------*\
 * Exceptionhandler für Aborts
\*------------------------------------------------------------------------------------------*/
void Prefetch_Abort_Handler(unsigned int Instruction, unsigned int pInstruction, unsigned int MMUStatus, unsigned int *StackPointer) {

    DebugPrintf("\n\rPrefetch_Abort_Handler: instr.:%x at %x (MMU_Status: %x)\n", Instruction, pInstruction, MMUStatus);
    dump_exception_regs(StackPointer);
    return;
}

void Data_Abort_Handler(unsigned int Instruction, unsigned int pInstruction, unsigned int MMUStatus, unsigned int *StackPointer) {

   DebugPrintf("\n\rData_Abort_Handler: instr.:%x at %x (MMU_Status: %x)\n", Instruction, pInstruction, MMUStatus);
   dump_exception_regs(StackPointer);
   return;
}

void Undef_Abort_Handler(unsigned int Param, unsigned int SWI_Number, unsigned int *StackPointer) {

   DebugPrintf("\n\rUndef_Handler: Param: %x  SWI Nr. %x StackPointer %p\n", Param, SWI_Number, StackPointer);
   dump_exception_regs(StackPointer);
   return;
}

