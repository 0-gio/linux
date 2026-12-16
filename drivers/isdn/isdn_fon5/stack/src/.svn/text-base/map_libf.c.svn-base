/*---------------------------------------------------------------------------*\

 * $Id: map_libf.c 1.9 2000/07/10 14:22:51Z HJOrtmann Exp $

 * $Log: map_libf.c $
 * Revision 1.9  2000/07/10 14:22:51Z  HJOrtmann
 * - HJO: assert in basetype.h verlagert
 * Revision 1.8  1999/03/02 13:02:09Z  HJOrtmann
 * - HJO: verst‰rkte Compilerunabh‰ngigkeit; Warnungen reduziert
 * Revision 1.7  1999/02/25 13:25:19  HJOrtmann
 * - HJO: wg. ARM_CC diverse Umstellungen
 * Revision 1.6  1998/11/11 16:14:13  HJOrtmann
 * - HJO/MP: Debugausgaben ¸ber MDEBUG
 *           *ResetAllRessourcen (nur C_PASSIV) vorbereitet
 * Revision 1.5  1996/09/09 15:09:29  HJORTMANN
 *  -HJO: Warninglevel auch fÅr DEBUG Version
 * Revision 1.4  1996/09/09 10:48:43  HJORTMANN
 * - HJO: ICC Warnungen vermindert
 * Revision 1.3  1996/07/23 10:09:33  HJORTMANN
 * - KL/HJO: CAPI20_ONLY ermîglicht
 * Revision 1.2  1996/03/14 14:47:53  Diego
 * - Diego: Anpassung an Medium Memory Model durch BerÅcksichtigung von __far
 *          und Benutzung der _fxxxx Funktionen
 * Revision 1.1  1996/03/08 16:21:57  HJORTMANN
 * Initial revision

\*---------------------------------------------------------------------------*/
#if defined (CAPI20_ONLY)
static int NUR_FUER_DEN_COMPILER;
#else

#include "basetype.h"
#include <stdarg.h>

#include "constcia.h"
#include "map_libf.h"

static  unsigned    ActualMessageNumber;
static  int         NextMessageNumberForced = 0;
static  unsigned    NextMessageNumber;

/*-----------------------------##########################*/
void CA_MAP_SetNextMessageNumber ( unsigned Number )
{
    NextMessageNumber       = Number;
    NextMessageNumberForced = 1;
}

/*-------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------*/
#if defined(C_PASSIV)
void MAPMALLOC_InitResetAllRessourcen(void)
{
    NextMessageNumberForced = 0;
}
#endif /* defined(C_PASSIV) */
/*-----------------------------##########################*/
static unsigned Get_Next_Message_Nr ( unsigned char SubCommand ) {
    unsigned Number;

    Number =  NextMessageNumberForced ?
        NextMessageNumber :
        ActualMessageNumber++ ;

    if ( CIA_RESPONSE   == SubCommand ||
        CIA_INDICATION == SubCommand )
        Number |= 0x8000;
    else
        Number &= ~0x8000;

    NextMessageNumberForced = 0;
    return ( Number );
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
void CA_MAP_API_LIB_FUNC (unsigned char __far *Msg,
                   unsigned ApplId,
                   unsigned char Command,
                   unsigned char SubCommand,
                   char * Format,
                   ...)
{
    va_list Parameter;
    unsigned Wo = HEADER_LENGTH;
    unsigned char *c_struct;

    va_start (Parameter, Format);
    assert (Msg != NULL);
    assert (Format != NULL);

    for (; *Format; Format++) {
        switch (*Format) {
        case 'b':
            *(Msg + Wo) = (unsigned char) va_arg (Parameter, unsigned);
            Wo += 1;
            break;
        case 'w':
            SET_WORD (Msg + Wo, (unsigned short) va_arg (Parameter, unsigned));
            Wo += 2;
            break;
        case 'd':
            SET_DWORD (Msg + Wo, va_arg (Parameter, unsigned long));
            Wo += 4;
            break;
        case 's':
            {
                static unsigned char S[1] = "";
                c_struct = va_arg (Parameter, unsigned char*);

                if (NULL == c_struct)
                    c_struct = S;

                _fmemcpy (Msg + Wo, c_struct, (size_t) (*c_struct)+1);
                Wo += (unsigned) (*c_struct) + 1;
                break;
            }
        default:
            assert (0);
            break;
        }
    }

    /*----- FÅllen des Headers -----*/

    SET_WORD (&Msg[0], (unsigned short) Wo);
    SET_WORD (&Msg[2], (unsigned short) ApplId);
    Msg[4] = Command;
    Msg[5] = SubCommand;
    SET_WORD (&Msg[6], (unsigned short) Get_Next_Message_Nr(SubCommand));
}

#endif /* defined (CAPI20_ONLY) */
