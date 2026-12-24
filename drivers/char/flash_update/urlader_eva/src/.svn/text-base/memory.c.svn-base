/*------------------------------------------------------------------------------------------*\
 *
 *      $Id: memory.c 1.6 2004/04/14 10:21:33Z mpommerenke Exp $
 *
 *      $Log: memory.c $
 *      Revision 1.6  2004/04/14 10:21:33Z  mpommerenke
 *      Revision 1.5  2004/04/06 09:24:25Z  mpommerenke
 *      Revision 1.4  2004/03/29 13:24:15Z  mpommerenke
 *      Revision 1.3  2004/03/22 08:14:55Z  mpommerenke
 *      Revision 1.2  2004/02/27 14:22:45Z  mpommerenke
 *      Revision 1.1  2004/02/13 15:34:54Z  mpommerenke
 *      Initial revision
 *      
\*------------------------------------------------------------------------------------------*/
#include "sysdefs.h"

/*------------------------------------------------------------------------------------------*\
\*------------------------------------------------------------------------------------------*/
void *memset(void *dest, int value, size_t count) {
    unsigned char *_dest = (unsigned char *)dest;
    while(count--) *_dest++ = (unsigned char)value;
    return dest;
}


/*-------------------------------------------------------------------------------------*\
\*-------------------------------------------------------------------------------------*/
void *memcpy(void *Dest, const void *Source, size_t Count) {
    unsigned char *_Dest   = (unsigned char *)Dest;
    unsigned char *_Source = (unsigned char *)Source;
    while(Count--)
        *_Dest++ = *_Source++;
    return Dest;
}

/*-----------------------------------------------------------------------------------------------*\
\*-----------------------------------------------------------------------------------------------*/
int memcmp(char *ptr1, char *ptr2, int len) {
    while(len--) {
        if(*ptr1 > *ptr2) return 1;
        if(*ptr1 < *ptr2) return -1;
        ptr1++, ptr2++;
    }
    return 0;
}

