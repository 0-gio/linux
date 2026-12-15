/**************************************************
 *
 * intrinsics.h
 *
 * Copyright 2001 IAR Systems. All rights reserved.
 *
 * $Revision: 1.12 $
 **************************************************/

#ifndef __INTRINSICS_H
#define __INTRINSICS_H

#pragma language=extended

#ifdef __cplusplus
extern "C" {
#endif

__intrinsic void __no_operation(void);
__intrinsic void __enable_interrupt(void);
__intrinsic void __disable_interrupt(void);
__intrinsic void __wait_for_interrupt(void);
__intrinsic void __enable_interrupt_wait(void);
__intrinsic void __raise_exception(int);
__intrinsic void __set_PSR_I_bit(void);
__intrinsic void __clear_PSR_I_bit(void);
__intrinsic void __adjust_return_address(long);

__intrinsic unsigned long __get_processor_register(int);
__intrinsic void          __set_processor_register(int, unsigned long);

__intrinsic long          __mac_signed(short, short, long);
__intrinsic unsigned long __mac_unsigned(unsigned short, unsigned short,
                                         unsigned long);
__intrinsic long          __mac_q15(short, short, long);

__intrinsic void __data24 * __memcpy_generic(void __data24 *,
                                             void __data24 const *,
                                             long);
__intrinsic void __data24 * __memset_generic(void __data24 *,
                                             int,
                                             long);


/* Could be provided by the user. */
__root __intrinsic unsigned char __low_level_init(void);


/*
 * Convenience macros for setting and clearing processor register bits.
 * The bit should be a bit mask corresponding to the bit to set/clear.
 *
 * Below are declarations for the bits in the PSR and CFG processor
 * registers named __PSR_n and __CFG_n, respectively.
 *
 * For example: __set_processor_register_bit(__CFG, __CFG_DC);
 */

#define __set_processor_register_bit(reg, bit) \
  __set_processor_register((reg), (bit) | __get_processor_register(reg))

#define __clear_processor_register_bit(reg, bit) \
  __set_processor_register((reg), ~(bit) & __get_processor_register(reg))


#ifdef __cplusplus
}
#endif

#pragma language=default


/*
 * Inline assembler.
 */

#define __asm(x) asm(x)


/*
 * Trap vectors
 */

enum
{
  __SVC =  5,
  __DVZ =  6,
  __FLG =  7,
  __BPT =  8,
  __TRC =  9,
  __UND = 10,
  __IAD = 12,
  __DBG = 14,
  __ISE = 15
};


/*
 * Processor registers numbers
 *
 * These should be used together with the __get_processor_register
 * family of functions and macros declared above.
 */

enum
{
  __R0 = 0,
  __R1,
  __R2,
  __R3,
  __R4,
  __R5,
  __R6,
  __R7,
  __R8,
  __R9,
  __R10,
  __R11,
  __R12,
  __R13,
  __R14,
  __R15,

  __PSR = 0x100,
  __CFG,
  __INTBASE,
  __ISP,
  __USP,
  __DSR,
  __DCR
};


/*
 * Bits in the PSR register, represented as a bit mask
 */

enum
{
  __PSR_C = 1 << 0,
  __PSR_T = 1 << 1,
  __PSR_L = 1 << 2,
  __PSR_U = 1 << 3,
  __PSR_F = 1 << 5,
  __PSR_Z = 1 << 6,
  __PSR_N = 1 << 7,
  __PSR_E = 1 << 9,
  __PSR_P = 1 << 10,
  __PSR_I = 1 << 11
};


/*
 * Bits in the CFG register, represented as a bit mask
 */

enum
{
  __CFG_DC  = 1 << 2,
  __CFG_LDC = 1 << 3,
  __CFG_IC  = 1 << 4,
  __CFG_LIC = 1 << 5,
  __CFG_ED  = 1 << 8,
  __CFG_SR  = 1 << 9
};

#endif /* __INTRINSICS_H */
