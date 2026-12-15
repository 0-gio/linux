/*--------------------------------------------------------------------------------------*\

    $Id: ab_amd.c 1.5 2002/11/26 15:58:12Z strevisany Exp $

    $Log: ab_amd.c $
    Revision 1.5  2002/11/26 15:58:12Z  strevisany
    - V23 jetzt auch bei DuSlic von 'Hand'
    Revision 1.4  2002/11/20 12:10:23Z  strevisany
    - Workaround für BT-SP: Keine XSC's schalten!
    Revision 1.3  2001/09/04 08:33:24Z  Strevisany
    Revision 1.2  2001/08/15 17:04:54Z  Strevisany
    Revision 1.1  2001/08/15 11:17:07Z  Strevisany
    Initial revision

\*-------------------------------------------------------------------------------------*/
#include "ab_cpu.h"

#include "..\e1usb\isdn\pinkdev.h"

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
extern void __interrupt __far _IRQHandler (void);

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int Analog_CPU_Test_Codec_Int(void) {
    return ((InPortWord( REQST ) & 0x0180) >> 7);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Init(void) {
    OutPortWord( I3CON,0x001f); /* Clear Int3 on AM186/188 / enable level detection */
    OutPortWord( I4CON,0x001f); /* Clear Int4 on AM186/188 / enable level detection */

    *((ULONG far *) INT3Vec) = (ULONG)_IRQHandler;      // install INT3 (SICOFI) intvector
    *((ULONG far *) INT4Vec) = (ULONG)_IRQHandler;      // install INT4 (SICOFI) intvector
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_Activate(void) {
    OutPortWord( I3CON,0x0017); /* Enable level detect Int3 on AM186/188 */
    OutPortWord( I4CON,0x0017); /* Enable level detect Int4 on AM186/188 */
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(_USE_DUSLIC_)
void Analog_CPU_LED(unsigned int Led) {
    #define  LEDBitMask 0x7800                                  /* Pin Maske aller LED-Pins */
    OutPortWord( PDATA0, ((InPortWord( PDATA0 ) & (~LEDBitMask)) | ((((unsigned short)Led) << 11) & LEDBitMask)) );
}
#endif
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(_USE_PINK_DEVIL_)
#define FIRST_FREE_XSC 0x06
#define MAX_USEABLE_XSC 2


unsigned int Analog_CPU_InitXSC(unsigned int notused) {
    notused = notused;
    if ((PD_Read(PINKDEVIL_BSC(0)) == 0x01000100UL) && (PD_Read(PINKDEVIL_BSC(1)) == 0x01010101UL)) {
        /* switch B1 from Master to Slave and back*/
        PD_Write(0x02000100UL, PINKDEVIL_XSC(0) );
        PD_Write(0x01000200UL, PINKDEVIL_XSC(1) );
        /* switch B2 from Master to Slave and back*/
        PD_Write(0x02010101UL, PINKDEVIL_XSC(2) );
        PD_Write(0x01010201UL, PINKDEVIL_XSC(3) );
        /* switch IOM2 Slot6(MON1) from Master to Slave*/
        PD_Write(0x02060106UL, PINKDEVIL_XSC(4) );
        /* switch off */
        /*--- PD_Write(0x00000000UL, PINKDEVIL_XSC(4) ); ---*/
        PD_Write(0x00000000UL, PINKDEVIL_XSC(5) );
        PD_Write(0x00000000UL, PINKDEVIL_XSC(6) );
        PD_Write(0x00000000UL, PINKDEVIL_XSC(7) );
        return MAX_USEABLE_XSC;
    }
    return 0;
}


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_XSC_Off(char XSC_Slot) {
    PD_Write(0x00000000UL, PINKDEVIL_XSC(XSC_Slot + FIRST_FREE_XSC));
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void Analog_CPU_XSC_Write(unsigned char Rx, unsigned char Tx, char XSC_Slot) {
    PD_Write((SC_DESTINATION_MASTER |
             (((unsigned long)Tx) << SC_DESTINATION_SLOTSHIFT) |
             SC_SOURCE_MASTER |
             (((unsigned long)Rx) << SC_SOURCE_SLOTSHIFT)),
             PINKDEVIL_XSC(XSC_Slot + FIRST_FREE_XSC)
            );
}

#endif /*#if defined(_USE_PINK_DEVIL_)*/

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(DEBUG_OUT_0xFA) || defined(DEBUG_SERIAL0) || defined(DEBUG_SERIAL1)
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>          

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#pragma warning (disable:4704)
void DebugPuts(char *DebugString) {
#if defined(DEBUG_OUT_0xFA)
    _asm {
        mov AX, DS;
        mov ES, AX;
        mov BX, [DebugString];
        int 0xFA    ; /*--- DebugPuts ---*/
    };
#endif /*--- #if defined(DEBUG_OUT_0xFA) ---*/
#if defined(DEBUG_SERIAL0) || defined(DEBUG_SERIAL1)
    while (*DebugString) {
        if (*DebugString == '\n') {
#if defined(DEBUG_SERIAL0)
            while(!(InPortByte(SP0STS) & MSK_SPSTS_THRE));
            OutPortByte (SP0TD, '\r');
#endif /*--- #if defined(DEBUG_SERIAL0) ---*/
#if defined(DEBUG_SERIAL1)
            while(!(InPortByte(SP1STS) & MSK_SPSTS_THRE));
            OutPortByte (SP1TD, '\r');
#endif /*--- #if defined(DEBUG_SERIAL1) ---*/
        }
#if defined(DEBUG_SERIAL0)
        while(!(InPortByte(SP0STS) & MSK_SPSTS_THRE));
        OutPortByte (SP0TD, *DebugString);
#endif /*--- #if defined(DEBUG_SERIAL0) ---*/
#if defined(DEBUG_SERIAL1)
        while(!(InPortByte(SP1STS) & MSK_SPSTS_THRE));
        OutPortByte (SP1TD, *DebugString);
#endif /*--- #if defined(DEBUG_SERIAL1) ---*/
        DebugString++;
    }
#endif /*--- #if defined(DEBUG_SERIAL0) || defined(DEBUG_SERIAL1) ---*/
}
#pragma warning (default:4704)

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void DebugPrintf(char *format, ...) {
    static char DebugData[1024];
    char *P;
    unsigned int Pos, Len;
    unsigned int NextIsLong;

    va_list argp;
    va_start(argp, format);

    Pos = 0;

    while(*format) {
        switch(*format) {
            case '%':
                format++;
                if(*format == 'l') {
                    NextIsLong = TRUE;
                    format++;
                } else {
                    NextIsLong = FALSE;
                }
                switch(*format) {
                    case 'c':
                        *(DebugData + Pos) = (unsigned char)(va_arg(argp, int));
                        Pos++;
                        break;
                    case 'u':
                    case 'd':
                        if(NextIsLong == TRUE) {
                            ltoa(va_arg(argp, long), DebugData + Pos, 10);
                        } else {
                            itoa(va_arg(argp, int), DebugData + Pos, 10);
                        }
                        Len = strlen(DebugData + Pos);
                        Pos += Len;
                        break;
                    case 's':
                        P = (va_arg(argp, char *));
                        Len = strlen(P);
                        memcpy(DebugData + Pos, P, Len);
                        Pos += Len;
                        break;
                    case 'x':
                    case 'X':
                        if(NextIsLong == TRUE) {
                            ltoa(va_arg(argp, long), DebugData + Pos, 16);
                        } else {
                            itoa(va_arg(argp, int), DebugData + Pos, 16);
                        }
                        Len = strlen(DebugData + Pos);
                        Pos += Len;
                        break;
                }
                NextIsLong = FALSE;
                break;
            default:
                *(DebugData + Pos) = *format;
                Pos++;
        }
        format++;        
    }
    *(DebugData + Pos) = '\0';
    DebugPuts(DebugData);
}
#endif /*--- #if defined(DEBUG_OUT_0xFA) || defined(DEBUG_SERIAL0) || defined(DEBUG_SERIAL1) ---*/

