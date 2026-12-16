/*---------------------------------------------------------------------------*\
 *
 * SSI implementation
 *
 * $Id: ssi_io.c 1.4 2004/08/26 15:52:08Z strevisany Exp $
 *
 * $Log: ssi_io.c $
 * Revision 1.4  2004/08/26 15:52:08Z  strevisany
 * Revision 1.3  2003/03/07 12:40:47Z  strevisany
 * Revision 1.2  2001/08/15 11:42:37Z  Strevisany
 * Anpassung an Arm-basierende Anlagen
\*---------------------------------------------------------------------------*/
#include "ab_cpu.h"
#include "ssi_io.h"

#if defined(_USE_DUSLIC_) || defined(_USE_SICOFI_uC_)
/****************************************************************************
 * Sende Routine fuer 1 Byte
 * out hat bits DO und CLK auf 1 und CS-Bit auf 0
 ****************************************************************************/
void WriteSSIByte(PORTWORD out, unsigned char byte) {
    int index;

    for (index = 128; index > 0; index = index>>1)  
    {
        if ((byte & (unsigned char)index) == 0) {
            out = (PORTWORD)(out & ~DO);      /* Datenbit auf 0 */
        } else {
            out = (PORTWORD)(out |  DO);      /* Datenbit auf 1 */
        }
        WritePort((PORTWORD)(out & ~CLK       ));      /* Datenbit raus mit CLK auf 0 */
        WritePort((PORTWORD)(out |  CLK       ));      /* Datenbit raus mit CLK auf 1 */
    };
}

/****************************************************************************
 * Empfangs Routine fuer 1 Byte
 * out hat bits DO und CLK auf 1 und CS-Bit auf 0
 ****************************************************************************/
unsigned char ReadSSIByte(PORTWORD out) {
    int index;
    int in = 0;

    for (index = 128; index > 0; index= index >> 1)  
    {
        WritePort((PORTWORD)(out & ~CLK));    /* CLK auf 0 */
        WritePort((PORTWORD)(out |  CLK));    /* CLK auf 1 */
        if (ReadPort() & DI) {
            in |= index;
        }
    };
    return (unsigned char)in;
}
#endif /*--- #if defined(_USE_DUSLIC_) || defined(_USE_SICOFI_uC_) ---*/
