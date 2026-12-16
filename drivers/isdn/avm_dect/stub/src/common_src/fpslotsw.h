#ifndef __FPSLOTSW_H
#define __FPSLOTSW_H



#ifdef PCCOMPILE
#ifndef __interrupt
#define __interrupt
#endif
#endif



//extern void __interrupt MacInterrupt(void);
extern INTERRUPT_FUNC(MacInterrupt, DIP_INTERRUPT_VECTOR_NR);

extern void FpSlotSw_InitVariables(void);

//#define FP_SLOTSW_ONE_INSTRUCTION_ARRAY_SIZE 16 // Must be a factor of 2


//#define MAIN_PROGRAM_SIZE 7   // Size of main program loop without last branch and first B_RST






//extern uint16 FpSlotSw_OneInstructionArray[FP_SLOTSW_ONE_INSTRUCTION_ARRAY_SIZE];
//extern uint16 FpSlotSw_OneInstruction_WriteIndex;


extern uint16 CtrlTimRamPtr;

extern void build_Fp_SetFrameNumber(void);

extern void fpslotsw_EnterOneInstruction(uint8 bCommand, uint8 bParameter);
extern void fpslotsw_ExecuteOneInstruction(void);

#endif
