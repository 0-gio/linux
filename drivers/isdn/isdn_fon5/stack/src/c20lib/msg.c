/*---------------------------------------------------------------------------*\
 * Modul : msg.c  created at  Wed  28-Sep-1994  15:38:51 by jochen
 * $Id: msg.c 1.13 2006/03/29 13:04:18Z strevisany Exp $
 * $Log: msg.c $
 * Revision 1.13  2006/03/29 13:04:18Z  strevisany
 * Revision 1.12  2004/08/06 11:26:37Z  MPlein
 * -Jens/Mp: Plattform 64 Bit
 * Revision 1.11  2000/07/10 13:57:06Z  HJOrtmann
 * - HJO: assert unabhängig, Warnung eleminiert
 * Revision 1.10  2000/05/31 13:30:04Z  klinde
 * - KL/HJO: unbekannte oder fehlende CAPI Parameter werden jetzt unterstützt
 * Revision 1.9  2000/05/26 13:56:02Z  HJOrtmann
 * - HJO/KL: optionale Parameter (auch in Substrukturen)
 * Revision 1.8  1999/10/27 13:12:02Z  DFriedel
 * - Diego/Sven: Anpassung _fmemmove/memmove fr MSDOS aus der CLib
 * Revision 1.7  1999/10/01 15:02:07Z  HJOrtmann
 * - HJO/Diego: memmove nicht hier
 * Revision 1.6  1999/06/11 09:34:23Z  MPommerenke
 * - Sven/MaPom: Änderungen für Fritz!X
 * Revision 1.5  1999/06/09 14:03:08  HJOrtmann
 * - MaPom: memmove nicht für C4
 * Revision 1.4  1999/03/03 15:31:14  HJOrtmann
 * - HJO: memmove, diesmal richtig für alle Compiler
 * Revision 1.3  1999/03/03 15:11:22  HJOrtmann
 * - HJO/Diego: memmove wird extern verwendet !?
 * Revision 1.2  1999/02/25 13:16:06  HJOrtmann
 * - HJO: Alignment Probleme beseitigt
 * Revision 1.1  1998/11/30 17:52:37  DFriedel
 * Initial revision
 * Revision 1.1  1998/11/30 15:40:53  DFriedel
 * Initial revision
 * Revision 1.4  1998/07/23 09:33:01  DFriedel
 * - Diego: ProjectRevision eingefhrt
 * Revision 1.3  1997/02/26 14:37:00  DFRIEDEL
 * Korrektur von Jochen bzgl. struct von struct > 255
 * Revision 1.2  1996/07/19 14:16:13  DFRIEDEL
 * memmove korrigiert
 * Revision 1.1  1995/11/21 12:59:34  Diego
 * Initial revision
 * Revision 1.1  1995/11/13 19:42:35  Diego
 * Initial revision
 * Revision 1.2  95/04/26 16:10:11  josh
 * newMKS
 * Revision 1.1  94/11/02  14:49:15  josh
 * Initial revision
 *
\*---------------------------------------------------------------------------*/
#if defined(__linux__)
#include <linux/string.h>
#else
#include <string.h>
#endif

#include "capi20.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
static inline unsigned char copy_byte_from_le_unaligned (unsigned char *source);
static inline unsigned short copy_word_from_le_unaligned (unsigned char *source);
static inline unsigned int copy_dword_from_le_unaligned (unsigned char *source);
static inline unsigned long long copy_qword_from_le_unaligned (unsigned char *source);
static inline void copy_byte_to_le_unaligned (unsigned char *dest, unsigned char source);
static inline void copy_word_to_le_unaligned (unsigned char *dest, unsigned short source);
static inline void copy_dword_to_le_unaligned (unsigned char *dest, unsigned int source);
static inline void copy_qword_to_le_unaligned (unsigned char *dest, unsigned long long source);

static inline void copy_qword_to_le_unaligned (unsigned char *dest, unsigned long long source) {
    dest[0] = (unsigned char)(source >> 0);
	dest[1] = (unsigned char)(source >> 8);
	dest[2] = (unsigned char)(source >> 16);
	dest[3] = (unsigned char)(source >> 24);
    dest[4] = (unsigned char)(source >> 32);
	dest[5] = (unsigned char)(source >> 40);
	dest[6] = (unsigned char)(source >> 48);
	dest[7] = (unsigned char)(source >> 56);
}

static inline void copy_dword_to_le_unaligned (unsigned char *dest, unsigned int source) {
    dest[0] = (unsigned char)(source >> 0);
	dest[1] = (unsigned char)(source >> 8);
	dest[2] = (unsigned char)(source >> 16);
	dest[3] = (unsigned char)(source >> 24);
}

static inline void copy_word_to_le_unaligned (unsigned char *dest, unsigned short source) {
    dest[0] = (unsigned char)(source >> 0);
	dest[1] = (unsigned char)(source >> 8);
}

static inline void copy_byte_to_le_unaligned (unsigned char *dest, unsigned char source) {
    dest[0] = (unsigned char)(source >> 0);
}

static inline unsigned long long copy_qword_from_le_unaligned (unsigned char *source) {
    return 
        ((unsigned long long)source[0] <<  0) | 
        ((unsigned long long)source[1] <<  8) | 
        ((unsigned long long)source[2] << 16) | 
        ((unsigned long long)source[3] << 24) |
        ((unsigned long long)source[4] << 32) | 
        ((unsigned long long)source[5] << 40) | 
        ((unsigned long long)source[6] << 48) | 
        ((unsigned long long)source[7] << 56) |
        0;
}

static inline unsigned int copy_dword_from_le_unaligned (unsigned char *source) {
    return 
        ((unsigned int)source[0] <<  0) | 
        ((unsigned int)source[1] <<  8) | 
        ((unsigned int)source[2] << 16) | 
        ((unsigned int)source[3] << 24) |
        0;
}

static inline unsigned short copy_word_from_le_unaligned (unsigned char *source) {
    return 
        ((unsigned short)source[0] <<  0) | 
        ((unsigned short)source[1] <<  8) | 
        0;
}

static inline unsigned char copy_byte_from_le_unaligned (unsigned char *source) {
    return *source;
}
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/

#if !defined(__linux__)
static char *C20LibVersion="C20Lib: $ProjectRevision: 1.31 $";
#endif/*--- #if !defined(__linux__) ---*/


typedef struct {
    int typ;
    unsigned off;
    } _cdef;

#define _CBYTE         1
#define _CWORD         2
#define _CDWORD        3
#define _CQWORD        4
#define _CSTRUCT       5
#define _CMSTRUCT      6
#define _CEND          7

static _cdef cdef[] = {
    {typ:_CEND},                                             /*----- 0 -----*/
    {typ:_CEND},                                             /*----- 1 -----*/
    {typ:_CEND},                                             /*----- 2 -----*/
    {_CDWORD, (unsigned)(unsigned long)(int32)&((_cmsg *)0)->adr.adrController},  /*----- 3 -----*/

#   include "_offsets.h"
    };

static unsigned char *cpars[] = {
#   include "_desc.h"
    };

#define TYP (cdef[cmsg->par[cmsg->p]].typ)
#define OFF (((char __far *)cmsg)+cdef[cmsg->par[cmsg->p]].off)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static inline void memcpy1(unsigned char *dest, unsigned char *src) { 
    *dest = *src;
}

/* Die Funktion memcpy2 dreht auf einer Big-Endian Machine die byte der src immer während auf einer
 * Little-Endian die byte nicht gedreht werden*/
static inline void memcpy2(unsigned char *dest, unsigned char *src) { 
    union {
        unsigned char c[2];
        unsigned short i;
    } u;
    /* Bytegenaues kopieren eines möglichen Unallign-Buffer in einen Allign-Buffer */
	u.c[0] = src[0];
	u.c[1] = src[1];
    /* Interpretation des u.c Buffer als short bringt mit dem zurückschreiben in einen neuen Buffer
     * den gewünschten Dreheffekt. */ 
	dest[0] = u.i >> 0;
	dest[1] = u.i >> 8;
}

static inline void memcpy4(unsigned char *dest, unsigned char *src) { 
    union {
        unsigned char c[4];
        unsigned int i;
    } u;
	u.c[0] = src[0];
	u.c[1] = src[1];
	u.c[2] = src[2];
	u.c[3] = src[3]; 

	dest[0] = u.i >> 0;
	dest[1] = u.i >> 8;
	dest[2] = u.i >> 16;
	dest[3] = u.i >> 24;
}

/*#if defined(C_PLATFORM_64)
static inline void memcpy8(unsigned char *dest, unsigned char *src) { 
    memcpy4(dest, src);
    memcpy4(dest + 4, src + 4);
}
#endif //--- #if defined(C_PLATFORM_64) ---*/

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
/*#if defined(C_PLATFORM_64)
#define qwordTLcpy(x,y)		memcpy8(x,y);
#define qwordTRcpy(x,y)		memcpy8(y,x);
#endif //--- #if defined(C_PLATFORM_64) ---*/
#define structTLcpy(x,y,l)	_fmemcpy (x,y,l)
#define structTRcpy(x,y,l)	_fmemcpy (y,x,l)
#define structTLcpyovl(x,y,l)   _fmemmove(x,y,l)
#define structTRcpyovl(x,y,l)   _fmemmove(y,x,l)

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned __far command_2_index (unsigned c, unsigned sc) {
    if (c & 0x80) c = 0x9+(c&0x0f);
    else if (c<=0x0f) ;
    else if (c==0x41) c = 0x9+0x1;
    else if (c==0xff) c = 0x00;
    return (sc&3)*(0x9+0x9)+c;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void jumpcstruct (_cmsg __far *cmsg) {
    unsigned layer;
    for (layer=1; layer;) {
        cmsg->p++;
        switch (TYP) {
            case _CMSTRUCT: layer++; break;
            case _CEND: layer--; break;
	    default: break;
        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static void __far PARS_2_MESSAGE (_cmsg __far *cmsg) {
    for (;TYP != _CEND; cmsg->p++) {

        switch (TYP) {
            case _CBYTE:
                copy_byte_to_le_unaligned (cmsg->m+cmsg->l, *(unsigned char *)OFF);
                cmsg->l++;
                break;
            case _CWORD:
                copy_word_to_le_unaligned(cmsg->m+cmsg->l, *(unsigned short *)OFF);
                cmsg->l+=2;
                break;
            case _CDWORD:
                copy_dword_to_le_unaligned (cmsg->m+cmsg->l, *(unsigned int *)OFF);
                cmsg->l+=4;
                break;
#if defined(C_PLATFORM_64)
            case _CQWORD:
                qwordTLcpy (cmsg->m+cmsg->l, OFF);
                cmsg->l+=8;
                break;
#endif
            case _CSTRUCT:
                if (*(CAPI_MESSAGE __far *) OFF == 0) {
                    *(cmsg->m+cmsg->l)='\0';
                    cmsg->l++;
                }
                else if(**(_cstruct __far*)OFF != 0xff) {
                    structTLcpy (cmsg->m+cmsg->l, *(_cstruct __far*)OFF, 1+**(_cstruct __far*)OFF);
                    cmsg->l+=1+**(_cstruct __far*)OFF;
                }
                else {
                    _cword len;
                    _cstruct s = *(_cstruct __far*)OFF;
                    len = copy_word_from_le_unaligned(s + 1);
                    structTLcpy (cmsg->m+cmsg->l, s, 3 + len);
                    cmsg->l += 3 + len;
                }
                break;
            case _CMSTRUCT:
                /*----- Metastruktur 0 -----*/
                if (*(_cmstruct __far*)OFF == CAPI_DEFAULT) {
                    *(cmsg->m+cmsg->l)='\0';
                    cmsg->l++;
                    jumpcstruct (cmsg);
                }
                /*----- Metastruktur wird composed -----*/
                else {
                    unsigned _l = cmsg->l;
                    _cword _ls;
                    cmsg->l++;
                    cmsg->p++;
                    PARS_2_MESSAGE (cmsg);
                    _ls = (_cword) (cmsg->l-_l-1);
                    if (_ls < 255)
                        (cmsg->m+_l)[0] = (_cbyte)_ls; 
                    else {
                        structTLcpyovl (cmsg->m+_l+3, cmsg->m+_l+1, _ls);
                        (cmsg->m+_l)[0] = 0xff;
                        copy_word_to_le_unaligned(cmsg->m+_l+1, _ls);
                        cmsg->l+=2;
                    }
                }
                break;
            default:
                break;

        }
    }
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned __far CAPI_CMSG_2_MESSAGE (_cmsg __far *cmsg, CAPI_MESSAGE msg) {
    _cword len;

    cmsg->m = msg;
    cmsg->l = 8;
    cmsg->p = 0;
    cmsg->par = cpars [command_2_index (cmsg->Command,cmsg->Subcommand)];

    PARS_2_MESSAGE (cmsg);

    len = (_cword)cmsg->l;
    copy_word_to_le_unaligned(msg + 0, len);
    copy_word_to_le_unaligned(msg + 2, cmsg->ApplId);
    copy_byte_to_le_unaligned(msg + 4, cmsg->Command);
    copy_byte_to_le_unaligned(msg + 5, cmsg->Subcommand);
    copy_word_to_le_unaligned(msg + 6, cmsg->Messagenumber);

    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
static unsigned __far MESSAGE_2_PARS (_cmsg __far *cmsg, CAPI_MESSAGE pEnd) {
    CAPI_MESSAGE pSrc;
    _cword len, next;

#   define CHECK_BUFFER_OVERFLOW(s) \
{ if ((pSrc + (s)) > pEnd) { jumpcstruct (cmsg); return 1; } }

    for (;TYP != _CEND; cmsg->p++) {

	pSrc = cmsg->m+cmsg->l;
        switch (TYP) {
            case _CBYTE:
		CHECK_BUFFER_OVERFLOW(1);
                *(unsigned char *)OFF = copy_byte_from_le_unaligned (pSrc);
                cmsg->l+=1;
                break;
            case _CWORD:
		CHECK_BUFFER_OVERFLOW(2);
                *(unsigned short *)OFF = copy_word_from_le_unaligned(pSrc);
                cmsg->l+=2;
                break;
            case _CDWORD:
		CHECK_BUFFER_OVERFLOW(4);
                *(unsigned int *)OFF = copy_dword_from_le_unaligned(pSrc);
                cmsg->l+=4;
                break;
#if defined(C_PLATFORM_64)
            case _CQWORD:
		CHECK_BUFFER_OVERFLOW(8);
                qwordTRcpy (pSrc, OFF);
                cmsg->l+=8;
                break;
#endif
            case _CSTRUCT:
                CHECK_BUFFER_OVERFLOW(1);
                *(CAPI_MESSAGE __far *)OFF = pSrc;

                if (cmsg->m[cmsg->l] != 0xff) {
                    CHECK_BUFFER_OVERFLOW(1 + cmsg->m[cmsg->l]);
                    cmsg->l += 1 + cmsg->m[cmsg->l];
                }
                else {
                    _cword len;
                    CHECK_BUFFER_OVERFLOW(3);
                    len = copy_word_from_le_unaligned(cmsg->m+cmsg->l+1);
                    CHECK_BUFFER_OVERFLOW(3 + len);
                    cmsg->l += 3 + len;
                }
                break;
            case _CMSTRUCT:
                /*----- Metastruktur 0 -----*/
		CHECK_BUFFER_OVERFLOW(1);
                if (pSrc[0] == '\0') {
                    *(_cmstruct __far*)OFF = CAPI_DEFAULT;
                    cmsg->l++;
                    jumpcstruct (cmsg);
		    break;
                }
                *(_cmstruct __far*)OFF = CAPI_COMPOSE;
		if (pSrc[0] == 255) {
		    pSrc++;
		    CHECK_BUFFER_OVERFLOW(2);
            len = copy_word_from_le_unaligned(pSrc);
            cmsg->l+=3;
	   	}
		else {
		    len = pSrc[0];
                    cmsg->l+=1;
		}
                cmsg->p++;
                next = (_cword) (cmsg->l + len);
                MESSAGE_2_PARS (cmsg, cmsg->m+next);
                cmsg->l = next;
                break;
        }
    }
    return 0;
#   undef CHECK_BUFFER_OVERFLOW
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned __far CAPI_MESSAGE_2_CMSG (_cmsg __far *cmsg, CAPI_MESSAGE msg) {
    unsigned ret;
    _cword len;

    _fmemset (cmsg, 0, sizeof(_cmsg));
    len = copy_word_from_le_unaligned(msg + 0);
    cmsg->ApplId = copy_word_from_le_unaligned(msg + 2);
    cmsg->Command    = copy_byte_from_le_unaligned(msg+4);
    cmsg->Subcommand = copy_byte_from_le_unaligned(msg+5);
    cmsg->Messagenumber = copy_word_from_le_unaligned(msg + 6);
    cmsg->m = msg;
    cmsg->l = 8;
    cmsg->p = 0;
    cmsg->par = cpars [command_2_index (cmsg->Command,cmsg->Subcommand)];

    ret = MESSAGE_2_PARS (cmsg, msg + len);

    cmsg->l = len;
    return ret;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned __far CAPI_CMSG_ANSWER (_cmsg __far *cmsg) {
    cmsg->Subcommand |= 0x01;
    return 0;
}

/*---------------------------------------------------------------------------*\
\*---------------------------------------------------------------------------*/
unsigned __far CAPI_CMSG_HEADER (_cmsg __far *cmsg, _cword _ApplId, _cbyte _Command, _cbyte _Subcommand, _cword _Messagenumber, _cdword _Controller) {
    _fmemset (cmsg, 0, sizeof(_cmsg));
    cmsg->ApplId = _ApplId ;
    cmsg->Command = _Command ;
    cmsg->Subcommand = _Subcommand ;
    cmsg->Messagenumber = _Messagenumber;
    cmsg->adr.adrController = _Controller ;
    return 0;
}
