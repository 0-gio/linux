/*---------------------------------------------------------------------------*\
 *
 * SSI defines
 *
 * $Id: ssi_io.h 1.11 2007/02/23 08:57:02Z strevisany Exp $
 *
 * $Log: ssi_io.h $
 * Revision 1.11  2007/02/23 08:57:02Z  strevisany
 * - Busyerkennung für Östereich und Spanien
 * - Klingelpause für D auf 7s wegenblöder Vst's
 * Revision 1.10  2004/08/26 15:52:08Z  strevisany
 * Revision 1.9  2004/03/03 15:57:55Z  strevisany
 * Revision 1.8  2004/02/10 14:50:56Z  strevisany
 * Revision 1.7  2004/02/09 16:29:31Z  mpommerenke
 * Revision 1.6  2003/03/07 12:40:47Z  strevisany
 * Revision 1.5  2003/03/06 18:21:34Z  strevisany
 * Revision 1.4  2002/11/18 14:43:17Z  mpommerenke
 * Revision 1.3  2002/08/13 06:48:10Z  strevisany
 * Revision 1.2  2001/08/15 11:42:38Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
\*---------------------------------------------------------------------------*/
#ifndef _SSI_IO_H_
#define _SSI_IO_H_

/*-------------------------------------------------------------------------------------*\
    =========================Konstanten=======================================
\*-------------------------------------------------------------------------------------*/

#if defined(_USE_DUSLIC_) || defined(_USE_SICOFI_uC_)
#if defined(ARM)
#define CS_SLI0 0x0001
#define CS_SLI1 0x0200
#define DI      0x0002
#define DO      0x0002
#define CLK     0x0004

#define PORTINIT (CS_SLI0 | CS_SLI1 | DI | DO | CLK)

#define PORTWORD unsigned int 
#define WritePort(a)            GPIO_WriteMask((a & PORTINIT), PORTINIT)
#define ReadPort()              GPIO_Read() 
#define SwitchToInput(a)        GPIO_SetInput(DI)
#define SwitchToOutput()        GPIO_SetOutput(DI)
#define SelectSSI(out)
#define DeselectSSI(out)        GPIO_WriteMask(PORTINIT, PORTINIT)
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define InitSSI()
extern void WriteSSIByte(PORTWORD out, unsigned char byte);
extern unsigned char ReadSSIByte(PORTWORD out);
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#elif defined(__linux__)
#define CS_SLI0 (~0x01)
#define CS_SLI1 (~0x02)

#if defined(CONFIG_MIPS_AR7)
#include <asm/mips-boards/ar7_ssi.h>
#elif defined(CONFIG_MIPS_OHIO)/*--- #if defined(CONFIG_MIPS_AR7) ---*/
#include <asm/mips-boards/ohio_ssi.h>
#endif/*--- #elif defined(CONFIG_MIPS_OHIO) ---*//*--- #if defined(CONFIG_MIPS_AR7) ---*/

#define PORTINIT (0xFFFF)

#define PORTWORD unsigned int 
#define ReadPort() PORTINIT 
#define SwitchToInput(a)
#define SwitchToOutput()
#define SelectSSI(out) gpio_ssi_select(out, 1)
#define DeselectSSI(out) gpio_ssi_select(out, 0) 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define DataOnly_Test() gpio_dataonly_test()
#define InitSSI() gpio_ssi_init()
#define WriteSSIByte(out, byte) gpio_ssi_write((unsigned int) byte)
#define ReadSSIByte(out) (unsigned char)(gpio_ssi_read())
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#elif defined(BLKFN)
#define CS_SLI0 0x0400 /* SPI0SEL2 */
#define CS_SLI1 0x2000 /* SPI0SEL5 */

#define PORTINIT (0xFF04) /* SPI0SEL2 only; 0xFF24 SPI0SEL5 and SPI0SEL2 */

#define PORTWORD unsigned int 
#define ReadPort() PORTINIT 
#define SwitchToInput(a)
#define SwitchToOutput()
#define SelectSSI(out) SPI0_Select(out)
#define DeselectSSI(out) SPI0_Select(PORTINIT) 
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define InitSSI() SPI0_Init()
#define WriteSSIByte(out, byte) SPI0_Write((unsigned int) byte)
#define ReadSSIByte(out) SPI0_Read()
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#else /*--- #elif defined(BLKFN) ---*/

/*-------------------------------------------------------------------------------------*\
    =========================Konstanten=======================================
\*-------------------------------------------------------------------------------------*/
#define CS_SLI0 0x0008
#define CS_SLI1 0x0200
#define DI      0x0004
#define DO      0x0004
#define CLK     0x0001

#define PORTINIT (CS_SLI0 | CS_SLI1 | DI | DO | CLK)

#define PORTWORD unsigned short
/*#define WritePort( a ) OutPortWord( PDATA0 , (InPortWord( PDATA0 ) & 0xfdf2) | (0x020d & (a)))*/
#define WritePort( a ) OutPortWord( PDATA0 , a )
#define ReadPort() InPortWord( PDATA0 )
#define SwitchToInput(out)  { OutPortWord(PDATA0 , ((PORTWORD)(out | DO)));  /* DO ruecksetzen wegen switch to input */ \
                              OutPortWord(PDIR0 , InPortWord(PDIR0) | DI);   /* Auf Input mit Pullup umschalten */ \
                              OutPortWord(POEN0 , InPortWord(POEN0) & ~DI); }
#define SwitchToOutput() { OutPortWord(PDIR0 , InPortWord(PDIR0) & ~DI);  /* Auf Output umschalten */ \
                           OutPortWord(POEN0 , InPortWord(POEN0) | DI); }

#define SelectSSI(out)
#define DeselectSSI(out) OutPortWord( PDATA0 , (PORTWORD)(out | PORTINIT))

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#define InitSSI()
extern void WriteSSIByte(PORTWORD out, unsigned char byte);
extern unsigned char ReadSSIByte(PORTWORD out);
#endif /*--- #else ---*/ /*--- #if defined(ARM) ---*/
#else /*--- #if defined(_USE_DUSLIC_) || defined(_USE_SICOFI_uC_) ---*/
#define InitSSI()
#endif /*--- #else ---*/ /*--- #if defined(_USE_DUSLIC_) || defined(_USE_SICOFI_uC_) ---*/


#endif /*#ifndef _SSI_IO_H_*/
