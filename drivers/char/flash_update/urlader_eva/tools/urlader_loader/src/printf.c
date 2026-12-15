#include "_stdarg.h"
#include "_stdio.h"
#include "sysdefs.h"
#include "support.h"

#include "sio.h"

#define MAX_DEBUG_MESSAGE_LEN   1024


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
#if defined(NDEBUG)
void *flash_memcpy(void *Dest, const void *Source, size_t Count);
#define memcpy flash_memcpy
#endif

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
unsigned int strlen(const char *str) {

    unsigned int len = 0;

    if (str) {
        while(*str++)
            len++;
    }
    return len;
}

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
char *strcpy(char *s1, const char *s2) {

    char *cp = s1;

    while (*s2)
        *cp++ = *s2++;
    *cp = 0;
    return s1;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
char *itoa(unsigned int zahl, char *Buffer, unsigned int base) {
    char tmp[sizeof(unsigned int) * 8 + 2];
    char ch;
    char *Ptr = Buffer;
    unsigned int Len = 0;
    static const char HexTab[] = "0123456789ABCDEF";

    if(zahl == 0) {
        Buffer[0] = '0';
        Buffer[1] = '\0';
        return Buffer;
    }

    Buffer[0] = '\0';

    switch(base) {
        case 16:
            while(zahl) {
                tmp[Len] = HexTab[zahl & 0x0F];
                zahl >>= 4;
                Len++;
            }
            break;

#if defined(SUPPORT_OKTAL)
        case 8:
            while(zahl) {
                tmp[Len] = HexTab[zahl & 0x07];
                zahl >>= 3;
                Len++;
            }
            break;
#endif /*--- #if defined(SUPPORT_OKTAL) ---*/

#if defined(SUPPORT_BINAER)
        case 2:
            while(zahl) {
                tmp[Len] = HexTab[zahl & 0x01];
                zahl >>= 1;
                Len++;
            }
            break;
#endif /*--- #if defined(SUPPORT_BINAER) ---*/

        default:
            while(zahl) {
                ch = (char)(zahl % base);
                zahl /= base;
                if(ch <= 9)
                    tmp[Len] = (char)(ch + '0');
                else
                    tmp[Len] = (char)(ch + 'A' - 10);
                Len++;
            }
    }

    while(Len) {
        *Ptr++ = tmp[--Len];
    }
    *Ptr = '\0';
    return Buffer;
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int atoi (const char *nptr) {   
    int num = 0, neg = 0;
    while(*nptr && (*nptr == ' ' || *nptr == '\t'))
    if(*nptr == '\0')
        nptr++;

    switch(*nptr) {
        case '\0':
            return 0;
        case '-':
            neg = 1;
            nptr++;
            break;
        case '+':
            neg = 0;
            nptr++;
            break;
    }

    while(*nptr && *nptr >= '0' && *nptr <= '9') {
        num = (10 * num) + (*nptr - '0');
        nptr++;
    }

    return neg ? -num : num;
}

#define SERIELL_OUT 0
#define BUFFER_OUT 1
/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int vsnprintf(int output, char *DebugData, unsigned int _MAX_DEBUG_MESSAGE_LEN, const char *format, va_list marker) {
#define USE_FOR_VPRINTF 
#include "printf.h"
#undef USE_FOR_VPRINTF 
    return 0;
}

char DebugData[MAX_DEBUG_MESSAGE_LEN];
/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void DebugPrintf(const char *format, ...) {

    va_list marker;
    va_start(marker, format);
    vsnprintf(SERIELL_OUT, DebugData, MAX_DEBUG_MESSAGE_LEN, format, marker);
}


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int sprintf(char *DebugData, const char *format, ...) {
    va_list marker;
    va_start(marker, format);
    return vsnprintf(BUFFER_OUT, DebugData, MAX_DEBUG_MESSAGE_LEN, format, marker);
}

/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
int snprintf(char *DebugData, unsigned int _MAX_DEBUG_MESSAGE_LEN, const char *format, ...) {
    va_list marker;
    va_start(marker, format);
    return vsnprintf(BUFFER_OUT, DebugData, _MAX_DEBUG_MESSAGE_LEN, format, marker);
}

