/****************************************************************************
*  Program/module: rtxdef.h                                                 *
*  Description:                                                             *
*                                                                           *
*  Programmer: CM                                                           *
*  Created: 981221  15:55:00                                                *
*  Last update: 050517 13:52:12                                             *
*                                                                           *
****************************************************************************/
/****************************************************************************
*                                                                           *
*  PROJECT:                                                                 *
*  CONTROLLING DOCUMENT:                                                    *
*  SYSTEM DEPENDENCIES:                                                     *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
*                                                                           *
****************************************************************************/



/****************************************************************************
*                                 PVCS info                                 *
*****************************************************************************

$Author:   MHP  $
$Date:   17 May 2005 16:17:00  $
$Revision:   1.41  $
$Modtime:   17 May 2005 13:52:12  $

*/

#ifndef RTXDEF_H
#define RTXDEF_H

/*******************************************************************************
* Compiler dependent definitions                                               *
*******************************************************************************/

#ifdef __TURBOC__
  // This is Borland C/C++ 3.1
  #define PCCOMPILE
#endif

// Borland 5.02 defines __WIN32__ and _WIN32
// MSVC 6.0 defines _WIN32

#if defined(_WIN32) || defined(__WIN32__)
  // This is Visual C++ or Borland C/C++ 5.x
  #ifndef PCCOMPILE
    #define PCCOMPILE
  #endif
  #define WIN32COMPILE
  #if defined(_CONSOLE) || defined(__CONSOLE__)
    #define WIN32CONSOLE
  #endif
  #ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN // Reduce windows.h
  #endif
#endif


// Use this macro for external declarations of C source in C++ projects
#ifdef __cplusplus
  #define EXTERN_C extern "C"
#else
  #define EXTERN_C extern
#endif

// Enumaration of memory types
// IAR icccr16 MEM types
#define MEM_TYPE_DEFAULT 0
#define MEM_TYPE_FAR     1
#define MEM_TYPE_FAR2    2
#define MEM_TYPE_HUGE    3
#define MEM_TYPE_HUGE2   4
#define MEM_TYPE_NEAR    5
#define MEM_TYPE_SBREL   6
#define MEM_TYPE_SBREL2  7

/*******************************************************************************
* GLOBAL TYPEDEFINITIONS                                                       *
*******************************************************************************/
typedef unsigned char   uint8;     // byte 0..255
typedef   signed char   int8;      // byte -128..127
typedef unsigned short  uint16;    // word 0..65535
typedef   signed short  int16;     // 16-bit -32768..32767
typedef unsigned long   uint32;    // 32-bit 0..4294967295
typedef   signed long   int32;     // 32-bit -2147483648..2147483647
typedef unsigned char   boolean;   // 0 is logical FALSE, !0 is logical TRUE

// Types that are minimum 32/16/8 bits. If these sizes are not efficient on some platform they may
// be redifined to some larger type later. For now they are only included for compatibility.
typedef uint32 umin32;
typedef uint16 umin16;
typedef uint8 umin8;

#if (defined(PCCOMPILE) && !defined(WIN32COMPILE)) || defined(__WIN32__) || defined(__KERNEL__)
  // Borland 3.x and 5.02 compiler only accepts int.
  typedef unsigned int bitfield;
#else
  // Microsoft & IAR: Alignment is based on the bitfield type.
  typedef unsigned char bitfield;
#endif

typedef void (* ProcPtrType)(void);

/*******************************************************************************
* GLOBAL DEFINITIONS                                                           *
*******************************************************************************/

#define TRUE       1
#define FALSE      0

#define OK         TRUE
#define NOT_OK     FALSE
#define BAD        FALSE

#define YES        TRUE
#define NO         FALSE

#define UP         TRUE
#define DOWN       FALSE

#define ON         TRUE
#define OFF        FALSE

#define OUTPUT     TRUE
#define INPUT      FALSE

#define ENABLE     TRUE
#define ENABLED    TRUE
#define DISABLE    FALSE
#define DISABLED   FALSE

#define HIGH       TRUE
#define LOW        FALSE

#define UPPER      TRUE
#define LOWER      FALSE

#define OPEN       TRUE
#define OPENED     TRUE
#define CLOSE      FALSE
#define CLOSED     FALSE

#define ACCEPTED     TRUE
#define NOT_ACCEPTED FALSE

/******************************************************************************
* Enumerations.
******************************************************************************/

#define ENUM8(EnumName)  Enum_##EnumName; typedef uint8  EnumName
#define ENUM16(EnumName) Enum_##EnumName; typedef uint16 EnumName
#define ENUM32(EnumName) Enum_##EnumName; typedef uint32 EnumName

/******************************************************************************
* NULL pointers.
******************************************************************************/

/* Define NULL pointer value */
#ifndef NULL
 #ifdef  __cplusplus
  #define NULL    0
 #else
  #define NULL    ((void *)0)
 #endif
#endif

// This NULL is for function pointers. It is not legal to assign
// NULL to a function pointer
#define FP_NULL ((ProcPtrType) 0)

/******************************************************************************
* Bit definitions                                                             *
******************************************************************************/


#define BIT0               0x01
#define BIT1               0x02
#define BIT2               0x04
#define BIT3               0x08
#define BIT4               0x10
#define BIT5               0x20
#define BIT6               0x40
#define BIT7               0x80

#define BIT8             0x0100
#define BIT9             0x0200
#define BIT10            0x0400
#define BIT11            0x0800
#define BIT12            0x1000
#define BIT13            0x2000
#define BIT14            0x4000
#define BIT15            0x8000

#define BIT16        0x00010000
#define BIT17        0x00020000
#define BIT18        0x00040000
#define BIT19        0x00080000
#define BIT20        0x00100000
#define BIT21        0x00200000
#define BIT22        0x00400000
#define BIT23        0x00800000

#define BIT24        0x01000000
#define BIT25        0x02000000
#define BIT26        0x04000000
#define BIT27        0x08000000
#define BIT28        0x10000000
#define BIT29        0x20000000
#define BIT30        0x40000000
#define BIT31        0x80000000


#define PIN_0_OUTPUT 0x01
#define PIN_1_OUTPUT 0x02
#define PIN_2_OUTPUT 0x04
#define PIN_3_OUTPUT 0x08
#define PIN_4_OUTPUT 0x10
#define PIN_5_OUTPUT 0x20
#define PIN_6_OUTPUT 0x40
#define PIN_7_OUTPUT 0x80

#define PIN_0 0x01
#define PIN_1 0x02
#define PIN_2 0x04
#define PIN_3 0x08
#define PIN_4 0x10
#define PIN_5 0x20
#define PIN_6 0x40
#define PIN_7 0x80


/******************************************************************************
* Bit manipulation macros.                                                    *
******************************************************************************/

#define SETBIT(var,bitno) ((var) |= (bitno))
#define CLRBIT(var,bitno) ((var) &= ~(bitno))
#define TSTBIT(var,bitno) ((var) & (bitno))


/*******************************************************************************
* Bit counts/positions/masks                                                   *
*******************************************************************************/

/* Bit counts */

#define BITS_IN_NIBBLE             4
#define BITS_IN_UINT8              8
#define BITS_IN_INT8               8
#define BITS_IN_UINT16             16
#define BITS_IN_INT16              16
#define BITS_IN_UINT32             32
#define BITS_IN_INT32              32

/* Bit positions */

#define MSB_POS_IN_UINT8           7
#define MSB_POS_IN_INT8            7
#define MSB_POS_IN_UINT16          15
#define MSB_POS_IN_INT16           15
#define MSB_POS_IN_UINT32          31
#define MSB_POS_IN_INT32           31

/* Bit masks */

#define LOW_NIBBLE                 0x0f
#define HIGH_NIBBLE                0xf0

#define MSB_MASK_IN_UINT8          0x80
#define MSB_MASK_IN_INT8           0x80
#define MSB_MASK_IN_UINT16         0x8000
#define MSB_MASK_IN_INT16          0x8000
#define MSB_MASK_IN_UINT32         0x80000000
#define MSB_MASK_IN_INT32          0x80000000


/*******************************************************************************
* Conversion macros                                                            *
*******************************************************************************/

#define INT8_TO_INT16(h, l)   ((h << BITS_IN_INT8) + l)
#define UINT8_TO_UINT16(h, l) ((h << BITS_IN_UINT8) + l)
#define HIGH_INT8(w)          ((int8) (w >> BITS_IN_INT8))
#define HIGH_UINT8(w)         ((uint8) (w >> BITS_IN_UINT8))
#define HIGH_BYTE(w)          ((uint8) (w >> BITS_IN_UINT8))
#define LOW_INT8(w)           ((int8) w)
#define LOW_UINT8(w)          ((uint8) w)
#define LOW_BYTE(w)           ((uint8) w)


// Byte extraction macros:
#define BYTE0_OF_UINT32(var) ((uint8) var)
#define BYTE1_OF_UINT32(var) ((uint8) (var >> 8))
#define BYTE2_OF_UINT32(var) ((uint8) (var >> 16))
#define BYTE3_OF_UINT32(var) ((uint8) (var >> 24))

#define BYTE0_OF_INT32(var)  ((uint8) var)
#define BYTE1_OF_INT32(var)  ((uint8) (var >> 8))
#define BYTE2_OF_INT32(var)  ((uint8) (var >> 16))
#define BYTE3_OF_INT32(var)  ((uint8) (var >> 24))

//*******************************************************************************
//*                             Port control macros                             *
//*******************************************************************************



// These macros allow 1 bit to be manipulated. The bit number (not the bitmask)
// must be specified:

// 1 bit port Access
#define SET_PORT(port,bit)          port |=  (1<<bit)
#define CLR_PORT(port,bit)          port &= ~(1<<bit)
#define TOGGLE_PORT(port,bit)       port ^= (1<<bit)
#define GET_PORT(port,bit)         (port & (1<<bit))
#define INPUT_PORT(port,bit)        port &= ~(1<<bit)
#define OUTPUT_PORT(port,bit)       port |=  (1<<bit)


// These macros allow multiple bits to be manipulated in one go. The BITx macros
// are intended for use with these macros. They may be combined to form a bitmask.

// Multiple bit port Access
#define SET_PORTBITS(port,bits)     port |=  (bits)
#define CLR_PORTBITS(port,bits)     port &= ~(bits)
#define TOGGLE_PORTBITS(port,bit)   port ^=  (bits)
#define GET_PORTBITS(port,bits)    (port &   (bits))
#define INPUT_PORTBITS(port,bits)   port &= ~(bits)
#define OUTPUT_PORTBITS(port,bits)  port |=  (bits)

// 1 bit port Access to dedicated port
#define SET_PORT0(bit)  P0_SET_OUTPUT_DATA_REG = (1<<bit)
#define CLR_PORT0(bit)  P0_RESET_OUTPUT_DATA_REG = (1<<bit)
#define SET_PORT1(bit)  P1_SET_OUTPUT_DATA_REG = (1<<bit)
#define CLR_PORT1(bit)  P1_RESET_OUTPUT_DATA_REG = (1<<bit)
#define SET_PORT2(bit)  P2_SET_OUTPUT_DATA_REG = (1<<bit)
#define CLR_PORT2(bit)  P2_RESET_OUTPUT_DATA_REG = (1<<bit)
#define SET_PORT3(bit)  P3_SET_OUTPUT_DATA_REG = (1<<bit)
#define CLR_PORT3(bit)  P3_RESET_OUTPUT_DATA_REG = (1<<bit)

#define GET_PORT0(bit)  (P0_IN_OUT_DATA_REG & (1<<bit))
#define GET_PORT1(bit)  (P1_IN_OUT_DATA_REG & (1<<bit))
#define GET_PORT2(bit)  (P2_IN_OUT_DATA_REG & (1<<bit))
#define GET_PORT3(bit)  (P3_IN_OUT_DATA_REG & (1<<bit))

/*******************************************************************************
* General help macros                                                          *
*******************************************************************************/

//  Use this macro to get the offset (in bytes) to the specified member (field)
//  in the specified struct (type).
#define OFFSETOF(type, field) ((uint32)(uint32)&(((type*)0)->field))
#define CONTAININGOFFSET(address, type, field) ((type*)((uint8*)(address)-(uint32)(&((type*)0)->field)))

// The traditional minimum/maximum macros:
#define MIN(x,y)     ((x) < (y) ? (x) : (y))
#define MAX(x,y)     ((x) > (y) ? (x) : (y))


//*******************************************************************************
//*                     Compiler behavioural control macros                     *
//*******************************************************************************

#ifdef PCCOMPILE
  #ifdef WIN32COMPILE
    #ifdef _MSC_VER
      // Microsoft Visual C++ compiler.
      #pragma warning( disable : 4200) // nonstandard extension used : zero-sized array in struct/union
      #pragma warning( disable : 4214) // nonstandard extension used : bit field types other than int
    #endif
  #endif
#endif


//*******************************************************************************
//*                     Compiler dependencies hiding macros                     *
//*******************************************************************************


/*

These macros are intended as a way of removing compiler specific code
from the sourcefiles. If a compiler does not support some of these macros
they should be defined to nothing.

The following standard macros has been defined so far:

NONBANKED           force function (ex: void NONBANKED f(void)) into the common segment
                    when banking model is used. Defined to nothing in other models.

FAR,NEAR            Far and near directives.

INTERRUPT           Declare function as an interrupt handler

DISABLE_INTERRUPTS  Disable all interrupts
ENABLE_INTERRUPTS   Enable all interrupts

BREAKPOINT          Cause a breakpoint

*/

#define RAM_PLACEMENT

#if defined(__KERNEL__)

	#define FAR
    #define NEAR

  #define NONBANKED
  #define INTERRUPT
  #define INTERRUPT_FUNC(name, vector)  void name(void)
  #define DISABLE_INTERRUPTS
  #define ENABLE_INTERRUPTS
  #define __no_init
  #define NO_INIT
  #define FLASH

  #define C_TASK
  #define BREAKPOINT

#elif defined(PCCOMPILE)

  // PC simulation

  #ifndef WIN32COMPILE
    // Windows.h defines FAR and NEAR
    #define FAR
    #define NEAR
  #endif

  #define NONBANKED
  #define INTERRUPT
  #define INTERRUPT_FUNC(name, vector)  void name(void)
  #define DISABLE_INTERRUPTS
  #define ENABLE_INTERRUPTS
  #define __no_init
  #define NO_INIT
  #define FLASH

  #ifdef WIN32COMPILE
    #ifdef _MSC_VER
      // Microsoft Visual C++ compiler.
      #define BREAKPOINT _asm { int 3h } // From bh.h
    #else
      // Borland C/C++ 5.0x compiler.
      #define BREAKPOINT __emit__(0xcc)
    #endif
  #else
    #define BREAKPOINT __emit__(0xcc)
  #endif

  #ifdef WIN32_SIM
    // RTX simulator code
    // These macros are stated in the DBG_INTF.H
//    #define printf Printf
//    #define clrscr Clrscr
//    #define textcolor TextColor
  #endif

#else
  // Target code

  // The breakpoint macro has been changed to not use paranthesis. This fixes an inconsistency with
  // the Bluetooth RtxDef variant. Sorry for any inconveniencies this may cause.
  #define BREAKPOINT

  #if defined __IAR_SYSTEMS_ICC__ | defined _IAR_SYSTEMS_ICC
    // IAR CR16 compiler and later
    #if __IAR_SYSTEMS_ICC__ >= 5
      #define FAR __far
      #define NEAR __near
      #define INTERRUPT __interrupt
      #define INTERRUPT_FUNC(name, vector)  __interrupt void name(void)
      #define C_TASK
    #else
      #ifdef __ICCAVR__
        // IAR compiler for Atmel AVR ATmega128 processor.
        #define __far2
        #define FLASH     __flash
        #define C_TASK    __C_task
        #define NO_INIT   __no_init
        #define INTERRUPT __interrupt
        #define INTERRUPT_FUNC(name, vector)  __interrupt void name(void)
      #else
        #define C_TASK
        #define __no_init
        #define NO_INIT
        #ifdef __CR16__
          #define FAR __far
          #define NEAR __near
          #define INTERRUPT __interrupt
          #define INTERRUPT_FUNC(name, vector)  void __interrupt name(void)
          #ifdef MEMORY_MODEL_BANKED
            #define NONBANKED __near_func
          #else
            #define NONBANKED
          #endif
        #else
          // Insert macros for other IAR compilers here
          #define C_TASK
          #define FAR
          #define NEAR
          #define NONBANKED
          #define INTERRUPT
          #define INTERRUPT_FUNC(name, vector)
        #endif
      #endif
    #endif
    #define ENABLE_INTERRUPTS __enable_interrupt()
    #define DISABLE_INTERRUPTS __disable_interrupt()
    #ifdef CSTART_RAM_FUNCTIONS
      #undef RAM_PLACEMENT
      #define RAM_PLACEMENT @ "RAMCODE"
    #endif
  #endif

  #ifdef __C51__
    // Keil 8051 compiler
    #define FAR
    #define NEAR
    #define NONBANKED
    #define INTERRUPT
    #define INTERRUPT_FUNC(name, vector)  void name(void) interrupt vector
    #define DISABLE_INTERRUPTS INDIS = 1
    #define ENABLE_INTERRUPTS INDIS = 0
  #endif

#endif



//*******************************************************************************
//*                            8051 specific macros                             *
//*******************************************************************************

#ifdef CPU_8051
  #ifdef __C51__
    // Keil 8051 compiler
    #define _BIT    bit
    #define BIT     bit
    #define DATA    data      /* attribute for direct RAM     */
    #define IDATA   idata     /* attribute for indirect RAM   */
    #define XDATA   xdata     /* attribute for external RAM   */
    #define PDATA   pdata     /* attribute for external RAM page   */
    #define BDATA   bdata     /* attribute for bit-addressable data   */
    #define CODE    code      /* attribute for program memory */
  #endif

  #ifdef PCCOMPILE
    #define _BIT     uint8
    #define BIT     uint8
    #define DATA
    #define IDATA
    #define XDATA
    #define PDATA
    #define BDATA
    #define CODE
    #define xdata
    #define code
    #define data
    #define idata
    #define pdata
    #define bdata
  #endif
#else
    // Defines used in 8051 compiler
    // Defined to "nothing" for other compilers
    #define DATA         /* attribute for direct RAM     */
    #define IDATA        /* attribute for indirect RAM   */
    #define XDATA        /* attribute for external RAM   */
    #define PDATA        /* attribute for external RAM page   */
    #define BDATA        /* attribute for bit-addressable data   */
    #define CODE         /* attribute for program memory */
    #define _BIT uint8
#pragma warning
#endif


#ifndef DISREGARD_NON_STANDARD_RTXDEF_EXTENSIONS

// Warning: the remainder of this file contains non-standard extensions
//          to RtxDef.h and should consequently not be used.


/****************************************************************************
*                             Macro definitions                             *
*****************************************************************************/
#define BIT_ON(bit, reg)   ((boolean) (((reg) & (unsigned) (1 << (bit))) != 0))
#define BIT_OFF(bit, reg)  ((boolean) (((reg) & (unsigned) (1 << (bit))) == 0))
#define SET_BIT(bit, reg)      ((reg) |= (unsigned)   (1 << (bit)))
#define CLEAR_BIT(bit, reg)    ((reg) &= (unsigned) (~(1 << (bit))))

#define IS_PATERN_SET(patern,   reg)      ((patern) == (reg & (patern)))
#define IS_PATERN_CLEAR(patern,   reg)    ( !(reg & (patern)))
#define PATERN_SET(patern,   reg)      (reg    |= (patern))
#define PATERN_CLEAR(patern,   reg)    (reg    &= ~(patern))

#define IS_PATTERN_SET(patern,   reg)      ((patern) == (reg & (patern)))
#define IS_PATTERN_CLEAR(patern,   reg)    ( !(reg & (patern)))
#define SET_PATTERN(reg, pattern)    (reg |= pattern)
#define CLEAR_PATTERN(reg, pattern)    (reg &= (~pattern))

#define CHECK_PATTERN(reg, pattern)    (reg & pattern)


/****************************************************************************
*                              Type definitions                             *
****************************************************************************/

// Old definitions
   typedef unsigned char     UINT8;
   typedef signed   char     INT8;
#ifdef PCCOMPILE
   typedef unsigned short    UINT16;
   typedef   signed short    INT16;
   typedef unsigned long     UINT32;
   typedef   signed long     INT32;
   typedef unsigned int      BITFIELD;
#else
   typedef unsigned int      UINT16;
   typedef signed int        INT16;
   typedef unsigned long int UINT32;
   typedef signed long int   INT32;
   typedef unsigned char     BITFIELD;
#endif
   typedef UINT8 BOOLEAN;

#endif  // #ifndef DISREGARD_NON_STANDARD_RTXDEF_EXTENSIONS

//When someone gets the time the following macros should be eliminated
#ifdef PCCOMPILE
 #define __interrupt        // Not used on PC
 #define __huge
 #define __huge2
 #define __far
 #define __far2
 #define __near
 #define __C_task
#endif

#ifdef __IAR_SYSTEMS_ICC__
  #if __IAR_SYSTEMS_ICC__ >= 5
   #define __far2 __data24
   // byte alignment
   #pragma pack(1)
  #endif
#endif

/****************************************************************************
*                            Function prototypes                            *
****************************************************************************/


#ifdef WIN32_SIM
   #include <win32sim/debug/dbg_intf.h>       // the interface to the simulation environment
#endif


#endif







