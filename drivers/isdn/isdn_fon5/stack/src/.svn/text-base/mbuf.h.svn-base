/*-------------------------------------------------------------------------*\

 * $Id: mbuf.h 1.6 2003/04/02 13:05:29Z mpommerenke Exp $

 * $Log: mbuf.h $
 * Revision 1.6  2003/04/02 13:05:29Z  mpommerenke
 * Revision 1.5  2002/04/29 08:35:26Z  MPlein
 * -MP: MemSub_Malloc/MemSub_Free in MBuf-Modul fest verankert
 * Revision 1.4  2001/10/22 09:41:56Z  strevisany
 * - ST: Includeprotection Arm-Compiler 'tauglich'
 * Revision 1.3  2001/05/09 13:07:04Z  mplein
 * -MP: Überflüssige Parameter weg
 * Revision 1.2  2001/05/08 15:50:09Z  mplein
 * -MP: Nur bei PPPoEther übersetzen
 * Revision 1.1  2001/05/08 15:39:42Z  mplein
 * Initial revision

\*-------------------------------------------------------------------------*/
#ifndef __MBUF_H__
#define __MBUF_H__
#include "basetype.h"
/*-------------------------------------------------------------------------*\
 *
\*-------------------------------------------------------------------------*/
#define DLLFUNCTION

/* ge„ndert */
/* typedef unsigned int PType; */
/* typedef unsigned int CType; */
/* typedef unsigned int LType; */
/* typedef unsigned int SType; */

typedef struct mbuf {
        unsigned char   mb_header[60]; /* see ntrmsg.h */
        struct mbuf     *mb_next;
        unsigned int    mb_len;
        unsigned int    mb_rlen;
        unsigned char   *mb_rptr;
        unsigned char   *mb_ptr;
#define MBUF_CONST_START        4
#define MBUF_ADD_START          60 /* Vorne  Platz lassen */
#define MBUF_ADD_END            55
        unsigned char   mb_buf[MBUF_CONST_START];
} MBUF;

#define Mbuf_CDATA(p,x)      (p)->mb_ptr[x]
#define Mbuf_CPTR(p,x)       (&((p)->mb_ptr[x]))
#define Mbuf_CLEN(p)         (p)->mb_len
#define Mbuf_NEXT(p)         (p)->mb_next
#define Mbuf_RESIZE(p,v,h)   MbufReSize(p,v,h)
#define Mbuf_REALLOC(p,s)    MbufReAlloc(p,s)
#define Mbuf_MALLOC(l)       MbufMalloc(l)
#define Mbuf_FREE(p)         MbufFree(p)
#define PacketPTR       MBUF *

#ifdef __cplusplus
extern "C" {
#endif
MBUF        *MbufMalloc     (int);
void         MbufFree       (MBUF *);
MBUF        *MbufReSize     (MBUF *m, int frontoff,  int backoff);
MBUF        *MbufReAlloc    (MBUF *p, unsigned int size);
#ifdef __cplusplus
};
#endif

#endif /* (! defined(__MBUF_H__)) */
